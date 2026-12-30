#include "save.h"
#include "dma_heap.h"
#include "main.h"
#include "math_rng.h"
#include "sram.h"

// Save data: three slots plus a few global settings, kept twice in SRAM so
// that one bad copy can be repaired from the other.

#define CPU_SET_FILL  (1 << 24)
#define CPU_SET_32BIT (1 << 26)

#define CpuCopy16(src, dest, size) CpuSet(src, dest, (size) / 2)

#define CpuFill32(value, dest, size)                                               \
{                                                                                  \
    vu32 tmp = value;                                                              \
    CpuSet((void *)&tmp, dest, CPU_SET_FILL | CPU_SET_32BIT | ((size) / 4));       \
}

#define PROGRESS_OF(gs) ((struct SaveProgress *)(gs)->itemKeysA)

void CpuSet(const void *src, void *dst, u32 control);
void *memcpy(void *dest, const void *src, unsigned long size);
void m4aSoundVSyncOff(void);
void m4aSoundVSyncOn(void);
void Sub_0802BFBC(struct GameState *gs, struct SaveData *save);                     // Apply sound settings
bool32 Sub_0808D330(u8 map);

u32 Sub_0802C010(void)
{
    u32 result;

    if (gSaveMode != SAVE_MODE_DISABLED)
    {
        u32 loaded = Sub_0802C40C(&gSaveData);

        gSave = &gSaveData;
        Sub_0802BFBC(&gGameState, &gSaveData);
        result = loaded;
    }
    else
    {
        result = FALSE;
    }
    return result;
}

u32 Sub_0802C04C(void)
{
    u32 result;

    gSave->currentSlot = gGameState.unk0E;
    result = Sub_0802C1F0(&gSave->slots[gSave->currentSlot]);
    if (gSave->bonusKeyA == SAVE_BONUS_KEY_A && gSave->bonusKeyB == SAVE_BONUS_KEY_B)
        GameState_GiveItem(&gGameState, 0);
    return result;
}

u32 Sub_0802C0B4(void)
{
    s32 i;
    u32 result;

    if (gSaveMode == SAVE_MODE_DISABLED)
        return FALSE;

    result = FALSE;
    for (i = 0; i < SAVE_SLOT_COUNT; i++)
    {
        result = Sub_0802C0E8(i);
        if (result == TRUE)
            break;
    }
    return result;
}

u32 Sub_0802C0E8(u8 slot)
{
    u32 result;

    if (gSaveMode != SAVE_MODE_DISABLED)
    {
        struct SaveData *save = AllocZeroed(sizeof(struct SaveData));
        u32 valid;

        Sub_0802C40C(save);
        valid = Sub_0802C22C(&save->slots[slot]);
        Free(save);
        result = valid;
    }
    else
    {
        result = FALSE;
    }
    return result;
}

void Sub_0802C128(void)
{
    struct GameState *gs;

    CpuFill32(0, &gCheckpoint, sizeof(struct SaveSlot));
    gs = &gGameState;
    memcpy(&gCheckpoint.progress, PROGRESS_OF(gs), sizeof(struct SaveProgress));
    gCheckpoint.map = gs->map;
    gCheckpoint.entrance = gs->entrance;
}

void Sub_0802C16C(void)
{
    struct GameState *gs = &gGameState;
    struct SaveSlot *slot = &gCheckpoint;

    memcpy(PROGRESS_OF(gs), &slot->progress, sizeof(struct SaveProgress));
    gs->map = slot->map;
    gs->entrance = slot->entrance;
}

void Sub_0802C19C(struct SaveSlot *slot)
{
    struct GameState *gs;

    slot->checksum = 0;
    slot->magic = SAVE_SLOT_MAGIC;
    gs = &gGameState;
    memcpy(&slot->progress, PROGRESS_OF(gs), sizeof(struct SaveProgress));
    slot->map = gs->map;
    slot->entrance = gs->entrance;
    if (Sub_0808D330(slot->map) == TRUE)
        slot->map = 151;
    slot->checksum = CalcCrc16((u8 *)slot, sizeof(struct SaveSlot));
}

bool32 Sub_0802C1F0(struct SaveSlot *slot)
{
    bool32 result;

    if (Sub_0802C22C(slot))
    {
        struct GameState *gs = &gGameState;

        memcpy(PROGRESS_OF(gs), &slot->progress, sizeof(struct SaveProgress));
        gs->map = slot->map;
        gs->entrance = slot->entrance;
        result = TRUE;
    }
    else
    {
        result = FALSE;
    }
    return result;
}

