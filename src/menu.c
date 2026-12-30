#include "menu.h"
#include "dma_heap.h"
#include "input.h"

// Text, window frame and menu cursor helpers on top of text.c and window.c.

#define A_BUTTON   0x0001
#define B_BUTTON   0x0002
#define DPAD_UP    0x0040
#define DPAD_DOWN  0x0080
#define DPAD_ANY   0x00F0

#define SOUND_MENU 296

// Font attributes, see Sub_08015A18
enum
{
    FONT_ATTR_LETTER_WIDTH,
    FONT_ATTR_LETTER_HEIGHT,
    FONT_ATTR_LETTER_SPACING,
    FONT_ATTR_LINE_SPACING,
    FONT_ATTR_UNK4,
    FONT_ATTR_FG_COLOR,
    FONT_ATTR_BG_COLOR,
    FONT_ATTR_SHADOW_COLOR
};

#define CURSOR_WIDTH(fontId)  Sub_08015B00(fontId, 0)
#define CURSOR_HEIGHT(fontId) Sub_08015B00(fontId, 1)

#define TILE_V_FLIP(tile) (0x800 + (tile))

// Address of the byte holding pixel (x, y); widthTiles is the surface width in tiles.
#define PIXEL_4BPP(base, x, y, widthTiles) \
    ((base) + (((x) >> 1) & 3) + (((x) >> 3) << 5) + ((((y) >> 3) * (widthTiles)) << 5) + ((u32)((y) << 29) >> 27))

static const u8 sYesNoText[] = {0x1A, 0x02, 0xFE, 0x02, 0x02, 0x04, 0xFF};    // "Yes", newline, "No"
static const u8 sCursorText[] = {0xEF, 0xFF};

void *memcpy(void *dest, const void *src, unsigned long size);
u8 Sub_08015A18(u8 fontId, u8 attribute);
u8 Sub_08015B00(u8 fontId, u8 attribute);                                           // Cursor size
void Sub_08029E54(s32 songId);                                                      // Play sound

void Sub_0802C860(u8 windowId, u8 fontId, u8 x, u8 y, const u8 *colors, u8 speed, const u8 *str)
{
    struct TextPrinterTemplate printer;

    printer.currentChar = str;
    printer.windowId = windowId;
    printer.fontId = fontId;
    printer.x = x;
    printer.y = y;
    printer.currentX = printer.x;
    printer.currentY = printer.y;
    printer.letterSpacing = Sub_08015A18(fontId, FONT_ATTR_LETTER_SPACING);
    printer.lineSpacing = Sub_08015A18(fontId, FONT_ATTR_LINE_SPACING);
    printer.unk0C_0 = 0;
    printer.fgColor = colors[1];
    printer.bgColor = colors[0];
    printer.shadowColor = colors[2];
    Text_AddPrinter(&printer, speed, NULL);
}

void Sub_0802C8E8(u8 windowId, u8 fontId, u8 x, u8 y, u8 letterSpacing, u8 lineSpacing, const u8 *colors, s8 speed, const u8 *str)
{
    struct TextPrinterTemplate printer;

    printer.currentChar = str;
    printer.windowId = windowId;
    printer.fontId = fontId;
    printer.x = x;
    printer.y = y;
    printer.currentX = printer.x;
    printer.currentY = printer.y;
    printer.letterSpacing = letterSpacing;
    printer.lineSpacing = lineSpacing;
    printer.unk0C_0 = 0;
    printer.fgColor = colors[1];
    printer.bgColor = colors[0];
    printer.shadowColor = colors[2];
    Text_AddPrinter(&printer, speed, NULL);
}

void Sub_0802C970(u8 windowId, u8 fontId, const u8 *str, u8 x, u8 y, u8 speed, TextPrinterCallback callback, u8 letterSpacing, u8 lineSpacing)
{
    struct TextPrinterTemplate printer;

    printer.currentChar = str;
    printer.windowId = windowId;
    printer.fontId = fontId;
    printer.x = x;
    printer.y = y;
    printer.currentX = x;
    printer.currentY = y;
    printer.letterSpacing = letterSpacing;
    printer.lineSpacing = lineSpacing;
    printer.unk0C_0 = 0;
    printer.fgColor = Sub_08015A18(fontId, FONT_ATTR_FG_COLOR);
    printer.bgColor = Sub_08015A18(fontId, FONT_ATTR_BG_COLOR);
    printer.shadowColor = Sub_08015A18(fontId, FONT_ATTR_SHADOW_COLOR);
    Text_AddPrinter(&printer, speed, callback);
}

