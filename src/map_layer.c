#include "map_layer.h"

struct DelayedTaskState
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ u8 timer;
};

struct LaunchState
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ u32 unk4;
    /* 0x8 */ s8 speedX;
    /* 0x9 */ s8 speedY;
};

#define CPU_SET_FILL (1 << 24)

#define CpuFill16(value, dest, size)                          \
{                                                             \
    vu16 tmp = value;                                         \
    CpuSet((void *)&tmp, dest, CPU_SET_FILL | ((size) / 2));  \
}

#define ABS(x) ((x) >= 0 ? (x) : -(x))

// Sign-magnitude speed helpers
#define SPEED_TO_INT(dest, speed)      \
{                                      \
    dest = (speed) & SPEED_MASK;       \
    if ((speed) & SPEED_SIGN)          \
        dest = -dest;                  \
}

#define SPEED_ADD(dest, speed)         \
{                                      \
    if ((speed) & SPEED_SIGN)          \
        dest -= (speed) & SPEED_MASK;  \
    else                               \
        dest += (speed) & SPEED_MASK;  \
}

void CpuSet(const void *src, void *dst, u32 control);
void LZ77UnCompWram(const void *src, void *dst);
s32 Mod(s32 num, s32 denom);
void *memset(void *dst, int value, unsigned long size);

s32 Sub_0807E508(void);
void Sub_08011728(struct SpriteObj *sprite, s16 *x, s16 *y);
s32 Sub_0800FC14(struct SpriteObj *sprite, s16 x, s16 y);
void Sub_0800CB9C(void *arg0, u32 arg1);
void Sub_0800B254(struct SpriteObj *sprite, u32 arg1);
void Sub_0800B260(struct SpriteObj *sprite, u32 arg1);
struct SpriteObj *Sub_080117D4(struct SpriteObj *sprite);
struct SpriteObj *Sub_080117E8(struct SpriteObj *sprite);
u8 Sub_0800E14C(struct SpriteObj *sprite, s16 *dx);
void Sub_0800E17C(s16 dx, s16 dy);
void Sub_08010B58(struct MapOffset *out);
void Sub_08012BAC(struct MapOffset *out, u32 arg1, u32 arg2);
s32 Sub_08015D54(struct MapLayer *layer, u16 position);
void Sub_08018E94(const u16 *palette, u16 offset, u32 size);

void Sub_08006E58(struct Task *task, void *arg);
void Sub_08006E5C(struct Task *task, void *arg);
void Sub_08006F14(struct Task *task, void *arg);
void Sub_08006F78(struct Task *task, struct LaunchState *state);
void Task_FreeArg(struct Task *task, void *arg);

// 0x08006C48
void Sprite_ResetMatrix(u32 matrixNum)
{
    SpriteAffine_SetAndApply(matrixNum, 0x100, 0x100, 0);
    SpriteMatrix_Free(matrixNum);
}

// 0x08006C68
void Sprite_DisableAffine(struct SpriteObj *sprite)
{
    Sprite_ResetMatrix(sprite->oam.bits.matrixNum);
    sprite->oam.bits.affineMode = 0;
    Sprite_UpdateCenter(sprite);
}

// 0x08006C94
void SpriteAffine_SetAndApply(u32 matrixNum, s32 xScale, s32 yScale, u16 rotation)
{
    SpriteAffine_SetParams(matrixNum, xScale, yScale, rotation);
    SpriteAffine_Apply(matrixNum);
}

// 0x08006CBC
void Sprite_Destroy(struct SpriteObj *sprite)
{
    Sub_080066B8(sprite->tileNum, sprite->tileCount);
    Sprite_Clear((struct Sprite *)sprite);
}

// 0x08006CD4
struct SpriteObj *Sprite_CreateRetry(const struct SpriteTemplate *tpl, s16 x, s16 y, u8 priority)
{
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(tpl, x, y, priority);

    if (sprite == NULL)
    {
        if (!Sub_0807E508())
            return NULL;
        sprite = (struct SpriteObj *)Sprite_CreateWithAnim(tpl, x, y, priority);
    }
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

// 0x08006D28
struct SpriteObj *Sprite_CreateWithTileNum(const struct SpriteTemplate *tpl, s16 x, s16 y, u8 priority, u32 useCamera, u32 tileNum)
{
    struct SpriteObj *result;
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(tpl, x, y, priority);

    if (sprite != NULL)
    {
        SpriteAnim_Start(sprite, 0, 0);
        Sprite_SetTileNum((struct Sprite *)sprite, tileNum);
        sprite->useCamera = useCamera;
        result = sprite;
    }
    else
    {
        result = NULL;
    }
    return result;
}

// 0x08006D64
void Sprite_AllocObjTiles(struct SpriteObj *sprite, const void *tiles)
{
    // FAKEMATCH: the cast hides the u8 return type, which the original call site did not truncate to.
    s32 count = ((s32 (*)(u32, u32, u32))SpriteShape_GetTileCount)(sprite->oam.bits.shape, sprite->oam.bits.size, sprite->oam.bits.bpp);

    if (count < 16)
        count = 16;
    Sprite_AllocTiles((struct Sprite *)sprite, tiles, count, 0x19C, 0x264);
}

// 0x08006DA8
struct SpriteObj *Sprite_CreateRetryWithTiles(const struct SpriteTemplate *tpl, s16 x, s16 y, u8 priority, const void *tiles)
{
    struct SpriteObj *sprite = Sprite_CreateRetry(tpl, x, y, priority);

