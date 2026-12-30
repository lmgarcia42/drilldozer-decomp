#ifndef GUARD_ENGINE_57CFC_H
#define GUARD_ENGINE_57CFC_H

#include "engine_42000.h"
#include "engine_4804c.h"

// The shielded guard: walks towards the player, shoots (type 132) and is only
// open to the drill once its stance is broken from the front.

#define ENEMY_TYPE_GUARD_SHOT   132
#define ENEMY_TYPE_GUARD_WAVE   133

#define DIR_LEFT                2
#define DIR_RIGHT               3

#define GUARD_STANCE_MAX        29

// ENEMY_PHASE of a guard (index into gUnk_08304C48)
enum
{
    GUARD_INIT,
    GUARD_WALK,
    GUARD_AIM,
    GUARD_SHOOT,
    GUARD_RECOVER,
    GUARD_PUSHED,
    GUARD_PUSHED_1,
    GUARD_PUSHED_2,
    GUARD_PUSHED_3,
    GUARD_OPEN,
    GUARD_HURT_START,
    GUARD_HURT,
    GUARD_STOMP_START,
    GUARD_STOMP,
    GUARD_STOMP_END,
    GUARD_DYING,
    GUARD_REMOVE,
    GUARD_LANDED,
    GUARD_FALL,
    GUARD_THROWN
};

// Work area of a guard
struct Guard
{
    /* 0x00 */ u8 unk0[2];
    /* 0x02 */ u8 bounces;
    /* 0x03 */ u8 brokenLevel;                  // 4: open to the drill
    /* 0x04 */ s16 stance;
    /* 0x06 */ u8 stanceTimer;                  // the stance is restored at 0
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 immuneTimer;
    /* 0x09 */ u8 step;
    /* 0x0A */ u8 flash;
    /* 0x0B */ u8 glowStep;
    /* 0x0C */ u16 paletteOffset;
    /* 0x10 */ struct MapRect weakSpot;
    /* 0x18 */ struct SpriteObj *body;
    /* 0x1C */ struct SpriteObj *gun;
    /* 0x20 */ struct SpriteObj *muzzle;
    /* 0x24 */ struct SpriteObj *shield;
    /* 0x28 */ struct MapRect area;             // walks back and forth in here
    /* 0x30 */ struct SpriteAnimState savedAnims[4];
};

// Work area of the shock wave of a stomp
struct GuardWave
{
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 timer;
    /* 0x02 */ s8 direction;
    /* 0x04 */ struct SpriteObj *sprite;
    /* 0x08 */ struct SpriteAnimState savedAnim;
    /* 0x10 */ struct Enemy *guard;
};

struct GuardState
{
    /* 0x0 */ s32 (*func)(struct Enemy *enemy, struct Guard *guard);
    /* 0x4 */ u8 animLeft;
    /* 0x5 */ u8 animRight;
    /* 0x6 */ u8 hurts;
};

extern const u16 gUnk_082347CC[];                           // 0x082347CC (guard palette)
extern const u16 gUnk_08304BE8[];                           // 0x08304BE8 (glowing palettes)
extern const u16 gUnk_08304C08[];                           // 0x08304C08
extern const u16 gUnk_08304C28[];                           // 0x08304C28
extern const struct GuardState gUnk_08304C48[];             // 0x08304C48
extern const s8 gUnk_08304CE8[][2];                        // 0x08304CE8 (falling back)
extern const s8 gUnk_08304CF8[][2];                        // 0x08304CF8 (stomping)
extern const struct AnimCmd *const gUnk_083092C0[];         // 0x083092C0
extern const struct AnimOffsetCmd *const gUnk_083093C8[];   // 0x083093C8
extern const struct AnimOffsetCmd *const gUnk_08309410[];   // 0x08309410
extern const struct AnimOffsetCmd *const gUnk_08309738[];   // 0x08309738

s32 Sub_08057CFC(struct Enemy *enemy, struct Guard *guard);
s32 Sub_08057D44(struct Enemy *enemy, struct Guard *guard);
s32 Sub_08057E6C(struct Enemy *enemy, struct Guard *guard);
s32 Sub_08057EA8(struct Enemy *enemy, struct Guard *guard);
s32 Sub_08057F34(struct Enemy *enemy, struct Guard *guard);
s32 Sub_08057F54(struct Enemy *enemy, struct Guard *guard);
s32 Sub_08057F68(struct Enemy *enemy, struct Guard *guard);
s32 Sub_08057FA8(struct Enemy *enemy, struct Guard *guard);
s32 Sub_08057FF0(struct Enemy *enemy, struct Guard *guard);
s32 Sub_080580EC(struct Enemy *enemy, struct Guard *guard);
s32 Sub_080581E0(struct Enemy *enemy, struct Guard *guard);
s32 Sub_080581FC(struct Enemy *enemy, struct Guard *guard);
s32 Sub_08058228(struct Enemy *enemy, struct Guard *guard);
s32 Sub_0805824C(struct Enemy *enemy, struct Guard *guard);
s32 Sub_080582A4(struct Enemy *enemy, struct Guard *guard);
s32 Sub_0805835C(struct Enemy *enemy, struct Guard *guard);
s32 Sub_0805837C(struct Enemy *enemy, struct Guard *guard);
s32 Sub_080583A8(struct Enemy *enemy, struct Guard *guard);
s32 Sub_080583D8(struct Enemy *enemy, struct Guard *guard);
s32 Sub_08058430(struct Enemy *enemy, struct Guard *guard);
void Sub_08058474(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080585D8(struct Enemy *enemy);
void Sub_08058604(struct Enemy *enemy);
void Sub_08058824(struct Enemy *enemy);
void Sub_08058870(struct Enemy *enemy);
u32 Sub_08058A40(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08058A78(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_08058B24(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_08058B30(struct Enemy *enemy);
void Sub_08058B34(struct Enemy *enemy, struct Guard *guard);
void Sub_08058B44(struct Enemy *enemy, struct Guard *guard);
void Sub_08058B74(struct Enemy *enemy, struct Guard *guard);
u32 Sub_08058B84(struct Enemy *enemy, struct DrillHit *hit);
bool32 Sub_08058D70(struct Enemy *enemy, struct Guard *guard);
bool32 Sub_08058DC0(struct Enemy *enemy);
void Sub_08058E08(struct Guard *guard);
bool32 Sub_08058E1C(struct Guard *guard);
void Sub_08058E30(struct Guard *guard);
void Sub_08058E48(struct Enemy *enemy, struct Guard *guard);
void Sub_08058E70(struct Enemy *enemy, struct Guard *guard);

#endif // GUARD_ENGINE_57CFC_H
