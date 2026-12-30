#ifndef GUARD_MAP_LAYER_H
#define GUARD_MAP_LAYER_H

#include "global.h"
#include "math_rng.h"
#include "sprite_core.h"
#include "dma_heap.h"

#define MAP_LAYER_COUNT   4
#define MAP_BUFFER_SIZE   0x3A98  // decompressed block indices of one layer
#define MAP_ALT_BLOCK     0x8000  // block comes from the tileset's second block table

// Edge bits returned by MapLayer_Scroll and taken by MapLayer_DrawEdges
#define MAP_EDGE_RIGHT    (1 << 0)
#define MAP_EDGE_LEFT     (1 << 1)
#define MAP_EDGE_BOTTOM   (1 << 2)
#define MAP_EDGE_TOP      (1 << 3)

// Speeds are sign-magnitude 8.8 fixed point
#define SPEED_SIGN        0x8000
#define SPEED_MASK        0x7FFF

// Pixel rectangle
struct MapRect
{
    /* 0x0 */ s16 top;
    /* 0x2 */ s16 bottom;
    /* 0x4 */ s16 left;
    /* 0x6 */ s16 right;
};

// Both scroll rectangles of a layer, as saved by MapLayer_SaveRects
struct MapRectState
{
    /* 0x0 */ struct MapRect bounds;
    /* 0x8 */ struct MapRect limits;
};

struct MapOffset
{
    s16 x;
    s16 y;
};

struct MapTileset
{
    /* 0x00 */ const u16 (*blocks)[4];     // one block is 2x2 tiles
    /* 0x04 */ const u16 (*altBlocks)[4];
    /* 0x08 */ const void *tiles;          // LZ77
    /* 0x0C */ const void *extraTiles;     // LZ77, may be NULL
    /* 0x10 */ const u16 *palette;
    /* 0x14 */ const u16 *extraPalette;
    /* 0x18 */ u16 tileCount;
    /* 0x1A */ u16 extraTileCount;
    /* 0x1C */ u16 unk1C;
    /* 0x1E */ u8 paletteSlot:4;
};

struct MapHeader
{
    /* 0x00 */ const void *blocks;         // LZ77
    /* 0x04 */ const void *linkedBlocks;   // LZ77 blocks of the linked layer, may be NULL
    /* 0x08 */ const u8 *attributes;       // one per block position
    /* 0x0C */ const struct MapTileset *tileset;
    /* 0x10 */ s16 width;                  // in blocks
    /* 0x12 */ s16 height;
    /* 0x14 */ s16 left;                   // scroll bounds in pixels
    /* 0x16 */ s16 top;
    /* 0x18 */ s16 right;
    /* 0x1A */ s16 bottom;
};

// Scroll speed of the parallax background, relative to the map or automatic
struct ParallaxConfig
{
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ u8 autoAxes:2;               // bit 0: x, bit 1: y
              u8 priority:2;
};

struct ParallaxMapHeader
{
    /* 0x00 */ struct MapHeader header;
    /* 0x1C */ struct ParallaxConfig config;
};

struct MapTableEntry
{
    /* 0x00 */ u32 unk00[3];
    /* 0x0C */ const struct MapHeader *header;
    /* 0x10 */ u32 unk10;
    /* 0x14 */ u32 unk14;
    /* 0x18 */ u32 unk18;
    /* 0x1C */ u16 unk1C;
    /* 0x1E */ u16 unk1E;
    /* 0x20 */ u8 unk20;
};

