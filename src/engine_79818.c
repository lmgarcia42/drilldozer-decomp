#include "engine_79818.h"

// External subroutines (mapped via ext_funcs.s or linked modules)
extern void *memcpy(void *dest, const void *src, unsigned long size);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08018EDC(s32 color, u16 offset, u32 size);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_08019B44(void);
extern void Sub_08019B54(s32 arg);
extern u8 Sub_08019B88(void);
extern void Sub_08029DF4(u8 speed);
extern void Sub_08029E54(u16 song);
extern u8 Sub_0802C760(void);
extern void Sub_0802C860(u8 windowId, u8 fontId, u8 x, u8 y, const u8 *colors, s8 speed, const u8 *str);
extern bool32 Sub_080486FC(void);
extern void *Sub_08048714(u8 bg, const void *src, u32 size, u16 offset, u8 isTilemap);
extern u8 *Sub_0804AABC(u8 *dest, const u8 *src);
extern u8 *Sub_0804AADC(u8 *dest, const u8 *src);
extern u8 *Sub_0804ABB0(u8 *dest, s32 value, s32 mode, u8 n);
extern void Sub_0804AF60(void);
extern void Sub_0804AF7C(u8 id, const u8 *str);
extern u8 *Sub_0804AF98(u8 *dest, const u8 *src);
extern void Sub_080762F8(struct GameState *gs, u32 music);
extern void Sub_08079718(u8 mode);
extern void Sub_0807B020(s32 map);
extern void Sub_0807B038(u8 level, u8 previous);
extern void Sub_0807B078(void);
extern void Sub_0807B09C(void);
extern s32 Sub_0807B0C0(void);
extern void Sub_0807B0DC(void);
extern void Sub_0807B0F8(void);
extern void Sub_0807B110(u8 selected, u8 area, u8 count, u8 last, u8 palSlot);
extern void Sub_0807B550(void);
extern void Sub_0807B610(void);
extern void Sub_0807B68C(u8 selected);
extern void Sub_0807B7D0(u8 index, u8 hidden);
extern void Sub_0807BC68(u8 kind, u16 x, u16 y, u8 palSlot);
extern void Sub_0807BEB0(void);
extern void Sub_0807BF18(u8 kind, u16 x1, u16 y1, u16 x2, u16 y2, u8 palSlot);
extern void Sub_0807C0E4(s16 cursor, s16 first, s16 last);
extern void Sub_0807C218(void);
extern void Sub_0807C274(u8 hidden);
extern void Sub_0807C2CC(s16 x, s16 y, u8 palSlot);
extern bool32 Sub_0807C3DC(void);
extern void Sub_0807C408(void);
extern void Sub_0807C458(struct Vec2s from, struct Vec2s to);
extern void Sub_0807C554(u8 palSlot, u8 index);
extern u8 Sub_0807C898(u8 kind, u16 x, u16 y, u8 palSlot);
extern void Sub_0807C9BC(u8 id);
extern bool32 Sub_0807C9F4(u8 id);
extern void Sub_0807CA28(u8 id);
extern void Sub_0807CA50(u8 id);
extern void Sub_080C38A4(u8 bgSlot, u8 count);
extern u16 Sub_080C38D4(u8 slot, u8 isOffset);
extern u16 Sub_080C38EC(u8 slot, u8 isOffset);
extern const u8 *Sub_080D31E4(u32 area);

// 0x08079818
void Sub_08079818(struct Task *task, struct AreaSelect *select)
{
    if (gUnk_083774CC[select->state](task, select))
    {
        Sub_0807B610();
        Sub_0807CA50(select->buttonA);
        Sub_0807CA50(select->buttonB);
        Sprite_BuildOam();
        Sub_08019B44();
    }
}

// 0x08079854
s32 Sub_08079854(struct Task *task, struct AreaSelect *select)
{
    Sub_0807A1D4(select);
    Sub_08019B54(1);
    Sub_0807A3F4(select, AREA_SELECT_STATE_LOAD);
    return TRUE;
}

// 0x08079874
s32 Sub_08079874(struct Task *task, struct AreaSelect *select)
{
    if (Sub_0807A2D4(select) == TRUE)
        Sub_0807A3F4(select, AREA_SELECT_STATE_SHOW);
    return TRUE;
}

// 0x08079894
s32 Sub_08079894(struct Task *task, struct AreaSelect *select)
{
    Bg_CopyToTilemapBuffer(2, gUnk_08376318, 0, 0);
    Bg_CopyTilemapBufferToVram(2);
    Bg_ShowAndSync(2);
    Bg_CopyToTilemapBuffer(1, gUnk_083768D8, 0, 0);
    Bg_CopyTilemapBufferToVram(1);
    Bg_ShowAndSync(1);
    Bg_CopyToTilemapBuffer(0, gUnk_08376790, 0, 0);
    Bg_FillTilemapRectRaw(0, 0, 21, 11, 9, 6);
    Sub_0807A3FC(select, FALSE);
    Window_PutTilemap(0);
    Sub_0807A6C4(select);
    Window_PutTilemap(2);
    Bg_CopyTilemapBufferToVram(0);
    Bg_ShowAndSync(0);
    Bg_ShowAndSync(3);
    Sub_08019084(-1, -4, 16, 0, 0xFFFF);
    Sub_08019B54(0);
    Sub_0807A3F4(select, AREA_SELECT_STATE_AREA);
    return TRUE;
}

