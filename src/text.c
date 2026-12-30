#include "global.h"
#include "text.h"
#include "window.h"

// 0x080FAB70 - maps four 2bpp pixels to their entry in gGlyphRowColors (color 3 is drawn as color 0)
static const u8 sGlyphRowIndex[256] =
{
     0,  1,  2,  0,  3,  4,  5,  3,  6,  7,  8,  6,  0,  1,  2,  0,
     9, 10, 11,  9, 12, 13, 14, 12, 15, 16, 17, 15,  9, 10, 11,  9,
    18, 19, 20, 18, 21, 22, 23, 21, 24, 25, 26, 24, 18, 19, 20, 18,
     0,  1,  2,  0,  3,  4,  5,  3,  6,  7,  8,  6,  0,  1,  2,  0,
    27, 28, 29, 27, 30, 31, 32, 30, 33, 34, 35, 33, 27, 28, 29, 27,
    36, 37, 38, 36, 39, 40, 41, 39, 42, 43, 44, 42, 36, 37, 38, 36,
    45, 46, 47, 45, 48, 49, 50, 48, 51, 52, 53, 51, 45, 46, 47, 45,
    27, 28, 29, 27, 30, 31, 32, 30, 33, 34, 35, 33, 27, 28, 29, 27,
    54, 55, 56, 54, 57, 58, 59, 57, 60, 61, 62, 60, 54, 55, 56, 54,
    63, 64, 65, 63, 66, 67, 68, 66, 69, 70, 71, 69, 63, 64, 65, 63,
    72, 73, 74, 72, 75, 76, 77, 75, 78, 79, 80, 78, 72, 73, 74, 72,
    54, 55, 56, 54, 57, 58, 59, 57, 60, 61, 62, 60, 54, 55, 56, 54,
     0,  1,  2,  0,  3,  4,  5,  3,  6,  7,  8,  6,  0,  1,  2,  0,
     9, 10, 11,  9, 12, 13, 14, 12, 15, 16, 17, 15,  9, 10, 11,  9,
    18, 19, 20, 18, 21, 22, 23, 21, 24, 25, 26, 24, 18, 19, 20, 18,
     0,  1,  2,  0,  3,  4,  5,  3,  6,  7,  8,  6,  0,  1,  2,  0,
};

// 0x08004224
void Text_SetFonts(const struct Font *fonts)
{
    gFonts = fonts;
}

// 0x08004230
void Text_DeactivateAllPrinters(void)
{
    s32 i;

    for (i = 0; i < TEXT_PRINTER_COUNT; i++)
        gTextPrinters[i].active = FALSE;
}

// 0x0800424C
u16 Text_Print(u8 windowId, u8 fontId, const u8 *str, u8 x, u8 y, u8 speed, TextPrinterCallback callback)
{
    struct TextPrinterTemplate template;

    template.currentChar = str;
    template.windowId = windowId;
    template.fontId = fontId;
    template.x = x;
    template.y = y;
    template.currentX = x;
    template.currentY = y;
    template.letterSpacing = gFonts[fontId].letterSpacing;
    template.lineSpacing = gFonts[fontId].lineSpacing;
    template.unk0C_0 = gFonts[fontId].unk08_0;
    template.fgColor = gFonts[fontId].fgColor;
    template.bgColor = gFonts[fontId].bgColor;
    template.shadowColor = gFonts[fontId].shadowColor;
    return Text_AddPrinter(&template, speed, callback);
}

// 0x080042F8
bool32 Text_AddPrinter(const struct TextPrinterTemplate *template, u8 speed, TextPrinterCallback callback)
{
    s32 i;
    u16 j;

    if (gFonts == NULL)
        return FALSE;

    gTempTextPrinter.active = TRUE;
    gTempTextPrinter.state = 0;
    gTempTextPrinter.textSpeed = speed;
    gTempTextPrinter.delayCounter = 0;
    gTempTextPrinter.scrollDistance = 0;

    for (i = 0; i < 7; i++)
        gTempTextPrinter.fontState[i] = 0;

    gTempTextPrinter.template = *template;
    gTempTextPrinter.callback = callback;

    Text_SetColors(template->fgColor, template->bgColor, template->shadowColor);

    if (speed != TEXT_SPEED_NO_COPY && speed != TEXT_SPEED_INSTANT)
    {
        gTempTextPrinter.textSpeed--;
        gTextPrinters[template->windowId] = gTempTextPrinter;
    }
    else
    {
        gTempTextPrinter.textSpeed = 0;

        for (j = 0; j < 0x400; j++)
        {
            if (Text_RenderFont(&gTempTextPrinter) == TEXT_RENDER_FINISH)
                break;
        }

        if (speed != TEXT_SPEED_NO_COPY)
            Window_CopyToVram(gTempTextPrinter.template.windowId, WINDOW_COPY_TILES);

        gTextPrinters[template->windowId].active = FALSE;
    }
    return TRUE;
}

