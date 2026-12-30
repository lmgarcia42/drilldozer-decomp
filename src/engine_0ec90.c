#include "engine_0ec90.h"

extern s32 Mod(s32 num, s32 denom);
extern void Sub_0800896C(struct MapLayer *layer, u16 position);
extern void Sub_08008BDC(struct MapLayer *layer, s16 x, s16 y, u32 a, u32 b);
extern void Sub_0800F07C(struct Room *room);
extern void Sub_0800F0BC(struct Room *room, u32 position);
extern void Sub_0800F16C(struct Room *room, u32 position);
extern void Sub_0800F1CC(struct Room *room, u32 position, const struct MapRect *rect, s8 dir);
extern s32 Sub_0800F27C(struct Room *room, s16 x, s16 y, u8 damage, u16 *outPosition);
extern void Sub_080117FC(struct Room *room, u32 events);
extern struct Enemy *Sub_0801B298(struct Room *room, u32 typeId, u32 param, s16 x, s16 y);
extern s32 Sub_0801D1A0(struct Room *room, struct BlockBreakInfo *info, u32 a, u32 b);
extern void Sub_0801D1E4(struct BlockBreakInfo *info);
extern bool32 Sub_0801D2C0(struct BlockBreakInfo *info, u32 gear, s8 dir);
extern s32 Sub_0801D364(struct MapLayer *layer, s16 x, s16 y, struct BlockBreakInfo *info);
extern void Sub_0801D888(u16 position, s16 x, s16 y, u16 oldDurability, u16 newDurability, u16 maxDurability);
extern void Sub_0802AF60(struct Room *room);
extern void Sub_0802AF8C(struct Room *room);

// 0x0800EC90
void Sub_0800EC90(struct Room *room, u16 x, u16 y)
{
    if (room->layer->linked != NULL)
    {
        Sub_08016034(room->layer->linked, x, y, 0);
        Sub_080160D4(room->layer, x, y, 0);
    }
}

// 0x0800ECC8
void Sub_0800ECC8(struct Room *room, s16 x, s16 y, u32 a, u32 b)
{
    Sub_08008BDC(room->layer, x, y, a, b);
}

// 0x0800ECE8
void Sub_0800ECE8(struct Room *room, const struct MapRect *rect, u8 dir)
{
    struct BlockBreakInfo info;
    u16 outPos;
    s32 damaged = 0;
    s32 broke = 0;
    s32 endY;
    s32 endX;
    const u8 *attributes;
    s32 y;
    s32 x;
    u16 pos;

    endY = Mod(rect->bottom, 16);
    if (endY != 0)
    {
        s32 tmp = rect->bottom + 16;

        endY = tmp - endY;
    }
    else
    {
        endY = rect->bottom;
    }

    endX = Mod(rect->right, 16);
    if (endX != 0)
    {
        s32 tmp = rect->right + 16;

        endX = tmp - endX;
    }
    else
    {
        endX = rect->right;
    }

    attributes = room->layer->map->attributes;

    for (y = rect->top; y < endY; y += 16)
    {
        for (x = rect->left; x < endX; x += 16)
        {
            s32 a;
            s32 b;

            if (x < room->layer->limits.left || x >= room->layer->limits.right
             || y < room->layer->limits.top || y >= room->layer->limits.bottom)
                continue;

            a = Sub_0801D364(room->layer, x, y, &info);
            b = Sub_0801D1A0(room, &info, 0, 0);
            if (a != 0 && b != 0)
            {
                if (Sub_0801D2C0(&info, Sub_0800B468((struct GameState *)room), (s8)dir) == TRUE)
                {
                    u8 dur;

                    pos = Sub_08015EDC(room->layer, x, y);
                    dur = gBlockDurability[attributes[pos]];

                    if (Sub_0800EFA4(room, x, y, pos, dur, &outPos) > 0)
                    {
                        Sub_0800F07C(room);
                        damaged = 1;
                    }
                    else
                    {
                        Sub_0801D1E4(&info);
                        Sub_0800F0BC(room, outPos);
                        broke = 1;
                    }
                    Sub_0800896C(room->layer, outPos);
                    Sub_0802AF60(room);
                }
                else
                {
                    Sub_0800F1CC(room, info.position, rect, (s8)dir);
                }
            }
            else if (a == 0)
            {
                s32 blockId;

                pos = Sub_08015EDC(room->layer, x, y);
                blockId = MapBlock_GetId(pos);

                switch (blockId)
                {
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    Sub_080117FC(room, 256);
                    break;
                case 177:
                    break;
                default:
                    Sub_0800F16C(room, pos);
                    break;
                }
            }
            else
            {
                if (Sub_0801D2C0(&info, Sub_0800B468((struct GameState *)room), (s8)dir) == TRUE
                 || Sub_080165BC(MapBlock_GetId(info.position)) == TRUE)
                    Sub_080117FC(room, 1);
                else
                    Sub_080117FC(room, 64);
            }
        }
    }

    if (!damaged && broke)
        Sub_0802AF8C(room);
}

// 0x0800EF14
bool32 Sub_0800EF14(struct Room *room, u32 blockId, u32 position, const struct MapOffset *pos)
{
    s32 tile;
    s32 rem;
    s32 param;
    struct Enemy *enemy;
    struct BreakBlockWork *work;

    if (!Sub_080165A8(blockId))
        return FALSE;

    tile = Sub_08015D54(room->layer->linked, position);
    rem = Mod(tile, 4);
    param = tile - 2;
    if (rem == 0)
        param = tile;

    enemy = Sub_0801B298(room, 134, 0, pos->x + 16, pos->y + 16);
    work = ENEMY_WORK(enemy, BreakBlockWork);
    work->blockId = blockId;
    work->tile = param;
    return TRUE;
}

// 0x0800EF80
void Sub_0800EF80(struct BreakBlockTiles *out, s32 a, u32 b)
{
    s32 i;

    for (i = 0; i < 4; i++)
        out->unk0[i] = a + i;

    out->unk4[0] = b;
    out->unk4[1] = b + 1;
    out->unk4[2] = b + 8;
    out->unk4[3] = b + 9;
}

// 0x0800EFA4
s32 Sub_0800EFA4(struct Room *room, s32 x, s32 y, u32 position, u32 maxDurability, u16 *outPosition)
{
    struct MapOffset blockPos;
    s32 damage = Sub_080176FC((struct GameState *)room);
    u8 blockId = MapBlock_GetId(position);
    s32 oldDurability = MapBlock_GetDurability(position);
    s32 remaining;
    s32 cx;
    s32 cy;

    remaining = Sub_0800F27C(room, x, y, damage, outPosition);
    Sub_08015F18(room->layer, *outPosition, &blockPos);
    if (gBlockProps[blockId].type == 1)
    {
        cx = blockPos.x + 8;
        cy = blockPos.y + 8;
    }
    else
    {
        cx = blockPos.x + 16;
        cy = blockPos.y + 16;
    }
    Sub_0801D888(*outPosition, cx, cy, oldDurability, remaining, maxDurability);
    return remaining;
}
