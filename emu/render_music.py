"""Render music ids to WAV files from a built image, for listening (which id is which track).

    python -I render_music.py IMAGE OUT_DIR [--list docs/MUSIC_IDS.csv] [--ids 0x48,0x49,...]
                              [--part K/N] [--max 150]

IMAGE: an image prefix (IMAGE.cue). The image is cold-booted in Beetle with audio on (a new game
reaches S3's opening questionnaire, which waits for input, so nothing else changes the music); each
id is queued through 1ST's music queue (jingles 0x100+ through the effect queue) and recorded at
44.1 kHz stereo. Length from the list (tools/music/music_list.py): a looping song plays to its loop
end plus 2 s (at least 40 s), any other to its end plus 2 s; recording stops early after 4 s of
silence. --part K/N renders every N-th id from the K-th (run N processes side by side). Writes
OUT_DIR/<id> <source>.wav and OUT_DIR/render_K.txt (per id: what played, seconds, peak level)."""
import os, sys, csv, math, wave, struct, argparse, ctypes as C
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import libretro_host as LH

MUSIC_Q, MUSIC_W = 0x06023880, 0x06023874       # 1ST's music queue (8 entries) and its write index
EFFECT_Q, EFFECT_W = 0x060238A0, 0x0602387C     # effect / jingle queue
CURRENT = 0x06023850                            # the music id playing
GROUP, TONE = 0x0602831C, 0x06028314            # loaded music group and tone index


class AudioHost(LH.Host):
    """libretro host with audio enabled and recorded"""
    def __init__(self, *a, **k):
        self.capture, self.pcm = False, []
        super().__init__(*a, **k)
        self._acb = LH.AUDIO_BATCH(self._batch)
        self.lib.retro_set_audio_sample_batch(self._acb)

    def _batch(self, p, n):
        if self.capture: self.pcm.append(C.string_at(p, n * 4))
        return n

    def _env(self, cmd, data):
        if cmd & 0xFFFF == 47:                   # GET_AUDIO_VIDEO_ENABLE: video and audio
            C.cast(data, C.POINTER(C.c_int))[0] = 3; return True
        return super()._env(cmd, data)


def queue(h, q, wix, v):
    wi = h.r32(wix)
    h.write(q + 4 * wi, struct.pack('>I', v)); h.write(wix, struct.pack('>I', (wi + 1) & 7))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('image'); ap.add_argument('out')
    ap.add_argument('--list', default=os.path.join(HERE, '..', 'docs', 'MUSIC_IDS.csv'))
    ap.add_argument('--ids'); ap.add_argument('--part', default='0/1'); ap.add_argument('--max', type=float, default=150)
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    rows = [r for r in csv.DictReader(open(a.list, encoding='utf-8')) if r['seconds']]
    if a.ids: rows = [r for r in rows if int(r['id'], 16) in {int(x, 0) for x in a.ids.split(',')}]
    k, n = map(int, a.part.split('/')); rows = rows[k::n]
    h = AudioHost(); h.load_game(a.image + '.cue')
    for f in range(2400):                        # boot, Start now and then: a new game's questionnaire
        h.buttons = {3} if f > 900 and f % 120 in range(60, 64) else set()
        h.run(1)
    h.buttons = set()
    log = open(os.path.join(a.out, f'render_{k}.txt'), 'w', encoding='utf-8')
    for r in rows:
        mid = int(r['id'], 16); secs = float(r['seconds'])
        if r['loop (s)'] and '-' in r['loop (s)']:
            length = max(40.0, float(r['loop (s)'].split('-')[1]) + 2)
        else: length = max(4.0, secs + 2)
        length = min(length, a.max)
        queue(h, MUSIC_Q, MUSIC_W, 0); h.run(20)                   # stop what plays
        if mid >= 0x100: queue(h, EFFECT_Q, EFFECT_W, mid)
        else: queue(h, MUSIC_Q, MUSIC_W, mid)
        h.pcm, h.capture = [], True
        quiet, frames, peak = 0, 0, 0
        while frames < length * 60:
            h.run(1); frames += 1
            if frames % 30 == 0 and h.pcm:
                tail = h.pcm[-1]
                lvl = max((abs(v) for v in struct.unpack(f'<{len(tail) // 2}h', tail)), default=0)
                peak = max(peak, lvl)
                quiet = quiet + 30 if lvl < 64 else 0
                if frames > 120 and quiet >= 240: break
        h.capture = False
        raw = b''.join(h.pcm)
        name = f"{r['id']} {r['source (file #song)']}".replace('#', 'no').replace(',', '').replace('/', '-')
        w = wave.open(os.path.join(a.out, name + '.wav'), 'wb')
        w.setnchannels(2); w.setsampwidth(2); w.setframerate(44100); w.writeframes(raw); w.close()
        line = (f"{r['id']} {r['source (file #song)']}: current {h.r32(CURRENT):#x}, group {h.r32(GROUP)}, "
                f"tone {h.r32(TONE)}, {len(raw) / 176400:.1f} s, peak {peak}" + (' SILENT' if peak < 64 else ''))
        print(line, flush=True); log.write(line + '\n'); log.flush()
    h.close()


if __name__ == '__main__':
    main()
