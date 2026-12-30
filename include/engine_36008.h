#ifndef GUARD_ENGINE_36008_H
#define GUARD_ENGINE_36008_H

#include "global.h"

struct Task;
struct PlatformRider;

struct MapOffset
{
    /* 0x0 */ s16 x;
    /* 0x2 */ s16 y;
};

struct MapRect
{
    /* 0x0 */ s16 top;
    /* 0x2 */ s16 bottom;
    /* 0x4 */ s16 left;
    /* 0x6 */ s16 right;
};

union Fixed
{
    s32 raw;
    struct
    {
        u16 frac;
        s16 pixel;
    } h;
};

struct FixedVec
{
    /* 0x0 */ union Fixed x;
    /* 0x4 */ union Fixed y;
};

struct Room
{
    /* 0x00 */ u8 unk00[0x44];
    /* 0x44 */ struct Player *player;
    /* 0x48 */ u8 unk48[0xAC];
};

struct Player
{
    /* 0x000 */ u16 unk000;
    /* 0x002 */ u16 unk002;
    /* 0x004 */ s32 unk004;
    /* 0x008 */ s32 unk008;
    /* 0x00C */ s32 unk00C;
    /* 0x010 */ u8 unk010[0x4];
    /* 0x014 */ s32 unk014;
    /* 0x018 */ s32 unk018;
    /* 0x01C */ u8 unk01C[0x14];
    /* 0x030 */ struct Room *room;
    /* 0x034 */ u8 unk034[0x8];
    /* 0x03C */ u32 flags;
    /* 0x040 */ s32 state;
    /* 0x044 */ s32 prevState;
    /* 0x048 */ s32 step;
    /* 0x04C */ s32 facing;
    /* 0x050 */ u8 unk050[0x4];
    /* 0x054 */ s32 unk054;
    /* 0x058 */ u8 unk058[0x4];
    /* 0x05C */ s32 unk05C;
    /* 0x060 */ u8 unk060[0xC];
    /* 0x06C */ s32 unk06C;
    /* 0x070 */ s32 unk070;
    /* 0x074 */ u32 unk074;
    /* 0x078 */ u32 moveFlags;
    /* 0x07C */ u8 unk07C[0x4];
    /* 0x080 */ s32 unk080;
    /* 0x084 */ s32 unk084;
    /* 0x088 */ s32 unk088;
    /* 0x08C */ s32 unk08C;
    /* 0x090 */ s32 unk090;
    /* 0x094 */ s32 unk094;
    /* 0x098 */ s32 unk098;
    /* 0x09C */ s32 unk09C;
    /* 0x0A0 */ s32 unk0A0;
    /* 0x0A4 */ s32 unk0A4;
    /* 0x0A8 */ u8 unk0A8[0x4];
    /* 0x0AC */ u32 unk0AC;
    /* 0x0B0 */ u8 unk0B0[0x8];
    /* 0x0B8 */ u32 unk0B8;
    /* 0x0BC */ u8 unk0BC[0x4];
    /* 0x0C0 */ s32 unk0C0;
    /* 0x0C4 */ s32 unk0C4;
    /* 0x0C8 */ u8 unk0C8[0x2C];
    /* 0x0F4 */ s32 unk0F4;
    /* 0x0F8 */ u8 unk0F8[0x4];
    /* 0x0FC */ s32 unk0FC;
    /* 0x100 */ s32 unk100;
    /* 0x104 */ s32 unk104;
    /* 0x108 */ s32 unk108;
    /* 0x10C */ s32 unk10C;
    /* 0x110 */ u8 unk110[0x8];
    /* 0x118 */ s32 unk118;
    /* 0x11C */ u8 unk11C[0x24];
    /* 0x140 */ struct MapOffset pos;
    /* 0x144 */ struct MapOffset prevPos;
    /* 0x148 */ struct MapOffset unk148;
    /* 0x14C */ s16 unk14C;
    /* 0x14E */ s16 unk14E;
    /* 0x150 */ s16 unk150;
    /* 0x152 */ s16 unk152;
    /* 0x154 */ union Fixed unk154;
    /* 0x158 */ struct FixedVec fixedPos;
    /* 0x160 */ struct FixedVec speed;
    /* 0x168 */ struct FixedVec extraSpeed;
    /* 0x170 */ struct FixedVec push;
    /* 0x178 */ struct FixedVec delta;
    /* 0x180 */ struct FixedVec wantedDelta;
    /* 0x188 */ struct MapRect unk188;
    /* 0x190 */ struct MapRect unk190;
    /* 0x198 */ u8 unk198[0x8];
    /* 0x1A0 */ struct MapRect unk1A0;
    /* 0x1A8 */ struct MapRect unk1A8;
    /* 0x1B0 */ u8 unk1B0[0x10];
    /* 0x1C0 */ struct MapRect unk1C0;
    /* 0x1C8 */ u8 unk1C8[0x3C];
    /* 0x204 */ s32 unk204;
};

