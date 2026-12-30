#include "agb_flash.h"

void SwitchFlashBank(u8 bankNum)
{
    FLASH_WRITE(0x5555, 0xAA);
    FLASH_WRITE(0x2AAA, 0x55);
    FLASH_WRITE(0x5555, 0xB0);
    FLASH_WRITE(0x0000, bankNum);
}

u16 ReadFlashId(void)
{
    u16 flashId;
    u16 readFlash1Buffer[0x20];
    u8 (*readFlash1)(vu8 *);
    vu16 delay;

    SetReadFlash1(readFlash1Buffer);
    readFlash1 = (u8 (*)(vu8 *))((s32)readFlash1Buffer + 1);

    FLASH_WRITE(0x5555, 0xAA);
    FLASH_WRITE(0x2AAA, 0x55);
    FLASH_WRITE(0x5555, 0x90);

    for (delay = 20000; delay != 0; delay--)
        ;

    flashId = readFlash1(FLASH_BASE + 1) << 8;
    flashId |= readFlash1(FLASH_BASE);

    FLASH_WRITE(0x5555, 0xAA);
    FLASH_WRITE(0x2AAA, 0x55);
    FLASH_WRITE(0x5555, 0xF0);
    FLASH_WRITE(0x5555, 0xF0);

    for (delay = 20000; delay != 0; delay--)
        ;

    return flashId;
}

static void FlashTimerIntr(void)
{
    if (gFlashTimerCount != 0 && --gFlashTimerCount == 0)
        gFlashTimeoutFlag = 1;
}

u16 SetFlashTimerIntr(u8 timerNum, void (**intrFunc)(void))
{
    if (timerNum >= 4)
        return 1;

    gFlashTimerNum = timerNum;
    gFlashTimerReg = (vu16 *)(REG_BASE + 0x100 + gFlashTimerNum * 4);
    *intrFunc = FlashTimerIntr;
    return 0;
}

void StartFlashTimer(u8 phase)
{
    const u16 *maxTime = &gFlashMaxTime[phase * 3];

    gFlashSavedIme = REG_IME;
    REG_IME = 0;
    gFlashTimerReg[1] = 0;
    REG_IE |= (8 << gFlashTimerNum);
    gFlashTimeoutFlag = 0;
    gFlashTimerCount = *maxTime++;
    *gFlashTimerReg++ = *maxTime++;
    *gFlashTimerReg-- = *maxTime++;
    REG_IF = (8 << gFlashTimerNum);
    REG_IME = 1;
}

void StopFlashTimer(void)
{
    REG_IME = 0;
    *gFlashTimerReg++ = 0;
    *gFlashTimerReg-- = 0;
    REG_IE &= ~(8 << gFlashTimerNum);
    REG_IME = gFlashSavedIme;
}

u8 ReadFlash1(vu8 *addr)
{
    return *addr;
}

void SetReadFlash1(u16 *dest)
{
    u16 *src;
    u16 count;

    gReadFlash1 = (u8 (*)(vu8 *))((s32)dest + 1);

    src = (u16 *)ReadFlash1;
    src = (u16 *)((s32)src & ~1);
    count = ((u32)SetReadFlash1 - (u32)ReadFlash1) / 2;

    while (count != 0)
    {
        *dest++ = *src++;
        count--;
    }
}

void ReadFlash_Core(vu8 *src, u8 *dest, u32 size)
{
    while (--size != -1)
        *dest++ = *src++;
}

void ReadFlash(u16 sectorNum, u32 offset, u8 *dest, u32 size)
{
    u8 *src;
    u16 i;
    u16 readFlash_core_buffer[0x40];
    u16 *funcSrc;
    u16 *funcDest;
    void (*readFlash_Core)(vu8 *, u8 *, u32);

    REG_WAITCNT = (REG_WAITCNT & ~3) | 3;

    if (gFlash->romSize == FLASH_ROM_SIZE_1M)
    {
        SwitchFlashBank(sectorNum / SECTORS_PER_BANK);
        sectorNum %= SECTORS_PER_BANK;
    }

    funcSrc = (u16 *)ReadFlash_Core;
    funcSrc = (u16 *)((s32)funcSrc & ~1);
    funcDest = readFlash_core_buffer;
    i = ((u32)ReadFlash - (u32)ReadFlash_Core) / 2;

    while (i != 0)
    {
        *funcDest++ = *funcSrc++;
        i--;
    }

    readFlash_Core = (void (*)(vu8 *, u8 *, u32))((s32)readFlash_core_buffer + 1);

    src = FLASH_BASE + (sectorNum << gFlash->sector.shift) + offset;

    readFlash_Core(src, dest, size);
}

