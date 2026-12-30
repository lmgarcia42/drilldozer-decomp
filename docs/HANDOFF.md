# Multi-Model Handoff Snapshot (Gemini Neon <-> Claude Opus 5.6)

> **Read this file FIRST on any fresh session or model switch.** Keep it under ~50 lines so prompt-cache overhead stays minimal.

## 1. Project Identity & Hard Gate
- **Repo:** `drilldozer-decomp/` (Clean-slate matching GBA decomp of *Drill Dozer* USA `V49E`)
- **ROM:** `baserom.gba` (local only, `.gitignore`d), `8,388,608` bytes, SHA-1 `c1058cc2482b91204100cc8515da99aeb06773f5`
- **Compiler:** `tools/agbcc.exe` + `C:\devkitPro\devkitARM\bin\arm-none-eabi-*`
- **Hard Verification Gate:** Every change MUST pass `python tools/build_rom.py` (`[OK] MATCH: All 8388608 bytes are 100% identical to baserom.gba!`).

## 2. Multi-Model Orchestration & Failover Protocol
This project runs across **two frontier providers** in T3 Code:
- **Primary Builder / Fast Iteration:** `antigravity` / `gemini-4-neon` (Gemini Neon)
- **Cross-Model Verifier / Hard-Function Specialist / Failover:** `claudeAgent` / `claude-opus-5-6` (Claude Opus 5.6)
- **Bidirectional Failover Rule:**
  - If **Gemini Neon** hits quota/rate limits, **Claude Opus 5.6** takes over the hourly sprint directly by reading this file + `config/queue.json` + `docs/AGBCC_TIPS.md` + `docs/PROGRESS.md`.
  - If **Claude Opus 5.6** hits quota/rate limits, **Gemini Neon** takes over identically.
- **Cross-Model Validation Rule:** After landing new matched subsystem(s), delegate a concise independent verification/review task to the *other* model (Opus 5.6 when Neon builds, or Neon when Opus builds) to:
  1. Re-run `python tools/build_rom.py` and verify 100% byte-identical SHA-1.
  2. Audit struct cleanliness (no stub soup / conflicting view structs), `config/ext_funcs.s` `.thumb_set` hygiene, and `.gitignore` safety.
  3. Catch any missed compiler-flag optimizations or edge cases.

## 3. Token & Cache Optimization Rules
1. **Fresh session per hourly sprint** (`freshSession: true`) — never accumulate multi-hour 150K+ context threads.
2. **Read minimally:** Only load `docs/HANDOFF.md`, `config/queue.json`, `docs/AGBCC_TIPS.md`, relevant `include/*.h`, and the single target ASM slice (`python tools/check_match.py --asm START END`).
3. **Zero-token local flag sweep FIRST:** Run `python tools/test_flags.py <module>` before rewriting C to find the right `agbcc` flag flavor.
4. **Strict time-box:** Max **6 edit/compile attempts** per stubborn function. If still mismatched, log address + diff into `docs/BLOCKERS.md` and advance to the next function/module.

## 4. Exact 3-Command Sprint Loop
```powershell
python tools/check_match.py --asm <START> <END>   # Inspect target Thumb asm
python tools/test_flags.py <module>               # Zero-token agbcc flag sweep
python tools/build_rom.py                         # Full 8MB SHA-1 gate + updates docs/PROGRESS.md
```

## 5. Current State & Next Up
- **Progress:** `606,352 / 1,026,256` bytes (`59.084%`) across 162 modules (`docs/PROGRESS.md` is authoritative).
- **Claude Code is driving** (since 14:15 EST 2026-12-30), alone: **Gemini Neon is out of quota until about 2027-01-05**, so do not delegate builds or reviews to it before then. **No Sonnet/Haiku workers** (trialled, less efficient); use Opus 5.6 at `medium`. Parallel workers own the four gaps left in `0x08083EA0..0x0808A790` (`build/w35`, Opus 5.6: `08086050..080862E0`, `0808738C..080880B0`, `0808810C..08088390`, `080894DC..0808A790`), `0x0809BF10..0x080A1EE8` (`build/w39`, Opus 5.6), `0x080A1EE8..0x080A7E34` (`build/w40`, Opus 5.6), `0x080A7E34..0x080ADDF8` (`build/w41`, Opus 5.6); w32, w33, w36, w37 and w38 are merged. Do NOT touch their uncommitted `src/engine_8*`..`engine_a*` files from the hourly sprint. Usage: `python build/usage.py`.
- **Hourly sprint next:** `engine_1d940` (`0x0801D940..0x0801E004`, 1,732 B; same shape as `engine_1d460`), then the other gaps in `config/queue.json`. `python build/hs_diff.py <module> [ADDR4...]` (local helper) diffs one module per function without linking.
- **Next parallel block:** `0x080ADDF8+` (worker rules: `build/WORKER_RULES.md`). Merge finished sandboxes with `python build/merge_w.py w26` (local helper), then run the full gate.
- **Active Blockers:** `map_break_blocks` (`0x0800896C..0x08008DFC`, 2 funcs, 1,168 B) and `Sub_0800EBDC` (`0x0800EBDC..0x0800EC90`, 1 func, 180 B — `r5`/`r6` regalloc diff), `Sub_08076894`, `Sub_08076DD0`, `Sub_080770C0`, `0x0807BA04..0x0807BAD4` and six gaps in `0x080923CC..0x08094304`; see `docs/BLOCKERS.md`. Find non-natural matches with `grep -rn FAKEMATCH src`.
- **Struct cleanup owed:** `BossWork60144` (full layout in `engine_5e420.h`, reduced in `engine_60144.h`); `StoryEvent` (`engine_64c70.h`) = `Unk66104` (`engine_66104.h`). `BossPartWork` is defined differently in `engine_910a4.h` and `engine_88390.h`.
- **After a match:** set the module `"done"` and the following one `"next"` in `config/queue.json`, and tick `docs/ROADMAP.md`. If ranges disagree, `queue.json` wins; its queued ranges are estimates, so confirm with `--asm`.
- **Adding a module:** add `name/src/start/end` (plus optional `rodata_start/rodata_end` for split `.rodata` and `cflags` if non-default) to `config/modules.json`; external callees go in `config/ext_funcs.s`.
- **Zero-mutation flag test:** `tools/test_flags.py` writes a temporary `build/_test_flags_modules.json` and passes `--config` to `build_rom.py`, leaving `config/modules.json` untouched.
- **Local-only files (gitignored):** `baserom.gba`, `tools/agbcc.exe`, `tools/agbcc/`. A fresh clone or worktree lacks them: copy them over, or rebuild agbcc with `tools/build_agbcc.bat`.
- **Git:** `main` tracks `origin/main` (`lmgarcia42/drilldozer-decomp`). Check `git status` and commit every verified green match by explicit file path.
