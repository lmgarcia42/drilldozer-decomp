#include "engine_7642c.h"

#define CHASER_RANGE           200

#define CHASER_PI              3.14159265
#define CHASER_TWO_PI          6.2831853

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern double fabs(double x);
extern u16 ArcTan2(s16 x, s16 y);
extern u16 Sqrt(u32 value);
extern void Sub_0800FCE4(struct GameState *gs, struct MapRect *out);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern bool32 Sub_08076360(struct GameState *gs, const struct MapRect *rect, s32 song);

// ---------------------------------------------------------------- Geometry

// 0x0807697C
s32 Sub_0807697C(struct MapOffset from, struct MapOffset to)
{
    s32 dx = to.x - from.x;
    s32 dy = to.y - from.y;

    return Sqrt((dy * dy + dx * dx) << 4) >> 2;
}

// Mixes up the angles of ArcTan2 (0x10000 is a full turn) with radians.
// 0x080769A8
s32 Sub_080769A8(struct MapOffset from, struct MapOffset to)
{
    s16 angle = 0;
    s32 dx = to.x - from.x;
    s32 dy = to.y - from.y;

    if (dx != 0)
        angle = ArcTan2(dx, dy);
    else if (dy > 0)
        angle = CHASER_PI / 2;
    else if (dy < 0)
        angle = CHASER_PI * 3 / 2;

    if (dx < 0)
        angle += CHASER_PI;
    else if (dx > 0)
        angle += CHASER_TWO_PI;

    if (angle >= CHASER_TWO_PI)
        angle -= CHASER_TWO_PI;
    return angle;
}

// 0x08076A58
bool32 Sub_08076A58(struct Enemy *enemy)
{
    struct MapOffset pos;
    s32 dist;

    Sub_0801174C(enemy->gs, &pos.x, &pos.y);
    dist = Sub_0807697C(pos, enemy->pos);
    return dist < CHASER_RANGE && dist != 0;
}

// ---------------------------------------------------------------- Callbacks

// 0x08076A88
void Sub_08076A88(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct EnemyChaser *chaser = ENEMY_WORK(enemy, EnemyChaser);
    struct MapOffset pos;

    ENEMY_TIMER(enemy) = 0;
    ENEMY_PHASE(enemy) = CHASER_START;
    ENEMY_ANIM(enemy) = 0xFF;
    Sub_0801AED0(enemy, 7);
    Sub_08012C08(&enemy->body, &enemy->pos, 7, 7);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 7, 7);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 14, 14);

    chaser->sprite = Sub_0801AF20(enemy, 2);
    chaser->sprite->oam.bits.affineMode = 3;
    chaser->sprite->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 26);
    chaser->sprite->centerX = -32;
    chaser->sprite->centerY = -32;
    SpriteAffine_Start(chaser->sprite->oam.bits.matrixNum, 0, 0);

    Sub_080117BC(enemy->gs, &pos);
    if (enemy->pos.x > pos.x)
    {
        ENEMY_ANIM(enemy) = gUnk_083634B0[ENEMY_PHASE(enemy)].anims[0];
        chaser->xScale = -0x100;
        chaser->yScale = -0x100;
    }
    else
    {
        ENEMY_ANIM(enemy) = gUnk_083634B0[ENEMY_PHASE(enemy)].anims[1];
        chaser->xScale = -0x100;
        chaser->yScale = 0x100;
    }
    chaser->rotation = -chaser->angle;
    enemy->direction = DIR_LEFT;
}

// 0x08076BAC
void Sub_08076BAC(struct Enemy *enemy)
{
    struct EnemyChaser *chaser = ENEMY_WORK(enemy, EnemyChaser);
    struct MapRect rect;
    struct MapOffset pos;
    u8 oldAnim;
    s32 flip;

    if (chaser->sprite->anim.index == 3 && chaser->sprite->anim.timer == 1)
        Sub_08076360(enemy->gs, &enemy->body, 0x8E);

    Sub_0800FCE4(enemy->gs, &rect);
    if (!Sub_08012D78(&enemy->body, &rect))
        return;

    if (enemy->hitPoints == 0 && ENEMY_PHASE(enemy) < CHASER_DYING)
    {
        ENEMY_PHASE(enemy) = CHASER_DYING;
        return;
    }

    if (fabs(enemy->speed.x.fixed) > fabs(enemy->speed.y.fixed))
    {
        if (enemy->speed.x.fixed < 0)
            enemy->direction = DIR_LEFT;
        else
            enemy->direction = DIR_RIGHT;
    }
    else
    {
        if (enemy->speed.y.fixed < 0)
            enemy->direction = DIR_UP;
        else
            enemy->direction = DIR_DOWN;
    }

    if (!gUnk_083634B0[ENEMY_PHASE(enemy)].update(enemy, chaser))
        return;

    Sub_0801AEF0(enemy, chaser->sprite);
    Sub_080117BC(enemy->gs, &pos);
    oldAnim = ENEMY_ANIM(enemy);
    if (enemy->pos.x > pos.x)
    {
        ENEMY_ANIM(enemy) = gUnk_083634B0[ENEMY_PHASE(enemy)].anims[0];
        flip = 0;
    }
    else
    {
        ENEMY_ANIM(enemy) = gUnk_083634B0[ENEMY_PHASE(enemy)].anims[1];
        flip = 1;
    }
    if (oldAnim != ENEMY_ANIM(enemy))
    {
        SpriteAnim_Start(chaser->sprite, 0, 0);
        SpriteAffine_Start(chaser->sprite->oam.bits.matrixNum, 0, 0);
    }
    SpriteAnim_Update(chaser->sprite, gUnk_08363DB4[ENEMY_ANIM(enemy)]);
    SpriteAffine_Update(chaser->sprite->oam.bits.matrixNum, gUnk_08363DEC[flip]);
}

// 0x08076D88
void Sub_08076D88(struct Enemy *enemy)
{
    SpriteMatrix_Free(ENEMY_WORK(enemy, EnemyChaser)->sprite->oam.bits.matrixNum);
    Sub_0801B064(ENEMY_WORK(enemy, EnemyChaser)->sprite);
}

// 0x08076DA8
u32 Sub_08076DA8(struct Enemy *enemy, struct EnemyHit *hit)
{
    if (ENEMY_PHASE(enemy) >= CHASER_DYING)
        return FALSE;

    Sub_0801C128(enemy, hit, 0);
    ENEMY_PHASE(enemy) = CHASER_RECOIL_START;
    return TRUE;
}
