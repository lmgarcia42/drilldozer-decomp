#include "engine_a9cf8.h"

#define SOUND_THRUST_HIT        0x4F
#define SOUND_KNOCKED           0x78
#define SOUND_SHIELD_HIT        0x8D
#define SOUND_HIT               0x92
#define SOUND_STEP              0xB2
#define SOUND_THRUST            0x114

#define WALK_SPEED              0x10000
#define WALK_SPEED_SHIELD       0xB000
#define PUSH_SPEED              0x60000
#define PUSH_DISTANCE           0x600000

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern bool32 Sub_0800D20C(struct GameState *gs, const struct MapRect *rect);
extern void Sub_0800FCE4(struct GameState *gs, struct MapRect *out);        // Camera area
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);      // Player position
extern s32 Sub_08017604(struct GameState *gs, struct MapRect *out);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_0801D804(struct Enemy *enemy, s16 x, s16 y, u16 oldHitPoints, u16 hitPoints, u16 maxHitPoints);
extern void Sub_0801D848(s16 x, s16 y, u16 oldHitPoints, u16 hitPoints, u16 maxHitPoints);
extern void Sub_0802A920(struct GameState *gs, const struct MapOffset *pos, u8 gear);
extern void Sub_0802AF60(struct GameState *gs);
extern void Sub_0802AF8C(struct GameState *gs);
extern void Sub_0802B8F0(struct GameState *gs);
extern void Sub_0802E7C4(struct GameState *gs, struct MapOffset *out);
extern s32 Sub_080304C8(struct GameState *gs);                              // Facing of the player
extern bool32 Sub_08048450(struct GameState *gs, s32 amount, const struct MapRect *rect, s32 arg3);
extern bool32 Sub_08048AE8(struct GameState *gs, const struct SpriteObj *sprite, u8 halfWidth, u8 halfHeight);
extern s32 Sub_080562A8(struct Enemy *enemy);
extern void Sub_08083A88(struct GameState *gs, const struct EnemyVec *speed, s32 distance, s32 anim);
extern void Sub_08083AC8(struct GameState *gs, const struct EnemyVec *speed, s32 distance, s32 anim);

#define SET_BODY_ANIM(work, anim)   Sub_080AAE78(anim, &(work)->bodyAnim, (work)->body)
#define SET_ARMS_ANIM(work, anim)   Sub_080AAE78(anim, &(work)->armsAnim, (work)->arms)
#define SET_SHIELD_ANIM(work, anim) Sub_080AAE78(anim, &(work)->shieldAnim, (work)->shield)

// 0x080A9CF8
void Sub_080A9CF8(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);

    Sub_0801AED0(enemy, 14);
    Sub_0801C194(enemy);
    Sub_08012C08(&enemy->body, &enemy->pos, 11, 14);
    enemy->hitRect = enemy->body;
    enemy->hitRect.top += 8;
    enemy->drillRect = enemy->body;
    enemy->drillRect.top += 12;
    Sub_080AAE9C(enemy, work, SHIELD_ENEMY_WALK);
    Sub_080A9E20(enemy);
    work->bodyAnim = -1;
    work->armsAnim = -1;
    work->shieldAnim = -1;
    SET_BODY_ANIM(work, 0);
    SET_ARMS_ANIM(work, 0);
    SET_SHIELD_ANIM(work, 0);
    SpriteAnim_Start(work->fx[0], 0, 0);
    SpriteAnim_Start(work->fx[1], 0, 0);
    work->maxShieldHp = SHIELD_ENEMY_MAX_HP;
    work->shieldHp = (u16)enemy->hitPoints >> 8;
    enemy->hitPoints = (u8)enemy->hitPoints;
    enemy->maxHitPoints = (u8)enemy->maxHitPoints;
    work->turnTimer = 0;
    work->contact = 0;
    work->timer = 0;
    work->step = 0;
    work->unk2E = 0;
    work->reach = 0;
    work->unk30_0 = FALSE;
    work->shieldGone = FALSE;
    work->isThrusting = FALSE;
    work->shieldHit = FALSE;
    work->hideFx = TRUE;
    work->isHidden = FALSE;
    if (work->shieldHp <= 0)
    {
        work->shieldGone = TRUE;
        work->contact = 0;
    }
}

