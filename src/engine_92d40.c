#include "engine_92d40.h"

extern s32 Sub_0800D868(struct GameState *gs, u32 blockId);
extern u8 Sub_0800F938(struct GameState *gs, s16 x, s16 y);
extern bool32 Sub_080167F4(struct GameState *gs, s16 x, s16 y);

extern const u8 gUnk_083C8C84[];
extern const s8 gUnk_083C8CA4[];
extern const s8 gUnk_083C8CAC[];
extern const struct DebugEnemyEntry gUnk_083C8CB4[];
extern const u8 gUnk_083C9044[][20];

// 0x08092D40
void Sub_08092D40(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct GemClusterWork *work = ENEMY_WORK(enemy, GemClusterWork);
    s32 rem;
    s32 i;

    work->flagId = Sub_080129BC(enemy->gs, enemy->index);
    if (GameFlag_Get(enemy->gs, work->flagId) == TRUE)
    {
        Sub_080167F4(enemy->gs, enemy->spawnPos.x, enemy->spawnPos.y);
        Sub_0801B1C4(enemy);
        return;
    }
    Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
    enemy->hitRect = enemy->body;
    enemy->drillRect = enemy->body;
    work->totalValue = spawn->param & 0xFF;
    rem = work->totalValue;
    for (i = 0; i < 7; i++)
        work->gems[i] |= 0xFF;
    for (i = 0; i < 7; i++)
    {
        if (rem >= gUnk_083C8C84[2])
        {
            work->gems[i] = 2;
            rem -= gUnk_083C8C84[2];
        }
        else if (rem >= gUnk_083C8C84[1])
        {
            work->gems[i] = 1;
            rem -= gUnk_083C8C84[1];
        }
        else if (rem >= gUnk_083C8C84[0])
        {
            work->gems[i] = 0;
            rem -= gUnk_083C8C84[0];
        }
        else
        {
            break;
        }
    }
}

// 0x08092E00
void Sub_08092E00(struct Enemy *enemy)
{
    struct GemClusterWork *work = ENEMY_WORK(enemy, GemClusterWork);
    const s8 *offsets;
    s32 i;

    if (!Sub_0800CFC4(enemy->gs, &enemy->spawnPos))
    {
        u8 block = Sub_0800F938(enemy->gs, enemy->spawnPos.x, enemy->spawnPos.y);

        if (Sub_0800D868(enemy->gs, block) > 1)
            offsets = gUnk_083C8CA4;
        else
            offsets = gUnk_083C8CAC;
        for (i = 0; i < 7 && work->gems[i] != 0xFF; i++)
            Sub_0801B2C4(enemy, 0xAE, work->gems[i], enemy->pos.x + offsets[i], enemy->pos.y);
        GameFlag_Set(enemy->gs, work->flagId);
        Sub_0801B1C4(enemy);
    }
}

// 0x08092EA0
const u8 *Sub_08092EA0(struct DebugSpawnMenu *menu)
{
    s32 group = -1;
    s32 i;

    for (i = 0; i < menu->index; i++)
    {
        if (gUnk_083C8CB4[i].typeId == 0xFF)
            group++;
    }
    return gUnk_083C9044[group];
}
