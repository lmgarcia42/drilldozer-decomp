#include "engine_46374.h"

#define LANCER_SET_ANIM(enemy, anim)                        \
{                                                           \
    if ((enemy)->typeId == TYPE_LANCER_HEAVY)               \
        Sub_080471F4(enemy, (anim) + LANCER_ANIM_HEAVY);    \
    else                                                    \
        Sub_080471F4(enemy, anim);                          \
}

// ---------------------------------------------------------------- Lancer

void Sub_08046374(struct Enemy *enemy)
{
    Sub_08046F1C(enemy);
    Sub_08047164(enemy);
}

void Sub_08046388(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);

    if (Sub_0801BBE4(enemy))
    {
        Sub_0801CC44(enemy, &lancer->bounces);
        Sub_08029E54(120);
        ENEMY_PHASE(enemy) = LANCER_BOUNCE;
    }
    if (gUnk_082CA02C[ENEMY_PHASE(enemy)].afterFall != -1 && !Sub_0801C49C(enemy))
    {
        Sub_0801CE04(enemy);
        ENEMY_WAIT(enemy) = gUnk_082CA02C[ENEMY_PHASE(enemy)].afterFall;
        ENEMY_PHASE(enemy) = LANCER_FALL;
    }
    if (lancer->attackDelay < LANCER_ATTACK_DELAY)
        lancer->attackDelay++;
    if (gUnk_082CA02C[ENEMY_PHASE(enemy)].func(enemy, lancer) != 1)
    {
        Sub_08047164(enemy);
        Sub_080474B0(enemy);
        Sub_08047408(enemy);
        lancer->shake = FALSE;
    }
}

void Sub_08046434(struct Enemy *enemy)
{
    Sub_0804702C(enemy);
}

void Sub_08046440(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);

    lancer->savedPriorities[0] = lancer->sprites[0]->priority;
    lancer->savedPriorities[1] = lancer->sprites[1]->priority;
    if (lancer->sprites[2] != NULL)
        lancer->savedPriorities[2] = lancer->sprites[2]->priority;
    if (lancer->sprites[3] != NULL)
        lancer->savedPriorities[3] = lancer->sprites[3]->priority;
    Sub_0804702C(enemy);
    if (enemy->typeId != TYPE_LANCER)
        Sub_0802A0B0(LANCER_CHARGE_SOUND);
}

void Sub_0804648C(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    const struct LancerStep *steps = gUnk_082C9FC8[ENEMY_ANIM(enemy)];
    s32 frameId = steps[ENEMY_ANIM_STEP(enemy)].frame;

    Sub_08046F68(enemy);
    Sub_08047058(enemy);
    Sub_08047220(lancer, frameId);
    if (!(enemy->state & ENEMY_STATE_DISABLED))
        Sub_08047408(enemy);
    lancer->sprites[0]->priority = lancer->savedPriorities[0];
    lancer->sprites[1]->priority = lancer->savedPriorities[1];
    if (lancer->sprites[2] != NULL)
        lancer->sprites[2]->priority = lancer->savedPriorities[2];
    if (lancer->sprites[3] != NULL)
        lancer->sprites[3]->priority = lancer->savedPriorities[3];
    if (ENEMY_PHASE(enemy) >= LANCER_CHARGE && ENEMY_PHASE(enemy) <= LANCER_STAB && enemy->typeId != TYPE_LANCER)
        Sub_08029E54(LANCER_CHARGE_SOUND);
}

u32 Sub_08046524(struct Enemy *enemy, struct EnemyHit *hit)
{
    ENEMY_PHASE(enemy) = LANCER_HIT_PLAYER;
    Sub_0801C128(enemy, hit, 0);
    return 1;
}

u32 Sub_0804653C(struct Enemy *enemy, struct DrillHit *hit)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    u32 result;

    if (!gUnk_082CA02C[ENEMY_PHASE(enemy)].hittable)
        return 0;
    result = Sub_0801B5D0(enemy, hit);
    if (result == 2)
    {
        ENEMY_PHASE(enemy) = LANCER_KILLED;
    }
    else if (result == 1)
    {
        lancer->stunTimer = LANCER_STUN_TIME;
        ENEMY_PHASE(enemy) = LANCER_STUNNED;
        Sub_08029E54(4);
    }
    return result;
}

u32 Sub_08046594(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    u32 result;

    if (!gUnk_082CA02C[ENEMY_PHASE(enemy)].hittable)
        return 0;
    result = Sub_0801B670(enemy);
    if (result == 2)
    {
        ENEMY_PHASE(enemy) = LANCER_KILLED;
    }
    else if (result == 1)
    {
        lancer->stunTimer = LANCER_STUN_TIME;
        ENEMY_PHASE(enemy) = LANCER_STUNNED;
    }
    return result;
}

// ---------------------------------------------------------------- Phases (they return 1 once the enemy is gone)

