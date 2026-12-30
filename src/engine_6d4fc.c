#include "engine_6d4fc.h"

#define SPRITE_TILES_FIRST  48
#define SPRITE_TILES_COUNT  64

#define ITEM_GRAVITY_X      0x435E
#define ITEM_GRAVITY_Y      0x50D7

#define VEHICLE_PRIORITY    0x83

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void *memset(void *dst, int value, unsigned long size);
extern struct Player *Sub_08011720(struct GameState *gs);
extern void Sub_08011824(struct Player *player, struct FixedVec *out);
extern void Sub_08011834(struct Player *player, struct MapOffset *out);
extern void Sub_08011998(struct Player *player, u32 direction);
extern struct SpriteObj *Sub_0801F030(s32 type, s16 x, s16 y);
extern void Sub_0801F0C8(struct SpriteObj *sprite);
extern void Sub_0801F0E4(struct SpriteObj *sprite, s32 type, bool32 applyOnly);
extern s32 Sub_08020DB0(struct GameState *gs);
extern void Sub_08020E54(s32 paletteId);
extern u8 Sub_080213C8(struct Player *player);
extern void Sub_080213F4(struct Player *player, s32 anim);
extern u32 Sub_0802E938(struct Player *player, struct FixedVec *delta, const struct FixedVec *pos, const struct MapRect *body);
extern void Sub_0802F86C(struct Player *player, const struct FixedVec *pos, struct MapRect *out);
extern void Sub_08030114(struct Player *player, const struct MapOffset *pos);
extern void Sub_08030274(struct Player *player, const struct FixedVec *delta);
extern struct Entity *Sub_0807E46C(const struct EntityTemplate *tpl, s32 x, s32 y, u32 param, void *arg); // Create
extern void Sub_0807E4B4(struct Entity *entity);                                    // Destroy
extern bool32 Sub_0807E508(void);                                                   // Free an old entity
extern s32 Sub_0807E628(struct Entity *entity);                                     // Read the creation argument
extern void *Sub_0807E634(struct Entity *entity);                                   // Get data
extern void Sub_0807E98C(struct SpriteObj *sprite);                                 // Free sprite and its tiles
extern void Sub_0807EA14(struct Entity *entity, struct SpriteObj *sprite);          // Copy position to sprite
extern void Sub_0807EAA0(struct SpriteObj *sprite);
extern void Sub_080D9154(struct Player *player);

// ---------------------------------------------------------------- Actions

// 0x0806D4FC
void Sub_0806D4FC(struct Player *player)
{
    memset(&player->action, 0, sizeof(struct PlayerAction));
}

// 0x0806D510
void Sub_0806D510(struct Player *player)
{
    if (player->action.id != 0 && Sub_0806D620(player) == TRUE)
    {
        player->action.status = PLAYER_ACTION_DONE;
        if (Sub_0806DEAC(player) != NULL)
        {
            Sub_0806DE98(player);
            Sub_0806DEB8(player);
        }
    }
}

// 0x0806D550
bool32 Sub_0806D550(struct Player *player, s32 id, const void *args)
{
    if (player->action.status == PLAYER_ACTION_IDLE)
    {
        player->action.id = id;
        player->action.status = PLAYER_ACTION_RUNNING;
        player->action.step = 0;
        if (gUnk_0833DE70[id].start != NULL)
            gUnk_0833DE70[id].start(player, args);
        return TRUE;
    }
    return FALSE;
}

// 0x0806D59C
bool32 Sub_0806D59C(struct GameState *gs, s32 id, const void *args)
{
    return Sub_0806D550(Sub_08011720(gs), id, args);
}

// 0x0806D5B4
bool32 Sub_0806D5B4(struct Player *player)
{
    if (player->action.status == PLAYER_ACTION_DONE)
        return TRUE;
    return FALSE;
}

// 0x0806D5CC
bool32 Sub_0806D5CC(struct Player *player)
{
    if (Sub_0806D5B4(player) == TRUE)
    {
        player->action.id = 0;
        player->action.status = PLAYER_ACTION_IDLE;
        return TRUE;
    }
    return FALSE;
}

