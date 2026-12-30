#include "engine_70368.h"

#define GUNNER_SPEED           0x70000
#define GUNNER_DAMAGE_LIMIT    3
#define GUNNER_EXTRA_LIMIT     9

#define SONG_GUNNER            0x154
#define SOUND_GUNNER_DRILLED   0x3D
#define SOUND_GUNNER_SWING     0x5C
#define SOUND_GUNNER_STEP      0x7E
#define SOUND_GUNNER_CHARGE    0x103
#define SOUND_GUNNER_RECOVER   0x119

// TRUE during the last tick of an animation command
#define ANIM_AT(sprite, cmd)  ((sprite)->anim.index == (cmd) && (sprite)->anim.timer == 1)

#define GUNNER_START_ANIMS(gunner)                                      \
{                                                                       \
    SpriteAnim_Start((gunner)->body, 0, 0);                             \
    SpriteAnim_Start((gunner)->armA, 0, 0);                             \
    SpriteAnim_Start((gunner)->armB, 0, 0);                             \
}

#define GUNNER_UPDATE_ANIMS(gunner, anim)                               \
{                                                                       \
    SpriteAnimOffset_Update((gunner)->body, gUnk_08355DE4[anim], 0);    \
    SpriteAnimOffset_Update((gunner)->armA, gUnk_08355E34[anim], 0);    \
    SpriteAnimOffset_Update((gunner)->armB, gUnk_08355E84[anim], 0);    \
}

#define GUNNER_SET_PALETTE(gunner, num)                                 \
{                                                                       \
    (gunner)->body->oam.bits.paletteNum = (num);                        \
    (gunner)->armA->oam.bits.paletteNum = (num);                        \
    (gunner)->armB->oam.bits.paletteNum = (num);                        \
}

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern bool32 Sub_0800FDE4(struct GameState *gs);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern s32 Sub_08017604(struct GameState *gs, struct MapRect *out);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern bool32 Sub_0801C030(struct Enemy *enemy, u8 halfWidth, u8 halfHeight);
extern void Sub_0801D848(s16 x, s16 y, u16 oldHitPoints, u16 hitPoints, u16 maxHitPoints);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_0802AF60(struct GameState *gs);
extern void Sub_0802E7C4(struct GameState *gs, struct MapOffset *out);
extern void Sub_0806763C(struct GameState *gs, s32 mode, s32 arg2);
extern s32 Sub_08067784(void);
extern u16 Sub_080C38EC(u8 slot, u8 isOffset);
extern struct SongHandle *Sub_080EAF80(u32 song);
extern void Sub_080EAFB0(struct SongHandle *handle);

// 0x08070368
void Sub_08070368(struct Gunner *gunner)
{
    u16 offset = Sub_080C38EC(gunner->flashPaletteNum, 1);

    switch (gunner->paletteStep)
    {
    case 0:
    case 1:
        GUNNER_SET_PALETTE(gunner, gunner->paletteNum);
        break;
    case 2:
    case 3:
        Sub_08018E94(gUnk_0834F6F4, offset, 32);
        break;
    case 6:
    case 7:
        Sub_08018E94(gUnk_0834F734, offset, 32);
        break;
    case 4:
    case 5:
    case 8:
    case 9:
        Sub_08018E94(gUnk_0834F714, offset, 32);
        break;
    case 10:
    case 11:
    default:
        Sub_08018E94(gUnk_0834F6F4, offset, 32);
        break;
    }
    if (gunner->paletteStep != 0)
        GUNNER_SET_PALETTE(gunner, gunner->flashPaletteNum);
    gunner->paletteStep++;
    gunner->paletteStep %= (u32)GUNNER_PALETTE_STEPS;
}

// 0x08070474
bool32 Sub_08070474(struct Enemy *enemy, struct Gunner *gunner)
{
    if (Sub_0800FDE4(enemy->gs))
    {
        Sub_0802140C(enemy->gs, 0x23);
        Sub_08017780(enemy->gs);
        if (!Sub_0800B234(enemy->gs, 2))
            GameState_SetLockFlags(enemy->gs, 3);
        if (++ENEMY_TIMER(enemy) > 44)
        {
            Sub_0806763C(enemy->gs, 1, 0);
            gunner->flipped = 0;
            gunner->pattern = Random() % (u32)GUNNER_PATTERN_COUNT;
            gunner->patternStep = 0;
            gunner->walkDirection = -1;
            Sub_08017780(enemy->gs);
            ENEMY_PHASE(enemy) = GUNNER_STATE_INTRO;
            return TRUE;
        }
    }
    return TRUE;
}

