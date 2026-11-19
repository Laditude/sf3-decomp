# Decisions log

The user's decisions and reports, quoted where the project's notes recorded them, with what each changed. Started
19 Nov 2026 with the quotes moved out of `ENGINE_NOTES.md`, which now keeps engine facts only. Other decision records:
`S2_BATTLE_RULES.md` section 8 (battle 69), `BUGS_AND_FIXES.md` and the question sheets.

## 2026

- **26 Oct 2026, report: the game dropping to about 1 fps** after half an hour at 2x. Traced to the emulator session,
  not the game (`tools/README.md`, run notes).
- **3 Nov 2026, report: debug mode's text skip.** With debug mode on, R skips all conversation text and L turns that
  off again; in battles it can crash while animations are processed. Kept in `ENGINE_NOTES.md` (scene files, "Pad")
  as an observation, not yet traced in the code.
- **12 Nov 2026, Ice Prison's freeze.** The user's belief that "the function is forced somewhere" was right: both ways
  into the frozen-feet status pass it unconditionally (`ENGINE_NOTES.md`, "How Ice Prison (Keppyoudo, spell 68)
  freezes feet in S3").
- **12-13 Nov 2026, Freeze on terrain 10 (FIX_FREEZE_FEET).** 12 Nov: "Restore it anyway - terrain 10 is fine for this
  purpose": the option restoring S1's and S2's Freeze case was built. 13 Nov: "we don't associate freeze and terrain
  10 any more, that was a mistake": the option was removed from code, catalog and presets, and the planned tweak Snow
  Freeze replaces it. The research stays in `ENGINE_NOTES.md` ("Spell effects keyed by id"); the option's history is
  in `BUGS_AND_FIXES.md` section 9.
- **16 Nov 2026, the Saraband Prison glitch (FIX_PRISON_GLITCH).** "Overflow to HQ also": the victory slot's merge
  (0x0605F1CC) also sets the flag of each prisoner it gives things back to, so his stash goes to HQ
  (`BUGS_AND_FIXES.md` section 9).
- **19 Nov 2026, publishing `ENGINE_NOTES.md`.** The answers to the review's seven questions:
  1. "call it test saves": the user's first name in "<name>'s saves / states" became "the test saves", in the repo copy
     too.
  2. "yeah that's fine": local and private paths and test file names are replaced in the community copy
     (`tools/docs_public.py`).
  3. "cut anything sf3x related, that's deprecated (and move it to another document for you to reference if
     required)": the SF3X notes moved to `SF3X_REFERENCE.md` (internal, not for publishing); the engine facts they found
     stay.
  4. "described generically, though do we need anything about the patcher? I thought this was our own engine notes":
     the notes keep only what is about the engine; the translated discs' engine changes are named generically, the
     patcher's named patches moved to `SF3X_REFERENCE.md`.
  5. "stay": the quoted game lines stay.
  6. "yes": project-internal material moved out (testing to `decomp/README.md`, tools to `tools/README.md`, packing to
     `BUILDING.md`, option designs to `BUGS_AND_FIXES.md`, compiler notes to `SCENE_COMPILER.md`, run logs to
     `S2_BATTLE_RULES.md` and `tools/README.md`, decisions here).
  7. "yes": the credits to Synival, SF3Tools and SF3Lib stay.