// 0x08079954
s32 Sub_08079954(struct Task *task, struct AreaSelect *select)
{
    u8 nextMode;

    if (select->step == 0)
    {
        if (!Sub_0807C9F4(select->buttonA) || !Sub_0807C9F4(select->buttonB))
            return TRUE;
        Sub_08019084(-1, -4, 0, 16, 0xFFFF);
        select->step++;
    }
    if (Sub_08019B88())
        return TRUE;
    nextMode = select->nextMode;
    Sub_0807A2B8(select);
    Sub_0807C408();
    Sub_0807BEB0();
    Sub_0807ADC8(select);
    Sub_0807C218();
    Sub_0807B550();
    Sub_0807B0F8();
    Sub_0807C9BC(select->buttonA);
    Sub_0807C9BC(select->buttonB);
    Free(select);
    Task_Destroy(task);
    Sub_08079718(nextMode);
    return FALSE;
}

// 0x080799F0
s32 Sub_080799F0(struct Task *task, struct AreaSelect *select)
{
    struct KeyState *keys = Input_GetKeyState();

    if (Sub_08019B88())
        return TRUE;
    select->level = 0;
    Sub_0807AD60(select);
    Sub_0807C0E4(select->area, select->firstArea, select->lastArea);
    if (Sub_0807C3DC())
        return TRUE;
    if (Sub_0807B0C0() != 0xFF)
    {
        if (Sub_0807B0C0() == 1)
        {
            Sub_0807B550();
            Sub_0807A3FC(select, FALSE);
            Bg_CopyTilemapBufferToVram(0);
        }
        return TRUE;
    }
    if (keys->pressed & 0x80)
    {
        if (select->areaCount > 1 || select->extraOpen)
        {
            Sub_08029E54(0x128);
            if (select->area < select->areaCount - 1)
                select->area = select->area + 1;
            else if (select->extraOpen == 1 && select->area != AREA_EXTRA)
                select->area = AREA_EXTRA;
            else
                select->area = 0;
            Sub_0807C458(gUnk_083775FC[select->area], gUnk_083775FC[select->area]);
            Sub_0807A3FC(select, FALSE);
            Bg_CopyTilemapBufferToVram(0);
        }
    }
    else if (keys->pressed & 0x40)
    {
        if (select->areaCount > 1 || select->extraOpen)
        {
            Sub_08029E54(0x128);
            if (select->area != 0)
            {
                if (select->extraOpen == 1 && select->area == AREA_EXTRA)
                {
                    if (select->areaCount == AREA_COUNT)
                        select->area = select->areaCount - 2;
                    else
                        select->area = select->areaCount - 1;
                }
                else
                {
                    select->area = select->area - 1;
                }
            }
            else if (select->extraOpen == 1)
            {
                select->area = AREA_EXTRA;
            }
            else
            {
                select->area = select->areaCount - 1;
            }
            Sub_0807C458(gUnk_083775FC[select->area], gUnk_083775FC[select->area]);
            Sub_0807A3FC(select, FALSE);
            Bg_CopyTilemapBufferToVram(0);
        }
    }
    else if (keys->pressed & 1)
    {
        if (select->areaOpen[select->area])
        {
            Sub_0807A71C(select);
            Sub_0807B09C();
            Sub_08029E54(0x134);
            Sub_0807CA28(select->buttonA);
            Sub_0807A3F4(select, AREA_SELECT_STATE_LEVEL);
            Sub_0807A3FC(select, TRUE);
        }
        else
        {
            Sub_08029E54(0x107);
        }
    }
    else if (keys->pressed & 2)
    {
        Sub_08029E54(0x126);
        Sub_0807CA28(select->buttonB);
        Sub_0807A3F4(select, AREA_SELECT_STATE_LEAVE);
    }
    else
    {
        if (keys->held & 0x100)
        {
            if ((keys->held & 4) && GameState_HasItem(GameState_Get(), 1) == TRUE && !select->comboHeld)
            {
                select->comboHeld = 1;
                select->altPalette ^= 1;
                Sub_0807C554(2, select->altPalette);
                Sub_08029E54(0x134);
            }
        }
        if (keys->held == 0)
            select->comboHeld = 0;
    }
    return TRUE;
}

