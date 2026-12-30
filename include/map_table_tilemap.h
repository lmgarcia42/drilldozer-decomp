#ifndef GUARD_MAP_TABLE_TILEMAP_H
#define GUARD_MAP_TABLE_TILEMAP_H

#include "global.h"
#include "map_layer.h"

extern const struct ParallaxMapHeader *const gParallaxMapTable[];   // 0x0821DEF4
extern const void *const gMapObjectLists[];                         // 0x08221108
extern const u16 gUnk_082211FC[4];                                  // 0x082211FC

// Special linked-layer block & map table accessors (0x08009138..0x08009324)
void MapLayer_SetLinkedSpecialBlock(struct MapLayer *layer, u16 x, u16 y, u8 blockId);
u16 MapLayer_GetSpecialBlock(const struct MapLayer *layer, u8 blockId);
void MapBlock_GetUnkAltTiles(u16 *out);
u16 MapTable_GetUnk1C(u16 mapId);
const struct MapHeader *MapTable_GetHeader(u32 mapId);
bool32 MapTable_HasParallax(u32 mapId);
const struct MapHeader *MapTable_GetParallaxHeader(u32 mapId);
const struct ParallaxConfig *MapTable_GetParallaxConfig(u32 mapId);
u32 MapTable_GetUnk10(u32 mapId);
u32 MapTable_GetUnk14(u32 mapId);
const void *MapTable_GetObjectList(u32 index);

// Clipped tilemap edge updater (0x08009324..0x0800969C)
void MapLayer_DrawEdgesRect(struct MapLayer *layer, u8 edges, const struct MapRect *rect);
void MapLayer_DrawLineRange(u8 isRow, struct MapLayer *layer, s16 blockX, s16 blockY, u16 tileX, u16 tileY, s32 start, s32 end);

#endif // GUARD_MAP_TABLE_TILEMAP_H
