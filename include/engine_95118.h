#ifndef GUARD_ENGINE_95118_H
#define GUARD_ENGINE_95118_H

#include "engine_94304.h"

struct AlarmCutsceneTask
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ u8 state;
};

extern u8 gUnk_02039178;

u32 Sub_08095118(struct Enemy *enemy, struct LaserBeamWork *work);
void Sub_080953B4(struct Enemy *enemy, struct LaserBeamWork *work);
void Sub_080954D8(struct Enemy *enemy, struct LaserBeamWork *work);
void Sub_08095500(struct Enemy *enemy, struct LaserBeamWork *work);
void Sub_080956E0(struct Enemy *enemy, struct LaserBeamWork *work);
u32 Sub_080958B8(struct Enemy *enemy, struct LaserBeamWork *work, u32 forceRefresh);
void Sub_08095A78(struct Enemy *enemy, struct LaserBeamWork *work, u32 anim);
void Sub_08095A90(struct Enemy *enemy, u32 phase);
void Sub_08095AA4(struct GameState *gs);
void Sub_08095ADC(struct GameState *gs);
void Sub_08095B5C(struct Task *task, void *arg);
void Sub_08095BC8(struct Task *task, void *arg);
s32 Sub_08095C64(struct GameState *gs, s32 x, s32 y);
s32 Sub_08095D34(s32 railType);
s32 Sub_08095D44(struct GameState *gs, s32 x, s32 y);
bool32 Sub_08095D5C(struct GameState *gs, s16 x, s16 y);
void Sub_08095D80(u32 dir, struct EnemyVec *vec, s32 speed);
s32 Sub_08095E54(s32 dir);

#endif // GUARD_ENGINE_95118_H
