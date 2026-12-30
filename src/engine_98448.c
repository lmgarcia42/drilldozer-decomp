#include "engine_98448.h"
#include "engine_4a710.h"

#define SOUND_CANCEL        0x126
#define SOUND_CURSOR        0x128
#define SOUND_CONFIRM       0x134

#define KEYS_DOWN           0x80
#define KEYS_UP             0x40
#define KEYS_LEFT           0x20
#define KEYS_RIGHT          0x10

#define TASK_PRIORITY       0x1801

#define PICTURE_TILES       0x40
#define NUMBER_TILES        8

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08018EDC(s32 color, u16 offset, u32 size);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_08019B44(void);
extern void Sub_08019B54(s32 arg);
extern u8 Sub_08019B88(void);                                               // Is a fade running
extern bool32 Sub_08063B64(s16 x, s16 y, u16 palSlot);                      // Prompt arrow
extern void Sub_08063C80(u8 hidden);
extern void Sub_08063C9C(void);
extern void Sub_08063CE8(void);
extern void Sub_08079718(u8 mode);
extern void Sub_080C38A4(u8 bgSlot, u8 count);
extern u16 Sub_080C38EC(u8 slot, u8 isOffset);
extern void Sub_080E5978(struct GameState *gs, s32 arg);

// 0x08098448
void Sub_08098448(struct Task *task, struct TreasureScreen *screen)
{
    if (gUnk_083E78B4[screen->state](task, screen) == TRUE)
    {
        Sub_0807CA50(screen->buttonA);
        Sub_0807CA50(screen->buttonB);
    }
    Sprite_BuildOam();
    Sub_08019B44();
}

// 0x08098490
s32 Sub_08098490(struct Task *task, struct TreasureScreen *screen)
{
    Dma_RequestFill(0, (void *)0x06000000, 0x8000, 1);
    Dma_RequestFill(0, (void *)0x06008000, 0x8000, 1);
    Sub_08018EDC(0, 0, 0x400);
    Sub_08019B54(1);
    Gfx_SetDispReg(0, 0);
    Gfx_InitBgSystem();
    Bg_InitFromTemplates(0, gUnk_083E78A4, ARRAY_COUNT(gUnk_083E78A4));
    Bg_ChangeX(0, 0, 0);
    Bg_ChangeY(0, 0, 0);
    Bg_ChangeX(1, 0, 0);
    Bg_ChangeY(1, 0, 0);
    Bg_ChangeX(2, 0, 0);
    Bg_ChangeY(2, 0, 0);
    Bg_ChangeX(3, 0, 0);
    Bg_ChangeY(3, 0, 0);
    Window_Init(gUnk_083E7874);
    Text_DeactivateAllPrinters();
    Gfx_SetDispReg(0, 0x1040);
    Bg_SetTilemapBuffer(0, screen->tilemap0);
    Bg_SetTilemapBuffer(3, screen->tilemap3);
    Bg_SetTilemapBuffer(1, screen->tilemap1);
    Bg_SetTilemapBuffer(2, screen->tilemap2);
    Sub_08098BB8(screen, TREASURE_STATE_LOAD);
    return TRUE;
}

// 0x08098590
s32 Sub_08098590(struct Task *task, struct TreasureScreen *screen)
{
    if (Sub_08098BC0(screen) == TRUE)
        Sub_08098BB8(screen, TREASURE_STATE_SHOW);
    return TRUE;
}

// 0x080985B0
s32 Sub_080985B0(struct Task *task, struct TreasureScreen *screen)
{
    Bg_FillTilemapRectRaw(0, 0, 0, 0, 30, 20);
    Bg_FillTilemapRectRaw(1, 0, 0, 0, 30, 20);
    Bg_CopyToTilemapBuffer(3, gUnk_083D3424, 0, 0);
    Bg_CopyToTilemapBuffer(0, gUnk_083D35E4, 0, 0);
    Sub_0805D130(2);
    Sub_08099238(screen, 0);
    Sub_08099204(screen);
    Sub_08099400(screen);
    Sub_0809947C(screen);
    Window_CopyToVram(0, WINDOW_COPY_TILES);
    Window_CopyToVram(1, WINDOW_COPY_TILES);
    Window_CopyToVram(2, WINDOW_COPY_TILES);
    Window_CopyToVram(3, WINDOW_COPY_TILES);
    Window_PutTilemap(0);
    Window_PutTilemap(1);
    Window_PutTilemap(2);
    Window_PutTilemap(3);
    Window_PutTilemap(4);
    Bg_CopyTilemapBufferToVram(0);
    Bg_CopyTilemapBufferToVram(3);
    Bg_CopyTilemapBufferToVram(1);
    Bg_ShowAndSync(0);
    Bg_ShowAndSync(3);
    Bg_ShowAndSync(1);
    Sub_08019084(-1, -4, 16, 0, 0xFFFF);
    Sub_08019B54(0);
    Sub_08098BB8(screen, TREASURE_STATE_LIST);
    return TRUE;
}

