#include "engine_57cfc.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern u8 Sub_08019B88(void);
extern void Sub_0801D848(s16 x, s16 y, u16 oldHitPoints, u16 hitPoints, u16 maxHitPoints);
extern void Sub_0802BC48(struct GameState *gs, const struct MapOffset *pos, s32 countA, s32 countB, s32 countC);
extern s32 Sub_080304C8(struct GameState *gs);
extern void Sub_080323AC(struct GameState *gs, s32 speedX, s32 speedY);
extern s32 Sub_080562A8(struct Enemy *enemy);
extern bool32 Sub_080763A8(struct GameState *gs, s16 x, s16 y, u16 song);
extern u16 Sub_080C38EC(u8 slot, u8 isOffset);

#define SHOW_IF_NEAR(enemy, sprite)                             \
{                                                               \
    if (Sub_08048AE8((enemy)->gs, sprite, 16, 16) == TRUE)      \
        (sprite)->hidden = FALSE;                               \
    else                                                        \
        (sprite)->hidden = TRUE;                                \
}

// ---------------------------------------------------------------- States

// 0x08057CFC
s32 Sub_08057CFC(struct Enemy *enemy, struct Guard *guard)
{
    struct MapOffset pos;

    Sub_080117BC(enemy->gs, &pos);
    if (pos.x < enemy->pos.x)
        enemy->direction = DIR_LEFT;
    else
        enemy->direction = DIR_RIGHT;
    Sub_08058E70(enemy, guard);
    ENEMY_PHASE(enemy) = GUARD_WALK;
    return 1;
}

// 0x08057D44
s32 Sub_08057D44(struct Enemy *enemy, struct Guard *guard)
{
    struct MapRect range;
    struct MapRect playerRect;

    Sub_08012C08(&enemy->drillRect, &enemy->pos, 12, 13);
    if (guard->body->anim.timer == 1 && (guard->body->anim.index == 0 || guard->body->anim.index == 3))
        Sub_080763A8(enemy->gs, enemy->pos.x, enemy->pos.y, 0xD5);

    if (enemy->direction == DIR_LEFT)
        Sub_08012B84(&range, enemy->pos.x - 0x60, enemy->pos.y - 8, enemy->pos.x, enemy->pos.y + 8);
    else
        Sub_08012B84(&range, enemy->pos.x, enemy->pos.y - 8, enemy->pos.x + 0x60, enemy->pos.y + 8);
    Sub_0802E57C(enemy->gs, &playerRect);
    Sub_08012C08(&enemy->body, &enemy->pos, 10, 12);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 11, 13);

    if (Sub_08012D78(&playerRect, &range) == TRUE)
    {
        enemy->fallSpeed = -0x60000;
        ENEMY_TIMER(enemy) = 0;
        ENEMY_PHASE(enemy) = GUARD_AIM;
    }
    else
    {
        Sub_08058E48(enemy, guard);
        if (Sub_0801C340(enemy) == FALSE)
        {
            Sub_0801C17C(enemy);
            Sub_08058E70(enemy, guard);
        }
        else if (Sub_0801C72C(enemy, &guard->area) == TRUE)
        {
            Sub_0801C17C(enemy);
            Sub_08058E70(enemy, guard);
        }
    }
    return 1;
}

// 0x08057E6C
s32 Sub_08057E6C(struct Enemy *enemy, struct Guard *guard)
{
    enemy->speed.x.fixed = 0;
    enemy->speed.y.fixed = 0;
    ENEMY_PHASE(enemy) = GUARD_SHOOT;
    ENEMY_TIMER(enemy) = 24;
    guard->gun->hidden = FALSE;
    SpriteAnim_Start(guard->gun, 0, 0);
    SpriteAnim_Start(guard->muzzle, 0, 0);
    Sub_08029E54(0x12);
    return 1;
}

