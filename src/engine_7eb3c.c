#include "engine_7eb3c.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern s32 Player_GetDrillGear(struct GameState *gs);
extern u32 Sub_0800CFA0(struct GameState *gs, s16 x, s16 y);                // Is the block solid
extern struct Player *Sub_08011720(struct GameState *gs);
extern void Sub_08011728(struct GameState *gs, s16 *outX, s16 *outY);       // Player position
extern void Sub_080117BC(struct GameState *gs, struct Vec2s *out);          // Same
extern void Sub_08011834(struct Player *player, struct Vec2s *out);         // Same
extern u8 Sub_080118A8(struct GameState *gs);
extern u32 Sub_08011968(struct GameState *gs);
extern s32 Sub_080119C8(struct Player *player);                             // Facing
extern s32 Sub_080119CC(struct Player *player);                             // Up or down, else -1
extern u32 Sub_080119D8(struct Player *player);                             // Drill direction
extern void Sub_08011A38(struct Player *player, u32 flags);
extern void Sub_08011A40(struct Player *player, u32 flags);
extern u32 Sub_08011A48(struct Player *player, u32 flags);
extern u32 Sub_08011A50(struct GameState *gs, u32 flags);
extern s32 Sub_0801758C(struct Player *player);
extern s32 Sub_080177BC(struct Player *player);                             // Drill gear
extern s32 Sub_08017800(struct Player *player);
extern s32 Sub_08017BF0(struct Player *player);
extern void Sub_08020DC0(struct GameState *gs, struct SpriteObj *sprite);   // Take over the player's priority
extern s32 Sub_08021420(struct GameState *gs);                              // Player animation
extern s32 Sub_0802FD98(struct Player *player);
extern s32 Sub_08030410(s32 dir);                                           // Opposite direction
extern s32 Sub_080304C8(struct GameState *gs);                              // Facing

// 0x0807EB3C
void Sub_0807EB3C(struct Player *player)
{
    s32 gear;
    u32 dir;

    if (Sub_08011A48(player, 8))
        return;
    gear = Sub_080177BC(player);
    if (gear == 3)
        return;
    dir = Sub_080119D8(player);
    if (dir == -1)
        return;
    if (dir <= 1)
        dir = Sub_080119C8(player);
    if (gear == 0)
    {
        Sub_0807E46C(&gUnk_0838D630, 0, 0, dir, 0);
        return;
    }
    if (gear == 1)
    {
        if (Sub_08011A48(player, 0x40))
            return;
        Sub_0807E46C(&gUnk_0838D6CC, 0, 0, dir, 0);
        Sub_08011A38(player, 0x40);
    }
    else
    {
        if (Sub_08011A48(player, 0x80))
            return;
        Sub_0807E46C(&gUnk_0838D768, 0, 0, dir, 0);
        Sub_08011A38(player, 0x80);
    }
    if (Sub_08017BF0(player))
        Sub_0807F194(player->gs, Sub_080119C8(player));
}

// 0x0807EC08
bool32 Sub_0807EC08(struct Entity *entity, struct DrillFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D624, entity->x, entity->y, 150);
    if (fx->sprite == NULL)
        return FALSE;
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_Start(fx->sprite, 0, 0);
    return TRUE;
}

// 0x0807EC44
void Sub_0807EC44(struct Entity *entity, struct DrillFx *fx)
{
    Sub_0807E98C(fx->sprite);
}

// 0x0807EC50
void Sub_0807EC50(struct Entity *entity, struct DrillFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x0807EC68
void Sub_0807EC68(struct Entity *entity, struct DrillFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D624, entity->x, entity->y, 150);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_0838D5FC, OFFSET_MODE_FLIP_XY);
    Sub_0807EADC(entity, fx->sprite);
}

// 0x0807ECBC
void Sub_0807ECBC(struct Entity *entity, struct DrillFx *fx)
{
    u32 state;

    if (fx->step == 0)
    {
        if (ENTITY_ARG(entity) == 2)
            fx->sprite->anim.hFlip = 1;
        SpriteAnim_Start(fx->sprite, 0, 0);
        fx->step++;
    }
    Sub_0807ED2C(entity);
    Sub_0807EADC(entity, fx->sprite);
    state = Sub_08011968(Sub_0807E630(entity));
    if (fx->sprite->anim.event == ANIM_EVENT_END || (state > 1 && state != 5))
        Sub_0807E4B4(entity);
    else
        SpriteAnimOffset_Update(fx->sprite, gUnk_0838D5FC, OFFSET_MODE_FLIP_XY);
}

