#include "global.h"
#include "main.h"
#include "rumble.h"
#include "rumble_mgr.h"

extern void Irq_SetTimer3Callback(IrqCallback cb); // 0x08000508
extern void Irq_EnableFlags(u16 flags);            // 0x0800102C
extern s16  Sin(u8 angle, s32 scale);              // 0x080050F4
extern s32  Sub_0800B234(struct RumblePlayerRef *player, u32 flag); // 0x0800B234
extern u8   Sub_0800B554(struct RumblePlayerRef *player);           // 0x0800B554
extern s32  Sub_08011934(void *obj);               // 0x08011934
extern s32  Sub_08011978(void *obj, s32 arg1);     // 0x08011978
extern s32  Player_GetDrillGear(struct RumblePlayerRef *player);    // 0x080177F0
extern s32  Sub_080305D0(struct RumblePlayerRef *player);           // 0x080305D0
extern s32  Sub_080660D8(void);                    // 0x080660D8
extern void GbpRumble_InitA(void);                 // 0x080C2CCC
extern void GbpRumble_InitB(void);                 // 0x080C2CD8
extern u8   GbpRumble_GetStatus(void);             // 0x080C2D80
extern void GbpRumble_SerialIsr(void);             // 0x080C2D8C
extern void GbpRumble_Timer3Isr(void);             // 0x080C31C0

// 0x080C31FC
void RumbleMgr_Init(void)
{
    s32 i;

    if (BOOT_CHECK_REG & 1)
    {
        Irq_SetSerialCallback(GbpRumble_SerialIsr);
        Irq_SetTimer3Callback(GbpRumble_Timer3Isr);
        GbpRumble_InitA();
        GbpRumble_InitB();
    }
    else
    {
        Irq_SetTimer3Callback(Rumble_TimerCallback);
        Rumble_Init(3);
        Irq_EnableFlags(0x40);
    }

    gRumbleCmd = 0;
    gRumbleFlags = 0;
    for (i = 0; i < 3; i++)
        gRumbleTimers[i] = 0;

    gRumblePulse.timer = 0;
    gRumblePulse.active = 0;
    gRumbleMode = 0;
    gRumbleOnTime = 3;
    gRumbleOffTime = 10;
    BOOT_CHECK_REG |= 2;
}

// 0x080C32B4
void RumbleMgr_Update(struct RumblePlayerRef *player, u8 pauseFlags)
{
    s32 gear;
    s32 strength;
    u32 gbpStatus;

    if (!(BOOT_CHECK_REG & 2) || Sub_0800B554(player) == 1)
    {
        RumbleMgr_StopAll();
        return;
    }

    gRumbleCmd = 1;
    Rumble_Start(0);

    if (!(pauseFlags & 1) && player->unk44 != NULL)
    {
        if (!Sub_0800B234(player, 0x40) || Sub_080660D8() == 1)
        {
            if (Sub_08011978(player->unk44, -1) == 0 && Sub_08011934(player->unk44) != 6)
            {
                if (gRumbleTimers[2] == 0)
                    RumbleMgr_StartPattern(2, 7);
                else if (gRumbleTimers[2] == 1)
                    RumbleMgr_StartPattern(2, 2);
            }
            else
            {
                if (Sub_08011978(player->unk44, -1) != 0 || Sub_080305D0(player) != 2)
                {
                    if (gRumbleTimers[1] == 0)
                        RumbleMgr_StartPattern(4, 7);
                    else if (gRumbleTimers[1] == 1)
                        RumbleMgr_StartPattern(4, 2);
                }
                else
                {
                    gRumbleOnTime = 3;
                    gRumbleOffTime = 0;
                }
            }
        }
    }

    if (BOOT_CHECK_REG & 1)
        gbpStatus = GbpRumble_GetStatus();
    else
        gbpStatus = 3;

    if (gbpStatus != 3)
        return;

    if (gRumbleFlags & 1)
    {
        if (RumbleMgr_IsGameBoyPlayer() == 1)
        {
            RumbleMgr_StepPattern(1, 0);
        }
        else if (gRumbleTimers[0] != 0)
        {
            gRumbleTimers[0]--;
            strength = (Sin(gRumbleMode, 256) >> 7) + 16;
            gRumbleMode += 13;
            if (strength < 0)
                strength = 0;
            Rumble_Start(strength);
        }
        else
        {
            gRumbleFlags &= ~1;
        }
    }

    if (gRumbleFlags & 2)
    {
        gear = Player_GetDrillGear(player);
        if (RumbleMgr_IsGameBoyPlayer() == 1)
        {
            if (gRumbleOnTime == gear)
            {
                RumbleMgr_StepPattern(2, 2);
            }
            else if (gear != 3)
            {
                if (gRumbleOffTime == 0)
                {
                    gRumbleOnTime = gear;
                    gRumbleOffTime = 10;
                }
                else
                {
                    gRumbleOffTime--;
                }
                gRumbleCmd = 2;
            }
        }
        else if (gRumbleTimers[2] != 0)
        {
            gRumbleTimers[2]--;
            strength = 0;
            if (gRumbleOnTime == gear)
            {
                strength = gDrillRumbleBase[gear] + ((Sin(gRumbleMode, 256) * gDrillRumbleAmp[gear]) >> 8);
                gRumbleMode += gDrillRumbleFreq[gear];
                if (strength < 0)
                    strength = 0;
            }
            else if (gear != 3)
            {
                if (gRumbleOffTime == 0)
                {
                    gRumbleOnTime = gear;
                    gRumbleOffTime = 10;
                    gRumbleMode = 192;
                }
                else
                {
                    gRumbleOffTime--;
                }
                strength = 24;
            }
            Rumble_Start(strength);
        }
        else
        {
            gRumbleFlags &= ~2;
        }
    }

    if (gRumbleFlags & 4)
    {
        if (gRumbleTimers[1] != 0)
        {
            gRumbleTimers[1]--;
            if (RumbleMgr_IsGameBoyPlayer() == 1)
            {
                gRumbleCmd = 2;
            }
            else
            {
                strength = (Sin(gRumbleMode, 256) >> 8) + 23;
                gRumbleMode += 13;
                if (strength < 0)
                    strength = 0;
                Rumble_Start(strength);
            }
        }
        else
        {
            gRumbleFlags &= ~4;
        }
    }
}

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
