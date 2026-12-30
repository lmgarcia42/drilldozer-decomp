#ifndef GUARD_WINDOW_H
#define GUARD_WINDOW_H

#include "global.h"

#define WINDOW_COUNT 32
#define WINDOW_NONE  0xFF   // WindowTemplate.bg of a free slot, and Window_Add's failure value

struct WindowTemplate
{
    /* 0x00 */ u8 bg;
    /* 0x01 */ u8 left;         // tilemap position and size, in tiles
    /* 0x02 */ u8 top;
    /* 0x03 */ u8 width;
    /* 0x04 */ u8 height;
    /* 0x05 */ u8 palette;
    /* 0x06 */ u16 baseTile;
};

struct Window
{
    /* 0x00 */ struct WindowTemplate template;
    /* 0x08 */ u8 *tileData;
};

// Window_CopyToVram modes
enum
{
    WINDOW_COPY_TILEMAP = 1,
    WINDOW_COPY_TILES   = 2,
    WINDOW_COPY_BOTH    = 3
};

enum
{
    WINDOW_ATTR_BG,
    WINDOW_ATTR_LEFT,
    WINDOW_ATTR_TOP,
    WINDOW_ATTR_WIDTH,
    WINDOW_ATTR_HEIGHT,
    WINDOW_ATTR_PALETTE,
    WINDOW_ATTR_BASE_TILE,
    WINDOW_ATTR_TILE_DATA
};

typedef void (*WindowFunc)(u8 bg, u8 left, u8 top, u8 width, u8 height, u8 palette);

extern struct Window gWindows[WINDOW_COUNT];    // 0x020212A8
extern u8 gWindowClearTile;                     // 0x03005360
extern void *gWindowBgTilemaps[4];              // 0x03005370

bool32 Window_Init(const struct WindowTemplate *templates);
u32 Window_Add(const struct WindowTemplate *template);
void Window_Remove(u8 windowId);
void Window_FreeAll(void);
void Window_CopyToVram(u8 windowId, u8 mode);
void Window_PutTilemap(u8 windowId);
void Window_PutRectTilemapWithPalette(u8 windowId, u8 x, u8 y, u8 width, u8 height, u8 palette);
void Window_ClearTilemap(u8 windowId);
void Window_PutRectTilemap(u8 windowId, u8 x, u8 y, u8 width, u8 height);
void Window_Blit(u8 windowId, const u8 *pixels, u16 destX, u16 destY, u16 width, u16 height);
void Window_BlitRect(u8 windowId, const u8 *pixels, u16 srcX, u16 srcY, u16 srcWidth, u16 srcHeight, u16 destX, u16 destY, u16 rectWidth, u16 rectHeight);
void Window_BlitRectColorKey(u8 windowId, const u8 *pixels, u16 srcX, u16 srcY, u16 srcWidth, u16 srcHeight, u16 destX, u16 destY, u16 rectWidth, u16 rectHeight, u8 colorKey);
void Window_FillPixelRect(u8 windowId, u8 fillValue, u16 x, u16 y, u16 width, u16 height);
void Window_LoadPixels(u8 windowId, const void *src, u16 size, u16 tileOffset);
void Window_FillPixels(u8 windowId, u8 fillValue);
void Window_Scroll(u8 windowId, u8 direction, u8 distance, u8 fillValue);
void Window_Call(u8 windowId, WindowFunc func);
bool32 Window_SetAttribute(u8 windowId, u8 attributeId, u32 value);
u32 Window_GetAttribute(u8 windowId, u8 attributeId);
u8 Window_CountOnBg(u8 bg);

#endif // GUARD_WINDOW_H