// 0x0807ED2C
void Sub_0807ED2C(struct Entity *entity)
{
    s32 distance;

    Sub_08011728(Sub_0807E630(entity), (s16 *)&entity->x, (s16 *)&entity->y);
    entity->y -= 10;
    distance = 20;
    if (ENTITY_ARG(entity) == 3)
        distance = -distance;
    entity->x += distance;
}

// 0x0807ED5C
bool32 Sub_0807ED5C(struct Entity *entity, struct DrillFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D6C0, entity->x, entity->y, 150);
    if (fx->sprite == NULL)
        return FALSE;
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_Start(fx->sprite, 0, 0);
    return TRUE;
}

// 0x0807ED98
void Sub_0807ED98(struct Entity *entity, struct DrillFx *fx)
{
    Sub_0807E98C(fx->sprite);
    Sub_08011A40(Sub_08011720(ENTITY_GS(entity)), 0x40);
}

// 0x0807EDB4
void Sub_0807EDB4(struct Entity *entity, struct DrillFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x0807EDCC
void Sub_0807EDCC(struct Entity *entity, struct DrillFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D6C0, entity->x, entity->y, 150);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_0838D688, OFFSET_MODE_FLIP_XY);
    Sub_0807EA14(entity, fx->sprite);
    Sub_0807EAA0(fx->sprite);
}

// 0x0807EE28
void Sub_0807EE28(struct Entity *entity, struct DrillFx *fx)
{
    struct GameState *gs;
    u32 state;

    if (fx->step == 0)
    {
        if (ENTITY_ARG(entity) == 2)
            fx->sprite->anim.hFlip = 1;
        SpriteAnim_Start(fx->sprite, 0, 0);
        fx->step++;
    }
    Sub_0807EEAC(entity);
    Sub_0807F0BC(entity);
    Sub_0807EADC(entity, fx->sprite);
    gs = Sub_0807E630(entity);
    state = Sub_08011968(gs);
    if (Player_GetDrillGear(gs) != 1 || Sub_08011A50(gs, 8) || (state > 1 && state != 5))
        Sub_0807E4B4(entity);
    else
        SpriteAnimOffset_Update(fx->sprite, gUnk_0838D688, OFFSET_MODE_FLIP_XY);
}

// 0x0807EEAC
void Sub_0807EEAC(struct Entity *entity)
{
    struct Vec2s pos;

    Sub_080117BC(Sub_0807E630(entity), &pos);
    pos.y -= 10;
    if (ENTITY_ARG(entity) == 2)
        pos.x += 20;
    else
        pos.x -= 20;
    entity->x = pos.x;
    entity->y = pos.y;
}

// 0x0807EEF4
bool32 Sub_0807EEF4(struct Entity *entity, struct DrillFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D75C, entity->x, entity->y, 150);
    if (fx->sprite == NULL)
        return FALSE;
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_Start(fx->sprite, 0, 0);
    return TRUE;
}

// 0x0807EF30
void Sub_0807EF30(struct Entity *entity, struct DrillFx *fx)
{
    Sub_0807E98C(fx->sprite);
    Sub_08011A40(Sub_08011720(ENTITY_GS(entity)), 0x80);
}

// 0x0807EF4C
void Sub_0807EF4C(struct Entity *entity, struct DrillFx *fx)
{
    fx->hidden = fx->sprite->hidden;
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x0807EF6C
void Sub_0807EF6C(struct Entity *entity, struct DrillFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D75C, entity->x, entity->y, 150);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    fx->sprite->hidden = fx->hidden;
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_0838D724, OFFSET_MODE_FLIP_XY);
    Sub_0807EA14(entity, fx->sprite);
    Sub_0807EAC0(fx->sprite);
}

