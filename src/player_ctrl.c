#include "global.h"
#include "irq_dma.h"
#include "dma_heap.h"
#include "map_layer.h"
#include "game_state.h"
#include "m4a.h"
#include "player_ctrl.h"

#define CPU_COPY32(size)  (0x04000000 | ((size) / 4))
#define CPU_FILL32(size)  (0x01000000 | ((size) / 4))

#define KEY_R             0x100
#define KEY_L             0x200

#define TILE_NUM_MASK     0x3FF
#define TILE_HFLIP        0x400
#define TILE_VFLIP        0x800

struct TilemapEntry
{
    u16 tile:10;
    u16 hFlip:1;
    u16 vFlip:1;
    u16 palette:4;
} __attribute__((packed, aligned(2)));

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void *memset(void *dst, int value, unsigned long size);
extern void CpuSet(const void *src, void *dst, u32 control);
extern void CpuFastSet(const void *src, void *dst, u32 control);                                // 0x080F86F8
extern void Sub_08008BDC(struct MapLayer *layer, s16 x, s16 y, u32 a, u32 b);
extern u16 Sub_0800D87C(struct GameState *gs, s16 x, s16 y, u32 linked);                        // Block tile at a position
extern u8 Sub_0800F908(struct GameState *gs, s16 x, s16 y);                                     // Block id at a position
extern struct Player *Sub_08011720(struct GameState *gs);                                       // Get player
extern void Sub_08011834(struct Player *player, struct MapOffset *out);                         // Get position
extern s32 Sub_08011964(struct Player *player);
extern s32 Sub_080119D4(struct Player *player);
extern s32 Sub_080119D8(struct Player *player);
extern u16 Sub_080119F0(struct Player *player, u32 keys);                                       // Held keys
extern u16 Sub_08011A04(struct Player *player, u32 keys);                                       // Pressed keys
extern u32 Sub_08011A48(struct Player *player, u32 flags);                                      // Test flags
extern bool32 Sub_08011A50(struct GameState *gs, u32 flags);
extern s32 Sub_08011AC4(struct Player *player);
extern bool32 Sub_08011B74(struct Player *player);                                              // Is muted
extern void Sub_08012B84(struct MapRect *rect, s16 left, s16 top, s16 right, s16 bottom);       // Set rect
extern u16 Sub_08015EDC(struct MapLayer *layer, s16 x, s16 y);                                  // Pixel to block position
extern bool32 Sub_08015FC8(struct MapLayer *layer, s16 x, s16 y);                               // Is block on screen
extern void Sub_08018E94(const void *src, u32 offset, u32 size);                                // Load palette
extern void Sub_08029E54(u16 sound);                                                            // Play sound
extern void Sub_0802A0B0(u16 sound);                                                            // Stop sound
extern void Sub_0802E5F4(s32 kind, struct MapOffset *pos, struct Vec2i *out);
extern void Sub_0802E688(s32 kind, struct MapOffset *pos, struct Vec2i *out);
extern void Sub_0802E91C(s32 kind, struct MapOffset *pos, struct Vec2i *out);
extern bool32 Sub_080303A4(struct Player *player);
extern bool32 Sub_080303F4(struct Player *player);
extern bool32 Sub_080304D8(struct Player *player);
extern void Sub_080F2624(struct Player *player);
extern void Sub_080F2674(struct Player *player);

// Replaces a block and redraws it when it is on screen
void Sub_08016034(struct MapLayer *layer, s16 x, s16 y, u16 block)
{
    if (layer->blockBuffer != NULL && x >= 0 && x < layer->width && y >= 0 && y < layer->height)
    {
        u16 position = Sub_08015EDC(layer, x, y);

        ((u16 *)layer->blockBuffer)[position] = block;
        if (Sub_08015FC8(layer, x, y))
        {
            u16 dx = x - layer->x;
            u16 dy = y - layer->y;
            u8 scrollX = layer->scrollX;
            u8 scrollY = layer->scrollY;
            u8 screenX = dx + scrollX;
            u8 screenY = dy + scrollY;

            MapLayer_DrawBlock(layer, position, screenX / 16 * 2, screenY / 16 * 2);
        }
    }
}

void Sub_080160D4(struct MapLayer *layer, s16 x, s16 y, u8 id)
{
    if (x >= layer->limits.left && x < layer->limits.right && y >= layer->limits.top && y < layer->limits.bottom)
    {
        u16 position = Sub_08015EDC(layer, x, y);

        MapBlock_SetId(position, id);
        MapBlock_SetDurability(position, id);
    }
}

// Splits the room's two linked layers apart and keeps one of them
void Sub_0801612C(struct GameState *gs, u32 useLinked)
{
    struct MapLayer *layer = ROOM_LAYER(gs);
    struct MapLayer *linked = layer->linked;

    if (linked != NULL)
    {
        layer->linked = NULL;
        linked->linked = NULL;
        if (useLinked == 0)
            ROOM_LAYER(gs) = layer;
        else
            ROOM_LAYER(gs) = linked;
    }
}

// Renders the block at a position, both layers combined, into four 4bpp tiles
void Sub_08016150(struct MapLayer *layer, const u8 *tiles, const struct MapOffset *pos, u8 *dest0, u8 *dest1, u8 *dest2, u8 *dest3)
{
    u16 mainTiles[4];
    u16 linkedTiles[4];
    u8 mainGfx[32];
    u8 linkedGfx[32];
    u8 *dests[4];
    s32 i, j;
    s32 blockX, blockY, position;

    dests[0] = dest0;
    dests[1] = dest1;
    dests[2] = dest2;
    dests[3] = dest3;
    blockX = pos->x / 16;
    blockY = pos->y / 16;
    blockY *= layer->map->width;
    position = blockX + blockY;
    Sub_08016274(layer, mainTiles, linkedTiles, position);
    for (i = 0; i < 4; i++)
    {
        {
            u32 zero = 0;
            CpuFastSet(&zero, mainGfx, CPU_FILL32(sizeof(mainGfx)));
        }
        {
            u32 zero = 0;
            CpuFastSet(&zero, linkedGfx, CPU_FILL32(sizeof(linkedGfx)));
        }
        if (layer->map->blocks != NULL)
            Sub_08016340(tiles, mainGfx, mainTiles[i]);
        if (layer->map->linkedBlocks != NULL)
            Sub_08016340(tiles, linkedGfx, linkedTiles[i]);
        for (j = 0; j < 32; j++)
        {
            u32 pixels;

            if (linkedGfx[j] & 0xF0)
                pixels = linkedGfx[j] & 0xF0;
            else
                pixels = mainGfx[j] & 0xF0;
            if (linkedGfx[j] & 0x0F)
                pixels |= linkedGfx[j] & 0x0F;
            else
                pixels |= mainGfx[j] & 0x0F;
            dests[i][j] = pixels;
        }
    }
}

// Reads the 2x2 tilemap entries of the block at a position, for both layers
void Sub_08016274(struct MapLayer *layer, u16 *out, u16 *linkedOut, s32 position)
{
    s32 i, x, y, n;
    s32 index;
    struct TilemapEntry *dest;

    for (i = 0; i < 2; i++)
    {
        if (i == 0)
        {
            if (layer->map->blocks == NULL)
                continue;
            index = ((u16 *)layer->blockBuffer)[position] * 4;
            dest = (struct TilemapEntry *)out;
        }
        else
        {
            if (layer->map->linkedBlocks == NULL)
                continue;
            index = ((u16 *)layer->linked->blockBuffer)[position] * 4;
            dest = (struct TilemapEntry *)linkedOut;
        }
        n = 0;
        for (y = 0; y < 2; y++)
        {
            for (x = 0; x < 2; x++)
            {
                s32 tile = ((const u16 *)layer->map->tileset->blocks)[index];
                s32 entry = (u16)(tile & TILE_NUM_MASK)
                          | ((tile >> 10 & 1) << 10)
                          | ((tile >> 11 & 1) << 11)
                          | (((u16)tile >> 12) << 12);

                dest[n] = *(struct TilemapEntry *)&entry;
                index++;
                n++;
            }
        }
    }
}

