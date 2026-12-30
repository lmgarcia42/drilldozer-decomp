#include "engine_7eb3c.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern u32 Sub_0800CFA0(struct GameState *gs, s16 x, s16 y);                // Is the block solid
extern struct Player *Sub_08011720(struct GameState *gs);
extern void Sub_0801174C(struct GameState *gs, s16 *outX, s16 *outY);       // Drill position
extern void Sub_08011834(struct Player *player, struct Vec2s *out);         // Player position
extern u8 Sub_080118A8(struct GameState *gs);
extern s32 Sub_080119C8(struct Player *player);                             // Facing
extern s32 Sub_080119CC(struct Player *player);                             // Up or down, else -1
extern s32 Sub_080119D4(struct Player *player);
extern s32 Sub_080119D8(struct Player *player);                             // Drill direction
extern void Sub_08011B94(struct GameState *gs, u32 song);
extern s32 Sub_080177BC(struct Player *player);                             // Drill gear
extern s32 Sub_08020DB0(struct GameState *gs);                              // Player sprite priority
extern void Sub_08020DC0(struct GameState *gs, struct SpriteObj *sprite);   // Take over the player's priority
extern bool32 Sub_080215D4(struct Player *player, u32 anim);
extern void Sub_08029E54(u16 song);
extern void Sub_0802E7C4(struct GameState *gs, struct Vec2s *out);
extern bool32 Sub_080303E0(struct GameState *gs, u32 flags);

// 0x0807FE6C
bool32 Sub_0807FE6C(struct Entity *entity, struct SprayEmitter *emitter)
{
    emitter->dir = ENTITY_ARG(entity);
    return TRUE;
}

// 0x0807FE74
void Sub_0807FE74(struct Entity *entity, void *data)
{
    struct SprayEmitter *emitter = data;
    const struct SprayMotion *motion;

    if (emitter->dir == -1)
    {
        emitter->prevDir = emitter->dir;
        emitter->count = 0;
        emitter->delay = 0;
        return;
    }
    if (emitter->prevDir != emitter->dir)
    {
        emitter->count = 0;
        emitter->delay = 0;
    }
    emitter->prevDir = emitter->dir;
    if (emitter->delay != 0)
    {
        emitter->delay--;
        return;
    }
    emitter->delay = 2;
    if (++emitter->count > 5)
        emitter->count = 0;
    motion = gUnk_0838E0F0[emitter->prevDir][emitter->gear];
    Sub_0807E46C(&gUnk_0838E100, entity->x, entity->y, emitter->prevDir,
                 (u32)&motion[emitter->count - 1]);
}

// 0x0807FEF8
struct Entity *Sub_0807FEF8(s32 x, s32 y, s32 dir, s32 gear)
{
    struct Entity *entity = Sub_0807E46C(&gUnk_0838E128, x, y, dir, 0);

    if (entity != NULL)
        ((struct SprayEmitter *)Sub_0807E634(entity))->gear = gear;
    return entity;
}

// 0x0807FF30
void Sub_0807FF30(struct Entity *entity, s32 dir)
{
    ((struct SprayEmitter *)Sub_0807E634(entity))->dir = dir;
}

// 0x0807FF40
void Sub_0807FF40(struct Entity *entity, s32 gear)
{
    ((struct SprayEmitter *)Sub_0807E634(entity))->gear = gear;
}

// 0x0807FF50
bool32 Sub_0807FF50(struct Entity *entity, void *data)
{
    struct ChipFx *fx = data;

    fx->sprite = Sub_0807E8E4(&gUnk_0838E178, entity->x, entity->y, 50);
    if (fx->sprite == NULL)
        return FALSE;
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    fx->dir = ENTITY_ARG(entity);
    if (fx->dir == 3)
        fx->sprite->anim.hFlip = 1;
    fx->pos.x.parts.whole = entity->x;
    fx->pos.y.parts.whole = entity->y;
    fx->speed = gUnk_0838E184[fx->dir];
    fx->accel = gUnk_0838E1A4[fx->dir];
    return TRUE;
}

// 0x0807FFBC
void Sub_0807FFBC(struct Entity *entity, struct ChipFx *fx)
{
    Sub_0807E98C(fx->sprite);
}

// 0x0807FFC8
void Sub_0807FFC8(struct Entity *entity, struct ChipFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x0807FFE0
void Sub_0807FFE0(struct Entity *entity, struct ChipFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838E178, entity->x, entity->y, 50);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_0838E150, OFFSET_MODE_FLIP_XY);
    Sub_0807EA14(entity, fx->sprite);
    Sub_0807EAA0(fx->sprite);
}

