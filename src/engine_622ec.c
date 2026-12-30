#include "engine_622ec.h"

extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern u8 *Sub_0804AABC(u8 *dest, const u8 *src);
extern u16 Sub_0804AB40(const u8 *str);
extern void Sub_0806B2F0(void);
extern bool32 Sub_0806B864(void);
extern void Sub_080C38A4(u32 a0, u8 a1);
extern u16 Sub_080C38D4(u8 a0, u32 a1);
extern u16 Sub_080C38EC(u8 a0, u32 a1);

// 0x080622EC
bool32 Sub_080622EC(u8 skipWinInit, u8 bg, u8 baseTile, struct DialogWindow *win)
{
    if (gUnk_0203603C != NULL)
        return FALSE;
    gUnk_0203603C = AllocZeroed(sizeof(struct DialogState));
    gUnk_0203603C->skipWinInit = skipWinInit;
    gUnk_0203603C->textStyle = 0;
    gUnk_0203603C->winLeft = 3;
    gUnk_0203603C->winTop = 1;
    gUnk_0203603C->winWidth = 24;
    gUnk_0203603C->winHeight = 6;
    gUnk_0203603C->winPalette = 13;
    gUnk_0203603C->speakerId = 0xFF;
    gUnk_0203603C->fontId = 2;
    gUnk_0203603C->useWinEffect = TRUE;
    gUnk_0203603C->scrollY = TRUE;
    gUnk_0203603C->frameStyle = 0;
    gUnk_0203603C->paletteSlot = 14;
    gUnk_0203603C->win = win;
    gUnk_0203603C->win->bg = bg;
    gUnk_0203603C->win->baseTile = baseTile;
    gUnk_0203603C->win->windowId = WINDOW_NONE;
    return TRUE;
}

// 0x080623A8
bool32 Sub_080623A8(u8 left, u8 top, u8 width, u8 height, u8 palette)
{
    if (gUnk_0203603C == NULL)
        return FALSE;
    gUnk_0203603C->winLeft = left;
    gUnk_0203603C->winTop = top;
    gUnk_0203603C->winWidth = width;
    gUnk_0203603C->winHeight = height;
    gUnk_0203603C->winPalette = palette;
    return TRUE;
}

// 0x080623EC
bool32 Sub_080623EC(void)
{
    Sub_080623A8(2, 1, 26, 6, 13);
    return TRUE;
}

// 0x08062408
bool32 Sub_08062408(u8 frameStyle, u8 paletteSlot)
{
    if (gUnk_0203603C == NULL)
        return FALSE;
    gUnk_0203603C->frameStyle = frameStyle;
    gUnk_0203603C->paletteSlot = paletteSlot;
    return TRUE;
}

// 0x08062430
bool32 Sub_08062430(u8 textStyle)
{
    if (gUnk_0203603C == NULL)
        return FALSE;
    gUnk_0203603C->textStyle = textStyle;
    return TRUE;
}

// 0x08062450
bool32 Sub_08062450(u8 speakerId)
{
    if (gUnk_0203603C == NULL)
        return FALSE;
    gUnk_0203603C->speakerId = speakerId;
    return TRUE;
}

// 0x08062470
bool32 Sub_08062470(u8 fontId)
{
    if (gUnk_0203603C == NULL)
        return FALSE;
    if (fontId > 0)
        fontId = 2; /* FAKEMATCH: dead store, keeps the extra copy of fontId */
    else
        gUnk_0203603C->fontId = fontId;
    return TRUE;
}

// 0x08062494
bool32 Sub_08062494(u8 useWinEffect)
{
    if (gUnk_0203603C == NULL)
        return FALSE;
    gUnk_0203603C->useWinEffect = useWinEffect;
    return TRUE;
}

// 0x080624C4
bool32 Sub_080624C4(u8 scrollY)
{
    if (gUnk_0203603C == NULL)
        return FALSE;
    gUnk_0203603C->scrollY = scrollY;
    return TRUE;
}

