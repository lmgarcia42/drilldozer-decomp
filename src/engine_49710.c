#include "engine_49710.h"
#include "dma_heap.h"
#include "input.h"
#include "menu.h"

#define A_BUTTON   0x0001
#define B_BUTTON   0x0002
#define DPAD_RIGHT 0x0010
#define DPAD_LEFT  0x0020
#define DPAD_UP    0x0040
#define DPAD_DOWN  0x0080
#define R_BUTTON   0x0100
#define L_BUTTON   0x0200

#define SOUND_MENU 296

#define FRAME_TILES_SIZE   (9 * 32)
#define FRAME_PALETTE_SIZE 32

#define FONT_ATTR_LETTER_HEIGHT 1

#define CURSOR_WIDTH(fontId)  Sub_08015B00(fontId, 0)
#define CURSOR_HEIGHT(fontId) Sub_08015B00(fontId, 1)

// Both pixels of a 4bpp byte
#define PIXEL_FILL(color) ((color) | ((color) << 4))

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern u8 Sub_08015A18(u8 fontId, u8 attribute);
extern u8 Sub_08015B00(u8 fontId, u8 attribute);                                    // Cursor size
extern void Sub_08018E94(const u16 *palette, u16 offset, u32 size);                 // Load palette
extern void Sub_08029E54(u16 sound);                                                // Play sound

// ------------------------------------------------------------- Window frames

// 0x08049710
void Sub_08049710(u8 bg, u8 frame, u16 tile, u8 palette)
{
    Bg_LoadTiles(bg, gUnk_082CB8D0[frame].tiles, FRAME_TILES_SIZE, tile);
    Sub_08018E94(gUnk_082CB8D0[frame].palette, palette, FRAME_PALETTE_SIZE);
}

// 0x0804975C
void Sub_0804975C(u8 windowId, u8 frame, u16 tile, u8 palette)
{
    u8 bg = Window_GetAttribute(windowId, WINDOW_ATTR_BG);

    Bg_LoadTiles(bg, gUnk_082CB8D0[frame].tiles, FRAME_TILES_SIZE, tile);
    Sub_08018E94(gUnk_082CB8D0[frame].palette, palette, FRAME_PALETTE_SIZE);
}

// 0x080497B4
// Draws a frame around the window.
void Sub_080497B4(u8 windowId, u16 tile, u8 palette)
{
    u8 bg = Window_GetAttribute(windowId, WINDOW_ATTR_BG);
    u16 left = Window_GetAttribute(windowId, WINDOW_ATTR_LEFT);
    u16 top = Window_GetAttribute(windowId, WINDOW_ATTR_TOP);
    u16 width = Window_GetAttribute(windowId, WINDOW_ATTR_WIDTH);
    u16 height = Window_GetAttribute(windowId, WINDOW_ATTR_HEIGHT);

    Bg_FillTilemapRect(bg, tile, left - 1, top - 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, tile + 1, left, top - 1, width, 1, palette);
    Bg_FillTilemapRect(bg, tile + 2, left + width, top - 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, tile + 3, left - 1, top, 1, height, palette);
    Bg_FillTilemapRect(bg, tile + 5, left + width, top, 1, height, palette);
    Bg_FillTilemapRect(bg, tile + 6, left - 1, top + height, 1, 1, palette);
    Bg_FillTilemapRect(bg, tile + 7, left, top + height, width, 1, palette);
    Bg_FillTilemapRect(bg, tile + 8, left + width, top + height, 1, 1, palette);
}

// 0x0804993C
// Draws a frame over the window's outermost tiles.
void Sub_0804993C(u8 windowId, u16 tile, u8 palette)
{
    u8 bg = Window_GetAttribute(windowId, WINDOW_ATTR_BG);
    u16 left = Window_GetAttribute(windowId, WINDOW_ATTR_LEFT);
    u16 top = Window_GetAttribute(windowId, WINDOW_ATTR_TOP);
    u16 width = Window_GetAttribute(windowId, WINDOW_ATTR_WIDTH);
    u16 height = Window_GetAttribute(windowId, WINDOW_ATTR_HEIGHT);

    Bg_FillTilemapRect(bg, tile, left, top, 1, 1, palette);
    Bg_FillTilemapRect(bg, tile + 1, left + 1, top, width - 2, 1, palette);
    Bg_FillTilemapRect(bg, tile + 2, left + width - 1, top, 1, 1, palette);
    Bg_FillTilemapRect(bg, tile + 3, left, top + 1, 1, height - 2, palette);
    Bg_FillTilemapRect(bg, tile + 5, left + width - 1, top + 1, 1, height - 2, palette);
    Bg_FillTilemapRect(bg, tile + 6, left, top + height - 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, tile + 7, left + 1, top + height - 1, width - 2, 1, palette);
    Bg_FillTilemapRect(bg, tile + 8, left + width - 1, top + height - 1, 1, 1, palette);
}

