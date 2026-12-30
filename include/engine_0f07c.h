#ifndef GUARD_ENGINE_0F07C_H
#define GUARD_ENGINE_0F07C_H

#include "global.h"
#include "irq_dma.h"
#include "map_layer.h"

// Block collisions, line probes, screen shake and the player object's
// lifecycle / camera follow.

#define BLOCK_NONE            0xFFFF
#define BLOCK_COUNT_VISITED   20

// Which quarter of a 32x32 object a 16x16 block is (0: not breakable, 1: single block)
#define BLOCK_PART_TOP_LEFT      2
#define BLOCK_PART_TOP_RIGHT     3
#define BLOCK_PART_BOTTOM_LEFT   4
#define BLOCK_PART_BOTTOM_RIGHT  5

#define DPAD_RIGHT  0x10
#define DPAD_LEFT   0x20
#define DPAD_UP     0x40
#define DPAD_DOWN   0x80

struct Player;

struct Room
{
    /* 0x00 */ u8 unk00[0x11];
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 id;
    /* 0x13 */ u8 unk13[3];
    /* 0x16 */ s16 x;                   // scroll position
    /* 0x18 */ s16 y;
    /* 0x1A */ u8 unk1A[0x1A];
    /* 0x34 */ struct MapLayer *layer;
    /* 0x38 */ u8 unk38[0xC];
    /* 0x44 */ struct Player *player;
    /* 0x48 */ struct MapRect cameraRect;  // all zero when the camera is free
};

// Axis-aligned or diagonal probe line, in pixels
struct ProbeLine
{
    /* 0x0 */ s16 x0;
    /* 0x2 */ s16 y0;
    /* 0x4 */ s16 x1;
    /* 0x6 */ s16 y1;
};

struct PlayerInput
{
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ u16 held;
    /* 0x6 */ u16 pressed;
};

typedef const struct PlayerInput *(*PlayerInputFunc)(struct Room *room);
typedef void (*PlayerFunc)(struct Player *player);

struct Player
{
    /* 0x000 */ u16 keysPressed;
    /* 0x002 */ u16 keysHeld;
    /* 0x004 */ s32 direction;          // 0-7, -1 when no direction is held
    /* 0x008 */ s32 directionX;
    /* 0x00C */ s32 directionY;
    /* 0x010 */ u32 events;
    /* 0x014 */ u32 unk014;
    /* 0x018 */ u32 unk018;
    /* 0x01C */ u32 muted;
    /* 0x020 */ u32 cameraMode;
    /* 0x024 */ s32 unk024;
    /* 0x028 */ struct MapRect unk028;
    /* 0x030 */ struct Room *room;
    /* 0x034 */ struct Task *mainTask;
    /* 0x038 */ struct Task *inputTask;
    /* 0x03C */ u32 flags;
    /* 0x040 */ u32 unk040;
    /* 0x044 */ u8 unk044[8];
    /* 0x04C */ u32 unk04C;
    /* 0x050 */ u32 unk050;
    /* 0x054 */ u32 unk054;
    /* 0x058 */ u32 unk058;
    /* 0x05C */ u32 unk05C;
    /* 0x060 */ u32 unk060;
    /* 0x064 */ u8 unk064[0x14];
    /* 0x078 */ u32 unk078;
    /* 0x07C */ u8 unk07C[0xC0];
    /* 0x13C */ struct MapOffset prevPos;
    /* 0x140 */ struct MapOffset pos;
    /* 0x144 */ struct MapOffset unk144;
    /* 0x148 */ u8 unk148[4];
    /* 0x14C */ struct MapOffset cameraSpeed;
    /* 0x150 */ struct MapOffset cameraPan;
    /* 0x154 */ u8 unk154[4];
    /* 0x158 */ struct MapRect unk158;
    /* 0x160 */ u8 unk160[0x10];
    /* 0x170 */ u32 unk170;
    /* 0x174 */ u32 unk174;
    /* 0x178 */ u8 unk178[0x134];
    /* 0x2AC */ struct SpriteObj *spriteA;
    /* 0x2B0 */ struct SpriteObj *spriteB;
    /* 0x2B4 */ struct SpriteObj *spriteC;
    /* 0x2B8 */ u8 unk2B8[0x15C];
    /* 0x414 */ u32 unk414;
    /* 0x418 */ u8 unk418[0xDC];
    /* 0x4F4 */ PlayerInputFunc getInput;
};

