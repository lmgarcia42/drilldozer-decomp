#include "engine_0f07c.h"

#define ABS(x) ((x) >= 0 ? (x) : -(x))

#define OUTSIDE_LIMITS(layer, px, py)                                   \
    ((px) < (layer)->limits.left || (px) >= (layer)->limits.right       \
  || (py) < (layer)->limits.top || (py) >= (layer)->limits.bottom)

#define OUTSIDE_LAYER(layer, px, py)                                    \
    ((px) < 0 || (px) >= (layer)->width || (py) < 0 || (py) >= (layer)->height)

#define OUTSIDE_MAP(map, bx, by)                                        \
    ((bx) < 0 || (bx) >= (map)->width || (by) < 0 || (by) >= (map)->height)

// Extends the rectangle of one 16x16 block to the whole 32x32 object it belongs to
#define GROW_TO_BLOCK_PART(rect, blockId)                               \
    switch (gRoomBlockProperties[blockId].part)                         \
    {                                                                   \
    case BLOCK_PART_TOP_LEFT:                                           \
        (rect)->right += 16;                                            \
        (rect)->bottom += 16;                                           \
        break;                                                          \
    case BLOCK_PART_TOP_RIGHT:                                          \
        (rect)->left -= 16;                                             \
        (rect)->bottom += 16;                                           \
        break;                                                          \
    case BLOCK_PART_BOTTOM_LEFT:                                        \
        (rect)->right += 16;                                            \
        (rect)->top -= 16;                                              \
        break;                                                          \
    case BLOCK_PART_BOTTOM_RIGHT:                                       \
        (rect)->left -= 16;                                             \
        (rect)->top -= 16;                                              \
        break;                                                          \
    }

#define CPU_SET_FILL  (1 << 24)
#define CPU_SET_32BIT (1 << 26)

#define CpuFill32(value, dest, size)                                               \
{                                                                                  \
    vu32 tmp = value;                                                              \
    CpuSet((void *)&tmp, dest, CPU_SET_FILL | CPU_SET_32BIT | ((size) / 4));       \
}

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
void CpuSet(const void *src, void *dst, u32 control);
int abs(int value);
s32 Mod(s32 num, s32 denom);
s32 Div(s32 num, s32 denom);
s32 Player_GetDrillGear(struct Room *room);
void Sub_0800896C(struct MapLayer *layer, u16 position);                             // Redraw block
void Sub_08009138(struct MapLayer *layer, s16 x, s16 y, u8 blockId);
const struct ParallaxConfig *Sub_080092CC(u32 roomId);
bool32 Sub_0800B234(struct Room *room, u32 mask);
bool32 Sub_0800B2A0(struct Room *room);
bool32 Sub_0800B330(struct Room *room);
const struct PlayerInput *Sub_0800B534(struct Room *room);
u32 Sub_0800D814(struct Room *room, s16 x, s16 y);
bool32 Sub_0800EF14(struct Room *room, u32 blockId, u32 position, const struct MapOffset *pos);
void Sub_080117FC(struct Room *room, u32 events);
u8 Sub_080118A8(struct Room *room);
void Sub_08011B94(struct Room *room, u32 sound);
void Sub_08011338(struct Player *player, s16 x, s16 y, s16 dx, s16 dy, s16 targetX, s16 targetY);
void Sub_08011600(struct Player *player, s16 *dx, s16 *dy);
void Sub_08011704(struct Player *player, s16 *dx, s16 *dy);
struct Player *Sub_08011720(struct Room *room);
void Sub_08011724(struct Room *room, struct Player *player);
u32 Sub_08011890(struct Player *player);
void Sub_080118BC(struct Room *room, u32 hide);
void Sub_08011A1C(struct Player *player, u32 cameraMode);
u32 Sub_08011A48(struct Player *player, u32 flags);
u32 Sub_08011AC4(struct Player *player);
void Sub_08011ACC(struct Player *player);
void Sub_08012B84(struct MapRect *rect, s16 left, s16 top, s16 right, s16 bottom);
void Sub_08012BAC(struct MapOffset *out, s16 x, s16 y);
u8 Sub_08015BEC(struct MapLayer *layer, s16 x, s16 y);
u8 Sub_08015C38(struct MapLayer *layer, s16 x, s16 y);
u8 Sub_08015C7C(struct MapLayer *layer, s16 x, s16 y);
bool32 Sub_08015D14(u32 blockId);                                                   // Is block solid
u16 Sub_08015EDC(struct MapLayer *layer, s16 x, s16 y);                             // Pixel to block position
void Sub_08015F18(struct MapLayer *layer, u16 position, struct MapOffset *out);     // Block position to pixel
s16 Sub_08015F5C(s16 x);                                                            // Pixel to block x
s16 Sub_08015F70(s16 y);                                                            // Pixel to block y
void Sub_08015F94(struct MapLayer *layer, u16 position, struct MapOffset *out);
u16 Sub_08015F48(struct MapLayer *layer, s32 blockX, s32 blockY);
void Sub_08016034(struct MapLayer *layer, s16 x, s16 y, u16 block);
void Sub_080160D4(struct MapLayer *layer, s16 x, s16 y, u8 blockId);
bool32 Sub_080165BC(u32 blockId);
s32 Sub_080175A8(struct Room *room);
void Sub_080168B0(struct Player *player);
void Sub_0801694C(struct Player *player);
void Sub_08016998(struct Player *player);
u32 Sub_08017800(struct Player *player);
void Sub_08017EBC(struct Player *player);
void Sub_0801B298(struct Room *room, u32 effect, u32 position, s32 x, s32 y);
void Sub_08020700(struct Player *player);
void Sub_08020784(struct Player *player);
void Sub_08020818(struct Player *player);
void Sub_08020920(struct Player *player);
void Sub_08020BF4(struct Player *player);
void Sub_08021638(struct Player *player);
void Sub_0802165C(struct Player *player);
void Sub_08021680(struct Player *player);
void Sub_08029E54(u16 sound);
void Sub_0802A304(struct Room *room, const struct MapOffset *pos, s8 dirX, s8 dirY, s32 part);
void Sub_0802A900(struct Room *room, const struct MapOffset *pos, u8 gear);
void Sub_0802A920(struct Room *room, const struct MapOffset *pos, u8 gear);
void Sub_0802AF60(struct Room *room);
void Sub_0802B8F0(struct Room *room);
void Sub_0802E3AC(struct Player *player, s16 x, s16 y, s8 facing);
void Sub_0802E478(struct Player *player);
void Sub_0802E7C4(struct Room *room, struct MapOffset *out);
void Sub_0802F8E4(struct Room *room, struct MapRect *out);
void Sub_0802FCEC(struct Player *player);
void Sub_0802FF2C(struct Player *player, s32 anim, s32 frame);
s32 Sub_0803007C(struct Room *room);
bool32 Sub_08030388(struct Player *player);
bool32 Sub_0803591C(struct Room *room);
void Sub_080372E8(struct Player *player);
void Sub_0806D4FC(struct Player *player);
void Sub_0806D510(struct Player *player);
void Sub_0807523C(struct Player *player);
void Sub_080B342C(struct Player *player);
void Sub_080B34AC(struct Player *player);
void Sub_080B34E0(struct Player *player);
void Sub_080B39D0(struct Player *player);