u32 Sub_080465DC(struct Enemy *enemy, struct Lancer *lancer)
{
    ENEMY_PHASE(enemy) = LANCER_WAIT;
    LANCER_SET_ANIM(enemy, LANCER_ANIM_IDLE);
    return 0;
}

u32 Sub_08046608(struct Enemy *enemy, struct Lancer *lancer)
{
    if (lancer->attackDelay == LANCER_ATTACK_DELAY)
    {
        LANCER_SET_ANIM(enemy, LANCER_ANIM_TURN);
        ENEMY_PHASE(enemy) = LANCER_TURN;
        if (enemy->typeId != TYPE_LANCER)
            Sub_0802A0B0(LANCER_CHARGE_SOUND);
    }
    return 0;
}

u32 Sub_0804664C(struct Enemy *enemy, struct Lancer *lancer)
{
    if (lancer->animDone)
    {
        ENEMY_PHASE(enemy) = LANCER_WALK;
        lancer->attackDelay = 0;
        Sub_0801C194(enemy);
    }
    return 0;
}

u32 Sub_08046678(struct Enemy *enemy, struct Lancer *lancer)
{
    struct MapOffset playerPos;

    if (enemy->direction == 2)
        enemy->speed.x.fixed = -0x18000;
    else
        enemy->speed.x.fixed = 0x18000;
    Sub_0801C72C(enemy, NULL);
    LANCER_SET_ANIM(enemy, LANCER_ANIM_WALK);
    if (lancer->attackDelay == LANCER_ATTACK_DELAY)
    {
        ENEMY_PHASE(enemy) = LANCER_IDLE;
    }
    else if (Sub_0804754C(enemy, lancer, &playerPos) == TRUE)
    {
        ENEMY_PHASE(enemy) = LANCER_READY;
        lancer->timer = 0;
    }
    return 0;
}

u32 Sub_080466F0(struct Enemy *enemy, struct Lancer *lancer)
{
    enemy->speed.x.fixed = 0;
    if (Sub_0801CE10(enemy) == TRUE)
        ENEMY_PHASE(enemy) = ENEMY_WAIT(enemy);
    return 0;
}

u32 Sub_08046714(struct Enemy *enemy, struct Lancer *lancer)
{
    Sub_0801CC44(enemy, &lancer->bounces);
    LANCER_SET_ANIM(enemy, LANCER_ANIM_RECOIL);
    ENEMY_PHASE(enemy) = LANCER_RECOIL;
    return 0;
}

u32 Sub_08046748(struct Enemy *enemy, struct Lancer *lancer)
{
    if (Sub_0801CAFC(enemy, &lancer->bounces) == TRUE)
    {
        LANCER_SET_ANIM(enemy, LANCER_ANIM_IDLE);
        lancer->attackDelay = 60;
        ENEMY_PHASE(enemy) = LANCER_IDLE;
    }
    return 0;
}

u32 Sub_08046784(struct Enemy *enemy, struct Lancer *lancer)
{
    lancer->stunTimer--;
    lancer->shake = lancer->stunTimer & 1;
    if (lancer->stunTimer == 0)
    {
        lancer->shake = FALSE;
        LANCER_SET_ANIM(enemy, LANCER_ANIM_IDLE);
        ENEMY_PHASE(enemy) = LANCER_IDLE;
    }
    else if (!lancer->shieldHit)
    {
        LANCER_SET_ANIM(enemy, LANCER_ANIM_HURT);
    }
    else
    {
        LANCER_SET_ANIM(enemy, LANCER_ANIM_SHIELD_HIT);
    }
    return 0;
}

u32 Sub_08046814(struct Enemy *enemy, struct Lancer *lancer)
{
    Sub_0801B0B4(enemy->index);
    Sub_0801BE28(enemy);
    Sub_0801B1C4(enemy);
    return 1;
}

u32 Sub_08046834(struct Enemy *enemy, struct Lancer *lancer)
{
    Sub_0801BE28(enemy);
    Sub_0801CC44(enemy, &lancer->bounces);
    LANCER_SET_ANIM(enemy, LANCER_ANIM_HURT);
    ENEMY_PHASE(enemy) = LANCER_BOUNCE;
    return 0;
}

u32 Sub_08046870(struct Enemy *enemy, struct Lancer *lancer)
{
    if (Sub_0801CAFC(enemy, &lancer->bounces) == TRUE)
    {
        LANCER_SET_ANIM(enemy, LANCER_ANIM_IDLE);
        ENEMY_PHASE(enemy) = LANCER_IDLE;
    }
    return 0;
}

u32 Sub_080468A8(struct Enemy *enemy, struct Lancer *lancer)
{
    LANCER_SET_ANIM(enemy, LANCER_ANIM_IDLE);
    if (++lancer->timer == 30)
    {
        lancer->soundPlayed = FALSE;
        ENEMY_PHASE(enemy) = LANCER_CHARGE;
    }
    return 0;
}