// Copies the 4bpp tile of a tilemap entry, applying its flips
void Sub_08016340(const u8 *tiles, u8 *dest, u16 tile)
{
    s32 offset = (tile & TILE_NUM_MASK) * 32;
    s32 j, i;

    if ((tile & (TILE_HFLIP | TILE_VFLIP)) == 0)
    {
        CpuSet(&tiles[offset], dest, CPU_COPY32(32));
    }
    else if ((tile & (TILE_HFLIP | TILE_VFLIP)) == TILE_VFLIP)
    {
        for (i = 0; i < 8; i++)
            CpuSet(&tiles[offset + (7 - i) * 4], dest + i * 4, CPU_COPY32(4));
    }
    else
    {
        u8 buffer[32];

        for (i = 0; i < 8; i++)
        {
            for (j = 0; j < 4; j++)
            {
                buffer[i * 4 + (3 - j)] = (((tiles + i * 4)[offset + j] & 0xF) << 4) | ((tiles + i * 4)[offset + j] >> 4);
            }
        }
        if (tile & TILE_VFLIP)
        {
            for (i = 0; i < 8; i++)
                CpuSet(buffer + (7 - i) * 4, dest + i * 4, CPU_COPY32(4));
        }
        else
        {
            CpuSet(buffer, dest, CPU_COPY32(32));
        }
    }
}

// TRUE when the map contains a block with id 192 or 193
bool32 Sub_0801642C(struct GameState *gs)
{
    const struct MapHeader *map = ROOM_LAYER(gs)->map;
    s32 count = map->height * map->width;
    const u8 *front = map->attributes;
    const u8 *back = front + (count - 1);

    if (count & 1)
        count = count / 2 + 1;
    else
        count = count / 2;
    while (count != 0)
    {
        s32 a = *front;
        s32 b = *back;

        if (a == 192 || a == 193 || b == 192 || b == 193)
            return TRUE;
        front++;
        back--;
        count--;
    }
    return FALSE;
}

// Clamps a horizontal scroll step to the bounds: 0 free, 1 shortened, 2 fully blocked
u8 Sub_08016484(struct MapLayer *layer, s16 *x)
{
    struct MapRect bounds;
    bool32 clamped = FALSE;
    s32 newX;

    MapLayer_GetBounds(layer, &bounds);
    newX = layer->x + *x;
    if (newX < bounds.left)
    {
        *x -= newX - bounds.left;
        clamped = TRUE;
    }
    else if (newX + 240 >= bounds.right)
    {
        *x -= newX - (s16)(bounds.right - 240);
        clamped = TRUE;
    }
    if (clamped)
    {
        if (*x == 0)
            return 2;
        return 1;
    }
    return 0;
}

// Vertical counterpart of Sub_08016484
u8 Sub_080164EC(struct MapLayer *layer, s16 *y)
{
    struct MapRect bounds;
    bool32 clamped = FALSE;
    s32 newY;

    MapLayer_GetBounds(layer, &bounds);
    newY = layer->y + *y;
    if (newY < bounds.top)
    {
        *y -= newY - bounds.top;
        clamped = TRUE;
    }
    else if (newY + 160 >= bounds.bottom)
    {
        *y -= newY - (s16)(bounds.bottom - 160);
        clamped = TRUE;
    }
    if (clamped)
    {
        if (*y == 0)
            return 2;
        return 1;
    }
    return 0;
}

// Palette number of the block at a position
u32 Sub_08016558(struct GameState *gs, s32 x, s32 y, s32 linked)
{
    u16 tiles[4];
    u16 position;

    if (linked == 1 && ROOM_LAYER(gs)->linked == NULL)
        return 0;
    position = Sub_08015EDC(ROOM_LAYER(gs), x, y);
    if (linked == 0)
        MapLayer_GetBlockTiles(ROOM_LAYER(gs), position, tiles);
    else
        MapLayer_GetBlockTiles(ROOM_LAYER(gs)->linked, position, tiles);
    return tiles[0] >> 12;
}

bool32 Sub_080165A8(s32 blockId)
{
    if (blockId < 57 || blockId > 68)
        return FALSE;
    return TRUE;
}

bool32 Sub_080165BC(s32 blockId)
{
    if (blockId < 53 || blockId > 56)
        return FALSE;
    return TRUE;
}

s32 Sub_080165D0(s32 blockId)
{
    if (blockId < 69 || blockId > 116)
        return -1;
    if (blockId >= 69 && blockId <= 80)
        return 3;
    if (blockId >= 81 && blockId <= 92)
        return 2;
    if (blockId >= 93 && blockId <= 104)
        return 1;
    return 0;
}

s32 Sub_08016608(s32 blockId)
{
    if (blockId >= 8 && blockId <= 22)
        return 1;
    if (blockId >= 23 && blockId <= 37)
        return 2;
    if (blockId >= 38 && blockId <= 52)
        return 3;
    if (blockId >= 53 && blockId <= 56)
        return 4;
    if (blockId >= 57 && blockId <= 68)
        return 5;
    if (blockId >= 69 && blockId <= 116)
        return 6;
    return 0;
}

s32 Sub_08016658(u32 blockId)
{
    switch (gBlockProps[blockId].type)
    {
    case 0:
        return 0;
    case 1:
        return 1;
    default:
        return 2;
    }
}

// Rectangle of a whole map in pixels
void Sub_08016684(u32 mapId, struct MapRect *out)
{
    const struct MapHeader *map = gMapTable[mapId].header;

    Sub_08012B84(out, 0, 0, map->width * 16, map->height * 16);
}

s32 Sub_080166BC(struct GameState *gs, const struct MapOffset *pos)
{
    u8 blockId = Sub_0800F908(gs, pos->x, pos->y);

    switch (gBlockProps[blockId].unk4)
    {
    case 1 << 0:
    case 1 << 1:
    case 1 << 2:
    case 1 << 3:
    case 1 << 4:
    case 1 << 5:
    case 1 << 6:
    case 1 << 7:
    case 1 << 12:
    case 1 << 13:
        return 2;
    case 1 << 14:
    case 1 << 15:
    case 1 << 16:
    case 1 << 17:
        return 3;
    case 1 << 18:
    case 1 << 19:
    case 1 << 20:
    case 1 << 21:
        return 4;
    case 1 << 22:
    case 1 << 23:
    case 1 << 24:
    case 1 << 25:
        return 5;
    case 1 << 26:
    case 1 << 27:
    case 1 << 28:
    case 1 << 29:
        return 6;
    case 0:
        break;
    }
    if (gBlockProps[blockId].unk0_0)
        return 1;
    return 0;
}

// Hits the 32x32 object any quarter of which is at a position
bool32 Sub_080167F4(struct GameState *gs, s16 x, s16 y)
{
    u32 block = Sub_0800D87C(gs, x, y, 1);

    block ^= MAP_ALT_BLOCK;
    if (block == gUnk_082211CC[0] || block == gUnk_082211E4[0])
        Sub_08008BDC(ROOM_LAYER(gs), x, y, 1, 0);
    else if (block == gUnk_082211CC[1] || block == gUnk_082211E4[1])
        Sub_08008BDC(ROOM_LAYER(gs), x - 16, y, 1, 0);
    else if (block == gUnk_082211CC[2] || block == gUnk_082211E4[2])
        Sub_08008BDC(ROOM_LAYER(gs), x, y - 16, 1, 0);
    else if (block == gUnk_082211CC[3] || block == gUnk_082211E4[3])
        Sub_08008BDC(ROOM_LAYER(gs), x - 16, y - 16, 1, 0);
    else
        return FALSE;
    return TRUE;
}

void Sub_080168B0(struct Player *player)
{
    Sub_080168BC(player);
}

void Sub_080168BC(struct Player *player)
{
    s32 kind;

    memset(&player->drill, 0, sizeof(player->drill));
    kind = Sub_08011AC4(player);
    player->drill.cooldown = gDrillCooldowns[kind];
    player->drill.sound = gDrillSounds[kind];
    player->drill.lockedSide = DRILL_SIDE_NONE;
    player->drill.fixedGear = DRILL_GEAR_NONE;
    player->drill.fixedMaxGear = DRILL_GEAR_NONE;
    player->drill.forced = FALSE;
}

// Clears everything but the settings
void Sub_08016924(struct Player *player)
{
    memset(&player->drill.state, 0, sizeof(player->drill) - 0x34);
}

void Sub_0801693C(struct Player *player)
{
    Sub_080168BC(player);
    Sub_08018DD8();
}

void Sub_0801694C(struct Player *player)
{
    player->drill.unk064 = 0;
    player->drill.phase = DRILL_PHASE_IDLE;
    if (Sub_08017C18(player) == 0)
    {
        while (gDrillEnterFuncs[player->drill.state](player))
            ;
    }
}

void Sub_08016998(struct Player *player)
{
    if (Sub_08017C18(player) == 0)
    {
        while (gDrillUpdateFuncs[player->drill.state](player))
            ;
    }
    Sub_080179AC(player);
    Sub_08017A1C(player);
    if (!Sub_08011B74(player))
    {
        if (player->drill.soundPending == 1)
        {
            if (Sub_08017800(player) == 3)
                Sub_08017E74(player);
            player->drill.soundPending = 0;
        }
        Sub_08017EC8(player);
    }
}

