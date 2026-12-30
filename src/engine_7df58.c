#include "engine_7df58.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern s32 Div(s32 num, s32 denom);
extern s32 Mod(s32 num, s32 denom);
extern void *memset(void *dst, int value, unsigned long size);
extern u16 Sub_08048684(void);                              // Alloc 16 OBJ tiles
extern void Sub_0804869C(u16 tileNum);                      // Free them

#define CLEAR_SPRITE(sprite) Sprite_Clear((struct Sprite *)(sprite))
#define SET_TILE(sprite, tile) Sprite_SetTileNum((struct Sprite *)(sprite), tile)

#define OBJ_TILE(offset)     ((void *)(VRAM + 0x10000 + (offset)))

// 0x0807DF58
s32 Sub_0807DF58(struct HpGauge *gauge)
{
    switch (gauge->step)
    {
    case 0:
        if (++gauge->timer > 20)
        {
            gauge->timer = 0;
            gauge->startX = gauge->x;
            gauge->startY = gauge->y;
            gauge->step++;
        }
        break;
    case 1:
        if (gauge->startX < 120)
        {
            gauge->x -= 12;
            if (gauge->x < gauge->startX - 160)
                gauge->step++;
        }
        else
        {
            gauge->x += 12;
            if (gauge->x > gauge->startX + 160)
                gauge->step++;
        }
        Sub_0807E3CC(gauge, gauge->x, gauge->y);
        break;
    case 2:
        return 6;
    }
    return 5;
}

// 0x0807DFE4
s32 Sub_0807DFE4(struct HpGauge *gauge)
{
    return 6;
}

// 0x0807DFE8
s32 Sub_0807DFE8(struct HpGauge *gauge)
{
    if (++gauge->timer > 30)
        return 6;
    return 5;
}

// 0x0807E004
void Sub_0807E004(struct Task *task, struct HpGauge *gauge)
{
    Sub_0807E224(gauge);
}

// 0x0807E010
void Sub_0807E010(struct Task *task, struct HpGauge *gauge)
{
    Sub_0807E114(gauge);
    Sub_0807E3CC(gauge, gauge->x, gauge->y);
    if (gauge->state == 0)
        Sub_0807E26C(gauge, gauge->timer);
    else
        Sub_0807E26C(gauge, gauge->pixels);
}

// 0x0807E048
s32 Sub_0807E048(struct GameState *gs, u32 width, s32 maxHp, s32 hp, u32 kind)
{
    s32 i;
    struct HpGauge *gauge;

    for (i = 0; i < HP_GAUGE_COUNT; i++)
    {
        if (gUnk_030019B8[i] == NULL)
            break;
    }
    if (i == HP_GAUGE_COUNT)
        return -1;
    gauge = AllocZeroed(sizeof(struct HpGauge));
    gauge->gs = gs;
    gauge->maxHp = maxHp;
    gauge->hp = hp;
    gauge->width = width;
    gauge->kind = kind;
    gauge->targetPixels = gauge->pixels = Sub_0807E414(gauge, hp);
    gauge->state = 0;
    gUnk_030019B8[i] = gauge;
    return i;
}

// 0x0807E0C8
void Sub_0807E0C8(struct Task *task, struct HpGauge *gauge)
{
    s32 i;

    Sub_0807E224(gauge);
    Free(gauge);
    Task_Destroy(task);
    for (i = 0; i < HP_GAUGE_COUNT; i++)
    {
        if (gUnk_030019B8[i] == gauge)
        {
            gUnk_030019B8[i] = NULL;
            break;
        }
    }
}

// 0x0807E114
void Sub_0807E114(struct HpGauge *gauge)
{
    s32 spriteCount;
    s32 blockCount;
    s32 i;
    s32 index;

    spriteCount = Div(gauge->width + 2, 4);
    if (spriteCount <= 4 || Mod(gauge->width, 4) != 0)
        spriteCount++;
    blockCount = Div(spriteCount, 2);
    if (blockCount <= 0 || Mod(spriteCount, 2) != 0)
        blockCount++;
    for (i = 0; i < spriteCount; i++)
        gauge->sprites[i] = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_083845A0, 80, 80, 24);
    for (i = 0; i < blockCount; i++)
    {
        gauge->tileNums[i] = Sub_08048684();
        Dma_RequestFill(0, OBJ_TILE(gauge->tileNums[i] * 32), 0x200, DMA_REQUEST_32BIT);
    }
    index = 0;
    for (i = 0; i < blockCount; i++)
    {
        SET_TILE(gauge->sprites[index], gauge->tileNums[i]);
        index++;
        if (index == spriteCount)
            break;
        SET_TILE(gauge->sprites[index], gauge->tileNums[i] + 8);
        index++;
        if (index == spriteCount)
            break;
    }
    gauge->blockCount = blockCount;
    gauge->spriteCount = spriteCount;
}