u32 Sub_080468EC(struct Enemy *enemy, struct Lancer *lancer)
{
    struct MapOffset playerPos;
    s32 distance;
    bool32 blocked;

    if (enemy->direction == 2)
        enemy->speed.x.fixed = -0x30000;
    else
        enemy->speed.x.fixed = 0x30000;
    blocked = Sub_0801C72C(enemy, NULL);
    LANCER_SET_ANIM(enemy, LANCER_ANIM_CHARGE);
    if (!blocked && !lancer->soundPlayed)
    {
        Sub_08029E54(LANCER_CHARGE_SOUND);
        lancer->soundPlayed = TRUE;
    }
    Sub_080117BC(enemy->gs, &playerPos);
    if (blocked == TRUE || (distance = playerPos.x - enemy->pos.x, abs(distance) > 128))
    {
        LANCER_SET_ANIM(enemy, LANCER_ANIM_IDLE);
        ENEMY_PHASE(enemy) = LANCER_IDLE;
    }
    else if (abs(distance) <= 37)
    {
        lancer->timer = 0;
        ENEMY_PHASE(enemy) = LANCER_LUNGE;
        Sub_08029E54(130);
    }
    return 0;
}

u32 Sub_080469B8(struct Enemy *enemy, struct Lancer *lancer)
{
    if (enemy->direction == 2)
        enemy->speed.x.fixed = -0x10000;
    else
        enemy->speed.x.fixed = 0x10000;
    Sub_0801C72C(enemy, NULL);
    LANCER_SET_ANIM(enemy, LANCER_ANIM_LUNGE);
    if (lancer->animDone)
        ENEMY_PHASE(enemy) = LANCER_STAB;
    return 0;
}

u32 Sub_08046A14(struct Enemy *enemy, struct Lancer *lancer)
{
    struct MapOffset playerPos;

    if (enemy->direction == 2)
        enemy->speed.x.fixed = -0x10000;
    else
        enemy->speed.x.fixed = 0x10000;
    Sub_0801C72C(enemy, NULL);
    LANCER_SET_ANIM(enemy, LANCER_ANIM_STAB);
    if (++lancer->timer == 30)
    {
        if (Sub_0804754C(enemy, lancer, &playerPos) == TRUE)
        {
            ENEMY_PHASE(enemy) = LANCER_READY;
            lancer->timer = 0;
        }
        else
        {
            ENEMY_PHASE(enemy) = LANCER_IDLE;
        }
    }
    return 0;
}

u32 Sub_08046A90(struct Enemy *enemy, struct Lancer *lancer)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        LANCER_SET_ANIM(enemy, LANCER_ANIM_LANDED);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (++ENEMY_COUNT2(enemy) > 45)
        {
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy) = 0;
            ENEMY_PHASE(enemy) = LANCER_IDLE;
        }
        break;
    }
    return 0;
}

// ---------------------------------------------------------------- Lancer with shield

void Sub_08046AF0(struct Enemy *enemy)
{
    struct Lancer *lancer;

    Sub_08046F1C(enemy);
    Sub_08047164(enemy);
    lancer = ENEMY_WORK(enemy, Lancer);
    // The spawn data holds the shield's hit points in the high byte
    lancer->shieldHitPoints = (u16)enemy->hitPoints >> 8;
    enemy->hitPoints = (u8)enemy->hitPoints;
    enemy->maxHitPoints = (u8)enemy->maxHitPoints;
}

void Sub_08046B1C(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);

    if (Sub_0801BBE4(enemy))
    {
        Sub_0801CC44(enemy, &lancer->bounces);
        Sub_08029E54(120);
        ENEMY_PHASE(enemy) = LANCER_BOUNCE;
        Sub_080471F4(enemy, LANCER_ANIM_HURT);
    }
    if (gUnk_082CA02C[ENEMY_PHASE(enemy)].afterFall != -1 && !Sub_0801C49C(enemy))
    {
        Sub_0801CE04(enemy);
        ENEMY_WAIT(enemy) = gUnk_082CA02C[ENEMY_PHASE(enemy)].afterFall;
        ENEMY_PHASE(enemy) = LANCER_FALL;
    }
    if (lancer->attackDelay < LANCER_ATTACK_DELAY)
        lancer->attackDelay++;
    if (gUnk_082CA02C[ENEMY_PHASE(enemy)].func(enemy, lancer) != 1)
    {
        Sub_08047164(enemy);
        Sub_080474B0(enemy);
        Sub_08047408(enemy);
        lancer->shake = FALSE;
    }
}

void Sub_08046BD0(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    s16 hitPoints;

    Sub_0801B064(lancer->sprites[0]);
    Sub_0801B064(lancer->sprites[1]);
    if (lancer->sprites[2] != NULL)
        Sub_0801B064(lancer->sprites[2]);
    if (lancer->sprites[3] != NULL)
        Sub_0801B064(lancer->sprites[3]);
    hitPoints = (lancer->shieldHitPoints << 8) | enemy->hitPoints;
    Sub_08012568(enemy->index, hitPoints);
    enemy->hitPoints = hitPoints;
    Sub_0802A0B0(LANCER_CHARGE_SOUND);
}