// 0x0807EFCC
void Sub_0807EFCC(struct Entity *entity, void *data)
{
    struct DrillFx *fx;
    struct GameState *gs = Sub_0807E630(entity);
    u32 state = Sub_08011968(gs);

    if (Player_GetDrillGear(gs) != 2 || Sub_08011A50(gs, 8) || (state > 1 && state != 5))
    {
        Sub_0807E4B4(entity);
        return;
    }
    fx = data;
    if (fx->step == 0)
    {
        if (ENTITY_ARG(entity) == 2)
            fx->sprite->anim.hFlip = 1;
        SpriteAnim_Start(fx->sprite, 0, 0);
        fx->step++;
    }
    Sub_0807F074(entity);
    Sub_0807F0BC(entity);
    if (fx->delay == 0)
    {
        fx->sprite->hidden = 0;
        SpriteAnimOffset_Update(fx->sprite, gUnk_0838D724, OFFSET_MODE_FLIP_XY);
        if (fx->sprite->anim.event == ANIM_EVENT_STOP)
            fx->delay = 1;
    }
    else
    {
        fx->sprite->hidden = 1;
        fx->delay--;
    }
    Sub_0807EAF0(entity, fx->sprite);
}

// 0x0807F074
void Sub_0807F074(struct Entity *entity)
{
    struct Vec2s pos;

    Sub_080117BC(Sub_0807E630(entity), &pos);
    pos.y -= 14;
    if (ENTITY_ARG(entity) == 2)
        pos.x += 36;
    else
        pos.x -= 36;
    entity->x = pos.x;
    entity->y = pos.y;
}

// 0x0807F0BC
void Sub_0807F0BC(struct Entity *entity)
{
    switch (Sub_08021420(Sub_0807E630(entity)))
    {
    case 18:
    case 19:
        entity->y += 6;
        break;
    case 54:
    case 55:
        entity->y += 4;
        break;
    case 30:
    case 31:
        entity->y += 4;
        break;
    case 20:
    case 21:
        entity->y -= 6;
        break;
    }
}

// 0x0807F194
void Sub_0807F194(struct GameState *gs, s32 dir)
{
    Sub_0807E46C(&gUnk_0838D804, 0, 0, dir, 0);
}

// 0x0807F1B0
bool32 Sub_0807F1B0(struct Entity *entity, struct DrillFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D7F8, entity->x, entity->y, 149);
    if (fx->sprite == NULL)
        return FALSE;
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_Start(fx->sprite, 0, 0);
    return TRUE;
}

// 0x0807F1EC
void Sub_0807F1EC(struct Entity *entity, struct DrillFx *fx)
{
    Sub_0807E98C(fx->sprite);
}

// 0x0807F1F8
void Sub_0807F1F8(struct Entity *entity, struct DrillFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x0807F210
void Sub_0807F210(struct Entity *entity, struct DrillFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D7F8, entity->x, entity->y, 149);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_0838D7C0, OFFSET_MODE_FLIP_XY);
    Sub_0807EA14(entity, fx->sprite);
    Sub_0807EAA0(fx->sprite);
}

// 0x0807F26C
void Sub_0807F26C(struct Entity *entity, struct DrillFx *fx)
{
    if (fx->step == 0)
    {
        if (Sub_080118A8(Sub_0807E630(entity)) == 4)
        {
            Sub_0807E4B4(entity);
            return;
        }
        if (ENTITY_ARG(entity) == 2)
            fx->sprite->anim.hFlip = 1;
        fx->step++;
    }
    Sub_0807F2DC(entity);
    Sub_0807F0BC(entity);
    Sub_0807EADC(entity, fx->sprite);
    SpriteAnimOffset_Update(fx->sprite, gUnk_0838D7C0, OFFSET_MODE_FLIP_XY);
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E4B4(entity);
}

// 0x0807F2DC
void Sub_0807F2DC(struct Entity *entity)
{
    struct Vec2s pos;

    Sub_080117BC(Sub_0807E630(entity), &pos);
    pos.y -= 12;
    if (ENTITY_ARG(entity) == 2)
        pos.x += 18;
    else
        pos.x -= 18;
    entity->x = pos.x;
    entity->y = pos.y;
}

// 0x0807F324
void Sub_0807F324(s32 x, s32 y)
{
    Sub_0807E46C(&gUnk_0838D864, x, y, 0, 0);
}

