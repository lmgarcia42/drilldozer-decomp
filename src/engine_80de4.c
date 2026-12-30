#include "engine_80de4.h"

#define DIR_LEFT  2
#define DIR_RIGHT 3

#define SOUND_CHARGER 250

#define PALETTE_TRAIL_1 83
#define PALETTE_TRAIL_2 84

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);      // Player position
extern s32 Sub_080175B8(struct GameState *gs);                              // Drill direction or -1
extern s32 Sub_08017604(struct GameState *gs, struct Vec2i *out);
extern void Sub_0801D848(s16 x, s16 y, u16 oldHitPoints, u16 hitPoints, u16 maxHitPoints);
extern void Sub_0802AF60(struct GameState *gs);
extern void Sub_0802BC48(struct GameState *gs, const struct MapOffset *pos, s32 countA, s32 countB, s32 countC);
extern void Sub_0802E7C4(struct GameState *gs, struct MapOffset *out);
extern void Sub_080B1850(s32 x, s32 y, s32 kind);                           // Dust

// 0x08080DE4
void Sub_08080DE4(struct Enemy *enemy, struct ChargerWork *work)
{
    s16 ranges[3];
    u16 range;
    s16 left;
    s16 right;

    memcpy(ranges, gUnk_0838E730, sizeof(ranges));
    switch (ENEMY_PHASE(enemy))
    {
    case CHARGER_AIM:
    case CHARGER_DASH:
    case CHARGER_RECOVER:
    case CHARGER_LEAP_WINDUP:
        if (work->angry)
            range = ranges[work->range];
        else
            range = ranges[work->range];
        break;
    case CHARGER_DASH_WINDUP:
    case CHARGER_LEAP:
    case CHARGER_LEAP_OVER:
    default:
        range = 108;
        break;
    }
    if (enemy->direction == DIR_LEFT)
    {
        left = enemy->pos.x - range;
        right = enemy->pos.x + 32;
    }
    else
    {
        left = enemy->pos.x - 32;
        right = enemy->pos.x + range;
    }
    Sub_08012B84(&work->area, left, 0, right, 512);
}

// 0x08080EAC
void Sub_08080EAC(struct Enemy *enemy, struct ChargerWork *work)
{
    s32 speed;

    switch (ENEMY_PHASE(enemy))
    {
    case CHARGER_AIM:
    case CHARGER_DASH:
    case CHARGER_RECOVER:
    case CHARGER_LEAP_WINDUP:
        speed = work->angry ? 0x60000 : 0x50000;
        break;
    default:
        speed = 0x18000;
        break;
    }
    if (enemy->direction != DIR_LEFT && enemy->direction != DIR_RIGHT)
    {
        enemy->direction = DIR_LEFT;
        work->facing = DIR_LEFT;
    }
    if (enemy->direction == DIR_LEFT)
        enemy->speed.x.fixed = -speed;
    else
        enemy->speed.x.fixed = speed;
    enemy->speed.y.fixed = 0;
}

// 0x08080F10
void Sub_08080F10(struct Enemy *enemy, struct ChargerWork *work)
{
    if (work->sprite->anim.timer == 1)
    {
        if (enemy->direction == DIR_LEFT)
            enemy->speed.x.fixed = gUnk_0838E738[work->sprite->anim.index].x << 16;
        else
            enemy->speed.x.fixed = -(gUnk_0838E738[work->sprite->anim.index].x << 16);
        enemy->speed.y.fixed = gUnk_0838E738[work->sprite->anim.index].y << 16;
    }
    else
    {
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = 0;
    }
}

// 0x08080F74
void Sub_08080F74(struct Enemy *enemy, struct ChargerWork *work, u32 phase, u32 prevPhase)
{
    ENEMY_PHASE(enemy) = phase;
    work->prevPhase = prevPhase;
}

// 0x08080F7C
u32 Sub_08080F7C(struct Enemy *enemy, struct ChargerWork *work, u8 phase)
{
    u32 ret;

    work->step = 0;
    work->soundPlayed = 0;
    if (phase == CHARGER_HOP && work->lastPhase == CHARGER_LEAP_OVER)
    {
        work->lastPhase = 0;
        work->hopCount = Mod(Random(), 3);
    }
    ret = phase;
    if (ret == CHARGER_PREVIOUS)
        ret = work->prevPhase;
    return ret;
}

