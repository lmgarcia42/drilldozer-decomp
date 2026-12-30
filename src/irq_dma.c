#include "global.h"
#include "main.h"
#include "agb_flash.h"
#include "irq_dma.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void CpuSet(const void *src, void *dst, u32 control);        // 0x080F86FC
extern void SoftReset(u32 flags);                                   // 0x080F871C
extern void BgAffineSet(struct BgAffineSrcData *src, struct BgAffineDstData *dest, s32 count); // 0x080F86F4
extern void m4aSoundVSync(void);                                    // 0x080F68A4
extern void m4aSoundMain(void);                                     // 0x080F6FB8
extern void Dma_ProcessRequests(void);                              // 0x080010F8
extern s16 Dma_RequestCopy(const void *src, void *dest, u16 size, u8 mode); // 0x08001370

#define INTR_CHECK (*(vu16 *)0x03007FF8)

#define INTR_FLAG_VBLANK  (1 << 0)
#define INTR_FLAG_HBLANK  (1 << 1)
#define INTR_FLAG_VCOUNT  (1 << 2)
#define INTR_FLAG_TIMER3  (1 << 6)
#define INTR_FLAG_SERIAL  (1 << 7)
#define INTR_FLAG_GAMEPAK (1 << 13)

#define CPU_SET_32BIT   0x04000000
#define CPU_SET_FILL    0x01000000

#define DMA_STOP(channel)                                  \
{                                                          \
    vu16 *dmaRegs = (vu16 *)(REG_BASE + 0xB0 + (channel) * 12); \
    dmaRegs[5] &= 0xC5FF; /* clear start timing, DREQ, repeat */ \
    dmaRegs[5] &= 0x7FFF; /* clear enable */               \
    dmaRegs[5];                                            \
}

#define REG_OFFSET_DISPCNT  0x00
#define REG_OFFSET_DISPSTAT 0x04
#define REG_OFFSET_VCOUNT   0x06
#define REG_OFFSET_BG0CNT   0x08
#define REG_OFFSET_BG2PA    0x20
#define REG_OFFSET_BG2PB    0x22
#define REG_OFFSET_BG2PC    0x24
#define REG_OFFSET_BG2PD    0x26
#define REG_OFFSET_BG2X_L   0x28
#define REG_OFFSET_BG2X_H   0x2A
#define REG_OFFSET_BG2Y_L   0x2C
#define REG_OFFSET_BG2Y_H   0x2E

#define DISPCNT_FORCED_BLANK 0x0080
#define DISPCNT_BG_AND_MODE  0x0F07
#define DISPSTAT_VBLANK_INTR 0x0008
#define DISPSTAT_HBLANK_INTR 0x0010

#define BG_ATTR_KEEP 0xFF

#define DISP_REG_COUNT 0x60
#define DISP_REG_NONE  0xFF
#define DISP_REG_BUF(offset) (*(u16 *)&gDispRegBuffer[offset])
#define DISP_REG(offset)     (*(vu16 *)(REG_BASE + (offset)))

static const struct BgConfig sZeroedBgConfig = { 0 };

// 0x08000508
void Irq_SetTimer3Callback(IrqCallback cb)
{
    gIrqState.timer3Callback = cb;
}

// 0x08000514
void Irq_InitFlashTimer(void)
{
    SetFlashTimerIntr(2, Irq_GetVectorSlot(7));
}

// 0x08000528
void *Irq_GetVectorSlot(u32 index)
{
    if (index > 13)
        return NULL;
    return &gIntrTableRam[index];
}

// 0x08000544
void Irq_VBlankHandler(void)
{
    if (gIrqState.vblankCallback)
        gIrqState.vblankCallback();
    gIrqState.vblankCount++;
    if (!gVBlankReady)
    {
        Gfx_FlushDispRegs();
        Dma_ProcessRequests();
    }
    if (!gSoundMainDisabled)
        m4aSoundMain();
    INTR_CHECK |= INTR_FLAG_VBLANK;
    gIrqState.intrCheck |= INTR_FLAG_VBLANK;
    if (gVBlankCounter)
        gVBlankCounter--;
}

// 0x080005AC
void Irq_HBlankHandler(void)
{
    if (gIrqState.hblankCallback)
        gIrqState.hblankCallback();
    INTR_CHECK |= INTR_FLAG_HBLANK;
    gIrqState.intrCheck |= INTR_FLAG_HBLANK;
}

