#ifndef GUARD_BLIT_H
#define GUARD_BLIT_H

#include "global.h"

// A run of 8x8 tiles treated as a pixel surface; size is in pixels.
struct Bitmap
{
    /* 0x00 */ u8 *pixels;
    /* 0x04 */ u32 width:16;
               u32 height:16;
};

#define BLIT_NO_COLOR_KEY 0xFF

void Blit_CopyRect4Bpp(const struct Bitmap *src, struct Bitmap *dst, u16 srcX, u16 srcY, u16 dstX, u16 dstY, u16 width, u16 height);
void Blit_CopyRect4BppColorKey(const struct Bitmap *src, struct Bitmap *dst, u16 srcX, u16 srcY, u16 dstX, u16 dstY, u16 width, u16 height, u8 colorKey);
void Blit_FillRect4Bpp(struct Bitmap *surface, u16 x, u16 y, u16 width, u16 height, u8 fillValue);
void Blit_CopyRect4BppTo8Bpp(const struct Bitmap *src, struct Bitmap *dst, u16 srcX, u16 srcY, u16 dstX, u16 dstY, u16 width, u16 height, u8 colorKey, u8 paletteNum);
void Blit_FillRect8Bpp(struct Bitmap *surface, u16 x, u16 y, u16 width, u16 height, u8 fillValue);

#endif // GUARD_BLIT_H
