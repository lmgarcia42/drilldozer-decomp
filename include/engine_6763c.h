#ifndef GUARD_ENGINE_6763C_H
#define GUARD_ENGINE_6763C_H

#include "engine_66104.h"

struct Unk6763C
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct Task *task;
    /* 0x08 */ union Fixed16 x;
    /* 0x0C */ union Fixed16 y;
    /* 0x10 */ u8 mode;
    /* 0x11 */ u8 pad11;
    /* 0x12 */ u16 lockFlag;
};

struct Unk680A0
{
    /* 0x0000 */ struct GameState *gs;
    /* 0x0004 */ s32 type;
    /* 0x0008 */ s32 state;
    /* 0x000C */ s32 step;
    /* 0x0010 */ struct Task *drawTask;
    /* 0x0014 */ u8 hidden;
    /* 0x0015 */ u8 unk15;
    /* 0x0016 */ u8 unk16;
    /* 0x0017 */ u8 shakeXEnabled;
    /* 0x0018 */ u8 shakeXTimer;
    /* 0x0019 */ u8 shakeYEnabled;
    /* 0x001A */ u8 shakeYPhase;
    /* 0x001B */ u8 shakeYTimer;
    /* 0x001C */ u8 priority;
    /* 0x001D */ u8 unk1D;
    /* 0x001E */ u8 bg;
    /* 0x001F */ u8 palette;
    /* 0x0020 */ struct Vec2s pos;
    /* 0x0024 */ struct Vec2s prevPos;
    /* 0x0028 */ struct Vec2s shake;
    /* 0x002C */ struct SpriteObj *spr0;
    /* 0x0030 */ struct SpriteObj *spr1;
    /* 0x0034 */ struct SpriteObj *spr2;
    /* 0x0038 */ struct SpriteObj *wheelSprites[5];
    /* 0x004C */ u16 srcTilemap[0x400];
    /* 0x084C */ u16 dstTilemap[0x400];
};

struct Unk682C0
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct Task *task;
    /* 0x08 */ s32 step;
    /* 0x0C */ u8 bg;
    /* 0x0D */ u8 palette;
    /* 0x0E */ u8 bufIdx;
    /* 0x0F */ u8 pad0F;
    /* 0x10 */ u16 baseTile;
    /* 0x12 */ u16 lineScroll[20];
    /* 0x3A */ u8 pad3A[2];
    /* 0x3C */ u16 *tilemap;
};

struct Unk68518
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ u8 unk08[2];
    /* 0x0A */ u8 animId;
    /* 0x0B */ u8 bgPriority;
    /* 0x0C */ u8 oamPriority;
    /* 0x0D */ u8 pad0D[3];
    /* 0x10 */ struct Vec2s pos;
    /* 0x14 */ struct SpriteObj *sprite;
    /* 0x18 */ struct Unk680A0 *parent;
    /* 0x1C */ struct Vec2s *anchor;
    /* 0x20 */ struct Vec2s vel;
};

struct Unk6872C
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ u32 step;
    /* 0x08 */ u8 unk08[4];
    /* 0x0C */ u8 timer;
    /* 0x0D */ u8 anim;
    /* 0x0E */ u8 dir;
    /* 0x0F */ u8 unk0F;
    /* 0x10 */ struct Vec2s pos;
    /* 0x14 */ struct SpriteObj *sprite;
    /* 0x18 */ u32 unk18;
};

struct Unk68DC4
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 step;
    /* 0x0C */ u32 unk0C;
    /* 0x10 */ s32 timer;
    /* 0x14 */ struct Vec2s target;
    /* 0x18 */ struct Unk680A0 *train;
    /* 0x1C */ s32 skippable;
};

typedef s32 (*Unk680A0Func)(struct Unk680A0 *work);
typedef s32 (*Unk68DC4Func)(struct Unk68DC4 *work);

struct Unk08339550
{
    /* 0x0 */ s32 skippable;
    /* 0x4 */ Unk68DC4Func func;
};

extern struct Unk6763C *gUnk_02036058;
extern struct Unk682C0 *gUnk_0203605C;
extern struct Vec2s gUnk_030019B0;
extern struct Vec2s gUnk_030019B4;
extern u16 gUnk_03005450[2][160];