// 0x0808003C
void Sub_0808003C(struct Entity *entity, struct ChipFx *fx)
{
    fx->speed.x.raw += fx->accel.x.raw;
    fx->speed.y.raw += fx->accel.y.raw;
    fx->pos.x.raw += fx->speed.x.raw;
    fx->pos.y.raw += fx->speed.y.raw;
    entity->x = fx->pos.x.parts.whole;
    entity->y = fx->pos.y.parts.whole;
    Sub_0807EADC(entity, fx->sprite);
    SpriteAnimOffset_Update(fx->sprite, gUnk_0838E150, OFFSET_MODE_FLIP_XY);
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E4B4(entity);
}

// 0x08080094
void Sub_08080094(struct Player *player, s32 dir)
{
    struct Vec2s pos;

    Sub_08011834(player, &pos);
    if (dir == 2)
        pos.x -= 4;
    else if (dir == 3)
        pos.x += 4;
    pos.y -= 2;
    Sub_0807E46C(&gUnk_0838E1C4, pos.x, pos.y, dir, 0);
}

// 0x080800E4
struct Entity *Sub_080800E4(s32 *blink)
{
    return Sub_0807E46C(&gUnk_0838E240, 0, 0, 0, (u32)blink);
}

// 0x08080104
bool32 Sub_08080104(struct Entity *entity, void *data)
{
    struct GlowFx *fx = data;

    fx->sprite = Sub_0807E8E4(&gUnk_0838E234, entity->x, entity->y, 127);
    if (fx->sprite != NULL)
    {
        if (Sub_0807E9C0(fx->sprite, 3))
        {
            Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
            SpriteAnim_Start(fx->sprite, 0, 0);
            return TRUE;
        }
        Sub_0807E98C(fx->sprite);
    }
    return FALSE;
}

// 0x08080154
void Sub_08080154(struct Entity *entity, struct GlowFx *fx)
{
    SpriteMatrix_Free(ENTITY_MATRIX(fx->sprite));
    Sub_0807E98C(fx->sprite);
}

// 0x08080174
void Sub_08080174(struct Entity *entity, struct GlowFx *fx)
{
    fx->hidden = fx->sprite->hidden;
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    SpriteAffine_SaveState(ENTITY_MATRIX(fx->sprite), &fx->affine);
    SpriteMatrix_Free(ENTITY_MATRIX(fx->sprite));
    Sub_0807E98C(fx->sprite);
}

// 0x080801B4
void Sub_080801B4(struct Entity *entity, void *data)
{
    struct GlowFx *fx = data;

    fx = data; // FAKEMATCH: repeated assignments keep the argument in its own register
    fx->sprite = Sub_0807E8E4(&gUnk_0838E234, entity->x, entity->y, 127);
    if (fx->sprite == NULL || !Sub_0807E9C0(fx->sprite, 3))
    {
        Sub_0807E5AC(entity);
        return;
    }
    fx = data;
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    fx->sprite->hidden = fx->hidden;
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAffine_RestoreState(ENTITY_MATRIX(fx->sprite), &fx->affine);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_0838E20C, OFFSET_MODE_RAW);
    SpriteAffine_ApplyInverse(ENTITY_MATRIX(fx->sprite));
    Sub_0807EAF0(entity, fx->sprite);
}

// 0x08080238
void Sub_08080238(struct Entity *entity, struct GlowFx *fx)
{
    struct Vec2s pos;
    u8 matrixNum;
    s32 blink = Sub_0807E628(entity);

    if (fx->delay != 0)
    {
        fx->delay--;
        fx->sprite->hidden = 1;
    }
    else if (blink == 1 && fx->active == 0)
    {
        fx->sprite->hidden = 1;
    }
    else
    {
        fx->active = 1;
        fx->sprite->hidden = 0;
        SpriteAnimOffset_Update(fx->sprite, gUnk_0838E20C, OFFSET_MODE_RAW);
        if (fx->sprite->anim.event == ANIM_EVENT_STOP)
        {
            fx->active = 0;
            fx->delay = 4;
        }
    }
    matrixNum = ENTITY_MATRIX(fx->sprite);
    SpriteAffine_SetSrc(matrixNum, SpriteAffine_GetSrcPtr(2));
    SpriteAffine_ApplyInverse(matrixNum);
    Sub_0802E7C4(Sub_0807E630(entity), &pos);
    entity->x = pos.x;
    entity->y = pos.y;
    Sub_0807EAF0(entity, fx->sprite);
}