struct MapLayer
{
    /* 0x00 */ const struct MapHeader *map;
    /* 0x04 */ struct MapRect bounds;
    /* 0x0C */ struct MapRect limits;
    /* 0x14 */ s16 x;
    /* 0x16 */ s16 y;
    /* 0x18 */ s16 width;           // in pixels
    /* 0x1A */ s16 height;
    /* 0x1C */ u16 speedX;          // applied once
    /* 0x1E */ u16 speedY;
    /* 0x20 */ u16 fracX;
    /* 0x22 */ u16 fracY;
    /* 0x24 */ u16 autoSpeedX;      // applied every frame
    /* 0x26 */ u16 autoSpeedY;
    /* 0x28 */ u16 autoFracX;
    /* 0x2A */ u16 autoFracY;
    /* 0x2C */ void *tileVram;
    /* 0x30 */ void *mapVram;
    /* 0x34 */ void *blockBuffer;
    /* 0x38 */ u8 scrollX;
    /* 0x39 */ u8 scrollY;
    /* 0x3A */ s8 shakeX;
    /* 0x3B */ s8 shakeY;
    /* 0x3C */ u8 bg:2;
               u8 wrap:1;
               u8 active:1;
               u8 isLinked:1;       // second layer of a two-layer map
               u8 halfBlocks:1;     // screen edges are drawn in half-block steps
    /* 0x40 */ struct MapLayer *linked;
};

struct BlockProperty
{
    /* 0x0 */ u32 unk0_0:1;
              u32 type:3;           // 1 for 16x16 breakable blocks
              u32 tile:16;          // block drawn above this one once it is uncovered
              u32 unk2_4:12;
    /* 0x4 */ u32 unk4;
};

extern u8 gUnk_020239D4;                                 // 0x020239D4
extern u8 gTilemapBuffers[4][0x800];                     // 0x020239D8
extern struct MapLayer gMapLayers[MAP_LAYER_COUNT];      // 0x020259D8
extern u16 gMapScrollTiles[64];                          // 0x02025AE8
extern u8 gMapBlockBuffers[][MAP_BUFFER_SIZE];           // 0x02025B68
extern u16 gMapBlocks[];                                 // 0x02030B30 (block | durability << 8)

extern const u16 gUnk_080FF02C[];                        // 0x080FF02C
extern const u8 gBlockDurability[];                      // 0x08101E9C
extern const struct MapTableEntry gMapTable[];           // 0x0821B314
extern const u8 gBgHofsRegs[4];                          // 0x08221208
extern const u8 gBgVofsRegs[4];                          // 0x0822120C

// Sprite helpers
void Sprite_ResetMatrix(u32 matrixNum);
void Sprite_DisableAffine(struct SpriteObj *sprite);
void SpriteAffine_SetAndApply(u32 matrixNum, s32 xScale, s32 yScale, u16 rotation);
void Sprite_Destroy(struct SpriteObj *sprite);
struct SpriteObj *Sprite_CreateRetry(const struct SpriteTemplate *tpl, s16 x, s16 y, u8 priority);
struct SpriteObj *Sprite_CreateWithTileNum(const struct SpriteTemplate *tpl, s16 x, s16 y, u8 priority, u32 useCamera, u32 tileNum);
void Sprite_AllocObjTiles(struct SpriteObj *sprite, const void *tiles);
struct SpriteObj *Sprite_CreateRetryWithTiles(const struct SpriteTemplate *tpl, s16 x, s16 y, u8 priority, const void *tiles);
struct SpriteObj *Sprite_CreateWithTiles(const struct SpriteTemplate *tpl, s16 x, s16 y, u8 priority, const void *tiles);