// Like Blit_CopyRect4Bpp, but only writes halfwords, so that dst can be in VRAM
void Sub_0802CA20(const struct Bitmap *src, struct Bitmap *dst, u16 srcX, u16 srcY, u16 dstX, u16 dstY, u16 width, u16 height)
{
    s32 sy, dy, sx, dx;
    s32 xEnd;
    s32 yEnd;
    s32 srcWidthTiles;
    s32 dstWidthTiles;
    const u8 *srcPixel;
    u8 *dstPixel;
    u16 value;

    if (dst->width - dstX < width)
        xEnd = dst->width - dstX + srcX;
    else
        xEnd = width + srcX;

    if (dst->height - dstY < height)
        yEnd = srcY + dst->height - dstY;
    else
        yEnd = srcY + height;

    srcWidthTiles = (src->width + (src->width & 7)) >> 3;
    dstWidthTiles = (dst->width + (dst->width & 7)) >> 3;

    for (sy = srcY, dy = dstY; sy < yEnd; sy++, dy++)
    {
        for (sx = srcX, dx = dstX; sx < xEnd; sx++, dx++)
        {
            srcPixel = PIXEL_4BPP(src->pixels, sx, sy, srcWidthTiles);
            dstPixel = PIXEL_4BPP(dst->pixels, dx, dy, dstWidthTiles);
            if ((u32)dstPixel & 1)
            {
                dstPixel--;
                if (dx & 1)
                {
                    value = *(vu16 *)dstPixel & 0x0FFF;
                    if (sx & 1)
                        value |= (*srcPixel & 0xF0) << 8;
                    else
                        value |= (*srcPixel & 0x0F) << 12;
                }
                else
                {
                    value = *(vu16 *)dstPixel & 0xF0FF;
                    if (sx & 1)
                        value |= (*srcPixel & 0xF0) << 4;
                    else
                        value |= (*srcPixel & 0x0F) << 8;
                }
            }
            else
            {
                if (dx & 1)
                {
                    value = *(vu16 *)dstPixel & 0xFF0F;
                    if (sx & 1)
                        value |= *srcPixel & 0xF0;
                    else
                        value |= (*srcPixel & 0x0F) << 4;
                }
                else
                {
                    value = *(vu16 *)dstPixel & 0xFFF0;
                    if (sx & 1)
                        value |= (*srcPixel & 0xF0) >> 4;
                    else
                        value |= *srcPixel & 0x0F;
                }
            }
            *(vu16 *)dstPixel = value;
        }
    }
}

void Sub_0802CBFC(u8 windowId, u8 copyToVram, u16 tile, u8 palette)
{
    gFrameTile = tile;
    gFramePalette = palette;
    Window_Call(windowId, Sub_0802CC94);
    Window_FillPixels(windowId, 0xFF);
    Window_PutTilemap(windowId);
    if (copyToVram == TRUE)
        Window_CopyToVram(windowId, WINDOW_COPY_BOTH);
}

void Sub_0802CC44(u8 windowId, u8 copyToVram, u16 tile)
{
    gFrameTile = tile;
    gFramePalette = Window_GetAttribute(windowId, WINDOW_ATTR_PALETTE);
    Window_Call(windowId, Sub_0802CC94);
    Window_FillPixels(windowId, 0xFF);
    Window_PutTilemap(windowId);
    if (copyToVram == TRUE)
        Window_CopyToVram(windowId, WINDOW_COPY_BOTH);
}

