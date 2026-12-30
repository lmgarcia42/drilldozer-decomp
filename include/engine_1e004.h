#ifndef GUARD_ENGINE_1E004_H
#define GUARD_ENGINE_1E004_H

#include "global.h"
#include "irq_dma.h"
#include "map_layer.h"
#include "engine_0f07c.h"

// Reward sprites that fly out of a boss or a chest, the banners shown with
// them, and the full screen BG1 effect played behind the banners.

#define REWARD_COUNT          5
#define REWARD_PIECE_COUNT    5
#define SPARKLE_COUNT         4

// Item types handled here (any other type gives a plain reward)
#define REWARD_GEAR_0         0
#define REWARD_GEAR_1         1
#define REWARD_CHIP_2         2
#define REWARD_CHIP_3         3
#define REWARD_CHIP_4         4
#define REWARD_CHIP_5         5
#define REWARD_ITEM_184       184
#define REWARD_ITEM_212       212
#define REWARD_ITEM_213       213

// Return values of the RewardScreen mode functions (else: the next mode)
#define REWARD_SCREEN_STAY    3
#define REWARD_SCREEN_END     4

// Sprites and scroll position of the HUD part handled by the previous file
struct HudGroup
{
    /* 0x00 */ u8 unk00[0x18];
    /* 0x18 */ struct MapOffset offset;
    /* 0x1C */ struct SpriteObj *sprites[6];
};

// Palette tint that pulses between 0 and 16
struct ScreenPulse
{
    /* 0x0 */ struct Room *room;
    /* 0x4 */ s8 level;
    /* 0x5 */ s8 step;
    /* 0x6 */ u8 count;
};

struct RewardPulse
{
    /* 0x0 */ s8 level;
    /* 0x1 */ s8 step;
    /* 0x2 */ u8 timer;
    /* 0x3 */ u8 done;
};

struct RewardPiece
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ u16 speedX;               // 8.8 fixed point
    /* 0x06 */ u16 speedY;
    /* 0x08 */ u16 fracX;
    /* 0x0A */ u16 fracY;
    /* 0x0C */ struct MapOffset savedPos;
    /* 0x10 */ u8 savedHidden:1;
    /* 0x11 */ u8 timer;
}; // size 0x14

// Sprites of the banner shown while a reward is collected
struct RewardBanner
{
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 letterCount;
    /* 0x02 */ u8 timer;
    /* 0x04 */ s16 letterY[4];
    /* 0x0C */ s32 letterSpeed[4];
    /* 0x1C */ u8 unk1C[8];
    /* 0x24 */ struct SpriteObj *letters[4];
    /* 0x34 */ u8 unk34[4];
    /* 0x38 */ struct SpriteObj *icon;
    /* 0x3C */ u8 letterMatrix[4];
    /* 0x40 */ u8 unk40;
    /* 0x41 */ u8 iconMatrix;
    /* 0x42 */ u8 shakeTimer;
    /* 0x43 */ u8 bounceStep[4];
    /* 0x47 */ u8 bounceTimer[4];
}; // size 0x4C

// Full screen effect on BG1
struct RewardScreen
{
    /* 0x000 */ struct Room *room;
    /* 0x004 */ struct Task *task;
    /* 0x008 */ u16 tilemap[32][32];
    /* 0x808 */ u8 mode;                 // index into gRewardScreenFuncs
    /* 0x809 */ u8 step;
    /* 0x80A */ u16 timer;
    /* 0x80C */ u16 x;                   // 8.8 fixed point
    /* 0x80E */ u16 y;
    /* 0x810 */ u32 unk810;
    /* 0x814 */ u32 scroll;              // 24.8 fixed point
    /* 0x818 */ u16 speed;
    /* 0x81A */ u8 wrapped;
    /* 0x81B */ u8 wrapCount;
    /* 0x81C */ u8 paletteStep;
    /* 0x81D */ s8 paletteTimer;
    /* 0x81E */ u8 closing:1;
                u8 fading:1;
                u8 finished:1;
    /* 0x820 */ u8 *outState;
    /* 0x824 */ u8 openTimer;
    /* 0x825 */ u8 openState;
    /* 0x826 */ u8 standalone;
}; // size 0x828