// 0x0800F07C
void Sub_0800F07C(struct Room *room)
{
    struct MapOffset pos;
    s32 gear = Player_GetDrillGear(room);

    Sub_0802E7C4(room, &pos);
    Sub_0802A900(room, &pos, gear);
    Sub_080117FC(room, 1);
    Sub_0802B8F0(room);
    Sub_08011B94(room, 141);
}

// 0x0800F0BC
void Sub_0800F0BC(struct Room *room, u32 position)
{
    struct MapOffset pos;
    s32 gear = Player_GetDrillGear(room);
    s32 facing = Sub_080175A8(room);
    u32 blockId = MapBlock_GetId(position);
    s32 part;

    Sub_08015F18(room->layer, position, &pos);
    part = gRoomBlockProperties[blockId].part;
    Sub_0800EF14(room, blockId, position, &pos);
    Sub_0802A304(room, &pos, facing, gear, part);
    Sub_080117FC(room, 2);
    if (blockId >= 23 && blockId <= 37)
        Sub_08011B94(room, 91);
    else if (blockId >= 38 && blockId <= 52)
        Sub_08011B94(room, 89);
    else
        Sub_08011B94(room, 26);
}

// 0x0800F16C
void Sub_0800F16C(struct Room *room, u32 position)
{
    u32 blockId = MapBlock_GetId(position);

    if (Sub_080118A8(room) != 4 && Sub_08015D14(blockId) == TRUE && blockId != 191 && blockId != 196)
    {
        if (gRoomBlockProperties[blockId].flags == 0 || Sub_0803591C(room) == TRUE)
        {
            Sub_0802AF60(room);
            Sub_080117FC(room, 4);
        }
    }
}

// 0x0800F1CC
void Sub_0800F1CC(struct Room *room, u32 position, const struct MapRect *rect, s8 dir)
{
    struct MapOffset pos;
    struct MapOffset blockPos;
    u32 durability;

    Sub_0802E7C4(room, &pos);
    Sub_0802A920(room, &pos, Player_GetDrillGear(room));
    Sub_0802AF60(room);
    if (Sub_080165BC(MapBlock_GetId(position)) == TRUE)
    {
        durability = MapBlock_GetDurability(position);
        if ((durability & 0xF) == 0)
        {
            Sub_08015F18(room->layer, position, &blockPos);
            Sub_0801B298(room, 135, (u16)position, blockPos.x, blockPos.y);
            MapBlock_SetDurability(position, durability | 0xF);
            Sub_080117FC(room, 1);
        }
        else
        {
            Sub_080117FC(room, 1);
        }
        Sub_080117FC(room, 0);
    }
    else
    {
        Sub_080117FC(room, 64);
        Sub_08029E54(75);
    }
}

// 0x0800F27C
s32 Sub_0800F27C(struct Room *room, s16 x, s16 y, u8 damage, u16 *outPosition)
{
    struct MapRect rect;
    u16 position = Sub_08015EDC(room->layer, x, y);
    u32 blockId = MapBlock_GetId(position);
    s32 part = gRoomBlockProperties[blockId].part;
    u8 durability;

    if (part == 1)
    {
        durability = MapBlock_AddDurability(position, -damage);
        *outPosition = position;
    }
    else
    {
        u32 first;

        if (part == BLOCK_PART_TOP_LEFT)
        {
            rect.left = x;
            rect.right = x + 16;
            rect.top = y;
            rect.bottom = y + 16;
        }
        else if (part == BLOCK_PART_TOP_RIGHT)
        {
            rect.left = x - 16;
            rect.right = x;
            rect.top = y;
            rect.bottom = y + 16;
        }
        else if (part == BLOCK_PART_BOTTOM_LEFT)
        {
            rect.left = x;
            rect.right = x + 16;
            rect.top = y - 16;
            rect.bottom = y;
        }
        else
        {
            rect.left = x - 16;
            rect.right = x;
            rect.top = y - 16;
            rect.bottom = y;
        }
        MapBlock_AddDurability(Sub_08015EDC(room->layer, rect.right, rect.top), -damage);
        MapBlock_AddDurability(Sub_08015EDC(room->layer, rect.left, rect.bottom), -damage);
        MapBlock_AddDurability(Sub_08015EDC(room->layer, rect.right, rect.bottom), -damage);
        first = Sub_08015EDC(room->layer, rect.left, rect.top);
        durability = MapBlock_AddDurability(first, -damage);
        *outPosition = first;
    }
    return durability;
}

// 0x0800F470
bool32 Sub_0800F470(struct Room *room, const struct MapRect *rect, u32 damage, u32 breakSpecial)
{
    u16 visited[BLOCK_COUNT_VISITED];
    u16 hitPosition;
    struct MapOffset hitPos;
    u32 next = 0;
    bool32 destroyed = FALSE;
    u32 i;
    s32 x, y;

    for (i = 0; i < ARRAY_COUNT(visited); i++)
        visited[i] |= BLOCK_NONE;

    for (y = rect->top; y <= rect->bottom; y += 16)
    {
        for (x = rect->left; x <= rect->right; x += 16)
        {
            bool32 outside = FALSE;
            u16 position;
            s32 blockId;
            s32 part;
            s32 durability;

            if (OUTSIDE_LAYER(room->layer, x, y))
                outside = TRUE;
            if (outside == TRUE)
                continue;
            position = Sub_08015EDC(room->layer, x, y);
            blockId = MapBlock_GetId(position);
            part = gRoomBlockProperties[blockId].part;
            if (part == 0)
                continue;
            if (!breakSpecial && blockId > 52 && blockId <= 56)
                continue;
            if (part > 1)
            {
                u16 first;
                bool32 found;

                switch (part)
                {
                case BLOCK_PART_TOP_LEFT:
                    first = position;
                    break;
                case BLOCK_PART_TOP_RIGHT:
                    first = Sub_08015EDC(room->layer, x - 16, y);
                    break;
                case BLOCK_PART_BOTTOM_LEFT:
                    first = Sub_08015EDC(room->layer, x, y - 16);
                    break;
                case BLOCK_PART_BOTTOM_RIGHT:
                    first = Sub_08015EDC(room->layer, x - 16, y - 16);
                    break;
                default:
                    continue;
                }
                found = FALSE;
                for (i = 0; i < ARRAY_COUNT(visited) && visited[i] != BLOCK_NONE; i++)
                {
                    u32 entry;

                    asm(""); // FAKEMATCH: keeps the compiler from merging the two reads of visited[i]
                    entry = visited[i];
                    if (entry == first)
                    {
                        found = TRUE;
                        break;
                    }
                }
                if (found == TRUE)
                    continue;
                if (i >= ARRAY_COUNT(visited))
                {
                    i = next++;
                    if (next >= ARRAY_COUNT(visited))
                        next = 0;
                }
                visited[i] = first;
            }
            durability = Sub_0800F27C(room, x, y, damage, &hitPosition);
            Sub_0800896C(room->layer, hitPosition);
            if (durability <= 0)
            {
                destroyed = TRUE;
                Sub_08015F18(room->layer, hitPosition, &hitPos);
                Sub_0802A304(room, &hitPos, 0, 0, part);
            }
        }
    }
    if (destroyed)
        return TRUE;
    return FALSE;
}