// Message box frame; the lower half is the upper half flipped
void Sub_0802CC94(u8 bg, u8 left, u8 top, u8 width, u8 height, u8 palette)
{
    Bg_FillTilemapRect(bg, gFrameTile, left - 2, top - 1, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 1, left - 1, top - 1, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 2, left, top - 1, width, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 3, left + width, top - 1, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 4, left + width + 1, top - 1, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 5, left - 2, top, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 6, left - 1, top, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 8, left + width, top, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 9, left + width + 1, top, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 10, left - 2, top + 1, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 11, left - 1, top + 1, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 12, left + width, top + 1, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 13, left + width + 1, top + 1, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, TILE_V_FLIP(gFrameTile + 10), left - 2, top + 2, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, TILE_V_FLIP(gFrameTile + 11), left - 1, top + 2, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, TILE_V_FLIP(gFrameTile + 12), left + width, top + 2, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, TILE_V_FLIP(gFrameTile + 13), left + width + 1, top + 2, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, TILE_V_FLIP(gFrameTile + 5), left - 2, top + 3, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, TILE_V_FLIP(gFrameTile + 6), left - 1, top + 3, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, TILE_V_FLIP(gFrameTile + 8), left + width, top + 3, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, TILE_V_FLIP(gFrameTile + 9), left + width + 1, top + 3, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, TILE_V_FLIP(gFrameTile), left - 2, top + 4, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, TILE_V_FLIP(gFrameTile + 1), left - 1, top + 4, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, TILE_V_FLIP(gFrameTile + 2), left, top + 4, width, 1, gFramePalette);
    Bg_FillTilemapRect(bg, TILE_V_FLIP(gFrameTile + 3), left + width, top + 4, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, TILE_V_FLIP(gFrameTile + 4), left + width + 1, top + 4, 1, 1, gFramePalette);
}

void Sub_0802D098(u8 windowId, u8 copyToVram)
{
    Window_Call(windowId, Sub_0802D0D0);
    Window_FillPixels(windowId, 0);
    Window_ClearTilemap(windowId);
    if (copyToVram == TRUE)
        Window_CopyToVram(windowId, WINDOW_COPY_BOTH);
}

void Sub_0802D0D0(u8 bg, u8 left, u8 top, u8 width, u8 height, u8 palette)
{
    Bg_FillTilemapRect(bg, 0, left - 2, top - 1, width + 4, height + 2, 0);
}

void Sub_0802D120(u8 windowId, u8 copyToVram, u16 tile, u8 palette)
{
    gFrameTile = tile;
    gFramePalette = palette;
    Window_Call(windowId, Sub_0802D1B8);
    Window_FillPixels(windowId, 0xFF);
    Window_PutTilemap(windowId);
    if (copyToVram == TRUE)
        Window_CopyToVram(windowId, WINDOW_COPY_BOTH);
}

void Sub_0802D168(u8 windowId, u8 copyToVram, u16 tile)
{
    gFrameTile = tile;
    gFramePalette = Window_GetAttribute(windowId, WINDOW_ATTR_PALETTE);
    Window_Call(windowId, Sub_0802D1B8);
    Window_FillPixels(windowId, 0xFF);
    Window_PutTilemap(windowId);
    if (copyToVram == TRUE)
        Window_CopyToVram(windowId, WINDOW_COPY_BOTH);
}

// Plain window frame
void Sub_0802D1B8(u8 bg, u8 left, u8 top, u8 width, u8 height, u8 palette)
{
    Bg_FillTilemapRect(bg, gFrameTile, left - 1, top - 1, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 1, left, top - 1, width, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 2, left + width, top - 1, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 3, left - 1, top, 1, height, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 5, left + width, top, 1, height, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 6, left - 1, top + height, 1, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 7, left, top + height, width, 1, gFramePalette);
    Bg_FillTilemapRect(bg, gFrameTile + 8, left + width, top + height, 1, 1, gFramePalette);
}

void Sub_0802D310(u8 windowId, u8 copyToVram)
{
    Window_Call(windowId, Sub_0802D348);
    Window_FillPixels(windowId, 0);
    Window_ClearTilemap(windowId);
    if (copyToVram == TRUE)
        Window_CopyToVram(windowId, WINDOW_COPY_BOTH);
}

void Sub_0802D348(u8 bg, u8 left, u8 top, u8 width, u8 height, u8 palette)
{
    Bg_FillTilemapRect(bg, 0, left - 1, top - 1, width + 2, height + 2, 0);
}

u8 Sub_0802D390(u8 windowId, u8 fontId, u8 left, u8 top, u8 optionHeight, u8 optionCount, u8 initialPos, u8 selectMuted)
{
    s32 pos;

    gMenu.left = left;
    gMenu.top = top;
    gMenu.minCursorPos = 0;
    gMenu.maxCursorPos = optionCount - 1;
    gMenu.windowId = windowId;
    gMenu.fontId = fontId;
    gMenu.optionHeight = optionHeight;
    gMenu.selectMuted = selectMuted;

    pos = initialPos;
    if (pos < 0 || pos > gMenu.maxCursorPos)
        gMenu.cursorPos = 0;
    else
        gMenu.cursorPos = pos;
    Sub_0802D52C(0);
    return gMenu.cursorPos;
}

