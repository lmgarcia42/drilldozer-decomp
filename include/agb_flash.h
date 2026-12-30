#ifndef GUARD_AGB_FLASH_H
#define GUARD_AGB_FLASH_H

#include "global.h"

#define FLASH_BASE ((u8 *)0x0E000000)

#define FLASH_WRITE(addr, data) ((*(vu8 *)(FLASH_BASE + (addr))) = (data))

#define FLASH_ROM_SIZE_1M 0x20000
#define SECTORS_PER_BANK  16

struct FlashSector
{
    u32 size;
    u8 shift;
    u16 count;
    u16 top;
};

struct FlashType
{
    u32 romSize;
    struct FlashSector sector;
    u16 wait[2];
    union
    {
        struct
        {
            u8 makerId;
            u8 deviceId;
        } separate;
        u16 joined;
    } ids;
};

extern u8 gFlashTimerNum;
extern u16 gFlashTimerCount;
extern vu16 *gFlashTimerReg;
extern u16 gFlashSavedIme;

extern u8 gFlashTimeoutFlag;
extern u8 (*gReadFlash1)(vu8 *addr);
extern u16 (*ProgramFlashSector)(u16 sectorNum, u8 *src);
extern const struct FlashType *gFlash;
extern const u16 *gFlashMaxTime;

void SwitchFlashBank(u8 bankNum);
u16 ReadFlashId(void);
u16 SetFlashTimerIntr(u8 timerNum, void (**intrFunc)(void));
void StartFlashTimer(u8 phase);
void StopFlashTimer(void);
u8 ReadFlash1(vu8 *addr);
void SetReadFlash1(u16 *dest);
void ReadFlash_Core(vu8 *src, u8 *dest, u32 size);
void ReadFlash(u16 sectorNum, u32 offset, u8 *dest, u32 size);
u32 VerifyFlashSector_Core(u8 *src, u8 *tgt, u32 size);
u32 VerifyFlashSector(u16 sectorNum, u8 *src);
u32 VerifyFlashSectorNBytes(u16 sectorNum, u8 *src, u32 nBytes);
u32 ProgramFlashSectorAndVerify(u16 sectorNum, u8 *src);
u32 ProgramFlashSectorAndVerifyNBytes(u16 sectorNum, u8 *src, u32 nBytes);

#endif // GUARD_AGB_FLASH_H