bool8 Sub_08016A0C(struct Player *player)
{
    Sub_08016924(player);
    Sub_08018DD8();
    Sub_08017EA0(player);
    player->drill.state = 1;
    return TRUE;
}

bool8 Sub_08016A30(struct Player *player)
{
    Sub_08016924(player);
    Sub_08018DD8();
    Sub_08017EA0(player);
    player->drill.state = 1;
    return FALSE;
}

bool8 Sub_08016A58(struct Player *player)
{
    u16 keys = Sub_080119F0(player, KEY_L | KEY_R);

    if (keys != 0)
    {
        s32 side;

        if (keys & KEY_L)
            side = DRILL_SIDE_L;
        else
            side = DRILL_SIDE_R;
        if (side != player->drill.lockedSide)
        {
            Sub_0801755C(player, side);
            Sub_08017568(player, 1);
            player->drill.state = 2;
        }
    }
    return FALSE;
}

bool8 Sub_08016AA8(struct Player *player)
{
    return FALSE;
}

bool8 Sub_08016AAC(struct Player *player)
{
    return FALSE;
}

bool8 Sub_08016AB0(struct Player *player)
{
    switch (Sub_08017580(player))
    {
    case 0:
        break;
    case 1:
        player->drill.state = 0;
        return TRUE;
    case 2:
        player->drill.state = 3;
        return TRUE;
    case 3:
        player->drill.state = 4;
        return TRUE;
    }
    return FALSE;
}

bool8 Sub_08016AFC(struct Player *player)
{
    return FALSE;
}

bool8 Sub_08016B00(struct Player *player)
{
    Sub_08017F48(player);
    player->drill.state = 6;
    return TRUE;
}

bool8 Sub_08016B1C(struct Player *player)
{
    return FALSE;
}

bool8 Sub_08016B20(struct Player *player)
{
    Sub_08017F48(player);
    player->drill.state = 5;
    return FALSE;
}

bool8 Sub_08016B3C(struct Player *player)
{
    return FALSE;
}

bool8 Sub_08016B40(struct Player *player)
{
    s32 animState;

    if (Sub_080303F4(player) == TRUE && Sub_080304D8(player) == TRUE)
    {
        player->drill.state = 20;
        return TRUE;
    }
    animState = Sub_08017580(player);
    if (animState == 1)
    {
        player->drill.state = 0;
        return TRUE;
    }
    if (animState == 2)
    {
        player->drill.state = 6;
        return TRUE;
    }
    Sub_08017FEC(player);
    return FALSE;
}

bool8 Sub_08016BA0(struct Player *player)
{
    player->drill.phase = DRILL_PHASE_RUN;
    return FALSE;
}

bool8 Sub_08016BB0(struct Player *player)
{
    s32 maxGear;

    player->drill.spinning = TRUE;
    player->drill.phase = DRILL_PHASE_RUN;
    player->drill.unk064 = 2;
    player->drill.atMaxGear = FALSE;
    maxGear = Sub_08017BC0(player);
    if (Sub_080177A0(player) == maxGear)
        player->drill.atMaxGear = TRUE;
    Sub_08017E74(player);
    player->drill.state = 7;
    return TRUE;
}

bool8 Sub_08016C08(struct Player *player)
{
    s32 zone = Sub_08017B1C(player);
    s32 key = Sub_08017B8C(player);

    player->drill.phase = DRILL_PHASE_RUN;
    if (zone == 1)
    {
        player->drill.state = 10;
        return TRUE;
    }
    if (zone == 0)
    {
        if (key == DRILL_KEY_RELEASE && !Sub_08017D34(player))
        {
            player->drill.state = 8;
            return TRUE;
        }
        if (Sub_080303F4(player) == TRUE && Sub_080304D8(player) == TRUE)
        {
            player->drill.state = 20;
            return TRUE;
        }
        if (key == DRILL_KEY_REVERSE)
        {
            if (Sub_080303A4(player) == TRUE)
            {
                player->drill.state = 18;
                return TRUE;
            }
            if (!Sub_08017D34(player))
            {
                player->drill.state = 8;
                return TRUE;
            }
        }
    }
    return FALSE;
}

bool8 Sub_08016CAC(struct Player *player)
{
    Sub_08017A94(player, Sub_08017CBC(player));
    Sub_08017FEC(player);
    return FALSE;
}

bool8 Sub_08016CCC(struct Player *player)
{
    player->drill.phase = DRILL_PHASE_STOP;
    player->drill.shifting = FALSE;
    player->drill.gaugeOffset = 0;
    player->drill.stopStep = Sub_08017D10(player);
    if (Sub_08017984(player) > player->drill.speed)
        player->drill.stopStep = -player->drill.stopStep;
    player->drill.state = 9;
    return FALSE;
}

bool8 Sub_08016D30(struct Player *player)
{
    return FALSE;
}

bool8 Sub_08016D34(struct Player *player)
{
    player->drill.phase = DRILL_PHASE_STOP;
    if (Sub_080303F4(player) == TRUE && Sub_080304D8(player) == TRUE)
    {
        player->drill.state = 20;
        return TRUE;
    }
    return FALSE;
}

bool8 Sub_08016D70(struct Player *player)
{
    u32 result = Sub_08017A94(player, player->drill.stopStep);

    Sub_08017FEC(player);
    if (result <= 1)
        player->drill.state = 22;
    return FALSE;
}

bool8 Sub_08016DA4(struct Player *player)
{
    if (player->drill.atMaxGear == TRUE)
    {
        if (Sub_080177A0(player) == DRILL_GEAR_COUNT - 1)
            player->drill.state = 14;
        else
            player->drill.state = 16;
        return TRUE;
    }
    player->drill.phase = DRILL_PHASE_SHIFT;
    player->drill.shifting = TRUE;
    player->drill.gaugeOffset = 0;
    player->drill.unk080 = -2;
    player->drill.shiftTimer = 0;
    player->drill.counter = 0;
    player->drill.speed = Sub_08017984(player);
    player->drill.gaugePos = Sub_08017938(player);
    player->drill.state = 11;
    return TRUE;
}

bool8 Sub_08016E4C(struct Player *player)
{
    return FALSE;
}

bool8 Sub_08016E50(struct Player *player)
{
    s32 key;

    player->drill.phase = DRILL_PHASE_SHIFT;
    if (Sub_080177BC(player) == 0)
    {
        player->drill.counter++;
        player->drill.shiftTimer += player->drill.counter & 1;
    }
    else
    {
        player->drill.shiftTimer++;
    }
    if (Sub_080303F4(player) == TRUE && Sub_080304D8(player) == TRUE)
    {
        player->drill.state = 20;
        return TRUE;
    }
    key = Sub_08017B8C(player);
    if (key == DRILL_KEY_RELEASE)
    {
        player->drill.state = 12;
        return TRUE;
    }
    if (key == DRILL_KEY_REVERSE)
    {
        if (Sub_080303A4(player) == TRUE)
        {
            player->drill.state = 18;
            return TRUE;
        }
        player->drill.state = 8;
    }
    else if (player->drill.shiftTimer > 15)
    {
        player->drill.state = 16;
    }
    return FALSE;
}

bool8 Sub_08016F24(struct Player *player)
{
    Sub_08017FEC(player);
    return FALSE;
}

bool8 Sub_08016F30(struct Player *player)
{
    s32 key;

    player->drill.phase = DRILL_PHASE_SHIFT;
    if (player->drill.shiftTimer <= 7)
        player->drill.shiftTimer--;
    else
        player->drill.shiftTimer++;
    if (Sub_080303F4(player) == TRUE && Sub_080304D8(player) == TRUE)
    {
        player->drill.state = 20;
        return TRUE;
    }
    key = Sub_08017B8C(player);
    if (key == DRILL_KEY_FORWARD)
    {
        player->drill.state = 13;
        return TRUE;
    }
    if (key == DRILL_KEY_REVERSE)
    {
        if (Sub_080303A4(player) == TRUE)
        {
            player->drill.state = 18;
            return TRUE;
        }
        player->drill.state = 8;
    }
    else if (player->drill.shiftTimer <= 0 || player->drill.shiftTimer > 15)
    {
        player->drill.state = 24;
    }
    return FALSE;
}

bool8 Sub_08016FE0(struct Player *player)
{
    Sub_08017FEC(player);
    return FALSE;
}

bool8 Sub_08016FEC(struct Player *player)
{
    player->drill.phase = DRILL_PHASE_TOP;
    player->drill.shifting = FALSE;
    player->drill.gaugeOffset = 0;
    player->drill.speed = Sub_08017984(player);
    player->drill.gaugePos = Sub_08017938(player);
    player->drill.counter = 0;
    player->drill.state = 25;
    return TRUE;
}