// 0x0807E224
void Sub_0807E224(struct HpGauge *gauge)
{
    s32 i;

    for (i = 0; i < gauge->blockCount; i++)
        Sub_0804869C(gauge->tileNums[i]);
    for (i = 0; i < gauge->spriteCount; i++)
        CLEAR_SPRITE(gauge->sprites[i]);
}

// 0x0807E26C
void Sub_0807E26C(struct HpGauge *gauge, s32 pixels)
{
    const u8 *gfx = gUnk_08384598[gauge->kind];
    s32 filled = 0;
    s32 done = 0;
    s32 tile = 1;
    s32 offset;
    s32 frame;
    s32 lower;
    s32 i;

    for (i = 0; i < gauge->width; i++)
    {
        offset = gauge->tileNums[Div(tile, 8)];
        if ((tile & 7) < 4)
        {
            offset += tile & 3;
        }
        else
        {
            lower = offset + 8;
            offset = lower + (tile & 3);
        }
        offset *= 32;
        filled += 8;
        if (done == 1)
        {
            frame = 1;
        }
        else if (filled <= pixels)
        {
            frame = 9;
        }
        else
        {
            s32 end = pixels + 8;

            frame = end - filled;
            if (tile == 1 && frame == 0 && pixels > 0)
                frame = 1;
            frame++;
            done = 1;
        }
        Sprite_QueueTileCopy(&gfx[frame * 64], OBJ_TILE(offset), 32);
        Sprite_QueueTileCopy(&gfx[frame * 64 + 32], OBJ_TILE(offset + 0x80), 32);
        tile++;
    }
    offset = gauge->tileNums[Div(tile, 8)];
    if ((tile & 7) < 4)
    {
        offset += tile & 3;
    }
    else
    {
        lower = offset + 8;
        offset = lower + (tile & 3);
    }
    offset *= 32;
    Sprite_QueueTileCopy(&gfx[10 * 64], OBJ_TILE(offset), 32);
    Sprite_QueueTileCopy(&gfx[10 * 64 + 32], OBJ_TILE(offset + 0x80), 32);
    offset = gauge->tileNums[0] * 32;
    Sprite_QueueTileCopy(gfx, OBJ_TILE(offset), 32);
    Sprite_QueueTileCopy(gfx + 32, OBJ_TILE(offset + 0x80), 32);
}

// 0x0807E3CC
void Sub_0807E3CC(struct HpGauge *gauge, s32 x, s32 y)
{
    s32 i;

    gauge->x = x;
    gauge->y = y;
    x -= (gauge->width + 2) * 4;
    for (i = 0; i < gauge->spriteCount; i++)
    {
        gauge->sprites[i]->x = x + 16 + i * 32;
        gauge->sprites[i]->y = y + gauge->offsetY;
    }
}

// 0x0807E414
s32 Sub_0807E414(struct HpGauge *gauge, s32 hp)
{
    s32 scaled = hp * 8;
    s32 pixels = Div(gauge->width * scaled, gauge->maxHp);

    if (pixels == 0 && hp > 0)
        pixels = 1;
    return pixels;
}

// 0x0807E43C
struct Entity *Sub_0807E43C(void)
{
    return gUnk_02036164;
}

// 0x0807E444
void Sub_0807E444(void)
{
    gUnk_02039164 = 0;
    gUnk_02039168 = 0;
    memset(Sub_0807E43C(), 0, sizeof(gUnk_02036164));
}

// 0x0807E46C
struct Entity *Sub_0807E46C(const struct EntityTemplate *tpl, s32 x, s32 y, u32 arg, u32 arg2)
{
    struct Entity *entity = Sub_0807E7BC();

    if (entity != NULL && Sub_0807E734(entity, tpl, x, y, arg, arg2))
    {
        Sub_0807E7E8();
        return entity;
    }
    return NULL;
}

// 0x0807E4B4
void Sub_0807E4B4(struct Entity *entity)
{
    if (entity->destroy != NULL)
        entity->destroy(entity, entity->data);
    Sub_0807E5AC(entity);
    Sub_0807E7E8();
}

// 0x0807E4DC
void Sub_0807E4DC(void)
{
    struct Entity *entity = Sub_0807E43C();
    s32 i;

    for (i = 0; i < ENTITY_COUNT; i++, entity++)
    {
        if (entity->flags & ENTITY_FLAG_IN_USE)
            Sub_0807E4B4(entity);
    }
}