// 0x080A9E20
// Creates the sprites
void Sub_080A9E20(struct Enemy *enemy)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);
    s32 i;

    work->shield = Sub_0801AF20(enemy, 2);
    work->shield->tiles = gUnk_0840A228;
    work->shield->priority = 0xA0;
    work->arms = Sub_0801AF20(enemy, 2);
    work->arms->tiles = gUnk_0840A260;
    work->arms->priority = 0xA1;
    work->arms->oam.bits.paletteNum = Sub_08012810(0x65);
    for (i = 0; i < SHIELD_ENEMY_FX_COUNT; i++)
    {
        work->fx[i] = Sub_0801AF20(enemy, 1);
        work->fx[i]->tiles = gUnk_0840A250;
        work->fx[i]->priority = 0xA2;
    }
    work->body = Sub_0801AF20(enemy, 2);
    work->body->tiles = gUnk_0840A1D8;
    work->body->priority = 0xA3;
    work->isHidden = FALSE;
}

// 0x080A9EB4
void Sub_080A9EB4(struct Enemy *enemy)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);
    s32 i;

    enemy->prevPos = enemy->pos;
    if (!Sub_0800DE38(enemy->gs, &enemy->body))
    {
        Sub_080AA108(enemy);
        Sub_080AA5A0(enemy);
        return;
    }
    if (work->isHidden)
        Sub_080A9E20(enemy);
    if (ENEMY_PHASE(enemy) != SHIELD_ENEMY_DEAD && ENEMY_PHASE(enemy) != SHIELD_ENEMY_FALL
     && ENEMY_PHASE(enemy) != SHIELD_ENEMY_KNOCKED
     && !Sub_08014DC0(enemy->gs, enemy->body.left, enemy->body.bottom + 1)
     && !Sub_08014DC0(enemy->gs, enemy->body.right, enemy->body.bottom + 1)
     && !Sub_0801C50C(enemy))
    {
        Sub_0801CE04(enemy);
        Sub_080AAE9C(enemy, work, SHIELD_ENEMY_FALL);
    }
    if (!gUnk_0840A760[ENEMY_PHASE(enemy)](enemy, work))
        return;

    Sub_080AB028(enemy, work);
    work->prevFacing = work->facing;
    if (enemy->direction == 2)
        work->facing = 0;
    else
        work->facing = 1;
    if (work->facing != work->prevFacing)
    {
        SpriteAnim_Start(work->body, 0, 0);
        SpriteAnim_Start(work->arms, 0, 0);
        SpriteAnim_Start(work->shield, 0, 0);
    }
    Sub_0801AEF0(enemy, work->body);
    SpriteAnimOffset_Update(work->body, gUnk_0840A6D8[work->bodyAnim][work->facing], OFFSET_MODE_FLIP_XY);
    Sub_0801AEF0(enemy, work->arms);
    SpriteAnimOffset_Update(work->arms, gUnk_0840A710[work->armsAnim][work->facing], OFFSET_MODE_FLIP_XY);
    for (i = 0; i < SHIELD_ENEMY_FX_COUNT; i++)
    {
        Sub_0801AEF0(enemy, work->fx[i]);
        SpriteAnimOffset_Update(work->fx[i], gUnk_0840A730[i][work->facing], OFFSET_MODE_FLIP_XY);
    }
    if (!work->isThrusting)
        Sub_0801AEF0(enemy, work->shield);
    SpriteAnimOffset_Update(work->shield, gUnk_0840A740[work->shieldAnim][work->facing], OFFSET_MODE_FLIP_XY);
    Sub_080AAF7C(enemy, work);
    if (work->shake)
    {
        work->body->offsetX++;
        work->arms->offsetX++;
    }
    work->shake = 0;
    Sub_080AA158(enemy);
    if (ENEMY_PHASE(enemy) <= SHIELD_ENEMY_AIM)
        work->shield->offsetY++;
}