bool8 Sub_08017048(struct Player *player)
{
    return FALSE;
}

bool8 Sub_0801704C(struct Player *player)
{
    s32 key;

    player->drill.phase = DRILL_PHASE_TOP;
    if (Sub_080303F4(player) == TRUE && Sub_080304D8(player) == TRUE)
    {
        player->drill.state = 20;
        return TRUE;
    }
    key = Sub_08017B8C(player);
    if (key == DRILL_KEY_FORWARD)
    {
        player->drill.state = 13;
        return TRUE;
    }
    if (key == DRILL_KEY_REVERSE)
    {
        if (Sub_080303A4(player) == TRUE)
        {
            player->drill.state = 18;
            return TRUE;
        }
        player->drill.state = 8;
        return TRUE;
    }
    if (++player->drill.counter > 3)
        player->drill.state = 17;
    return FALSE;
}

bool8 Sub_080170E4(struct Player *player)
{
    u32 result = Sub_08017A94(player, Sub_08017CE8(player));

    Sub_08017FEC(player);
    if (result == 1)
        player->drill.state = 22;
    return FALSE;
}

// Shifts up one gear
bool8 Sub_08017114(struct Player *player)
{
    s32 gear;

    player->drill.gaugePos = 0;
    player->drill.gaugeOffset = 0;
    player->drill.unk080 = 0;
    player->drill.shiftTimer = 0;
    player->drill.speed = 0;
    player->drill.unk064 = 1;
    player->drill.phase = DRILL_PHASE_RUN;
    player->drill.shifting = FALSE;
    if (Sub_080177A0(player) != Sub_08017BC0(player))
    {
        if (player->drill.fixedGear == DRILL_GEAR_NONE)
            player->drill.gear++;
        else
            player->drill.fixedGear++;
    }
    gear = Sub_080177A0(player);
    if (!Sub_08011A48(player, 1))
    {
        if (gear == 1)
            Sub_08029E54(198);
        else if (gear == 2)
            Sub_08029E54(199);
    }
    else
    {
        if (gear == 1)
            Sub_08029E54(203);
        else if (gear == 2)
            Sub_08029E54(210);
    }
    if (gear == Sub_08017BC0(player))
        player->drill.atMaxGear = TRUE;
    player->drill.state = 7;
    return FALSE;
}

bool8 Sub_080171F0(struct Player *player)
{
    Sub_08017FEC(player);
    return FALSE;
}

bool8 Sub_080171FC(struct Player *player)
{
    player->drill.phase = DRILL_PHASE_SHAKE;
    player->drill.gaugeOffset = 0;
    player->drill.shakeStep = 0;
    player->drill.unk0FC = 0;
    player->drill.state = 15;
    return FALSE;
}

bool8 Sub_08017234(struct Player *player)
{
    return FALSE;
}

bool8 Sub_08017238(struct Player *player)
{
    s32 key;

    player->drill.phase = DRILL_PHASE_SHAKE;
    if (Sub_080303F4(player) == TRUE && Sub_080304D8(player) == TRUE)
    {
        player->drill.state = 20;
        return TRUE;
    }
    key = Sub_08017B8C(player);
    if (key == DRILL_KEY_RELEASE)
    {
        player->drill.state = 8;
        return TRUE;
    }
    if (key == DRILL_KEY_REVERSE)
    {
        if (Sub_080303A4(player) == TRUE)
        {
            player->drill.state = 18;
            return TRUE;
        }
        player->drill.state = 8;
        return TRUE;
    }
    return FALSE;
}

bool8 Sub_080172A4(struct Player *player)
{
    s32 step = Sub_08017CE8(player);

    if (player->drill.shakeStep <= 3)
        step = -step;
    Sub_08017A94(player, step);
    player->drill.shakeStep = (player->drill.shakeStep + 1) & 7;
    Sub_08017FEC(player);
    return FALSE;
}

bool8 Sub_080172DC(struct Player *player)
{
    player->drill.phase = DRILL_PHASE_TOP;
    player->drill.shifting = FALSE;
    player->drill.gaugeOffset = 0;
    player->drill.speed = Sub_08017984(player);
    player->drill.gaugePos = Sub_08017938(player);
    player->drill.state = 17;
    return TRUE;
}

bool8 Sub_08017334(struct Player *player)
{
    return FALSE;
}

bool8 Sub_08017338(struct Player *player)
{
    s32 key;

    player->drill.phase = DRILL_PHASE_TOP;
    if (Sub_080303F4(player) == TRUE && Sub_080304D8(player) == TRUE)
    {
        player->drill.state = 20;
        return TRUE;
    }
    key = Sub_08017B8C(player);
    if (key == DRILL_KEY_RELEASE)
    {
        player->drill.state = 8;
        return TRUE;
    }
    if (key == DRILL_KEY_REVERSE)
    {
        if (Sub_080303A4(player) == TRUE)
        {
            player->drill.state = 18;
            return TRUE;
        }
        player->drill.state = 8;
        return TRUE;
    }
    return FALSE;
}

bool8 Sub_080173A4(struct Player *player)
{
    u32 result = Sub_08017A94(player, Sub_08017CE8(player));

    Sub_08017FEC(player);
    if (result == 1)
        player->drill.state = 22;
    return FALSE;
}

bool8 Sub_080173D4(struct Player *player)
{
    player->drill.phase = DRILL_PHASE_IDLE;
    player->drill.shifting = FALSE;
    player->drill.anim = 2;
    player->drill.animState = 0;
    player->drill.state = 19;
    return FALSE;
}

bool8 Sub_08017410(struct Player *player)
{
    return FALSE;
}

bool8 Sub_08017414(struct Player *player)
{
    return FALSE;
}

bool8 Sub_08017418(struct Player *player)
{
    if (player->drill.animState == 4)
    {
        Sub_08016924(player);
        Sub_08018DD8();
        Sub_08017EA0(player);
        player->drill.state = 1;
        return TRUE;
    }
    if (player->drill.animState == 5)
    {
        player->drill.animState = 0;
        player->drill.anim = 0;
        player->drill.state = 8;
        return TRUE;
    }
    return FALSE;
}

bool8 Sub_08017470(struct Player *player)
{
    Sub_08018DD8();
    player->drill.spinning = FALSE;
    player->drill.phase = DRILL_PHASE_IDLE;
    player->drill.shifting = FALSE;
    player->drill.anim = 3;
    player->drill.animState = 0;
    player->drill.state = 21;
    return FALSE;
}

bool8 Sub_080174BC(struct Player *player)
{
    return FALSE;
}

bool8 Sub_080174C0(struct Player *player)
{
    return FALSE;
}

bool8 Sub_080174C4(struct Player *player)
{
    if (player->drill.animState == 6)
    {
        player->drill.state = 22;
        return TRUE;
    }
    return FALSE;
}

bool8 Sub_080174F0(struct Player *player)
{
    Sub_08016924(player);
    Sub_08018DD8();
    Sub_08017EA0(player);
    player->drill.state = 23;
    return TRUE;
}

bool8 Sub_08017518(struct Player *player)
{
    return FALSE;
}

bool8 Sub_0801751C(struct Player *player)
{
    if (++player->drill.cooldownTimer >= player->drill.cooldown)
    {
        player->drill.cooldownTimer = 0;
        player->drill.state = 1;
        return TRUE;
    }
    return FALSE;
}

bool8 Sub_08017558(struct Player *player)
{
    return FALSE;
}

void Sub_0801755C(struct Player *player, s32 side)
{
    player->drill.side = side;
}

void Sub_08017568(struct Player *player, s32 anim)
{
    player->drill.anim = anim;
    player->drill.animState = 0;
}

s32 Sub_08017580(struct Player *player)
{
    return player->drill.animState;
}

s32 Sub_0801758C(struct Player *player)
{
    if (Sub_08017800(player) != 3)
        return DRILL_SIDE_NONE;
    return Sub_08017B6C(player);
}

// Side the drill is spinning towards, DRILL_SIDE_NONE when it is not
s32 Sub_080175A8(struct GameState *gs)
{
    return Sub_0801758C(Sub_08011720(gs));
}

s32 Sub_080175B8(struct GameState *gs)
{
    struct Player *player = Sub_08011720(gs);
    s32 index;

    if (Sub_08017800(player) != 3 && Sub_08011964(player) != 3)
        return -1;
    if (Sub_08011AC4(player) != 2)
        return Sub_080119D8(player);
    index = Sub_080119D4(player);
    return gUnk_0822E3B8[index];
}