// 0x080986AC
s32 Sub_080986AC(struct Task *task, struct TreasureScreen *screen)
{
    u8 treasureChosen;

    switch (screen->step)
    {
    case 0:
        if (screen->canChoose == TRUE)
        {
            if (Sub_0807C9F4(screen->buttonA) && Sub_0807C9F4(screen->buttonB))
            {
                Sub_08019084(-1, -4, 0, 16, 0xFFFF);
                screen->step++;
            }
        }
        else if (Sub_0807C9F4(screen->buttonA))
        {
            Sub_08019084(-1, -4, 0, 16, 0xFFFF);
            screen->step++;
        }
        return TRUE;
    case 1:
        if (Sub_08019B88())
            return TRUE;
        screen->step++;
        break;
    }

    treasureChosen = screen->treasureChosen;
    Bg_UnsetTilemapBuffer(0);
    Bg_UnsetTilemapBuffer(3);
    Bg_UnsetTilemapBuffer(1);
    Bg_UnsetTilemapBuffer(2);
    Window_FreeAll();
    if (screen->canChoose == TRUE)
        Sub_0807C9BC(screen->buttonA);
    Sub_0807C9BC(screen->buttonB);
    Sub_0807BEB0();
    Sub_08098EE0(screen);
    Sub_0807C6CC(0);
    Sub_0807C218();
    Sub_080991D8(screen);
    Sub_08098B80(screen);
    Sub_0807C87C(&screen->icon);
    Free(screen->items);
    screen->items = NULL;
    Free(screen);
    Task_Destroy(task);
    if (treasureChosen == TRUE)
        Sub_080E5978(GameState_Get(), 0);
    else
        Sub_08079718(1);
    return FALSE;
}

// 0x080987D4
s32 Sub_080987D4(struct Task *task, struct TreasureScreen *screen)
{
    struct KeyState *keys = Input_GetKeyState();
    s16 delta = 0;

    if (Sub_08019B88())
        return TRUE;

    switch (screen->step)
    {
    case 0:
        if (screen->icon.sprite->x + 7 < 5)
        {
            screen->icon.sprite->x += 7;
        }
        else
        {
            screen->icon.sprite->x = 5;
            screen->step++;
        }
        break;
    case 1:
        Sub_08063C9C();
        if (keys->pressed & (A_BUTTON | B_BUTTON))
        {
            Sub_0807C704(0, 0);
            Sub_08063CE8();
            Sub_0807C274(0);
            Sub_080993AC(screen);
            Sub_0807C87C(&screen->icon);
            Sub_08029E54(SOUND_CONFIRM);
            Sub_08098DB4(screen, 5, 32, 4);
            screen->step++;
        }
        else if (keys->pressed & B_BUTTON)
        {
            Sub_08029E54(SOUND_CANCEL);
            Sub_0807CA28(screen->buttonB);
            Sub_08098BB8(screen, TREASURE_STATE_LEAVE);
            Sub_08063CE8();
        }
        break;
    case 2:
        if (keys->repeated & KEYS_UP)
        {
            if (screen->list.cursor != 0)
                delta = -1;
        }
        else if (keys->repeated & KEYS_DOWN)
        {
            delta = 1;
        }
        else if (keys->repeated & KEYS_LEFT)
        {
            delta = -TREASURE_LINES_SHOWN;
        }
        else if (keys->repeated & KEYS_RIGHT)
        {
            delta = TREASURE_LINES_SHOWN;
        }
        else if ((keys->pressed & B_BUTTON)
              || ((keys->pressed & A_BUTTON) && screen->list.cursor == TREASURE_LINE_BACK))
        {
            Sub_08029E54(SOUND_CANCEL);
            if (keys->pressed & A_BUTTON)
                Sub_0807CA28(screen->buttonB);
            else
                Sub_0807CA28(screen->buttonB);
            Sub_08098BB8(screen, TREASURE_STATE_LEAVE);
        }
        else if ((keys->pressed & A_BUTTON) && screen->canChoose == TRUE)
        {
            screen->treasureChosen = TRUE;
            Sub_08029E54(SOUND_CONFIRM);
            Sub_0807CA28(screen->buttonA);
            Sub_08098BB8(screen, TREASURE_STATE_LEAVE);
        }

        if (delta != 0)
        {
            screen->list.prevCursor = screen->list.cursor;
            if (delta > 0)
            {
                if (screen->list.cursor + delta <= TREASURE_LINE_BACK)
                {
                    screen->list.cursor += delta;
                }
                else
                {
                    delta = TREASURE_LINE_BACK - screen->list.cursor;
                    screen->list.cursor = TREASURE_LINE_BACK;
                }
            }
            else
            {
                if (screen->list.cursor + delta >= 0)
                {
                    screen->list.cursor += delta;
                }
                else
                {
                    delta = delta - screen->list.cursor + TREASURE_LINES_SHOWN;
                    screen->list.cursor = 0;
                }
            }
            Sub_08099238(screen, delta);
            if (delta != 0)
                Sub_08029E54(SOUND_CURSOR);
            Sub_080993AC(screen);
            Sub_08099400(screen);
            if (screen->list.cursor == TREASURE_LINE_BACK)
            {
                if (screen->canChoose == TRUE)
                    Sub_0807CA9C(0, 1);
            }
            else
            {
                if (screen->canChoose == TRUE)
                    Sub_0807CA9C(0, 0);
            }
            Sub_08098EE0(screen);
            Sub_08098DB4(screen, 5, 32, 4);
            Sub_08098B80(screen);
            Sub_08098A84(screen, screen->list.first, screen->list.last, 7);
        }
        Sub_080990E4(screen);
        Sub_0807C0E4(screen->list.cursor, 0, TREASURE_LINE_BACK);
        Sub_0807C724(0, screen->list.line);
        break;
    }
    return TRUE;
}