bool32 Sub_0802C22C(struct SaveSlot *slot)
{
    if (slot->magic == SAVE_SLOT_MAGIC)
    {
        u16 checksum = slot->checksum;
        u16 actual;

        slot->checksum = 0;
        actual = CalcCrc16((u8 *)slot, sizeof(struct SaveSlot));
        slot->checksum = checksum;
        if (actual == checksum)
            return TRUE;
    }
    return FALSE;
}

bool32 Sub_0802C264(struct SaveData *save, u16 *outChecksum)
{
    if (save->magic == SAVE_DATA_MAGIC)
    {
        u16 actual;

        *outChecksum = save->checksum;
        save->checksum = 0;
        actual = CalcCrc16((u8 *)save, sizeof(struct SaveData));
        save->checksum = *outChecksum;
        if (actual == *outChecksum)
            return TRUE;
    }
    return FALSE;
}

void Sub_0802C2AC(struct SaveData *save)
{
    save->magic = SAVE_DATA_MAGIC;
    save->checksum = 0;
    save->checksum = CalcCrc16((u8 *)save, sizeof(struct SaveData));
}

void Sub_0802C2D8(u8 slot)
{
    Sub_0802C19C(&gSave->slots[slot]);
}

u32 Sub_0802C2F4(u8 src, u8 dest)
{
    u32 result;

    if (gSaveMode != SAVE_MODE_DISABLED)
    {
        CpuCopy16(&gSave->slots[src], &gSave->slots[dest], sizeof(struct SaveSlot));
        Sub_0802C2AC(gSave);
        result = Sub_0802C458(gSave);
    }
    else
    {
        result = FALSE;
    }
    return result;
}

u32 Sub_0802C33C(u8 slot)
{
    u32 result;

    if (gSaveMode != SAVE_MODE_DISABLED)
    {
        CpuFill32(0, &gSave->slots[slot], sizeof(struct SaveSlot));
        result = Sub_0802C458(gSave);
    }
    else
    {
        result = FALSE;
    }
    return result;
}

u32 Sub_0802C384(u8 *sram, const struct SaveData *save)
{
    WriteSram((const u8 *)save, sram, sizeof(struct SaveData));
    if (VerifySram((const u8 *)save, sram, sizeof(struct SaveData)))
    {
        WriteSram((const u8 *)save, sram, sizeof(struct SaveData));
        if (VerifySram((const u8 *)save, sram, sizeof(struct SaveData)))
            return FALSE;
    }
    return TRUE;
}

u32 Sub_0802C3CC(const u8 *sram, struct SaveData *save)
{
    ReadSram(sram, (u8 *)save, sizeof(struct SaveData));
    if (VerifySram((const u8 *)save, (u8 *)sram, sizeof(struct SaveData)) == 0)
        return TRUE;
    return FALSE;
}

u32 Sub_0802C3F8(u32 copy, struct SaveData *save)
{
    return Sub_0802C3CC((const u8 *)(copy * SRAM_SAVE_SIZE + SRAM_START), save);
}

u32 Sub_0802C40C(struct SaveData *save)
{
    vu8 ready = gVBlankReady;
    u32 result;

    gVBlankReady = TRUE;
    m4aSoundVSyncOff();
    result = Sub_0802C3F8(0, save);
    m4aSoundVSyncOn();
    gVBlankReady = ready;
    return result;
}

u32 Sub_0802C444(u32 copy, const struct SaveData *save)
{
    return Sub_0802C384((u8 *)(copy * SRAM_SAVE_SIZE + SRAM_START), save);
}

u32 Sub_0802C458(const struct SaveData *save)
{
    vu8 ready = gVBlankReady;
    u32 result;

    gVBlankReady = TRUE;
    m4aSoundVSyncOff();
    result = Sub_0802C444(0, save);
    result |= Sub_0802C444(1, save);
    m4aSoundVSyncOn();
    gVBlankReady = ready;
    return result;
}

u32 Sub_0802C49C(u32 (*func)(void))
{
    vu8 ready = gVBlankReady;
    u32 result;

    gVBlankReady = TRUE;
    m4aSoundVSyncOff();
    result = func();
    m4aSoundVSyncOn();
    gVBlankReady = ready;
    return result;
}