s32 Sub_08017604(struct GameState *gs, struct Vec2i *out)
{
    struct MapOffset pos;
    struct Player *player;
    s32 side;
    s32 kind;
    s32 pose;

    if (Sub_08011A50(gs, 8) || (side = Sub_080175A8(gs)) == DRILL_SIDE_NONE)
        return DRILL_SIDE_NONE;
    player = Sub_08011720(gs);
    Sub_08011834(player, &pos);
    kind = Sub_080119D4(player);
    pose = Sub_08011964(player);
    if (pose == 3)
        Sub_0802E688(kind, &pos, out);
    else if (pose == 8)
        Sub_0802E91C(kind, &pos, out);
    else
        Sub_0802E5F4(kind, &pos, out);
    return side;
}

s32 Sub_08017678(struct GameState *gs, struct Vec2i *out)
{
    struct MapOffset pos;
    s32 side = Sub_080175A8(gs);
    struct Player *player = Sub_08011720(gs);
    s32 kind;
    s32 pose;

    Sub_08011834(player, &pos);
    kind = Sub_080119D4(player);
    pose = Sub_08011964(player);
    if (pose == 3)
        Sub_0802E688(kind, &pos, out);
    else if (pose == 8)
        Sub_0802E91C(kind, &pos, out);
    else
        Sub_0802E5F4(kind, &pos, out);
    return side;
}

s32 Sub_080176D8(struct GameState *gs)
{
    if (Sub_080175A8(gs) == DRILL_SIDE_NONE)
        return 0;
    return Sub_08011720(gs)->drill.power;
}

s32 Sub_080176FC(struct GameState *gs)
{
    struct Player *player = Sub_08011720(gs);

    if (Sub_080176D8(gs) != 0)
        return Sub_080177A0(player) + 1;
    return 0;
}

s32 Sub_08017724(struct Player *player)
{
    return 0;
}

s16 Sub_08017728(struct Player *player)
{
    return player->drill.push;
}

void Sub_08017734(struct Player *player)
{
    Sub_08016924(player);
    if (Sub_08017C18(player) != 4)
    {
        Sub_08018DD8();
        Sub_08017EA0(player);
    }
}

bool32 Sub_08017758(struct Player *player)
{
    s32 phase = Sub_08017DD8(player);

    if (phase == DRILL_PHASE_IDLE)
        return FALSE;
    if (phase != DRILL_PHASE_STOP)
        player->drill.state = 8;
    return TRUE;
}

void Sub_08017780(struct GameState *gs)
{
    Sub_08017734(Sub_08011720(gs));
}

void Sub_08017790(struct GameState *gs, s32 value)
{
    ((struct Player *)gs->player)->drill.unk05C = value;
}

s32 Sub_080177A0(struct Player *player)
{
    s32 gear = player->drill.fixedGear;

    if (gear == DRILL_GEAR_NONE)
        gear = player->drill.gear;
    return gear;
}

s32 Sub_080177BC(struct Player *player)
{
    s32 gear;

    if (!player->drill.forced && !player->drill.spinning)
        return DRILL_GEAR_NONE;
    gear = player->drill.fixedGear;
    if (gear == DRILL_GEAR_NONE)
        gear = player->drill.gear;
    return gear;
}

s32 Player_GetDrillGear(struct GameState *gs)
{
    return Sub_080177BC(Sub_08011720(gs));
}

s32 Sub_08017800(struct Player *player)
{
    if (player->drill.forced == TRUE)
        return 3;
    if (player->drill.anim == 2)
    {
        if (player->drill.animState == 0)
            return 4;
    }
    else if (player->drill.anim == 3)
    {
        if (player->drill.animState == 0)
            return 5;
    }
    else if (player->drill.spinning == TRUE)
    {
        return 3;
    }
    else if (player->drill.anim == 1)
    {
        if (player->drill.animState == 0)
            return 1;
        if (player->drill.animState == 3)
            return 2;
        if (player->drill.animState == 2)
            return 3;
    }
    return 0;
}

void Sub_08017884(struct Player *player, s32 animState)
{
    player->drill.animState = animState;
}

const struct DrillGearParams *Sub_08017890(s32 type)
{
    return gDrillGearParams[type];
}

const s32 *Sub_080178A0(s32 type, s32 gear)
{
    return gDrillPowerTables[type][gear];
}

const s16 *Sub_080178B4(s32 type, s32 gear)
{
    return gDrillPushTables[type][gear];
}

s16 Sub_080178C8(struct Player *player)
{
    return Sub_080178B4(player->drill.type, Sub_080177BC(player))[0];
}

s16 Sub_080178E8(struct Player *player, s32 gear)
{
    return Sub_080178B4(player->drill.type, gear)[0];
}

s32 Sub_08017900(s32 gear, s32 atMaxGear, s32 index)
{
    if (atMaxGear == TRUE)
        return gUnk_0822EEB0[gear][index];
    return gUnk_0822EEBC[gear][index];
}

s32 Sub_08017928(s32 index)
{
    return gUnk_0822EEC8[index];
}

// Gauge position for the current speed
s32 Sub_08017938(struct Player *player)
{
    const struct DrillGearParams *params = &Sub_08017890(player->drill.type)[Sub_080177A0(player)];
    s32 index = player->drill.speed >> params->gaugeShift;

    index = Sub_08017900(Sub_080177A0(player), player->drill.atMaxGear, index);
    return index;
}

s32 Sub_08017984(struct Player *player)
{
    return Sub_08017890(player->drill.type)[Sub_080177A0(player)].cruiseSpeed;
}

void Sub_080179AC(struct Player *player)
{
    player->drill.power = 0;
    if (player->drill.spinning)
    {
        const struct DrillGearParams *params = &Sub_08017890(player->drill.type)[Sub_080177A0(player)];
        s32 index = player->drill.speed >> params->powerShift;

        player->drill.power = Sub_080178A0(player->drill.type, Sub_080177A0(player))[index];
    }
}

void Sub_08017A1C(struct Player *player)
{
    player->drill.push = 0;
    if (player->drill.spinning)
    {
        const struct DrillGearParams *params = &Sub_08017890(player->drill.type)[Sub_080177A0(player)];
        s16 index = player->drill.speed >> params->pushShift;

        player->drill.push = Sub_080178B4(player->drill.type, Sub_080177A0(player))[index];
    }
}

// Accelerates: 0 stopped, 1 at top speed, 2 in between
u32 Sub_08017A94(struct Player *player, s32 delta)
{
    s32 oldSpeed = player->drill.speed;
    const struct DrillGearParams *params;
    s32 cruise;

    player->drill.speed = oldSpeed + delta;
    params = Sub_08017890(player->drill.type);
    params += Sub_080177A0(player);
    cruise = Sub_08017984(player);
    if (player->drill.speed > params->maxSpeed)
        player->drill.speed = params->maxSpeed;
    else if (player->drill.speed < 0)
        player->drill.speed = 0;
    if (oldSpeed < cruise && player->drill.speed > cruise)
        player->drill.speed = cruise;
    player->drill.gaugePos = Sub_08017938(player);
    if (player->drill.speed == 0)
        return 0;
    if (player->drill.speed == params->maxSpeed)
        return 1;
    return 2;
}

// Speed zone: 0 below cruising speed, 1 at it, 2 above it, 3 at top speed
s32 Sub_08017B1C(struct Player *player)
{
    const struct DrillGearParams *params = Sub_08017890(player->drill.type);
    s32 speed;

    params += Sub_080177A0(player);
    speed = player->drill.speed;
    if (speed < params->cruiseSpeed)
        return 0;
    if (speed == params->cruiseSpeed)
        return 1;
    if (speed == params->maxSpeed)
        return 3;
    return 2;
}

s32 Sub_08017B6C(struct Player *player)
{
    if (player->drill.forced == TRUE)
        return player->drill.forcedSide;
    return player->drill.side;
}

s32 Sub_08017B8C(struct Player *player)
{
    return Sub_08017D74(player, Sub_08017B6C(player), player->drill.ignoredKey);
}

void Sub_08017BAC(struct Player *player)
{
}

void Sub_08017BB0(struct GameState *gs)
{
    ((struct Player *)gs->player)->drill.gaugeDirty = TRUE;
}

// Highest gear the player owns
s32 Sub_08017BC0(struct Player *player)
{
    struct GameState *gs;
    s32 gear;

    if (player->drill.fixedMaxGear != DRILL_GEAR_NONE)
        return player->drill.fixedMaxGear;
    gs = player->room;
    gear = gs->unkEF != 0;
    if (gs->unkF0 != 0)
        gear++;
    return gear;
}

s32 Sub_08017BF0(struct Player *player)
{
    return player->drill.unk064;
}

s32 Sub_08017BFC(struct GameState *gs)
{
    return Sub_08017BF0(Sub_08011720(gs));
}