u32 Sub_08046C24(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);

    if (!lancer->lanceHit)
    {
        ENEMY_PHASE(enemy) = LANCER_HIT_PLAYER;
        Sub_0801C128(enemy, hit, 0);
    }
    else
    {
        lancer->attackDelay = 60;
        ENEMY_PHASE(enemy) = LANCER_IDLE;
        Sub_0801C128(enemy, hit, 1);
    }
    return 1;
}

u32 Sub_08046C6C(struct Enemy *enemy, struct DrillHit *hit)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    struct MapOffset drillPos, playerPos;
    s16 x, y;
    u32 oldHitPoints;
    s32 hitPoints, maxHitPoints;
    u8 damage, id;

    if (!gUnk_082CA02C[ENEMY_PHASE(enemy)].hittable)
        return 0;
    damage = hit->damage;
    id = hit->id;
    Sub_080117FC(enemy->gs, PLAYER_EVENT_DRILL_HIT);
    if (id == enemy->lastHitId)
        return 0;

    enemy->lastHitId = id;
    Sub_0802E7C4(enemy->gs, &drillPos);
    Sub_080117BC(enemy->gs, &playerPos);
    if (lancer->shieldHitPoints > 0
     && ((enemy->direction == 2 && playerPos.x < enemy->pos.x) || (enemy->direction == 3 && playerPos.x > enemy->pos.x)))
    {
        oldHitPoints = (u16)lancer->shieldHitPoints;
        lancer->shieldHitPoints -= damage;
        lancer->shieldHit = TRUE;
        Sub_0802A920(enemy->gs, &drillPos, Player_GetDrillGear(enemy->gs));
    }
    else
    {
        oldHitPoints = (u16)enemy->hitPoints;
        enemy->hitPoints -= damage;
        lancer->shieldHit = FALSE;
        Sub_0801BF90(enemy);
    }
    Sub_0801BEE4(enemy, hit, &x, &y);
    if (enemy->hitPoints < 0)
        enemy->hitPoints = 0;
    if (lancer->shieldHitPoints < 0)
        lancer->shieldHitPoints = 0;
    if (!lancer->shieldHit)
    {
        hitPoints = enemy->hitPoints;
        maxHitPoints = enemy->maxHitPoints;
    }
    else
    {
        hitPoints = lancer->shieldHitPoints;
        maxHitPoints = LANCER_SHIELD_MAX_HP;
    }
    Sub_0802AF60(enemy->gs);

    if ((!lancer->shieldHit && enemy->hitPoints <= 0) || (lancer->shieldHit && lancer->shieldHitPoints <= 0))
    {
        Sub_080117FC(enemy->gs, PLAYER_EVENT_DRILL_KILL);
        Sub_0801D848(enemy->pos.x + x, enemy->pos.y + y, oldHitPoints, hitPoints, maxHitPoints);
        Sub_0802AF8C(enemy->gs);
        Sub_0801BF10(enemy->gs, &enemy->pos);
        if (!lancer->shieldHit)
        {
            enemy->state |= ENEMY_STATE_DEAD;
            Sub_0801BE08(enemy);
            ENEMY_PHASE(enemy) = LANCER_KILLED;
        }
        else
        {
            ENEMY_PHASE(enemy) = LANCER_SHIELD_BROKEN;
        }
        return 2;
    }

    Sub_0801D804(enemy, x, y, oldHitPoints, hitPoints, maxHitPoints);
    Sub_0802B8F0(enemy->gs);
    lancer->stunTimer = LANCER_STUN_TIME;
    ENEMY_PHASE(enemy) = LANCER_STUNNED;
    Sub_08029E54(4);
    return 1;
}

u32 Sub_08046E78(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    u32 result;

    if (!gUnk_082CA02C[ENEMY_PHASE(enemy)].hittable)
        return 0;
    lancer->shieldHit = FALSE;
    result = Sub_0801B670(enemy);
    if (result == 2)
    {
        ENEMY_PHASE(enemy) = LANCER_KILLED;
    }
    else if (result == 1)
    {
        lancer->stunTimer = LANCER_STUN_TIME;
        ENEMY_PHASE(enemy) = LANCER_STUNNED;
        Sub_08029E54(4);
    }
    return result;
}

bool32 Sub_08046ED4(struct Enemy *enemy, struct MapRect *rect)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);

    if (Sub_080475C4(enemy) == TRUE && Sub_08012D78(&enemy->hitRect, rect) == TRUE)
    {
        lancer->lanceHit = TRUE;
        return TRUE;
    }
    lancer->lanceHit = FALSE;
    return Sub_08012D78(&enemy->body, rect);
}

// ---------------------------------------------------------------- Shared by all variants