// 0x0800F684
void Sub_0800F684(struct Room *room)
{
    const struct ParallaxConfig *config = Sub_080092CC(room->id);
    u16 speedX;
    u16 speedY;

    if (config == NULL)
        return;
    gParallaxFactor.x = 0;
    gParallaxFactor.y = 0;
    if (config->x >= 0)
        speedX = config->x;
    else
        speedX = ABS(config->x) | SPEED_SIGN;
    if (config->y >= 0)
        speedY = config->y;
    else
        speedY = ABS(config->y) | SPEED_SIGN;
    switch (config->autoAxes)
    {
    case 0:
    default:
        gParallaxFactor.x = config->x;
        gParallaxFactor.y = config->y;
        break;
    case 1:
        MapLayer_SetSpeed(&gMapLayers[3], speedX, 2);
        gParallaxFactor.y = config->y;
        break;
    case 2:
        gParallaxFactor.x = config->x;
        MapLayer_SetSpeed(&gMapLayers[3], speedY, 3);
        break;
    case 3:
        MapLayer_SetSpeed(&gMapLayers[3], speedX, 2);
        MapLayer_SetSpeed(&gMapLayers[3], speedY, 3);
        break;
    }
    Bg_SetAttribute(gMapLayers[3].bg, 7, config->priority);
}

// 0x0800F770
void Sub_0800F770(s16 x, s16 y)
{
    gParallaxFactor.x = x;
    gParallaxFactor.y = y;
}

// 0x0800F77C
void Sub_0800F77C(struct MapRect *out, s16 x, s16 y)
{
    struct MapOffset pos;

    Sub_0800F7AC(&pos, x, y);
    out->top = pos.y;
    out->bottom = pos.y + 16;
    out->left = pos.x;
    out->right = pos.x + 16;
}

// 0x0800F7AC
void Sub_0800F7AC(struct MapOffset *out, s16 x, s16 y)
{
    s16 modX = Mod(x, 16);
    s16 modY = Mod(y, 16);

    if (modX < 0)
        x = (s16)(x - 16) - modX;
    else
        x = x - modX;
    if (modY < 0)
        y = (s16)(y - 16) - modY;
    else
        y = y - modY;
    out->x = x;
    out->y = y;
}

// 0x0800F810
s16 Sub_0800F810(s16 x)
{
    s16 mod = Mod(x, 16);

    if (mod < 0)
        x = (s16)(x - 16) - mod;
    else
        x = x - mod;
    return x;
}

// 0x0800F840
s16 Sub_0800F840(s16 y)
{
    s16 mod = Mod(y, 16);

    if (mod < 0)
        y = (s16)(y - 16) - mod;
    else
        y = y - mod;
    return y;
}

// 0x0800F870
s32 Sub_0800F870(struct Room *room, s16 x, s16 y)
{
    if (OUTSIDE_LIMITS(room->layer, x, y))
        return -1;
    return MapBlock_GetDurability(Sub_08015EDC(room->layer, x, y));
}

// 0x0800F8C0
s32 Sub_0800F8C0(struct Room *room, s16 x, s16 y)
{
    if (OUTSIDE_LAYER(room->layer, x, y))
        return -1;
    return MapBlock_GetDurability(Sub_08015EDC(room->layer, x, y));
}

// 0x0800F908
u8 Sub_0800F908(struct Room *room, s16 x, s16 y)
{
    return Sub_08015BEC(room->layer, x, y);
}

// 0x0800F920
u8 Sub_0800F920(struct Room *room, s16 x, s16 y)
{
    return Sub_08015C38(room->layer, x, y);
}

// 0x0800F938
u8 Sub_0800F938(struct Room *room, s16 x, s16 y)
{
    return Sub_08015C7C(room->layer, x, y);
}

// 0x0800F950
void Sub_0800F950(struct Room *room, u16 tile)
{
    Dma_RequestFill(0, (u8 *)room->layer->tileVram + tile * 32, 32, 0);
}

// 0x0800F96C
void Sub_0800F96C(struct Room *room, struct MapRect *out)
{
    Sub_08012B84(out, room->x - 40, room->y - 40, room->x + 296, room->y + 216);
}

// 0x0800F9A8
void Sub_0800F9A8(struct Room *room, const struct MapOffset *pos, struct MapOffset *out)
{
    u16 position = Sub_08015EDC(room->layer, pos->x, pos->y);

    Sub_08015F18(room->layer, position, out);
}

// 0x0800F9D4
void Sub_0800F9D4(struct Room *room, const struct MapOffset *pos, u32 block, u32 isLinked)
{
    struct MapLayer *layer;

    if (room->layer->isLinked == isLinked)
    {
        layer = room->layer;
    }
    else
    {
        if (room->layer->linked == NULL)
            return;
        layer = room->layer->linked;
    }
    Sub_08016034(layer, pos->x, pos->y, block);
}

// 0x0800FA0C
bool32 Sub_0800FA0C(struct Room *room, const struct MapOffset *pos)
{
    if (!OUTSIDE_LAYER(room->layer, pos->x, pos->y))
    {
        u16 position = Sub_08015EDC(room->layer, pos->x, pos->y);
        u32 blockId = MapBlock_GetId(position);

        if (gRoomBlockProperties[blockId].part != 0)
        {
            MapBlock_SetDurability(position, 0);
            MapBlock_SetId(position, 8);
            Sub_0800896C(room->layer, position);
            return TRUE;
        }
    }
    return FALSE;
}

