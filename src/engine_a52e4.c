#include "engine_a52e4.h"
#include "engine_4804c.h"

#define SOUND_PLAYER_HIT        0x16
#define SOUND_DRILL_REPELLED    0x17
#define SOUND_HANDLE_STUCK      0x4B
#define SOUND_THROWN            0x78
#define SOUND_HELD              0x92
#define SOUND_STEP              0xB3
#define SOUND_HANDLE_LANDS      0x10B

#define PALETTE_GUARD_LEGS      0x65

#define HANDLE_RAIL_INDEX       7
#define HANDLE_LENGTH           60
#define HANDLE_LOCKED           100

#define WALK_SPEED              0xA000                  // 16.16
#define WALK_DISTANCE           0x600000
#define RUN_SPEED               0x20000

#define SET_BODY_ANIM(guard, anim)    Sub_080A620C(anim, &(guard)->bodyAnim, (guard)->body)
#define SET_LEGS_ANIM(guard, anim)    Sub_080A620C(anim, &(guard)->legsAnim, (guard)->legs)
#define SET_HAND_ANIM(guard, i, anim) Sub_080A620C(anim, &(guard)->handAnims[i], (guard)->hands[i])

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern s32 Sub_080175B8(struct GameState *gs);
extern s32 Sub_08017604(struct GameState *gs, struct MapRect *out);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_0802BC48(struct GameState *gs, const struct MapOffset *pos, s32 countA, s32 countB, s32 countC);
extern s32 Sub_080304C8(struct GameState *gs);
extern void Sub_080323AC(struct GameState *gs, s32 speedX, s32 speedY);
extern s32 Sub_080562A8(struct Enemy *enemy);

// 0x080A52E4
void Sub_080A52E4(struct Enemy *enemy)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);

    Sub_0801AED0(enemy, 15);
    Sub_0801C194(enemy);
    Sub_08012C08(&enemy->body, &enemy->pos, 14, 15);
    enemy->drillRect = enemy->hitRect = enemy->body;
    ENEMY_PHASE(enemy) = GUARD_WALK;
    Sub_080A53DC(enemy);
    guard->bodyAnim = 0xFF;
    guard->legsAnim = -1;
    guard->handAnims[0] = -1;
    guard->handAnims[1] = -1;
    SET_BODY_ANIM(guard, 0);
    SET_LEGS_ANIM(guard, 0);
    SET_HAND_ANIM(guard, 0, 0);
    SET_HAND_ANIM(guard, 1, 1);
    guard->timer = 0;
    guard->isLocked = FALSE;
    guard->isShaking = FALSE;
    guard->handsGone = FALSE;
    guard->hasLostPlate = FALSE;
    guard->isHeld = FALSE;
    guard->handsHidden = FALSE;
    guard->handTimer = 0;
    guard->hitIndex = 0;
    guard->recoilSpeed = 0;
    guard->handle = Sub_0801B2C4(enemy, ENEMY_TYPE_GUARD_HANDLE, 20, enemy->spawnPos.x, enemy->spawnPos.y);
    ENEMY_WORK(guard->handle, GuardHandle)->guard = enemy;
}

// 0x080A53DC
void Sub_080A53DC(struct Enemy *enemy)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    s32 i;

    guard->body = Sub_0801AF20(enemy, 2);
    guard->body->priority = 157;
    guard->legs = Sub_0801AF20(enemy, 2);
    guard->legs->tiles = gUnk_083FE55C;
    guard->legs->oam.bits.paletteNum = Sub_08012810(PALETTE_GUARD_LEGS);
    guard->legs->priority = 155;
    for (i = 0; i < GUARD_HAND_COUNT; i++)
    {
        guard->hands[i] = Sub_0801AF20(enemy, 2);
        guard->hands[i]->tiles = gUnk_083FE574;
        guard->hands[i]->priority = 156;
    }
}