// 0x0807E508
bool32 Sub_0807E508(void)
{
    struct Entity *entity;

    Sub_0807E8B8();
    entity = Sub_0807E890();
    if (entity == NULL)
        return FALSE;
    Sub_0807E658(entity);
    Sub_0807E5AC(entity);
    return TRUE;
}

// 0x0807E530
void Sub_0807E530(void)
{
    struct Entity *entity = Sub_0807E43C();
    s32 i;

    for (i = 0; i < ENTITY_COUNT; i++, entity++)
    {
        if (entity->flags & ENTITY_FLAG_IN_USE)
        {
            entity->suspend(entity, entity->data);
            entity->flags |= ENTITY_FLAG_SUSPENDED;
        }
    }
    Sub_0807E7E8();
}

// 0x0807E56C
void Sub_0807E56C(void)
{
    struct Entity *entity = Sub_0807E43C();
    s32 i;

    for (i = 0; i < ENTITY_COUNT; i++, entity++)
    {
        if (entity->flags & ENTITY_FLAG_IN_USE)
        {
            entity->resume(entity, entity->data);
            entity->flags &= ~ENTITY_FLAG_SUSPENDED;
        }
    }
    Sub_0807E7E8();
}

// 0x0807E5AC
void Sub_0807E5AC(struct Entity *entity)
{
    entity->flags = 0;
    memset(entity->data, 0, sizeof(entity->data));
    Task_Destroy(ENTITY_TASK(entity));
}

// 0x0807E5CC
void Sub_0807E5CC(struct Entity *entity, u32 flags)
{
    entity->flags |= flags;
}

// 0x0807E5D4
void Sub_0807E5D4(struct Entity *entity, u32 flags)
{
    entity->flags &= ~flags;
}

// 0x0807E5DC
void Sub_0807E5DC(struct Entity *entity, u32 flags)
{
    entity->flags = (entity->flags & ENTITY_FLAGS_INTERNAL) | flags;
}

// 0x0807E5EC
u32 Sub_0807E5EC(struct Entity *entity, u32 flags)
{
    return entity->flags & flags;
}

// 0x0807E5F4
u32 Sub_0807E5F4(struct Entity *entity)
{
    return entity->flags;
}

// 0x0807E5F8
void Sub_0807E5F8(struct Entity *entity, u32 lockMask)
{
    entity->id |= lockMask;
}

// 0x0807E600
void Sub_0807E600(struct Entity *entity, u32 lockMask)
{
    entity->id &= ~lockMask;
}

// 0x0807E608
void Sub_0807E608(struct Entity *entity, u32 lockMask)
{
    entity->id = lockMask;
}

// 0x0807E60C
u32 Sub_0807E60C(struct Entity *entity, u32 lockMask)
{
    return entity->id & lockMask;
}

// 0x0807E614
u32 Sub_0807E614(struct Entity *entity)
{
    return entity->id;
}

// 0x0807E618
u32 Sub_0807E618(struct Entity *entity)
{
    return entity->state;
}

// 0x0807E61C
void Sub_0807E61C(struct Entity *entity, u32 state)
{
    entity->state = state;
}

// 0x0807E620
u32 Sub_0807E620(struct Entity *entity)
{
    return entity->unk1C;
}

// 0x0807E624
void Sub_0807E624(struct Entity *entity, u32 arg2)
{
    entity->unk1C = arg2;
}

// 0x0807E628
u32 Sub_0807E628(struct Entity *entity)
{
    return *(u32 *)entity->unk1C;
}

// 0x0807E630
struct GameState *Sub_0807E630(struct Entity *entity)
{
    return ENTITY_GS(entity);
}

// 0x0807E634
void *Sub_0807E634(struct Entity *entity)
{
    return entity->data;
}

// 0x0807E638
void Sub_0807E638(struct Entity *entity, EntityFunc func)
{
    entity->update = func;
}

// 0x0807E640
void Sub_0807E640(struct Entity *entity, EntityFunc func)
{
    entity->suspend = func;
}

// 0x0807E648
void Sub_0807E648(struct Entity *entity, EntityFunc func)
{
    entity->resume = func;
}

// 0x0807E650
void Sub_0807E650(struct Entity *entity, EntityFunc func)
{
    entity->destroy = func;
}

// 0x0807E658
void Sub_0807E658(struct Entity *entity)
{
    if (entity->destroy != NULL)
        entity->destroy(entity, entity->data);
}

// 0x0807E674
void Sub_0807E674(struct Entity *entity)
{
    entity->update(entity, entity->data);
}

