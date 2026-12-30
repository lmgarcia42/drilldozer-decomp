#include "global.h"
#include "blit.h"

// Address of the byte holding pixel (x, y); widthTiles is the surface width in tiles.
#define PIXEL_4BPP(base, x, y, widthTiles) \
    ((base) + (((x) >> 1) & 3) + (((x) >> 3) << 5) + ((((y) >> 3) * (widthTiles)) << 5) + ((u32)((y) << 29) >> 27))
#define PIXEL_8BPP(base, x, y, widthTiles) \
    ((base) + ((x) & 7) + (((x) >> 3) << 6) + ((((y) >> 3) * (widthTiles)) << 6) + ((u32)((y) << 29) >> 26))

// 0x08002E98
void Blit_CopyRect4Bpp(const struct Bitmap *src, struct Bitmap *dst, u16 srcX, u16 srcY, u16 dstX, u16 dstY, u16 width, u16 height)
{
    Blit_CopyRect4BppColorKey(src, dst, srcX, srcY, dstX, dstY, width, height, BLIT_NO_COLOR_KEY);
}

// 0x08002EDC
void Blit_CopyRect4BppColorKey(const struct Bitmap *src, struct Bitmap *dst, u16 srcX, u16 srcY, u16 dstX, u16 dstY, u16 width, u16 height, u8 colorKey)
{
    s32 xEnd;
    s32 yEnd;
    s32 srcWidthTiles;
    s32 dstWidthTiles;
    u32 shiftedColorKey = (u32)(colorKey << 28) >> 24;
    s32 sy, dy, sx, dx;
    const u8 *srcPixel;
    u8 *dstPixel;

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

    if (colorKey == BLIT_NO_COLOR_KEY)
    {
        for (sy = srcY, dy = dstY; sy < yEnd; sy++, dy++)
        {
            srcPixel = PIXEL_4BPP(src->pixels, srcX, sy, srcWidthTiles);
            dstPixel = PIXEL_4BPP(dst->pixels, dstX, dy, dstWidthTiles);
            for (sx = srcX, dx = dstX; sx < xEnd; sx++, dx++)
            {
                if (sx & 1)
                {
                    if (dx & 1)
                    {
                        *dstPixel &= 0x0F;
                        *dstPixel |= *srcPixel & 0xF0;
                    }
                    else
                    {
                        dstPixel = PIXEL_4BPP(dst->pixels, dx, dy, dstWidthTiles);
                        *dstPixel &= 0xF0;
                        *dstPixel |= *srcPixel >> 4;
                    }
                }
                else
                {
                    srcPixel = PIXEL_4BPP(src->pixels, sx, sy, srcWidthTiles);
                    if (dx & 1)
                    {
                        *dstPixel &= 0x0F;
                        *dstPixel |= *srcPixel << 4;
                    }
                    else
                    {
                        dstPixel = PIXEL_4BPP(dst->pixels, dx, dy, dstWidthTiles);
                        *dstPixel &= 0xF0;
                        *dstPixel |= *srcPixel & 0x0F;
                    }
                }
            }
        }
    }
    else
    {
        for (sy = srcY, dy = dstY; sy < yEnd; sy++, dy++)
        {
            srcPixel = PIXEL_4BPP(src->pixels, srcX, sy, srcWidthTiles);
            dstPixel = PIXEL_4BPP(dst->pixels, dstX, dy, dstWidthTiles);
            for (sx = srcX, dx = dstX; sx < xEnd; sx++, dx++)
            {
                if (sx & 1)
                {
                    if (dx & 1)
                    {
                        if ((*srcPixel & 0xF0) != shiftedColorKey)
                        {
                            *dstPixel &= 0x0F;
                            *dstPixel |= *srcPixel & 0xF0;
                        }
                    }
                    else
                    {
                        dstPixel = PIXEL_4BPP(dst->pixels, dx, dy, dstWidthTiles);
                        if ((*srcPixel & 0xF0) != shiftedColorKey)
                        {
                            *dstPixel &= 0xF0;
                            *dstPixel |= *srcPixel >> 4;
                        }
                    }
                }
                else
                {
                    srcPixel = PIXEL_4BPP(src->pixels, sx, sy, srcWidthTiles);
                    if (dx & 1)
                    {
                        if ((*srcPixel & 0x0F) != colorKey)
                        {
                            *dstPixel &= 0x0F;
                            *dstPixel |= *srcPixel << 4;
                        }
                    }
                    else
                    {
                        dstPixel = PIXEL_4BPP(dst->pixels, dx, dy, dstWidthTiles);
                        if ((*srcPixel & 0x0F) != colorKey)
                        {
                            *dstPixel &= 0xF0;
                            *dstPixel |= *srcPixel & 0x0F;
                        }
                    }
                }
            }
        }
    }
}