// 0x08079BBC
s32 Sub_08079BBC(struct Task *task, struct AreaSelect *select)
{
    struct KeyState *keys = Input_GetKeyState();
    s32 type;

    Sub_0807AD60(select);
    Sub_0807C0E4(select->area, select->firstArea, select->lastArea);
    if (Sub_0807C3DC())
        return TRUE;
    if (keys->pressed & 1)
    {
        Sub_0807CA28(select->buttonA);
        if (select->confirmCursor != 0)
        {
            Sub_0807C458(gUnk_083775FC[select->confirmCursor + AREA_COUNT], gUnk_083775FC[select->area]);
            Sub_0807A3FC(select, TRUE);
            Sub_0807C274(0);
            Sub_0807A3F4(select, AREA_SELECT_STATE_CLOSE_CONFIRM);
        }
        else
        {
            Sub_08029DF4(2);
            Sub_08029E54(0x134);
            Sub_0800B560(GameState_Get(), select->area);
            Sub_0807B020(gUnk_08377628[select->area].maps[select->level]);
            type = Map_GetType(gUnk_08377628[select->area].maps[select->level]);
            if (type != 1 && type != 3 && type != 5 && type != 7 && type != 9 && type != 10 && type != 11)
                Sub_0800B4F0(GameState_Get(), type);
            if (select->altPalette)
                Sub_0800BE8C(GameState_Get());
            select->nextMode = 2;
            Sub_0807A3F4(select, AREA_SELECT_STATE_LEAVE);
        }
    }
    else if (keys->pressed & 2)
    {
        Sub_0807CA28(select->buttonB);
        Sub_0807C458(gUnk_083775FC[select->confirmCursor + AREA_COUNT], gUnk_083775FC[select->area]);
        Sub_0807A3FC(select, TRUE);
        Sub_0807C274(0);
        Sub_0807A3F4(select, AREA_SELECT_STATE_CLOSE_CONFIRM);
    }
    else if (keys->pressed & 0x40)
    {
        if (select->confirmCursor == 1)
        {
            Sub_08029E54(0x128);
            Sub_0807C458(gUnk_083775FC[AREA_COUNT + 1], gUnk_083775FC[AREA_COUNT]);
            select->confirmCursor = 0;
        }
    }
    else if (keys->pressed & 0x80)
    {
        if (select->confirmCursor == 0)
        {
            Sub_08029E54(0x128);
            Sub_0807C458(gUnk_083775FC[AREA_COUNT], gUnk_083775FC[AREA_COUNT + 1]);
            select->confirmCursor = 1;
        }
    }
    else
    {
        if (keys->held & 0x100)
        {
            if ((keys->held & 4) && GameState_HasItem(GameState_Get(), 1) == TRUE && !select->comboHeld)
            {
                select->comboHeld = 1;
                select->altPalette ^= 1;
                Sub_0807C554(2, select->altPalette);
                Sub_08029E54(0x134);
            }
        }
        if (keys->held == 0)
            select->comboHeld = 0;
    }
    return TRUE;
}

// 0x08079D78
s32 Sub_08079D78(struct Task *task, struct AreaSelect *select)
{
    struct KeyState *keys = Input_GetKeyState();
    u8 previous = select->level;
    s32 levelCount = gUnk_08377628[select->area].levelCount;

    if (!select->lastLevelOpen[select->area] && levelCount > 1)
        levelCount--;
    Sub_0807AD60(select);
    if (levelCount == 1)
        Sub_0807C274(1);
    Sub_0807C0E4(select->area, -1, -1);
    if (Sub_0807C3DC())
        return TRUE;
    switch (Sub_0807B0C0())
    {
    case 3:
        Sub_0807A574(select);
        break;
    case 5:
        Sub_0807A3FC(select, TRUE);
        Sub_0807A574(select);
        Sub_0807B68C(select->level);
        break;
    default:
        return TRUE;
    }
    if (keys->pressed & 1)
    {
        if (!select->levelOpen[select->level])
        {
            Sub_08029E54(0x107);
        }
        else
        {
            Sub_0807C458(gUnk_083775FC[select->area], gUnk_083775FC[AREA_COUNT]);
            Sub_0807A4B0(select);
            Sub_0807C274(1);
            select->confirmCursor = 0;
            Sub_0807CA28(select->buttonA);
            Sub_0807A3F4(select, AREA_SELECT_STATE_OPEN_CONFIRM);
        }
    }
    else if (keys->pressed & 2)
    {
        Sub_08029E54(0x126);
        Sub_0807C274(0);
        Sub_0807CA28(select->buttonB);
        Window_ClearTilemap(3);
        Bg_CopyTilemapBufferToVram(3);
        Sub_0807B078();
        Sub_0807A3F4(select, AREA_SELECT_STATE_AREA);
    }
    else if (keys->pressed & 0x40)
    {
        if (select->level == 0)
            select->level = levelCount - 1;
        else
            select->level = select->level - 1;
        if (levelCount != 1)
        {
            Sub_0807B038(select->level, previous);
            Sub_08029E54(0x128);
        }
    }
    else if (keys->pressed & 0x80)
    {
        if (select->level == levelCount - 1)
            select->level = 0;
        else
            select->level = select->level + 1;
        if (levelCount != 1)
        {
            Sub_0807B038(select->level, previous);
            Sub_08029E54(0x128);
        }
    }
    else
    {
        if (keys->held & 0x100)
        {
            if ((keys->held & 4) && GameState_HasItem(GameState_Get(), 1) == TRUE && !select->comboHeld)
            {
                select->comboHeld = 1;
                select->altPalette ^= 1;
                Sub_0807C554(2, select->altPalette);
                Sub_08029E54(0x134);
            }
        }
        if (keys->held == 0)
            select->comboHeld = 0;
    }
    return TRUE;
}