// 0x08057EA8
s32 Sub_08057EA8(struct Enemy *enemy, struct Guard *guard)
{
    s16 x;
    s16 y;
    struct Enemy *shot;

    if (--ENEMY_TIMER(enemy) == 0)
    {
        ENEMY_PHASE(enemy) = GUARD_RECOVER;
        ENEMY_TIMER(enemy) = 60;
        guard->muzzle->hidden = TRUE;
    }
    else if (ENEMY_TIMER(enemy) < 15)
    {
        guard->muzzle->hidden = FALSE;
        if (ENEMY_TIMER(enemy) == 4)
        {
            if (enemy->direction == DIR_LEFT)
                x = enemy->pos.x - 30;
            else
                x = enemy->pos.x + 30;
            y = enemy->pos.y + 5;
            shot = Sub_0801B2C4(enemy, ENEMY_TYPE_GUARD_SHOT, 0, x, y);
            shot->direction = enemy->direction;
            Sub_08029E54(0xC4);
        }
    }
    return 1;
}

// 0x08057F34
s32 Sub_08057F34(struct Enemy *enemy, struct Guard *guard)
{
    if (--ENEMY_TIMER(enemy) == 0)
        ENEMY_PHASE(enemy) = GUARD_WALK;
    return 1;
}

// 0x08057F54
s32 Sub_08057F54(struct Enemy *enemy, struct Guard *guard)
{
    guard->brokenLevel = 1;
    enemy->speed.x.fixed = 0;
    enemy->speed.y.fixed = 0;
    ENEMY_PHASE(enemy) = GUARD_PUSHED_1;
    return 1;
}

// 0x08057F68
s32 Sub_08057F68(struct Enemy *enemy, struct Guard *guard)
{
    if (--guard->stanceTimer == 0)
    {
        guard->brokenLevel = 0;
        guard->stance = GUARD_STANCE_MAX;
        ENEMY_PHASE(enemy) = GUARD_WALK;
        return 1;
    }
    if (guard->stance < 20)
    {
        guard->stance = 19;
        guard->brokenLevel = 2;
        ENEMY_PHASE(enemy) = GUARD_PUSHED_2;
    }
    return 1;
}

// 0x08057FA8
s32 Sub_08057FA8(struct Enemy *enemy, struct Guard *guard)
{
    if (--guard->stanceTimer == 0)
    {
        guard->brokenLevel = 0;
        guard->stance = GUARD_STANCE_MAX;
        ENEMY_PHASE(enemy) = GUARD_WALK;
        return 1;
    }
    if (guard->stance < 10)
    {
        guard->stance = 9;
        guard->step = 0;
        guard->brokenLevel = 3;
        ENEMY_PHASE(enemy) = GUARD_PUSHED_3;
    }
    return 1;
}

// 0x08057FF0
s32 Sub_08057FF0(struct Enemy *enemy, struct Guard *guard)
{
    u8 stepCount = 8;

    if (--guard->stanceTimer == 0)
    {
        guard->brokenLevel = 0;
        guard->stance = GUARD_STANCE_MAX;
        ENEMY_PHASE(enemy) = GUARD_WALK;
        return 1;
    }
    if (guard->stance <= 0 || guard->step != 0)
    {
        Sub_08012C08(&enemy->body, &enemy->pos, 8, 12);
        Sub_08012C08(&enemy->hitRect, &enemy->pos, 8, 13);
        guard->stance = 0;
        if (guard->step < stepCount)
        {
            guard->stanceTimer++;
            if (enemy->direction == DIR_LEFT)
                enemy->speed.x.fixed = gUnk_08304CE8[guard->step][0] << 16;
            else
                enemy->speed.x.fixed = -(gUnk_08304CE8[guard->step][0] << 16);
            enemy->speed.y.fixed = enemy->fallSpeed = gUnk_08304CE8[guard->step][1] << 16;
            if (enemy->speed.y.fixed < 0)
                Sub_0801C88C(enemy);
            else
                Sub_0801C9B4(enemy);
            guard->step++;
        }
        else
        {
            Sub_08029E54(0x50);
            Sub_08010A64(3, 0, 1, 0);
            guard->brokenLevel = 4;
            ENEMY_PHASE(enemy) = GUARD_OPEN;
            ENEMY_TIMER(enemy) = 120;
        }
    }
    return 1;
}