// 0x080A544C
void Sub_080A544C(struct Enemy *enemy)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    struct GuardHandle *handle = ENEMY_WORK(guard->handle, GuardHandle);
    const struct AnimOffsetCmd *cmd;
    s32 frame;
    s32 i;

    guard->isHeld = FALSE;
    Sub_080A5778(enemy);
    if (Sub_08048AE8(enemy->gs, guard->body, 16, 16) == TRUE && guard->body->anim.event == ANIM_EVENT_NEXT
     && (guard->body->anim.index == 1 || guard->body->anim.index == 3))
        Sub_08029E54(SOUND_STEP);
    if (Sub_0801BBE4(enemy) && guard->hasLostPlate && !guard->isDrilled && ENEMY_PHASE(enemy) != GUARD_RECOIL)
    {
        Sub_0801CC44(enemy, &guard->bounces);
        Sub_08029E54(SOUND_THROWN);
        SET_BODY_ANIM(guard, 4);
        SET_LEGS_ANIM(guard, 2);
        ENEMY_PHASE(enemy) = GUARD_THROWN;
    }
    if ((ENEMY_PHASE(enemy) < GUARD_THROWN || ENEMY_PHASE(enemy) > GUARD_DEAD)
     && !Sub_08014DC0(enemy->gs, enemy->body.left, enemy->body.bottom + 1)
     && !Sub_08014DC0(enemy->gs, enemy->body.right, enemy->body.bottom + 1)
     && !Sub_0801C50C(enemy))
    {
        Sub_0801CE04(enemy);
        ENEMY_PHASE(enemy) = GUARD_FALL;
    }
    if (handle->isDetached && !guard->hasLostPlate)
    {
        guard->hasLostPlate = TRUE;
        guard->timer = 0;
        ENEMY_PHASE(enemy) = GUARD_LOSE_PLATE;
    }
    if (guard->hasLostPlate && !guard->handsGone)
        Sub_080A5FA4(enemy, guard);
    if (!gUnk_083FEAD4[ENEMY_PHASE(enemy)](enemy, guard))
        return;

    guard->wasFlipped = guard->isFlipped;
    if (enemy->direction == 2)
        guard->isFlipped = FALSE;
    else
        guard->isFlipped = TRUE;
    if (guard->isFlipped != guard->wasFlipped)
    {
        SpriteAnim_Start(guard->body, 0, 0);
        SpriteAnim_Start(guard->legs, 0, 0);
        SpriteAnim_Start(guard->hands[0], 0, 0);
        SpriteAnim_Start(guard->hands[1], 0, 0);
    }
    Sub_0801AEF0(enemy, guard->body);
    SpriteAnimOffset_Update(guard->body, gUnk_083FEA54[guard->bodyAnim][guard->isFlipped], OFFSET_MODE_FLIP_XY);
    Sub_0801AEF0(enemy, guard->legs);
    cmd = gUnk_083FEA54[guard->bodyAnim][guard->isFlipped];
    frame = cmd[guard->body->anim.index].frame;
    if (frame == 0xFFFE || frame == 0xFFFF)
        frame = cmd[guard->body->anim.index - 1].frame;
    guard->legs->y += gUnk_083FE4D8[frame];
    SpriteAnimOffset_Update(guard->legs, gUnk_083FEA9C[guard->legsAnim][guard->isFlipped], OFFSET_MODE_FLIP_XY);
    for (i = 0; i < GUARD_HAND_COUNT; i++)
    {
        if (!guard->hasLostPlate)
        {
            Sub_0801AEF0(enemy, guard->hands[i]);
            guard->hands[i]->y += gUnk_083FE4D8[frame];
        }
        SpriteAnimOffset_Update(guard->hands[i], gUnk_083FEAB4[guard->handAnims[i]][guard->isFlipped], OFFSET_MODE_FLIP_XY);
        switch (guard->handAnims[i])
        {
        case 1:
            guard->hands[i]->priority = 158;
            break;
        default:
            guard->hands[i]->priority = 156;
            break;
        }
    }
    if (guard->isShaking)
    {
        guard->body->offsetX++;
        guard->legs->offsetX++;
        for (i = 0; i < GUARD_HAND_COUNT; i++)
            guard->hands[i]->offsetX++;
    }
    guard->isShaking = FALSE;
    Sub_080A5874(enemy);
    Sub_080A5850(enemy);
}

// 0x080A5778
// Checks whether the drill holds the handle
void Sub_080A5778(struct Enemy *enemy)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    struct Enemy *handleEnemy = guard->handle;
    struct GuardHandle *handle = ENEMY_WORK(handleEnemy, GuardHandle);
    struct MapRect drill;
    struct MapRect area;

    drill.top = 0;
    drill.bottom = 0;
    drill.left = 0;
    drill.right = 0;
    guard->isDrilled = FALSE;
    if (Sub_080175B8(enemy->gs) == TRUE)
        guard->isDrilled = TRUE;
    if (!guard->hasLostPlate && !handle->isDetached && guard->isDrilled)
    {
        Sub_08017604(enemy->gs, &drill);
        area.left = handleEnemy->pos.x - 8;
        area.right = handleEnemy->pos.x + 8;
        area.top = handleEnemy->pos.y - 8;
        area.bottom = handleEnemy->pos.y + 16;
        if (Sub_08012D78(&drill, &area) == TRUE)
        {
            guard->isHeld = TRUE;
            ENEMY_PHASE(enemy) = GUARD_HELD;
        }
    }
}