u8 Sub_0802D3F4(u8 windowId, u8 fontId, u8 left, u8 top, u8 optionHeight, u8 optionCount, u8 initialPos)
{
    return Sub_0802D390(windowId, fontId, left, top, optionHeight, optionCount, initialPos, FALSE);
}

u8 Sub_0802D434(u8 windowId, u8 fontId, u8 left, u8 top, u8 optionCount, u8 initialPos)
{
    u8 optionHeight = CURSOR_HEIGHT(fontId);

    return Sub_0802D3F4(windowId, fontId, left, top, optionHeight, optionCount, initialPos);
}

void Sub_0802D490(u8 oldPos, u8 newPos)
{
    u8 cursor[sizeof(sCursorText)];
    u8 width;
    u8 height;

    memcpy(cursor, sCursorText, sizeof(cursor));
    width = CURSOR_WIDTH(gMenu.fontId);
    height = CURSOR_HEIGHT(gMenu.fontId);
    Window_FillPixelRect(gMenu.windowId, 0xFF, gMenu.left, gMenu.optionHeight * oldPos + gMenu.top, width, height);
    Text_Print(gMenu.windowId, gMenu.fontId, cursor, gMenu.left, gMenu.optionHeight * newPos + gMenu.top, TEXT_SPEED_INSTANT, NULL);
}

// Move the cursor, wrapping around at the ends
u8 Sub_0802D52C(s8 delta)
{
    u8 oldPos = gMenu.cursorPos;
    s32 newPos = gMenu.cursorPos + delta;

    if (newPos < gMenu.minCursorPos)
        gMenu.cursorPos = gMenu.maxCursorPos;
    else if (newPos > gMenu.maxCursorPos)
        gMenu.cursorPos = gMenu.minCursorPos;
    else
        gMenu.cursorPos += delta;

    Sub_0802D490(oldPos, gMenu.cursorPos);
    return gMenu.cursorPos;
}

// Move the cursor, stopping at the ends
u8 Sub_0802D570(s8 delta)
{
    u8 oldPos = gMenu.cursorPos;
    s32 newPos = gMenu.cursorPos + delta;

    if (newPos < gMenu.minCursorPos)
        gMenu.cursorPos = gMenu.minCursorPos;
    else if (newPos > gMenu.maxCursorPos)
        gMenu.cursorPos = gMenu.maxCursorPos;
    else
        gMenu.cursorPos += delta;

    Sub_0802D490(oldPos, gMenu.cursorPos);
    return gMenu.cursorPos;
}

u8 Sub_0802D5B4(void)
{
    return gMenu.cursorPos;
}

s8 Sub_0802D5C0(void)
{
    struct KeyState *keys = Input_GetKeyState();

    if (keys->pressed & A_BUTTON)
    {
        if (!gMenu.selectMuted)
            Sub_08029E54(SOUND_MENU);
        return gMenu.cursorPos;
    }
    else if (keys->pressed & B_BUTTON)
    {
        return MENU_B_PRESSED;
    }
    else if (keys->pressed & DPAD_UP)
    {
        Sub_08029E54(SOUND_MENU);
        Sub_0802D52C(-1);
        return MENU_NOTHING_CHOSEN;
    }
    else if (keys->pressed & DPAD_DOWN)
    {
        Sub_08029E54(SOUND_MENU);
        Sub_0802D52C(1);
        return MENU_NOTHING_CHOSEN;
    }
    return MENU_NOTHING_CHOSEN;
}

s8 Sub_0802D630(void)
{
    struct KeyState *keys = Input_GetKeyState();
    u8 oldPos = gMenu.cursorPos;

    if (keys->pressed & A_BUTTON)
    {
        if (!gMenu.selectMuted)
            Sub_08029E54(SOUND_MENU);
        return gMenu.cursorPos;
    }
    else if (keys->pressed & B_BUTTON)
    {
        return MENU_B_PRESSED;
    }
    else if (keys->pressed & DPAD_UP)
    {
        if (oldPos != Sub_0802D570(-1))
            Sub_08029E54(SOUND_MENU);
        return MENU_NOTHING_CHOSEN;
    }
    else if (keys->pressed & DPAD_DOWN)
    {
        if (oldPos != Sub_0802D570(1))
            Sub_08029E54(SOUND_MENU);
        return MENU_NOTHING_CHOSEN;
    }
    return MENU_NOTHING_CHOSEN;
}