// 0x08079F24
s32 Sub_08079F24(struct Task *task, struct AreaSelect *select)
{
    u16 palette = Sub_080C38D4(3, 1);

    switch (select->step)
    {
    case 0:
        Sub_08029E54(0x134);
        Bg_FillTilemapRect(0, 0xD4, 24, 13, 3, 2, palette);
        break;
    case 1:
        Bg_FillTilemapRect(0, 0xD4, 23, 13, 5, 2, palette);
        break;
    case 2:
        Bg_FillTilemapRect(0, 0xD4, 22, 12, 7, 4, palette);
        Sub_0807A51C(select);
        Window_PutTilemap(1);
        break;
    case 3:
        Bg_FillTilemapRect(0, 0xD5, 21, 11, 1, 1, palette);
        Bg_FillTilemapRect(0, 0xD6, 22, 11, 7, 1, palette);
        Bg_FillTilemapRect(0, 0xD7, 29, 11, 1, 1, palette);
        Bg_FillTilemapRect(0, 0xD8, 21, 12, 1, 5, palette);
        Bg_FillTilemapRect(0, 0xF8, 29, 12, 1, 5, palette);
        Bg_FillTilemapRect(0, 0xF5, 21, 16, 1, 1, palette);
        Bg_FillTilemapRect(0, 0xF6, 22, 16, 7, 1, palette);
        Bg_FillTilemapRect(0, 0xF7, 29, 16, 1, 1, palette);
        break;
    default:
        Sub_0807A3F4(select, AREA_SELECT_STATE_CONFIRM);
        return TRUE;
    }
    select->step++;
    Bg_CopyTilemapBufferToVram(0);
    return TRUE;
}

// 0x0807A07C
s32 Sub_0807A07C(struct Task *task, struct AreaSelect *select)
{
    u16 palette = Sub_080C38D4(3, 1);

    switch (select->step)
    {
    case 0:
        Sub_08029E54(0x126);
        Bg_FillTilemapRect(0, 0xD4, 22, 12, 6, 4, palette);
        break;
    case 1:
        Bg_FillTilemapRect(0, 0, 21, 11, 9, 6, palette);
        Bg_FillTilemapRect(0, 0xD4, 23, 13, 5, 2, palette);
        Bg_FillTilemapRect(0, 0xD5, 22, 12, 1, 1, palette);
        Bg_FillTilemapRect(0, 0xD8, 22, 13, 1, 2, palette);
        Bg_FillTilemapRect(0, 0xF5, 22, 15, 1, 1, palette);
        Bg_FillTilemapRect(0, 0xD7, 28, 12, 1, 1, palette);
        Bg_FillTilemapRect(0, 0xF8, 28, 13, 1, 2, palette);
        Bg_FillTilemapRect(0, 0xF7, 28, 15, 1, 1, palette);
        Bg_FillTilemapRect(0, 0xD6, 23, 12, 5, 1, palette);
        Bg_FillTilemapRect(0, 0xF6, 23, 15, 5, 1, palette);
        break;
    case 2:
        Bg_FillTilemapRect(0, 0, 21, 11, 9, 6, palette);
        break;
    default:
        Sub_0807A3F4(select, AREA_SELECT_STATE_LEVEL);
        break;
    }
    select->step++;
    Bg_CopyTilemapBufferToVram(0);
    return TRUE;
}