// 0x080A5850
void Sub_080A5850(struct Enemy *enemy)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    s32 i;

    if (guard->handsHidden)
    {
        for (i = 0; i < GUARD_HAND_COUNT; i++)
            guard->hands[i]->hidden = TRUE;
    }
}

// 0x080A5874
// Moves the handle along with the body
void Sub_080A5874(struct Enemy *enemy)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    struct Enemy *handleEnemy = guard->handle;
    struct GuardHandle *handle = ENEMY_WORK(handleEnemy, GuardHandle);
    const struct AnimOffsetCmd *cmd;
    s32 frame;
    s32 x;
    s32 y;

    if (!handle->isDetached)
    {
        handleEnemy->direction = 1;
        Sub_080450C0(handleEnemy, &handle->mover, TRUE);
        if (enemy->direction == 2)
        {
            x = 4;
            y = -25;
        }
        else
        {
            x = -4;
            y = -25;
        }
        cmd = gUnk_083FEA54[guard->bodyAnim][guard->isFlipped];
        frame = cmd[guard->body->anim.index].frame;
        if (frame == 0xFFFE || frame == 0xFFFF)
            frame = cmd[guard->body->anim.index - 1].frame;
        y += gUnk_083FE4F0[frame];
        handleEnemy->spawnPos.x = enemy->pos.x + x;
        handleEnemy->spawnPos.y = enemy->pos.y + y;
        Sub_08044E8C(handleEnemy, &handle->mover);
    }
}

// 0x080A5928
u32 Sub_080A5928(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);

    Sub_0801C128(enemy, hit, guard->hitIndex);
    Sub_0801C194(enemy);
    if (!guard->hasLostPlate)
        SET_BODY_ANIM(guard, 7);
    else
        SET_BODY_ANIM(guard, 8);
    ENEMY_TIMER(enemy) = 0;
    guard->recoilSpeed = 3;
    ENEMY_PHASE(enemy) = GUARD_RECOIL;
    return 1;
}

// 0x080A5984
u32 Sub_080A5984(struct Enemy *enemy, struct DrillHit *hit)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    struct MapRect player;
    u32 result;

    if (ENEMY_PHASE(enemy) == GUARD_LOSE_PLATE)
        return 0;

    Sub_0802E57C(enemy->gs, &player);
    if (!guard->hasLostPlate)
    {
        if (guard->isHeld)
        {
            Sub_08029E54(SOUND_HELD);
            ENEMY_PHASE(enemy) = GUARD_HELD;
        }
        else if (GameState_IsInvincible(enemy->gs) == TRUE)
        {
            return 0;
        }
        else
        {
            if (Sub_08048450(enemy->gs, -15, NULL, 1) == TRUE)
                ENEMY_PHASE(enemy) = GUARD_WAIT;
            Sub_08029E54(SOUND_PLAYER_HIT);
            Sub_0801C194(enemy);
            SET_BODY_ANIM(guard, 7);
            ENEMY_TIMER(enemy) = 0;
            guard->recoilSpeed = 3;
            ENEMY_PHASE(enemy) = GUARD_RECOIL;
        }
        return 0;
    }

    result = Sub_0801B5D0(enemy, hit);
    if (result == 2)
    {
        ENEMY_PHASE(enemy) = GUARD_DEAD;
        Sub_0802BC48(enemy->gs, &enemy->pos, 0, 1, 4);
    }
    else if (result == 1)
    {
        guard->timer = 0;
        SET_BODY_ANIM(guard, 2);
        SET_LEGS_ANIM(guard, 1);
        Sub_08029E54(SOUND_HELD);
        ENEMY_PHASE(enemy) = GUARD_HURT;
    }
    return result;
}

// 0x080A5A70
void Sub_080A5A70(struct Enemy *enemy)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    struct Enemy *handle = guard->handle;
    s32 i;

    Sub_0801B064(guard->body);
    Sub_0801B064(guard->legs);
    for (i = 0; i < GUARD_HAND_COUNT; i++)
        Sub_0801B064(guard->hands[i]);
    Sub_0801B1C4(handle);
}