// 0x080802D8
void Sub_080802D8(struct Player *player)
{
    s16 x;
    s16 y;
    s32 dir;

    Sub_0801174C(player->gs, &x, &y);
    dir = Sub_080119D8(player);
    Sub_0807E46C(&gUnk_0838E304, x, y, (Sub_080177BC(player) << 16) | dir, 0);
}

// 0x08080320
bool32 Sub_08080320(struct Entity *entity, struct ImpactFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838E2F8, entity->x, entity->y, 127);
    if (fx->sprite == NULL)
        return FALSE;
    if (!Sub_0807E9C0(fx->sprite, 3))
    {
        Sub_0807E98C(fx->sprite);
        return FALSE;
    }
    fx->dir = ENTITY_ARG(entity) & 0xFFFF;
    fx->gear = (ENTITY_ARG(entity) >> 16) & 0xFFFF;
    if (fx->gear == 1)
        fx->script = gUnk_0838E288;
    else
        fx->script = gUnk_0838E2B0;
    fx->affineScript = gUnk_0838E3C4[fx->dir];
    SpriteAnim_Start(fx->sprite, 0, 0);
    SpriteAffine_Start(ENTITY_MATRIX(fx->sprite), 0, 0);
    return TRUE;
}

// 0x080803B0
void Sub_080803B0(struct Entity *entity, struct ImpactFx *fx)
{
    SpriteMatrix_Free(ENTITY_MATRIX(fx->sprite));
    Sub_0807E98C(fx->sprite);
}

// 0x080803D0
void Sub_080803D0(struct Entity *entity, struct ImpactFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    SpriteAffine_SaveState(ENTITY_MATRIX(fx->sprite), &fx->affine);
    SpriteMatrix_Free(ENTITY_MATRIX(fx->sprite));
    Sub_0807E98C(fx->sprite);
}

// 0x08080408
void Sub_08080408(struct Entity *entity, struct ImpactFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838E2F8, entity->x, entity->y, 127);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, fx->script, OFFSET_MODE_FLIP_XY);
    SpriteAffine_RestoreState(ENTITY_MATRIX(fx->sprite), &fx->affine);
    SpriteAffine_ApplyInverse(ENTITY_MATRIX(fx->sprite));
    Sub_0807EADC(entity, fx->sprite);
}

// 0x0808046C
void Sub_0808046C(struct Entity *entity, struct ImpactFx *fx)
{
    Sub_0807EADC(entity, fx->sprite);
    SpriteAnimOffset_Update(fx->sprite, fx->script, OFFSET_MODE_FLIP_XY);
    SpriteAffine_Update(ENTITY_MATRIX(fx->sprite), fx->affineScript);
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E4B4(entity);
}

// 0x080804A8
void Sub_080804A8(s32 dir, const struct Vec2s *pos)
{
    Sub_08011B94(GameState_Get(), 79);
    Sub_0807E46C(&gUnk_0838E3E0, pos->x, pos->y, dir, 0);
}

// 0x080804DC
bool32 Sub_080804DC(struct Entity *entity, void *data)
{
    struct BurstFx *fx = data;

    fx->sprite = Sub_0807E8E4(&gUnk_0838E3D4, entity->x, entity->y, 127);
    if (fx->sprite != NULL)
    {
        if (Sub_0807E9C0(fx->sprite, 3))
        {
            fx->affineScript = gUnk_0838E3C4[ENTITY_ARG(entity)];
            SpriteAnim_Start(fx->sprite, 0, 0);
            SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_0838E354, OFFSET_MODE_FLIP_XY);
            SpriteAffine_Start(ENTITY_MATRIX(fx->sprite), 0, 0);
            SpriteAffine_Update(ENTITY_MATRIX(fx->sprite), fx->affineScript);
            return TRUE;
        }
        Sub_0807E98C(fx->sprite);
    }
    return FALSE;
}

// 0x08080564
void Sub_08080564(struct Entity *entity, struct BurstFx *fx)
{
    SpriteMatrix_Free(ENTITY_MATRIX(fx->sprite));
    Sub_0807E98C(fx->sprite);
}

// 0x08080584
void Sub_08080584(struct Entity *entity, struct BurstFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    SpriteAffine_SaveState(ENTITY_MATRIX(fx->sprite), &fx->affine);
    SpriteMatrix_Free(ENTITY_MATRIX(fx->sprite));
    Sub_0807E98C(fx->sprite);
}