// 0x08049AD8
void Sub_08049AD8(u8 windowId)
{
    u8 bg = Window_GetAttribute(windowId, WINDOW_ATTR_BG);
    u16 left = Window_GetAttribute(windowId, WINDOW_ATTR_LEFT);
    u16 top = Window_GetAttribute(windowId, WINDOW_ATTR_TOP);
    u16 width = Window_GetAttribute(windowId, WINDOW_ATTR_WIDTH);
    u16 height = Window_GetAttribute(windowId, WINDOW_ATTR_HEIGHT);

    Bg_FillTilemapRect(bg, 0, left - 1, top - 1, width + 2, height + 2, 17);
}

// ---------------------------------------------------------------- List menus

// 0x08049B74
s32 Sub_08049B74(void)
{
    return -1;
}

// 0x08049B7C
u8 Sub_08049B7C(const struct ListMenuTemplate *template, u16 scrollOffset, u16 selectedRow)
{
    u8 listId = Sub_08049E90(template, scrollOffset, selectedRow);

    Window_PutTilemap(template->windowId);
    Window_CopyToVram(template->windowId, WINDOW_COPY_TILES);
    return listId;
}

// 0x08049BA8
u8 Sub_08049BA8(const struct ListMenuTemplate *template, const struct ListMenuWindowRect *rects, u16 scrollOffset, u16 selectedRow)
{
    s32 i;
    u8 listId = Sub_08049E90(template, scrollOffset, selectedRow);

    for (i = 0; rects[i].palette != 0xFF; i++)
    {
        Window_PutRectTilemapWithPalette(template->windowId, rects[i].x, rects[i].y, rects[i].width, rects[i].height, rects[i].palette);
    }
    Window_CopyToVram(template->windowId, WINDOW_COPY_TILES);
    return listId;
}

// 0x08049BFC
s32 Sub_08049BFC(u8 listId)
{
    struct KeyState *keys = Input_GetKeyState();
    struct ListMenu *list = &gUnk_02035B58[listId];

    if (keys->pressed & A_BUTTON)
    {
        return list->template.items[list->scrollOffset + list->selectedRow].index;
    }
    else if (keys->pressed & B_BUTTON)
    {
        return LIST_MENU_B_PRESSED;
    }
    else if (keys->repeated & DPAD_UP)
    {
        Sub_0804A3E4(list, TRUE, 1, FALSE);
        return LIST_MENU_NOTHING_CHOSEN;
    }
    else if (keys->repeated & DPAD_DOWN)
    {
        Sub_0804A3E4(list, TRUE, 1, TRUE);
        return LIST_MENU_NOTHING_CHOSEN;
    }
    else
    {
        u16 pageUp;
        u16 pageDown;

        switch (list->template.scrollMultiple)
        {
        case LIST_SCROLL_PAGE_NONE:
        default:
            pageUp = 0;
            pageDown = 0;
            break;
        case LIST_SCROLL_PAGE_DPAD:
            pageUp = keys->repeated & DPAD_LEFT;
            pageDown = keys->repeated & DPAD_RIGHT;
            break;
        case LIST_SCROLL_PAGE_L_R:
            pageUp = keys->repeated & L_BUTTON;
            pageDown = keys->repeated & R_BUTTON;
            break;
        }

        if (pageUp)
        {
            Sub_0804A3E4(list, TRUE, list->template.maxShowed, FALSE);
            return LIST_MENU_NOTHING_CHOSEN;
        }
        else if (pageDown)
        {
            Sub_0804A3E4(list, TRUE, list->template.maxShowed, TRUE);
            return LIST_MENU_NOTHING_CHOSEN;
        }
        else
        {
            return LIST_MENU_NOTHING_CHOSEN;
        }
    }
}

// 0x08049CC0
void Sub_08049CC0(u8 listId, u16 *scrollOffset, u16 *selectedRow)
{
    struct ListMenu *list = &gUnk_02035B58[listId];

    if (scrollOffset != NULL)
    {
        *scrollOffset = list->scrollOffset;
    }
    if (selectedRow != NULL)
    {
        *selectedRow = list->selectedRow;
    }
    list->template.items = NULL;
}