// 0x080704F8
bool32 Sub_080704F8(struct Enemy *enemy, struct Gunner *gunner)
{
    if (Sub_08067784() == 1)
        return TRUE;
    if (Sub_08070ED0(gunner) == TRUE)
    {
        Sub_0806763C(enemy->gs, 0, 0);
        GUNNER_START_ANIMS(gunner);
        gunner->started = 1;
        ENEMY_PHASE(enemy) = GUNNER_STATE_WALK;
        GameState_ClearLockFlags(enemy->gs, 3);
        return TRUE;
    }
    if (gunner->song == NULL)
        gunner->song = Sub_080EAF80(SONG_GUNNER);
    enemy->direction = 2;
    Sub_08070E0C(enemy, gunner);
    Sub_0801AEF0(enemy, gunner->body);
    Sub_08070D88(enemy, gunner);
    if (gunner->flipped == 0)
    {
        GUNNER_UPDATE_ANIMS(gunner, 18);
    }
    else
    {
        GUNNER_UPDATE_ANIMS(gunner, 19);
    }
    if (ANIM_AT(gunner->body, 5))
    {
        Sub_08070E38(enemy, gunner, gunner->flipped == 0 ? 4 : 6);
    }
    else if (ANIM_AT(gunner->body, 1) || ANIM_AT(gunner->body, 15))
    {
        Sub_0802A0B0(SOUND_GUNNER_STEP);
        Sub_08029E54(SOUND_GUNNER_CHARGE);
    }
    else if (ANIM_AT(gunner->body, 19))
    {
        Sub_08070E38(enemy, gunner, gunner->flipped == 0 ? 5 : 7);
    }
    else if (ANIM_AT(gunner->body, 31) || ANIM_AT(gunner->body, 33))
    {
        Sub_08029E54(SOUND_GUNNER_SWING);
    }
    Sub_08070368(gunner);
    return FALSE;
}

// 0x0807067C
bool32 Sub_0807067C(struct Enemy *enemy, struct Gunner *gunner)
{
    struct MapOffset player;

    Sub_080117BC(enemy->gs, &player);
    if (Sub_08067784() == 1)
        return TRUE;
    if (enemy->pos.x == player.x)
    {
        gunner->walkDirection = -1;
        gunner->aimDelay = 0;
        ENEMY_PHASE(enemy) = GUNNER_STATE_AIM;
        enemy->speed.x.fixed = 0;
        return TRUE;
    }
    if (gunner->walkDirection == -1)
    {
        if (enemy->pos.x > player.x)
        {
            gunner->walkDirection = 2;
            enemy->speed.x.fixed = -GUNNER_SPEED;
        }
        else
        {
            gunner->walkDirection = 3;
            enemy->speed.x.fixed = GUNNER_SPEED;
        }
    }
    else if (gunner->walkDirection == 2)
    {
        if (enemy->pos.x <= player.x || gunner->atEdge)
        {
            gunner->walkDirection = -1;
            gunner->aimDelay = 0;
            ENEMY_PHASE(enemy) = GUNNER_STATE_AIM;
            enemy->speed.x.fixed = 0;
            return TRUE;
        }
    }
    else if (gunner->walkDirection == 3)
    {
        if (enemy->pos.x >= player.x || gunner->atEdge)
        {
            gunner->walkDirection = -1;
            gunner->aimDelay = 0;
            ENEMY_PHASE(enemy) = GUNNER_STATE_AIM;
            enemy->speed.x.fixed = 0;
            return TRUE;
        }
    }
    if (Sub_0801C72C(enemy, &gunner->area) == TRUE)
        gunner->atEdge = 1;
    else
        gunner->atEdge = 0;
    return TRUE;
}

// 0x0807074C
bool32 Sub_0807074C(struct Enemy *enemy, struct Gunner *gunner)
{
    struct MapOffset player;
    s16 distance = 0;

    Sub_080117BC(enemy->gs, &player);
    if (enemy->pos.x != player.x)
        distance = enemy->pos.x - player.x;
    enemy->speed.x.fixed = -(distance << 16);
    if (Sub_0801C72C(enemy, &gunner->area) == TRUE)
        gunner->atEdge = 1;
    else
        gunner->atEdge = 0;
    if (++gunner->aimDelay > 30)
    {
        gunner->aimDelay = 30;
        if (gunner->playerX == player.x)
        {
            ENEMY_PHASE(enemy) = GUNNER_STATE_ATTACK_START;
            enemy->speed.x.fixed = 0;
        }
        else
        {
            gunner->playerX = player.x;
        }
    }
    return TRUE;
}