// 0x0807A1D4
void Sub_0807A1D4(struct AreaSelect *select)
{
    Dma_RequestFill(0, (void *)VRAM, 0x8000, DMA_REQUEST_32BIT);
    Dma_RequestFill(0, (void *)(VRAM + 0x8000), 0x8000, DMA_REQUEST_32BIT);
    Sub_08018EDC(0, 0, 0x400);
    Gfx_SetDispReg(0, 0);
    Gfx_InitBgSystem();
    Bg_InitFromTemplates(0, gUnk_083774A4, 4);
    Bg_ChangeX(0, 0, 0);
    Bg_ChangeY(0, 0, 0);
    Bg_ChangeX(1, 0, 0);
    Bg_ChangeY(1, 0, 0);
    Bg_ChangeX(2, 0, 0);
    Bg_ChangeY(2, 0, 0);
    Bg_ChangeX(3, 0, 0);
    Bg_ChangeY(3, 0, 0);
    Window_Init(gUnk_0837747C);
    Text_DeactivateAllPrinters();
    Gfx_SetDispReg(0, 0x1040);
    Bg_SetTilemapBuffer(0, select->tilemap0);
    Bg_SetTilemapBuffer(1, select->tilemap1);
    Bg_SetTilemapBuffer(2, select->tilemap2);
}

// 0x0807A2B8
void Sub_0807A2B8(struct AreaSelect *select)
{
    Bg_UnsetTilemapBuffer(1);
    Bg_UnsetTilemapBuffer(0);
    Bg_UnsetTilemapBuffer(2);
    Window_FreeAll();
}

// 0x0807A2D4
bool32 Sub_0807A2D4(struct AreaSelect *select)
{
    switch (select->step)
    {
    case 0:
        Sub_080C38A4(0, 15);
        break;
    case 1:
        Sub_08018E94(gUnk_08374504, 0, 0xA0);
        break;
    case 2:
        break;
    case 3:
        Sub_08048714(1, gUnk_083745A4, 0, 0, 0);
        break;
    case 4:
        Sub_08048714(2, gUnk_083751FC, 0, 0, 0);
        break;
    case 5:
        Sub_0807BC68(1, 8, 4, 0);
        break;
    case 6:
        Sub_0807AC34(select, 1);
        break;
    case 7:
        Sub_0807C2CC(gUnk_083775FC[select->area].x, gUnk_083775FC[select->area].y, 2);
        break;
    case 8:
        Sub_0807BF18(4, 70, 110, 70, 146, 0);
        Sub_0807C0E4(select->area, select->firstArea, select->lastArea);
        break;
    case 9:
        Sub_0807B0DC();
        break;
    case 10:
        select->buttonA = Sub_0807C898(0, 176, 134, 3);
        select->buttonB = Sub_0807C898(1, 163, 144, 4);
        break;
    default:
        if (Sub_080486FC())
            return FALSE;
        return TRUE;
    }
    select->step++;
    return FALSE;
}

// 0x0807A3F4
void Sub_0807A3F4(struct AreaSelect *select, u32 state)
{
    select->state = state;
    select->step = 0;
}

// 0x0807A3FC
void Sub_0807A3FC(struct AreaSelect *select, s32 showLevel)
{
    u8 text[60];
    u8 windowId = 0;

    memcpy(text, gUnk_083774F0, sizeof(text));
    if (select->levelOpen[select->level])
    {
        if (showLevel == TRUE)
            Sub_0804AABC(text, gUnk_08377364[select->area].levels[select->level]);
        else
            Sub_0804AABC(text, gUnk_08377364[select->area].title);
    }
    else
    {
        Sub_0804AABC(text, gUnk_08377364[select->area].locked[select->level]);
    }
    Window_FillPixels(windowId, 0xFF);
    Sub_0802C860(windowId, 2, 2, 3, gUnk_083774C0[2], 0, text);
    Window_CopyToVram(windowId, WINDOW_COPY_BOTH);
}

// 0x0807A4B0
void Sub_0807A4B0(struct AreaSelect *select)
{
    u8 text[60];
    s8 speed = 0;

    memcpy(text, gUnk_083774F0, sizeof(text));
    Sub_0804AABC(text, gUnk_08377364[select->area].confirm[select->level]);
    Window_FillPixels(0, 0xFF);
    Sub_0802C860(0, 2, 0, 3, gUnk_083774C0[2], speed, text);
    Window_CopyToVram(0, WINDOW_COPY_BOTH);
}

// 0x0807A51C
void Sub_0807A51C(struct AreaSelect *select)
{
    Window_FillPixels(1, 0x66);
    Sub_0802C860(1, 2, 5, 2, gUnk_083774C0[0], 0, gUnk_08377324);
    Sub_0802C860(1, 2, 5, 15, gUnk_083774C0[0], 0, gUnk_08377328);
    Window_CopyToVram(1, WINDOW_COPY_BOTH);
}

