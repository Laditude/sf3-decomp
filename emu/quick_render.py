"""Exact renders of a song without building a disc: the song (a SEQ bank) and its tone bank written into a save
state's sound RAM, then played by the game's own sound driver in Beetle and recorded.

    python -I quick_render.py SEQ_BANK OUT.wav [--ton TON] [--song N] [--seconds 30] [--state STATE]

    from quick_render import render
    pcm = render(seq_bank, ton=None, seconds=30)      # 44.1 kHz stereo, 16-bit little-endian

The state (the owner's plain S3 state 13 by default: a town with music group 6 loaded, its tone bank 2 registered)
gets the bank at SEQ bank 3 (0x25A6A800, 24,576 bytes) and the tone bank at tone bank 2 (0x25A70800, 47,104
bytes; left as it is without --ton). The music id of the loaded group whose song the bank's slot holds is queued
through 1ST's music queue; the group being loaded, 1ST's pump starts that song at once (docs/MUSIC_AUDIT.md 1.1),
so the driver plays the written data. Songs may use tone bank 0 (SOUND.TON, resident) and bank 2."""
import os, sys, struct, wave, argparse
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import state_patch
from render_music import AudioHost, queue, MUSIC_Q, MUSIC_W

STATE = 'E:/RetroArch-Win64/states/Beetle Saturn/GS-9203_V1.001.state13'
CUE = 'P:/Projects/Modding - SF3 Project/SF3Sync/GS-9203_V1.001.cue'
SEQ3, SEQ3_MAX = 0x25A6A800, 0x6000            # sound RAM areas (SOUND.ENV's area map)
TON2, TON2_MAX = 0x25A70800, 0xB800
GROUP, TONE, CURRENT = 0x0602831C, 0x06028314, 0x06023850
IDMAP = 0x06021680                             # 1ST: per group (-1 ends) its {id, song} pairs (-1 ends)

_host = None


def host():
    global _host
    if _host is None:
        _host = AudioHost(core='P:/sf3-toolchain/beetle-saturn/mednafen_saturn_libretro.dll',
                          options={'beetle_saturn_cart': 'Extended RAM (4MB)'})
        _host.load_game(CUE)
    return _host


def group_song(blob):
    """(music id, song slot) of the state's loaded group (its first entry in 1ST's id map)"""
    rd = lambda a, n: state_patch.read(blob, a, n)
    g = struct.unpack('>i', rd(GROUP, 4))[0]
    p = IDMAP
    while True:
        gg = struct.unpack('>h', rd(p, 2))[0]; p += 2
        if gg == -1: raise SystemExit(f'group {g} not in the id map')
        first = struct.unpack('>hh', rd(p, 4))
        if gg == g and first[0] != -1: return first[0], first[1]
        while struct.unpack('>h', rd(p, 2))[0] != -1: p += 4
        p += 2


def bank_for(song_bytes, slot):
    """a SEQ bank whose slots 0..slot all hold the one song"""
    n = slot + 1
    head = struct.pack('>H', n) + struct.pack('>I', 2 + 4 * n) * n
    return head + song_bytes


def render(seq_bank, ton=None, seconds=30.0, song=0, state=STATE):
    """the bank's song `song`, played from the state for `seconds`: raw PCM (44.1 kHz stereo s16le)"""
    blob = state_patch.load_blob(state)
    mid, slot = group_song(blob)
    n = struct.unpack_from('>H', seq_bank, 0)[0]
    so = struct.unpack_from('>I', seq_bank, 2 + 4 * song)[0]
    ends = sorted(struct.unpack_from('>I', seq_bank, 2 + 4 * i)[0] for i in range(n)) + [len(seq_bank)]
    body = seq_bank[so:min(e for e in ends if e > so)]
    bank = bank_for(body, slot)
    if len(bank) > SEQ3_MAX: raise ValueError(f'SEQ {len(bank)} bytes > {SEQ3_MAX}')
    if ton is not None and len(ton) > TON2_MAX: raise ValueError(f'TON {len(ton)} bytes > {TON2_MAX}')
    writes = [(SEQ3, bank + bytes(SEQ3_MAX - len(bank))), (CURRENT, struct.pack('>ii', -1, -1))]
    if ton is not None: writes.append((TON2, ton + bytes(TON2_MAX - len(ton))))
    blob = state_patch.patch(blob, writes)
    h = host()
    h.load_state(blob)
    queue(h, MUSIC_Q, MUSIC_W, 0); h.run(20)                       # the state's music stopped first
    queue(h, MUSIC_Q, MUSIC_W, mid)
    h.pcm, h.capture = [], True
    h.run(int(seconds * 60))
    h.capture = False
    return b''.join(h.pcm)


def write_wav(path, pcm):
    w = wave.open(path, 'wb')
    w.setnchannels(2); w.setsampwidth(2); w.setframerate(44100); w.writeframes(pcm); w.close()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('seq'); ap.add_argument('out'); ap.add_argument('--ton'); ap.add_argument('--song', type=int, default=0)
    ap.add_argument('--seconds', type=float, default=30); ap.add_argument('--state', default=STATE)
    a = ap.parse_args()
    pcm = render(open(a.seq, 'rb').read(), open(a.ton, 'rb').read() if a.ton else None, a.seconds, a.song, a.state)
    write_wav(a.out, pcm)
    print(a.out, f'{len(pcm) / 176400:.1f} s')


if __name__ == '__main__':
    main()