extern const struct SpriteFrameTiles gUnk_0831662C[];
extern const struct AnimOffsetCmd *const gUnk_083168A4[];
extern const u16 gUnk_08234BAC[];
extern const u16 gUnk_08333940[];
extern const u16 gUnk_08333960[];
extern const u8 gUnk_08334DE0[];
extern const u8 gUnk_08335B88[];
extern const u16 gUnk_08335F0C[];
extern const u8 gUnk_08335F2C[];
extern const u8 gUnk_08336F40[];
extern const struct SpriteTemplate gUnk_08336F4C;
extern const struct SpriteFrameTiles gUnk_08336F50[];
extern const struct AnimOffsetCmd gUnk_08336F60[];
extern const struct AnimOffsetCmd gUnk_08336F78[];
extern const struct SpriteTemplate gUnk_08336F90;
extern const struct SpriteFrameTiles gUnk_08336F94[];
extern const struct AnimCmd gUnk_08336FAC[];
extern const struct AnimCmd gUnk_08336FB4[];
extern const struct SpriteTemplate gUnk_08336FC0;
extern const struct SpriteFrameTiles gUnk_08336FC4[];
extern const struct AnimCmd gUnk_08336FCC[];
extern const struct SpriteTemplate gUnk_08336FD4;
extern const struct SpriteFrameTiles gUnk_08336FD8[];
extern const struct AnimCmd gUnk_08336FE0[];
extern const struct Vec2s gUnk_08336FEC;
extern const struct Vec2s gUnk_08336FF0;
extern const struct Vec2s gUnk_08336FF4;
extern const struct Vec2s gUnk_08336FF8;
extern const struct Vec2s gUnk_08336FFC[][5];
extern const struct Vec2s gUnk_08337024[];
extern const s16 gUnk_0833702C[];
extern const Unk680A0Func gUnk_0833705C[];
extern const u8 gUnk_0833706C[];
extern const u16 gUnk_0833786C[];
extern const u16 gUnk_0833788C[];
extern const u16 gUnk_0833808C[];
extern const u16 gUnk_083394B4[];
extern const struct SpriteTemplate gUnk_083394D8;
extern const struct SpriteFrameTiles gUnk_083394DC[];
extern const struct AnimCmd *const gUnk_0833952C[];
extern const struct Vec2s gUnk_0833953C;
extern const s8 gUnk_08339544[];
extern const struct Unk08339550 gUnk_08339550[];