// Map layers
void MapLayers_Reset(void);
void MapLayers_Update(void);
void MapLayer_DrawAt(struct MapLayer *layer, s16 x, s16 y);
void MapLayer_DrawEdges(struct MapLayer *layer, u8 edges, u32 halfBlocks);
u8 MapLayer_Scroll(struct MapLayer *layer, const struct MapOffset *shake);
void MapLayer_PeekScroll(struct MapLayer *layer, s16 *outX, s16 *outY);
void MapLayer_StepScroll(struct MapLayer *layer, s16 *outX, s16 *outY);
void MapLayer_SetSpeed(struct MapLayer *layer, u16 speed, u8 field);
void MapLayer_SyncBg(struct MapLayer *layer, const struct MapOffset *offset);
void MapLayer_SetMap(struct MapLayer *layer, const struct MapHeader *map);
void MapLayer_Init(struct MapLayer *layer, const struct MapHeader *map, u32 halfBlocks, u8 bg, u16 charBase, u16 screenBase, u8 unused);
bool32 MapLayer_IsInside(const struct MapLayer *layer, const struct MapRect *rect);
void MapLayer_GetFullRect(const struct MapLayer *layer, struct MapRect *out);
void MapLayer_GetMapRect(const struct MapLayer *layer, struct MapRect *out);
void MapLayer_ResetBounds(struct MapLayer *layer);
void MapLayer_ResetLimits(struct MapLayer *layer);
void MapLayer_ResetRects(struct MapLayer *layer);
void MapLayer_SetBounds(struct MapLayer *layer, const struct MapRect *rect);
void MapLayer_SetLimitsClamped(struct MapLayer *layer, const struct MapRect *rect);
void MapLayer_SetLimits(struct MapLayer *layer, const struct MapRect *rect);
void MapLayer_SetRects(struct MapLayer *layer, const struct MapRect *rect);
void MapLayer_GetBounds(const struct MapLayer *layer, struct MapRect *out);
void MapLayer_GetLimits(const struct MapLayer *layer, struct MapRect *out);
bool32 MapLayer_HasCustomBounds(const struct MapLayer *layer);
bool32 MapLayer_HasCustomBoundsX(const struct MapLayer *layer);
bool32 MapLayer_HasCustomBoundsY(const struct MapLayer *layer);
void MapLayer_SetBlockBuffer(struct MapLayer *layer, u8 index);
void MapLayer_LoadBlocks(struct MapLayer *layer);
void MapLayer_ReloadBlocks(struct MapLayer *layer);
void MapLayer_DrawBlock(struct MapLayer *layer, u16 position, u16 tileX, u16 tileY);
void MapLayer_GetBlockTiles(struct MapLayer *layer, u16 position, u16 *out);
void MapLayer_DrawLine(u8 isRow, struct MapLayer *layer, s16 blockX, s16 blockY, u16 tileX, u16 tileY);
void MapLayer_DrawLineHalf(u32 mode, s32 x, struct MapLayer *layer, s16 blockX, s16 blockY, u16 tileX, u16 tileY);
void MapLayer_LoadTiles(struct MapLayer *layer);
void MapLayer_LoadPalettes(struct MapLayer *layer);

// Tilemap buffers
void Tilemap_AttachBuffer(u8 bg);
void Tilemap_FillAll(u32 value);
void Tilemap_Fill(u32 value, u32 bg);
void Tilemap_Save(u32 bg, void *dst);
void Tilemap_Restore(u32 bg, const void *src);

// Whole map (main layer plus its linked layer)
void Map_Init(struct MapLayer *layer, struct MapLayer *linked, u32 halfBlocks, u16 mapId, u8 bg, u8 linkedBg, u16 charBase, u16 screenBase, u16 linkedScreenBase, u8 unused, u8 linkedUnused);
void Map_DrawAt(struct MapLayer *layer, s16 x, s16 y);
void Map_LoadPalettes(struct MapLayer *layer);
void Map_LoadTiles(struct MapLayer *layer);
void Map_SetSpeed(struct MapLayer *layer, u16 speed, u8 field);
void Map_SetBlockBuffers(struct MapLayer *layer);
void Map_LoadBlocks(struct MapLayer *layer);

// Per-position block state
s16 MapBlock_AddDurability(u16 position, s16 delta);
u8 MapBlock_GetId(u16 position);
u8 MapLayer_GetAttribute(const struct MapLayer *layer, u16 position);
u8 MapBlock_GetDurability(u16 position);
void MapBlock_SetId(u16 position, u8 id);
void MapBlock_SetDurability(u16 position, u8 durability);

#endif // GUARD_MAP_LAYER_H
