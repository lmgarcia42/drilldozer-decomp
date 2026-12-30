#include "engine_5e420.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void Sub_0800E044(struct GameState *gs, struct MapOffset *out);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern bool32 Sub_08010BE0(void);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern s32 Sub_0801295C(u16 type, u32 arg);
extern s32 Sub_08017604(struct GameState *gs, struct MapRect *out);
extern void Sub_08019D9C(u16 offset, u8 count, u8 level, u16 color);
extern void Sub_0802E7C4(struct GameState *gs, struct MapOffset *out);
extern bool32 Sub_0802F478(struct GameState *gs);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);
extern void Sub_080323AC(struct GameState *gs, s32 speedX, s32 speedY);
extern void Sub_0804CEDC(struct GameState *gs, const struct MapOffset *pos, s32 kind, s32 delay);
extern void Sub_0804D1C8(struct GameState *gs, const struct MapOffset *pos);
extern bool32 Sub_080561FC(struct Enemy *enemy);
extern void Sub_0807DC90(u8 id, s32 oldHp, s32 newHp);

#define MOVE_BY_SPEED(enemy)                                    \
{                                                               \
    (enemy)->fixedPos.x.fixed += (enemy)->speed.x.fixed;        \
    (enemy)->fixedPos.y.fixed += (enemy)->speed.y.fixed;        \
    (enemy)->pos.x = (enemy)->fixedPos.x.part.pixel;            \
    (enemy)->pos.y = (enemy)->fixedPos.y.part.pixel;            \
}

// 0x0805E420
void Sub_0805E420(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BossWork60144 *work = ENEMY_WORK(enemy, BossWork60144);
    s32 entry;

    Sub_0801AED0(enemy, gUnk_08323E6C.bottom);
    Sub_0801C194(enemy);
    Sub_08048618(&enemy->body, &enemy->pos, &gUnk_08323E6C);
    Sub_08048618(&enemy->hitRect, &enemy->pos, &gUnk_08323E74);
    enemy->drillRect = enemy->body;
    Sub_08048618(&work->gunRect, &enemy->pos, &gUnk_08323E84);
    Sub_0805FA5C(enemy, work);
    Sub_0805FBA4(enemy, work, 0, BOSS_PART_BODY);
    Sub_0805FBA4(enemy, work, 0, BOSS_PART_GUN);
    Sub_0805FCA0(enemy, work, FALSE);
    Sub_08060004(enemy, work);
    work->kind = spawn->param;
    entry = spawn->param >> 8;
    switch (entry)
    {
    case 0:
    default:
        Sub_080601E4(enemy, work, BOSS_STATE_INIT);
        break;
    case 1:
        Sub_080601E4(enemy, work, BOSS_STATE_JUMP_IN);
        break;
    case 2:
        Sub_080601E4(enemy, work, BOSS_STATE_WALK_IN_RIGHT);
        break;
    case 3:
        Sub_080601E4(enemy, work, BOSS_STATE_WALK_IN_LEFT);
        break;
    }
    if (entry != 0)
        enemy->flags ^= ENEMY_CLASS_DESPAWNS;
    work->gaugeId = 0xFF;
    if (enemy->hitPoints == 0)
        Sub_0801B1C4(enemy);
}

// 0x0805E53C
void Sub_0805E53C(struct Enemy *enemy)
{
    struct BossWork60144 *work = ENEMY_WORK(enemy, BossWork60144);
    struct MapRect playerRect;
    struct MapOffset playerPos;
    s32 next;
    s32 overlap;
    s16 push;

    enemy->prevPos = enemy->pos;
    work->open = FALSE;
    work->aiming = FALSE;
    next = gUnk_0832757C[ENEMY_PHASE(enemy)](enemy, work);
    if (next == BOSS_STATE_REMOVED)
        return;
    if (next != BOSS_STATE_NO_CHANGE)
        Sub_080601E4(enemy, work, next);
    if (work->kind != 0 && !work->defeated)
        Sub_0806029C(enemy, work, 1);
    if (work->armorTimer != 0)
    {
        if (--work->armorTimer == 0)
            work->armored = FALSE;
    }
    Sub_0805FCA0(enemy, work, FALSE);
    Sub_08060004(enemy, work);
    Sub_0801C010(enemy, (u32)&work->flash);
    Sub_0802F8E4(enemy->gs, &playerRect);
    Sub_080117BC(enemy->gs, &playerPos);
    // Push the player out of the body
    if (Sub_08012D78(&enemy->body, &playerRect) == TRUE && !Sub_08012D78(&enemy->hitRect, &playerRect))
    {
        if (enemy->pos.x > playerPos.x)
        {
            /* FAKEMATCH: pinned to r0, else the difference is computed in r1; stands for (s16)-(right - left) */
            register s32 shifted asm("r0") = (playerRect.right - enemy->body.left) << 16;

            push = -shifted >> 16;
            Sub_0803044C(enemy->gs, push, 0);
        }
        else
        {
            overlap = enemy->body.right - playerRect.left;
            push = overlap;
            Sub_0803044C(enemy->gs, push, 0);
        }
    }
}

