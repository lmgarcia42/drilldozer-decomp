#ifndef GUARD_ENGINE_68E0C_H
#define GUARD_ENGINE_68E0C_H

#include "global.h"
#include "engine_66104.h"
#include "engine_6763c.h"

struct Unk69328
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 step;
    /* 0x0C */ u16 timer;
    /* 0x0E */ u16 unk0E;
    /* 0x10 */ struct Task *scrollTask;
    /* 0x14 */ struct Task *unk14;
    /* 0x18 */ struct Unk680A0 *train;
    /* 0x1C */ u8 skippable;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ u8 unk1E;
    /* 0x1F */ u8 unk1F;
};

struct Unk69E38
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ s32 state;
    /* 0x08 */ s32 step;
    /* 0x0C */ s32 menuStep;
    /* 0x10 */ u16 timer;
    /* 0x12 */ u8 skippable;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ struct Task *scrollTask;
    /* 0x18 */ struct Unk680A0 *train;
    /* 0x1C */ struct Vec2s offset;
    /* 0x20 */ u16 tileNum;
    /* 0x22 */ u16 unk22;
    /* 0x24 */ struct SpriteObj *spr0;
    /* 0x28 */ struct SpriteObj *spr1;
};

typedef s32 (*Unk69328Func)(struct Unk69328 *work);
typedef s32 (*Unk69E38Func)(struct Unk69E38 *work);

extern struct Unk69E38 *gUnk_02036060;

extern const u16 gUnk_083395D0[];
extern const Unk69328Func gUnk_083395D4[];
extern const struct AnimCmd gUnk_083395EC[];
extern const struct AnimCmd gUnk_083395F4[];
extern const u16 gUnk_083395FC[];
extern const struct SpriteTemplate gUnk_08339600;
extern const Unk69E38Func gUnk_08339604[];
extern const void *const gUnk_0834B0C4;
extern const void *const gUnk_0834B0E4;
extern const u8 gUnk_08432BA8[];
extern const u16 gUnk_08432ED4[];

void Sub_08068E0C(struct GameState *gs);
void Sub_08068EA4(struct Unk69328 *work, s32 state);
void Sub_08068EAC(struct Unk69328 *work);
s32 Sub_08068F34(struct Unk69328 *work);
s32 Sub_08068F6C(struct Unk69328 *work);
s32 Sub_0806903C(struct Unk69328 *work);
s32 Sub_080690F8(struct Unk69328 *work);
s32 Sub_080691C4(struct Unk69328 *work);
s32 Sub_080692B0(struct Unk69328 *work);
s32 Sub_08069314(struct Unk69328 *work);
void Sub_08069328(struct Task *task, struct Unk69328 *work);
void Sub_08069358(struct GameState *gs);
void Sub_080693B0(struct Unk69E38 *work, s32 state);
void Sub_080693BC(struct Unk69E38 *work);
void Sub_08069404(struct Unk69E38 *work);
s32 Sub_0806943C(struct Unk69E38 *work, s32 nextState);
struct SpriteObj *Sub_08069474(u16 tileNum, s16 x, s16 y, const struct AnimCmd *anim);
void Sub_080694D4(struct Unk69E38 *work);
void Sub_08069544(struct Unk69E38 *work);
s32 Sub_0806957C(struct Unk69E38 *work);
s32 Sub_080695CC(struct Unk69E38 *work);
s32 Sub_080696A8(struct Unk69E38 *work);
s32 Sub_08069730(struct Unk69E38 *work);
void Sub_080697B8(void);
s32 Sub_080697DC(struct GameState *gs);
void Sub_08069854(void);
void Sub_08069884(void);
void Sub_08069894(void);
s32 Sub_08069934(void);
s32 Sub_0806999C(struct Unk69E38 *work);
s32 Sub_08069A18(struct Unk69E38 *work);
s32 Sub_08069B4C(struct Unk69E38 *work);
s32 Sub_08069C24(struct Unk69E38 *work);
void Sub_08069D10(void);
void Sub_08069D20(void);
s32 Sub_08069D7C(void);
s32 Sub_08069DA0(struct Unk69E38 *work);
s32 Sub_08069E1C(struct Unk69E38 *work);
void Sub_08069E38(struct Task *task, struct Unk69E38 *work);
void Sub_08069E6C(struct GameState *gs);

#endif // GUARD_ENGINE_68E0C_H
