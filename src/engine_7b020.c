#include "engine_7b020.h"

// External subroutines (mapped via ext_funcs.s or linked modules)
extern void CpuSet(const void *src, void *dst, u32 control);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08019F64(u16 *palette, u16 count, u16 red, u16 green, u16 blue);
extern u16 Sub_080C38EC(u8 slot, u8 isOffset);
extern void Sub_0807BA04(void);
extern void Sub_0807BAD4(struct Task *task, void *data);
extern void Sub_0807BBA0(struct Task *task, void *data);

// 0x0807B020
void Sub_0807B020(s32 map)
{
    gUnk_02036108 = map;
}

// 0x0807B02C
s32 Sub_0807B02C(void)
{
    return gUnk_02036108;
}

// 0x0807B038
void Sub_0807B038(u8 selected, u8 previous)
{
    if (gUnk_0203610C != NULL)
    {
        gUnk_0203610C->selected = selected;
        gUnk_0203610C->previous = previous;
        gUnk_0203610C->timer = 0;
        gUnk_0203610C->state = LEVEL_CARDS_SWAP;
        Task_Create(Sub_0807B7F4, NULL, 0x32);
    }
}

// 0x0807B078
void Sub_0807B078(void)
{
    if (gUnk_0203610C != NULL)
    {
        gUnk_0203610C->state = LEVEL_CARDS_SLIDE_IN;
        Task_Create(Sub_0807BAD4, NULL, 0x32);
    }
}

// 0x0807B09C
void Sub_0807B09C(void)
{
    if (gUnk_0203610C != NULL)
    {
        gUnk_0203610C->state = LEVEL_CARDS_SLIDE_OUT;
        Task_Create(Sub_0807BBA0, NULL, 0x32);
    }
}

// 0x0807B0C0
s32 Sub_0807B0C0(void)
{
    if (gUnk_0203610C == NULL)
        return LEVEL_CARDS_NONE;
    return gUnk_0203610C->state;
}

// 0x0807B0DC
void Sub_0807B0DC(void)
{
    gUnk_0203610C = AllocZeroed(sizeof(struct LevelCards));
    gUnk_0203610C->state = LEVEL_CARDS_NONE;
}

// 0x0807B0F8
void Sub_0807B0F8(void)
{
    Free(gUnk_0203610C);
    gUnk_0203610C = NULL;
}

// 0x0807B110
void Sub_0807B110(u8 selected, u8 area, u8 count, u8 last, u8 palSlot)
{
    u8 priority = 0;
    u8 slot = palSlot;
    s32 i;
    s16 x;
    s16 y;
    struct SpriteObj *sprite;

    gUnk_0203610C->state = LEVEL_CARDS_NONE;
    gUnk_0203610C->palSlot = slot;
    gUnk_0203610C->area = area;
    gUnk_0203610C->count = count;
    gUnk_0203610C->selected = selected;
    gUnk_0203610C->lockedTileNum = Sub_080065D0(0, 0x3FF, 0xC0);
    Sprite_QueueTileCopy(gUnk_0837A3E4, (void *)(Sprite_GetTileBase() + gUnk_0203610C->lockedTileNum * 32), 0x1800);
    gUnk_0203610C->frameTileNum = Sub_080065D0(0, 0x3FF, 0x40);
    Sprite_QueueTileCopy(gUnk_08381D84, (void *)(Sprite_GetTileBase() + gUnk_0203610C->frameTileNum * 32), 0x800);
    Sub_08018E94(gUnk_08382584, Sub_080C38EC(slot++, 1), 0x20);
    gUnk_0203610C->markTileNum = Sub_080065D0(0, 0x3FF, 0x28);
    Sprite_QueueTileCopy(gUnk_083796E4, (void *)(Sprite_GetTileBase() + gUnk_0203610C->markTileNum * 32), 0x500);
    Sub_08018E94(gUnk_0837BBE4, Sub_080C38EC(slot + 3, 1), 0x20);
    for (i = 0; i < count; i++)
    {
        if (gUnk_083825A4[area][i].tiles == NULL)
            continue;
        if (i > last)
            gUnk_0203610C->isOpen[i] = FALSE;
        else
            gUnk_0203610C->isOpen[i] = TRUE;
        gUnk_0203610C->outPos[i] = gUnk_08382684[count - 1][i];
        x = gUnk_08382684[count - 1][i].x + CARD_SLIDE_X;
        y = gUnk_08382684[count - 1][i].y;
        gUnk_0203610C->inPos[i].x = x;
        gUnk_0203610C->inPos[i].y = y;

        sprite = gUnk_0203610C->marks[i] = (struct SpriteObj *)Sprite_Alloc(x + CARD_MARK_X, y + CARD_MARK_Y, 0);
        sprite->priority = priority++;
        sprite->oam.bits.shape = 1;
        sprite->oam.bits.size = 2;
        sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot + 4, 0);
        Sprite_SetTileNum((struct Sprite *)sprite, gUnk_0203610C->markTileNum);
        SpriteAnim_Start(sprite, 0, 0);

        if (gUnk_0203610C->isOpen[i])
        {
            gUnk_0203610C->tileNums[i] = Sub_080065D0(0, 0x3FF, 0x40);
            Sprite_QueueTileCopy(gUnk_083825A4[area][i].tiles, (void *)(Sprite_GetTileBase() + gUnk_0203610C->tileNums[i] * 32), 0x800);
            Sub_08018E94(gUnk_083825A4[area][i].palette, Sub_080C38EC(slot, 1), 0x20);
            sprite = gUnk_0203610C->cards[i] = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
            sprite->priority = priority++;
            sprite->oam.bits.shape = 0;
            sprite->oam.bits.size = 3;
            sprite->oam.bits.paletteNum = Sub_080C38EC(slot, 0);
            Sprite_SetTileNum((struct Sprite *)sprite, gUnk_0203610C->tileNums[i]);
            SpriteAnim_Start(sprite, 0, 0);
        }
        else
        {
            Sub_08018E94(gUnk_0837BBE4, Sub_080C38EC(slot, 1), 0x20);
            sprite = gUnk_0203610C->cards[i] = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
            sprite->priority = priority++;
            sprite->oam.bits.shape = 0;
            sprite->oam.bits.size = 3;
            sprite->oam.bits.paletteNum = Sub_080C38EC(slot, 0);
            Sprite_SetTileNum((struct Sprite *)sprite, gUnk_0203610C->lockedTileNum);
            SpriteAnim_Start(sprite, 0, 0);
        }

        sprite = gUnk_0203610C->frames[i] = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
        sprite->priority = priority++;
        sprite->oam.bits.shape = 0;
        sprite->oam.bits.size = 3;
        sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        Sprite_SetTileNum((struct Sprite *)sprite, gUnk_0203610C->frameTileNum);
        SpriteAnim_Start(sprite, 0, 0);
        slot++;
    }
    Sub_0807B68C(gUnk_0203610C->selected);
    if (selected != 0)
        Sub_0807BA04();
}