s8 Sub_0802D6B0(void)
{
    struct KeyState *keys = Input_GetKeyState();

    if (keys->pressed & A_BUTTON)
    {
        if (!gMenu.selectMuted)
            Sub_08029E54(SOUND_MENU);
        return gMenu.cursorPos;
    }
    else if (keys->pressed & B_BUTTON)
    {
        return MENU_B_PRESSED;
    }
    else if ((keys->repeated & DPAD_ANY) == DPAD_UP)
    {
        Sub_08029E54(SOUND_MENU);
        Sub_0802D52C(-1);
        return MENU_NOTHING_CHOSEN;
    }
    else if ((keys->repeated & DPAD_ANY) == DPAD_DOWN)
    {
        Sub_08029E54(SOUND_MENU);
        Sub_0802D52C(1);
        return MENU_NOTHING_CHOSEN;
    }
    return MENU_NOTHING_CHOSEN;
}

s8 Sub_0802D720(void)
{
    struct KeyState *keys = Input_GetKeyState();
    u8 oldPos = gMenu.cursorPos;

    if (keys->pressed & A_BUTTON)
    {
        if (!gMenu.selectMuted)
            Sub_08029E54(SOUND_MENU);
        return gMenu.cursorPos;
    }
    else if (keys->pressed & B_BUTTON)
    {
        return MENU_B_PRESSED;
    }
    else if ((keys->repeated & DPAD_ANY) == DPAD_UP)
    {
        if (oldPos != Sub_0802D570(-1))
            Sub_08029E54(SOUND_MENU);
        return MENU_NOTHING_CHOSEN;
    }
    else if ((keys->repeated & DPAD_ANY) == DPAD_DOWN)
    {
        if (oldPos != Sub_0802D570(1))
            Sub_08029E54(SOUND_MENU);
        return MENU_NOTHING_CHOSEN;
    }
    return MENU_NOTHING_CHOSEN;
}

void Sub_0802D7A0(u8 windowId, u8 fontId, u8 x, u8 y, u8 lineHeight, u8 count, const struct MenuAction *actions)
{
    u8 i;

    for (i = 0; i < count; i++)
        Text_Print(windowId, fontId, actions[i].text, x, lineHeight * i + y, TEXT_SPEED_NO_COPY, NULL);
    Window_CopyToVram(windowId, WINDOW_COPY_TILES);
}

void Sub_0802D81C(u8 windowId, u8 fontId, u8 x, u8 y, u8 lineHeight, u8 count, const struct MenuAction *actions, u8 letterSpacing, u8 lineSpacing)
{
    u8 i;

    for (i = 0; i < count; i++)
        Sub_0802C970(windowId, fontId, actions[i].text, x, lineHeight * i + y, TEXT_SPEED_NO_COPY, NULL, letterSpacing, lineSpacing);
    Window_CopyToVram(windowId, WINDOW_COPY_TILES);
}

void Sub_0802D8B4(u8 windowId, u8 fontId, u8 lineHeight, u8 count, const struct MenuAction *actions)
{
    Sub_0802D7A0(windowId, fontId, Sub_08015A18(fontId, FONT_ATTR_LETTER_WIDTH), 0, lineHeight, count, actions);
}

void Sub_0802D904(u8 windowId, u8 fontId, u8 x, u8 y, u8 letterSpacing, u8 lineHeight, u8 count, const struct MenuAction *actions, const u8 *actionIds)
{
    struct TextPrinterTemplate printer;
    u8 i;

    printer.windowId = windowId;
    printer.fontId = fontId;
    printer.fgColor = Sub_08015A18(fontId, FONT_ATTR_FG_COLOR);
    printer.bgColor = Sub_08015A18(fontId, FONT_ATTR_BG_COLOR);
    printer.shadowColor = Sub_08015A18(fontId, FONT_ATTR_SHADOW_COLOR);
    printer.unk0C_0 = Sub_08015A18(fontId, FONT_ATTR_UNK4);
    printer.letterSpacing = letterSpacing;
    printer.lineSpacing = Sub_08015A18(fontId, FONT_ATTR_LINE_SPACING);
    printer.x = x;
    printer.currentX = x;

    for (i = 0; i < count; i++)
    {
        printer.currentChar = actions[actionIds[i]].text;
        printer.y = lineHeight * i + y;
        printer.currentY = printer.y;
        Text_AddPrinter(&printer, TEXT_SPEED_NO_COPY, NULL);
    }
    Window_CopyToVram(windowId, WINDOW_COPY_TILES);
}

