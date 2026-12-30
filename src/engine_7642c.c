#include "engine_7642c.h"

#define CHASER_RANGE           200
#define CHASER_SPEED           0.8f
#define KNOCKBACK_SPEED        0x60000


// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern s32 Sub_080175B8(struct GameState *gs);

// ---------------------------------------------------------------- Phases

// 0x0807642C
bool32 Sub_0807642C(struct Enemy *enemy, struct EnemyChaser *chaser)
{
    ENEMY_PHASE(enemy) = CHASER_WATCH;
    return TRUE;
}

// 0x08076438
bool32 Sub_08076438(struct Enemy *enemy, struct EnemyChaser *chaser)
{
    struct MapOffset pos;
    s32 angle;

    if (Sub_08076A58(enemy) == TRUE)
    {
        ENEMY_PHASE(enemy) = CHASER_CHASE;
    }
    else
    {
        Sub_0801174C(enemy->gs, &pos.x, &pos.y);
        angle = Sub_080769A8(enemy->pos, pos);
        chaser->angle = angle;
        if (enemy->pos.x < pos.x)
        {
            chaser->xScale = -0x100;
            chaser->yScale = 0x100;
            chaser->rotation = -angle;
        }
        else
        {
            chaser->xScale = -0x100;
            chaser->yScale = -0x100;
            chaser->rotation = -angle;
        }
    }
    return TRUE;
}

// 0x0807649C
bool32 Sub_0807649C(struct Enemy *enemy, struct EnemyChaser *chaser)
{
    struct MapOffset pos;
    s32 blocked = FALSE;

    Sub_0801174C(enemy->gs, &pos.x, &pos.y);
    if (!Sub_08076894(enemy->pos, pos, &chaser->speed, CHASER_SPEED, CHASER_RANGE))
        ENEMY_PHASE(enemy) = CHASER_START;

    enemy->speed.x.fixed = chaser->speed.x.fixed;
    enemy->speed.y.fixed = chaser->speed.y.fixed;
    if (!Sub_0801C624(enemy))
    {
        Sub_0801C56C(enemy, NULL);
    }
    else
    {
        if (enemy->speed.y.fixed > 0)
            blocked = Sub_0801C9B4(enemy);
        else if (enemy->speed.y.fixed < 0)
            blocked = Sub_0801C88C(enemy);
        if (blocked == TRUE)
            Sub_0801C72C(enemy, NULL);
    }
    return TRUE;
}

// 0x08076520
bool32 Sub_08076520(struct Enemy *enemy, struct EnemyChaser *chaser)
{
    struct MapOffset pos;

    Sub_080117BC(enemy->gs, &pos);
    ENEMY_TIMER(enemy) = 10;
    switch (chaser->hitDir)
    {
    case DIR_RIGHT:
        enemy->speed.y.fixed = 0;
        enemy->speed.x.fixed = KNOCKBACK_SPEED;
        break;
    case DIR_LEFT:
        enemy->speed.y.fixed = 0;
        enemy->speed.x.fixed = -KNOCKBACK_SPEED;
        break;
    case DIR_UP:
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = -KNOCKBACK_SPEED;
        break;
    case DIR_DOWN:
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = KNOCKBACK_SPEED;
        break;
    }
    Sub_08029E54(0x38);
    ENEMY_PHASE(enemy) = CHASER_KNOCKED_BACK;
    return TRUE;
}

// 0x08076598
bool32 Sub_08076598(struct Enemy *enemy, struct EnemyChaser *chaser)
{
    if (!chaser->drilled)
    {
        switch (chaser->hitDir)
        {
        case DIR_RIGHT:
            enemy->speed.y.fixed = 0;
            enemy->speed.x.fixed = gUnk_083634A4[ENEMY_TIMER(enemy)] << 16;
            break;
        case DIR_LEFT:
            enemy->speed.y.fixed = 0;
            enemy->speed.x.fixed = -gUnk_083634A4[ENEMY_TIMER(enemy)] << 16;
            break;
        case DIR_UP:
            enemy->speed.x.fixed = 0;
            enemy->speed.y.fixed = -gUnk_083634A4[ENEMY_TIMER(enemy)] << 16;
            break;
        case DIR_DOWN:
            enemy->speed.x.fixed = 0;
            enemy->speed.y.fixed = gUnk_083634A4[ENEMY_TIMER(enemy)] << 16;
            break;
        }
        if (--ENEMY_TIMER(enemy) == 0)
        {
            ENEMY_TIMER(enemy) = 50;
            ENEMY_PHASE(enemy) = CHASER_STUNNED;
            chaser->sprite->offsetX = 0;
        }
        else
        {
            Sub_0801C56C(enemy, NULL);
        }
    }
    if (chaser->sprite->anim.timer & 1)
        chaser->sprite->offsetX++;
    else
        chaser->sprite->offsetX--;
    chaser->drilled = FALSE;
    return TRUE;
}

