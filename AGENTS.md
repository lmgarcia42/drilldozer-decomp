# Agent Guidelines — Drill Dozer Decomp

## Core Rules
1. **100% Byte-Matching Gate:** Every commit must pass `python tools/build_rom.py` with `8388608` identical bytes and SHA-1 `c1058cc2482b91204100cc8515da99aeb06773f5`. Never merge non-matching C into active `config/modules.json` modules.
2. **Subsystem-First (Not Random Stub Soup):** Decompile contiguous translation units belonging to one real subsystem (e.g., `rumble.c`, `input.c`, `dma.c`, `player.c`) and define real, shared structs in `include/` rather than hundreds of conflicting local view structs.
3. **No Copyrighted Assets:** Never commit `baserom.gba`, `drilldozer.gba`, or extracted ROM data.

## agbcc Matching Notes for Drill Dozer (V49E)
- **Default flags:** `-mthumb-interwork -Wimplicit -Wparentheses -O2 -fhex-asm -fprologue-bugfix`
- **Flag exceptions:**
  - Some translation units (including `src/rumble.c` and several leaf functions that retain `push {lr}`) were compiled **without `-fprologue-bugfix`**.
  - Low-level Nintendo libraries (SRAM/Flash save driver `0x080F8964–0x080F8DE4`, parts of `m4a`) were compiled with **`-O1`**.
  - Override per-module flags cleanly in `config/modules.json`.
- **Keep sessions tight:** Focus on one module/subsystem per session, verify with `python tools/check_match.py --module <name>`, and avoid unbounded context bloat.