// 0x0805E668
void Sub_0805E668(struct Enemy *enemy)
{
    Sub_08060144(enemy, ENEMY_WORK(enemy, BossWork60144));
}

// 0x0805E678
u32 Sub_0805E678(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct BossWork60144 *work = ENEMY_WORK(enemy, BossWork60144);

    if (work->defeated || Sub_0800B234(enemy->gs, 1))
        return FALSE;
    Sub_0801C128(enemy, hit, 0);
    work->away = TRUE;
    if (!work->scripted)
        Sub_080601E4(enemy, work, BOSS_STATE_WALK);
    return TRUE;
}

// 0x0805E6DC
u32 Sub_0805E6DC(struct Enemy *enemy, struct DrillHit *hit)
{
    struct BossWork60144 *work = ENEMY_WORK(enemy, BossWork60144);
    struct MapRect rect;
    struct MapOffset pos;
    s32 oldHitPoints;
    u32 result;

    Sub_08017604(enemy->gs, &rect);
    if (work->defeated)
        return 0;
    if (work->aiming && !GameState_IsInvincible(enemy->gs))
    {
        work->jammed = TRUE;
        if (enemy->direction == 2)
            pos.x = enemy->pos.x - 28;
        else
            pos.x = enemy->pos.x + 28;
        pos.y = enemy->pos.y + 4;
        Sub_0804CEDC(enemy->gs, &pos, 0, 0);
        Sub_08029E54(0x46);
        Sub_08048450(enemy->gs, -Sub_0801295C(ENEMY_TYPE_BOSS_MISSILE, 0), &work->gunRect, 0);
        return 0;
    }
    if (work->armored || !work->open || work->scripted)
    {
        Sub_0801BFE4(enemy, (u32)&work->flash, 0);
        Sub_080117FC(enemy->gs, 0x80);
        return 0;
    }
    oldHitPoints = enemy->hitPoints;
    if (work->gaugeId != 0xFF)
    {
        result = Sub_0801B4B4(enemy, hit, 0xFFFC);
        Sub_0807DC90(work->gaugeId, oldHitPoints, enemy->hitPoints);
    }
    else
    {
        result = Sub_0801B4B4(enemy, hit, 0xFFFD);
    }
    if (result == 2)
    {
        Sub_080601E4(enemy, work, BOSS_STATE_BEATEN);
    }
    else if (result == 1)
    {
        if (ENEMY_PHASE(enemy) != BOSS_STATE_DRILLED)
        {
            Sub_080601E4(enemy, work, BOSS_STATE_DRILLED);
            Sub_08029E54(0xE7);
        }
        Sub_08029E54(0x3D);
    }
    return result;
}

// 0x0805E85C
u32 Sub_0805E85C(struct Enemy *enemy, struct DrillHit *hit)
{
    struct BossWork60144 *work = ENEMY_WORK(enemy, BossWork60144);
    s32 result;

    if (work->defeated || work->armored)
        return FALSE;
    if (!work->open || work->aiming || work->jammed || work->scripted)
        return FALSE;
    result = Sub_08056294(enemy, &work->gunRect);
    if (result == 0)
        return FALSE;
    if (result == 1)
        work->drilledHitPoints = enemy->hitPoints;
    return TRUE;
}

// 0x0805E8A4
void Sub_0805E8A4(struct Enemy *enemy)
{
    struct BossWork60144 *work = ENEMY_WORK(enemy, BossWork60144);
    s32 i;

    for (i = 0; i < BOSS_SPRITE_COUNT; i++)
        Sub_0801BF48(&work->savedAnims[i], work->sprites[i]);
    Sub_08060144(enemy, work);
}

// 0x0805E8DC
void Sub_0805E8DC(struct Enemy *enemy)
{
    struct BossWork60144 *work = ENEMY_WORK(enemy, BossWork60144);
    s32 i;

    Sub_0805FA5C(enemy, work);
    for (i = 0; i < BOSS_SPRITE_COUNT; i++)
        Sub_0801BF58(&work->savedAnims[i], work->sprites[i]);
    Sub_08060004(enemy, work);
    Sub_0805FCA0(enemy, work, TRUE);
}

// 0x0805E92C
s32 Sub_0805E92C(struct Enemy *enemy, struct BossWork60144 *work)
{
    Sub_08012BAC(&work->home, enemy->pos.x, enemy->pos.y);
    ENEMY_WAIT(enemy) = BOSS_STATE_PAUSE;
    return BOSS_STATE_FALL;
}

// 0x0805E950
s32 Sub_0805E950(struct Enemy *enemy, struct BossWork60144 *work)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        if (Sub_0801C49C(enemy) == TRUE)
        {
            Sub_08012BAC(&work->home, enemy->pos.x, enemy->pos.y);
            return ENEMY_WAIT(enemy);
        }
        Sub_0801CECC(enemy);
        Sub_0801CE04(enemy);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (Sub_0801CE10(enemy) == TRUE)
            ENEMY_STEP(enemy)++;
        break;
    default:
        Sub_08012BAC(&work->home, enemy->pos.x, enemy->pos.y);
        return ENEMY_WAIT(enemy);
    }
    return BOSS_STATE_NO_CHANGE;
}

