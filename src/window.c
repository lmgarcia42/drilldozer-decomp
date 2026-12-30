#include "global.h"
#include "blit.h"
#include "dma_heap.h"
#include "window.h"

extern void CpuSet(const void *src, void *dst, u32 control);        // 0x080F86FC
extern void LZ77UnCompWram(const void *src, void *dst);             // 0x080F8710

// 0x080FAB68
static const struct WindowTemplate sDummyWindowTemplate = { WINDOW_NONE, 0, 0, 0, 0, 0, 0 };

// 0x080035E4 - its address marks BGs whose tilemap buffer the window system doesn't own
static void Window_ExternalTilemapMarker(void)
{
}

// 0x080035E8
bool32 Window_Init(const struct WindowTemplate *templates)
{
    s32 i;
    s32 j;
    u8 bg;
    u16 size;
    u8 *buffer;

    for (i = 0; i < 4; i++)
    {
        void *tilemap = Bg_GetTilemapBuffer(i);

        if (tilemap != NULL)
            gWindowBgTilemaps[i] = Window_ExternalTilemapMarker;
        else
            gWindowBgTilemaps[i] = tilemap;
    }

    for (i = 0; i < WINDOW_COUNT; i++)
    {
        gWindows[i].template = sDummyWindowTemplate;
        gWindows[i].tileData = NULL;
    }

    for (i = 0, bg = templates[i].bg; bg != WINDOW_NONE && i < WINDOW_COUNT; i++, bg = templates[i].bg)
    {
        if (gWindowBgTilemaps[bg] == NULL)
        {
            size = Bg_GetInfo(bg, 8);
            if (size != 0xFFFF)
            {
                buffer = Alloc(size);
                if (buffer == NULL)
                {
                    Window_FreeAll();
                    return FALSE;
                }

                for (j = 0; j < size; j++)
                    buffer[j] = 0;

                gWindowBgTilemaps[bg] = buffer;
                Bg_SetTilemapBuffer(bg, buffer);
            }
        }

        buffer = Alloc((u16)(templates[i].width * templates[i].height * 0x20));
        if (buffer == NULL)
        {
            if (Window_CountOnBg(bg) == 0 && gWindowBgTilemaps[bg] != Window_ExternalTilemapMarker)
            {
                Free(gWindowBgTilemaps[bg]);
                gWindowBgTilemaps[bg] = buffer;
            }
            return FALSE;
        }

        gWindows[i].tileData = buffer;
        gWindows[i].template = templates[i];
    }

    gWindowClearTile = 0;
    return TRUE;
}

// 0x0800372C
u32 Window_Add(const struct WindowTemplate *template)
{
    u16 windowId;
    u8 bg;
    u16 size;
    u8 *buffer;
    s32 i;

    for (windowId = 0; windowId < WINDOW_COUNT; windowId++)
    {
        if (gWindows[windowId].template.bg == WINDOW_NONE)
            break;
    }

    if (windowId == WINDOW_COUNT)
        return WINDOW_NONE;

    bg = template->bg;

    if (gWindowBgTilemaps[bg] == NULL)
    {
        size = Bg_GetInfo(bg, 8);
        if (size != 0xFFFF)
        {
            buffer = Alloc(size);
            if (buffer == NULL)
                return WINDOW_NONE;

            for (i = 0; i < size; i++)
                buffer[i] = 0;

            gWindowBgTilemaps[bg] = buffer;
            Bg_SetTilemapBuffer(bg, buffer);
        }
    }

    buffer = Alloc((u16)(template->width * template->height * 0x20));
    if (buffer == NULL)
    {
        if (Window_CountOnBg(bg) == 0 && gWindowBgTilemaps[bg] != Window_ExternalTilemapMarker)
        {
            Free(gWindowBgTilemaps[bg]);
            gWindowBgTilemaps[bg] = buffer;
        }
        return WINDOW_NONE;
    }

    gWindows[windowId].tileData = buffer;
    gWindows[windowId].template = *template;
    return windowId;
}

