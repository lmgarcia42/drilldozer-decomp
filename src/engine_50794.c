#include "engine_50794.h"

#define abs(x) ((x) < 0 ? -(x) : (x))

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern u32 Sub_0800DF94(struct GameState *gs, s16 x, s16 y);
extern void Sub_0800FCD8(struct GameState *gs, struct MapRect *out);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);          // Shake the screen
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);              // Center of the player
extern bool32 Sub_08012884(u32 paletteId);
extern s32 Sub_08017604(struct GameState *gs, struct MapRect *out);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08019D9C(u16 offset, u8 count, u8 level, u16 color);
extern void Sub_08029DF4(u8 speed);
extern void Sub_0802E7C4(struct GameState *gs, struct MapOffset *out);              // Position of the drill
extern void Sub_080323AC(struct GameState *gs, s32 speedX, s32 speedY);             // Throw the player back
extern void Sub_0804CEDC(struct GameState *gs, struct MapOffset *pos, s32 arg2, s32 arg3); // Explosion
extern void Sub_0804D1C8(struct GameState *gs, struct MapOffset *pos);
extern bool32 Sub_08054B84(struct Enemy *enemy, struct EnemyBoss *boss);
extern void Sub_0805556C(struct Enemy *enemy);
extern void Sub_08055AA4(struct Enemy *enemy, s32 mode);
extern void *Sub_080561FC(struct Enemy *enemy);                                     // Is the drill stuck in it
extern void Sub_08076338(s32 song, s32 interval, u8 *timer);
extern u8 Sub_0807DA84(struct GameState *gs, s16 maxHp);
extern void Sub_0807DC90(u8 id, s32 oldHp, s32 newHp);

// ---------------------------------------------------------------- Enemy class

// 0x08050794
void Sub_08050794(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct EnemyBoss *boss = ENEMY_WORK(enemy, EnemyBoss);

    boss->savedAnims = AllocZeroed((BOSS_SPRITE_COUNT + 2) * sizeof(struct SpriteAnimState));
    boss->floorY = enemy->spawnPos.y + 8;
    Sub_0801AED0(enemy, gUnk_082F44A8.bottom);
    Sub_08048618(&enemy->body, &enemy->pos, &gUnk_082F44A8);
    VAULT_SYNC_RECTS(enemy);
    Sub_0801C194(enemy);
    boss->glowStep = 16;
    Sub_08052788(enemy, boss, TRUE);
    boss->arms[0] = Sub_0801B2C4(enemy, ENEMY_TYPE_BOSS_ARM, 0, enemy->spawnPos.x, enemy->spawnPos.y);
}

// 0x08050810
void Sub_08050810(struct Enemy *enemy)
{
    struct EnemyBoss *boss = ENEMY_WORK(enemy, EnemyBoss);
    s32 next;

    enemy->prevPos = enemy->pos;
    boss->armHit = 0;
    boss->landing = 0;
    boss->stateKind = gUnk_08304620[ENEMY_PHASE(enemy)].kind;
    next = gUnk_08304620[ENEMY_PHASE(enemy)].func(enemy, boss);
    if (next == BOSS_REMOVE)
    {
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
        return;
    }
    if (next != BOSS_STAY)
        Sub_08053798(enemy, boss, next);
    if (!gUnk_08304620[ENEMY_PHASE(enemy)].flag)
        boss->vulnerable = FALSE;
    Sub_08052A20(enemy, boss, FALSE);
    Sub_08053398(enemy, boss);
    Sub_080533DC(enemy, boss);
    Sub_08053290(enemy, boss, FALSE);
    Sub_0801C010(enemy, (u32)&boss->flash);
}

// 0x080508C0
void Sub_080508C0(struct Enemy *enemy)
{
    struct EnemyBoss *boss = ENEMY_WORK(enemy, EnemyBoss);
    u32 i;

    Sub_08052930(enemy, boss);
    for (i = 0; i < BOSS_SPRITE_COUNT; i++)
        Sub_08012884(gUnk_082F4530[i]);
    Sub_08012884(0x4A);
    Sub_08012884(0x4A);
    Free(boss->savedAnims);
}

// 0x080508FC
void Sub_080508FC(struct Enemy *enemy)
{
    struct EnemyBoss *boss = ENEMY_WORK(enemy, EnemyBoss);
    s32 i;

    for (i = 0; i < BOSS_SPRITE_COUNT; i++)
    {
        if (boss->sprites[i] != NULL)
            Sub_0801BF48(&boss->savedAnims[i], boss->sprites[i]);
    }
    if (boss->effect != NULL)
        Sub_0801BF48(&boss->savedAnims[BOSS_SPRITE_COUNT], boss->effect);
    if (boss->shellEffect != NULL)
        Sub_0801BF48(&boss->savedAnims[BOSS_SPRITE_COUNT + 1], boss->shellEffect);
    Sub_08052930(enemy, boss);
}

// 0x08050950
void Sub_08050950(struct Enemy *enemy)
{
    struct EnemyBoss *boss = ENEMY_WORK(enemy, EnemyBoss);
    s32 i;

    Sub_08052788(enemy, boss, FALSE);
    for (i = 0; i < BOSS_SPRITE_COUNT; i++)
    {
        if (boss->sprites[i] != NULL)
            Sub_0801BF58(&boss->savedAnims[i], boss->sprites[i]);
    }
    if (boss->effect != NULL)
        Sub_0801BF58(&boss->savedAnims[BOSS_SPRITE_COUNT], boss->effect);
    if (boss->shellEffect != NULL)
        Sub_0801BF58(&boss->savedAnims[BOSS_SPRITE_COUNT + 1], boss->shellEffect);
    Sub_08052A20(enemy, boss, TRUE);
    Sub_08053398(enemy, boss);
    Sub_080533DC(enemy, boss);
    Sub_08053290(enemy, boss, TRUE);
}

// 0x080509C8
u32 Sub_080509C8(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct EnemyBoss *boss = ENEMY_WORK(enemy, EnemyBoss);
    s32 index;

    if (enemy->hitPoints <= 0 || Sub_0800B234(enemy->gs, 1) == TRUE)
        return FALSE;
    switch (boss->landing)
    {
    case 0:
    default:
        if (boss->armState == BOSS_ARM_LOST)
            return FALSE;
        index = 0;
        break;
    case 1:
        index = 1;
        break;
    }
    Sub_0801C128(enemy, hit, index);
    return TRUE;
}

// 0x08050A1C
u32 Sub_08050A1C(struct Enemy *enemy, struct DrillHit *hit)
{
    struct MapRect rect;
    struct EnemyBoss *boss = ENEMY_WORK(enemy, EnemyBoss);
    s32 blocked = 0;
    s32 kind;
    s32 oldHp;
    u32 result;

    if (boss->armHit == 1)
        return 0;
    kind = Sub_08017604(enemy->gs, &rect);
    if (!boss->vulnerable || kind == 2)
        blocked++;
    else if (Sub_080561FC(enemy) == NULL)
        blocked++;
    if (blocked > 0)
    {
        Sub_0801BFE4(enemy, (u32)&ENEMY_WORK(enemy, EnemyBoss)->flash, 0);
        Sub_080117FC(enemy->gs, 0x80);
        return 0;
    }
    oldHp = enemy->hitPoints;
    result = Sub_0801B4B4(enemy, hit, 0xFFFC);
    Sub_0807DC90(boss->gaugeId, oldHp, enemy->hitPoints);
    if (boss->form == BOSS_FORM_SHELL)
    {
        if (result == 2)
        {
            enemy->state ^= ENEMY_STATE_DEAD;
            boss->beaten = TRUE;
            Sub_08053798(enemy, boss, 7);
        }
        else if (result == 1)
        {
            if (ENEMY_PHASE(enemy) != 6)
            {
                Sub_08029E54(252);
                Sub_08053798(enemy, boss, 6);
            }
            Sub_08029E54(61);
        }
    }
    else
    {
        if (result == 2)
        {
            Sub_08029DF4(4);
            Sub_08053798(enemy, boss, 19);
        }
        else if (result == 1)
        {
            if (ENEMY_PHASE(enemy) != 17)
            {
                Sub_08029E54(251);
                boss->startHitPoints = oldHp;
                Sub_08053798(enemy, boss, 17);
            }
            Sub_08029E54(61);
        }
    }
    return result;
}

