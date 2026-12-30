#ifndef GUARD_SPAWN_H
#define GUARD_SPAWN_H

#include "global.h"

// Where the next map load places the player (0x02034748)
struct SpawnInfo
{
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ u16 x;
    /* 0x6 */ u16 y;
    /* 0x8 */ u8 map;
    /* 0x9 */ u8 entrance;
    /* 0xA */ u16 unkA;
    /* 0xC */ u32 unkC;
};

// Saved destination while temporarily inside a bonus/sub-room warp (0x02034758)
struct SpawnOverride
{
    /* 0x0 */ u8 active;
    /* 0x2 */ u16 warpType;
    /* 0x4 */ struct SpawnInfo spawn;
};

extern struct SpawnInfo gSpawnInfo;            // 0x02034748
extern struct SpawnOverride gUnk_02034758;     // 0x02034758

#endif // GUARD_SPAWN_H
