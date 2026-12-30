#ifndef GUARD_SRAM_H
#define GUARD_SRAM_H

#include "global.h"

#define SRAM_RETRY_MAX 3

void ReadSram(const u8 *src, u8 *dest, u32 size);
void WriteSram(const u8 *src, u8 *dest, u32 size);
u32 VerifySram(const u8 *src, u8 *tgt, u32 size);
u32 WriteSramEx(const u8 *src, u8 *dest, u32 size);

#endif // GUARD_SRAM_H