// 0x0807F344
bool32 Sub_0807F344(struct Entity *entity, void *data)
{
    struct DrillFx *fx = data;

    fx->sprite = Sub_0807E8E4(&gUnk_0838D7F8, entity->x, entity->y, 128);
    if (fx->sprite != NULL)
    {
        if (Sub_0807E9C0(fx->sprite, 3))
        {
            Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
            SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_0838D82C, OFFSET_MODE_RAW);
            SpriteAffine_SetParams(ENTITY_MATRIX(fx->sprite), 0x100, 0x100, 0x4000);
            SpriteAffine_ApplyInverse(ENTITY_MATRIX(fx->sprite));
            return TRUE;
        }
        Sub_0807E98C(fx->sprite);
    }
    return FALSE;
}

// 0x0807F3BC
void Sub_0807F3BC(struct Entity *entity, struct DrillFx *fx)
{
    SpriteMatrix_Free(ENTITY_MATRIX(fx->sprite));
    Sub_0807E98C(fx->sprite);
}

// 0x0807F3DC
void Sub_0807F3DC(struct Entity *entity, struct DrillFx *fx)
{
    SpriteAnimOffset_Update(fx->sprite, gUnk_0838D82C, OFFSET_MODE_RAW);
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E4B4(entity);
    else
        Sub_0807EADC(entity, fx->sprite);
}

// 0x0807F40C
void Sub_0807F40C(struct GameState *gs, s32 distance, s32 height)
{
    struct Vec2s pos;

    Sub_080117BC(gs, &pos);
    if (Sub_080304C8(gs) == 3)
        distance = -distance;
    pos.x += distance;
    pos.y -= height;
    Sub_0807E46C(&gUnk_0838D8F0, pos.x, pos.y, 0, 0);
}

// 0x0807F458
void Sub_0807F458(struct GameState *gs)
{
    Sub_0807F40C(gs, 10, 8);
}

// 0x0807F468
bool32 Sub_0807F468(struct Entity *entity, struct PuffFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D8E4, entity->x, entity->y, 50);
    if (fx->sprite == NULL)
        return FALSE;
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_Start(fx->sprite, 0, 0);
    return TRUE;
}

// 0x0807F4A4
void Sub_0807F4A4(struct Entity *entity, struct PuffFx *fx)
{
    Sub_0807E98C(fx->sprite);
}

// 0x0807F4B0
void Sub_0807F4B0(struct Entity *entity, struct PuffFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x0807F4C8
void Sub_0807F4C8(struct Entity *entity, struct PuffFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D8E4, entity->x, entity->y, 50);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_0838D8B4, OFFSET_MODE_RAW);
    Sub_0807EADC(entity, fx->sprite);
}

// 0x0807F51C
void Sub_0807F51C(struct Entity *entity, struct PuffFx *fx)
{
    SpriteAnimOffset_Update(fx->sprite, gUnk_0838D8B4, OFFSET_MODE_RAW);
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E4B4(entity);
    else
        Sub_0807EADC(entity, fx->sprite);
}

// 0x0807F54C
void Sub_0807F54C(struct GameState *gs, s32 x, s32 y)
{
    u32 arg2 = 0;

    Sub_0807E46C(&gUnk_0838D994, x, y, 2 << 8, arg2);
    Sub_0807E46C(&gUnk_0838D994, x, y, 3 << 8, arg2);
}

// 0x0807F588
void Sub_0807F588(struct GameState *gs, s32 kind)
{
    struct Vec2s pos;

    Sub_080117BC(gs, &pos);
    switch (kind)
    {
    case 0:
        Sub_0807E46C(&gUnk_0838D994, pos.x, pos.y, 2 << 8, 0);
        Sub_0807E46C(&gUnk_0838D994, pos.x, pos.y, 3 << 8, 0);
        break;
    case 1:
        Sub_0807E46C(&gUnk_0838D994, pos.x, pos.y, 1, 0);
        break;
    }
}

// 0x0807F5F8
bool32 Sub_0807F5F8(struct Entity *entity, struct DustFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D988, entity->x, entity->y, 50);
    if (fx->sprite == NULL)
        return FALSE;
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    fx->kind = ENTITY_ARG(entity) & 0xFF;
    fx->dir = (ENTITY_ARG(entity) >> 8) & 0xFF;
    if (fx->dir == 3)
        fx->sprite->anim.hFlip = 1;
    switch (fx->kind)
    {
    case 0:
        fx->script = gUnk_0838D938;
        break;
    case 1:
        fx->script = gUnk_0838D960;
        break;
    }
    SpriteAnim_Start(fx->sprite, 0, 0);
    SpriteAnimOffset_ApplyFrame(fx->sprite, fx->script, OFFSET_MODE_FLIP_XY);
    return TRUE;
}