// 0x080624F4
bool32 Sub_080624F4(void)
{
    if (gUnk_0203603C == NULL)
        return FALSE;
    switch (gUnk_0203603C->step)
    {
    case 0:
        if (gUnk_0203603C->scrollY)
        {
            Bg_ChangeX(gUnk_0203603C->win->bg, 0, 0);
            Bg_ChangeY(gUnk_0203603C->win->bg, -0x400, 0);
        }
        else
        {
            Bg_ChangeX(gUnk_0203603C->win->bg, 0, 0);
            Bg_ChangeY(gUnk_0203603C->win->bg, 0, 0);
        }
        Gfx_ClearDispRegBits(0x50, 0xC0);
        break;
    case 1:
        Sub_08062AD8(
            gUnk_0203603C->win->bg,
            gUnk_0203603C->frameStyle,
            Sub_080C38D4(gUnk_0203603C->paletteSlot, 0),
            gUnk_0203603C->win->baseTile);
        Sub_080C38A4(1, gUnk_0203603C->winPalette);
        break;
    case 2:
        if (!gUnk_0203603C->skipWinInit)
            Sub_080628A8();
        gUnk_0203603C->win->windowId = Sub_080628B8(
            gUnk_0203603C->win->bg,
            gUnk_0203603C->winLeft,
            gUnk_0203603C->winTop,
            gUnk_0203603C->winWidth,
            gUnk_0203603C->winHeight,
            gUnk_0203603C->winPalette,
            gUnk_0203603C->win->baseTile + 0x30);
        Text_DeactivateAllPrinters();
        break;
    case 3:
        Bg_FillTilemapRectRaw(gUnk_0203603C->win->bg, 0, 0, 0, 32, 32);
        Sub_08063528(gUnk_0203603C->win->windowId, gUnk_0203603C->win);
        Sub_0806367C(gUnk_0203603C->win);
        break;
    case 4:
        Sub_08062AB8(gUnk_0203603C->win->windowId);
        Window_PutTilemap(gUnk_0203603C->win->windowId);
        break;
    default:
        Bg_CopyTilemapBufferToVram(gUnk_0203603C->win->bg);
        Bg_ShowAndSync(gUnk_0203603C->win->bg);
        gUnk_0203603C->step = 0;
        return TRUE;
    }
    gUnk_0203603C->step++;
    return FALSE;
}

// 0x08062684
bool32 Sub_08062684(u32 unused, const u8 *src, u8 *dst, s32 *offset)
{
    s32 i = *offset;
    s32 maxLines = 3;
    s32 lines = 0;

    while (i != 0)
    {
        src++;
        i--;
    }
    while (*src != TEXT_STRING_END && lines < maxLines)
    {
        if (*src == TEXT_NEWLINE)
            lines++;
        *dst++ = *src++;
        (*offset)++;
    }
    *dst = TEXT_STRING_END;
    return lines >= maxLines;
}

// 0x080626D0
const u8 *Sub_080626D0(u8 speakerId, u8 colorIdx)
{
    u8 idx = colorIdx;

    if (speakerId == 0xEE)
    {
        if (colorIdx == 0)
            idx = 2;
        return gUnk_0832EDA4[idx];
    }
    return gUnk_0832ED84[colorIdx];
}

// 0x08062700
bool32 Sub_08062700(void)
{
    if (gUnk_0203603C->step == 0)
    {
        Sub_08063710(gUnk_0203603C->win);
        gUnk_0203603C->step++;
    }
    else if (!gUnk_0203603C->win->animating)
    {
        Sub_08062B4C(
            gUnk_0203603C->win->bg,
            Sub_080C38D4(gUnk_0203603C->paletteSlot, 1),
            gUnk_0203603C->win->baseTile,
            gUnk_0203603C->win->windowId);
        Bg_CopyTilemapBufferToVram(gUnk_0203603C->win->bg);
        gUnk_0203603C->step = 0;
        return TRUE;
    }
    return FALSE;
}

// 0x08062760
bool32 Sub_08062760(void)
{
    if (gUnk_0203603C->step == 0)
    {
        Sub_080627BC();
        Sub_08063728(gUnk_0203603C->win);
        gUnk_0203603C->step++;
    }
    if (!gUnk_0203603C->win->animating)
    {
        gUnk_0203603C->step = 0;
        return TRUE;
    }
    return FALSE;
}

// 0x080627A0
bool32 Sub_080627A0(const u8 *str)
{
    Sub_080629C4(gUnk_0203603C->win->windowId, str);
    return TRUE;
}

// 0x080627BC
bool32 Sub_080627BC(void)
{
    Sub_08062AB8(gUnk_0203603C->win->windowId);
    return TRUE;
}

// 0x080627D4
bool32 Sub_080627D4(void)
{
    u32 zero;

    switch (gUnk_0203603C->step)
    {
    case 0:
        Bg_ChangeX(gUnk_0203603C->win->bg, 0, 0);
        Bg_ChangeY(gUnk_0203603C->win->bg, 0, 0);
        Bg_FillTilemapRectRaw(gUnk_0203603C->win->bg, 0, 0, 0, 32, 32);
        Bg_CopyTilemapBufferToVram(gUnk_0203603C->win->bg);
        break;
    case 1:
        Window_Remove(gUnk_0203603C->win->windowId);
        Window_FreeAll();
        Sub_080636E8(gUnk_0203603C->win);
        break;
    default:
        zero = 0;
        CpuSet(&zero, gUnk_0203603C->win, CPU_SET_32BIT | CPU_SET_SRC_FIXED | (sizeof(struct DialogWindow) / 4));
        Free(gUnk_0203603C);
        gUnk_0203603C = NULL;
        return TRUE;
    }
    gUnk_0203603C->step++;
    return FALSE;
}

