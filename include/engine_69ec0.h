#ifndef GUARD_ENGINE_69EC0_H
#define GUARD_ENGINE_69EC0_H

#include "engine_68e0c.h"

#define TITLE_LETTER_COUNT 11

// Where a letter of the title scrolls to, and its tiles
struct Unk08339634
{
    /* 0x0 */ u8 tile;
    /* 0x1 */ u8 x;
    /* 0x2 */ u8 y;
    /* 0x3 */ u8 pad3;
};

// Title made of separate letter sprites
struct Unk69EC0
{
    /* 0x00 */ s32 step;
    /* 0x04 */ u16 tileNum;
    /* 0x08 */ struct SpriteObj *sprites[TITLE_LETTER_COUNT];
};

// Cutscene made of a list of step functions
struct Unk6ABD8
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ s32 map;
    /* 0x08 */ s32 state;
    /* 0x0C */ s32 step;
    /* 0x10 */ struct Unk680A0 *train;
    /* 0x14 */ u16 timer;
    /* 0x16 */ u16 hopIndex;
    /* 0x18 */ struct Unk69EC0 title;
    /* 0x4C */ s32 (*const *funcs)(struct Unk6ABD8 *work);
    /* 0x50 */ s32 (*onDone)(struct Unk6ABD8 *work);
    /* 0x54 */ s32 stateCount;
    /* 0x58 */ struct Task *unk58;
    /* 0x5C */ struct Task *unk5C[4];
    /* 0x6C */ u8 skippable;
};

typedef s32 (*Unk6ABD8Func)(struct Unk6ABD8 *work);

struct Unk6ACE0
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ s32 state;
    /* 0x08 */ struct Task *unk08;
    /* 0x0C */ struct SpriteObj *sprite;
    /* 0x10 */ s32 timer;
    /* 0x14 */ u8 skippable;
};

extern const struct AnimCmd gUnk_0833962C[];
extern const struct Unk08339634 gUnk_08339634[TITLE_LETTER_COUNT];
extern const s16 gUnk_08339660[];
extern const s16 gUnk_08339686[];
extern const s16 gUnk_083396A8[];
extern const s8 gUnk_083396C4[4];
extern const Unk6ABD8Func gUnk_083396C8[];
extern const Unk6ABD8Func gUnk_083396E8[];
extern const u16 gUnk_08339F18[];
extern const struct SpriteTemplate gUnk_08339F38;
extern const struct AnimCmd gUnk_08339F3C[];
extern const struct SpriteFrameTiles gUnk_08339F44[];
extern const s8 gUnk_08339F4C[14];

void Sub_08069EC0(struct Unk69EC0 *title, s32 palette);
void Sub_08069F84(struct Unk69EC0 *title);
void Sub_08069FFC(struct Unk69EC0 *title);
s32 Sub_0806A020(struct Unk6ABD8 *work);
s32 Sub_0806A068(struct Unk6ABD8 *work);
s32 Sub_0806A06C(struct Unk6ABD8 *work);
s16 Sub_0806A1C8(s32 speed, s32 from, s32 to);
s32 Sub_0806A1F0(struct Unk6ABD8 *work);
s32 Sub_0806A298(struct Unk6ABD8 *work);
s32 Sub_0806A358(struct Unk6ABD8 *work);
s32 Sub_0806A41C(struct Unk6ABD8 *work);
s32 Sub_0806A4E0(struct Unk6ABD8 *work);
s32 Sub_0806A5B4(struct Unk6ABD8 *work);
s32 Sub_0806A634(struct Unk6ABD8 *work);
s32 Sub_0806A68C(struct Unk6ABD8 *work);
s32 Sub_0806A72C(struct Unk6ABD8 *work);
s32 Sub_0806A814(struct Unk6ABD8 *work);
s32 Sub_0806A8C8(struct Unk6ABD8 *work);
s32 Sub_0806AA0C(struct Unk6ABD8 *work);
s32 Sub_0806AB20(struct Unk6ABD8 *work);
s32 Sub_0806AB2C(struct Unk6ABD8 *work);
s32 Sub_0806AB70(struct Unk6ABD8 *work);
s32 Sub_0806AB98(struct Unk6ABD8 *work);
s32 Sub_0806ABC0(struct Unk6ABD8 *work);
void Sub_0806ABD8(struct Task *task, void *arg);
void Sub_0806AC1C(struct GameState *gs, s32 map);
void Sub_0806AC7C(struct GameState *gs, s32 map);
void Sub_0806ACE0(struct Task *task, struct Unk6ACE0 *work);
void Sub_0806AF70(struct GameState *gs);

#endif // GUARD_ENGINE_69EC0_H