// 0x080580EC
s32 Sub_080580EC(struct Enemy *enemy, struct Guard *guard)
{
    if (--ENEMY_TIMER(enemy) == 0)
    {
        guard->brokenLevel = 0;
        guard->stance = GUARD_STANCE_MAX;
        ENEMY_PHASE(enemy) = GUARD_STOMP_START;
        Sub_08058E08(guard);
        Sub_08018E94(gUnk_082347CC, guard->paletteOffset, 0x20);
    }
    else
    {
        if (enemy->direction == DIR_LEFT)
        {
            Sub_08012C08(&guard->weakSpot, &enemy->pos, 7, 10);
            guard->weakSpot.right += 14;
            guard->weakSpot.left += 14;
        }
        else
        {
            Sub_08012C08(&guard->weakSpot, &enemy->pos, 7, 10);
            guard->weakSpot.right -= 14;
            guard->weakSpot.left -= 14;
        }
        guard->weakSpot.top -= 7;
        guard->weakSpot.bottom -= 7;
        if (Sub_08019B88() == 0)
        {
            if (guard->glowStep == 0)
                Sub_08018E94(gUnk_082347CC, guard->paletteOffset, 0x20);
            else if (guard->glowStep == 3)
                Sub_08018E94(gUnk_08304BE8, guard->paletteOffset, 0x20);
            else if (guard->glowStep == 6)
                Sub_08018E94(gUnk_08304C08, guard->paletteOffset, 0x20);
            else if (guard->glowStep == 9)
                Sub_08018E94(gUnk_08304C28, guard->paletteOffset, 0x20);
            guard->glowStep++;
            guard->glowStep %= 10u;
        }
    }
    return 1;
}

// 0x080581E0
s32 Sub_080581E0(struct Enemy *enemy, struct Guard *guard)
{
    ENEMY_TIMER(enemy) = 45;
    ENEMY_PHASE(enemy) = GUARD_HURT;
    Sub_08029E54(0x3D);
    return 1;
}

// 0x080581FC
s32 Sub_080581FC(struct Enemy *enemy, struct Guard *guard)
{
    if (--ENEMY_TIMER(enemy) == 0)
    {
        guard->brokenLevel = 0;
        guard->stance = GUARD_STANCE_MAX;
        ENEMY_PHASE(enemy) = GUARD_WALK;
    }
    return 1;
}

// 0x08058228
s32 Sub_08058228(struct Enemy *enemy, struct Guard *guard)
{
    enemy->speed.x.fixed = 0;
    enemy->speed.y.fixed = 0;
    ENEMY_PHASE(enemy) = GUARD_STOMP;
    ENEMY_TIMER(enemy) = 5;
    guard->step = 0;
    return 1;
}

// 0x0805824C
s32 Sub_0805824C(struct Enemy *enemy, struct Guard *guard)
{
    struct Enemy *wave;

    if (--ENEMY_TIMER(enemy) == 0)
    {
        wave = Sub_0801B2C4(enemy, ENEMY_TYPE_GUARD_WAVE, 0, enemy->pos.x, enemy->pos.y);
        wave->direction = enemy->direction;
        ENEMY_WORK(wave, GuardWave)->guard = enemy;
        ENEMY_TIMER(enemy) = 30;
        ENEMY_PHASE(enemy) = GUARD_STOMP_END;
        Sub_08029E54(0x114);
    }
    return 1;
}