// 0x080005DC
void Irq_VCountHandler(void)
{
    m4aSoundVSync();
    if (gIrqState.vcountCallback)
        gIrqState.vcountCallback();
    INTR_CHECK |= INTR_FLAG_VCOUNT;
    gIrqState.intrCheck |= INTR_FLAG_VCOUNT;
}

// 0x08000610
void Irq_SerialHandler(void)
{
    if (gIrqState.serialCallback)
        gIrqState.serialCallback();
    INTR_CHECK |= INTR_FLAG_SERIAL;
    gIrqState.intrCheck |= INTR_FLAG_SERIAL;
}

// 0x08000640
void Irq_GamePakHandler(void)
{
    if (gIrqState.gamePakCallback)
        gIrqState.gamePakCallback();
    INTR_CHECK |= INTR_FLAG_GAMEPAK;
    gIrqState.intrCheck |= INTR_FLAG_GAMEPAK;
}

// 0x08000674
void Irq_Timer3Handler(void)
{
    if (gIrqState.timer3Callback)
        gIrqState.timer3Callback();
    INTR_CHECK |= INTR_FLAG_TIMER3;
    gIrqState.intrCheck |= INTR_FLAG_TIMER3;
}

// 0x080006A4
void Irq_DummyHandler(void)
{
}

// 0x080006A8
void Main_VBlankIntrWait(void)
{
    gIrqState.intrCheck &= ~INTR_FLAG_VBLANK;
    while (1)
    {
        if (gIrqState.intrCheck & INTR_FLAG_VBLANK)
            break;
    }
}

// 0x080006D0
void Main_WaitFrameDiv(void)
{
    if (gVBlankCounter == 0)
    {
        Main_VBlankIntrWait();
        gVBlankCounter = gVBlankFrameDiv;
    }
    else
    {
        do
        {
            Main_VBlankIntrWait();
        } while (gVBlankCounter != 0);
        gVBlankCounter = gVBlankFrameDiv;
    }
}

// 0x08000710
void Main_SoftReset(void)
{
    u32 zero;

    REG_IME = 0;
    DMA_STOP(1);
    DMA_STOP(2);
    DMA_STOP(3);
    SoftReset(0xFE);
    zero = 0;
    CpuSet(&zero, (void *)EWRAM_START, CPU_SET_32BIT | CPU_SET_FILL | 0xFFFE);
}

// 0x0800078C
void Task_InitPool(void)
{
    s32 i;

    for (i = 0; i < TASK_COUNT; i++)
        gTaskFreeStack[i] = &gTasks[i];
    gTaskFreeIndex = 0;
}

// 0x080007C4
struct Task *Task_Alloc(void)
{
    struct Task *task;

    if (gTaskFreeIndex == TASK_COUNT)
        return NULL;
    task = gTaskFreeStack[gTaskFreeIndex];
    gTaskFreeIndex++;
    return task;
}

// 0x080007F0
bool32 Task_Free(struct Task *task)
{
    if (gTaskFreeIndex == 0)
        return FALSE;
    gTaskFreeIndex--;
    gTaskFreeStack[gTaskFreeIndex] = task;
    return TRUE;
}

// 0x08000820
void Gfx_InitSubSystem(void)
{
    s32 i;

    Task_InitPool();
    for (i = 0; i < TASK_COUNT; i++)
    {
        gTasks[i].prev = NULL;
        gTasks[i].next = NULL;
        gTasks[i].priority = TASK_PRIORITY_NONE;
        gTasks[i].arg = NULL;
        gTasks[i].func = NULL;
    }
    gTaskListHead = NULL;
}

// 0x08000868
void Gfx_FinishFrame(void)
{
    gCurrentTask = gTaskListHead;
    while (gCurrentTask != NULL)
    {
        gCurrentTask->func(gCurrentTask, gCurrentTask->arg);
        gCurrentTask = gCurrentTask->next;
    }
}

// 0x0800089C
struct Task *Task_Create(TaskFunc func, void *arg, u32 priority)
{
    struct Task *task = Task_Alloc();
    struct Task *cur;

    if (task == NULL)
        return NULL;

    task->priority = priority;
    task->arg = arg;
    task->func = func;

    cur = gTaskListHead;
    if (cur == NULL)
    {
        task->prev = NULL;
        task->next = NULL;
        gTaskListHead = task;
        return task;
    }

    while (1)
    {
        if (cur->priority > priority)
        {
            if (cur->prev == NULL)
            {
                gTaskListHead = task;
                cur->prev = task;
                task->prev = NULL;
                task->next = cur;
            }
            else
            {
                cur->prev->next = task;
                task->prev = cur->prev;
                task->next = cur;
                cur->prev = task;
            }
            return task;
        }
        if (cur->next == NULL)
        {
            cur->next = task;
            task->prev = cur;
            task->next = NULL;
            return task;
        }
        cur = cur->next;
    }
}

