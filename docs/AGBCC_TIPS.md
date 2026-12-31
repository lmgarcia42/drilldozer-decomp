# Compact agbcc Matching Tips (Static Reference — Keep Concise for Prompt Cache)

1. **Test compiler flags FIRST (0 LLM tokens):** Run `python tools/test_flags.py <module>` before rewriting C.
   - Default Drill Dozer flags: `-mthumb-interwork -Wimplicit -Wparentheses -O2 -fhex-asm -fprologue-bugfix`
   - Leaf keeps `push {lr}` or different epilogue (`pop {r0}; bx r0`): drop `-fprologue-bugfix` (e.g. `src/rumble.c`).
   - Nintendo libraries (SRAM, audio helpers): often `-O1`.
2. **External Thumb functions:** Always declare in `config/ext_funcs.s` with `.thumb_set Name, 0x08XXXXXX` (never `--defsym` or `symbols.ld` for functions, or GNU ld inserts an ARM veneer).
3. **Register/operand swaps:**
   - `cmp r0, r2` vs `cmp r2, r0`: flip `a == b` to `b == a`.
   - Extra `lsls rX, rX, #24; lsrs rX, rX, #24` on param: widen `u8`/`u16` parameter to `u32` (or `s32`).
   - Register shifted up by 1 across a block: check if `r0` is still live for a later function call!
   - `r0`/`r1` swapped in `cmp x, BIG_CONST`: the short-lived constant is allocated first and takes `r0`. Rewriting temps did not help in `InputReplay_ReadToken`; last resort is `register u32 c asm("r1")`, tagged `// FAKEMATCH`.
4. **Type-based aliasing (`-O2`):** `agbcc` reorders loads/stores across distinct pointer types. Use exact `vu8`/`vu16`/`vu32` for MMIO & shared ISR globals.
5. **Time-box rule:** Max 6 edit/build cycles per stubborn function. If still mismatched, log address + diff summary to `docs/BLOCKERS.md` and move to the next module so token burn stays bounded.
6. **ROM reloads a halfword your build reuses across a loop back-edge:** give the two reads different widths, e.g. assign one to an `s32` local (`(objType = obj->type) == type`), so gcse cannot merge them (`Sub_08011D74`).
7. **A call result compared twice against the same big constant:** if your build compares the second result with the first one's register, reuse one variable for both results (`index = A(); if (index == X) { index = B(); ...`) (`Sub_0801D1A0`).
8. **Loop body blocks laid out in the wrong order around `return i`:** invert the test (`if (a != b) { cleanup; return NONE; } return i;`) (`Sub_0801D2E0`).
9. **ROM reloads a table address inside a loop, yours hoists it (all registers shifted by one):** keep the loop's base values in `s16` locals set in the `for` init and index with `arr[i]` instead of a moving pointer (`Sub_0801D590`).
10. **ROM copies a pointer in the loop preheader and bumps it right after each use:** index with a counter that has its own `++` after each call (`&top[n]`, then `n++`), one counter per pointer. A `break` that turns the loop upside down: use `goto` past the loop (`Sub_0801DA84`).
11. **Only the stack slots of spilled values are permuted:** the order depends on expression hashing; try equivalent address expressions (`OBJ(tile) + 4` instead of `top + 4`) (`Sub_0801DA84`).