// 0x0807F674
void Sub_0807F674(struct Entity *entity, struct DustFx *fx)
{
    Sub_0807E98C(fx->sprite);
}

// 0x0807F680
void Sub_0807F680(struct Entity *entity, struct DustFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x0807F698
void Sub_0807F698(struct Entity *entity, struct DustFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D988, entity->x, entity->y, 50);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, fx->script, OFFSET_MODE_FLIP_XY);
    Sub_0807EA14(entity, fx->sprite);
    Sub_0807EAA0(fx->sprite);
}

// 0x0807F6F0
void Sub_0807F6F0(struct Entity *entity, struct DustFx *fx)
{
    Sub_0807EADC(entity, fx->sprite);
    SpriteAnimOffset_Update(fx->sprite, fx->script, OFFSET_MODE_FLIP_XY);
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E4B4(entity);
}

// 0x0807F71C
void Sub_0807F71C(struct Player *player)
{
    s32 facing;

    if (Sub_080177BC(player) != 0)
    {
        facing = Sub_080119C8(player);
        Sub_0807E46C(&gUnk_0838DB28, 0, 0, ((Sub_080119CC(player) << 8) & 0xFF00) | facing, 0);
    }
}

// 0x0807F75C
void Sub_0807F75C(struct Player *player)
{
    s32 facing = Sub_080119C8(player);

    Sub_0807E46C(&gUnk_0838DB28, 0, 0, ((Sub_080119CC(player) << 8) & 0xFF00) | facing, 0);
}

// 0x0807F794
void Sub_0807F794(struct GameState *gs)
{
    Sub_0807E46C(&gUnk_0838DB28, 0, 0, Sub_080304C8(gs) | (1 << 8), 0);
}

// 0x0807F7B8
bool32 Sub_0807F7B8(struct Entity *entity, struct DrillFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838DB1C, entity->x, entity->y, 127);
    if (fx->sprite == NULL)
        return FALSE;
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_Start(fx->sprite, 0, 0);
    fx->facing = ENTITY_ARG(entity) & 0xFF;
    fx->lookDir = (ENTITY_ARG(entity) & 0xFF00) >> 8;
    fx->dir = fx->lookDir;
    if (fx->lookDir == 0xFF)
        fx->dir = fx->facing;
    switch (fx->dir)
    {
    case 0:
        fx->sprite->anim.vFlip = 1;
        fx->script = gUnk_0838DADC;
        break;
    case 1:
        fx->script = gUnk_0838DA9C;
        break;
    case 2:
        fx->sprite->anim.hFlip = 1;
        // fall through
    case 3:
        fx->script = gUnk_0838DA5C;
        break;
    }
    Sub_0807F930(entity, fx);
    return TRUE;
}

// 0x0807F854
void Sub_0807F854(struct Entity *entity, struct DrillFx *fx)
{
    Sub_0807E98C(fx->sprite);
}

// 0x0807F860
void Sub_0807F860(struct Entity *entity, struct DrillFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x0807F878
void Sub_0807F878(struct Entity *entity, struct DrillFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838DB1C, entity->x, entity->y, 127);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, fx->script, OFFSET_MODE_FLIP_XY);
    Sub_0807EADC(entity, fx->sprite);
}

// 0x0807F8C8
void Sub_0807F8C8(struct Entity *entity, struct DrillFx *fx)
{
    Sub_0807EADC(entity, fx->sprite);
    switch (fx->dir)
    {
    case 0:
    case 1:
        SpriteAnimOffset_Update(fx->sprite, fx->script, OFFSET_MODE_FLIP_XY);
        break;
    case 2:
    case 3:
        if (Sub_0802FD98(Sub_08011720(Sub_0807E630(entity))))
            fx->script = gUnk_0838DA1C;
        else
            fx->script = gUnk_0838DA5C;
        SpriteAnimOffset_Update(fx->sprite, fx->script, OFFSET_MODE_FLIP_XY);
    }
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E4B4(entity);
}

