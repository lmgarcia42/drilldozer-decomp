#ifndef GUARD_RUMBLE_MGR_H
#define GUARD_RUMBLE_MGR_H

#include "global.h"

#define BOOT_CHECK_REG (*(u32 *)0x0203FFF8)

struct RumblePulse {
    u16 timer:15;
    u16 active:1;
};

struct RumblePlayerRef {
    u8 filler00[0x44];
    void *unk44;
};

extern u32 gRumbleCmd;              // 0x020391C4
extern u16 gRumbleFlags;            // 0x020391CC
extern u16 gRumbleTimers[3];        // 0x020391CE
extern u8  gRumbleMode;             // 0x020391D4 (sine phase angle)
extern u8  gRumbleOnTime;           // 0x020391D5 (active drill gear: 0..2, 3=idle)
extern u8  gRumbleOffTime;          // 0x020391D6 (gear-shift burst timer)
extern struct RumblePulse gRumblePulse; // 0x020391D8

extern const u8 gDrillRumbleBase[3]; // 0x08451BC0
extern const u8 gDrillRumbleAmp[3];  // 0x08451BC3
extern const u8 gDrillRumbleFreq[3]; // 0x08451BC6

void RumbleMgr_Init(void);
void RumbleMgr_Update(struct RumblePlayerRef *player, u8 pauseFlags);
void RumbleMgr_StepPattern(u16 flagMask, u8 timerIdx);
void RumbleMgr_StartPattern(u16 flagMask, u16 duration);
void RumbleMgr_StopAll(void);
void RumbleMgr_Enable(void);
void RumbleMgr_Disable(void);
void RumbleMgr_SetFlag4(void);
void RumbleMgr_ClearFlag4(void);
u32  RumbleMgr_IsGameBoyPlayer(void);

#endif // GUARD_RUMBLE_MGR_H