void Sub_08017C0C(struct Player *player, s32 mode)
{
    player->drill.mode = mode;
}

s32 Sub_08017C18(struct Player *player)
{
    return player->drill.mode;
}

void Sub_08017C24(struct GameState *gs, u32 mode)
{
    struct Player *player = Sub_08011720(gs);

    if (Sub_08017C18(player) == 4)
    {
        if (mode != 5)
            return;
    }
    else
    {
        switch (mode)
        {
        case 0:
        case 1:
        case 4:
            break;
        case 2:
            Sub_08018DD8();
            break;
        case 3:
            Sub_08017734(player);
            break;
        case 5:
            mode = 0;
            break;
        }
    }
    Sub_08017C0C(player, mode);
}

void Sub_08017C88(struct GameState *gs, s32 hidden)
{
    struct Player *player = Sub_08011720(gs);

    switch (hidden)
    {
    case 1:
        player->drill.gaugeHidden = hidden;
        Sub_08018DD8();
        break;
    case 0:
        player->drill.gaugeHidden = hidden;
        Sub_08017BB0(gs);
        break;
    }
}

s32 Sub_08017CBC(struct Player *player)
{
    switch (Sub_080177BC(player))
    {
    case 0:
        return 3;
    case 1:
        return 2;
    case 2:
        return 1;
    }
    return 0;
}

s32 Sub_08017CE8(struct Player *player)
{
    switch (Sub_080177BC(player))
    {
    case 1:
        return 1;
    case 0:
    case 2:
        return 4;
    }
    return 0;
}

s32 Sub_08017D10(struct Player *player)
{
    switch (Sub_080177BC(player))
    {
    case 0:
        return 6;
    case 1:
        return 6;
    case 2:
        return 6;
    }
    return 0;
}

bool32 Sub_08017D34(struct Player *player)
{
    const struct DrillGearParams *params = &Sub_08017890(player->drill.type)[Sub_080177A0(player)];

    if (params->minSpeed == 0 || player->drill.speed >= params->minSpeed)
        return FALSE;
    return TRUE;
}

s32 Sub_08017D74(struct Player *player, s32 side, s32 ignoredKey)
{
    s32 forward, reverse;

    if (side == DRILL_SIDE_L)
    {
        forward = KEY_L;
        reverse = KEY_R;
    }
    else
    {
        forward = KEY_R;
        reverse = KEY_L;
    }
    if (forward == ignoredKey)
        forward = 0;
    if (reverse == ignoredKey)
        reverse = 0;
    if (Sub_080119F0(player, forward))
        return DRILL_KEY_FORWARD;
    if (Sub_080119F0(player, reverse))
        return DRILL_KEY_REVERSE;
    if (Sub_08011A04(player, forward))
        return DRILL_KEY_NONE;
    return DRILL_KEY_RELEASE;
}

s32 Sub_08017DD8(struct Player *player)
{
    return player->drill.phase;
}

s32 Sub_08017DE4(struct GameState *gs)
{
    return Sub_08017DD8(Sub_08011720(gs));
}

void Sub_08017DF4(struct Player *player, s32 key)
{
    player->drill.ignoredKey = key;
}

void Sub_08017E00(struct GameState *gs, s32 side)
{
    Sub_08011720(gs)->drill.lockedSide = side;
}

void Sub_08017E18(struct GameState *gs, s32 gear, s32 maxGear, s32 forced, s32 forcedSide)
{
    struct Player *player = Sub_08011720(gs);

    player->drill.fixedGear = gear;
    player->drill.fixedMaxGear = maxGear;
    player->drill.forced = forced;
    player->drill.forcedSide = forcedSide;
}

void Sub_08017E48(struct Player *player, s32 value)
{
    player->drill.unk040 = value;
}

s32 Sub_08017E54(struct Player *player)
{
    return player->drill.unk040;
}

void Sub_08017E60(struct GameState *gs, s32 value)
{
    Sub_08017E48(Sub_08011720(gs), value);
}

void Sub_08017E74(struct Player *player)
{
    if (!Sub_08011B74(player))
        Sub_08029E54(player->drill.sound);
}

void Sub_08017E94(struct Player *player)
{
    Sub_08017E74(player);
}

void Sub_08017EA0(struct Player *player)
{
    Sub_0802A0B0(player->drill.sound);
    m4aMPlayStop(&gUnk_03006B50);
}

void Sub_08017EBC(struct Player *player)
{
    Sub_08017EA0(player);
}

// Bends the drill sound's pitch with its speed
void Sub_08017EC8(struct Player *player)
{
    s32 gear = Sub_080177BC(player);

    if (gear != player->drill.lastGear)
        player->drill.lastGear = gear;
    if (gear != DRILL_GEAR_NONE)
    {
        s32 value = player->drill.speed >> 1;
        s32 pitch;

        if (value > 31)
            value = 64 - value;
        pitch = gDrillPitchBase[gear];
        pitch += value << gDrillPitchShift[gear];
        value = gDrillPitchMax[gear];
        pitch = pitch > value ? value : pitch;
        if (pitch > 0xAB7)
            pitch = 0xAB7;
        m4aMPlayPitchControl(&gUnk_03006B50, 0xFFFF, pitch);
    }
}

void Sub_08017F48(struct Player *player)
{
    s32 startX[2] = {32, -2};

    if (player->drill.altGauge == TRUE)
    {
        Sub_080F2624(player);
        return;
    }
    player->drill.gaugeSide = Sub_08017B6C(player);
    player->drill.gaugeX = startX[player->drill.gaugeSide];
    player->drill.gaugeY = 9;
    Sub_08018D80();
    Sub_08018D0C(player);
    Sub_08018D30(player);
    Sub_08018414(player, player->drill.gaugeSide);
    Sub_08018DF8();
    Sub_08018DC0(player->drill.gaugeHidden);
    if (player->drill.gaugeSide == DRILL_SIDE_L)
        Sub_08018E94(gDrillGaugePaletteL, 0xE0, 0x20);
    else
        Sub_08018E94(gDrillGaugePaletteR, 0xE0, 0x20);
}

void Sub_08017FEC(struct Player *player)
{
    s32 x, y;
    s32 gearX[2] = {0, 26};
    s32 side;

    if (player->drill.gaugeHidden == TRUE)
    {
        Sub_08018DD8();
        return;
    }
    if (player->drill.altGauge == TRUE)
    {
        Sub_080F2674(player);
        return;
    }
    side = player->drill.gaugeSide;
    Sub_08018BF4(player, &x, &y);
    if (player->drill.gaugeDirty == TRUE)
    {
        player->drill.gaugeDirty = FALSE;
        Sub_08018D80();
        if (player->drill.gaugeSide == DRILL_SIDE_L)
            Sub_08018E94(gDrillGaugePaletteL, 0xE0, 0x20);
        else
            Sub_08018E94(gDrillGaugePaletteR, 0xE0, 0x20);
        Sub_08018414(player, side);
        Sub_08018DC0(player->drill.gaugeHidden);
    }
    else
    {
        Sub_08018498(player, side);
    }
    if (player->drill.shifting == TRUE)
    {
        if (!player->drill.shiftGaugeShown)
        {
            player->drill.shiftGaugeShown = TRUE;
            Sub_08018414(player, side);
        }
        Sub_08018C28(x, y, side, player->drill.shiftTimer);
        Sub_080188E0(gearX[side], 6, Sub_080177A0(player));
    }
    else if (!player->drill.sliding && player->drill.unk064 == 1)
    {
        player->drill.sliding = TRUE;
        player->drill.slideState = 0;
        player->drill.flashing = TRUE;
        player->drill.flashState = 0;
        player->drill.unk0C8 = 0;
        if (!player->drill.shiftGaugeShown)
        {
            player->drill.shiftGaugeShown = TRUE;
            Sub_08018414(player, side);
        }
        Sub_08018244(player);
    }
    else if (player->drill.sliding == TRUE)
    {
        if (!player->drill.shiftGaugeShown)
        {
            player->drill.shiftGaugeShown = TRUE;
            Sub_08018414(player, side);
        }
        Sub_08018244(player);
    }
    else
    {
        if (player->drill.shiftGaugeShown == TRUE)
        {
            player->drill.shiftGaugeShown = FALSE;
            Sub_08018414(player, side);
        }
        Sub_080186E4(player, x, y, player->drill.gaugePos + player->drill.gaugeOffset, side);
        Sub_080188E0(gearX[side], 6, Sub_080177A0(player));
    }
    if (player->drill.flashing == TRUE)
    {
        switch (player->drill.flashState)
        {
        case 0:
            player->drill.blendA += 2;
            if (player->drill.blendA > 15)
            {
                player->drill.blendA = 16;
                player->drill.flashState++;
            }
            break;
        case 1:
            player->drill.blendA -= 2;
            if (player->drill.blendA <= 10)
            {
                player->drill.blendA = 10;
                player->drill.flashing = FALSE;
                player->drill.flashState = 0;
            }
            break;
        }
    }
    Sub_08018D30(player);
    Sub_08018DF8();
    Sub_08018DC0(player->drill.gaugeHidden);
    if (side == DRILL_SIDE_L)
    {
        if (player->drill.gaugeX > 24)
            player->drill.gaugeX--;
    }
    else
    {
        if (player->drill.gaugeX <= 4)
            player->drill.gaugeX++;
    }
}

