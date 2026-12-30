#ifndef GUARD_ENGINE_9B6C4_H
#define GUARD_ENGINE_9B6C4_H

#include "engine_42000.h"

// Enemy that breaks into four pieces, which then fly at the player one after
// the other.

#define SPLITTER_PIECE_COUNT    4

// Phases, indices into gUnk_083EC30C
enum
{
    SPLITTER_IDLE,
    SPLITTER_ATTACK,
    SPLITTER_HURT,
    SPLITTER_BREAK = 4,
    SPLITTER_BREAK_2,
    SPLITTER_DELETE = 8
};

// Index into gUnk_083EC2E0
enum
{
    SPLITTER_ANIM_NORMAL,
    SPLITTER_ANIM_HURT,
    SPLITTER_ANIM_GUARD
};

// Splitter.pieceState
enum
{
    PIECE_WAITING,
    PIECE_FLYING,
    PIECE_GONE
};

struct Splitter
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct SpriteObj *pieces[SPLITTER_PIECE_COUNT];
    /* 0x14 */ struct SpriteObj *effects[SPLITTER_PIECE_COUNT];
    /* 0x24 */ struct MapOffset pieceSpeed[SPLITTER_PIECE_COUNT];
    /* 0x34 */ struct MapOffset pieceOffset[SPLITTER_PIECE_COUNT];  // kept while the sprites are freed
    /* 0x44 */ struct MapOffset piecePos[SPLITTER_PIECE_COUNT];
    /* 0x54 */ u8 pieceOrder[SPLITTER_PIECE_COUNT];     // index into gUnk_083E9F24 and gUnk_083E9F4E
    /* 0x58 */ u8 pieceState[SPLITTER_PIECE_COUNT];
    /* 0x5C */ u8 unk5C[SPLITTER_PIECE_COUNT];
    /* 0x60 */ u8 angle;                                // the waiting pieces float up and down
    /* 0x61 */ u8 unk61[3];
    /* 0x64 */ u8 pieceAnim[SPLITTER_PIECE_COUNT];      // index into gUnk_083EC2F8
    /* 0x68 */ u8 unk68[4];
    /* 0x6C */ u16 timer;
    /* 0x6E */ u8 anim;
    /* 0x6F */ u8 isGuarding:1;
               u8 isBroken:1;
               u8 isFlipped:1;
               u8 seesPlayer:1;
    /* 0x70 */ u8 unk70;
    /* 0x71 */ u8 unk71;
    /* 0x72 */ u8 soundTimer;
    /* 0x74 */ struct SpriteAnimState savedAnim;
    /* 0x7C */ u8 pieceFlipped[SPLITTER_PIECE_COUNT];
};

typedef bool32 (*SplitterFunc)(struct Enemy *enemy, struct Splitter *work);

extern const u16 gUnk_083E9F24[];                           // time at which a piece starts to fly
extern const u8 gUnk_083E9F4E[];
extern const struct SpriteFrameTiles gUnk_083EC178[];
extern const struct AnimCmd *const gUnk_083EC2E0[3][2];     // by Splitter.anim and isFlipped
extern const struct AnimCmd *const gUnk_083EC2F8[2][2];
extern const struct AnimCmd *const gUnk_083EC308[1];
extern const SplitterFunc gUnk_083EC30C[];

void Sub_0809B6C4(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0809B7A4(struct Enemy *enemy);
bool32 Sub_0809B998(struct Enemy *enemy, struct MapRect *rect);
u32 Sub_0809BA7C(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_0809BA9C(struct Enemy *enemy, struct DrillHit *hit);
void Sub_0809BB44(struct Enemy *enemy);
void Sub_0809BC00(struct Enemy *enemy);
void Sub_0809BC88(struct Enemy *enemy);
u32 Sub_0809BCA8(struct Enemy *enemy);
u32 Sub_0809BCAC(struct Enemy *enemy);
bool32 Sub_0809BCB0(struct Enemy *enemy, struct Splitter *work);

#endif // GUARD_ENGINE_9B6C4_H
