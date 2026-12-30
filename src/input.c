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