// 0x08062870
bool32 Sub_08062870(u8 frameStyle)
{
    gUnk_0203603C->frameStyle = frameStyle;
    Sub_08062AD8(
        gUnk_0203603C->win->bg,
        gUnk_0203603C->frameStyle,
        Sub_080C38D4(gUnk_0203603C->paletteSlot, 0),
        gUnk_0203603C->win->baseTile);
    return TRUE;
}

// 0x080628A8
void Sub_080628A8(void)
{
    Window_Init(gUnk_0832EDE4);
}

// 0x080628B8
u8 Sub_080628B8(u8 bg, u8 left, u8 top, u8 width, u8 height, u16 palette, u16 baseTile)
{
    struct WindowTemplate tpl;

    tpl.bg = bg;
    tpl.left = left;
    tpl.top = top;
    tpl.width = width;
    tpl.height = height;
    tpl.palette = palette;
    tpl.baseTile = baseTile;
    return Window_Add(&tpl);
}

// 0x08062948
u8 Sub_08062948(u8 bg, u8 left, u8 top, u8 strLen, u16 palette, u16 baseTile)
{
    struct WindowTemplate tpl = {bg, left, top, ((strLen + 2) * 11) / 8, 4, palette, baseTile};

    return Window_Add(&tpl);
}

// 0x080629C4
void Sub_080629C4(u8 windowId, const u8 *str)
{
    u32 x;
    s32 y;

    switch (gUnk_0203603C->textStyle)
    {
    case 0:
    default:
        x = 9;
        y = 2;
        break;
    case 1:
        x = 33;
        y = 2;
        break;
    }
    Window_FillPixels(windowId, 0xFF);
    Sub_0802C860(windowId, gUnk_0203603C->fontId, x, y, Sub_080626D0(gUnk_0203603C->speakerId, 0), 0, str);
    Window_CopyToVram(windowId, WINDOW_COPY_BOTH);
}

// 0x08062A38
void Sub_08062A38(u8 windowId, const u8 *str, u8 speed)
{
    Window_FillPixels(windowId, 0xFF);
    Sub_0802C860(windowId, gUnk_0203603C->fontId, 9, 2, Sub_080626D0(gUnk_0203603C->speakerId, 0), speed, str);
    Window_CopyToVram(windowId, WINDOW_COPY_BOTH);
}

// 0x08062A94
bool32 Sub_08062A94(u8 windowId)
{
    Text_RunPrinters();
    if (!Text_IsPrinterActive(windowId))
        return TRUE;
    return FALSE;
}

// 0x08062AB8
void Sub_08062AB8(u8 windowId)
{
    Window_FillPixels(windowId, 0xFF);
    Window_CopyToVram(windowId, WINDOW_COPY_BOTH);
}

// 0x08062AD8
void Sub_08062AD8(u8 bg, u8 style, u16 palOffset, u16 tileOffset)
{
    s32 item = GameState_GetEquippedItem(GameState_Get());

    Bg_LoadTiles(bg, gUnk_0832ED50, 0x20, tileOffset);
    Bg_LoadTiles(bg, gUnk_0832EDB4[item].tiles, 0x600, tileOffset + 1);
    Sub_08018E94(gUnk_0832EDB4[item].palette, palOffset, 0x20);
}

