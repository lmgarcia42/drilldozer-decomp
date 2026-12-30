#ifndef GUARD_ENGINE_0C428_H
#define GUARD_ENGINE_0C428_H

#include "global.h"
#include "dma_heap.h"

// Room (map) loading steps, screen setup and rectangle-vs-block queries.

#define ROOM_LAYER_COUNT  4
#define ROOM_BG_NONE      7       // RoomBgConfig slot index of an absent layer

// Sign-magnitude 8.8 scroll speed
#define ROOM_SPEED_SIGN   0x8000

// Pixel rectangle
struct RoomRect
{
    /* 0x0 */ s16 top;
    /* 0x2 */ s16 bottom;
    /* 0x4 */ s16 left;
    /* 0x6 */ s16 right;
};

struct RoomPoint
{
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
};

struct RoomTileset
{
    /* 0x00 */ const void *blocks;
    /* 0x04 */ const void *altBlocks;
    /* 0x08 */ const void *tiles;
    /* 0x0C */ const void *extraTiles;
    /* 0x10 */ const void *palette;
    /* 0x14 */ const void *extraPalette;
    /* 0x18 */ u16 tileCount;
    /* 0x1A */ u16 extraTileCount;
    /* 0x1C */ u16 unk1C;
    /* 0x1E */ u8 paletteSlot:4;
};

struct RoomMapHeader
{
    /* 0x00 */ const void *blocks;
    /* 0x04 */ const void *linkedBlocks;
    /* 0x08 */ const u8 *attributes;
    /* 0x0C */ const struct RoomTileset *tileset;
    /* 0x10 */ s16 width;
    /* 0x12 */ s16 height;
    /* 0x14 */ s16 left;
    /* 0x16 */ s16 top;
    /* 0x18 */ s16 right;
    /* 0x1A */ s16 bottom;
};

struct RoomLayer
{
    /* 0x00 */ const struct RoomMapHeader *map;
    /* 0x04 */ struct RoomRect bounds;
    /* 0x0C */ struct RoomRect limits;
    /* 0x14 */ s16 x;
    /* 0x16 */ s16 y;
    /* 0x18 */ u8 unk18[0x24];
    /* 0x3C */ u8 bg:2;
               u8 wrap:1;
               u8 active:1;
    /* 0x40 */ struct RoomLayer *linked;
};

struct Room
{
    /* 0x000 */ u8 unk000[7];
    /* 0x007 */ u8 step;            // current step of the multi-frame loaders
    /* 0x008 */ u8 unk008[10];
    /* 0x012 */ u8 id;
    /* 0x013 */ u8 unk013[3];
    /* 0x016 */ s16 x;              // scroll position
    /* 0x018 */ s16 y;
    /* 0x01A */ s16 prevX;
    /* 0x01C */ s16 prevY;
    /* 0x01E */ u8 unk01E[0x16];
    /* 0x034 */ struct RoomLayer *layer;
    /* 0x038 */ u8 unk038[0x104];
    /* 0x13C */ struct RoomPoint warpPos;
    /* 0x140 */ u8 warpRoomId;
    /* 0x141 */ u8 warpId;
};

typedef void (*RoomFunc)(struct Room *room);
typedef bool32 (*RoomPollFunc)(struct Room *room);

struct RoomState
{
    /* 0x0 */ u8 unk0[8];
    /* 0x8 */ u8 mapIndex;
    /* 0xA */ u16 unkA;
    /* 0xC */ RoomPollFunc callback;    // polled until it returns TRUE
};

// Scroll step for the next frame
struct RoomScroll
{
    /* 0x0 */ u8 active;
    /* 0x2 */ s16 x;
    /* 0x4 */ s16 y;
};

struct RoomTableEntry
{
    /* 0x00 */ u8 unk00[0x18];
    /* 0x18 */ RoomFunc func;
    /* 0x1C */ u32 unk1C[2];
};

struct RoomBgConfig
{
    u32 bgCount:3;
    u32 mode:3;
    u32 mainSlot:3;
    u32 linkedSlot:3;
    u32 backSlot:3;     // parallax background
    u32 textSlot:3;
    struct BgTemplate bgs[4];
};

// Which slot / field Sub_0800D79C returns
#define ROOM_BG_MAIN          0
#define ROOM_BG_LINKED        1
#define ROOM_BG_TEXT          2
#define ROOM_BG_BACK          3