void Sub_0806763C(struct GameState *gs, s32 mode, s32 arg2);
void Sub_080676CC(struct Task *task, struct Unk6763C *work);
s32 Sub_08067784(void);
void Sub_080677A0(struct Unk680A0 *work, s32 state);
s32 Sub_080677A8(struct Unk680A0 *work);
void Sub_080677AC(struct Unk680A0 *work, s16 *outX, s16 *outY);
void Sub_080677B8(struct Unk680A0 *work, s16 x, s16 y);
void Sub_080677C4(struct Unk680A0 *work, s16 dx, s16 dy);
void Sub_080677E0(struct Unk680A0 *work, u8 enabled);
void Sub_080677E8(struct Unk680A0 *work, u8 timer);
void Sub_080677F0(struct Unk680A0 *work, struct Vec2s *out);
void Sub_08067804(struct Unk680A0 *work, struct Vec2s *out, s32 applyYShake);
void Sub_08067848(struct Unk680A0 *work, s16 *outX, s16 *outY, s32 index);
void Sub_08067888(struct Unk680A0 *work, u8 priority);
void Sub_0806789C(struct Unk680A0 *work, u8 hidden);
void Sub_080678A0(struct Unk680A0 *work);
void Sub_08067908(struct Unk680A0 *work);
void Sub_0806795C(struct Unk680A0 *work);
void Sub_08067984(struct GameState *gs, struct Vec2s *pos, struct Vec2s *out, s32 addExtra);
void Sub_080679DC(struct Vec2s *pos, u16 *dst, u16 *src, u16 srcWidth, u16 srcHeight);
void Sub_08067B14(struct Unk680A0 *work);
struct SpriteObj *Sub_08067BB4(const struct SpriteTemplate *tpl, u8 priority, const struct Vec2s *pos, const struct SpriteFrameTiles *tiles);
void Sub_08067C0C(struct SpriteObj **spritePtr);
s32 Sub_08067C30(struct Unk680A0 *work, struct SpriteObj *sprite, const struct Vec2s *offset, s32 applyYShake);
void Sub_08067CBC(struct Unk680A0 *work, struct SpriteObj *sprite, const struct Vec2s *offset, const struct AnimCmd *anim, s32 applyYShake);
void Sub_08067CDC(struct Unk680A0 *work, struct SpriteObj *sprite, const struct Vec2s *offset, const struct AnimOffsetCmd *anim, s32 applyYShake);
void Sub_08067CFC(struct Unk680A0 *work);
void Sub_08067D3C(struct Unk680A0 *work);
void Sub_08067DA0(struct Unk680A0 *work);
void Sub_08067DC4(struct Unk680A0 *work);
void Sub_08067DE8(struct Unk680A0 *work);
void Sub_08067E0C(struct Unk680A0 *work);
void Sub_08067E60(struct Unk680A0 *work);
void Sub_08067E84(struct Unk680A0 *work);
void Sub_08067ED0(struct Unk680A0 *work);
void Sub_08067F04(struct Unk680A0 *work);
void Sub_08067F40(struct Unk680A0 *work);
s32 Sub_08067F7C(struct Unk680A0 *work);
s32 Sub_08068080(struct Unk680A0 *work);
s32 Sub_08068090(struct Unk680A0 *work);
s32 Sub_0806809C(struct Unk680A0 *work);
void Sub_080680A0(struct Task *task, struct Unk680A0 *work);
void Sub_080680EC(struct Task *task, struct Unk680A0 *work);
struct Task *Sub_08068104(struct GameState *gs, s32 type, s32 bg, s32 palette, s16 x, s16 y, s32 unk1D);
void Sub_080681A4(void);
void Sub_080681E4(struct Unk682C0 *work);
void Sub_08068248(struct Unk682C0 *work);
void Sub_080682C0(struct Task *task, struct Unk682C0 *work);
void Sub_08068350(void);
struct Task *Sub_08068378(struct GameState *gs, s32 bg, s32 palette, s32 baseTile);
void Sub_08068450(struct Unk68518 *work);
void Sub_08068518(struct Task *task, struct Unk68518 *work);
void Sub_08068554(struct Task *task, u32 cmd);
void Sub_080685A0(struct Task *task, u8 bgPriority, u8 oamPriority);
struct SpriteObj *Sub_080685BC(struct Task *task);
void Sub_080685C8(struct Task *task, s16 dx, s16 dy);
struct Task *Sub_080685F4(struct GameState *gs, struct Unk680A0 *parent);
struct Task *Sub_08068678(struct GameState *gs, u8 palette, s16 x, s16 y);
void Sub_0806872C(struct Task *task, void *arg);
void Sub_0806886C(struct Task *task, u32 step);
void Sub_0806887C(struct Task *task, s32 anim);
struct Task *Sub_080688B8(struct GameState *gs, s16 x, s16 y, s32 dir);
struct SpriteObj *Sub_08068910(struct Task *task);
void Sub_0806891C(struct Unk68DC4 *work);
s32 Sub_08068928(struct Unk68DC4 *work);
void Sub_08068950(struct Task *task, struct Unk68DC4 *work);
s32 Sub_08068990(struct Unk68DC4 *work);
s32 Sub_08068A5C(struct Unk68DC4 *work);
s32 Sub_08068B14(struct Unk68DC4 *work);
s32 Sub_08068B80(struct Unk68DC4 *work);
s32 Sub_08068C1C(struct Unk68DC4 *work);
s32 Sub_08068C70(struct Unk68DC4 *work);
s32 Sub_08068C94(struct Unk68DC4 *work);
s32 Sub_08068CE4(struct Unk68DC4 *work);
void Sub_08068D4C(struct Task *task, struct Unk68DC4 *work);
void Sub_08068DC4(struct Task *task, struct Unk68DC4 *work);

#endif // GUARD_ENGINE_6763C_H