// 0x080A5AA4
void Sub_080A5AA4(struct Enemy *enemy)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    s32 i;

    for (i = 0; i < GUARD_HAND_COUNT; i++)
    {
        guard->savedHandPos[i].x = guard->hands[i]->x;
        guard->savedHandPos[i].y = guard->hands[i]->y;
        Sub_0801BF48(&guard->savedHandAnims[i], guard->hands[i]);
    }
    Sub_0801BF48(&guard->savedAnim, guard->body);
    Sub_0801B064(guard->body);
    Sub_0801B064(guard->legs);
    for (i = 0; i < GUARD_HAND_COUNT; i++)
        Sub_0801B064(guard->hands[i]);
}

// 0x080A5B14
void Sub_080A5B14(struct Enemy *enemy)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    s32 i;

    Sub_080A53DC(enemy);
    for (i = 0; i < GUARD_HAND_COUNT; i++)
    {
        guard->hands[i]->x = guard->savedHandPos[i].x;
        guard->hands[i]->y = guard->savedHandPos[i].y;
        Sub_0801BF58(&guard->savedHandAnims[i], guard->hands[i]);
    }
    Sub_0801BF58(&guard->savedAnim, guard->body);
    Sub_080A6664(enemy);
}

// 0x080A5B74
u32 Sub_080A5B74(struct Enemy *enemy)
{
    return 0;
}

// 0x080A5B78
u32 Sub_080A5B78(struct Enemy *enemy)
{
    return 0;
}

// 0x080A5B7C
bool32 Sub_080A5B7C(struct Enemy *enemy, struct MapRect *rect)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    struct MapRect *area;

    if (guard->isHeld)
        return FALSE;

    enemy->drillRect = enemy->hitRect = enemy->body;
    if (guard->hasLostPlate)
    {
        guard->hitIndex = 0;
        area = &enemy->body;
    }
    else
    {
        enemy->drillRect.left -= 6;
        enemy->drillRect.right += 6;
        enemy->drillRect.top += 2;
        enemy->drillRect.bottom -= 2;
        enemy->hitRect.left -= 6;
        enemy->hitRect.right += 6;
        enemy->hitRect.top += 2;
        enemy->hitRect.bottom -= 2;
        guard->hitIndex = 1;
        area = &enemy->hitRect;
    }
    return Sub_08012D78(area, rect);
}

// 0x080A5C00
bool32 Sub_080A5C00(struct Enemy *enemy, struct Guard *guard)
{
    s16 x;
    s16 y;
    s32 isBlocked;

    enemy->speed.x.part.pixel = 0;
    enemy->speed.x.part.frac += WALK_SPEED;
    if (enemy->direction == 2)
    {
        x = enemy->body.left - 1;
        y = enemy->body.bottom + 1;
        enemy->speed.x.fixed = -enemy->speed.x.fixed;
    }
    else
    {
        x = enemy->body.right + 1;
        y = enemy->body.bottom + 1;
    }
    if (Sub_08014DC0(enemy->gs, x, y))
        isBlocked = Sub_0801C72C(enemy, NULL);
    else
        isBlocked = TRUE;
    guard->timer += WALK_SPEED;
    if (guard->timer >= WALK_DISTANCE || isBlocked == TRUE)
    {
        if (enemy->direction == 2)
            enemy->direction = 3;
        else
            enemy->direction = 2;
        guard->timer = 0;
        enemy->speed.x.part.frac = 0;
    }
    if (Sub_080A6190(enemy, guard) == TRUE)
    {
        guard->timer = 0;
        ENEMY_PHASE(enemy) = GUARD_CHASE;
        SET_BODY_ANIM(guard, 1);
        SET_LEGS_ANIM(guard, 0);
    }
    return TRUE;
}

// 0x080A5CEC
bool32 Sub_080A5CEC(struct Enemy *enemy, struct Guard *guard)
{
    s16 x;
    s16 y;

    if (enemy->direction == 2)
    {
        x = enemy->body.left - 1;
        y = enemy->body.bottom + 1;
        enemy->speed.x.fixed = -RUN_SPEED;
    }
    else
    {
        x = enemy->body.right + 1;
        y = enemy->body.bottom + 1;
        enemy->speed.x.fixed = RUN_SPEED;
    }
    if (Sub_08014DC0(enemy->gs, x, y))
        Sub_0801C72C(enemy, NULL);
    if (!Sub_080A6190(enemy, guard))
    {
        guard->timer = 0;
        ENEMY_PHASE(enemy) = GUARD_WALK;
        SET_BODY_ANIM(guard, 0);
        SET_LEGS_ANIM(guard, 0);
    }
    return TRUE;
}

