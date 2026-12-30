#ifndef GUARD_ENGINE_66104_H
#define GUARD_ENGINE_66104_H

#include "global.h"
#include "irq_dma.h"
#include "dma_heap.h"
#include "input.h"
#include "window.h"
#include "math_rng.h"
#include "sprite_core.h"
#include "map_layer.h"
#include "game_init.h"
#include "game_state.h"

struct Unk66104
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ u32 unk0C;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 unk18[0x1F];
    /* 0x37 */ u8 unk37;
    /* 0x38 */ u8 unk38[0x10];
};

struct Unk664D4
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct SpriteObj *spr0;
    /* 0x08 */ struct SpriteObj *spr1;
    /* 0x0C */ s32 dir;
    /* 0x10 */ s32 step;
    /* 0x14 */ s32 timer;
};

struct Unk665C4
{
    /* 0x00 */ u32 step;
    /* 0x04 */ u16 tileNum;
    /* 0x06 */ u16 timer;
    /* 0x08 */ struct SpriteObj *sprites[4];
    /* 0x18 */ struct SpriteObj *sprite4;
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 pad[3];
};

struct Unk08332A74
{
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
};

struct Unk66C00
{
    /* 0x0000 */ struct GameState *gs;
    /* 0x0004 */ u16 tilemap[0x400];
    /* 0x0804 */ u8 tiles[0x3800];
    /* 0x4004 */ u8 bg;
    /* 0x4005 */ u8 palette;
    /* 0x4006 */ u8 pad4006[2];
    /* 0x4008 */ s32 state;
    /* 0x400C */ s32 step;
    /* 0x4010 */ s32 active;
    /* 0x4014 */ u8 unk4014;
    /* 0x4015 */ u8 unk4015;
    /* 0x4016 */ u8 unk4016;
    /* 0x4017 */ u8 pad4017;
};

struct Unk670C8
{
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 step;
    /* 0x08 */ s32 closeFlag;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ u8 bg;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 palette;
    /* 0x13 */ u8 pad13;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ const void *text;
    /* 0x1C */ const void *const *textList;
    /* 0x20 */ s32 listTimer;
    /* 0x24 */ s32 listIndex;
    /* 0x28 */ s16 winOffset;
    /* 0x2A */ u8 unk2A[2];
    /* 0x2C */ u8 unk2C[4];
    /* 0x30 */ u8 windowId;
    /* 0x31 */ u8 unk31[0x37];
};

struct Unk6727C
{
    /* 0x000 */ struct GameState *gs;
    /* 0x004 */ u32 step;
    /* 0x008 */ s32 unk08;
    /* 0x00C */ u8 paused;
    /* 0x00D */ u8 bg;
    /* 0x00E */ u8 palette;
    /* 0x00F */ u8 savedPriority;
    /* 0x010 */ s32 delay;
    /* 0x014 */ s32 duration;
    /* 0x018 */ u8 animStep;
    /* 0x019 */ u8 animTimer;
    /* 0x01A */ u16 tilemap[0x400];
};

union Fixed16
{
    s32 raw;
    struct {
        u16 frac;
        s16 whole;
    } parts;
};

struct FixedVec2
{
    union Fixed16 x;
    union Fixed16 y;
};

struct Unk6758C
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct Vec2s target;
    /* 0x08 */ struct FixedVec2 pos;
    /* 0x10 */ struct FixedVec2 vel;
};

typedef s32 (*Unk670C8Func)(struct Unk670C8 *work);

extern struct SpriteTemplate gUnk_0203604C;
extern struct SpriteTemplate gUnk_02036050;
extern struct Task *gUnk_02036054;

extern const u8 gUnk_0832EF84[];
extern const u8 gUnk_0832EFC0[];
extern const struct SpriteFrameTiles gUnk_083306DC[];
extern const struct AnimCmd gUnk_08330714[];
extern const struct AnimCmd gUnk_0833071C[];
extern const u8 gUnk_08330734[];
extern const u16 gUnk_0833099C[];
extern const u16 gUnk_083329BC[];
extern const struct SpriteTemplate gUnk_083329DC;
extern const struct AnimCmd gUnk_083329E0[];
extern const struct AnimCmd *const gUnk_08332A38[];
extern const struct SpriteTemplate gUnk_08332A40;
extern const struct SpriteFrameTiles gUnk_08332A44[];
extern const struct Unk08332A74 gUnk_08332A74[];
extern const u8 gUnk_08332A84[];
extern const u8 gUnk_08333864[];
extern const u8 gUnk_083338C4[];
extern const u16 gUnk_08333926[];
extern const Unk670C8Func gUnk_08333928[];