#define ROOM_BG_CHAR_BASE     0
#define ROOM_BG_MAP_BASE      1
#define ROOM_BG_NUMBER        2
#define ROOM_BG_PRIORITY      3

struct BlockProps
{
    /* 0x0 */ u8 unk0_0:1;
              u8 bigPart:3;     // BLOCK_PART_*
    /* 0x4 */ u32 flags;
};

// Which quarter of a 32x32 object a 16x16 block is
#define BLOCK_PART_TOP_LEFT      2
#define BLOCK_PART_TOP_RIGHT     3
#define BLOCK_PART_BOTTOM_LEFT   4
#define BLOCK_PART_BOTTOM_RIGHT  5

// Side Sub_0800DA20 starts scanning from
#define SCAN_FROM_BOTTOM  0
#define SCAN_FROM_TOP     1
#define SCAN_FROM_RIGHT   2
#define SCAN_FROM_LEFT    3

// State handed to the callbacks of Sub_0800CFF8
struct BlockScan
{
    /* 0x00 */ struct Room *room;
    /* 0x04 */ struct RoomRect *out;
    /* 0x08 */ s32 x;
    /* 0x0C */ s32 y;
    /* 0x10 */ u16 position;
    /* 0x12 */ u8 hitOutside;
};

struct UnkE470
{
    /* 0x0 */ u32 unk0[2];
    /* 0x8 */ u8 unk8;
    /* 0xC */ u32 unkC;
};

typedef bool32 (*BlockScanFunc)(struct BlockScan *scan);

extern struct RoomScroll gRoomScroll;                       // 0x02034740
extern struct RoomState gRoomState;                         // 0x02034748
extern struct RoomPoint gParallaxFactor;                    // 0x02034778
extern s8 gUnk_0203477C;                                    // 0x0203477C (parallax background scrolls with the room)
extern struct RoomTileset gRoomTileset;                     // 0x02034780
extern struct RoomMapHeader gRoomMapHeader;                 // 0x020347A0
extern struct RoomLayer gRoomLayers[ROOM_LAYER_COUNT];      // 0x020259D8

extern const struct BlockProps gBlockProps[];               // 0x0810182C
extern const struct RoomTableEntry gRoomTable[];            // 0x0821B314
extern const u16 gBgEnableBits[4];                          // 0x08221210
extern const struct RoomBgConfig *const gRoomBgConfigs[];   // 0x08221DE4
extern const u8 gUnk_082221C4[];
extern const u8 gUnk_082225EC[];
extern const u8 gUnk_08222A14[];
extern const u8 gUnk_08222B74[];
extern const u8 gUnk_08222CD4[];
extern const u8 gUnk_08222E34[];
extern const u8 gUnk_08222F94[];
extern const u8 gUnk_082230F4[];
extern const u8 gUnk_08224A5C[];
extern const u8 gUnk_08224BFC[];
extern const u8 gUnk_08227150[];