// 0x08003234
void Blit_FillRect4Bpp(struct Bitmap *surface, u16 x, u16 y, u16 width, u16 height, u8 fillValue)
{
    s32 xEnd;
    s32 yEnd;
    s32 widthTiles;
    s32 curX, curY;
    u8 *pixel;

    xEnd = x + width;
    if (xEnd > surface->width)
        xEnd = surface->width;

    yEnd = y + height;
    if (yEnd > surface->height)
        yEnd = surface->height;

    widthTiles = (surface->width + (surface->width & 7)) >> 3;

    for (curY = y; curY < yEnd; curY++)
    {
        for (curX = x; curX < xEnd; curX++)
        {
            pixel = PIXEL_4BPP(surface->pixels, curX, curY, widthTiles);
            if (curX & 1)
                *pixel = (*pixel & 0x0F) | (fillValue << 4);
            else
                *pixel = (*pixel & 0xF0) | fillValue;
        }
    }
}

// 0x080032F0
void Blit_CopyRect4BppTo8Bpp(const struct Bitmap *src, struct Bitmap *dst, u16 srcX, u16 srcY, u16 dstX, u16 dstY, u16 width, u16 height, u8 colorKey, u8 paletteNum)
{
    s32 palette = (u32)(paletteNum << 28) >> 24;
    s32 xEnd;
    s32 yEnd;
    s32 srcWidthTiles;
    s32 dstWidthTiles;
    u32 shiftedColorKey = (u32)(colorKey << 28) >> 24;
    s32 sy, dy, sx, dx;
    const u8 *srcPixel;
    u8 *dstPixel;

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

    if (colorKey == BLIT_NO_COLOR_KEY)
    {
        for (sy = srcY, dy = dstY; sy < yEnd; sy++, dy++)
        {
            srcPixel = PIXEL_4BPP(src->pixels, srcX, sy, srcWidthTiles);
            for (sx = srcX, dx = dstX; sx < xEnd; sx++, dx++)
            {
                dstPixel = PIXEL_8BPP(dst->pixels, dx, dy, dstWidthTiles);
                if (sx & 1)
                {
                    *dstPixel = palette + (*srcPixel >> 4);
                }
                else
                {
                    srcPixel = PIXEL_4BPP(src->pixels, sx, sy, srcWidthTiles);
                    *dstPixel = palette + (*srcPixel & 0x0F);
                }
            }
        }
    }
    else
    {
        for (sy = srcY, dy = dstY; sy < yEnd; sy++, dy++)
        {
            srcPixel = PIXEL_4BPP(src->pixels, srcX, sy, srcWidthTiles);
            for (sx = srcX, dx = dstX; sx < xEnd; sx++, dx++)
            {
                if (sx & 1)
                {
                    if ((*srcPixel & 0xF0) != shiftedColorKey)
                    {
                        dstPixel = PIXEL_8BPP(dst->pixels, dx, dy, dstWidthTiles);
                        *dstPixel = palette + (*srcPixel >> 4);
                    }
                }
                else
                {
                    srcPixel = PIXEL_4BPP(src->pixels, sx, sy, srcWidthTiles);
                    if ((*srcPixel & 0x0F) != colorKey)
                    {
                        dstPixel = PIXEL_8BPP(dst->pixels, dx, dy, dstWidthTiles);
                        *dstPixel = palette + (*srcPixel & 0x0F);
                    }
                }
            }
        }
    }
}

// 0x08003540
void Blit_FillRect8Bpp(struct Bitmap *surface, u16 x, u16 y, u16 width, u16 height, u8 fillValue)
{
    s32 xEnd;
    s32 yEnd;
    s32 widthTiles;
    s32 curX, curY;
    u8 *pixel;

    xEnd = x + width;
    if (xEnd > surface->width)
        xEnd = surface->width;

    yEnd = y + height;
    if (yEnd > surface->height)
        yEnd = surface->height;

    widthTiles = (surface->width + (surface->width & 7)) >> 3;

    for (curY = y; curY < yEnd; curY++)
    {
        for (curX = x; curX < xEnd; curX++)
        {
            pixel = PIXEL_8BPP(surface->pixels, curX, curY, widthTiles);
            *pixel = fillValue;
        }
    }
}