// 0x08098A84
void Sub_08098A84(struct TreasureScreen *screen, u8 first, u8 last, u8 palSlot)
{
    s32 i;
    struct SpriteObj *sprite;
    s32 tileCount = 0x100;

    screen->numbers[0].tileNum = Sub_080065D0(0x19C, 0x264, tileCount);
    Sprite_QueueTileCopy(gUnk_083E4C00, OBJ_TILE_ADDR(screen->numbers[0].tileNum), 0x2000);
    Sub_08018E94(gUnk_083E6C00, Sub_080C38EC(palSlot, 1), 32);
    for (i = 0; i < TREASURE_LINES_SHOWN; i++)
    {
        sprite = (struct SpriteObj *)Sprite_Alloc(88, i * 13 + 14, 0);
        screen->numbers[i].sprite = sprite;
        sprite->oam.bits.shape = 1;
        sprite->oam.bits.size = 2;
        sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        SET_TILE(sprite, screen->numbers[0].tileNum + (first + i) * NUMBER_TILES);
        SpriteAnim_Start(sprite, 0, 0);
    }
}

// 0x08098B80
void Sub_08098B80(struct TreasureScreen *screen)
{
    s32 i;

    for (i = 0; i < TREASURE_LINES_SHOWN; i++)
    {
        CLEAR_SPRITE(screen->numbers[i].sprite);
        screen->numbers[i].sprite = NULL;
    }
    Sub_080066B8(screen->numbers[0].tileNum, 0x100);
}

// 0x08098BB8
void Sub_08098BB8(struct TreasureScreen *screen, u32 state)
{
    screen->state = state;
    screen->step = 0;
}

// 0x08098BC0
bool32 Sub_08098BC0(struct TreasureScreen *screen)
{
    switch (screen->step)
    {
    case 0:
        Sub_080C38A4(0, 15);
        break;
    case 1:
        Sub_08018E94(gUnk_083D2D80, 0, 0x80);
        break;
    case 2:
        Sub_08048714(0, gUnk_083D2E00, 0, 0, 0);
        break;
    case 3:
        Sub_0805D15C(2);
        break;
    case 4:
        break;
    default:
        if (Sub_080486FC())
            return FALSE;
        if (screen->canChoose == TRUE)
            screen->buttonA = Sub_0807C898(0, 199, 134, 0);
        screen->buttonB = Sub_0807C898(1, 186, 144, 0);
        Sub_0807C584(0, 77, 13, 3, 13, 0);
        Sub_0807C704(0, 1);
        Sub_0807BC68(6, -1, 4, 2);
        Sub_0807BF18(4, 145, 0, 145, 80, 2);
        Sub_0807C274(1);
        Sub_0807C0E4(screen->list.cursor, 0, 32);
        Sub_08063B64(163, 143, 8);
        Sub_08063C80(0);
        Sub_0807C784(&screen->icon, 2, -68, 32, 1);
        Sub_08099018(screen, 6);
        Sub_08098A84(screen, screen->list.first, screen->list.last, 7);
        return TRUE;
    }
    screen->step++;
    return FALSE;
}

