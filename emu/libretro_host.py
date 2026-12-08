"""Headless libretro frontend for the Beetle Saturn core: run the game from a save state with
scripted input, take screenshots and states. No window; nothing on the user's desktop.

    python libretro_host.py GAME.cue --state FILE [--frames N] [--shot out.png] [--save out.state]
                            [--press "A:10,START:5,..."] [--wav out.wav]

Library use:
    h = Host(core_dll, system_dir, save_dir, options)
    h.load_game(cue); h.load_state(path)
    h.run(60); h.hold('A', 4); h.screenshot('x.png'); h.save_state('y.state')

Sound (10 Nov 2026): Host(audio=True) keeps the core's output (16-bit stereo) and h.write_wav('x.wav') writes what was
kept since the start or the last write, at the core's sample rate. Off by default: the core is told "video only" and
the samples are dropped, as before.

The core and BIOS are private copies (Toolchain/libretro), so the user's RetroArch is untouched.
States in RetroArch's format (RASTATE + MEM chunk) and raw core states both load.
"""
import ctypes as C, os, sys, struct, zlib, argparse, array

TOOLS = 'P:/Projects/Modding - SF3 Project/Toolchain/libretro'
# the tracing core with retro_sf3trace_poke (tools/tracecore): Host.write through the CPUs' caches. The lockstep tools
# use it; the function tests keep the core without it (their cached results stamp that DLL)
POKE_CORE = 'P:/sf3-toolchain/beetle-saturn/mednafen_saturn_poke_libretro.dll'
DEFAULT_OPTIONS = {   # the owner's RetroArch "Beetle Saturn.opt"
    'beetle_saturn_cart': 'Extended RAM (4MB)', 'beetle_saturn_region': 'Auto Detect',
    'beetle_saturn_autortc': 'enabled', 'beetle_saturn_autortc_lang': 'english',
    'beetle_saturn_cdimagecache': 'disabled', 'beetle_saturn_midsync': 'enabled',
    'beetle_saturn_deinterlacer': 'weave', 'beetle_saturn_horizontal_blend': 'disabled',
    'beetle_saturn_horizontal_overscan': '0', 'beetle_saturn_initial_scanline': '8',
    'beetle_saturn_last_scanline': '231', 'beetle_saturn_initial_scanline_pal': '16',
    'beetle_saturn_last_scanline_pal': '271', 'beetle_saturn_shared_int': 'disabled',
    'beetle_saturn_shared_ext': 'disabled', 'beetle_saturn_mesh_transparency': 'disabled',
    'beetle_saturn_multitap_port1': 'disabled', 'beetle_saturn_multitap_port2': 'disabled',
}
# RetroPad ids (libretro.h)
PAD = {'B': 0, 'Y': 1, 'SELECT': 2, 'START': 3, 'UP': 4, 'DOWN': 5, 'LEFT': 6, 'RIGHT': 7,
       'A': 8, 'X': 9, 'L': 10, 'R': 11, 'L2': 12, 'R2': 13}

ENV = C.CFUNCTYPE(C.c_bool, C.c_uint, C.c_void_p)
VIDEO = C.CFUNCTYPE(None, C.c_void_p, C.c_uint, C.c_uint, C.c_size_t)
AUDIO = C.CFUNCTYPE(None, C.c_int16, C.c_int16)
AUDIO_BATCH = C.CFUNCTYPE(C.c_size_t, C.c_void_p, C.c_size_t)
POLL = C.CFUNCTYPE(None)
INPUT = C.CFUNCTYPE(C.c_int16, C.c_uint, C.c_uint, C.c_uint, C.c_uint)
LOG = C.CFUNCTYPE(None, C.c_int, C.c_char_p)


class GameInfo(C.Structure):
    _fields_ = [('path', C.c_char_p), ('data', C.c_void_p), ('size', C.c_size_t), ('meta', C.c_char_p)]


class Variable(C.Structure):
    _fields_ = [('key', C.c_char_p), ('value', C.c_char_p)]


class Geometry(C.Structure):
    _fields_ = [('base_width', C.c_uint), ('base_height', C.c_uint), ('max_width', C.c_uint),
                ('max_height', C.c_uint), ('aspect_ratio', C.c_float)]


