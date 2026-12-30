#include "engine_88390.h"

extern void Sub_08019084(u32 mask, s32 speed, s32 from, s32 to, s32 color);

// 0x080880B0
bool32 Sub_080880B0(struct Enemy *enemy)
{
    struct BossWork *work = BOSS_WORK(enemy);

    if (!GameState_HasClearKey(enemy->gs) && !Sub_0800B6CC(enemy->gs, 0x11, 2))
        return FALSE;
    if (!(enemy->gs->keys.pressed & 8))
        return FALSE;
    Sub_08019084(-1, 0, 0, 0xF, 0);
    work->state = 3;
    work->step = 0;
    return TRUE;
}
