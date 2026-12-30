#include "engine_963c4.h"

#define SOUND_NO            0x107
#define SOUND_OPEN_BOX      0x125
#define SOUND_CANCEL        0x126
#define SOUND_CURSOR        0x128
#define SOUND_CONFIRM       0x134
#define FANFARE_BOUGHT      0xB7

#define KEYS_DOWN           0x80
#define KEYS_UP             0x40

#define TASK_PRIORITY       0x1801

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_08019B44(void);
extern void Sub_08019B54(s32 arg);
extern u8 Sub_08019B88(void);                                               // Is a fade running
extern void Sub_08029B20(u16 song);
extern bool32 Sub_08029B70(u8 resume);
extern bool8 Sub_0802A014(void);
extern u32 Sub_0802BBF8(struct GameState *gs);                              // Money
extern void Sub_0802BC14(struct GameState *gs, s32 delta);
extern s32 Sub_08063A88(u8 windowId, u8 fontId, const u8 *str, u8 margin);
extern bool32 Sub_08063B64(s16 x, s16 y, u16 palSlot);                      // Prompt arrow
extern void Sub_08063C80(u8 hidden);
extern void Sub_08063C9C(void);
extern void Sub_08063CE8(void);
extern void Sub_08079718(u8 mode);
extern void Sub_080C38A4(u8 bgSlot, u8 count);
extern u16 Sub_080C38D4(u8 slot, u8 isOffset);
extern u16 Sub_080C38EC(u8 slot, u8 isOffset);

// 0x080963C4
void Sub_080963C4(struct Shop *shop, u32 palSlot)
{
    struct SpriteObj *sprite;

    shop->scrollTileNum = Sub_080065D0(0, 0x3FF, 1);
    Sprite_QueueTileCopy(gUnk_083CF47C, OBJ_TILE_ADDR(shop->scrollTileNum), 32);
    Sub_08018E94(gUnk_083CF49C, Sub_080C38EC(palSlot, 1), 32);
    sprite = (struct SpriteObj *)Sprite_Alloc(226, 46, 0);
    shop->scrollBar = sprite;
    sprite->oam.bits.priority = 1;
    sprite->oam.bits.shape = 0;
    sprite->oam.bits.size = 0;
    sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    SET_TILE(sprite, shop->scrollTileNum);
}

// 0x08096470
void Sub_08096470(struct Shop *shop)
{
    s8 direction;
    s32 first;
    u8 prevCursor;
    u8 cursor;

    if (shop->scrollBar == NULL)
        return;

    prevCursor = shop->prevCursor;
    direction = 0;
    cursor = shop->cursor;
    if (prevCursor != cursor)
    {
        if (prevCursor > cursor)
            direction = -1;
        else if (prevCursor < cursor)
            direction = 1;
    }
    if (direction == 0)
        return;

    shop->prevCursor = shop->cursor;
    if (direction == 1)
    {
        if (shop->prevLine != SHOP_LINE_COUNT - 1)
            return;
        first = cursor;
        if (first > SHOP_LINE_COUNT - 2)
            first -= SHOP_LINE_COUNT - 1;
        else
            first = 0;
    }
    else
    {
        if (shop->prevLine != 0)
            return;
        first = shop->last - 1;
        if (first <= SHOP_LINE_COUNT - 2)
            first = 0;
        else
            first -= SHOP_LINE_COUNT - 1;
    }
    shop->scrollBar->y = first * 6 + 46;
}

// 0x080964D8
void Sub_080964D8(struct Shop *shop)
{
    if (shop->scrollBar != NULL)
    {
        CLEAR_SPRITE(shop->scrollBar);
        Sub_080066B8(shop->scrollTileNum, 1);
    }
}

// 0x080964F4
void Sub_080964F4(struct Task *task, struct Shop *shop)
{
    if (gUnk_083CF568[shop->state](task, shop) == TRUE)
    {
        Sub_08096470(shop);
        Sub_0807CA50(shop->buttonA);
        Sub_0807CA50(shop->buttonB);
    }
    Sprite_BuildOam();
    Sub_08019B44();
}

// 0x08096530
s32 Sub_08096530(struct Task *task, struct Shop *shop)
{
    Sub_08096C94(shop);
    Sub_08019B54(1);
    Sub_08096F20(shop, SHOP_STATE_LOAD);
    return TRUE;
}

// 0x08096550
s32 Sub_08096550(struct Task *task, struct Shop *shop)
{
    if (Sub_08096D9C(shop) == TRUE)
        Sub_08096F20(shop, SHOP_STATE_SHOW);
    return TRUE;
}

