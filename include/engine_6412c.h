#ifndef GUARD_ENGINE_6412C_H
#define GUARD_ENGINE_6412C_H

#include "engine_622ec.h"
#include "engine_66104.h"

struct DialogCmd
{
    /* 0x0 */ u32 op;
    /* 0x4 */ u32 arg1;
    /* 0x8 */ u32 arg2;
};

struct DialogScript
{
    /* 0x00 */ s32 finished;
    /* 0x04 */ s32 step;
    /* 0x08 */ struct GameState *gs;
    /* 0x0C */ struct DialogWindow win;
    /* 0x48 */ struct KeyState *keys;
    /* 0x4C */ const struct DialogCmd *cmd;
    /* 0x50 */ u16 showArrow;
    /* 0x52 */ u16 skipDelay;
    /* 0x54 */ s32 *result;
    /* 0x58 */ u16 keyMask;
    /* 0x5A */ u8 bg;
    /* 0x5B */ u8 paletteSlot;
    /* 0x5C */ u8 sceneBg;
    /* 0x5D */ u8 scenePalette;
    /* 0x5E */ u8 choiceCursor;
    /* 0x5F */ u8 delayTimer;
    /* 0x60 */ u8 playerScripted;
    /* 0x61 */ u8 sceneActive;
    /* 0x62 */ u8 skippable;
};

struct DialogLayout
{
    /* 0x0 */ u8 left;
    /* 0x1 */ u8 top;
    /* 0x2 */ u8 width;
    /* 0x3 */ u8 height;
    /* 0x4 */ u8 arrowX;
    /* 0x5 */ u8 arrowY;
    /* 0x6 */ u8 frameStyle;
    /* 0x7 */ u8 portraitId;
};

struct DialogCmdHandler
{
    /* 0x0 */ u32 op;
    /* 0x4 */ s32 (*func)(struct DialogScript *script);
};

extern u8 gUnk_02035884;

extern const struct DialogLayout gUnk_0832EEF8[];
extern const struct DialogCmd gUnk_0832EF60[];
extern const struct DialogCmd gUnk_0832FBC8[];
extern const struct DialogCmdHandler gUnk_0833046C[];
extern const u8 gUnk_08345950[];
extern const u8 gUnk_0834595C[];

s32 Sub_0806412C(struct DialogScript *script);
s32 Sub_08064174(struct DialogScript *script);
s32 Sub_080641B0(struct DialogScript *script);
s32 Sub_080641C4(struct DialogScript *script);
s32 Sub_08064200(struct DialogScript *script);
s32 Sub_0806421C(struct DialogScript *script);
s32 Sub_08064274(struct DialogScript *script);
s32 Sub_08064290(struct DialogScript *script);
s32 Sub_080642D0(struct DialogScript *script);
s32 Sub_08064308(struct DialogScript *script);
s32 Sub_080643E8(struct DialogScript *script);
s32 Sub_08064454(struct DialogScript *script);
s32 Sub_080644AC(struct DialogScript *script);
s32 Sub_0806454C(struct DialogScript *script);
s32 Sub_080645C0(struct DialogScript *script);
s32 Sub_080645E0(struct DialogScript *script);
s32 Sub_08064654(struct DialogScript *script);
s32 Sub_080646B0(struct DialogScript *script);
s32 Sub_08064700(struct DialogScript *script);
s32 Sub_0806471C(struct DialogScript *script);
s32 Sub_08064738(struct DialogScript *script);
s32 Sub_0806476C(struct DialogScript *script);
s32 Sub_08064788(struct DialogScript *script);
s32 Sub_08064794(struct DialogScript *script);
s32 Sub_080647E4(struct DialogScript *script);
s32 Sub_08064824(struct DialogScript *script);
s32 Sub_08064864(struct DialogScript *script);
s32 Sub_08064898(struct DialogScript *script);
s32 Sub_080648C0(struct DialogScript *script);
s32 Sub_080648DC(struct DialogScript *script);
s32 Sub_08064934(struct DialogScript *script);
s32 Sub_0806494C(struct DialogScript *script);
s32 Sub_08064974(struct DialogScript *script);
s32 Sub_08064AEC(struct DialogScript *script);
void Sub_08064B10(struct DialogScript *script);
s32 Sub_08064B1C(struct DialogScript *script);
void Sub_08064B38(struct Task *task, struct DialogScript *script);
bool32 Sub_08064BEC(struct GameState *gs);
void Sub_08064C14(struct GameState *gs, const struct DialogCmd *cmds, s32 *result, u32 skippable);

#endif // GUARD_ENGINE_6412C_H
