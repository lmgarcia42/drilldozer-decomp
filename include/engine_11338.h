#ifndef GUARD_ENGINE_11338_H
#define GUARD_ENGINE_11338_H

#include "global.h"
#include "engine_0f07c.h"

// Player camera scroll step calculation and camera-rect clamping.

void Sub_08011338(struct Player *player, s16 x, s16 y, s16 dx, s16 dy, s16 targetX, s16 targetY);
void Sub_08011600(struct Player *player, s16 *dx, s16 *dy);

#endif // GUARD_ENGINE_11338_H