struct Reward
{
    /* 0x00 */ struct Room *room;
    /* 0x04 */ struct Task *task;
    /* 0x08 */ struct RewardBanner *banner;
    /* 0x0C */ struct SpriteObj *sprite;
    /* 0x10 */ struct MapOffset pos;
    /* 0x14 */ struct MapOffset target;
    /* 0x18 */ u16 type;
    /* 0x1A */ u8 state;
    /* 0x1B */ u8 pieceCount;
    /* 0x1C */ u8 timer;
    /* 0x20 */ struct RewardPiece pieces[REWARD_PIECE_COUNT];
    /* 0x84 */ u8 unk84[0x48];
    /* 0xCC */ struct RewardPulse pulse;
    /* 0xD0 */ struct SpriteAnimState savedAnim;
    /* 0xD8 */ u8 unkD8[4];
    /* 0xDC */ struct RewardScreen *screen;
    /* 0xE0 */ s8 unkE0;
}; // size 0xE4

struct RewardManager
{
    /* 0x000 */ struct Reward rewards[REWARD_COUNT];
    /* 0x474 */ u8 next;
};

// Trail of small sprites left by the rising item
struct SparkleTrail
{
    /* 0x00 */ struct SpriteObj *sprites[SPARKLE_COUNT];
    /* 0x10 */ u8 timers[SPARKLE_COUNT];
    /* 0x14 */ u8 delay;
    /* 0x15 */ u8 next;
    /* 0x16 */ u8 savedHidden;
    /* 0x18 */ struct MapOffset savedPos[SPARKLE_COUNT];
    /* 0x28 */ struct SpriteAnimState savedAnims[SPARKLE_COUNT];
}; // size 0x48

struct RisingItem
{
    /* 0x00 */ struct Room *room;
    /* 0x04 */ struct Task *task;
    /* 0x08 */ struct SpriteObj *sprite;
    /* 0x0C */ struct MapOffset pos;
    /* 0x10 */ u16 timer;
    /* 0x12 */ u16 type;
    /* 0x14 */ u8 state;
    /* 0x18 */ struct SparkleTrail trail;
}; // size 0x60

typedef u32 (*RewardScreenFunc)(struct RewardScreen *screen);

extern struct HudGroup *gUnk_0203587C;                      // 0x0203587C
extern u8 gUnk_02035880;                                    // 0x02035880 (reward sequence running)
extern struct RewardManager *gRewards;                      // 0x030012A0
extern struct RisingItem *gRisingItem;                      // 0x030012A4

extern const void *const gUnk_08233F68[];                   // 0x08233F68 (tiles by item type)
extern const u16 gUnk_0823494C[];                           // 0x0823494C
extern const struct SpriteTemplate gUnk_08237800;           // 0x08237800
extern const struct AnimCmd gUnk_08237804[];                // 0x08237804
extern const struct AffineAnimCmd gUnk_08237810[];          // 0x08237810
extern const u8 gUnk_08237838[];                            // 0x08237838
extern const u8 gUnk_08237938[];                            // 0x08237938
extern const u8 gUnk_08237B38[];                            // 0x08237B38
extern const u8 gUnk_08237CB8[];                            // 0x08237CB8
extern const u8 gUnk_08237E38[];                            // 0x08237E38
extern const u8 gUnk_08237F38[];                            // 0x08237F38
extern const u16 gUnk_08238138[];                           // 0x08238138
extern const u8 gUnk_08238158[];                            // 0x08238158
extern const u16 gUnk_08238358[];                           // 0x08238358
extern const u8 gUnk_08238378[];                            // 0x08238378
extern const u8 gUnk_08238B78[];                            // 0x08238B78
extern const u16 gUnk_0823A7D8[];                           // 0x0823A7D8
extern const u16 gUnk_0823A7F8[];                           // 0x0823A7F8
extern const u16 gUnk_0823A818[][32];                       // 0x0823A818
extern const u16 gUnk_0823B018[][32];                       // 0x0823B018
extern const u16 gUnk_0823C018[];                           // 0x0823C018
extern const struct AffineAnimCmd gUnk_0823E018[];          // 0x0823E018
extern const struct AffineAnimCmd gUnk_0823E058[];          // 0x0823E058
extern const struct AffineAnimCmd gUnk_0823E068[];          // 0x0823E068
extern const struct AffineAnimCmd gUnk_0823E0C8[];          // 0x0823E0C8
extern const struct AffineAnimCmd gUnk_0823E108[];          // 0x0823E108
extern const struct AffineAnimCmd gUnk_0823E148[];          // 0x0823E148
extern const struct AffineAnimCmd gUnk_0823E158[];          // 0x0823E158
extern const struct AffineAnimCmd gUnk_0823E198[];          // 0x0823E198
extern const struct MapOffset gUnk_0823E1A8[][4];             // 0x0823E1A8 (4 letter positions per banner)
extern const s8 gUnk_0823E1C8[3][6];                        // 0x0823E1C8 (letter bounce heights)
extern const u8 gUnk_0823E1DC[];                            // 0x0823E1DC (letter bounce delays)
extern const RewardScreenFunc gRewardScreenFuncs[];         // 0x0823E1E4
extern const u8 gUnk_0823EFE4[];                            // 0x0823EFE4
extern const u8 gUnk_0823F2E4[];                            // 0x0823F2E4
extern const u8 gUnk_0823F5E4[];                            // 0x0823F5E4
extern const u8 gUnk_0823FD64[];                            // 0x0823FD64
extern const struct AnimCmd *const gUnk_0824058C[];         // 0x0824058C
extern const struct AnimCmd *const gUnk_08240654[];         // 0x08240654
extern const u8 gUnk_0841827C[];                            // 0x0841827C
extern const u8 gUnk_08485930[];                            // 0x08485930 (entity template)
extern const u8 gUnk_084890F0[];                            // 0x084890F0