// 0x080AA108
// Back to walking while off screen
void Sub_080AA108(struct Enemy *enemy)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);

    work->turnTimer = 0;
    work->contact = 0;
    work->timer = 0;
    work->step = 0;
    work->unk2E = 0;
    work->reach = 0;
    work->unk30_0 = FALSE;
    work->isThrusting = FALSE;
    work->shieldHit = FALSE;
    work->hideFx = TRUE;
    Sub_080AAE9C(enemy, work, SHIELD_ENEMY_WALK);
}

// 0x080AA158
void Sub_080AA158(struct Enemy *enemy)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);

    if (work->hideFx)
    {
        work->fx[0]->hidden = TRUE;
        work->fx[1]->hidden = TRUE;
    }
    else
    {
        work->fx[0]->hidden = FALSE;
        work->fx[1]->hidden = FALSE;
    }
    if (work->shieldGone)
    {
        work->fx[0]->hidden = TRUE;
        work->fx[1]->hidden = TRUE;
        work->shield->hidden = TRUE;
    }
}

// 0x080AA19C
bool32 Sub_080AA19C(struct Enemy *enemy, struct MapRect *rect)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);
    s32 margin = 2;

    enemy->hitRect = enemy->body;
    enemy->hitRect.top += 8;
    enemy->drillRect = enemy->body;
    enemy->drillRect.top += 12;
    if (!work->shieldGone)
    {
        if (enemy->direction == 2)
        {
            enemy->drillRect.left = enemy->drillRect.left - margin + work->reach;
            enemy->hitRect.left = enemy->hitRect.left - margin + work->reach;
        }
        else
        {
            enemy->drillRect.right = enemy->drillRect.right + margin + work->reach;
            enemy->hitRect.right = enemy->hitRect.right + margin + work->reach;
        }
        if (Sub_08012D78(&enemy->hitRect, rect) == TRUE)
            return TRUE;
    }
    return Sub_08012D78(&enemy->body, rect);
}

// 0x080AA234
u32 Sub_080AA234(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);
    struct MapRect player;
    struct MapRect rect;

    if (ENEMY_PHASE(enemy) == SHIELD_ENEMY_THRUST)
    {
        Sub_0802E57C(enemy->gs, &player);
        rect = enemy->hitRect;
        if (enemy->direction == 2)
            rect.right = rect.left + 16;
        else
            rect.left = rect.right - 16;
        if (Sub_08012D78(&player, &rect) == TRUE)
        {
            if (Sub_08048450(enemy->gs, -15, NULL, 0) == TRUE)
            {
                Sub_080AAE9C(enemy, work, SHIELD_ENEMY_IDLE);
            }
            else
            {
                GameState_SetInvincible(enemy->gs, 30);
                work->unk30_0 = TRUE;
                Sub_080AAEC4(enemy);
            }
            return 1;
        }
    }
    Sub_0801C128(enemy, hit, 0);
    return 1;
}