// 0x080805BC
void Sub_080805BC(struct Entity *entity, void *data)
{
    struct BurstFx *fx = data;

    fx = data; // FAKEMATCH: repeated assignments keep the argument in its own register
    fx->sprite = Sub_0807E8E4(&gUnk_0838E3D4, entity->x, entity->y, 127);
    if (fx->sprite == NULL || !Sub_0807E9C0(fx->sprite, 3))
    {
        Sub_0807E5AC(entity);
        return;
    }
    fx = data;
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_0838E354, OFFSET_MODE_FLIP_XY);
    SpriteAffine_RestoreState(ENTITY_MATRIX(fx->sprite), &fx->affine);
    SpriteAffine_ApplyInverse(ENTITY_MATRIX(fx->sprite));
    Sub_0807EADC(entity, fx->sprite);
}

// 0x08080634
void Sub_08080634(struct Entity *entity, struct BurstFx *fx)
{
    Sub_0807EADC(entity, fx->sprite);
    SpriteAnimOffset_Update(fx->sprite, gUnk_0838E354, OFFSET_MODE_FLIP_XY);
    SpriteAffine_Update(ENTITY_MATRIX(fx->sprite), fx->affineScript);
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E4B4(entity);
}

// 0x08080674
void Sub_08080674(s32 dir, const struct Vec2s *pos)
{
    Sub_08029E54(79);
    Sub_0807E46C(&gUnk_0838E428, pos->x, pos->y, dir, 0);
}

// 0x080806A4
void Sub_080806A4(struct Entity *entity, void *data)
{
    struct BurstFx *fx = data;

    fx = data; // FAKEMATCH: repeated assignments keep the argument in its own register
    fx->sprite = Sub_0807E8E4(&gUnk_0838E3D4, entity->x, entity->y, 127);
    if (fx->sprite == NULL || !Sub_0807E9C0(fx->sprite, 3))
    {
        Sub_0807E5AC(entity);
        return;
    }
    fx = data;
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_0838E408, OFFSET_MODE_FLIP_XY);
    SpriteAffine_RestoreState(ENTITY_MATRIX(fx->sprite), &fx->affine);
    SpriteAffine_ApplyInverse(ENTITY_MATRIX(fx->sprite));
    Sub_0807EADC(entity, fx->sprite);
}

// 0x0808071C
void Sub_0808071C(struct Entity *entity, struct BurstFx *fx)
{
    Sub_0807EADC(entity, fx->sprite);
    SpriteAnimOffset_Update(fx->sprite, gUnk_0838E408, OFFSET_MODE_FLIP_XY);
    SpriteAffine_Update(ENTITY_MATRIX(fx->sprite), fx->affineScript);
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E4B4(entity);
}

// 0x0808075C
void Sub_0808075C(struct Player *player, s32 count)
{
    struct Vec2s pos;

    Sub_08011834(player, &pos);
    Sub_080119C8(player);
    Sub_080119CC(player);
    if (!(count & 1))
        pos.x += count % 16;
    else
        pos.x -= count % 16;
    Sub_0807E46C(&gUnk_0838E450, pos.x, pos.y, count, 0);
}

// 0x080807D0
void Sub_080807D0(struct Entity *entity, struct BubbleFx *fx)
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
    if (++fx->timer == 18)
    {
        Sub_0807E4B4(entity);
        return;
    }
    if (fx->sprite->hidden || Sub_0800CFA0(Sub_0807E630(entity), entity->x, entity->y))
        Sub_0807E4B4(entity);
}

// 0x0808085C
bool32 Sub_0808085C(struct Entity *entity, void *data)
{
    struct MarkerFx *fx = data;

    fx->origin.x = entity->x;
    fx->origin.y = entity->y;
    fx->sprite = Sub_0807E8E4(&gUnk_0838E478, entity->x, entity->y, 131);
    if (fx->sprite == NULL)
    {
        Sub_0807E508();
        fx->sprite = Sub_0807E8E4(&gUnk_0838E478, entity->x, entity->y, 131);
    }
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    if (ENTITY_ARG(entity) == 3)
        fx->sprite->anim.hFlip = 1;
    return TRUE;
}

// 0x080808B0
void Sub_080808B0(struct Entity *entity, struct MarkerFx *fx)
{
    Sub_0807E98C(fx->sprite);
}