// 0x0805E9B0
s32 Sub_0805E9B0(struct Enemy *enemy, struct BossWork60144 *work)
{
    Sub_0805FC7C(enemy, work, TRUE, BOSS_PART_BODY);
    if (++ENEMY_COUNT2(enemy) == 30)
        Sub_0805FC7C(enemy, work, FALSE, BOSS_PART_BODY);
    else
        return BOSS_STATE_NO_CHANGE;
    return BOSS_STATE_WALK;
}

// 0x0805E9E8
s32 Sub_0805E9E8(struct Enemy *enemy, struct BossWork60144 *work)
{
    bool32 arrived = FALSE;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        if (!work->away)
        {
            if (enemy->direction == 2)
                enemy->speed.x.fixed = -0x10000;
            else
                enemy->speed.x.fixed = 0x10000;
            Sub_0805FBA4(enemy, work, 0, BOSS_PART_BODY);
        }
        else
        {
            if (enemy->direction == 2)
                enemy->speed.x.fixed = 0x10000;
            else
                enemy->speed.x.fixed = -0x10000;
            Sub_0805FBA4(enemy, work, 1, BOSS_PART_BODY);
        }
        Sub_0805FC7C(enemy, work, FALSE, BOSS_PART_BODY);
        if (!work->armored)
            Sub_0805FBA4(enemy, work, 2, BOSS_PART_GUN);
        enemy->speed.y.fixed = 0;
        Sub_0801CECC(enemy);
        work->stepTimer = 0;
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (enemy->direction == 2)
        {
            if ((enemy->speed.x.fixed < 0 && enemy->pos.x <= work->home.x - 16)
             || (enemy->speed.x.fixed > 0 && enemy->pos.x >= work->home.x)
             || Sub_0801C72C(enemy, NULL) == TRUE)
                arrived = TRUE;
        }
        else
        {
            if ((enemy->speed.x.fixed < 0 && enemy->pos.x <= work->home.x)
             || (enemy->speed.x.fixed > 0 && enemy->pos.x >= work->home.x + 16)
             || Sub_0801C72C(enemy, NULL) == TRUE)
                arrived = TRUE;
        }
        if (arrived == TRUE)
        {
            enemy->speed.x.fixed = 0;
            if (!work->away)
            {
                work->away ^= 1;
                return BOSS_STATE_WALK;
            }
            return BOSS_STATE_SHOOT;
        }
        Sub_08060338(&work->stepTimer);
        Sub_0806022C(enemy, work);
        break;
    }
    return BOSS_STATE_NO_CHANGE;
}

// 0x0805EB50
s32 Sub_0805EB50(struct Enemy *enemy, struct BossWork60144 *work)
{
    struct MapOffset muzzle;
    struct MapOffset smoke;
    s32 fired;
    s32 aimTime;
    s32 i;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0805FBA4(enemy, work, 2, BOSS_PART_BODY);
        work->shots = 0;
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        Sub_0805FC7C(enemy, work, TRUE, BOSS_PART_BODY);
        ENEMY_COUNT2(enemy)++;
        aimTime = gUnk_08323E98[work->kind].aimTime;
        if (ENEMY_COUNT2(enemy) > aimTime)
        {
            if (work->armored)
            {
                Sub_0805FBA4(enemy, work, 2, BOSS_PART_GUN);
                work->armorTimer = gUnk_08323E98[work->kind].armorTime;
            }
            Sub_0805FC7C(enemy, work, FALSE, BOSS_PART_BODY);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
            Sub_08029E54(0x12);
        }
        break;
    case 2:
        work->aiming = TRUE;
        fired = 0;
        if (work->jammed)
        {
            Sub_0805FBA4(enemy, work, 6, BOSS_PART_BODY);
            fired = 1;
        }
        else if (++ENEMY_COUNT2(enemy) > 24)
        {
            if (enemy->direction == 2)
            {
                muzzle.x = work->sprites[3]->x - 14;
                smoke.x = work->sprites[3]->x - 28;
            }
            else
            {
                muzzle.x = work->sprites[3]->x + 14;
                smoke.x = work->sprites[3]->x + 28;
            }
            muzzle.y = work->sprites[3]->y + 8;
            smoke.y = work->sprites[3]->y + 4;
            Sub_0801B2C4(enemy, ENEMY_TYPE_BOSS_MISSILE, (u16)enemy->direction, muzzle.x, muzzle.y);
            for (i = 0; i < 3; i++)
                Sub_0801B358(&gUnk_08233374, enemy->gs, 0x114, (u16)i, smoke.x, smoke.y, 0);
            Sub_08029E54(0x114);
            fired++;
        }
        if (fired > 0)
        {
            work->shots++;
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        if (work->animDone)
            ENEMY_STEP(enemy)++;
        break;
    case 4:
        if (gUnk_08323E98[work->kind].shots > work->shots)
        {
            switch (ENEMY_COUNT2(enemy))
            {
            case 0:
                Sub_0805FBA4(enemy, work, 4, BOSS_PART_BODY);
                ENEMY_COUNT2(enemy)++;
                break;
            case 1:
                if (work->animDone)
                {
                    Sub_0805FC54(enemy, work, 2, BOSS_PART_BODY);
                    ENEMY_COUNT2(enemy) = 0;
                    ENEMY_STEP(enemy) -= 2;
                }
                break;
            }
        }
        else
        {
            work->open = TRUE;
            ENEMY_COUNT2(enemy)++;
            if (ENEMY_COUNT2(enemy) > gUnk_08323E98[work->kind].openTime && work->animDone)
            {
                work->open = FALSE;
                Sub_0805FBA4(enemy, work, 4, BOSS_PART_BODY);
                ENEMY_COUNT2(enemy) = 0;
                ENEMY_STEP(enemy)++;
            }
        }
        break;
    case 5:
        if (work->animDone)
        {
            work->away ^= 1;
            work->jammed = FALSE;
            return BOSS_STATE_WALK;
        }
        break;
    }
    work->jammed = FALSE;
    return BOSS_STATE_NO_CHANGE;
}