// 0x08096570
s32 Sub_08096570(struct Task *task, struct Shop *shop)
{
    Bg_FillTilemapRectRaw(3, 0, 0, 0, 30, 20);
    Bg_FillTilemapRectRaw(1, 0, 0, 0, 30, 20);
    Bg_FillTilemapRectRaw(0, 0, 0, 0, 30, 20);
    Bg_CopyToTilemapBuffer(3, gUnk_083CEFE4, 0, 0);
    Bg_CopyToTilemapBuffer(1, gUnk_083CF2BC, 0, 0);
    Sub_0805D130(2);
    Sub_080971F4(shop, 0);
    Sub_08097388(shop, SHOP_TEXT_DESCRIPTION);
    Sub_0809744C(shop);
    Sub_08097498(shop);
    Window_CopyToVram(0, WINDOW_COPY_TILES);
    Window_CopyToVram(1, WINDOW_COPY_TILES);
    Window_CopyToVram(2, WINDOW_COPY_TILES);
    Window_CopyToVram(4, WINDOW_COPY_TILES);
    Window_CopyToVram(5, WINDOW_COPY_TILES);
    Window_PutTilemap(0);
    Window_PutTilemap(1);
    Window_PutTilemap(2);
    Window_PutTilemap(4);
    Window_PutTilemap(5);
    Bg_CopyTilemapBufferToVram(3);
    Bg_CopyTilemapBufferToVram(1);
    Bg_CopyTilemapBufferToVram(0);
    Bg_ShowAndSync(3);
    Bg_ShowAndSync(1);
    Bg_ShowAndSync(0);
    Sub_08019084(-1, -4, 16, 0, 0xFFFF);
    Sub_08019B54(0);
    Sub_08096F20(shop, SHOP_STATE_WELCOME);
    return TRUE;
}

// 0x08096688
s32 Sub_08096688(struct Task *task, struct Shop *shop)
{
    u32 cursor;
    u8 showGear;
    struct GameState *gs;

    switch (shop->step)
    {
    case 0:
        if (!Sub_0807C9F4(shop->buttonA) || !Sub_0807C9F4(shop->buttonB))
            break;
        if (shop->showGear == TRUE)
            Sub_08019084(-1, -4, 0, 16, 0xFFFF);
        else
            Sub_08019084(-1, -4, 0, 16, 0xFFFF);
        shop->step++;
        break;
    case 1:
        if (Sub_08019B88())
            break;
        Sub_08096D78(shop);
        shop->step++;
        break;
    case 2:
        Sub_0807C9BC(shop->buttonA);
        Sub_0807C9BC(shop->buttonB);
        shop->step++;
        break;
    case 3:
        Sub_0807C6CC(0);
        Sub_0807C6CC(1);
        shop->step++;
        break;
    case 4:
        Sub_0807C87C(&shop->icon);
        Sub_0807BEB0();
        Sub_080964D8(shop);
        Sub_0807C218();
        Sub_0805D10C(&shop->drillIcon);
        shop->step++;
        break;
    default:
        cursor = shop->cursor;
        gs = shop->gs;
        showGear = shop->showGear;
        Free(shop->items);
        shop->items = NULL;
        Free(shop);
        Task_Destroy(task);
        if (showGear == TRUE)
            Sub_0805CF00(gs, 3, cursor);
        else
            Sub_08079718(1);
        return FALSE;
    }
    return TRUE;
}

// 0x080967B8
s32 Sub_080967B8(struct Task *task, struct Shop *shop)
{
    struct KeyState *keys = Input_GetKeyState();

    Sub_0807C0E4(shop->cursor, 0, SHOP_ITEM_COUNT - 1);
    Sub_0807C724(0, shop->line);
    if (keys->repeated & KEYS_DOWN)
    {
        if (shop->cursor < SHOP_ITEM_COUNT - 1)
        {
            shop->prevCursor = shop->cursor;
            shop->cursor++;
            Sub_08029E54(SOUND_CURSOR);
            Sub_080971F4(shop, 0);
            Sub_08097388(shop, SHOP_TEXT_DESCRIPTION);
        }
    }
    else if (keys->repeated & KEYS_UP)
    {
        if (shop->cursor != 0)
        {
            shop->prevCursor = shop->cursor;
            shop->cursor--;
            Sub_08029E54(SOUND_CURSOR);
            Sub_080971F4(shop, 1);
            Sub_08097388(shop, SHOP_TEXT_DESCRIPTION);
        }
    }
    else if (keys->pressed & A_BUTTON)
    {
        Sub_0807CA28(shop->buttonA);
        if (shop->cursor == SHOP_ITEM_COUNT - 1)
        {
            Sub_08029E54(SOUND_CONFIRM);
            Sub_08096F20(shop, SHOP_STATE_GOODBYE);
        }
        else if (Sub_08097538(shop))
        {
            Sub_08096F20(shop, SHOP_STATE_CONFIRM);
            shop->nextState = SHOP_STATE_BUY;
        }
    }
    else if (keys->pressed & B_BUTTON)
    {
        Sub_08029E54(SOUND_CANCEL);
        Sub_0807CA28(shop->buttonB);
        Sub_08096F20(shop, SHOP_STATE_GOODBYE);
    }
    return TRUE;
}

