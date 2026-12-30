#include "global.h"
#include "main.h"
#include "irq_dma.h"
#include "dma_heap.h"
#include "math_rng.h"
#include "sprite_core.h"
#include "engine_0c428.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void Sub_08007034(void);                                                             // Update layers
extern void Sub_080070B4(struct RoomLayer *layer, s16 x, s16 y);                            // Draw layer at position
extern void Sub_08007A98(struct RoomLayer *layer, u16 speed, u8 field);                     // Set layer speed
extern void Sub_08007B6C(struct RoomLayer *layer, const struct RoomMapHeader *map);         // Set layer map
extern void Sub_08007B94(struct RoomLayer *layer, const struct RoomMapHeader *map, u32 halfBlocks, u8 bg, u16 charBase, u16 mapBase, u8 priority); // Init layer
extern void Sub_08007ECC(struct RoomLayer *layer, struct RoomRect *out);                    // Get layer limits
extern void Sub_08007F74(struct RoomLayer *layer, u8 index);                                // Set layer block buffer
extern void Sub_08008024(struct RoomLayer *layer);                                          // Load layer blocks
extern void Sub_080086D4(u8 bg);                                                            // Attach tilemap buffer
extern void Sub_08008768(struct RoomLayer *layer, struct RoomLayer *linked, u32 halfBlocks, u16 mapId, u8 bg, u8 linkedBg, u16 charBase, u16 mapBase, u16 linkedMapBase, u8 priority, u8 linkedPriority); // Init map
extern void Sub_08008820(struct RoomLayer *layer, s16 x, s16 y);                            // Draw map at position
extern void Sub_08008848(struct RoomLayer *layer);
extern void Sub_08008854(struct RoomLayer *layer);
extern void Sub_08008860(struct RoomLayer *layer, u16 speed, u8 field);                     // Set map speed
extern void Sub_08008888(struct RoomLayer *layer);
extern void Sub_080088A4(struct RoomLayer *layer);
extern u8 Sub_08008900(u16 position);                                                       // Get block id
extern const struct RoomMapHeader *Sub_08009280(u32 roomId);
extern bool32 Sub_08009294(u32 roomId);                                                     // Has parallax background
extern const struct RoomMapHeader *Sub_080092B4(u32 roomId);                                // Parallax map
extern const struct RoomPoint *Sub_080092CC(u32 roomId);                                    // Parallax factors
extern void Sub_08009710(struct RoomLayer *layer, struct RoomRect *a, struct RoomRect *b);  // Save rects
extern void Sub_0800972C(struct RoomLayer *layer, struct RoomRect *a, struct RoomRect *b);  // Restore rects
extern bool32 Sub_08009748(u32 roomId);
extern bool32 Sub_08009BC4(void);
extern void Sub_0800A87C(struct Room *room, u32 state);
extern u32 Sub_0800BEAC(struct Room *room);
extern void Sub_0800C150(struct Room *room, u32 a, u32 b, u32 c, u32 d);
extern void Sub_0800C284(struct Room *room, u32 roomId, u32 warpId);
extern void Sub_0800C2CC(struct Room *room, u32 roomId, u32 warpId, struct RoomPoint *pos);
extern void Sub_0800F684(struct Room *room);
extern void Sub_0800F77C(struct RoomRect *out, s16 x, s16 y);                               // Block rect at a position
extern void Sub_0800FBA0(struct Room *room, u16 position, struct RoomPoint *out);
extern void Sub_0800E9AC(struct Room *room, struct RoomRect *out);
extern void Sub_080117BC(struct Room *room, struct RoomPoint *out);
extern u32 Sub_08011FF0(u32 roomId);
extern bool32 Sub_080120A8(u32 a, u16 b, const struct RoomRect *rect, struct UnkE470 *out, u32 *e);
extern void Sub_0801291C(void);
extern void Sub_08012B10(void);
extern void Sub_08012B84(struct RoomRect *rect, s16 left, s16 top, s16 right, s16 bottom);  // Set rect
extern void Sub_08012BAC(struct RoomPoint *point, s16 x, s16 y);                            // Set point
extern u8 Sub_08012D40(const struct RoomRect *rect, const struct RoomPoint *point);         // Is point in rect
extern u8 Sub_08015B30(struct RoomLayer *layer, u32 kind, s16 x, s16 y);
extern bool32 Sub_08015D14(u32 blockId);                                                     // Is block solid
extern u16 Sub_08015D54(struct RoomLayer *layer, u16 position);
extern u16 Sub_08015EDC(struct RoomLayer *layer, s16 x, s16 y);                             // Pixel to block position
extern u16 Sub_08015F84(struct RoomLayer *layer);                                           // Blocks per row
extern void Sub_08015F94(struct RoomLayer *layer, u16 position, struct RoomPoint *out);     // Block position to pixel
extern u8 Sub_08016484(struct RoomLayer *layer, s16 *x);                                    // Clamp x
extern u8 Sub_080164EC(struct RoomLayer *layer, s16 *y);                                    // Clamp y
extern void Sub_08019078(void);
extern void Sub_08019B54(u32 a);
extern void Sub_0801AEA8(u32 roomId);
extern void Sub_08020ECC(void);
extern void Sub_08038C9C(struct Room *room);
extern bool32 Sub_08042C04(RoomFunc func);
extern void Sub_08059DF8(struct Room *room);
extern void Sub_08062264(void);
extern void Sub_080737F8(struct Room *room);
extern void Sub_0807381C(struct Room *room);
extern void Sub_08073840(struct Room *room);
extern void Sub_08073CB8(struct Room *room, u32 a);
extern u16 Sub_08076264(struct Room *room, u32 roomId);
extern void Sub_080762A4(struct Room *room, u32 a);
extern void Sub_0807CC54(void);
extern s32 Div(s32 num, s32 denom);                                                         // 0x080F8700

#define OUTSIDE_LIMITS(layer, px, py)                                   \
    ((px) < (layer)->limits.left || (px) >= (layer)->limits.right       \
  || (py) < (layer)->limits.top || (py) >= (layer)->limits.bottom)

