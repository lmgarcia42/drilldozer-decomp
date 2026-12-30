#ifndef GUARD_ENGINE_72100_H
#define GUARD_ENGINE_72100_H

#include "engine_6afbc.h"
#include "engine_50794.h"
#include "engine_6763c.h"

// The scenes before and after the fight with the walking boss (type 126), and
// the tasks that lock scrolling or leave the room with a fade.

#define ENEMY_TYPE_BOSS_CARRIER   181
#define ENEMY_TYPE_ITEM_CAPSULE   226
#define ENEMY_TYPE_CAPSULE_LIFT   227

// Scene in front of the boss
struct BossIntro
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ s32 step;                        // index into gUnk_08361528
    /* 0x08 */ s32 subStep;
    /* 0x0C */ s32 timer;
    /* 0x10 */ u8 dialog;                       // index into gUnk_08361510
    /* 0x11 */ u8 skipping;
    /* 0x12 */ u8 finished;
    /* 0x13 */ u8 skippable;
    /* 0x14 */ struct Enemy *capsule;
    /* 0x18 */ struct EnemyVec capsulePos;
};

// Jumps to the end of the scene when START is pressed
struct BossIntroSkip
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ struct BossIntro *intro;
    /* 0x8 */ u8 step;
};

typedef s32 (*BossIntroFunc)(struct BossIntro *intro);

// Scene with the enemy that carries another one, and the end of the area
struct CarrierScene
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ s32 step;                        // index into gUnk_08361558
    /* 0x08 */ s32 subStep;
    /* 0x0C */ s32 flashStep;
    /* 0x10 */ s32 timer;                       // also the height of the capsule
    /* 0x14 */ s32 skipStep;
    /* 0x18 */ s32 flashing;
    /* 0x1C */ u8 canSkip;
    /* 0x1D */ u8 skippable;
    /* 0x20 */ struct Enemy *carrier;
    /* 0x24 */ struct Enemy *rider;
    /* 0x28 */ struct Enemy *capsule;
    /* 0x2C */ struct MapRect area;
};

typedef s32 (*CarrierSceneFunc)(struct CarrierScene *scene);

// Work area of the carrier (type 181), only the part used here
struct EnemyCarrier
{
    /* 0x00 */ u8 unk00[0x40];
    /* 0x40 */ struct Enemy *rider;
};

// Scroll fields of struct GameState (same object)
struct ScrollGameState
{
    /* 0x00 */ u8 unk00[0x15];
    /* 0x15 */ u8 scrollMode;                   // SCROLL_MODE_*
    /* 0x16 */ u8 unk16[0x1E];
    /* 0x34 */ struct MapLayer *layer;
};

#define SCROLL_STATE(gs) ((struct ScrollGameState *)(gs))

#define SCROLL_MODE_NONE      0
#define SCROLL_MODE_AUTO      1                 // scrolls by itself, the player can't leave the screen
#define SCROLL_MODE_ONE_WAY   2                 // sides that left the screen stay locked

struct ScrollLock
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ s8 sides;
};

struct RestartFade
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ u8 step;
    /* 0x5 */ u8 timer;
};

struct WarpFade
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ u8 step;
    /* 0x06 */ s16 roomId;
    /* 0x08 */ s16 warpId;
    /* 0x0C */ struct MapOffset pos;
    /* 0x10 */ s32 noPos;
    /* 0x14 */ void *callback;
};

// The player enters the capsule at the end of an area
struct CapsuleExit
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ struct Enemy *capsule;
    /* 0x8 */ u8 step;
    /* 0x9 */ u8 map;
    /* 0xA */ u8 playerState;
};

extern const u8 gUnk_08361510[];                            // dialogue scenes
extern const BossIntroFunc gUnk_08361528[];
extern const struct MapOffset gUnk_08361554;                // screen position after skipping
extern const CarrierSceneFunc gUnk_08361558[];

// Boss intro
void Sub_08072100(struct BossIntro *intro);
s32 Sub_08072110(struct BossIntro *intro);
s32 Sub_08072148(struct BossIntro *intro);
s32 Sub_080721A8(struct BossIntro *intro);
s32 Sub_080721F8(struct BossIntro *intro);
s32 Sub_080722EC(struct BossIntro *intro);
s32 Sub_08072364(struct BossIntro *intro);
s32 Sub_0807239C(struct BossIntro *intro);
s32 Sub_080723E0(struct BossIntro *intro);
s32 Sub_0807247C(struct BossIntro *intro);
void Sub_080724D0(struct Task *task, struct BossIntro *intro);
void Sub_0807254C(struct GameState *gs);
void Sub_080725BC(struct BossIntro *intro);
void Sub_080725F0(struct Task *task, struct BossIntroSkip *skip);

// Carrier scene
void Sub_0807278C(struct CarrierScene *scene);
void Sub_0807279C(struct CarrierScene *scene);
s32 Sub_080727BC(struct CarrierScene *scene);
s32 Sub_0807288C(struct CarrierScene *scene);
s32 Sub_080728DC(struct CarrierScene *scene);
s32 Sub_08072930(struct CarrierScene *scene);
s32 Sub_080729C4(struct CarrierScene *scene);
s32 Sub_08072B08(struct CarrierScene *scene);
s32 Sub_08072B64(struct CarrierScene *scene);
s32 Sub_08072BD8(struct CarrierScene *scene);
s32 Sub_08072C60(struct CarrierScene *scene);
s32 Sub_08072CB4(struct CarrierScene *scene);
s16 Sub_08072CFC(s32 step, s32 from, s32 to);
s32 Sub_08072D24(struct CarrierScene *scene);
s32 Sub_08072DF0(struct CarrierScene *scene);
void Sub_08072EB8(struct CarrierScene *scene);
s32 Sub_08072F38(struct CarrierScene *scene);
void Sub_08073000(struct Task *task, void *arg);
void Sub_08073048(struct GameState *gs);

// Scroll locks
void Sub_08073088(struct GameState *gs, s32 speedX, s32 speedY);
void Sub_080730EC(struct GameState *gs);
void Sub_08073114(struct Task *task, struct GameState *gs);
void Sub_08073160(struct GameState *gs, s32 sides);
void Sub_0807318C(struct GameState *gs);
void Sub_0807319C(struct Task *task, struct ScrollLock *lock);

// Leaving the room
void Sub_08073284(struct GameState *gs);
void Sub_080732B4(struct Task *task, struct RestartFade *fade);
bool32 Sub_08073348(void);
void Sub_08073364(struct GameState *gs, s32 roomId, s32 warpId, const struct MapOffset *pos, void *callback);
void Sub_080733B8(struct Task *task, struct WarpFade *fade);
void Sub_0807343C(struct GameState *gs, struct Enemy *capsule, s32 map);
void Sub_08073468(struct Task *task, struct CapsuleExit *work);

#endif // GUARD_ENGINE_72100_H
