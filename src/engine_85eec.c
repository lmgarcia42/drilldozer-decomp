#include "engine_85eec.h"

#define GAME_FLAG_ROOM_BASE     0x6C
#define GAME_FLAG_LIFT_ROOM     0x6B
#define SOUND_THROWER_ALARM     0xCC
#define SOUND_THROWER_OPEN      0x107
#define SOUND_THROWER_CLEAR     0x128

extern bool32 GameFlag_Get(struct GameState *gs, s32 flag);
extern void GameFlag_Set(struct GameState *gs, s32 flag);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_08043A70(struct Enemy *enemy, const struct EnemySpawn *spawn);
extern bool32 Sub_08048B48(struct GameState *gs, struct SpriteObj *sprite, u8 halfWidth, u8 halfHeight);
extern void Sub_08073284(struct GameState *gs);

// 0x08085EEC
void Sub_08085EEC(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    u16 param = spawn->param;
    u8 flag = param >> 8;
    struct EnemySpawn copy = *spawn;

    {
        struct EnemySpawn *p = &copy;
        u32 low = 0xFF;

        low &= param;
        p->param = low;
    }
    Sub_08043A70(enemy, &copy);
    if (enemy->gs != NULL && GameFlag_Get(enemy->gs, flag + GAME_FLAG_ROOM_BASE) == 1)
        Sub_0801B1C4(enemy);
}

// 0x08085F2C
void Sub_08085F2C(struct GameState *gs)
{
    struct BombThrower *thrower = AllocZeroed(0x28);
    struct MapRect view;
    s32 pos;

    thrower->gs = gs;
    thrower->delay = 150;
    pos = 0;
    thrower->lift = Sub_0801BC0C(&pos, ENEMY_TYPE_LIFT);
    Sub_0800E014(thrower->gs, &view);
    pos = 0;
    Task_Create(Sub_08085F74, thrower, 0x3003);
}

// 0x08085F74
void Sub_08085F74(struct Task *task, void *arg)
{
    struct BombThrower *thrower = arg;
    u32 state;
    s32 count;
    s32 i;

    if (GameState_AreTasksStopped(thrower->gs) == TRUE)
        goto remove;
    if (Sub_0800B234(thrower->gs, 0x40) == TRUE)
        return;
    if (!thrower->finished && Sub_080865E0(thrower) > 17)
        Sub_0808663C(thrower, 4);
    state = gUnk_0839EC0C[thrower->phase](thrower);
    if (state == THROWER_STATE_REMOVE)
    {
    remove:
        Sub_08086584(task, thrower);
        return;
    }
    if (state != THROWER_STATE_KEEP)
        Sub_0808663C(thrower, state);
    count = 0;
    for (i = 0; i < BOMB_SLOT_COUNT; i++)
    {
        if (thrower->bombs[i] != NULL && ENEMY_PHASE(thrower->bombs[i]) == 1)
        {
            count++;
            break;
        }
    }
    thrower->soundTimer++;
    if (count > 0 && Mod(thrower->soundTimer, 20) == 0)
    {
        thrower->soundTimer = 0;
        Sub_08029E54(SOUND_THROWER_ALARM);
    }
}

// 0x08086030
u32 Sub_08086030(struct BombThrower *thrower)
{
    if (++thrower->timer > 0)
    {
        thrower->shot = 0;
        return 1;
    }
    return THROWER_STATE_KEEP;
}
