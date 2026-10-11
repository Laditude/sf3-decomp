"""Drive the headless Mednafen (started by /tmp/claude-0/runmed.sh): load a state into slot 0,
save states, screenshots, keys."""
import subprocess, time, shutil, glob, gzip, os, struct
from medstate import load, State
SLOT = os.environ.get('MEDSLOT', '/root/.mednafen/mcs/game.35c9a3555b252367fecd4eb72239204b.mc0')
ENV = dict(os.environ, DISPLAY=':77')
def win():
    return subprocess.run(['xdotool', 'search', '--class', 'mednafen'], capture_output=True, text=True, env=ENV).stdout.split()[0]
def key(*k, delay=None):
    subprocess.run(['xdotool', 'key', '--window', win()] + (['--delay', str(delay)] if delay else []) + list(k), env=ENV)
def keydown(k): subprocess.run(['xdotool', 'keydown', '--window', win(), k], env=ENV)
def keyup(k): subprocess.run(['xdotool', 'keyup', '--window', win(), k], env=ENV)
def put_state(raw):
    open(SLOT, 'wb').write(gzip.compress(raw, 1)); key('F7'); time.sleep(1.5)
def save(dst):
    m = os.path.getmtime(SLOT) if os.path.exists(SLOT) else 0
    key('F5')
    for _ in range(100):
        time.sleep(0.1)
        if os.path.exists(SLOT) and os.path.getmtime(SLOT) != m:
            time.sleep(0.3); break
    shutil.copy(SLOT, dst); return State(dst)
def shot(dst):
    snaps = '/root/.mednafen/snaps/'
    before = set(glob.glob(snaps + '*.png')); key('F9')
    for _ in range(50):
        time.sleep(0.1)
        new = set(glob.glob(snaps + '*.png')) - before
        if new: time.sleep(0.2); shutil.move(new.pop(), dst); return dst
def raw_state(path):
    """MDFNSVST bytes (no preview) from a Beetle or Mednafen state"""
    d = open(path, 'rb').read()
    if d[:2] == b'\x1f\x8b': d = gzip.decompress(d)
    if d[:7] == b'RASTATE':
        import sys; sys.path.insert(0, os.path.dirname(__file__))
        from conv_state import convert; return convert(path)
    w, h = struct.unpack('<II', d[24:32])
    if w * h:
        d = d[:24] + b'\0' * 8 + d[32 + w * h * 3:]; d = d[:20] + struct.pack('<I', len(d)) + d[24:]
    return d
def poke(raw, writes):
    """writes: {addr: bytes} in work RAM (big-endian data); returns patched state bytes"""
    d = bytearray(raw); p = 32
    while p + 36 <= len(d):
        name = d[p:p + 32].split(b'\0')[0]; ln = struct.unpack('<I', d[p + 32:p + 36])[0]
        if name in (b'MAIN', b'CART_EXTRAM'):
            q = p + 36
            while q < p + 36 + ln:
                nl = d[q]; vn = bytes(d[q + 1:q + 1 + nl]); vs = struct.unpack('<I', d[q + 1 + nl:q + 5 + nl])[0]
                base = {b'WorkRAMH': 0x06000000, b'WorkRAML': 0x00200000, b'LO': 0x02400000, b'HI': 0x02600000}.get(vn)
                if base is not None:
                    o0 = q + 5 + nl
                    for a, b in writes.items():
                        a &= 0x0FFFFFFF
                        if base <= a < base + vs:
                            for i, v in enumerate(b):
                                o = a - base + i; d[o0 + (o ^ 1)] = v
                q += 5 + nl + vs
        p += 36 + ln
    return bytes(d)