bool32 Sub_0800C428(struct Room *room)
{
    if (Dma_CheckRequest(-1) != -1)
    {
        switch (room->step)
        {
        case 0:
            Irq_SetVBlankCallback(NULL);
            Dma_RequestFill(0, (void *)VRAM, 0x8000, DMA_REQUEST_32BIT);
            Dma_RequestFill(0, (void *)(VRAM + 0x8000), 0x8000, DMA_REQUEST_32BIT);
            Dma_RequestFill(0, (void *)(VRAM + 0x10000), 0x8000, DMA_REQUEST_32BIT);
            if (Sub_08009BC4())
                Dma_RequestFill(0x7FFF7FFF, (void *)PLTT, 0x400, DMA_REQUEST_32BIT);
            else if (room->id == 177)
                Dma_RequestFill(0x7FFF7FFF, (void *)PLTT, 0x400, DMA_REQUEST_32BIT);
            else
                Dma_RequestFill(0, (void *)PLTT, 0x400, DMA_REQUEST_32BIT);
            break;
        case 1:
            Gfx_InitBgSystem();
            Sub_08019078();
            Sub_08019B54(1);
            break;
        case 2:
            Gfx_SetDispReg(0, 0x1040);
            Sub_0800C578(room, FALSE);
            Bg_ShowAndSync(gRoomLayers[2].bg);
            if (room->layer->linked != NULL)
                Bg_ShowAndSync(gRoomLayers[1].bg);
            break;
        case 3:
            Sub_0807CC54();
            Sprite_SetCameraX(-room->x);
            Sprite_SetCameraY(-room->y);
            room->step = 0;
            return TRUE;
        }
        room->step++;
    }
    return FALSE;
}

void Sub_0800C558(struct Room *room)
{
    gRoomState.unkA = Sub_08076264(room, room->id);
    Sub_080762A4(room, gRoomState.unkA);
}

void Sub_0800C578(struct Room *room, u32 keepLimits)
{
    const struct RoomBgConfig *config = gRoomBgConfigs[room->id];

    Bg_InitFromTemplates(config->mode, config->bgs, config->bgCount);
    if (config->mainSlot != ROOM_BG_NONE)
        Sub_080086D4(config->bgs[config->mainSlot].bg);
    if (config->linkedSlot != ROOM_BG_NONE)
        Sub_080086D4(config->bgs[config->linkedSlot].bg);
    if (config->textSlot != ROOM_BG_NONE)
        Sub_080086D4(config->bgs[config->textSlot].bg);
    if (config->backSlot != ROOM_BG_NONE)
        Sub_080086D4(config->bgs[config->backSlot].bg);

    Sub_08008768(room->layer, &gRoomLayers[1], Sub_08009748(room->id), room->id,
        config->bgs[config->mainSlot].bg,
        config->bgs[config->linkedSlot].bg,
        config->bgs[config->mainSlot].charBaseIndex,
        config->bgs[config->mainSlot].mapBaseIndex,
        config->bgs[config->linkedSlot].mapBaseIndex,
        config->bgs[config->mainSlot].priority,
        config->bgs[config->linkedSlot].priority);
    if (Sub_0800CD4C(room) == TRUE)
        Sub_0800CDE4(room, Sub_0800BEAC(room));
    Sub_08008888(room->layer);
    if (!keepLimits)
        Sub_080088A4(room->layer);
    Sub_08008854(room->layer);
    Sub_08008848(room->layer);
    Sub_08008820(room->layer, room->x, room->y);
}

bool32 Sub_0800C6DC(struct Room *room)
{
    if (Dma_CheckRequest(-1) != -1)
    {
        switch (room->step)
        {
        case 0:
            Sub_080737F8(room);
            Sub_0807381C(room);
            break;
        case 1:
            Sub_08062264();
            Sub_08038C9C(room);
            Sub_08059DF8(room);
            break;
        case 2:
            Sub_08073840(room);
            room->step = 0;
            return TRUE;
        }
        room->step++;
    }
    return FALSE;
}

void Sub_0800C744(struct Room *room)
{
    if (!Sub_08042C04(gRoomTable[gRoomState.mapIndex].func))
        gRoomTable[gRoomState.mapIndex].func(room);
}

void Sub_0800C784(struct Room *room)
{
    if (Sub_08042C04(gRoomTable[gRoomState.mapIndex].func) == TRUE)
        gRoomTable[gRoomState.mapIndex].func(room);
}

bool32 Sub_0800C7C4(struct Room *room)
{
    if (gRoomState.callback != NULL)
    {
        bool32 done = gRoomState.callback(room);

        if (done == TRUE)
            gRoomState.callback = NULL;
        return done;
    }
    return TRUE;
}

bool32 Sub_0800C7EC(struct Room *room, u32 keepPosition)
{
    const struct RoomPoint *factor;
    const struct RoomBgConfig *config;
    const struct BgTemplate *bg;
    s32 x, y;

    if (!Sub_08009294(room->id))
        return TRUE;

    if (Dma_CheckRequest(-1) != -1)
    {
        factor = Sub_080092CC(room->id);
        config = gRoomBgConfigs[room->id];
        bg = &config->bgs[config->backSlot];
        switch (room->step)
        {
        case 0:
            Gfx_SetDispRegBits(0, gBgEnableBits[bg->bg]);
            if (!keepPosition)
            {
                gUnk_0203477C = 1;
                Sub_08007B94(&gRoomLayers[3], Sub_080092B4(room->id), Sub_08009748(room->id),
                    bg->bg, bg->charBaseIndex, bg->mapBaseIndex, bg->priority);
                Sub_08007F74(&gRoomLayers[3], 2);
                Sub_08008024(&gRoomLayers[3]);
                gRoomLayers[3].wrap = TRUE;
                x = (factor->x * room->x) >> 8;
                y = (factor->y * room->y) >> 8;
                x += gRoomLayers[3].bounds.left;
                y += gRoomLayers[3].bounds.top;
                while (x < gRoomLayers[3].bounds.left)
                    x += gRoomLayers[3].bounds.right;
                while (x > gRoomLayers[3].bounds.right)
                    x -= gRoomLayers[3].bounds.right;
                while (y < gRoomLayers[3].bounds.top)
                    y += gRoomLayers[3].bounds.bottom;
                while (y > gRoomLayers[3].bounds.bottom)
                    y -= gRoomLayers[3].bounds.bottom;
                Sub_080070B4(&gRoomLayers[3], x, y);
            }
            else
            {
                Sub_080070B4(&gRoomLayers[3], gRoomLayers[3].x, gRoomLayers[3].y);
            }
            break;
        case 1:
            Sub_0800F684(room);
            Bg_ShowAndSync(gRoomLayers[3].bg);
            break;
        case 2:
            room->step = 0;
            return TRUE;
        }
        room->step++;
    }
    return FALSE;
}