// 0x080808BC
void Sub_080808BC(struct Entity *entity, struct MarkerFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x080808D4
void Sub_080808D4(struct Entity *entity, void *data)
{
    struct MarkerFx *fx = data;

    // Both coordinates take the vertical offset
    entity->x = fx->origin.x + fx->offset.y;
    entity->y = fx->origin.y + fx->offset.y;
    fx->sprite = Sub_0807E8E4(&gUnk_0838E478, entity->x, entity->y, 131);
    if (fx->sprite == NULL)
    {
        Sub_0807E508();
        fx->sprite = Sub_0807E8E4(&gUnk_0838E478, entity->x, entity->y, 131);
    }
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    if (fx->script != NULL)
        SpriteAnimOffset_ApplyFrame(fx->sprite, fx->script, OFFSET_MODE_FLIP_XY);
    Sub_0807EA14(entity, fx->sprite);
    Sub_0807EAA0(fx->sprite);
}

// 0x08080944
void Sub_08080944(struct Entity *entity, void *data)
{
    struct MarkerFx *fx = data;

    fx->sprite->oam.bits.priority = Sub_08020DB0(ENTITY_GS(entity));
    if (fx->script != NULL)
        SpriteAnimOffset_Update(fx->sprite, fx->script, OFFSET_MODE_FLIP_XY);
    if (fx->callback == NULL)
    {
        entity->x = fx->origin.x + fx->offset.x;
        entity->y = fx->origin.y + fx->offset.y;
        Sub_0807EADC(entity, fx->sprite);
        if (Sub_080215D4(Sub_08011720(ENTITY_GS(entity)), 0x497))
            fx->sprite->hidden = 1;
    }
    else
    {
        fx->callback(entity, fx->sprite, fx->callbackData);
    }
}

// 0x080809C4
void Sub_080809C4(struct Entity *entity, MarkerFunc callback)
{
    ((struct MarkerFx *)Sub_0807E634(entity))->callback = callback;
}

// 0x080809D4
struct Entity *Sub_080809D4(s32 x, s32 y, s32 facing, s32 anim)
{
    struct Entity *entity = Sub_0807E46C(&gUnk_0838E484, x, y, facing, 0);

    if (entity != NULL)
        Sub_08080A0C(entity, anim);
    return entity;
}

// 0x08080A0C
void Sub_08080A0C(struct Entity *entity, s32 anim)
{
    struct MarkerFx *fx = Sub_0807E634(entity);
    const struct AnimOffsetCmd *script = gUnk_0838E4CC[anim];

    fx->script = script;
    SpriteAnim_Start(fx->sprite, 0, 0);
    SpriteAnimOffset_ApplyFrame(fx->sprite, script, OFFSET_MODE_FLIP_XY);
}

// 0x08080A40
void Sub_08080A40(struct Entity *entity, s32 x, s32 y)
{
    struct MarkerFx *fx = Sub_0807E634(entity);

    fx->offset.x = x;
    fx->offset.y = y;
}

// 0x08080A54
void Sub_08080A54(struct Entity *entity, s32 x, s32 y)
{
    struct MarkerFx *fx = Sub_0807E634(entity);

    fx->origin.x = x;
    fx->origin.y = y;
}

// 0x08080A68
struct SpriteObj *Sub_08080A68(struct Entity *entity)
{
    return ((struct MarkerFx *)Sub_0807E634(entity))->sprite;
}

// 0x08080A74
void Sub_08080A74(struct Player *player)
{
    struct Vec2s pos;

    if (Sub_080177BC(player) != 0)
    {
        Sub_08011834(player, &pos);
        Sub_0807E46C(&gUnk_0838E514, pos.x, pos.y + 8, 0, 0);
    }
}

// 0x08080AB0
bool32 Sub_08080AB0(struct Entity *entity, void *data)
{
    struct DrillFx *fx = data;

    fx->sprite = Sub_0807E8E4(&gUnk_0838D7F8, entity->x, entity->y, 149);
    if (fx->sprite != NULL)
    {
        if (Sub_0807E9C0(fx->sprite, 3))
        {
            fx->script = gUnk_0838E4DC;
            SpriteAnimOffset_ApplyFrame(fx->sprite, fx->script, OFFSET_MODE_RAW);
            SpriteAffine_SetParams(ENTITY_MATRIX(fx->sprite), 0x100, 0x100, 0x4000);
            SpriteAffine_ApplyInverse(ENTITY_MATRIX(fx->sprite));
            Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
            return TRUE;
        }
        Sub_0807E98C(fx->sprite);
    }
    return FALSE;
}

// 0x08080B2C
void Sub_08080B2C(struct Entity *entity, struct DrillFx *fx)
{
    SpriteMatrix_Free(ENTITY_MATRIX(fx->sprite));
    Sub_0807E98C(fx->sprite);
}

// 0x08080B4C
void Sub_08080B4C(struct Entity *entity, struct DrillFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    SpriteMatrix_Free(ENTITY_MATRIX(fx->sprite));
    Sub_0807E98C(fx->sprite);
}

// 0x08080B74
void Sub_08080B74(struct Entity *entity, void *data)
{
    struct DrillFx *fx = data;

    fx = data; // FAKEMATCH: repeated assignments keep the argument in its own register
    fx->sprite = Sub_0807E8E4(&gUnk_0838D7F8, entity->x, entity->y, 149);
    if (fx->sprite == NULL)
        goto fail;
    if (!Sub_0807E9C0(fx->sprite, 3))
    {
        Sub_0807E98C(fx->sprite);
    fail:
        Sub_0807E5AC(entity);
        return;
    }
    fx = data;
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, fx->script, OFFSET_MODE_RAW);
    SpriteAffine_SetParams(ENTITY_MATRIX(fx->sprite), 0x100, 0x100, 0x4000);
    SpriteAffine_ApplyInverse(ENTITY_MATRIX(fx->sprite));
    Sub_0807EADC(entity, fx->sprite);
}