// 0x080582A4
s32 Sub_080582A4(struct Enemy *enemy, struct Guard *guard)
{
    if (guard->body->anim.event == ANIM_EVENT_END)
    {
        Sub_08058E08(guard);
        ENEMY_PHASE(enemy) = GUARD_WALK;
        Sub_08058E70(enemy, guard);
    }
    else
    {
        if (guard->step == guard->body->anim.index)
        {
            if (enemy->direction == DIR_LEFT)
                enemy->speed.x.fixed = gUnk_08304CF8[guard->body->anim.index][0] << 16;
            else
                enemy->speed.x.fixed = -(gUnk_08304CF8[guard->body->anim.index][0] << 16);
            enemy->speed.y.fixed = enemy->fallSpeed = gUnk_08304CF8[guard->body->anim.index][1] << 16;
            if (enemy->speed.y.fixed < 0)
                Sub_0801C88C(enemy);
            else
                Sub_0801C9B4(enemy);
            guard->step++;
        }
        if (guard->step == 6)
        {
            Sub_08029E54(0x50);
            Sub_08010A64(3, 0, 1, 0);
        }
    }
    return 1;
}

// 0x0805835C
s32 Sub_0805835C(struct Enemy *enemy, struct Guard *guard)
{
    Sub_0801B0B4(enemy->index);
    ENEMY_TIMER(enemy) = 1;
    ENEMY_PHASE(enemy) = GUARD_REMOVE;
    return 1;
}

// 0x0805837C
s32 Sub_0805837C(struct Enemy *enemy, struct Guard *guard)
{
    if (--ENEMY_TIMER(enemy) == 0)
    {
        Sub_0801BE28(enemy);
        Sub_0801B1C4(enemy);
        return 0;
    }
    return 1;
}

// 0x080583A8
s32 Sub_080583A8(struct Enemy *enemy, struct Guard *guard)
{
    enemy->speed.x.fixed = 0;
    if (Sub_0801CE10(enemy) == TRUE)
    {
        guard->brokenLevel = 0;
        guard->stance = GUARD_STANCE_MAX;
        ENEMY_PHASE(enemy) = GUARD_WALK;
        Sub_08058E70(enemy, guard);
    }
    return 1;
}

// 0x080583D8
s32 Sub_080583D8(struct Enemy *enemy, struct Guard *guard)
{
    u8 bounces = guard->bounces;
    bool32 landed = Sub_0801CBA0(enemy, &guard->bounces);

    if (bounces != guard->bounces)
    {
        Sub_08029E54(0x50);
        Sub_08010A64(1, 0, 1, 0);
    }
    if (landed == TRUE || guard->bounces == 2)
    {
        guard->brokenLevel = 0;
        guard->stance = GUARD_STANCE_MAX;
        ENEMY_TIMER(enemy) = 35;
        ENEMY_PHASE(enemy) = GUARD_LANDED;
        Sub_08058E70(enemy, guard);
    }
    return 1;
}

// 0x08058430
s32 Sub_08058430(struct Enemy *enemy, struct Guard *guard)
{
    u8 bounces = guard->bounces;
    bool32 landed = Sub_0801CBA0(enemy, &guard->bounces);

    if (bounces != guard->bounces)
    {
        Sub_08029E54(0x50);
        Sub_08010A64(3, 0, 1, 0);
    }
    if (landed == TRUE && guard->body->anim.event == ANIM_EVENT_END)
        ENEMY_PHASE(enemy) = GUARD_WALK;
    return 1;
}

// ---------------------------------------------------------------- Enemy class