// 0x08049CE8
void Sub_08049CE8(u8 listId)
{
    struct ListMenu *list = &gUnk_02035B58[listId];

    Window_FillPixels(list->template.windowId, PIXEL_FILL(list->template.fillValue));
    Sub_0804A034(list, list->scrollOffset, 0, list->template.maxShowed);
    Sub_0804A0EC(list);
    Window_CopyToVram(list->template.windowId, WINDOW_COPY_TILES);
}

// 0x08049D28
void Sub_08049D28(u8 listId, u8 cursorColor, u8 fillValue, u8 cursorShadowColor)
{
    struct ListMenu *list = &gUnk_02035B58[listId];

    list->template.cursorColor = cursorColor;
    list->template.fillValue = fillValue;
    list->template.cursorShadowColor = cursorShadowColor;
}

// 0x08049D68
void Sub_08049D68(u8 listId, u8 x, u8 y)
{
    struct ListMenu *list = &gUnk_02035B58[listId];

    Window_SetAttribute(list->template.windowId, WINDOW_ATTR_LEFT, x);
    Window_SetAttribute(list->template.windowId, WINDOW_ATTR_TOP, y);
}

// 0x08049DA0
// Moves the selection of a list that isn't on screen.
s32 Sub_08049DA0(const struct ListMenuTemplate *template, u32 scrollOffset, u32 selectedRow, u16 keys, u16 *newScrollOffset, u16 *newSelectedRow)
{
    struct ListMenu list;

    list.template = *template;
    list.scrollOffset = scrollOffset;
    list.selectedRow = selectedRow;
    list.unk1C = 0;
    list.unk1D = 0;

    if (keys == DPAD_UP)
    {
        Sub_0804A3E4(&list, FALSE, 1, FALSE);
    }
    if (keys == DPAD_DOWN)
    {
        Sub_0804A3E4(&list, FALSE, 1, TRUE);
    }
    if (newScrollOffset != NULL)
    {
        *newScrollOffset = list.scrollOffset;
    }
    if (newSelectedRow != NULL)
    {
        *newSelectedRow = list.selectedRow;
    }
    return LIST_MENU_NOTHING_CHOSEN;
}

// 0x08049E08
void Sub_08049E08(u8 listId, u16 *itemIndex)
{
    struct ListMenu *list = &gUnk_02035B58[listId];

    if (itemIndex != NULL)
    {
        *itemIndex = list->scrollOffset + list->selectedRow;
    }
}

// 0x08049E28
void Sub_08049E28(u8 listId, u16 *scrollOffset, u16 *selectedRow)
{
    struct ListMenu *list = &gUnk_02035B58[listId];

    if (scrollOffset != NULL)
    {
        *scrollOffset = list->scrollOffset;
    }
    if (selectedRow != NULL)
    {
        *selectedRow = list->selectedRow;
    }
}

// 0x08049E4C
u16 Sub_08049E4C(u8 listId)
{
    struct ListMenu *list = &gUnk_02035B58[listId];
    u8 lineHeight = Sub_08015A18(list->template.fontId, FONT_ATTR_LETTER_HEIGHT) + list->template.itemPadding;

    return list->selectedRow * lineHeight + list->template.upTextY;
}

// 0x08049E90
u8 Sub_08049E90(const struct ListMenuTemplate *template, u16 scrollOffset, u16 selectedRow)
{
    u8 listId;
    struct ListMenu *list;

    listId = 0;
    if (gUnk_02035B58[listId].template.items != NULL)
    {
        do
        {
            listId++;
            if (listId >= LIST_MENU_COUNT)
            {
                break;
            }
        } while (gUnk_02035B58[listId].template.items != NULL);
    }

    list = &gUnk_02035B58[listId];
    list->template = *template;
    list->scrollOffset = scrollOffset;
    list->selectedRow = selectedRow;
    list->unk1C = 0;
    list->unk1D = 0;
    list->taskId = TASK_NONE;
    list->unk1F = 0;

    gUnk_030056D0.cursorColor = list->template.cursorColor;
    gUnk_030056D0.fillValue = list->template.fillValue;
    gUnk_030056D0.cursorShadowColor = list->template.cursorShadowColor;
    gUnk_030056D0.letterSpacing = list->template.letterSpacing;
    gUnk_030056D0.fontId = list->template.fontId;
    gUnk_030056D0.enabled = FALSE;

    if (list->template.totalItems < list->template.maxShowed)
    {
        list->template.maxShowed = list->template.totalItems;
    }

    Window_FillPixels(list->template.windowId, PIXEL_FILL(list->template.fillValue));
    Sub_0804A034(list, list->scrollOffset, 0, list->template.maxShowed);
    Sub_0804A0EC(list);
    Sub_0804A4BC(list, TRUE);
    return listId;
}

