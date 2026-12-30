#ifndef GUARD_PLAYER_CTRL_H
#define GUARD_PLAYER_CTRL_H

#include "global.h"
#include "irq_dma.h"
#include "map_layer.h"
#include "game_state.h"

// Block helpers, the player's drill (gear) state machine and its gauge.

// game_state.h declares this pointer with another type
#define ROOM_LAYER(gs)    (*(struct MapLayer **)&(gs)->mapSize)

#define DRILL_GEAR_COUNT  3
#define DRILL_GEAR_NONE   3       // returned while the drill is not spinning

// Which shoulder button drives the drill forward
#define DRILL_SIDE_L      0
#define DRILL_SIDE_R      1
#define DRILL_SIDE_NONE   2

// Drill.phase
#define DRILL_PHASE_IDLE  0
#define DRILL_PHASE_RUN   1
#define DRILL_PHASE_TOP   2       // held at the top of the gear
#define DRILL_PHASE_SHIFT 3       // gear-shift timing window
#define DRILL_PHASE_STOP  4       // spinning down
#define DRILL_PHASE_SHAKE 5

// Returned by Sub_08017B8C
#define DRILL_KEY_FORWARD 0
#define DRILL_KEY_NONE    1
#define DRILL_KEY_REVERSE 2
#define DRILL_KEY_RELEASE 3

// Fields 0x00-0x33 are settings that survive the drill stopping
struct Drill
{
    /* 0x000 */ s32 lockedSide;
    /* 0x004 */ s32 gaugeHidden;
    /* 0x008 */ s32 mode;
    /* 0x00C */ s32 ignoredKey;
    /* 0x010 */ s32 cooldown;
    /* 0x014 */ s32 sound;
    /* 0x018 */ s32 fixedGear;          // DRILL_GEAR_NONE to use gear
    /* 0x01C */ s32 fixedMaxGear;
    /* 0x020 */ s32 forced;
    /* 0x024 */ s32 forcedSide;
    /* 0x028 */ s32 altGauge;
    /* 0x02C */ s32 unk02C;
    /* 0x030 */ s32 unk030;
    /* 0x034 */ s32 state;              // index into gDrillEnterFuncs / gDrillUpdateFuncs
    /* 0x038 */ s32 spinning;
    /* 0x03C */ s32 soundPending;
    /* 0x040 */ s32 unk040;
    /* 0x044 */ s32 phase;
    /* 0x048 */ s32 anim;
    /* 0x04C */ s32 animState;
    /* 0x050 */ s32 atMaxGear;
    /* 0x054 */ s32 gaugeDirty;
    /* 0x058 */ s32 power;
    /* 0x05C */ s32 unk05C;
    /* 0x060 */ s32 side;
    /* 0x064 */ s32 unk064;
    /* 0x068 */ s32 gaugeSide;
    /* 0x06C */ s32 shifting;
    /* 0x070 */ s32 type;
    /* 0x074 */ s32 gear;
    /* 0x078 */ s32 gaugePos;
    /* 0x07C */ s32 gaugeOffset;
    /* 0x080 */ s32 unk080;
    /* 0x084 */ s32 shiftTimer;
    /* 0x088 */ s32 counter;
    /* 0x08C */ s32 speed;
    /* 0x090 */ s32 stopStep;
    /* 0x094 */ s32 gaugeX;
    /* 0x098 */ s32 gaugeY;
    /* 0x09C */ s32 unk09C;
    /* 0x0A0 */ s32 push;
    /* 0x0A4 */ s32 slideState;
    /* 0x0A8 */ s32 sliding;
    /* 0x0AC */ s32 shiftGaugeShown;
    /* 0x0B0 */ s32 slideX;
    /* 0x0B4 */ s32 slideY;
    /* 0x0B8 */ s32 blendA;
    /* 0x0BC */ s32 blendB;
    /* 0x0C0 */ s32 flashing;
    /* 0x0C4 */ s32 flashState;
    /* 0x0C8 */ s32 unk0C8;
    /* 0x0CC */ s32 unk0CC;
    /* 0x0D0 */ s32 lastGear;
    /* 0x0D4 */ s32 cooldownTimer;
    /* 0x0D8 */ s32 slideSteps[8];
    /* 0x0F8 */ s32 shakeStep;
    /* 0x0FC */ s32 unk0FC;
    /* 0x100 */ u8 unk100[0x1C];
};