// 0x0800FA88
void Sub_0800FA88(struct Room *room, const struct MapOffset *pos, u32 blockId)
{
    Sub_080160D4(room->layer, pos->x, pos->y, blockId);
}

// 0x0800FAA8
void Sub_0800FAA8(struct Room *room, const struct MapRect *rect, u32 blockId)
{
    struct MapRect blocks;
    s32 x, y;

    if (rect->left < 0 || rect->right >= room->layer->width || rect->top < 0 || rect->bottom >= room->layer->height)
        return;
    blocks.left = Sub_08015F5C(rect->left);
    blocks.right = Sub_08015F5C(rect->right);
    blocks.top = Sub_08015F70(rect->top);
    blocks.bottom = Sub_08015F70(rect->bottom);
    for (y = blocks.top; y <= blocks.bottom; y++)
    {
        for (x = blocks.left; x <= blocks.right; x++)
            Sub_080160D4(room->layer, x * 16, y * 16, blockId);
    }
}

// 0x0800FBA0
void Sub_0800FBA0(struct Room *room, u16 position, struct MapOffset *out)
{
    Sub_08015F94(room->layer, position, out);
}

// 0x0800FBB0
void Sub_0800FBB0(struct Room *room, const struct MapOffset *pos, u32 blockId)
{
    if (!OUTSIDE_LIMITS(room->layer, pos->x, pos->y))
    {
        Sub_08009138(room->layer, pos->x, pos->y, blockId);
        MapBlock_SetId(Sub_08015EDC(room->layer, pos->x, pos->y), blockId);
    }
}

// 0x0800FC14
bool32 Sub_0800FC14(struct Room *room, s16 x, s16 y)
{
    if (OUTSIDE_LIMITS(room->layer, x, y) || Sub_0800D814(room, x, y) != 180)
        return FALSE;
    return TRUE;
}

// 0x0800FC5C
s32 Sub_0800FC5C(struct Room *room, s32 slot)
{
    const struct RoomLayerConfig *config = gRoomLayerConfigs[room->id];
    u32 index;

    switch (slot)
    {
    case 0:
        index = config->mainSlot;
        break;
    case 1:
        index = config->linkedSlot;
        break;
    case 2:
        index = config->backSlot;
        break;
    case 3:
        index = config->textSlot;
        break;
    default:
        return 3;
    }
    if (index == 7)
        return 3;
    return config->bgs[index].priority;
}

// 0x0800FCB4
void Sub_0800FCB4(struct Room *room)
{
    MapLayer_ResetBounds(room->layer);
}

// 0x0800FCC0
void Sub_0800FCC0(struct Room *room)
{
    MapLayer_ResetLimits(room->layer);
}

// 0x0800FCCC
void Sub_0800FCCC(struct Room *room)
{
    MapLayer_ResetRects(room->layer);
}

// 0x0800FCD8
void Sub_0800FCD8(struct Room *room, struct MapRect *out)
{
    MapLayer_GetBounds(room->layer, out);
}

// 0x0800FCE4
void Sub_0800FCE4(struct Room *room, struct MapRect *out)
{
    MapLayer_GetLimits(room->layer, out);
}

// 0x0800FCF0
void Sub_0800FCF0(struct Room *room, struct MapRect *out)
{
    MapLayer_GetFullRect(room->layer, out);
}

// 0x0800FCFC
void Sub_0800FCFC(struct Room *room, struct MapRect *out)
{
    MapLayer_GetMapRect(room->layer, out);
}

// 0x0800FD08
void Sub_0800FD08(struct Room *room, const struct MapRect *rect)
{
    MapLayer_SetLimitsClamped(room->layer, rect);
}

// 0x0800FD14
void Sub_0800FD14(struct Room *room, const struct MapRect *rect)
{
    MapLayer_SetLimits(room->layer, rect);
}

// 0x0800FD20
void Sub_0800FD20(struct Room *room, const struct MapRect *rect)
{
    MapLayer_SetBounds(room->layer, rect);
}

// 0x0800FD2C
void Sub_0800FD2C(struct Room *room, const struct MapRect *rect)
{
    struct MapRect mapRect;
    struct MapRect bounds = *rect;

    MapLayer_GetMapRect(room->layer, &mapRect);
    if (mapRect.left > bounds.left)
        bounds.left = mapRect.left;
    if (mapRect.right < bounds.right)
        bounds.right = mapRect.right;
    if (mapRect.top > bounds.top)
        bounds.top = mapRect.top;
    if (mapRect.bottom < bounds.bottom)
        bounds.bottom = mapRect.bottom;
    MapLayer_SetBounds(room->layer, &bounds);
}

// 0x0800FDC0
void Sub_0800FDC0(struct Room *room, const struct MapRect *rect)
{
    MapLayer_SetRects(room->layer, rect);
}

// 0x0800FDCC
bool32 Sub_0800FDCC(struct Room *room, const struct MapRect *rect)
{
    return MapLayer_IsInside(room->layer, rect);
}

// 0x0800FDD8
bool32 Sub_0800FDD8(struct Room *room)
{
    return MapLayer_HasCustomBounds(room->layer);
}

// 0x0800FDE4
bool32 Sub_0800FDE4(struct Room *room)
{
    return MapLayer_HasCustomBoundsX(room->layer);
}

// 0x0800FDF0
bool32 Sub_0800FDF0(struct Room *room)
{
    return MapLayer_HasCustomBoundsY(room->layer);
}

// 0x0800FDFC
bool32 Sub_0800FDFC(struct Room *room, struct MapRect *out)
{
    struct MapRect rect = room->cameraRect;

    if (rect.bottom == 0 && rect.right == 0 && rect.top == 0 && rect.left == 0)
        return FALSE;
    *out = rect;
    return TRUE;
}

// 0x0800FE28
void Sub_0800FE28(struct Room *room, const struct MapRect *rect)
{
    room->cameraRect = *rect;
}

// 0x0800FE34
void Sub_0800FE34(struct Room *room)
{
    Sub_08012B84(&room->cameraRect, 0, 0, 0, 0);
}