// 0x0809688C
s32 Sub_0809688C(struct Task *task, struct Shop *shop)
{
    struct KeyState *keys = Input_GetKeyState();
    struct ShopItem *item = &shop->items[shop->cursor];

    if (shop->confirmCursor == 1)
    {
        Sub_08097388(shop, SHOP_TEXT_DESCRIPTION);
        Sub_08096F20(shop, SHOP_STATE_LIST);
    }
    else if (shop->step == 0)
    {
        Sub_08063B64(155, 143, 14);
        Sub_08063C80(0);
        if (shop->money >= item->price)
        {
            shop->money -= item->price;
            Sub_0802BC14(shop->gs, -item->price);
            switch (shop->cursor)
            {
            case 0:
                shop->gs->energyTanks++;
                shop->gs->energy = (shop->gs->energyTanks + 1) * 100;
                Sub_08097804(shop);
                shop->showGear = TRUE;
                Sub_08063CE8();
                Sub_08096F20(shop, SHOP_STATE_LEAVE);
                return TRUE;
            case 1:
                shop->gs->unk73 = 1;
                item->status = SHOP_ITEM_BOUGHT;
                shop->showGear = TRUE;
                Sub_08063CE8();
                Sub_08096F20(shop, SHOP_STATE_LEAVE);
                return TRUE;
            case 2:
                shop->gs->unk73 = 2;
                item->status = SHOP_ITEM_BOUGHT;
                shop->showGear = TRUE;
                Sub_08063CE8();
                Sub_08096F20(shop, SHOP_STATE_LEAVE);
                return TRUE;
            default:
                Sub_08029B20(FANFARE_BOUGHT);
                item->status = SHOP_ITEM_MAP_BOUGHT;
                Sub_0800B7DC(shop->gs, shop->cursor - SHOP_FIRST_MAP, 0);
                Sub_08097388(shop, SHOP_TEXT_BOUGHT);
                Sub_0809744C(shop);
                Sub_080971F4(shop, 2);
                break;
            }
        }
        else
        {
            Sub_08097388(shop, SHOP_TEXT_NO_MONEY);
        }
        shop->step++;
    }
    else if (Sub_08029B70(1))
    {
        Sub_08063C9C();
        if (keys->pressed & (A_BUTTON | B_BUTTON))
        {
            Sub_08029E54(SOUND_CONFIRM);
            if (keys->pressed & A_BUTTON)
                Sub_0807CA28(shop->buttonA);
            else
                Sub_0807CA28(shop->buttonB);
            Sub_08063CE8();
            Sub_08097388(shop, SHOP_TEXT_DESCRIPTION);
            Sub_08096F20(shop, SHOP_STATE_LIST);
        }
    }
    return TRUE;
}

// 0x080969E4
s32 Sub_080969E4(struct Task *task, struct Shop *shop)
{
    struct KeyState *keys = Input_GetKeyState();

    switch (shop->step)
    {
    case 0:
        if (Sub_08096F28(shop))
        {
            shop->confirmCursor = 0;
            Sub_0807C724(1, 0);
            shop->step++;
        }
        break;
    case 1:
        Sub_0807C704(1, 0);
        shop->step++;
        break;
    case 2:
        Sub_0807C724(1, shop->confirmCursor);
        if (keys->pressed & A_BUTTON)
        {
            shop->step++;
            Sub_0807CA28(shop->buttonA);
            if (shop->confirmCursor != 0)
                shop->nextState = SHOP_STATE_LIST;
            Sub_0807C704(1, 1);
        }
        else if (keys->pressed & B_BUTTON)
        {
            shop->confirmCursor = 1;
            shop->step++;
            shop->nextState = SHOP_STATE_LIST;
            Sub_0807CA28(shop->buttonB);
            Sub_0807C704(1, 1);
            Sub_08097388(shop, SHOP_TEXT_DESCRIPTION);
        }
        else if (keys->pressed & KEYS_DOWN)
        {
            shop->confirmCursor ^= 1;
            Sub_08029E54(SOUND_CURSOR);
        }
        else if (keys->pressed & KEYS_UP)
        {
            shop->confirmCursor ^= 1;
            Sub_08029E54(SOUND_CURSOR);
        }
        break;
    case 3:
        if (Sub_08097088(shop))
            Sub_08096F20(shop, shop->nextState);
        break;
    }
    return TRUE;
}

