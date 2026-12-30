#ifndef GUARD_ENGINE_12000_H
#define GUARD_ENGINE_12000_H

#include "global.h"
#include "map_layer.h"

// Placed room objects (lookup, hit points, palettes), rectangle / line
// geometry and block position helpers.

#define OBJECT_NONE            0xFF     // object index
#define OBJECT_TYPE_NONE       0xFFFF   // ends an object list
#define OBJECT_TYPE_COUNT      272
#define OBJECT_PALETTE_COUNT   8
#define OBJECT_PALETTE_FREE    0xFF
#define OBJECT_SEARCH_END      0x80000000
#define OBJECT_SEARCH_MASK     0x0FFFFFFF

// 16.16 fixed point
#define PIXEL_FIXED            0x10000
#define BLOCK_FIXED            0x100000

// What is at a pixel, see Sub_08014E20
#define GROUND_NONE            0
#define GROUND_SOLID           1
#define GROUND_SLOPE_DOWN      2
#define GROUND_SLOPE_UP        3
#define GROUND_PLATFORM        4        // only solid from above

#define BLOCK_OUTSIDE          196      // block id reported outside of a layer

#define OUTSIDE_LIMITS(layer, x, y) \
    ((x) < (layer)->limits.left || (x) >= (layer)->limits.right || (y) < (layer)->limits.top || (y) >= (layer)->limits.bottom)
#define OUTSIDE_MAP(layer, x, y) \
    ((x) < 0 || (x) >= (layer)->width || (y) < 0 || (y) >= (layer)->height)

#define MIN(a, b)  ((a) < (b) ? (a) : (b))
#define MAX(a, b)  ((a) > (b) ? (a) : (b))

struct RoomObject
{
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ u16 type;
    /* 0x6 */ u16 param;
};

// Copy of a RoomObject together with its index in the room
struct RoomObjectInfo
{
    /* 0x0 */ u16 param;
    /* 0x2 */ s16 x;
    /* 0x4 */ s16 y;
    /* 0x6 */ u16 type;
    /* 0x8 */ u8 index;
    /* 0xA */ u16 unkA;
};

struct RoomObjectTable
{
    /* 0x00 */ const struct RoomObject *objects;
    /* 0x04 */ const struct RoomObject *extraObjects;   // indices continue after the first list
    /* 0x08 */ const struct RoomItem *items;
    /* 0x0C */ u32 unk0C[6];
};

struct ObjectType
{
    /* 0x0 */ s16 hitPoints;
    /* 0x2 */ u8 unk2[3];
    /* 0x5 */ u8 unk5[3];
    /* 0x8 */ u8 unk8;
    /* 0x9 */ u8 paletteId;
    /* 0xA */ u8 unkA_0:1;
};

// Argument of Sub_080123C8
#ifndef GUARD_STRUCT_OBJECT_PARAM_MATCH
#define GUARD_STRUCT_OBJECT_PARAM_MATCH
struct ObjectParamMatch
{
    /* 0x0 */ u16 value;
    /* 0x2 */ u8 part;          // 1: high byte of the parameter, 2: low byte, else all of it
};
#endif

struct RoomItem
{
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
    /* 0x4 */ u16 destMap;
    /* 0x6 */ u16 destId;
    /* 0x8 */ u8 unk8;
    /* 0xA */ u16 id;           // 0xFFFF ends the list
    /* 0xC */ u32 unkC;
};

struct Room
{
    /* 0x00 */ u8 unk00[0x10];
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 id;
    /* 0x14 */ u8 unk14[0x20];
    /* 0x34 */ struct MapLayer *layer;
};

// 16.16 position or speed
struct FixedPoint
{
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
};

struct Unk08228254
{
    /* 0x0 */ const void *unk0;
    /* 0x4 */ u8 unk4;
    /* 0x5 */ u8 unk5;
    /* 0x6 */ u8 unk6;
    /* 0x7 */ u8 unk7;
    /* 0x8 */ u8 unk8_0:4;
              u8 unk8_4:4;
    /* 0x9 */ u8 unk9_0:4;
              u8 unk9_4:4;
};

struct ProbeLine
{
    /* 0x0 */ s16 x0;
    /* 0x2 */ s16 y0;
    /* 0x4 */ s16 x1;
    /* 0x6 */ s16 y1;
};

