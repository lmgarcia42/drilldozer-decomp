#include "engine_97a28.h"

#define SOUND_BUMP          0x16
#define SOUND_PULL          0x30
#define SOUND_DRILLED       0x38
#define SOUND_HURT          0x6F
#define SOUND_CLOSE         0x117
#define SOUND_OPEN          0x119

#define CORNER_PRIORITY     0x97

#define HOVER_SPEED         0x18000
#define HOVER_DISTANCE      0x500000

#define BUMP_TIME           70
#define OPEN_TIME           120
#define CLOSE_TIME          30
#define RECOVER_TIME        60

#define ANIM_DRILLED        5

struct Player;

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern struct Player *Sub_08011720(struct GameState *gs);
extern s32 Sub_08017800(struct Player *player);
extern void Sub_0802FBC8(struct GameState *gs, struct EnemyVec *out);       // Speed of the player
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_0803047C(struct GameState *gs, s32 x, s32 y);
extern bool32 Sub_08048450(struct GameState *gs, s32 amount, const struct MapRect *rect, s32 arg3);
extern void Sub_080750A0(struct GameState *gs, s32 dir);

// 0x08097A28
void Sub_08097A28(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Sucker *work = ENEMY_WORK(enemy, Sucker);

    enemy->direction = 2;
    Sub_08012C08(&enemy->body, &enemy->pos, 14, 14);
    enemy->drillRect = enemy->body;
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 160, 16);
    ENEMY_PHASE(enemy) = SUCKER_HOVER;
    work->movingDown = TRUE;
    work->beamHidden = TRUE;
    work->cornersHidden = FALSE;
    work->anim = 0;
    work->cornerAnim = 0;
    work->isOpen = FALSE;
    work->isPulling = FALSE;
    work->pullIndex = 0;
    work->pullTimer = 0;
    work->bumpTimer = 0;
    work->openTimer = 0;
    work->distance = 0;
    work->unk38 = 0;
    work->bumped = FALSE;
    Sub_08097AE4(enemy);
    if (spawn->param != 0 && GameFlag_Get(enemy->gs, spawn->param) == TRUE)
        Sub_0801B1C4(enemy);
}

// 0x08097AE4
void Sub_08097AE4(struct Enemy *enemy)
{
    ENEMY_WORK(enemy, Sucker)->sprite = Sub_0801AF20(enemy, 2);
    Sub_08097B04(enemy);
    Sub_08097B8C(enemy);
}

// 0x08097B04
void Sub_08097B04(struct Enemy *enemy)
{
    struct Sucker *work = ENEMY_WORK(enemy, Sucker);
    s32 i;

    for (i = 0; i < SUCKER_CORNER_COUNT; i++)
    {
        work->corners[i] = Sub_0801AF20(enemy, 2);
        work->corners[i]->tiles = gUnk_083D2AEC;
        work->corners[i]->priority = CORNER_PRIORITY;
        if (i == 0)
        {
            work->corners[i]->offsetX = -16;
            work->corners[i]->offsetY = -16;
        }
        else if (i == 1)
        {
            work->corners[i]->offsetX = 16;
            work->corners[i]->offsetY = -16;
        }
        else if (i == 2)
        {
            work->corners[i]->offsetX = -16;
            work->corners[i]->offsetY = 16;
        }
        else
        {
            work->corners[i]->offsetX = 16;
            work->corners[i]->offsetY = 16;
        }
    }
}

// 0x08097B8C
void Sub_08097B8C(struct Enemy *enemy)
{
    struct Sucker *work = ENEMY_WORK(enemy, Sucker);
    s32 i;

    for (i = 0; i < SUCKER_BEAM_COUNT; i++)
    {
        struct SpriteObj *sprite = Sub_0801AF20(enemy, 10);

        work->beam[i] = sprite;
        sprite->tiles = gUnk_083D2B6C;
        sprite->offsetX = i * 40 - 160;
    }
}