bool32 Sub_0800C9B4(struct Room *room, u8 *step)
{
    struct RoomRect bounds[2];
    struct RoomRect limits[2];

    switch (*step)
    {
    case 0:
        Gfx_InitBgSystem();
        Sub_0801291C();
        Sub_08019078();
        Sub_08019B54(1);
        (*step)++;
        break;
    case 1:
        Gfx_SetDispReg(0, 0x1040);
        Sub_08009710(room->layer, bounds, limits);
        Sub_0800C578(room, TRUE);
        Sub_0800972C(room->layer, bounds, limits);
        Bg_ShowAndSync(gRoomLayers[2].bg);
        if (room->layer->linked != NULL)
            Bg_ShowAndSync(gRoomLayers[1].bg);
        Sub_0800E1DC(room);
        (*step)++;
        break;
    case 2:
        if (Sub_0800C7EC(room, TRUE) == TRUE)
        {
            Sprite_SetCameraX(-room->x);
            Sprite_SetCameraY(-room->y);
            (*step)++;
        }
        break;
    case 3:
        Sub_08020ECC();
        (*step)++;
        break;
    case 4:
        Sprite_InitAffinePool(0);
        Sub_0807381C(room);
        (*step)++;
        break;
    case 5:
        Sub_0801AEA8(room->id);
        (*step)++;
        break;
    default:
        Sub_08019B54(0);
        *step = 0;
        return TRUE;
    }
    return FALSE;
}

void Sub_0800CAB8(void)
{
    Sub_08012B10();
}

void Sub_0800CAC4(struct Room *room, u8 bg, u8 priority, const void *tiles, u16 size, u8 screenSize, u8 charBase, u8 mapBase)
{
    s32 i;

    for (i = 0; i < ROOM_LAYER_COUNT; i++)
    {
        if (gRoomLayers[i].bg == bg)
        {
            gRoomLayers[i].active = FALSE;
            break;
        }
    }
    Sub_080086D4(bg);
    Bg_SetAttribute(bg, 7, priority);
    Bg_SetAttribute(bg, 2, mapBase);
    Bg_SetAttribute(bg, 1, charBase);
    Bg_SetAttribute(bg, 3, screenSize);
    Bg_ChangeX(bg, 0, 0);
    Bg_ChangeY(bg, 0, 0);
    Bg_LoadTiles(bg, tiles, size, 0);
    Bg_FillTilemapRectRaw(bg, 0, 0, 0, 32, 32);
    Bg_ShowAndSync(bg);
}

static inline s32 FindBgTemplate(const struct RoomBgConfig *config, u32 bg)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (config->bgs[i].bg == (u8)bg)
            break;
    }
    return i;
}

void Sub_0800CB9C(struct Room *room, u8 bg)
{
    const struct RoomBgConfig *config = gRoomBgConfigs[room->id];
    s32 i = FindBgTemplate(config, bg);

    Sub_080086D4(bg);
    Bg_SetAttribute(bg, 7, config->bgs[i].priority);
    Bg_SetAttribute(bg, 2, config->bgs[i].mapBaseIndex);
    Bg_SetAttribute(bg, 1, config->bgs[i].charBaseIndex);
    Bg_SetAttribute(bg, 3, config->bgs[i].screenSize);
    Bg_ChangeX(bg, 0, 0);
    Bg_ChangeY(bg, 0, 0);
    Bg_FillTilemapRectRaw(bg, 0, 0, 0, 32, 32);
}

void Sub_0800CC48(struct Room *room, s32 mode)
{
    switch (mode)
    {
    case 2:
        Sub_0800C150(room, 2, 2, 0, 1);
        break;
    case 3:
        Sub_0800C150(room, 3, 3, 0, 1);
        break;
    case 0:
        Sub_0800C150(room, 0, 2, 0, 1);
        break;
    case 1:
        Sub_0800C150(room, 1, 3, 0, 1);
        break;
    }
}

void Sub_0800CCA4(struct Room *room, u32 roomId, u32 warpId, struct RoomPoint *pos, RoomPollFunc callback)
{
    room->warpRoomId = room->id;
    room->warpId = 0xFF;
    Sub_080117BC(room, &room->warpPos);
    room->warpPos.y -= 15;
    if (pos == NULL)
        Sub_0800C284(room, roomId, warpId);
    else
        Sub_0800C2CC(room, roomId, 0xFF, pos);
    gRoomState.callback = callback;
    Sub_0800A87C(room, 2);
}

void Sub_0800CD10(struct Room *room, RoomPollFunc callback)
{
    Sub_0800C2CC(room, room->warpRoomId, room->warpId, &room->warpPos);
    gRoomState.callback = callback;
    Sub_0800A87C(room, 2);
}

bool32 Sub_0800CD4C(struct Room *room)
{
    switch (room->id)
    {
    case 178:
    case 179:
    case 181:
        return TRUE;
    }
    return FALSE;
}

void Sub_0800CD68(struct Room *room)
{
    if (Sub_0800CD4C(room))
    {
        switch (Sub_0800BEAC(room))
        {
        case 0:
            Sub_08073CB8(room, 1);
            break;
        case 1:
            Sub_08073CB8(room, 2);
            break;
        case 2:
            Sub_08073CB8(room, 3);
            break;
        case 3:
            Sub_08073CB8(room, 4);
            break;
        case 4:
            Sub_08073CB8(room, 5);
            break;
        case 5:
            Sub_08073CB8(room, 6);
            break;
        }
    }
}