// 0x0807F930
void Sub_0807F930(struct Entity *entity, struct DrillFx *fx)
{
    struct Vec2s pos;

    Sub_080117BC(Sub_0807E630(entity), &pos);
    entity->x = pos.x;
    entity->y = pos.y;
    switch (fx->dir)
    {
    case 0:
        entity->y += 14;
        if (fx->facing == 2)
            entity->x += 4;
        else
            entity->x -= 4;
        break;
    case 1:
        entity->y -= 32;
        if (fx->facing == 2)
            entity->x -= 4;
        else
            entity->x += 4;
        break;
    case 2:
        entity->x += 18;
        entity->y -= 12;
        break;
    case 3:
        entity->x -= 18;
        entity->y -= 12;
        break;
    }
}

// 0x0807F9AC
void Sub_0807F9AC(struct Player *player, s32 arg)
{
    struct Vec2s pos;
    const struct Vec2s *offset;
    s32 facing;
    s32 dir;

    Sub_08011834(player, &pos);
    facing = Sub_080119C8(player);
    dir = Sub_080119CC(player);
    if (dir == -1)
    {
        offset = &gUnk_0838DB50[facing][0];
    }
    else
    {
        facing -= 2;
        offset = &gUnk_0838DB50[dir][facing];
    }
    pos.x += offset->x;
    pos.y += offset->y;
    Sub_0807E46C(&gUnk_0838DB9C, pos.x, pos.y, arg, 0);
}

// 0x0807FA28
bool32 Sub_0807FA28(struct Entity *entity, void *data)
{
    struct BubbleFx *fx = data;

    fx->sprite = Sub_0807E8E4(&gUnk_0838DB90, entity->x, entity->y, 127);
    if (fx->sprite == NULL)
        return FALSE;
    SpriteAnim_Start(fx->sprite, 0, 0);
    fx->spin.parts.whole = 2;
    if (ENTITY_ARG(entity) & 1)
        fx->spin.parts.whole = -2;
    fx->speedY = -0x10000;
    fx->pos.x.parts.whole = entity->x;
    fx->pos.y.parts.whole = entity->y;
    return TRUE;
}

// 0x0807FA84
void Sub_0807FA84(struct Entity *entity, struct BubbleFx *fx)
{
    Sub_0807E98C(fx->sprite);
}

// 0x0807FA90
void Sub_0807FA90(struct Entity *entity, struct BubbleFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x0807FAA8
void Sub_0807FAA8(struct Entity *entity, struct BubbleFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838DB90, entity->x, entity->y, 127);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    Sub_0807EB1C(fx->sprite, &fx->anim, gUnk_0838DB80, OFFSET_MODE_RAW);
    Sub_0807EADC(entity, fx->sprite);
}

// 0x0807FAEC
void Sub_0807FAEC(struct Entity *entity, struct BubbleFx *fx)
{
    s32 x;
    s32 y;

    fx->offset.x.parts.whole = Sin(fx->angle, 8);
    fx->offset.y.raw += fx->speedY;
    x = fx->pos.x.raw + fx->offset.x.raw;
    y = fx->pos.y.raw + fx->offset.y.raw;
    fx->angle = (fx->angle + fx->spin.parts.whole) & 0xFF;
    entity->x = x >> 16;
    entity->y = y >> 16;
    Sub_0807EADC(entity, fx->sprite);
    SpriteAnimOffset_Update(fx->sprite, gUnk_0838DB80, OFFSET_MODE_FLIP_XY);
    if (fx->sprite->hidden || Sub_0800CFA0(Sub_0807E630(entity), entity->x, entity->y))
        Sub_0807E4B4(entity);
}