// 0x08080FBC
bool32 Sub_08080FBC(struct Enemy *enemy)
{
    if (ENEMY_PHASE(enemy) != CHARGER_FALL
     && ENEMY_PHASE(enemy) != CHARGER_START_WALK
     && ENEMY_PHASE(enemy) != CHARGER_DASH_WINDUP
     && ENEMY_PHASE(enemy) != CHARGER_LEAP_OVER
     && ENEMY_PHASE(enemy) != CHARGER_HURT
     && ENEMY_PHASE(enemy) != CHARGER_HURT_2
     && ENEMY_PHASE(enemy) != CHARGER_HELD
     && ENEMY_PHASE(enemy) != CHARGER_HOP
     && ENEMY_PHASE(enemy) != CHARGER_LEAP
     && enemy->hitPoints > 0
     && !Sub_0801C548(enemy))
        return TRUE;
    return FALSE;
}

// 0x08081008
bool32 Sub_08081008(struct Enemy *enemy)
{
    struct MapRect range;
    struct MapRect player;

    if (enemy->direction == DIR_LEFT)
        Sub_08012B84(&range, enemy->pos.x - 102, enemy->pos.y - 16, enemy->pos.x, enemy->pos.y + 16);
    else
        Sub_08012B84(&range, enemy->pos.x, enemy->pos.y - 16, enemy->pos.x + 102, enemy->pos.y + 16);
    Sub_0802E57C(enemy->gs, &player);
    return Sub_08012D78(&player, &range);
}

// 0x08081080
bool32 Sub_08081080(struct Enemy *enemy)
{
    struct MapRect range;
    struct MapRect player;

    if (ENEMY_PHASE(enemy) != CHARGER_START_WALK
     && ENEMY_PHASE(enemy) != CHARGER_WALK
     && ENEMY_PHASE(enemy) != CHARGER_DASH_WINDUP
     && ENEMY_PHASE(enemy) != CHARGER_LEAP_WINDUP)
        return FALSE;
    if (enemy->direction == DIR_LEFT)
        Sub_08012B84(&range, enemy->pos.x - 57, enemy->pos.y - 16, enemy->pos.x, enemy->pos.y + 16);
    else
        Sub_08012B84(&range, enemy->pos.x, enemy->pos.y - 16, enemy->pos.x + 57, enemy->pos.y + 16);
    Sub_0802E57C(enemy->gs, &player);
    return Sub_08012D78(&player, &range);
}

// 0x0808110C
bool32 Sub_0808110C(struct Enemy *enemy, struct ChargerWork *work)
{
    if (ENEMY_PHASE(enemy) == CHARGER_START_WALK
     || ENEMY_PHASE(enemy) == CHARGER_WALK
     || ENEMY_PHASE(enemy) == CHARGER_AIM
     || ENEMY_PHASE(enemy) == CHARGER_DASH
     || ENEMY_PHASE(enemy) == CHARGER_RECOVER
     || ENEMY_PHASE(enemy) == CHARGER_LEAP_WINDUP
     || ENEMY_PHASE(enemy) == CHARGER_DASH_WINDUP
     || ENEMY_PHASE(enemy) == CHARGER_HURT
     || ENEMY_PHASE(enemy) == CHARGER_HURT_2
     || ENEMY_PHASE(enemy) == CHARGER_HELD
     || ENEMY_PHASE(enemy) == CHARGER_STUNNED
     || ENEMY_PHASE(enemy) == CHARGER_LEAP)
    {
        work->trailVisible = 0;
        return FALSE;
    }
    work->trailVisible = 1;
    return TRUE;
}

// 0x0808115C
bool32 Sub_0808115C(struct Enemy *enemy, struct ChargerWork *work)
{
    if (!work->playerDrilling || Sub_080175B8(enemy->gs) != -1)
        return FALSE;
    return TRUE;
}

// 0x08081180
bool32 Sub_08081180(struct Enemy *enemy, struct ChargerWork *work)
{
    Sub_08080EAC(enemy, work);
    Sub_08080DE4(enemy, work);
    ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_WALK);
    return TRUE;
}