// 0x080AA2E8
u32 Sub_080AA2E8(struct Enemy *enemy, struct DrillHit *hit)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);
    s16 x, y;
    struct MapOffset player;
    struct MapOffset drill;
    s32 hp, maxHp;
    u32 oldHp;
    u32 id;

    Sub_080117BC(enemy->gs, &player);
    id = hit->id;
    Sub_080117FC(enemy->gs, 8);
    if (id == enemy->lastHitId)
        return 0;
    enemy->lastHitId = id;
    if (hit->direction == enemy->direction || hit->direction == 0 || hit->direction == 1)
    {
        Sub_0802AF60(enemy->gs);
        Sub_080117FC(enemy->gs, 0x80);
        return 0;
    }

    Sub_0802E7C4(enemy->gs, &drill);
    if (work->shieldHp > 0
     && ((enemy->direction == 2 && player.x < enemy->pos.x) || (enemy->direction == 3 && player.x > enemy->pos.x)))
    {
        struct GameState *gs;

        oldHp = (u16)work->shieldHp;
        work->shieldHp = oldHp - hit->damage;
        work->shieldHit = TRUE;
        gs = enemy->gs;
        Sub_0802A920(gs, &drill, Player_GetDrillGear(gs));
        Sub_08029E54(SOUND_SHIELD_HIT);
    }
    else
    {
        oldHp = (u16)enemy->hitPoints;
        enemy->hitPoints = oldHp - hit->damage;
        work->shieldHit = FALSE;
        Sub_0801BF90(enemy);
    }
    Sub_0801BEE4(enemy, hit, &x, &y);
    if (enemy->hitPoints < 0)
        enemy->hitPoints = 0;
    if (work->shieldHp < 0)
        work->shieldHp = 0;
    if (!work->shieldHit)
    {
        hp = enemy->hitPoints;
        maxHp = enemy->maxHitPoints;
    }
    else
    {
        hp = work->shieldHp;
        maxHp = SHIELD_ENEMY_MAX_HP;
    }
    Sub_0802AF60(enemy->gs);
    if ((!work->shieldHit && enemy->hitPoints <= 0) || (work->shieldHit && work->shieldHp <= 0))
    {
        Sub_080117FC(enemy->gs, 0x10);
        if (work->shieldHit)
        {
            if (enemy->direction == 2)
                x -= 32;
            else
                x += 32;
        }
        Sub_0801D848(enemy->pos.x + x, enemy->pos.y + y, oldHp, hp, maxHp);
        Sub_0802AF8C(enemy->gs);
        Sub_0801BF10(enemy->gs, &enemy->pos);
        if (!work->shieldHit)
        {
            enemy->state |= ENEMY_STATE_DEAD;
            Sub_0801BE08(enemy);
            Sub_080561A4(enemy);
            Sub_080AAE9C(enemy, work, SHIELD_ENEMY_DEAD);
        }
        else
        {
            work->shieldGone = TRUE;
            work->isThrusting = FALSE;
            work->contact = 0;
            Sub_080AAE9C(enemy, work, SHIELD_ENEMY_SHIELD_LOST);
            enemy->drillRect = enemy->body;
            enemy->drillRect.top += 12;
            Sub_080561A4(enemy);
        }
        return 2;
    }
    Sub_0801D804(enemy, x, y, oldHp, hp, maxHp);
    Sub_0802B8F0(enemy->gs);
    SET_ARMS_ANIM(work, 1);
    if (!work->isThrusting)
    {
        SET_BODY_ANIM(work, 2);
        Sub_08029E54(SOUND_HIT);
        Sub_080AAE9C(enemy, work, SHIELD_ENEMY_HIT);
    }
    return 1;
}

// 0x080AA5A0
// Frees the sprites
void Sub_080AA5A0(struct Enemy *enemy)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);

    if (work->isHidden != TRUE)
    {
        Sub_0801B064(work->body);
        Sub_0801B064(work->arms);
        Sub_0801B064(work->fx[0]);
        Sub_0801B064(work->fx[1]);
        Sub_0801B064(work->shield);
        work->isHidden = TRUE;
    }
}

// 0x080AA5DC
void Sub_080AA5DC(struct Enemy *enemy)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);
    s16 hitPoints;

    Sub_080AA5A0(enemy);
    hitPoints = (work->shieldHp << 8) | enemy->hitPoints;
    Sub_08012568(enemy->index, hitPoints);
    enemy->hitPoints = hitPoints;
}

// 0x080AA608
void Sub_080AA608(struct Enemy *enemy)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);

    work->savedX = work->shield->x;
    work->savedY = work->shield->y;
    Sub_0801BF48(&work->savedBody, work->body);
    Sub_0801BF48(&work->savedShield, work->shield);
    Sub_080AA5A0(enemy);
}

// 0x080AA63C
void Sub_080AA63C(struct Enemy *enemy)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);

    if (Sub_0800DE38(enemy->gs, &enemy->body))
    {
        if (work->isHidden)
            Sub_080A9E20(enemy);
        work->shield->x = work->savedX;
        work->shield->y = work->savedY;
        Sub_0801BF58(&work->savedBody, work->body);
        Sub_0801BF58(&work->savedShield, work->shield);
        Sub_080AB09C(enemy);
    }
}