// 0x08096AC8
s32 Sub_08096AC8(struct Task *task, struct Shop *shop)
{
    struct KeyState *keys = Input_GetKeyState();

    switch (shop->step)
    {
    case 0:
        Sub_0807C704(0, 1);
        Sub_0807C274(1);
        Sub_0807C0E4(shop->cursor, 0, 4);
        Sub_08097388(shop, SHOP_TEXT_GOODBYE);
        Sub_08063B64(155, 143, 14);
        Sub_08063C80(0);
        shop->step++;
        break;
    case 1:
        Sub_08063C9C();
        if (keys->pressed & (A_BUTTON | B_BUTTON))
        {
            Sub_08029E54(SOUND_CANCEL);
            if (keys->pressed & A_BUTTON)
                Sub_0807CA28(shop->buttonA);
            else
                Sub_0807CA28(shop->buttonB);
            Sub_08063CE8();
            Sub_08096F20(shop, SHOP_STATE_LEAVE);
        }
        break;
    }
    return TRUE;
}

// 0x08096B58
s32 Sub_08096B58(struct Task *task, struct Shop *shop)
{
    struct KeyState *keys = Input_GetKeyState();

    switch (shop->step)
    {
    case 0:
        if (shop->isReturn == TRUE)
        {
            Sub_08097388(shop, SHOP_TEXT_BOUGHT);
            Sub_08063B64(155, 143, 14);
            Sub_08063C80(0);
        }
        else
        {
            Sub_08097388(shop, SHOP_TEXT_WELCOME);
            Sub_08063B64(155, 143, 14);
            Sub_08063C80(0);
        }
        shop->step++;
        break;
    case 1:
        if (shop->isReturn == TRUE)
        {
            if (!Sub_08019B88())
                shop->step++;
        }
        else
        {
            shop->step = 2;
        }
        break;
    case 2:
        if (shop->isReturn == TRUE && Sub_0802A014() == TRUE)
            break;
        if (shop->icon.sprite->x + 7 < 0)
        {
            shop->icon.sprite->x += 7;
        }
        else
        {
            shop->icon.sprite->x = 0;
            shop->step++;
        }
        break;
    case 3:
        Sub_08063C9C();
        if (shop->isReturn == TRUE)
        {
            if (keys->pressed & A_BUTTON)
            {
                Sub_08029E54(SOUND_CONFIRM);
                Sub_0807CA28(shop->buttonA);
                Sub_08097388(shop, SHOP_TEXT_DESCRIPTION);
                shop->step++;
            }
        }
        else if (keys->pressed & (A_BUTTON | B_BUTTON))
        {
            Sub_08029E54(SOUND_CONFIRM);
            if (keys->pressed & A_BUTTON)
            {
                Sub_0807CA28(shop->buttonA);
                Sub_08097388(shop, SHOP_TEXT_DESCRIPTION);
            }
            else if (keys->pressed & B_BUTTON)
            {
                Sub_0807CA28(shop->buttonB);
                Sub_08063CE8();
                Sub_08096F20(shop, SHOP_STATE_GOODBYE);
                break;
            }
            Sub_0807C274(0);
            Sub_0807C704(0, 0);
            shop->step++;
        }
        break;
    default:
        Sub_08063CE8();
        Sub_08096F20(shop, SHOP_STATE_LIST);
        break;
    }
    return TRUE;
}

// 0x08096C94
void Sub_08096C94(struct Shop *shop)
{
    Dma_RequestFill(0, (void *)0x06000000, 0x8000, 1);
    Dma_RequestFill(0, (void *)0x06008000, 0x8000, 1);
    Gfx_SetDispReg(0, 0);
    Gfx_InitBgSystem();
    Bg_InitFromTemplates(0, gUnk_083CF520, ARRAY_COUNT(gUnk_083CF520));
    Bg_ChangeX(0, 0, 0);
    Bg_ChangeY(0, 0, 0);
    Bg_ChangeX(1, 0, 0);
    Bg_ChangeY(1, 0, 0);
    Bg_ChangeX(2, 0, 0);
    Bg_ChangeY(2, 0, 0);
    Bg_ChangeX(3, 0, 0);
    Bg_ChangeY(3, 0, 0);
    Window_Init(gUnk_083CF4E8);
    Text_DeactivateAllPrinters();
    Gfx_SetDispReg(0, 0x1040);
    Bg_SetTilemapBuffer(3, shop->tilemap3);
    Bg_SetTilemapBuffer(1, shop->tilemap1);
    Bg_SetTilemapBuffer(0, shop->tilemap0);
    Bg_SetTilemapBuffer(2, shop->tilemap2);
}

