#include "engine_50794.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern s16 Sub_08012688(u16 type);
extern void Sub_0802FF64(struct GameState *gs, s32 state);

// The rest of the arms' code
extern void Sub_0805478C(struct Enemy *enemy, struct BossArm *arm);
extern void Sub_08054870(struct Enemy *enemy, struct BossArm *arm, u32 start);
extern void Sub_08054924(struct Enemy *enemy, struct BossArm *arm);
extern void Sub_0805493C(struct Enemy *enemy, struct BossArm *arm, s32 anim);
extern void Sub_08054964(struct Enemy *enemy, struct BossArm *arm, s32 redraw);
extern void Sub_08054AF0(struct Enemy *enemy, struct BossArm *arm);
extern void Sub_08054B90(struct Enemy *enemy, struct BossArm *arm, s32 arg2);
extern void Sub_08054B98(struct Enemy *enemy, struct BossArm *arm);
extern void Sub_08054C3C(struct Enemy *enemy, struct BossArm *arm, s32 redraw);
extern s32 Sub_08054E74(struct Enemy *enemy, struct BossArm *arm);
extern void Sub_08054EA4(struct Enemy *enemy, s32 state);
extern void Sub_08054EB8(struct Enemy *enemy, struct BossArm *arm);
extern void Sub_08054F54(struct Enemy *enemy, struct BossArm *arm);
extern void Sub_08054F6C(struct Enemy *enemy, struct BossArm *arm);
extern void Sub_08055000(struct Enemy *enemy, struct BossArm *arm, s32 arg2);
extern void Sub_08055018(struct Enemy *enemy, struct BossArm *arm, s32 x, s32 y);
extern void Sub_080550B4(struct Enemy *enemy, struct BossArm *arm, struct MapOffset *from, struct MapOffset *to);

// 0x080537B0
void Sub_080537B0(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BossArm *arm = ENEMY_WORK(enemy, BossArm);
    s32 pos = 0;

    arm->segments = AllocZeroed(0xBC);
    Sub_08054870(enemy, arm, TRUE);
    Sub_0805478C(enemy, arm);
    arm->boss = Sub_0801BC0C(&pos, ENEMY_TYPE_BOSS);
    arm->ready = TRUE;
    Sub_08054EB8(enemy, arm);
}

// 0x08053800
void Sub_08053800(struct Enemy *enemy)
{
    struct BossArm *arm = ENEMY_WORK(enemy, BossArm);
    struct Enemy *boss = arm->boss;
    s32 next;

    Sub_08054AF0(enemy, arm);
    arm->ready = gUnk_08304710[ENEMY_PHASE(enemy)].flag;
    arm->state = gUnk_08304710[ENEMY_PHASE(enemy)].kind;
    if (ENEMY_WORK(boss, EnemyBoss)->form == BOSS_FORM_BARE
     && arm->sprites[0]->hidden == TRUE && arm->sprites[1]->hidden == TRUE)
        Sub_08054EA4(enemy, 9);
    next = gUnk_08304710[ENEMY_PHASE(enemy)].func(enemy, arm);
    if (next == ARM_REMOVE)
    {
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
        return;
    }
    if (next != ARM_STAY)
        Sub_08054EA4(enemy, next);
    Sub_08054964(enemy, arm, FALSE);
    Sub_08054C3C(enemy, arm, FALSE);
    Sub_08054B98(enemy, arm);
    Sub_0805478C(enemy, arm);
    Sub_08054F6C(enemy, arm);
}

// 0x080538D0
void Sub_080538D0(struct Enemy *enemy)
{
    struct BossArm *arm = ENEMY_WORK(enemy, BossArm);

    if (Sub_0800B234(enemy->gs, 1) == TRUE)
        GameState_ClearLockFlags(enemy->gs, 3);
    if (Sub_080118A8(enemy->gs) == 12)
        Sub_0802FF64(enemy->gs, 0);
    Sub_08054924(enemy, arm);
    Sub_080496DC(gUnk_083009D0);
    Sub_08054F54(enemy, arm);
    Free(arm->segments);
}

// 0x08053928
void Sub_08053928(struct Enemy *enemy)
{
    struct BossArm *arm = ENEMY_WORK(enemy, BossArm);
    s32 i;

    for (i = 0; i < 2; i++)
        Sub_0801BF48(&arm->savedAnims[i], arm->sprites[i]);
    Sub_08054924(enemy, arm);
    Sub_08054F54(enemy, arm);
}