void Sub_08046F1C(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);

    Sub_0801AED0(enemy, 13);
    Sub_08046F68(enemy);
    ENEMY_PHASE(enemy) = LANCER_IDLE;
    ENEMY_ANIM(enemy) = LANCER_ANIM_IDLE;
    Sub_08012C08(&enemy->body, &enemy->pos, 7, 13);
    enemy->drillRect = enemy->hitRect = enemy->body;
    lancer->attackDelay = 60;
    Sub_0801C194(enemy);
}

void Sub_08046F68(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);

    Sub_08012810(21);
    lancer->sprites[0] = Sub_0801AF20(enemy, 2);
    lancer->sprites[0]->tiles = gUnk_082C9BA0;
    SpriteAnim_Start(lancer->sprites[0], 0, 0);

    lancer->sprites[1] = Sub_0801AF20(enemy, 2);
    lancer->sprites[1]->oam.bits.paletteNum = Sub_080128C8(21);
    lancer->sprites[1]->tiles = gUnk_082C9BF0;
    SpriteAnim_Start(lancer->sprites[1], 0, 0);

    if (enemy->typeId == TYPE_LANCER_SHIELD || enemy->typeId == TYPE_LANCER_HEAVY)
    {
        lancer->sprites[2] = Sub_0801AF20(enemy, 1);
        lancer->sprites[2]->oam.bits.paletteNum = Sub_080128C8(21);
        lancer->sprites[2]->tiles = gUnk_082C9C50;
        SpriteAnim_Start(lancer->sprites[2], 0, 0);

        lancer->sprites[3] = Sub_0801AF20(enemy, 2);
        lancer->sprites[3]->tiles = gUnk_082C9C10;
        SpriteAnim_Start(lancer->sprites[3], 0, 0);
    }
    else
    {
        lancer->sprites[2] = NULL;
        lancer->sprites[3] = NULL;
    }
}

void Sub_0804702C(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);

    Sub_0801B064(lancer->sprites[0]);
    Sub_0801B064(lancer->sprites[1]);
    if (lancer->sprites[2] != NULL)
        Sub_0801B064(lancer->sprites[2]);
    if (lancer->sprites[3] != NULL)
        Sub_0801B064(lancer->sprites[3]);
}

// Applies the current animation frame, except for the tiles
void Sub_08047058(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    const struct LancerStep *steps = gUnk_082C9FC8[ENEMY_ANIM(enemy)];
    s32 frameId = steps[ENEMY_ANIM_STEP(enemy)].frame;
    const struct LancerFrame *frame = &gUnk_082C9C78[frameId];
    s32 flip = 0;
    s32 hFlip, vFlip;

    if (enemy->direction == 3)
        flip = 1;
    hFlip = frame->parts[0].hFlip ^ flip;
    vFlip = frame->parts[0].vFlip;
    lancer->sprites[0]->oam.bits.matrixNum = (hFlip << 3) | (vFlip << 4);
    hFlip = frame->parts[1].hFlip ^ flip;
    vFlip = frame->parts[1].vFlip;
    lancer->sprites[1]->oam.bits.matrixNum = (hFlip << 3) | (vFlip << 4);
    if (lancer->sprites[2] != NULL)
    {
        hFlip = frame->parts[2].hFlip ^ flip;
        vFlip = frame->parts[2].vFlip;
        lancer->sprites[2]->oam.bits.matrixNum = (hFlip << 3) | (vFlip << 4);
    }
    if (lancer->sprites[3] != NULL)
    {
        hFlip = frame->parts[3].hFlip ^ flip;
        vFlip = frame->parts[3].vFlip;
        lancer->sprites[3]->oam.bits.matrixNum = (hFlip << 3) | (vFlip << 4);
    }
    Sub_080472CC(enemy, frameId);
    Sub_080473C4(enemy, frameId);
}

void Sub_08047164(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    const struct LancerStep *steps = gUnk_082C9FC8[ENEMY_ANIM(enemy)];
    s32 frameId = steps[ENEMY_ANIM_STEP(enemy)].frame;
    s32 duration = steps[ENEMY_ANIM_STEP(enemy)].duration;

    Sub_08047058(enemy);
    if (!lancer->animDone)
    {
        if (lancer->frameTimer == 0)
            Sub_08047220(lancer, frameId);
        lancer->frameTimer++;
        if (lancer->frameTimer > duration)
        {
            lancer->frameTimer = 0;
            ENEMY_ANIM_STEP(enemy)++;
            if (steps[ENEMY_ANIM_STEP(enemy)].frame == LANCER_STEP_LOOP)
            {
                ENEMY_ANIM_STEP(enemy) = 0;
            }
            else if (steps[ENEMY_ANIM_STEP(enemy)].frame == LANCER_STEP_HOLD)
            {
                ENEMY_ANIM_STEP(enemy)--;
                lancer->animDone = TRUE;
            }
        }
    }
}