// 0x08096D78
void Sub_08096D78(struct Shop *shop)
{
    Bg_UnsetTilemapBuffer(3);
    Bg_UnsetTilemapBuffer(1);
    Bg_UnsetTilemapBuffer(0);
    Bg_UnsetTilemapBuffer(2);
    Window_FreeAll();
}

// 0x08096D9C
bool32 Sub_08096D9C(struct Shop *shop)
{
    switch (shop->step)
    {
    case 0:
        Sub_080C38A4(3, 15);
        break;
    case 1:
        Sub_08018E94(gUnk_083CEF64, 0, 0x80);
        break;
    case 2:
        break;
    case 3:
        Sub_08048714(1, gUnk_083CEAA4, 0, 0, 0);
        break;
    case 4:
        Sub_0805D15C(2);
        break;
    default:
        if (Sub_080486FC())
            return FALSE;
        shop->buttonA = Sub_0807C898(0, 188, 131, 1);
        shop->buttonB = Sub_0807C898(1, 175, 141, 2);
        Sub_0807C584(0, 59, 41, 0, 13, 4);
        Sub_0807C584(1, 174, 71, 0, 13, 2);
        Sub_0807C704(1, 1);
        Sub_0807C704(0, 1);
        Sub_0807BC68(0, 8, 4, 4);
        Sub_0807BF18(4, 120, 25, 120, 90, 4);
        Sub_0807C274(1);
        Sub_0807C0E4(shop->cursor, 0, 4);
        Sub_0805D010(&shop->drillIcon, 4, 148, 8, 5);
        Sub_080963C4(shop, 6);
        Sub_08096470(shop);
        if (shop->isReturn == TRUE)
        {
            Sub_0807C274(0);
            Sub_0807C0E4(shop->cursor, 0, 4);
            Sub_0807C704(0, 0);
            Sub_0807C724(0, shop->cursor);
            Sub_0807C784(&shop->icon, 0, 0, 48, 3);
        }
        else
        {
            Sub_0807C784(&shop->icon, 0, -68, 48, 3);
        }
        shop->icon.sprite->oam.bits.priority = 3;
        return TRUE;
    }
    shop->step++;
    return FALSE;
}

// 0x08096F20
void Sub_08096F20(struct Shop *shop, u32 state)
{
    shop->state = state;
    shop->step = 0;
}

// 0x08096F28
bool32 Sub_08096F28(struct Shop *shop)
{
    u16 palette = Sub_080C38D4(3, 1);

    switch (shop->boxFrame)
    {
    case 0:
        Sub_08029E54(SOUND_OPEN_BOX);
        Bg_FillTilemapRect(0, 0x45, 24, 10, 3, 2, palette);
        break;
    case 1:
        Bg_FillTilemapRect(0, 0x45, 23, 10, 5, 2, palette);
        break;
    case 2:
        Bg_FillTilemapRect(0, 0x45, 22, 9, 7, 4, palette);
        Sub_080974E8(shop);
        Window_CopyToVram(3, WINDOW_COPY_BOTH);
        Window_PutTilemap(3);
        break;
    case 3:
        Bg_FillTilemapRect(0, 0x46, 21, 8, 1, 1, palette);
        Bg_FillTilemapRect(0, 0x47, 22, 8, 7, 1, palette);
        Bg_FillTilemapRect(0, 0x48, 29, 8, 1, 1, palette);
        Bg_FillTilemapRect(0, 0x49, 21, 9, 1, 5, palette);
        Bg_FillTilemapRect(0, 0x69, 29, 9, 1, 5, palette);
        Bg_FillTilemapRect(0, 0x66, 21, 13, 1, 1, palette);
        Bg_FillTilemapRect(0, 0x67, 22, 13, 7, 1, palette);
        Bg_FillTilemapRect(0, 0x68, 29, 13, 1, 1, palette);
        break;
    default:
        shop->boxFrame = 0;
        return TRUE;
    }
    shop->boxFrame++;
    Bg_CopyTilemapBufferToVram(0);
    return FALSE;
}