// 0x08003834
void Window_Remove(u8 windowId)
{
    u8 bg = gWindows[windowId].template.bg;

    gWindows[windowId].template = sDummyWindowTemplate;

    if (Window_CountOnBg(bg) == 0)
    {
        if (gWindowBgTilemaps[bg] != Window_ExternalTilemapMarker)
        {
            Free(gWindowBgTilemaps[bg]);
            gWindowBgTilemaps[bg] = NULL;
        }
    }

    if (gWindows[windowId].tileData != NULL)
    {
        Free(gWindows[windowId].tileData);
        gWindows[windowId].tileData = NULL;
    }
}

// 0x080038A4
void Window_FreeAll(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (gWindowBgTilemaps[i] != NULL && gWindowBgTilemaps[i] != Window_ExternalTilemapMarker)
        {
            Free(gWindowBgTilemaps[i]);
            gWindowBgTilemaps[i] = NULL;
        }
    }

    for (i = 0; i < WINDOW_COUNT; i++)
    {
        if (gWindows[i].tileData != NULL)
        {
            Free(gWindows[i].tileData);
            gWindows[i].tileData = NULL;
        }
    }
}

// 0x080038F8
void Window_CopyToVram(u8 windowId, u8 mode)
{
    struct Window window = gWindows[windowId];
    u16 size = window.template.width * window.template.height * 0x20;

    switch (mode)
    {
    case WINDOW_COPY_TILEMAP:
        Bg_CopyTilemapBufferToVram(window.template.bg);
        break;
    case WINDOW_COPY_TILES:
        Bg_LoadTiles(window.template.bg, window.tileData, size, window.template.baseTile);
        break;
    case WINDOW_COPY_BOTH:
        Bg_LoadTiles(window.template.bg, window.tileData, size, window.template.baseTile);
        Bg_CopyTilemapBufferToVram(window.template.bg);
        break;
    }
}

// 0x08003978
void Window_PutTilemap(u8 windowId)
{
    struct Window window = gWindows[windowId];

    Bg_WriteTilemapSequence(
        window.template.bg,
        Bg_GetInfo(window.template.bg, 10) + window.template.baseTile,
        window.template.left,
        window.template.top,
        window.template.width,
        window.template.height,
        window.template.palette,
        1);
}

// 0x080039D8
void Window_PutRectTilemapWithPalette(u8 windowId, u8 x, u8 y, u8 width, u8 height, u8 palette)
{
    struct Window window = gWindows[windowId];
    u16 tile = Bg_GetInfo(window.template.bg, 10) + (window.template.baseTile + y * window.template.width + x);
    s32 i;

    for (i = 0; i < height; i++)
    {
        Bg_WriteTilemapSequence(
            window.template.bg,
            tile,
            window.template.left + x,
            window.template.top + y + i,
            width,
            1,
            palette,
            1);
        tile += window.template.width;
    }
}

// 0x08003A90
void Window_ClearTilemap(u8 windowId)
{
    struct Window window = gWindows[windowId];

    Bg_FillTilemapRect(
        window.template.bg,
        gWindowClearTile,
        window.template.left,
        window.template.top,
        window.template.width,
        window.template.height,
        window.template.palette);
}

// 0x08003AE0
void Window_PutRectTilemap(u8 windowId, u8 x, u8 y, u8 width, u8 height)
{
    struct Window window = gWindows[windowId];
    u16 tile = Bg_GetInfo(window.template.bg, 10) + (window.template.baseTile + y * window.template.width + x);
    s32 i;

    for (i = 0; i < height; i++)
    {
        Bg_WriteTilemapSequence(
            window.template.bg,
            tile,
            window.template.left + x,
            window.template.top + y + i,
            width,
            1,
            window.template.palette,
            1);
        tile += window.template.width;
    }
}

// 0x08003B90
void Window_Blit(u8 windowId, const u8 *pixels, u16 destX, u16 destY, u16 width, u16 height)
{
    Window_BlitRect(windowId, pixels, 0, 0, width, height, destX, destY, width, height);
}