u32 Sub_0802C4D0(void)
{
    u16 firstChecksum;
    u16 secondChecksum;
    u32 firstOk;
    u32 secondOk;

    Sub_0802C3F8(0, gSave);
    firstOk = Sub_0802C264(gSave, &firstChecksum);
    Sub_0802C3F8(1, gSave);
    secondOk = Sub_0802C264(gSave, &secondChecksum);

    if (firstOk)
    {
        if (secondOk && firstChecksum == secondChecksum)
            gSaveCopyState = SAVE_COPIES_OK;
        else
            gSaveCopyState = SAVE_COPIES_FIRST_ONLY;
    }
    else if (secondOk)
    {
        gSaveCopyState = SAVE_COPIES_SECOND_ONLY;
    }
    else
    {
        gSaveCopyState = SAVE_COPIES_NONE;
    }

    switch (gSaveCopyState)
    {
    case SAVE_COPIES_OK:
    case SAVE_COPIES_FIRST_ONLY:
        Sub_0802C3F8(0, gSave);
        break;
    case SAVE_COPIES_SECOND_ONLY:
        Sub_0802C3F8(1, gSave);
        break;
    case SAVE_COPIES_NONE:
        CpuFill32(0, gSave, sizeof(struct SaveData));
        break;
    }
    return gSaveCopyState;
}

void Sub_0802C59C(void)
{
    Sub_0802C4D0();
    Sub_0802BFBC(&gGameState, gSave);
}

u32 Sub_0802C5B8(void)
{
    switch (gSaveCopyState)
    {
    case SAVE_COPIES_OK:
        break;
    case SAVE_COPIES_FIRST_ONLY:
        Sub_0802C3F8(0, gSave);
        Sub_0802C444(1, gSave);
        break;
    case SAVE_COPIES_SECOND_ONLY:
        Sub_0802C3F8(1, gSave);
        Sub_0802C444(0, gSave);
        break;
    }
    return 0;
}

void Sub_0802C608(void)
{
    Sub_0802C49C(Sub_0802C5B8);
    gSaveCopyState = SAVE_COPIES_OK;
}

u32 Sub_0802C624(void)
{
    return gSaveCopyState;
}

u8 Sub_0802C630(u8 slot)
{
    return gSave->slots[slot].progress.unk46;
}

u8 Sub_0802C648(u8 slot)
{
    return gSave->slots[slot].progress.energyTanks;
}

u8 Sub_0802C660(u8 slot)
{
    return gSave->slots[slot].progress.unk45;
}

u8 Sub_0802C678(u8 slot)
{
    return gSave->slots[slot].map;
}

u8 Sub_0802C690(u8 slot)
{
    return gSave->slots[slot].progress.running;
}

bool32 Sub_0802C6A8(u8 slot)
{
    if (gSave->slots[slot].progress.clearKeyA == SAVE_CLEAR_KEY_A && gSave->slots[slot].progress.clearKeyB == SAVE_CLEAR_KEY_B)
        return TRUE;
    return FALSE;
}

// Number of completed areas, not counting the final one alone
s32 Sub_0802C6E4(u8 slot)
{
    s32 count = 0;
    u32 areas = gSave->slots[slot].progress.unk48;
    s32 i;

    if (areas == 0)
        return 0;

    for (i = 1; i <= SAVE_AREA_COUNT; i++)
    {
        if (areas & (1 << (i - 1)))
            count++;
    }
    if (count > 10)
        count = 0;
    return count;
}

bool32 Sub_0802C730(u8 slot)
{
    if (gSave->slots[slot].progress.unk48 & SAVE_FINAL_AREA_BIT)
        return TRUE;
    return FALSE;
}

u8 Sub_0802C760(void)
{
    return gSave->slots[gSave->currentSlot].progress.unkBC;
}

void Sub_0802C780(void)
{
    if (gSaveMode != SAVE_MODE_DISABLED)
    {
        CpuFill32(0, &gSaveData, sizeof(struct SaveData));
        gSave = &gSaveData;
        gSave->currentSlot = 0;
        gSave->language = 0;
        gSave->unk2E0 = 0;
        gSave->bonusKeyA = 0;
        gSave->bonusKeyB = 0;
        Sub_0802C458(gSave);
    }
}

u8 Sub_0802C7E8(void)
{
    return gSave->language;
}

u8 Sub_0802C7FC(void)
{
    return gSave->unk2E0;
}

bool32 Sub_0802C810(void)
{
    if (gSave->bonusKeyA == SAVE_BONUS_KEY_A && gSave->bonusKeyB == SAVE_BONUS_KEY_B)
        return TRUE;
    return FALSE;
}

u8 Sub_0802C84C(void)
{
    return gSave->currentSlot;
}