// 0x0805EE78
s32 Sub_0805EE78(struct Enemy *enemy, struct BossWork60144 *work)
{
    struct MapOffset pos;
    u8 mode;

    work->shaking ^= 1;
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        work->open = TRUE;
        Sub_0805FBA4(enemy, work, 3, BOSS_PART_BODY);
        Sub_0805FBA4(enemy, work, 1, BOSS_PART_GUN);
        if (enemy->direction == 2)
            enemy->speed.x.fixed = -0x30000;
        else
            enemy->speed.x.fixed = 0x30000;
        Sub_0805FBA4(enemy, work, 5, BOSS_PART_BODY);
        enemy->speed.y.fixed = 0;
        Sub_0801CECC(enemy);
        Sub_0805FC7C(enemy, work, FALSE, BOSS_PART_BODY);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        work->open = TRUE;
        if (enemy->direction == 2)
        {
            if ((enemy->speed.x.fixed < 0 && enemy->pos.x <= work->home.x - 16)
             || (enemy->speed.x.fixed > 0 && enemy->pos.x >= work->home.x)
             || Sub_0801C72C(enemy, NULL) == TRUE)
                enemy->speed.x.fixed = -enemy->speed.x.fixed;
        }
        else
        {
            if ((enemy->speed.x.fixed < 0 && enemy->pos.x <= work->home.x)
             || (enemy->speed.x.fixed > 0 && enemy->pos.x >= work->home.x + 16)
             || Sub_0801C72C(enemy, NULL) == TRUE)
                enemy->speed.x.fixed = -enemy->speed.x.fixed;
        }
        Sub_08060338(&work->stepTimer);
        Sub_0806022C(enemy, work);
        if (ENEMY_COUNT2(enemy) < 30)
            ENEMY_COUNT2(enemy)++;
        if (!Sub_080561FC(enemy))
        {
            mode = Sub_080118A8(enemy->gs);
            if (mode != 0x1B && mode != 6)
                Sub_080323AC(enemy->gs, 0, 0);
            ENEMY_STEP(enemy) = 100;
        }
        else if (enemy->hitPoints <= work->drilledHitPoints - 20)
        {
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        // Throw the player off
        work->open = FALSE;
        Sub_0802E7C4(enemy->gs, &pos);
        Sub_080561A4(enemy);
        if (enemy->direction == 2)
        {
            Sub_080323AC(enemy->gs, -3, -2);
            enemy->speed.x.fixed = 0x48000;
            pos.x -= 8;
        }
        else
        {
            Sub_080323AC(enemy->gs, 3, -2);
            enemy->speed.x.fixed = -0x48000;
            pos.x += 8;
        }
        Sub_0804CEDC(enemy->gs, &pos, 1, 0);
        Sub_08029E54(0x17);
        work->startX = enemy->pos.x;
        work->armored = TRUE;
        ENEMY_STEP(enemy)++;
    case 3:
        if ((enemy->direction == 2 && enemy->pos.x >= work->startX + 20)
         || (enemy->direction == 3 && enemy->pos.x <= work->startX - 20)
         || Sub_0801C72C(enemy, NULL) == TRUE)
            ENEMY_STEP(enemy) = 100;
        break;
    case 100:
        work->shaking = FALSE;
        Sub_0805FBA4(enemy, work, 4, BOSS_PART_BODY);
        ENEMY_STEP(enemy)++;
        break;
    case 101:
    default:
        if (work->animDone)
        {
            work->away = TRUE;
            work->armored = TRUE;
            work->armorTimer = 0;
            return BOSS_STATE_WALK;
        }
        break;
    }
    return BOSS_STATE_NO_CHANGE;
}