void Sub_0802DA18(u8 windowId, u8 fontId, u8 lineHeight, u8 count, const struct MenuAction *actions, const u8 *actionIds)
{
    Sub_0802D904(windowId, fontId, Sub_08015A18(fontId, FONT_ATTR_LETTER_WIDTH), 0, Sub_08015A18(fontId, FONT_ATTR_LETTER_SPACING), lineHeight, count, actions, actionIds);
}

struct WindowTemplate Sub_0802DA84(u8 bg, u8 left, u8 top, u8 width, u8 height, u8 palette, u16 baseTile)
{
    struct WindowTemplate window;

    window.bg = bg;
    window.left = left;
    window.top = top;
    window.width = width;
    window.height = height;
    window.palette = palette;
    window.baseTile = baseTile;
    return window;
}

u16 Sub_0802DB38(u8 bg, u8 left, u8 top, u8 width, u8 height, u8 palette, u16 baseTile)
{
    struct WindowTemplate window = Sub_0802DA84(bg, left, top, width, height, palette, baseTile);

    return Window_Add(&window);
}

void Sub_0802DB94(const struct WindowTemplate *window, u8 fontId, u8 left, u8 top, u16 frameTile, u8 framePalette)
{
    struct TextPrinterTemplate printer;

    gYesNoWindowId = Window_Add(window);
    Sub_0802D120(gYesNoWindowId, TRUE, frameTile, framePalette);

    printer.currentChar = sYesNoText;
    printer.windowId = gYesNoWindowId;
    printer.fontId = fontId;
    printer.x = Sub_08015A18(fontId, FONT_ATTR_LETTER_WIDTH) + left;
    printer.y = top;
    printer.currentX = printer.x;
    printer.currentY = printer.y;
    printer.fgColor = Sub_08015A18(fontId, FONT_ATTR_FG_COLOR);
    printer.bgColor = Sub_08015A18(fontId, FONT_ATTR_BG_COLOR);
    printer.shadowColor = Sub_08015A18(fontId, FONT_ATTR_SHADOW_COLOR);
    printer.unk0C_0 = Sub_08015A18(fontId, FONT_ATTR_UNK4);
    printer.letterSpacing = Sub_08015A18(fontId, FONT_ATTR_LETTER_SPACING);
    printer.lineSpacing = Sub_08015A18(fontId, FONT_ATTR_LINE_SPACING);
    Text_AddPrinter(&printer, TEXT_SPEED_NO_COPY, NULL);

    Sub_0802D3F4(gYesNoWindowId, fontId, left, top, Sub_08015A18(fontId, FONT_ATTR_LETTER_HEIGHT) + top, 2, 0);
}

void Sub_0802DCD0(const struct WindowTemplate *window, u8 fontId, u16 frameTile, u8 framePalette)
{
    Sub_0802DB94(window, fontId, 0, 0, frameTile, framePalette);
}

s8 Sub_0802DCF4(void)
{
    s8 result = Sub_0802D630();

    if (result != MENU_NOTHING_CHOSEN)
        Sub_0802DD14();
    return result;
}

void Sub_0802DD14(void)
{
    Sub_0802D310(gYesNoWindowId, TRUE);
    Window_Remove(gYesNoWindowId);
}

void Sub_0802DD30(u8 windowId, u8 fontId, u8 itemWidth, u8 itemHeight, u8 columns, u8 rows, const struct MenuAction *actions)
{
    u8 left = Sub_08015A18(fontId, FONT_ATTR_LETTER_WIDTH);
    u8 i, j;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < columns; j++)
            Text_Print(windowId, fontId, actions[i * columns + j].text, itemWidth * j + left, itemHeight * i, TEXT_SPEED_NO_COPY, NULL);
    }
    Window_CopyToVram(windowId, WINDOW_COPY_TILES);
}