typedef void (*RoomObjectFunc)(struct Room *room, struct RoomObjectInfo *object, const struct MapRect *rect);
typedef bool32 (*ObjectFilterFunc)(const struct RoomObject *object, u32 index, const void *arg);
typedef bool32 (*SlopeSideFunc)(s16 x, s16 y, s16 offset);
typedef u32 (*SlopePushFunc)(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
typedef bool32 (*RectPushFunc)(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);

extern s32 gUnk_03001238;                                   // 0x03001238
extern struct RoomObjectInfo gUnk_020348BC[];               // 0x020348BC
extern u8 gRoomObjectCount;                                 // 0x02034A3C (length of the first object list)
extern s16 gRoomObjectHitPoints[];                          // 0x02034A3E
extern u8 gObjectPalettes[OBJECT_PALETTE_COUNT];            // 0x02034C3E
extern u32 gUnk_02034C48;                                   // 0x02034C48 (GROUND_* found by Sub_080159B4)

extern const struct BlockProperty gBlockProps[];            // 0x0810182C
extern const struct RoomObjectTable gRoomObjects[];         // 0x0821B314
extern const struct ObjectType gObjectTypes[];              // 0x08227320
extern const u16 gUnk_08227FE0[];                           // 0x08227FE0
extern const ObjectFilterFunc gObjectFilters[];             // 0x08228028
extern const u8 gUnk_08228034[];                            // 0x08228034
extern const RectPushFunc gRectPushFuncs[];                 // 0x0822803C
extern const SlopePushFunc gUnk_0822805C[];                 // 0x0822805C (by slope)
extern const SlopePushFunc gUnk_08228074[];                 // 0x08228074 (by direction)
extern const SlopePushFunc gUnk_08228094[];                 // 0x08228094 (by direction)
extern const s32 gSlopeHeights0[16];                        // 0x082280B4
extern const s32 gSlopeHeights1[16];                        // 0x082280F4
extern const s32 gSlopeHeights2[16];                        // 0x08228134
extern const s32 gSlopeHeights3[16];                        // 0x08228174
extern const s32 gSlopeHeights4[16];                        // 0x082281B4
extern const s32 gSlopeHeights5[16];                        // 0x082281F4
extern const u16 gUnk_08228234[16];                         // 0x08228234 (palette)
extern const struct Unk08228254 gUnk_08228254[];            // 0x08228254
extern const u8 gUnk_0822829C[][2];                         // 0x0822829C

// Functions
void Sub_08012008(struct Room *room, const struct MapRect *rect, const struct MapRect *area, u16 d, RoomObjectFunc func);
void Sub_08012058(struct Room *room, const struct MapRect *rect, const struct MapRect *area, u16 d, RoomObjectFunc func);
bool32 Sub_080120A8(const struct RoomItem *items, u16 id, const struct MapRect *rect, struct RoomItem *out, s32 *pos);
bool32 Sub_0801211C(const struct RoomItem *items, const struct MapRect *rect, struct RoomItem *out, s32 *pos);
bool32 Sub_08012194(const struct RoomItem *items, u8 b, struct RoomItem *out);
u8 Sub_080121D0(u16 roomId, u16 type, const void *arg, u32 filter);
u32 Sub_080121F8(u16 roomId, u16 type, s32 *pos, const void *arg, u32 filter);
u32 Sub_08012310(struct Room *room, u32 type, s32 *pos, u32 value, u32 part);
u32 Sub_08012368(struct Room *room, u32 type, s32 *pos, const struct MapRect *rect);
u32 Sub_0801239C(struct Room *room, u32 type, s32 *pos);
bool32 Sub_080123C8(const struct RoomObject *object, u32 index, const struct ObjectParamMatch *match);
bool32 Sub_080123F0(const struct RoomObject *object, u32 index, const struct MapRect *rect);
bool32 Sub_08012424(const struct RoomObject *object, u32 index, const void *arg);
u32 Sub_0801243C(u32 roomId, u32 type, s32 *pos, u32 extra);
u32 Sub_080124B0(struct Room *room, u32 type, u32 *pos);
u32 Sub_08012510(struct Room *room, u32 type, u32 *pos, const struct MapRect *rect);
void Sub_08012568(u8 index, s16 hitPoints);
s16 Sub_08012588(u8 index);
s16 Sub_080125AC(u8 index, s16 delta);
s16 Sub_080125DC(u16 roomId, u8 index);
void Sub_080125FC(u16 roomId);
s16 Sub_08012688(u16 type);
u8 Sub_080126B4(u16 type);
u8 Sub_080126E0(struct Room *room, u8 index);
u16 Sub_080126FC(u16 roomId, u8 index);
void Sub_08012710(struct Room *room, u8 index, struct RoomObjectInfo *out);
const struct RoomObject *Sub_0801273C(u32 roomId, u8 index);
void Sub_08012784(u16 roomId);
u32 Sub_08012810(u32 paletteId);
bool32 Sub_08012884(u32 paletteId);
u32 Sub_080128B0(u16 type);
u32 Sub_080128C8(u32 paletteId);
u32 Sub_08012904(u16 type);
void Sub_0801291C(void);
bool32 Sub_0801293C(u16 type);
u32 Sub_0801295C(s32 type, s32 i);
u32 Sub_0801298C(s32 type, s32 i);
u32 Sub_080129BC(struct Room *room, u32 index);
bool32 Sub_08012A00(s32 type);
u32 Sub_08012A30(s32 type);
const struct ObjectType *Sub_08012A58(s32 type);
bool32 Sub_08012A80(struct Room *room, struct MapRect *out, u32 value);
void Sub_08012B10(struct Room *room);
void Sub_08012B84(struct MapRect *rect, s16 left, s16 top, s16 right, s16 bottom);
void Sub_08012B98(struct ProbeLine *line, s16 x0, s16 y0, s16 x1, s16 y1);
void Sub_08012BAC(struct MapOffset *point, s16 x, s16 y);
void Sub_08012BB4(struct ProbeLine *line, s16 x, s16 y, s16 dx, s16 dy);
void Sub_08012BE4(struct MapRect *rect, s16 dx, s16 dy);
void Sub_08012C08(struct MapRect *out, const struct MapOffset *center, s16 width, s16 height);
void Sub_08012C50(struct MapRect *out, const struct MapRect *rect, s16 dx, s16 dy);
s32 Sub_08012C98(s16 dx, s16 dy);
u32 Sub_08012CF8(u32 direction);
bool32 Sub_08012D04(const struct MapRect *rect, s16 x, s16 y);
bool32 Sub_08012D40(const struct MapRect *rect, const struct MapOffset *point);
bool32 Sub_08012D78(const struct MapRect *a, const struct MapRect *b);
bool32 Sub_08012DBC(const struct MapRect *rect, const struct ProbeLine *line);
bool32 Sub_08012FF4(const struct ProbeLine *a, const struct ProbeLine *b);
s32 Sub_08013050(const struct ProbeLine *line, const struct MapOffset *point);
s32 Sub_08013068(const struct ProbeLine *line, s16 x, s16 y);
bool32 Sub_080130AC(const struct MapRect *inner, const struct MapRect *outer, s16 *dx, s16 *dy);
bool32 Sub_08013148(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
bool32 Sub_08013158(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
bool32 Sub_08013168(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
bool32 Sub_08013178(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
bool32 Sub_08013188(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
bool32 Sub_080132A0(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
bool32 Sub_080133B8(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
bool32 Sub_080134D0(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
bool32 Sub_080135E8(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
s16 Sub_08013660(const struct MapRect *rect, s16 x);
s16 Sub_080136B8(const struct MapRect *rect, s16 x);
s16 Sub_08013718(const struct MapRect *rect, s16 y);
s16 Sub_08013774(const struct MapRect *rect, s16 y);
bool32 Sub_080137C8(const struct MapRect *rect, const struct MapOffset *points, s32 count);
bool32 Sub_08013834(const struct MapRect *rect, const struct MapOffset *points, s32 count);
bool32 Sub_080138A0(struct MapOffset *out, const struct ProbeLine *line, SlopeSideFunc isBelow, s16 offset);
bool32 Sub_08013A54(s16 x, s16 y, s16 offset);
bool32 Sub_08013A74(s16 x, s16 y, s16 offset);
bool32 Sub_08013A94(s16 x, s16 y, s16 offset);
bool32 Sub_08013ABC(s16 x, s16 y, s16 offset);
SlopeSideFunc Sub_08013AE4(const struct ProbeLine *line, s16 *offset);
bool32 Sub_08013BB4(struct MapOffset *out, const struct ProbeLine *line, const struct ProbeLine *slope);
u32 Sub_08013BDC(const struct ProbeLine *slope, s16 x, s16 y, s16 *dx, s16 *dy);
u32 Sub_08013C48(s32 slope, const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
bool32 Sub_08013CA0(const struct MapRect *rect, s16 dx, s16 dy, const struct ProbeLine *line);
bool32 Sub_08013D2C(const struct MapRect *rect, s16 dx, s16 dy, const struct ProbeLine *line);
bool32 Sub_08013DB4(const struct MapRect *rect, s16 dx, s16 dy, const struct ProbeLine *line);
bool32 Sub_08013E40(const struct MapRect *rect, s16 dx, s16 dy, const struct ProbeLine *line);
u32 Sub_08013ECC(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_08013F68(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_08013FA4(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_0801403C(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_080141CC(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_080141FC(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_0801424C(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_0801427C(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_080142CC(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_08014314(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_080143B0(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_08014448(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_080145D8(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_08014624(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_08014660(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_08014690(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_080146C0(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_08014710(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_08014750(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_08014784(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_080147B4(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_080147E4(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
bool32 Sub_08014818(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy);
u32 Sub_080148A8(struct Room *room, const struct MapRect *rect, s16 *dx, s16 *dy);
u32 Sub_080149A8(struct Room *room, const struct MapRect *rect, s16 *dx, s16 *dy);
u32 Sub_08014AF8(struct Room *room, const struct MapRect *rect, s16 *dx, s16 *dy);
u32 Sub_08014C78(struct Room *room, s16 x, s16 y, s16 *dx, s16 *dy);
s32 Sub_08014CB4(struct Room *room, s16 x, s16 y);
s32 Sub_08014D60(struct Room *room, s16 x, s16 y);
u32 Sub_08014DC0(struct Room *room, s16 x, s16 y);
u32 Sub_08014E20(struct Room *room, s16 x, s16 y);
s16 Sub_08014E7C(struct Room *room, s16 x, s16 y);
s16 Sub_08015010(struct Room *room, u16 x, u16 y);
s32 Sub_08015030(s32 x, s32 speed);
s32 Sub_0801506C(s32 x, s32 speed);
void Sub_080150B0(struct MapRect *out, const struct MapRect *rect);
u32 Sub_080150F4(struct Room *room, const struct MapRect *rect, s16 *dx, s16 *dy);
u32 Sub_08015118(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel, s32 dir, s32 dist);
u32 Sub_080151B0(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel, s32 dir, s32 dist);
u32 Sub_08015240(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel, s32 dir, s32 dist);
u32 Sub_08015278(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel, u32 slope);
u32 Sub_0801535C(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel);
u32 Sub_0801541C(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel);
u32 Sub_080154F4(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel);
u32 Sub_08015694(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel);
u32 Sub_080156E8(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel);
u32 Sub_0801573C(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel);
u32 Sub_08015898(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel);
u32 Sub_080159B4(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel);
void Sub_08015A08(void);
u8 Sub_08015A18(u8 index, u8 field);
u8 Sub_08015B00(u8 index, u8 field);
void Sub_08015B18(s32 slot);
u8 Sub_08015B30(struct MapLayer *layer, u8 kind, s16 x, s16 y);
u8 Sub_08015BEC(struct MapLayer *layer, s16 x, s16 y);
u8 Sub_08015C38(struct MapLayer *layer, s16 x, s16 y);
u8 Sub_08015C7C(struct MapLayer *layer, s16 x, s16 y);
u8 Sub_08015CCC(struct MapLayer *layer, s16 x, s16 y);
bool32 Sub_08015D14(u32 blockId);
s32 Sub_08015D54(struct MapLayer *layer, u32 position);
bool32 Sub_08015D88(struct MapLayer *layer, const struct MapRect *rect);
s16 Sub_08015EB8(struct MapLayer *layer, u8 vertical);
u16 Sub_08015ED0(struct Room *room);
u16 Sub_08015EDC(struct MapLayer *layer, s16 x, s16 y);
void Sub_08015F18(struct MapLayer *layer, u16 position, struct MapOffset *out);
u16 Sub_08015F48(struct MapLayer *layer, s32 blockX, s32 blockY);
s32 Sub_08015F5C(s16 x);
s32 Sub_08015F70(s16 y);
u16 Sub_08015F84(struct MapLayer *layer);
u16 Sub_08015F8C(struct MapLayer *layer);
void Sub_08015F94(struct MapLayer *layer, u16 position, struct MapOffset *out);
bool32 Sub_08015FC8(struct MapLayer *layer, s16 x, s16 y);

#endif // GUARD_ENGINE_12000_H