// 0x08003BC8
void Window_BlitRect(u8 windowId, const u8 *pixels, u16 srcX, u16 srcY, u16 srcWidth, u16 srcHeight, u16 destX, u16 destY, u16 rectWidth, u16 rectHeight)
{
    struct Bitmap src;
    struct Bitmap dest;

    src.pixels = (u8 *)pixels;
    src.width = srcWidth;
    src.height = srcHeight;

    dest.pixels = gWindows[windowId].tileData;
    dest.width = 8 * gWindows[windowId].template.width;
    dest.height = 8 * gWindows[windowId].template.height;

    Blit_CopyRect4BppColorKey(&src, &dest, srcX, srcY, destX, destY, rectWidth, rectHeight, 0);
}

// 0x08003C88
void Window_BlitRectColorKey(u8 windowId, const u8 *pixels, u16 srcX, u16 srcY, u16 srcWidth, u16 srcHeight, u16 destX, u16 destY, u16 rectWidth, u16 rectHeight, u8 colorKey)
{
    struct Bitmap src;
    struct Bitmap dest;

    src.pixels = (u8 *)pixels;
    src.width = srcWidth;
    src.height = srcHeight;

    dest.pixels = gWindows[windowId].tileData;
    dest.width = 8 * gWindows[windowId].template.width;
    dest.height = 8 * gWindows[windowId].template.height;

    Blit_CopyRect4BppColorKey(&src, &dest, srcX, srcY, destX, destY, rectWidth, rectHeight, colorKey);
}

// 0x08003D50
void Window_FillPixelRect(u8 windowId, u8 fillValue, u16 x, u16 y, u16 width, u16 height)
{
    struct Bitmap surface;

    surface.pixels = gWindows[windowId].tileData;
    surface.width = 8 * gWindows[windowId].template.width;
    surface.height = 8 * gWindows[windowId].template.height;

    Blit_FillRect4Bpp(&surface, x, y, width, height, fillValue);
}

// 0x08003DDC - a size of 0 means src is LZ77 compressed
void Window_LoadPixels(u8 windowId, const void *src, u16 size, u16 tileOffset)
{
    if (size != 0)
        CpuSet(src, gWindows[windowId].tileData + 0x20 * tileOffset, size / 2 & 0x1FFFFF);
    else
        LZ77UnCompWram(src, gWindows[windowId].tileData + 0x20 * tileOffset);
}

// 0x08003E34
void Window_FillPixels(u8 windowId, u8 fillValue)
{
    u16 size = gWindows[windowId].template.width * gWindows[windowId].template.height * 0x20;
    s32 i;

    for (i = 0; i < size; i++)
        gWindows[windowId].tileData[i] = fillValue;
}

// Bytes counted back from the end of the tile data, for scrolling the other way
#define SCROLL_COPY(n)                                      \
{                                                           \
    s32 end = last - (n);                                   \
    tileData[end - destOffset] = tileData[end - srcOffset]; \
}

#define SCROLL_FILL(n)                      \
{                                           \
    s32 end = last - (n);                   \
    tileData[end - destOffset] = fillValue; \
}