// 0x0800FE4C
s32 Sub_0800FE4C(struct Room *room, const struct MapOffset *pos, s16 *damage, u32 *isLava)
{
    struct MapRect rect;
    s32 left;
    s32 right;
    s32 center;

    Sub_0802F8E4(room, &rect);
    left = Sub_0800D814(room, rect.left, pos->y);
    right = Sub_0800D814(room, rect.right, pos->y);
    center = Sub_0800D814(room, pos->x, pos->y);
    *isLava = FALSE;
    switch (center)
    {
    case 173:
        *damage = 5;
        *isLava = TRUE;
        break;
    case 174:
        *damage = 10;
        *isLava = TRUE;
        break;
    case 175:
        *damage = 10;
        break;
    default:
        if (left == 175 || right == 175)
        {
            *damage = 10;
            return 175;
        }
        *damage = 0;
        break;
    }
    return center;
}

// 0x0800FEEC
s32 Sub_0800FEEC(struct Room *room, s16 *damage)
{
    struct MapOffset points[3];
    struct MapOffset extra[3];
    struct MapRect rect;
    s32 extraCount;
    s32 blockId;
    s32 midX;
    s32 midY;
    s32 i;
    s32 pointCount = 3;

    *damage = 0;
    extraCount = 0;
    blockId = 0;
    Sub_0802F8E4(room, &rect);
    midX = rect.left + (rect.right - rect.left) / 2;
    midY = rect.top + (rect.bottom - rect.top) / 2;
    switch (Sub_0803007C(room))
    {
    case -1:
    case 1:
    default:
        Sub_08012BAC(&points[0], midX, rect.bottom + 1);
        Sub_08012BAC(&points[1], rect.left, rect.bottom + 1);
        Sub_08012BAC(&points[2], rect.right, rect.bottom + 1);
        break;
    case 0:
        Sub_08012BAC(&points[0], midX, rect.top - 1);
        Sub_08012BAC(&points[1], rect.left, rect.top - 1);
        Sub_08012BAC(&points[2], rect.right, rect.top - 1);
        break;
    case 2:
        Sub_08012BAC(&points[0], rect.left - 1, midY);
        Sub_08012BAC(&points[1], rect.left - 1, rect.top);
        Sub_08012BAC(&points[2], rect.left - 1, rect.bottom);
        extraCount = 1;
        Sub_08012BAC(&extra[0], midX, rect.bottom + 1);
        break;
    case 3:
        Sub_08012BAC(&points[0], rect.right + 1, midY);
        Sub_08012BAC(&points[1], rect.right + 1, rect.top);
        Sub_08012BAC(&points[2], rect.right + 1, rect.bottom);
        extraCount = 1;
        Sub_08012BAC(&extra[0], midX, rect.bottom + 1);
        break;
    case 4:
        Sub_08012BAC(&points[0], midX, rect.top - 1);
        Sub_08012BAC(&points[1], rect.left, rect.top - 1);
        Sub_08012BAC(&points[2], rect.right, rect.top - 1);
        extraCount = 3;
        Sub_08012BAC(&extra[0], rect.left - 1, midY);
        Sub_08012BAC(&extra[1], rect.left - 1, rect.top);
        Sub_08012BAC(&extra[2], rect.left - 1, rect.bottom);
        break;
    case 5:
        Sub_08012BAC(&points[0], rect.right + 1, midY);
        Sub_08012BAC(&points[1], rect.right + 1, rect.top);
        Sub_08012BAC(&points[2], rect.right + 1, rect.bottom);
        extraCount = 3;
        Sub_08012BAC(&extra[0], midX, rect.top - 1);
        Sub_08012BAC(&extra[1], rect.left, rect.top - 1);
        Sub_08012BAC(&extra[2], rect.right, rect.top - 1);
        break;
    case 6:
        Sub_08012BAC(&points[0], rect.left - 1, midY);
        Sub_08012BAC(&points[1], rect.left - 1, rect.top);
        Sub_08012BAC(&points[2], rect.left - 1, rect.bottom);
        extraCount = 3;
        Sub_08012BAC(&extra[0], midX, rect.bottom + 1);
        Sub_08012BAC(&extra[1], rect.left, rect.bottom + 1);
        Sub_08012BAC(&extra[2], rect.right, rect.bottom + 1);
        break;
    case 7:
        Sub_08012BAC(&points[0], rect.right + 1, midY);
        Sub_08012BAC(&points[1], rect.right + 1, rect.top);
        Sub_08012BAC(&points[2], rect.right + 1, rect.bottom);
        extraCount = 3;
        Sub_08012BAC(&extra[0], midX, rect.bottom + 1);
        Sub_08012BAC(&extra[1], rect.left, rect.bottom + 1);
        Sub_08012BAC(&extra[2], rect.right, rect.bottom + 1);
        break;
    }
    for (i = 0; i < pointCount; i++)
    {
        blockId = Sub_0800D814(room, points[i].x, points[i].y);
        if (blockId == 176)
        {
            *damage = 8;
            continue;
        }
        if (Sub_08015D14(blockId))
        {
            *damage = 0;
            break;
        }
    }
    if (*damage == 0)
    {
        for (i = 0; i < extraCount; i++)
        {
            blockId = Sub_0800D814(room, extra[i].x, extra[i].y);
            if (blockId == 176)
            {
                *damage = 8;
                continue;
            }
            if (Sub_08015D14(blockId))
            {
                *damage = 0;
                break;
            }
        }
    }
    return blockId;
}

// 0x080102AC
void Sub_080102AC(struct ProbeLine *line)
{
    if (line->x0 < 0)
    {
        if (line->x1 < 0)
        {
            if (line->x0 < line->x1)
            {
                line->x0 = 0;
                line->x1 = 1;
            }
            else if (line->x0 > line->x1)
            {
                line->x0 = 1;
                line->x1 = 0;
            }
            else
            {
                line->x0 = 0;
                line->x1 = 0;
            }
        }
        else
        {
            line->x0 = 0;
        }
    }
    else if (line->x1 < 0)
    {
        line->x1 = 0;
    }
    if (line->y0 < 0)
    {
        if (line->y1 < 0)
        {
            if (line->y0 < line->y1)
            {
                line->y0 = 0;
                line->y1 = 1;
            }
            else if (line->y0 > line->y1)
            {
                line->y0 = 1;
                line->y1 = 0;
            }
            else
            {
                line->y0 = 0;
                line->y1 = 0;
            }
        }
        else
        {
            line->y0 = 0;
        }
    }
    else if (line->y1 < 0)
    {
        line->y1 = 0;
    }
}

// 0x08010338
bool32 Sub_08010338(struct Room *room, const struct ProbeLine *line, struct MapRect *out)
{
    return Sub_08010354(room, line, out, FALSE);
}

// 0x08010344
bool32 Sub_08010344(struct Room *room, const struct ProbeLine *line)
{
    return Sub_08010354(room, line, NULL, TRUE);
}