// 0x08097BC4
void Sub_08097BC4(struct Enemy *enemy)
{
    struct Sucker *work = ENEMY_WORK(enemy, Sucker);
    struct MapRect player;
    s32 i;

    Sub_0802E57C(enemy->gs, &player);
    if (player.top < enemy->hitRect.top - 8 || player.bottom > enemy->hitRect.bottom + 8)
        work->pullTimer = 0;
    if (gUnk_083D2D60[ENEMY_PHASE(enemy)](enemy, work))
    {
        Sub_0801AEF0(enemy, work->sprite);
        SpriteAnim_Update(work->sprite, gUnk_083D2D10[work->anim]);
        for (i = 0; i < SUCKER_CORNER_COUNT; i++)
        {
            Sub_0801AEF0(enemy, work->corners[i]);
            SpriteAnim_Update(work->corners[i], gUnk_083D2D28[work->cornerAnim][i]);
        }
        for (i = 0; i < SUCKER_BEAM_COUNT; i++)
        {
            work->beam[i]->offsetX++;
            if (work->beam[i]->offsetX >= 0)
                work->beam[i]->offsetX = -160;
            Sub_0801AEF0(enemy, work->beam[i]);
            SpriteAnim_Update(work->beam[i], gUnk_083D2D48[0]);
        }
        if (work->anim == ANIM_DRILLED)
            Sub_0801B09C(work->sprite, 1);
        Sub_08097CE8(enemy);
    }
}

// 0x08097CE8
void Sub_08097CE8(struct Enemy *enemy)
{
    struct Sucker *work = ENEMY_WORK(enemy, Sucker);
    s32 i;

    if (work->cornersHidden)
    {
        for (i = 0; i < SUCKER_CORNER_COUNT; i++)
            work->corners[i]->hidden = TRUE;
    }
    if (work->beamHidden)
    {
        for (i = 0; i < SUCKER_BEAM_COUNT; i++)
            work->beam[i]->hidden = TRUE;
    }
}

// 0x08097D34
bool32 Sub_08097D34(struct Enemy *enemy, struct MapRect *rect)
{
    struct Sucker *work = ENEMY_WORK(enemy, Sucker);
    struct MapRect player;

    work->bumped = FALSE;
    if (work->bumpTimer != 0)
    {
        work->pullTimer = 0;
        Sub_08097EB4(enemy);
        Sub_080983E0(0, work);
        return FALSE;
    }

    Sub_0802E57C(enemy->gs, &player);
    if (Sub_08012D78(&player, &enemy->body) == TRUE)
    {
        if (!work->isOpen)
        {
            work->bumped = TRUE;
            work->bumpTimer = BUMP_TIME;
            ENEMY_PHASE(enemy) = SUCKER_BUMPED;
        }
        return TRUE;
    }

    if (!enemy->drillHitting && work->anim == ANIM_DRILLED)
    {
        Sub_08097FE4(enemy);
        Sub_080983E0(2, work);
    }
    if (!work->isOpen)
    {
        if (rect->top < enemy->hitRect.top || rect->bottom > enemy->hitRect.bottom
            || rect->left < enemy->hitRect.left || rect->right > enemy->hitRect.right)
        {
            if (ENEMY_PHASE(enemy) == SUCKER_PULL)
                Sub_0802A0B0(SOUND_PULL);
            Sub_08097EB4(enemy);
            Sub_080983E0(0, work);
            ENEMY_PHASE(enemy) = SUCKER_HOVER;
            return FALSE;
        }
        if (enemy->body.right >= player.right)
        {
            if (!work->isPulling)
                Sub_08029E54(SOUND_PULL);
            work->beamHidden = FALSE;
            work->isPulling = TRUE;
            Sub_080983E0(1, work);
            ENEMY_PHASE(enemy) = SUCKER_PULL;
            work->pullTimer++;
            if (work->pullTimer == gUnk_083D2D4C[work->pullIndex])
            {
                Sub_0802A0B0(SOUND_PULL);
                Sub_08097FE4(enemy);
                work->pullIndex ^= 1;
                Sub_080983E0(2, work);
                Sub_08029E54(SOUND_OPEN);
            }
        }
    }
    return FALSE;
}

// 0x08097EB4
void Sub_08097EB4(struct Enemy *enemy)
{
    struct Sucker *work = ENEMY_WORK(enemy, Sucker);

    work->beamHidden = TRUE;
    Sub_0803047C(enemy->gs, 0, 0);
    if (work->isPulling)
    {
        Sub_0802FF64(enemy->gs, 21);
        work->isPulling = FALSE;
    }
}

// 0x08097EF0
u32 Sub_08097EF0(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct Sucker *work = ENEMY_WORK(enemy, Sucker);

    work->pullTimer = 0;
    Sub_08097EB4(enemy);
    if (Sub_08048450(enemy->gs, -10, NULL, work->bumped) == TRUE)
    {
        ENEMY_PHASE(enemy) = SUCKER_CAUGHT_PLAYER;
    }
    else
    {
        if (work->bumped == TRUE)
            Sub_08029E54(SOUND_BUMP);
        else
            Sub_08029E54(SOUND_HURT);
        Sub_08098408(enemy);
        Sub_0802A0B0(SOUND_PULL);
    }
    return 0;
}

