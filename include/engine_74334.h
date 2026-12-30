#ifndef GUARD_ENGINE_74334_H
#define GUARD_ENGINE_74334_H

#include "global.h"
#include "math_rng.h"
#include "map_layer.h"

// Player states for drilling freely in all four directions: drifting with
// inertia, being carried by current blocks, the spin after a hit, dashing and
// the bounce off a wall.

struct Room;
struct GameState;

// 16.16 fixed point
struct SwimVec
{
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
};

// Current blocks: 4 directions, slow and fast
#define CURRENT_KIND_NONE      8

// Lives in the player's second work area (Sub_0802FD90), so it is kept when
// the state changes.
struct SwimWork
{
    /* 0x00 */ s32 drillMode;           // SWIM_DRILL_*
    /* 0x04 */ u32 currentKind;         // block under the player, CURRENT_KIND_*
    /* 0x08 */ s32 currentDir;          // DIR_* the block pushes to
    /* 0x0C */ s32 dashDir;
    /* 0x10 */ s32 soundPlaying;
    /* 0x14 */ struct MapOffset pos;
};

#define SWIM_DRILL_NORMAL      0
#define SWIM_DRILL_BLOCKED     1
#define SWIM_DRILL_HIT         2
#define SWIM_DRILL_SLOW        3

enum SwimDir
{
    SWIM_DIR_UP,
    SWIM_DIR_DOWN,
    SWIM_DIR_LEFT,
    SWIM_DIR_RIGHT
};

// Swimming fields of engine_0f07c.h's struct Player (same object).
struct Player
{
    /* 0x000 */ u8 unk000[4];
    /* 0x004 */ s32 direction;          // 0-7, -1 when no direction is held
    /* 0x008 */ s32 directionX;
    /* 0x00C */ s32 directionY;
    /* 0x010 */ u8 unk010[8];
    /* 0x018 */ u32 unk018;
    /* 0x01C */ u8 unk01C[0x14];
    /* 0x030 */ struct Room *room;
    /* 0x034 */ u8 unk034[0x14];
    /* 0x048 */ s32 step;
    /* 0x04C */ u8 unk04C[0x18];
    /* 0x064 */ u32 block;
    /* 0x068 */ u32 prevBlock;
    /* 0x06C */ u8 unk06C[8];
    /* 0x074 */ u32 unk074;
    /* 0x078 */ u8 unk078[0x54];
    /* 0x0CC */ s32 bubbleState;
    /* 0x0D0 */ s32 bubblePattern;
    /* 0x0D4 */ s32 bubbleIndex;
    /* 0x0D8 */ s32 bubbleTimer;
    /* 0x0DC */ s32 bubbleSeed;
    /* 0x0E0 */ u8 unk0E0[0x1C];
    /* 0x0FC */ s32 vars[8];            // cleared by Sub_0802FD6C, use depends on the state
    /* 0x11C */ u8 unk11C[0x44];
    /* 0x160 */ struct SwimVec speed;
    /* 0x168 */ u8 unk168[0x90];
    /* 0x1F8 */ s32 anim;
    /* 0x1FC */ u8 unk1FC[0x20];
    /* 0x21C */ s32 drillDir;
};

// Player.vars of the bounce states
#define V_BOUNCE_DIR           0
#define V_BOUNCE_LEFT          1    // distance or frames left
#define V_BOUNCE_SPEED         2    // speed along the bounce at its start
// Player.vars of the dash states
#define V_DASH_DIR             0
#define V_DASH_STOP_HIT        1    // MOVE_HIT_* that ends the dash
#define V_DASH_LEFT            2
#define V_DASH_SPEED           3
// Player.vars of the turn state
#define V_TURN_DIR             0
#define V_TURN_DRILL_MODE      1
#define V_TURN_X               6
#define V_TURN_Y               7

typedef s32 (*SwimStepFunc)(struct Player *player);

// Values by drill gear for both axes, NULL when the axis isn't affected
struct SwimGearTable
{
    /* 0x0 */ const s32 *x;
    /* 0x4 */ const s32 *y;
};

struct SwimTurn
{
    /* 0x0 */ s32 facing;               // -2: unchanged
    /* 0x4 */ s32 facingY;              // -2: unchanged
    /* 0x8 */ s32 drillDir;
};

#define SWIM_TURN_KEEP         (-2)

extern const SwimStepFunc gUnk_0836307C[];              // 0x0836307C
extern const SwimStepFunc gUnk_08363094[];              // 0x08363094
extern const SwimStepFunc gUnk_0836309C[];              // 0x0836309C
extern const SwimStepFunc gUnk_083630A8[];              // 0x083630A8
extern const SwimStepFunc gUnk_083630B4[];              // 0x083630B4
extern const SwimStepFunc gUnk_083630C0[];              // 0x083630C0
extern const SwimStepFunc gUnk_083630D4[];              // 0x083630D4
extern const s32 *const gUnk_08363114[];                // 0x08363114 (bubble delays)
extern const struct SwimGearTable gUnk_0836313C[];      // 0x0836313C (acceleration)
extern const s32 gUnk_0836317C[];                       // 0x0836317C (max. speed)
extern const struct SwimGearTable gUnk_08363194[];      // 0x08363194 (max. speed)
extern const s32 gUnk_083631D4[];                       // 0x083631D4 (opposite direction)
extern const struct SwimTurn gUnk_083631F4[];           // 0x083631F4
extern const struct SwimGearTable gUnk_0836326C[];      // 0x0836326C (bounce speed)
extern const s32 gUnk_083632B8[];                       // 0x083632B8 (bounce distance)
extern const struct SwimVec gUnk_083632C4[];            // 0x083632C4
extern const s32 gUnk_083632E4[];                       // 0x083632E4 (bounce frames)
extern const struct SwimVec gUnk_083632F0[];            // 0x083632F0
extern const struct SwimVec gUnk_08363310[];            // 0x08363310 (dash speed)
extern const s32 gUnk_08363330[];                       // 0x08363330 (hit that ends the dash)
extern const struct SwimVec gUnk_08363340[];            // 0x08363340 (current acceleration)
extern const struct SwimVec gUnk_08363380[];            // 0x08363380 (current speed)
extern const struct SwimVec *const gUnk_08363400[];     // 0x08363400 (current edge acceleration)
extern const struct SwimVec *const gUnk_08363460[];     // 0x08363460 (current edge speed)
extern const s32 gUnk_08363480[];                       // 0x08363480 (current direction)

