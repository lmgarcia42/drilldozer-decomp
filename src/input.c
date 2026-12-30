#include "global.h"
#include "input.h"

extern void InputReplay_Reset(void *ptr);    // 0x080C1FB0
extern u16  InputReplay_Read(void *ptr);     // 0x080C1FC8

// 0x08002C80
void Input_Init(void)
{
    gInputCtrl.replayMode = 0;
    gInputCtrl.replayFrame = 0;
    gInputCtrl.replayPtr = NULL;
    gInputCtrl.repeatInterval = 3;
    gInputCtrl.repeatDelay = 20;

    gKeyState.held = 0;
    gKeyState.pressed = 0;
    gKeyState.repeated = 0;
    gKeyState.rawHeld = 0;
    gKeyState.rawPressed = 0;
}

// 0x08002CA8
u16 Input_FilterKeys(u16 keys)
{
    if (gInputCtrl.replayMode == 1)
        return InputReplay_Read(gInputCtrl.replayPtr);
    return keys;
}

// 0x08002CD0
void Input_Update(void)
{
    u16 raw = REG_KEYINPUT ^ 0x03FF;
    u16 filtered = Input_FilterKeys(raw);

    gKeyState.rawPressed = raw & ~gKeyState.rawHeld;
    gKeyState.pressed = filtered & ~gKeyState.held;
    gKeyState.repeated = gKeyState.pressed;

    if (filtered != 0 && gKeyState.held == filtered)
    {
        if (--gInputCtrl.repeatTimer == 0)
        {
            gKeyState.repeated = filtered;
            gInputCtrl.repeatTimer = gInputCtrl.repeatInterval;
        }
    }
    else
    {
        gInputCtrl.repeatTimer = gInputCtrl.repeatDelay;
    }

    gKeyState.rawHeld = raw;
    gKeyState.held = filtered;

    if (gKeyState.pressed & gInputCtrl.triggerMask)
        gInputCtrl.triggered = 1;
}

// 0x08002D5C
void Input_StartReplay(void *replayPtr)
{
    gInputCtrl.replayPtr = replayPtr;
    gInputCtrl.replayFrame = 0;
    gInputCtrl.replayMode = 1;

    gKeyState.held = 0;
    gKeyState.pressed = 0;
    gKeyState.repeated = 0;
    gKeyState.rawHeld = 0;
    gKeyState.rawPressed = 0;

    InputReplay_Reset(replayPtr);
}

// 0x08002D88
void Input_StopReplay(void)
{
    gInputCtrl.replayMode = 0;
}

// 0x08002D94
u8 Input_IsReplaying(void)
{
    return gInputCtrl.replayMode;
}

// 0x08002DA0
void Input_SetRepeatParams(u8 delay, u8 interval)
{
    gInputCtrl.repeatDelay = delay;
    gInputCtrl.repeatInterval = interval;
}

// 0x08002DB4
void Input_SetTriggerMask(u16 mask)
{
    gInputCtrl.triggered = 0;
    gInputCtrl.triggerMask = mask;
}

// 0x08002DC4
u16 Input_GetTriggered(void)
{
    return gInputCtrl.triggered;
}

// 0x08002DD0
struct KeyState *Input_GetKeyState(void)
{
    return &gKeyState;
}

// 0x08002DD8
u8 Input_KeyMaskToId(u16 mask)
{
    if (mask & 0x0001)
        return 1;
    if (mask & 0x0002)
        return 2;
    if (mask & 0x0004)
        return 6;
    if (mask & 0x0008)
        return 5;
    if (mask & 0x0010)
        return 8;
    if (mask & 0x0020)
        return 7;
    if (mask & 0x0040)
        return 9;
    if (mask & 0x0080)
        return 10;
    if (mask & 0x0100)
        return 4;
    if (mask & 0x0200)
        return 3;
    return 0;
}

// 0x08002E64
u8 Input_GetMatchedKeyId(u16 pressedMask, u16 heldMask, u16 repeatedMask)
{
    return Input_KeyMaskToId((pressedMask & gKeyState.pressed)
                           | (heldMask & gKeyState.held)
                           | (repeatedMask & gKeyState.repeated));
}