// 0x0800090C
void Task_Destroy(struct Task *task)
{
    if (task->priority == TASK_PRIORITY_NONE)
        return;

    if (task->next == NULL)
    {
        if (task->prev == NULL)
            gTaskListHead = NULL;
        else
            task->prev->next = NULL;
    }
    else
    {
        if (task->prev == NULL)
        {
            gTaskListHead = task->next;
            task->next->prev = NULL;
        }
        else
        {
            task->prev->next = task->next;
            task->next->prev = task->prev;
        }
    }
    task->priority = TASK_PRIORITY_NONE;
    Task_Free(task);
}

// 0x08000960
struct Task *Task_FindByFunc(TaskFunc func)
{
    struct Task *task;

    for (task = gTaskListHead; task != NULL; task = task->next)
    {
        if (task->func == func)
            return task;
    }
    return NULL;
}

// 0x08000988
void Task_SetFunc(struct Task *task, TaskFunc func)
{
    task->func = func;
}

// 0x0800098C
void *Task_GetArg(struct Task *task)
{
    return task->arg;
}

// 0x08000990
u32 Task_GetPriority(struct Task *task)
{
    return task->priority;
}

// 0x08000994
void Gfx_InitOam(void)
{
    Bg_ResetConfigs();
    gBgControl.visibilityAndMode = 0;
    Bg_SetTextModeAndHideAll();
}

// 0x080009AC
void Bg_SetMode(u8 mode)
{
    gBgControl.visibilityAndMode &= ~7;
    gBgControl.visibilityAndMode |= mode;
}

// 0x080009C8
u8 Bg_GetMode(void)
{
    return gBgControl.visibilityAndMode & 7;
}

// 0x080009D8
void Bg_ResetConfigs(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
        gBgControl.configs[i] = sZeroedBgConfig;
}

// 0x080009F8
void Bg_ResetConfig(u8 bg)
{
    if (!Bg_IsInvalid(bg))
        gBgControl.configs[bg] = sZeroedBgConfig;
}

// 0x08000A24
void Bg_SetAttributes(u8 bg, u8 charBaseIndex, u8 mapBaseIndex, u8 screenSize, u8 paletteMode, u8 priority, u8 mosaic, u8 wraparound)
{
    if (!Bg_IsInvalid(bg))
    {
        if (charBaseIndex != BG_ATTR_KEEP)
            gBgControl.configs[bg].charBaseIndex = charBaseIndex;
        if (mapBaseIndex != BG_ATTR_KEEP)
            gBgControl.configs[bg].mapBaseIndex = mapBaseIndex;
        if (screenSize != BG_ATTR_KEEP)
            gBgControl.configs[bg].screenSize = screenSize;
        if (paletteMode != BG_ATTR_KEEP)
            gBgControl.configs[bg].paletteMode = paletteMode;
        if (priority != BG_ATTR_KEEP)
            gBgControl.configs[bg].priority = priority;
        if (mosaic != BG_ATTR_KEEP)
            gBgControl.configs[bg].mosaic = mosaic;
        if (wraparound != BG_ATTR_KEEP)
            gBgControl.configs[bg].wraparound = wraparound;

        gBgControl.configs[bg].unk2 = 0;
        gBgControl.configs[bg].unk3 = 0;
        gBgControl.configs[bg].visible = 1;
    }
}

// 0x08000B50
u16 Bg_GetAttribute(u8 bg, u8 attributeId)
{
    if (!Bg_IsInvalid(bg) && gBgControl.configs[bg].visible)
    {
        switch (attributeId)
        {
        case 1:
            return gBgControl.configs[bg].visible;
        case 2:
            return gBgControl.configs[bg].charBaseIndex;
        case 3:
            return gBgControl.configs[bg].mapBaseIndex;
        case 4:
            return gBgControl.configs[bg].screenSize;
        case 5:
            return gBgControl.configs[bg].paletteMode;
        case 6:
            return gBgControl.configs[bg].priority;
        case 7:
            return gBgControl.configs[bg].mosaic;
        case 8:
            return gBgControl.configs[bg].wraparound;
        }
    }
    return 0xFF;
}