// 0x08050B50
u32 Sub_08050B50(struct Enemy *enemy, struct DrillHit *hit)
{
    struct MapRect drill;
    struct MapOffset player;
    struct MapRect rect;
    struct MapOffset pos;
    struct EnemyBoss *boss = ENEMY_WORK(enemy, EnemyBoss);

    if (!boss->vulnerable || enemy->hitPoints <= 0)
    {
        Sub_080561A4(enemy);
        return FALSE;
    }
    Sub_08017604(enemy->gs, &drill);
    if (boss->stateKind == 2 || boss->stateKind == 6)
    {
        Sub_0801174C(enemy->gs, &player.x, &player.y);
        if (hit->direction != 0)
            return FALSE;
        Sub_08048618(&rect, &enemy->pos, &gUnk_082F44C8);
        if (!Sub_08012D78(&drill, &rect))
            return FALSE;
        switch (Sub_08056294(enemy, &enemy->body))
        {
        case 0:
            return FALSE;
        case 1:
            boss->startHitPoints = enemy->hitPoints;
            Sub_08029E54(166);
            break;
        }
    }
    else
    {
        Sub_08012BAC(&pos, boss->sprites[4]->x, boss->sprites[4]->y);
        Sub_08048618(&boss->headRect, &pos, &gUnk_082F44B0);
        if (!Sub_08012D78(&drill, &boss->headRect))
            return FALSE;
        switch (Sub_08056294(enemy, &boss->headRect))
        {
        case 0:
            return FALSE;
        case 1:
            boss->startHitPoints = enemy->hitPoints;
            break;
        }
    }
    return TRUE;
}

// ---------------------------------------------------------------- First form

// 0x08050C40 (state 0: appear)
s32 Sub_08050C40(struct Enemy *enemy, struct EnemyBoss *boss)
{
    s32 i;

    if (boss->skipIntro == 1 && ENEMY_STEP(enemy) != 0)
    {
        Sub_080529A4(enemy, boss, 0);
        boss->skipIntro = 0;
        boss->waiting = 0;
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_STEP(enemy) = 100;
    }
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        boss->form = BOSS_FORM_SHELL;
        boss->noGlow = TRUE;
        Sub_080535AC(enemy, boss, 1);
        Sub_080529A4(enemy, boss, 1);
        if (boss->skipIntro == 0)
            Sub_08029E54(73);
        if (!Sub_0801C50C(enemy))
        {
            Sub_0801CE04(enemy);
            ENEMY_STEP(enemy)++;
        }
        else
        {
            ENEMY_STEP(enemy) += 2;
        }
        break;
    case 1:
        if (Sub_0801CE10(enemy) == TRUE)
            ENEMY_STEP(enemy)++;
        break;
    case 2:
        if (++ENEMY_COUNT2(enemy) > 50)
        {
            Sub_080529A4(enemy, boss, 0);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    default:
        if (boss->waiting == 0)
        {
            for (i = 1; i < BOSS_ARM_COUNT; i++)
                boss->arms[i] = Sub_0801B2C4(enemy, ENEMY_TYPE_BOSS_ARM, 0, enemy->spawnPos.x, enemy->spawnPos.y);
            return 1;
        }
        break;
    }
    return BOSS_STAY;
}

// 0x08050D50 (state 1: walk back and forth)
s32 Sub_08050D50(struct Enemy *enemy, struct EnemyBoss *boss)
{
    struct MapRect rect;

    if (boss->armState == BOSS_ARM_LOST)
        return 4;
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0801C194(enemy);
        Sub_080529A4(enemy, boss, 2);
        boss->stepTimer = 0;
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        Sub_0800E014(enemy->gs, &rect);
        boss->stepTimer++;
        if (Mod(boss->stepTimer, 16) == 0)
        {
            boss->stepTimer = 0;
            Sub_08029E54(57);
        }
        if (enemy->direction == 2)
        {
            if (!boss->walkRight)
            {
                enemy->speed.x.fixed = -0xA000;
                if (Sub_0801C72C(enemy, NULL) == TRUE || Sub_0805353C(enemy, boss, 0) == 0)
                {
                    boss->walkRight ^= 1;
                    boss->stepTimer = 0;
                    Sub_080529A4(enemy, boss, 3);
                }
            }
            else
            {
                enemy->speed.x.fixed = 0xA000;
                if (Sub_0801C72C(enemy, NULL) == TRUE || Sub_0805353C(enemy, boss, 0) == 1)
                {
                    boss->walkRight ^= 1;
                    boss->stepTimer = 0;
                    Sub_080529A4(enemy, boss, 2);
                }
            }
        }
        else
        {
            if (!boss->walkRight)
            {
                enemy->speed.x.fixed = -0xA000;
                if (Sub_0801C72C(enemy, NULL) == TRUE || Sub_0805353C(enemy, boss, 0) == 1)
                {
                    boss->walkRight ^= 1;
                    boss->stepTimer = 0;
                    Sub_080529A4(enemy, boss, 2);
                }
            }
            else
            {
                enemy->speed.x.fixed = 0xA000;
                if (Sub_0801C72C(enemy, NULL) == TRUE || Sub_0805353C(enemy, boss, 0) == 0)
                {
                    boss->walkRight ^= 1;
                    boss->stepTimer = 0;
                    Sub_080529A4(enemy, boss, 3);
                }
            }
        }
        if (++ENEMY_COUNT2(enemy) == 60)
        {
            enemy->speed.x.fixed = 0;
            return 2;
        }
        break;
    }
    return BOSS_STAY;
}