bool32 Sub_0800C428(struct Room *room);
void Sub_0800C558(struct Room *room);
void Sub_0800C578(struct Room *room, u32 keepLimits);
bool32 Sub_0800C6DC(struct Room *room);
void Sub_0800C744(struct Room *room);
void Sub_0800C784(struct Room *room);
bool32 Sub_0800C7C4(struct Room *room);
bool32 Sub_0800C7EC(struct Room *room, u32 keepPosition);
bool32 Sub_0800C9B4(struct Room *room, u8 *step);
void Sub_0800CAB8(void);
void Sub_0800CAC4(struct Room *room, u8 bg, u8 priority, const void *tiles, u16 size, u8 screenSize, u8 charBase, u8 mapBase);
void Sub_0800CB9C(struct Room *room, u8 bg);
void Sub_0800CC48(struct Room *room, s32 mode);
void Sub_0800CCA4(struct Room *room, u32 roomId, u32 warpId, struct RoomPoint *pos, RoomPollFunc callback);
void Sub_0800CD10(struct Room *room, RoomPollFunc callback);
bool32 Sub_0800CD4C(struct Room *room);
void Sub_0800CD68(struct Room *room);
void Sub_0800CDE4(struct Room *room, u32 variant);
u16 Sub_0800CF30(s16 speed);
void Sub_0800CF5C(struct Room *room, s16 speedX, s16 speedY);
u32 Sub_0800CFA0(struct Room *room, s16 x, s16 y);
bool32 Sub_0800CFC4(struct Room *room, const struct RoomPoint *pos);
bool32 Sub_0800CFF8(struct Room *room, const struct RoomRect *rect, u32 hitOutside, BlockScanFunc func, struct RoomRect *out);
bool32 Sub_0800D0E0(struct Room *room, s32 top, const struct RoomRect *rect);
bool32 Sub_0800D1EC(struct BlockScan *scan);
bool32 Sub_0800D20C(struct Room *room, const struct RoomRect *rect);
bool32 Sub_0800D268(struct BlockScan *scan);
bool32 Sub_0800D2F8(struct BlockScan *scan);
bool32 Sub_0800D390(struct Room *room, const struct RoomRect *rect, u32 hitOutside);
bool32 Sub_0800D3AC(struct Room *room, const struct RoomRect *rect, u32 hitOutside);
bool32 Sub_0800D3C8(struct Room *room, const struct RoomRect *rect, struct RoomRect *out);
bool32 Sub_0800D3E0(struct BlockScan *scan);
bool32 Sub_0800D408(struct Room *room, const struct RoomRect *rect);
bool32 Sub_0800D464(struct BlockScan *scan);
bool32 Sub_0800D4B8(struct Room *room, const struct RoomRect *rect);
bool32 Sub_0800D4D0(struct Room *room, struct RoomRect *rect);
bool32 Sub_0800D548(struct Room *room, const struct RoomRect *rect, u32 mode);
void Sub_0800D6B8(struct Room *room, const struct RoomPoint *pos, struct RoomRect *out);
s32 Sub_0800D79C(struct Room *room, u32 slot, u32 field);
u32 Sub_0800D814(struct Room *room, s16 x, s16 y);
bool32 Sub_0800D838(struct Room *room, s16 x, s16 y);
u32 Sub_0800D868(struct Room *room, u32 blockId);
u16 Sub_0800D87C(struct Room *room, s16 x, s16 y, u32 linked);
u32 Sub_0800D8C4(struct Room *room, u32 kind, const struct RoomRect *rect, struct RoomRect *out);
bool32 Sub_0800D8EC(struct Room *room, u32 blockId, const struct RoomRect *rect, struct RoomRect *out);
u32 Sub_0800DA20(struct Room *room, const struct RoomRect *rect, u32 flags, u8 direction, struct RoomRect *out);
void Sub_0800DDB4(struct Room *room, s16 x, s16 y, s16 *outX, s16 *outY);
bool32 Sub_0800DDD4(struct Room *room, const struct RoomRect *rect);
bool32 Sub_0800DE38(struct Room *room, const struct RoomRect *rect);
bool32 Sub_0800DEA8(struct Room *room, const struct RoomRect *rect);
bool32 Sub_0800DF20(struct Room *room, const struct RoomRect *rect);
u32 Sub_0800DF94(struct Room *room, s16 x, s16 y);
u32 Sub_0800DFC8(struct Room *room, s16 x, s16 y);
void Sub_0800E014(struct Room *room, struct RoomRect *out);
void Sub_0800E044(struct Room *room, struct RoomPoint *out);
void Sub_0800E05C(struct Room *room, const struct RoomRect *rect, struct RoomRect *out);
void Sub_0800E094(struct Room *room, const struct RoomPoint *point, struct RoomPoint *out);
void Sub_0800E0AC(struct Room *room, const struct RoomRect *rect, struct RoomRect *out);
bool32 Sub_0800E0D0(struct Room *room, s16 dx, s16 dy);
void Sub_0800E134(struct Room *room, s16 *x, s16 *y);
u32 Sub_0800E14C(struct Room *room, s16 *x);
u32 Sub_0800E15C(struct Room *room, s16 *y);
void Sub_0800E16C(void);
void Sub_0800E17C(s16 x, s16 y);
bool32 Sub_0800E18C(struct Room *room, s16 *x, s16 *y);
void Sub_0800E1CC(s16 *x, s16 *y);
void Sub_0800E1DC(struct Room *room);
void Sub_0800E278(struct Room *room, struct RoomPoint *out);
void Sub_0800E2A8(struct Room *room, const struct RoomPoint *pos);
void Sub_0800E2D0(struct Room *room);
void Sub_0800E384(struct Room *room, s16 x, s16 y);
void Sub_0800E404(s8 enabled);
void Sub_0800E410(s32 x, s32 y);
s32 Sub_0800E470(struct Room *room, u32 a);
s32 Sub_0800E4B4(struct Room *room, u32 a, const struct RoomRect *area);

#endif // GUARD_ENGINE_0C428_H