// 0x08049F80
void Sub_08049F80(struct ListMenu *list, const u8 *str, u8 x, u8 y)
{
    u8 colors[3];

    if (gUnk_030056D0.enabled)
    {
        colors[0] = gUnk_030056D0.fillValue;
        colors[1] = gUnk_030056D0.cursorColor;
        colors[2] = gUnk_030056D0.cursorShadowColor;
        Sub_0802C8E8(list->template.windowId, gUnk_030056D0.fontId, x, y, gUnk_030056D0.letterSpacing, 0, colors, -1, str);
        gUnk_030056D0.enabled = FALSE;
    }
    else
    {
        colors[0] = list->template.fillValue;
        colors[1] = list->template.cursorColor;
        colors[2] = list->template.cursorShadowColor;
        Sub_0802C8E8(list->template.windowId, list->template.fontId, x, y, list->template.letterSpacing, 0, colors, -1, str);
    }
}

// 0x0804A034
void Sub_0804A034(struct ListMenu *list, u16 startIndex, u16 row, u16 count)
{
    s32 i;
    u8 x;
    u8 y;
    u8 lineHeight = Sub_08015A18(list->template.fontId, FONT_ATTR_LETTER_HEIGHT) + list->template.itemPadding;

    for (i = 0; i < count; i++)
    {
        if (list->template.items[startIndex].index != LIST_ITEM_HEADER)
        {
            x = list->template.itemX;
        }
        else
        {
            x = list->template.headerX;
        }
        y = (row + i) * lineHeight + list->template.upTextY;
        if (list->template.itemPrintFunc != NULL)
        {
            list->template.itemPrintFunc(list->template.windowId, list->template.items[startIndex].index, y);
        }
        Sub_08049F80(list, list->template.items[startIndex].label, x, y);
        startIndex++;
    }
}

// 0x0804A0EC
void Sub_0804A0EC(struct ListMenu *list)
{
    u8 lineHeight = Sub_08015A18(list->template.fontId, FONT_ATTR_LETTER_HEIGHT) + list->template.itemPadding;
    u8 x = list->template.cursorX;
    u8 y = list->selectedRow * lineHeight + list->template.upTextY;

    switch (list->template.cursorKind)
    {
    case 0:
        Sub_08049F80(list, gUnk_082CB920, x, y);
        break;
    }
}

// 0x0804A134
void Sub_0804A134(struct ListMenu *list, u16 selectedRow)
{
    switch (list->template.cursorKind)
    {
    case 0:
        {
            u8 lineHeight = Sub_08015A18(list->template.fontId, FONT_ATTR_LETTER_HEIGHT) + list->template.itemPadding;
            u8 width = CURSOR_WIDTH(list->template.fontId);
            u8 height = CURSOR_HEIGHT(list->template.fontId);

            Window_FillPixelRect(list->template.windowId, PIXEL_FILL(list->template.fillValue), list->template.cursorX,
                                 selectedRow * lineHeight + list->template.upTextY, width, height);
        }
        break;
    }
}