// 0x080AA690
u32 Sub_080AA690(struct Enemy *enemy, struct DrillHit *hit)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);
    struct MapOffset player;
    u32 direction = hit->direction;
    s32 isTouching;

    Sub_080304C8(enemy->gs);
    Sub_080117BC(enemy->gs, &player);
    if ((enemy->direction == 2 && player.x > enemy->pos.x) || (enemy->direction == 3 && player.x < enemy->pos.x))
        return 0;
    if (direction == enemy->direction)
        return 0;
    isTouching = Sub_080562A8(enemy);
    if (direction == 0 || direction == 1 || !isTouching)
    {
        Sub_080561A4(enemy);
        Sub_0801BFC0(enemy, (u32)&work->flash, FALSE);
        return 0;
    }
    Sub_08056294(enemy, &work->shieldRect);
    Sub_0801BFC0(enemy, (u32)&work->flash, TRUE);
    return 1;
}

// 0x080AA730
u32 Sub_080AA730(struct Enemy *enemy)
{
    return 0;
}

// 0x080AA734
bool32 Sub_080AA734(struct Enemy *enemy, struct ShieldEnemy *work)
{
    s32 speed;

    Sub_080AAFF4(enemy, work);
    Sub_080AAC8C(enemy);
    if (Sub_080562A8(enemy) != 2)
    {
        SET_BODY_ANIM(work, 0);
        SET_ARMS_ANIM(work, 0);
        SET_SHIELD_ANIM(work, 0);
    }
    speed = !work->shieldGone ? WALK_SPEED_SHIELD : WALK_SPEED;
    if (enemy->direction == 2)
        enemy->speed.x.fixed = -speed;
    else
        enemy->speed.x.fixed = speed;
    Sub_0801C72C(enemy, NULL);
    return TRUE;
}

// 0x080AA7B0
bool32 Sub_080AA7B0(struct Enemy *enemy, struct ShieldEnemy *work)
{
    if (Sub_080562A8(enemy) != 2)
    {
        SET_BODY_ANIM(work, 4);
        SET_ARMS_ANIM(work, 0);
        SET_SHIELD_ANIM(work, 1);
    }
    work->step++;
    if (work->step == 60)
    {
        work->hideFx = FALSE;
        SpriteAnim_Start(work->fx[0], 0, 0);
        SpriteAnim_Start(work->fx[1], 0, 0);
        work->step = 0;
        SET_BODY_ANIM(work, 5);
        SET_ARMS_ANIM(work, 3);
        SET_SHIELD_ANIM(work, 2);
        Sub_080AAE9C(enemy, work, SHIELD_ENEMY_THRUST);
        Sub_08029E54(SOUND_THRUST);
    }
    return TRUE;
}

// 0x080AA858
bool32 Sub_080AA858(struct Enemy *enemy, struct ShieldEnemy *work)
{
    s16 speed;

    Sub_080AAF5C(enemy, work);
    if (work->step > 6)
    {
        work->hideFx = TRUE;
        work->step = 0;
        Sub_080AAE9C(enemy, work, SHIELD_ENEMY_HOLD);
        if (Sub_080562A8(enemy) == 2)
        {
            SET_ARMS_ANIM(work, 0);
            work->unk30_0 = TRUE;
            Sub_08017780(enemy->gs);
            Sub_080561A4(enemy);
            Sub_080AAF10(enemy);
            Sub_08029E54(SOUND_THRUST_HIT);
        }
    }
    else
    {
        if (enemy->direction == 2)
            speed = -gUnk_08407CCE[work->step];
        else
            speed = gUnk_08407CCE[work->step];
        work->shield->x += speed;
        work->reach += speed;
        work->step++;
    }
    return TRUE;
}

// 0x080AA918
bool32 Sub_080AA918(struct Enemy *enemy, struct ShieldEnemy *work)
{
    Sub_080AAF5C(enemy, work);
    work->step++;
    if (work->step == 7)
    {
        SET_BODY_ANIM(work, 5);
        SET_SHIELD_ANIM(work, 3);
        work->step = 0;
        Sub_080AAE9C(enemy, work, SHIELD_ENEMY_PULL_BACK);
    }
    return TRUE;
}