u32 VerifyFlashSector_Core(u8 *src, u8 *tgt, u32 size)
{
    while (--size != -1)
    {
        if (*tgt++ != *src++)
            return (u32)(tgt - 1);
    }

    return 0;
}

u32 VerifyFlashSector(u16 sectorNum, u8 *src)
{
    u16 i;
    u16 verifyFlashSector_core_buffer[0x80];
    u16 *funcSrc;
    u16 *funcDest;
    u8 *tgt;
    u16 size;
    u32 (*verifyFlashSector_Core)(u8 *, u8 *, u32);

    REG_WAITCNT = (REG_WAITCNT & ~3) | 3;

    if (gFlash->romSize == FLASH_ROM_SIZE_1M)
    {
        SwitchFlashBank(sectorNum / SECTORS_PER_BANK);
        sectorNum %= SECTORS_PER_BANK;
    }

    funcSrc = (u16 *)VerifyFlashSector_Core;
    funcSrc = (u16 *)((s32)funcSrc & ~1);
    funcDest = verifyFlashSector_core_buffer;
    i = ((u32)VerifyFlashSector - (u32)VerifyFlashSector_Core) / 2;

    while (i != 0)
    {
        *funcDest++ = *funcSrc++;
        i--;
    }

    verifyFlashSector_Core = (u32 (*)(u8 *, u8 *, u32))((s32)verifyFlashSector_core_buffer + 1);

    tgt = FLASH_BASE + (sectorNum << gFlash->sector.shift);
    size = gFlash->sector.size;

    return verifyFlashSector_Core(src, tgt, size);
}

u32 VerifyFlashSectorNBytes(u16 sectorNum, u8 *src, u32 nBytes)
{
    u16 i;
    u16 verifyFlashSector_core_buffer[0x80];
    u16 *funcSrc;
    u16 *funcDest;
    u8 *tgt;
    u32 (*verifyFlashSector_Core)(u8 *, u8 *, u32);

    if (gFlash->romSize == FLASH_ROM_SIZE_1M)
    {
        SwitchFlashBank(sectorNum / SECTORS_PER_BANK);
        sectorNum %= SECTORS_PER_BANK;
    }

    REG_WAITCNT = (REG_WAITCNT & ~3) | 3;

    funcSrc = (u16 *)VerifyFlashSector_Core;
    funcSrc = (u16 *)((s32)funcSrc & ~1);
    funcDest = verifyFlashSector_core_buffer;
    i = ((u32)VerifyFlashSector - (u32)VerifyFlashSector_Core) / 2;

    while (i != 0)
    {
        *funcDest++ = *funcSrc++;
        i--;
    }

    verifyFlashSector_Core = (u32 (*)(u8 *, u8 *, u32))((s32)verifyFlashSector_core_buffer + 1);

    tgt = FLASH_BASE + (sectorNum << gFlash->sector.shift);

    return verifyFlashSector_Core(src, tgt, nBytes);
}

u32 ProgramFlashSectorAndVerify(u16 sectorNum, u8 *src)
{
    u8 i;
    u32 result;

    for (i = 0; i < 3; i++)
    {
        result = ProgramFlashSector(sectorNum, src);
        if (result != 0)
            continue;

        result = VerifyFlashSector(sectorNum, src);
        if (result == 0)
            break;
    }

    return result;
}

u32 ProgramFlashSectorAndVerifyNBytes(u16 sectorNum, u8 *src, u32 nBytes)
{
    u8 i;
    u32 result;

    for (i = 0; i < 3; i++)
    {
        result = ProgramFlashSector(sectorNum, src);
        if (result != 0)
            continue;

        result = VerifyFlashSectorNBytes(sectorNum, src, nBytes);
        if (result == 0)
            break;
    }

    return result;
}
