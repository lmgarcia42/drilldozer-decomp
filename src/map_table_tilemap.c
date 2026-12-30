#include "map_table_tilemap.h"

extern void Sub_08016034(struct MapLayer *layer, s16 x, s16 y, u16 block);
extern s32 Mod(s32 num, s32 denom);

// 0x08009138
void MapLayer_SetLinkedSpecialBlock(struct MapLayer *layer, u16 x, u16 y, u8 blockId)
{
    u16 block = MapLayer_GetSpecialBlock(layer, blockId);

    Sub_08016034(layer->linked, x, y, block);
}

// 0x08009170
u16 MapLayer_GetSpecialBlock(const struct MapLayer *layer, u8 blockId)
{
    u16 block;

    switch (blockId)
    {
    case 0x93:
        block = 0x30;
        break;
    case 0x94:
        block = 0x31;
        break;
    case 0x95:
        block = 0x33;
        break;
    case 0x96:
        block = 0x32;
        break;
    case 0x97:
        block = 0x34;
        break;
    case 0x98:
        block = 0x35;
        break;
    case 0x99:
        block = 0x36;
        break;
    case 0x9A:
        block = 0x37;
        break;
    case 0x9B:
        block = 0x38;
        break;
    case 0x9C:
        block = 0x39;
        break;
    case 0x9D:
        block = 0x3A;
        break;
    case 0x9E:
        block = 0x3B;
        break;
    case 0x9F:
        block = 0x3E;
        break;
    case 0xA0:
        block = 0x3F;
        break;
    case 0xA1:
        block = 0x3C;
        break;
    case 0xA2:
        block = 0x3D;
        break;
    case 0xA3:
        block = 0x40;
        break;
    case 0xA4:
        block = 0x48;
        break;
    case 0xA5:
        block = 0x41;
        break;
    case 0xA6:
        block = 0x49;
        break;
    default:
        block = 0;
        break;
    }
    return block + MAP_ALT_BLOCK;
}

// 0x08009240
void MapBlock_GetUnkAltTiles(u16 *out)
{
    s32 i;

    for (i = 0; i < 4; i++)
        out[i] = gUnk_082211FC[i] | MAP_ALT_BLOCK;
}

// 0x08009268
u16 MapTable_GetUnk1C(u16 mapId)
{
    return gMapTable[mapId].unk1C;
}

// 0x08009280
const struct MapHeader *MapTable_GetHeader(u32 mapId)
{
    return gMapTable[mapId].header;
}

// 0x08009294
bool32 MapTable_HasParallax(u32 mapId)
{
    if (gParallaxMapTable[mapId] == NULL)
        return FALSE;
    return TRUE;
}

// 0x080092B4
const struct MapHeader *MapTable_GetParallaxHeader(u32 mapId)
{
    if (gParallaxMapTable[mapId] != NULL)
        return &gParallaxMapTable[mapId]->header;
    return NULL;
}

// 0x080092CC
const struct ParallaxConfig *MapTable_GetParallaxConfig(u32 mapId)
{
    if (gParallaxMapTable[mapId] == NULL)
        return NULL;
    return &gParallaxMapTable[mapId]->config;
}

// 0x080092EC
u32 MapTable_GetUnk10(u32 mapId)
{
    return gMapTable[mapId].unk10;
}

// 0x08009300
u32 MapTable_GetUnk14(u32 mapId)
{
    return gMapTable[mapId].unk14;
}

// 0x08009314
const void *MapTable_GetObjectList(u32 index)
{
    return gMapObjectLists[index];
}

// 0x08009324
void MapLayer_DrawEdgesRect(struct MapLayer *layer, u8 edges, const struct MapRect *rect)
{
    s16 blockX;
    s16 blockY;
    s32 tileX;
    s32 tileY;
    s32 start;
    s32 end;

    if (edges & (MAP_EDGE_BOTTOM | MAP_EDGE_TOP))
    {
        blockX = layer->x / 16;
        if (edges & MAP_EDGE_BOTTOM)
        {
            blockY = Mod((layer->y + 160) / 16, layer->map->height);
            tileY = layer->scrollY - layer->scrollY % 16 + 160;
            tileY /= 8;
            tileY %= 32;
        }
        else
        {
            s16 rem = layer->y % 16;

            blockY = (layer->y - rem) / 16;
            tileY = layer->scrollY - layer->scrollY % 16;
            tileY /= 8;
            tileY %= 32;
        }
        tileX = layer->scrollX - layer->scrollX % 16;
        tileX /= 16;
        if (rect == NULL)
        {
            start = 0;
            end = 15;
        }
        else
        {
            start = rect->left;
            end = rect->right;
        }
        end++;
        MapLayer_DrawLineRange(1, layer, blockX, blockY, tileX * 2, tileY, start, end);
    }
    if (edges & (MAP_EDGE_RIGHT | MAP_EDGE_LEFT))
    {
        blockY = layer->y / 16;
        if (edges & MAP_EDGE_RIGHT)
        {
            blockX = Mod((layer->x + 240) / 16, layer->map->width);
            tileX = layer->scrollX - layer->scrollX % 16 + 240;
            tileX /= 8;
            tileX %= 32;
        }
        else
        {
            blockX = layer->x / 16;
            tileX = layer->scrollX - layer->scrollX % 16;
            tileX /= 8;
            tileX %= 32;
        }
        tileY = layer->scrollY - layer->scrollY % 16;
        tileY /= 16;
        if (rect == NULL)
        {
            start = 0;
            end = 10;
        }
        else
        {
            start = rect->top;
            end = rect->bottom;
        }
        end++;
        MapLayer_DrawLineRange(0, layer, blockX, blockY, tileX, tileY * 2, start, end);
    }
}

// 0x080094EC
void MapLayer_DrawLineRange(u8 isRow, struct MapLayer *layer, s16 blockX, s16 blockY, u16 tileX, u16 tileY, s32 start, s32 end)
{
    u16 tiles[4];
    u16 position;

    if (isRow == 1)
    {
        s32 i;
        s32 k = 0;
        s32 count = end - start;

        for (i = start; i < end; i++)
        {
            position = Mod(blockX + i, layer->map->width) + blockY * layer->map->width;
            position = Mod(position, layer->map->width * layer->map->height);
            MapLayer_GetBlockTiles(layer, position, tiles);
            gMapScrollTiles[k] = tiles[0];
            gMapScrollTiles[k + count * 2] = tiles[2];
            k++;
            gMapScrollTiles[k] = tiles[1];
            gMapScrollTiles[k + count * 2] = tiles[3];
            k++;
        }
        Bg_CopyToTilemapRectWithPalette(layer->bg, gMapScrollTiles, tileX + start * 2, tileY, 32, 2, 17);
    }
    else
    {
        s32 i;
        s32 j;
        s32 k = 0;

        for (i = start; i < end; i++)
        {
            position = blockX + (blockY + i) * layer->map->width;
            position = Mod(position, layer->map->width * layer->map->height);
            MapLayer_GetBlockTiles(layer, position, tiles);
            for (j = 0; j < 4; j++)
                gMapScrollTiles[k++] = tiles[j];
        }
        Bg_CopyToTilemapRectWithPalette(layer->bg, gMapScrollTiles, tileX, tileY + start * 2, 2, (end - start) * 2, 17);
    }
}
