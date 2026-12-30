#ifndef GUARD_ENGINE_1D174_H
#define GUARD_ENGINE_1D174_H

#include "global.h"
#include "map_layer.h"
#include "game_state.h"

// Breakable blocks the drill is working on. Each block is listed with the
// drill power it was last hit with, so it is only damaged again once the
// power changes.

#define DRILLED_BLOCK_COUNT  24
#define DRILLED_BLOCK_NONE   0xFFFF

// A breakable block and, for 32x32 ones, all four of its 16x16 parts
struct BlockBreakInfo
{
    /* 0x0 */ u16 positions[4];
    /* 0x8 */ u8 isLarge;
    /* 0x9 */ u8 unk9[3];
};

struct DrilledBlock
{
    /* 0x0 */ u16 position;                     // DRILLED_BLOCK_NONE while free
    /* 0x2 */ u8 power;
};

extern struct DrilledBlock gDrilledBlocks[DRILLED_BLOCK_COUNT];     // 0x03001240

void Sub_0801D174(void);
void Sub_0801D194(struct DrilledBlock *block);
bool32 Sub_0801D1A0(struct GameState *gs, struct BlockBreakInfo *info, u8 a2, u8 a3);
bool32 Sub_0801D1E4(struct BlockBreakInfo *info);
void Sub_0801D24C(struct GameState *gs);
bool32 Sub_0801D274(s32 blockId, s32 gear, s32 dir);
bool32 Sub_0801D2C0(struct BlockBreakInfo *info, s32 gear, s32 dir);
s32 Sub_0801D2E0(struct GameState *gs, struct BlockBreakInfo *info);
bool32 Sub_0801D364(struct MapLayer *layer, s16 x, s16 y, struct BlockBreakInfo *info);
s32 Sub_0801D424(struct GameState *gs, u16 position, u8 a2, u8 a3);

#endif // GUARD_ENGINE_1D174_H
