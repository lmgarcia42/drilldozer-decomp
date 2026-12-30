#ifndef GUARD_MAIN_H
#define GUARD_MAIN_H

#include "global.h"

typedef void (*MainCallback)(void);
typedef void (*IrqCallback)(void);

struct MainState {
    /* 0x00 */ MainCallback callback;
    /* 0x04 */ u32 frameCount;
};

extern struct MainState gMain;       // 0x03000000
extern u8  gSoftResetDisabled;       // 0x03000008
extern u8  gVBlankFrameDiv;          // 0x03004B28
extern u8  gVBlankCounter;           // 0x03004B2C
extern IrqCallback gIrqCallbacks[5]; // 0x03004B30
extern u8  gVBlankReady;             // 0x03005350
extern u32 gColdBootFlag;            // 0x0203FFFC
extern u32 gBootCheckResult;         // 0x0203FFF8
extern u8  gMainInitFlag;            // 0x02034C50

void AgbMain(void);
void Main_WaitVBlank(void);
void Main_InitState(void);
void Main_InitRng(void);
void Main_InitVCount(void);
u32  Main_GetFrameCount(void);
void Irq_Init(void);
void Irq_SetVBlankCallback(IrqCallback cb);
void Irq_SetHBlankCallback(IrqCallback cb);
void Irq_SetVCountCallback(IrqCallback cb);
void Irq_SetSerialCallback(IrqCallback cb);
void Irq_SetTimerCallback(IrqCallback cb);

#endif // GUARD_MAIN_H