static inline bool32 IsOutsideMap(struct Room *room, s32 blockX, s32 blockY)
{
    bool32 outside = FALSE;

    if (blockX < 0 || blockX >= room->layer->map->width)
        outside = TRUE;
    else if (blockY < 0 || blockY >= room->layer->map->height)
        outside = TRUE;
    return outside;
}

// 0x08010354
bool32 Sub_08010354(struct Room *room, const struct ProbeLine *line, struct MapRect *out, u32 solidOnly)
{
    struct ProbeLine probe;
    s32 pos;
    s32 end;
    s32 first;
    s32 last;
    s32 fixed;
    s32 i;
    bool32 hit = FALSE;
    s32 blockId = 0;

    probe = *line;
    Sub_080102AC(&probe);
    if (probe.x0 == probe.x1)
    {
        if (probe.y0 < probe.y1)
        {
            pos = probe.y0;
            end = probe.y1;
        }
        else
        {
            pos = probe.y1;
            end = probe.y0;
        }
        first = Sub_08015F70(pos);
        last = Sub_08015F70(end);
        fixed = Sub_08015F5C(probe.x0);
        for (i = first; i <= last; i++)
        {
            blockId = MapBlock_GetId(Sub_08015EDC(room->layer, probe.x0, pos));
            if (!solidOnly)
            {
                if (!OUTSIDE_MAP(room->layer->map, fixed, i) && gRoomBlockProperties[blockId].stopsProbe)
                {
                    hit = TRUE;
                    break;
                }
            }
            else if (IsOutsideMap(room, fixed, i) == TRUE
                  || (!gRoomBlockProperties[blockId].stopsProbe && Sub_08015D14(blockId) == TRUE))
            {
                hit = TRUE;
                break;
            }
            pos += 16;
        }
    }
    else if (probe.y0 == probe.y1)
    {
        if (probe.x0 < probe.x1)
        {
            pos = probe.x0;
            end = probe.x1;
        }
        else
        {
            pos = probe.x1;
            end = probe.x0;
        }
        first = Sub_08015F5C(pos);
        last = Sub_08015F5C(end);
        fixed = Sub_08015F70(probe.y0);
        for (i = first; i <= last; i++)
        {
            blockId = MapBlock_GetId(Sub_08015EDC(room->layer, pos, probe.y0));
            if (!solidOnly)
            {
                if (!OUTSIDE_MAP(room->layer->map, i, fixed) && gRoomBlockProperties[blockId].stopsProbe)
                {
                    hit = TRUE;
                    break;
                }
            }
            else if (IsOutsideMap(room, i, fixed) == TRUE
                  || (!gRoomBlockProperties[blockId].stopsProbe && Sub_08015D14(blockId) == TRUE))
            {
                hit = TRUE;
                break;
            }
            pos += 16;
        }
    }
    else
    {
        return FALSE;
    }
    if (out != NULL && hit == TRUE)
    {
        if (probe.x0 == probe.x1)
            Sub_0800F77C(out, probe.x0, pos);
        else
            Sub_0800F77C(out, pos, probe.y0);
        GROW_TO_BLOCK_PART(out, blockId);
        return TRUE;
    }
    return hit;
}

// 0x08010640
bool32 Sub_08010640(struct Room *room, const struct ProbeLine *line, struct MapRect *out)
{
    struct ProbeLine probe;
    bool32 hit = FALSE;
    s32 blockId = 0;
    s32 pos;
    s32 end;
    s32 first;
    s32 last;
    s32 i;

    probe = *line;
    Sub_080102AC(&probe);
    if (probe.x0 == probe.x1)
    {
        if (probe.y0 < probe.y1)
        {
            pos = probe.y0;
            end = probe.y1;
        }
        else
        {
            pos = probe.y1;
            end = probe.y0;
        }
        first = Sub_08015F70(pos);
        last = Sub_08015F70(end);
        for (i = first; i <= last; i++)
        {
            if (OUTSIDE_LIMITS(room->layer, probe.x0, pos))
            {
                blockId = 0;
                hit = TRUE;
                break;
            }
            blockId = MapBlock_GetId(Sub_08015EDC(room->layer, probe.x0, pos));
            if (Sub_08015D14(blockId) == TRUE)
            {
                hit = TRUE;
                break;
            }
            pos += 16;
        }
    }
    else if (probe.y0 == probe.y1)
    {
        if (probe.x0 < probe.x1)
        {
            pos = probe.x0;
            end = probe.x1;
        }
        else
        {
            pos = probe.x1;
            end = probe.x0;
        }
        first = Sub_08015F5C(pos);
        last = Sub_08015F5C(end);
        for (i = first; i <= last; i++)
        {
            if (OUTSIDE_LIMITS(room->layer, pos, probe.y0))
            {
                blockId = 0;
                hit = TRUE;
                break;
            }
            blockId = MapBlock_GetId(Sub_08015EDC(room->layer, pos, probe.y0));
            if (Sub_08015D14(blockId) == TRUE)
            {
                hit = TRUE;
                break;
            }
            pos += 16;
        }
    }
    else
    {
        return FALSE;
    }
    if (out != NULL && hit == TRUE)
    {
        if (probe.x0 == probe.x1)
            Sub_0800F77C(out, probe.x0, pos);
        else
            Sub_0800F77C(out, pos, probe.y0);
        GROW_TO_BLOCK_PART(out, blockId);
        return TRUE;
    }
    return hit;
}

// 0x08010870
bool32 Sub_08010870(struct Room *room, const struct ProbeLine *line, struct MapRect *out)
{
    struct ProbeLine probe;
    s32 stepX;
    s32 stepY;
    bool32 hit = FALSE;
    s32 blockId = 0;
    u32 dx;
    u32 dy;
    u32 steps;
    s32 x;
    s32 y;
    s32 blockX;
    s32 blockY;
    u32 i;

    probe = *line;
    Sub_080102AC(&probe);
    dx = abs(probe.x1 - probe.x0);
    dy = abs(probe.y1 - probe.y0);
    if (dx > dy)
    {
        stepX = 0x1000;
        stepY = Div(dy << 12, dx);
        steps = dx / 16;
        if (dx % 16)
            steps++;
    }
    else
    {
        stepX = Div(dx << 12, dy);
        stepY = 0x1000;
        steps = dy / 16;
        if (dy % 16)
            steps++;
    }
    if (probe.x0 > probe.x1)
        stepX = -stepX;
    if (probe.y0 > probe.y1)
        stepY = -stepY;
    x = probe.x0 << 8;
    y = probe.y0 << 8;
    blockX = probe.x0 / 16;
    blockY = probe.y0 / 16;
    for (i = 0; i <= steps; i++)
    {
        if (OUTSIDE_MAP(room->layer->map, blockX, blockY))
        {
            blockId = 0;
            hit = TRUE;
            break;
        }
        blockId = MapBlock_GetId(Sub_08015F48(room->layer, blockX, blockY));
        if (Sub_08015D14(blockId) == TRUE)
        {
            hit = TRUE;
            break;
        }
        x += stepX;
        y += stepY;
        blockX = (x >> 8) / 16;
        blockY = (y >> 8) / 16;
    }
    if (out != NULL && hit == TRUE)
    {
        Sub_0800F77C(out, blockX * 16, blockY * 16);
        GROW_TO_BLOCK_PART(out, blockId);
        return TRUE;
    }
    return hit;
}