void Sub_080471F4(struct Enemy *enemy, s32 anim)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);

    if (anim != ENEMY_ANIM(enemy))
    {
        ENEMY_ANIM(enemy) = anim;
        ENEMY_ANIM_STEP(enemy) = 0;
        lancer->frameTimer = 0;
        lancer->animDone = FALSE;
    }
}

void Sub_08047220(struct Lancer *lancer, s32 frameId)
{
    const struct LancerFrame *frame = &gUnk_082C9C78[frameId];
    u32 base = Sprite_GetTileBase();

    Sprite_QueueTileCopy(gUnk_082C9BA0[frame->parts[0].tiles].tiles, (void *)(base + lancer->sprites[0]->oam.bits.tileNum * 32), gUnk_082C9BA0[frame->parts[0].tiles].size);
    Sprite_QueueTileCopy(gUnk_082C9BF0[frame->parts[1].tiles].tiles, (void *)(base + lancer->sprites[1]->oam.bits.tileNum * 32), gUnk_082C9BF0[frame->parts[1].tiles].size);
    if (lancer->sprites[2] != NULL)
        Sprite_QueueTileCopy(gUnk_082C9C50[frame->parts[2].tiles].tiles, (void *)(base + lancer->sprites[2]->oam.bits.tileNum * 32), gUnk_082C9C50[frame->parts[2].tiles].size);
    if (lancer->sprites[3] != NULL)
        Sprite_QueueTileCopy(gUnk_082C9C10[frame->parts[3].tiles].tiles, (void *)(base + lancer->sprites[3]->oam.bits.tileNum * 32), gUnk_082C9C10[frame->parts[3].tiles].size);
}

void Sub_080472CC(struct Enemy *enemy, s32 frameId)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    const struct LancerFrame *frame = &gUnk_082C9C78[frameId];
    s32 x = enemy->pos.x;
    s32 y = enemy->pos.y;

    lancer->sprites[0]->x = x;
    lancer->sprites[0]->y = y;
    lancer->sprites[0]->offsetX = frame->parts[0].x;
    lancer->sprites[0]->offsetY = frame->parts[0].y;
    lancer->sprites[1]->x = x;
    lancer->sprites[1]->y = y;
    lancer->sprites[1]->offsetX = frame->parts[1].x;
    lancer->sprites[1]->offsetY = frame->parts[1].y;
    if (lancer->sprites[2] != NULL)
    {
        lancer->sprites[2]->x = x;
        lancer->sprites[2]->y = y;
        lancer->sprites[2]->offsetX = frame->parts[2].x;
        lancer->sprites[2]->offsetY = frame->parts[2].y;
    }
    if (lancer->sprites[3] != NULL)
    {
        lancer->sprites[3]->x = x;
        lancer->sprites[3]->y = y;
        lancer->sprites[3]->offsetX = frame->parts[3].x;
        lancer->sprites[3]->offsetY = frame->parts[3].y;
    }

    if (lancer->shake)
    {
        lancer->sprites[1]->offsetX++;
        lancer->sprites[0]->offsetX++;
        if (lancer->sprites[2] != NULL)
            lancer->sprites[2]->offsetX++;
        if (lancer->sprites[3] != NULL)
            lancer->sprites[3]->offsetX++;
    }
    if (enemy->direction == 3)
    {
        lancer->sprites[0]->offsetX *= -1;
        lancer->sprites[1]->offsetX *= -1;
        if (lancer->sprites[2] != NULL)
            lancer->sprites[2]->offsetX *= -1;
        if (lancer->sprites[3] != NULL)
            lancer->sprites[3]->offsetX *= -1;
    }
}

void Sub_080473C4(struct Enemy *enemy, s32 frameId)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    const struct LancerFrame *frame = &gUnk_082C9C78[frameId];

    lancer->sprites[0]->priority = frame->parts[0].priority + 160;
    lancer->sprites[1]->priority = frame->parts[1].priority + 160;
    if (lancer->sprites[2] != NULL)
        lancer->sprites[2]->priority = frame->parts[2].priority + 160;
    if (lancer->sprites[3] != NULL)
        lancer->sprites[3]->priority = frame->parts[3].priority + 160;
}

// Hides the sprites while off screen
void Sub_08047408(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    bool32 hidden = Sub_0800DE38(enemy->gs, &enemy->body) != TRUE;

    lancer->sprites[0]->hidden = hidden;
    lancer->sprites[1]->hidden = hidden;
    if (lancer->sprites[2] != NULL)
        lancer->sprites[2]->hidden = hidden;
    if (lancer->sprites[3] != NULL)
        lancer->sprites[3]->hidden = hidden;
    if (lancer->sprites[3] != NULL && lancer->shieldHitPoints <= 0)
        lancer->sprites[3]->hidden = TRUE;
}