// 0x08097088
bool32 Sub_08097088(struct Shop *shop)
{
    u16 palette = Sub_080C38D4(3, 1);

    switch (shop->boxFrame)
    {
    case 0:
        if (shop->confirmCursor != 0)
            Sub_08029E54(SOUND_CANCEL);
        Window_ClearTilemap(3);
        Window_CopyToVram(3, WINDOW_COPY_BOTH);
        Bg_FillTilemapRect(0, 0x45, 23, 9, 6, 4, palette);
        break;
    case 1:
        Bg_FillTilemapRect(0, 0, 21, 8, 9, 6, palette);
        Bg_FillTilemapRect(0, 0x45, 23, 10, 5, 2, palette);
        Bg_FillTilemapRect(0, 0x46, 22, 9, 1, 1, palette);
        Bg_FillTilemapRect(0, 0x49, 22, 10, 1, 2, palette);
        Bg_FillTilemapRect(0, 0x66, 22, 12, 1, 1, palette);
        Bg_FillTilemapRect(0, 0x48, 28, 9, 1, 1, palette);
        Bg_FillTilemapRect(0, 0x69, 28, 10, 1, 2, palette);
        Bg_FillTilemapRect(0, 0x68, 28, 12, 1, 1, palette);
        Bg_FillTilemapRect(0, 0x47, 23, 9, 5, 1, palette);
        Bg_FillTilemapRect(0, 0x67, 23, 12, 5, 1, palette);
        break;
    case 2:
        Bg_FillTilemapRect(0, 0, 21, 8, 9, 6, palette);
        break;
    default:
        shop->boxFrame = 0;
        return TRUE;
    }
    shop->boxFrame++;
    Bg_CopyTilemapBufferToVram(0);
    return FALSE;
}

// 0x080971F4
void Sub_080971F4(struct Shop *shop, u8 mode)
{
    u8 line = 0;
    s32 color = 0;
    u8 price[8];
    s32 i;

    shop->prevLine = shop->line;
    if (mode == 0)
    {
        if (shop->cursor > SHOP_LINE_COUNT - 1)
        {
            if (shop->line == SHOP_LINE_COUNT - 1)
            {
                shop->first++;
                shop->last++;
            }
        }
        else if (shop->line == shop->cursor)
        {
            shop->first = 0;
            shop->last = SHOP_LINE_COUNT;
        }
    }
    else if (mode == 1)
    {
        if (shop->cursor > SHOP_ITEM_COUNT - SHOP_LINE_COUNT)
        {
            if (shop->line != SHOP_LINE_COUNT - 1)
            {
                shop->first = SHOP_ITEM_COUNT - SHOP_LINE_COUNT;
                shop->last = SHOP_ITEM_COUNT;
            }
        }
        else if (shop->line == 0)
        {
            shop->first--;
            shop->last--;
        }
    }
    shop->line = shop->cursor;

    Window_FillPixels(4, 0x66);
    Window_FillPixels(5, 0x66);
    for (i = shop->first; i < shop->last; i++)
    {
        struct ShopItem *item = &shop->items[i];
        u8 y;

        if (shop->cursor == i)
            shop->line = line;
        switch (item->status)
        {
        case SHOP_ITEM_AVAILABLE:
        case SHOP_ITEM_LOCKED:
            color = 0;
            break;
        case SHOP_ITEM_BOUGHT:
        case SHOP_ITEM_MAP_BOUGHT:
        case SHOP_ITEM_CLEARED:
            color = 1;
            break;
        }
        if (item->price > 0)
            Sub_0804ABB0(price, item->price, 1, 4);
        else if (item->price == SHOP_PRICE_UNKNOWN)
            Sub_0804AABC(price, gUnk_083CF530);
        else
            price[0] = TEXT_STRING_END;
        y = line * 13 + 2;
        Sub_0802C860(4, 2, 12, y, gUnk_083CF4D0[color], 0, item->name);
        Sub_0802C860(5, 2, Sub_08063A88(5, 2, price, 5), y, gUnk_083CF4D0[color], 0, price);
        line++;
    }
}

// 0x08097388
void Sub_08097388(struct Shop *shop, u8 textId)
{
    struct ShopItem *item = &shop->items[shop->cursor];
    u8 text[52];

    Window_FillPixels(0, 0xFF);
    if (textId == SHOP_TEXT_DESCRIPTION)
    {
        Sub_0802C860(0, 2, 4, 2, gUnk_083CF4D0[4], 0, item->description);
    }
    else if (textId == SHOP_TEXT_CONFIRM)
    {
        Sub_0804AF60();
        Sub_0804AF7C(0, item->name);
        Sub_0804AF98(text, gUnk_083CF540[SHOP_TEXT_CONFIRM]);
        Sub_0802C860(0, 2, 4, 2, gUnk_083CF4D0[4], 0, text);
    }
    else if (textId == SHOP_TEXT_BOUGHT)
    {
        Sub_0802C860(0, 2, 4, 2, gUnk_083CF4D0[4], 0, item->boughtText);
    }
    else if (textId == SHOP_TEXT_BOUGHT_4)
    {
        Sub_0802C860(0, 2, 4, 2, gUnk_083CF4D0[4], 0, item->boughtText);
    }
    else
    {
        Sub_0802C860(0, 2, 4, 2, gUnk_083CF4D0[4], 0, gUnk_083CF540[textId]);
    }
}