void Sub_0800CDE4(struct Room *room, u32 variant)
{
    const struct RoomMapHeader *map = Sub_08009280(room->id);

    gRoomMapHeader = *map;
    gRoomTileset = *map->tileset;
    switch (variant)
    {
    case 1:
        gRoomMapHeader.blocks = gUnk_08222A14;
        gRoomMapHeader.linkedBlocks = NULL;
        break;
    case 2:
        gRoomMapHeader.blocks = gUnk_08222B74;
        gRoomMapHeader.linkedBlocks = NULL;
        gRoomMapHeader.tileset = &gRoomTileset;
        gRoomTileset.blocks = gUnk_082221C4;
        gRoomTileset.tiles = gUnk_082230F4;
        gRoomTileset.palette = gUnk_08224A5C;
        gRoomTileset.tileCount = 0x200;
        gRoomTileset.extraTileCount = 0x200;
        gRoomTileset.unk1C = 0x85;
        gRoomTileset.paletteSlot = 0;
        break;
    case 3:
        gRoomMapHeader.blocks = gUnk_08222CD4;
        gRoomMapHeader.linkedBlocks = NULL;
        gRoomMapHeader.tileset = &gRoomTileset;
        gRoomTileset.blocks = gUnk_082221C4;
        gRoomTileset.tiles = gUnk_082230F4;
        gRoomTileset.palette = gUnk_08224A5C;
        gRoomTileset.tileCount = 0x200;
        gRoomTileset.extraTileCount = 0x200;
        gRoomTileset.unk1C = 0x85;
        gRoomTileset.paletteSlot = 0;
        break;
    case 4:
        gRoomMapHeader.blocks = gUnk_08222E34;
        gRoomMapHeader.linkedBlocks = NULL;
        gRoomMapHeader.tileset = &gRoomTileset;
        gRoomTileset.blocks = gUnk_082225EC;
        gRoomTileset.tiles = gUnk_08224BFC;
        gRoomTileset.palette = gUnk_08227150;
        gRoomTileset.tileCount = 0x200;
        gRoomTileset.extraTileCount = 0x200;
        gRoomTileset.unk1C = 0x85;
        gRoomTileset.paletteSlot = 0;
        break;
    case 5:
        gRoomMapHeader.blocks = gUnk_08222F94;
        gRoomMapHeader.linkedBlocks = NULL;
        gRoomMapHeader.tileset = &gRoomTileset;
        gRoomTileset.blocks = gUnk_082225EC;
        gRoomTileset.tiles = gUnk_08224BFC;
        gRoomTileset.palette = gUnk_08227150;
        gRoomTileset.tileCount = 0x200;
        gRoomTileset.extraTileCount = 0x200;
        gRoomTileset.unk1C = 0x85;
        gRoomTileset.paletteSlot = 0;
        break;
    }
    Sub_08007B6C(room->layer, &gRoomMapHeader);
    if (room->layer->linked != NULL)
        Sub_08007B6C(room->layer->linked, &gRoomMapHeader);
}

u16 Sub_0800CF30(s16 speed)
{
    if (speed < 0)
        return (-speed << 8) | ROOM_SPEED_SIGN;
    else if (speed > 0)
        return speed << 8;
    else
        return 0;
}

void Sub_0800CF5C(struct Room *room, s16 speedX, s16 speedY)
{
    Sub_08008860(room->layer, Sub_0800CF30(speedX), 0);
    Sub_08008860(room->layer, Sub_0800CF30(speedY), 1);
}

u32 Sub_0800CFA0(struct Room *room, s16 x, s16 y)
{
    return Sub_08015B30(room->layer, 0, x, y);
}

bool32 Sub_0800CFC4(struct Room *room, const struct RoomPoint *pos)
{
    if (Sub_08015D14(Sub_08008900(Sub_08015EDC(room->layer, pos->x, pos->y))))
        return TRUE;
    return FALSE;
}

// Calls func for every block touched by rect until it returns TRUE.
bool32 Sub_0800CFF8(struct Room *room, const struct RoomRect *rect, u32 hitOutside, BlockScanFunc func, struct RoomRect *out)
{
    struct BlockScan scan;
    u16 width = Sub_08015F84(room->layer);
    u16 start = Sub_08015EDC(room->layer, rect->left, rect->top);
    u16 columns = Sub_08015EDC(room->layer, rect->right, rect->top) - start;
    u16 rows = Div(Sub_08015EDC(room->layer, rect->left, rect->bottom) - start, width);
    u16 i, j;

    scan.room = room;
    scan.out = out;
    scan.hitOutside = hitOutside;
    for (i = 0; i <= rows; i++)
    {
        scan.position = start + i * width;
        scan.y = rect->top + i * 16;
        for (j = 0; j <= columns; j++)
        {
            scan.x = rect->left + j * 16;
            if (func(&scan) == TRUE)
                return TRUE;
            scan.position++;
        }
    }
    return FALSE;
}

bool32 Sub_0800D0E0(struct Room *room, s32 top, const struct RoomRect *rect)
{
    struct BlockScan scan;
    struct RoomRect blockRect;
    u16 width = Sub_08015F84(room->layer);
    u16 start = Sub_08015EDC(room->layer, rect->left, rect->top);
    u16 columns = Sub_08015EDC(room->layer, rect->right, rect->top) - start;
    u16 rows = Div(Sub_08015EDC(room->layer, rect->left, rect->bottom) - start, width);
    u16 i, j;

    for (i = 0; i <= rows; i++)
    {
        scan.position = start + i * width;
        scan.y = rect->top + i * 16;
        for (j = 0; j <= columns; j++)
        {
            u32 blockId;

            scan.x = rect->left + j * 16;
            blockId = Sub_08008900(scan.position);
            if (blockId >= 177 && blockId <= 179)
            {
                Sub_0800F77C(&blockRect, scan.x, scan.y);
                if (blockRect.top - 1 >= top)
                    return TRUE;
            }
            else if (Sub_08015D14(Sub_08008900(scan.position)))
            {
                return TRUE;
            }
            scan.position++;
        }
    }
    return FALSE;
}