// 0x08003E74 - direction 0 scrolls the contents up, 1 scrolls them down
void Window_Scroll(u8 windowId, u8 direction, u8 distance, u8 fillValue)
{
    struct WindowTemplate template = gWindows[windowId].template;
    u8 *tileData = gWindows[windowId].tileData;
    s32 i, j;
    s32 rowOffset, tileOffset;

    switch (direction)
    {
    case 0:
        for (i = 0; i < template.height * template.width; i++)
        {
            for (j = 0; j < 8; j++)
            {
                s32 destOffset, srcOffset;

                tileOffset = i * 0x20;
                destOffset = tileOffset + j * 4;
                rowOffset = template.width * ((distance + j) / 8) * 0x20;
                srcOffset = tileOffset + (rowOffset + (distance + j) % 8 * 4);

                if (srcOffset < template.height * template.width * 0x20)
                {
                    tileData[destOffset + 0] = tileData[srcOffset + 0];
                    tileData[destOffset + 1] = tileData[srcOffset + 1];
                    tileData[destOffset + 2] = tileData[srcOffset + 2];
                    tileData[destOffset + 3] = tileData[srcOffset + 3];
                }
                else
                {
                    tileData[destOffset + 0] = fillValue;
                    tileData[destOffset + 1] = fillValue;
                    tileData[destOffset + 2] = fillValue;
                    tileData[destOffset + 3] = fillValue;
                }
            }
        }
        break;
    case 1:
        for (i = 0; i < template.height * template.width; i++)
        {
            for (j = 0; j < 8; j++)
            {
                s32 destOffset, srcOffset;
                s32 last = template.height * template.width * 0x20 - 1;

                tileOffset = i * 0x20;
                destOffset = tileOffset + j * 4;
                rowOffset = template.width * ((distance + j) / 8) * 0x20;
                srcOffset = tileOffset + (rowOffset + (distance + j) % 8 * 4);

                if (srcOffset < template.height * template.width * 0x20)
                {
                    SCROLL_COPY(0);
                    SCROLL_COPY(1);
                    SCROLL_COPY(2);
                    SCROLL_COPY(3);
                }
                else
                {
                    SCROLL_FILL(0);
                    SCROLL_FILL(1);
                    SCROLL_FILL(2);
                    SCROLL_FILL(3);
                }
            }
        }
        break;
    case 2:
        break;
    }
}

// 0x08004028
void Window_Call(u8 windowId, WindowFunc func)
{
    struct WindowTemplate template = gWindows[windowId].template;

    func(template.bg, template.left, template.top, template.width, template.height, template.palette);
}

// 0x08004078 - returns TRUE for read-only attributes; unknown ids fall off the end
// without a return value, as in the original
bool32 Window_SetAttribute(u8 windowId, u8 attributeId, u32 value)
{
    switch (attributeId)
    {
    case WINDOW_ATTR_LEFT:
        gWindows[windowId].template.left = value;
        return FALSE;
    case WINDOW_ATTR_TOP:
        gWindows[windowId].template.top = value;
        return FALSE;
    case WINDOW_ATTR_BG:
    case WINDOW_ATTR_WIDTH:
    case WINDOW_ATTR_HEIGHT:
        return TRUE;
    case WINDOW_ATTR_PALETTE:
        gWindows[windowId].template.palette = value;
        return FALSE;
    case WINDOW_ATTR_BASE_TILE:
        gWindows[windowId].template.baseTile = value;
        return FALSE;
    case WINDOW_ATTR_TILE_DATA:
        return TRUE;
    }
}

// 0x08004114 - unknown ids fall off the end without a return value, as in the original
u32 Window_GetAttribute(u8 windowId, u8 attributeId)
{
    switch (attributeId)
    {
    case WINDOW_ATTR_BG:
        return gWindows[windowId].template.bg;
    case WINDOW_ATTR_LEFT:
        return gWindows[windowId].template.left;
    case WINDOW_ATTR_TOP:
        return gWindows[windowId].template.top;
    case WINDOW_ATTR_WIDTH:
        return gWindows[windowId].template.width;
    case WINDOW_ATTR_HEIGHT:
        return gWindows[windowId].template.height;
    case WINDOW_ATTR_PALETTE:
        return gWindows[windowId].template.palette;
    case WINDOW_ATTR_BASE_TILE:
        return gWindows[windowId].template.baseTile;
    case WINDOW_ATTR_TILE_DATA:
        return (u32)gWindows[windowId].tileData;
    }
}

// 0x080041F8
u8 Window_CountOnBg(u8 bg)
{
    u8 count = 0;
    s32 i;

    for (i = 0; i < WINDOW_COUNT; i++)
    {
        if (gWindows[i].template.bg == bg)
            count++;
    }
    return count;
}