// 0x08058474
void Sub_08058474(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    struct MapOffset pos;

    ENEMY_PHASE(enemy) = GUARD_INIT;
    ENEMY_ANIM(enemy) = 0xFF;
    Sub_0801AED0(enemy, 8);
    guard->muzzle = Sub_0801AF20(enemy, 2);
    guard->gun = Sub_0801AF20(enemy, 1);
    guard->shield = Sub_0801AF20(enemy, 2);
    guard->body = Sub_0801AF20(enemy, 2);
    guard->muzzle->priority = 0x96;
    guard->gun->priority = 0x97;
    guard->shield->priority = 0x98;
    guard->body->priority = 0x99;
    guard->body->oam.bits.paletteNum = Sub_08012810(29);
    guard->gun->oam.bits.paletteNum = Sub_08012810(29);
    guard->shield->oam.bits.paletteNum = Sub_08012810(30);
    guard->muzzle->oam.bits.paletteNum = Sub_08012810(30);
    guard->paletteOffset = Sub_080C38EC(guard->body->oam.bits.paletteNum, 1);
    guard->stance = GUARD_STANCE_MAX;
    guard->brokenLevel = 0;
    guard->immuneTimer = 0;
    Sub_08012C08(&enemy->body, &enemy->pos, 10, 12);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 11, 13);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 12, 13);
    enemy->drillRect.top -= 10;
    enemy->drillRect.bottom -= 10;

    Sub_080117BC(enemy->gs, &pos);
    if (pos.x < enemy->pos.x)
        enemy->direction = DIR_LEFT;
    else
        enemy->direction = DIR_RIGHT;
    guard->gun->hidden = TRUE;
    Sub_08058B34(enemy, guard);
    guard->muzzle->hidden = TRUE;
    Sub_08058B44(enemy, guard);
    Sub_08058B74(enemy, guard);
    Sub_08058E70(enemy, guard);
}

// 0x080585D8
void Sub_080585D8(struct Enemy *enemy)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    struct SpriteObj *body = guard->body;
    struct SpriteObj *gun = guard->gun;
    struct SpriteObj *shield = guard->shield;
    struct SpriteObj *muzzle = guard->muzzle;

    Sub_0801B064(body);
    Sub_0801B064(gun);
    Sub_0801B064(shield);
    Sub_0801B064(muzzle);
}

// 0x08058604
void Sub_08058604(struct Enemy *enemy)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    u8 anim;

    enemy->prevPos = enemy->pos;
    if (!enemy->drillTouching)
        Sub_080561A4(enemy);
    Sub_08058E30(guard);
    if (Sub_0801BBE4(enemy) && Sub_08058D70(enemy, guard))
    {
        Sub_0801CC9C(enemy, &guard->bounces);
        Sub_08058E08(guard);
        Sub_08029E54(0x78);
        ENEMY_PHASE(enemy) = GUARD_THROWN;
    }
    if (Sub_08058DC0(enemy) == TRUE)
    {
        Sub_0801CE04(enemy);
        ENEMY_PHASE(enemy) = GUARD_FALL;
    }
    if (gUnk_08304C48[ENEMY_PHASE(enemy)].func(enemy, guard) == 0)
        return;

    Sub_0801AEF0(enemy, guard->body);
    Sub_08058B34(enemy, guard);
    Sub_08058B44(enemy, guard);
    Sub_08058B74(enemy, guard);
    SHOW_IF_NEAR(enemy, guard->shield);
    SHOW_IF_NEAR(enemy, guard->gun);
    if (!guard->muzzle->hidden && Sub_08048AE8(enemy->gs, guard->muzzle, 16, 16) == FALSE)
        guard->muzzle->hidden = TRUE;

    anim = ENEMY_ANIM(enemy);
    if (enemy->direction == DIR_LEFT)
        ENEMY_ANIM(enemy) = gUnk_08304C48[ENEMY_PHASE(enemy)].animLeft;
    else
        ENEMY_ANIM(enemy) = gUnk_08304C48[ENEMY_PHASE(enemy)].animRight;
    if (ENEMY_ANIM(enemy) != anim)
    {
        SpriteAnim_Start(guard->body, 0, 0);
        SpriteAnim_Start(guard->shield, 0, 0);
    }

    if (ENEMY_PHASE(enemy) == GUARD_SHOOT || ENEMY_PHASE(enemy) == GUARD_RECOVER)
    {
        if (enemy->direction == DIR_LEFT)
        {
            SpriteAnimOffset_Update(guard->gun, gUnk_083093C8[0], 0);
            SpriteAnimOffset_Update(guard->muzzle, gUnk_08309410[0], 0);
        }
        else
        {
            SpriteAnimOffset_Update(guard->gun, gUnk_083093C8[1], 0);
            SpriteAnimOffset_Update(guard->muzzle, gUnk_08309410[1], 0);
        }
        if (guard->gun->anim.event == ANIM_EVENT_END)
            guard->gun->hidden = TRUE;
    }
    else
    {
        guard->gun->hidden = TRUE;
        guard->muzzle->hidden = TRUE;
    }
    SpriteAnimOffset_Update(guard->shield, gUnk_08309738[ENEMY_ANIM(enemy)], 0);
    SpriteAnim_Update(guard->body, gUnk_083092C0[ENEMY_ANIM(enemy)]);
    Sub_0801C010(enemy, (u32)&guard->flash);
    Sub_0801B09C(guard->body, gUnk_08304C48[ENEMY_PHASE(enemy)].hurts == FALSE);
}