struct Player
{
    /* 0x000 */ u8 unk000[0x30];
    /* 0x030 */ struct GameState *room;
    /* 0x034 */ u8 unk034[0x3A4];
    /* 0x3D8 */ struct Drill drill;
    /* 0x4F4 */ void *getInput;
};

// Speed thresholds of one gear
struct DrillGearParams
{
    /* 0x00 */ s32 maxSpeed;
    /* 0x04 */ s32 cruiseSpeed;
    /* 0x08 */ s32 minSpeed;
    /* 0x0C */ s32 gaugeShift;
    /* 0x10 */ s32 powerShift;
    /* 0x14 */ s32 pushShift;
};

typedef bool8 (*DrillFunc)(struct Player *player);

extern struct MusicPlayerInfo gUnk_03006B50;                        // 0x03006B50 (drill sound)

extern const struct BlockProperty gBlockProps[];                    // 0x0810182C
extern const u16 gUnk_082211CC[4];                                  // 0x082211CC
extern const u16 gUnk_082211E4[4];                                  // 0x082211E4
extern const u8 gDrillGaugeTiles[];                                 // 0x082282A8
extern const u16 gDrillGaugePaletteR[];                             // 0x0822A2A8
extern const u16 gDrillGaugePaletteL[];                             // 0x0822A2C8
extern const u16 gDrillShiftTilemapL[];                             // 0x0822A2E8
extern const u16 gDrillGaugeTilemapL[];                             // 0x0822AAE8
extern const u16 gDrillShiftTilemapR[];                             // 0x0822B2E8
extern const u16 gDrillGaugeTilemapR[];                             // 0x0822BAE8
extern const u16 gDrillGearTilemap1[];                              // 0x0822C2E8
extern const u16 gDrillGearTilemap2[];                              // 0x0822CAE8
extern const u16 gDrillGearTilemap3[];                              // 0x0822D2E8
extern const u16 gDrillPartsTilemap[];                              // 0x0822DAE8
extern const DrillFunc gDrillEnterFuncs[];                          // 0x0822E2E8
extern const DrillFunc gDrillUpdateFuncs[];                         // 0x0822E350
extern const s32 gUnk_0822E3B8[];                                   // 0x0822E3B8
extern const s32 gDrillPitchShift[DRILL_GEAR_COUNT];                // 0x0822E3CC
extern const s32 gDrillPitchBase[DRILL_GEAR_COUNT];                 // 0x0822E3D8
extern const s32 gDrillPitchMax[DRILL_GEAR_COUNT];                  // 0x0822E3E4
extern const s32 *const gUnk_0822EEB0[DRILL_GEAR_COUNT];            // 0x0822EEB0
extern const s32 *const gUnk_0822EEBC[DRILL_GEAR_COUNT];            // 0x0822EEBC
extern const s32 gUnk_0822EEC8[];                                   // 0x0822EEC8
extern const struct DrillGearParams *const gDrillGearParams[];      // 0x0822EF50
extern const s32 *const *const gDrillPowerTables[];                 // 0x0822F020
extern const s16 *const *const gDrillPushTables[];                  // 0x0822F090
extern const s32 gDrillCooldowns[];                                 // 0x0822F094
extern const s32 gDrillSounds[];                                    // 0x0822F0A0

// Blocks
void Sub_08016034(struct MapLayer *layer, s16 x, s16 y, u16 block);
void Sub_080160D4(struct MapLayer *layer, s16 x, s16 y, u8 id);
void Sub_0801612C(struct GameState *gs, u32 useLinked);
void Sub_08016150(struct MapLayer *layer, const u8 *tiles, const struct MapOffset *pos, u8 *dest0, u8 *dest1, u8 *dest2, u8 *dest3);
void Sub_08016274(struct MapLayer *layer, u16 *out, u16 *linkedOut, s32 position);
void Sub_08016340(const u8 *tiles, u8 *dest, u16 tile);
bool32 Sub_0801642C(struct GameState *gs);
u8 Sub_08016484(struct MapLayer *layer, s16 *x);
u8 Sub_080164EC(struct MapLayer *layer, s16 *y);
u32 Sub_08016558(struct GameState *gs, s32 x, s32 y, s32 linked);
bool32 Sub_080165A8(s32 blockId);
bool32 Sub_080165BC(s32 blockId);
s32 Sub_080165D0(s32 blockId);
s32 Sub_08016608(s32 blockId);
s32 Sub_08016658(u32 blockId);
void Sub_08016684(u32 mapId, struct MapRect *out);
s32 Sub_080166BC(struct GameState *gs, const struct MapOffset *pos);
bool32 Sub_080167F4(struct GameState *gs, s16 x, s16 y);

