#include "engine_1cf78.h"

extern void Sub_08055FB8(struct GameState *gs, const struct EnemySpawn *spawn);

#define FLYER_SPEED  0x20000

// ---------------------------------------------------------------- Flying shot

// 0x0801CF78 (init)
void Sub_0801CF78(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Flyer *flyer = ENEMY_WORK(enemy, Flyer);

    flyer->state = FLYER_STATE_START;
    flyer->direction = 0;
    flyer->sprite = Sub_0801AF20(enemy, 2);
    Sub_08012C08(&enemy->body, &enemy->pos, 0, 0);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 2, 2);
    SpriteAnim_Start(flyer->sprite, 0, 0);
    if (flyer->direction == FLYER_DIR_LEFT)
        SpriteAnim_Update(flyer->sprite, gFlyerAnims[0]);
    else
        SpriteAnim_Update(flyer->sprite, gFlyerAnims[1]);
}

// 0x0801CFE8 (update)
void Sub_0801CFE8(struct Enemy *enemy)
{
    struct Flyer *flyer = ENEMY_WORK(enemy, Flyer);

    if ((enemy->state & ENEMY_STATE_DEAD) || Sub_0801B5E0(enemy) != TRUE)
        flyer->state = FLYER_STATE_REMOVE;
    else if (Sub_08014DC0(enemy->gs, enemy->pos.x, enemy->pos.y))
        flyer->state = FLYER_STATE_REMOVE;

    enemy->prevPos = enemy->pos;
    switch (flyer->state)
    {
    case FLYER_STATE_START:
        if (enemy->direction == FLYER_DIR_LEFT)
        {
            enemy->speed.x.fixed = -FLYER_SPEED;
            enemy->speed.y.fixed = 0;
            flyer->direction = FLYER_DIR_LEFT;
        }
        else
        {
            enemy->speed.x.fixed = FLYER_SPEED;
            enemy->speed.y.fixed = 0;
            flyer->direction = FLYER_DIR_RIGHT;
        }
        flyer->state++;
        break;
    case FLYER_STATE_FLY:
        if (Sub_0801C2D8(enemy) == TRUE)
            flyer->state = FLYER_STATE_REMOVE;
        break;
    case FLYER_STATE_REMOVE:
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
        return;
    }

    Sub_0801AEF0(enemy, flyer->sprite);
    if (flyer->direction == FLYER_DIR_LEFT)
        SpriteAnim_Update(flyer->sprite, gFlyerAnims[0]);
    else
        SpriteAnim_Update(flyer->sprite, gFlyerAnims[1]);
}

// 0x0801D0B8 (destroy)
void Sub_0801D0B8(struct Enemy *enemy)
{
    struct Flyer *flyer = ENEMY_WORK(enemy, Flyer);

    Sub_0801B064(flyer->sprite);
}

// 0x0801D0C8 (hit the player)
u32 Sub_0801D0C8(struct Enemy *enemy, struct EnemyHit *hit)
{
    Sub_0801C128(enemy, hit, 0);
    enemy->state |= ENEMY_STATE_DEAD;
    return TRUE;
}

// 0x0801D0E4 (hit by the drill)
u32 Sub_0801D0E4(struct Enemy *enemy, struct DrillHit *hit)
{
    return FALSE;
}

// ---------------------------------------------------------------- Use trigger

// 0x0801D0E8 (init)
void Sub_0801D0E8(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
}

// 0x0801D0EC (update: offer the prompt while the player is in reach)
void Sub_0801D0EC(struct Enemy *enemy)
{
    if (Sub_08073F5C(enemy->gs, &enemy->spawnPos) == TRUE)
        Sub_08073F30(enemy->gs, 2, 1, Sub_0801D11C, enemy);
}

// 0x0801D11C (prompt callback)
void Sub_0801D11C(void *arg)
{
    struct Enemy *enemy = arg;
    struct EnemySpawn spawn;

    Sub_08012710(enemy->gs, enemy->index, &spawn);
    Sub_08055FB8(enemy->gs, &spawn);
}

// ---------------------------------------------------------------- Default class

// 0x0801D13C (init: nothing to spawn)
void Sub_0801D13C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    Sub_0801B0B4(enemy->index);
    Sub_0801B1C4(enemy);
}

// 0x0801D154 (update)
void Sub_0801D154(struct Enemy *enemy)
{
}

// 0x0801D158 (destroy)
void Sub_0801D158(struct Enemy *enemy)
{
}

// 0x0801D15C (hit the player)
u32 Sub_0801D15C(struct Enemy *enemy, struct EnemyHit *hit)
{
    return FALSE;
}

// 0x0801D160 (hit by the drill)
u32 Sub_0801D160(struct Enemy *enemy, struct DrillHit *hit)
{
    return FALSE;
}

// 0x0801D164 (touched by the drill)
u32 Sub_0801D164(struct Enemy *enemy, struct DrillHit *hit)
{
    return FALSE;
}

// 0x0801D168 (damaged)
u32 Sub_0801D168(struct Enemy *enemy)
{
    return FALSE;
}

// 0x0801D16C (hide)
void Sub_0801D16C(struct Enemy *enemy)
{
}

// 0x0801D170 (show)
void Sub_0801D170(struct Enemy *enemy)
{
}