// 0x080707D8
bool32 Sub_080707D8(struct Enemy *enemy, struct Gunner *gunner)
{
    ENEMY_PHASE(enemy) = GUNNER_STATE_ATTACK;
    gunner->hitPlayer = 0;
    Sub_0802A0B0(SOUND_GUNNER_STEP);
    Sub_08029E54(SOUND_GUNNER_CHARGE);
    return TRUE;
}

// 0x08070800
bool32 Sub_08070800(struct Enemy *enemy, struct Gunner *gunner)
{
    s8 direction;
    u8 anim;

    if (Sub_08070ED0(gunner) == TRUE)
    {
        GUNNER_START_ANIMS(gunner);
        ENEMY_TIMER(enemy) = 15;
        direction = gUnk_0834F6E0[gunner->pattern][gunner->patternStep];
        if (enemy->pos.x < enemy->spawnPos.x && gunner->atEdge)
            direction = 2;
        gunner->patternStep++;
        Sub_08070DE8(enemy, gunner);
        gunner->atEdge = 0;
        gunner->hitPlayer = 0;
        if (gunner->atEdge || direction == 2)
        {
            gunner->hitPlayer = 0;
            ENEMY_PHASE(enemy) = GUNNER_STATE_ATTACK_END;
        }
        else if (direction == 3)
        {
            gunner->attackCount = 0;
            gunner->swinging = 1;
            ENEMY_PHASE(enemy) = GUNNER_STATE_SWING_START;
        }
        else
        {
            gunner->attackCount++;
            ENEMY_PHASE(enemy) = GUNNER_STATE_ATTACK_END;
        }
        return TRUE;
    }

    enemy->direction = gUnk_0834F6E0[gunner->pattern][gunner->patternStep];
    if (enemy->pos.x < enemy->spawnPos.x && gunner->atEdge)
        enemy->direction = 2;
    Sub_08070E0C(enemy, gunner);
    Sub_0801AEF0(enemy, gunner->body);
    if (gunner->flipped == 0)
    {
        if (enemy->direction == 2)
            anim = 4;
        else
            anim = 5;
    }
    else
    {
        if (enemy->direction == 2)
            anim = 6;
        else
            anim = 7;
    }
    if (ANIM_AT(gunner->body, 3))
    {
        if (++gunner->aimTimer <= 10)
            return FALSE;
        gunner->aimTimer = 0;
    }
    GUNNER_UPDATE_ANIMS(gunner, anim);
    Sub_08070D88(enemy, gunner);
    if (ANIM_AT(gunner->body, 4))
        Sub_08070E38(enemy, gunner, anim);
    return FALSE;
}

// 0x080709C0
bool32 Sub_080709C0(struct Enemy *enemy, struct Gunner *gunner)
{
    if (--ENEMY_TIMER(enemy) == 0)
        ENEMY_PHASE(enemy) = GUNNER_STATE_WALK;
    return TRUE;
}

// 0x080709E0
bool32 Sub_080709E0(struct Enemy *enemy, struct Gunner *gunner)
{
    if (!gunner->swingSide)
        ENEMY_PHASE(enemy) = GUNNER_STATE_SWING_A;
    else
        ENEMY_PHASE(enemy) = GUNNER_STATE_SWING_B;
    gunner->swingSide ^= 1;
    return TRUE;
}

// 0x08070A18
bool32 Sub_08070A18(struct Enemy *enemy, struct Gunner *gunner)
{
    if (Sub_08070ED0(gunner) == TRUE)
    {
        GUNNER_START_ANIMS(gunner);
        ENEMY_TIMER(enemy) = 35;
        ENEMY_PHASE(enemy) = GUNNER_STATE_SWING_END;
    }
    else
    {
        if (ANIM_AT(gunner->body, 4) || ANIM_AT(gunner->body, 6))
            Sub_08029E54(SOUND_GUNNER_SWING);
        Sub_08070368(gunner);
    }
    return TRUE;
}