// 0x08062B4C
void Sub_08062B4C(u16 bg, u16 palette, u16 baseTile, u8 windowId)
{
    s32 x0 = Window_GetAttribute(windowId, WINDOW_ATTR_LEFT) - 2;
    s32 y0 = Window_GetAttribute(windowId, WINDOW_ATTR_TOP) - 2;
    s32 w = Window_GetAttribute(windowId, WINDOW_ATTR_WIDTH);
    s32 h = Window_GetAttribute(windowId, WINDOW_ATTR_HEIGHT);
    s32 tile = baseTile + 1;

    Bg_FillTilemapRect(bg, tile, x0, y0, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x25, x0 + 1, y0, 1, 1, palette);
    Bg_FillTilemapRect(bg, tile + 1, x0 + 2, y0, 2, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x26, x0 + 4, y0, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 3, x0 + 5, y0, 1, 1, palette);

    Bg_FillTilemapRect(bg, baseTile + 4, x0, y0 + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 5, x0 + 1, y0 + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 6, x0 + 2, y0 + 1, 2, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 7, x0 + 4, y0 + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 8, x0 + 5, y0 + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 9, x0 + 6, y0 + 1, w - 5, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0xA, x0 + w + 1, y0 + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0xB, x0 + w + 2, y0 + 1, 1, 1, palette);

    Bg_FillTilemapRect(bg, baseTile + 0xC, x0, y0 + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0xD, x0 + 1, y0 + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0xF, x0 + w + 1, y0 + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x10, x0 + w + 2, y0 + 2, 1, 1, palette);

    Bg_FillTilemapRect(bg, baseTile + 0x11, x0, y0 + 3, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x12, x0 + 1, y0 + 3, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0xE, x0 + w + 1, y0 + 3, 1, h - 2, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x13, x0 + w + 2, y0 + 3, 1, h - 2, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x14, x0 + 1, y0 + 4, 1, h - 3, palette);

    Bg_FillTilemapRect(bg, baseTile + 0xE, x0 + w + 1, y0 + h, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x15, x0 + w + 2, y0 + h, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x16, x0 + w + 3, y0 + h, 1, 1, palette);

    Bg_FillTilemapRect(bg, baseTile + 0x17, x0 + 1, y0 + h + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0xE, x0 + w + 1, y0 + h + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x18, x0 + w + 2, y0 + h + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x24, x0 + w + 3, y0 + h + 1, 1, 1, palette);

    Bg_FillTilemapRect(bg, baseTile + 0x19, x0 + 1, y0 + h + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x1A, x0 + 2, y0 + h + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x1B, x0 + 3, y0 + h + 2, w - 4, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x1C, x0 + w - 2, y0 + h + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x1D, x0 + w - 1, y0 + h + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x1E, x0 + w, y0 + h + 2, 2, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x1F, x0 + w + 2, y0 + h + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x20, x0 + w + 3, y0 + h + 2, 1, 1, palette);

    Bg_FillTilemapRect(bg, baseTile + 0x21, x0 + w - 2, y0 + h + 3, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x27, x0 + w - 1, y0 + h + 3, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x22, x0 + w, y0 + h + 3, 2, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x28, x0 + w + 2, y0 + h + 3, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile + 0x23, x0 + w + 3, y0 + h + 3, 1, 1, palette);

    Bg_FillTilemapRect(bg, baseTile + 0x29, x0 + 2, y0 + h + 1, 1, 1, palette);
}

// 0x080630EC
void Sub_080630EC(u16 bg, u16 palette, u16 baseTile, u8 windowId)
{
    s32 x0 = Window_GetAttribute(windowId, WINDOW_ATTR_LEFT) - 2;
    s32 y0 = Window_GetAttribute(windowId, WINDOW_ATTR_TOP) - 2;
    s32 w = Window_GetAttribute(windowId, WINDOW_ATTR_WIDTH);
    s32 h = Window_GetAttribute(windowId, WINDOW_ATTR_HEIGHT);

    Bg_FillTilemapRect(bg, baseTile, x0, y0, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + 1, y0, 4, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + 5, y0, 1, 1, palette);

    Bg_FillTilemapRect(bg, baseTile, x0, y0 + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + 1, y0 + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + 2, y0 + 1, 2, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + 4, y0 + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + 5, y0 + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + 6, y0 + 1, w - 5, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 1, y0 + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 2, y0 + 1, 1, 1, palette);

    Bg_FillTilemapRect(bg, baseTile, x0, y0 + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + 1, y0 + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 1, y0 + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 2, y0 + 2, 1, 1, palette);

    Bg_FillTilemapRect(bg, baseTile, x0, y0 + 3, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + 1, y0 + 3, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 1, y0 + 3, 1, h - 2, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 2, y0 + 3, 1, h - 2, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + 1, y0 + 4, 1, h - 3, palette);

    Bg_FillTilemapRect(bg, baseTile, x0 + w + 1, y0 + h, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 2, y0 + h, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 3, y0 + h, 1, 1, palette);

    Bg_FillTilemapRect(bg, baseTile, x0 + 1, y0 + h + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 1, y0 + h + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 2, y0 + h + 1, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 3, y0 + h + 1, 1, 1, palette);

    Bg_FillTilemapRect(bg, baseTile, x0 + 1, y0 + h + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + 2, y0 + h + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + 3, y0 + h + 2, w - 4, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w - 1, y0 + h + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w, y0 + h + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 1, y0 + h + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 2, y0 + h + 2, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 3, y0 + h + 2, 1, 1, palette);

    Bg_FillTilemapRect(bg, baseTile, x0 + w - 1, y0 + h + 3, 1, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w, y0 + h + 3, 3, 1, palette);
    Bg_FillTilemapRect(bg, baseTile, x0 + w + 3, y0 + h + 3, 1, 1, palette);
}

// 0x08063528
void Sub_08063528(u8 windowId, struct DialogWindow *win)
{
    Sub_0806355C(windowId, &win->winRect);
    Sub_080635B4(&win->winRect, &win->startRect, &win->curRect);
    Sub_0806360C(&win->winRect, &win->curRect, &win->deltaRect);
}