void Sub_08047458(struct Enemy *enemy, u32 priority)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);

    lancer->sprites[0]->oam.bits.priority = priority;
    lancer->sprites[1]->oam.bits.priority = priority;
    if (lancer->sprites[2] != NULL)
        lancer->sprites[2]->oam.bits.priority = priority;
    if (lancer->sprites[3] != NULL)
        lancer->sprites[3]->oam.bits.priority = priority;
}

void Sub_080474B0(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    struct MapOffset lancePos;
    bool32 stabbing;

    Sub_08012C08(&enemy->body, &enemy->pos, 7, 13);
    stabbing = Sub_080475C4(enemy);
    enemy->drillRect = enemy->body;
    if (lancer->shieldHitPoints > 0 && !stabbing)
    {
        if (enemy->direction == 2)
            enemy->drillRect.left -= 8;
        else
            enemy->drillRect.right += 8;
    }
    enemy->hitRect = enemy->body;
    if (stabbing == TRUE)
    {
        s32 offset = enemy->direction == 2 ? -15 : 15;

        Sub_08012BAC(&lancePos, enemy->pos.x + offset, enemy->pos.y + 3);
        Sub_08012C08(&enemy->hitRect, &lancePos, 8, 5);
    }
}

// Whether the player is close in front (only for the variants with a shield)
bool32 Sub_0804754C(struct Enemy *enemy, struct Lancer *lancer, struct MapOffset *playerPos)
{
    if (enemy->typeId == TYPE_LANCER_SHIELD || enemy->typeId == TYPE_LANCER_HEAVY)
    {
        Sub_0801174C(enemy->gs, &playerPos->x, &playerPos->y);
        if ((enemy->direction == 2 && playerPos->x < enemy->pos.x) || (enemy->direction == 3 && playerPos->x > enemy->pos.x))
        {
            if (abs(playerPos->x - enemy->pos.x) <= 64 && enemy->body.top < playerPos->y && enemy->body.bottom > playerPos->y)
                return TRUE;
        }
    }
    return FALSE;
}

bool32 Sub_080475C4(struct Enemy *enemy)
{
    if (ENEMY_PHASE(enemy) == LANCER_STAB)
        return TRUE;
    return FALSE;
}

// ---------------------------------------------------------------- Heavy lancer (its shield can't be broken)

void Sub_080475D8(struct Enemy *enemy)
{
    struct Lancer *lancer;

    Sub_08046F1C(enemy);
    Sub_080471F4(enemy, LANCER_ANIM_HEAVY + LANCER_ANIM_IDLE);
    Sub_08047164(enemy);
    lancer = ENEMY_WORK(enemy, Lancer);
    // The spawn data holds the shield's hit points in the high byte
    lancer->shieldHitPoints = (u16)enemy->hitPoints >> 8;
    enemy->hitPoints = (u8)enemy->hitPoints;
    enemy->maxHitPoints = (u8)enemy->maxHitPoints;
}

void Sub_0804760C(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);

    if (Sub_0801BBE4(enemy))
    {
        Sub_0801CC44(enemy, &lancer->bounces);
        Sub_08029E54(120);
        ENEMY_PHASE(enemy) = LANCER_BOUNCE;
        if (lancer->guarded)
            Sub_080471F4(enemy, LANCER_ANIM_HEAVY + LANCER_ANIM_SHIELD_HIT);
        else
            Sub_080471F4(enemy, LANCER_ANIM_HEAVY + LANCER_ANIM_HURT);
        lancer->guarded = FALSE;
    }
    if (gUnk_082CA02C[ENEMY_PHASE(enemy)].afterFall != -1 && !Sub_0801C49C(enemy))
    {
        Sub_0801CE04(enemy);
        ENEMY_WAIT(enemy) = gUnk_082CA02C[ENEMY_PHASE(enemy)].afterFall;
        ENEMY_PHASE(enemy) = LANCER_FALL;
    }
    if (lancer->attackDelay < LANCER_ATTACK_DELAY)
        lancer->attackDelay++;
    if (gUnk_082CA02C[ENEMY_PHASE(enemy)].func(enemy, lancer) != 1)
    {
        Sub_08047164(enemy);
        Sub_080474B0(enemy);
        Sub_08047408(enemy);
        lancer->shake = FALSE;
    }
}

void Sub_080476DC(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    s16 hitPoints;

    Sub_0801B064(lancer->sprites[0]);
    Sub_0801B064(lancer->sprites[1]);
    if (lancer->sprites[2] != NULL)
        Sub_0801B064(lancer->sprites[2]);
    if (lancer->sprites[3] != NULL)
        Sub_0801B064(lancer->sprites[3]);
    hitPoints = (lancer->shieldHitPoints << 8) | enemy->hitPoints;
    Sub_08012568(enemy->index, hitPoints);
    enemy->hitPoints = hitPoints;
    Sub_0802A0B0(LANCER_CHARGE_SOUND);
}