// Drill lifecycle
void Sub_080168B0(struct Player *player);
void Sub_080168BC(struct Player *player);
void Sub_08016924(struct Player *player);
void Sub_0801693C(struct Player *player);
void Sub_0801694C(struct Player *player);
void Sub_08016998(struct Player *player);

// Drill states: gDrillEnterFuncs[state] and gDrillUpdateFuncs[state]
bool8 Sub_08016A0C(struct Player *player);
bool8 Sub_08016A30(struct Player *player);
bool8 Sub_08016A58(struct Player *player);
bool8 Sub_08016AA8(struct Player *player);
bool8 Sub_08016AAC(struct Player *player);
bool8 Sub_08016AB0(struct Player *player);
bool8 Sub_08016AFC(struct Player *player);
bool8 Sub_08016B00(struct Player *player);
bool8 Sub_08016B1C(struct Player *player);
bool8 Sub_08016B20(struct Player *player);
bool8 Sub_08016B3C(struct Player *player);
bool8 Sub_08016B40(struct Player *player);
bool8 Sub_08016BA0(struct Player *player);
bool8 Sub_08016BB0(struct Player *player);
bool8 Sub_08016C08(struct Player *player);
bool8 Sub_08016CAC(struct Player *player);
bool8 Sub_08016CCC(struct Player *player);
bool8 Sub_08016D30(struct Player *player);
bool8 Sub_08016D34(struct Player *player);
bool8 Sub_08016D70(struct Player *player);
bool8 Sub_08016DA4(struct Player *player);
bool8 Sub_08016E4C(struct Player *player);
bool8 Sub_08016E50(struct Player *player);
bool8 Sub_08016F24(struct Player *player);
bool8 Sub_08016F30(struct Player *player);
bool8 Sub_08016FE0(struct Player *player);
bool8 Sub_08016FEC(struct Player *player);
bool8 Sub_08017048(struct Player *player);
bool8 Sub_0801704C(struct Player *player);
bool8 Sub_080170E4(struct Player *player);
bool8 Sub_08017114(struct Player *player);
bool8 Sub_080171F0(struct Player *player);
bool8 Sub_080171FC(struct Player *player);
bool8 Sub_08017234(struct Player *player);
bool8 Sub_08017238(struct Player *player);
bool8 Sub_080172A4(struct Player *player);
bool8 Sub_080172DC(struct Player *player);
bool8 Sub_08017334(struct Player *player);
bool8 Sub_08017338(struct Player *player);
bool8 Sub_080173A4(struct Player *player);
bool8 Sub_080173D4(struct Player *player);
bool8 Sub_08017410(struct Player *player);
bool8 Sub_08017414(struct Player *player);
bool8 Sub_08017418(struct Player *player);
bool8 Sub_08017470(struct Player *player);
bool8 Sub_080174BC(struct Player *player);
bool8 Sub_080174C0(struct Player *player);
bool8 Sub_080174C4(struct Player *player);
bool8 Sub_080174F0(struct Player *player);
bool8 Sub_08017518(struct Player *player);
bool8 Sub_0801751C(struct Player *player);
bool8 Sub_08017558(struct Player *player);

