#include "engine_85eec.h"

#define GAME_FLAG_ROOM_BASE     0x6C
#define GAME_FLAG_LIFT_ROOM     0x6B
#define SOUND_THROWER_ALARM     0xCC
#define SOUND_THROWER_OPEN      0x107
#define SOUND_THROWER_CLEAR     0x128

extern bool32 GameFlag_Get(struct GameState *gs, s32 flag);
extern void GameFlag_Set(struct GameState *gs, s32 flag);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_08043A70(struct Enemy *enemy, const struct EnemySpawn *spawn);
extern bool32 Sub_08048B48(struct GameState *gs, struct SpriteObj *sprite, u8 halfWidth, u8 halfHeight);
extern void Sub_08073284(struct GameState *gs);

// x of a 16-pixel column beside the lift
static inline s32 ColumnX(struct Enemy *lift, s32 column, s32 offset)
{
    return lift->spawnPos.x + (column * 16 - offset);
}

// 0x080862E0
u32 Sub_080862E0(struct BombThrower *thrower)
{
    s32 kinds[3];
    struct MapRect view;
    s32 y;
    s32 spawned;
    s32 alive;
    s32 kind;
    s32 x;
    s32 hits;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++)
        kinds[i] = 0xFFFF;
    Sub_0800E014(thrower->gs, &view);
    y = view.top - 0x20;
    spawned = 0;
    alive = 0;
    for (j = 0; j < 4; j++)
    {
        if (!Sub_080865BC(thrower->bombs[j]))
        {
            kinds[j] = (u8)thrower->bombs[j]->param;
            alive++;
        }
    }
    if (alive <= 2)
    {
        for (kind = 0, i = 0; i < 3; kind++, i++)
        {
            for (j = 0; j < 3; j++)
            {
                if (kinds[j] == kind)
                    break;
            }
            if (j != 3)
                break;
        }
        do
        {
            x = ColumnX(thrower->lift, Mod(Random(), 9), 0x40);
            hits = 0;
            for (j = 0; j < 4; j++)
            {
                if (!Sub_080865BC(thrower->bombs[j])
                    && (thrower->bombs[j]->spawnPos.x == x || thrower->bombs[j]->spawnPos.x + 16 == x
                        || thrower->bombs[j]->spawnPos.x - 16 == x))
                {
                    hits++;
                    break;
                }
            }
        } while (hits != 0);
        for (j = 0; j < 4; j++)
        {
            if (Sub_080865BC(thrower->bombs[j]) == TRUE)
            {
                thrower->bombs[j] = Sub_0801B2C4(thrower->lift, ENEMY_TYPE_BOMB, (u16)kind, x, y);
                spawned++;
                break;
            }
        }
    }
    if (spawned > 0)
        return 3;
    return THROWER_STATE_KEEP;
}

// 0x08086424
u32 Sub_08086424(struct BombThrower *thrower)
{
    if (thrower->shot <= 1)
    {
        if (++thrower->timer > 30)
            return 1;
    }
    else if (thrower->shot == 2)
    {
        if (++thrower->timer > 200)
        {
            thrower->shot++;
            return 1;
        }
    }
    else
    {
        if (++thrower->timer > thrower->delay)
        {
            if (thrower->hits <= 9)
                return 1;
            return 2;
        }
    }
    return THROWER_STATE_KEEP;
}