// 0x0806D5F8
bool32 Sub_0806D5F8(struct GameState *gs)
{
    return Sub_0806D5CC(Sub_08011720(gs));
}

// 0x0806D608
void Sub_0806D608(struct Player *player)
{
    player->action.id = 0;
    player->action.status = PLAYER_ACTION_IDLE;
}

// 0x0806D620
bool32 Sub_0806D620(struct Player *player)
{
    const PlayerActionStep *steps;
    s32 result;

    if (player->action.status == PLAYER_ACTION_RUNNING)
    {
        do
        {
            steps = gUnk_0833DE70[player->action.id].steps;
            if (steps == NULL)
                return TRUE;
            result = steps[player->action.step](player);
            if (result == ACTION_STEP_DONE)
                return TRUE;
        } while (result == ACTION_STEP_AGAIN);
    }
    return FALSE;
}

// 0x0806D670
s32 Sub_0806D670(struct Player *player)
{
    return ACTION_STEP_DONE;
}

// 0x0806D674
void Sub_0806D674(struct Player *player, const struct ActionShowArgs *args)
{
    player->action.args.show = *args;
}

// 0x0806D688
s32 Sub_0806D688(struct Player *player)
{
    struct MapOffset pos;
    struct ActionShow *work = Sub_0806DE80(player, sizeof(struct ActionShow));
    s16 x = player->action.args.show.x;

    work->type = player->action.args.show.type;
    work->sprite = Sub_0801F030(work->type, x, x);
    work->sprite->useCamera = 1;
    work->sprite->priority = 0x82;
    Sub_08011834(player, &pos);
    if (pos.x < work->sprite->x)
        work->side++;
    if (work->side == 0)
        Sub_080213F4(player, 0x42);
    else
        Sub_080213F4(player, 0x43);
    player->action.step++;
    return ACTION_STEP_AGAIN;
}

// 0x0806D70C
s32 Sub_0806D70C(struct Player *player)
{
    struct MapOffset pos;
    struct ActionShow *work = Sub_0806DEAC(player);
    s32 frame = player->sprites[0]->anim.index;

    Sub_08011834(player, &pos);
    if (work->side == 0)
        pos.x -= gUnk_0833DD98[frame].x;
    else
        pos.x += gUnk_0833DD98[frame].x;
    pos.y += gUnk_0833DD98[frame].y;
    work->sprite->x = pos.x;
    work->sprite->y = pos.y;
    Sub_0801F0E4(work->sprite, work->type, FALSE);
    if (frame > 2 && work->held == 1)
        player->action.step++;
    work->held = 1;
    return ACTION_STEP_WAIT;
}

// 0x0806D7A4
s32 Sub_0806D7A4(struct Player *player)
{
    struct ActionShow *work = Sub_0806DEAC(player);

    work->held = 0;
    work->speed.x.fixed = ITEM_GRAVITY_X;
    work->speed.y.fixed = ITEM_GRAVITY_Y;
    if (work->side == 1)
        work->speed.x.fixed = -work->speed.x.fixed;
    work->offset.x.fixed -= work->speed.x.fixed;
    work->offset.y.fixed = -6 << 16;
    player->action.step++;
    return ACTION_STEP_AGAIN;
}

// 0x0806D7F0
s32 Sub_0806D7F0(struct Player *player)
{
    struct ActionShow *work = Sub_0806DEAC(player);

    work->offset.x.fixed += work->speed.x.fixed;
    work->offset.y.fixed += work->speed.y.fixed;
    work->sprite->offsetX = work->offset.x.part.pixel;
    work->sprite->y += work->offset.y.part.pixel;
    Sub_0801F0E4(work->sprite, work->type, FALSE);
    if (++work->timer > 40)
    {
        work->held = 0;
        work->timer = 0;
        player->action.step++;
    }
    return ACTION_STEP_WAIT;
}

// 0x0806D848
s32 Sub_0806D848(struct Player *player)
{
    struct ActionShow *work = Sub_0806DEAC(player);

    work->sprite->hidden = 1;
    if (Sub_080213C8(player) == 1)
    {
        Sub_0801F0C8(work->sprite);
        return ACTION_STEP_DONE;
    }
    return ACTION_STEP_WAIT;
}