// 0x0809744C
void Sub_0809744C(struct Shop *shop)
{
    u8 text[8];

    Sub_0804ABB0(text, shop->money, 1, 5);
    Window_FillPixels(1, 0xDD);
    Sub_0802C860(1, 2, Sub_08063A88(1, 2, text, 5), 2, gUnk_083CF4D0[2], 0, text);
}

// 0x08097498
void Sub_08097498(struct Shop *shop)
{
    Window_FillPixels(2, 0);
    Sub_0802C860(2, 0, 14, 6, gUnk_083CF4D0[5], 0, gUnk_083CE580);
    Sub_0802C860(2, 0, 6, 17, gUnk_083CF4D0[5], 0, gUnk_083CE584);
}

// 0x080974E8
void Sub_080974E8(struct Shop *shop)
{
    Window_FillPixels(3, 0x66);
    Sub_0802C860(3, 2, 16, 2, gUnk_083CF4D0[3], 0, gUnk_083CE8C8);
    Sub_0802C860(3, 2, 16, 15, gUnk_083CF4D0[3], 0, gUnk_083CE8CC);
}

// 0x08097538
bool32 Sub_08097538(struct Shop *shop)
{
    struct ShopItem *item = &shop->items[shop->cursor];

    switch (item->status)
    {
    case SHOP_ITEM_AVAILABLE:
        Sub_08097388(shop, SHOP_TEXT_CONFIRM);
        break;
    case SHOP_ITEM_BOUGHT:
        Sub_08029E54(SOUND_NO);
        Sub_08097388(shop, SHOP_TEXT_SOLD_OUT);
        return FALSE;
    case SHOP_ITEM_MAP_BOUGHT:
        Sub_08029E54(SOUND_NO);
        Sub_08097388(shop, SHOP_TEXT_SOLD_OUT);
        return FALSE;
    case SHOP_ITEM_LOCKED:
        Sub_08029E54(SOUND_NO);
        Sub_08097388(shop, SHOP_TEXT_LOCKED);
        return FALSE;
    case SHOP_ITEM_CLEARED:
        Sub_08029E54(SOUND_NO);
        Sub_08097388(shop, SHOP_TEXT_CLEARED);
        return FALSE;
    }
    return TRUE;
}

#define SET_ITEM(item, entry, itemPrice, itemStatus, itemCount) \
{                                                               \
    (item)->id = (entry)->id;                                   \
    (item)->name = (entry)->name;                               \
    (item)->description = (entry)->description;                 \
    (item)->boughtText = (entry)->boughtText;                   \
    (item)->price = (itemPrice);                                \
    (item)->status = (itemStatus);                              \
    (item)->count = (itemCount);                                \
}

#define SET_ITEM_LOCKED(item, entry)                            \
{                                                               \
    (item)->id = (entry)->id;                                   \
    (item)->name = gUnk_083CE9D4;                               \
    (item)->description = gUnk_083CE9C4;                        \
    (item)->boughtText = (entry)->boughtText;                   \
    (item)->price = SHOP_PRICE_UNKNOWN;                         \
    (item)->status = SHOP_ITEM_LOCKED;                          \
    (item)->count = 0;                                          \
}

