#ifndef GUARD_MENU_H
#define GUARD_MENU_H

#include "global.h"
#include "blit.h"
#include "text.h"
#include "window.h"

// Results of the menu input functions, besides the chosen option
#define MENU_NOTHING_CHOSEN  (-2)
#define MENU_B_PRESSED       (-1)

struct MenuState
{
    /* 0x0 */ u8 left;
    /* 0x1 */ u8 top;
    /* 0x2 */ s8 cursorPos;
    /* 0x3 */ s8 minCursorPos;
    /* 0x4 */ s8 maxCursorPos;
    /* 0x5 */ u8 windowId;
    /* 0x6 */ u8 fontId;
    /* 0x7 */ u8 optionWidth;
    /* 0x8 */ u8 optionHeight;
    /* 0x9 */ u8 columns;
    /* 0xA */ u8 rows;
    /* 0xB */ u8 selectMuted;
};

struct MenuAction
{
    /* 0x0 */ const u8 *text;
    /* 0x4 */ void (*func)(void);
};

extern struct MenuState gMenu;                              // 0x020359C4
extern u16 gFrameTile;                                      // 0x020359D0
extern u8 gFramePalette;                                    // 0x020359D2
extern u8 gYesNoWindowId;                                   // 0x020359D3

void Sub_0802C860(u8 windowId, u8 fontId, u8 x, u8 y, const u8 *colors, u8 speed, const u8 *str);
void Sub_0802C8E8(u8 windowId, u8 fontId, u8 x, u8 y, u8 letterSpacing, u8 lineSpacing, const u8 *colors, s8 speed, const u8 *str);
void Sub_0802C970(u8 windowId, u8 fontId, const u8 *str, u8 x, u8 y, u8 speed, TextPrinterCallback callback, u8 letterSpacing, u8 lineSpacing);
void Sub_0802CA20(const struct Bitmap *src, struct Bitmap *dst, u16 srcX, u16 srcY, u16 dstX, u16 dstY, u16 width, u16 height);
void Sub_0802CBFC(u8 windowId, u8 copyToVram, u16 tile, u8 palette);
void Sub_0802CC44(u8 windowId, u8 copyToVram, u16 tile);
void Sub_0802CC94(u8 bg, u8 left, u8 top, u8 width, u8 height, u8 palette);
void Sub_0802D098(u8 windowId, u8 copyToVram);
void Sub_0802D0D0(u8 bg, u8 left, u8 top, u8 width, u8 height, u8 palette);
void Sub_0802D120(u8 windowId, u8 copyToVram, u16 tile, u8 palette);
void Sub_0802D168(u8 windowId, u8 copyToVram, u16 tile);
void Sub_0802D1B8(u8 bg, u8 left, u8 top, u8 width, u8 height, u8 palette);
void Sub_0802D310(u8 windowId, u8 copyToVram);
void Sub_0802D348(u8 bg, u8 left, u8 top, u8 width, u8 height, u8 palette);
u8 Sub_0802D390(u8 windowId, u8 fontId, u8 left, u8 top, u8 optionHeight, u8 optionCount, u8 initialPos, u8 selectMuted);
u8 Sub_0802D3F4(u8 windowId, u8 fontId, u8 left, u8 top, u8 optionHeight, u8 optionCount, u8 initialPos);
u8 Sub_0802D434(u8 windowId, u8 fontId, u8 left, u8 top, u8 optionCount, u8 initialPos);
void Sub_0802D490(u8 oldPos, u8 newPos);
u8 Sub_0802D52C(s8 delta);
u8 Sub_0802D570(s8 delta);
u8 Sub_0802D5B4(void);
s8 Sub_0802D5C0(void);
s8 Sub_0802D630(void);
s8 Sub_0802D6B0(void);
s8 Sub_0802D720(void);
void Sub_0802D7A0(u8 windowId, u8 fontId, u8 x, u8 y, u8 lineHeight, u8 count, const struct MenuAction *actions);
void Sub_0802D81C(u8 windowId, u8 fontId, u8 x, u8 y, u8 lineHeight, u8 count, const struct MenuAction *actions, u8 letterSpacing, u8 lineSpacing);
void Sub_0802D8B4(u8 windowId, u8 fontId, u8 lineHeight, u8 count, const struct MenuAction *actions);
void Sub_0802D904(u8 windowId, u8 fontId, u8 x, u8 y, u8 letterSpacing, u8 lineHeight, u8 count, const struct MenuAction *actions, const u8 *actionIds);
void Sub_0802DA18(u8 windowId, u8 fontId, u8 lineHeight, u8 count, const struct MenuAction *actions, const u8 *actionIds);
struct WindowTemplate Sub_0802DA84(u8 bg, u8 left, u8 top, u8 width, u8 height, u8 palette, u16 baseTile);
u16 Sub_0802DB38(u8 bg, u8 left, u8 top, u8 width, u8 height, u8 palette, u16 baseTile);
void Sub_0802DB94(const struct WindowTemplate *window, u8 fontId, u8 left, u8 top, u16 frameTile, u8 framePalette);
void Sub_0802DCD0(const struct WindowTemplate *window, u8 fontId, u16 frameTile, u8 framePalette);
s8 Sub_0802DCF4(void);
void Sub_0802DD14(void);
void Sub_0802DD30(u8 windowId, u8 fontId, u8 itemWidth, u8 itemHeight, u8 columns, u8 rows, const struct MenuAction *actions);
void Sub_0802DDE4(u8 windowId, u8 fontId, u8 itemWidth, u8 itemHeight, u8 columns, u8 rows, const struct MenuAction *actions, const u8 *actionIds);
u8 Sub_0802DE9C(u8 windowId, u8 fontId, u8 left, u8 top, u8 optionWidth, u8 optionHeight, u8 columns, u8 rows, u8 optionCount, u8 initialPos);
u8 Sub_0802DF18(u8 windowId, u8 fontId, u8 left, u8 top, u8 optionWidth, u8 columns, u8 rows, u8 initialPos);
void Sub_0802DFA4(u8 oldPos, u8 newPos);
u8 Sub_0802E084(s8 deltaX, s8 deltaY);
u8 Sub_0802E148(s8 deltaX, s8 deltaY);
s8 Sub_0802E1D4(void);
s8 Sub_0802E244(void);
s8 Sub_0802E2C0(void);
s8 Sub_0802E32C(void);

#endif // GUARD_MENU_H