// 0x0806D878
void Sub_0806D878(struct Player *player)
{
    player->action.vehicle = AllocZeroed(sizeof(struct Vehicle));
    Sub_0806D608(player);
}

// 0x0806D898
void Sub_0806D898(struct Player *player, const void *args)
{
    struct Vehicle *vehicle = player->action.vehicle;

    if (vehicle != NULL)
    {
        if (vehicle->parts[0] != NULL)
            Sub_0807E4B4(vehicle->parts[0]);
        if (vehicle->parts[1] != NULL)
            Sub_0807E4B4(vehicle->parts[1]);
        if (vehicle->parts[2] != NULL)
            Sub_0807E4B4(vehicle->parts[2]);
        Free(player->action.vehicle);
        player->action.vehicle = NULL;
        Sub_0806D608(player);
    }
}

// 0x0806D8DC
void Sub_0806D8DC(struct GameState *gs)
{
    struct Player *player = Sub_08011720(gs);

    Sub_0806D898(player, NULL);
    if (Sub_0806DEAC(player) != NULL)
    {
        Sub_0806DE98(player);
        Sub_0806DEB8(player);
    }
    Sub_0806D608(player);
}

// 0x0806D90C
void Sub_0806D90C(struct Player *player, const struct Vec2i *pos)
{
    s16 x = pos->x;
    s16 y = pos->y;
    struct Vehicle *vehicle = player->action.vehicle;

    vehicle->state = 0;
    vehicle->parts[0] = Sub_0807E46C(&gUnk_0833DF0C, x, y, 0, vehicle);
    vehicle->parts[1] = Sub_0807E46C(&gUnk_0833DF0C, x - 12, y + 8, 1, vehicle);
    vehicle->parts[2] = Sub_0807E46C(&gUnk_0833DF0C, x + 12, y + 8, 2, vehicle);
    Sub_0806D608(player);
}

// 0x0806D980
void Sub_0806D980(struct Player *player)
{
    struct Vehicle *vehicle = player->action.vehicle;

    Sub_0807E4B4(vehicle->parts[0]);
    Sub_0807E4B4(vehicle->parts[1]);
    Sub_0807E4B4(vehicle->parts[2]);
    vehicle->parts[0] = NULL;
    vehicle->parts[1] = NULL;
    vehicle->parts[2] = NULL;
    Sub_0806D608(player);
}

// 0x0806D9B4
void Sub_0806D9B4(struct Player *player)
{
    player->action.vehicle->state = 0;
    Sub_0806D608(player);
}

// 0x0806D9CC
void Sub_0806D9CC(struct Player *player, const struct ActionSlideArgs *args)
{
    player->action.args.slide = *args;
}

// 0x0806D9E4
s32 Sub_0806D9E4(struct Player *player)
{
    struct ActionSlideArgs *args = &player->action.args.slide;
    struct ActionSlide *work = Sub_0806DE80(player, sizeof(struct ActionSlide));

    work->direction = args->direction;
    work->speed = args->speed;
    work->maxDistance = args->distance;
    work->anim = args->anim;
    work->accel = gUnk_0833DDD0[work->speed];
    work->maxSpeed = gUnk_0833DDDC[work->speed];
    if (work->direction == 2)
    {
        work->accel = -work->accel;
        work->maxSpeed = -work->maxSpeed;
    }
    Sub_08011998(player, args->direction);
    player->action.step++;
    return ACTION_STEP_AGAIN;
}

