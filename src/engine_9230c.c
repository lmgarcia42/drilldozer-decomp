#include "engine_9230c.h"

extern const struct AnimCmd *const gUnk_083C8C34[][4];

// 0x0809230C
void Sub_0809230C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct DartWork *work = ENEMY_WORK(enemy, DartWork);

    ENEMY_PHASE(enemy) = 0;
    enemy->direction = spawn->param;
    ENEMY_WORK(enemy, DartWork)->sprite = Sub_0801AF20(enemy, 2);
    SpriteAnim_Start(ENEMY_WORK(enemy, DartWork)->sprite, 0, 0);
    if (enemy->direction == 2)
    {
        SpriteAnim_ApplyFrame(ENEMY_WORK(enemy, DartWork)->sprite, gUnk_083C8C34[0][0]);
        Sub_08012C08(&enemy->body, &enemy->pos, 12, 4);
    }
    else if (enemy->direction == 3)
    {
        SpriteAnim_ApplyFrame(ENEMY_WORK(enemy, DartWork)->sprite, gUnk_083C8C34[0][1]);
        Sub_08012C08(&enemy->body, &enemy->pos, 12, 4);
    }
    else if (enemy->direction == 0)
    {
        SpriteAnim_ApplyFrame(ENEMY_WORK(enemy, DartWork)->sprite, gUnk_083C8C34[0][2]);
        Sub_08012C08(&enemy->body, &enemy->pos, 4, 12);
    }
    else
    {
        SpriteAnim_ApplyFrame(ENEMY_WORK(enemy, DartWork)->sprite, gUnk_083C8C34[0][3]);
        Sub_08012C08(&enemy->body, &enemy->pos, 4, 12);
    }
    enemy->hitRect = enemy->body;
    enemy->drillRect = enemy->body;
    work->animRow = 0;
    work->bounceCount = 0;
    work->stuck = 0;
}
