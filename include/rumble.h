#ifndef GUARD_RUMBLE_H
#define GUARD_RUMBLE_H

#include "global.h"

void Rumble_InitGpio(void);
void Rumble_SetMotor(u32 on);
void Rumble_TimerCallback(void);
void Rumble_Init(u32 timerId);
void Rumble_Shutdown(void);
void Rumble_Start(u32 strength);
void Rumble_Stop(void);
void Rumble_SetEnabled(u32 enabled);

#endif // GUARD_RUMBLE_H
