#ifndef GUARD_RUMBLE_MGR_H
#define GUARD_RUMBLE_MGR_H

#include "global.h"

struct RumblePulse {
    u16 timer:15;
    u16 active:1;
};

extern u32 gRumbleCmd;              // 0x020391C4
extern u16 gRumbleFlags;            // 0x020391CC
extern u16 gRumbleTimers[3];        // 0x020391CE
extern u8  gRumbleMode;             // 0x020391D4
extern u8  gRumbleOnTime;           // 0x020391D5
extern u8  gRumbleOffTime;          // 0x020391D6
extern struct RumblePulse gRumblePulse; // 0x020391D8

void RumbleMgr_Init(void);
void RumbleMgr_StepPattern(u16 flagMask, u8 timerIdx);
void RumbleMgr_StartPattern(u16 flagMask, u16 duration);
void RumbleMgr_StopAll(void);
void RumbleMgr_Enable(void);
void RumbleMgr_Disable(void);
void RumbleMgr_SetFlag4(void);
void RumbleMgr_ClearFlag4(void);
u32  RumbleMgr_IsGameBoyPlayer(void);

#endif // GUARD_RUMBLE_MGR_H