// 0x0807E688
void Sub_0807E688(struct Entity *entity, u32 order)
{
    entity->unk08 = order;
    Sub_0807E7E8();
}

// 0x0807E694
struct Entity *Sub_0807E694(EntityFunc update)
{
    s32 i = 0;
    struct Entity *entity = Sub_0807E43C();

    for (; i < ENTITY_COUNT; entity++, i++)
    {
        if ((entity->flags & ENTITY_FLAG_IN_USE) && entity->update == update)
            return entity;
    }
    return NULL;
}

// 0x0807E6CC
void Sub_0807E6CC(struct Task *task, struct Entity *entity)
{
    if (!(entity->flags & ENTITY_FLAG_IN_USE))
    {
        Sub_0807E5AC(entity);
        return;
    }
    if (entity->flags & ENTITY_FLAG_SUSPENDED)
        return;
    if (Sub_0800B234(ENTITY_GS(entity), 0xFFFF))
    {
        if (entity->flags & ENTITY_FLAG_LOCK_ANY)
        {
            if (Sub_0800B234(ENTITY_GS(entity), (u16)entity->id))
                return;
        }
        else
        {
            if (!Sub_0800B234(ENTITY_GS(entity), (u16)entity->id))
                return;
        }
    }
    entity->update(entity, entity->data);
}

// 0x0807E734
bool32 Sub_0807E734(struct Entity *entity, const struct EntityTemplate *tpl, s32 x, s32 y, u32 arg, u32 arg2)
{
    struct Task *task = Task_Create((TaskFunc)Sub_0807E6CC, entity, tpl->unk10);

    entity->unk20 = (u32)task;
    if (task != NULL)
    {
        entity->flags = tpl->flags | ENTITY_FLAG_IN_USE | ENTITY_FLAG_INIT;
        entity->id = tpl->id;
        entity->unk08 = tpl->unk0C;
        entity->state = 0;
        entity->x = x;
        entity->y = y;
        entity->paletteNum = arg;
        entity->unk1C = arg2;
        entity->unk24 = (u32)GameState_Get();
        *(struct EntityFuncs *)&entity->init = *(const struct EntityFuncs *)&tpl->init;
        if (entity->init(entity, entity->data))
        {
            entity->flags &= ~ENTITY_FLAG_INIT;
            return TRUE;
        }
        Sub_0807E5AC(entity);
    }
    return FALSE;
}

// 0x0807E7BC
struct Entity *Sub_0807E7BC(void)
{
    s32 i = 0;
    struct Entity *entity = Sub_0807E43C();

    do
    {
        if (!(entity->flags & ENTITY_FLAG_IN_USE))
            return entity;
        i++;
        entity++;
    } while (i < ENTITY_COUNT);
    return NULL;
}

// 0x0807E7E8
void Sub_0807E7E8(void)
{
    gUnk_02039168 = 1;
}

// 0x0807E7F4
void Sub_0807E7F4(void)
{
    s32 i;
    struct Entity *entity;
    struct Entity **list;
    u32 order;
    s32 j;

    i = 0;
    gUnk_02039164 = i;
    entity = Sub_0807E43C();
    list = gUnk_02039064;
    for (i = 0; i < ENTITY_COUNT; i++, entity++)
    {
        if ((entity->flags & ENTITY_FLAG_IN_USE) && entity->unk08 != 0
         && !(entity->flags & (ENTITY_FLAG_INIT | ENTITY_FLAG_SUSPENDED)))
        {
            *list = entity;
            list++;
            gUnk_02039164++;
        }
    }
    if (gUnk_02039164 > 1)
    {
        list = gUnk_02039064;
        for (i = 1; i < gUnk_02039164; i++)
        {
            struct Entity *moved = list[i];

            order = moved->unk08;
            j = i - 1;
            while (j >= 0)
            {
                if (list[j]->unk08 <= order)
                    break;
                list[j + 1] = list[j];
                j--;
            }
            list[j + 1] = moved;
        }
    }
}

// 0x0807E890
struct Entity *Sub_0807E890(void)
{
    if (gUnk_02039164 <= 0)
        return NULL;
    gUnk_02039164--;
    return gUnk_02039064[gUnk_02039164];
}

// 0x0807E8B8
void Sub_0807E8B8(void)
{
    if (gUnk_02039168 == 1)
    {
        Sub_0807E7F4();
        gUnk_02039168 = 0;
    }
}

// 0x0807E8D4
bool32 Sub_0807E8D4(struct Entity *entity, void *data)
{
    return TRUE;
}

