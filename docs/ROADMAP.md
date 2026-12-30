# Drill Dozer (USA, V49E) — Subsystem-First Decomp Roadmap

This project deliberately avoids the pitfalls of previous AI-only GBA decomps:
1. **No stub soup:** We decompile **contiguous translation units by subsystem** with canonical shared structs in `include/`, never isolated `func_ADDR.c` files with conflicting partial structs.
2. **Verified boundaries first:** Every target range is inspected with `tools/check_match.py --asm` before writing C.
3. **Zero-token local checks:** Compiler-flag variants (`-fprologue-bugfix`, no-flag, `-O1`, `-mno-thumb-interwork`) are tested locally via `tools/test_flags.py` before retrying C rewrites.
4. **Cache-optimal fresh sprints:** Hourly runs start in a **fresh session** (`freshSession: true`), read only `config/queue.json`, `docs/AGBCC_TIPS.md`, `include/*.h`, and the current target's ASM slice, and time-box stubborn functions (max 6 attempts before logging to `docs/BLOCKERS.md`).

## Milestone Path

### Milestone 1 — Hardware & Engine Core (~0x0800024C–0x08003500 & ~0x080F5EE0–0x080F8FB4)
- [x] `rumble` (`0x080F8DE4–0x080F8FB4`, 464 B) — Cartridge GPIO rumble + thermal PWM driver
- [x] `input` (`0x08002C80–0x08002DA0`, 288 B) — `REG_KEYINPUT` polling, edge/repeat, replay hooks
- [x] `input_replay` (`0x080C1F44–0x080C204C`, 264 B) — RLE demo/attract-mode input stream decoder
- [x] `main_core` (`0x0800024C–0x08000508`, 700 B) — `AgbMain`, VBlank frame sync, IRQ init & callbacks
- [ ] `dma_gfx` (`0x08000700–0x08001500`) — DMA3 transfer queue & display register sync
- [x] `rumble_mgr` (`0x080C31FC–0x080C376C`, 1,392 B) — High-level rumble pattern & 3-gear drill haptic manager (10 funcs, 100% natural C)
- [x] `agb_flash` + `sram_lib` (`0x080F8750–0x080F8DE4`, 1,684 B + 140 B `.rodata`) — Nintendo AGB Flash & SRAM libraries (`-O1`, 21 funcs, 0 FAKEMATCH)
- [ ] `m4a_audio` (`0x080F6E60–0x080F86F0`) — Nintendo MusicPlayer2000 C layer

### Milestone 2 — Gameplay Core (Jill & the Red Dozer)
- Trace callers of `rumble_mgr` (`0x080C3200+`) to locate **Jill's 3-gear drill controller**, movement physics, hitstop, and destructible tile collision.
- Define canonical `struct Player`, `struct Entity`, `struct Stage`, `struct Camera` in `include/` before mass-matching entities.

### Milestone 3 — Entities, Bosses, Stages & Full Shiftability
- Group entity/boss state machines by subsystem, match cleanly using canonical structs, and split compressed ROM assets out of `baserom.gba`.
