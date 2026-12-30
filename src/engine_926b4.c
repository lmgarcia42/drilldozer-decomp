#include "engine_926b4.h"

extern s32 Sub_080175B8(struct GameState *gs);
extern void Sub_0806F298(struct GameState *gs, s16 x, s16 y);
extern const struct AnimCmd *const gUnk_083C8C34[][4];

// 0x080926B4
void Sub_080926B4(struct Enemy *enemy)
{
    Sub_0801B064(ENEMY_WORK(enemy, DartWork)->sprite);
}

// 0x080926C0
void Sub_080926C0(struct Enemy *enemy)
{
    Sub_0801BF48(&ENEMY_WORK(enemy, DartWork)->animState, ENEMY_WORK(enemy, DartWork)->sprite);
    Sub_080926B4(enemy);
}

// 0x080926D8
void Sub_080926D8(struct Enemy *enemy)
{
    struct DartWork *work = ENEMY_WORK(enemy, DartWork);

    ENEMY_WORK(enemy, DartWork)->sprite = Sub_0801AF20(enemy, 2);
    Sub_0801BF58(&ENEMY_WORK(enemy, DartWork)->animState, ENEMY_WORK(enemy, DartWork)->sprite);
    if (enemy->direction == 2)
        SpriteAnim_ApplyFrame(ENEMY_WORK(enemy, DartWork)->sprite, gUnk_083C8C34[work->animRow][0]);
    else if (enemy->direction == 3)
        SpriteAnim_ApplyFrame(ENEMY_WORK(enemy, DartWork)->sprite, gUnk_083C8C34[work->animRow][1]);
    else if (enemy->direction == 0)
        SpriteAnim_ApplyFrame(ENEMY_WORK(enemy, DartWork)->sprite, gUnk_083C8C34[work->animRow][2]);
    else
        SpriteAnim_ApplyFrame(ENEMY_WORK(enemy, DartWork)->sprite, gUnk_083C8C34[work->animRow][3]);
    Sub_0801AEF0(enemy, work->sprite);
}

// 0x08092764
u32 Sub_08092764(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct DartWork *work = ENEMY_WORK(enemy, DartWork);

    if (work->stuck != 1 && ENEMY_PHASE(enemy) == 0)
    {
        enemy->state |= ENEMY_STATE_DEAD;
        Sub_0801C128(enemy, hit, 0);
        return 1;
    }
    return 0;
}

// 0x08092798
u32 Sub_08092798(struct Enemy *enemy, struct DrillHit *hit)
{
    struct DartWork *work = ENEMY_WORK(enemy, DartWork);

    if (work->bounceCount == 0)
    {
        work->playerDir = Sub_080175B8(enemy->gs);
        ENEMY_PHASE(enemy) = 3;
        work->bounceCount = 1;
        Sub_08029E54(0x4B);
        Sub_0806F298(enemy->gs, enemy->pos.x, enemy->pos.y);
    }
    return 0;
}