// 0x080AA964
bool32 Sub_080AA964(struct Enemy *enemy, struct ShieldEnemy *work)
{
    s16 speed;

    if (Sub_080562A8(enemy) != 2)
        SET_ARMS_ANIM(work, 3);
    work->step++;
    if (work->step > 12)
    {
        work->thrustCount++;
        if (work->thrustCount == 3)
        {
            work->reach = 0;
            work->step = 0;
            work->isThrusting = FALSE;
            work->contact = 0;
            Sub_080AAE9C(enemy, work, SHIELD_ENEMY_WALK);
        }
        else
        {
            work->hideFx = TRUE;
            work->reach = 0;
            SET_BODY_ANIM(work, 4);
            SET_ARMS_ANIM(work, 0);
            SET_SHIELD_ANIM(work, 1);
            Sub_080AAE9C(enemy, work, SHIELD_ENEMY_AIM);
            work->step = 52;
        }
    }
    else
    {
        if (enemy->direction == 2)
            speed = 2;
        else
            speed = -2;
        work->shield->x += speed;
        work->reach += speed;
    }
    return TRUE;
}

// 0x080AAA48
bool32 Sub_080AAA48(struct Enemy *enemy, struct ShieldEnemy *work)
{
    if (Sub_0801CAFC(enemy, &work->bounces) == TRUE)
    {
        SET_BODY_ANIM(work, 1);
        SET_ARMS_ANIM(work, 0);
        Sub_080AAE9C(enemy, work, SHIELD_ENEMY_WALK);
    }
    return TRUE;
}

// 0x080AAA84
bool32 Sub_080AAA84(struct Enemy *enemy, struct ShieldEnemy *work)
{
    if (!enemy->drillTouching)
        Sub_080561A4(enemy);
    enemy->speed.x.fixed = 0;
    if (Sub_0801CE10(enemy) == TRUE)
    {
        if (work->isThrusting)
        {
            Sub_080AAE9C(enemy, work, ENEMY_WAIT(enemy));
        }
        else if (work->shieldGone && enemy->drillHitting && enemy->drillTouching)
        {
            SET_ARMS_ANIM(work, 1);
            SET_BODY_ANIM(work, 2);
            Sub_080AAE9C(enemy, work, SHIELD_ENEMY_HIT);
        }
        else
        {
            Sub_080AAE9C(enemy, work, SHIELD_ENEMY_WALK);
        }
    }
    work->shield->y = enemy->pos.y;
    return TRUE;
}

// 0x080AAB1C
bool32 Sub_080AAB1C(struct Enemy *enemy, struct ShieldEnemy *work)
{
    if (Sub_0801BBE4(enemy) && work->shieldGone && !work->unk31_3)
    {
        Sub_0801CC44(enemy, &work->bounces);
        Sub_08029E54(SOUND_KNOCKED);
        SET_BODY_ANIM(work, 3);
        SET_ARMS_ANIM(work, 2);
        Sub_080AAE9C(enemy, work, SHIELD_ENEMY_KNOCKED);
        return TRUE;
    }

    work->timer++;
    work->shake = work->timer & 1;
    if (work->timer == 30)
    {
        if (work->isThrusting)
        {
            work->shake = 0;
            SET_BODY_ANIM(work, 0);
            SET_ARMS_ANIM(work, 0);
            SET_SHIELD_ANIM(work, 0);
            Sub_080AAE9C(enemy, work, ENEMY_WAIT(enemy));
        }
        else if (enemy->drillTouching)
        {
            work->timer = 0;
        }
        else
        {
            work->shake = 0;
            SET_BODY_ANIM(work, 0);
            SET_ARMS_ANIM(work, 0);
            SET_SHIELD_ANIM(work, 0);
            Sub_080AAE9C(enemy, work, SHIELD_ENEMY_WALK);
        }
    }
    if (!work->shieldGone)
        Sub_080AAC8C(enemy);
    return TRUE;
}

// 0x080AAC28
bool32 Sub_080AAC28(struct Enemy *enemy, struct ShieldEnemy *work)
{
    Sub_0801BE28(enemy);
    Sub_0801CC44(enemy, &work->bounces);
    SET_BODY_ANIM(work, 3);
    SET_ARMS_ANIM(work, 2);
    Sub_080AAE9C(enemy, work, SHIELD_ENEMY_KNOCKED);
    return TRUE;
}

