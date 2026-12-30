#ifndef GUARD_ENGINE_622EC_H
#define GUARD_ENGINE_622EC_H

#define Text_IsPrinterActive Text_IsPrinterActive_U8
#include "engine_4e038.h"
#undef Text_IsPrinterActive
#include "window.h"
#define Sub_0802C860 Sub_0802C860_U8
#include "menu.h"
#undef Sub_0802C860
#include "input.h"

u16 Text_IsPrinterActive(u8 id);
void Sub_0802C860(u8 windowId, u8 fontId, u8 x, u8 y, const u8 *colors, s8 speed, const u8 *str);

struct WinRectFixed
{
    /* 0x0 */ s32 top;
    /* 0x4 */ s32 bottom;
    /* 0x8 */ s32 left;
    /* 0xC */ s32 right;
};

struct DialogWindow
{
    /* 0x00 */ u8 soundPlayed;
    /* 0x01 */ u8 animStep;
    /* 0x02 */ u8 bg;
    /* 0x03 */ u8 baseTile;
    /* 0x04 */ u8 windowId;
    /* 0x05 */ u8 choiceWindowId;
    /* 0x06 */ u8 unk06[2];
    /* 0x08 */ u32 animating;
    /* 0x0C */ struct MapRect winRect;
    /* 0x14 */ struct MapRect startRect;
    /* 0x1C */ struct WinRectFixed curRect;
    /* 0x2C */ struct WinRectFixed deltaRect;
};

struct DialogChoice
{
    /* 0x000 */ u8 unk0;
    /* 0x001 */ u8 cursor;
    /* 0x002 */ u8 count;
    /* 0x003 */ u8 unk3;
    /* 0x004 */ u32 unk4;
    /* 0x008 */ u8 text[2][0xFF];
};

struct DialogState
{
    /* 0x00 */ u8 step;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 skipWinInit:1;
               u8 useWinEffect:1;
               u8 scrollY:1;
    /* 0x03 */ u8 textStyle;
    /* 0x04 */ u8 fontId;
    /* 0x05 */ u8 speakerId;
    /* 0x06 */ u8 winLeft;
    /* 0x07 */ u8 winTop;
    /* 0x08 */ u8 winWidth;
    /* 0x09 */ u8 winHeight;
    /* 0x0A */ u8 winPalette;
    /* 0x0B */ u8 frameStyle;
    /* 0x0C */ u8 paletteSlot;
    /* 0x0D */ u8 unkD[3];
    /* 0x10 */ struct DialogWindow *win;
    /* 0x14 */ struct DialogChoice *choice;
};

struct DialogArrow
{
    /* 0x0 */ u16 tileNum;
    /* 0x2 */ u16 timer;
    /* 0x4 */ u8 frame;
    /* 0x8 */ struct SpriteObj *sprite;
};

struct DialogPortrait
{
    /* 0x0 */ u16 tileNum;
    /* 0x2 */ u8 portraitId;
    /* 0x4 */ struct SpriteObj *sprite;
    /* 0x8 */ s16 x;
    /* 0xA */ s16 y;
    /* 0xC */ u8 timer;
    /* 0xD */ u8 transitioning;
    /* 0xE */ u8 targetId;
};

struct DialogFrameGfx
{
    /* 0x0 */ const void *palette;
    /* 0x4 */ const void *tiles;
};

struct DialogPortraitGfx
{
    /* 0x0 */ const void *palette;
    /* 0x4 */ const void *tiles;
    /* 0x8 */ const struct AnimCmd *anim;
};

extern struct DialogState *gUnk_0203603C;
extern struct DialogArrow *gUnk_02036040;
extern struct DialogArrow *gUnk_02036044;
extern struct DialogPortrait *gUnk_02036048;

extern const void *const gUnk_08237144;
extern const u8 gUnk_083284D0[];
extern const u8 gUnk_0832ED50[];
extern const u8 *const gUnk_0832ED84[];
extern const u8 *const gUnk_0832EDA4[];
extern const struct DialogFrameGfx gUnk_0832EDB4[];
extern const struct WindowTemplate gUnk_0832EDE4[];
extern const u32 gUnk_0832EDEC[];
extern const struct AnimCmd *const gUnk_0832EE0C[];
extern const s16 gUnk_0832EE10[];
extern const struct DialogPortraitGfx gUnk_0832EE5C[];

