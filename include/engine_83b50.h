#ifndef GUARD_ENGINE_83B50_H
#define GUARD_ENGINE_83B50_H

#include "engine_42000.h"

// Enemies dropped into the arena (room whose exit opens stage by stage) and
// the rising background between two stages.

#define ARENA_WAVE_SIZE     2
#define ARENA_ENEMY_COUNT   11
#define ARENA_COLUMN_LAST   14

#define ENEMY_TYPE_NONE     0xFF

struct Arena
{
    /* 0x00 */ u8 stage;
    /* 0x04 */ struct MapRect area;
    /* 0x0C */ u8 unk0C[2];
    /* 0x0E */ u8 pause;
    /* 0x0F */ u8 unk0F[7];
    /* 0x16 */ u8 baseScroll;
    /* 0x18 */ s16 scroll;
    /* 0x1C */ struct MapOffset center;
    /* 0x20 */ struct MapOffset player;
    /* 0x24 */ u8 unk24;
    /* 0x25 */ s8 firstColumn;                  // random choice of a column
    /* 0x26 */ s8 columnCount;
    /* 0x28 */ u8 unk28[0x10];
    /* 0x38 */ s32 column;                      // where the next enemy appears
    /* 0x3C */ struct MapOffset enemyPos;
    /* 0x40 */ s16 exitX;
    /* 0x44 */ struct Enemy *enemies[ARENA_ENEMY_COUNT];
};

struct ArenaSpawn
{
    /* 0x0 */ u16 typeId;                       // ENEMY_TYPE_NONE: no enemy
    /* 0x2 */ u16 param;
    /* 0x4 */ s16 x;                            // 0: near the player
    /* 0x6 */ u16 unk6;
};

extern const struct ArenaSpawn gUnk_08394730[][ARENA_WAVE_SIZE]; // 0x08394730

// Functions
void Sub_08083B50(struct Enemy *enemy, struct Arena *arena);
void Sub_08083C44(struct Enemy *enemy, struct Arena *arena, s32 index);
void Sub_08083DB4(struct Enemy *enemy, struct Arena *arena, s32 priority);
void Sub_08083DEC(struct Enemy *enemy, struct Arena *arena, s32 priority);
void Sub_08083E18(struct Enemy *enemy, struct Arena *arena);
s32 Sub_08083E44(struct Enemy *enemy, struct Arena *arena);

#endif // GUARD_ENGINE_83B50_H
