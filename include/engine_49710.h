#ifndef GUARD_ENGINE_49710_H
#define GUARD_ENGINE_49710_H

#include "global.h"

// Window frames made of a 3x3 block of tiles, and scrolling list menus.

#define LIST_MENU_COUNT        3

// Results of the list menu input functions, besides the chosen item's index
#define LIST_MENU_NOTHING_CHOSEN  (-1)
#define LIST_MENU_B_PRESSED       (-2)

#define LIST_ITEM_HEADER          (-3)      // ListMenuItem.index of a line that can't be selected
#define TASK_NONE                 0xFF

// ListMenuTemplate.scrollMultiple: which keys scroll by a whole page
enum
{
    LIST_SCROLL_PAGE_NONE,
    LIST_SCROLL_PAGE_DPAD,
    LIST_SCROLL_PAGE_L_R
};

// Attributes of Sub_0804A548 and Sub_0804A610
enum
{
    LIST_ATTR_MOVE_CURSOR_FUNC,
    LIST_ATTR_MOVE_CURSOR_FUNC2,
    LIST_ATTR_TOTAL_ITEMS,
    LIST_ATTR_MAX_SHOWED,
    LIST_ATTR_WINDOW_ID,
    LIST_ATTR_HEADER_X,
    LIST_ATTR_ITEM_X,
    LIST_ATTR_CURSOR_X,
    LIST_ATTR_UP_TEXT_Y,
    LIST_ATTR_CURSOR_COLOR,
    LIST_ATTR_FILL_VALUE,
    LIST_ATTR_CURSOR_SHADOW_COLOR,
    LIST_ATTR_LETTER_SPACING,
    LIST_ATTR_ITEM_PADDING,
    LIST_ATTR_SCROLL_MULTIPLE,
    LIST_ATTR_FONT_ID,
    LIST_ATTR_CURSOR_KIND
};

struct WindowFrame
{
    /* 0x0 */ const void *tiles;
    /* 0x4 */ const u16 *palette;
};

struct ListMenu;

struct ListMenuItem
{
    /* 0x0 */ const u8 *label;
    /* 0x4 */ s32 index;
};

struct ListMenuTemplate
{
    /* 0x00 */ const struct ListMenuItem *items;            // NULL in a free slot
    /* 0x04 */ void (*moveCursorFunc)(s32 index, bool8 onInit, struct ListMenu *list);
    /* 0x08 */ void (*itemPrintFunc)(u8 windowId, s32 index, u8 y);
    /* 0x0C */ u16 totalItems;
    /* 0x0E */ u16 maxShowed;
    /* 0x10 */ u8 windowId;
    /* 0x11 */ u8 headerX;
    /* 0x12 */ u8 itemX;
    /* 0x13 */ u8 cursorX;
    /* 0x14 */ u8 upTextY:4;
               u8 cursorColor:4;
    /* 0x15 */ u8 fillValue:4;
               u8 cursorShadowColor:4;
    /* 0x16 */ u8 letterSpacing:3;
               u8 itemPadding:3;
               u8 scrollMultiple:2;
    /* 0x17 */ u8 fontId:6;
               u8 cursorKind:2;
};

struct ListMenu
{
    /* 0x00 */ struct ListMenuTemplate template;
    /* 0x18 */ u16 scrollOffset;
    /* 0x1A */ u16 selectedRow;
    /* 0x1C */ u8 unk1C;
    /* 0x1D */ u8 unk1D;
    /* 0x1E */ u8 taskId;
    /* 0x1F */ u8 unk1F;
};

// Text colors and font for the next line only
struct ListMenuOverride
{
    /* 0x0 */ u8 cursorColor:4;
              u8 fillValue:4;
    /* 0x1 */ u8 cursorShadowColor:4;
              u32 letterSpacing:6;
    /* 0x2 */ u32 unk2_2:6;
    /* 0x3 */ u8 fontId:7;
              u8 enabled:1;
};

struct ListMenuWindowRect
{
    /* 0x0 */ u8 x;
    /* 0x1 */ u8 y;
    /* 0x2 */ u8 width;
    /* 0x3 */ u8 height;
    /* 0x4 */ u8 palette;                                   // 0xFF ends the list
    /* 0x5 */ u8 unk5[3];
};

extern struct ListMenu gUnk_02035B58[LIST_MENU_COUNT];      // 0x02035B58
extern struct ListMenuOverride gUnk_030056D0;               // 0x030056D0
extern const struct WindowFrame gUnk_082CB8D0[];            // 0x082CB8D0
extern const u8 gUnk_082CB920[];                            // 0x082CB920  Cursor arrow text

// Window frames
void Sub_08049710(u8 bg, u8 frame, u16 tile, u8 palette);
void Sub_0804975C(u8 windowId, u8 frame, u16 tile, u8 palette);
void Sub_080497B4(u8 windowId, u16 tile, u8 palette);
void Sub_0804993C(u8 windowId, u16 tile, u8 palette);
void Sub_08049AD8(u8 windowId);

// List menus
s32 Sub_08049B74(void);
u8 Sub_08049B7C(const struct ListMenuTemplate *template, u16 scrollOffset, u16 selectedRow);
u8 Sub_08049BA8(const struct ListMenuTemplate *template, const struct ListMenuWindowRect *rects, u16 scrollOffset, u16 selectedRow);
s32 Sub_08049BFC(u8 listId);
void Sub_08049CC0(u8 listId, u16 *scrollOffset, u16 *selectedRow);
void Sub_08049CE8(u8 listId);
void Sub_08049D28(u8 listId, u8 cursorColor, u8 fillValue, u8 cursorShadowColor);
void Sub_08049D68(u8 listId, u8 x, u8 y);
s32 Sub_08049DA0(const struct ListMenuTemplate *template, u32 scrollOffset, u32 selectedRow, u16 keys, u16 *newScrollOffset, u16 *newSelectedRow);
void Sub_08049E08(u8 listId, u16 *itemIndex);
void Sub_08049E28(u8 listId, u16 *scrollOffset, u16 *selectedRow);
u16 Sub_08049E4C(u8 listId);
u8 Sub_08049E90(const struct ListMenuTemplate *template, u16 scrollOffset, u16 selectedRow);
void Sub_08049F80(struct ListMenu *list, const u8 *str, u8 x, u8 y);
void Sub_0804A034(struct ListMenu *list, u16 startIndex, u16 row, u16 count);
void Sub_0804A0EC(struct ListMenu *list);
void Sub_0804A134(struct ListMenu *list, u16 selectedRow);
u8 Sub_0804A1BC(struct ListMenu *list, bool8 movingDown);
void Sub_0804A2AC(struct ListMenu *list, u8 count, bool8 movingDown);
bool8 Sub_0804A3E4(struct ListMenu *list, bool8 updateCursorAndCallCallback, u8 count, bool8 movingDown);
void Sub_0804A4BC(struct ListMenu *list, bool8 onInit);
void Sub_0804A4E4(u8 cursorColor, u8 fillValue, u8 cursorShadowColor);
void Sub_0804A534(s32 index, bool8 onInit, struct ListMenu *list);
s32 Sub_0804A548(u8 listId, u8 attribute);
void Sub_0804A610(u8 listId, u8 attribute, s32 value);

#endif // GUARD_ENGINE_49710_H
