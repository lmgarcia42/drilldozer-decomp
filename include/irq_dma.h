#ifndef GUARD_IRQ_DMA_H
#define GUARD_IRQ_DMA_H

#include "global.h"
#include "main.h"

// Full layout of the block main.h exposes as gIrqCallbacks (0x03004B30).
struct IrqState
{
    /* 0x00 */ IrqCallback vblankCallback;
    /* 0x04 */ IrqCallback hblankCallback;
    /* 0x08 */ IrqCallback vcountCallback;
    /* 0x0C */ IrqCallback serialCallback;
    /* 0x10 */ IrqCallback gamePakCallback;
    /* 0x14 */ IrqCallback timer3Callback;
    /* 0x18 */ vu16 intrCheck;
    /* 0x1C */ u32 vblankCount;
};

// Priority-ordered doubly linked task list.
struct Task;
typedef void (*TaskFunc)(struct Task *task, void *arg);

struct Task
{
    /* 0x00 */ struct Task *prev;
    /* 0x04 */ struct Task *next;
    /* 0x08 */ u32 priority;        // TASK_PRIORITY_NONE when free
    /* 0x0C */ void *arg;
    /* 0x10 */ TaskFunc func;
};

#define TASK_COUNT         144
#define TASK_PRIORITY_NONE 0xFFFFFFFF

struct BgConfig
{
    u8 visible:1;
    u8 unk0_1:1;
    u8 screenSize:2;
    u8 priority:2;
    u8 mosaic:1;
    u8 wraparound:1;

    u8 charBaseIndex:2;
    u8 mapBaseIndex:5;
    u8 paletteMode:1;

    u8 unk2;
    u8 unk3;
};

struct BgControl
{
    /* 0x00 */ struct BgConfig configs[4];
    /* 0x10 */ u16 visibilityAndMode;
};

struct BgAffineSrcData
{
    s32 texX;
    s32 texY;
    s16 scrX;
    s16 scrY;
    s16 sx;
    s16 sy;
    u16 alpha;
};

struct BgAffineDstData
{
    s16 pa;
    s16 pb;
    s16 pc;
    s16 pd;
    s32 dx;
    s32 dy;
};

#define DMA_REQUEST_COUNT 128

struct DmaRequest
{
    /* 0x00 */ const void *src;
    /* 0x04 */ void *dest;
    /* 0x08 */ u16 size;
    /* 0x0A */ u16 mode;
    /* 0x0C */ u32 value;
};

extern struct IrqState gIrqState;               // 0x03004B30
extern u32 gIntrTableRam[];                     // 0x03004AF0
extern u8 gSoundMainDisabled;                   // 0x02035890

extern struct Task gTasks[TASK_COUNT];          // 0x02020000
extern struct Task *gTaskFreeStack[TASK_COUNT]; // 0x02020B40
extern u16 gTaskFreeIndex;                      // 0x02020D80
extern struct Task *gTaskListHead;              // 0x02020D84
extern struct Task *gCurrentTask;               // 0x02020D88

extern struct BgControl gBgControl;             // 0x03000010
extern u8 gDispRegBuffer[0x60];                 // 0x03000028
extern u8 gDispRegQueue[0x60];                  // 0x03000088
extern vu8 gIrqEnableDirty;                     // 0x030000E8
extern vu16 gIrqEnableFlags;                    // 0x030000EA
extern struct DmaRequest gDmaRequests[DMA_REQUEST_COUNT]; // 0x030000F0
extern vu8 gDmaLocked;                          // 0x030008F0
extern u8 gDmaCursor;                           // 0x030008F1

void Irq_SetTimer3Callback(IrqCallback cb);
void Irq_InitFlashTimer(void);
void *Irq_GetVectorSlot(u32 index);
void Irq_VBlankHandler(void);
void Irq_HBlankHandler(void);
void Irq_VCountHandler(void);
void Irq_SerialHandler(void);
void Irq_GamePakHandler(void);
void Irq_Timer3Handler(void);
void Irq_DummyHandler(void);
void Main_VBlankIntrWait(void);
void Main_WaitFrameDiv(void);
void Main_SoftReset(void);

void Task_InitPool(void);
struct Task *Task_Alloc(void);
bool32 Task_Free(struct Task *task);
void Gfx_InitSubSystem(void);
void Gfx_FinishFrame(void);
struct Task *Task_Create(TaskFunc func, void *arg, u32 priority);
void Task_Destroy(struct Task *task);
struct Task *Task_FindByFunc(TaskFunc func);
void Task_SetFunc(struct Task *task, TaskFunc func);
void *Task_GetArg(struct Task *task);
u32 Task_GetPriority(struct Task *task);

void Gfx_InitOam(void);
void Bg_SetMode(u8 mode);
u8 Bg_GetMode(void);
void Bg_ResetConfigs(void);
void Bg_ResetConfig(u8 bg);
void Bg_SetAttributes(u8 bg, u8 charBaseIndex, u8 mapBaseIndex, u8 screenSize, u8 paletteMode, u8 priority, u8 mosaic, u8 wraparound);
u16 Bg_GetAttribute(u8 bg, u8 attributeId);
u8 Bg_LoadVram(u8 bg, const void *src, u16 size, u16 destOffset, u8 mode);
void Bg_Show(u8 bg);
void Bg_Hide(u8 bg);
void Bg_SyncVisibilityAndMode(void);
void Bg_SetTextModeAndHideAll(void);
void Bg_SetAffine(u8 bg, s32 srcCenterX, s32 srcCenterY, s16 dispCenterX, s16 dispCenterY, s16 scaleX, s16 scaleY, u16 rotationAngle);
bool8 Bg_IsInvalid(u8 bg);

void Gfx_ResetRegs(void);
void Gfx_CopyBufferedReg(u8 regOffset);
void Gfx_FlushDispRegs(void);
void Gfx_SetDispReg(u8 regOffset, u16 value);
u16 Gfx_GetDispReg(u8 regOffset);
void Gfx_SetDispRegBits(u8 regOffset, u16 mask);
void Gfx_ClearDispRegBits(u8 regOffset, u16 mask);
void Irq_SyncEnableFlags(void);
void Irq_EnableFlags(u16 mask);
void Irq_DisableFlags(u16 mask);
void Irq_UpdateDispstat(u16 flags);
void Gfx_InitDisplay(void);

#endif // GUARD_IRQ_DMA_H