// 0x0807B550
void Sub_0807B550(void)
{
    s32 i;

    if (gUnk_0203610C == NULL)
        return;
    gUnk_0203610C->state = LEVEL_CARDS_NONE;
    Sub_080066B8(gUnk_0203610C->lockedTileNum, 0xC0);
    Sub_080066B8(gUnk_0203610C->frameTileNum, 0x40);
    Sub_080066B8(gUnk_0203610C->markTileNum, 0x28);
    for (i = 0; i < LEVEL_CARD_COUNT; i++)
    {
        if (gUnk_0203610C->cards[i] != NULL)
        {
            Sprite_Clear((struct Sprite *)gUnk_0203610C->cards[i]);
            gUnk_0203610C->cards[i] = NULL;
            if (gUnk_0203610C->isOpen[i])
                Sub_080066B8(gUnk_0203610C->tileNums[i], 0x40);
        }
        if (gUnk_0203610C->frames[i] != NULL)
        {
            Sprite_Clear((struct Sprite *)gUnk_0203610C->frames[i]);
            gUnk_0203610C->frames[i] = NULL;
        }
        if (gUnk_0203610C->marks[i] != NULL)
        {
            Sprite_Clear((struct Sprite *)gUnk_0203610C->marks[i]);
            gUnk_0203610C->marks[i] = NULL;
        }
        gUnk_0203610C->isOpen[i] = FALSE;
    }
}

// 0x0807B610
void Sub_0807B610(void)
{
    s32 i;

    if (gUnk_0203610C == NULL)
        return;
    for (i = 0; i < LEVEL_CARD_COUNT; i++)
    {
        if (gUnk_0203610C->cards[i] != NULL)
        {
            SpriteAnim_Update(gUnk_0203610C->cards[i], gUnk_0838267C[gUnk_0203610C->isOpen[i]]);
            SpriteAnim_Update(gUnk_0203610C->marks[i], gUnk_08382664);
            gUnk_0203610C->marks[i]->x = gUnk_0203610C->cards[i]->x + CARD_MARK_X;
            gUnk_0203610C->marks[i]->y = gUnk_0203610C->cards[i]->y + CARD_MARK_Y;
        }
    }
}

// 0x0807B68C
void Sub_0807B68C(u8 selected)
{
    s32 i;
    u8 slot;
    u16 palette[32];

    if (gUnk_0203610C == NULL)
        return;
    for (i = 0; i < LEVEL_CARD_COUNT; i++)
    {
        if (gUnk_0203610C->cards[i] == NULL)
            continue;
        slot = gUnk_0203610C->palSlot + (i + 1);
        if (i == selected)
        {
            if (gUnk_0203610C->isOpen[i])
                Sub_08018E94(gUnk_083825A4[gUnk_0203610C->area][i].palette, Sub_080C38EC(slot, 1), 0x20);
            else
                Sub_08018E94(gUnk_0837BBE4, Sub_080C38EC(slot, 1), 0x20);
            gUnk_0203610C->frames[i]->oam.bits.paletteNum = gUnk_0203610C->palSlot;
        }
        else
        {
            if (gUnk_0203610C->isOpen[i])
                CpuSet(gUnk_083825A4[gUnk_0203610C->area][i].palette, palette, 0x10);
            else
                CpuSet(gUnk_0837BBE4, palette, 0x10);
            Sub_08019F64(palette, 0x10, 0x9C, 0x9C, 0x9C);
            Sub_08018E94(palette, Sub_080C38EC(slot, 1), 0x20);
            gUnk_0203610C->frames[i]->oam.bits.paletteNum = slot;
        }
    }
}