// 0x08058824
void Sub_08058824(struct Enemy *enemy)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);

    Sub_0801BF48(&guard->savedAnims[0], guard->body);
    Sub_0801BF48(&guard->savedAnims[1], guard->shield);
    Sub_0801BF48(&guard->savedAnims[2], guard->gun);
    Sub_0801BF48(&guard->savedAnims[3], guard->muzzle);
    Sub_0801B064(guard->body);
    Sub_0801B064(guard->shield);
    Sub_0801B064(guard->gun);
    Sub_0801B064(guard->muzzle);
}

// 0x08058870
void Sub_08058870(struct Enemy *enemy)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);

    guard->body = Sub_0801AF20(enemy, 2);
    guard->shield = Sub_0801AF20(enemy, 2);
    guard->gun = Sub_0801AF20(enemy, 1);
    guard->muzzle = Sub_0801AF20(enemy, 2);
    guard->muzzle->priority = 0x96;
    guard->gun->priority = 0x97;
    guard->shield->priority = 0x98;
    guard->body->priority = 0x99;
    Sub_0801BF58(&guard->savedAnims[0], guard->body);
    Sub_0801BF58(&guard->savedAnims[1], guard->shield);
    Sub_0801BF58(&guard->savedAnims[2], guard->gun);
    Sub_0801BF58(&guard->savedAnims[3], guard->muzzle);
    guard->body->oam.bits.paletteNum = Sub_08012810(29);
    guard->gun->oam.bits.paletteNum = Sub_08012810(29);
    guard->shield->oam.bits.paletteNum = Sub_08012810(30);
    guard->muzzle->oam.bits.paletteNum = Sub_08012810(30);
    SpriteAnim_ApplyFrame(guard->body, gUnk_083092C0[ENEMY_ANIM(enemy)]);
    SpriteAnimOffset_ApplyFrame(guard->shield, gUnk_08309738[ENEMY_ANIM(enemy)], 0);
    SHOW_IF_NEAR(enemy, guard->shield);
    SHOW_IF_NEAR(enemy, guard->gun);
    if (!guard->muzzle->hidden && Sub_08048AE8(enemy->gs, guard->gun, 16, 16) == FALSE)
        guard->gun->hidden = TRUE;

    if (ENEMY_PHASE(enemy) == GUARD_SHOOT || ENEMY_PHASE(enemy) == GUARD_RECOVER)
    {
        if (enemy->direction == DIR_LEFT)
        {
            SpriteAnimOffset_ApplyFrame(guard->gun, gUnk_083093C8[0], 0);
            SpriteAnimOffset_ApplyFrame(guard->muzzle, gUnk_08309410[0], 0);
        }
        else
        {
            SpriteAnimOffset_ApplyFrame(guard->gun, gUnk_083093C8[1], 0);
            SpriteAnimOffset_ApplyFrame(guard->muzzle, gUnk_08309410[1], 0);
        }
        if (guard->gun->anim.event == ANIM_EVENT_END)
            guard->gun->hidden = TRUE;
    }
    else
    {
        guard->gun->hidden = TRUE;
    }
    guard->muzzle->hidden = TRUE;
    Sub_0801AEF0(enemy, guard->body);
}

// 0x08058A40
u32 Sub_08058A40(struct Enemy *enemy, struct EnemyHit *hit)
{
    if (!gUnk_08304C48[ENEMY_PHASE(enemy)].hurts)
        return 0;
    Sub_0801C128(enemy, hit, 0);
    Sub_08029E54(0x4B);
    return 1;
}