// 0x0806355C
void Sub_0806355C(u8 windowId, struct MapRect *out)
{
    s32 left = Window_GetAttribute(windowId, WINDOW_ATTR_LEFT);
    s32 top = Window_GetAttribute(windowId, WINDOW_ATTR_TOP);
    s32 width = Window_GetAttribute(windowId, WINDOW_ATTR_WIDTH);
    s32 height = Window_GetAttribute(windowId, WINDOW_ATTR_HEIGHT);

    out->left = left * 8;
    out->right = (left + width) * 8;
    out->top = top * 8;
    out->bottom = (top + height) * 8;
}

// 0x080635B4
void Sub_080635B4(const struct MapRect *winRect, const struct MapRect *startRect, struct WinRectFixed *curRect)
{
    curRect->top = startRect->top;
    curRect->bottom = startRect->bottom;
    curRect->left = startRect->left;
    curRect->right = startRect->right;
    if (winRect->bottom < curRect->bottom)
    {
        curRect->top = winRect->bottom;
        curRect->bottom = winRect->bottom;
    }
    if (winRect->left > curRect->left)
    {
        curRect->right = winRect->left;
        curRect->left = winRect->left;
    }
    if (winRect->right < curRect->right)
    {
        curRect->left = winRect->right;
        curRect->right = winRect->right;
    }
}

// 0x0806360C
void Sub_0806360C(const struct MapRect *winRect, struct WinRectFixed *curRect, struct WinRectFixed *deltaRect)
{
    deltaRect->top = ((curRect->top - winRect->top) << 5) / 3;
    deltaRect->bottom = ((winRect->bottom - curRect->bottom) << 5) / 3;
    deltaRect->left = ((curRect->left - winRect->left) << 5) / 3;
    deltaRect->right = ((winRect->right - curRect->right) << 5) / 3;
    curRect->top <<= 5;
    curRect->bottom <<= 5;
    curRect->left <<= 5;
    curRect->right <<= 5;
}

// 0x0806367C
void Sub_0806367C(struct DialogWindow *win)
{
    if (gUnk_0203603C != NULL && gUnk_0203603C->useWinEffect)
    {
        Gfx_SetDispReg(0x48, 0x3F);
        Gfx_SetDispReg(0x4A, gUnk_0832EDEC[win->bg] ^ 0x3F);
        Gfx_SetDispReg(0x40, (win->startRect.left << 8) | win->startRect.right);
        Gfx_SetDispReg(0x44, (win->startRect.top << 8) | win->startRect.bottom);
        Sub_08063AC8();
    }
}

// 0x080636E8
void Sub_080636E8(struct DialogWindow *win)
{
    if (gUnk_0203603C != NULL && gUnk_0203603C->useWinEffect)
    {
        Gfx_SetDispReg(0x4A, 0x3F);
        Sub_08063AF0();
    }
}

// 0x08063710
void Sub_08063710(struct DialogWindow *win)
{
    win->animating = TRUE;
    Task_Create(Sub_08063740, win, 50);
}

// 0x08063728
void Sub_08063728(struct DialogWindow *win)
{
    win->animating = TRUE;
    Task_Create(Sub_080637A8, win, 50);
}

// 0x08063740
void Sub_08063740(struct Task *task, void *arg)
{
    struct DialogWindow *win = arg;

    if (win->soundPlayed == 0)
    {
        Sub_08029E54(0x26);
        win->soundPlayed++;
    }
    if (win->animStep <= 2)
    {
        win->curRect.top -= win->deltaRect.top;
        win->curRect.bottom += win->deltaRect.bottom;
        win->curRect.left -= win->deltaRect.left;
        win->curRect.right += win->deltaRect.right;
        Sub_08063B18(&win->curRect);
        win->animStep++;
    }
    else
    {
        Sub_08063AF0();
        Task_Destroy(task);
        win->soundPlayed = 0;
        win->animStep = 0;
        win->animating = FALSE;
    }
}

// 0x080637A8
void Sub_080637A8(struct Task *task, void *arg)
{
    struct DialogWindow *win = arg;

    if (win->soundPlayed == 0)
    {
        Sub_08029E54(0x26);
        Sub_08063AC8();
        win->soundPlayed++;
    }
    if (win->animStep <= 2)
    {
        win->curRect.top += win->deltaRect.top;
        win->curRect.bottom -= win->deltaRect.bottom;
        win->curRect.left += win->deltaRect.left;
        win->curRect.right -= win->deltaRect.right;
        Sub_08063B18(&win->curRect);
        win->animStep++;
    }
    else
    {
        Task_Destroy(task);
        win->animating = FALSE;
    }
}