// 0x08098D1C
void Sub_08098D1C(struct GameState *gs, struct TreasureItem *item, const struct TreasureEntry *entry)
{
    s32 i;

    for (i = 0; i < TREASURE_COUNT; i++)
    {
        if (Sub_0800B728(gs, i, 2) == 0)
        {
            item->name = gUnk_083E6C20;
            item->description = gUnk_083E6C50;
            item->tiles = gUnk_083743C0[2].tiles;
            item->palette = gUnk_083743C0[2].palette;
            item->found = 0;
        }
        else
        {
            item->name = entry->name;
            item->description = entry->description;
            item->tiles = entry->tiles;
            item->palette = entry->palette;
            item->found = 0xFF;
        }
        item->number = entry->number;
        if (item->tiles == NULL)
        {
            item->tiles = gUnk_083743C0[2].tiles;
            item->palette = gUnk_083743C0[2].palette;
        }
        item++;
        entry++;
    }
    item->number = entry->number;
    item->name = entry->name;
    item->description = entry->description;
    item->tiles = gUnk_083743C0[2].tiles;
    item->palette = gUnk_083743C0[2].palette;
    item->found = 0xFF;
}

// 0x08098DB4
void Sub_08098DB4(struct TreasureScreen *screen, s16 x, s16 y, u8 palSlot)
{
    struct SpriteObj *sprite;

    if (screen->items[screen->list.cursor].tiles == NULL || screen->items[screen->list.cursor].palette == NULL)
        return;

    screen->pictureTileNum = Sub_080065D0(0x19C, 0x264, PICTURE_TILES);
    Sprite_QueueTileCopy(screen->items[screen->list.cursor].tiles, OBJ_TILE_ADDR(screen->pictureTileNum), 0x800);
    Sub_08018E94(screen->items[screen->list.cursor].palette, Sub_080C38EC(palSlot, 1), 32);
    sprite = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
    screen->picture = sprite;
    sprite->oam.bits.shape = 0;
    sprite->oam.bits.size = 3;
    sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    sprite->oam.bits.priority = 1;
    SET_TILE(sprite, screen->pictureTileNum);
    SpriteAnim_Start(sprite, 0, 0);
}

// 0x08098EE0
void Sub_08098EE0(struct TreasureScreen *screen)
{
    if (screen->picture != NULL)
    {
        CLEAR_SPRITE(screen->picture);
        Sub_080066B8(screen->pictureTileNum, PICTURE_TILES);
    }
}

// 0x08098F0C
void Sub_08098F0C(s32 id, struct TreasureSprite *picture, s16 x, s16 y, u8 palSlot)
{
    struct SpriteObj *sprite;
    const struct TreasureEntry *entries;
    const struct TreasureEntry *entry;

    picture->tileNum = Sub_080065D0(0x19C, 0x264, PICTURE_TILES);
    entries = gUnk_083E75CC;
    entry = &entries[id];
    Sprite_QueueTileCopy(entry->tiles, OBJ_TILE_ADDR(picture->tileNum), 0x800);
    Sub_08018E94(entry->palette, Sub_080C38EC(palSlot, 1), 32);
    sprite = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
    picture->sprite = sprite;
    sprite->oam.bits.shape = 0;
    sprite->oam.bits.size = 3;
    sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    sprite->oam.bits.priority = 1;
    SET_TILE(sprite, picture->tileNum);
    SpriteAnim_Start(sprite, 0, 0);
}

// 0x08098FFC
void Sub_08098FFC(struct TreasureSprite *picture)
{
    if (picture->sprite != NULL)
    {
        CLEAR_SPRITE(picture->sprite);
        Sub_080066B8(picture->tileNum, PICTURE_TILES);
    }
}