// 0x08058A78
u32 Sub_08058A78(struct Enemy *enemy, struct DrillHit *hit)
{
    bool32 blocked = FALSE;
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    s32 hitDirection = hit->direction;
    s32 playerDirection = Sub_080304C8(enemy->gs);
    s32 canAttach = Sub_080562A8(enemy);

    if (hitDirection == 1)
        blocked = TRUE;
    if (playerDirection == 1 || enemy->direction != playerDirection)
        blocked = TRUE;
    if (ENEMY_PHASE(enemy) < GUARD_OPEN || ENEMY_PHASE(enemy) > GUARD_HURT)
        blocked = TRUE;

    if (blocked == TRUE || canAttach == 0)
    {
        if (Sub_080561A4(enemy) != 0)
        {
            Sub_080323AC(enemy->gs, 0, 5);
            Sub_08029E54(0x17);
        }
        return 0;
    }
    if (enemy->hitPoints <= 0)
    {
        Sub_080323AC(enemy->gs, 0, 5);
        Sub_08029E54(0x17);
    }
    else
    {
        Sub_08056294(enemy, &guard->weakSpot);
    }
    return 1;
}

// 0x08058B24
u32 Sub_08058B24(struct Enemy *enemy, struct DrillHit *hit)
{
    return Sub_08058B84(enemy, hit);
}

// 0x08058B30
u32 Sub_08058B30(struct Enemy *enemy)
{
    return 0;
}

// ---------------------------------------------------------------- Helpers

// 0x08058B34
void Sub_08058B34(struct Enemy *enemy, struct Guard *guard)
{
    guard->gun->x = enemy->pos.x;
    guard->gun->y = enemy->pos.y;
}

// 0x08058B44
void Sub_08058B44(struct Enemy *enemy, struct Guard *guard)
{
    if (enemy->direction == DIR_LEFT)
        guard->muzzle->x = enemy->pos.x - 22;
    else
        guard->muzzle->x = enemy->pos.x + 22;
    guard->muzzle->y = enemy->pos.y + 5;
}

// 0x08058B74
void Sub_08058B74(struct Enemy *enemy, struct Guard *guard)
{
    guard->shield->x = enemy->pos.x;
    guard->shield->y = enemy->pos.y;
}

// 0x08058B84
u32 Sub_08058B84(struct Enemy *enemy, struct DrillHit *hit)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    s16 x, y;
    struct MapOffset pos;
    s32 damage = hit->damage;
    u32 id = hit->id;
    u32 oldHitPoints;
    s32 hitPoints;
    s32 maxHitPoints;

    Sub_080117FC(enemy->gs, 8);
    Sub_0801BFE4(enemy, (u32)&guard->flash, 0);
    if ((u32)hit->direction <= 1)
        return 0;
    if (Sub_08058E1C(guard))
    {
        Sub_080117FC(enemy->gs, 0x80);
        return 0;
    }

    Sub_080117BC(enemy->gs, &pos);
    if (guard->brokenLevel != 4)
    {
        if (id == enemy->lastHitId)
            Sub_08029E54(0x4B);
        if ((enemy->direction == DIR_LEFT && pos.x < enemy->pos.x) || (enemy->direction == DIR_RIGHT && pos.x > enemy->pos.x))
        {
            guard->stanceTimer = 5;
            if (guard->stance == GUARD_STANCE_MAX && guard->brokenLevel == 0)
            {
                ENEMY_PHASE(enemy) = GUARD_PUSHED;
                return 0;
            }
            oldHitPoints = (u16)guard->stance;
            guard->stance = oldHitPoints - damage;
        }
        else
        {
            Sub_080117FC(enemy->gs, 0x80);
            return 0;
        }
    }
    else
    {
        if (id == enemy->lastHitId)
            return 0;
        enemy->lastHitId = id;
        if ((enemy->direction == DIR_LEFT && pos.x > enemy->pos.x) || (enemy->direction == DIR_RIGHT && pos.x < enemy->pos.x))
        {
            oldHitPoints = (u16)enemy->hitPoints;
            enemy->hitPoints = oldHitPoints - damage;
            hitPoints = enemy->hitPoints;
            maxHitPoints = enemy->maxHitPoints;
            Sub_0801BEE4(enemy, hit, &x, &y);
            Sub_0801D848(enemy->pos.x + x, enemy->pos.y + y, oldHitPoints, hitPoints, maxHitPoints);
            ENEMY_PHASE(enemy) = GUARD_HURT_START;
        }
        else
        {
            Sub_080117FC(enemy->gs, 0x80);
            return 0;
        }
    }

    if (enemy->hitPoints <= 0)
    {
        enemy->hitPoints = 0;
        Sub_0802BC48(enemy->gs, &enemy->pos, 0, 0, 5);
        enemy->state |= ENEMY_STATE_DEAD;
        Sub_0801D848(enemy->pos.x + x, enemy->pos.y + y, oldHitPoints, enemy->hitPoints, enemy->maxHitPoints);
        Sub_0801BF10(enemy->gs, &enemy->pos);
        Sub_080117FC(enemy->gs, 0x10);
        Sub_0801BE08(enemy);
        ENEMY_PHASE(enemy) = GUARD_DYING;
        return 2;
    }
    return 1;
}