// 0x080AAC68
bool32 Sub_080AAC68(struct Enemy *enemy, struct ShieldEnemy *work)
{
    Sub_0801B0B4(enemy->index);
    Sub_0801BE28(enemy);
    Sub_0801B1C4(enemy);
    return FALSE;
}

// 0x080AAC88
bool32 Sub_080AAC88(struct Enemy *enemy, struct ShieldEnemy *work)
{
    return TRUE;
}

// 0x080AAC8C
// Looks for the player in front of (to thrust) and behind the shield
s32 Sub_080AAC8C(struct Enemy *enemy)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);
    struct MapRect drill;
    struct MapRect player;
    struct MapRect camera;
    struct MapRect rect;

    drill.top = 0;
    drill.bottom = 0;
    drill.left = 0;
    drill.right = 0;
    Sub_0802E57C(enemy->gs, &player);
    Sub_08017604(enemy->gs, &drill);
    Sub_0800FCE4(enemy->gs, &camera);
    rect = enemy->body;
    if (work->contact == 2)
        return 2;
    if (!work->shieldGone)
    {
        if (enemy->direction == 2)
        {
            rect.left -= 26;
            rect.right -= 26;
        }
        else
        {
            rect.left += 26;
            rect.right += 26;
        }
        if (Sub_08012D78(&rect, &player) == TRUE || Sub_08012D78(&rect, &drill) == TRUE)
        {
            struct MapRect gap = rect;

            if (enemy->direction == 2)
                gap.left = player.right;
            else
                gap.right = player.left;
            if (!Sub_0800D20C(enemy->gs, &gap))
            {
                work->isThrusting = TRUE;
                work->contact = 2;
                work->step = 0;
                work->reach = 0;
                work->thrustCount = 0;
                SET_BODY_ANIM(work, 4);
                SET_ARMS_ANIM(work, 0);
                SET_SHIELD_ANIM(work, 1);
                Sub_080AAE9C(enemy, work, SHIELD_ENEMY_AIM);
                return 2;
            }
        }
    }
    if (enemy->direction == 2)
    {
        rect.left += 32;
        rect.right = camera.right;
    }
    else
    {
        rect.left = camera.left;
        rect.right -= 32;
    }
    if (Sub_08012D78(&rect, &player) == TRUE || Sub_08012D78(&rect, &drill) == TRUE)
    {
        Sub_0801C194(enemy);
        Sub_080AAE9C(enemy, work, SHIELD_ENEMY_WALK);
        work->contact = 1;
        return 1;
    }
    work->turnTimer++;
    if (work->turnTimer >= 30)
    {
        work->turnTimer = 0;
        Sub_0801C194(enemy);
    }
    work->contact = 0;
    Sub_080AAE9C(enemy, work, SHIELD_ENEMY_WALK);
    return 0;
}

// 0x080AAE78
bool32 Sub_080AAE78(s32 anim, u8 *current, struct SpriteObj *sprite)
{
    if (anim == *current)
        return FALSE;
    SpriteAnim_Start(sprite, 0, 0);
    *current = anim;
    return TRUE;
}

// 0x080AAE9C
void Sub_080AAE9C(struct Enemy *enemy, struct ShieldEnemy *work, u8 phase)
{
    work->timer = 0;
    ENEMY_PHASE(enemy) = phase;
    if (phase < SHIELD_ENEMY_KNOCKED || phase > SHIELD_ENEMY_SHIELD_LOST)
        ENEMY_WAIT(enemy) = phase;
}

// 0x080AAEC4
// Throws the player back
void Sub_080AAEC4(struct Enemy *enemy)
{
    struct EnemyVec speed;
    s32 distance = PUSH_DISTANCE;
    s32 anim;

    speed.y.fixed = 0;
    if (Sub_080304C8(enemy->gs) == 2)
        anim = 0x18;
    else
        anim = 0x19;
    if (enemy->direction == 2)
        speed.x.fixed = -PUSH_SPEED;
    else
        speed.x.fixed = PUSH_SPEED;
    Sub_08083AC8(enemy->gs, &speed, distance, anim);
}