class Timing(C.Structure):
    _fields_ = [('fps', C.c_double), ('sample_rate', C.c_double)]


class AVInfo(C.Structure):
    _fields_ = [('geometry', Geometry), ('timing', Timing)]


STALL_SECONDS = 300
STALL_EXIT = 75                 # the process code of a core freeze (jobq retries the job once)


def _stall_watch(host):
    """(30 Nov 2026) emulator runs froze at times beside image builds (alive, no CPU, every thread waiting): once per
    host, a daemon thread prints every thread's Python stack to stderr (the job log) when no frame ran for STALL_SECONDS,
    so the next freeze shows whether the wait is in the core's retro_run or in the harness.
    (30 Nov evening) b3e_proofA's dump: the main thread waits inside retro_run (frame 1108, boot), no CPU, no I/O, while the
    game reads the CD; every freeze so far came during CD loading (cdimagecache disabled: the core reads through its own
    thread). When the main thread is inside retro_run at that point, the process exits STALL_EXIT (75): jobq requeues such
    a job once, so a core freeze costs 5 minutes, not 20 and a manual rerun. Outside retro_run (harness work) it only dumps"""
    if getattr(host, '_stall_thread', None): return
    import threading, time, faulthandler

    def watch():
        last, since, said = -1, time.time(), False
        while True:
            time.sleep(30)
            n = getattr(host, '_ran', 0)
            if n != last: last, since, said = n, time.time(), False; continue
            if not said and time.time() - since > STALL_SECONDS:
                print(f'\n# libretro_host: no frame for {STALL_SECONDS} s after frame {n}; the threads:', file=sys.stderr, flush=True)
                faulthandler.dump_traceback(file=sys.stderr, all_threads=True); said = True
                try:                      # also a file of its own: a parent that captures this process's output loses it
                    from paths import WORK                                   # when the job is killed
                    d = os.path.join(WORK, 'jobq', 'stalls'); os.makedirs(d, exist_ok=True)
                    with open(os.path.join(d, f'{time.strftime("%m%d_%H%M%S")}_{os.getpid()}.txt'), 'w') as f:
                        f.write(f'{" ".join(sys.argv)}\nno frame for {STALL_SECONDS} s after frame {n}\n'); f.flush()
                        faulthandler.dump_traceback(file=f, all_threads=True)
                except Exception:
                    pass
                if getattr(host, '_in_run', False) and getattr(host, '_ran', 0) == n:
                    print(f'# libretro_host: STALL inside retro_run (the core): exit {STALL_EXIT}', file=sys.stderr, flush=True)
                    os._exit(STALL_EXIT)
    host._stall_thread = threading.Thread(target=watch, daemon=True, name='stall-watch'); host._stall_thread.start()