// 0x08070A88
bool32 Sub_08070A88(struct Enemy *enemy, struct Gunner *gunner)
{
    if (Sub_08070ED0(gunner) == TRUE)
    {
        GUNNER_START_ANIMS(gunner);
        ENEMY_TIMER(enemy) = 35;
        ENEMY_PHASE(enemy) = GUNNER_STATE_SWING_END;
    }
    else
    {
        if (ANIM_AT(gunner->body, 4) || ANIM_AT(gunner->body, 6) || ANIM_AT(gunner->body, 8) || ANIM_AT(gunner->body, 10))
            Sub_08029E54(SOUND_GUNNER_SWING);
        Sub_08070368(gunner);
    }
    return TRUE;
}

// 0x08070B04
bool32 Sub_08070B04(struct Enemy *enemy, struct Gunner *gunner)
{
    if (--ENEMY_TIMER(enemy) == 0)
        ENEMY_PHASE(enemy) = GUNNER_STATE_WALK;
    return TRUE;
}

// 0x08070B24
bool32 Sub_08070B24(struct Enemy *enemy, struct Gunner *gunner)
{
    ENEMY_PHASE(enemy) = GUNNER_STATE_DRILLED;
    return TRUE;
}

// 0x08070B30
bool32 Sub_08070B30(struct Enemy *enemy, struct Gunner *gunner)
{
    if ((gunner->damage > GUNNER_DAMAGE_LIMIT && gunner->extraDamage > GUNNER_EXTRA_LIMIT) || !gunner->drilled)
    {
        gunner->damage = 0;
        gunner->extraDamage = 0;
        ENEMY_TIMER(enemy) = 70;
        ENEMY_PHASE(enemy) = GUNNER_STATE_RECOVER;
        Sub_08029E54(SOUND_GUNNER_RECOVER);
    }
    gunner->drilled = 0;
    Sub_0801B09C(gunner->body, 1);
    return TRUE;
}

// 0x08070B84
bool32 Sub_08070B84(struct Enemy *enemy, struct Gunner *gunner)
{
    if (--ENEMY_TIMER(enemy) == 0)
    {
        enemy->speed.x.fixed = 0;
        ENEMY_PHASE(enemy) = GUNNER_STATE_WALK;
    }
    return TRUE;
}

// 0x08070BA8
bool32 Sub_08070BA8(struct Enemy *enemy, struct Gunner *gunner)
{
    Sub_0801B0B4(enemy->index);
    ENEMY_PHASE(enemy) = GUNNER_STATE_REMOVE;
    return TRUE;
}

// 0x08070BC0
bool32 Sub_08070BC0(struct Enemy *enemy, struct Gunner *gunner)
{
    Sub_0801BE28(enemy);
    Sub_0801B1C4(enemy);
    return FALSE;
}

// 0x08070BD8
bool32 Sub_08070BD8(struct Enemy *enemy, struct Gunner *gunner)
{
    enemy->speed.x.fixed = 0;
    if (Sub_0801CE10(enemy) == TRUE)
    {
        if (gunner->started)
            ENEMY_PHASE(enemy) = GUNNER_STATE_WALK;
        else
            ENEMY_PHASE(enemy) = GUNNER_STATE_WAIT;
        Sub_08070D40(enemy, gunner);
    }
    return TRUE;
}

// 0x08070C14
void Sub_08070C14(struct Enemy *enemy, struct Gunner *gunner)
{
    struct MapOffset pos = enemy->pos;

    switch (ENEMY_PHASE(enemy))
    {
    case GUNNER_STATE_SWING_A:
    case GUNNER_STATE_SWING_B:
        if (gunner->body->anim.index >= 3 && gunner->body->anim.index <= 8)
        {
            Sub_08012C08(&enemy->hitRect, &pos, 13, 32);
            return;
        }
        break;
    case GUNNER_STATE_ATTACK:
        if (gunner->body->anim.index >= 5 && gunner->body->anim.index <= 14)
        {
            if (gunner->flipped == 0)
            {
                if (enemy->direction == 2)
                    pos.x -= 17;
                else if (enemy->direction == 3)
                    pos.x += 17;
            }
            else
            {
                if (enemy->direction == 3)
                    pos.x -= 17;
                else if (enemy->direction == 2)
                    pos.x += 17;
            }
            Sub_08012C08(&enemy->hitRect, &pos, 10, 32);
            return;
        }
        break;
    default:
        Sub_08012C08(&enemy->hitRect, &pos, 13, 1);
        break;
    }
    Sub_08012C08(&enemy->hitRect, &pos, 13, 1);
}

