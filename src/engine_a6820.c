#include "engine_a6820.h"

#define SOUND_CLING             0x93

#define KEYS_MASH               0x3F3                   // all but Start and Select

#define CLING_FRAMES            10
#define CLING_TIME              420
#define CLING_TIME_LOOSE        300
#define CLING_TIME_LOOSER       150
#define CLING_TIME_BLINK        75
#define CLING_MASH_TIME         31

#define DIAGONAL(speed)         (((speed) << 8) / 362)  // divided by sqrt(2)

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern u16 Sub_080119F8(struct GameState *gs);                          // Pressed keys
extern u32 Sub_080149A8(struct GameState *gs, const struct MapRect *rect, s16 *dx, s16 *dy);
extern void Sub_08017C24(struct GameState *gs, u32 mode);

// 0x080A6820
void Sub_080A6820(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct ClingShot *shot = ENEMY_WORK(enemy, ClingShot);
    s32 speed;

    shot->sprite = Sub_0801AF20(enemy, 2);
    if (shot->sprite == NULL)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    shot->sprite->oam.bits.size = 0;
    Sprite_UpdateCenter(shot->sprite);
    shot->sprite->priority = 0x78;
    ENEMY_PHASE(enemy) = CLING_PHASE_FLY;
    enemy->direction = spawn->param;
    speed = spawn->param >> 8;
    shot->x = enemy->pos.x << 6;
    shot->y = enemy->pos.y << 6;
    switch (enemy->direction)
    {
    case 2:
        shot->speedX = -speed;
        shot->speedY = 0;
        break;
    case 3:
        shot->speedX = speed;
        shot->speedY = 0;
        break;
    case 0:
        shot->speedY = -speed;
        shot->speedX = 0;
        break;
    case 1:
        shot->speedY = speed;
        shot->speedX = 0;
        break;
    case 4:
        shot->speedX = shot->speedY = -DIAGONAL(speed);
        break;
    case 7:
        shot->speedX = shot->speedY = DIAGONAL(speed);
        break;
    case 6:
        shot->speedY = DIAGONAL(speed);
        shot->speedX = -shot->speedY;
        break;
    case 5:
        shot->speedX = DIAGONAL(speed);
        shot->speedY = -shot->speedX;
        break;
    }
    Sub_08012C08(&enemy->body, &enemy->pos, 3, 3);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 3, 3);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 3, 3);
    ENEMY_ANIM(enemy) = CLING_ANIM_FLY;
    SpriteAnim_Start(shot->sprite, 0, 0);
    SpriteAnim_ApplyFrame(shot->sprite, gUnk_083FFBDC[ENEMY_ANIM(enemy)]);
}

// 0x080A6964
void Sub_080A6964(struct Enemy *enemy)
{
    if (ENEMY_PHASE(enemy) <= CLING_PHASE_ATTACH)
    {
        struct ClingShot *shot = ENEMY_WORK(enemy, ClingShot);

        gUnk_083FEB08[ENEMY_PHASE(enemy)](enemy, shot);
        if (shot->sprite != NULL)
        {
            SpriteAnim_Update(shot->sprite, gUnk_083FFBDC[ENEMY_ANIM(enemy)]);
            Sub_080A6F4C(enemy, shot->sprite);
        }
    }
    else
    {
        Sub_0801B1C4(enemy);
    }
}

// 0x080A69BC
void Sub_080A69BC(struct Enemy *enemy)
{
    if (ENEMY_PHASE(enemy) != CLING_PHASE_GONE)
    {
        struct Clinger *clinger = ENEMY_WORK(enemy, Clinger);

        Sub_080A6CE8(enemy, clinger);
        SpriteAnim_Update(clinger->sprite, gUnk_083FFBDC[ENEMY_ANIM(enemy)]);
        Sub_080A6F4C(enemy, clinger->sprite);
    }
    else
    {
        Sub_0801B1C4(enemy);
    }
}

// 0x080A6A00
void Sub_080A6A00(struct Enemy *enemy)
{
    struct ClingShot *shot = ENEMY_WORK(enemy, ClingShot);

    if (shot->sprite != NULL)
        Sub_0801B064(shot->sprite);
}