// 0x0808647C
u32 Sub_0808647C(struct BombThrower *thrower)
{
    struct Enemy *socket;
    s32 pos;
    s32 i;

    switch (thrower->step)
    {
    case 0:
        for (i = 0; i < BOMB_SLOT_COUNT; i++)
        {
            bool32 alive = Sub_0808659C(thrower->bombs[i]);

            if (alive == TRUE && !ENEMY_WORK(thrower->bombs[i], Bomb)->held)
                ENEMY_WORK(thrower->bombs[i], Bomb)->hit = alive;
        }
        thrower->finished = TRUE;
        thrower->step++;
        break;
    case 1:
        if (++thrower->timer > 45)
            thrower->step++;
        break;
    case 2:
        Sub_08029E54(SOUND_THROWER_CLEAR);
        GameFlag_Set(thrower->gs, GAME_FLAG_LIFT_ROOM);
        pos = 0;
        socket = Sub_0801BC0C(&pos, 0xA6);
        ENEMY_WORK(socket, LiftSocket)->unlockRequest = TRUE;
        return THROWER_STATE_REMOVE;
    }
    return THROWER_STATE_KEEP;
}

// 0x08086510
u32 Sub_08086510(struct BombThrower *thrower)
{
    thrower->ending = TRUE;
    switch (thrower->step)
    {
    case 0:
        if (++thrower->timer > 40)
        {
            thrower->timer = 0;
            thrower->step++;
        }
        break;
    case 1:
        GameState_InitLockFlags(thrower->gs, 0x39);
        Sub_0802140C(thrower->gs, 0x4D);
        Sub_08029E54(SOUND_THROWER_OPEN);
        thrower->step++;
        break;
    case 2:
        if (++thrower->timer > 30)
        {
            Sub_08073284(thrower->gs);
            thrower->timer = 0;
            thrower->step++;
        }
        break;
    }
    return THROWER_STATE_KEEP;
}

// 0x08086584
void Sub_08086584(struct Task *task, struct BombThrower *thrower)
{
    Free(thrower);
    Task_Destroy(task);
}

// 0x0808659C
bool32 Sub_0808659C(struct Enemy *enemy)
{
    if (enemy == NULL || enemy->gs == NULL || enemy->typeId != ENEMY_TYPE_BOMB)
        return FALSE;
    return TRUE;
}

// 0x080865BC
bool32 Sub_080865BC(struct Enemy *enemy)
{
    if (!Sub_0808659C(enemy) || ENEMY_WORK(enemy, Bomb)->held == 1)
        return TRUE;
    return FALSE;
}

// 0x080865E0
s32 Sub_080865E0(struct BombThrower *thrower)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < BOMB_SLOT_COUNT; i++)
    {
        if (Sub_0808659C(thrower->bombs[i]) && ENEMY_WORK(thrower->bombs[i], Bomb)->held == 1)
        {
            count++;
            thrower->bombs[i] = NULL;
            thrower->lastSlot = i;
        }
    }
    thrower->hits += count;
    if (count > 0)
    {
        thrower->delay -= count * 15;
        if (thrower->delay < 0)
            thrower->delay = 0;
    }
    return thrower->hits;
}

// 0x0808663C
void Sub_0808663C(struct BombThrower *thrower, u32 phase)
{
    thrower->phase = phase;
    thrower->timer = 0;
    thrower->step = 0;
}

// 0x08086648
bool32 Sub_08086648(struct Entity *entity, void *data)
{
    struct SmokeFx *fx = data;

    fx->sprite = Sub_08086760(entity);
    if (fx->sprite == NULL)
        return FALSE;
    fx->delay = entity->paletteNum;
    fx->flags = entity->paletteNum;
    Sub_08012BAC(&fx->origin, entity->x, entity->y);
    fx->angle = Random();
    return TRUE;
}

// 0x08086680
void Sub_08086680(struct Entity *entity, void *data)
{
    struct SmokeFx *fx = data;

    if (fx->delay > 0)
    {
        fx->delay--;
        return;
    }
    fx->sprite->hidden ^= 1;
    if (fx->sprite->anim.event == 1)
    {
        Sub_0807E4B4(entity);
        return;
    }
    if (fx->flags & 1)
        entity->x = fx->origin.x + Sin(fx->angle, 3);
    else
        entity->x = fx->origin.x - Sin(fx->angle, 3);
    fx->angle += 8;
    entity->y--;
    SpriteAnim_Update(fx->sprite, gUnk_0839EC4C);
    Sub_0807EA14(entity, fx->sprite);
}