bool32 Sub_0800D1EC(struct BlockScan *scan)
{
    if (Sub_08015D14(Sub_08008900(scan->position)))
        return TRUE;
    return FALSE;
}

bool32 Sub_0800D20C(struct Room *room, const struct RoomRect *rect)
{
    if (rect->left < room->layer->limits.left || rect->right >= room->layer->limits.right
     || rect->top < room->layer->limits.top || rect->bottom >= room->layer->limits.bottom)
        return TRUE;
    return Sub_0800CFF8(room, rect, TRUE, Sub_0800D1EC, NULL);
}

bool32 Sub_0800D268(struct BlockScan *scan)
{
    struct RoomPoint pos;
    u32 blockId;

    if (OUTSIDE_LIMITS(scan->room->layer, scan->x, scan->y))
    {
        if (scan->hitOutside)
        {
            Sub_0800F77C(scan->out, scan->x, scan->y);
            return TRUE;
        }
    }
    else
    {
        blockId = Sub_08008900(scan->position);
        if (gBlockProps[blockId].flags == 0 && Sub_08015D14(blockId))
        {
            Sub_0800FBA0(scan->room, scan->position, &pos);
            Sub_0800D6B8(scan->room, &pos, scan->out);
            return TRUE;
        }
    }
    return FALSE;
}

bool32 Sub_0800D2F8(struct BlockScan *scan)
{
    struct RoomPoint pos;
    u32 blockId;

    if (OUTSIDE_LIMITS(scan->room->layer, scan->x, scan->y))
    {
        if (!scan->hitOutside)
            return FALSE;
        Sub_0800F77C(scan->out, scan->x, scan->y);
    }
    else
    {
        blockId = Sub_08008900(scan->position);
        if (gBlockProps[blockId].flags != 0 || (blockId >= 177 && blockId <= 179) || !Sub_08015D14(blockId))
            return FALSE;
        Sub_0800FBA0(scan->room, scan->position, &pos);
        Sub_0800D6B8(scan->room, &pos, scan->out);
    }
    return TRUE;
}

bool32 Sub_0800D390(struct Room *room, const struct RoomRect *rect, u32 hitOutside)
{
    struct RoomRect out;

    return Sub_0800CFF8(room, rect, hitOutside, Sub_0800D268, &out);
}

bool32 Sub_0800D3AC(struct Room *room, const struct RoomRect *rect, u32 hitOutside)
{
    struct RoomRect out;

    return Sub_0800CFF8(room, rect, hitOutside, Sub_0800D2F8, &out);
}

bool32 Sub_0800D3C8(struct Room *room, const struct RoomRect *rect, struct RoomRect *out)
{
    return Sub_0800CFF8(room, rect, TRUE, Sub_0800D268, out);
}

bool32 Sub_0800D3E0(struct BlockScan *scan)
{
    u32 blockId = Sub_08008900(scan->position);

    if (blockId != 194 && blockId != 195 && Sub_08015D14(blockId))
        return TRUE;
    return FALSE;
}

bool32 Sub_0800D408(struct Room *room, const struct RoomRect *rect)
{
    if (rect->left < room->layer->limits.left || rect->right >= room->layer->limits.right
     || rect->top < room->layer->limits.top || rect->bottom >= room->layer->limits.bottom)
        return TRUE;
    return Sub_0800CFF8(room, rect, TRUE, Sub_0800D3E0, NULL);
}

static inline s32 GetBlockPart(u32 blockId)
{
    return gBlockProps[blockId].bigPart;
}

bool32 Sub_0800D464(struct BlockScan *scan)
{
    s32 part;

    if (OUTSIDE_LIMITS(scan->room->layer, scan->x, scan->y))
        return FALSE;
    part = GetBlockPart(Sub_08008900(scan->position));
    if (part > 0)
        return TRUE;
    return FALSE;
}

bool32 Sub_0800D4B8(struct Room *room, const struct RoomRect *rect)
{
    return Sub_0800CFF8(room, rect, FALSE, Sub_0800D464, NULL);
}

// Clips rect to the room limits; returns FALSE if nothing is left.
bool32 Sub_0800D4D0(struct Room *room, struct RoomRect *rect)
{
    struct RoomRect *limits = &room->layer->limits;

    if (rect->left < limits->left)
    {
        if (rect->right <= limits->left)
            return FALSE;
        rect->left = limits->left;
    }
    if (rect->right > limits->right)
    {
        if (rect->left >= limits->right)
            return FALSE;
        rect->right = limits->right;
    }
    if (rect->top < limits->top)
    {
        if (rect->bottom <= limits->top)
            return FALSE;
        rect->top = limits->top;
    }
    if (rect->bottom > limits->bottom)
    {
        if (rect->top >= limits->bottom)
            return FALSE;
        rect->bottom = limits->bottom;
    }
    return TRUE;
}

bool32 Sub_0800D548(struct Room *room, const struct RoomRect *rect, u32 mode)
{
    bool32 found = FALSE;
    struct RoomRect area = *rect;
    u16 start, columns, rows, width;
    u16 i, j;

    if (mode == 0)
        Sub_0800D4D0(room, &area);
    width = Sub_08015F84(room->layer);
    start = Sub_08015EDC(room->layer, area.left, area.top);
    columns = Sub_08015EDC(room->layer, area.right, area.top) - start;
    rows = Div(Sub_08015EDC(room->layer, area.left, area.bottom) - start, width);
    for (i = 0; i <= rows; i++)
    {
        u16 position = start + i * width;
        s32 y = area.top + i * 16;

        for (j = 0; j <= columns; j++)
        {
            s32 x = area.left + j * 16;
            s32 blockId;

            if (OUTSIDE_LIMITS(room->layer, x, y))
            {
                if (mode == 1)
                    found = TRUE;
                continue;
            }
            blockId = Sub_08008900(position);
            if (gBlockProps[blockId].bigPart != 0)
                return FALSE;
            switch (blockId)
            {
            case 191:
            case 196:
                continue;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 177:
                return FALSE;
            }
            if (Sub_08015D14(blockId))
                found = TRUE;
            position++;
        }
    }
    if (found)
        return TRUE;
    return FALSE;
}