// 0x0804A1BC
// Returns 0 if the selection can't move, 1 if only the cursor moved and 2 if the list scrolled.
u8 Sub_0804A1BC(struct ListMenu *list, bool8 movingDown)
{
    u16 selectedRow = list->selectedRow;
    u16 scrollOffset = list->scrollOffset;
    u16 middleRow;
    u32 newScrollOffset;

    if (!movingDown)
    {
        if (list->template.maxShowed == 1)
        {
            middleRow = 0;
        }
        else
        {
            middleRow = list->template.maxShowed - ((list->template.maxShowed / 2) + (list->template.maxShowed % 2)) - 1;
        }

        if (scrollOffset == 0)
        {
            while (selectedRow != 0)
            {
                selectedRow--;
                if (list->template.items[scrollOffset + selectedRow].index != LIST_ITEM_HEADER)
                {
                    list->selectedRow = selectedRow;
                    return 1;
                }
            }
            return 0;
        }
        else
        {
            while (selectedRow > middleRow)
            {
                selectedRow--;
                if (list->template.items[scrollOffset + selectedRow].index != LIST_ITEM_HEADER)
                {
                    list->selectedRow = selectedRow;
                    return 1;
                }
            }
            newScrollOffset = scrollOffset - 1;
        }
    }
    else
    {
        if (list->template.maxShowed == 1)
        {
            middleRow = 0;
        }
        else
        {
            middleRow = (list->template.maxShowed / 2) + (list->template.maxShowed % 2);
        }

        if (scrollOffset == list->template.totalItems - list->template.maxShowed)
        {
            while (selectedRow < list->template.maxShowed - 1)
            {
                selectedRow++;
                if (list->template.items[scrollOffset + selectedRow].index != LIST_ITEM_HEADER)
                {
                    list->selectedRow = selectedRow;
                    return 1;
                }
            }
            return 0;
        }
        else
        {
            while (selectedRow < middleRow)
            {
                selectedRow++;
                if (list->template.items[scrollOffset + selectedRow].index != LIST_ITEM_HEADER)
                {
                    list->selectedRow = selectedRow;
                    return 1;
                }
            }
            newScrollOffset = scrollOffset + 1;
        }
    }

    list->selectedRow = middleRow;
    list->scrollOffset = newScrollOffset;
    return 2;
}

// 0x0804A2AC
void Sub_0804A2AC(struct ListMenu *list, u8 count, bool8 movingDown)
{
    if (count >= list->template.maxShowed)
    {
        Window_FillPixels(list->template.windowId, PIXEL_FILL(list->template.fillValue));
        Sub_0804A034(list, list->scrollOffset, 0, list->template.maxShowed);
    }
    else
    {
        u8 lineHeight = Sub_08015A18(list->template.fontId, FONT_ATTR_LETTER_HEIGHT) + list->template.itemPadding;

        if (!movingDown)
        {
            u16 y;
            u16 width;
            u16 height;

            Window_Scroll(list->template.windowId, 1, count * lineHeight, PIXEL_FILL(list->template.fillValue));
            Sub_0804A034(list, list->scrollOffset, 0, count);

            y = list->template.maxShowed * lineHeight + list->template.upTextY;
            width = Window_GetAttribute(list->template.windowId, WINDOW_ATTR_WIDTH) * 8;
            height = Window_GetAttribute(list->template.windowId, WINDOW_ATTR_HEIGHT) * 8 - y;
            Window_FillPixelRect(list->template.windowId, PIXEL_FILL(list->template.fillValue), 0, y, width, height);
        }
        else
        {
            u16 width;

            Window_Scroll(list->template.windowId, 0, count * lineHeight, PIXEL_FILL(list->template.fillValue));
            Sub_0804A034(list, list->scrollOffset + (list->template.maxShowed - count), list->template.maxShowed - count, count);

            width = Window_GetAttribute(list->template.windowId, WINDOW_ATTR_WIDTH) * 8;
            Window_FillPixelRect(list->template.windowId, PIXEL_FILL(list->template.fillValue), 0, 0, width, list->template.upTextY);
        }
    }
}

// 0x0804A3E4
bool8 Sub_0804A3E4(struct ListMenu *list, bool8 updateCursorAndCallCallback, u8 count, bool8 movingDown)
{
    u16 oldSelectedRow;
    u8 selectionChange;
    u8 i;
    u8 scrollCount;

    oldSelectedRow = list->selectedRow;
    scrollCount = 0;
    selectionChange = 0;

    for (i = 0; i < count; i++)
    {
        do
        {
            u8 result = Sub_0804A1BC(list, movingDown);

            selectionChange |= result;
            if (result != 2)
            {
                break;
            }
            scrollCount++;
        } while (list->template.items[list->scrollOffset + list->selectedRow].index == LIST_ITEM_HEADER);
    }

    if (updateCursorAndCallCallback)
    {
        switch (selectionChange)
        {
        case 0:
        default:
            return TRUE;
        case 1:
            Sub_0804A134(list, oldSelectedRow);
            Sub_0804A0EC(list);
            Sub_0804A4BC(list, FALSE);
            Window_CopyToVram(list->template.windowId, WINDOW_COPY_TILES);
            break;
        case 2:
        case 3:
            Sub_0804A134(list, oldSelectedRow);
            Sub_0804A2AC(list, scrollCount, movingDown);
            Sub_0804A0EC(list);
            Sub_0804A4BC(list, FALSE);
            Window_CopyToVram(list->template.windowId, WINDOW_COPY_TILES);
            break;
        }
    }
    return FALSE;
}

