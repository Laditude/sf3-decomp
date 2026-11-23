# Engineering log

Development choices made without the user (the user's decisions are in `DECISIONS.md`): what was chosen, why, and the
commit. Newest first. Agents add an entry for any choice another developer would need to know about.

- **23 Nov 2026, job queue slots:** image builds take 9 of the runner's 13 slots instead of 13: at 13 they blocked every
  test while using about 22% of the 16 CPUs; one build at a time still (they share folders), tests beside it, the 80% CPU
  target still governs. Rules: `Work/runs/agent_rules_2026-11-23.md`.
- **23 Nov 2026, X039 allocation table:** every placement in X039's free tail goes through `tools/decomp/x039_map.json`
  (`x039_map.py check`, in the nightly's build_tools_test); the continuation record's home 0x060C6D4C-0x060C7390
  (dfb2d3e). X039 is Sega's PCM library (the voice player); four read-only tables (464 B) inside its tail stay put.
- **23 Nov 2026, layer relaxation on by default** (1488cd7): -352 bytes; `BANKS_LAYER_RELAX=0` turns it off.
- **23 Nov 2026, linker relaxation in relinked builds** (06de735): about 11.5 KB; `sh_noalign.py` guards two GNU ld SH
  bugs (load alignment swapping instructions, `braf` switch tables); functions with a `braf` keep their calls unrelaxed.
- **23 Nov 2026, AI stack parity method:** where the original reads unwritten stack, the C reproduces the original's frame
  layout and call depth (`__builtin_dwarf_cfa()` offsets, STACK_DOWN / STACK_DOWN_IN / STACK_AT) instead of writing
  stand-in values (ec409f3, daf23eb). Interrupt-written stale words count as within real-hardware timing.
- **23 Nov 2026, lockstep timing spread** (8d1a747..b85755e): a difference counts as timing when a perturbed original run
  reproduces it (rules a-c in emu/lockstep.py); the nightly runs `--spread 8`.
- **23 Nov 2026, worktrees for agents:** parallel agents work in `Work/tmp/<name>/wt` branches and fast-forward main when
  proven; set `SF3_WORK` to the real Work folder in a worktree (else tools use a stray `Work/tmp/Work`).