// 0x0806DA4C
s32 Sub_0806DA4C(struct Player *player)
{
    struct FixedVec pos;
    struct MapRect body;
    struct ActionSlide *work = Sub_0806DEAC(player);
    u32 blocked;

    work->delta.x.fixed += work->accel;
    if (work->direction == 2)
        work->distance -= work->delta.x.part.pixel;
    else
        work->distance += work->delta.x.part.pixel;
    Sub_08011824(player, &pos);
    Sub_0802F86C(player, &pos, &body);
    blocked = Sub_0802E938(player, &work->delta, &pos, &body) & 1;
    if (blocked)
        work->delta.x.fixed = 0;
    Sub_08030274(player, &work->delta);
    if (work->anim != 0xBD)
        Sub_080213F4(player, work->anim);
    if (blocked || work->distance >= work->maxDistance)
        return ACTION_STEP_DONE;
    if (work->direction == 2)
    {
        if (work->delta.x.fixed <= work->maxSpeed)
            work->delta.x.fixed = 0;
    }
    else
    {
        if (work->delta.x.fixed >= work->maxSpeed)
            work->delta.x.fixed = 0;
    }
    return ACTION_STEP_WAIT;
}

// 0x0806DAF4
s32 Sub_0806DAF4(struct Player *player)
{
    player->action.vehicle->state = 1;
    player->action.step++;
    return ACTION_STEP_WAIT;
}

// 0x0806DB14
s32 Sub_0806DB14(struct Player *player)
{
    if (Sub_0806E11C(player->action.vehicle->parts[0])->anim.event == ANIM_EVENT_END)
    {
        Sub_08029E54(58);
        return ACTION_STEP_DONE;
    }
    return ACTION_STEP_WAIT;
}

// 0x0806DB3C
s32 Sub_0806DB3C(struct Player *player)
{
    player->action.vehicle->state = 2;
    player->action.step++;
    return ACTION_STEP_WAIT;
}

// 0x0806DB5C
s32 Sub_0806DB5C(struct Player *player)
{
    struct SpriteObj *sprite = Sub_0806E11C(player->action.vehicle->parts[0]);

    if ((sprite->anim.index == 6 || sprite->anim.index == 8) && sprite->anim.event != ANIM_EVENT_NONE)
        Sub_08029E54(94);
    if (sprite->anim.event == ANIM_EVENT_END)
        return ACTION_STEP_DONE;
    return ACTION_STEP_WAIT;
}

// 0x0806DB98
s32 Sub_0806DB98(struct Player *player)
{
    Sub_08011834(player, Sub_0806DE80(player, sizeof(struct MapOffset)));
    Sub_080213F4(player, 0x4B);
    player->action.step++;
    return ACTION_STEP_WAIT;
}

// 0x0806DBC8
s32 Sub_0806DBC8(struct Player *player)
{
    struct MapOffset *start = Sub_0806DEAC(player);
    s32 frame = player->sprites[0]->anim.index;
    struct MapOffset pos;

    if (frame == 3 && player->sprites[0]->anim.event != ANIM_EVENT_NONE)
        Sub_08029E54(34);
    if (frame > 10)
    {
        player->action.vehicle->state = 3;
        player->action.step++;
    }
    pos = *start;
    pos.x += gUnk_0833DE00[frame].x;
    pos.y += gUnk_0833DE00[frame].y;
    Sub_08030114(player, &pos);
    return ACTION_STEP_WAIT;
}

// 0x0806DC58
s32 Sub_0806DC58(struct Player *player)
{
    struct Vehicle *vehicle = player->action.vehicle;
    struct MapOffset *start;
    struct MapOffset pos;
    s32 frame;

    if (Sub_080213C8(player) == 1)
    {
        Sub_0807E4B4(vehicle->parts[0]);
        vehicle->parts[0] = NULL;
        Sub_0807E4B4(vehicle->parts[1]);
        vehicle->parts[1] = NULL;
        Sub_0807E4B4(vehicle->parts[2]);
        vehicle->parts[2] = NULL;
        start = Sub_0806DEAC(player);
        Sub_08011834(player, &pos);
        pos.y = start->y;
        Sub_08030114(player, &pos);
        Sub_080213F4(player, 0x44);
        player->action.step++;
    }
    else
    {
        start = Sub_0806DEAC(player);
        frame = player->sprites[0]->anim.index;
        pos = *start;
        pos.x += gUnk_0833DE00[frame].x;
        pos.y += gUnk_0833DE00[frame].y;
        Sub_08030114(player, &pos);
    }
    return ACTION_STEP_WAIT;
}