// 0x080043D8
void Text_RunPrinters(void)
{
    s32 i;

    for (i = 0; i < TEXT_PRINTER_COUNT; i++)
    {
        if (gTextPrinters[i].active)
        {
            u16 result = Text_RenderFont(&gTextPrinters[i]);

            switch (result)
            {
            case TEXT_RENDER_PRINT:
                Window_CopyToVram(gTextPrinters[i].template.windowId, WINDOW_COPY_TILES);
                // fallthrough
            case TEXT_RENDER_UPDATE:
                if (gTextPrinters[i].callback != NULL)
                    gTextPrinters[i].callback(&gTextPrinters[i].template, result);
                break;
            case TEXT_RENDER_FINISH:
                gTextPrinters[i].active = FALSE;
                break;
            }
        }
    }
}

// 0x08004444
u8 Text_IsPrinterActive(u8 id)
{
    return gTextPrinters[id].active;
}

// 0x08004454
u32 Text_RenderFont(struct TextPrinter *printer)
{
    u32 result;

    do
    {
        result = gFonts[printer->template.fontId].func(printer);
    } while (result == TEXT_RENDER_REPEAT);

    return result;
}

// 0x08004480 - precomputes every combination of four 2bpp pixels as a 4bpp half row
void Text_SetColors(u8 fgColor, u8 bgColor, u8 shadowColor)
{
    s32 index;
    s32 i, j, k, l;
    u32 colors[3];

    colors[0] = bgColor;
    colors[1] = fgColor;
    colors[2] = shadowColor;

    gTextBgColor = bgColor;
    gTextFgColor = fgColor;
    gTextShadowColor = shadowColor;

    index = 0;
    for (i = 0; i < 3; i++)
    {
        for (j = 0; j < 3; j++)
        {
            for (k = 0; k < 3; k++)
            {
                for (l = 0; l < 3; l++)
                    gGlyphRowColors[index++] = (colors[l] << 12) | (colors[k] << 8) | (colors[j] << 4) | colors[i];
            }
        }
    }
}

// 0x08004534
void Text_SaveColors(u8 *fgColor, u8 *bgColor, u8 *shadowColor)
{
    *bgColor = gTextBgColor;
    *fgColor = gTextFgColor;
    *shadowColor = gTextShadowColor;
}

// 0x08004554
void Text_RestoreColors(const u8 *fgColor, const u8 *bgColor, const u8 *shadowColor)
{
    Text_SetColors(*fgColor, *bgColor, *shadowColor);
}

// 0x08004564 - 2bpp 8x8 tile to 4bpp in the current text colors
void Text_DecompressGlyphTile(const u16 *src, u16 *dest)
{
    s32 i;
    u32 pixels;

    for (i = 0; i < 16; i++)
    {
        if (i << 31) // FAKEMATCH: i & 1
        {
            pixels = *src & 0xFF;
            src++;
            *dest = gGlyphRowColors[sGlyphRowIndex[pixels]];
        }
        else
        {
            pixels = *src >> 8;
            *dest = gGlyphRowColors[sGlyphRowIndex[pixels]];
        }
        dest++;
    }
}

// 0x080045A4
u8 Text_GetColor(u8 colorType)
{
    switch (colorType)
    {
    case 0:
        return gTextFgColor;
    case 2:
        return gTextBgColor;
    case 1:
        return gTextShadowColor;
    default:
        return 0;
    }
}

// Draws the first `columns` x `rows` pixels of a glyph tile at (startX, startY)
// of a 4bpp tile surface widthTiles tiles wide. Color 0 is transparent.
#define DRAW_GLYPH_TILE(tile, rows, columns, startX, startY, base, widthTiles)          \
{                                                                                       \
    s32 row, column;                                                                    \
    s32 curX, curY;                                                                     \
    const u32 *src = gGlyph.tiles[tile];                                                \
    for (row = 0, curY = (startY); row < (rows); src++, row++, curY++)                  \
    {                                                                                   \
        u32 pixels = *src;                                                              \
        for (column = 0, curX = (startX); column < (columns); column++, curX++)         \
        {                                                                               \
            u8 *dest = (base) + ((curX >> 1) & 3) + ((curX >> 3) << 5)                  \
                     + (((curY >> 3) * (widthTiles)) << 5) + ((u32)(curY << 29) >> 27); \
            u32 color = (pixels >> (column * 4)) & 0xF;                                 \
            if (color != 0)                                                             \
            {                                                                           \
                s32 shift = (curX & 1) * 4;                                             \
                *dest = (color << shift) | (*dest & (0xF0 >> shift));                   \
            }                                                                           \
        }                                                                               \
    }                                                                                   \
}