// 0x08080BFC
void Sub_08080BFC(struct Entity *entity, struct DrillFx *fx)
{
    SpriteAnimOffset_Update(fx->sprite, fx->script, OFFSET_MODE_FLIP_XY);
    Sub_0807EADC(entity, fx->sprite);
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E4B4(entity);
}

// 0x08080C28
bool32 Sub_08080C28(struct Entity *entity, struct SmokeFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838E588, entity->x, entity->y, 127);
    if (fx->sprite == NULL)
        return FALSE;
    fx->script = gUnk_0838E56C;
    SpriteAnim_Start(fx->sprite, 0, 0);
    SpriteAnim_ApplyFrame(fx->sprite, fx->script);
    SpriteAffine_ApplyInverse(ENTITY_MATRIX(fx->sprite));
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    return TRUE;
}

// 0x08080C84
void Sub_08080C84(struct Entity *entity, struct SmokeFx *fx)
{
    Sub_0807E98C(fx->sprite);
}

// 0x08080C90
void Sub_08080C90(struct Entity *entity, struct SmokeFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x08080CA8
void Sub_08080CA8(struct Entity *entity, struct SmokeFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838E588, entity->x, entity->y, 127);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnim_ApplyFrame(fx->sprite, fx->script);
    SpriteAffine_ApplyInverse(ENTITY_MATRIX(fx->sprite));
    Sub_0807EADC(entity, fx->sprite);
}

// 0x08080D04
void Sub_08080D04(struct Entity *entity, struct SmokeFx *fx)
{
    Sub_0807EADC(entity, fx->sprite);
    SpriteAnim_Update(fx->sprite, fx->script);
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E4B4(entity);
}

// 0x08080D2C
bool32 Sub_08080D2C(struct Entity *entity, struct SmokeEmitter *emitter)
{
    emitter->step = 3;
    return TRUE;
}

// 0x08080D34
void Sub_08080D34(struct Entity *entity, void *data)
{
    struct SmokeEmitter *emitter = data;
    struct Vec2s pos;
    const struct Vec2s *offset;

    if (!Sub_080303E0(ENTITY_GS(entity), 0x10))
    {
        Sub_0807E4B4(entity);
        return;
    }
    if (Sub_080118A8(ENTITY_GS(entity)) != 39)
    {
        emitter->step = 3;
        emitter->timer = 0;
        return;
    }
    if (++emitter->timer >= gUnk_0838E5BC[emitter->step])
    {
        Sub_0802E7C4(ENTITY_GS(entity), &pos);
        offset = &gUnk_0838E5D4[Sub_080119D4(Sub_08011720(ENTITY_GS(entity)))];
        Sub_0807E46C(&gUnk_0838E594, pos.x + offset->x, pos.y + offset->y, 0, 0);
        emitter->timer = 0;
        emitter->step++;
        if (gUnk_0838E5BC[emitter->step] < 0)
            emitter->step = 0;
    }
}