// 0x080A6A10
u32 Sub_080A6A10(struct Enemy *enemy, struct EnemyHit *hit)
{
    if (ENEMY_PHASE(enemy) == CLING_PHASE_FLY)
    {
        Sub_08029E54(SOUND_CLING);
        Sub_080A6EAC(enemy);
        ENEMY_PHASE(enemy) = CLING_PHASE_ATTACH;
    }
    return 0;
}

// 0x080A6A38
u32 Sub_080A6A38(struct Enemy *enemy, struct DrillHit *hit)
{
    if (ENEMY_PHASE(enemy) == CLING_PHASE_FLY)
    {
        Sub_080A6EAC(enemy);
        ENEMY_PHASE(enemy) = CLING_PHASE_ATTACH;
    }
    return 0;
}

// 0x080A6A58
void Sub_080A6A58(struct Enemy *enemy)
{
    if (ENEMY_PHASE(enemy) != CLING_PHASE_GONE)
    {
        struct ClingShot *shot = ENEMY_WORK(enemy, ClingShot);

        shot->savedPriority = shot->sprite->priority;
        Sub_0801BF48(&shot->savedAnim, shot->sprite);
        Sub_0801B064(shot->sprite);
    }
}

// 0x080A6A84
void Sub_080A6A84(struct Enemy *enemy)
{
    if (ENEMY_PHASE(enemy) != CLING_PHASE_GONE)
    {
        struct ClingShot *shot = ENEMY_WORK(enemy, ClingShot);

        shot->sprite = Sub_0801AF20(enemy, 2);
        if (ENEMY_PHASE(enemy) == CLING_PHASE_FLY)
        {
            shot->sprite->oam.bits.size = 0;
            Sprite_UpdateCenter(shot->sprite);
        }
        shot->sprite->priority = shot->savedPriority;
        Sub_0801BF58(&shot->savedAnim, shot->sprite);
        SpriteAnim_ApplyFrame(shot->sprite, gUnk_083FFBDC[ENEMY_ANIM(enemy)]);
        Sub_080A6F4C(enemy, shot->sprite);
    }
}

// 0x080A6AF0
void Sub_080A6AF0(struct Enemy *enemy)
{
    struct Clinger *clinger = ENEMY_WORK(enemy, Clinger);
    s16 x;
    s16 y;

    Sub_0801174C(enemy->gs, &x, &y);
    clinger->x = y;
}

// 0x080A6B14
void Sub_080A6B14(struct Enemy *enemy)
{
    struct Clinger *clinger = ENEMY_WORK(enemy, Clinger);

    Sub_0801BF48(&clinger->savedAnim, clinger->sprite);
    Sub_0801B064(clinger->sprite);
}

// 0x080A6B2C
void Sub_080A6B2C(struct Enemy *enemy)
{
    Sub_080A6E54(enemy);
}

// 0x080A6B38
void Sub_080A6B38(struct Enemy *enemy, struct ClingShot *shot)
{
    s16 dx;
    s16 dy;

    shot->x += shot->speedX;
    shot->y += shot->speedY;
    dx = (shot->x >> 6) - enemy->pos.x;
    dy = (shot->y >> 6) - enemy->pos.y;
    if (Sub_080149A8(enemy->gs, &enemy->body, &dx, &dy) == 0)
    {
        enemy->pos.x += dx;
        enemy->pos.y += dy;
        Sub_08012C08(&enemy->hitRect, &enemy->pos, 3, 3);
        enemy->drillRect = enemy->body = enemy->hitRect;
        if (Sub_0801B5E0(enemy) == TRUE)
            return;
    }
    shot->sprite->hidden = TRUE;
    ENEMY_PHASE(enemy) = CLING_PHASE_GONE;
}