// 0x0805F11C
s32 Sub_0805F11C(struct Enemy *enemy, struct BossWork60144 *work)
{
    s32 i;

    work->defeated = TRUE;
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        work->defeated = TRUE;
        Sub_0805FBA4(enemy, work, 3, BOSS_PART_BODY);
        Sub_0805FBA4(enemy, work, 1, BOSS_PART_GUN);
        ENEMY_STEP(enemy)++;
    case 1:
        if (++ENEMY_COUNT2(enemy) > 0)
        {
            work->shakeY = 2;
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        work->shakeY ^= 2;
        if (++ENEMY_COUNT2(enemy) > 30)
        {
            if (work->shakeY != 0)
                work->shakeY = 4;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        work->shakeY ^= 4;
        if (++ENEMY_COUNT2(enemy) > 60)
        {
            work->shakeY = 0;
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    default:
        Sub_080561A4(enemy);
        Sub_0801B358(&gUnk_082333B0, enemy->gs, 0x115, (u16)enemy->direction, work->sprites[BOSS_SPRITE_GUN]->x, work->sprites[BOSS_SPRITE_GUN]->y, 0);
        Sub_0804D1C8(enemy->gs, &enemy->pos);
        for (i = 0; i < 4; i++)
            Sub_0801B358(&gUnk_08233464, enemy->gs, 0x117, (u16)i, enemy->pos.x, enemy->pos.y, 0);
        Sub_08029E54(0x1F);
        return BOSS_STATE_REMOVE;
    }
    return BOSS_STATE_NO_CHANGE;
}

// 0x0805F274
s32 Sub_0805F274(struct Enemy *enemy, struct BossWork60144 *work)
{
    Sub_0801B0B4(enemy->index);
    Sub_0801B1C4(enemy);
    return BOSS_STATE_REMOVED;
}

// 0x0805F28C
s32 Sub_0805F28C(struct Enemy *enemy, struct BossWork60144 *work)
{
    struct EnemySpawn spawn;
    s32 searchPos;
    u32 index;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        enemy->speed.x.fixed = -0x70000;
        enemy->speed.y.fixed = 0;
        Sub_0801CECC(enemy);
        Sub_0805FBA4(enemy, work, 0, BOSS_PART_BODY);
        searchPos = 0;
        index = Sub_08012310(enemy->gs, 0x94, &searchPos, 2, 0);
        Sub_08012710(enemy->gs, index, &spawn);
        Sub_08012BAC(&work->home, spawn.x, spawn.y);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        Sub_08060338(&work->stepTimer);
        Sub_0806022C(enemy, work);
        MOVE_BY_SPEED(enemy);
        if (enemy->pos.x <= work->home.x)
        {
            enemy->pos.x = work->home.x;
            enemy->speed.x.fixed = 0;
            enemy->speed.y.fixed = 0;
            Sub_0801CECC(enemy);
            GameFlag_Set(enemy->gs, 0x68);
            Sub_08029E54(0x72);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        if (++ENEMY_COUNT2(enemy) > 15)
        {
            ENEMY_WAIT(enemy) = BOSS_STATE_LAND;
            return BOSS_STATE_FALL;
        }
        break;
    }
    return BOSS_STATE_NO_CHANGE;
}

// 0x0805F388
s32 Sub_0805F388(struct Enemy *enemy, struct BossWork60144 *work)
{
    struct MapOffset playerPos;
    u32 i;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0805FBA4(enemy, work, 7, BOSS_PART_BODY);
        Sub_08010A64(3, 0, 18, 0);
        Sub_08029E54(0x4C);
        ENEMY_STEP(enemy)++;
        for (i = 0; i < 6; i++)
            Sub_0801B358(&gUnk_082334A0, enemy->gs, 0x118, gUnk_08323EAC[i], enemy->pos.x + gUnk_08323EA4[i], enemy->body.bottom, 0);
    case 1:
        if (!Sub_08010BE0() && work->animDone)
        {
            Sub_0805FBA4(enemy, work, 0, BOSS_PART_BODY);
            work->status = BOSS_STATUS_LANDED;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        if (++ENEMY_COUNT2(enemy) > 5)
        {
            enemy->speed.x.fixed = -0x10000;
            enemy->speed.y.fixed = 0;
            Sub_0801CECC(enemy);
            Sub_0805FC7C(enemy, work, FALSE, BOSS_PART_BODY);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        Sub_08060338(&work->stepTimer);
        Sub_0806022C(enemy, work);
        MOVE_BY_SPEED(enemy);
        Sub_080117BC(enemy->gs, &playerPos);
        if (enemy->pos.x < playerPos.x + 0x68)
        {
            Sub_0805FC7C(enemy, work, TRUE, BOSS_PART_BODY);
            Sub_0805FBA4(enemy, work, 2, BOSS_PART_GUN);
            work->status = BOSS_STATUS_ARRIVED;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 4:
        if (work->command == BOSS_COMMAND_START)
        {
            Sub_08012BAC(&work->home, enemy->pos.x, enemy->pos.y);
            work->command = 0;
            return BOSS_STATE_INIT;
        }
        break;
    }
    return BOSS_STATE_NO_CHANGE;
}

// 0x0805F528
s32 Sub_0805F528(struct Enemy *enemy, struct BossWork60144 *work)
{
    struct MapOffset cameraPos;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0805FBA4(enemy, work, 0, BOSS_PART_BODY);
        enemy->speed.x.fixed = 0x10000;
        enemy->speed.y.fixed = 0;
        Sub_0801CECC(enemy);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        Sub_08060338(&work->stepTimer);
        Sub_0800E044(enemy->gs, &cameraPos);
        MOVE_BY_SPEED(enemy);
        if (enemy->pos.x > cameraPos.x + 16)
        {
            Sub_0805FC7C(enemy, work, TRUE, BOSS_PART_BODY);
            Sub_0805FBA4(enemy, work, 2, BOSS_PART_GUN);
            work->status = BOSS_STATUS_ARRIVED;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        if (work->command == BOSS_COMMAND_START)
        {
            work->command = 0;
            work->away = TRUE;
            Sub_08012BAC(&work->home, enemy->pos.x, enemy->pos.y);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        if (++ENEMY_COUNT2(enemy) > 0)
            return BOSS_STATE_SHOOT;
        break;
    }
    return BOSS_STATE_NO_CHANGE;
}

// 0x0805F61C
s32 Sub_0805F61C(struct Enemy *enemy, struct BossWork60144 *work)
{
    s32 searchPos = 0;
    s32 x, y;
    s32 offset;
    s32 slot;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0805FC54(enemy, work, 0, BOSS_PART_BODY);
        Sub_0805FC54(enemy, work, 3, BOSS_PART_GUN);
        work->armored = TRUE;
        work->armorTimer = 0;
        work->scripted = TRUE;
        ENEMY_STEP(enemy)++;
    case 1:
        // Wait for the debris of the other one
        if (Sub_0801BC0C(&searchPos, 0x117) == NULL)
            ENEMY_STEP(enemy)++;
        break;
    case 2:
        if (Sub_0802F478(enemy->gs) == TRUE && Sub_0801BC0C(&searchPos, ENEMY_TYPE_BOSS_MISSILE) == NULL)
        {
            work->status = BOSS_STATUS_READY;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        if (work->command == BOSS_COMMAND_OPEN)
        {
            work->armored = FALSE;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 4:
        if (++ENEMY_COUNT2(enemy) > 30)
        {
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
            work->volley = 0;
        }
        break;
    case 5:
        if (++ENEMY_COUNT2(enemy) > 10 && ENEMY_COUNT2(enemy) % 6 == 0)
        {
            if (enemy->direction == 2)
                x = enemy->pos.x - 13;
            else
                x = enemy->pos.x + 13;
            y = enemy->pos.y - 41;
            Sub_0801B358(&gUnk_082333EC, enemy->gs, 0x112, (u16)Mod(work->volley, 3), x, y, 0);
            Sub_08029E54(0x4D);
            work->volley++;
        }
        if (work->glow <= 0x7FF)
        {
            slot = Sub_080128C8(0x1F);
            Sub_08019D9C(slot * 16 + 0x100, 16, work->glow >> 8, 0x1F);
            work->glow += 0x40;
        }
        if (ENEMY_COUNT2(enemy) > 50 && work->glow > 0x7FF)
        {
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
            Sub_08029E54(0x7F);
            Sub_08029E54(0xE5);
        }
        break;
    case 6:
        work->shaking ^= 1;
        Sub_0806029C(enemy, work, 0);
        if (ENEMY_COUNT2(enemy) & 2)
        {
            offset = Mod(Random(), 64);
            if (offset > 32)
                offset = 32 - offset;
            Sub_0801B358(&gUnk_082334A0, enemy->gs, 0x118, 0, enemy->pos.x + offset, enemy->body.bottom, 0);
        }
        if (++ENEMY_COUNT2(enemy) == 50)
        {
            work->kind = 2;
            work->shaking = FALSE;
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 7:
        if (++ENEMY_COUNT2(enemy) == 30)
        {
            Sub_0805FC54(enemy, work, 2, BOSS_PART_GUN);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 8:
        slot = Sub_080128C8(0x1F);
        work->glow -= 0x100;
        if (work->glow < 0)
            work->glow = 0;
        Sub_08019D9C(slot * 16 + 0x100, 16, work->glow >> 8, 0x1F);
        if (work->glow == 0)
        {
            work->status = BOSS_STATUS_POWERED_UP;
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 9:
        if (work->command == BOSS_COMMAND_FIGHT)
            ENEMY_STEP(enemy)++;
        break;
    default:
        work->away = TRUE;
        work->armored = TRUE;
        work->armorTimer = 0;
        work->scripted = FALSE;
        return BOSS_STATE_WALK;
    }
    return BOSS_STATE_NO_CHANGE;
}

// 0x0805F97C
s32 Sub_0805F97C(struct Enemy *enemy, struct BossWork60144 *work)
{
    struct MapOffset cameraPos;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0805FBA4(enemy, work, 0, BOSS_PART_BODY);
        enemy->speed.x.fixed = -0x10000;
        enemy->speed.y.fixed = 0;
        Sub_0801CECC(enemy);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        Sub_08060338(&work->stepTimer);
        Sub_0800E044(enemy->gs, &cameraPos);
        MOVE_BY_SPEED(enemy);
        if (enemy->pos.x < cameraPos.x + 0xE0)
        {
            Sub_0805FC7C(enemy, work, TRUE, BOSS_PART_BODY);
            Sub_0805FBA4(enemy, work, 2, BOSS_PART_GUN);
            work->status = BOSS_STATUS_ARRIVED;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        if (work->command == BOSS_COMMAND_START)
        {
            work->command = 0;
            work->away = TRUE;
            Sub_08012BAC(&work->home, enemy->pos.x, enemy->pos.y);
            return BOSS_STATE_SHOOT;
        }
        break;
    }
    return BOSS_STATE_NO_CHANGE;
}

// 0x0805FA5C
void Sub_0805FA5C(struct Enemy *enemy, struct BossWork60144 *work)
{
    struct SpriteTemplate tpl = {2, 1, 5};
    s32 i;

    tpl.paletteNum = Sub_0801C0E4(enemy);
    tpl.shapeSize = 3;
    work->sprites[0] = (struct SpriteObj *)Sprite_CreateWithAnim(&tpl, enemy->pos.x, enemy->pos.y, 0x96);
    work->sprites[0]->useCamera = TRUE;
    Sprite_AllocTiles((struct Sprite *)work->sprites[0], gUnk_08326DB4, 64, 0x19C, 0x264);
    for (i = 0; i < 2; i++)
    {
        tpl.shapeSize = 7;
        work->sprites[1 + i] = (struct SpriteObj *)Sprite_CreateWithAnim(&tpl, enemy->pos.x, enemy->pos.y, 0x96);
        work->sprites[1 + i]->useCamera = TRUE;
        Sprite_AllocTiles((struct Sprite *)work->sprites[1 + i], gUnk_08326DBC, 32, 0x19C, 0x264);
    }
    work->sprites[3] = Sub_0801AF20(enemy, 6);
    work->sprites[3]->tiles = gUnk_08326DD4;
    work->sprites[4] = Sub_0801AF20(enemy, 2);
    work->sprites[4]->tiles = gUnk_08326E74;
    work->sprites[4]->oam.bits.paletteNum = Sub_08012810(0x1F);
    work->sprites[BOSS_SPRITE_GUN] = Sub_0801AF20(enemy, 2);
    work->sprites[BOSS_SPRITE_GUN]->tiles = gUnk_08326E1C;
    work->sprites[BOSS_SPRITE_GUN]->oam.bits.paletteNum = Sub_08012810(0x1F);
    for (i = 0; i < BOSS_SPRITE_COUNT; i++)
    {
        SpriteAnim_Start(work->sprites[i], 0, 0);
        work->sprites[i]->oam.bits.priority = Sub_0801C170();
    }
}

// 0x0805FBA4
void Sub_0805FBA4(struct Enemy *enemy, struct BossWork60144 *work, s32 anim, s32 part)
{
    s32 i;

    if (part == BOSS_PART_BODY)
    {
        if (ENEMY_ANIM(enemy) != anim)
        {
            for (i = 0; i < BOSS_SPRITE_COUNT; i++)
            {
                if (i != BOSS_SPRITE_GUN)
                    SpriteAnim_Start(work->sprites[i], 0, 0);
            }
            if (ENEMY_ANIM(enemy) != anim)
                work->prevAnim = ENEMY_ANIM(enemy);
            ENEMY_ANIM(enemy) = anim;
            work->animDone = FALSE;
            Sub_0805FC7C(enemy, work, FALSE, BOSS_PART_BODY);
        }
    }
    else
    {
        if (work->gunAnim != anim)
        {
            SpriteAnim_Start(work->sprites[BOSS_SPRITE_GUN], 0, 0);
            if (work->gunAnim != anim)
                work->prevGunAnim = work->gunAnim;
            work->gunAnim = anim;
            Sub_0805FC7C(enemy, work, FALSE, BOSS_PART_GUN);
        }
    }
}

// 0x0805FC54
void Sub_0805FC54(struct Enemy *enemy, struct BossWork60144 *work, s32 anim, s32 part)
{
    if (part == BOSS_PART_BODY)
        ENEMY_ANIM(enemy) = BOSS_ANIM_NONE;
    else
        work->gunAnim = BOSS_ANIM_NONE;
    Sub_0805FBA4(enemy, work, anim, part);
}

// 0x0805FC7C
void Sub_0805FC7C(struct Enemy *enemy, struct BossWork60144 *work, s32 paused, s32 part)
{
    s32 i;

    if (part != BOSS_PART_BODY)
    {
        work->sprites[BOSS_SPRITE_GUN]->anim.paused = paused;
    }
    else
    {
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
        {
            if (i != BOSS_SPRITE_GUN)
                work->sprites[i]->anim.paused = paused;
        }
    }
}

// 0x0805FCA0
bool32 Sub_0805FCA0(struct Enemy *enemy, struct BossWork60144 *work, s32 redraw)
{
    const struct AnimOffsetCmd *anims[BOSS_SPRITE_COUNT];
    const struct AnimCmd *gunAnim;
    s32 frame;
    s32 i;

    for (i = 0; i < BOSS_SPRITE_COUNT; i++)
    {
        work->sprites[i]->x = enemy->pos.x;
        work->sprites[i]->y = enemy->pos.y;
    }
    switch (ENEMY_ANIM(enemy))
    {
    case 0:
    default:
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
            anims[i] = gUnk_08326EBC[i];
        break;
    case 1:
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
            anims[i] = gUnk_08326F7C[i];
        break;
    case 2:
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
            anims[i] = gUnk_0832703C[i];
        break;
    case 3:
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
            anims[i] = gUnk_083271EC[i];
        break;
    case 4:
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
            anims[i] = gUnk_0832724C[i];
        break;
    case 5:
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
            anims[i] = gUnk_0832733C[i];
        break;
    case 6:
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
            anims[i] = gUnk_083273FC[i];
        break;
    case 7:
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
            anims[i] = gUnk_0832745C[i];
        break;
    }
    if (!redraw)
    {
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
        {
            if (i == BOSS_SPRITE_GUN)
                continue;
            if (work->sprites[i]->anim.event != ANIM_EVENT_END)
                SpriteAnimOffset_UpdateAndApply(work->sprites[i], anims[i], OFFSET_MODE_RAW);
            else
                SpriteAnimOffset_ApplyOffset(work->sprites[i], anims[i], OFFSET_MODE_RAW);
        }
    }
    else
    {
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
        {
            if (i != BOSS_SPRITE_GUN)
                SpriteAnimOffset_ApplyFrame(work->sprites[i], anims[i], OFFSET_MODE_RAW);
        }
    }

    switch (work->gunAnim)
    {
    case 1:
        gunAnim = gUnk_08326EA4;
        break;
    case 2:
        gunAnim = gUnk_08326EAC;
        break;
    case 3:
        gunAnim = gUnk_08326E90;
        break;
    default:
        gunAnim = gUnk_08326E7C;
        break;
    }
    frame = gunAnim[work->sprites[BOSS_SPRITE_GUN]->anim.index].frame;
    if (!redraw)
        SpriteAnim_Update(work->sprites[BOSS_SPRITE_GUN], gunAnim);
    else
        SpriteAnim_ApplyFrame(work->sprites[BOSS_SPRITE_GUN], gunAnim);
    if (work->gunAnim == 2)
    {
        work->sprites[BOSS_SPRITE_GUN]->offsetX = work->sprites[0]->offsetX + 9;
        work->sprites[BOSS_SPRITE_GUN]->offsetY = work->sprites[0]->offsetY - 25;
    }
    else if (work->gunAnim == 1)
    {
        work->sprites[BOSS_SPRITE_GUN]->offsetX = work->sprites[0]->offsetX + 4;
        work->sprites[BOSS_SPRITE_GUN]->offsetY = work->sprites[0]->offsetY - 29;
    }
    else
    {
        work->sprites[BOSS_SPRITE_GUN]->offsetX = work->sprites[0]->offsetX;
        work->sprites[BOSS_SPRITE_GUN]->offsetY = work->sprites[0]->offsetY - 25;
        if (frame == 2)
        {
            if (enemy->direction == 2)
                work->sprites[BOSS_SPRITE_GUN]->offsetX--;
            else
                work->sprites[BOSS_SPRITE_GUN]->offsetX++;
        }
    }
    if (work->sprites[0]->anim.event == ANIM_EVENT_END)
        work->animDone = TRUE;
    if (enemy->direction == 2)
    {
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
            work->sprites[i]->oam.bits.matrixNum &= 0x17;
    }
    else
    {
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
        {
            work->sprites[i]->oam.bits.matrixNum |= 8;
            work->sprites[i]->offsetX *= -1;
        }
    }
    return work->animDone;
}

// 0x08060004
void Sub_08060004(struct Enemy *enemy, struct BossWork60144 *work)
{
    s32 i;

    if (Sub_0801C50C(enemy) == TRUE)
        Sub_08048618(&enemy->body, &enemy->pos, &gUnk_08323E6C);
    else
        Sub_08048618(&enemy->body, &enemy->pos, &gUnk_08323E7C);
    Sub_08048618(&enemy->hitRect, &enemy->pos, &gUnk_08323E74);
    enemy->drillRect = enemy->body;
    Sub_08048618(&work->gunRect, &enemy->pos, &gUnk_08323E84);
    Sub_0806015C(enemy, work);
    Sub_080601BC(enemy, work);
    if (work->shaking)
    {
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
        {
            work->sprites[i]->offsetX += 2;
            work->sprites[i]->offsetY += 1;
        }
    }
    else
    {
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
        {
            if (i != 1 && i != 2)
            {
                work->sprites[i]->offsetX += gUnk_08323E8C[work->shakeStep].x;
                work->sprites[i]->offsetY += gUnk_08323E8C[work->shakeStep].y;
            }
        }
        if (++work->shakeStep > 2)
            work->shakeStep = 0;
    }
    for (i = 0; i < BOSS_SPRITE_COUNT; i++)
    {
        work->sprites[i]->offsetX += work->shakeX;
        work->sprites[i]->offsetY += work->shakeY;
    }
}