// Drill accessors
void Sub_0801755C(struct Player *player, s32 side);
void Sub_08017568(struct Player *player, s32 anim);
s32 Sub_08017580(struct Player *player);
s32 Sub_0801758C(struct Player *player);
s32 Sub_080175A8(struct GameState *gs);
s32 Sub_080175B8(struct GameState *gs);
s32 Sub_08017604(struct GameState *gs, struct Vec2i *out);
s32 Sub_08017678(struct GameState *gs, struct Vec2i *out);
s32 Sub_080176D8(struct GameState *gs);
s32 Sub_080176FC(struct GameState *gs);
s32 Sub_08017724(struct Player *player);
s16 Sub_08017728(struct Player *player);
void Sub_08017734(struct Player *player);
bool32 Sub_08017758(struct Player *player);
void Sub_08017780(struct GameState *gs);
void Sub_08017790(struct GameState *gs, s32 value);
s32 Sub_080177A0(struct Player *player);
s32 Sub_080177BC(struct Player *player);
s32 Player_GetDrillGear(struct GameState *gs);
s32 Sub_08017800(struct Player *player);
void Sub_08017884(struct Player *player, s32 animState);
const struct DrillGearParams *Sub_08017890(s32 type);
const s32 *Sub_080178A0(s32 type, s32 gear);
const s16 *Sub_080178B4(s32 type, s32 gear);
s16 Sub_080178C8(struct Player *player);
s16 Sub_080178E8(struct Player *player, s32 gear);
s32 Sub_08017900(s32 gear, s32 atMaxGear, s32 index);
s32 Sub_08017928(s32 index);
s32 Sub_08017938(struct Player *player);
s32 Sub_08017984(struct Player *player);
void Sub_080179AC(struct Player *player);
void Sub_08017A1C(struct Player *player);
u32 Sub_08017A94(struct Player *player, s32 delta);
s32 Sub_08017B1C(struct Player *player);
s32 Sub_08017B6C(struct Player *player);
s32 Sub_08017B8C(struct Player *player);
void Sub_08017BAC(struct Player *player);
void Sub_08017BB0(struct GameState *gs);
s32 Sub_08017BC0(struct Player *player);
s32 Sub_08017BF0(struct Player *player);
s32 Sub_08017BFC(struct GameState *gs);
void Sub_08017C0C(struct Player *player, s32 mode);
s32 Sub_08017C18(struct Player *player);
void Sub_08017C24(struct GameState *gs, u32 mode);
void Sub_08017C88(struct GameState *gs, s32 hidden);
s32 Sub_08017CBC(struct Player *player);
s32 Sub_08017CE8(struct Player *player);
s32 Sub_08017D10(struct Player *player);
bool32 Sub_08017D34(struct Player *player);
s32 Sub_08017D74(struct Player *player, s32 side, s32 ignoredKey);
s32 Sub_08017DD8(struct Player *player);
s32 Sub_08017DE4(struct GameState *gs);
void Sub_08017DF4(struct Player *player, s32 key);
void Sub_08017E00(struct GameState *gs, s32 side);
void Sub_08017E18(struct GameState *gs, s32 gear, s32 maxGear, s32 forced, s32 forcedSide);
void Sub_08017E48(struct Player *player, s32 value);
s32 Sub_08017E54(struct Player *player);
void Sub_08017E60(struct GameState *gs, s32 value);
void Sub_08017E74(struct Player *player);
void Sub_08017E94(struct Player *player);
void Sub_08017EA0(struct Player *player);
void Sub_08017EBC(struct Player *player);
void Sub_08017EC8(struct Player *player);

// Drill gauge (BG 1)
void Sub_08017F48(struct Player *player);
void Sub_08017FEC(struct Player *player);
void Sub_08018244(struct Player *player);
void Sub_08018414(struct Player *player, s32 side);
void Sub_08018498(struct Player *player, s32 side);
void Sub_08018524(s32 x, s32 y, u32 flip, s32 value);
void Sub_08018568(s32 x, s32 y, s32 side);
void Sub_080185EC(s32 x, s32 y, u32 flip, s32 fill);
void Sub_08018640(s32 x, s32 y, u32 flip, s32 value);
void Sub_08018688(s32 x, s32 y, u32 flip, s32 value);
void Sub_080186E4(struct Player *player, s32 x, s32 y, s32 value, s32 side);
void Sub_08018798(struct Player *player, s32 side);
void Sub_08018838(s32 x, s32 y, s32 side);
void Sub_08018884(s32 x, s32 y, s32 side);
void Sub_080188E0(s32 x, s32 y, s32 gear);
void Sub_0801891C(s32 x, s32 y, s32 value);
void Sub_08018984(s32 x, s32 y, s32 value);
void Sub_080189EC(s32 x, s32 y, s32 value, u32 flip);
void Sub_08018A48(s32 side);
void Sub_08018A94(s32 x, s32 side);
void Sub_08018B60(s32 x, s32 side);
void Sub_08018BF4(struct Player *player, s32 *x, s32 *y);
void Sub_08018C28(s32 x, s32 y, s32 side, s32 timer);
void Sub_08018CEC(s32 x, s32 y, s32 side);
void Sub_08018D0C(struct Player *player);
void Sub_08018D30(struct Player *player);
void Sub_08018D50(struct GameState *gs, s32 blendA, s32 blendB);
void Sub_08018D80(void);
void Sub_08018DC0(s32 hidden);
void Sub_08018DD8(void);
void Sub_08018DE4(s32 blendA, s32 blendB);
void Sub_08018DF8(void);
void Sub_08018E04(s32 x, s32 y, u32 tile);
void Sub_08018E2C(s32 y);
void Sub_08018E3C(const u16 *src, s32 destX, s32 destY, s32 srcX, s32 srcY, s32 width, s32 height);

#endif // GUARD_PLAYER_CTRL_H