// 0x080811A8
bool32 Sub_080811A8(struct Enemy *enemy, struct ChargerWork *work)
{
    if (Sub_08081008(enemy))
    {
        ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_AIM);
    }
    else
    {
        Sub_08080EAC(enemy, work);
        if (!Sub_0801C340(enemy))
        {
            Sub_0801C17C(enemy);
            Sub_08080DE4(enemy, work);
        }
        else if (Sub_0801C72C(enemy, &work->area) == TRUE)
        {
            Sub_0801C17C(enemy);
            Sub_08080DE4(enemy, work);
        }
    }
    return TRUE;
}

// 0x08081210
bool32 Sub_08081210(struct Enemy *enemy, struct ChargerWork *work)
{
    enemy->speed.x.fixed = 0;
    if (Sub_0801CE10(enemy) == TRUE)
        ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_PREVIOUS);
    return TRUE;
}

// 0x0808123C
bool32 Sub_0808123C(struct Enemy *enemy, struct ChargerWork *work)
{
    struct MapOffset pos;

    if (work->hopCount > 2)
    {
        work->hopCount = 0;
        ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_START_WALK);
        return TRUE;
    }
    if (work->step == 0)
    {
        Sub_080117BC(enemy->gs, &pos);
        work->facing = enemy->direction;
        if (pos.x < enemy->pos.x)
            enemy->direction = DIR_LEFT;
        else
            enemy->direction = DIR_RIGHT;
        work->step++;
    }
    if (work->sprite->anim.event == ANIM_EVENT_STOP)
    {
        if (!work->soundPlayed)
        {
            work->soundPlayed = 1;
            Sub_08029E54(SOUND_CHARGER);
        }
        Sub_08080DE4(enemy, work);
        ENEMY_TIMER(enemy) = 0;
        if (++work->hopCount != 0 && !Sub_0801C548(enemy))
        {
            Sub_0801CE04(enemy);
            Sub_08080F74(enemy, work, CHARGER_FALL, ENEMY_PHASE(enemy));
        }
    }
    else
    {
        Sub_08080F10(enemy, work);
        if (enemy->speed.y.fixed < 0)
            Sub_0801C88C(enemy);
        else
            Sub_0801C9B4(enemy);
        ENEMY_TIMER(enemy)++;
    }
    return TRUE;
}

// 0x0808131C
bool32 Sub_0808131C(struct Enemy *enemy, struct ChargerWork *work)
{
    u32 delay = 10;

    if (work->angry)
        delay = 5;
    if (ENEMY_TIMER(enemy) >= delay)
    {
        ENEMY_TIMER(enemy) = 0;
        Sub_08080DE4(enemy, work);
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = 0;
        work->unk13 = 0;
        work->playerDrilling = FALSE;
        work->waitTime = 0;
        switch (Sub_080175B8(enemy->gs))
        {
        case 0:
            work->attackCount = 0;
            work->leaps = 0;
            work->playerDrilling = TRUE;
            break;
        case 2:
        case 3:
            work->attackCount = 0;
            work->leaps = 1;
            work->playerDrilling = TRUE;
            break;
        default:
            if (work->attackCount == 0)
            {
                if (Mod(Random(), 100) < 50)
                    work->leaps = 1;
                else
                    work->leaps = 0;
                work->attackCount++;
            }
            else if (work->attackCount == 1)
            {
                work->leaps ^= 1;
                work->attackCount = 0;
            }
            break;
        }
        if (work->leaps)
        {
            work->waitTime = gUnk_0838E754[Mod(Random(), 3)] - 20;
            ENEMY_TIMER(enemy) = 10 >> work->angry;
            ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_LEAP_WINDUP);
        }
        else
        {
            work->waitTime = gUnk_0838E754[Mod(Random(), 3)];
            ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_DASH_WINDUP);
        }
        work->range = Mod(Random(), 3);
    }
    else
    {
        ENEMY_TIMER(enemy)++;
    }
    return TRUE;
}