// 0x08050EE8 (state 2: hop and swing an arm)
s32 Sub_08050EE8(struct Enemy *enemy, struct EnemyBoss *boss)
{
    if (boss->armState == BOSS_ARM_LOST)
        return 4;
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_080529A4(enemy, boss, 0);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (++ENEMY_COUNT2(enemy) == 20)
        {
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        Sub_080529A4(enemy, boss, 10);
        ENEMY_STEP(enemy)++;
        break;
    case 3:
        if (boss->animDone)
        {
            Sub_080529A4(enemy, boss, 11);
            Sub_0801CD90(enemy, &gUnk_082F4508, &boss->bounces, 2);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 4:
        if (Sub_0801CCF0(enemy, &gUnk_082F4508, &boss->bounces, 1) == TRUE)
        {
            Sub_08029E54(155);
            Sub_08010A64(2, 0, 3, 0);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 5:
        if (boss->animDone)
        {
            Sub_080529A4(enemy, boss, 12);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 6:
        if (boss->animDone)
        {
            Sub_080529A4(enemy, boss, 4);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 7:
        if (++ENEMY_COUNT2(enemy) > 8)
        {
            Sub_080535AC(enemy, boss, 2);
            Sub_08029E54(78);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 8:
        if (boss->animDone)
            ENEMY_STEP(enemy)++;
        break;
    default:
        if (++ENEMY_COUNT2(enemy) > 20)
            return 3;
        break;
    }
    return BOSS_STAY;
}

// 0x08051058 (state 3: attack with the arms)
s32 Sub_08051058(struct Enemy *enemy, struct EnemyBoss *boss)
{
    boss->vulnerable = FALSE;
    if (boss->armState == BOSS_ARM_LOST)
        return 4;
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_080529A4(enemy, boss, 5);
        Sub_080535AC(enemy, boss, 3);
        ENEMY_TIMER(enemy) = Sub_080536E8(enemy, boss);
        boss->stepTimer = 0;
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        Sub_08076338(324, 8, &boss->stepTimer);
        if (Sub_08054B84(enemy, boss) == TRUE)
        {
            Sub_080529A4(enemy, boss, 6);
            Sub_080535AC(enemy, boss, Sub_08053758(ENEMY_TIMER(enemy))->command);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        if (boss->animDone)
        {
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        if (ENEMY_COUNT2(enemy) == 0)
        {
            boss->vulnerable = TRUE;
            ENEMY_COUNT2(enemy) = Sub_08053758(ENEMY_TIMER(enemy))->delay;
            boss->unk5A = 0;
            ENEMY_TIMER(enemy) = 0;
            ENEMY_STEP(enemy) = 100;
        }
        else
        {
            ENEMY_COUNT2(enemy)--;
        }
        break;
    default:
        boss->vulnerable = TRUE;
        if (ENEMY_COUNT2(enemy) == 0)
        {
            boss->vulnerable = FALSE;
            Sub_080535AC(enemy, boss, 1);
            return 1;
        }
        ENEMY_COUNT2(enemy)--;
        break;
    }
    return BOSS_STAY;
}

// 0x08051194 (state 4: jump at the player after losing an arm)
s32 Sub_08051194(struct Enemy *enemy, struct EnemyBoss *boss)
{
    struct MapOffset center;
    struct MapOffset player;
    s32 distance;
    u16 oldAngle;
    s32 busy = FALSE;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_080117BC(enemy->gs, &center);
        distance = center.x - enemy->pos.x;
        if (distance < 0)
            distance = -distance;
        if (distance < 80)
            return 5;
        Sub_0801C194(enemy);
        Sub_080529A4(enemy, boss, 0);
        Sub_080535AC(enemy, boss, 1);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (++ENEMY_COUNT2(enemy) > 60)
        {
            ENEMY_COUNT2(enemy) = 0;
            Sub_0801174C(enemy->gs, &player.x, &player.y);
            distance = player.x - enemy->pos.x;
            if (distance < 0)
                distance = -distance;
            distance -= 72;
            if (distance < 0)
            {
                ENEMY_STEP(enemy) = 3;
            }
            else
            {
                boss->angle = 0;
                enemy->speed.y.fixed = 0;
                enemy->speed.x.fixed = distance << 16;
                enemy->speed.x.fixed /= 32;
                Sub_0801CECC(enemy);
                Sub_080529A4(enemy, boss, 14);
                ENEMY_STEP(enemy)++;
            }
        }
        break;
    case 2:
        busy = TRUE;
        oldAngle = boss->angle;
        boss->angle += 0x400;
        if ((s16)boss->angle < 0)
            boss->angle = 0x8000;
        if (oldAngle < 0x4000 && boss->angle >= 0x4000)
            Sub_080529A4(enemy, boss, 15);
        if (enemy->direction == 2)
            enemy->fixedPos.x.fixed -= enemy->speed.x.fixed;
        else
            enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
        enemy->pos.x = enemy->fixedPos.x.part.pixel;
        enemy->pos.y = enemy->fixedPos.y.part.pixel - Sin(boss->angle >> 8, 64);
        if ((s16)boss->angle < 0)
        {
            Sub_0801CECC(enemy);
            Sub_080529A4(enemy, boss, 16);
            Sub_08029E54(155);
            Sub_08010A64(3, 0, 6, 0);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        if (++ENEMY_COUNT2(enemy) > 10)
        {
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
            enemy->speed.x.fixed = 0;
            Sub_080529A4(enemy, boss, 8);
            Sub_080529E4(enemy, boss, 0);
            Sub_08029E54(270);
            boss->effectActive = TRUE;
        }
        break;
    case 4:
        if (boss->animDone)
            ENEMY_STEP(enemy)++;
        break;
    case 5:
        if (++ENEMY_COUNT2(enemy) > 20)
        {
            Sub_080529A4(enemy, boss, 9);
            Sub_080529E4(enemy, boss, 1);
            Sub_0801CECC(enemy);
            if (enemy->direction == 2)
                enemy->speed.x.fixed = -0x30000;
            else
                enemy->speed.x.fixed = 0x30000;
            Sub_0801CEB8(enemy, -0x80000);
            busy = TRUE;
            Sub_08029E54(90);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 6:
        busy = TRUE;
        if (Sub_0801CE78(enemy, 0x60000, 0x28000) == TRUE)
        {
            Sub_08053764(enemy, boss);
            Sub_08010A64(2, 0, 3, 0);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 7:
        boss->landing = 1;
        if (boss->animDone)
            ENEMY_STEP(enemy)++;
        break;
    case 8:
        boss->landing = 1;
        if (++ENEMY_COUNT2(enemy) > 10)
        {
            boss->effectActive = FALSE;
            return 5;
        }
        break;
    }
    if (!busy && boss->landing == 0 && Sub_08053524(enemy, boss) == TRUE)
    {
        boss->effectActive = FALSE;
        enemy->speed.x.fixed = 0;
        return 5;
    }
    return BOSS_STAY;
}

// 0x080514A0 (state 5: hop back into range)
s32 Sub_080514A0(struct Enemy *enemy, struct EnemyBoss *boss)
{
    struct MapOffset player;
    struct MapRect rect;
    s32 range;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_080529A4(enemy, boss, 10);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (boss->animDone)
        {
            Sub_0801174C(enemy->gs, &player.x, &player.y);
            if (boss->armState == BOSS_ARM_LOST)
            {
                Sub_0800FCD8(enemy->gs, &rect);
                if (player.x >= rect.left + 120)
                {
                    enemy->speed.x.fixed = -0x30000;
                    enemy->direction = 3;
                }
                else
                {
                    enemy->speed.x.fixed = 0x30000;
                    enemy->direction = 2;
                }
            }
            else
            {
                Sub_080529A4(enemy, boss, 11);
                if (enemy->pos.x < player.x)
                {
                    enemy->speed.x.fixed = -0x30000;
                    enemy->direction = 3;
                }
                else
                {
                    enemy->speed.x.fixed = 0x30000;
                    enemy->direction = 2;
                }
            }
            Sub_0801CD90(enemy, &gUnk_082F44EC, &boss->bounces, 2);
            Sub_080529A4(enemy, boss, 11);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        if (ENEMY_COUNT2(enemy) < 10)
            ENEMY_COUNT2(enemy)++;
        if (Sub_0801CCF0(enemy, &gUnk_082F44EC, &boss->bounces, 1) == TRUE)
        {
            Sub_08029E54(155);
            Sub_08010A64(2, 0, 3, 0);
            ENEMY_TIMER(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        if (boss->animDone)
        {
            range = Sub_0805353C(enemy, boss, 0);
            if (ENEMY_COUNT2(enemy) == 10 && range > 0)
            {
                ENEMY_STEP(enemy)++;
                ENEMY_COUNT2(enemy) = 0;
                boss->bounces = 0;
                Sub_080529A4(enemy, boss, 12);
            }
            else
            {
                Sub_0801CD90(enemy, &gUnk_082F44EC, &boss->bounces, 2);
                Sub_080529A4(enemy, boss, 11);
                ENEMY_STEP(enemy)--;
            }
        }
        break;
    case 4:
        if (boss->animDone)
        {
            Sub_0801C194(enemy);
            Sub_080529A4(enemy, boss, 0);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 5:
        if (++ENEMY_COUNT2(enemy) > 30)
            return 1;
        break;
    }
    return BOSS_STAY;
}

// 0x08051680 (state 6: drilled)
s32 Sub_08051680(struct Enemy *enemy, struct EnemyBoss *boss)
{
    struct MapOffset pos;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0801C194(enemy);
        if (ENEMY_ANIM(enemy) != 13)
            Sub_080529A4(enemy, boss, 13);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (Sub_080561FC(enemy) != NULL)
        {
            if (enemy->hitPoints > boss->startHitPoints - 20)
                break;
            Sub_080561A4(enemy);
            Sub_0802E7C4(enemy->gs, &pos);
            if (enemy->direction == 2)
            {
                Sub_080323AC(enemy->gs, -5, -3);
                pos.x -= 8;
            }
            else
            {
                Sub_080323AC(enemy->gs, 5, -3);
                pos.x += 8;
            }
            Sub_0804CEDC(enemy->gs, &pos, 1, 0);
            Sub_08029E54(23);
        }
        boss->vulnerable = FALSE;
        ENEMY_STEP(enemy)++;
        break;
    case 2:
        Sub_080535AC(enemy, boss, 1);
        boss->vulnerable = FALSE;
        boss->shake = 0;
        Sub_0802A0B0(252);
        return 5;
    }
    return BOSS_STAY;
}

// 0x0805178C (state 7: the shell breaks)
s32 Sub_0805178C(struct Enemy *enemy, struct EnemyBoss *boss)
{
    u8 bounces;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_080561A4(enemy);
        boss->form = BOSS_FORM_BARE;
        Sub_08052980(enemy, boss);
        Sub_0804D1C8(enemy->gs, &enemy->pos);
        Sub_08029E54(31);
        Sub_0801CD90(enemy, &gUnk_082F44D0, &ENEMY_COUNT2(enemy), 1);
        boss->beaten = TRUE;
        Sub_080529A4(enemy, boss, 17);
        Sub_08029E54(251);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        bounces = ENEMY_COUNT2(enemy);
        if (Sub_0801CCF0(enemy, &gUnk_082F44D0, &ENEMY_COUNT2(enemy), 2) == TRUE)
        {
            Sub_08010A64(3, 0, 5, 0);
            Sub_08029E54(155);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        else if (bounces != ENEMY_COUNT2(enemy))
        {
            Sub_08010A64(3, 0, 5, 0);
            Sub_08029E54(155);
        }
        break;
    case 2:
        if (++ENEMY_COUNT2(enemy) > 30)
            return 8;
        break;
    }
    return BOSS_STAY;
}

// ---------------------------------------------------------------- Second form

// 0x08051874 (state 8: set up the second form)
s32 Sub_08051874(struct Enemy *enemy, struct EnemyBoss *boss)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        enemy->hitPoints = 60;
        enemy->maxHitPoints = 60;
        boss->gaugeId = Sub_0807DA84(enemy->gs, 60);
        boss->form = BOSS_FORM_BARE;
        Sub_080529A4(enemy, boss, 17);
        Sub_080484E4(enemy->gs, 1, 2, &boss->posLeft);
        Sub_080484E4(enemy->gs, 2, 2, &boss->posRight);
        boss->effect->oam.bits.paletteNum = Sub_08012810(0x4A);
        Sub_08012884(0x1B);
        Sub_0805556C(enemy);
        return 9;
    }
    return BOSS_STAY;
}

// 0x080518F4 (state 9: fly to the side away from the player)
s32 Sub_080518F4(struct Enemy *enemy, struct EnemyBoss *boss)
{
    struct MapOffset player;
    struct MapRect rect;
    struct MapOffset delta;
    s32 middle;
    s32 frames;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0801CECC(enemy);
        Sub_080117BC(enemy->gs, &player);
        Sub_0800FCD8(enemy->gs, &rect);
        middle = rect.left + (rect.right - rect.left) / 2;
        if (player.x < middle)
        {
            delta = boss->posLeft;
            boss->side = 3;
        }
        else
        {
            delta = boss->posRight;
            boss->side = 2;
        }
        delta.x -= enemy->pos.x;
        delta.y -= enemy->pos.y;
        frames = (s32)Sub_08048390(abs(delta.x), abs(delta.y)) / 6;
        enemy->speed.x.fixed = (delta.x << 16) / frames;
        enemy->speed.y.fixed = (delta.y << 16) / frames;
        ENEMY_COUNT2(enemy) = frames;
        Sub_080529A4(enemy, boss, 18);
        boss->effectActive = TRUE;
        Sub_080529E4(enemy, boss, 2);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
        enemy->fixedPos.y.fixed += enemy->speed.y.fixed;
        Sub_0801CEE4(enemy);
        if (--ENEMY_COUNT2(enemy) == 0)
        {
            Sub_08055AA4(enemy, 1);
            Sub_0801CECC(enemy);
            return 10;
        }
        break;
    }
    return BOSS_STAY;
}

// 0x08051A28 (state 10: hover, swinging to the other side when approached)
s32 Sub_08051A28(struct Enemy *enemy, struct EnemyBoss *boss)
{
    struct MapOffset player;
    s32 distance;
    s32 offsetX, offsetY;

    Sub_080117BC(enemy->gs, &player);
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0801CECC(enemy);
        Sub_0801C194(enemy);
        ENEMY_TIMER(enemy) = 0;
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        enemy->pos.y = Sin(ENEMY_COUNT2(enemy), 4) + enemy->fixedPos.y.part.pixel;
        ENEMY_COUNT2(enemy) += 10;
        if (++ENEMY_TIMER(enemy) >= 150)
        {
            ENEMY_TIMER(enemy) = 0;
            return 11;
        }
        distance = player.x - enemy->pos.x;
        if (abs(distance) > 64)
            break;
        if (boss->side == 2)
        {
            boss->distance = boss->posLeft.x - enemy->pos.x;
            boss->side = 3;
        }
        else
        {
            boss->distance = boss->posRight.x - enemy->pos.x;
            boss->side = 2;
        }
        boss->distance /= 2;
        enemy->pos.x += boss->distance;
        Sub_0801CECC(enemy);
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_STEP(enemy)++;
        Sub_08029E54(109);
        boss->speedY = ((boss->posLeft.y - enemy->pos.y) << 16) / 12;
        // fallthrough
    case 2:
        enemy->fixedPos.y.fixed += boss->speedY;
        offsetX = Cos(ENEMY_COUNT2(enemy), abs(boss->distance));
        offsetY = Sin(ENEMY_COUNT2(enemy), 16);
        if (boss->distance > 0)
            enemy->pos.x = enemy->fixedPos.x.part.pixel - offsetX;
        else
            enemy->pos.x = enemy->fixedPos.x.part.pixel + offsetX;
        enemy->pos.y = enemy->fixedPos.y.part.pixel - offsetY;
        ENEMY_COUNT2(enemy) += 10;
        if (ENEMY_COUNT2(enemy) >= 128)
        {
            enemy->pos.y = boss->posLeft.y;
            Sub_0801CECC(enemy);
            Sub_0801C194(enemy);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)--;
        }
        break;
    }
    return BOSS_STAY;
}

// 0x08051BDC (state 11: circle over the player and dive)
s32 Sub_08051BDC(struct Enemy *enemy, struct EnemyBoss *boss)
{
    s32 distance;
    s32 offsetX, offsetY;
    struct MapOffset delta;
    s32 frames;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0801C194(enemy);
        Sub_080529A4(enemy, boss, 19);
        Sub_080529E4(enemy, boss, 3);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (++ENEMY_COUNT2(enemy) <= 15)
            break;
        ENEMY_COUNT2(enemy) = 0;
        Sub_080117BC(enemy->gs, &boss->target);
        boss->target.y = boss->floorY;
        distance = boss->target.x - enemy->pos.x;
        if (distance > 0)
        {
            boss->distance = distance - 4;
        }
        else
        {
            s32 margin = 4;

            distance = margin - abs(distance);
            boss->distance = distance;
        }
        boss->distance /= 2;
        enemy->pos.x += boss->distance;
        Sub_0801CECC(enemy);
        Sub_0801C194(enemy);
        boss->angle = 0;
        Sub_08029E54(109);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 2:
        offsetX = Cos(ENEMY_COUNT2(enemy), abs(boss->distance));
        offsetY = Sin(boss->angle >> 8, 32);
        if (boss->distance > 0)
            enemy->pos.x = enemy->fixedPos.x.part.pixel - offsetX;
        else
            enemy->pos.x = enemy->fixedPos.x.part.pixel + offsetX;
        enemy->pos.y = enemy->fixedPos.y.part.pixel + offsetY;
        ENEMY_COUNT2(enemy) += 7;
        boss->angle += 0xA00;
        if (ENEMY_COUNT2(enemy) >= 128)
        {
            Sub_0801CECC(enemy);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        if (++ENEMY_COUNT2(enemy) > 0)
        {
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 4:
        Sub_0801C194(enemy);
        Sub_080117BC(enemy->gs, &boss->target);
        boss->target.y = boss->floorY;
        delta.x = boss->target.x - enemy->pos.x;
        delta.y = boss->target.y - enemy->drillRect.bottom;
        frames = (s32)Sub_08048390(abs(delta.x), abs(delta.y)) / 8;
        enemy->speed.x.fixed = (delta.x << 16) / frames;
        enemy->speed.y.fixed = (delta.y << 16) / frames;
        Sub_080529E4(enemy, boss, 3);
        Sub_08029E54(110);
        ENEMY_COUNT2(enemy) = frames;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 5:
        boss->vulnerable = TRUE;
        enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
        enemy->fixedPos.y.fixed += enemy->speed.y.fixed;
        Sub_0801CEE4(enemy);
        if (--ENEMY_COUNT2(enemy) == 0)
        {
            boss->vulnerable = FALSE;
            boss->effectActive = FALSE;
            Sub_0801CECC(enemy);
            Sub_08029E54(180);
            Sub_08010A64(4, 0, 8, 0);
            Sub_080529A4(enemy, boss, 20);
            Sub_08055AA4(enemy, 2);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 6:
        if (boss->animDone)
            return 9;
        break;
    }
    return BOSS_STAY;
}

// 0x08051E8C (state 12: shake)
s32 Sub_08051E8C(struct Enemy *enemy, struct EnemyBoss *boss)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_080529A4(enemy, boss, 17);
        boss->shake = 2;
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (++ENEMY_COUNT2(enemy) > 30)
            return 13;
        boss->shake ^= 2;
        break;
    }
    return BOSS_STAY;
}

// 0x08051EE4 (state 13: jump onto the player)
s32 Sub_08051EE4(struct Enemy *enemy, struct EnemyBoss *boss)
{
    struct MapOffset player;
    s32 frames;
    register s32 speed asm("r1"); /* FAKEMATCH: agbcc swaps it with step otherwise */
    s32 step;

    if (boss->animDone)
        boss->effectActive = FALSE;
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0801CECC(enemy);
        Sub_0801CE04(enemy);
        frames = 1;
        step = -0x8000;
        speed = 0x80000 + step;
        do
        {
            frames++;
            speed += step;
        } while (speed > 0);
        Sub_0801174C(enemy->gs, &player.x, &player.y);
        enemy->speed.x.fixed = ((player.x - enemy->pos.x) << 16) / (frames * 2 + 3);
        enemy->speed.y.fixed = -0x80000;
        Sub_080529A4(enemy, boss, 18);
        boss->effectActive = TRUE;
        Sub_080529E4(enemy, boss, 2);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        Sub_0801C88C(enemy);
        enemy->speed.y.fixed += 0x8000;
        if (enemy->speed.y.fixed >= 0)
        {
            Sub_080529A4(enemy, boss, 19);
            Sub_080529E4(enemy, boss, 3);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        Sub_0801C72C(enemy, NULL);
        if (++ENEMY_COUNT2(enemy) > 3)
        {
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        boss->vulnerable = TRUE;
        if (Sub_0801C9B4(enemy) == TRUE)
        {
            boss->vulnerable = FALSE;
            Sub_08029E54(28);
            Sub_08010A64(4, 0, 8, 0);
            Sub_080529A4(enemy, boss, 20);
            Sub_0801CE04(enemy);
            ENEMY_STEP(enemy)++;
        }
        else
        {
            enemy->speed.y.fixed += 0x8000;
        }
        break;
    case 4:
        if (boss->animDone)
        {
            boss->effectActive = FALSE;
            enemy->speed.x.fixed = 0;
            enemy->speed.y.fixed = 0;
            return 14;
        }
        break;
    }
    return BOSS_STAY;
}

// 0x08052074 (state 14: rest)
s32 Sub_08052074(struct Enemy *enemy, struct EnemyBoss *boss)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_080529A4(enemy, boss, 17);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (++ENEMY_COUNT2(enemy) > 30)
            return 15;
        break;
    }
    return BOSS_STAY;
}

// 0x080520B4 (state 15: turn around with a jump)
s32 Sub_080520B4(struct Enemy *enemy, struct EnemyBoss *boss)
{
    struct MapOffset player;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_080117BC(enemy->gs, &player);
        if ((enemy->direction == 2 && player.x < enemy->pos.x)
         || (enemy->direction == 3 && player.x > enemy->pos.x))
            return 12;
        Sub_080529A4(enemy, boss, 17);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        Sub_0801CECC(enemy);
        Sub_0801CEB8(enemy, -0xA0000);
        Sub_080529A4(enemy, boss, 18);
        Sub_080529E4(enemy, boss, 2);
        boss->effectActive = TRUE;
        ENEMY_STEP(enemy)++;
        break;
    case 2:
        if (Sub_0801CE78(enemy, 0x60000, 0x10000) == TRUE)
        {
            Sub_080529A4(enemy, boss, 20);
            Sub_08029E54(155);
            Sub_08010A64(2, 0, 4, 0);
            boss->effectActive = FALSE;
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        else if (ENEMY_COUNT2(enemy) == 0 && enemy->fallSpeed > 0)
        {
            Sub_0801C194(enemy);
            Sub_080529A4(enemy, boss, 19);
            Sub_080529E4(enemy, boss, 3);
            boss->effectActive = FALSE;
            ENEMY_COUNT2(enemy)++;
        }
        break;
    case 3:
        if (++ENEMY_COUNT2(enemy) > 30 && boss->animDone)
        {
            Sub_080529A4(enemy, boss, 17);
            return 12;
        }
        break;
    }
    return BOSS_STAY;
}

// 0x08052208 (state 16: jump towards the middle)
s32 Sub_08052208(struct Enemy *enemy, struct EnemyBoss *boss)
{
    struct MapRect rect;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0800FCD8(enemy->gs, &rect);
        if (rect.left + (rect.right - rect.left) / 2 < enemy->pos.x)
        {
            enemy->direction = 2;
            enemy->speed.x.fixed = -0x50000;
        }
        else
        {
            enemy->direction = 3;
            enemy->speed.x.fixed = 0x50000;
        }
        Sub_0801CECC(enemy);
        Sub_0801CEB8(enemy, -0x80000);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (Sub_0801CE78(enemy, 0x60000, 0x10000) == TRUE)
        {
            Sub_080529A4(enemy, boss, 17);
            Sub_08029E54(155);
            Sub_08010A64(2, 0, 4, 0);
            ENEMY_STEP(enemy)++;
        }
        break;
    default:
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = 0;
        Sub_0801CECC(enemy);
        return 15;
    }
    return BOSS_STAY;
}

// 0x080522D0 (state 17: drilled, carries the player up)
s32 Sub_080522D0(struct Enemy *enemy, struct EnemyBoss *boss)
{
    struct MapOffset pos;
    s32 released = FALSE;

    boss->vulnerable = TRUE;
    Sub_08055AA4(enemy, 3);
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        boss->effectActive = TRUE;
        Sub_080529A4(enemy, boss, 21);
        Sub_080529E4(enemy, boss, 4);
        Sub_0801CECC(enemy);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (enemy->pos.y >= boss->floorY - 160)
        {
            enemy->fixedPos.y.fixed -= 0x20000;
            Sub_0801CEE4(enemy);
        }
        if (enemy->pos.y < boss->floorY - 96)
        {
            enemy->pos.x = Sin(ENEMY_COUNT2(enemy), 32) + enemy->fixedPos.x.part.pixel;
            ENEMY_COUNT2(enemy) += 20;
        }
        if (!enemy->drillHitting)
        {
            released = TRUE;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        released = TRUE;
        break;
    }
    if (Sub_080561FC(enemy) != NULL)
    {
        if (enemy->hitPoints <= boss->startHitPoints - 20 || released == TRUE)
        {
            Sub_0802E7C4(enemy->gs, &pos);
            Sub_080561A4(enemy);
            Sub_08017780(enemy->gs);
            Sub_080323AC(enemy->gs, 0, 0);
            Sub_0804CEDC(enemy->gs, &pos, 1, 0);
            pos.x += 8;
            pos.y += 4;
            Sub_0804CEDC(enemy->gs, &pos, 1, 2);
            pos.x -= 14;
            pos.y -= 6;
            Sub_0804CEDC(enemy->gs, &pos, 1, 4);
            Sub_08029E54(290);
            boss->vulnerable = FALSE;
            boss->shake = 0;
            return 18;
        }
    }
    else if (released == TRUE)
    {
        boss->vulnerable = FALSE;
        return 18;
    }
    return BOSS_STAY;
}

// 0x08052470 (state 18: recover)
s32 Sub_08052470(struct Enemy *enemy, struct EnemyBoss *boss)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        if (++ENEMY_COUNT2(enemy) > 20)
        {
            Sub_080529A4(enemy, boss, 17);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 1:
        return 9;
    }
    return BOSS_STAY;
}

// 0x080524B4 (state 19: defeated, explodes while falling out of the room)
s32 Sub_080524B4(struct Enemy *enemy, struct EnemyBoss *boss)
{
    struct MapRect rect;
    struct MapOffset pos;
    s32 middle;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08055AA4(enemy, 2);
        if (ENEMY_ANIM(enemy) != 21)
            Sub_080529A4(enemy, boss, 21);
        Sub_0800FCD8(enemy->gs, &rect);
        middle = rect.left + (rect.right - rect.left) / 2;
        if (enemy->pos.x < middle)
            enemy->speed.x.fixed = 0xC000;
        else
            enemy->speed.x.fixed = -0xC000;
        enemy->speed.y.fixed = 0x8000;
        Sub_0801CECC(enemy);
        boss->angle = 0;
        boss->bounces = 0;
        boss->shake = 0;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        boss->shake ^= 4;
        if (ENEMY_TIMER(enemy) % 4 == 0)
        {
            pos.x = enemy->pos.x + gUnk_083046C8[ENEMY_COUNT2(enemy)].x;
            pos.y = enemy->pos.y + gUnk_083046C8[ENEMY_COUNT2(enemy)].y;
            Sub_0804CEDC(enemy->gs, &pos, 1, 0);
            Sub_08029E54(290);
            if (++ENEMY_COUNT2(enemy) > 6)
                ENEMY_COUNT2(enemy) = 0;
        }
        if (++ENEMY_TIMER(enemy) > 30)
        {
            ENEMY_TIMER(enemy) %= 4;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        if (Sub_080561A4(enemy) == TRUE)
            Sub_080323AC(enemy->gs, 0, 0);
        Sub_08029E54(221);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 3:
        boss->shake ^= 4;
        enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
        enemy->fixedPos.y.fixed += enemy->speed.y.fixed;
        enemy->pos.x = enemy->fixedPos.x.part.pixel;
        enemy->pos.y = enemy->fixedPos.y.part.pixel;
        boss->angle += 0x800;
        boss->bounces++;
        if (boss->bounces % 6 == 0)
        {
            if (enemy->speed.x.fixed > 0)
                pos.x = enemy->pos.x - 24;
            else
                pos.x = enemy->pos.x + 24;
            pos.y = enemy->pos.y - 32;
            pos.x += Random() % 8;
            pos.y -= Random() % 8;
            Sub_0804CEDC(enemy->gs, &pos, 3, Random() % 4);
        }
        if (ENEMY_TIMER(enemy) % 4 == 0)
        {
            pos.x = enemy->pos.x + gUnk_083046C8[ENEMY_COUNT2(enemy)].x;
            pos.y = enemy->pos.y + gUnk_083046C8[ENEMY_COUNT2(enemy)].y;
            Sub_0804CEDC(enemy->gs, &pos, 1, 0);
            Sub_08029E54(290);
            if (++ENEMY_COUNT2(enemy) > 6)
                ENEMY_COUNT2(enemy) = 0;
        }
        ENEMY_TIMER(enemy)++;
        if (boss->leaveTimer != 0 || (u8)Sub_0800DF94(enemy->gs, enemy->pos.x, enemy->pos.y) == 1)
        {
            if (++boss->leaveTimer > 90)
                boss->finished = TRUE;
        }
        break;
    default:
        if (++ENEMY_COUNT2(enemy) > 200)
            return 20;
        break;
    }
    return BOSS_STAY;
}

// 0x08052784 (state 20)
s32 Sub_08052784(struct Enemy *enemy, struct EnemyBoss *boss)
{
    return BOSS_REMOVE;
}

// ---------------------------------------------------------------- Sprites

// 0x08052788
void Sub_08052788(struct Enemy *enemy, struct EnemyBoss *boss, u32 start)
{
    struct SpriteTemplate tpl = {1, 1, 5};
    s32 i;

    for (i = 0; i < BOSS_SPRITE_COUNT; i++)
    {
        if (boss->form == BOSS_FORM_BARE)
        {
            switch (i)
            {
            case 4:
            case 5:
                boss->sprites[i] = NULL;
                continue;
            }
        }
        if (i == 9)
        {
            boss->sprites[9] = Sprite_CreateRetry(&tpl, enemy->pos.x, enemy->pos.y, 150);
            boss->sprites[9]->useCamera = TRUE;
            SET_TILE(boss->sprites[9], boss->sprites[8]->tileNum);
            SpriteAnim_Start(boss->sprites[9], 0, 0);
        }
        else
        {
            boss->sprites[i] = Sub_0801AF9C(enemy, gUnk_082F4544[i]);
        }
        if (boss->form == BOSS_FORM_SHELL)
            boss->sprites[i]->oam.bits.paletteNum = Sub_08012810(gUnk_082F4530[i]);
        else if (gUnk_082F4530[i] != 0x1B)
            boss->sprites[i]->oam.bits.paletteNum = Sub_08012810(gUnk_082F4530[i]);
        boss->sprites[i]->tiles = gUnk_08302020[i];
        boss->sprites[i]->priority = gUnk_082F4524[i];
    }
    boss->effect = Sub_0801AF20(enemy, 2);
    boss->effect->tiles = gUnk_08301F90;
    boss->effect->priority = gUnk_082F4524[7] + 1;
    if (boss->form == BOSS_FORM_SHELL)
        boss->effect->oam.bits.paletteNum = Sub_08012810(0x1A);
    else
        boss->effect->oam.bits.paletteNum = Sub_08012810(0x4A);
    if (boss->form == BOSS_FORM_SHELL)
    {
        boss->shellEffect = Sub_0801AF20(enemy, 2);
        boss->shellEffect->tiles = gUnk_08302010;
        boss->shellEffect->priority = gUnk_082F4524[7] + 2;
        boss->shellEffect->oam.bits.paletteNum = Sub_08012810(0x1A);
        boss->shellEffect->oam.bits.priority = 0;
    }
    else
    {
        boss->shellEffect = NULL;
    }
    if (start == TRUE)
    {
        Sub_080529A4(enemy, boss, 0);
        Sub_08052A20(enemy, boss, FALSE);
    }
}

// 0x08052930
void Sub_08052930(struct Enemy *enemy, struct EnemyBoss *boss)
{
    s32 i;

    for (i = 0; i < BOSS_SPRITE_COUNT; i++)
    {
        if (boss->sprites[i] != NULL)
        {
            if (i != 9)
                Sub_080066B8(boss->sprites[i]->tileNum, boss->sprites[i]->tileCount);
            CLEAR_SPRITE(boss->sprites[i]);
            boss->sprites[i] = NULL;
        }
    }
    if (boss->effect != NULL)
    {
        Sub_0801B064(boss->effect);
        boss->effect = NULL;
    }
    if (boss->shellEffect != NULL)
    {
        Sub_0801B064(boss->shellEffect);
        boss->shellEffect = NULL;
    }
}

// 0x08052980 (remove the shell)
void Sub_08052980(struct Enemy *enemy, struct EnemyBoss *boss)
{
    Sub_0801B064(boss->sprites[4]);
    Sub_0801B064(boss->sprites[5]);
    Sub_0801B064(boss->shellEffect);
    boss->sprites[4] = NULL;
    boss->sprites[5] = NULL;
    boss->shellEffect = NULL;
}

// 0x080529A4
void Sub_080529A4(struct Enemy *enemy, struct EnemyBoss *boss, s32 anim)
{
    s32 i;

    for (i = 0; i < BOSS_SPRITE_COUNT; i++)
    {
        if (boss->sprites[i] != NULL)
            SpriteAnim_Start(boss->sprites[i], 0, 0);
    }
    ENEMY_ANIM(enemy) = anim;
    boss->animDone = FALSE;
}

// 0x080529E4
void Sub_080529E4(struct Enemy *enemy, struct EnemyBoss *boss, s32 anim)
{
    if (boss->effect != NULL)
    {
        SpriteAnim_Start(boss->effect, 0, 0);
        boss->effectAnim = anim;
        boss->effectHidden = FALSE;
    }
    if (boss->shellEffect != NULL)
    {
        SpriteAnim_Start(boss->shellEffect, 0, 0);
        boss->shellEffectHidden = TRUE;
    }
}

#define SET_ANIMS(table)                        \
    for (i = 0; i < BOSS_SPRITE_COUNT; i++)     \
        anims[i] = table[i];

// Mirrors a sprite along with its offset
#define FACE_LEFT(sprite)                                   \
{                                                           \
    flip = (sprite)->oam.bits.matrixNum;                    \
    (sprite)->oam.bits.matrixNum = flip & 0x17;             \
    if ((sprite)->oam.bits.matrixNum != flip)               \
        (sprite)->offsetX *= -1;                           \
}

#define FACE_RIGHT(sprite)                                  \
{                                                           \
    flip = (sprite)->oam.bits.matrixNum;                    \
    (sprite)->oam.bits.matrixNum = flip | 8;                \
    if ((sprite)->oam.bits.matrixNum != flip)               \
        (sprite)->offsetX *= -1;                           \
}

// 0x08052A20
u8 Sub_08052A20(struct Enemy *enemy, struct EnemyBoss *boss, s32 redraw)
{
    const struct AnimOffsetCmd *anims[BOSS_SPRITE_COUNT];
    s32 i;
    s32 flip;
    s32 effectDone;
    s32 shellDone;

    if (!boss->animDone || redraw == TRUE)
    {
        switch (ENEMY_ANIM(enemy))
        {
        case 0:
        default:
            SET_ANIMS(gUnk_08302048);
            break;
        case 1:
            SET_ANIMS(gUnk_083020F8);
            break;
        case 2:
            SET_ANIMS(gUnk_08302200);
            break;
        case 3:
            SET_ANIMS(gUnk_08302468);
            break;
        case 4:
            SET_ANIMS(gUnk_083026D0);
            break;
        case 5:
            SET_ANIMS(gUnk_08302830);
            break;
        case 6:
            SET_ANIMS(gUnk_08302AF0);
            break;
        case 7:
            SET_ANIMS(gUnk_08302E08);
            break;
        case 8:
            SET_ANIMS(gUnk_08303070);
            break;
        case 9:
            SET_ANIMS(gUnk_08303280);
            break;
        case 10:
            SET_ANIMS(gUnk_083034E8);
            break;
        case 11:
            SET_ANIMS(gUnk_083035F0);
            break;
        case 12:
            SET_ANIMS(gUnk_08303750);
            break;
        case 13:
            SET_ANIMS(gUnk_08303800);
            break;
        case 14:
            SET_ANIMS(gUnk_08303908);
            break;
        case 15:
            SET_ANIMS(gUnk_08303A10);
            break;
        case 16:
            SET_ANIMS(gUnk_08303B18);
            break;
        case 17:
            SET_ANIMS(gUnk_08303CD0);
            break;
        case 18:
            SET_ANIMS(gUnk_08303E60);
            break;
        case 19:
            SET_ANIMS(gUnk_08303FF0);
            break;
        case 20:
            SET_ANIMS(gUnk_08304180);
            break;
        case 21:
            SET_ANIMS(gUnk_083043B0);
            break;
        }
        if (redraw == FALSE)
        {
            for (i = 0; i < BOSS_SPRITE_COUNT; i++)
            {
                if (boss->sprites[i] != NULL && boss->sprites[i]->anim.event != ANIM_EVENT_END)
                    SpriteAnimOffset_Update(boss->sprites[i], anims[i], 0);
            }
        }
        else
        {
            for (i = 0; i < BOSS_SPRITE_COUNT; i++)
            {
                if (boss->sprites[i] != NULL)
                    SpriteAnimOffset_ApplyFrame(boss->sprites[i], anims[i], 0);
            }
        }
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
        {
            if (boss->sprites[i] != NULL && boss->sprites[i]->anim.event != ANIM_EVENT_END)
                break;
        }
        if (i == BOSS_SPRITE_COUNT)
            boss->animDone = TRUE;
    }
    Sub_08053180(enemy, boss);
    if (enemy->direction == 2)
    {
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
        {
            if (boss->sprites[i] != NULL)
                FACE_LEFT(boss->sprites[i]);
        }
    }
    else
    {
        for (i = 0; i < BOSS_SPRITE_COUNT; i++)
        {
            if (boss->sprites[i] != NULL)
                FACE_RIGHT(boss->sprites[i]);
        }
    }
    effectDone = FALSE;
    shellDone = TRUE;
    if (boss->effectActive == TRUE)
    {
        switch (boss->effectAnim)
        {
        case 0:
            if (boss->sprites[0]->anim.index <= 1)
            {
                boss->effect->priority = gUnk_082F4524[7] + 1;
                boss->effectHidden = TRUE;
                effectDone = TRUE;
            }
            else
            {
                boss->effectHidden = FALSE;
            }
            break;
        case 1:
            if (boss->sprites[0]->anim.index <= 1)
                boss->effect->priority = gUnk_082F4524[7] + 1;
            else
                boss->effect->priority = gUnk_082F4524[7] + 3;
            if (boss->sprites[0]->anim.index >= 2 && boss->sprites[0]->anim.index <= 3)
            {
                shellDone = FALSE;
                boss->shellEffectHidden = FALSE;
            }
            else
            {
                boss->shellEffectHidden = TRUE;
            }
            break;
        case 3:
            if (boss->sprites[0]->anim.index != 0)
                boss->effect->priority = boss->sprites[3]->priority - 1;
            else
                boss->effect->priority = gUnk_082F4524[7] + 1;
            break;
        case 4:
            boss->effect->priority = boss->sprites[3]->priority - 1;
            break;
        default:
            if (boss->form == BOSS_FORM_SHELL)
                boss->effect->priority = gUnk_082F4524[7] + 1;
            else
                boss->effect->priority = gUnk_082F4524[7] + 1;
            break;
        }
        if (!effectDone)
        {
            if (redraw == FALSE)
            {
                if (boss->effect->anim.event != ANIM_EVENT_END)
                    SpriteAnimOffset_Update(boss->effect, gUnk_0830460C[boss->effectAnim], 0);
            }
            else
            {
                SpriteAnimOffset_ApplyFrame(boss->effect, gUnk_0830460C[boss->effectAnim], 0);
            }
        }
        if (enemy->direction == 2)
            FACE_LEFT(boss->effect)
        else
            FACE_RIGHT(boss->effect)
        if (boss->shellEffect != NULL)
        {
            if (!shellDone)
            {
                if (redraw == FALSE)
                {
                    if (boss->shellEffect->anim.event != ANIM_EVENT_END)
                        SpriteAnimOffset_Update(boss->shellEffect, gUnk_0830458C, 0);
                }
                else
                {
                    SpriteAnimOffset_ApplyFrame(boss->shellEffect, gUnk_0830458C, 0);
                }
            }
            if (enemy->direction == 2)
                FACE_LEFT(boss->shellEffect)
            else
                FACE_RIGHT(boss->shellEffect)
        }
    }
    return boss->sprites[0]->anim.event;
}

// 0x08053180 (sprite order per animation)
void Sub_08053180(struct Enemy *enemy, struct EnemyBoss *boss)
{
    u8 priorities[BOSS_SPRITE_COUNT];
    u8 armPriorities[2];
    struct SpriteObj *sprite;
    s32 frame;
    s32 i;
    u32 j;

    for (j = 0; j < BOSS_SPRITE_COUNT; j++)
        priorities[j] = gUnk_082F4524[j];
    sprite = boss->sprites[0];
    for (i = 0; i < 2; i++)
        armPriorities[i] = 0;
    frame = sprite->anim.index;
    switch (ENEMY_ANIM(enemy))
    {
    case 1:
        armPriorities[1] = gUnk_082F4524[3] - 1;
        break;
    case 2:
    case 3:
        armPriorities[1] = gUnk_082F4524[5] - 1;
        break;
    case 9:
        if (frame > 1)
            priorities[0] = gUnk_082F4524[3] - 1;
        break;
    case 11:
        if (frame > 0)
            priorities[0] = gUnk_082F4524[3] - 1;
        break;
    case 15:
        if (frame > 0)
        {
            priorities[0] = gUnk_082F4524[3] - 1;
            priorities[6] = gUnk_082F4524[8] - 1;
        }
        break;
    case 16:
        if (frame <= 2)
            priorities[0] = gUnk_082F4524[3] - 1;
        break;
    case 12:
    case 13:
    case 18:
        priorities[0] = gUnk_082F4524[3] - 1;
        break;
    }
    for (i = 0; i < BOSS_SPRITE_COUNT; i++)
    {
        if (boss->sprites[i] != NULL)
            boss->sprites[i]->priority = priorities[i];
    }
    for (i = 0; i < 2; i++)
        boss->armPriorities[i] = armPriorities[i];
}

// 0x08053290 (pulse the glowing colors)
void Sub_08053290(struct Enemy *enemy, struct EnemyBoss *boss, s32 redraw)
{
    if (boss->form == BOSS_FORM_SHELL)
    {
        if (boss->noGlow)
            boss->glowLevel = 0;
        if (redraw == FALSE && !boss->noGlow)
        {
            if (++boss->glowTimer > 2)
            {
                boss->glowLevel += boss->glowStep;
                if (boss->glowLevel <= 0)
                {
                    boss->glowLevel = 0;
                    boss->glowStep *= -1;
                }
                else if (boss->glowLevel >= 12)
                {
                    boss->glowLevel = 12;
                    boss->glowStep *= -1;
                }
                boss->glowTimer = 0;
            }
        }
        Sub_08019D9C(Sub_080128C8(gUnk_082F4530[4]) * 16 + 0x10A, 5, boss->glowLevel, 0x77FF);
    }
    else
    {
        if (redraw == FALSE)
        {
            if (++boss->glowTimer > 2)
            {
                boss->glowLevel += boss->glowStep;
                if (boss->glowLevel <= 0)
                {
                    boss->glowLevel = 0;
                    boss->glowStep *= -1;
                }
                else if (boss->glowLevel >= 12)
                {
                    boss->glowLevel = 12;
                    boss->glowStep *= -1;
                }
                boss->glowTimer = 0;
            }
        }
        Sub_08019D9C(Sub_080128C8(0x4A) * 16 + 0x10B, 4, boss->glowLevel, 0x77FF);
    }
}

// 0x08053398
void Sub_08053398(struct Enemy *enemy, struct EnemyBoss *boss)
{
    if (!boss->effectActive)
    {
        if (boss->effect != NULL)
            boss->effect->hidden = TRUE;
        if (boss->shellEffect != NULL)
            boss->shellEffect->hidden = TRUE;
    }
    else
    {
        if (boss->effect != NULL)
            boss->effect->hidden = boss->effectHidden;
        if (boss->shellEffect != NULL)
            boss->shellEffect->hidden = boss->shellEffectHidden;
    }
}

// 0x080533DC (update the rectangles and sprite positions)
void Sub_080533DC(struct Enemy *enemy, struct EnemyBoss *boss)
{
    s16 playerX, playerY;
    s32 shakeX = 0;
    s32 shakeY = 0;
    s32 i;

    switch (boss->form)
    {
    case BOSS_FORM_SHELL:
    default:
        Sub_08048618(&enemy->body, &enemy->pos, &gUnk_082F44A8);
        break;
    case BOSS_FORM_BARE:
        Sub_08048618(&enemy->body, &enemy->pos, &gUnk_082F44B8);
        break;
    }
    switch (boss->landing)
    {
    case 0:
    default:
        VAULT_SYNC_RECTS(enemy);
        break;
    case 1:
        enemy->drillRect = enemy->body;
        Sub_0801174C(enemy->gs, &playerX, &playerY);
        Sub_08012B84(&enemy->hitRect, playerX - 32, playerY - 32, playerX + 32, playerY + 32);
        break;
    }
    if (boss->form == BOSS_FORM_BARE)
        Sub_08048618(&enemy->hitRect, &enemy->pos, &gUnk_082F44C0);
    if (boss->stateKind == 3 || boss->stateKind == 6)
        shakeX = boss->shake;
    else if (boss->stateKind == 5 || boss->stateKind == 7)
        shakeY = boss->shake;
    for (i = 0; i < BOSS_SPRITE_COUNT; i++)
    {
        if (boss->sprites[i] != NULL)
        {
            boss->sprites[i]->x = enemy->pos.x + shakeX;
            boss->sprites[i]->y = enemy->pos.y + shakeY;
        }
    }
    if (boss->effect != NULL)
    {
        boss->effect->x = enemy->pos.x;
        boss->effect->y = enemy->pos.y;
    }
    if (boss->shellEffect != NULL)
    {
        boss->shellEffect->x = enemy->pos.x;
        boss->shellEffect->y = enemy->pos.y;
    }
}

// ---------------------------------------------------------------- Helpers

// 0x08053524
bool32 Sub_08053524(struct Enemy *enemy, struct EnemyBoss *boss)
{
    if (boss->armState == 0)
        return TRUE;
    return FALSE;
}

// 0x0805353C (0: too far from the wall, 1: too close, 2: in range)
s32 Sub_0805353C(struct Enemy *enemy, struct EnemyBoss *boss, s32 backwards)
{
    struct MapRect rect;
    s32 low, high;

    Sub_0800FCD8(enemy->gs, &rect);
    if ((enemy->direction == 2 && backwards == FALSE) || (backwards == TRUE && enemy->direction == 3))
    {
        low = rect.right - 140;
        high = rect.right - 100;
        if (enemy->pos.x < low)
            return 0;
        if (enemy->pos.x > high)
            return 1;
        return 2;
    }
    low = rect.left + 100;
    high = rect.left + 140;
    if (enemy->pos.x < low)
        return 1;
    if (enemy->pos.x > high)
        return 0;
    return 2;
}

// 0x080535AC (give a command to an arm that can take it)
bool32 Sub_080535AC(struct Enemy *enemy, struct EnemyBoss *boss, s32 command)
{
    u32 states[5];
    s32 i;
    u32 j;

    for (i = 0; i < ARRAY_COUNT(states); i++)
        states[i] = 0xFF;
    switch (command)
    {
    case 1:
        boss->noGlow = TRUE;
        for (i = 0; i < BOSS_ARM_COUNT; i++)
        {
            if (ENEMY_WORK(boss->arms[i], BossArm)->state == 1)
                return FALSE;
        }
        states[0] = 3;
        states[1] = 2;
        states[2] = 0;
        break;
    case 2:
        states[0] = 1;
        states[1] = 0;
        break;
    case 3:
        states[0] = 2;
        states[1] = 1;
        states[2] = 0;
        break;
    case 4:
    case 5:
    case 6:
    case 7:
        states[0] = 3;
        break;
    case 8:
        for (i = 0; i < BOSS_ARM_COUNT; i++)
        {
            struct Enemy *arm = boss->arms[i];

            ENEMY_WORK(arm, BossArm)->ready = FALSE;
            ENEMY_WORK(arm, BossArm)->command = command;
        }
        return TRUE;
    default:
        return FALSE;
    }
    for (j = 0; j < 5 && states[j] != 0xFF; j++)
    {
        for (i = 0; i < BOSS_ARM_COUNT; i++)
        {
            struct Enemy *arm = boss->arms[i];

            if (ENEMY_WORK(arm, BossArm)->ready && states[j] == ENEMY_WORK(arm, BossArm)->state)
            {
                ENEMY_WORK(arm, BossArm)->ready = FALSE;
                ENEMY_WORK(arm, BossArm)->command = command;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x080536E8 (pick an attack depending on the hit points left)
s32 Sub_080536E8(struct Enemy *enemy, struct EnemyBoss *boss)
{
    s32 level;
    s32 result;
    s32 base;
    s32 i;

    if (enemy->hitPoints > enemy->maxHitPoints / 4 * 3)
        level = 0;
    else if (enemy->hitPoints > enemy->maxHitPoints / 2)
        level = 1;
    else
        level = 2;
    result = Random() % gUnk_082F44A4[level];
    base = 0;
    for (i = level; i > 0; i--)
        base += gUnk_082F44A4[i - 1];
    return base + result;
}

// 0x08053758
const struct BossAttack *Sub_08053758(s32 index)
{
    return &gUnk_082F4484[index];
}

// 0x08053764 (landing destroys an arm lying on the ground)
void Sub_08053764(struct Enemy *enemy, struct EnemyBoss *boss)
{
    s32 i;

    for (i = 0; i < BOSS_ARM_COUNT; i++)
    {
        struct Enemy *arm = boss->arms[i];

        if (ENEMY_WORK(arm, BossArm)->state == 7)
        {
            Sub_0801BBB0(arm, TRUE, 100, -1);
            return;
        }
    }
}

// 0x08053798 (enter a state)
void Sub_08053798(struct Enemy *enemy, struct EnemyBoss *boss, s32 state)
{
    boss->unk5A = 0;
    ENEMY_COUNT2(enemy) = 0;
    ENEMY_STEP(enemy) = 0;
    ENEMY_PHASE(enemy) = state;
}