// Rectangle of the whole object the block at pos belongs to.
void Sub_0800D6B8(struct Room *room, const struct RoomPoint *pos, struct RoomRect *out)
{
    u32 blockId = Sub_08008900(Sub_08015EDC(room->layer, pos->x, pos->y));

    switch (gBlockProps[blockId].bigPart)
    {
    default:
        Sub_08012B84(out, pos->x, pos->y, pos->x + 16, pos->y + 16);
        break;
    case BLOCK_PART_TOP_LEFT:
        Sub_08012B84(out, pos->x, pos->y, pos->x + 32, pos->y + 32);
        break;
    case BLOCK_PART_TOP_RIGHT:
        Sub_08012B84(out, pos->x - 16, pos->y, pos->x + 16, pos->y + 32);
        break;
    case BLOCK_PART_BOTTOM_LEFT:
        Sub_08012B84(out, pos->x, pos->y - 16, pos->x + 32, pos->y + 16);
        break;
    case BLOCK_PART_BOTTOM_RIGHT:
        Sub_08012B84(out, pos->x - 16, pos->y - 16, pos->x + 16, pos->y + 16);
        break;
    }
}

s32 Sub_0800D79C(struct Room *room, u32 slot, u32 field)
{
    const struct RoomBgConfig *config = gRoomBgConfigs[room->id];
    const struct BgTemplate *bg;
    u32 index;

    switch (slot)
    {
    default:
    case ROOM_BG_MAIN:
        index = config->mainSlot;
        break;
    case ROOM_BG_LINKED:
        index = config->linkedSlot;
        break;
    case ROOM_BG_TEXT:
        index = config->textSlot;
        break;
    case ROOM_BG_BACK:
        index = config->backSlot;
        break;
    }
    if (index == ROOM_BG_NONE)
        return -1;
    bg = &config->bgs[index];
    switch (field)
    {
    default:
        return -1;
    case ROOM_BG_CHAR_BASE:
        return bg->charBaseIndex;
    case ROOM_BG_MAP_BASE:
        return bg->mapBaseIndex;
    case ROOM_BG_NUMBER:
        return bg->bg;
    case ROOM_BG_PRIORITY:
        return bg->priority;
    }
}

u32 Sub_0800D814(struct Room *room, s16 x, s16 y)
{
    return Sub_08015B30(room->layer, 1, x, y);
}

bool32 Sub_0800D838(struct Room *room, s16 x, s16 y)
{
    if (GetBlockPart(Sub_0800D814(room, x, y)) != 0)
        return TRUE;
    return FALSE;
}

u32 Sub_0800D868(struct Room *room, u32 blockId)
{
    return gBlockProps[blockId].bigPart;
}

u16 Sub_0800D87C(struct Room *room, s16 x, s16 y, u32 linked)
{
    u16 position = Sub_08015EDC(room->layer, x, y);
    u32 result;

    if (!linked)
    {
        result = Sub_08015D54(room->layer, position);
    }
    else
    {
        if (room->layer->linked == NULL)
            return 0;
        result = Sub_08015D54(room->layer->linked, position);
    }
    return result;
}

u32 Sub_0800D8C4(struct Room *room, u32 kind, const struct RoomRect *rect, struct RoomRect *out)
{
    u32 blockId;

    if (kind == 2)
        blockId = 194;
    else if (kind == 3)
        blockId = 195;
    else
        return 0;
    if (Sub_0800D8EC(room, blockId, rect, out) == TRUE)
        return blockId;
    return 0;
}

bool32 Sub_0800D8EC(struct Room *room, u32 blockId, const struct RoomRect *rect, struct RoomRect *out)
{
    struct RoomPoint pos;
    u16 start;
    s16 columns, rows;
    u16 width;
    s16 i, j;

    width = Sub_08015F84(room->layer);
    start = Sub_08015EDC(room->layer, rect->left, rect->top);
    columns = Sub_08015EDC(room->layer, rect->right, rect->top) - start;
    rows = Div(Sub_08015EDC(room->layer, rect->left, rect->bottom) - start, width);
    for (i = 0; i <= rows; i++)
    {
        u16 position = start + i * width;

        for (j = 0; j <= columns; j++)
        {
            Sub_08015F94(room->layer, position, &pos);
            if (!OUTSIDE_LIMITS(room->layer, pos.x, pos.y) && Sub_08008900(position) == blockId)
            {
                Sub_08012B84(out, pos.x, pos.y, pos.x + 16, pos.y + 16);
                return TRUE;
            }
            position++;
        }
    }
    return FALSE;
}