// 0x08081480
bool32 Sub_08081480(struct Enemy *enemy, struct ChargerWork *work)
{
    s16 x = 0;
    s16 y = 0;
    s32 dir = DIR_RIGHT;

    if (Sub_0808115C(enemy, work) == TRUE)
    {
        ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_AIM);
        return TRUE;
    }
    if (++ENEMY_TIMER(enemy) > work->waitTime)
    {
        ENEMY_TIMER(enemy) = 10 >> work->angry;
        ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_DASH);
        return TRUE;
    }
    if (ENEMY_TIMER(enemy) % 3 == 0)
    {
        x = 2;
        y = 10;
    }
    else if (ENEMY_TIMER(enemy) % 4 == 0)
    {
        x = -8;
        y = 16;
    }
    else if (ENEMY_TIMER(enemy) % 5 == 0)
    {
        x = -5;
        y = 13;
    }
    if (enemy->direction == DIR_LEFT)
    {
        x = -x;
        dir = DIR_LEFT;
    }
    if (x != 0 || y != 0)
        Sub_080B1850((s16)(enemy->pos.x + x), (s16)(enemy->pos.y + y), dir);
    if (ENEMY_TIMER(enemy) <= 6)
    {
        enemy->speed.y.fixed = -0x10000;
        Sub_0801C88C(enemy);
    }
    return TRUE;
}

// 0x08081584
bool32 Sub_08081584(struct Enemy *enemy, struct ChargerWork *work)
{
    Sub_08080EAC(enemy, work);
    if (work->blocked == TRUE)
    {
        enemy->speed.x.fixed = 0;
        work->blocked = FALSE;
        if (++work->blockedTimer > 30)
        {
            work->blockedTimer = 0;
            ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_HOP);
            return TRUE;
        }
    }
    if (!work->soundPlayed)
    {
        work->soundPlayed = 1;
        Sub_08029E54(SOUND_CHARGER);
    }
    if (Sub_0801C72C(enemy, &work->area) == TRUE)
    {
        if (work->blockedTimer != 0)
        {
            work->blockedTimer = 0;
            ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_HOP);
        }
        else
        {
            Sub_08080DE4(enemy, work);
            ENEMY_TIMER(enemy) = 10;
            ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_RECOVER);
        }
    }
    return TRUE;
}

// 0x08081610
bool32 Sub_08081610(struct Enemy *enemy, struct ChargerWork *work)
{
    struct MapOffset pos;

    if (work->step != 0)
    {
        Sub_080117BC(enemy->gs, &pos);
        if (enemy->direction == DIR_LEFT)
        {
            if (work->playerPos.x > pos.x)
                enemy->speed.x.fixed = -0x50000;
            else if (work->playerPos.x < pos.x)
                enemy->speed.x.fixed = -0x20000;
            else
                enemy->speed.x.fixed = -0x40000;
        }
        else
        {
            if (work->playerPos.x < pos.x)
                enemy->speed.x.fixed = 0x50000;
            else if (work->playerPos.x > pos.x)
                enemy->speed.x.fixed = 0x20000;
            else
                enemy->speed.x.fixed = 0x40000;
        }
    }
    switch (work->step)
    {
    case 0:
        ENEMY_TIMER(enemy) = 0;
        Sub_080117BC(enemy->gs, &work->playerPos);
        if (enemy->direction == DIR_LEFT)
            enemy->speed.x.fixed = -0x40000;
        else
            enemy->speed.x.fixed = 0x40000;
        work->step++;
        // fallthrough
    case 1:
        if (ENEMY_TIMER(enemy) > 17)
        {
            ENEMY_TIMER(enemy) = 0;
            enemy->speed.x.fixed = 0;
            enemy->speed.y.fixed = 0;
            work->step++;
        }
        else
        {
            if (!work->soundPlayed)
            {
                work->soundPlayed = 1;
                Sub_08029E54(SOUND_CHARGER);
            }
            enemy->speed.y.fixed = -(gUnk_0838E758[ENEMY_TIMER(enemy)] << 16);
        }
        break;
    case 2:
        ENEMY_TIMER(enemy) = 0;
        work->step++;
        // fallthrough
    case 3:
        if (ENEMY_TIMER(enemy) > 7)
        {
            ENEMY_TIMER(enemy) = 0;
            enemy->speed.x.fixed = 0;
            enemy->speed.y.fixed = 0;
            work->step++;
        }
        else
        {
            enemy->speed.y.fixed = gUnk_0838E78A[ENEMY_TIMER(enemy)] << 16;
        }
        break;
    case 4:
        ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_RECOVER);
        break;
    }
    ENEMY_TIMER(enemy)++;
    if (enemy->speed.y.fixed < 0)
        Sub_0801C88C(enemy);
    else
        Sub_0801C9B4(enemy);
    return TRUE;
}