struct RoomBlockProperty
{
    /* 0x0 */ u32 solid:1;
              u32 part:3;               // BLOCK_PART_*
              u32 tile:16;
              u32 stopsProbe:1;
              u32 unk2_5:11;
    /* 0x4 */ u32 flags;
};

struct RoomLayerConfig
{
    /* 0x00 */ u32 bgCount:3;
               u32 mode:3;
               u32 mainSlot:3;
               u32 linkedSlot:3;
               u32 backSlot:3;
               u32 textSlot:3;
    /* 0x04 */ struct BgTemplate bgs[4];
};

// Scroll speed of the parallax background, relative to the map or automatic
struct ParallaxConfig
{
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ u8 autoAxes:2;            // bit 0: x, bit 1: y
              u8 priority:2;
};

struct KeyOverride
{
    /* 0x0 */ u8 active;
    /* 0x2 */ u16 value;
};

struct ScreenShake
{
    u32 vertical:1;
    u32 negative:1;
    u32 amplitude:4;
    u32 timer:4;
    u32 period:4;
    u32 cycles:16;
};

extern struct KeyOverride gUnk_02034758;                    // 0x02034758
extern struct ScreenShake gScreenShake;                     // 0x0203476C
extern struct MapOffset gParallaxFactor;                    // 0x02034778
extern struct Player gPlayer;                               // 0x03000D40

extern const struct RoomBlockProperty gRoomBlockProperties[]; // 0x0810182C
extern const struct RoomLayerConfig *const gRoomLayerConfigs[]; // 0x08221DE4
extern const struct PlayerInput gUnk_082272F0;              // 0x082272F0
extern const struct MapOffset gCameraTargets[];             // 0x082272FC
extern const PlayerFunc gCameraFuncs[];                     // 0x08227308