// Gauge animation played after shifting up
void Sub_08018244(struct Player *player)
{
    s32 startX[2] = {2, -2};
    s32 gearOffsets[2][4] = {{-2, 2, -1, 0}, {0, 0, 0, 0}};
    s32 slideOffsets[2][4] = {{-2, 0, -1, 0}, {0, 0, 0, 0}};
    s32 scrollOffsets[2][4] = {{4, -4, 2, -2}, {0, 0, 0, 0}};
    s32 x, y;
    s32 gearX[2] = {0, 26};
    s32 side = player->drill.gaugeSide;
    s32 offset;

    switch (player->drill.slideState)
    {
    case 0:
        player->drill.slideX = startX[side];
        player->drill.slideSteps[0] = 0;
        player->drill.slideSteps[1] = 0;
        player->drill.slideState++;
    case 1:
        player->drill.slideX = slideOffsets[0][player->drill.slideSteps[0]];
        if (side == DRILL_SIDE_L)
            player->drill.slideX = -player->drill.slideX;
        Sub_08018BF4(player, &x, &y);
        if (player->drill.slideSteps[0] <= 3)
        {
            Sub_08018CEC(x, y, side);
            Sub_08018E2C(scrollOffsets[0][player->drill.slideSteps[0]] << 8);
            player->drill.slideSteps[0]++;
        }
        else
        {
            Sub_08018414(player, side);
            Sub_080186E4(player, x, y, player->drill.shiftTimer, side);
        }
        if (player->drill.slideX < 0)
            player->drill.slideX++;
        else if (player->drill.slideX > 0)
            player->drill.slideX--;
        offset = gearOffsets[0][player->drill.slideSteps[1]];
        Sub_080188E0(gearX[side], offset + 6, Sub_080177A0(player));
        if (player->drill.slideSteps[1] <= 3)
            player->drill.slideSteps[1]++;
        if (player->drill.slideSteps[1] > 3 && player->drill.slideSteps[0] > 3 && player->drill.slideX == 0)
        {
            player->drill.sliding = FALSE;
            player->drill.shiftGaugeShown = TRUE;
            for (x = 0; x < 8; x++)
                player->drill.slideSteps[x] = 0;
            Sub_08018E2C(0);
        }
        break;
    }
}

// Draws the whole gauge background
void Sub_08018414(struct Player *player, s32 side)
{
    switch (side)
    {
    case DRILL_SIDE_L:
        if (!player->drill.sliding && !player->drill.shifting)
            Bg_CopyToTilemapRect(1, gDrillGaugeTilemapL, 0, 0, 32, 32);
        else
            Bg_CopyToTilemapRect(1, gDrillShiftTilemapL, 0, 0, 32, 32);
        break;
    case DRILL_SIDE_R:
        if (!player->drill.sliding && !player->drill.shifting)
            Bg_CopyToTilemapRect(1, gDrillGaugeTilemapR, 0, 0, 32, 32);
        else
            Bg_CopyToTilemapRect(1, gDrillShiftTilemapR, 0, 0, 32, 32);
        break;
    }
}

// Redraws only the rows the needle moves over
void Sub_08018498(struct Player *player, s32 side)
{
    switch (side)
    {
    case DRILL_SIDE_L:
        Bg_CopyToTilemapRect(1, (!player->drill.sliding && !player->drill.shifting) ? gDrillGaugeTilemapL + 4 * 32 : gDrillShiftTilemapL + 4 * 32, 0, 4, 32, 11);
        break;
    case DRILL_SIDE_R:
        Bg_CopyToTilemapRect(1, (!player->drill.sliding && !player->drill.shifting) ? gDrillGaugeTilemapR + 4 * 32 : gDrillShiftTilemapR + 4 * 32, 0, 4, 32, 11);
        break;
    }
}

void Sub_08018524(s32 x, s32 y, u32 flip, s32 value)
{
    if (x >= -1 && x < 32)
    {
        u16 tile = 0xE07C;

        if (value != 0)
            tile = 0xE062;
        tile |= flip;
        Sub_08018E04(x, y, tile);
        Sub_08018E04(x, y + 1, (u16)(tile | TILE_VFLIP));
    }
}

void Sub_08018568(s32 x, s32 y, s32 side)
{
    if (side == DRILL_SIDE_L)
    {
        if (x > 6)
        {
            Sub_08018E04(x, y, 0xE480);
            Sub_08018E04(x, y + 1, 0xE480 | TILE_VFLIP);
        }
        else
        {
            Sub_08018E04(x, y, 0xE492);
            Sub_08018E04(x, y + 1, 0xE492 | TILE_VFLIP);
        }
    }
    else
    {
        if (x <= 22)
        {
            Sub_08018E04(x, y, 0xE080);
            Sub_08018E04(x, y + 1, 0xE080 | TILE_VFLIP);
        }
        else
        {
            Sub_08018E04(x, y, 0xE092);
            Sub_08018E04(x, y + 1, 0xE092 | TILE_VFLIP);
        }
    }
}

void Sub_080185EC(s32 x, s32 y, u32 flip, s32 fill)
{
    if (x >= -1 && x < 32)
    {
        u16 tile;

        switch (fill)
        {
        case 0:
            tile = 0xE052;
            break;
        case 1:
            tile = 0xE0AC;
            break;
        default:
            tile = 0xE0AB;
            break;
        }
        tile |= flip;
        Sub_08018E04(x, y, tile);
        Sub_08018E04(x, y + 1, (u16)(tile | TILE_VFLIP));
    }
}

void Sub_08018640(s32 x, s32 y, u32 flip, s32 value)
{
    u16 tile = 0xE0AE;

    if (value <= 32)
        tile = 0xE091;
    else if (value <= 33)
        tile = 0xE0AD;
    tile |= flip;
    Sub_08018E04(x, y, tile);
    Sub_08018E04(x, y + 1, (u16)(tile | TILE_VFLIP));
}

void Sub_08018688(s32 x, s32 y, u32 flip, s32 value)
{
    u16 tiles[3] = {0xE091, 0xE07F, 0xE0A2};
    u16 tile;

    if (value > 2)
        value = 2;
    else if (value < 0)
        value = 0;
    tile = tiles[value] | flip;
    Sub_08018E04(x, y, tile);
    Sub_08018E04(x, y + 1, tile | TILE_VFLIP);
}

// Draws the speed bar
void Sub_080186E4(struct Player *player, s32 x, s32 y, s32 value, s32 side)
{
    u32 flip = 0;
    s32 dx = 1;
    s32 i, full;

    if (side == DRILL_SIDE_L)
    {
        dx = -1;
        flip = TILE_HFLIP;
    }
    Sub_08018798(player, side);
    Sub_08018524(x, y, flip, value);
    x += dx;
    i = 0;
    for (full = value >> 1; full != 0 && i < 16; full--)
    {
        Sub_080185EC(x, y, flip, 2);
        x += dx;
        i++;
    }
    if (value < 32 && (value & 1))
    {
        Sub_080185EC(x, y, flip, 1);
        x += dx;
        i++;
    }
    while (i < 16)
    {
        Sub_080185EC(x, y, flip, 0);
        x += dx;
        i++;
    }
    Sub_08018640(x, y, flip, value);
    x += dx;
    Sub_08018568(x, y, side);
}

void Sub_08018798(struct Player *player, s32 side)
{
    if (side == DRILL_SIDE_L)
    {
        if (!player->drill.sliding && !player->drill.shifting)
            Sub_08018E3C(gDrillGaugeTilemapL, 6, 8, 6, 8, 6, 4);
        else
            Sub_08018E3C(gDrillShiftTilemapL, 6, 8, 6, 8, 6, 4);
    }
    else
    {
        // Both cases use the same tilemap
        if (!player->drill.sliding && !player->drill.shifting)
            Sub_08018E3C(gDrillGaugeTilemapR, 18, 8, 18, 8, 6, 4);
        else
            Sub_08018E3C(gDrillGaugeTilemapR, 18, 8, 18, 8, 6, 4);
    }
}