// 0x080A5D88
bool32 Sub_080A5D88(struct Enemy *enemy, struct Guard *guard)
{
    guard->timer++;
    guard->isShaking = guard->timer & 1;
    if (guard->timer == 30)
    {
        guard->isShaking = FALSE;
        SET_BODY_ANIM(guard, 0);
        SET_LEGS_ANIM(guard, 0);
        if (!guard->hasLostPlate)
        {
            ENEMY_PHASE(enemy) = GUARD_WALK;
        }
        else
        {
            Sub_080A6644(enemy);
            ENEMY_PHASE(enemy) = GUARD_FLEE;
        }
    }
    else
    {
        SET_LEGS_ANIM(guard, 1);
        if (!guard->hasLostPlate)
            SET_BODY_ANIM(guard, 2);
        else
            SET_BODY_ANIM(guard, 3);
    }
    return TRUE;
}

// 0x080A5E30
bool32 Sub_080A5E30(struct Enemy *enemy, struct Guard *guard)
{
    if (Sub_0801CAFC(enemy, &guard->bounces) == TRUE)
    {
        if (!guard->hasLostPlate)
        {
            SET_BODY_ANIM(guard, 0);
            SET_LEGS_ANIM(guard, 0);
            ENEMY_PHASE(enemy) = GUARD_WALK;
        }
        else
        {
            SET_BODY_ANIM(guard, 6);
            SET_LEGS_ANIM(guard, 1);
            Sub_080A6644(enemy);
            ENEMY_PHASE(enemy) = GUARD_FLEE;
        }
    }
    return TRUE;
}

// 0x080A5EA0
bool32 Sub_080A5EA0(struct Enemy *enemy, struct Guard *guard)
{
    enemy->speed.x.fixed = 0;
    if (Sub_0801CE10(enemy) == TRUE)
    {
        if (!guard->hasLostPlate)
        {
            ENEMY_PHASE(enemy) = GUARD_WALK;
        }
        else if (enemy->drillHitting)
        {
            guard->timer = 0;
            SET_BODY_ANIM(guard, 2);
            SET_LEGS_ANIM(guard, 1);
            ENEMY_PHASE(enemy) = GUARD_HURT;
        }
        else
        {
            ENEMY_PHASE(enemy) = GUARD_FLEE;
        }
    }
    return TRUE;
}

// 0x080A5F0C
bool32 Sub_080A5F0C(struct Enemy *enemy, struct Guard *guard)
{
    Sub_0801B0B4(enemy->index);
    Sub_0801BE28(enemy);
    Sub_0801B1C4(enemy);
    return FALSE;
}

// 0x080A5F2C
bool32 Sub_080A5F2C(struct Enemy *enemy, struct Guard *guard)
{
    if (!guard->isHeld)
    {
        SET_BODY_ANIM(guard, 0);
        SET_LEGS_ANIM(guard, 0);
        ENEMY_PHASE(enemy) = GUARD_WALK;
    }
    else
    {
        SET_BODY_ANIM(guard, 2);
        SET_LEGS_ANIM(guard, 1);
    }
    return TRUE;
}

// 0x080A5F84
bool32 Sub_080A5F84(struct Enemy *enemy, struct Guard *guard)
{
    SET_BODY_ANIM(guard, 5);
    ENEMY_PHASE(enemy) = GUARD_PANIC;
    return TRUE;
}

// 0x080A5FA4
// The hands drop, blink and disappear
void Sub_080A5FA4(struct Enemy *enemy, struct Guard *guard)
{
    SET_HAND_ANIM(guard, 0, 2);
    SET_HAND_ANIM(guard, 1, 3);
    guard->handTimer++;
    if (guard->handTimer >= 10)
    {
        if (guard->handTimer > 16)
        {
            if (guard->handTimer % 5 == 0)
                guard->handsHidden ^= 1;
            if (guard->handTimer == 36)
            {
                guard->handTimer = 0;
                guard->handsHidden = TRUE;
                guard->handsGone = TRUE;
            }
        }
        else if (!(guard->handTimer & 1))
        {
            guard->hands[0]->y++;
            guard->hands[1]->y++;
        }
    }
}

// 0x080A6030
bool32 Sub_080A6030(struct Enemy *enemy, struct Guard *guard)
{
    if (guard->body->anim.event == ANIM_EVENT_END)
        ENEMY_PHASE(enemy) = GUARD_FLEE;
    return TRUE;
}

