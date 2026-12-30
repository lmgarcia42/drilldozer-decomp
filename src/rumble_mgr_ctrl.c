#include "global.h"
#include "main.h"
#include "rumble.h"
#include "rumble_mgr.h"

// 0x080C3594
void RumbleMgr_StepPattern(u16 flagMask, u8 timerIdx)
{
    if (gRumbleTimers[timerIdx] != 0)
        gRumbleTimers[timerIdx]--;
    else
        gRumbleFlags &= ~flagMask;

    if (gRumblePulse.timer == 0)
    {
        if (gRumblePulse.active)
            gRumblePulse.timer = 4;
        else
            gRumblePulse.timer = 1;
        gRumblePulse.active ^= 1;
    }
    else
    {
        gRumblePulse.timer--;
    }

    if (gRumblePulse.active)
        gRumbleCmd = 2;
    else
        gRumbleCmd = 0;
}

// 0x080C3654
void RumbleMgr_StartPattern(u16 flagMask, u16 duration)
{
    if (flagMask == 1)
    {
        gRumbleTimers[0] = duration;
        if (!(gRumbleFlags & flagMask))
        {
            gRumblePulse.active = 0;
            gRumblePulse.timer = 0;
        }
    }
    else if (flagMask == 4)
    {
        gRumbleTimers[1] = duration;
    }
    else if (flagMask == 2)
    {
        gRumbleTimers[2] = duration;
    }

    gRumbleFlags |= flagMask;
}

// 0x080C36CC
void RumbleMgr_StopAll(void)
{
    s32 i;

    for (i = 0; i < 3; i++)
        gRumbleTimers[i] = 0;

    gRumblePulse.active = 0;
    gRumblePulse.timer = 0;
    gRumbleFlags = 0;
    gRumbleCmd = 1;
    Rumble_Start(0);
}

// 0x080C371C
void RumbleMgr_Enable(void)
{
    gBootCheckResult |= 2;
}

// 0x080C372C
void RumbleMgr_Disable(void)
{
    gBootCheckResult &= 0xFD;
}

// 0x080C373C
void RumbleMgr_SetFlag4(void)
{
    gBootCheckResult |= 4;
}

// 0x080C374C
void RumbleMgr_ClearFlag4(void)
{
    gBootCheckResult &= 0xFB;
}

// 0x080C375C
u32 RumbleMgr_IsGameBoyPlayer(void)
{
    return gBootCheckResult & 1;
}