// 0x0806380C
bool32 Sub_0806380C(const u8 *str0, const u8 *str1)
{
    u32 maxLen = Sub_08063A60(str0, str1);

    gUnk_0203603C->choice = AllocZeroed(sizeof(struct DialogChoice));
    gUnk_0203603C->win->choiceWindowId = Sub_08062948(
        gUnk_0203603C->win->bg,
        gUnk_0203603C->winLeft,
        gUnk_0203603C->winTop + gUnk_0203603C->winHeight + 3,
        maxLen,
        gUnk_0203603C->winPalette,
        gUnk_0203603C->winWidth * gUnk_0203603C->winHeight + 0x30);
    Window_FillPixels(gUnk_0203603C->win->choiceWindowId, 0xFF);
    Window_PutTilemap(gUnk_0203603C->win->choiceWindowId);
    Window_CopyToVram(gUnk_0203603C->win->choiceWindowId, WINDOW_COPY_TILES);
    Sub_08062B4C(
        gUnk_0203603C->win->bg,
        Sub_080C38D4(gUnk_0203603C->paletteSlot, 1),
        gUnk_0203603C->win->baseTile,
        gUnk_0203603C->win->choiceWindowId);
    gUnk_0203603C->choice->unk0 = 0;
    gUnk_0203603C->choice->cursor = 0;
    gUnk_0203603C->choice->unk4 = 0;
    Sub_0804AABC(gUnk_0203603C->choice->text[0], str0);
    Sub_0804AABC(gUnk_0203603C->choice->text[1], str1);
    gUnk_0203603C->choice->count = 2;
    return TRUE;
}

// 0x08063908
bool32 Sub_08063908(void)
{
    Window_FillPixels(gUnk_0203603C->win->choiceWindowId, 0xFF);
    Sub_0802C860(gUnk_0203603C->win->choiceWindowId, gUnk_0203603C->fontId, 13, 2, gUnk_0832ED84[0], 0, gUnk_0203603C->choice->text[0]);
    Sub_0802C860(gUnk_0203603C->win->choiceWindowId, gUnk_0203603C->fontId, 13, 18, gUnk_0832ED84[0], 0, gUnk_0203603C->choice->text[1]);
    Window_CopyToVram(gUnk_0203603C->win->choiceWindowId, WINDOW_COPY_BOTH);
    return TRUE;
}

// 0x08063978
bool32 Sub_08063978(void)
{
    gUnk_0203603C->choice->unk0 = 0;
    gUnk_0203603C->choice->cursor = 0;
    gUnk_0203603C->choice->unk4 = 0;
    Sub_08063908();
    return TRUE;
}

// 0x080639A0
u32 Sub_080639A0(void)
{
    struct KeyState *keys = Input_GetKeyState();

    if (keys->pressed & 1)
    {
        Sub_08029E54(0x128);
        return gUnk_0203603C->choice->cursor;
    }
    if (keys->pressed & 2)
        return 4;
    if (keys->pressed & 0x40)
    {
        Sub_08029E54(0x128);
        if (gUnk_0203603C->choice->cursor != 0)
            gUnk_0203603C->choice->cursor--;
        else
            gUnk_0203603C->choice->cursor = gUnk_0203603C->choice->count - 1;
        goto redraw;
    }
    if (keys->pressed & 0x80)
    {
        Sub_08029E54(0x128);
        if (gUnk_0203603C->choice->cursor < gUnk_0203603C->choice->count - 1)
            gUnk_0203603C->choice->cursor++;
        else
            gUnk_0203603C->choice->cursor = 0;
    redraw:
        Sub_08063908();
    }
    return 4;
}

// 0x08063A38
bool32 Sub_08063A38(void)
{
    Window_Remove(gUnk_0203603C->win->choiceWindowId);
    Free(gUnk_0203603C->choice);
    gUnk_0203603C->choice = NULL;
    return TRUE;
}

// 0x08063A60
u8 Sub_08063A60(const u8 *str0, const u8 *str1)
{
    u8 len0 = Sub_0804AB40(str0);
    u8 len1 = Sub_0804AB40(str1);

    return len0 > len1 ? len0 : len1;
}

// 0x08063A88
s32 Sub_08063A88(u8 windowId, u8 fontId, const u8 *str, u8 margin)
{
    s32 widthPx = Window_GetAttribute(windowId, WINDOW_ATTR_WIDTH) * 8;

    return widthPx - (Sub_0801AA50(fontId, str, -1) + margin);
}

// 0x08063AC8
void Sub_08063AC8(void)
{
    if (gUnk_0203603C != NULL && gUnk_0203603C->useWinEffect)
        Gfx_SetDispRegBits(0, 0x2000);
}

// 0x08063AF0
void Sub_08063AF0(void)
{
    if (gUnk_0203603C != NULL && gUnk_0203603C->useWinEffect)
        Gfx_ClearDispRegBits(0, 0x2000);
}