// 0x080A604C
bool32 Sub_080A604C(struct Enemy *enemy, struct Guard *guard)
{
    SET_BODY_ANIM(guard, 6);
    if (enemy->direction == 2)
        enemy->speed.x.fixed = -RUN_SPEED;
    else
        enemy->speed.x.fixed = RUN_SPEED;
    Sub_0801C72C(enemy, NULL);
    if (++guard->timer == 30)
    {
        guard->timer = 0;
        ENEMY_PHASE(enemy) = GUARD_REST;
        guard->legsAnim = 0;
        Sub_0801C17C(enemy);
    }
    return TRUE;
}

// 0x080A60AC
bool32 Sub_080A60AC(struct Enemy *enemy, struct Guard *guard)
{
    if (++guard->timer == 20)
    {
        guard->timer = 0;
        ENEMY_PHASE(enemy) = GUARD_FLEE;
        Sub_0801C17C(enemy);
    }
    return TRUE;
}

// 0x080A60D4
bool32 Sub_080A60D4(struct Enemy *enemy, struct Guard *guard)
{
    s32 speed;

    enemy->speed.x.part.pixel = 0;
    if (guard->body->anim.event == ANIM_EVENT_NEXT)
    {
        if (enemy->direction == 2)
            enemy->speed.x.part.pixel = guard->recoilSpeed;
        else
            enemy->speed.x.part.pixel = -guard->recoilSpeed;
        Sub_0801C72C(enemy, NULL);
    }
    if (guard->body->anim.event == 2)
    {
        speed = guard->recoilSpeed - 1;
        if (speed <= 0)
            speed = 1;
        guard->recoilSpeed = speed;
    }
    if (++ENEMY_TIMER(enemy) == 52)
    {
        if (!guard->hasLostPlate)
        {
            SET_BODY_ANIM(guard, 0);
            ENEMY_PHASE(enemy) = GUARD_WALK;
        }
        else
        {
            SET_BODY_ANIM(guard, 6);
            SET_LEGS_ANIM(guard, 1);
            Sub_080A6644(enemy);
            ENEMY_PHASE(enemy) = GUARD_FLEE;
        }
    }
    return TRUE;
}

// 0x080A618C
bool32 Sub_080A618C(struct Enemy *enemy, struct Guard *guard)
{
    return TRUE;
}

// 0x080A6190
bool32 Sub_080A6190(struct Enemy *enemy, struct Guard *guard)
{
    struct MapRect player;
    struct MapRect area;

    Sub_0802E57C(enemy->gs, &player);
    if (enemy->direction == 2)
    {
        area.left = enemy->pos.x - 240;
        area.right = enemy->pos.x;
        area.top = enemy->pos.y - 100;
        area.bottom = enemy->pos.y + 16;
    }
    else
    {
        area.left = enemy->pos.x;
        area.right = enemy->pos.x + 240;
        area.top = enemy->pos.y - 100;
        area.bottom = enemy->pos.y + 16;
    }
    return Sub_08012D78(&player, &area);
}

// 0x080A620C
bool32 Sub_080A620C(u32 anim, u8 *current, struct SpriteObj *sprite)
{
    if (anim == *current)
        return FALSE;

    SpriteAnim_Start(sprite, 0, 0);
    *current = anim;
    return TRUE;
}

// --------------------------------------------------------- Handle

// 0x080A6230
void Sub_080A6230(struct Enemy *enemy)
{
    struct GuardHandle *handle = ENEMY_WORK(enemy, GuardHandle);
    s8 side;
    s8 dir;

    Sub_080A65B4(enemy, handle);
    SpriteAnim_Start(handle->mover.sprite, 0, 0);
    SpriteAnim_Update(handle->mover.sprite, gUnk_082C42F0);
    Sub_08045124(HANDLE_RAIL_INDEX, &side, &dir);
    Sub_0804503C(enemy, &handle->mover, side, dir, HANDLE_LENGTH, HANDLE_LENGTH, 16);
    Sub_08012C08(&enemy->body, &enemy->pos, 8, 16);
    enemy->hitRect = enemy->drillRect = enemy->body;
}