// 0x08097F4C
u32 Sub_08097F4C(struct Enemy *enemy, struct DrillHit *hit)
{
    struct Sucker *work = ENEMY_WORK(enemy, Sucker);
    u32 result;

    if (!work->isOpen)
    {
        work->pullTimer = 0;
        Sub_08097EB4(enemy);
        if (Sub_08048450(enemy->gs, -10, NULL, 1) == TRUE)
        {
            ENEMY_PHASE(enemy) = SUCKER_CAUGHT_PLAYER;
        }
        else
        {
            work->bumpTimer = BUMP_TIME;
            ENEMY_PHASE(enemy) = SUCKER_BUMPED;
        }
        Sub_08029E54(SOUND_BUMP);
        Sub_08098408(enemy);
        Sub_0802A0B0(SOUND_PULL);
        return 0;
    }

    result = Sub_0801B5D0(enemy, hit);
    if (result == 2)
    {
        ENEMY_PHASE(enemy) = SUCKER_DIE;
    }
    else if (result == 1)
    {
        Sub_0802A0B0(SOUND_OPEN);
        Sub_08029E54(SOUND_DRILLED);
        Sub_080983E0(ANIM_DRILLED, work);
    }
    return result;
}

// 0x08097FE4
void Sub_08097FE4(struct Enemy *enemy)
{
    struct Sucker *work = ENEMY_WORK(enemy, Sucker);

    work->cornersHidden = TRUE;
    work->openTimer = OPEN_TIME;
    work->isOpen = TRUE;
    work->pullTimer = 0;
    Sub_08097EB4(enemy);
    ENEMY_PHASE(enemy) = SUCKER_OPEN;
    Sub_0802A0B0(SOUND_CLOSE);
    Sub_08029E54(SOUND_OPEN);
}

// 0x08098034
void Sub_08098034(struct Enemy *enemy)
{
    struct Sucker *work = ENEMY_WORK(enemy, Sucker);
    s32 i;

    Sub_0801B064(work->sprite);
    for (i = 0; i < SUCKER_CORNER_COUNT; i++)
        Sub_0801B064(work->corners[i]);
    for (i = 0; i < SUCKER_BEAM_COUNT; i++)
        Sub_0801B064(work->beam[i]);
}

// 0x0809806C
void Sub_0809806C(struct Enemy *enemy)
{
    struct Sucker *work = ENEMY_WORK(enemy, Sucker);

    Sub_0802A0B0(SOUND_OPEN);
    Sub_0802A0B0(SOUND_PULL);
    Sub_0801BF48(&work->savedAnim, work->sprite);
    Sub_08098034(enemy);
}

// 0x08098098
void Sub_08098098(struct Enemy *enemy)
{
    struct Sucker *work = ENEMY_WORK(enemy, Sucker);
    s32 i;

    Sub_08097AE4(enemy);
    Sub_0801BF58(&work->savedAnim, work->sprite);
    Sub_0801AEF0(enemy, work->sprite);
    SpriteAnim_ApplyFrame(work->sprite, gUnk_083D2D10[work->anim]);
    for (i = 0; i < SUCKER_CORNER_COUNT; i++)
    {
        Sub_0801AEF0(enemy, work->corners[i]);
        SpriteAnim_ApplyFrame(work->corners[i], gUnk_083D2D28[work->cornerAnim][i]);
    }
    for (i = 0; i < SUCKER_BEAM_COUNT; i++)
    {
        Sub_0801AEF0(enemy, work->beam[i]);
        SpriteAnim_ApplyFrame(work->beam[i], gUnk_083D2D48[0]);
    }
    if (work->isPulling)
        Sub_08029E54(SOUND_PULL);
    Sub_08098428(enemy);
}

// 0x08098154
u32 Sub_08098154(struct Enemy *enemy)
{
    return 0;
}

// 0x08098158
u32 Sub_08098158(struct Enemy *enemy)
{
    return 0;
}

// 0x0809815C
bool32 Sub_0809815C(struct Enemy *enemy, struct Sucker *work)
{
    if (work->movingDown == TRUE)
        enemy->speed.y.fixed = HOVER_SPEED;
    else
        enemy->speed.y.fixed = -HOVER_SPEED;
    work->distance += HOVER_SPEED;
    if (Sub_0801C56C(enemy, NULL) == TRUE || work->distance >= HOVER_DISTANCE)
    {
        if (work->movingDown == TRUE)
            work->movingDown = FALSE;
        else
            work->movingDown = TRUE;
        work->distance = 0;
    }
    return TRUE;
}