// 0x0808178C
bool32 Sub_0808178C(struct Enemy *enemy, struct ChargerWork *work)
{
    switch (work->step)
    {
    case 0:
        ENEMY_TIMER(enemy) = 0;
        work->step++;
        break;
    case 1:
        if (ENEMY_TIMER(enemy) > 10)
            ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_HOP);
        else
            ENEMY_TIMER(enemy)++;
        break;
    }
    return TRUE;
}

// 0x080817D0
bool32 Sub_080817D0(struct Enemy *enemy, struct ChargerWork *work)
{
    ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_HURT_2);
    return TRUE;
}

// 0x080817E8
bool32 Sub_080817E8(struct Enemy *enemy, struct ChargerWork *work)
{
    ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_HELD);
    return TRUE;
}

// 0x08081800
bool32 Sub_08081800(struct Enemy *enemy, struct ChargerWork *work)
{
    if (!enemy->drillHitting)
    {
        work->sprite->offsetX = 0;
        work->sprite->offsetY = 0;
        if (work->hitDirection != 1)
        {
            ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_HOP);
        }
        else
        {
            ENEMY_TIMER(enemy) = 30;
            ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_STUNNED);
        }
    }
    return TRUE;
}

// 0x08081850
bool32 Sub_08081850(struct Enemy *enemy, struct ChargerWork *work)
{
    if (--ENEMY_TIMER(enemy) == 0)
    {
        if (work->facing != enemy->direction)
        {
            enemy->direction = work->facing;
            work->facing = enemy->direction;
        }
        ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_START_WALK);
    }
    return TRUE;
}

// 0x08081894
bool32 Sub_08081894(struct Enemy *enemy, struct ChargerWork *work)
{
    Sub_0801B0B4(enemy->index);
    ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_DEAD);
    return TRUE;
}

// 0x080818B8
bool32 Sub_080818B8(struct Enemy *enemy, struct ChargerWork *work)
{
    Sub_0801BE28(enemy);
    Sub_0801B1C4(enemy);
    return FALSE;
}

// 0x080818D0
bool32 Sub_080818D0(struct Enemy *enemy, struct ChargerWork *work)
{
    return TRUE;
}

// 0x080818D4
bool32 Sub_080818D4(struct Enemy *enemy, struct ChargerWork *work)
{
    switch (work->step)
    {
    case 0:
        ENEMY_TIMER(enemy) = 0;
        if (enemy->direction == DIR_LEFT)
            enemy->speed.x.fixed = -0x50000;
        else
            enemy->speed.x.fixed = 0x50000;
        work->step++;
        // fallthrough
    case 1:
        if (ENEMY_TIMER(enemy) > 13)
        {
            ENEMY_TIMER(enemy) = 0;
            enemy->speed.x.fixed = 0;
            enemy->speed.y.fixed = 0;
            work->step++;
        }
        else
        {
            enemy->speed.y.fixed = -(gUnk_0838E7A0[ENEMY_TIMER(enemy)] << 16);
        }
        break;
    case 2:
        ENEMY_TIMER(enemy) = 0;
        if (enemy->direction == DIR_LEFT)
            enemy->speed.x.fixed = -0x50000;
        else
            enemy->speed.x.fixed = 0x50000;
        work->step++;
        // fallthrough
    case 3:
        if (ENEMY_TIMER(enemy) > 13)
        {
            ENEMY_TIMER(enemy) = 0;
            enemy->speed.x.fixed = 0;
            enemy->speed.y.fixed = 0;
            work->step++;
        }
        else
        {
            enemy->speed.y.fixed = gUnk_0838E7C8[ENEMY_TIMER(enemy)] << 16;
        }
        break;
    case 4:
        work->lastPhase = CHARGER_LEAP_OVER;
        ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_RECOVER);
        break;
    }
    ENEMY_TIMER(enemy)++;
    if (enemy->speed.y.fixed < 0)
        Sub_0801C88C(enemy);
    else
        Sub_0801C9B4(enemy);
    return TRUE;
}