// 0x0807667C
bool32 Sub_0807667C(struct Enemy *enemy, struct EnemyChaser *chaser)
{
    if (--ENEMY_TIMER(enemy) == 0)
    {
        chaser->drilled = FALSE;
        chaser->sprite->offsetX = 0;
        ENEMY_PHASE(enemy) = CHASER_CHASE;
    }
    if (ENEMY_TIMER(enemy) < 10)
    {
        if (chaser->sprite->anim.timer & 1)
            chaser->sprite->offsetX++;
        else
            chaser->sprite->offsetX--;
    }
    return TRUE;
}

// 0x080766D0
bool32 Sub_080766D0(struct Enemy *enemy, struct EnemyChaser *chaser)
{
    struct MapOffset pos;

    Sub_080117BC(enemy->gs, &pos);
    ENEMY_TIMER(enemy) = 10;
    chaser->hitDir = Sub_080175B8(enemy->gs);
    switch (enemy->direction)
    {
    default:
    case DIR_LEFT:
        enemy->speed.y.fixed = 0;
        enemy->speed.x.fixed = KNOCKBACK_SPEED;
        break;
    case DIR_RIGHT:
        enemy->speed.y.fixed = 0;
        enemy->speed.x.fixed = -KNOCKBACK_SPEED;
        break;
    case DIR_DOWN:
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = -KNOCKBACK_SPEED;
        break;
    case DIR_UP:
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = KNOCKBACK_SPEED;
        break;
    }
    ENEMY_PHASE(enemy) = CHASER_RECOIL;
    return TRUE;
}

// 0x08076754
bool32 Sub_08076754(struct Enemy *enemy, struct EnemyChaser *chaser)
{
    if (!chaser->drilled)
    {
        switch (enemy->direction)
        {
        case DIR_RIGHT:
            enemy->speed.y.fixed = 0;
            enemy->speed.x.fixed = gUnk_083634A4[ENEMY_TIMER(enemy)] << 16;
            break;
        case DIR_LEFT:
            enemy->speed.y.fixed = 0;
            enemy->speed.x.fixed = -gUnk_083634A4[ENEMY_TIMER(enemy)] << 16;
            break;
        case DIR_UP:
            enemy->speed.x.fixed = 0;
            enemy->speed.y.fixed = -gUnk_083634A4[ENEMY_TIMER(enemy)] << 16;
            break;
        case DIR_DOWN:
            enemy->speed.x.fixed = 0;
            enemy->speed.y.fixed = gUnk_083634A4[ENEMY_TIMER(enemy)] << 16;
            break;
        }
        if (--ENEMY_TIMER(enemy) == 0)
        {
            ENEMY_TIMER(enemy) = 50;
            ENEMY_PHASE(enemy) = CHASER_RECOIL_WAIT;
        }
        else
        {
            Sub_0801C56C(enemy, NULL);
        }
    }
    chaser->drilled = FALSE;
    return TRUE;
}

// 0x0807681C
bool32 Sub_0807681C(struct Enemy *enemy, struct EnemyChaser *chaser)
{
    if (--ENEMY_TIMER(enemy) == 0)
    {
        chaser->drilled = FALSE;
        chaser->sprite->offsetX = 0;
        ENEMY_PHASE(enemy) = CHASER_CHASE;
    }
    if (ENEMY_TIMER(enemy) < 10)
    {
        if (chaser->sprite->anim.timer & 1)
            chaser->sprite->offsetX++;
        else
            chaser->sprite->offsetX--;
    }
    return TRUE;
}

// 0x08076870
bool32 Sub_08076870(struct Enemy *enemy, struct EnemyChaser *chaser)
{
    ENEMY_PHASE(enemy) = CHASER_DEAD;
    return FALSE;
}

// 0x0807687C
bool32 Sub_0807687C(struct Enemy *enemy, struct EnemyChaser *chaser)
{
    Sub_0801BE28(enemy);
    Sub_0801B1C4(enemy);
    return FALSE;
}
