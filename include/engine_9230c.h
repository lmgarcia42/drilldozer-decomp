#ifndef GUARD_ENGINE_9230C_H
#define GUARD_ENGINE_9230C_H

#include "engine_42000.h"
#include "input.h"
#include "window.h"
#include "text.h"

struct DartWork
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ u16 unk04;
    /* 0x06 */ u8 animRow;
    /* 0x07 */ u8 bounceCount;
    /* 0x08 */ u8 unk08[2];
    /* 0x0A */ u8 stuck;
    /* 0x0B */ u8 sfxStep;
    /* 0x0C */ s32 playerDir;
    /* 0x10 */ struct SpriteAnimState animState;
};

struct GemWork
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ u8 animTimer;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 spawnMode;
    /* 0x07 */ u8 kind;
    /* 0x08 */ u8 blinkHidden;
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u16 lifetime;
    /* 0x0C */ u16 unk0C;
    /* 0x0E */ u16 flagId;
    /* 0x10 */ s32 bounceVx;
    /* 0x14 */ s32 bounceVy;
};

struct GemClusterWork
{
    /* 0x00 */ u16 totalValue;
    /* 0x02 */ u16 flagId;
    /* 0x04 */ u8 gems[7];
};

struct DebugEnemyEntry
{
    /* 0x00 */ u8 name[0x14];
    /* 0x14 */ u32 typeId;
};

struct DebugSpawnMenu
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ u8 state;
    /* 0x08 */ s32 index;
    /* 0x0C */ u8 cursor;
    /* 0x0E */ u16 unk0E;
    /* 0x10 */ u16 param;
};

typedef u32 (*GemStateFunc)(struct Enemy *enemy, struct GemWork *work);

void Sub_0809230C(struct Enemy *enemy, const struct EnemySpawn *spawn);

#endif // GUARD_ENGINE_9230C_H