bool32 Sub_08047730(struct Enemy *enemy, struct MapRect *rect)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);

    if (Sub_080475C4(enemy) == TRUE && Sub_08012D78(&enemy->hitRect, rect) == TRUE)
    {
        lancer->lanceHit = TRUE;
        return TRUE;
    }
    lancer->lanceHit = FALSE;
    return Sub_08012D78(&enemy->body, rect);
}

u32 Sub_08047778(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);

    if (!lancer->lanceHit)
    {
        ENEMY_PHASE(enemy) = LANCER_HIT_PLAYER;
        Sub_0801C128(enemy, hit, 0);
    }
    else
    {
        lancer->attackDelay = 60;
        ENEMY_PHASE(enemy) = LANCER_IDLE;
        Sub_0801C128(enemy, hit, 1);
    }
    return 1;
}

u32 Sub_080477C0(struct Enemy *enemy, struct DrillHit *hit)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    struct MapOffset drillPos, playerPos;
    s16 x, y;
    u32 oldHitPoints;
    s32 hitPoints, maxHitPoints;
    u8 damage, id;

    if (!gUnk_082CA02C[ENEMY_PHASE(enemy)].hittable)
        return 0;
    damage = hit->damage;
    id = hit->id;
    Sub_080117FC(enemy->gs, PLAYER_EVENT_DRILL_HIT);
    if (id == enemy->lastHitId)
        return 0;

    enemy->lastHitId = id;
    Sub_0802E7C4(enemy->gs, &drillPos);
    Sub_080117BC(enemy->gs, &playerPos);
    if ((hit->direction == 2 || hit->direction == 3)
     && ((enemy->direction == 2 && playerPos.x < enemy->pos.x) || (enemy->direction == 3 && playerPos.x > enemy->pos.x)))
    {
        lancer->shieldHit = TRUE;
        lancer->guarded = TRUE;
        Sub_08029E54(75);
        Sub_0802B5F8(enemy->gs, 2);
        lancer->stunTimer = LANCER_STUN_TIME;
        ENEMY_PHASE(enemy) = LANCER_STUNNED;
        return 1;
    }

    oldHitPoints = (u16)enemy->hitPoints;
    enemy->hitPoints -= damage;
    lancer->shieldHit = FALSE;
    Sub_0801BF90(enemy);
    Sub_0801BEE4(enemy, hit, &x, &y);
    if (enemy->hitPoints < 0)
        enemy->hitPoints = 0;
    if (lancer->shieldHitPoints < 0)
        lancer->shieldHitPoints = 0;
    if (!lancer->shieldHit)
    {
        hitPoints = enemy->hitPoints;
        maxHitPoints = enemy->maxHitPoints;
    }
    else
    {
        hitPoints = lancer->shieldHitPoints;
        maxHitPoints = LANCER_SHIELD_MAX_HP;
    }
    Sub_0802AF60(enemy->gs);

    if ((!lancer->shieldHit && enemy->hitPoints <= 0) || (lancer->shieldHit && lancer->shieldHitPoints <= 0))
    {
        Sub_080117FC(enemy->gs, PLAYER_EVENT_DRILL_KILL);
        Sub_0801D848(enemy->pos.x + x, enemy->pos.y + y, oldHitPoints, hitPoints, maxHitPoints);
        Sub_0802AF8C(enemy->gs);
        Sub_0801BF10(enemy->gs, &enemy->pos);
        if (!lancer->shieldHit)
        {
            enemy->state |= ENEMY_STATE_DEAD;
            Sub_0801BE08(enemy);
            ENEMY_PHASE(enemy) = LANCER_KILLED;
        }
        else
        {
            ENEMY_PHASE(enemy) = LANCER_SHIELD_BROKEN;
        }
        return 2;
    }

    Sub_0801D804(enemy, x, y, oldHitPoints, hitPoints, maxHitPoints);
    Sub_0802B8F0(enemy->gs);
    lancer->stunTimer = LANCER_STUN_TIME;
    ENEMY_PHASE(enemy) = LANCER_STUNNED;
    Sub_08029E54(4);
    return 1;
}

u32 Sub_080479C4(struct Enemy *enemy)
{
    struct Lancer *lancer = ENEMY_WORK(enemy, Lancer);
    u32 result;

    if (!gUnk_082CA02C[ENEMY_PHASE(enemy)].hittable)
        return 0;
    lancer->shieldHit = FALSE;
    result = Sub_0801B670(enemy);
    if (result == 2)
    {
        ENEMY_PHASE(enemy) = LANCER_KILLED;
    }
    else if (result == 1)
    {
        lancer->stunTimer = LANCER_STUN_TIME;
        ENEMY_PHASE(enemy) = LANCER_STUNNED;
        Sub_08029E54(4);
    }
    return result;
}

void Sub_08047A20(struct Enemy *enemy)
{
    if (ENEMY_PHASE(enemy) != LANCER_LANDED && Sub_0801C49C(enemy) == TRUE)
        ENEMY_PHASE(enemy) = LANCER_LANDED;
}

void Sub_08047A44(void)
{
}