// 0x0807A574
void Sub_0807A574(struct AreaSelect *select)
{
    struct GameState *gs = GameState_Get();
    u8 text[32];
    u8 number[12];
    s32 i;
    s32 total;
    s32 found;

    if (gUnk_0837752C[select->area][select->level][0] == TREASURE_NONE || !Sub_0800B490(gs, 11))
    {
        Window_ClearTilemap(3);
        Bg_CopyTilemapBufferToVram(3);
        return;
    }
    total = 0;
    found = 0;
    for (i = 0; i < LEVEL_TREASURE_COUNT; i++)
    {
        if (gUnk_0837752C[select->area][select->level][i] == TREASURE_NONE)
            break;
        total++;
    }
    for (i = 0; i < total; i++)
    {
        if (Sub_0800B728(gs, gUnk_0837752C[select->area][select->level][i], 2))
            found++;
    }
    Sub_0804AABC(text, gUnk_08377318);
    Sub_0804AADC(text, gUnk_08376E95);
    Sub_0804ABB0(number, found, 0, 1);
    Sub_0804AADC(text, number);
    Sub_0804AADC(text, gUnk_0847343C);
    Sub_0804ABB0(number, total, 0, 1);
    Sub_0804AADC(text, number);
    Window_FillPixels(3, 0);
    Sub_0802C860(3, 0, 0, 0, gUnk_083774C0[1], 0, text);
    Window_CopyToVram(3, WINDOW_COPY_BOTH);
    Window_PutTilemap(3);
    Bg_CopyTilemapBufferToVram(3);
}

// 0x0807A6C4
void Sub_0807A6C4(struct AreaSelect *select)
{
    Window_FillPixels(2, 0);
    Sub_0802C860(2, 0, 12, 0, gUnk_083774C0[1], 0, gUnk_0837730C);
    Sub_0802C860(2, 0, 0, 12, gUnk_083774C0[1], 0, gUnk_08377310);
    Window_CopyToVram(2, WINDOW_COPY_BOTH);
}

// 0x0807A71C
void Sub_0807A71C(struct AreaSelect *select)
{
    s32 i;
    s32 selected = 0;
    s32 last = -1;
    s32 levelCount = gUnk_08377628[select->area].levelCount;

    if (!select->lastLevelOpen[select->area] && levelCount > 1)
        levelCount--;
    select->level = 0;
    for (i = 0; i < levelCount; i++)
    {
        if (gUnk_08377628[select->area].maps[i] == MAP_NONE)
            continue;
        if (gUnk_083776EC[select->area][i] == LEVEL_FLAG_ALWAYS)
        {
            select->levelOpen[i] = 1;
            last++;
        }
        else if (Sub_0800B490(GameState_Get(), gUnk_083776EC[select->area][i]) == TRUE
              || gUnk_083776EC[select->area][i] == 0)
        {
            select->levelOpen[i] = 1;
            last++;
        }
        else
        {
            select->levelOpen[i] = 0;
        }
    }
    select->levelOpen[0] = 1;
    if (gUnk_08377628[select->area].maps[1] == MAP_NONE)
        last = levelCount;
    for (i = 0; i < AREA_LEVEL_COUNT; i++)
    {
        if (select->levelNew[Map_GetType(gUnk_08377628[select->area].maps[i]) - 1] == 1)
            selected = i;
    }
    Sub_0807B110(selected, select->area, levelCount, last, 10);
    for (i = 0; i < AREA_LEVEL_COUNT; i++)
    {
        if (select->levelNew[Map_GetType(gUnk_08377628[select->area].maps[i]) - 1] == 1)
            Sub_0807B7D0(i, 0);
        else
            Sub_0807B7D0(i, 1);
    }
    if (selected != 0)
    {
        select->level = selected;
        Sub_0807A3FC(select, TRUE);
    }
}

// 0x0807A8B0
void Sub_0807A8B0(u8 *dest, u8 area, u8 level)
{
    Sub_0804AABC(dest, Sub_080D31E4(area));
    Sub_0804AADC(dest, gUnk_08473378);
    Sub_0804AADC(dest, gUnk_08377628[area].names[level]);
}

// 0x0807A8FC
void Sub_0807A8FC(u8 *dest, u8 area, u8 level)
{
    s32 number;

    Sub_0804AABC(dest, Sub_080D31E4(area));
    number = level;
    if (area == AREA_EXTRA)
    {
        number = 0;             // its levels are not numbered
    }
    else if (area == 4)
    {
        if (number == 1)
            number = 2;
        Sub_0804AADC(dest, gUnk_0837756B[number]);
    }
    else
    {
        Sub_0804AADC(dest, gUnk_0837756B[level]);
    }
    Sub_0804AADC(dest, gUnk_08473378);
    Sub_0804AADC(dest, gUnk_08377628[area].names[level]);
}

// 0x0807A984
void Sub_0807A984(u8 *dest, u8 area, u8 level)
{
    Sub_0804AF60();
    Sub_0804AF7C(0, gUnk_08377628[area].names[level]);
    if (area == AREA_EXTRA)
        Sub_0804AF98(dest, gUnk_0847338C);
    else
        Sub_0804AF98(dest, gUnk_0847337C);
}

