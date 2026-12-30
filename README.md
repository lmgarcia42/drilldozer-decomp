# Drill Dozer (USA) — Matching GBA Decompilation

A clean-slate, subsystem-first matching C decompilation of Game Freak's **Drill Dozer** (USA, `AGB-V49E`, Revision 0).

- **Target ROM:** `baserom.gba` (8,388,608 bytes, **never committed**)
- **SHA-1:** `c1058cc2482b91204100cc8515da99aeb06773f5`
- **CRC-32:** `e60ec183`
- **Compiler:** `pret/agbcc` + `devkitARM` (`arm-none-eabi-*`)
- **Code region:** `0x0800024C` – `0x080FAB1C` (`1,026,256` bytes)

## Build & Verify

1. Place your legally dumped Drill Dozer (USA) ROM at `baserom.gba`.
2. Ensure `tools/agbcc.exe` is built from `pret/agbcc` (and `C:\devkitPro\devkitARM\bin` is installed).
3. Run:
   ```powershell
   python tools/build_rom.py
   ```
   A passing build compiles all active C modules in `config/modules.json`, links them at their exact ROM addresses alongside untouched slices of `baserom.gba`, and asserts:
   ```text
   [OK] MATCH: All 8388608 bytes are 100% identical to baserom.gba!
   ```

## Subsystem Roadmap (Subsystem-First, No Stub Soup)

1. **Cartridge GPIO Rumble Driver** (`src/rumble.c`, `0x080F8DE4–0x080F8FB4`) — Complete 8-function PWM/thermal hardware driver (`GPIO_PORT_DATA` / `GPIO_PORT_DIRECTION` + GBA hardware timer).
2. **Input Polling & Key Repeat** (`0x08002CA8–0x08002D60`) — `REG_KEYINPUT` reader, edge detection, and auto-repeat timers.
3. **IRQ / VBlank / DMA Queue Core** (`0x0800024C–0x08001500`) — Hardware interrupt dispatcher and DMA3 transfer scheduler.
4. **Nintendo `m4a` Sound Engine** (`0x080F5EE0–0x080F86F0`) — Standard GBA MusicPlayer2000 driver.
5. **Player & 3-Gear Drill State Machine** — Jill / Red Dozer movement, gear revving, hitstop, destructible tile collision.
6. **Entities, Bosses & Stages** — Driven by unified RAM structs in `include/`.

## Tools
- `tools/analyze_rom.py` — Verifies ROM hashes, locates hardware landmarks, and generates `config/functions.csv`.
- `tools/build_rom.py` — Compiles C modules with `agbcc`, links `drilldozer.gba`, diffs mismatched modules, and checks full-ROM SHA-1 parity.
- `tools/check_match.py` — Inspects Thumb disassembly ranges or tests a single module.