// 0x0806DD0C
s32 Sub_0806DD0C(struct Player *player)
{
    struct Vehicle *vehicle = player->action.vehicle;
    struct MapOffset *start;
    struct MapOffset pos;
    s32 frame;

    if (Sub_080213C8(player) == 1)
    {
        Sub_0807E4B4(vehicle->parts[0]);
        vehicle->parts[0] = NULL;
        Sub_0807E4B4(vehicle->parts[1]);
        vehicle->parts[1] = NULL;
        Sub_0807E4B4(vehicle->parts[2]);
        vehicle->parts[2] = NULL;
        start = Sub_0806DEAC(player);
        Sub_08011834(player, &pos);
        pos.y = start->y;
        Sub_08030114(player, &pos);
        Sub_080213F4(player, 0x66);
        return ACTION_STEP_DONE;
    }
    start = Sub_0806DEAC(player);
    frame = player->sprites[0]->anim.index;
    pos = *start;
    pos.x += gUnk_0833DE00[frame].x;
    pos.y += gUnk_0833DE00[frame].y;
    Sub_08030114(player, &pos);
    return ACTION_STEP_WAIT;
}

// 0x0806DDC4
s32 Sub_0806DDC4(struct Player *player)
{
    if (Sub_080213C8(player) == 1)
        return ACTION_STEP_DONE;
    return ACTION_STEP_WAIT;
}

// 0x0806DDDC
void Sub_0806DDDC(struct Player *player, const s32 *palette)
{
    player->action.args.palette = *palette;
    Sub_08020E54(player->action.args.palette);
    Sub_0806D608(player);
}

// 0x0806DDFC
s32 Sub_0806DDFC(struct Player *player)
{
    player->action.vehicle->state = 4;
    player->action.step++;
    return ACTION_STEP_WAIT;
}

// 0x0806DE1C
s32 Sub_0806DE1C(struct Player *player)
{
    if (Sub_0806E11C(player->action.vehicle->parts[0])->anim.event == ANIM_EVENT_END)
        return ACTION_STEP_DONE;
    return ACTION_STEP_WAIT;
}

// 0x0806DE3C
void Sub_0806DE3C(struct Player *player)
{
    Sub_080D9154(player);
    Sub_0806D608(player);
}

// 0x0806DE50
void Sub_0806DE50(struct SpriteObj *sprite, const struct SpriteFrameTiles *tiles, u16 tileCount)
{
    Sprite_AllocTiles((struct Sprite *)sprite, tiles, tileCount, SPRITE_TILES_FIRST, SPRITE_TILES_COUNT);
}

// 0x0806DE68
void Sub_0806DE68(struct SpriteObj *sprite)
{
    Sub_080066B8(sprite->tileNum, sprite->tileCount);
    CLEAR_SPRITE(sprite);
}

// 0x0806DE80
void *Sub_0806DE80(struct Player *player, u32 size)
{
    return player->action.work = AllocZeroed(size);
}

// 0x0806DE98
void Sub_0806DE98(struct Player *player)
{
    Free(player->action.work);
}

// 0x0806DEAC
void *Sub_0806DEAC(struct Player *player)
{
    return player->action.work;
}

// 0x0806DEB8
void Sub_0806DEB8(struct Player *player)
{
    player->action.work = NULL;
}

// ---------------------------------------------------------------- Vehicle

// 0x0806DEC4
bool32 Sub_0806DEC4(struct Entity *entity, void *data)
{
    struct VehiclePart *part = data;
    const struct EntitySpriteTemplate *tpl = gUnk_0833DF00[entity->paletteNum];

    part->sprite = Sub_0806E128(tpl, entity->x, entity->y, VEHICLE_PRIORITY);
    if (part->sprite == NULL)
    {
        Sub_0807E508();
        part->sprite = Sub_0806E128(tpl, entity->x, entity->y, VEHICLE_PRIORITY);
    }
    part->state = 5;
    return TRUE;
}

// 0x0806DF0C
void Sub_0806DF0C(struct Entity *entity, void *data)
{
    struct VehiclePart *part = data;

    Sub_0807E98C(part->sprite);
}