// 0x0807A9D8
bool32 Sub_0807A9D8(struct GameState *gs, s32 area)
{
    switch (area)
    {
    case 1:
        if (Sub_0800B490(gs, 1) == TRUE && Sub_0800B490(gs, 2) == TRUE)
            return TRUE;
        break;
    case 2:
        if (Sub_0800B490(gs, 3) == TRUE && Sub_0800B490(gs, 4) == TRUE)
            return TRUE;
        break;
    case 3:
        if (Sub_0800B490(gs, 5) == TRUE && Sub_0800B490(gs, 6) == TRUE)
            return TRUE;
        break;
    case 4:
        if (Sub_0800B490(gs, 7) == TRUE && Sub_0800B490(gs, 8) == TRUE)
            return TRUE;
        break;
    case 5:
        if (Sub_0800B490(gs, 9) == TRUE)
            return TRUE;
        break;
    case 6:
        if (Sub_0800B490(gs, 10) == TRUE && Sub_0800B490(gs, 11) == TRUE)
            return TRUE;
        break;
    case 7:
        break;
    }
    return FALSE;
}

// 0x0807AA80
bool32 Sub_0807AA80(struct GameState *gs, s32 area, s32 lastLevelOpen)
{
    switch (area)
    {
    case 1:
        if (Sub_0807A9D8(gs, area) == TRUE)
        {
            if (lastLevelOpen == TRUE)
                return Sub_0800B490(gs, 13);
            return TRUE;
        }
        break;
    case 2:
        if (Sub_0807A9D8(gs, area) == TRUE)
        {
            if (lastLevelOpen == TRUE)
                return Sub_0800B490(gs, 14);
            return TRUE;
        }
        break;
    case 3:
        if (Sub_0807A9D8(gs, area) == TRUE)
        {
            if (lastLevelOpen == TRUE)
                return Sub_0800B490(gs, 15);
            return TRUE;
        }
        break;
    case 4:
        if (Sub_0807A9D8(gs, area) == TRUE)
        {
            if (lastLevelOpen == TRUE)
                return Sub_0800B490(gs, 16);
            return TRUE;
        }
        break;
    case 5:
        if (Sub_0807A9D8(gs, area) == TRUE)
        {
            if (lastLevelOpen == TRUE)
                return Sub_0800B490(gs, 17);
            return TRUE;
        }
        break;
    case 6:
        if (Sub_0807A9D8(gs, area) == TRUE)
        {
            if (lastLevelOpen == TRUE)
                return Sub_0800B490(gs, 18);
            return TRUE;
        }
        break;
    case 7:
        return TRUE;
    }
    return FALSE;
}

// 0x0807AB60
bool32 Sub_0807AB60(struct GameState *gs, s32 area)
{
    switch (area)
    {
    case 1:
        if (Sub_0807A9D8(gs, area) == TRUE && (!Sub_0800B4D0(gs, 3) || !Sub_0800B4D0(gs, 4)))
            return TRUE;
        break;
    case 2:
        if (Sub_0807A9D8(gs, area) == TRUE && (!Sub_0800B4D0(gs, 5) || !Sub_0800B4D0(gs, 6)))
            return TRUE;
        break;
    case 3:
        if (Sub_0807A9D8(gs, area) == TRUE && (!Sub_0800B4D0(gs, 7) || !Sub_0800B4D0(gs, 8)))
            return TRUE;
        break;
    case 4:
        if (Sub_0807A9D8(gs, area) == TRUE && !Sub_0800B4D0(gs, 9))
            return TRUE;
        break;
    case 5:
        if (Sub_0807A9D8(gs, area) == TRUE && (!Sub_0800B4D0(gs, 10) || !Sub_0800B4D0(gs, 11)))
            return TRUE;
        break;
    case 6:
    case 7:
        break;
    }
    return FALSE;
}

// 0x0807AC34
void Sub_0807AC34(struct AreaSelect *select, u8 palSlot)
{
    s32 i;
    struct SpriteObj *sprite;

    select->tileNum = Sub_080065D0(0, 0x3FF, 0x18);
    Sprite_QueueTileCopy(gUnk_08376B6C, (void *)(Sprite_GetTileBase() + select->tileNum * 32), 0x300);
    Sub_08018E94(gUnk_08376E6C, Sub_080C38EC(palSlot, 1), 0x20);
    for (i = 0; i < AREA_COUNT; i++)
    {
        sprite = (struct SpriteObj *)Sprite_Alloc(gUnk_083775FC[i].x, gUnk_083775FC[i].y, 0);
        select->markers[i] = sprite;
        sprite->priority = i + 2;
        sprite->oam.bits.shape = 0;
        sprite->oam.bits.size = 1;
        sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        sprite->oam.bits.priority = 0;
        Sprite_SetTileNum((struct Sprite *)sprite, select->tileNum);
        SpriteAnim_Start(sprite, 0, 0);
        switch (select->areaStatus[i])
        {
        case AREA_STATUS_LOCKED:
            select->markers[i]->hidden = 1;
            SpriteAnim_ApplyFrame(select->markers[i], gUnk_08377594);
            break;
        case AREA_STATUS_OPEN:
            SpriteAnim_ApplyFrame(select->markers[i], gUnk_0837759C);
            break;
        case AREA_STATUS_CLEARED:
            SpriteAnim_ApplyFrame(select->markers[i], gUnk_08377594);
            break;
        }
    }
}