#define WINDOW_PIXEL_WIDTH(printer) (gWindows[(printer)->template.windowId].template.width * 8)

#define DRAW_GLYPH_TILE_TO_WINDOW(tile, rows, columns, startX, startY) \
    DRAW_GLYPH_TILE(tile, rows, columns, startX, startY,               \
        gWindows[printer->template.windowId].tileData,                 \
        (WINDOW_PIXEL_WIDTH(printer) + (WINDOW_PIXEL_WIDTH(printer) & 7)) >> 3)

// 0x080045EC - draws gGlyph at the printer's cursor, clipped to its window
void Text_DrawGlyph(struct TextPrinter *printer)
{
    s32 width, height;
    u8 sizeType;

    if (gWindows[printer->template.windowId].template.width * 8 - printer->template.currentX < gGlyph.width)
        width = gWindows[printer->template.windowId].template.width * 8 - printer->template.currentX;
    else
        width = gGlyph.width;

    if (gWindows[printer->template.windowId].template.height * 8 - printer->template.currentY < gGlyph.height)
        height = gWindows[printer->template.windowId].template.height * 8 - printer->template.currentY;
    else
        height = gGlyph.height;

    sizeType = 0;
    if (width > 8)
        sizeType |= 1;
    if (height > 8)
        sizeType |= 2;

    switch (sizeType)
    {
    case 0:
        DRAW_GLYPH_TILE_TO_WINDOW(0, height, width, printer->template.currentX, printer->template.currentY);
        break;
    case 1:
        DRAW_GLYPH_TILE_TO_WINDOW(0, height, 8, printer->template.currentX, printer->template.currentY);
        DRAW_GLYPH_TILE_TO_WINDOW(1, height, width - 8, printer->template.currentX + 8, printer->template.currentY);
        break;
    case 2:
        DRAW_GLYPH_TILE_TO_WINDOW(0, 8, width, printer->template.currentX, printer->template.currentY);
        DRAW_GLYPH_TILE_TO_WINDOW(2, height - 8, width, printer->template.currentX, printer->template.currentY + 8);
        break;
    case 3:
        DRAW_GLYPH_TILE_TO_WINDOW(0, 8, 8, printer->template.currentX, printer->template.currentY);
        DRAW_GLYPH_TILE_TO_WINDOW(1, 8, width - 8, printer->template.currentX + 8, printer->template.currentY);
        DRAW_GLYPH_TILE_TO_WINDOW(2, height - 8, 8, printer->template.currentX, printer->template.currentY + 8);
        DRAW_GLYPH_TILE_TO_WINDOW(3, height - 8, width - 8, printer->template.currentX + 8, printer->template.currentY + 8);
        break;
    }
}

// 0x08004BEC - draws gGlyph at (x, y) of a 4bpp tile buffer, clipped to its size in pixels
void Text_DrawGlyphToBuffer(u8 *buffer, u16 x, u16 y, u16 bufferWidth, u16 bufferHeight)
{
    s32 width, height;
    u8 sizeType;
    u16 widthTiles;

    if (bufferWidth - x < gGlyph.width)
        width = bufferWidth - x;
    else
        width = gGlyph.width;

    if (bufferHeight - y < gGlyph.height)
        height = bufferHeight - y;
    else
        height = gGlyph.height;

    sizeType = 0;
    widthTiles = (bufferWidth + (bufferWidth & 7)) >> 3;
    if (width > 8)
        sizeType |= 1;
    if (height > 8)
        sizeType |= 2;

    switch (sizeType)
    {
    case 0:
        DRAW_GLYPH_TILE(0, height, width, x, y, buffer, widthTiles);
        break;
    case 1:
        DRAW_GLYPH_TILE(0, height, 8, x, y, buffer, widthTiles);
        DRAW_GLYPH_TILE(1, height, width - 8, x + 8, y, buffer, widthTiles);
        break;
    case 2:
        DRAW_GLYPH_TILE(0, 8, width, x, y, buffer, widthTiles);
        DRAW_GLYPH_TILE(2, height - 8, width, x, y + 8, buffer, widthTiles);
        break;
    case 3:
        DRAW_GLYPH_TILE(0, 8, 8, x, y, buffer, widthTiles);
        DRAW_GLYPH_TILE(1, 8, width - 8, x + 8, y, buffer, widthTiles);
        DRAW_GLYPH_TILE(2, height - 8, 8, x, y + 8, buffer, widthTiles);
        DRAW_GLYPH_TILE(3, height - 8, width - 8, x + 8, y + 8, buffer, widthTiles);
        break;
    }
}