// 0x080A62A8
void Sub_080A62A8(struct Enemy *enemy)
{
    struct GuardHandle *handle = ENEMY_WORK(enemy, GuardHandle);

    handle->isTurning = FALSE;
    enemy->prevPos = enemy->pos;
    if (!handle->isGone)
    {
        if (!enemy->drillTouching)
            Sub_080561A4(enemy);
        switch (ENEMY_PHASE(enemy))
        {
        case HANDLE_ATTACHED:
            Sub_080A65DC(enemy);
            Sub_08044E08(enemy, &handle->mover);
            break;
        case HANDLE_RISE:
            enemy->fixedPos.x.part.pixel = enemy->pos.x;
            enemy->fixedPos.y.part.pixel = enemy->pos.y;
            enemy->speed.y.fixed = gUnk_083FE4D0[handle->step] << 16;
            Sub_0801C88C(enemy);
            if (++handle->step == 4)
                ENEMY_PHASE(enemy) = HANDLE_DROP;
            break;
        case HANDLE_DROP:
            handle->mover.sprite->priority = 154;
            enemy->fixedPos.x.part.pixel = enemy->pos.x;
            enemy->fixedPos.y.part.pixel = enemy->pos.y;
            Sub_0801CE04(enemy);
            ENEMY_PHASE(enemy) = HANDLE_FALL;
            break;
        case HANDLE_FALL:
            if (Sub_0801CE10(enemy) == TRUE)
            {
                Sub_08029E54(SOUND_HANDLE_LANDS);
                ENEMY_PHASE(enemy) = HANDLE_LANDED;
            }
            break;
        case HANDLE_LANDED:
            if (++ENEMY_TIMER(enemy) == 20)
            {
                Sub_0801BE28(enemy);
                handle->isGone = TRUE;
                ENEMY_PHASE(enemy) = HANDLE_GONE;
            }
            break;
        case HANDLE_GONE:
            break;
        }
        Sub_0801C010(enemy, (u32)&handle->flash);
        Sub_080A6624(enemy, handle);
        Sub_08012C08(&enemy->body, &enemy->pos, 8, 16);
        enemy->hitRect = enemy->drillRect = enemy->body;
    }
    if (handle->isGone)
        handle->mover.sprite->hidden = TRUE;
}

// 0x080A63FC
u32 Sub_080A63FC(struct Enemy *enemy)
{
    return 0;
}

// 0x080A6400
u32 Sub_080A6400(struct Enemy *enemy)
{
    return 0;
}

// 0x080A6404
void Sub_080A6404(struct Enemy *enemy)
{
    Sub_08044E64(&ENEMY_WORK(enemy, GuardHandle)->mover);
}

// 0x080A6410
void Sub_080A6410(struct Enemy *enemy)
{
    Sub_08044E64(&ENEMY_WORK(enemy, GuardHandle)->mover);
}

// 0x080A641C
void Sub_080A641C(struct Enemy *enemy)
{
    struct GuardHandle *handle = ENEMY_WORK(enemy, GuardHandle);

    Sub_080A65B4(enemy, handle);
    Sub_08044E30(&handle->mover);
    Sub_080A67F8(enemy);
}

// 0x080A643C
u32 Sub_080A643C(struct Enemy *enemy, struct DrillHit *hit)
{
    struct GuardHandle *handle = ENEMY_WORK(enemy, GuardHandle);
    struct Guard *guard = ENEMY_WORK(handle->guard, Guard);
    s32 direction = hit->direction;
    s32 isTouching;
    s32 gear;
    s32 side;
    s32 animDir;
    s32 prevDir;
    s32 pos;

    Sub_080304C8(enemy->gs);
    isTouching = Sub_080562A8(enemy);
    if (ENEMY_PHASE(enemy) != HANDLE_ATTACHED || guard->isLocked
     || direction == 2 || direction == 3 || direction == 0 || !isTouching)
    {
        if (Sub_080561A4(enemy) == TRUE)
        {
            Sub_080323AC(enemy->gs, 0, -5);
            Sub_08029E54(SOUND_DRILL_REPELLED);
        }
        Sub_0801BFC0(enemy, (u32)&handle->flash, FALSE);
        return 0;
    }

    gear = Player_GetDrillGear(enemy->gs);
    side = hit->side;
    animDir = 2;
    if (side == 1)
        animDir = 3;
    prevDir = Sub_08045014(&handle->mover, 1);
    if (Sub_08044FBC(&handle->mover) == HANDLE_LOCKED && prevDir != animDir)
    {
        Sub_080323AC(enemy->gs, 0, -5);
        Sub_08029E54(SOUND_DRILL_REPELLED);
        if (Sub_0801BFC0(enemy, (u32)&handle->flash, FALSE) == TRUE)
            Sub_08029E54(SOUND_HANDLE_STUCK);
        return 0;
    }
    Sub_08044E70(&handle->mover, 3, gUnk_082C4310[gear], 2, animDir);
    Sub_08044FD8(enemy, &handle->mover, gear, side, 1);
    pos = Sub_08044FBC(&handle->mover);
    if (pos == 0)
    {
        Sub_0801BE08(handle->guard);
        handle->mover.pos = 0;
        ENEMY_PHASE(enemy) = HANDLE_RISE;
        handle->isDetached = TRUE;
        Sub_080323AC(enemy->gs, 0, -5);
        Sub_08017780(enemy->gs);
    }
    else
    {
        handle->isTurning = TRUE;
        Sub_08056294(enemy, &enemy->body);
    }
    Sub_0801BFC0(enemy, (u32)&handle->flash, TRUE);
    return 1;
}