// 0x080A6BC4
void Sub_080A6BC4(struct Enemy *enemy, struct ClingShot *shot)
{
    s16 x;
    s16 y;

    Sub_0801174C(enemy->gs, &x, &y);
    if (ENEMY_TIMER(enemy) < CLING_FRAMES)
    {
        shot->x -= shot->speedX;
        shot->y -= shot->speedY;
        enemy->pos.x = (shot->x >> 6) + x;
        enemy->pos.y = (shot->y >> 6) + y;
        ENEMY_TIMER(enemy)++;
    }
    else
    {
        enemy->pos.x = x;
        enemy->pos.y = y;
        if (shot->sprite->anim.event == TRUE)
            Sub_080A6D88(enemy, shot);
    }
}

// 0x080A6C30
void Sub_080A6C30(struct Enemy *enemy, struct Clinger *clinger)
{
    s16 x;
    s16 y;
    s16 diff;

    Sub_0801174C(enemy->gs, &x, &y);
    enemy->pos.x = clinger->x;
    enemy->pos.y = clinger->y;
    diff = x - clinger->x;
    if (diff > 1)
        enemy->pos.x = clinger->x = x - 1;
    if (diff < -1)
        enemy->pos.x = clinger->x = x + 1;
    diff = y - clinger->y;
    if (diff > 1)
        enemy->pos.y = clinger->y = y - 1;
    if (diff < -1)
        enemy->pos.y = clinger->y = y + 1;
    clinger->x = x;
    clinger->y = y;
    if (Sub_080118A8(enemy->gs) == TRUE)
    {
        ENEMY_ANIM_STEP(enemy) += 30;
    }
    else if (ENEMY_ANIM_STEP(enemy) != 0)
    {
        s32 angle = ENEMY_ANIM_STEP(enemy) + 30;

        if (angle > 0x7F)
            angle = 0;
        ENEMY_ANIM_STEP(enemy) = angle;
    }
    clinger->sprite->offsetY = Sin(ENEMY_ANIM_STEP(enemy), 20) >> 4;
}

// 0x080A6CE8
void Sub_080A6CE8(struct Enemy *enemy, struct Clinger *clinger)
{
    u16 keys;

    Sub_080A6C30(enemy, clinger);
    clinger->timer--;
    keys = Sub_080119F8(enemy->gs);
    if (keys != 0)
    {
        if (!(keys & ~KEYS_MASH) && !(clinger->lastKeys & keys))
            clinger->timer -= CLING_MASH_TIME;
        clinger->lastKeys = keys;
    }
    if (clinger->timer <= CLING_TIME_BLINK)
    {
        clinger->sprite->hidden ^= 1;
    }
    else if (clinger->timer <= CLING_TIME_LOOSER)
    {
        ENEMY_ANIM(enemy) = CLING_ANIM_LOOSER;
        SpriteAnim_Start(clinger->sprite, 0, 0);
    }
    else if (clinger->timer <= CLING_TIME_LOOSE)
    {
        ENEMY_ANIM(enemy) = CLING_ANIM_LOOSE;
        SpriteAnim_Start(clinger->sprite, 0, 0);
    }
    if (clinger->timer <= 0)
    {
        Sub_08017C24(enemy->gs, 0);
        ENEMY_PHASE(enemy) = CLING_PHASE_GONE;
    }
}

// 0x080A6D88
void Sub_080A6D88(struct Enemy *enemy, struct ClingShot *shot)
{
    s32 pos = 0;
    struct Enemy *other = Sub_0801BC0C(&pos, ENEMY_TYPE_CLINGER);
    struct Clinger *clinger;

    if (other == NULL)
    {
        other = Sub_0801B358(&gUnk_0823203C, enemy->gs, ENEMY_TYPE_CLINGER, 0, enemy->pos.x, enemy->pos.y, 0);
        if (other == NULL)
            goto end;
        clinger = ENEMY_WORK(other, Clinger);
        clinger->sprite = shot->sprite;
        shot->sprite = NULL;
        clinger->lastKeys = Sub_080119F8(enemy->gs);
        other->body = enemy->body;
        other->hitRect = enemy->hitRect;
        other->pos = enemy->pos;
        other->type = enemy->type;
    }
    else
    {
        Sub_0801B064(shot->sprite);
        shot->sprite = NULL;
        clinger = ENEMY_WORK(other, Clinger);
    }
    ENEMY_PHASE(other) = CLING_PHASE_STUCK;
    ENEMY_ANIM(other) = CLING_ANIM_STUCK;
    SpriteAnim_Start(clinger->sprite, 0, 0);
    clinger->timer = CLING_TIME;
    clinger->sprite->hidden = FALSE;
    clinger->sprite->priority = 0x7A;
    Sub_08017C24(enemy->gs, 3);
end:
    ENEMY_PHASE(enemy) = CLING_PHASE_GONE;
}