struct Unk020359D4
{
    /* 0x0 */ struct Task *task;
    /* 0x4 */ struct Room *room;
    /* 0x8 */ u16 unk8_0:5;
    /* 0x8 */ u16 unk8_5:5;
    /* 0x8 */ u16 unk8_10:6;
    /* 0xA */ u8 unkA_0:3;
    /* 0xA */ u8 unkA_3:4;
    /* 0xA */ u8 unkA_7:1;
    /* 0xB */ u8 unkB;
};

typedef u8 (*PlayerStateFunc)(struct Player *player);

struct Arr3
{
    s32 v[3];
};

struct Arr4
{
    s32 v[4];
};

struct OffsetArr4
{
    struct MapOffset v[4];
};

struct Arr4x4
{
    s32 v[4][4];
};

extern struct Unk020359D4 gUnk_020359D4;
extern const s32 gUnk_082ADB64[];
extern const struct MapOffset gUnk_082ADBBC[];
extern const struct MapOffset gUnk_082ADBCC[];
extern const struct MapRect gUnk_082ADC94[];
extern const struct MapRect gUnk_082ADCD4[];
extern const struct MapRect gUnk_082ADCF4[];
extern const s32 gUnk_082ADD74[];
extern const s32 *const gUnk_082ADE94[];
extern const s32 *const gUnk_082ADEDC[];
extern const u16 *const gUnk_082ADEF4[];
extern const struct Arr3 gUnk_082AE14C;
extern const PlayerStateFunc gUnk_082AE158[];
extern const PlayerStateFunc gUnk_082AE17C[];
extern const PlayerStateFunc gUnk_082AE188[];
extern const struct Arr3 gUnk_082AE194;
extern const struct OffsetArr4 gUnk_082AE1A0;
extern const PlayerStateFunc gUnk_082AE1B0[];
extern const PlayerStateFunc gUnk_082AE1BC[];
extern const PlayerStateFunc gUnk_082AE1CC[];
extern const struct Arr4 gUnk_082AE1D8;
extern const struct Arr4x4 gUnk_082AE1E8;
extern const PlayerStateFunc gUnk_082AE228[];
extern const PlayerStateFunc gUnk_082AE240[];
extern const PlayerStateFunc gUnk_082AE248[];
extern const PlayerStateFunc gUnk_082AE250[];
extern const PlayerStateFunc gUnk_082AE258[];
extern const PlayerStateFunc gUnk_082AE260[];
extern const PlayerStateFunc gUnk_082AE280[];
extern const struct FixedVec gUnk_082AE28C[];