// Functions
void Sub_0801E004(u32 hidden);
void Sub_0801E018(const struct MapOffset *offset);
void Sub_0801E054(struct Task *task, void *arg);
bool32 Sub_0801E0F8(u32 stop);
void Sub_0801E12C(void);
void Sub_0801E144(void);
void Sub_0801E1B0(void);
void Sub_0801E250(void);
s32 Sub_0801E2FC(struct RewardManager *manager);
void Sub_0801E340(struct Room *room, const struct MapOffset *pos, s32 type);
void Sub_0801E40C(struct Task *task, struct Reward *reward);
void Sub_0801E584(struct Task *task, void *arg);
void Sub_0801E818(struct Reward *reward, s32 index);
bool32 Sub_0801E8F4(struct Reward *reward, s32 index);
bool32 Sub_0801EA24(struct Reward *reward);
void Sub_0801EA50(struct Reward *reward);
struct SpriteObj *Sub_0801EA98(struct Reward *reward, s32 index, s32 x, s32 y);
void Sub_0801EB74(struct RewardPiece *piece);
void Sub_0801EB84(struct SpriteObj *owner, struct SparkleTrail *trail);
void Sub_0801EBF8(struct SparkleTrail *trail);
void Sub_0801EC48(struct SparkleTrail *trail);
void Sub_0801EC90(struct SparkleTrail *trail);
void Sub_0801ECD4(struct SparkleTrail *trail, const struct MapOffset *pos);
void Sub_0801ED0C(struct SparkleTrail *trail, s32 index, const struct MapOffset *pos);
void Sub_0801ED30(struct SparkleTrail *trail);
bool32 Sub_0801ED48(struct SparkleTrail *trail);
void Sub_0801ED70(s32 type, struct RewardPulse *pulse);
void Sub_0801EE1C(void);
void Sub_0801EE34(void);
void Sub_0801EE60(struct Room *room, const struct MapOffset *pos, s32 type);
void Sub_0801EEC0(struct Task *task, struct RisingItem *item);
void Sub_0801EF14(struct RisingItem *item);
bool32 Sub_0801EF54(struct RisingItem *item);
bool32 Sub_0801EFB0(struct RisingItem *item);
void Sub_0801EFF4(struct RisingItem *item);
struct SpriteObj *Sub_0801F030(s32 type, s16 x, s16 y);
void Sub_0801F0C8(struct SpriteObj *sprite);
void Sub_0801F0E4(struct SpriteObj *sprite, s32 type, bool32 applyOnly);
struct RewardBanner *Sub_0801F178(struct Room *room);
bool32 Sub_0801F3CC(struct Reward *reward, struct RewardScreen *screen);
struct RewardBanner *Sub_0801F734(struct Room *room);
bool32 Sub_0801F82C(struct Reward *reward, struct RewardScreen *screen);
struct RewardBanner *Sub_0801F95C(struct Room *room);
bool32 Sub_0801FA54(struct Reward *reward, struct RewardScreen *screen);
void Sub_0801FB84(struct RewardScreen *screen);
void Sub_0801FBA4(struct RewardScreen *screen);
void Sub_0801FBC0(struct RewardScreen *screen);
bool32 Sub_0801FBD4(struct RewardScreen *screen);
void Sub_0801FBF4(struct Room *room, u8 *outState);
void Sub_0801FCD8(struct Task *task, struct RewardScreen *screen);
void Sub_0801FD80(struct Task *task, struct RewardScreen *screen);
u32 Sub_0801FDC8(struct RewardScreen *screen);
u32 Sub_08020108(struct RewardScreen *screen);
u32 Sub_08020338(struct RewardScreen *screen);
bool32 Sub_08020520(void);
void Sub_0802053C(struct Room *room, s32 bg, s32 palette, u16 *tilemap);
void Sub_080206A0(s32 palette, u8 *timer, u8 *step);

#endif // GUARD_ENGINE_1E004_H