// Finds the first block with any of flags set, scanning from the side given by
// direction. Returns the flags of the block and its rectangle in out.
u32 Sub_0800DA20(struct Room *room, const struct RoomRect *rect, u32 flags, u8 direction, struct RoomRect *out)
{
    struct RoomPoint pos;
    u16 start;
    s16 columns, rows;
    u16 width;
    u16 position;
    s16 column, row;
    u32 blockFlags;

    width = Sub_08015F84(room->layer);
    start = Sub_08015EDC(room->layer, rect->left, rect->top);
    columns = Sub_08015EDC(room->layer, rect->right, rect->top) - start;
    rows = Div(Sub_08015EDC(room->layer, rect->left, rect->bottom) - start, width);
    switch (direction)
    {
    case SCAN_FROM_RIGHT:
        for (column = columns; column >= 0; column--)
        {
            position = start + column;
            for (row = 0; row <= rows; row++)
            {
                Sub_08015F94(room->layer, position, &pos);
                if (!OUTSIDE_LIMITS(room->layer, pos.x, pos.y))
                {
                    blockFlags = gBlockProps[Sub_08008900(position)].flags;
                    if (blockFlags & flags)
                    {
                        Sub_08012B84(out, pos.x, pos.y, pos.x + 16, pos.y + 16);
                        return blockFlags;
                    }
                }
                position += width;
            }
        }
        break;
    case SCAN_FROM_BOTTOM:
        for (row = rows; row >= 0; row--)
        {
            position = start + row * width;
            for (column = 0; column <= columns; column++)
            {
                Sub_08015F94(room->layer, position, &pos);
                if (!OUTSIDE_LIMITS(room->layer, pos.x, pos.y))
                {
                    blockFlags = gBlockProps[Sub_08008900(position)].flags;
                    if (blockFlags & flags)
                    {
                        Sub_08012B84(out, pos.x, pos.y, pos.x + 16, pos.y + 16);
                        return blockFlags;
                    }
                }
                position++;
            }
        }
        break;
    case SCAN_FROM_LEFT:
        for (column = 0; column <= columns; column++)
        {
            position = start + column;
            for (row = 0; row <= rows; row++)
            {
                Sub_08015F94(room->layer, position, &pos);
                if (!OUTSIDE_LIMITS(room->layer, pos.x, pos.y))
                {
                    blockFlags = gBlockProps[Sub_08008900(position)].flags;
                    if (blockFlags & flags)
                    {
                        Sub_08012B84(out, pos.x, pos.y, pos.x + 16, pos.y + 16);
                        return blockFlags;
                    }
                }
                position += width;
            }
        }
        break;
    case SCAN_FROM_TOP:
        for (row = 0; row <= rows; row++)
        {
            position = start + row * width;
            for (column = 0; column <= columns; column++)
            {
                Sub_08015F94(room->layer, position, &pos);
                if (!OUTSIDE_LIMITS(room->layer, pos.x, pos.y))
                {
                    blockFlags = gBlockProps[Sub_08008900(position)].flags;
                    if (blockFlags & flags)
                    {
                        Sub_08012B84(out, pos.x, pos.y, pos.x + 16, pos.y + 16);
                        return blockFlags;
                    }
                }
                position++;
            }
        }
        break;
    }
    return 0;
}

// Room position to screen position
void Sub_0800DDB4(struct Room *room, s16 x, s16 y, s16 *outX, s16 *outY)
{
    *outX = x - room->x;
    *outY = y - room->y;
}

// Is rect on screen
bool32 Sub_0800DDD4(struct Room *room, const struct RoomRect *rect)
{
    struct RoomRect screen;

    Sub_0800DDB4(room, rect->left, rect->top, &screen.left, &screen.top);
    Sub_0800DDB4(room, rect->right, rect->bottom, &screen.right, &screen.bottom);
    if (screen.left > 240 || screen.right < 0 || screen.top > 160 || screen.bottom < 0)
        return FALSE;
    return TRUE;
}

// Is rect within 16 pixels of the screen
bool32 Sub_0800DE38(struct Room *room, const struct RoomRect *rect)
{
    struct RoomRect screen;

    Sub_0800DDB4(room, rect->left, rect->top, &screen.left, &screen.top);
    Sub_0800DDB4(room, rect->right, rect->bottom, &screen.right, &screen.bottom);
    if (screen.left > 240 + 16 || screen.right < -16 || screen.top > 160 + 16 || screen.bottom < -16)
        return FALSE;
    return TRUE;
}

// Is rect within one screen of the screen
bool32 Sub_0800DEA8(struct Room *room, const struct RoomRect *rect)
{
    struct RoomRect screen;

    Sub_0800DDB4(room, rect->left, rect->top, &screen.left, &screen.top);
    Sub_0800DDB4(room, rect->right, rect->bottom, &screen.right, &screen.bottom);
    if (screen.left > 240 * 2 || screen.right < -240 || screen.top > 160 * 2 || screen.bottom < -160)
        return FALSE;
    return TRUE;
}

// Is rect within 128 pixels of the screen
bool32 Sub_0800DF20(struct Room *room, const struct RoomRect *rect)
{
    struct RoomRect screen;

    Sub_0800DDB4(room, rect->left, rect->top, &screen.left, &screen.top);
    Sub_0800DDB4(room, rect->right, rect->bottom, &screen.right, &screen.bottom);
    if (screen.left > 240 + 128 || screen.right < -128 || screen.top > 160 + 128 || screen.bottom < -128)
        return FALSE;
    return TRUE;
}

// Is the room position on screen
u32 Sub_0800DF94(struct Room *room, s16 x, s16 y)
{
    struct RoomPoint point;
    struct RoomRect screen;

    Sub_08012BAC(&point, x, y);
    Sub_0800E014(room, &screen);
    return Sub_08012D40(&screen, &point);
}

// Is the room position within 16 pixels of the screen
u32 Sub_0800DFC8(struct Room *room, s16 x, s16 y)
{
    struct RoomPoint point;
    struct RoomRect screen;

    Sub_08012BAC(&point, x, y);
    Sub_0800E014(room, &screen);
    screen.left -= 16;
    screen.top -= 16;
    screen.right += 16;
    screen.bottom += 16;
    return Sub_08012D40(&screen, &point);
}

// Part of the room shown on screen
void Sub_0800E014(struct Room *room, struct RoomRect *out)
{
    Sub_08012B84(out, room->x, room->y, room->x + 240, room->y + 160);
}

void Sub_0800E044(struct Room *room, struct RoomPoint *out)
{
    Sub_08012BAC(out, room->x, room->y);
}

// Room rectangle to screen rectangle
void Sub_0800E05C(struct Room *room, const struct RoomRect *rect, struct RoomRect *out)
{
    struct RoomRect screen;

    Sub_0800E014(room, &screen);
    out->left = rect->left - screen.left;
    out->right = rect->right - screen.left;
    out->top = rect->top - screen.top;
    out->bottom = rect->bottom - screen.top;
}

// Screen position to room position
void Sub_0800E094(struct Room *room, const struct RoomPoint *point, struct RoomPoint *out)
{
    out->x = room->x + point->x;
    out->y = room->y + point->y;
}

// Screen rectangle to room rectangle
void Sub_0800E0AC(struct Room *room, const struct RoomRect *rect, struct RoomRect *out)
{
    out->left = room->x + rect->left;
    out->right = room->x + rect->right;
    out->top = room->y + rect->top;
    out->bottom = room->y + rect->bottom;
}