// 0x080975D4
bool32 Sub_080975D4(struct GameState *gs, struct ShopItem *item, const struct ShopEntry *entry)
{
    s32 neededIds[SHOP_MAP_COUNT] = {8, 9, 11, 11, 11, 11};
    s32 i;

    // Energy tank
    if (GameState_HasClearKey(gs) == TRUE)
        SET_ITEM(item, entry, entry->price, SHOP_ITEM_CLEARED, 0)
    else if (gs->energyTanks < SHOP_MAX_TANKS)
        SET_ITEM(item, entry, entry->price + gs->energyTanks * 50, SHOP_ITEM_AVAILABLE, 0)
    else
        SET_ITEM(item, entry, entry->price + 250, SHOP_ITEM_BOUGHT, 0)
    item++;
    entry++;

    // Drill gears
    if (Sub_0800B490(gs, 6) == TRUE)
    {
        if (gs->unk73 == 0)
            SET_ITEM(item, entry, entry->price, SHOP_ITEM_AVAILABLE, 0)
        else
            SET_ITEM(item, entry, entry->price, SHOP_ITEM_BOUGHT, 0)
    }
    else
    {
        SET_ITEM_LOCKED(item, entry)
    }
    item++;
    entry++;

    if (Sub_0800B490(gs, 11) == TRUE)
    {
        if (gs->unk73 == 1)
            SET_ITEM(item, entry, entry->price, SHOP_ITEM_AVAILABLE, 0)
        else if (gs->unk73 == 2)
            SET_ITEM(item, entry, entry->price, SHOP_ITEM_BOUGHT, 0)
        else
            goto locked;
    }
    else
    {
    locked:
        SET_ITEM_LOCKED(item, entry)
    }
    item++;
    entry++;

    // Treasure maps
    for (i = 0; i < SHOP_MAP_COUNT; i++)
    {
        if (!Sub_0800B490(gs, neededIds[i]))
            SET_ITEM_LOCKED(item, entry)
        else if (Sub_0800B7DC(gs, i, 2) == TRUE)
            SET_ITEM(item, entry, entry->price, SHOP_ITEM_MAP_BOUGHT, 0)
        else
            SET_ITEM(item, entry, entry->price, SHOP_ITEM_AVAILABLE, 1)
        item++;
        entry++;
    }

    // Leave
    SET_ITEM(item, entry, entry->price, SHOP_ITEM_AVAILABLE, 0)
    return TRUE;
}

// 0x08097804
bool32 Sub_08097804(struct Shop *shop)
{
    s32 i = 0;
    /* FAKEMATCH: register choice, and i is reused for the price */
    register s32 left asm("r3");
    register s32 tanks asm("r0");
    struct GameState *gs = shop->gs;
    struct ShopItem *item = shop->items;
    const struct ShopEntry *entry = gUnk_083CE9DC;

    for (i = 0; i < SHOP_MAX_TANKS; i++)
        left = i;
    tanks = gs->energyTanks;
    left = i - tanks;
    i = entry->price;
    item->price = i;
    item->count = left;
    if (left == 0)
        item->status = SHOP_ITEM_BOUGHT;
    return TRUE;
}

// 0x08097840
void Sub_08097840(void)
{
    struct Shop *shop = AllocZeroed(sizeof(struct Shop));

    shop->items = AllocZeroed(SHOP_ITEM_COUNT * sizeof(struct ShopItem));
    shop->state = SHOP_STATE_INIT;
    shop->step = 0;
    shop->cursor = 0;
    shop->first = 0;
    shop->last = SHOP_LINE_COUNT;
    shop->gs = GameState_Get();
    shop->money = Sub_0802BBF8(shop->gs);
    shop->area.top = 32;
    shop->area.bottom = 104;
    shop->area.left = 56;
    shop->area.right = 232;
    shop->centerY[0] = (shop->area.top + shop->area.bottom) >> 1;
    shop->centerY[1] = (shop->area.top + shop->area.bottom) >> 1;
    shop->centerX[0] = (shop->area.left + shop->area.right) >> 1;
    shop->centerX[1] = (shop->area.left + shop->area.right) >> 1;
    Sub_080975D4(shop->gs, shop->items, gUnk_083CE9DC);
    shop->task = Task_Create((TaskFunc)Sub_080964F4, shop, TASK_PRIORITY);
}

// 0x08097930
void Sub_08097930(u8 cursor)
{
    struct Shop *shop = AllocZeroed(sizeof(struct Shop));

    shop->items = AllocZeroed(SHOP_ITEM_COUNT * sizeof(struct ShopItem));
    shop->state = SHOP_STATE_INIT;
    shop->step = 0;
    shop->cursor = cursor;
    shop->first = 0;
    shop->last = SHOP_LINE_COUNT;
    shop->isReturn = TRUE;
    shop->gs = GameState_Get();
    shop->money = Sub_0802BBF8(shop->gs);
    shop->area.top = 32;
    shop->area.bottom = 104;
    shop->area.left = 56;
    shop->area.right = 232;
    shop->centerY[0] = (shop->area.top + shop->area.bottom) >> 1;
    shop->centerY[1] = (shop->area.top + shop->area.bottom) >> 1;
    shop->centerX[0] = (shop->area.left + shop->area.right) >> 1;
    shop->centerX[1] = (shop->area.left + shop->area.right) >> 1;
    Sub_080975D4(shop->gs, shop->items, gUnk_083CE9DC);
    shop->task = Task_Create((TaskFunc)Sub_080964F4, shop, TASK_PRIORITY);
}