// 0x080819EC
bool32 Sub_080819EC(struct Enemy *enemy, struct ChargerWork *work)
{
    if (Sub_0808115C(enemy, work) == TRUE)
        ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_AIM);
    else if (++ENEMY_TIMER(enemy) > work->waitTime)
        ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_LEAP);
    return TRUE;
}

// 0x08081A30
void Sub_08081A30(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct ChargerWork *work = ENEMY_WORK(enemy, ChargerWork);
    struct MapOffset pos;

    ENEMY_TIMER(enemy) = 0;
    ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_START_WALK);
    ENEMY_ANIM(enemy) = 0xFF;
    Sub_0801AED0(enemy, 13);
    Sub_08012C08(&enemy->body, &enemy->pos, 12, 13);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 12, 12);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 15, 12);
    work->sprite = Sub_0801AF20(enemy, 2);
    work->trail[0] = Sub_0801AF20(enemy, 2);
    work->trail[1] = Sub_0801AF20(enemy, 2);
    work->sprite->priority = 26;
    work->trail[0]->priority = work->sprite->priority + 1;
    work->trail[1]->priority = work->sprite->priority + 2;
    work->trail[0]->oam.bits.paletteNum = Sub_08012810(PALETTE_TRAIL_1);
    work->trail[1]->oam.bits.paletteNum = Sub_08012810(PALETTE_TRAIL_2);
    Sub_080117BC(enemy->gs, &pos);
    if (pos.x < enemy->pos.x)
        enemy->direction = DIR_LEFT;
    else
        enemy->direction = DIR_RIGHT;
    work->facing = enemy->direction;
    Sub_08080DE4(enemy, work);
    SpriteAnim_Start(work->sprite, 0, 0);
    SpriteAnim_Start(work->trail[0], 0, 0);
    SpriteAnim_Start(work->trail[1], 0, 0);
    if (enemy->direction == DIR_LEFT)
        ENEMY_ANIM(enemy) = gUnk_0838E610[ENEMY_PHASE(enemy)].animLeft;
    else
        ENEMY_ANIM(enemy) = gUnk_0838E610[ENEMY_PHASE(enemy)].animRight;
    SpriteAnimOffset_ApplyFrame(work->sprite, gUnk_083924C0[ENEMY_ANIM(enemy)], 0);
    SpriteAnimOffset_ApplyFrame(work->trail[0], gUnk_083924C0[ENEMY_ANIM(enemy)], 0);
    SpriteAnimOffset_ApplyFrame(work->trail[1], gUnk_083924C0[ENEMY_ANIM(enemy)], 0);
}

