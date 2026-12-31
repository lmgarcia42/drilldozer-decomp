# Drill Dozer (USA, V49E) — Subsystem-First Decomp Roadmap

This project deliberately avoids the pitfalls of previous AI-only GBA decomps:
1. **No stub soup:** We decompile **contiguous translation units by subsystem** with canonical shared structs in `include/`, never isolated `func_ADDR.c` files with conflicting partial structs.
2. **Verified boundaries first:** Every target range is inspected with `tools/check_match.py --asm` before writing C.
3. **Zero-token local checks:** Compiler-flag variants (`-fprologue-bugfix`, no-flag, `-O1`, `-mno-thumb-interwork`) are tested locally via `tools/test_flags.py` before retrying C rewrites.
4. **Cache-optimal fresh sprints:** Hourly runs start in a **fresh session** (`freshSession: true`), read only `config/queue.json`, `docs/AGBCC_TIPS.md`, `include/*.h`, and the current target's ASM slice, and time-box stubborn functions (max 6 attempts before logging to `docs/BLOCKERS.md`).

## Milestone Path

### Milestone 1 — Hardware & Engine Core (~0x0800024C–0x08003500 & ~0x080F5EE0–0x080F8FB4)
- [x] `rumble` (`0x080F8DE4–0x080F8FB4`, 464 B) — Cartridge GPIO rumble + thermal PWM driver
- [x] `oam` + `input` (`0x08002AB8–0x08002E98`, 992 B + 16 B `.rodata`) — OAM buffer/affine matrix manager + complete `REG_KEYINPUT` polling, edge/repeat, replay hooks & key-ID decoder
- [x] `input_replay` (`0x080C1F44–0x080C204C`, 264 B) — RLE demo/attract-mode input stream decoder
- [x] `main_core` (`0x0800024C–0x08000508`, 700 B) — `AgbMain`, VBlank frame sync, IRQ init & callbacks
- [x] `irq_dma` (`0x08000508–0x080010F8`, 3,056 B + 4 B `.rodata`) — IRQ handlers, task pool, BG config & display register sync
- [x] `dma_heap` (`0x080010F8–0x08002AB8`, 6,592 B) — DMA3 transfer queue & heap allocator
- [x] `math_rng` (`0x080050F4–0x08005610`, 1,308 B) — Sin/Cos, RNG, CRC16, DMA0 & Sprite alloc core
- [x] `sprite_core` + `map_layer` (`0x08005610–0x08006BF4`, `0x08006C48–0x0800896C`, 13,064 B) — Sprite engine & BG map layer renderer
- [x] `map_break_tiles` + `map_table_tilemap` (`0x08008DFC–0x0800969C`, 2,208 B) — Breakable-block damage-stage metatile lookup, special linked-layer blocks, map/parallax table accessors & clipped tilemap edge updater
- [x] `game_init` + `game_state` + `engine_0c428` + `engine_0e508` + `engine_0e9e8` + `engine_0ec90` (`0x0800969C–0x0800EBDC`, `0x0800EC90–0x0800F07C`, 22,828 B) — Map/task/game startup helpers, core `GameState` machine, room engine, door/warp resolution & breakable-block dispatch
- [x] `engine_0f07c` + `engine_11338` + `engine_11704` + `engine_11ba8` (`0x0800F07C–0x08012008`, 12,172 B) — Block collisions, line probes, screen shake, player lifecycle, camera scroll clamping & player/room accessors/SFX helpers
- [x] `engine_1cf78` (`0x0801CF78–0x0801D174`, 508 B) — Flying enemy shot, use trigger & default enemy callbacks
- [x] `engine_1d174` (`0x0801D174–0x0801D460`, 748 B) — Drilled-block list & breakable-block lookup
- [x] `engine_1d460` (`0x0801D460–0x0801D940`, 1,248 B) — Hit point gauge of enemies, objects & blocks
- [x] `engine_1d940` (`0x0801D940–0x0801E004`, 1,732 B) — Energy bar & energy tank HUD
- [x] `engine_21b98` (`0x08021B98–0x08022050`, 1,208 B) — Defeat cutscene & continue prompt
- [x] `engine_5d46c` + `engine_5e420` (`0x0805D46C–0x08060144`, 11,480 B) — Flash effects, room doors & walking gun boss
- [x] `engine_622ec` + `engine_6412c` + `engine_64c70` (`0x080622EC–0x08066104`, 15,896 B) — Dialog commands & story events
- [x] `charge_fx` + `gbp_rumble` + `rumble_mgr` (`0x080C204C–0x080C376C`, 5,920 B + 400 B `.rodata`) — Charge FX, Game Boy Player serial rumble & 3-gear drill haptic manager
- [x] `agb_flash` + `sram_lib` (`0x080F8750–0x080F8DE4`, 1,684 B + 140 B `.rodata`) — Nintendo AGB Flash & SRAM libraries (`-O1`, 21 funcs, 0 FAKEMATCH)
- [x] `m4a_audio` (`0x080F6E60–0x080F86F0`, 6,288 B via `old_agbcc`) — Nintendo MusicPlayer2000 C layer

### Milestone 2 — Gameplay Core (Jill & the Red Dozer)
- Trace callers of `rumble_mgr` (`0x080C3200+`) to locate **Jill's 3-gear drill controller**, movement physics, hitstop, and destructible tile collision.
- Define canonical `struct Player`, `struct Entity`, `struct Stage`, `struct Camera` in `include/` before mass-matching entities.

### Milestone 3 — Entities, Bosses, Stages & Full Shiftability
- Group entity/boss state machines by subsystem, match cleanly using canonical structs, and split compressed ROM assets out of `baserom.gba`.