// 0x08086708
void Sub_08086708(struct Entity *entity, void *data)
{
    struct SmokeFx *fx = data;

    fx->hidden = fx->sprite->hidden;
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    CLEAR_SPRITE(fx->sprite);
}

// 0x08086728
void Sub_08086728(struct Entity *entity, void *data)
{
    struct SmokeFx *fx = data;

    fx->sprite = Sub_08086760(entity);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    fx->sprite->hidden = fx->hidden;
    SpriteAnim_ApplyFrame(fx->sprite, gUnk_0839EC4C);
}

// 0x08086754
void Sub_08086754(struct Entity *entity, void *data)
{
    struct SmokeFx *fx = data;

    CLEAR_SPRITE(fx->sprite);
}

// 0x08086760
struct SpriteObj *Sub_08086760(struct Entity *entity)
{
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_0839EC68, entity->x, entity->y, 0x32);

    if (sprite == NULL)
        return NULL;
    sprite->useCamera = TRUE;
    sprite->hidden = TRUE;
    SET_TILE(sprite, 0xCC);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

// 0x080867A4
bool32 Sub_080867A4(struct Entity *entity, void *data)
{
    struct DebrisFx *fx = data;
    s32 kind;
    s32 i;

    fx->sprite = Sub_080868C8(entity);
    if (fx->sprite == NULL)
        return FALSE;
    // paletteNum is kind << 16 | index
    kind = (s32)entity->paletteNum >> 16;
    i = 0xFFFF;
    i = Mod(entity->paletteNum & i, 6);
    fx->speed.x.fixed = gUnk_0839ECF8[kind][i].x.fixed;
    fx->speed.y.fixed = gUnk_0839ECF8[kind][i].y.fixed;
    fx->pos.x.part.pixel = entity->x;
    fx->pos.y.part.pixel = entity->y;
    Sub_08012BAC(&fx->origin, entity->x, entity->y);
    return TRUE;
}

// 0x08086808
void Sub_08086808(struct Entity *entity, void *data)
{
    struct DebrisFx *fx = data;

    fx->pos.x.fixed += fx->speed.x.fixed;
    fx->pos.y.fixed += fx->speed.y.fixed;
    fx->speed.y.fixed += 0xA000;
    entity->x = fx->pos.x.part.pixel;
    entity->y = fx->pos.y.part.pixel;
    if (entity->y > fx->origin.y)
    {
        Sub_0807E4B4(entity);
        return;
    }
    Sub_08048B48(Sub_0807E630(entity), fx->sprite, 8, 8);
    Sub_0807EA14(entity, fx->sprite);
    SpriteAnim_Update(fx->sprite, gUnk_0839DE08);
}

// 0x0808686C
void Sub_0808686C(struct Entity *entity, void *data)
{
    struct DebrisFx *fx = data;

    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    CLEAR_SPRITE(fx->sprite);
}

// 0x08086884
void Sub_08086884(struct Entity *entity, void *data)
{
    struct DebrisFx *fx = data;

    fx->sprite = Sub_080868C8(entity);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnim_ApplyFrame(fx->sprite, gUnk_0839DE08);
    Sub_08048B48(Sub_0807E630(entity), fx->sprite, 8, 8);
}

// 0x080868BC
void Sub_080868BC(struct Entity *entity, void *data)
{
    struct DebrisFx *fx = data;

    CLEAR_SPRITE(fx->sprite);
}

// 0x080868C8
struct SpriteObj *Sub_080868C8(struct Entity *entity)
{
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_0839EC94, entity->x, entity->y, 0x32);

    if (sprite == NULL)
        return NULL;
    sprite->oam.bits.paletteNum = Sub_08012810(0xA6);
    sprite->useCamera = TRUE;
    sprite->hidden = TRUE;
    SET_TILE(sprite, *(u16 *)Sub_0807E620(entity));
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}
