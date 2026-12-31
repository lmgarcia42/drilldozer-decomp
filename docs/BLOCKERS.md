# Active Decompilation Blockers

Functions time-boxed after 6 edit/build attempts. Keep entries concise (address, size, exact diff summary) so a fresh session or hard-function specialist can resolve them quickly.

## `MapBlock_UpdateBroken` (`0x0800896C..0x08008BDC`, 624 B) & `MapBlock_BreakAt` (`0x08008BDC..0x08008DFC`, 544 B)
- **Context:** Sibling functions directly preceding matched `map_break_tiles` (`MapBlock_GetBreakTiles`, `0x08008DFC..0x08009138`, 828 B). Both compile under `-mthumb-interwork -Wimplicit -Wparentheses -O2 -fhex-asm`.
- **What already matches:**
  - `MapBlock_UpdateBroken` `0x0800896C..0x08008A40` (entire 16x16 branch, including `u32 tile = gBlockProps[Sub_08015CCC(layer, pos.x, pos.y + 16)].tile;`).
  - Both functions hit exact byte sizes (`0x270` and `0x220`) when using `u32 tile` + `below0`/`below1`.
- **Remaining diff (identical in both 32x32 branches, `0x08008A42..0x08008A72` and `0x08008C9C..0x08008CCE`):**
  - **ORIG:** After `bl Sub_08015CCC(layer, pos.x, pos.y + 32)`, emits `lsls r0, r0, #24; lsrs r4, r0, #24` (no `adds r4, r0, #0`), then after the second `Sub_08015CCC` emits `lsls r1, r4, #3; adds r1, r1, r5; ...; mov r8, r1` (or `lsrs r7, r1, #16` in `BreakAt`) for `tile0` and `ldr r4, [r0, #0]` for `tile1` (preserving `r5` = `gBlockProps` in `UpdateBroken`, and putting `layer`/`&pos` in `r5`/`r6` instead of `r6`/`r7` in `BreakAt`).
  - **BUILT:** Emits `adds r4, r0, #0; lsls r4, r4, #24; lsrs r4, r4, #24` (+2 B) and reuses `r4` for `tile0` (`lsls r4, r4, #3`) and `r5` for `tile1` (using `u8`/`s32`/`u32` locals).
  - Also in `MapBlock_BreakAt` 16x16 (`0x08008C04`), inline `gBlockProps[Sub_08015CCC(...)].tile` hoists `ldr r4, =gBlockProps` before the call, whereas ORIG loads `ldr r1, =gBlockProps` at `0x08008C1A` after the call.

## `Sub_0800EBDC` (`0x0800EBDC..0x0800EC90`, 180 B)
- **Context:** Single function between matched `engine_0e9e8` (`0x0800E9E8..0x0800EBDC`, 500 B) and `engine_0ec90` (`0x0800EC90..0x0800F07C`, 1,004 B). Computes initial clamped camera position from `gMapTable[map].header` and `pos`. Compiles under `-mthumb-interwork -Wimplicit -Wparentheses -O2 -fhex-asm`.
- **What already matches:** Exact 180-byte size, every load/compare/clamp instruction from `0x0800EBDE..0x0800EBFA` and `0x0800EC06..0x0800EC8E`.
- **Remaining diff (`0x0800EBDC`, `0x0800EBFC..0x0800EC04`, `0x0800EC28`):**
  - **ORIG:** `push {r4, r5, r6, lr}`; `lsrs r6, r0, #16` (`mapHeight` in `r6`); `ldrh r0, [r1, #0]; adds r5, r0, #0; subs r5, #120; strh r5, [r4, #0]`.
  - **BUILT:** `push {r4, r5, lr}`; `lsrs r5, r0, #16` (`mapHeight` in `r5`); `ldrh r0, [r1, #0]; subs r0, #120; strh r0, [r4, #0]` (2 B shorter before constant pool, padded by alignment `nop` at `0x0800EC52`).
  - Needs a natural C pattern that causes `agbcc` to keep `pos->x - 120` in `r5` (copying `r0 -> r5`) and bump `mapHeight` to `r6` without introducing `ldrsh` on `pos->x`.

## `Sub_08076894` (232 B), `Sub_08076DD0` (356 B) & `Sub_080770C0` (772 B)
- **Context:** Left out of `0x0807642C..0x08078004` (W32); everything around them matches. Standard flags. Works in progress are local only, in `build/w32/`.
- **`Sub_08076894`** (`wip_76894.txt`): ORIG keeps two 8-byte vectors on the stack; BUILT keeps them in registers, or uses the wrong registers.
- **`Sub_08076DD0`** (`wip_76dd0.c`): same size; only the two shifts extracting `hit->direction` come a few instructions early.
- **`Sub_080770C0`** (`wip_770c0.c`): stack frame 4 bytes short (one address is not spilled), plus some register choices.

## Six gaps in `0x08090064..0x08095E60` (1,568 B, from W37)
- `Sub_080923CC` (744 B): `r9`/`sl` swapped between `&ENEMY_PHASE(enemy)` and `roomRect.left`.
- `Sub_080927D8` (52 B): extra `adds r1, r0, #0` before `cmp r1, #0`.
- `Sub_08092C88` (184 B): `r5`/`r6` swapped between `enemy` and `&rect`.
- `Sub_08092EDC` (92 B): `r1`/`r3` (`pos = 0`) and `r2`/`r3` (`i` vs `enemy->typeId`) swapped.
- `Sub_08093BA4` (332 B): 4 B too long; `s16 y = Sub_08094304(data)` gets an extra register copy.
- `Sub_08094260` (164 B): `r6`/`r7` swapped between `y` and `&view`.

## `Sub_080A0284` (660 B, from W39) & `Sub_080A4F40` (420 B, from W40)
- **`Sub_080A0284`** (`0x080A0284..0x080A0518`, draws the on-screen part of a tilemap; draft `build/w39/t/A0284_draft.c`): ORIG keeps an early tile X/Y calculation with two dead `lsls`, which agbcc deletes from ours; register allocation differs from there on.
- **`Sub_080A4F40`** (`0x080A4F40..0x080A50E4`; draft `build/w40/sub_080a4f40_draft.c`): ORIG keeps a second copy of the sprite pointer and computes `&menu->icons[i][j]` between the sign extension of `x` and the `+ 8`; only registers and stack slots differ.