// 0x0807E8D8
void Sub_0807E8D8(struct Entity *entity, void *data)
{
}

// 0x0807E8DC
void Sub_0807E8DC(struct Entity *entity, void *data)
{
}

// 0x0807E8E0
void Sub_0807E8E0(struct Entity *entity, void *data)
{
}

// 0x0807E8E4
struct SpriteObj *Sub_0807E8E4(const struct EntitySpriteTemplate *tpl, s32 x, s32 y, u32 priority)
{
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&tpl->sprite, x, y, priority);
    u16 tileCount;

    if (sprite != NULL)
    {
        tileCount = tpl->tileCount;
        sprite->tileNum = Sub_0807E954(&tileCount);
        if (sprite->tileNum != SPRITE_TILES_NONE)
        {
            sprite->oam.bits.tileNum = sprite->tileNum;
            sprite->useCamera = 1;
            sprite->tileCount = tileCount;
            sprite->vramAllocated = 1;
            sprite->tiles = tpl->tiles;
            return sprite;
        }
        CLEAR_SPRITE(sprite);
    }
    return NULL;
}

// 0x0807E954
u16 Sub_0807E954(u16 *tileCount)
{
    if (*tileCount < 16)
        *tileCount = 16;
    else if (*tileCount & 15)
        *tileCount = (*tileCount & 0xFFF0) + 16;
    return Sub_080065D0(0x19C, 0x264, *tileCount);
}

// 0x0807E98C
void Sub_0807E98C(struct SpriteObj *sprite)
{
    if (sprite->vramAllocated == 1)
        Sub_080066B8(sprite->tileNum, sprite->tileCount);
    CLEAR_SPRITE(sprite);
}

// 0x0807E9AC
u8 Sub_0807E9AC(void)
{
    return SpriteMatrix_AllocRange(6, 26);
}

// 0x0807E9C0
bool32 Sub_0807E9C0(struct SpriteObj *sprite, u8 affineMode)
{
    u8 matrixNum = Sub_0807E9AC();

    if (matrixNum == SPRITE_MATRIX_NONE)
        return FALSE;
    sprite->oam.bits.affineMode = affineMode;
    sprite->oam.bits.matrixNum = matrixNum;
    Sprite_UpdateCenter(sprite);
    return TRUE;
}

// 0x0807EA14
void Sub_0807EA14(struct Entity *entity, struct SpriteObj *sprite)
{
    sprite->x = entity->x;
    sprite->y = entity->y;
}

// 0x0807EA20
bool32 Sub_0807EA20(struct SpriteObj *sprite)
{
    s16 x;
    s16 y;
    struct
    {
        struct Vec2s y;
        struct Vec2s x;
    } range;

    Sprite_GetScreenPos(sprite, &x, &y);
    range.x.x = x;
    range.x.y = x - (u16)sprite->centerX * 2;
    range.y.x = y;
    range.y.y = y - (u16)sprite->centerY * 2;
    if (range.x.x >= 240 || range.x.y < 0 || range.y.x >= 160 || range.y.y < 0)
        return FALSE;
    return TRUE;
}

// 0x0807EAA0
bool32 Sub_0807EAA0(struct SpriteObj *sprite)
{
    bool32 visible = Sub_0807EA20(sprite);

    sprite->hidden = 0;
    if (!visible)
        sprite->hidden = 1;
    return visible;
}

// 0x0807EAC0
bool32 Sub_0807EAC0(struct SpriteObj *sprite)
{
    bool32 visible = Sub_0807EA20(sprite);

    if (!visible)
        sprite->hidden = 1;
    return visible;
}

// 0x0807EADC
bool32 Sub_0807EADC(struct Entity *entity, struct SpriteObj *sprite)
{
    Sub_0807EA14(entity, sprite);
    return Sub_0807EAA0(sprite);
}

// 0x0807EAF0
bool32 Sub_0807EAF0(struct Entity *entity, struct SpriteObj *sprite)
{
    Sub_0807EA14(entity, sprite);
    return Sub_0807EAC0(sprite);
}

// 0x0807EB04
void Sub_0807EB04(struct SpriteObj *sprite, const struct SpriteAnimState *state, const struct AnimCmd *anim)
{
    SpriteAnim_RestoreState(sprite, state);
    SpriteAnim_ApplyFrame(sprite, anim);
}

// 0x0807EB1C
void Sub_0807EB1C(struct SpriteObj *sprite, const struct SpriteAnimState *state, const struct AnimOffsetCmd *anim, s32 mode)
{
    SpriteAnim_RestoreState(sprite, state);
    SpriteAnimOffset_ApplyFrame(sprite, anim, mode);
}