// 0x08063B18
void Sub_08063B18(const struct WinRectFixed *rect)
{
    if (gUnk_0203603C != NULL && gUnk_0203603C->useWinEffect)
    {
        Gfx_SetDispReg(0x40, ((rect->left >> 5) << 8) | (rect->right >> 5));
        Gfx_SetDispReg(0x44, ((rect->top >> 5) << 8) | (rect->bottom >> 5));
    }
}

// 0x08063B64
bool32 Sub_08063B64(s16 x, s16 y, u16 palSlot)
{
    gUnk_02036040 = AllocZeroed(sizeof(struct DialogArrow));
    gUnk_02036040->tileNum = Sub_080065D0(0x19C, 0x264, 1);
    Sprite_QueueTileCopy(gUnk_083284D0, OBJ_TILE_ADDR(gUnk_02036040->tileNum), 0x20);
    if (palSlot != 2)
        Sub_08063C58(palSlot);
    gUnk_02036040->sprite = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
    gUnk_02036040->sprite->oam.bits.shape = 0;
    gUnk_02036040->sprite->oam.bits.size = 0;
    gUnk_02036040->sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    gUnk_02036040->sprite->oam.bits.priority = 0;
    SET_TILE(gUnk_02036040->sprite, gUnk_02036040->tileNum);
    SpriteAnim_Start(gUnk_02036040->sprite, 0, 0);
    SpriteAnim_Update(gUnk_02036040->sprite, gUnk_0832EE0C[0]);
    Sub_08063C80(TRUE);
    return TRUE;
}

// 0x08063C58
void Sub_08063C58(u16 palSlot)
{
    Sub_08018E94(&gUnk_08237144, Sub_080C38EC(palSlot, 1), 0x20);
}

// 0x08063C80
void Sub_08063C80(u8 hidden)
{
    if (gUnk_02036040 != NULL)
        gUnk_02036040->sprite->hidden = hidden;
}

// 0x08063C9C
void Sub_08063C9C(void)
{
    if (gUnk_02036040 != NULL)
    {
        if (gUnk_02036040->timer % 8 == 0)
        {
            gUnk_02036040->sprite->x += gUnk_0832EE10[gUnk_02036040->frame];
            gUnk_02036040->frame ^= 1;
        }
        gUnk_02036040->timer = (gUnk_02036040->timer + 1) % 8;
    }
}

// 0x08063CE8
void Sub_08063CE8(void)
{
    if (gUnk_02036040 != NULL)
    {
        if (gUnk_02036040->sprite != NULL)
            CLEAR_SPRITE(gUnk_02036040->sprite);
        Sub_080066B8(gUnk_02036040->tileNum, 1);
        Free(gUnk_02036040);
        gUnk_02036040 = NULL;
    }
}

// 0x08063D1C
bool32 Sub_08063D1C(s16 x, s16 y)
{
    struct SpriteTemplate tpl;

    *(u32 *)&tpl = 0x30001;
    gUnk_02036044 = AllocZeroed(sizeof(struct DialogArrow));
    gUnk_02036044->sprite = Sprite_CreateRetryWithTiles(&tpl, x, y, 0, gUnk_082C3CA4);
    gUnk_02036044->tileNum = gUnk_02036044->sprite->tileNum;
    SpriteAnim_Update(gUnk_02036044->sprite, gUnk_082C3CC4);
    Sub_08063D80(FALSE);
    return TRUE;
}

// 0x08063D80
void Sub_08063D80(u8 hidden)
{
    if (gUnk_02036044 != NULL)
        gUnk_02036044->sprite->hidden = hidden;
}

// 0x08063D9C
void Sub_08063D9C(void)
{
    if (gUnk_02036044 != NULL)
    {
        if (gUnk_02036044->timer % 8 == 0)
            gUnk_02036044->frame ^= 1;
        gUnk_02036044->timer = (gUnk_02036044->timer + 1) % 8;
        SpriteAnim_Update(gUnk_02036044->sprite, gUnk_082C3CC4);
    }
}

// 0x08063DDC
void Sub_08063DDC(void)
{
    if (gUnk_02036044 != NULL)
    {
        if (gUnk_02036044->sprite != NULL)
            CLEAR_SPRITE(gUnk_02036044->sprite);
        Sub_080066B8(gUnk_02036044->tileNum, 16);
        Free(gUnk_02036044);
        gUnk_02036044 = NULL;
    }
}

// 0x08063E10
bool32 Sub_08063E10(s16 x, s16 y, u16 portraitId, u16 palSlot)
{
    gUnk_02036048 = AllocZeroed(sizeof(struct DialogPortrait));
    gUnk_02036048->x = x;
    gUnk_02036048->y = y;
    return TRUE;
}