void Sub_0802DDE4(u8 windowId, u8 fontId, u8 itemWidth, u8 itemHeight, u8 columns, u8 rows, const struct MenuAction *actions, const u8 *actionIds)
{
    u8 left = Sub_08015A18(fontId, FONT_ATTR_LETTER_WIDTH);
    u8 i, j;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < columns; j++)
            Text_Print(windowId, fontId, actions[actionIds[i * columns + j]].text, itemWidth * j + left, itemHeight * i, TEXT_SPEED_NO_COPY, NULL);
    }
    Window_CopyToVram(windowId, WINDOW_COPY_TILES);
}

u8 Sub_0802DE9C(u8 windowId, u8 fontId, u8 left, u8 top, u8 optionWidth, u8 optionHeight, u8 columns, u8 rows, u8 optionCount, u8 initialPos)
{
    s32 pos;

    gMenu.left = left;
    gMenu.top = top;
    gMenu.minCursorPos = 0;
    gMenu.maxCursorPos = optionCount - 1;
    gMenu.windowId = windowId;
    gMenu.fontId = fontId;
    gMenu.optionWidth = optionWidth;
    gMenu.optionHeight = optionHeight;
    gMenu.columns = columns;
    gMenu.rows = rows;

    pos = initialPos;
    if (pos < 0 || pos > gMenu.maxCursorPos)
        gMenu.cursorPos = 0;
    else
        gMenu.cursorPos = pos;
    Sub_0802E084(0, 0);
    return gMenu.cursorPos;
}

u8 Sub_0802DF18(u8 windowId, u8 fontId, u8 left, u8 top, u8 optionWidth, u8 columns, u8 rows, u8 initialPos)
{
    u8 optionHeight = CURSOR_HEIGHT(fontId);
    u8 optionCount = columns * rows;

    return Sub_0802DE9C(windowId, fontId, left, top, optionWidth, optionHeight, columns, rows, optionCount, initialPos);
}

void Sub_0802DFA4(u8 oldPos, u8 newPos)
{
    u8 cursor[sizeof(sCursorText)];
    u8 width, height;
    u8 x, y;

    memcpy(cursor, sCursorText, sizeof(cursor));
    width = CURSOR_WIDTH(gMenu.fontId);
    height = CURSOR_HEIGHT(gMenu.fontId);
    x = oldPos % gMenu.columns * gMenu.optionWidth + gMenu.left;
    y = oldPos / gMenu.columns * gMenu.optionHeight + gMenu.top;
    Window_FillPixelRect(gMenu.windowId, 0xFF, x, y, width, height);
    x = newPos % gMenu.columns * gMenu.optionWidth + gMenu.left;
    y = newPos / gMenu.columns * gMenu.optionHeight + gMenu.top;
    Text_Print(gMenu.windowId, gMenu.fontId, cursor, x, y, TEXT_SPEED_INSTANT, NULL);
}

// Move the cursor in a grid, wrapping around at the edges
u8 Sub_0802E084(s8 deltaX, s8 deltaY)
{
    u8 oldPos = gMenu.cursorPos;

    if (deltaX != 0)
    {
        if (gMenu.cursorPos % gMenu.columns + deltaX < 0)
            gMenu.cursorPos += gMenu.columns - 1;
        else if (gMenu.cursorPos % gMenu.columns + deltaX >= gMenu.columns)
            gMenu.cursorPos = gMenu.cursorPos / gMenu.columns * gMenu.columns;
        else
            gMenu.cursorPos += deltaX;
    }

    if (deltaY != 0)
    {
        if (gMenu.cursorPos / gMenu.columns + deltaY < 0)
            gMenu.cursorPos += gMenu.columns * (gMenu.rows - 1);
        else if (gMenu.cursorPos / gMenu.columns + deltaY >= gMenu.rows)
            gMenu.cursorPos -= gMenu.columns * (gMenu.rows - 1);
        else
            gMenu.cursorPos += gMenu.columns * deltaY;
    }

    if (gMenu.cursorPos > gMenu.maxCursorPos)
    {
        gMenu.cursorPos = oldPos;
        return gMenu.cursorPos;
    }
    else
    {
        Sub_0802DFA4(oldPos, gMenu.cursorPos);
        return gMenu.cursorPos;
    }
}