// 0x0805396C
void Sub_0805396C(struct Enemy *enemy)
{
    struct BossArm *arm = ENEMY_WORK(enemy, BossArm);
    s32 i;

    Sub_08054870(enemy, arm, FALSE);
    for (i = 0; i < 2; i++)
        Sub_0801BF58(&arm->savedAnims[i], arm->sprites[i]);
    Sub_08054964(enemy, arm, TRUE);
    Sub_08054C3C(enemy, arm, TRUE);
    Sub_08054B98(enemy, arm);
    Sub_08054EB8(enemy, arm);
    Sub_08054F6C(enemy, arm);
}

// 0x080539DC
u32 Sub_080539DC(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct BossArm *arm = ENEMY_WORK(enemy, BossArm);
    struct EnemyBoss *boss = ENEMY_WORK(arm->boss, EnemyBoss);

    switch (arm->state)
    {
    case 2:
    case 3:
        Sub_0801C128(enemy, hit, 0);
        return TRUE;
    }
    if (arm->state != 5 || boss->armState != 0 || boss->beaten)
        return FALSE;
    boss->armState = 1;
    arm->unk5A = arm->unk58 = Sub_08054E74(enemy, arm);
    arm->holding = 1;
    Sub_0805493C(enemy, arm, 3);
    Sub_0801C128(enemy, hit, 0);
    boss->armHit = 1;
    return TRUE;
}

// 0x08053A74
u32 Sub_08053A74(struct Enemy *enemy, struct DrillHit *hit)
{
    struct BossArm *arm = ENEMY_WORK(enemy, BossArm);
    u32 result;

    if (arm->state != 7)
        return 0;
    result = Sub_0801B4B4(enemy, hit, 0xFFFD);
    if (result == 2)
    {
        enemy->state ^= ENEMY_STATE_DEAD;
        Sub_0801BE28(enemy);
        enemy->hitPoints = Sub_08012688(enemy->typeId);
        Sub_08054EA4(enemy, 8);
    }
    else if (result == 1)
    {
        Sub_08029E54(78);
    }
    return result;
}

// 0x08053AD0
u32 Sub_08053AD0(struct Enemy *enemy)
{
    struct BossArm *arm = ENEMY_WORK(enemy, BossArm);
    u32 result;

    if (arm->state != 7)
        return 0;
    if (!enemy->damaged)
    {
        result = 0;
    }
    else
    {
        enemy->hitPoints -= enemy->damage;
        if (enemy->hitPoints <= 0)
        {
            enemy->hitPoints = 0;
            result = 2;
        }
        else
        {
            result = 1;
        }
    }
    if (result == 2)
    {
        Sub_0801BE28(enemy);
        enemy->hitPoints = Sub_08012688(enemy->typeId);
        Sub_08054EA4(enemy, 8);
    }
    return result;
}

// 0x08053B34 (state 0)
s32 Sub_08053B34(struct Enemy *enemy, struct BossArm *arm)
{
    if (arm->recolor)
    {
        arm->recolor = FALSE;
        arm->sprites[1]->oam.bits.paletteNum = Sub_080128C8(0x1B);
    }
    return ARM_STAY;
}

// 0x08053B6C (state 1)
s32 Sub_08053B6C(struct Enemy *enemy, struct BossArm *arm)
{
    Sub_0805493C(enemy, arm, 0);
    return ARM_STAY;
}

// 0x08053B7C (state 2: drop down and bounce)
s32 Sub_08053B7C(struct Enemy *enemy, struct BossArm *arm)
{
    struct MapOffset from;
    struct MapOffset to;
    struct Enemy *boss = arm->boss;
    s32 offset;
    s32 y;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        offset = -52;
        if (boss->direction == 3)
            offset = 52;
        arm->pos.x = boss->pos.x + offset;
        arm->pos.y = boss->pos.y - 32;
        Sub_08012BAC(&arm->origin, arm->pos.x, arm->pos.y);
        enemy->speed.y.fixed = 0;
        Sub_0805493C(enemy, arm, 5);
        Sub_08055000(enemy, arm, 0);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        enemy->speed.y.fixed += 0x20000;
        y = arm->pos.y + enemy->speed.y.part.pixel;
        if (y - arm->origin.y >= 16)
        {
            y = arm->origin.y + 16;
            if (++ENEMY_COUNT2(enemy) == 3)
                ENEMY_STEP(enemy)++;
            else
                enemy->speed.y.fixed = -((3 - ENEMY_COUNT2(enemy)) * 0x55555);
        }
        arm->pos.y = y;
        from.x = arm->pos.x;
        from.y = arm->boss->pos.y - 60;
        to.x = arm->pos.x;
        to.y = y - 24;
        Sub_080550B4(enemy, arm, &from, &to);
        break;
    }
    return ARM_STAY;
}