// 0x08099018
void Sub_08099018(struct TreasureScreen *screen, u32 palSlot)
{
    struct SpriteObj *sprite;

    screen->scrollBar.tileNum = Sub_080065D0(0x19C, 0x264, 4);
    Sprite_QueueTileCopy(gUnk_083E4B60, OBJ_TILE_ADDR(screen->scrollBar.tileNum), 0x80);
    Sub_08018E94(gUnk_083E4BE0, Sub_080C38EC(palSlot, 1), 32);
    sprite = (struct SpriteObj *)Sprite_Alloc(227, 15, 0);
    screen->scrollBar.sprite = sprite;
    sprite->oam.bits.priority = 1;
    sprite->oam.bits.shape = 0;
    sprite->oam.bits.size = 1;
    sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    SET_TILE(sprite, screen->scrollBar.tileNum);
}

// 0x080990E4
void Sub_080990E4(struct TreasureScreen *screen)
{
    s8 direction;
    s32 first;
    u8 prevCursor;
    u8 cursor;

    if (screen->scrollBar.sprite == NULL)
        return;

    prevCursor = screen->list.prevCursor;
    cursor = screen->list.cursor;
    direction = 0;
    if (cursor != prevCursor)
    {
        if (cursor < prevCursor)
        {
            s32 distance = prevCursor - cursor;

            direction = -1;
            if (distance != 1)
                direction = -2;
        }
        else if (cursor > prevCursor)
        {
            s32 distance = cursor - prevCursor;

            direction = 1;
            if (distance != 1)
                direction = 2;
        }
    }
    if (direction == 0)
        return;

    first = cursor;
    if (direction == 1)
    {
        if (screen->list.prevLine != TREASURE_LINES_SHOWN - 1)
            return;
        if (first < TREASURE_LINES_SHOWN - 1)
        {
            first = 0;
        }
        else
        {
            if (first > TREASURE_LINE_BACK)
                first = TREASURE_LINE_BACK;
            first -= TREASURE_LINES_SHOWN - 1;
        }
    }
    else if (direction == -1)
    {
        if (screen->list.prevLine != 0)
            return;
        first = screen->list.last - 1;
        if (first < TREASURE_LINES_SHOWN - 1)
        {
            first = 0;
        }
        else
        {
            if (first > TREASURE_LINE_BACK)
                first = TREASURE_LINE_BACK;
            first -= TREASURE_LINES_SHOWN - 1;
        }
    }
    else if (direction == 2)
    {
        first = screen->list.last - 1;
        if (first < TREASURE_LINES_SHOWN - 1)
        {
            first = 0;
        }
        else
        {
            if (first > TREASURE_LINE_BACK)
                first = TREASURE_LINE_BACK;
            first -= TREASURE_LINES_SHOWN - 1;
        }
    }
    else if (direction == -2)
    {
        first = screen->list.last - 1;
        if (first < TREASURE_LINES_SHOWN - 1)
        {
            first = 0;
        }
        else
        {
            if (first > TREASURE_LINE_BACK)
                first = TREASURE_LINE_BACK;
            first -= TREASURE_LINES_SHOWN - 1;
        }
    }
    screen->scrollBar.sprite->y = first * 2 + 15;
}

// 0x080991D8
void Sub_080991D8(struct TreasureScreen *screen)
{
    if (screen->scrollBar.sprite != NULL)
    {
        CLEAR_SPRITE(screen->scrollBar.sprite);
        Sub_080066B8(screen->scrollBar.tileNum, 4);
    }
}

// 0x08099204
void Sub_08099204(struct TreasureScreen *screen)
{
    Window_FillPixels(2, 0xFF);
    Sub_0802C860(2, 2, 5, 2, gUnk_083E7860[0], 0, gUnk_083E6C34);
}