// 0x0804A4BC
void Sub_0804A4BC(struct ListMenu *list, bool8 onInit)
{
    if (list->template.moveCursorFunc != NULL)
    {
        list->template.moveCursorFunc(list->template.items[list->scrollOffset + list->selectedRow].index, onInit, list);
    }
}

// 0x0804A4E4
void Sub_0804A4E4(u8 cursorColor, u8 fillValue, u8 cursorShadowColor)
{
    gUnk_030056D0.cursorColor = cursorColor;
    gUnk_030056D0.fillValue = fillValue;
    gUnk_030056D0.cursorShadowColor = cursorShadowColor;
    gUnk_030056D0.enabled = TRUE;
}

// 0x0804A534
// The usual moveCursorFunc.
void Sub_0804A534(s32 index, bool8 onInit, struct ListMenu *list)
{
    if (!onInit)
    {
        Sub_08029E54(SOUND_MENU);
    }
}

// 0x0804A548
s32 Sub_0804A548(u8 listId, u8 attribute)
{
    struct ListMenu *list = &gUnk_02035B58[listId];

    switch (attribute)
    {
    case LIST_ATTR_MOVE_CURSOR_FUNC:
    case LIST_ATTR_MOVE_CURSOR_FUNC2:
        return (s32)list->template.moveCursorFunc;
    case LIST_ATTR_TOTAL_ITEMS:
        return list->template.totalItems;
    case LIST_ATTR_MAX_SHOWED:
        return list->template.maxShowed;
    case LIST_ATTR_WINDOW_ID:
        return list->template.windowId;
    case LIST_ATTR_HEADER_X:
        return list->template.headerX;
    case LIST_ATTR_ITEM_X:
        return list->template.itemX;
    case LIST_ATTR_CURSOR_X:
        return list->template.cursorX;
    case LIST_ATTR_UP_TEXT_Y:
        return list->template.upTextY;
    case LIST_ATTR_CURSOR_COLOR:
        return list->template.cursorColor;
    case LIST_ATTR_FILL_VALUE:
        return list->template.fillValue;
    case LIST_ATTR_CURSOR_SHADOW_COLOR:
        return list->template.cursorShadowColor;
    case LIST_ATTR_LETTER_SPACING:
        return list->template.letterSpacing;
    case LIST_ATTR_ITEM_PADDING:
        return list->template.itemPadding;
    case LIST_ATTR_SCROLL_MULTIPLE:
        return list->template.scrollMultiple;
    case LIST_ATTR_FONT_ID:
        return list->template.fontId;
    case LIST_ATTR_CURSOR_KIND:
        return list->template.cursorKind;
    }
    return -1;
}

// 0x0804A610
void Sub_0804A610(u8 listId, u8 attribute, s32 value)
{
    struct ListMenu *list = &gUnk_02035B58[listId];

    switch (attribute)
    {
    case LIST_ATTR_MOVE_CURSOR_FUNC:
    case LIST_ATTR_MOVE_CURSOR_FUNC2:
        list->template.moveCursorFunc = (void *)value;
        break;
    case LIST_ATTR_TOTAL_ITEMS:
        list->template.totalItems = value;
        break;
    case LIST_ATTR_MAX_SHOWED:
        list->template.maxShowed = value;
        break;
    case LIST_ATTR_WINDOW_ID:
        list->template.windowId = value;
        break;
    case LIST_ATTR_HEADER_X:
        list->template.headerX = value;
        break;
    case LIST_ATTR_ITEM_X:
        list->template.itemX = value;
        break;
    case LIST_ATTR_CURSOR_X:
        list->template.cursorX = value;
        break;
    case LIST_ATTR_UP_TEXT_Y:
        list->template.upTextY = value;
        break;
    case LIST_ATTR_CURSOR_COLOR:
        list->template.cursorColor = value;
        break;
    case LIST_ATTR_FILL_VALUE:
        list->template.fillValue = value;
        break;
    case LIST_ATTR_CURSOR_SHADOW_COLOR:
        list->template.cursorShadowColor = value;
        break;
    case LIST_ATTR_LETTER_SPACING:
        list->template.letterSpacing = value;
        break;
    case LIST_ATTR_ITEM_PADDING:
        list->template.itemPadding = value;
        break;
    case LIST_ATTR_SCROLL_MULTIPLE:
        list->template.scrollMultiple = value;
        break;
    case LIST_ATTR_FONT_ID:
        list->template.fontId = value;
        break;
    case LIST_ATTR_CURSOR_KIND:
        list->template.cursorKind = value;
        break;
    }
}