bool32 Sub_080622EC(u8 skipWinInit, u8 bg, u8 baseTile, struct DialogWindow *win);
bool32 Sub_080623A8(u8 left, u8 top, u8 width, u8 height, u8 palette);
bool32 Sub_080623EC(void);
bool32 Sub_08062408(u8 frameStyle, u8 paletteSlot);
bool32 Sub_08062430(u8 textStyle);
bool32 Sub_08062450(u8 speakerId);
bool32 Sub_08062470(u8 fontId);
bool32 Sub_08062494(u8 useWinEffect);
bool32 Sub_080624C4(u8 scrollY);
bool32 Sub_080624F4(void);
bool32 Sub_08062684(u32 unused, const u8 *src, u8 *dst, s32 *offset);
const u8 *Sub_080626D0(u8 speakerId, u8 colorIdx);
bool32 Sub_08062700(void);
bool32 Sub_08062760(void);
bool32 Sub_080627A0(const u8 *str);
bool32 Sub_080627BC(void);
bool32 Sub_080627D4(void);
bool32 Sub_08062870(u8 frameStyle);
void Sub_080628A8(void);
u8 Sub_080628B8(u8 bg, u8 left, u8 top, u8 width, u8 height, u16 palette, u16 baseTile);
u8 Sub_08062948(u8 bg, u8 left, u8 top, u8 strLen, u16 palette, u16 baseTile);
void Sub_080629C4(u8 windowId, const u8 *str);
void Sub_08062A38(u8 windowId, const u8 *str, u8 speed);
bool32 Sub_08062A94(u8 windowId);
void Sub_08062AB8(u8 windowId);
void Sub_08062AD8(u8 bg, u8 style, u16 palOffset, u16 tileOffset);
void Sub_08062B4C(u16 bg, u16 palette, u16 baseTile, u8 windowId);
void Sub_080630EC(u16 bg, u16 palette, u16 baseTile, u8 windowId);
void Sub_08063528(u8 windowId, struct DialogWindow *win);
void Sub_0806355C(u8 windowId, struct MapRect *out);
void Sub_080635B4(const struct MapRect *winRect, const struct MapRect *startRect, struct WinRectFixed *curRect);
void Sub_0806360C(const struct MapRect *winRect, struct WinRectFixed *curRect, struct WinRectFixed *deltaRect);
void Sub_0806367C(struct DialogWindow *win);
void Sub_080636E8(struct DialogWindow *win);
void Sub_08063710(struct DialogWindow *win);
void Sub_08063728(struct DialogWindow *win);
void Sub_08063740(struct Task *task, void *arg);
void Sub_080637A8(struct Task *task, void *arg);
bool32 Sub_0806380C(const u8 *str0, const u8 *str1);
bool32 Sub_08063908(void);
bool32 Sub_08063978(void);
u32 Sub_080639A0(void);
bool32 Sub_08063A38(void);
u8 Sub_08063A60(const u8 *str0, const u8 *str1);
s32 Sub_08063A88(u8 windowId, u8 fontId, const u8 *str, u8 margin);
void Sub_08063AC8(void);
void Sub_08063AF0(void);
void Sub_08063B18(const struct WinRectFixed *rect);
bool32 Sub_08063B64(s16 x, s16 y, u16 palSlot);
void Sub_08063C58(u16 palSlot);
void Sub_08063C80(u8 hidden);
void Sub_08063C9C(void);
void Sub_08063CE8(void);
bool32 Sub_08063D1C(s16 x, s16 y);
void Sub_08063D80(u8 hidden);
void Sub_08063D9C(void);
void Sub_08063DDC(void);
bool32 Sub_08063E10(s16 x, s16 y, u16 portraitId, u16 palSlot);
void Sub_08063E38(u16 portraitId, u16 palSlot);
void Sub_08063F74(void);
void Sub_08063FA0(u8 hidden);
void Sub_08063FBC(void);
void Sub_08064020(void);
bool32 Sub_0806403C(void);
bool32 Sub_0806405C(void);
void Sub_08064118(struct GameState *gs, u16 mask);

#endif // GUARD_ENGINE_622EC_H