// 0x08070CDC
void Sub_08070CDC(struct Enemy *enemy, struct Gunner *gunner)
{
    struct MapOffset pos = enemy->pos;

    switch (ENEMY_PHASE(enemy))
    {
    case GUNNER_STATE_SWING_A:
    case GUNNER_STATE_SWING_B:
        if (gunner->body->anim.index >= 3 && gunner->body->anim.index <= 8)
            Sub_08012C08(&enemy->drillRect, &pos, 13, 32);
        return;
    case GUNNER_STATE_HIT:
    case GUNNER_STATE_DRILLED:
        Sub_08012C08(&enemy->drillRect, &pos, 13, 32);
        return;
    default:
        Sub_08012C08(&enemy->drillRect, &pos, 13, 1);
        break;
    }
    Sub_08012C08(&enemy->drillRect, &pos, 13, 1);
}

// 0x08070D40
void Sub_08070D40(struct Enemy *enemy, struct Gunner *gunner)
{
    s16 left;
    s16 right;

    // Both directions use the same area
    if (enemy->direction == 2)
    {
        left = enemy->pos.x - 0x200;
        right = enemy->pos.x + 0x200;
    }
    else
    {
        left = enemy->pos.x - 0x200;
        right = enemy->pos.x + 0x200;
    }
    Sub_08012B84(&gunner->area, left, 0, right, 0x200);
}

// 0x08070D88
void Sub_08070D88(struct Enemy *enemy, struct Gunner *gunner)
{
    s16 offset;

    if (enemy->direction == 2)
        offset = -9;
    else
        offset = 9;
    if (ENEMY_PHASE(enemy) == GUNNER_STATE_ATTACK && gunner->flipped == 1 && gunner->body->anim.index > 2)
        offset = -offset;
    gunner->armA->x = enemy->pos.x + offset;
    gunner->armA->y = enemy->pos.y;
    gunner->armB->x = enemy->pos.x - offset;
    gunner->armB->y = enemy->pos.y;
}

// 0x08070DE8
void Sub_08070DE8(struct Enemy *enemy, struct Gunner *gunner)
{
    if (gunner->patternStep == GUNNER_PATTERN_LENGTH)
    {
        gunner->patternStep = 0;
        gunner->pattern = Random() % (u32)GUNNER_PATTERN_COUNT;
    }
}

// 0x08070E0C
void Sub_08070E0C(struct Enemy *enemy, struct Gunner *gunner)
{
    if (!Sub_0801C030(enemy, 16, 16))
    {
        gunner->body->hidden = 1;
        gunner->armA->hidden = 1;
        gunner->armB->hidden = 1;
    }
    else
    {
        gunner->body->hidden = 0;
        gunner->armA->hidden = 0;
        gunner->armB->hidden = 0;
    }
}

// 0x08070E38
void Sub_08070E38(struct Enemy *enemy, struct Gunner *gunner, u8 anim)
{
    struct MapOffset pos;
    u32 direction;

    switch (anim)
    {
    case 5:
        direction = 3;
        pos.x = enemy->pos.x + 50;
        break;
    case 6:
        direction = 3;
        pos.x = enemy->pos.x + 50;
        break;
    case 4:
    case 7:
    default:
        direction = 2;
        pos.x = enemy->pos.x - 50;
        break;
    }
    pos.y = enemy->pos.y + 22;
    ENEMY_WORK(Sub_0801B2C4(enemy, ENEMY_TYPE_GUNNER_SHOT, direction, pos.x, pos.y), GunnerShot)->owner = enemy;
}

// 0x08070EA0
bool32 Sub_08070EA0(struct Enemy *enemy)
{
    if (ENEMY_PHASE(enemy) != GUNNER_STATE_FALL && ENEMY_PHASE(enemy) != GUNNER_STATE_INTRO
        && enemy->hitPoints > 0 && !Sub_0801C548(enemy))
        return TRUE;
    return FALSE;
}

// 0x08070ED0
bool32 Sub_08070ED0(struct Gunner *gunner)
{
    if (gunner->body->anim.event == 1)
        return TRUE;
    return FALSE;
}