// 0x0807AD60
void Sub_0807AD60(struct AreaSelect *select)
{
    s32 i;

    for (i = 0; i < AREA_COUNT; i++)
    {
        switch (select->areaStatus[i])
        {
        case AREA_STATUS_LOCKED:
            select->markers[i]->hidden = 1;
            SpriteAnim_Update(select->markers[i], gUnk_08377594);
            break;
        case AREA_STATUS_OPEN:
            SpriteAnim_Update(select->markers[i], gUnk_0837759C);
            break;
        case AREA_STATUS_CLEARED:
            SpriteAnim_Update(select->markers[i], gUnk_08377594);
            break;
        }
    }
}

// 0x0807ADC8
void Sub_0807ADC8(struct AreaSelect *select)
{
    s32 i;

    for (i = 0; i < AREA_COUNT; i++)
    {
        if (select->markers[i] != NULL)
            Sprite_Clear((struct Sprite *)select->markers[i]);
    }
    Sub_080066B8(select->tileNum, 0x18);
}

// 0x0807ADF4
void Sub_0807ADF4(void)
{
    struct AreaSelect *select = AllocZeroed(sizeof(struct AreaSelect));
    struct GameState *gs;
    s32 i;
    s32 area;
    s32 lastLevelOpen;

    select->state = AREA_SELECT_STATE_INIT;
    select->step = 0;
    select->nextMode = 1;
    Gfx_ClearDispRegBits(0x50, 0);
    gs = GameState_Get();
    select->area = 0xFF;
    if (Sub_0800B490(gs, 1) == TRUE)
        select->extraOpen = 1;
    if (Sub_0800B490(gs, 11) == TRUE)
    {
        select->area = Sub_0802C760();
        if (gs->mapArea != 0 && select->area != gs->mapArea - 1)
            select->area = gs->mapArea - 1;
    }
    else
    {
        area = 1;
        for (i = 1; i < AREA_COUNT; i++)
        {
            if (Sub_0807AB60(gs, i) == TRUE)
            {
                select->area = area;
                break;
            }
            area++;
        }
    }
    if (select->area > 5)
        select->area = 0;
    select->levelFlags[0] = 1;
    for (i = 2; i <= 12; i++)
    {
        if (Sub_0800B490(GameState_Get(), i - 1) == TRUE)
            select->levelFlags[i - 1] = 1;
        else
            select->levelFlags[i - 1] = 0;
    }
    for (i = 0; i < 6; i++)
    {
        select->lastLevelOpen[i] = Sub_0800B7DC(GameState_Get(), i, 2);
        select->levelFlags[i + 12] = select->lastLevelOpen[i];
    }
    select->levelNew[0] = 0;
    for (i = 2; i <= 18; i++)
    {
        if (!Sub_0800B4D0(GameState_Get(), i) && select->levelFlags[i - 1] == 1)
            select->levelNew[i - 1] = 1;
        else
            select->levelNew[i - 1] = 0;
    }
    select->levelNew[11] = 0;
    select->areaOpen[0] = 1;
    for (i = 1; i < ARRAY_COUNT(select->areaOpen); i++)
    {
        if (gUnk_08377620[i - 1] == 0xFF)
            select->areaOpen[i] = 0;
        else if (Sub_0800B490(GameState_Get(), gUnk_08377620[i - 1]) == TRUE)
            select->areaOpen[i] = 1;
    }
    for (i = 1; i <= AREA_COUNT; i++)
    {
        if (select->areaOpen[i - 1] == 1)
        {
            lastLevelOpen = Sub_0800B7DC(gs, i - 1, 2);
            if (Sub_0807AA80(gs, i, lastLevelOpen) == TRUE)
                select->areaStatus[i - 1] = AREA_STATUS_CLEARED;
            else
                select->areaStatus[i - 1] = AREA_STATUS_OPEN;
        }
        else
        {
            select->areaStatus[i - 1] = AREA_STATUS_LOCKED;
        }
    }
    i = 0;
    if (select->areaOpen[i])
    {
        do
        {
            select->areaCount++;
            i++;
        } while (i < AREA_COUNT && select->areaOpen[i]);
    }
    select->levelOpen[0] = 1;
    if (select->areaCount == 1 && !select->extraOpen)
    {
        select->firstArea = 0;
        select->lastArea = 0;
    }
    else
    {
        select->firstArea = -1;
        select->lastArea = -1;
    }
    Sub_080762F8(gs, 0x146);
    select->task = Task_Create((TaskFunc)Sub_08079818, select, 0x1801);
}