// 0x08081BB8
void Sub_08081BB8(struct Enemy *enemy)
{
    struct ChargerWork *work = ENEMY_WORK(enemy, ChargerWork);
    u8 oldAnim;

    if (Sub_08081080(enemy))
        Sub_08080F74(enemy, work, CHARGER_LEAP_OVER, CHARGER_START_WALK);
    if (Sub_08080FBC(enemy))
    {
        Sub_0801CE04(enemy);
        Sub_08080F74(enemy, work, CHARGER_FALL, ENEMY_PHASE(enemy));
    }
    if (!gUnk_0838E610[ENEMY_PHASE(enemy)].update(enemy, work))
        return;
    Sub_0801AEF0(enemy, work->sprite);
    if (Sub_0808110C(enemy, work) && Sub_0800DDD4(enemy->gs, &enemy->body))
    {
        if (work->trailTimer == 0)
            work->trailPos[0] = enemy->pos;
        else if (work->trailTimer == 2)
            work->trailPos[1] = work->trailPos[0];
        work->trail[0]->hidden = 0;
        work->trail[1]->hidden = 0;
        work->trail[0]->x = work->trailPos[0].x;
        work->trail[0]->y = work->trailPos[0].y;
        work->trail[1]->x = work->trailPos[1].x;
        work->trail[1]->y = work->trailPos[1].y;
        work->trailTimer++;
        work->trailTimer %= 4;
    }
    else
    {
        work->trailPos[0] = enemy->pos;
        work->trailPos[1] = enemy->pos;
        work->trail[0]->hidden = 1;
        work->trail[1]->hidden = 1;
    }
    oldAnim = ENEMY_ANIM(enemy);
    if (enemy->direction == DIR_LEFT)
        ENEMY_ANIM(enemy) = gUnk_0838E610[ENEMY_PHASE(enemy)].animLeft;
    else
        ENEMY_ANIM(enemy) = gUnk_0838E610[ENEMY_PHASE(enemy)].animRight;
    if (ENEMY_ANIM(enemy) != oldAnim)
    {
        SpriteAnim_Start(work->trail[0], 0, 0);
        SpriteAnim_Start(work->trail[1], 0, 0);
        SpriteAnim_Start(work->sprite, 0, 0);
        work->trailRestart = 1;
    }
    if (work->trailRestart)
    {
        if (work->trailAnimTimer == 0)
        {
            SpriteAnim_Start(work->trail[0], 0, 0);
        }
        else if (work->trailAnimTimer == 2)
        {
            SpriteAnim_Start(work->trail[1], 0, 0);
            work->trailRestart = 0;
        }
        work->trailAnimTimer++;
        work->trailAnimTimer %= 4;
    }
    SpriteAnimOffset_Update(work->sprite, gUnk_083924C0[ENEMY_ANIM(enemy)], 0);
    SpriteAnimOffset_Update(work->trail[0], gUnk_083924C0[ENEMY_ANIM(enemy)], 0);
    SpriteAnimOffset_Update(work->trail[1], gUnk_083924C0[ENEMY_ANIM(enemy)], 0);
    Sub_0801C010(enemy, (u32)&work->unk08);
}

// 0x08081D88
void Sub_08081D88(struct Enemy *enemy)
{
    struct ChargerWork *work = ENEMY_WORK(enemy, ChargerWork);

    Sub_0801B064(work->sprite);
    Sub_0801B064(work->trail[0]);
    Sub_0801B064(work->trail[1]);
}

// 0x08081DA8
u32 Sub_08081DA8(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct ChargerWork *work = ENEMY_WORK(enemy, ChargerWork);

    if (!gUnk_0838E610[ENEMY_PHASE(enemy)].hurtsPlayer)
        return 0;
    Sub_0801C128(enemy, hit, 0);
    ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_HOP);
    return 1;
}

// 0x08081DEC
u32 Sub_08081DEC(struct Enemy *enemy, struct DrillHit *hit)
{
    struct ChargerWork *work = ENEMY_WORK(enemy, ChargerWork);
    s32 damage = hit->damage;
    s32 id = hit->id;
    s16 *hitPoints = &enemy->hitPoints;
    s16 dx;
    s16 dy;
    struct Vec2i drillPos;
    struct MapOffset playerPos;
    s16 oldHitPoints;

    Sub_080117FC(enemy->gs, 8);
    if (ENEMY_PHASE(enemy) == CHARGER_DASH)
    {
        work->blocked = TRUE;
        Sub_0801BFE4(enemy, (u32)&work->unk08, 0);
        Sub_080117FC(enemy->gs, 0x80);
        return 0;
    }
    if (!gUnk_0838E610[ENEMY_PHASE(enemy)].drillable)
        return 0;
    if (work->trailVisible)
        return 0;
    if (*hitPoints < enemy->maxHitPoints / 2 && !work->angry)
    {
        Sub_0801BE28(enemy);
        work->angry = 1;
        work->sprite->tiles = gUnk_08392060;
        ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_HOP);
        SpriteAnim_Start(work->sprite, 0, 0);
        return 0;
    }
    if (id == enemy->lastHitId)
        return 0;
    enemy->lastHitId = id;
    work->hitDirection = hit->direction;
    Sub_08017604(enemy->gs, &drillPos);
    Sub_0802E7C4(enemy->gs, &playerPos);
    Sub_0801BF90(enemy);
    Sub_0802AF60(enemy->gs);
    oldHitPoints = enemy->hitPoints;
    enemy->hitPoints -= damage;
    {
        s32 hp = enemy->hitPoints;
        s32 maxHp = enemy->maxHitPoints;

        Sub_0801BEE4(enemy, hit, &dx, &dy);
        Sub_0801D848(enemy->pos.x + dx, enemy->pos.y + dy, oldHitPoints, hp, maxHp);
    }
    if (enemy->hitPoints <= 0 && ENEMY_PHASE(enemy) != CHARGER_DEAD)
    {
        enemy->hitPoints = 0;
        enemy->state |= ENEMY_STATE_DEAD;
        Sub_0801D848(enemy->pos.x + dx, enemy->pos.y + dy, oldHitPoints, enemy->hitPoints, enemy->maxHitPoints);
        Sub_0802BC48(enemy->gs, &enemy->pos, 0, 0, 5);
        Sub_080117FC(enemy->gs, 0x10);
        Sub_0801BE08(enemy);
        ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_DIE);
        return 2;
    }
    if (ENEMY_PHASE(enemy) != CHARGER_HURT
     && ENEMY_PHASE(enemy) != CHARGER_HURT_2
     && ENEMY_PHASE(enemy) != CHARGER_HELD)
        ENEMY_PHASE(enemy) = Sub_08080F7C(enemy, work, CHARGER_HURT);
    Sub_08029E54(SOUND_CHARGER);
    return 1;
}