// 0x08099238
void Sub_08099238(struct TreasureScreen *screen, s8 delta)
{
    u8 number[4];
    s32 i;
    s32 color;
    s32 line = 0;
    struct TreasureList *list = &screen->list;

    Window_FillPixels(0, 0x66);
    Window_FillPixels(1, 0x66);
    list->prevLine = list->line;
    if (delta != 0)
    {
        if (delta == 1)
        {
            if (list->line > TREASURE_LINES_SHOWN - 2)
            {
                list->first++;
                list->last = list->first + TREASURE_LINES_SHOWN;
            }
        }
        else if (delta == -1)
        {
            if (list->line <= 0)
            {
                list->first += delta;
                list->last = list->first + TREASURE_LINES_SHOWN;
            }
        }
        else if (delta > 0)
        {
            if (list->cursor + delta > TREASURE_LINE_BACK)
            {
                list->first = TREASURE_LINE_COUNT - TREASURE_LINES_SHOWN;
                list->last = TREASURE_LINE_COUNT;
            }
            else
            {
                list->first += delta;
                list->last = list->first + TREASURE_LINES_SHOWN;
            }
        }
        else
        {
            if (list->cursor + delta < 0)
            {
                list->first = 0;
                list->last = TREASURE_LINES_SHOWN;
            }
            else
            {
                list->first += delta;
                list->last = list->first + TREASURE_LINES_SHOWN;
            }
        }
    }
    if (list->first < 0)
        list->first = 0;
    if (list->last > TREASURE_LINE_COUNT)
        list->last = TREASURE_LINE_COUNT;

    for (i = list->first; i < list->last; i++)
    {
        color = 2;
        if (list->cursor == i)
            list->line = line;
        if (i != TREASURE_LINE_BACK && screen->isNew[i] == TRUE)
        {
            color = 3;
            if (list->cursor == i)
                Sub_0800B7A0(screen->gs, i, 1);
        }
        if (screen->items[i].number != 0)
            Sub_0804ABB0(number, screen->items[i].number, 2, 2);
        else
            number[0] = TEXT_STRING_END;
        Sub_0802C860(1, 2, 4, line * 13 + 7, gUnk_083E7860[color], 0, screen->items[i].name);
        line++;
    }
}

// 0x080993AC
void Sub_080993AC(struct TreasureScreen *screen)
{
    Window_FillPixels(2, 0xFF);
    Sub_0802C860(2, 2, 5, 2, gUnk_083E7860[0], 0, screen->items[screen->list.cursor].description);
}

// 0x08099400
void Sub_08099400(struct TreasureScreen *screen)
{
    u8 unused[4] = {0x77, 0x7E, 0x58, 0xFF};

    Window_FillPixels(3, 0);
    if (screen->canChoose == TRUE && screen->list.cursor != TREASURE_LINE_BACK)
        Sub_0802C860(3, 0, 8, 0, gUnk_083E7860[4], 0, gUnk_083E6C2C);
    Sub_0802C860(3, 0, 0, 11, gUnk_083E7860[4], 0, gUnk_083E6C78);
}

// 0x0809947C
void Sub_0809947C(struct TreasureScreen *screen)
{
    s32 count = 0;
    struct GameState *gs = GameState_Get();
    u8 number[10] = {0xFF};
    u8 total[10] = {0xBA, 0xA4, 0xA2, 0xFF};                     // "/31"
    u8 text[10] = {0xFF};
    s32 i;

    for (i = 0; i < TREASURE_COUNT; i++)
    {
        if (Sub_0800B728(gs, i, 2) == TRUE)
            count++;
    }
    Sub_0804ABB0(number, count, 2, 2);
    Sub_0804AABC(text, number);
    Sub_0804AADC(text, total);
    Window_FillPixels(4, 0);
    Sub_0802C860(4, 0, 4, 2, gUnk_083E7860[4], 0, text);
}

// 0x0809951C
void Sub_0809951C(void)
{
    s32 i;
    struct TreasureScreen *screen = AllocZeroed(sizeof(struct TreasureScreen));

    screen->items = AllocZeroed(TREASURE_LINE_COUNT * sizeof(struct TreasureItem));
    screen->gs = GameState_Get();
    screen->state = TREASURE_STATE_INIT;
    screen->step = 0;
    if (Sub_0800B728(screen->gs, 0, 2) == TRUE)
        screen->canChoose = TRUE;
    screen->list.first = 0;
    screen->list.last = TREASURE_LINES_SHOWN;
    screen->list.cursor = 0;
    screen->list.line = 0;
    for (i = 0; i < TREASURE_LINE_COUNT; i++)
        screen->isNew[i] = Sub_0800B7A0(screen->gs, i, 2);
    Sub_08098D1C(screen->gs, screen->items, gUnk_083E75CC);
    screen->task = Task_Create((TaskFunc)Sub_08098448, screen, TASK_PRIORITY);
}

// 0x080995C4
const u8 *Sub_080995C4(u16 id)
{
    const struct TreasureEntry *entries = gUnk_083E75CC;

    return entries[id].name;
}
