# CLAUDE.md — Drill Dozer (USA, V49E) Matching Decompilation

Before doing any work in this repository, read:
1. `docs/HANDOFF.md` (multi-model handoff protocol for Claude Opus 5.6 <-> Gemini Neon, exact build/test commands, token/cache rules)
2. `docs/AGBCC_TIPS.md` (compact `agbcc` matching rules)
3. `config/queue.json` (ordered subsystem queue — pick the next contiguous subsystem, never random tiny stubs)

Hard rule: Every change to `src/`, `include/`, or `config/` MUST pass `python tools/build_rom.py` with `8,388,608` identical bytes and SHA-1 `c1058cc2482b91204100cc8515da99aeb06773f5`. Never commit `baserom.gba` or `drilldozer.gba`.