// 0x08081FF0
void Sub_08081FF0(struct Enemy *enemy)
{
    struct ChargerWork *work = ENEMY_WORK(enemy, ChargerWork);

    work->oamPriority = work->sprite->oam.bits.priority;
    Sub_0801BF48(&work->anim, work->sprite);
    Sub_0801BF48(&work->trailAnims[0], work->trail[0]);
    Sub_0801BF48(&work->trailAnims[1], work->trail[1]);
    Sub_0801B064(work->sprite);
    Sub_0801B064(work->trail[0]);
    Sub_0801B064(work->trail[1]);
}

// 0x0808203C
void Sub_0808203C(struct Enemy *enemy)
{
    struct ChargerWork *work = ENEMY_WORK(enemy, ChargerWork);

    work->sprite = Sub_0801AF20(enemy, 2);
    work->trail[0] = Sub_0801AF20(enemy, 2);
    work->trail[1] = Sub_0801AF20(enemy, 2);
    work->sprite->priority = 26;
    work->trail[0]->priority = work->sprite->priority + 1;
    work->trail[1]->priority = work->sprite->priority + 2;
    work->trail[0]->oam.bits.paletteNum = Sub_08012810(PALETTE_TRAIL_1);
    work->trail[1]->oam.bits.paletteNum = Sub_08012810(PALETTE_TRAIL_2);
    work->sprite->oam.bits.priority = work->oamPriority;
    work->trail[0]->oam.bits.priority = work->oamPriority;
    work->trail[1]->oam.bits.priority = work->oamPriority;
    Sub_0801AEF0(enemy, work->sprite);
    work->trail[0]->hidden = work->sprite->hidden;
    work->trail[1]->hidden = work->sprite->hidden;
    if (work->angry)
        work->sprite->tiles = gUnk_08392060;
    Sub_0801BF58(&work->anim, work->sprite);
    Sub_0801BF58(&work->trailAnims[0], work->trail[0]);
    Sub_0801BF58(&work->trailAnims[1], work->trail[1]);
    SpriteAnimOffset_ApplyFrame(work->sprite, gUnk_083924C0[ENEMY_ANIM(enemy)], 0);
    SpriteAnimOffset_ApplyFrame(work->trail[0], gUnk_083924C0[ENEMY_ANIM(enemy)], 0);
    SpriteAnimOffset_ApplyFrame(work->trail[1], gUnk_083924C0[ENEMY_ANIM(enemy)], 0);
}

// 0x08082170
void Sub_08082170(struct Enemy *enemy, u32 priority)
{
    struct ChargerWork *work = ENEMY_WORK(enemy, ChargerWork);

    work->sprite->oam.bits.priority = priority;
    work->trail[0]->oam.bits.priority = priority;
    work->trail[1]->oam.bits.priority = priority;
}