void Sub_08036008(struct Player *player, s32 arg1, s32 arg2);
void Sub_0803606C(struct Player *player, s32 arg1, s32 arg2, u32 arg3, const struct MapRect *rect);
void Sub_080360A0(struct Player *player, s32 arg1);
s32 Sub_080360A8(s32 facing, s32 dir);
s32 Sub_080360E8(struct Player *player, u32 mask);
void Sub_08036108(struct Player *player, u32 mask);
void Sub_0803611C(struct Player *player);
s32 Sub_0803619C(u32 flags);
void Sub_080361C0(u32 flags, struct MapRect *rect);
s32 Sub_080361F8(s32 idx);
void Sub_08036208(struct Player *player, s32 arg1, s32 arg2, const struct MapRect *rect);
void Sub_08036224(struct Player *player, const struct MapRect *rect);
void Sub_08036234(struct Player *player, struct MapOffset *out);
void Sub_08036258(s32 dir, s32 invert, s16 dist, struct MapOffset *out);
void Sub_080362B0(struct Player *player, s32 arg1, s32 arg2, const struct MapOffset *speed);
void Sub_08036308(struct Player *player);
s32 Sub_08036364(struct Player *player);
s32 Sub_08036374(struct Player *player);
s32 Sub_0803639C(struct Room *room);
s32 Sub_080363C4(struct Player *player);
bool32 Sub_080363EC(struct Player *player, s32 arg1);
void Sub_08036414(struct Player *player, u16 angle);
u16 Sub_08036430(struct Player *player);
void Sub_08036438(struct Player *player);
void Sub_08036450(struct Player *player, s32 arg1);
void Sub_0803649C(struct Player *player, s32 val);
void Sub_080364A8(struct Player *player, s32 val);
void Sub_080364C0(struct Player *player);
s32 Sub_080364E0(struct Player *player);
s32 Sub_080364EC(struct Player *player);
s32 Sub_08036520(struct Player *player);
s32 Sub_08036554(struct Player *player);
s32 Sub_080365B8(struct Player *player);
s32 Sub_0803661C(s32 power);
s32 Sub_08036634(struct Room *room);
void Sub_0803665C(struct Room *room, s32 arg1);
s32 Sub_08036674(s32 step, s32 cur, s32 target);
bool32 Sub_080366A4(s32 dir, struct MapOffset *delta, const struct MapOffset *pos, const struct MapRect *rect);
void Sub_08036744(struct Player *player, s32 amount);
s32 Sub_08036778(struct Room *room);
s32 Sub_08036788(struct Room *room);
void Sub_08036798(struct Player *player, const struct MapOffset *pos, s32 arg2, s32 facing, s32 arg4, s32 arg5);
void Sub_08036860(struct Room *room, const struct MapOffset *pos, s32 arg2, s32 facing, s32 arg4, s32 arg5);
void Sub_08036894(void);
void Sub_08036898(void);
void Sub_0803689C(struct Room *room);
void Sub_080368F4(void);
void Sub_08036908(struct Task *task, struct Unk020359D4 *data);
void Sub_0803693C(struct Unk020359D4 *data, s32 arg1);
u8 Sub_08036940(struct Player *player);
u8 Sub_08036954(struct Player *player);
u8 Sub_0803699C(struct Player *player);
u8 Sub_080369E8(struct Player *player);
u8 Sub_08036A60(struct Player *player);
u8 Sub_08036B4C(struct Player *player);
u8 Sub_08036BA4(struct Player *player);
u8 Sub_08036BC4(struct Player *player);
u8 Sub_08036C88(struct Player *player);
u8 Sub_08036CA8(struct Player *player);
bool32 Sub_08036D44(struct Player *player);
s32 Sub_08036D80(struct Player *player);
u8 Sub_08036E0C(struct Player *player);
u8 Sub_08036E20(struct Player *player);
u8 Sub_08036EB4(struct Player *player);
u8 Sub_08036FC0(struct Player *player);
u8 Sub_08037060(struct Player *player);
u8 Sub_08037074(struct Player *player);
u8 Sub_0803710C(struct Player *player);
u8 Sub_080371EC(struct Player *player);
void Sub_080372A4(struct Room *room, const s32 *speedX, const s32 *speedY, s32 duration);
void Sub_080372E8(struct Player *player);
u8 Sub_08037318(struct Player *player);
u8 Sub_0803732C(struct Player *player);
u8 Sub_080373D8(struct Player *player);
u8 Sub_080373F8(struct Player *player);
u8 Sub_080375E0(struct Player *player);
u8 Sub_080375F4(struct Player *player);
u8 Sub_08037610(struct Player *player);
u8 Sub_08037688(struct Player *player);
u8 Sub_08037708(struct Player *player);
u8 Sub_0803778C(struct Player *player);
u8 Sub_080377E4(struct Player *player);
u8 Sub_080377F8(struct Player *player);
u8 Sub_08037818(struct Player *player);
u8 Sub_08037880(struct Player *player);
bool32 Sub_08037908(struct Player *player);
u8 Sub_08037968(struct Player *player);
u8 Sub_0803797C(struct Player *player);
u8 Sub_08037A00(struct Player *player);
u8 Sub_08037A30(struct Player *player);
u8 Sub_08037A74(struct Player *player);
u8 Sub_08037B30(struct Player *player);
u8 Sub_08037B50(struct Player *player);
u8 Sub_08037BE4(struct Player *player);
u8 Sub_08037BF8(struct Player *player);
u8 Sub_08037C64(struct Player *player);
bool32 Sub_08037D04(struct Player *player);
u8 Sub_08037D90(struct Player *player);
u8 Sub_08037DA4(struct Player *player);
u8 Sub_08037DD8(struct Player *player);
u8 Sub_08037EB8(struct Player *player);
u8 Sub_08037ECC(struct Player *player);
u8 Sub_08037F00(struct Player *player);
u8 Sub_08037F84(struct Player *player);
u8 Sub_08037F98(struct Player *player);
u8 Sub_08037FCC(struct Player *player);
u8 Sub_08038030(struct Player *player);
void Sub_08038044(struct Player *player);
u8 Sub_08038064(struct Player *player);
u8 Sub_080380C8(struct Player *player);
u8 Sub_0803812C(struct Player *player);
u8 Sub_08038154(struct Player *player);
u8 Sub_080381C4(struct Player *player);
u8 Sub_0803821C(struct Player *player);
u8 Sub_08038274(struct Player *player);
u8 Sub_08038350(struct Player *player);
u8 Sub_08038378(struct Player *player);
u8 Sub_0803838C(struct Player *player);
u8 Sub_080383B4(struct Player *player);
u8 Sub_080384C0(struct Player *player);
bool32 Sub_080385B0(struct Player *player);
bool32 Sub_08038614(struct Player *player, s32 dir);
void Sub_08038648(struct Player *player, s32 arg1);

#endif // GUARD_ENGINE_36008_H