// 0x08053C98 (state 3: whirl around)
s32 Sub_08053C98(struct Enemy *enemy, struct BossArm *arm)
{
    struct MapOffset from;
    struct MapOffset to;
    struct Enemy *boss = arm->boss;
    struct EnemyBoss *work = ENEMY_WORK(boss, EnemyBoss);
    struct SpriteObj *sprite = work->sprites[7];
    s32 offsetX, shoulderX;
    s32 x, y;
    u16 oldAngle;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        if (boss->direction == 2)
        {
            offsetX = -16;
            shoulderX = -42;
        }
        else
        {
            offsetX = 16;
            shoulderX = 42;
        }
        arm->pos.x = sprite->x + sprite->offsetX + offsetX;
        arm->pos.y = sprite->y + sprite->offsetY - 24;
        arm->angle = 0;
        Sub_08012BAC(&arm->origin, arm->pos.x, arm->pos.y);
        ENEMY_STEP(enemy)++;
        Sub_0805493C(enemy, arm, 6);
        Sub_08055018(enemy, arm, arm->boss->pos.x + shoulderX, arm->boss->pos.y - 16);
        // fallthrough
    case 1:
        if (arm->boss->direction == 2)
            x = -Sin(arm->angle >> 8, 48);
        else
            x = Sin(arm->angle >> 8, 48);
        y = Cos(arm->angle >> 8, 40);
        oldAngle = arm->angle;
        arm->angle += 0x1800;
        arm->pos.x = arm->origin.x + x;
        arm->pos.y = y + arm->origin.y;
        if (arm->boss->direction == 2)
        {
            from.x = arm->boss->pos.x - 42;
            to.x = arm->pos.x + 16;
        }
        else
        {
            from.x = arm->boss->pos.x + 42;
            to.x = arm->pos.x - 16;
        }
        from.y = arm->boss->pos.y - 16;
        to.y = arm->pos.y;
        Sub_080550B4(enemy, arm, &from, &to);
        if (oldAngle < 0x3000 && arm->angle >= 0x3000)
        {
            if (++ENEMY_COUNT2(enemy) > 4)
                Sub_08054B90(enemy, arm, 1);
        }
        break;
    }
    return ARM_STAY;
}

// 0x08053E4C (state 4: shoot out and return)
s32 Sub_08053E4C(struct Enemy *enemy, struct BossArm *arm)
{
    struct MapOffset from;
    struct MapOffset to;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        arm->angle = 0;
        Sub_08012BAC(&arm->origin, arm->pos.x, arm->pos.y);
        arm->fixedPos.x.fixed = 0;
        arm->fixedPos.y.fixed = 0;
        arm->fixedPos.x.part.pixel = arm->pos.x;
        arm->fixedPos.y.part.pixel = arm->pos.y;
        if (arm->boss->direction == 2)
            arm->speedX = 0x300000;
        else
            arm->speedX = -0x300000;
        arm->speedY = ((arm->boss->body.bottom - gUnk_083046E4[ENEMY_WAIT(enemy)] - arm->pos.y) << 16) / 8;
        Sub_0805493C(enemy, arm, 1);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (arm->boss->direction == 2)
            arm->speedX += -0x60000;
        else
            arm->speedX += 0x60000;
        arm->fixedPos.x.fixed += arm->speedX;
        arm->fixedPos.y.fixed += arm->speedY;
        arm->pos.x = arm->fixedPos.x.part.pixel;
        arm->pos.y = arm->fixedPos.y.part.pixel;
        if (++ENEMY_COUNT2(enemy) > 7)
        {
            ENEMY_COUNT2(enemy) = 0;
            arm->pos.y = arm->boss->body.bottom - gUnk_083046E4[ENEMY_WAIT(enemy)];
            arm->fixedPos.x.fixed = arm->pos.x << 16;
            arm->fixedPos.y.fixed = arm->pos.y << 16;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        if (arm->boss->direction == 2)
            arm->fixedPos.x.fixed += -0x70000;
        else
            arm->fixedPos.x.fixed += 0x70000;
        arm->pos.x = arm->fixedPos.x.part.pixel;
        if ((arm->boss->direction == 2 && arm->pos.x <= arm->boss->pos.x - 24)
         || (arm->boss->direction == 3 && arm->pos.x >= arm->boss->pos.x + 24))
        {
            Sub_0802A0B0(324);
            Sub_08029E54(139);
            return 5;
        }
        break;
    }
    if (enemy->direction == 2)
    {
        from.x = arm->boss->pos.x - 24;
        to.x = arm->pos.x + 16;
    }
    else
    {
        from.x = arm->boss->pos.x + 24;
        to.x = arm->pos.x - 16;
    }
    from.y = arm->boss->pos.y - 16;
    to.y = arm->pos.y;
    Sub_080550B4(enemy, arm, &from, &to);
    return ARM_STAY;
}