// 0x0806DF18
void Sub_0806DF18(struct Entity *entity, void *data)
{
    struct VehiclePart *part = data;

    SpriteAnim_SaveState(part->sprite, &part->savedAnim);
    Sub_0807E98C(part->sprite);
}

// 0x0806DF30
void Sub_0806DF30(struct Entity *entity, void *data)
{
    struct VehiclePart *part = data;

    part->sprite = Sub_0806E128(gUnk_0833DF00[entity->paletteNum], entity->x, entity->y, VEHICLE_PRIORITY);
    SpriteAnim_RestoreState(part->sprite, &part->savedAnim);
    if (part->anim != NULL)
        SpriteAnimOffset_ApplyFrame(part->sprite, part->anim, OFFSET_MODE_FLIP_XY);
    Sub_0807EA14(entity, part->sprite);
    Sub_0807EAA0(part->sprite);
}

// 0x0806DF7C
void Sub_0806DF7C(struct Entity *entity, void *data)
{
    struct VehiclePart *part = data;
    s32 state = Sub_0807E628(entity);

    if (state != part->state)
    {
        part->state = state;
        SpriteAnim_Start(part->sprite, 0, 0);
    }
    switch (part->state)
    {
    case 0:
        switch ((s32)entity->paletteNum)
        {
        case 0:
            part->anim = gUnk_0827C468;
            break;
        case 1:
            part->anim = gUnk_0827C478;
            break;
        case 2:
            part->anim = gUnk_0827C478;
            part->sprite->anim.hFlip = 1;
            break;
        }
        break;
    case 1:
        switch ((s32)entity->paletteNum)
        {
        case 0:
            part->anim = gUnk_0827C488;
            break;
        case 1:
            part->anim = gUnk_0827C4F8;
            break;
        case 2:
            part->anim = gUnk_0827C4F8;
            part->sprite->anim.hFlip = 1;
            break;
        }
        break;
    case 2:
        switch ((s32)entity->paletteNum)
        {
        case 0:
            part->anim = gUnk_0827C5E8;
            break;
        case 1:
            part->anim = gUnk_0827C650;
            break;
        case 2:
            part->anim = gUnk_0827C650;
            part->sprite->anim.hFlip = 1;
            break;
        }
        break;
    case 3:
        switch ((s32)entity->paletteNum)
        {
        case 0:
            part->anim = gUnk_0827C6B8;
            if (part->sprite->anim.event != ANIM_EVENT_NONE && (part->sprite->anim.index == 3 || part->sprite->anim.index == 5))
                Sub_08029E54(94);
            break;
        case 1:
            part->anim = gUnk_0827C6F8;
            break;
        case 2:
            part->anim = gUnk_0827C6F8;
            part->sprite->anim.hFlip = 1;
            break;
        }
        break;
    case 4:
        switch ((s32)entity->paletteNum)
        {
        case 0:
            part->anim = gUnk_0827C640;
            break;
        case 1:
            part->anim = gUnk_0827C6A8;
            break;
        case 2:
            part->anim = gUnk_0827C6A8;
            part->sprite->anim.hFlip = 1;
            break;
        }
        break;
    }
    if (part->anim != NULL)
        SpriteAnimOffset_Update(part->sprite, part->anim, OFFSET_MODE_FLIP_XY);
    part->sprite->oam.bits.priority = Sub_08020DB0((struct GameState *)entity->unk24);
    Sub_0807EAA0(part->sprite);
}

// 0x0806E11C
struct SpriteObj *Sub_0806E11C(struct Entity *entity)
{
    return ((struct VehiclePart *)Sub_0807E634(entity))->sprite;
}

// 0x0806E128
struct SpriteObj *Sub_0806E128(const struct EntitySpriteTemplate *tpl, s32 x, s32 y, s32 priority)
{
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&tpl->sprite, x, y, priority);

    if (sprite != NULL)
    {
        if (Sprite_AllocTiles((struct Sprite *)sprite, tpl->tiles, tpl->tileCount, SPRITE_TILES_FIRST, SPRITE_TILES_COUNT) != SPRITE_TILES_NONE)
        {
            sprite->useCamera = 1;
            return sprite;
        }
        CLEAR_SPRITE(sprite);
    }
    return NULL;
}