// 0x08070EE4
void Sub_08070EE4(struct Enemy *enemy)
{
    struct Gunner *gunner = ENEMY_WORK(enemy, Gunner);
    struct MapOffset player;

    ENEMY_TIMER(enemy) = 0;
    ENEMY_PHASE(enemy) = GUNNER_STATE_WAIT;
    ENEMY_ANIM(enemy) = 0xFF;
    Sub_0801AED0(enemy, 10);
    Sub_08012C08(&enemy->body, &enemy->pos, 26, 10);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 13, 1);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 13, 1);
    gunner->body = Sub_0801AF20(enemy, 2);
    gunner->armA = Sub_0801AF20(enemy, 10);
    gunner->armB = Sub_0801AF20(enemy, 10);
    gunner->body->priority = 0x97;
    gunner->armA->priority = 0x96;
    gunner->armB->priority = 0x96;
    Sub_080117BC(enemy->gs, &player);
    if (player.x < enemy->pos.x)
        enemy->direction = 2;
    else
        enemy->direction = 3;
    gunner->paletteNum = Sub_08012810(0x24);
    gunner->flashPaletteNum = Sub_08012810(0x24);
    GUNNER_SET_PALETTE(gunner, gunner->paletteNum);
    Sub_08070D40(enemy, gunner);
    Sub_08070D88(enemy, gunner);
}

// 0x08070FE8
void Sub_08070FE8(struct Enemy *enemy)
{
    struct Gunner *gunner = ENEMY_WORK(enemy, Gunner);
    u8 prevAnim;

    if (ENEMY_PHASE(enemy) != GUNNER_STATE_ATTACK_START && ENEMY_PHASE(enemy) != GUNNER_STATE_ATTACK
        && ENEMY_PHASE(enemy) != GUNNER_STATE_HIT && ENEMY_PHASE(enemy) != GUNNER_STATE_DRILLED
        && ENEMY_PHASE(enemy) != GUNNER_STATE_RECOVER && ENEMY_PHASE(enemy) != GUNNER_STATE_SWING_A
        && ENEMY_PHASE(enemy) != GUNNER_STATE_SWING_B)
    {
        if (ANIM_AT(gunner->body, 1) || ANIM_AT(gunner->body, 2) || ANIM_AT(gunner->body, 3) || ANIM_AT(gunner->body, 4))
            Sub_08029E54(SOUND_GUNNER_STEP);
    }
    if (Sub_08070EA0(enemy) == TRUE)
    {
        Sub_0801CE04(enemy);
        ENEMY_PHASE(enemy) = GUNNER_STATE_FALL;
    }
    Sub_08070C14(enemy, gunner);
    Sub_08070CDC(enemy, gunner);
    if (!gUnk_0834F614[ENEMY_PHASE(enemy)].update(enemy, gunner))
        return;
    enemy->direction = gUnk_0834F6E0[gunner->pattern][gunner->patternStep];
    Sub_08070E0C(enemy, gunner);
    Sub_0801AEF0(enemy, gunner->body);
    Sub_08070D88(enemy, gunner);
    prevAnim = ENEMY_ANIM(enemy);
    if (enemy->direction == 2)
        ENEMY_ANIM(enemy) = gUnk_0834F614[ENEMY_PHASE(enemy)].animLeft;
    else
        ENEMY_ANIM(enemy) = gUnk_0834F614[ENEMY_PHASE(enemy)].animRight;
    if (ENEMY_ANIM(enemy) != prevAnim)
        GUNNER_START_ANIMS(gunner);
    if (ENEMY_PHASE(enemy) != GUNNER_STATE_SWING_A && ENEMY_PHASE(enemy) != GUNNER_STATE_SWING_B)
        GUNNER_SET_PALETTE(gunner, gunner->paletteNum);
    GUNNER_UPDATE_ANIMS(gunner, ENEMY_ANIM(enemy));
}

// 0x08071190
void Sub_08071190(struct Enemy *enemy)
{
    struct Gunner *gunner = ENEMY_WORK(enemy, Gunner);

    Sub_0801B064(gunner->body);
    Sub_0801B064(gunner->armA);
    Sub_0801B064(gunner->armB);
}

// 0x080711B0
bool32 Sub_080711B0(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct Gunner *gunner = ENEMY_WORK(enemy, Gunner);

    gunner->hitPlayer = 1;
    if (!gUnk_0834F614[ENEMY_PHASE(enemy)].hurtsPlayer)
        return FALSE;
    Sub_0801C128(enemy, hit, 0);
    switch (ENEMY_PHASE(enemy))
    {
    case GUNNER_STATE_ATTACK:
        break;
    case GUNNER_STATE_SWING_A:
    case GUNNER_STATE_SWING_B:
        ENEMY_TIMER(enemy) = 35;
        ENEMY_PHASE(enemy) = GUNNER_STATE_SWING_END;
        break;
    }
    return TRUE;
}

