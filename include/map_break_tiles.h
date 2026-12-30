#ifndef GUARD_MAP_BREAK_TILES_H
#define GUARD_MAP_BREAK_TILES_H

#include "global.h"
#include "map_layer.h"

extern const struct BlockProperty gBlockProps[];   // 0x0810182C

extern const u16 gUnk_08221154[3];                 // 0x08221154
extern const u16 gUnk_0822115C[3];                 // 0x0822115C
extern const u16 gUnk_08221164[3];                 // 0x08221164
extern const u16 gUnk_0822116C[3][4];              // 0x0822116C
extern const u16 gUnk_08221184[3][4];              // 0x08221184
extern const u16 gUnk_0822119C[3][4];              // 0x0822119C
extern const u16 gUnk_082211B4[3][4];              // 0x082211B4
extern const u16 gUnk_082211CC[4];                 // 0x082211CC
extern const u16 gUnk_082211E4[4];                 // 0x082211E4

// Breakable block damage-stage metatile lookup (0x08008DFC..0x08009138)
u32 MapBlock_GetBreakTiles(struct MapLayer *layer, u16 position, u16 *out);

#endif // GUARD_MAP_BREAK_TILES_H