void Sub_0800F07C(struct Room *room);
void Sub_0800F0BC(struct Room *room, u32 position);
void Sub_0800F16C(struct Room *room, u32 position);
void Sub_0800F1CC(struct Room *room, u32 position);
s32 Sub_0800F27C(struct Room *room, s16 x, s16 y, u8 damage, u16 *outPosition);
bool32 Sub_0800F470(struct Room *room, const struct MapRect *rect, u32 damage, u32 breakSpecial);
void Sub_0800F684(struct Room *room);
void Sub_0800F770(s16 x, s16 y);
void Sub_0800F77C(struct MapRect *out, s16 x, s16 y);
void Sub_0800F7AC(struct MapOffset *out, s16 x, s16 y);
s16 Sub_0800F810(s16 x);
s16 Sub_0800F840(s16 y);
s32 Sub_0800F870(struct Room *room, s16 x, s16 y);
s32 Sub_0800F8C0(struct Room *room, s16 x, s16 y);
u8 Sub_0800F908(struct Room *room, s16 x, s16 y);
u8 Sub_0800F920(struct Room *room, s16 x, s16 y);
u8 Sub_0800F938(struct Room *room, s16 x, s16 y);
void Sub_0800F950(struct Room *room, u16 tile);
void Sub_0800F96C(struct Room *room, struct MapRect *out);
void Sub_0800F9A8(struct Room *room, const struct MapOffset *pos, struct MapOffset *out);
void Sub_0800F9D4(struct Room *room, const struct MapOffset *pos, u32 block, u32 isLinked);
bool32 Sub_0800FA0C(struct Room *room, const struct MapOffset *pos);
void Sub_0800FA88(struct Room *room, const struct MapOffset *pos, u32 blockId);
void Sub_0800FAA8(struct Room *room, const struct MapRect *rect, u32 blockId);
void Sub_0800FBA0(struct Room *room, u16 position, struct MapOffset *out);
void Sub_0800FBB0(struct Room *room, const struct MapOffset *pos, u32 blockId);
bool32 Sub_0800FC14(struct Room *room, s16 x, s16 y);
s32 Sub_0800FC5C(struct Room *room, s32 slot);
void Sub_0800FCB4(struct Room *room);
void Sub_0800FCC0(struct Room *room);
void Sub_0800FCCC(struct Room *room);
void Sub_0800FCD8(struct Room *room, struct MapRect *out);
void Sub_0800FCE4(struct Room *room, struct MapRect *out);
void Sub_0800FCF0(struct Room *room, struct MapRect *out);
void Sub_0800FCFC(struct Room *room, struct MapRect *out);
void Sub_0800FD08(struct Room *room, const struct MapRect *rect);
void Sub_0800FD14(struct Room *room, const struct MapRect *rect);
void Sub_0800FD20(struct Room *room, const struct MapRect *rect);
void Sub_0800FD2C(struct Room *room, const struct MapRect *rect);
void Sub_0800FDC0(struct Room *room, const struct MapRect *rect);
bool32 Sub_0800FDCC(struct Room *room, const struct MapRect *rect);
bool32 Sub_0800FDD8(struct Room *room);
bool32 Sub_0800FDE4(struct Room *room);
bool32 Sub_0800FDF0(struct Room *room);
bool32 Sub_0800FDFC(struct Room *room, struct MapRect *out);
void Sub_0800FE28(struct Room *room, const struct MapRect *rect);
void Sub_0800FE34(struct Room *room);
s32 Sub_0800FE4C(struct Room *room, const struct MapOffset *pos, s16 *damage, u32 *isLava);
s32 Sub_0800FEEC(struct Room *room, s16 *damage);
void Sub_080102AC(struct ProbeLine *line);
bool32 Sub_08010338(struct Room *room, const struct ProbeLine *line, struct MapRect *out);
bool32 Sub_08010344(struct Room *room, const struct ProbeLine *line);
bool32 Sub_08010354(struct Room *room, const struct ProbeLine *line, struct MapRect *out, u32 solidOnly);
bool32 Sub_08010640(struct Room *room, const struct ProbeLine *line, struct MapRect *out);
bool32 Sub_08010870(struct Room *room, const struct ProbeLine *line, struct MapRect *out);
u16 Sub_08010A44(void);
void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
bool32 Sub_08010B00(struct MapOffset *out);
bool32 Sub_08010B58(struct MapOffset *out);
bool32 Sub_08010BE0(void);
struct Player *Sub_08010C00(struct Room *room, s16 x, s16 y, s8 facing);
void Sub_08010C7C(struct Player *player, struct Room *room);
void Sub_08010C88(struct Player *player);
void Sub_08010CA4(struct Room *room);
void Sub_08010CD4(struct Player *player);
void Sub_08010CF4(struct Task *task, struct Player *player);
void Sub_08010D10(struct Player *player);
const struct PlayerInput *Sub_08010DC8(struct Room *room);
void Sub_08010DD0(struct Player *player);
void Sub_08010DE4(struct Player *player);
void Sub_08010DF8(struct Room *room, PlayerInputFunc func);
void Sub_08010E10(struct Room *room);
void Sub_08010E20(struct Room *room);
void Sub_08010E30(struct Task *task, struct Player *player);
void Sub_08010ED4(struct Room *room);
void Sub_08010F10(struct Player *player);
void Sub_08010F24(struct Player *player);
void Sub_08010F2C(struct Player *player);
void Sub_08010F84(struct Player *player);
void Sub_08010FB8(struct Player *player);
void Sub_08010FD0(struct Room *room);
void Sub_08011004(struct Room *room);
void Sub_08011050(struct Player *player);
void Sub_08011068(struct Player *player);
void Sub_0801106C(struct Player *player);
void Sub_080110E0(struct Player *player);
void Sub_08011208(struct Player *player);

#endif // GUARD_ENGINE_0F07C_H