// 0x080A65B0
u32 Sub_080A65B0(struct Enemy *enemy)
{
    return 0;
}

// 0x080A65B4
void Sub_080A65B4(struct Enemy *enemy, struct GuardHandle *handle)
{
    handle->mover.sprite = Sub_0801AF20(enemy, 10);
    handle->mover.sprite->tiles = gUnk_083FE5A4;
    handle->mover.sprite->priority = 158;
    Sub_080A65DC(enemy);
}

// 0x080A65DC
void Sub_080A65DC(struct Enemy *enemy)
{
    struct GuardHandle *handle = ENEMY_WORK(enemy, GuardHandle);
    struct Guard *guard = ENEMY_WORK(handle->guard, Guard);

    Sub_080450C0(enemy, &handle->mover, TRUE);
    if (!guard->isFlipped)
        handle->mover.sprite->oam.bits.matrixNum = 0;
    else
        handle->mover.sprite->oam.bits.matrixNum = 8;
}

// 0x080A6624
void Sub_080A6624(struct Enemy *enemy, struct GuardHandle *handle)
{
    struct Guard *guard = ENEMY_WORK(handle->guard, Guard);

    Sub_0801AEF0(enemy, handle->mover.sprite);
    handle->mover.sprite->y += guard->handleOffsetY;
}

// 0x080A6644
void Sub_080A6644(struct Enemy *enemy)
{
    Sub_0801C194(enemy);
    if (enemy->direction == 2)
        enemy->direction = 3;
    else
        enemy->direction = 2;
}

// 0x080A6664
// Same as the end of Sub_080A544C, without advancing the animations
void Sub_080A6664(struct Enemy *enemy)
{
    struct Guard *guard = ENEMY_WORK(enemy, Guard);
    const struct AnimOffsetCmd *cmd;
    s32 frame;
    s32 i;

    Sub_0801AEF0(enemy, guard->body);
    SpriteAnimOffset_ApplyFrame(guard->body, gUnk_083FEA54[guard->bodyAnim][guard->isFlipped], OFFSET_MODE_FLIP_XY);
    Sub_0801AEF0(enemy, guard->legs);
    cmd = gUnk_083FEA54[guard->bodyAnim][guard->isFlipped];
    frame = cmd[guard->body->anim.index].frame;
    if (frame == 0xFFFE || frame == 0xFFFF)
        frame = cmd[guard->body->anim.index - 1].frame;
    guard->legs->y += gUnk_083FE4D8[frame];
    SpriteAnimOffset_ApplyFrame(guard->legs, gUnk_083FEA9C[guard->legsAnim][guard->isFlipped], OFFSET_MODE_FLIP_XY);
    for (i = 0; i < GUARD_HAND_COUNT; i++)
    {
        if (!guard->hasLostPlate)
        {
            Sub_0801AEF0(enemy, guard->hands[i]);
            guard->hands[i]->y += gUnk_083FE4D8[frame];
        }
        SpriteAnimOffset_ApplyFrame(guard->hands[i], gUnk_083FEAB4[guard->handAnims[i]][guard->isFlipped], OFFSET_MODE_FLIP_XY);
        if (guard->handAnims[i] == 1)
            guard->hands[i]->priority = 158;
        else
            guard->hands[i]->priority = 156;
    }
    if (guard->isShaking)
    {
        guard->body->offsetX++;
        guard->legs->offsetX++;
        for (i = 0; i < GUARD_HAND_COUNT; i++)
            guard->hands[i]->offsetX++;
    }
    guard->isShaking = FALSE;
    Sub_080A5874(enemy);
    Sub_080A5850(enemy);
}

// 0x080A67F8
void Sub_080A67F8(struct Enemy *enemy)
{
    struct GuardHandle *handle = ENEMY_WORK(enemy, GuardHandle);

    if (handle->isGone)
        handle->mover.sprite->hidden = TRUE;
    else
        Sub_080A6624(enemy, handle);
}
