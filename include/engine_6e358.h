#ifndef GUARD_ENGINE_6E358_H
#define GUARD_ENGINE_6E358_H

#include "engine_42000.h"

// The elevator ride between two floors, the arrow shown at the drill, a wall
// switch pressed by the player (types 253 and up) and small dust puffs.

// ElevatorRide.state (index into gUnk_08340140)
enum
{
    ELEVATOR_STATE_INIT,
    ELEVATOR_STATE_START,
    ELEVATOR_STATE_MOVE,
    ELEVATOR_STATE_ARRIVE,
    ELEVATOR_STATE_LEAVE
};

struct ElevatorRide
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ u8 state;
    /* 0x05 */ u8 down;
    /* 0x06 */ u8 step;
    /* 0x07 */ u8 timer;
    /* 0x08 */ u8 braking;
    /* 0x09 */ u8 frontTimer;
    /* 0x0A */ u8 backTimer;
    /* 0x0B */ u8 signPassed;
    /* 0x0C */ s16 frontSpeed;
    /* 0x0E */ s16 backSpeed;
    /* 0x10 */ s32 frontPos;                    // background 0, 1/16 pixels
    /* 0x14 */ s32 backPos;                     // background 3
    /* 0x18 */ struct SpriteObj *floorSprite;
    /* 0x1C */ struct SpriteObj *arrowSprite;
    /* 0x20 */ u16 tileNum;
    /* 0x24 */ u32 unk24;
};

typedef s32 (*ElevatorFunc)(struct Task *task, struct ElevatorRide *ride);

// Arrow next to the drill
struct DrillArrow
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct GameState *gs;
    /* 0x08 */ struct Task *task;
    /* 0x0C */ struct SpriteAnimState savedAnim;
    /* 0x14 */ s16 savedX;
    /* 0x16 */ s16 savedY;
    /* 0x18 */ u8 direction;
    /* 0x19 */ u8 drillState;
    /* 0x1A */ u8 hidden:1;
               u8 active:1;
               u8 blocked:1;
               u8 step:5;
};

// Work area of the switch
struct WallSwitch
{
    /* 0x00 */ u8 state;                        // index into gUnk_083411FC
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ u8 playerAnim;
    /* 0x04 */ u8 isOn;
    /* 0x05 */ u8 flag;
    /* 0x08 */ s32 pressed;
    /* 0x0C */ struct SpriteObj *sprite;
    /* 0x10 */ struct SpriteAnimState savedAnim;
};

typedef bool32 (*WallSwitchFunc)(struct Enemy *enemy, struct WallSwitch *sw);

#define PUFF_COUNT      10

struct Puff
{
    /* 0x00 */ struct Task *task;
    /* 0x04 */ struct GameState *gs;
    /* 0x08 */ u32 unk08;
    /* 0x0C */ struct SpriteObj *sprite;
    /* 0x10 */ s16 savedX;
    /* 0x12 */ s16 savedY;
    /* 0x14 */ u16 savedTileNum;
    /* 0x18 */ u32 unk18[2];
};

struct PuffPool
{
    /* 0x00 */ u8 next;
    /* 0x04 */ struct Puff puffs[PUFF_COUNT];
};

extern struct DrillArrow *gUnk_02036074;
extern struct PuffPool *gUnk_02036078;

extern const u16 gUnk_0814D368[];
extern const u16 gUnk_0833E784[];
extern const u16 gUnk_0833EF84[];
extern const u8 gUnk_0833F784[];
extern const u8 gUnk_0833FF84[];
extern const struct AnimCmd *const gUnk_08340134[];
extern const ElevatorFunc gUnk_08340140[];
extern const struct SpriteTemplate gUnk_08340154;
extern const u8 gUnk_08340158[2];                           // enemy types without an arrow
extern const struct SpriteFrameTiles gUnk_0834115C[];
extern const struct AnimCmd *const gUnk_083411EC[];         // by direction
extern const WallSwitchFunc gUnk_083411FC[];
extern const struct AnimCmd *const gUnk_08341A9C[];
extern const u8 gUnk_08341AB0[];
extern const struct SpriteTemplate gUnk_08341CB0;
extern const struct AnimCmd gUnk_08341CD4[];

// Elevator
void Sub_0806E358(struct ElevatorRide *ride);
void Sub_0806E4A4(struct Task *task, struct ElevatorRide *ride);
s32 Sub_0806E4BC(struct Task *task, struct ElevatorRide *ride);
s32 Sub_0806E500(struct Task *task, struct ElevatorRide *ride);
s32 Sub_0806E584(struct Task *task, struct ElevatorRide *ride);
s32 Sub_0806E6C8(struct Task *task, struct ElevatorRide *ride);
s32 Sub_0806E72C(struct Task *task, struct ElevatorRide *ride);
bool32 Sub_0806E77C(struct Task *task, struct ElevatorRide *ride);
void Sub_0806E7F4(struct ElevatorRide *ride, s32 state);
void Sub_0806E800(struct ElevatorRide *ride);
bool32 Sub_0806E8A8(s16 value, s16 min, s16 max);
void Sub_0806E8CC(struct ElevatorRide *ride);
bool32 Sub_0806E93C(struct ElevatorRide *ride);
void Sub_0806E954(struct GameState *gs, u8 down);

// Drill arrow
void Sub_0806EA58(void);
void Sub_0806EA70(void);
void Sub_0806EAB8(void);
void Sub_0806EB04(struct GameState *gs);
void Sub_0806EB30(void);
void Sub_0806EB68(struct Task *task, struct DrillArrow *arrow);
void Sub_0806ECB8(struct DrillArrow *arrow);
void Sub_0806ED00(struct GameState *gs, s32 direction, struct MapOffset *out);
bool32 Sub_0806ED4C(struct DrillArrow *arrow);

// Wall switch
bool32 Sub_0806ED80(struct Enemy *enemy, struct WallSwitch *sw);
bool32 Sub_0806ED98(struct Enemy *enemy, struct WallSwitch *sw);
bool32 Sub_0806EDB4(struct Enemy *enemy, struct WallSwitch *sw);
bool32 Sub_0806EE10(struct Enemy *enemy, struct WallSwitch *sw);
bool32 Sub_0806EE4C(struct Enemy *enemy, struct WallSwitch *sw);
bool32 Sub_0806EE64(struct Enemy *enemy, struct WallSwitch *sw);
void Sub_0806EEB0(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0806EF78(struct Enemy *enemy);
void Sub_0806EF98(struct Enemy *enemy);
u32 Sub_0806EFA8(struct Enemy *enemy);
void Sub_0806F004(struct Enemy *enemy);
void Sub_0806F03C(struct Enemy *enemy);
void Sub_0806F058(struct Enemy *enemy);

// Dust puffs
void Sub_0806F0E4(struct GameState *gs, s16 x, s16 y);
void Sub_0806F180(struct Puff *puff);
void Sub_0806F1A4(struct Puff *puff);
void Sub_0806F1E0(struct Task *task, struct Puff *puff);
void Sub_0806F208(void);
void Sub_0806F220(void);
void Sub_0806F260(void);
void Sub_0806F298(struct GameState *gs, s16 x, s16 y);
void Sub_0806F2AC(void);
void Sub_0806F2FC(void);

#endif // GUARD_ENGINE_6E358_H