u8 Sub_08074334(struct Player *player);
void Sub_08074348(struct Player *player, s32 *nextState);
s32 Sub_0807437C(struct Player *player);
s32 Sub_080743C4(struct Player *player);
s32 Sub_080743E8(struct Player *player);
s32 Sub_08074468(struct Player *player);
s32 Sub_0807458C(struct Player *player);
s32 Sub_080745CC(struct Player *player);
u8 Sub_08074684(struct Player *player);
s32 Sub_08074698(struct Player *player);
s32 Sub_080746D0(struct Player *player);
u8 Sub_08074768(struct Player *player);
s32 Sub_0807477C(struct Player *player);
s32 Sub_08074808(struct Player *player);
s32 Sub_080748B0(struct Player *player);
u8 Sub_080749C4(struct Player *player);
s32 Sub_080749D8(struct Player *player);
s32 Sub_08074A28(struct Player *player);
s32 Sub_08074A6C(struct Player *player);
u8 Sub_08074B14(struct Player *player);
s32 Sub_08074B28(struct Player *player);
s32 Sub_08074BB4(struct Player *player);
s32 Sub_08074BFC(struct Player *player);
u8 Sub_08074C94(struct Player *player);
s32 Sub_08074CA8(struct Player *player);
s32 Sub_08074D0C(struct Player *player);
s32 Sub_08074D84(struct Player *player);
s32 Sub_08074E40(struct Player *player);
s32 Sub_08074E80(struct Player *player);
bool32 Sub_08074F90(struct Room *room, const struct MapOffset *pos);
u8 Sub_08074FD8(struct Player *player);
s32 Sub_08074FEC(struct Player *player);
s32 Sub_08075070(struct Player *player);
void Sub_080750A0(struct Room *room, s32 dir);
u32 Sub_080750C0(u32 block);
s32 Sub_080750D0(struct Player *player, u32 kind, const struct MapOffset *pos);
void Sub_080751B0(struct Player *player, struct SwimWork *work);
bool32 Sub_08075224(struct Player *player);
void Sub_0807523C(struct Player *player);
void Sub_0807524C(s32 *speed, s32 decel);
void Sub_08075274(s32 *speed);
void Sub_08075284(struct SwimVec *speed);
void Sub_080752A8(struct SwimVec *speed);
void Sub_08075318(s32 *speed, s32 accel, s32 max, s32 decel);
void Sub_08075388(struct SwimVec *speed, s32 dir, s32 gear);
void Sub_08075404(s32 *speed);
void Sub_08075410(s32 *speed);
void Sub_0807541C(s32 *speed);
void Sub_08075428(s32 dir, struct SwimVec *speed);
s32 Sub_080754B4(s32 value);
void Sub_080754C0(s32 *speed, s32 accel, s32 max);
void Sub_0807550C(u32 kind, struct SwimVec *speed);
void Sub_08075530(u32 kind, struct SwimVec *speed);
void Sub_08075558(u32 kind, struct SwimVec *speed);
bool32 Sub_08075570(s32 a, s32 b);
void Sub_0807558C(s32 *speed, s32 accelA, s32 maxA, s32 accelB, s32 maxB);
void Sub_080755F4(u32 kind, s32 currentDir, s32 dir, s32 gear, struct SwimVec *speed);
void Sub_0807570C(u32 kind, s32 side, struct SwimVec *speed);
void Sub_08075798(struct Player *player, struct SwimWork *work);
void Sub_080757E4(struct Player *player, struct SwimWork *work, s32 dir);
u32 Sub_0807583C(struct Player *player, struct SwimWork *work);
u32 Sub_080758A4(struct Player *player, struct SwimWork *work, s32 dir);
bool32 Sub_080759C8(s32 speed, s32 prevSpeed, s32 *left);
u32 Sub_080759F8(struct Player *player, struct SwimWork *work, s32 dir, s32 prevSpeed, s32 *left);
void Sub_08075A90(s32 mode, s32 *dir);
bool32 Sub_08075AAC(struct Player *player, s32 *drillDir);
void Sub_08075B48(struct Player *player);
s32 Sub_08075B74(struct Player *player);
void Sub_08075BC4(struct Player *player);
s32 Sub_08075BD4(struct Player *player);
void Sub_08075C60(struct Room *room, s32 dir);
void Sub_08075CB8(struct Player *player);

#endif // GUARD_ENGINE_74334_H