// 0x08063E38
void Sub_08063E38(u16 portraitId, u16 palSlot)
{
    u32 high;
    u32 id;

    gUnk_02036048->timer = 0;
    high = (portraitId & 0xFF00) >> 8;
    id = portraitId & 0xFF;
    if (high == 0)
    {
        if (!gUnk_02036048->transitioning)
        {
            gUnk_02036048->transitioning = TRUE;
            gUnk_02036048->portraitId = 0;
            Sub_08029E54(0x25);
        }
        else
        {
            gUnk_02036048->transitioning = FALSE;
            gUnk_02036048->portraitId = id;
        }
    }
    else
    {
        gUnk_02036048->transitioning = FALSE;
        gUnk_02036048->portraitId = id;
    }
    gUnk_02036048->tileNum = Sub_080065D0(0x19C, 0x264, 0x30);
    Sprite_QueueTileCopy(gUnk_0832EE5C[gUnk_02036048->portraitId].tiles, OBJ_TILE_ADDR(gUnk_02036048->tileNum), 0x600);
    Sub_08018E94(gUnk_0832EE5C[gUnk_02036048->portraitId].palette, Sub_080C38EC(palSlot, 1), 0x20);
    gUnk_02036048->sprite = (struct SpriteObj *)Sprite_Alloc(gUnk_02036048->x, gUnk_02036048->y, 0);
    gUnk_02036048->targetId = portraitId;
    gUnk_02036048->sprite->oam.bits.shape = 0;
    gUnk_02036048->sprite->oam.bits.size = 2;
    gUnk_02036048->sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    gUnk_02036048->sprite->oam.bits.priority = 0;
    SET_TILE(gUnk_02036048->sprite, gUnk_02036048->tileNum);
    SpriteAnim_Start(gUnk_02036048->sprite, 0, 0);
}

// 0x08063F74
void Sub_08063F74(void)
{
    if (gUnk_02036048->sprite != NULL)
    {
        CLEAR_SPRITE(gUnk_02036048->sprite);
        gUnk_02036048->sprite = NULL;
    }
    Sub_080066B8(gUnk_02036048->tileNum, 0x30);
}

// 0x08063FA0
void Sub_08063FA0(u8 hidden)
{
    if (gUnk_02036048->sprite != NULL)
        gUnk_02036048->sprite->hidden = hidden;
}

// 0x08063FBC
void Sub_08063FBC(void)
{
    if (gUnk_02036048 != NULL && gUnk_02036048->sprite != NULL)
    {
        if (gUnk_02036048->transitioning && ++gUnk_02036048->timer > 15)
        {
            Sub_08063F74();
            Sub_08063E38(gUnk_02036048->targetId, 14);
            gUnk_02036048->transitioning = FALSE;
            gUnk_02036048->timer = 0;
        }
        SpriteAnim_Update(gUnk_02036048->sprite, gUnk_0832EE5C[gUnk_02036048->portraitId].anim);
    }
}

// 0x08064020
void Sub_08064020(void)
{
    if (gUnk_02036048 != NULL)
    {
        Free(gUnk_02036048);
        gUnk_02036048 = NULL;
    }
}

// 0x0806403C
bool32 Sub_0806403C(void)
{
    if (gUnk_02036048 == NULL)
        return TRUE;
    return gUnk_02036048->transitioning != FALSE;
}

// 0x0806405C
bool32 Sub_0806405C(void)
{
    u32 zero;

    if (gUnk_02036048 != NULL)
    {
        Sub_08063F74();
        Sub_08064020();
    }
    if (gUnk_02036040 != NULL)
        Sub_08063CE8();
    if (gUnk_0203603C != NULL)
    {
        Bg_ChangeX(gUnk_0203603C->win->bg, 0, 0);
        Bg_ChangeY(gUnk_0203603C->win->bg, 0, 0);
        Bg_FillTilemapRectRaw(gUnk_0203603C->win->bg, 0, 0, 0, 32, 32);
        Bg_CopyTilemapBufferToVram(gUnk_0203603C->win->bg);
        if (gUnk_0203603C->win->windowId != WINDOW_NONE)
            Window_Remove(gUnk_0203603C->win->windowId);
        Window_FreeAll();
        Sub_080636E8(gUnk_0203603C->win);
        zero = 0;
        CpuSet(&zero, gUnk_0203603C->win, CPU_SET_32BIT | CPU_SET_SRC_FIXED | (sizeof(struct DialogWindow) / 4));
        Free(gUnk_0203603C);
        gUnk_0203603C = NULL;
    }
    if (Sub_0806B864())
        Sub_0806B2F0();
    return TRUE;
}

// 0x08064118
void Sub_08064118(struct GameState *gs, u16 mask)
{
    gs->keys.held &= mask;
    gs->keys.pressed &= mask;
}
