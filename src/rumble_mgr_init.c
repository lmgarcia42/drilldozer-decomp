#include "global.h"
#include "main.h"
#include "rumble.h"
#include "rumble_mgr.h"

extern void Irq_SetTimer3Callback(IrqCallback cb); // 0x08000508
extern void Irq_EnableFlags(u16 flags);            // 0x0800102C
extern void GbpRumble_SerialIsr(void);             // 0x080C2D8C
extern void GbpRumble_Timer3Isr(void);             // 0x080C31C0
extern void GbpRumble_InitA(void);                 // 0x080C2CCC
extern void GbpRumble_InitB(void);                 // 0x080C2CD8

#define BOOT_CHECK_REG (*(u32 *)0x0203FFF8)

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