// 0x080AAF10
void Sub_080AAF10(struct Enemy *enemy)
{
    struct EnemyVec speed;
    s32 distance = PUSH_DISTANCE;
    s32 anim;

    speed.y.fixed = 0;
    if (Sub_080304C8(enemy->gs) == 2)
        anim = 0x1A;
    else
        anim = 0x1B;
    if (enemy->direction == 2)
        speed.x.fixed = -PUSH_SPEED;
    else
        speed.x.fixed = PUSH_SPEED;
    Sub_08083A88(enemy->gs, &speed, distance, anim);
}

// 0x080AAF5C
void Sub_080AAF5C(struct Enemy *enemy, struct ShieldEnemy *work)
{
    if (Sub_080562A8(enemy) != 2)
        SET_ARMS_ANIM(work, 3);
}

// 0x080AAF7C
// Moves the arms and the shield along with the body
void Sub_080AAF7C(struct Enemy *enemy, struct ShieldEnemy *work)
{
    const struct AnimOffsetCmd *cmd = gUnk_0840A6D8[work->bodyAnim][work->facing];
    s32 frame;

    frame = cmd[work->body->anim.index].frame;
    if (frame == 0xFFFE || frame == 0xFFFF)
        frame = cmd[work->body->anim.index - 1].frame;
    work->arms->offsetY += gUnk_08407CBC[frame];
    work->shield->offsetY += gUnk_08407CBC[frame];
    if (work->bodyAnim == 5)
        work->shield->offsetY++;
}

// 0x080AAFF4
void Sub_080AAFF4(struct Enemy *enemy, struct ShieldEnemy *work)
{
    if (Sub_08048AE8(enemy->gs, work->arms, 32, 32) == TRUE && work->body->anim.event == ANIM_EVENT_NEXT
     && (work->body->anim.index == 1 || work->body->anim.index == 3))
        Sub_08029E54(SOUND_STEP);
}

// 0x080AB028
void Sub_080AB028(struct Enemy *enemy, struct ShieldEnemy *work)
{
    struct MapOffset center;

    if (!work->shieldGone)
    {
        if (enemy->direction == 2)
        {
            center.x = work->shield->x - 16;
            center.y = work->shield->y;
        }
        else
        {
            center.x = work->shield->x + 16;
            center.y = work->shield->y;
        }
        Sub_08012C08(&work->shieldRect, &center, 8, 8);
    }
    else
    {
        work->shieldRect = enemy->drillRect;
    }
}

// 0x080AB09C
// Same as the end of Sub_080A9EB4, without advancing the animations
void Sub_080AB09C(struct Enemy *enemy)
{
    struct ShieldEnemy *work = ENEMY_WORK(enemy, ShieldEnemy);
    s32 i;

    Sub_0801AEF0(enemy, work->body);
    SpriteAnimOffset_ApplyFrame(work->body, gUnk_0840A6D8[work->bodyAnim][work->facing], OFFSET_MODE_FLIP_XY);
    Sub_0801AEF0(enemy, work->arms);
    SpriteAnimOffset_ApplyFrame(work->arms, gUnk_0840A710[work->armsAnim][work->facing], OFFSET_MODE_FLIP_XY);
    for (i = 0; i < SHIELD_ENEMY_FX_COUNT; i++)
    {
        Sub_0801AEF0(enemy, work->fx[i]);
        SpriteAnimOffset_ApplyFrame(work->fx[i], gUnk_0840A730[i][work->facing], OFFSET_MODE_FLIP_XY);
    }
    if (!work->isThrusting)
        Sub_0801AEF0(enemy, work->shield);
    SpriteAnimOffset_ApplyFrame(work->shield, gUnk_0840A740[work->shieldAnim][work->facing], OFFSET_MODE_FLIP_XY);
    Sub_080AAF7C(enemy, work);
    if (work->shake)
    {
        work->body->offsetX++;
        work->arms->offsetX++;
    }
    work->shake = 0;
    Sub_080AA158(enemy);
    if (ENEMY_PHASE(enemy) <= SHIELD_ENEMY_AIM)
        work->shield->offsetY++;
}