// Would the screen stay inside the limits after scrolling by dx, dy
bool32 Sub_0800E0D0(struct Room *room, s16 dx, s16 dy)
{
    struct RoomRect limits;
    s32 x, y;

    Sub_08007ECC(room->layer, &limits);
    x = room->x + dx;
    if (x >= limits.left && x + 240 < limits.right)
    {
        y = room->y + dy;
        if (y >= limits.top && y + 160 < limits.bottom)
            return TRUE;
    }
    return FALSE;
}

// Clamps a scroll step to the room limits
void Sub_0800E134(struct Room *room, s16 *x, s16 *y)
{
    Sub_0800E14C(room, x);
    Sub_0800E15C(room, y);
}

u32 Sub_0800E14C(struct Room *room, s16 *x)
{
    return Sub_08016484(room->layer, x);
}

u32 Sub_0800E15C(struct Room *room, s16 *y)
{
    return Sub_080164EC(room->layer, y);
}

void Sub_0800E16C(void)
{
    gRoomScroll.active = FALSE;
    gRoomScroll.x = 0;
    gRoomScroll.y = 0;
}

void Sub_0800E17C(s16 x, s16 y)
{
    gRoomScroll.active = TRUE;
    gRoomScroll.x = x;
    gRoomScroll.y = y;
}

// Clamps and stores the next scroll step; returns TRUE if it was clamped.
bool32 Sub_0800E18C(struct Room *room, s16 *x, s16 *y)
{
    s16 oldX = *x;
    s16 oldY = *y;

    Sub_0800E134(room, x, y);
    Sub_0800E17C(*x, *y);
    if (oldX != *x || oldY != *y)
        return TRUE;
    return FALSE;
}

void Sub_0800E1CC(s16 *x, s16 *y)
{
    *x = gRoomScroll.x;
    *y = gRoomScroll.y;
}

// Applies the stored scroll step, at most one block per axis.
void Sub_0800E1DC(struct Room *room)
{
    s16 x, y;

    Sub_0800E1CC(&x, &y);
    if (x > 16)
        x = 16;
    else if (x < -16)
        x = -16;
    if (y > 16)
        y = 16;
    else if (y < -16)
        y = -16;
    room->prevX = room->x;
    room->prevY = room->y;
    Sub_0800CF5C(room, x, y);
    Sub_0800E384(room, x, y);
    Sub_08007034();
    room->x = room->layer->x;
    room->y = room->layer->y;
    Sprite_SetCameraX(-room->x);
    Sprite_SetCameraY(-room->y);
}

void Sub_0800E278(struct Room *room, struct RoomPoint *out)
{
    if (gRoomScroll.active == TRUE)
        Sub_08012BAC(out, gRoomScroll.x, gRoomScroll.y);
    else
        Sub_08012BAC(out, 0, 0);
}

void Sub_0800E2A8(struct Room *room, const struct RoomPoint *pos)
{
    room->prevX = room->x;
    room->prevY = room->y;
    room->x = pos->x;
    room->y = pos->y;
    Sub_08008820(room->layer, pos->x, pos->y);
}

// Redraws the parallax background for the current scroll position.
void Sub_0800E2D0(struct Room *room)
{
    const struct RoomPoint *factor;
    s32 x, y;

    if (Sub_08009294(room->id))
    {
        factor = Sub_080092CC(room->id);
        x = (factor->x * room->x) >> 8;
        y = (factor->y * room->y) >> 8;
        x += gRoomLayers[3].bounds.left;
        y += gRoomLayers[3].bounds.top;
        while (x < gRoomLayers[3].bounds.left)
            x += gRoomLayers[3].bounds.right;
        while (x > gRoomLayers[3].bounds.right)
            x -= gRoomLayers[3].bounds.right;
        while (y < gRoomLayers[3].bounds.top)
            y += gRoomLayers[3].bounds.bottom;
        while (y > gRoomLayers[3].bounds.bottom)
            y -= gRoomLayers[3].bounds.bottom;
        Sub_080070B4(&gRoomLayers[3], x, y);
    }
}

// Scrolls the parallax background by a scaled room scroll step.
void Sub_0800E384(struct Room *room, s16 x, s16 y)
{
    s32 speedX, speedY;

    if (gUnk_0203477C != 0)
    {
        speedX = gParallaxFactor.x * (x < 0 ? -x : x);
        speedY = gParallaxFactor.y * (y < 0 ? -y : y);
        if (x < 0)
            speedX |= ROOM_SPEED_SIGN;
        if (y < 0)
            speedY |= ROOM_SPEED_SIGN;
        Sub_08007A98(&gRoomLayers[3], speedX, 0);
        Sub_08007A98(&gRoomLayers[3], speedY, 1);
    }
}

void Sub_0800E404(s8 enabled)
{
    gUnk_0203477C = enabled;
}

void Sub_0800E410(s32 x, s32 y)
{
    s32 speedX, speedY;

    if (gUnk_0203477C != 1)
    {
        if (x < 0)
            speedX = (-x << 8) | ROOM_SPEED_SIGN;
        else
            speedX = x << 8;
        if (y < 0)
            speedY = (-y << 8) | ROOM_SPEED_SIGN;
        else
            speedY = y << 8;
        Sub_08007A98(&gRoomLayers[3], speedX, 0);
        Sub_08007A98(&gRoomLayers[3], speedY, 1);
    }
}

s32 Sub_0800E470(struct Room *room, u32 a)
{
    struct UnkE470 result;
    struct RoomRect rect;
    u32 unk = 0;

    Sub_0800E9AC(room, &rect);
    if (Sub_080120A8(Sub_08011FF0(room->id), a, &rect, &result, &unk) == TRUE)
        return result.unk8;
    return -1;
}

s32 Sub_0800E4B4(struct Room *room, u32 a, const struct RoomRect *area)
{
    struct UnkE470 result;
    struct RoomRect rect;
    u32 unk = 0;

    if (area == NULL)
        Sub_0800E9AC(room, &rect);
    else
        rect = *area;
    if (Sub_080120A8(Sub_08011FF0(room->id), a, &rect, &result, &unk) == TRUE)
        return result.unk8;
    return -1;
}
