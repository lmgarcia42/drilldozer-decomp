#include "global.h"
#include "rumble.h"

// IWRAM state for the Drill Dozer cartridge GPIO rumble driver
// (Mapped to exact retail IWRAM addresses in config/symbols.ld)
extern vu8   gRumbleEnabled;   // 0x030042AC
extern vu8   gRumbleActive;    // 0x030042AD
extern s32   gRumbleCounter;   // 0x030042B0
extern u32   gRumbleTarget;    // 0x030042B4
extern vu16  gRumblePortData;  // 0x030042B8
extern vu16  gRumblePortDir;   // 0x030042BA
extern vu32 *gRumbleTimerReg;  // 0x030042BC

#define RUMBLE_MOTOR_BIT     8
#define RUMBLE_TIMER_RELOAD  0x00C3FFF0
#define RUMBLE_HEAT_STEP     0x00000AAA
#define RUMBLE_COOL_STEP     (-0x00000375)
#define RUMBLE_MAX_HEAT      0x00010000
#define RUMBLE_MAX_STRENGTH  24

// 0x080F8DE4
void Rumble_InitGpio(void)
{
    gRumblePortData = 3;
    GPIO_PORT_DATA = gRumblePortData;
    gRumblePortDir = 3;
    gRumblePortDir |= RUMBLE_MOTOR_BIT;
    GPIO_PORT_DIRECTION = gRumblePortDir;
}

// 0x080F8E14
void Rumble_SetMotor(u32 on)
{
    if (gRumbleEnabled == 0)
        on = 0;
    gRumblePortData &= ~RUMBLE_MOTOR_BIT;
    gRumblePortData |= (on << 3);
    GPIO_PORT_DATA = gRumblePortData;
}

// 0x080F8E50
void Rumble_TimerCallback(void)
{
    if (gRumbleActive & 1)
    {
        Rumble_SetMotor(1);
        gRumbleCounter += RUMBLE_HEAT_STEP;
        if ((u32)gRumbleCounter >= gRumbleTarget)
        {
            gRumbleActive &= ~1;
            if (gRumbleTarget > RUMBLE_MAX_HEAT)
                gRumbleCounter = RUMBLE_MAX_HEAT;
        }
    }
    else
    {
        Rumble_SetMotor(0);
        gRumbleCounter += RUMBLE_COOL_STEP;
        if (gRumbleCounter < 0)
            gRumbleCounter = 0;
    }
    *gRumbleTimerReg = RUMBLE_TIMER_RELOAD;
}

// 0x080F8ED0
void Rumble_Init(u32 timerId)
{
    gRumbleTimerReg = (vu32 *)(REG_BASE + 0x100 + (timerId << 2));
    Rumble_InitGpio();
    *gRumbleTimerReg = RUMBLE_TIMER_RELOAD;
    Rumble_SetMotor(0);
    gRumbleActive = 0;
    gRumbleCounter = 0;
    gRumbleTarget = 0;
    gRumbleEnabled = 1;
}

// 0x080F8F24
void Rumble_Shutdown(void)
{
    *gRumbleTimerReg = 0;
    Rumble_Stop();
    Rumble_SetEnabled(0);
}

// 0x080F8F40
void Rumble_Start(u32 strength)
{
    u32 target;

    if (strength > RUMBLE_MAX_STRENGTH)
        strength = RUMBLE_MAX_STRENGTH;
    target = strength << 12;

    if (!(gRumbleActive & 1) || gRumbleTarget <= target)
        gRumbleTarget = target;

    if ((u32)gRumbleCounter < gRumbleTarget)
        gRumbleActive |= 1;
}

// 0x080F8F84
void Rumble_Stop(void)
{
    Rumble_SetMotor(0);
    gRumbleActive = 0;
}

// 0x080F8F9C
void Rumble_SetEnabled(u32 enabled)
{
    Rumble_SetMotor(0);
    gRumbleEnabled = enabled;
}