    Sprite_AllocObjTiles(sprite, tiles);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

// 0x08006DD8
struct SpriteObj *Sprite_CreateWithTiles(const struct SpriteTemplate *tpl, s16 x, s16 y, u8 priority, const void *tiles)
{
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(tpl, x, y, priority);

    Sprite_AllocObjTiles(sprite, tiles);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

// 0x08006E08
void Sub_08006E08(void)
{
}

// 0x08006E0C
void Sub_08006E0C(struct Task *task, void *arg)
{
    struct DelayedTaskState *state = arg;

    if (++state->timer > 60)
    {
        Task_Create(Sub_08006E58, state->sprite, 0x1801);
        Task_Create(Sub_08006E5C, state->sprite, 0x7FFF);
        Free(state);
        Task_Destroy(task);
    }
}

// 0x08006E58
void Sub_08006E58(struct Task *task, void *arg)
{
}

// 0x08006E5C
void Sub_08006E5C(struct Task *task, void *arg)
{
    struct SpriteObj *sprite = arg;
    s16 x;
    s16 y;
    s32 result;

    Sub_08011728(sprite, &x, &y);
    y -= 16;
    result = Sub_0800FC14(sprite, x, y);
    if (gUnk_020239D4)
    {
        if (result == 0)
            gUnk_020239D4 ^= 1;
    }
    else
    {
        if (result == 1)
            gUnk_020239D4 ^= 1;
    }
}

// 0x08006EAC
void Sub_08006EAC(void *arg0, u8 bg)
{
    Bg_CopyRectToTilemapRect(bg, gUnk_080FF02C, 0, 0, 32, 64, 0, 0, 32, 64, 13, 0, 0);
    Bg_CopyTilemapBufferToVram(bg);
    Bg_ChangeX(bg, -0x10000, 0);
    Bg_ChangeY(bg, 0, 0);
    Task_Create(Sub_08006F14, arg0, 0x600);
}

// 0x08006F14
void Sub_08006F14(struct Task *task, void *arg)
{
    u32 x = Bg_ChangeX(3, 0x100, 1);

    Bg_ChangeY(3, 0x80, 1);
    if (x >> 8 == 0)
    {
        Sub_0800CB9C(arg, 3);
        Task_Destroy(task);
    }
}

// 0x08006F4C
void Sub_08006F4C(struct SpriteObj *sprite)
{
    struct LaunchState *state;

    Sub_0800B254(sprite, 0x7F);
    state = AllocZeroed(sizeof(struct LaunchState));
    state->sprite = sprite;
    state->speedX = 6;
    Task_Create((TaskFunc)Sub_08006F78, state, 0x5000);
}

// 0x08006F78
void Sub_08006F78(struct Task *task, struct LaunchState *state)
{
    struct SpriteObj *spriteA = Sub_080117D4(state->sprite);
    struct SpriteObj *spriteB = Sub_080117E8(state->sprite);
    s16 x;
    s16 y;
    s16 dx;
    s16 dy;
    u8 hit;

    Sub_08011728(state->sprite, &x, &y);
    if (x - 16 < state->sprite->y)
    {
        spriteA->hidden = TRUE;
        spriteB->hidden = TRUE;
    }
    else
    {
        spriteA->hidden = FALSE;
        spriteB->hidden = FALSE;
    }
    dx = state->speedX;
    dy = state->speedY;
    hit = Sub_0800E14C(state->sprite, &dx);
    if (hit == 1 || hit == 2)
    {
        if (state->speedX < 0)
        {
            Sub_0800B260(state->sprite, 0x7F);
            Free(state);
            Task_Destroy(task);
            return;
        }
        state->speedX = -(state->speedX * 2);
    }
    Sub_0800E17C(dx, dy);
}

// 0x0800701C
void MapLayers_Reset(void)
{
    memset(gMapLayers, 0, sizeof(gMapLayers));
}

// 0x08007034
void MapLayers_Update(void)
{
    struct MapOffset shake;
    struct MapOffset offset;
    s32 i;
    u8 edges;

    Sub_08010B58(&shake);
    for (i = 0; i < MAP_LAYER_COUNT; i++)
    {
        if (gMapLayers[i].active)
        {
            edges = MapLayer_Scroll(&gMapLayers[i], &shake);
            if (edges)
                MapLayer_DrawEdges(&gMapLayers[i], edges, gMapLayers[i].halfBlocks);
        }
    }
    Sub_08012BAC(&offset, 0, 0);
    for (i = 0; i < MAP_LAYER_COUNT; i++)
    {
        if (gMapLayers[i].active)
            MapLayer_SyncBg(&gMapLayers[i], &offset);
    }
}

// 0x080070B4
void MapLayer_DrawAt(struct MapLayer *layer, s16 x, s16 y)
{
    s16 blockX;
    s16 blockY;
    s16 i;
    s16 j;
    s16 row;
    s16 col;
    u16 tileX;
    u16 tileY;

    layer->x = x;
    layer->y = y;
    blockX = layer->x / 16;
    blockY = layer->y / 16;
    tileX = 0;
    tileY = 0;
    for (j = 0; j < 10; j++)
    {
        row = Mod(blockY + j, layer->map->height);
        for (i = 0; i < 15; i++)
        {
            col = Mod(blockX + i, layer->map->width);
            MapLayer_DrawBlock(layer, col + row * layer->map->width, tileX, tileY);
            tileX += 2;
        }
        tileY += 2;
        tileX = 0;
    }
    layer->scrollX = layer->x % 16;
    layer->scrollY = layer->y % 16;
    if (!layer->halfBlocks)
    {
        MapLayer_DrawEdges(layer, MAP_EDGE_RIGHT | MAP_EDGE_BOTTOM, layer->halfBlocks);
    }
    else
    {
        MapLayer_DrawEdges(layer, MAP_EDGE_RIGHT | MAP_EDGE_BOTTOM, 0);
        MapLayer_DrawEdges(layer, MAP_EDGE_LEFT | MAP_EDGE_TOP, 0);
        MapLayer_DrawEdges(layer, MAP_EDGE_RIGHT | MAP_EDGE_BOTTOM, 1);
        MapLayer_DrawEdges(layer, MAP_EDGE_LEFT | MAP_EDGE_TOP, 1);
    }
}

// 0x080071F8
void MapLayer_DrawEdges(struct MapLayer *layer, u8 edges, u32 halfBlocks)
{
    s32 x = layer->x + layer->shakeX;
    s32 y = layer->y + layer->shakeY;
    u8 scrollY;
    u8 scrollX;
    s16 blockX;
    s16 blockY;
    s32 tileX;
    s32 tileY;
    s32 edgeX;

    scrollX = layer->scrollX;
    scrollY = layer->scrollY;
    scrollX += layer->shakeX;
    scrollY += layer->shakeY;
    if (edges & (MAP_EDGE_BOTTOM | MAP_EDGE_TOP))
    {
        if (!halfBlocks)
        {
            blockX = x / 16;
            if (edges & MAP_EDGE_BOTTOM)
            {
                blockY = Mod((y + 160) / 16, layer->map->height);
                tileY = scrollY - scrollY % 16 + 160;
                tileY /= 8;
                tileY %= 32;
            }
            else
            {
                blockY = (y - y % 16) / 16;
                tileY = scrollY - scrollY % 16;
                tileY /= 8;
                tileY %= 32;
            }
            tileX = scrollX - scrollX % 16;
            tileX /= 16;
            MapLayer_DrawLine(1, layer, blockX, blockY, tileX * 2, tileY);
        }
        else
        {
            blockX = x / 16;
            tileX = scrollX - scrollX % 16;
            tileX /= 16;
            if (edges & MAP_EDGE_BOTTOM)
            {
                blockY = Mod((y + 160) / 16, layer->map->height);
                tileY = scrollY - scrollY % 16 + 160;
                tileY /= 8;
                tileY %= 32;
                MapLayer_DrawLineHalf(3, x, layer, blockX, blockY, tileX * 2, tileY);
            }
            else
            {
                blockY = (y - y % 16) / 16;
                tileY = scrollY - scrollY % 16;
                tileY /= 8;
                tileY %= 32;
                MapLayer_DrawLineHalf(2, x, layer, blockX, blockY, tileX * 2, tileY);
            }
        }
    }
    if (edges & (MAP_EDGE_RIGHT | MAP_EDGE_LEFT))
    {
        if (!halfBlocks)
        {
            blockY = y / 16;
            if (edges & MAP_EDGE_RIGHT)
            {
                blockX = Mod((x + 240) / 16, layer->map->width);
                tileX = scrollX - scrollX % 16 + 240;
                tileX /= 8;
                tileX %= 32;
            }
            else
            {
                blockX = x / 16;
                tileX = scrollX - scrollX % 16;
                tileX /= 8;
                tileX %= 32;
            }
            tileY = scrollY - scrollY % 16;
            tileY /= 16;
            MapLayer_DrawLine(0, layer, blockX, blockY, tileX, tileY * 2);
        }
        else
        {
            blockY = y / 16;
            tileY = scrollY - scrollY % 16;
            tileY /= 16;
            if (edges & MAP_EDGE_RIGHT)
            {
                edgeX = x + 240;
                blockX = Mod(edgeX / 16, layer->map->width);
                tileX = scrollX - scrollX % 8 + 240;
                tileX /= 8;
                tileX %= 32;
                MapLayer_DrawLineHalf(1, edgeX, layer, blockX, blockY, tileX, tileY * 2);
            }
            else
            {
                edgeX = x;
                blockX = edgeX / 16;
                tileX = scrollX - scrollX % 8;
                tileX /= 8;
                tileX %= 32;
                MapLayer_DrawLineHalf(0, edgeX, layer, blockX, blockY, tileX, tileY * 2);
            }
        }
    }
}

// 0x08007550
u8 MapLayer_Scroll(struct MapLayer *layer, const struct MapOffset *shake)
{
    u8 edges = 0;
    s16 dx;
    s16 dy;
    s32 oldShakeX;
    s32 oldShakeY;
    s32 shakeDx;
    s32 shakeDy;

    MapLayer_StepScroll(layer, &dx, &dy);
    layer->x += dx;
    layer->y += dy;
    layer->scrollX += dx;
    layer->scrollY += dy;
    if (layer->wrap)
    {
        if (layer->x < layer->bounds.left)
            layer->x += layer->bounds.right;
        else if (layer->x > layer->bounds.right)
            layer->x -= layer->bounds.right;
        if (layer->y < layer->bounds.left) // compares against left, not top
            layer->y += layer->bounds.bottom;
        else if (layer->y > layer->bounds.bottom)
            layer->y -= layer->bounds.bottom;
    }
    else
    {
        if (layer->x < layer->bounds.left)
        {
            layer->scrollX -= layer->x;
            layer->x = layer->bounds.left;
        }
        else if (layer->x + 240 > layer->bounds.right)
        {
            layer->scrollX -= layer->x + 240 - layer->bounds.right;
            layer->x = layer->bounds.right - 240;
        }
        if (layer->y < layer->bounds.top)
        {
            layer->scrollY += layer->y - layer->bounds.top;
            layer->y = layer->bounds.top;
        }
    }

    oldShakeX = layer->shakeX;
    oldShakeY = layer->shakeY;
    layer->shakeX = shake->x;
    layer->shakeY = shake->y;
    if (shake->x + dx > 16)
        layer->shakeX -= shake->x + dx - 16;
    else if (shake->x + dx < -16)
        layer->shakeX += shake->x + dx + 16;
    if (shake->y + dy > 16)
        layer->shakeY -= shake->y + dy - 16;
    else if (shake->y + dy < -16)
        layer->shakeY += shake->y + dy + 16;
    if (!layer->wrap)
    {
        if (layer->x + 240 + layer->shakeX > layer->width)
            layer->shakeX -= (u8)(layer->x + layer->shakeX - (layer->width - 240));
        else if (layer->x + layer->shakeX < 0)
            layer->shakeX -= layer->x + layer->shakeX;
        if (layer->y + 160 + layer->shakeY > layer->height)
            layer->shakeY -= (u8)(layer->y + layer->shakeY - (layer->height - 160));
        else if (layer->y + layer->shakeY < 0)
            layer->shakeY -= layer->y + layer->shakeY;
    }

    shakeDx = layer->shakeX ? layer->shakeX : -oldShakeX;
    shakeDy = layer->shakeY ? layer->shakeY : -oldShakeY;
    if (dx + shakeDx > 0)
        edges |= MAP_EDGE_RIGHT;
    else if (dx + shakeDx < 0)
        edges |= MAP_EDGE_LEFT;
    if (dy + shakeDy > 0)
        edges |= MAP_EDGE_BOTTOM;
    else if (dy + shakeDy < 0)
        edges |= MAP_EDGE_TOP;
    return edges;
}

// 0x080077C4
void MapLayer_PeekScroll(struct MapLayer *layer, s16 *outX, s16 *outY)
{
    s32 x, y, autoX, autoY;
    s32 totalX, totalY;

    *outX = 0;
    *outY = 0;
    SPEED_TO_INT(x, layer->fracX);
    SPEED_TO_INT(y, layer->fracY);
    SPEED_TO_INT(autoX, layer->autoFracX);
    SPEED_TO_INT(autoY, layer->autoFracY);
    SPEED_ADD(x, layer->speedX);
    SPEED_ADD(y, layer->speedY);
    SPEED_ADD(autoX, layer->autoSpeedX);
    SPEED_ADD(autoY, layer->autoSpeedY);
    totalX = x + autoX;
    *outX = ABS(totalX) >> 8;
    totalY = y + autoY;
    *outY = ABS(totalY) >> 8;
    if (totalX < 0)
        *outX *= -1;
    if (totalY < 0)
        *outY *= -1;
}

// 0x080078EC
void MapLayer_StepScroll(struct MapLayer *layer, s16 *outX, s16 *outY)
{
    s32 x, y, autoX, autoY;
    s32 totalX, totalY;

    *outX = 0;
    *outY = 0;
    SPEED_TO_INT(x, layer->fracX);
    SPEED_TO_INT(y, layer->fracY);
    SPEED_TO_INT(autoX, layer->autoFracX);
    SPEED_TO_INT(autoY, layer->autoFracY);
    SPEED_ADD(x, layer->speedX);
    SPEED_ADD(y, layer->speedY);
    SPEED_ADD(autoX, layer->autoSpeedX);
    SPEED_ADD(autoY, layer->autoSpeedY);
    totalX = x + autoX;
    *outX = ABS(totalX) >> 8;
    totalY = y + autoY;
    *outY = ABS(totalY) >> 8;
    if (totalX < 0)
        *outX *= -1;
    if (totalY < 0)
        *outY *= -1;
    layer->fracX = ABS(x) & 0xFF;
    layer->fracY = ABS(y) & 0xFF;
    layer->autoFracX = ABS(autoX) & 0xFF;
    layer->autoFracY = ABS(autoY) & 0xFF;
    if (x < 0)
        layer->fracX |= SPEED_SIGN;
    if (y < 0)
        layer->fracY |= SPEED_SIGN;
    if (autoX < 0)
        layer->autoFracX |= SPEED_SIGN;
    if (autoY < 0)
        layer->autoFracY |= SPEED_SIGN;
    layer->speedX = 0;
    layer->speedY = 0;
}

// 0x08007A98
void MapLayer_SetSpeed(struct MapLayer *layer, u16 speed, u8 field)
{
    switch (field)
    {
    case 0:
        if ((s16)(speed & SPEED_MASK) > 0x1000)
            speed = (speed & SPEED_SIGN) + 0x1000;
        layer->speedX = speed;
        break;
    case 1:
        if ((s16)(speed & SPEED_MASK) > 0x1000)
            speed = (speed & SPEED_SIGN) + 0x1000;
        layer->speedY = speed;
        break;
    case 2:
        layer->autoSpeedX = speed;
        layer->autoFracX = 0;
        break;
    case 3:
        layer->autoSpeedY = speed;
        layer->autoFracY = 0;
        break;
    }
}

// 0x08007B14
void MapLayer_SyncBg(struct MapLayer *layer, const struct MapOffset *offset)
{
    u8 x;
    u8 y;

    x = layer->scrollX;
    x += layer->shakeX;
    y = layer->scrollY;
    y += layer->shakeY;
    Bg_CopyTilemapBufferToVram(layer->bg);
    Bg_ChangeX(layer->bg, x << 8, 0);
    Bg_ChangeY(layer->bg, y << 8, 0);
}

// 0x08007B6C
void MapLayer_SetMap(struct MapLayer *layer, const struct MapHeader *map)
{
    layer->map = map;
    layer->width = map->width * 16;
    layer->height = map->height * 16;
    MapLayer_ResetBounds(layer);
    MapLayer_ResetLimits(layer);
}

// 0x08007B94
void MapLayer_Init(struct MapLayer *layer, const struct MapHeader *map, u32 halfBlocks, u8 bg, u16 charBase, u16 screenBase, u8 unused)
{
    memset(layer, 0, sizeof(struct MapLayer));
    MapLayer_SetMap(layer, map);
    layer->halfBlocks = halfBlocks;
    layer->bg = bg;
    layer->tileVram = (void *)(VRAM + charBase * 0x4000);
    layer->mapVram = (void *)(VRAM + screenBase * 0x800);
    Gfx_SetDispReg(gBgHofsRegs[bg], 0);
    Gfx_SetDispReg(gBgVofsRegs[bg], 0);
    layer->linked = NULL;
    layer->isLinked = FALSE;
    layer->active = TRUE;
}

// 0x08007C4C
bool32 MapLayer_IsInside(const struct MapLayer *layer, const struct MapRect *rect)
{
    if (rect->left <= layer->x && rect->right >= layer->x + 240
     && rect->top <= layer->y && rect->bottom <= layer->y + 160)
        return TRUE;
    return FALSE;
}

// 0x08007C94
void MapLayer_GetFullRect(const struct MapLayer *layer, struct MapRect *out)
{
    out->top = 0;
    out->bottom = layer->height;
    out->left = 0;
    out->right = layer->width;
}

// 0x08007CA4
void MapLayer_GetMapRect(const struct MapLayer *layer, struct MapRect *out)
{
    out->top = layer->map->top;
    out->bottom = layer->map->bottom;
    out->left = layer->map->left;
    out->right = layer->map->right;
}

// 0x08007CB8
void MapLayer_ResetBounds(struct MapLayer *layer)
{
    layer->bounds.top = layer->map->top;
    layer->bounds.bottom = layer->map->bottom;
    layer->bounds.left = layer->map->left;
    layer->bounds.right = layer->map->right;
    if (layer->linked != NULL)
        layer->linked->bounds = layer->bounds;
}

// 0x08007CE0
void MapLayer_ResetLimits(struct MapLayer *layer)
{
    layer->limits.top = 0;
    layer->limits.bottom = layer->height;
    layer->limits.left = 0;
    layer->limits.right = layer->width;
    if (layer->linked != NULL)
        layer->linked->limits = layer->limits;
}

// 0x08007D04
void MapLayer_ResetRects(struct MapLayer *layer)
{
    MapLayer_ResetLimits(layer);
    MapLayer_ResetBounds(layer);
}

// 0x08007D18
void MapLayer_SetBounds(struct MapLayer *layer, const struct MapRect *rect)
{
    layer->bounds.left = (u16)rect->left & 0xFFF0;
    layer->bounds.right = (u16)rect->right & 0xFFF0;
    layer->bounds.top = (u16)rect->top & 0xFFF0;
    layer->bounds.bottom = (u16)rect->bottom & 0xFFF0;
    if (!layer->wrap)
    {
        if (layer->bounds.left < layer->limits.left)
            layer->bounds.left = layer->limits.left;
        if (layer->bounds.top < layer->limits.top)
            layer->bounds.top = layer->limits.top;
        if (layer->bounds.right > layer->limits.right)
            layer->bounds.right = layer->limits.right;
        if (layer->bounds.bottom > layer->limits.bottom)
            layer->bounds.bottom = layer->limits.bottom;
    }
    else
    {
        if (layer->bounds.left < layer->map->left)
            layer->bounds.left = layer->map->left;
        if (layer->bounds.top < layer->map->top)
            layer->bounds.top = layer->map->top;
        if (layer->bounds.right > layer->map->right)
            layer->bounds.right = layer->map->right;
        if (layer->bounds.bottom > layer->map->bottom)
            layer->bounds.bottom = layer->map->bottom;
    }
    if (layer->linked != NULL)
        layer->linked->bounds = layer->bounds;
}

// 0x08007DE8
void MapLayer_SetLimitsClamped(struct MapLayer *layer, const struct MapRect *rect)
{
    layer->limits.left = (u16)rect->left & 0xFFF0;
    layer->limits.right = (u16)rect->right & 0xFFF0;
    layer->limits.top = (u16)rect->top & 0xFFF0;
    layer->limits.bottom = (u16)rect->bottom & 0xFFF0;
    if (layer->limits.left < layer->map->left)
        layer->limits.left = layer->map->left;
    if (layer->limits.top < layer->map->top)
        layer->limits.top = layer->map->top;
    if (layer->limits.right > layer->map->right)
        layer->limits.right = layer->map->right;
    if (layer->limits.bottom > layer->map->bottom)
        layer->limits.bottom = layer->map->bottom;
    if (layer->linked != NULL)
        layer->linked->limits = layer->limits;
}

// 0x08007E6C
void MapLayer_SetLimits(struct MapLayer *layer, const struct MapRect *rect)
{
    layer->limits.left = (u16)rect->left & 0xFFF0;
    layer->limits.right = (u16)rect->right & 0xFFF0;
    layer->limits.top = (u16)rect->top & 0xFFF0;
    layer->limits.bottom = (u16)rect->bottom & 0xFFF0;
    if (layer->linked != NULL)
        layer->linked->limits = layer->limits;
}

// 0x08007EA8
void MapLayer_SetRects(struct MapLayer *layer, const struct MapRect *rect)
{
    MapLayer_SetLimitsClamped(layer, rect);
    MapLayer_SetBounds(layer, rect);
}

// 0x08007EC0
void MapLayer_GetBounds(const struct MapLayer *layer, struct MapRect *out)
{
    *out = layer->bounds;
}

// 0x08007ECC
void MapLayer_GetLimits(const struct MapLayer *layer, struct MapRect *out)
{
    *out = layer->limits;
}

// 0x08007ED8
bool32 MapLayer_HasCustomBounds(const struct MapLayer *layer)
{
    if (layer->bounds.left == layer->map->left && layer->bounds.right == layer->map->right
     && layer->bounds.top == layer->map->top && layer->bounds.bottom == layer->map->bottom)
        return FALSE;
    return TRUE;
}

// 0x08007F1C
bool32 MapLayer_HasCustomBoundsX(const struct MapLayer *layer)
{
    if (layer->bounds.left == layer->map->left || layer->bounds.right == layer->map->right)
        return FALSE;
    return TRUE;
}

// 0x08007F48
bool32 MapLayer_HasCustomBoundsY(const struct MapLayer *layer)
{
    if (layer->bounds.top == layer->map->top || layer->bounds.bottom == layer->map->bottom)
        return FALSE;
    return TRUE;
}

// 0x08007F74
void MapLayer_SetBlockBuffer(struct MapLayer *layer, u8 index)
{
    layer->blockBuffer = gMapBlockBuffers[index];
}

// 0x08007F8C
void MapLayer_LoadBlocks(struct MapLayer *layer)
{
    s32 i = 0;
    s32 x;
    s32 y;

    if (layer->blockBuffer != NULL)
    {
        if (!layer->isLinked)
        {
            LZ77UnCompWram(layer->map->blocks, layer->blockBuffer);
            for (y = 0; y < layer->map->height; y++)
            {
                for (x = 0; x < layer->map->width; x++)
                {
                    gMapBlocks[i] = layer->map->attributes[i] | (gBlockDurability[layer->map->attributes[i]] << 8);
                    i++;
                }
            }
        }
        else
        {
            LZ77UnCompWram(layer->map->linkedBlocks, layer->blockBuffer);
        }
    }
}

// 0x08008024
void MapLayer_ReloadBlocks(struct MapLayer *layer)
{
    if (layer->blockBuffer != NULL)
        LZ77UnCompWram(layer->map->blocks, layer->blockBuffer);
}

// 0x08008038
void MapLayer_DrawBlock(struct MapLayer *layer, u16 position, u16 tileX, u16 tileY)
{
    u16 tiles[4];
    s32 k;
    s16 i;
    s16 j;
    s16 x;
    s16 y;

    MapLayer_GetBlockTiles(layer, position, tiles);
    y = tileY;
    k = 0;
    for (i = 0; i < 2; i++)
    {
        x = tileX;
        for (j = 0; j < 2; j++)
        {
            Bg_CopyToTilemapRect(layer->bg, &tiles[k], x, y, 1, 1);
            x++;
            k++;
        }
        y++;
    }
}

// 0x080080D8
void MapLayer_GetBlockTiles(struct MapLayer *layer, u16 position, u16 *out)
{
    s32 k = 0;
    s32 block = Sub_08015D54(layer, position);
    const u16 *src;
    s32 i;
    s32 j;

    if (block & MAP_ALT_BLOCK)
    {
        block ^= MAP_ALT_BLOCK;
        src = layer->map->tileset->altBlocks[block];
    }
    else
    {
        src = layer->map->tileset->blocks[block];
    }
    for (i = 0; i < 2; i++)
    {
        for (j = 0; j < 2; j++)
        {
            out[k] = (*src & 0x3FF) | ((*src >> 10 & 1) << 10) | ((*src >> 11 & 1) << 11) | ((*src >> 12 & 15) << 12);
            src++;
            k++;
        }
    }
}

// 0x0800817C
void MapLayer_DrawLine(u8 isRow, struct MapLayer *layer, s16 blockX, s16 blockY, u16 tileX, u16 tileY)
{
    u16 tiles[4];
    s32 k = 0;
    u16 position;

    if (isRow == 1)
    {
        s32 i;

        for (i = 0; i < 16; i++)
        {
            position = Mod(blockX + i, layer->map->width) + blockY * layer->map->width;
            position = Mod(position, layer->map->width * layer->map->height);
            MapLayer_GetBlockTiles(layer, position, tiles);
            gMapScrollTiles[k] = tiles[0];
            gMapScrollTiles[k + 32] = tiles[2];
            k++;
            gMapScrollTiles[k] = tiles[1];
            gMapScrollTiles[k + 32] = tiles[3];
            k++;
        }
        Bg_CopyToTilemapRectWithPalette(layer->bg, gMapScrollTiles, tileX, tileY, 32, 2, 17);
    }
    else
    {
        s32 i;
        s32 j;

        for (i = 0; i < 11; i++)
        {
            position = blockX + (blockY + i) * layer->map->width;
            position = Mod(position, layer->map->width * layer->map->height);
            MapLayer_GetBlockTiles(layer, position, tiles);
            for (j = 0; j < 4; j++)
                gMapScrollTiles[k++] = tiles[j];
        }
        Bg_CopyToTilemapRectWithPalette(layer->bg, gMapScrollTiles, tileX, tileY, 2, 22, 17);
    }
}

// 0x08008304
void MapLayer_DrawLineHalf(u32 mode, s32 x, struct MapLayer *layer, s16 blockX, s16 blockY, u16 tileX, u16 tileY)
{
    u16 tiles[4];
    s32 k = 0;
    s32 rightHalf;
    s32 fine;
    u16 position;

    if (mode <= 1)
    {
        s32 i;

        fine = Mod(x, 16);
        if (mode == 1)
        {
            if (fine < 8)
            {
                rightHalf = 0;
                if (fine >= 4)
                {
                    rightHalf = 1;
                    tileX++;
                }
            }
            else
            {
                rightHalf = 1;
                if (fine >= 12)
                {
                    rightHalf = 0;
                    blockX++;
                    tileX++;
                }
            }
        }
        else
        {
            if (fine < 8)
            {
                if (fine < 4)
                {
                    rightHalf = 1;
                    blockX--;
                    tileX--;
                }
                else
                {
                    rightHalf = 0;
                }
            }
            else
            {
                if (fine < 12)
                {
                    rightHalf = 0;
                    tileX--;
                }
                else
                {
                    rightHalf = 1;
                }
            }
        }
        for (i = 0; i < 11; i++)
        {
            position = blockX + (blockY + i) * layer->map->width;
            position = Mod(position, layer->map->width * layer->map->height);
            MapLayer_GetBlockTiles(layer, position, tiles);
            if (rightHalf)
            {
                gMapScrollTiles[k++] = tiles[1];
                gMapScrollTiles[k++] = tiles[3];
            }
            else
            {
                gMapScrollTiles[k++] = tiles[0];
                gMapScrollTiles[k++] = tiles[2];
            }
        }
        Bg_CopyToTilemapRectWithPalette(layer->bg, gMapScrollTiles, tileX, tileY, 1, 22, 17);
    }
    else
    {
        s32 i;

        for (i = 0; i < 16; i++)
        {
            position = Mod(blockX + i, layer->map->width) + blockY * layer->map->width;
            position = Mod(position, layer->map->width * layer->map->height);
            MapLayer_GetBlockTiles(layer, position, tiles);
            gMapScrollTiles[k] = tiles[0];
            gMapScrollTiles[k + 32] = tiles[2];
            k++;
            gMapScrollTiles[k] = tiles[1];
            gMapScrollTiles[k + 32] = tiles[3];
            k++;
        }
        fine = Mod(x, 16);
        if (fine < 4)
        {
            k--;
            position = Mod(blockX - 1, layer->map->width) + blockY * layer->map->width;
            position = Mod(position, layer->map->width * layer->map->height);
            MapLayer_GetBlockTiles(layer, position, tiles);
            gMapScrollTiles[k] = tiles[1];
            gMapScrollTiles[k + 32] = tiles[3];
        }
        else if (fine >= 12)
        {
            position = Mod(blockX + 16, layer->map->width) + blockY * layer->map->width;
            position = Mod(position, layer->map->width * layer->map->height);
            MapLayer_GetBlockTiles(layer, position, tiles);
            k = 0;
            gMapScrollTiles[k] = tiles[0];
            gMapScrollTiles[k + 32] = tiles[2];
        }
        Bg_CopyToTilemapRectWithPalette(layer->bg, gMapScrollTiles, tileX, tileY, 32, 2, 17);
    }
}

// 0x080085F4
void MapLayer_LoadTiles(struct MapLayer *layer)
{
    void *buffer = AllocZeroed(0x8000);

    LZ77UnCompWram(layer->map->tileset->tiles, buffer);
    Bg_LoadTiles(layer->bg, buffer, layer->map->tileset->tileCount * 0x20, 0);
    Task_Create(Task_FreeArg, buffer, 10);
    if (layer->map->tileset->extraTiles != NULL)
    {
        buffer = AllocZeroed(0x8000);
        LZ77UnCompWram(layer->map->tileset->extraTiles, buffer);
        Bg_LoadTiles(layer->bg, buffer, layer->map->tileset->extraTileCount * 0x20, layer->map->tileset->tileCount);
        Task_Create(Task_FreeArg, buffer, 11);
    }
}

// 0x0800868C
void Task_FreeArg(struct Task *task, void *arg)
{
    Free(arg);
    Task_Destroy(task);
}

// 0x080086A4
void MapLayer_LoadPalettes(struct MapLayer *layer)
{
    Sub_08018E94(layer->map->tileset->palette, layer->map->tileset->paletteSlot * 16, 0x1A0);
    Sub_08018E94(layer->map->tileset->extraPalette, layer->map->tileset->paletteSlot * 16, 0x40);
}

// 0x080086D4
void Tilemap_AttachBuffer(u8 bg)
{
    Bg_SetTilemapBuffer(bg, gTilemapBuffers[bg]);
}

// 0x080086EC
void Tilemap_FillAll(u32 value)
{
    CpuFill16(value, gTilemapBuffers, sizeof(gTilemapBuffers));
}

// 0x0800870C
void Tilemap_Fill(u32 value, u32 bg)
{
    CpuFill16(value, gTilemapBuffers[bg], sizeof(gTilemapBuffers[bg]));
}

// 0x08008730
void Tilemap_Save(u32 bg, void *dst)
{
    CpuSet(gTilemapBuffers[bg], dst, sizeof(gTilemapBuffers[bg]) / 2);
}

// 0x08008748
void Tilemap_Restore(u32 bg, const void *src)
{
    CpuSet(src, gTilemapBuffers[bg], sizeof(gTilemapBuffers[bg]) / 2);
}

// 0x08008768
void Map_Init(struct MapLayer *layer, struct MapLayer *linked, u32 halfBlocks, u16 mapId, u8 bg, u8 linkedBg, u16 charBase, u16 screenBase, u16 linkedScreenBase, u8 unused, u8 linkedUnused)
{
    const struct MapHeader *map = gMapTable[mapId].header;

    MapLayer_Init(layer, map, halfBlocks, bg, charBase, screenBase, unused);
    if (map->linkedBlocks != NULL)
    {
        MapLayer_Init(linked, map, halfBlocks, linkedBg, charBase, linkedScreenBase, linkedUnused);
        linked->isLinked = TRUE;
        layer->linked = linked;
        linked->linked = layer;
    }
}

// 0x08008820
void Map_DrawAt(struct MapLayer *layer, s16 x, s16 y)
{
    MapLayer_DrawAt(layer, x, y);
    if (layer->linked != NULL)
        MapLayer_DrawAt(layer->linked, x, y);
}

// 0x08008848
void Map_LoadPalettes(struct MapLayer *layer)
{
    MapLayer_LoadPalettes(layer);
}

// 0x08008854
void Map_LoadTiles(struct MapLayer *layer)
{
    MapLayer_LoadTiles(layer);
}

// 0x08008860
void Map_SetSpeed(struct MapLayer *layer, u16 speed, u8 field)
{
    MapLayer_SetSpeed(layer, speed, field);
    if (layer->linked != NULL)
        MapLayer_SetSpeed(layer->linked, speed, field);
}

// 0x08008888
void Map_SetBlockBuffers(struct MapLayer *layer)
{
    MapLayer_SetBlockBuffer(layer, 0);
    if (layer->linked != NULL)
        MapLayer_SetBlockBuffer(layer->linked, 1);
}

// 0x080088A4
void Map_LoadBlocks(struct MapLayer *layer)
{
    MapLayer_LoadBlocks(layer);
    if (layer->linked != NULL)
        MapLayer_LoadBlocks(layer->linked);
}

// 0x080088BC
s16 MapBlock_AddDurability(u16 position, s16 delta)
{
    u8 current = MapBlock_GetDurability(position);
    s32 sum = current + delta;
    s16 durability = sum;

    if (durability > 0xFF)
        durability = 0xFF;
    else if (durability < 0)
        durability = 0;
    MapBlock_SetDurability(position, durability);
    return durability;
}

// 0x08008900
u8 MapBlock_GetId(u16 position)
{
    return gMapBlocks[position];
}

// 0x08008910
u8 MapLayer_GetAttribute(const struct MapLayer *layer, u16 position)
{
    return layer->map->attributes[position];
}

// 0x08008920
u8 MapBlock_GetDurability(u16 position)
{
    return gMapBlocks[position] >> 8;
}

// 0x08008934
void MapBlock_SetId(u16 position, u8 id)
{
    gMapBlocks[position] = (gMapBlocks[position] & 0xFF00) | id;
}

// 0x08008954
void MapBlock_SetDurability(u16 position, u8 durability)
{
    gMapBlocks[position] = (gMapBlocks[position] & 0xFF) | (durability << 8);
}
