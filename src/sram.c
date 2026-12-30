#include "sram.h"

const char gSramLibVersion[] = "SRAM_V113";

static void ReadSram_Core(vu8 *src, u8 *dest, u32 size)
{
    while (--size != -1)
        *dest++ = *src++;
}

void ReadSram(const u8 *src, u8 *dest, u32 size)
{
    u16 readSram_Work[0x40];
    u16 *funcSrc;
    u16 *funcDest;
    u16 codeSize;
    void (*readSram_Core)(vu8 *, u8 *, u32);

    REG_WAITCNT = (REG_WAITCNT & ~3) | 3;

    funcSrc = (u16 *)ReadSram_Core;
    funcSrc = (u16 *)((s32)funcSrc & ~1);
    funcDest = readSram_Work;
    codeSize = ((u32)ReadSram - (u32)ReadSram_Core) / 2;

    while (codeSize != 0)
    {
        *funcDest++ = *funcSrc++;
        codeSize--;
    }

    readSram_Core = (void (*)(vu8 *, u8 *, u32))((s32)readSram_Work + 1);
    readSram_Core((vu8 *)src, dest, size);
}

void WriteSram(const u8 *src, u8 *dest, u32 size)
{
    REG_WAITCNT = (REG_WAITCNT & ~3) | 3;

    while (--size != -1)
        *dest++ = *src++;
}

static u32 VerifySram_Core(const u8 *src, u8 *tgt, u32 size)
{
    while (--size != -1)
    {
        if (*tgt++ != *src++)
            return (u32)(tgt - 1);
    }

    return 0;
}

u32 VerifySram(const u8 *src, u8 *tgt, u32 size)
{
    u16 verifySram_Work[0x60];
    u16 *funcSrc;
    u16 *funcDest;
    u16 codeSize;
    u32 (*verifySram_Core)(const u8 *, u8 *, u32);

    REG_WAITCNT = (REG_WAITCNT & ~3) | 3;

    funcSrc = (u16 *)VerifySram_Core;
    funcSrc = (u16 *)((s32)funcSrc & ~1);
    funcDest = verifySram_Work;
    codeSize = ((u32)VerifySram - (u32)VerifySram_Core) / 2;

    while (codeSize != 0)
    {
        *funcDest++ = *funcSrc++;
        codeSize--;
    }

    verifySram_Core = (u32 (*)(const u8 *, u8 *, u32))((s32)verifySram_Work + 1);
    return verifySram_Core(src, tgt, size);
}

u32 WriteSramEx(const u8 *src, u8 *dest, u32 size)
{
    u8 retry;
    u32 errorAddr;

    for (retry = 0; retry < SRAM_RETRY_MAX; retry++)
    {
        WriteSram(src, dest, size);
        errorAddr = VerifySram(src, dest, size);
        if (errorAddr == 0)
            break;
    }

    return errorAddr;
}
