#ifndef GUARD_INPUT_H
#define GUARD_INPUT_H

#include "global.h"

struct KeyState {
    /* 0x00 */ u16 rawHeld;
    /* 0x02 */ u16 rawPressed;
    /* 0x04 */ u16 held;
    /* 0x06 */ u16 pressed;
    /* 0x08 */ u16 repeated;
};

struct InputCtrl {
    /* 0x00 */ u8  replayMode;
    /* 0x02 */ u16 replayFrame;
    /* 0x04 */ void *replayPtr;
    /* 0x08 */ u16 repeatTimer;
    /* 0x0A */ u16 triggered;
    /* 0x0C */ u16 triggerMask;
    /* 0x0E */ u16 repeatDelay;
    /* 0x10 */ u16 repeatInterval;
};

extern struct KeyState gKeyState;   // 0x03000950
extern struct InputCtrl gInputCtrl; // 0x03000960

void Input_Init(void);
u16  Input_FilterKeys(u16 keys);
void Input_Update(void);
void Input_StartReplay(void *replayPtr);
void Input_StopReplay(void);
u8   Input_IsReplaying(void);
void Input_SetRepeatParams(u8 delay, u8 interval);
void Input_SetTriggerMask(u16 mask);
u16  Input_GetTriggered(void);
struct KeyState *Input_GetKeyState(void);
u8   Input_KeyMaskToId(u16 mask);
u8   Input_GetMatchedKeyId(u16 pressedMask, u16 heldMask, u16 repeatedMask);

#endif // GUARD_INPUT_H
