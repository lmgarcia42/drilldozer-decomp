#ifndef GUARD_ENGINE_0EC90_H
#define GUARD_ENGINE_0EC90_H

#include "global.h"
#include "map_layer.h"
#include "engine_12000.h"
#include "game_state.h"
#include "player_ctrl.h"
#include "engine_22050.h"

// Linked-layer clearing, breakable-block rect sweep, breakable-block object
// spawning, and per-hit block durability dispatch.

struct BlockBreakInfo
{
    /* 0x0 */ u16 position;
    /* 0x2 */ u8 unk2[10];
};

struct BreakBlockTiles
{
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ u16 unk4[4];
};

struct BreakBlockWork
{
    /* 0x00 */ u8 unk00[0x14];
    /* 0x14 */ u16 tile;
    /* 0x16 */ u16 blockId;
};

void Sub_0800EC90(struct Room *room, u16 x, u16 y);
void Sub_0800ECC8(struct Room *room, s16 x, s16 y, u32 a, u32 b);
void Sub_0800ECE8(struct Room *room, const struct MapRect *rect, u8 dir);
bool32 Sub_0800EF14(struct Room *room, u32 blockId, u32 position, const struct MapOffset *pos);
void Sub_0800EF80(struct BreakBlockTiles *out, s32 a, u32 b);
s32 Sub_0800EFA4(struct Room *room, s32 x, s32 y, u32 position, u32 maxDurability, u16 *outPosition);

#endif // GUARD_ENGINE_0EC90_H