void Sub_08018838(s32 x, s32 y, s32 side)
{
    if (side == DRILL_SIDE_L)
        Sub_08018E3C(gDrillPartsTilemap, x, y, 0, 2, 13, 2);
    else
        Sub_08018E3C(gDrillPartsTilemap, x, y, 0, 0, 13, 2);
}

void Sub_08018884(s32 x, s32 y, s32 side)
{
    if (side == DRILL_SIDE_L)
    {
        s32 width;

        x -= 16;
        width = 17;
        if (x + width > 31)
            width = 32 - x;
        Sub_08018E3C(gDrillPartsTilemap, x, y, 13, 2, width, 2);
    }
    else
    {
        Sub_08018E3C(gDrillPartsTilemap, x, y, 13, 0, 17, 2);
    }
}

// Draws the gear number
void Sub_080188E0(s32 x, s32 y, s32 gear)
{
    const u16 *tilemaps[DRILL_GEAR_COUNT] = {gDrillGearTilemap1, gDrillGearTilemap2, gDrillGearTilemap3};

    Sub_08018E3C(tilemaps[gear], x, y, 0, 0, 4, 7);
}

void Sub_0801891C(s32 x, s32 y, s32 value)
{
    u16 topTiles[5] = {0xE057, 0xE058, 0xE059, 0xE05A, 0xE05B};
    u16 bottomTiles[5] = {0xE06A, 0xE06B, 0xE06C, 0xE06D, 0xE06E};

    if (value > 4)
        value = 4;
    else if (value < 0)
        value = 0;
    Sub_08018E04(x, y, topTiles[value]);
    Sub_08018E04(x, y + 1, bottomTiles[value]);
}

void Sub_08018984(s32 x, s32 y, s32 value)
{
    u16 topTiles[5] = {0xE0A3, 0xE0A4, 0xE0A5, 0xE0A6, 0xE05C};
    u16 bottomTiles[5] = {0xE0A7, 0xE0A8, 0xE0A9, 0xE0AA, 0xE06F};

    if (value > 4)
        value = 4;
    else if (value < 0)
        value = 0;
    Sub_08018E04(x, y, topTiles[value]);
    Sub_08018E04(x, y + 1, bottomTiles[value]);
}

void Sub_080189EC(s32 x, s32 y, s32 value, u32 flip)
{
    u16 tiles[5] = {0xE052, 0xE053, 0xE054, 0xE055, 0xE056};
    u16 tile;

    if (value > 4)
        value = 4;
    else if (value < 0)
        value = 0;
    tile = tiles[value] | flip;
    Sub_08018E04(x, y, tile);
    Sub_08018E04(x, y + 1, tile | TILE_VFLIP);
}

void Sub_08018A48(s32 side)
{
    if (side == DRILL_SIDE_L)
        Sub_08018E3C(gDrillPartsTilemap, 4, 7, 9, 4, 3, 5);
    else
        Sub_08018E3C(gDrillPartsTilemap, 23, 7, 0, 4, 3, 5);
}

void Sub_08018A94(s32 x, s32 side)
{
    u16 tile;

    if (side == DRILL_SIDE_L)
    {
        if (x > 24)
        {
            x -= 17;
            tile = 0xE4A2;
            Sub_08018E04(x, 9, tile);
            Sub_08018E04(x, 10, tile | TILE_VFLIP);
            x--;
            tile = 0xE480;
            Sub_08018E04(x, 9, tile);
            Sub_08018E04(x, 10, tile | TILE_VFLIP);
        }
        else
        {
            x -= 17;
            tile = 0xE4A2;
            Sub_08018E04(x, 9, tile);
            Sub_08018E04(x, 10, tile | TILE_VFLIP);
        }
    }
    else
    {
        if (x <= 4)
        {
            x += 17;
            tile = 0xE0A2;
            Sub_08018E04(x, 9, tile);
            Sub_08018E04(x, 10, tile | TILE_VFLIP);
            x++;
            tile = 0xE080;
            Sub_08018E04(x, 9, tile);
            Sub_08018E04(x, 10, tile | TILE_VFLIP);
        }
        else
        {
            x += 17;
            tile = 0xE0A2;
            Sub_08018E04(x, 9, tile);
            Sub_08018E04(x, 10, tile | TILE_VFLIP);
        }
    }
}

void Sub_08018B60(s32 x, s32 side)
{
    if (side == DRILL_SIDE_L)
    {
        if (x > 24)
            Sub_08018E3C(gDrillPartsTilemap, 4, 7, 12, 4, 3, 5);
        else
            Sub_08018E3C(gDrillPartsTilemap, 4, 7, 15, 4, 3, 5);
    }
    else
    {
        if (x <= 4)
            Sub_08018E3C(gDrillPartsTilemap, 23, 7, 3, 4, 3, 5);
        else
            Sub_08018E3C(gDrillPartsTilemap, 23, 7, 6, 4, 3, 5);
    }
}

void Sub_08018BF4(struct Player *player, s32 *x, s32 *y)
{
    *x = player->drill.gaugeX + player->drill.slideX;
    *y = player->drill.gaugeY + player->drill.slideY;
}

// Draws the gear-shift timing bar
void Sub_08018C28(s32 x, s32 y, s32 side, s32 timer)
{
    s32 dx;
    u32 flip;
    s32 value;
    s32 i;

    Sub_08018A48(side);
    if (side == DRILL_SIDE_L)
    {
        Sub_08018838(x - 12, y, side);
        dx = -1;
        flip = TILE_HFLIP;
        x -= 13;
    }
    else
    {
        Sub_08018838(x, y, side);
        dx = 1;
        flip = 0;
        x += 13;
    }
    value = Sub_08017928(timer - 1);
    if (side == DRILL_SIDE_R)
        Sub_0801891C(x, y, value);
    else
        Sub_08018984(x, y, value);
    value -= 4;
    x += dx;
    i = 1;
    // FAKEMATCH: equivalent to `while (value > 0 && i < 4)`. The nested loop stops
    // the compiler from folding away the first `i < 4` check.
    while (value > 0)
    {
        while (i < 4)
        {
            Sub_080189EC(x, y, value, flip);
            value -= 4;
            x += dx;
            i++;
            if (value <= 0)
                goto drawRest;
        }
        if (i >= 4)
            break;
    }
drawRest:
    for (; i < 4; i++)
    {
        Sub_080189EC(x, y, value, flip);
        x += dx;
    }
    Sub_08018688(x, y, flip, value);
}

void Sub_08018CEC(s32 x, s32 y, s32 side)
{
    Sub_08018884(x, y, side);
    Sub_08018B60(x, side);
    Sub_08018A94(x, side);
}

void Sub_08018D0C(struct Player *player)
{
    player->drill.flashing = FALSE;
    player->drill.blendA = 10;
    player->drill.blendB = 12;
}

void Sub_08018D30(struct Player *player)
{
    Sub_08018DE4(player->drill.blendA, player->drill.blendB);
}

void Sub_08018D50(struct GameState *gs, s32 blendA, s32 blendB)
{
    struct Player *player = Sub_08011720(gs);

    player->drill.flashing = FALSE;
    player->drill.blendA = blendA;
    player->drill.blendB = blendB;
    Sub_08018DE4(player->drill.blendA, player->drill.blendB);
}

void Sub_08018D80(void)
{
    Sub_08018DD8();
    Gfx_SetDispReg(0x50, 0x3D42);
    Bg_LoadTiles(1, gDrillGaugeTiles, 0x2000, 0);
    Bg_FillTilemapRectRaw(1, 0xFF, 0, 0, 32, 32);
}

void Sub_08018DC0(s32 hidden)
{
    if (!hidden)
        Bg_ShowAndSync(1);
    else
        Bg_HideAndSync(1);
}

void Sub_08018DD8(void)
{
    Bg_HideAndSync(1);
}

void Sub_08018DE4(s32 blendA, s32 blendB)
{
    Gfx_SetDispReg(0x52, (blendB << 8) | blendA);
}

void Sub_08018DF8(void)
{
    Bg_CopyTilemapBufferToVram(1);
}

void Sub_08018E04(s32 x, s32 y, u32 tile)
{
    Bg_FillTilemapRectRaw(1, tile, x, y, 1, 1);
}

void Sub_08018E2C(s32 y)
{
    Bg_ChangeY(1, y, 0);
}

// Copies a rectangle out of a 32-tile-wide tilemap
void Sub_08018E3C(const u16 *src, s32 destX, s32 destY, s32 srcX, s32 srcY, s32 width, s32 height)
{
    s32 row = srcY;
    s32 end = srcY + height;

    for (; row < end; row++, destY++)
    {
        Bg_CopyToTilemapRect(1, &src[row * 32 + srcX], destX, destY, width, 1);
    }
}