// 0x0807FB64
void Sub_0807FB64(struct Player *player)
{
    struct Vec2s pos;
    const struct Vec2s *offset;
    const struct SprayMotion *motions;
    s32 sprayDir;
    s32 facing;
    s32 dir;

    if (Sub_08017800(player) != 3)
    {
        player->sprayDir = -1;
        player->sprayCount = 0;
        player->sprayDelay = 0;
        return;
    }
    sprayDir = Sub_080119D8(player);
    if (Sub_0801758C(player) == 1)
        sprayDir = Sub_08030410(sprayDir);
    if (sprayDir != player->sprayDir)
    {
        player->sprayCount = 0;
        player->sprayDelay = 0;
    }
    player->sprayDir = sprayDir;
    motions = gUnk_0838E0F0[sprayDir][Sub_080177BC(player)];
    if (player->sprayDelay != 0)
    {
        player->sprayDelay--;
        return;
    }
    if (++player->sprayCount > 5)
        player->sprayCount = 0;
    player->sprayDelay = 2;
    Sub_08011834(player, &pos);
    facing = Sub_080119C8(player);
    dir = Sub_080119CC(player);
    if (dir == -1)
    {
        offset = &gUnk_0838DC18[facing][0];
    }
    else
    {
        facing -= 2;
        offset = &gUnk_0838DC18[dir][facing];
    }
    pos.x += offset->x;
    pos.y += offset->y;
    Sub_0807E46C(&gUnk_0838E100, pos.x, pos.y, sprayDir, (u32)&motions[player->sprayCount - 1]);
}

// 0x0807FC88
bool32 Sub_0807FC88(struct Entity *entity, struct SprayFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838DC0C, entity->x, entity->y, 127);
    if (fx->sprite == NULL)
        return FALSE;
    SpriteAnim_Start(fx->sprite, 0, 0);
    fx->pos.x.parts.whole = entity->x;
    fx->pos.y.parts.whole = entity->y;
    Sub_0807FE50(entity, fx, (const struct SprayMotion *)Sub_0807E620(entity));
    return TRUE;
}

// 0x0807FCD0
void Sub_0807FCD0(struct Entity *entity, struct SprayFx *fx)
{
    Sub_0807E98C(fx->sprite);
}

// 0x0807FCDC
void Sub_0807FCDC(struct Entity *entity, struct SprayFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x0807FCF4
void Sub_0807FCF4(struct Entity *entity, struct SprayFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838DC0C, entity->x, entity->y, 127);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_0838DBE4, OFFSET_MODE_FLIP_XY);
    Sub_0807EADC(entity, fx->sprite);
}

// 0x0807FD3C
void Sub_0807FD3C(struct Entity *entity, struct SprayFx *fx)
{
    switch (fx->dir)
    {
    case 0:
        fx->offset.x.parts.whole = Sin(fx->angle, fx->amplitude);
        fx->pos.y.raw += fx->speed.y.raw;
        fx->speed.y.raw += 0x8000;
        if (fx->speed.y.raw > 0)
            fx->speed.y.raw = -0x8000;
        break;
    case 1:
        fx->offset.x.parts.whole = Sin(fx->angle, fx->amplitude);
        fx->pos.y.raw += fx->speed.y.raw;
        fx->speed.y.raw -= 0x8000;
        if (fx->speed.y.raw < 0)
            fx->speed.y.raw = 0x8000;
        break;
    case 2:
        fx->offset.y.parts.whole = Sin(fx->angle, fx->amplitude);
        fx->pos.x.raw += fx->speed.x.raw;
        fx->speed.x.raw += 0x8000;
        if (fx->speed.x.raw > 0)
            fx->speed.x.raw = -0x8000;
        break;
    case 3:
        fx->offset.y.parts.whole = Sin(fx->angle, fx->amplitude);
        fx->pos.x.raw += fx->speed.x.raw;
        fx->speed.x.raw -= 0x8000;
        if (fx->speed.x.raw < 0)
            fx->speed.x.raw = 0x8000;
        break;
    }
    fx->angle = (fx->angle + fx->spin) & 0xFF;
    entity->x = fx->pos.x.parts.whole + fx->offset.x.parts.whole;
    entity->y = fx->pos.y.parts.whole + fx->offset.y.parts.whole;
    Sub_0807EADC(entity, fx->sprite);
    SpriteAnimOffset_Update(fx->sprite, gUnk_0838DBE4, OFFSET_MODE_FLIP_XY);
    if (fx->sprite->anim.event == ANIM_EVENT_END || fx->sprite->hidden)
        Sub_0807E4B4(entity);
}

// 0x0807FE50
void Sub_0807FE50(struct Entity *entity, struct SprayFx *fx, const struct SprayMotion *motion)
{
    fx->dir = motion->dir;
    fx->amplitude = motion->amplitude;
    fx->angle = motion->angle;
    fx->spin = motion->spin;
    fx->speed = motion->speed;
}