// 0x0807B7D0
void Sub_0807B7D0(u8 index, u8 hidden)
{
    if (gUnk_0203610C != NULL)
        gUnk_0203610C->marks[index]->hidden = hidden;
}

// 0x0807B7F4
void Sub_0807B7F4(struct Task *task, void *data)
{
    s32 i;
    u8 priority;
    s32 from = 0;
    s32 to = 1;

    if (gUnk_0203610C == NULL)
    {
        Task_Destroy(task);
        return;
    }
    switch (gUnk_0203610C->count)
    {
    case 1:
        gUnk_0203610C->state = LEVEL_CARDS_SWAPPED;
        Task_Destroy(task);
        break;
    case 2:
        if (gUnk_0203610C->timer < 5)
        {
            gUnk_0203610C->cards[0]->y -= CARD_SWAP_STEP;
            gUnk_0203610C->cards[1]->y += CARD_SWAP_STEP;
        }
        else if (gUnk_0203610C->timer < 10)
        {
            if (gUnk_0203610C->timer == 5)
            {
                priority = gUnk_0203610C->cards[0]->priority;
                gUnk_0203610C->cards[0]->priority = gUnk_0203610C->cards[1]->priority;
                gUnk_0203610C->cards[1]->priority = priority;
                gUnk_0203610C->frames[0]->priority = gUnk_0203610C->cards[0]->priority;
                gUnk_0203610C->frames[1]->priority = gUnk_0203610C->cards[1]->priority;
            }
            gUnk_0203610C->cards[0]->y += CARD_SWAP_STEP;
            gUnk_0203610C->cards[1]->y -= CARD_SWAP_STEP;
        }
        else if (gUnk_0203610C->timer == 10)
        {
            gUnk_0203610C->state = LEVEL_CARDS_SWAPPED;
            Task_Destroy(task);
            return;
        }
        gUnk_0203610C->frames[0]->y = gUnk_0203610C->cards[0]->y;
        gUnk_0203610C->frames[1]->y = gUnk_0203610C->cards[1]->y;
        gUnk_0203610C->timer++;
        break;
    case 3:
        switch (gUnk_0203610C->selected)
        {
        case 0:
        default:
            if (gUnk_0203610C->previous == 0)
            {
                from = 0;
                to = 1;
            }
            else if (gUnk_0203610C->previous == 1)
            {
                from = 0;
                to = 1;
            }
            else if (gUnk_0203610C->previous == 2)
            {
                from = 0;
                to = 2;
            }
            break;
        case 1:
            if (gUnk_0203610C->previous == 0)
            {
                from = 0;
                to = 1;
            }
            else
            {
                from = 1;
                to = 2;
            }
            break;
        case 2:
            if (gUnk_0203610C->previous == 0)
            {
                from = 0;
                to = 2;
            }
            else
            {
                from = 1;
                to = 2;
            }
            break;
        }
        if (gUnk_0203610C->timer < 5)
        {
            gUnk_0203610C->cards[from]->y -= CARD_SWAP_STEP;
            gUnk_0203610C->cards[to]->y += CARD_SWAP_STEP;
        }
        else if (gUnk_0203610C->timer < 10)
        {
            if (gUnk_0203610C->timer == 5)
            {
                priority = gUnk_0203610C->cards[from]->priority;
                gUnk_0203610C->cards[from]->priority = gUnk_0203610C->cards[to]->priority;
                gUnk_0203610C->cards[to]->priority = priority;
                gUnk_0203610C->frames[from]->priority = gUnk_0203610C->cards[from]->priority;
                gUnk_0203610C->frames[to]->priority = gUnk_0203610C->cards[to]->priority;
            }
            gUnk_0203610C->cards[from]->y += CARD_SWAP_STEP;
            gUnk_0203610C->cards[to]->y -= CARD_SWAP_STEP;
        }
        else if (gUnk_0203610C->timer == 10)
        {
            gUnk_0203610C->state = LEVEL_CARDS_SWAPPED;
            Task_Destroy(task);
            return;
        }
        gUnk_0203610C->frames[from]->y = gUnk_0203610C->cards[from]->y;
        gUnk_0203610C->frames[to]->y = gUnk_0203610C->cards[to]->y;
        gUnk_0203610C->timer++;
        break;
    }
    for (i = 0; i < LEVEL_CARD_COUNT; i++)
    {
        gUnk_0203610C->marks[i]->x = gUnk_0203610C->cards[i]->x + CARD_MARK_X;
        gUnk_0203610C->marks[i]->y = gUnk_0203610C->cards[i]->y + CARD_MARK_Y;
        gUnk_0203610C->marks[i]->priority = gUnk_0203610C->cards[i]->priority;
    }
}
