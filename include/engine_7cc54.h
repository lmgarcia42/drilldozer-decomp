#ifndef GUARD_ENGINE_7CC54_H
#define GUARD_ENGINE_7CC54_H

#include "global.h"
#include "irq_dma.h"
#include "game_state.h"
#include "map_layer.h"
#include "engine_7df58.h"

// Three related pieces: a table of per-frame callbacks; the parallax background
// task of one kind of room with the objects that animate it and a scripted
// event; and the half of the hit point gauge that creates and drives it (the
// rest is in engine_7df58.h).

#define CALLBACK_SLOT_COUNT 4

typedef void (*CallbackSlotFn)(void *ctx, void *data);

struct CallbackSlot
{
    /* 0x0 */ CallbackSlotFn update;    // run by Sub_0807CD14
    /* 0x4 */ CallbackSlotFn redraw;    // run by Sub_0807CD3C
    /* 0x8 */ void *data;
};

extern struct CallbackSlot gUnk_02036134[CALLBACK_SLOT_COUNT];

// The object made by Sub_0807CDF8
struct ParallaxTask
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct MapHeader header;     // the map currently shown by the layer
    /* 0x20 */ struct MapOffset next;       // where the current state ends
    /* 0x24 */ struct MapOffset min;        // vertical range of the camera limits
    /* 0x28 */ struct MapOffset max;
    /* 0x2C */ struct MapOffset speedUp;    // passing it raises the speed
    /* 0x30 */ u8 state;                    // index into gUnk_0838308C
    /* 0x31 */ u8 layer;
    /* 0x32 */ u8 section;
    /* 0x33 */ u8 step;
    /* 0x34 */ u8 speedLevel;
    /* 0x35 */ u8 slowing:1;
               u8 stopped:1;
               u8 noMarker:1;          // no further speed-up marker
    /* 0x38 */ s32 speed;
    /* 0x3C */ struct ParallaxAnim *anim;
};

typedef void (*ParallaxStateFn)(struct ParallaxTask *task);

// One map that a parallax layer can switch to
struct ParallaxSection
{
    /* 0x0 */ const void *blocks;
    /* 0x4 */ s16 width;
    /* 0x6 */ s16 height;
    /* 0x8 */ s16 left;
    /* 0xA */ s16 top;
    /* 0xC */ u16 right;
    /* 0xE */ s16 bottom;
};

// One enemy of a timed wave
struct ParallaxSpawn
{
    /* 0x0 */ u16 typeId;       // PARALLAX_SPAWN_WAIT / PARALLAX_SPAWN_END
    /* 0x2 */ u16 delay;        // frames; 0 spawns together with the one before
    /* 0x4 */ s16 y;            // from the top of the camera limits
    /* 0x6 */ u8 param;
};

#define PARALLAX_SPAWN_WAIT  0xFFFE  // hold until the next marker is passed
#define PARALLAX_SPAWN_END   0xFFFF  // start the wave over

// The object made by Sub_0807D480
struct ParallaxWaves
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct ParallaxTask *task;
    /* 0x08 */ struct MapOffset next;   // marker that starts the next wave
    /* 0x0C */ u16 timer;
    /* 0x0E */ u8 wave;
    /* 0x0F */ u8 index;
    /* 0x10 */ u8 noMoreMarkers;
};

// Tile animation of a background
struct ParallaxAnimConfig
{
    /* 0x0 */ const u8 *tiles;
    /* 0x4 */ u8 width;
    /* 0x5 */ u8 height;
    /* 0x6 */ u16 offset;
    /* 0x8 */ u8 frames;
    /* 0x9 */ u8 delay;
};

#define PARALLAX_ANIM_COUNT 2

// The object made by Sub_0807D690
struct ParallaxAnim
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ const u8 *tiles[PARALLAX_ANIM_COUNT];
    /* 0x0C */ u8 width[PARALLAX_ANIM_COUNT];
    /* 0x0E */ u8 height[PARALLAX_ANIM_COUNT];
    /* 0x10 */ u16 offset[PARALLAX_ANIM_COUNT];
    /* 0x14 */ u8 frames[PARALLAX_ANIM_COUNT];
    /* 0x16 */ u8 delay[PARALLAX_ANIM_COUNT];
    /* 0x18 */ s16 timer[PARALLAX_ANIM_COUNT];
    /* 0x1C */ s8 frame[PARALLAX_ANIM_COUNT];
    /* 0x1E */ u8 paused[PARALLAX_ANIM_COUNT];
};

// The object made by Sub_0807D890: walks the player through a scripted event
struct ExitEvent
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ struct MapOffset start;       // marker that starts the event
    /* 0x8 */ struct MapOffset end;         // marker that ends the scrolling
    /* 0xC */ u8 step;
};