// 0x08000C04
u8 Bg_LoadVram(u8 bg, const void *src, u16 size, u16 destOffset, u8 mode)
{
    u16 offset;
    s8 cursor;

    if (!Bg_IsInvalid(bg) && gBgControl.configs[bg].visible)
    {
        switch (mode)
        {
        case 1:
            offset = gBgControl.configs[bg].charBaseIndex * 0x4000;
            break;
        case 2:
            offset = gBgControl.configs[bg].mapBaseIndex * 0x800;
            break;
        default:
            cursor = -1;
            goto end;
        }

        offset = destOffset + offset;
        cursor = Dma_RequestCopy(src, (void *)(VRAM + offset), size, 0);
        if (cursor == -1)
            return -1;
    }
    else
    {
        return -1;
    }

end:
    return cursor;
}

// 0x08000C8C
void Bg_Show(u8 bg)
{
    if (!Bg_IsInvalid(bg) && gBgControl.configs[bg].visible)
    {
        u16 value = gBgControl.configs[bg].priority
                  | (gBgControl.configs[bg].charBaseIndex << 2)
                  | (gBgControl.configs[bg].mosaic << 6)
                  | (gBgControl.configs[bg].paletteMode << 7)
                  | (gBgControl.configs[bg].mapBaseIndex << 8)
                  | (gBgControl.configs[bg].wraparound << 13)
                  | (gBgControl.configs[bg].screenSize << 14);

        Gfx_SetDispReg((bg << 1) + REG_OFFSET_BG0CNT, value);

        gBgControl.visibilityAndMode |= 1 << (bg + 8);
        gBgControl.visibilityAndMode &= DISPCNT_BG_AND_MODE;
    }
}

// 0x08000D08
void Bg_Hide(u8 bg)
{
    if (!Bg_IsInvalid(bg))
    {
        gBgControl.visibilityAndMode &= ~(1 << (bg + 8));
        gBgControl.visibilityAndMode &= DISPCNT_BG_AND_MODE;
    }
}

// 0x08000D3C
void Bg_SyncVisibilityAndMode(void)
{
    Gfx_SetDispReg(REG_OFFSET_DISPCNT, (Gfx_GetDispReg(REG_OFFSET_DISPCNT) & ~DISPCNT_BG_AND_MODE) | gBgControl.visibilityAndMode);
}

// 0x08000D60
void Bg_SetTextModeAndHideAll(void)
{
    Gfx_SetDispReg(REG_OFFSET_DISPCNT, Gfx_GetDispReg(REG_OFFSET_DISPCNT) & ~DISPCNT_BG_AND_MODE);
}

// 0x08000D7C
void Bg_SetAffine(u8 bg, s32 srcCenterX, s32 srcCenterY, s16 dispCenterX, s16 dispCenterY, s16 scaleX, s16 scaleY, u16 rotationAngle)
{
    struct BgAffineSrcData src;
    struct BgAffineDstData dest;

    switch (gBgControl.visibilityAndMode & 7)
    {
    case 1:
    case 3:
        if (bg != 2)
            return;
        break;
    case 2:
    case 4:
    case 5:
        if (bg != 2 && bg != 3)
            return;
        break;
    case 0:
    default:
        return;
    }

    src.texX = srcCenterX;
    src.texY = srcCenterY;
    src.scrX = dispCenterX;
    src.scrY = dispCenterY;
    src.sx = scaleX;
    src.sy = scaleY;
    src.alpha = rotationAngle;

    BgAffineSet(&src, &dest, 1);

    Gfx_SetDispReg(REG_OFFSET_BG2PA, dest.pa);
    Gfx_SetDispReg(REG_OFFSET_BG2PB, dest.pb);
    Gfx_SetDispReg(REG_OFFSET_BG2PC, dest.pc);
    Gfx_SetDispReg(REG_OFFSET_BG2PD, dest.pd);
    Gfx_SetDispReg(REG_OFFSET_BG2PA, dest.pa);
    Gfx_SetDispReg(REG_OFFSET_BG2X_L, (s16)dest.dx);
    Gfx_SetDispReg(REG_OFFSET_BG2X_H, (s16)(dest.dx >> 16));
    Gfx_SetDispReg(REG_OFFSET_BG2Y_L, (s16)dest.dy);
    Gfx_SetDispReg(REG_OFFSET_BG2Y_H, (s16)(dest.dy >> 16));
}

// 0x08000E64
bool8 Bg_IsInvalid(u8 bg)
{
    if (bg >= 4)
        return TRUE;
    return FALSE;
}

// 0x08000E78
void Gfx_ResetRegs(void)
{
    s32 i;

    for (i = 0; i < DISP_REG_COUNT; i++)
    {
        gDispRegBuffer[i] = 0;
        gDispRegQueue[i] |= DISP_REG_NONE;
    }
    gIrqEnableDirty = FALSE;
    gIrqEnableFlags = 0;
}

