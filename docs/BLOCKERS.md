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