// Parts of struct HpGauge that engine_7df58.h leaves unnamed
#define GAUGE_TASK(gauge)         (*(struct Task **)(gauge)->unk004)
#define GAUGE_SHAKE_TIMER(gauge)  ((gauge)->unk020[0])
#define GAUGE_AUTO_CLOSE(gauge)   ((gauge)->unk042[0])  // made by Sub_0807DBF0
#define GAUGE_IDLE_TIMER(gauge)   ((gauge)->unk042[1])

// Values of HpGauge.state, indices into gUnk_083845A8
#define GAUGE_STATE_APPEAR     0
#define GAUGE_STATE_SHOWN      1
#define GAUGE_STATE_LEAVE      2
#define GAUGE_STATE_DEPLETE    4
#define GAUGE_STATE_KEEP       5   // returned by a state function to stay in it
#define GAUGE_STATE_END        6

typedef s32 (*HpGaugeStateFn)(struct HpGauge *gauge);

extern const HpGaugeStateFn gUnk_083845A8[];            // 0x083845A8

extern const u16 gUnk_08382DC8[];                       // 0x08382DC8 (speed by level)
extern const u16 gUnk_08382DD8[];                       // 0x08382DD8
extern const struct ParallaxSpawn *const gUnk_08383010[]; // 0x08383010 (waves)
extern const struct ParallaxSection gUnk_0838304C[];    // 0x0838304C
extern const ParallaxStateFn gUnk_0838308C[];           // 0x0838308C
extern const struct ParallaxAnimConfig gUnk_08383FA0[PARALLAX_ANIM_COUNT]; // 0x08383FA0

void CpuSet(const void *src, void *dst, u32 control);

void Sub_0807CC54(void);
s32 Sub_0807CC74(CallbackSlotFn update, CallbackSlotFn redraw, void *data);
void Sub_0807CCB4(s32 index);
bool32 Sub_0807CCD4(CallbackSlotFn update, CallbackSlotFn redraw);
void Sub_0807CD14(void *ctx);
void Sub_0807CD3C(void *ctx);
void Sub_0807CD78(struct GameState *gs);
void Sub_0807CDAC(void *ctx, void *data);
void Sub_0807CDC0(void *ctx, void *data);
struct ParallaxTask *Sub_0807CDF8(struct GameState *gs);
void Sub_0807CFD4(struct Task *task, void *arg);
void Sub_0807D118(struct ParallaxTask *task);
void Sub_0807D180(struct ParallaxTask *task);
void Sub_0807D1B0(struct ParallaxTask *task);
void Sub_0807D244(struct ParallaxTask *task);
void Sub_0807D3A0(struct ParallaxTask *task);
void Sub_0807D3A4(struct ParallaxTask *task);
void Sub_0807D400(struct ParallaxTask *task, u32 section);
bool32 Sub_0807D47C(struct ParallaxTask *task);
void Sub_0807D480(struct GameState *gs, struct ParallaxTask *task);
void Sub_0807D4B0(struct Task *task, void *arg);
void Sub_0807D640(struct ParallaxWaves *waves);
struct ParallaxAnim *Sub_0807D690(struct GameState *gs);
void Sub_0807D714(struct Task *task, void *arg);
void Sub_0807D7F4(void *ctx, void *data);
void Sub_0807D858(struct ParallaxAnim *anim, s32 amount);
void Sub_0807D878(struct ParallaxAnim *anim);
void Sub_0807D890(struct GameState *gs);
void Sub_0807D8D0(struct Task *task, void *arg);
s32 Sub_0807DA10(struct GameState *gs, s32 maxHp, s32 x, s32 y);
s32 Sub_0807DA84(struct GameState *gs, s32 maxHp);
s32 Sub_0807DAEC(struct GameState *gs, s32 hp, s32 maxHp);
s32 Sub_0807DB58(struct GameState *gs, s32 unused, s32 hp, s32 x, s32 y);
void Sub_0807DBD0(s32 id);
void Sub_0807DBF0(struct GameState *gs, s32 oldHp, s32 newHp, s32 maxHp);
bool32 Sub_0807DC90(s32 id, s32 oldHp, s32 newHp);
void Sub_0807DCD8(void);
void Sub_0807DCF4(struct Task *task);
void Sub_0807DD1C(struct Task *task);
void Sub_0807DD44(struct Task *task, void *arg);
s32 Sub_0807DDC0(struct HpGauge *gauge);
s32 Sub_0807DE9C(struct HpGauge *gauge);

#endif // GUARD_ENGINE_7CC54_H
