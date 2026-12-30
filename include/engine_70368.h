#ifndef GUARD_ENGINE_70368_H
#define GUARD_ENGINE_70368_H

// engine_1a004.h types this one as u8, but the callers here treat it as 32-bit
#define Sub_0801C030 Sub_0801C030U8
#include "engine_42000.h"
#undef Sub_0801C030

// A boss that walks up to the player, then attacks left and right in one of
// five patterns or swings its two arms. It has to be hit by the drill while
// it is open.

#define GUNNER_PATTERN_COUNT    5
#define GUNNER_PATTERN_LENGTH   4
#define GUNNER_PALETTE_STEPS    12

#define ENEMY_TYPE_GUNNER_SHOT  0x9B

// ENEMY_PHASE of the boss (index into gUnk_0834F614)
enum
{
    GUNNER_STATE_WAIT,
    GUNNER_STATE_INTRO,
    GUNNER_STATE_WALK,
    GUNNER_STATE_AIM,
    GUNNER_STATE_ATTACK_START,
    GUNNER_STATE_ATTACK,
    GUNNER_STATE_ATTACK_END,
    GUNNER_STATE_SWING_START,
    GUNNER_STATE_SWING_A,
    GUNNER_STATE_SWING_B,
    GUNNER_STATE_SWING_END,
    GUNNER_STATE_HIT,
    GUNNER_STATE_DRILLED,
    GUNNER_STATE_RECOVER,
    GUNNER_STATE_DEFEATED,
    GUNNER_STATE_REMOVE,
    GUNNER_STATE_FALL
};

// Work area of the boss
struct Gunner
{
    /* 0x00 */ struct SpriteObj *body;
    /* 0x04 */ struct SpriteObj *armA;
    /* 0x08 */ struct SpriteObj *armB;
    /* 0x0C */ u8 aimTimer;
    /* 0x0D */ u8 extraDamage;                  // taken after the first limit was reached
    /* 0x0E */ u8 started:1;
               u8 drilled:1;
               u8 hitPlayer:1;
               u8 atEdge:1;
               u8 attackCount:2;
               u8 swinging:1;
               u8 swingSide:1;
    /* 0x10 */ s16 playerX;
    /* 0x12 */ s8 walkDirection;                // -1: standing
    /* 0x13 */ u8 aimDelay;
    /* 0x14 */ u8 flipped;
    /* 0x15 */ u8 patternStep;
    /* 0x16 */ u8 pattern;
    /* 0x17 */ u8 damage;
    /* 0x18 */ u8 paletteStep;
    /* 0x19 */ u8 paletteNum;
    /* 0x1A */ u8 flashPaletteNum;
    /* 0x1C */ struct MapRect area;
    /* 0x24 */ struct SongHandle *song;
    /* 0x28 */ struct SpriteAnimState savedBody;
    /* 0x30 */ struct SpriteAnimState savedArmA;
    /* 0x38 */ struct SpriteAnimState savedArmB;
};

// Work area of the shots
struct GunnerShot
{
    /* 0x00 */ u8 unk00[0xC];
    /* 0x0C */ struct Enemy *owner;
};

struct GunnerState
{
    /* 0x0 */ bool32 (*update)(struct Enemy *enemy, struct Gunner *gunner); // FALSE: sprites are done
    /* 0x4 */ u8 animLeft;
    /* 0x5 */ u8 animRight;
    /* 0x8 */ bool32 hurtsPlayer;
};

extern const struct GunnerState gUnk_0834F614[];
extern const s8 gUnk_0834F6E0[GUNNER_PATTERN_COUNT][GUNNER_PATTERN_LENGTH]; // attack directions
extern const u16 gUnk_0834F6F4[];
extern const u16 gUnk_0834F714[];
extern const u16 gUnk_0834F734[];
extern const struct AnimOffsetCmd *const gUnk_08355DE4[];   // body
extern const struct AnimOffsetCmd *const gUnk_08355E34[];   // arm A
extern const struct AnimOffsetCmd *const gUnk_08355E84[];   // arm B

void Sub_08070368(struct Gunner *gunner);
bool32 Sub_08070474(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_080704F8(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_0807067C(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_0807074C(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_080707D8(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_08070800(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_080709C0(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_080709E0(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_08070A18(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_08070A88(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_08070B04(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_08070B24(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_08070B30(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_08070B84(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_08070BA8(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_08070BC0(struct Enemy *enemy, struct Gunner *gunner);
bool32 Sub_08070BD8(struct Enemy *enemy, struct Gunner *gunner);
void Sub_08070C14(struct Enemy *enemy, struct Gunner *gunner);
void Sub_08070CDC(struct Enemy *enemy, struct Gunner *gunner);
void Sub_08070D40(struct Enemy *enemy, struct Gunner *gunner);
void Sub_08070D88(struct Enemy *enemy, struct Gunner *gunner);
void Sub_08070DE8(struct Enemy *enemy, struct Gunner *gunner);
void Sub_08070E0C(struct Enemy *enemy, struct Gunner *gunner);
void Sub_08070E38(struct Enemy *enemy, struct Gunner *gunner, u8 anim);
bool32 Sub_08070EA0(struct Enemy *enemy);
bool32 Sub_08070ED0(struct Gunner *gunner);
void Sub_08070EE4(struct Enemy *enemy);
void Sub_08070FE8(struct Enemy *enemy);
void Sub_08071190(struct Enemy *enemy);
bool32 Sub_080711B0(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08071214(struct Enemy *enemy, struct DrillHit *hit);
void Sub_08071368(struct Enemy *enemy);
void Sub_080713A4(struct Enemy *enemy);

#endif // GUARD_ENGINE_70368_H