// 0x08010A44
u16 Sub_08010A44(void)
{
    if (!gUnk_02034758.active)
        return 0xFFFF;
    return gUnk_02034758.warpType;
}

// 0x08010A64
void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period)
{
    CpuFill32(0, &gScreenShake, sizeof(gScreenShake));
    if (mode == 2 || mode == 3)
        mode = 0;
    else
        mode = 1;
    gScreenShake.vertical = mode;
    gScreenShake.negative = FALSE;
    gScreenShake.amplitude = amplitude;
    gScreenShake.timer = period;
    gScreenShake.period = period;
    gScreenShake.cycles = cycles;
}

// 0x08010B00
bool32 Sub_08010B00(struct MapOffset *out)
{
    s16 x;
    s16 y;
    s16 amplitude;

    Sub_08012BAC(out, 0, 0);
    if (!Sub_08010BE0())
        return FALSE;
    x = 0;
    y = 0;
    amplitude = gScreenShake.amplitude;
    if (gScreenShake.negative)
        amplitude = -amplitude;
    if (!gScreenShake.vertical)
        x = amplitude;
    else
        y = amplitude;
    Sub_08012BAC(out, x, y);
    return TRUE;
}

// 0x08010B58
bool32 Sub_08010B58(struct MapOffset *out)
{
    if (!Sub_08010B00(out))
        return FALSE;
    if (gScreenShake.timer < gScreenShake.period)
    {
        gScreenShake.timer++;
    }
    else
    {
        gScreenShake.timer = 0;
        gScreenShake.negative ^= 1;
        if (!gScreenShake.negative)
            gScreenShake.cycles--;
    }
    return TRUE;
}

// 0x08010BE0
bool32 Sub_08010BE0(void)
{
    if (gScreenShake.cycles == 0)
        return FALSE;
    return TRUE;
}

// 0x08010C00
struct Player *Sub_08010C00(struct Room *room, s16 x, s16 y, s8 facing)
{
    struct Player *player = &gPlayer;

    Sub_08010C7C(player, room);
    Sub_0802E3AC(player, x, y, facing);
    Sub_08020700(player);
    Sub_08010C88(player);
    Sub_08010CD4(player);
    Sub_080168B0(player);
    Sub_0806D4FC(player);
    Sub_08010DD0(player);
    Sub_08011A1C(player, 1);
    return player;
}

// 0x08010C7C
void Sub_08010C7C(struct Player *player, struct Room *room)
{
    player->events = 0;
    player->unk024 = 0;
    player->room = room;
    room->player = player;
}

// 0x08010C88
void Sub_08010C88(struct Player *player)
{
    player->mainTask = Task_Create((TaskFunc)Sub_08010E30, player, 0x3000);
}

// 0x08010CA4
void Sub_08010CA4(struct Room *room)
{
    struct Player *player = Sub_08011720(room);

    if (player != NULL)
    {
        Task_Destroy(player->mainTask);
        Task_Destroy(player->inputTask);
        Sub_08021638(player);
        Sub_08011724(room, NULL);
    }
}

// 0x08010CD4
void Sub_08010CD4(struct Player *player)
{
    player->inputTask = Task_Create((TaskFunc)Sub_08010CF4, player, 0x2001);
}

// 0x08010CF4
void Sub_08010CF4(struct Task *task, struct Player *player)
{
    if (Sub_0800B234(player->room, 1) != 1)
        Sub_08010D10(player);
}

// 0x08010D10
void Sub_08010D10(struct Player *player)
{
    const struct PlayerInput *input = player->getInput(player->room);

    player->keysPressed = input->pressed;
    player->keysHeld = input->held;
    player->direction = -1;
    player->directionX = -1;
    player->directionY = -1;
    if (input->held & DPAD_LEFT)
    {
        player->direction = 2;
        player->directionX = 2;
        if (input->held & DPAD_UP)
        {
            player->direction = 4;
            player->directionY = 0;
        }
        else if (input->held & DPAD_DOWN)
        {
            player->direction = 6;
            player->directionY = 1;
        }
    }
    else if (input->held & DPAD_RIGHT)
    {
        player->direction = 3;
        player->directionX = 3;
        if (input->held & DPAD_UP)
        {
            player->direction = 5;
            player->directionY = 0;
        }
        else if (input->held & DPAD_DOWN)
        {
            player->direction = 7;
            player->directionY = 1;
        }
    }
    else if (input->held & (DPAD_UP | DPAD_DOWN))
    {
        if (input->held & DPAD_UP)
        {
            player->direction = 0;
            player->directionY = 0;
        }
        else
        {
            player->direction = 1;
            player->directionY = 1;
        }
    }
}

// 0x08010DC8
const struct PlayerInput *Sub_08010DC8(struct Room *room)
{
    return &gUnk_082272F0;
}

// 0x08010DD0
void Sub_08010DD0(struct Player *player)
{
    player->getInput = Sub_0800B534;
}

// 0x08010DE4
void Sub_08010DE4(struct Player *player)
{
    player->getInput = Sub_08010DC8;
}

// 0x08010DF8
void Sub_08010DF8(struct Room *room, PlayerInputFunc func)
{
    Sub_08011720(room)->getInput = func;
}

// 0x08010E10
void Sub_08010E10(struct Room *room)
{
    Sub_08010DD0(Sub_08011720(room));
}

// 0x08010E20
void Sub_08010E20(struct Room *room)
{
    Sub_08010DE4(Sub_08011720(room));
}