// 0x080981BC
bool32 Sub_080981BC(struct Enemy *enemy, struct Sucker *work)
{
    if (enemy->param != 0)
        GameFlag_Set(enemy->gs, enemy->param);
    Sub_0801B0B4(enemy->index);
    Sub_0801BE28(enemy);
    Sub_0801B1C4(enemy);
    return FALSE;
}

// 0x080981E8
bool32 Sub_080981E8(struct Enemy *enemy, struct Sucker *work)
{
    struct Player *player = Sub_08011720(enemy->gs);
    struct MapRect rect;
    struct EnemyVec playerSpeed;
    union EnemyCoord speed;
    s32 i;

    Sub_0802E57C(enemy->gs, &rect);
    if (rect.right < enemy->body.left - 90)
        i = 3;
    else if (rect.right < enemy->body.left - 70)
        i = 2;
    else if (rect.right < enemy->body.left - 40)
        i = 1;
    else
        i = 0;

    Sub_0802FBC8(enemy->gs, &playerSpeed);
    speed = gUnk_083D2D50[i];
    if (Sub_08017800(player) != 3 && playerSpeed.x.part.pixel < 0)
    {
        s32 pixel = speed.part.pixel;

        pixel -= playerSpeed.x.part.pixel;
        speed.part.pixel = pixel;
    }
    Sub_0803047C(enemy->gs, speed.fixed, 0);
    return TRUE;
}

// 0x08098280
bool32 Sub_08098280(struct Enemy *enemy, struct Sucker *work)
{
    if (!enemy->drillHitting && --work->openTimer == 0)
    {
        work->openTimer = CLOSE_TIME;
        Sub_080983E0(3, work);
        ENEMY_PHASE(enemy) = SUCKER_CLOSE;
    }
    return TRUE;
}

// 0x080982C0
bool32 Sub_080982C0(struct Enemy *enemy, struct Sucker *work)
{
    s32 i;

    work->openTimer--;
    if (work->openTimer == 0)
    {
        work->cornerAnim = 1;
        for (i = 0; i < SUCKER_CORNER_COUNT; i++)
            SpriteAnim_Start(work->corners[i], 0, 0);
        work->cornersHidden = FALSE;
        work->openTimer = RECOVER_TIME;
        if (work->anim != ANIM_DRILLED)
            Sub_080983E0(4, work);
        ENEMY_PHASE(enemy) = SUCKER_RECOVER;
        Sub_08029E54(SOUND_CLOSE);
    }
    return TRUE;
}

// 0x08098348
bool32 Sub_08098348(struct Enemy *enemy, struct Sucker *work)
{
    s32 i;

    if (--work->openTimer == 0)
    {
        work->cornerAnim = 0;
        for (i = 0; i < SUCKER_CORNER_COUNT; i++)
            SpriteAnim_Start(work->corners[i], 0, 0);
        work->isOpen = FALSE;
        Sub_080983E0(0, work);
        ENEMY_PHASE(enemy) = SUCKER_HOVER;
    }
    return TRUE;
}

// 0x080983A8
bool32 Sub_080983A8(struct Enemy *enemy, struct Sucker *work)
{
    work->anim = 0;
    if (--work->bumpTimer == 0)
    {
        Sub_080983E0(0, work);
        ENEMY_PHASE(enemy) = SUCKER_HOVER;
    }
    return TRUE;
}

// 0x080983DC
bool32 Sub_080983DC(struct Enemy *enemy, struct Sucker *work)
{
    return TRUE;
}

// 0x080983E0
bool32 Sub_080983E0(u32 anim, struct Sucker *work)
{
    if (anim == work->anim)
        return FALSE;
    SpriteAnim_Start(work->sprite, 0, 0);
    work->anim = anim;
    return TRUE;
}

// 0x08098408
void Sub_08098408(struct Enemy *enemy)
{
    struct MapRect player;

    Sub_0802E57C(enemy->gs, &player);
    Sub_080750A0(enemy->gs, 3);
}

// 0x08098428
void Sub_08098428(struct Enemy *enemy)
{
    struct Sucker *work = ENEMY_WORK(enemy, Sucker);

    if (work->anim == ANIM_DRILLED)
        Sub_0801B09C(work->sprite, 1);
    Sub_08097CE8(enemy);
}