// ---------------------------------------------------------------- Lifted bar

// How far the winch has lifted the bar, in pixels
#define WINCH_LIFT(winch) (((winch)->position << 4) >> 8)

// 0x0806E178
void Sub_0806E178(struct Enemy *enemy, struct LiftBar *bar)
{
    struct Winch *winch = ENEMY_WORK(bar->winch, Winch);

    bar->y = enemy->pos.y - WINCH_LIFT(winch) - 1;
}

// 0x0806E18C
void Sub_0806E18C(struct Enemy *enemy, struct LiftBar *bar)
{
    struct Winch *winch = ENEMY_WORK(bar->winch, Winch);

    Sub_08012C08(&enemy->body, &enemy->pos, 15, (s16)(WINCH_LIFT(winch) + 16));
    VAULT_SYNC_RECTS(enemy);
}

// 0x0806E1C0
void Sub_0806E1C0(struct Enemy *enemy)
{
    struct LiftBar *bar = ENEMY_WORK(enemy, LiftBar);
    s32 i;

    Sub_0806E178(enemy, bar);
    for (i = 0; i < LIFT_BAR_PART_COUNT; i++)
    {
        bar->sprites[i] = Sub_0801AF20(enemy, 2);
        bar->sprites[i]->priority = i;
        bar->sprites[i]->oam.bits.priority = 3;
        SpriteAnim_Start(bar->sprites[i], 0, 0);
        SpriteAnim_Update(bar->sprites[i], gUnk_0833E774[i]);
        bar->sprites[i]->y = bar->y + i * 32;
    }
    Sub_0806E18C(enemy, bar);
}

// 0x0806E234
void Sub_0806E234(struct Enemy *enemy)
{
    struct LiftBar *bar = ENEMY_WORK(enemy, LiftBar);
    s32 i;

    Sub_0806E178(enemy, bar);
    for (i = 0; i < LIFT_BAR_PART_COUNT; i++)
        bar->sprites[i]->y = bar->y + i * 32;
    Sub_0806E18C(enemy, bar);
    Sub_0801C010(enemy, (u32)bar->unk14);
}

// 0x0806E270
void Sub_0806E270(struct Enemy *enemy)
{
    struct LiftBar *bar = ENEMY_WORK(enemy, LiftBar);
    s32 i;

    for (i = 0; i < LIFT_BAR_PART_COUNT; i++)
        Sub_0801B064(bar->sprites[i]);
}

// 0x0806E28C
void Sub_0806E28C(struct Enemy *enemy)
{
    struct LiftBar *bar = ENEMY_WORK(enemy, LiftBar);
    s32 i;

    for (i = 0; i < LIFT_BAR_PART_COUNT; i++)
    {
        Sub_0801BF48(&bar->savedAnims[i], bar->sprites[i]);
        Sub_0801B064(bar->sprites[i]);
    }
}

// 0x0806E2B4
void Sub_0806E2B4(struct Enemy *enemy)
{
    struct LiftBar *bar = ENEMY_WORK(enemy, LiftBar);
    s32 i;

    Sub_0806E178(enemy, bar);
    for (i = 0; i < LIFT_BAR_PART_COUNT; i++)
    {
        bar->sprites[i] = Sub_0801AF20(enemy, 2);
        bar->sprites[i]->priority = i;
        bar->sprites[i]->oam.bits.priority = 3;
        Sub_0801BF58(&bar->savedAnims[i], bar->sprites[i]);
        SpriteAnim_Start(bar->sprites[i], 0, 0);
        SpriteAnim_Update(bar->sprites[i], gUnk_0833E774[i]);
        bar->sprites[i]->y = bar->y + i * 32;
    }
    Sub_0806E18C(enemy, bar);
}

// 0x0806E338
u32 Sub_0806E338(struct Enemy *enemy, struct DrillHit *hit)
{
    Sub_0801BFE4(enemy, (u32)ENEMY_WORK(enemy, LiftBar)->unk14, 0);
    Sub_080117FC(enemy->gs, 0x80);
    return 0;
}