// 0x08010E30
void Sub_08010E30(struct Task *task, struct Player *player)
{
    Sub_08010F10(player);
    if (!Sub_0800B234(player->room, 1))
    {
        Sub_08010F24(player);
        Sub_08010F2C(player);
        Sub_0801694C(player);
        Sub_0802E478(player);
        Sub_080372E8(player);
        Sub_08016998(player);
        Sub_08020784(player);
        Sub_080B342C(player);
        Sub_08011ACC(player);
        Sub_08010FB8(player);
    }
    else if (!Sub_0800B234(player->room, 2))
    {
        Sub_0806D510(player);
        Sub_0802FCEC(player);
        Sub_080372E8(player);
        Sub_08020784(player);
        Sub_080B39D0(player);
        Sub_08011ACC(player);
        Sub_08010FB8(player);
    }
    else
    {
        Sub_080372E8(player);
        Sub_08020818(player);
    }
    Sub_08011050(player);
    Sub_08020920(player);
    Sub_08020BF4(player);
}

// 0x08010ED4
void Sub_08010ED4(struct Room *room)
{
    struct Player *player = Sub_08011720(room);

    Sub_08010F10(player);
    Sub_08010F24(player);
    Sub_0802FCEC(player);
    Sub_08020784(player);
    Sub_08010FB8(player);
    Sub_08011050(player);
    Sub_08020920(player);
    Sub_08020BF4(player);
}

// 0x08010F10
void Sub_08010F10(struct Player *player)
{
    player->prevPos = player->pos;
}

// 0x08010F24
void Sub_08010F24(struct Player *player)
{
    player->unk018 = 0;
}

// 0x08010F2C
void Sub_08010F2C(struct Player *player)
{
    Sub_08010F84(player);
    if (Sub_08011890(player) == 1)
    {
        if (!Sub_08011A48(player, 1))
            Sub_08029E54(240);
        else
            Sub_08029E54(223);
        if (Sub_08030388(player) == TRUE)
        {
            s32 anim = 6;

            if (Sub_08011A48(player, 4))
                anim = 22;
            Sub_0802FF2C(player, anim, 0);
        }
    }
}

// 0x08010F84
void Sub_08010F84(struct Player *player)
{
    u32 pressed;

    if (Sub_0800B330(player->room) == TRUE)
        pressed = FALSE;
    else
        pressed = Sub_0800B2A0(player->room);
    if (pressed == TRUE)
    {
        if (player->unk014 == 0)
        {
            player->unk014 = pressed;
            player->unk018 = pressed;
        }
    }
    else
    {
        player->unk014 = 0;
    }
}

// 0x08010FB8
void Sub_08010FB8(struct Player *player)
{
    player->events = 0;
    player->unk170 = 0;
    player->unk174 = 0;
}

// 0x08010FD0
void Sub_08010FD0(struct Room *room)
{
    struct Player *player;

    Sub_080118BC(room, 1);
    player = Sub_08011720(room);
    Sub_080B34AC(player);
    Sub_0802165C(player);
    if (Sub_08017800(player) == 3)
        Sub_08017EBC(player);
}

// 0x08011004
void Sub_08011004(struct Room *room)
{
    struct Player *player;

    Sub_080118BC(room, 0);
    player = Sub_08011720(room);
    Sub_080B34E0(player);
    Sub_08021680(player);
    if (Sub_08017800(player) == 3)
        player->unk414 = 1;
    if (Sub_08011A48(player, 4))
        Sub_0807523C(player);
}

// 0x08011050
void Sub_08011050(struct Player *player)
{
    gCameraFuncs[player->cameraMode](player);
}

// 0x08011068
void Sub_08011068(struct Player *player)
{
}

// 0x0801106C
void Sub_0801106C(struct Player *player)
{
    const struct MapOffset *target;

    player->cameraPan.x = 0;
    player->cameraPan.y = 0;
    target = &gCameraTargets[Sub_08011AC4(player)];
    Sub_08011338(player, player->prevPos.x, player->prevPos.y, player->pos.x - player->prevPos.x,
                 player->pos.y - player->prevPos.y, target->x, target->y);
}

// 0x080110E0
void Sub_080110E0(struct Player *player)
{
    s16 dx;
    s16 dy;
    s16 wantedX;
    s16 wantedY;
    s16 moveX;
    s16 moveY;

    if (Sub_0800B234(player->room, 1) == 1)
        return;
    dx = player->cameraSpeed.x;
    if (dx + player->cameraPan.x > 48)
        dx = 48 - player->cameraPan.x;
    else if (dx + player->cameraPan.x < -48)
        dx = -48 - player->cameraPan.x;
    dy = player->cameraSpeed.y;
    if (dy + player->cameraPan.y > 48)
        dy = 48 - player->cameraPan.y;
    else if (dy + player->cameraPan.y < -48)
        dy = -48 - player->cameraPan.y;
    wantedX = dx;
    wantedY = dy;
    Sub_08011600(player, &dx, &dy);
    if (dx > 0 && wantedX < 0)
        dx = 0;
    if (dy > 0 && wantedY < 0)
        dy = 0;
    player->cameraPan.x += dx;
    player->cameraPan.y += dy;
    moveX = player->pos.x - player->prevPos.x;
    moveY = player->pos.y - player->prevPos.y;
    dx = moveX + dx;
    dy = moveY + dy;
    Sub_08011704(player, &dx, &dy);
}

// 0x08011208
void Sub_08011208(struct Player *player)
{
    s16 dx;
    s16 dy;
    s16 moveX;
    s16 moveY;

    if (Sub_0800B234(player->room, 1) == 1)
        return;
    dx = 0;
    if (player->cameraPan.x != 0)
    {
        if (player->cameraPan.x < 0)
        {
            dx = 4;
            if (player->cameraPan.x + dx > 0)
                dx = -player->cameraPan.x;
        }
        else if (player->cameraPan.x > 0)
        {
            dx = -4;
            if (dx + player->cameraPan.x < 0)
                dx = -player->cameraPan.x;
        }
    }
    dy = 0;
    if (player->cameraPan.y != 0)
    {
        if (player->cameraPan.y < 0)
        {
            dy = 4;
            if (player->cameraPan.y + dy > 0)
                dy = -player->cameraPan.y;
        }
        else if (player->cameraPan.y > 0)
        {
            dy = -4;
            if (dy + player->cameraPan.y < 0)
                dy = -player->cameraPan.y;
        }
    }
    player->cameraPan.x += dx;
    player->cameraPan.y += dy;
    if (player->cameraPan.x == 0 && player->cameraPan.y == 0)
        Sub_08011A1C(player, 1);
    moveX = player->pos.x - player->prevPos.x;
    moveY = player->pos.y - player->prevPos.y;
    dx += moveX;
    dy += moveY;
    Sub_08011704(player, &dx, &dy);
}
