#ifndef GUARD_ENGINE_83EA0_H
#define GUARD_ENGINE_83EA0_H

#include "engine_42000.h"

// ---------------------------------------------------------------- Arena
// Room whose exit opens step by step: each stage drops enemies in, and once
// they are gone the background rises and the next tilemap is shown.

#define ARENA_BG_COUNT      2
#define ARENA_ENEMY_COUNT   11

// ENEMY_PHASE of the arena
enum
{
    ARENA_STATE_START,
    ARENA_STATE_WAIT_ENTER,
    ARENA_STATE_WAIT_INSIDE,
    ARENA_STATE_SPAWN,
    ARENA_STATE_FIGHT,
    ARENA_STATE_RISE,
    ARENA_STATE_CLEAR_WAIT,
    ARENA_STATE_CLEAR_POSE,
    ARENA_STATE_WALK_IN,
    ARENA_STATE_CUTSCENE,
    ARENA_STATE_BOSS_DEFEATED,
    ARENA_STATE_DONE,
    ARENA_STATE_WALK_OUT,
    ARENA_STATE_LEAVE,
    ARENA_STATE_FADE
};

struct Arena
{
    /* 0x00 */ u8 stage;
    /* 0x04 */ struct MapRect area;
    /* 0x0C */ u8 effectTilesLoaded;
    /* 0x0D */ u8 entered;
    /* 0x0E */ u8 pause;
    /* 0x0F */ u8 timer;
    /* 0x10 */ u8 clearTimer;
    /* 0x12 */ s16 bgX;
    /* 0x14 */ s16 bgY;
    /* 0x16 */ u8 baseScroll;
    /* 0x18 */ s16 scroll;
    /* 0x1C */ struct MapOffset center;
    /* 0x20 */ struct MapOffset player;
    /* 0x24 */ s8 unk24[4];
    /* 0x28 */ s32 savedX[ARENA_BG_COUNT];
    /* 0x30 */ s32 savedY[ARENA_BG_COUNT];
    /* 0x38 */ s32 column;                      // where the next enemy appears
    /* 0x3C */ struct MapOffset enemyPos;
    /* 0x40 */ s16 exitX;
    /* 0x44 */ struct Enemy *enemies[ARENA_ENEMY_COUNT];
};

extern const u16 gUnk_08234A6C[];
extern const u8 gUnk_08392620[];
extern const u16 *const gUnk_08394700[][ARENA_BG_COUNT];

bool32 Sub_08083EA0(struct Enemy *enemy, struct Arena *arena);
void Sub_08083EE8(struct Enemy *enemy);
void Sub_08083F50(struct Enemy *enemy, struct Arena *arena);
void Sub_08083FA4(struct Enemy *enemy, struct Arena *arena);
void Sub_08084020(struct Enemy *enemy);
bool32 Sub_08084074(struct Enemy *enemy, struct Arena *arena);
bool32 Sub_080840C8(struct Enemy *enemy, struct Arena *arena);
void Sub_08084100(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0808421C(struct Enemy *enemy);
void Sub_08084760(struct Enemy *enemy);
void Sub_08084764(struct Enemy *enemy);
void Sub_08084798(struct Enemy *enemy);

// ---------------------------------------------------------------- Palette tint

// Task that keeps an enemy palette in the tint of the room
struct PaletteTint
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ s8 level;                         // -1: apply again
    /* 0x6 */ u16 paletteId;
};

void Sub_08084868(struct GameState *gs, u32 paletteId);
void Sub_08084890(struct Task *task, void *arg);

// ---------------------------------------------------------------- Lift
// Platform moved left and right by the drill turning in a LiftSocket.

#define LIFT_SPRITE_COUNT   4
#define LIFT_GEAR_NONE      3
#define LIFT_RANGE          64
#define LIFT_HEIGHT         0x50
#define LIFT_HEIGHT_MAX     0x60

// ENEMY_PHASE of the lift (index into gUnk_0839DE1C)
enum
{
    LIFT_STATE_IDLE,
    LIFT_STATE_MOVE,
    LIFT_STATE_RETURN,
    LIFT_STATE_KEEP,                            // returned: stay in the current state
    LIFT_STATE_REMOVE
};

struct Lift
{
    /* 0x00 */ struct SpriteObj *sprites[LIFT_SPRITE_COUNT];
    /* 0x10 */ struct MapOffset lastPos;
    /* 0x14 */ u8 atLimit;
    /* 0x15 */ u8 sparkTimer;
    /* 0x16 */ u16 sparkTileNum;
    /* 0x18 */ u8 rising;
    /* 0x19 */ u8 active;
    /* 0x1A */ u8 liftStep;
    /* 0x1B */ u8 liftTimer;
    /* 0x1C */ s8 limitDir;
    /* 0x1D */ s8 shake;
    /* 0x1E */ s8 gear;                         // set by the socket
    /* 0x1F */ s8 dir;
};

struct EntityTemplate;

typedef s32 (*LiftFunc)(struct Enemy *enemy, struct Lift *lift);

extern const s32 gUnk_0839D958[3];                          // speed per gear
extern const s32 gUnk_0839D964[];
extern const u8 gUnk_0839D968[][0x100];
extern const u8 gUnk_0839DD68[];
extern const LiftFunc gUnk_0839DE1C[];
extern const struct EntityTemplate gUnk_0839EC6C;
extern const s32 gUnk_0839ED00;

void Sub_0808490C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08084954(struct Enemy *enemy);
void Sub_08084AE0(struct Enemy *enemy);
void Sub_08084AF0(struct Enemy *enemy);
void Sub_08084B00(struct Enemy *enemy);
s32 Sub_08084B30(struct Enemy *enemy, struct Lift *lift);
s32 Sub_08084B5C(struct Enemy *enemy, struct Lift *lift);
s32 Sub_08084C7C(struct Enemy *enemy, struct Lift *lift);
bool32 Sub_08084D14(struct Enemy *enemy, struct Lift *lift);
void Sub_08084DE0(struct Enemy *enemy, struct Lift *lift);
void Sub_08084E60(struct Enemy *enemy, struct Lift *lift);
void Sub_08084E80(struct Enemy *enemy, struct Lift *lift, u32 redraw);
bool32 Sub_08084F0C(struct Enemy *enemy, struct Lift *lift);
void Sub_08084FF0(struct Enemy *enemy, u32 state);
bool32 Sub_08085004(struct Enemy *enemy, struct Lift *lift, const struct EnemyVec *delta);
void Sub_08085064(struct Enemy *enemy, struct Lift *lift);

#endif // GUARD_ENGINE_83EA0_H