// 0x08071214
u32 Sub_08071214(struct Enemy *enemy, struct DrillHit *hit)
{
    struct Gunner *gunner = ENEMY_WORK(enemy, Gunner);
    s16 x;
    s16 y;
    struct MapRect playerRect;
    struct MapOffset drillPos;
    u32 oldHitPoints;
    s32 hitPoints;
    s32 maxHitPoints;
    u32 damage = (u8)hit->damage;
    u32 id = (u8)hit->id;

    Sub_080117FC(enemy->gs, 8);
    gunner->drilled = 1;
    if ((gunner->damage > GUNNER_DAMAGE_LIMIT && gunner->extraDamage > GUNNER_EXTRA_LIMIT) || id == enemy->lastHitId)
        return 0;
    Sub_08029E54(SOUND_GUNNER_DRILLED);
    enemy->lastHitId = id;
    Sub_08017604(enemy->gs, &playerRect);
    Sub_0802E7C4(enemy->gs, &drillPos);
    Sub_0801BF90(enemy);
    Sub_0802AF60(enemy->gs);
    oldHitPoints = (u16)enemy->hitPoints;
    if (gunner->damage <= GUNNER_DAMAGE_LIMIT)
    {
        enemy->hitPoints = oldHitPoints - damage;
        gunner->damage += damage;
    }
    else
    {
        gunner->extraDamage += damage;
    }
    hitPoints = enemy->hitPoints;
    maxHitPoints = enemy->maxHitPoints;
    Sub_0801BEE4(enemy, hit, &x, &y);
    Sub_0801D848(enemy->pos.x + x, enemy->pos.y + y, oldHitPoints, hitPoints, maxHitPoints);
    ENEMY_PHASE(enemy) = GUNNER_STATE_HIT;
    if (enemy->hitPoints <= 0)
    {
        enemy->hitPoints = 0;
        Sub_080EAFB0(gunner->song);
        enemy->state |= ENEMY_STATE_DEAD;
        Sub_0801D848(enemy->pos.x + x, enemy->pos.y + y, oldHitPoints, enemy->hitPoints, enemy->maxHitPoints);
        Sub_080117FC(enemy->gs, 0x10);
        Sub_0801BE08(enemy);
        ENEMY_PHASE(enemy) = GUNNER_STATE_DEFEATED;
        return 2;
    }
    return 1;
}

// 0x08071368
void Sub_08071368(struct Enemy *enemy)
{
    struct Gunner *gunner = ENEMY_WORK(enemy, Gunner);

    Sub_0801BF48(&gunner->savedBody, gunner->body);
    Sub_0801BF48(&gunner->savedArmA, gunner->armA);
    Sub_0801BF48(&gunner->savedArmB, gunner->armB);
    Sub_0801B064(gunner->body);
    Sub_0801B064(gunner->armA);
    Sub_0801B064(gunner->armB);
}

// 0x080713A4
void Sub_080713A4(struct Enemy *enemy)
{
    struct Gunner *gunner = ENEMY_WORK(enemy, Gunner);

    gunner->body = Sub_0801AF20(enemy, 2);
    gunner->armA = Sub_0801AF20(enemy, 10);
    gunner->armB = Sub_0801AF20(enemy, 10);
    gunner->body->priority = 0x97;
    gunner->armA->priority = 0x96;
    gunner->armB->priority = 0x96;
    Sub_0801BF58(&gunner->savedBody, gunner->body);
    Sub_0801BF58(&gunner->savedArmA, gunner->armA);
    Sub_0801BF58(&gunner->savedArmB, gunner->armB);
    SpriteAnimOffset_ApplyFrame(gunner->body, gUnk_08355DE4[ENEMY_ANIM(enemy)], 0);
    SpriteAnimOffset_ApplyFrame(gunner->armA, gUnk_08355E34[ENEMY_ANIM(enemy)], 0);
    SpriteAnimOffset_ApplyFrame(gunner->armB, gUnk_08355E84[ENEMY_ANIM(enemy)], 0);
    Sub_0801AEF0(enemy, gunner->body);
    Sub_08070D88(enemy, gunner);
}