void Sub_08066104(struct GameState *gs, s32 arg1, s32 arg2);
void Sub_08066150(struct GameState *gs);
void Sub_08066204(struct GameState *gs);
void Sub_08066260(struct GameState *gs);
void Sub_080662D8(struct GameState *gs);
void Sub_080662F0(struct GameState *gs);
void Sub_08066328(struct Task *task, struct GameState *gs);
void Sub_08066374(struct GameState *gs, s32 arg1);
struct SpriteObj *Sub_080663AC(struct GameState *gs, s32 dir);
struct SpriteObj *Sub_08066430(struct GameState *gs, s32 dir);
void Sub_080664BC(struct SpriteObj *sprite);
void Sub_080664D4(struct Task *task, struct Unk664D4 *work);
void Sub_08066560(struct Task *task);
struct Task *Sub_08066584(struct GameState *gs);
s32 Sub_080665AC(struct Task *task);
void Sub_080665C4(struct Task *task, struct Unk665C4 *work);
s32 Sub_0806673C(struct Task *task);
s32 Sub_08066764(struct Task *task);
void Sub_08066788(struct Task *task);
struct Task *Sub_080667C4(s32 arg);
void Sub_080667EC(s32 palette, u16 *dst);
void Sub_0806685C(struct Unk66C00 *work);
void Sub_08066890(struct Unk66C00 *work, s32 index);
void Sub_080668C0(struct Unk66C00 *work, s32 index);
s32 Sub_0806691C(struct Unk66C00 *work);
s32 Sub_08066A04(struct Unk66C00 *work);
void Sub_08066AA4(struct Unk66C00 *work);
void Sub_08066BC4(struct Unk66C00 *work, s32 arg1);
void Sub_08066BE8(struct Unk66C00 *work, s32 state);
void Sub_08066C00(struct Task *task, struct Unk66C00 *work);
struct Unk66C00 *Sub_08066C8C(void);
void Sub_08066CAC(struct GameState *gs, u8 bg, u8 palette);
s32 Sub_08066D00(void);
void Sub_08066D1C(void);
void Sub_08066D30(s32 arg);
void Sub_08066D48(void);
struct Unk670C8 *Sub_08066D60(void);
void Sub_08066D80(struct Unk670C8 *work, s32 state);
void Sub_08066D88(struct Unk670C8 *work);
void Sub_08066DC4(u8 winHHi, u8 winHLo, u8 winVHi, u8 winVLo);
s32 Sub_08066E24(struct Unk670C8 *work);
s32 Sub_08066ED8(struct Unk670C8 *work);
s32 Sub_08066F8C(struct Unk670C8 *work);
s32 Sub_08066FA4(struct Unk670C8 *work);
s32 Sub_08067020(struct Unk670C8 *work);
s32 Sub_080670A4(struct Unk670C8 *work);
void Sub_080670C8(struct Task *task, struct Unk670C8 *work);
void Sub_08067108(u8 bg, u8 arg1, u8 palette);
void Sub_0806715C(const void *text);
void Sub_08067170(const void *text);
void Sub_08067184(const void *const *textList);
void Sub_0806719C(void);
s32 Sub_080671AC(void);
void Sub_080671CC(void);
void Sub_080671F8(void);
void Sub_08067218(void);
void Sub_08067234(struct Unk6727C *work);
s32 Sub_08067250(struct Unk6727C *work);
void Sub_0806727C(struct Task *task, struct Unk6727C *work);
void Sub_08067328(struct Task *task, s32 paused);
void Sub_08067338(void);
struct Task *Sub_08067374(struct GameState *gs, u8 bg, u8 palette, s32 delay, s32 duration);
void Sub_080673E0(s32 hidden);
void Sub_08067400(struct GameState *gs, struct Vec2s *out, u16 arg2);
void Sub_08067440(struct GameState *gs);
void Sub_08067480(struct GameState *gs, struct Vec2s *target, struct FixedVec2 *pos, struct FixedVec2 *vel, s32 speed);
s32 Sub_08067500(struct GameState *gs, struct Vec2s *target, struct FixedVec2 *pos, struct FixedVec2 *vel);
void Sub_0806758C(struct Task *task, struct Unk6758C *work);
void Sub_080675B8(struct GameState *gs, struct Vec2s *target, s32 speed);
s32 Sub_08067608(void);
void Sub_08067624(void);

#endif // GUARD_ENGINE_66104_H