// 0x080A6E54
void Sub_080A6E54(struct Enemy *enemy)
{
    s32 pos = 0;
    struct Enemy *other = Sub_0801BC0C(&pos, ENEMY_TYPE_CLINGER);

    if (other != NULL)
    {
        struct Clinger *clinger = ENEMY_WORK(other, Clinger);

        clinger->sprite = Sub_0801AF20(enemy, 2);
        clinger->sprite->priority = 0x7A;
        Sprite_UpdateCenter(clinger->sprite);
        SpriteAnim_Start(clinger->sprite, 0, 0);
        SpriteAnim_ApplyFrame(clinger->sprite, gUnk_083FFBDC[ENEMY_ANIM(enemy)]);
    }
}

// 0x080A6EAC
void Sub_080A6EAC(struct Enemy *enemy)
{
    struct ClingShot *shot = ENEMY_WORK(enemy, ClingShot);
    s16 x;
    s16 y;

    Sub_0801174C(enemy->gs, &x, &y);
    shot->x = (enemy->pos.x - x) << 6;
    shot->y = (enemy->pos.y - y) << 6;
    shot->speedX = shot->x / CLING_FRAMES;
    shot->speedY = shot->y / CLING_FRAMES;
    shot->sprite->oam.bits.size = 2;
    Sprite_UpdateCenter(shot->sprite);
    shot->sprite->priority = 0x79;
    ENEMY_PHASE(enemy) = CLING_PHASE_ATTACH;
    ENEMY_ANIM(enemy) = CLING_ANIM_ATTACH;
    SpriteAnim_Start(shot->sprite, 0, 0);
    SpriteAnim_Update(shot->sprite, gUnk_083FFBDC[ENEMY_ANIM(enemy)]);
    ENEMY_TIMER(enemy) = 0;
}

// 0x080A6F4C
void Sub_080A6F4C(struct Enemy *enemy, struct SpriteObj *sprite)
{
    sprite->x = enemy->pos.x;
    sprite->y = enemy->pos.y;
}

// 0x080A6F58
void Sub_080A6F58(struct Task *task, struct Enemy *enemy)
{
    struct Clinger *clinger = ENEMY_WORK(enemy, Clinger);

    if (!GameState_AreTasksStopped(enemy->gs))
    {
        Sub_080A6C30(enemy, clinger);
        Sub_080A6F4C(enemy, clinger->sprite);
    }
    else
    {
        Task_Destroy(task);
    }
}

// 0x080A6F8C
void Sub_080A6F8C(struct GameState *gs)
{
    s32 pos = 0;
    struct Enemy *clinger = Sub_0801BC0C(&pos, ENEMY_TYPE_CLINGER);

    if (clinger != NULL)
        Task_Create((TaskFunc)Sub_080A6F58, clinger, 0x5806);
}

// 0x080A6FBC
struct Enemy *Sub_080A6FBC(s32 paletteNum)
{
    s32 pos = 0;
    struct Enemy *clinger = Sub_0801BC0C(&pos, ENEMY_TYPE_CLINGER);

    if (clinger != NULL)
        ENEMY_WORK(clinger, Clinger)->sprite->oam.bits.paletteNum = paletteNum;
    return clinger;
}

// 0x080A6FF0
void Sub_080A6FF0(void)
{
    s32 pos = 0;
    struct Enemy *clinger = Sub_0801BC0C(&pos, ENEMY_TYPE_CLINGER);

    if (clinger != NULL)
        ENEMY_WORK(clinger, Clinger)->sprite->hidden = TRUE;
}