// Move the cursor in a grid, stopping at the edges
u8 Sub_0802E148(s8 deltaX, s8 deltaY)
{
    u8 oldPos = gMenu.cursorPos;

    if (deltaX != 0)
    {
        if (gMenu.cursorPos % gMenu.columns + deltaX >= 0 && gMenu.cursorPos % gMenu.columns + deltaX < gMenu.columns)
            gMenu.cursorPos += deltaX;
    }

    if (deltaY != 0)
    {
        if (gMenu.cursorPos / gMenu.columns + deltaY >= 0 && gMenu.cursorPos / gMenu.columns + deltaY < gMenu.rows)
            gMenu.cursorPos += gMenu.columns * deltaY;
    }

    if (gMenu.cursorPos > gMenu.maxCursorPos)
    {
        gMenu.cursorPos = oldPos;
        return gMenu.cursorPos;
    }
    else
    {
        Sub_0802DFA4(oldPos, gMenu.cursorPos);
        return gMenu.cursorPos;
    }
}

s8 Sub_0802E1D4(void)
{
    struct KeyState *keys = Input_GetKeyState();

    if (keys->pressed & A_BUTTON)
    {
        Sub_08029E54(SOUND_MENU);
        return gMenu.cursorPos;
    }
    else if (keys->pressed & B_BUTTON)
    {
        return MENU_B_PRESSED;
    }
    else if (keys->pressed & DPAD_UP)
    {
        Sub_08029E54(SOUND_MENU);
        Sub_0802E084(0, -1);
        return MENU_NOTHING_CHOSEN;
    }
    else if (keys->pressed & DPAD_DOWN)
    {
        Sub_08029E54(SOUND_MENU);
        Sub_0802E084(0, 1);
        return MENU_NOTHING_CHOSEN;
    }
    return MENU_NOTHING_CHOSEN;
}

s8 Sub_0802E244(void)
{
    struct KeyState *keys = Input_GetKeyState();
    u8 oldPos = gMenu.cursorPos;

    if (keys->pressed & A_BUTTON)
    {
        Sub_08029E54(SOUND_MENU);
        return gMenu.cursorPos;
    }
    else if (keys->pressed & B_BUTTON)
    {
        return MENU_B_PRESSED;
    }
    else if (keys->pressed & DPAD_UP)
    {
        if (oldPos != Sub_0802E148(0, -1))
            Sub_08029E54(SOUND_MENU);
        return MENU_NOTHING_CHOSEN;
    }
    else if (keys->pressed & DPAD_DOWN)
    {
        if (oldPos != Sub_0802E148(0, 1))
            Sub_08029E54(SOUND_MENU);
        return MENU_NOTHING_CHOSEN;
    }
    return MENU_NOTHING_CHOSEN;
}

s8 Sub_0802E2C0(void)
{
    struct KeyState *keys = Input_GetKeyState();

    if (keys->pressed & A_BUTTON)
    {
        Sub_08029E54(SOUND_MENU);
        return gMenu.cursorPos;
    }
    else if (keys->pressed & B_BUTTON)
    {
        return MENU_B_PRESSED;
    }
    else if ((keys->repeated & DPAD_ANY) == DPAD_UP)
    {
        Sub_08029E54(SOUND_MENU);
        Sub_0802E084(0, -1);
        return MENU_NOTHING_CHOSEN;
    }
    else if ((keys->repeated & DPAD_ANY) == DPAD_DOWN)
    {
        Sub_08029E54(SOUND_MENU);
        Sub_0802E084(0, 1);
        return MENU_NOTHING_CHOSEN;
    }
    return MENU_NOTHING_CHOSEN;
}

s8 Sub_0802E32C(void)
{
    struct KeyState *keys = Input_GetKeyState();
    u8 oldPos = gMenu.cursorPos;

    if (keys->pressed & A_BUTTON)
    {
        Sub_08029E54(SOUND_MENU);
        return gMenu.cursorPos;
    }
    else if (keys->pressed & B_BUTTON)
    {
        return MENU_B_PRESSED;
    }
    else if ((keys->repeated & DPAD_ANY) == DPAD_UP)
    {
        if (oldPos != Sub_0802E148(0, -1))
            Sub_08029E54(SOUND_MENU);
        return MENU_NOTHING_CHOSEN;
    }
    else if ((keys->repeated & DPAD_ANY) == DPAD_DOWN)
    {
        if (oldPos != Sub_0802E148(0, 1))
            Sub_08029E54(SOUND_MENU);
        return MENU_NOTHING_CHOSEN;
    }
    return MENU_NOTHING_CHOSEN;
}
