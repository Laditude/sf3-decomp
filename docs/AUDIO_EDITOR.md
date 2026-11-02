# The audio editor

A page of the local editor (`python tools/editor/server.py`, then **Audio** in the top bar, or
`http://localhost:8723/audio`) for the music of SF3 Scenario 3 and Shining the Holy Ark. It reads the
player's discs: `GS-9203_V1.001.bin` and `Shining the Holy Ark (USA).bin` next to the other images. No game data goes into
the repository. A song you make is saved as a recipe (`music/<name>.json`): its source song and your edits. The
build makes the song's files from your discs.

## What it does

- **Browse.** Pick a disc tab, then a file. A sequence bank (SEQ, or a Holy Ark MDT) lists its songs with length,
  loop and instrument count. A tone bank (TON) lists its voices. S3's banks show which music group uses them.
  SOUND.DAT is split into its parts: the effects' tone bank 1, the effects' SEQ bank 0, the jingles' bank 1 and the
  resident songs' bank 2.
- **The song.** A piano roll shows every note, one colour per instrument, with bars and beats. The loop is the green
  band, between the L marker (start) and the E marker (where the music jumps back). The table below the roll lists
  each instrument as a (bank, program) pair: its channels, key range, note count and the voice it plays.
- **Hear it.**
  - **Preview** (or the space bar) plays the song in the browser at once from the real samples, loops included.
    Pitch, sample loops, panning and velocity are right. The envelopes are approximated and the delay effect is
    left out.
  - **Exact render** plays the song through the game's own sound driver in the emulator and gives you the
    recording, in about ten seconds.
  - Mute ticks silence an instrument in the preview.
- **Swap an instrument.** **Swap…** opens every voice of either disc. Use ▶ to hear a voice at the instrument's
  middle key, then **Use** to take it. **Back to the original** undoes the swap.
- **Loops.**
  - **Song loop:** drag the L and E markers, or type ticks. Moves snap to the beat, the bar or the tick. A click on
    the ruler moves the nearer marker; the **loop** box takes the loop away. **Original loop** goes back to the
    song's own.
  - **Sample loops:** click an instrument's **Voice**, pick a layer, then set the loop mode (off, forward, reverse,
    back and forth) and its start and end. Use the numbers or click on the waveform. The buttons under it play the
    voice at those keys.
- **Save as new song…** asks for a name and writes `music/<name>.json`. The song gets the next free music id from
  0x80; scenes use that id like any other music id. A saved song opens again from **Your songs**.
- **Sizes.** The head line shows the built song against the game's limits: SEQ up to 24,576 bytes and its own
  tone bank up to 47,104.

## How a song is built (`tools/music/soundlib.py`)

- **Voices.**
  - Voices of S3's SOUND.TON (tone bank 0, the 16 every song shares) stay resident.
  - Every other voice the song plays goes into the song's own tone bank, the group TON at tone bank 2. That
    includes voices of a group TON, the effects' bank, and Holy Ark's banks, and SOUND.TON voices whose sample loop
    you changed. Only the layers the song's keys reach are copied.
  - Bank selects and program changes are rewritten to match.
  - Each tone bank file has its own mixer, velocity, PEG and PLFO tables. The new bank carries every source file's
    tables, and the layers' table numbers (bytes 0x1D-0x1F) move with them.
  - Samples stay as they are while the bank fits. Otherwise they become 8-bit, and then the largest go to half
    rate (one octave up in the layer's base note) until it fits. Loops under 400 samples keep their rate.
- **The song** is edited in its own byte stream where it can be: references kept, markers moved, the step bytes
  split or joined. When an edit would fall inside a block a reference replays, the song is written out flat. A
  few long songs (C31, C33, STAFF #3) are then too large, and the editor says so.
- **The build** (`tools/build_unified.py`, music step):
  - `tools/music/custom.py` adds every recipe to the music block after Holy Ark's songs (ids 0x48-0x77, when
    that disc is there).
  - Ids in between get silent filler entries.
  - The step runs again whenever a recipe is newer than its output.

## The sound data, measured on the driver (2 Nov 2026)

The quick renders (`emu/quick_render.py`) write a song and a tone bank into a save state's sound RAM and queue the
loaded group's id. A key-on trace of the SCSP slot registers, frame by frame, gives exact note timing. The tests
used S3's state 13: group 6 loaded, tone bank 2 registered.

- **Note** (5 bytes: status, key, velocity, gate, step):
  - Status bit 6 adds 0x100 to the gate. The low nibble is the channel.
  - 0x88 before a note adds 0x200 to its gate, 0x89 adds 0x800, and they repeat: two 0x88 add 0x400. 0x8A-0x8F
    would follow as 0x200 x 4^n (not seen in the data).
  - None of them adds time.
- **Loop:** the music between the first and the second 0x82 repeats; what follows the second never plays.
- **Tempo map:** each event's tempo holds for its ticks, and the next event starts after them. The header's fourth
  word names the tempo event the loop resumes with, the one that starts where the loop does. `seq.timing()` used to
  read each event as starting after its own ticks. Lengths in `docs/MUSIC_IDS.csv` changed for songs whose tempo
  changes (ENDING 226.6 s -> 231.5 s).
  - The check, from key-on traces: PIANOL's loop (its tempo changes) lasts 57.9 s. That is 2.3% over this reading's
    56.6 s and 4.5% under the old reading's 60.6 s. MELLOSTR #1 (one tempo) lasts 52.9 s against 52.02, so the
    driver runs about 1.7-2.3% slow at these tempos, which fits this reading.
- **A bank select** comes right before each program change in every song on both discs. The editor's spacer, used
  when a step needs more than 255 ticks, repeats channel 0's current bank select, which changes nothing however the
  driver applies it.