// 0x08000EBC
void Gfx_CopyBufferedReg(u8 regOffset)
{
    if (regOffset == REG_OFFSET_DISPSTAT)
    {
        REG_DISPSTAT &= ~(DISPSTAT_HBLANK_INTR | DISPSTAT_VBLANK_INTR);
        REG_DISPSTAT |= DISP_REG_BUF(REG_OFFSET_DISPSTAT);
    }
    else
    {
        DISP_REG(regOffset) = DISP_REG_BUF(regOffset);
    }
}

// 0x08000F00
void Gfx_FlushDispRegs(void)
{
    s32 i;

    for (i = 0; i < DISP_REG_COUNT; i++)
    {
        u8 regOffset = gDispRegQueue[i];
        if (regOffset == DISP_REG_NONE)
            return;
        Gfx_CopyBufferedReg(regOffset);
        gDispRegQueue[i] = DISP_REG_NONE;
    }
}

// 0x08000F28
void Gfx_SetDispReg(u8 regOffset, u16 value)
{
    if (regOffset < DISP_REG_COUNT)
    {
        DISP_REG_BUF(regOffset) = value;

        if (REG_DISPCNT & DISPCNT_FORCED_BLANK)
        {
            Gfx_CopyBufferedReg(regOffset);
        }
        else
        {
            s32 i;

            for (i = 0; i < DISP_REG_COUNT && gDispRegQueue[i] != DISP_REG_NONE; i++)
            {
                if (gDispRegQueue[i] == regOffset)
                    return;
            }
            gDispRegQueue[i] = regOffset;
        }
    }
}

// 0x08000F88
u16 Gfx_GetDispReg(u8 regOffset)
{
    if (regOffset == REG_OFFSET_DISPSTAT)
        return REG_DISPSTAT;
    if (regOffset == REG_OFFSET_VCOUNT)
        return REG_VCOUNT;
    return DISP_REG_BUF(regOffset);
}

// 0x08000FB8
void Gfx_SetDispRegBits(u8 regOffset, u16 mask)
{
    u16 value = DISP_REG_BUF(regOffset);
    Gfx_SetDispReg(regOffset, value | mask);
}

// 0x08000FD8
void Gfx_ClearDispRegBits(u8 regOffset, u16 mask)
{
    u16 value = DISP_REG_BUF(regOffset);
    Gfx_SetDispReg(regOffset, value & ~mask);
}

// 0x08000FF8
void Irq_SyncEnableFlags(void)
{
    if (gIrqEnableDirty)
    {
        u16 savedIme = REG_IME;
        REG_IME = 0;
        REG_IE = gIrqEnableFlags;
        REG_IME = savedIme;
        gIrqEnableDirty = FALSE;
    }
}

// 0x0800102C
void Irq_EnableFlags(u16 mask)
{
    gIrqEnableFlags |= mask;
    gIrqEnableDirty = TRUE;
    Irq_SyncEnableFlags();
    Irq_UpdateDispstat(gIrqEnableFlags);
}

// 0x08001058
void Irq_DisableFlags(u16 mask)
{
    gIrqEnableFlags &= ~mask;
    gIrqEnableDirty = TRUE;
    Irq_SyncEnableFlags();
    Irq_UpdateDispstat(gIrqEnableFlags);
}

// 0x08001084
void Irq_UpdateDispstat(u16 flags)
{
    u16 oldValue = Gfx_GetDispReg(REG_OFFSET_DISPSTAT) & (DISPSTAT_HBLANK_INTR | DISPSTAT_VBLANK_INTR);
    u16 newValue = 0;

    if (flags & INTR_FLAG_VBLANK)
        newValue |= DISPSTAT_VBLANK_INTR;
    if (flags & INTR_FLAG_HBLANK)
        newValue |= DISPSTAT_HBLANK_INTR;
    if (oldValue != newValue)
        Gfx_SetDispReg(REG_OFFSET_DISPSTAT, newValue);
}

// 0x080010C0
void Gfx_InitDisplay(void)
{
    s32 i;

    gDmaLocked = TRUE;
    gDmaCursor = 0;
    for (i = 0; i < DMA_REQUEST_COUNT; i++)
    {
        gDmaRequests[i].size = 0;
        gDmaRequests[i].src = NULL;
        gDmaRequests[i].dest = NULL;
    }
    gDmaLocked = FALSE;
}