// 0x08058D70
// The player stands behind the open guard.
bool32 Sub_08058D70(struct Enemy *enemy, struct Guard *guard)
{
    struct MapOffset pos;

    Sub_080117BC(enemy->gs, &pos);
    if (guard->brokenLevel == 4
     && ((enemy->direction == DIR_LEFT && pos.x > enemy->pos.x) || (enemy->direction == DIR_RIGHT && pos.x < enemy->pos.x)))
        return TRUE;
    return FALSE;
}

// 0x08058DC0
bool32 Sub_08058DC0(struct Enemy *enemy)
{
    if (ENEMY_PHASE(enemy) == GUARD_LANDED || ENEMY_PHASE(enemy) == GUARD_FALL || ENEMY_PHASE(enemy) == GUARD_THROWN
     || ENEMY_PHASE(enemy) == GUARD_HURT_START || ENEMY_PHASE(enemy) == GUARD_HURT
     || ENEMY_PHASE(enemy) == GUARD_STOMP_END || ENEMY_PHASE(enemy) == GUARD_PUSHED_3)
        return FALSE;
    if (enemy->hitPoints > 0 && Sub_0801C548(enemy) == FALSE)
        return TRUE;
    return FALSE;
}

// 0x08058E08
void Sub_08058E08(struct Guard *guard)
{
    if (guard->immuneTimer == 0)
        guard->immuneTimer = 60;
}

// 0x08058E1C
bool32 Sub_08058E1C(struct Guard *guard)
{
    if (guard->immuneTimer != 0)
        return TRUE;
    return FALSE;
}

// 0x08058E30
void Sub_08058E30(struct Guard *guard)
{
    if (guard->immuneTimer != 0)
        guard->immuneTimer--;
    else
        guard->immuneTimer = 0;
}

// 0x08058E48
void Sub_08058E48(struct Enemy *enemy, struct Guard *guard)
{
    if (enemy->direction == DIR_LEFT)
        enemy->speed.x.fixed = -0x10000;
    else
        enemy->speed.x.fixed = 0x10000;
    enemy->speed.y.fixed = 0;
}

// 0x08058E70
void Sub_08058E70(struct Enemy *enemy, struct Guard *guard)
{
    s16 left;
    s16 right;

    if (enemy->direction == DIR_LEFT)
    {
        left = enemy->pos.x - 0x60;
        right = enemy->pos.x + 0x20;
    }
    else
    {
        left = enemy->pos.x - 0x20;
        right = enemy->pos.x + 0x60;
    }
    Sub_08012B84(&guard->area, left, 0, right, 0x200);
}