class Host:
    def __init__(self, core=os.path.join(TOOLS, 'mednafen_saturn_libretro.dll'),
                 system=os.path.join(TOOLS, 'system'), saves=os.path.join(TOOLS, 'saves'),
                 options=None, verbose=False, audio=False):
        self.lib = C.CDLL(core)
        self.audio = [] if audio else None            # the kept samples (bytes chunks), None: not kept
        self.options = dict(DEFAULT_OPTIONS, **(options or {}))
        if os.environ.get('SF3_CDCACHE') == '1':     # (30 Nov 2026) the image read into memory at load: no CD read thread in
            self.options['beetle_saturn_cdimagecache'] = 'enabled'   # the core (the freezes came during CD reads); opt-in
        self._opt_bufs = {}
        self._system = C.c_char_p(system.encode()); self._saves = C.c_char_p(saves.encode())
        self.pixfmt = 0; self._frame = None; self._pend = None; self._mem = None; self.size = (0, 0); self.buttons = set(); self.buttons2 = set(); self.verbose = verbose
        self.stick = [0, 0]; self.triggers = {}; self.pad = 'digital'   # port 0's analogue state (set_pad('3d'))
        if audio: a1, ab = AUDIO(self._sample), AUDIO_BATCH(self._batch)
        else: a1, ab = AUDIO(lambda l, r: None), AUDIO_BATCH(lambda p, n: n)
        self._cbs = [ENV(self._env), VIDEO(self._video), a1, ab, POLL(lambda: None), INPUT(self._input), LOG(self._log)]
        self._logcb = (C.c_void_p * 1)(C.cast(self._cbs[6], C.c_void_p))
        L = self.lib
        L.retro_set_environment(self._cbs[0]); L.retro_set_video_refresh(self._cbs[1])
        L.retro_set_audio_sample(self._cbs[2]); L.retro_set_audio_sample_batch(self._cbs[3])
        L.retro_set_input_poll(self._cbs[4]); L.retro_set_input_state(self._cbs[5])
        L.retro_init()
        L.retro_serialize_size.restype = C.c_size_t
        L.retro_serialize.restype = C.c_bool; L.retro_unserialize.restype = C.c_bool
        L.retro_load_game.restype = C.c_bool
        # the tracing core's coherent write (9 Nov 2026, POKE_CORE): RAM and both SH-2s' caches; a plain write to
        # work RAM stays invisible to a CPU holding that line (lockstep's frozen seed was ignored at some frames)
        self._poke = getattr(L, 'retro_sf3trace_poke', None)
        if self._poke is not None: self._poke.argtypes = [C.c_uint32, C.c_char_p, C.c_uint32]

    # ---- callbacks ------------------------------------------------------------------------
    def _log(self, level, fmt):
        if self.verbose: print('[core]', fmt.decode('latin1', 'replace').rstrip())

    def _env(self, cmd, data):
        cmd &= 0xFFFF   # strip RETRO_ENVIRONMENT_EXPERIMENTAL
        if cmd == 3:                       # GET_CAN_DUPE
            C.cast(data, C.POINTER(C.c_bool))[0] = True; return True
        if cmd == 9:                       # GET_SYSTEM_DIRECTORY
            C.cast(data, C.POINTER(C.c_char_p))[0] = self._system.value; return True
        if cmd == 31:                      # GET_SAVE_DIRECTORY
            C.cast(data, C.POINTER(C.c_char_p))[0] = self._saves.value; return True
        if cmd == 10:                      # SET_PIXEL_FORMAT
            self.pixfmt = C.cast(data, C.POINTER(C.c_int))[0]; return True
        if cmd == 15:                      # GET_VARIABLE
            v = C.cast(data, C.POINTER(Variable))[0]
            key = v.key.decode()
            if key in self.options:
                buf = self._opt_bufs.setdefault(key, C.c_char_p(self.options[key].encode()))
                C.cast(data, C.POINTER(Variable))[0].value = buf.value
                return True
            return False
        if cmd == 17:                      # GET_VARIABLE_UPDATE
            C.cast(data, C.POINTER(C.c_bool))[0] = False; return True
        if cmd == 27:                      # GET_LOG_INTERFACE
            C.memmove(data, self._logcb, C.sizeof(C.c_void_p)); return True
        if cmd == 51:                      # GET_INPUT_BITMASKS: one input callback a pad and poll (the mask) instead of one a button
            return True                    # (52 Python callbacks a frame before; the core reads the same bits from the mask)
        if cmd == 52:                      # GET_CORE_OPTIONS_VERSION: legacy variables
            C.cast(data, C.POINTER(C.c_uint))[0] = 0; return True
        if cmd == 47:                      # GET_AUDIO_VIDEO_ENABLE: video (1), and audio (2) when it is kept
            C.cast(data, C.POINTER(C.c_int))[0] = 3 if self.audio is not None else 1; return True
        if cmd in (11, 16, 35, 8, 44, 32, 37, 34, 42, 18, 36):   # descriptors, variables, info: accepted
            return True
        return False

    def _video(self, data, w, h, pitch):
        # (28 Nov 2026, emu-speed) the picture is copied out of the core's surface only when somebody reads Host.frame (or
        # before a state load could change the surface): a copy of 0.3-1.3 MB a frame that nobody looks at cost 1% of a run.
        # The surface is the core's own, rewritten only by the next retro_run (or a load), so what a later read copies is
        # what a copy made here would have held
        if not data: return
        self._pend = (data, w, h, pitch)

    def _flush_frame(self):
        p = self._pend
        if p is not None:
            self._pend = None
            self._frame = (C.string_at(p[0], p[3] * p[2]), p[1], p[2], p[3])

    @property
    def frame(self):
        """the last picture the core gave: (bytes, width, height, pitch), or None before the first"""
        if self._pend is not None: self._flush_frame()
        return self._frame

    @frame.setter
    def frame(self, v):
        self._pend = None; self._frame = v

    def _sample(self, left, right):
        self.audio.append(struct.pack('<hh', left, right))

    def _batch(self, data, frames):
        self.audio.append(C.string_at(data, 4 * frames))     # frames of two int16 (little-endian, as WAV has them)
        return frames

    def _input(self, port, device, index, id_):
        if port == 0 and device == 5:     # RETRO_DEVICE_ANALOG (asked only once port 0 is a 3D Control Pad: set_pad('3d'))
            if index == 0: return self.stick[id_ & 1]                        # INDEX_ANALOG_LEFT: X (0), Y (1)
            if index == 2: return self.triggers.get(id_, 0)                  # INDEX_ANALOG_BUTTON: L2 (12), R2 (13)
            return 0
        if port == 0 and device == 1:     # RETRO_DEVICE_JOYPAD
            if id_ == 256: return self._mask(self.buttons)      # RETRO_DEVICE_ID_JOYPAD_MASK (the core asked for bitmasks)
            return 1 if id_ in self.buttons else 0
        if port == 1 and device == 1:     # the second controller (buttons2; 23 Nov 2026, the pad 2 code of Gabriel's room)
            if id_ == 256: return self._mask(self.buttons2)
            return 1 if id_ in self.buttons2 else 0
        return 0

    @staticmethod
    def _mask(buttons):
        m = 0
        for b in buttons: m |= 1 << b
        return m

    # ---- control --------------------------------------------------------------------------
    def load_game(self, path):
        self._flush_frame(); self._mem = None
        # (3 Dec 2026) one kind of slash: the core names the game's backup RAM file from the path after its last '/', so a glob'd
        # 'dir/sub\name.cue' (a job's glob.glob) gave 'sub\name.bkr' and the SYNTHETIC backup RAM a test made was never read
        # (usave us5: SF3GLOBAL and the S1 file missing, the S2 Standalone's boot 240 frames later)
        path = path.replace(chr(92), '/')
        self._game = GameInfo(path.encode(), None, 0, None)
        if not self.lib.retro_load_game(C.byref(self._game)): raise RuntimeError('core refused the game')
        av = AVInfo(); self.lib.retro_get_system_av_info(C.byref(av)); self.fps = av.timing.fps
        self.sample_rate = av.timing.sample_rate

    def set_pad(self, kind='3d'):
        """(4 Dec 2026, fpv2) port 0's controller: 'digital' (the Control Pad, the default: nothing is called, so every script
        that never calls this runs as before) or '3d' (the 3D Control Pad: retro_set_controller_port_device(0,
        RETRO_DEVICE_SS_3D_PAD = SUBCLASS(ANALOG, 0) = 0x105), Beetle's input.cpp; it starts in analogue mode, bit 12 of its
        data; its MODE switch is RetroPad SELECT). Call after load_game. In 3D mode the buttons map as Beetle's
        input_map_3d_pad (RetroPad A -> Saturn B, B -> A, R -> C, L -> Z, X -> Y, Y -> X, START); Saturn L / R are the analogue
        triggers (Host.triggers {12: L2, 13: R2}, 0..0x7FFF; a RetroPad L2 / R2 bit still reads as a full press when the
        trigger's value is 0), the stick Host.stick [x, y] (-0x8000..0x7FFF, y down positive), cleared by analog()"""
        self.lib.retro_set_controller_port_device.argtypes = [C.c_uint, C.c_uint]
        self.lib.retro_set_controller_port_device(0, 0x105 if kind == '3d' else 1)
        self.pad = kind

    def analog(self, x=0, y=0, l2=0, r2=0):
        """port 0's stick (x, y: -0x8000..0x7FFF) and triggers (0..0x7FFF) from now on (a 3D Control Pad: set_pad('3d'))"""
        self.stick = [int(x), int(y)]; self.triggers = {12: int(l2), 13: int(r2)}

    def run(self, frames=1):
        run = self.lib.retro_run
        _stall_watch(self)
        self._in_run = True
        try:
            for _ in range(frames):
                run(); self._ran = getattr(self, '_ran', 0) + 1
        finally:
            self._in_run = False

    def hold(self, button, frames=4, release=4):
        self.buttons = {PAD[b] for b in button.split('+')}
        self.run(frames); self.buttons = set(); self.run(release)

    def state_bytes(self):
        n = self.lib.retro_serialize_size(); buf = C.create_string_buffer(n)
        if not self.lib.retro_serialize(buf, n): raise RuntimeError('serialize failed')
        return buf.raw

    def load_state(self, path_or_bytes):
        d = open(path_or_bytes, 'rb').read() if isinstance(path_or_bytes, str) else path_or_bytes
        if d[:7] == b'RASTATE':
            p = 8
            while p + 8 <= len(d):
                tag, ln = d[p:p + 4], struct.unpack('<I', d[p + 4:p + 8])[0]
                if tag == b'MEM ': d = d[p + 8:p + 8 + ln]; break
                p += 8 + ((ln + 7) & ~7)
        self._flush_frame()                    # the picture of the last frame, before the load can touch the core's surface
        buf = C.create_string_buffer(d, len(d))
        if not self.lib.retro_unserialize(buf, len(d)): raise RuntimeError('unserialize failed')

    def save_state(self, path):
        d = self.state_bytes()
        out = b'RASTATE\x01' + b'MEM ' + struct.pack('<I', len(d)) + d + b'\0' * ((8 - len(d) % 8) % 8) + b'END \0\0\0\0'
        open(path, 'wb').write(out)

    def write_wav(self, path):
        """the sound kept since the start or the last write (Host(audio=True)) as a 16-bit stereo WAV at the core's
        sample rate; the kept samples are then dropped"""
        import wave
        if self.audio is None: raise RuntimeError('the host was made without audio=True')
        with wave.open(path, 'wb') as w:
            w.setnchannels(2); w.setsampwidth(2); w.setframerate(int(round(self.sample_rate)))
            w.writeframes(b''.join(self.audio))
        self.audio = []

    def screenshot(self, path):
        if not self.frame: raise RuntimeError('no frame yet')
        data, w, h, pitch = self.frame
        rows = []
        for y in range(h):
            row = data[y * pitch:y * pitch + (w * (4 if self.pixfmt == 1 else 2))]
            if self.pixfmt == 1:          # XRGB8888 (little-endian B, G, R, X)
                rgb = bytearray(w * 3); rgb[0::3] = row[2::4]; rgb[1::3] = row[1::4]; rgb[2::3] = row[0::4]
            else:                          # RGB565 / 0RGB1555
                px = struct.unpack('<%dH' % w, row); rgb = bytearray()
                for p in px:
                    if self.pixfmt == 2: r, g, b = (p >> 11) << 3, ((p >> 5) & 63) << 2, (p & 31) << 3
                    else: r, g, b = ((p >> 10) & 31) << 3, ((p >> 5) & 31) << 3, (p & 31) << 3
                    rgb += bytes((r, g, b))
            rows.append(b'\0' + bytes(rgb))
        ch = lambda t, d: struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xffffffff)
        open(path, 'wb').write(b'\x89PNG\r\n\x1a\n' + ch(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0))
                               + ch(b'IDAT', zlib.compress(b''.join(rows))) + ch(b'IEND', b''))

    # ---- memory: work RAM-L (0x00200000) and -H (0x06000000), as the core's SYSTEM_RAM block
    # (L at offset 0, H at 0x100000), stored as little-endian 16-bit words -----------------
    def _ram(self):
        L = self.lib
        L.retro_get_memory_data.restype = C.c_void_p; L.retro_get_memory_size.restype = C.c_size_t
        return L.retro_get_memory_data(2)

    def _map(self):
        """(28 Nov 2026, emu-speed) the work RAM block mapped once (its pointer is the core's static array: the same after a
        state load; dropped by load_game): bytes and 16-bit words (little-endian, as the block is stored). Reads then index it
        instead of a string_at, two slice assignments and a slice a call"""
        base = self._ram()
        n = self.lib.retro_get_memory_size(2) or 0x200000
        arr = (C.c_uint8 * n).from_address(base)
        mv = memoryview(arr).cast('B')
        self._mem = (mv, mv.cast('H') if sys.byteorder == 'little' else None, n)
        return self._mem

    @staticmethod
    def _off(addr):
        a = addr & 0x0FFFFFFF
        if 0x06000000 <= a < 0x06100000: return 0x100000 + a - 0x06000000
        if 0x00200000 <= a < 0x00300000: return a - 0x00200000
        raise ValueError(f'{addr:08X} is not work RAM')

    def read(self, addr, n):
        mem = self._mem or self._map()
        mv, o = mem[0], self._off(addr)
        s, e = o & ~1, (o + n + 1) & ~1
        if e > mem[2]:                                # past the block: the old path (string_at beyond it)
            base = self._ram()
            raw = bytearray(C.string_at(base + s, e - s)); raw[0::2], raw[1::2] = raw[1::2], raw[0::2]
            return bytes(raw[o - s:o - s + n])
        if n == 1: return bytes((mv[o ^ 1],))         # the block holds 16-bit little-endian words: byte o is at o ^ 1
        a = array.array('H'); a.frombytes(mv[s:e]); a.byteswap()
        return a.tobytes()[o - s:o - s + n]

    def write(self, addr, data):
        base, o = self._ram(), self._off(addr)
        if self._poke is not None:                   # through the core: the CPUs' caches see it too
            self._poke(addr & 0x0FFFFFFF, bytes(data), len(data)); return
        s, e = o & ~1, (o + len(data) + 1) & ~1
        cur = bytearray(self.read(addr - (o - s), e - s)); cur[o - s:o - s + len(data)] = data
        cur[0::2], cur[1::2] = cur[1::2], cur[0::2]
        C.memmove(base + s, bytes(cur), e - s)

    def r16(self, a):
        mem = self._mem or self._map()
        if not a & 1 and mem[1] is not None:         # a halfword at an even address is the stored word as it is
            o = self._off(a)
            if o + 2 <= mem[2]: return mem[1][o >> 1]
        return int.from_bytes(self.read(a, 2), 'big')

    def r32(self, a):
        mem = self._mem or self._map()
        if not a & 1 and mem[1] is not None:         # two stored words, the first the high half
            o = self._off(a)
            if o + 4 <= mem[2]:
                w = mem[1]; i = o >> 1
                return (w[i] << 16) | w[i + 1]
        return int.from_bytes(self.read(a, 4), 'big')

    def close(self):
        self._flush_frame(); self._mem = None
        self.lib.retro_unload_game(); self.lib.retro_deinit()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('game'); ap.add_argument('--state'); ap.add_argument('--frames', type=int, default=60)
    ap.add_argument('--shot'); ap.add_argument('--save'); ap.add_argument('--press', default='')
    ap.add_argument('--wav', help='write the sound of the run (after the state is loaded) to this WAV')
    ap.add_argument('-v', action='store_true')
    o = ap.parse_args()
    h = Host(verbose=o.v, audio=bool(o.wav))
    h.load_game(o.game)
    if o.state: h.load_state(o.state)
    for step in filter(None, o.press.split(',')):
        b, n = (step.split(':') + ['4'])[:2]
        if b == 'WAIT': h.run(int(n))
        else: h.hold(b, int(n))
    h.run(o.frames)
    if o.shot: h.screenshot(o.shot); print('screenshot', o.shot, h.frame[1], 'x', h.frame[2])
    if o.save: h.save_state(o.save); print('state', o.save)
    if o.wav: h.write_wav(o.wav); print('sound', o.wav)
    h.close()


if __name__ == '__main__':
    main()
