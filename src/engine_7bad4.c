#include "engine_7bad4.h"

// External subroutines (mapped via ext_funcs.s or linked modules)
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern bool32 Sub_08076894(struct Vec2s from, struct Vec2s to, struct CursorStep *step, float speed, s16 limit);
extern s32 Sub_0807697C(struct Vec2s from, struct Vec2s to);
extern u16 Sub_080C38EC(u8 slot, u8 isOffset);

// 0x0807BAD4
void Sub_0807BAD4(struct Task *task, void *data)
{
    s32 i;
    bool32 moved = FALSE;

    if (gUnk_0203610C == NULL)
    {
        Task_Destroy(task);
        return;
    }
    for (i = 0; i < LEVEL_CARD_COUNT; i++)
    {
        if (gUnk_0203610C->cards[i] != NULL)
        {
            if (gUnk_0203610C->cards[i]->x != gUnk_0203610C->inPos[i].x)
            {
                if (gUnk_0203610C->cards[i]->x + CARD_SLIDE_STEP < gUnk_0203610C->inPos[i].x)
                {
                    gUnk_0203610C->cards[i]->x += CARD_SLIDE_STEP;
                    moved = TRUE;
                }
                else
                {
                    gUnk_0203610C->cards[i]->x = gUnk_0203610C->inPos[i].x;
                    moved = TRUE;
                }
            }
            gUnk_0203610C->frames[i]->x = gUnk_0203610C->cards[i]->x;
            gUnk_0203610C->marks[i]->x = gUnk_0203610C->cards[i]->x;
        }
    }
    if (!moved)
    {
        gUnk_0203610C->state = LEVEL_CARDS_IN;
        Task_Destroy(task);
    }
}

// 0x0807BBA0
void Sub_0807BBA0(struct Task *task, void *data)
{
    s32 i;
    bool32 moved = FALSE;

    if (gUnk_0203610C == NULL)
    {
        Task_Destroy(task);
        return;
    }
    for (i = 0; i < LEVEL_CARD_COUNT; i++)
    {
        if (gUnk_0203610C->cards[i] != NULL)
        {
            if (gUnk_0203610C->cards[i]->x != gUnk_0203610C->outPos[i].x)
            {
                if (gUnk_0203610C->cards[i]->x - CARD_SLIDE_STEP > gUnk_0203610C->outPos[i].x)
                {
                    gUnk_0203610C->cards[i]->x -= CARD_SLIDE_STEP;
                    moved = TRUE;
                }
                else
                {
                    gUnk_0203610C->cards[i]->x = gUnk_0203610C->outPos[i].x;
                    moved = TRUE;
                }
            }
            gUnk_0203610C->frames[i]->x = gUnk_0203610C->cards[i]->x;
            gUnk_0203610C->marks[i]->x = gUnk_0203610C->cards[i]->x;
        }
    }
    if (!moved)
    {
        gUnk_0203610C->state = LEVEL_CARDS_OUT;
        Task_Destroy(task);
    }
}

// 0x0807BC68
void Sub_0807BC68(u8 kind, s16 x, s16 y, u8 palSlot)
{
    s32 index = kind;
    struct SpriteObj *sprite;

    if (kind == 6)
        index = 3;
    gUnk_02036110 = AllocZeroed(sizeof(struct MenuTitle));
    gUnk_02036110->tileNums[0] = Sub_080065D0(0, 0x3FF, 0xC0);
    Sprite_QueueTileCopy(gUnk_08377C44, (void *)(Sprite_GetTileBase() + gUnk_02036110->tileNums[0] * 32), 0x1800);
    Sub_08018E94(gUnk_083796C4, Sub_080C38EC(palSlot, 1), 0x20);
    sprite = gUnk_02036110->sprites[0] = (struct SpriteObj *)Sprite_Alloc(x, y - 8, 0);
    sprite->priority = 0;
    sprite->oam.bits.shape = 1;
    sprite->oam.bits.size = 3;
    sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    sprite->oam.bits.priority = 0;
    Sprite_SetTileNum((struct Sprite *)sprite, gUnk_02036110->tileNums[0]);
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnim_ApplyFrame(gUnk_02036110->sprites[0], gUnk_083826D8[index]);
    if (index != 5)
    {
        gUnk_02036110->tileNums[1] = Sub_080065D0(0, 0x3FF, 0x14);
        Sprite_QueueTileCopy(gUnk_08379444, (void *)(Sprite_GetTileBase() + gUnk_02036110->tileNums[1] * 32), 0x280);
        if (kind == 6)
            gUnk_02036110->sprites[1] = (struct SpriteObj *)Sprite_Alloc(x + 0x3E, y, 0);
        else
            gUnk_02036110->sprites[1] = (struct SpriteObj *)Sprite_Alloc(x + 0x44, y, 0);
        sprite = gUnk_02036110->sprites[1];
        sprite->priority = 0;
        sprite->oam.bits.shape = 0;
        sprite->oam.bits.size = 1;
        sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        sprite->oam.bits.priority = 0;
        Sprite_SetTileNum((struct Sprite *)sprite, gUnk_02036110->tileNums[1]);
        SpriteAnim_Start(sprite, 0, 0);
        SpriteAnim_ApplyFrame(gUnk_02036110->sprites[1], gUnk_08382718[index]);
    }
}

// 0x0807BE4C
void Sub_0807BE4C(u8 index)
{
    SpriteAnim_Update(gUnk_02036110->sprites[0], gUnk_083826D8[index]);
    SpriteAnim_Update(gUnk_02036110->sprites[1], gUnk_08382718[index]);
    Sub_0807BE88();
}

// 0x0807BE88
void Sub_0807BE88(void)
{
    SpriteAnim_Start(gUnk_02036110->sprites[0], 0, 0);
    SpriteAnim_Start(gUnk_02036110->sprites[1], 0, 0);
}

// 0x0807BEB0
void Sub_0807BEB0(void)
{
    s32 i;

    if (gUnk_02036110 == NULL)
        return;
    for (i = 0; i < 2; i++)
    {
        if (gUnk_02036110->sprites[i] != NULL)
            Sprite_Clear((struct Sprite *)gUnk_02036110->sprites[i]);
    }
    Sub_080066B8(gUnk_02036110->tileNums[0], 0xC0);
    Sub_080066B8(gUnk_02036110->tileNums[1], 0x14);
    Free(gUnk_02036110);
    gUnk_02036110 = NULL;
}

// 0x0807BF00
void Sub_0807BF00(u8 hidden)
{
    gUnk_02036110->sprites[0]->hidden = hidden;
    gUnk_02036110->sprites[1]->hidden = hidden;
}

// 0x0807BF18
void Sub_0807BF18(u8 kind, s16 x1, s16 y1, s16 x2, s16 y2, u8 palSlot)
{
    s32 i;

    gUnk_02036114 = AllocZeroed(sizeof(struct MenuArrows));
    gUnk_02036114->kind = kind;
    if (gUnk_02036114->kind == 8)
    {
        gUnk_02036114->tileNum = Sub_080065D0(0, 0x3FF, 4);
        Sprite_QueueTileCopy(gUnk_08377BC4, (void *)(Sprite_GetTileBase() + gUnk_02036114->tileNum * 32), 0x80);
    }
    else
    {
        gUnk_02036114->tileNum = Sub_080065D0(0, 0x3FF, 0x10);
        Sprite_QueueTileCopy(gUnk_08377904, (void *)(Sprite_GetTileBase() + gUnk_02036114->tileNum * 32), 0x200);
    }
    gUnk_02036114->sprites[0] = (struct SpriteObj *)Sprite_Alloc(x1, y1, 0);
    gUnk_02036114->sprites[1] = (struct SpriteObj *)Sprite_Alloc(x2, y2, 0);
    for (i = 0; i < 2; i++)
    {
        gUnk_02036114->sprites[i]->oam.bits.shape = 0;
        gUnk_02036114->sprites[i]->oam.bits.size = 1;
        gUnk_02036114->sprites[i]->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        gUnk_02036114->sprites[i]->oam.bits.priority = 0;
        Sprite_SetTileNum((struct Sprite *)gUnk_02036114->sprites[i], gUnk_02036114->tileNum);
        SpriteAnim_Start(gUnk_02036114->sprites[i], 0, 0);
    }
    SpriteAnimOffset_ApplyFrame(gUnk_02036114->sprites[0], gUnk_083828BC[gUnk_02036114->kind], OFFSET_MODE_FLIP_XY);
    SpriteAnimOffset_ApplyFrame(gUnk_02036114->sprites[1], gUnk_083828BC[gUnk_02036114->kind + 1], OFFSET_MODE_FLIP_XY);
}

// 0x0807C0BC
void Sub_0807C0BC(u8 palSlot)
{
    Sub_08018E94(gUnk_083796C4, Sub_080C38EC(palSlot, 1), 0x20);
}

// 0x0807C0E4
void Sub_0807C0E4(s16 cursor, s16 first, s16 last)
{
    if (gUnk_02036114 == NULL)
        return;
    if (gUnk_02036114->hidden)
    {
        gUnk_02036114->sprites[0]->hidden = 1;
        gUnk_02036114->sprites[1]->hidden = 1;
    }
    else if (cursor == last && cursor == first)
    {
        gUnk_02036114->sprites[0]->hidden = 1;
        gUnk_02036114->sprites[1]->hidden = 1;
    }
    else if (first >= 0 && last >= 0)
    {
        if (cursor == first)
        {
            gUnk_02036114->sprites[0]->hidden = 1;
            gUnk_02036114->sprites[1]->hidden = 0;
        }
        else if (cursor == last)
        {
            gUnk_02036114->sprites[0]->hidden = 0;
            gUnk_02036114->sprites[1]->hidden = 1;
        }
        else
        {
            gUnk_02036114->sprites[0]->hidden = 0;
            gUnk_02036114->sprites[1]->hidden = 0;
        }
    }
    else
    {
        gUnk_02036114->sprites[0]->hidden = 0;
        gUnk_02036114->sprites[1]->hidden = 0;
    }
    SpriteAnimOffset_Update(gUnk_02036114->sprites[0], gUnk_083828BC[gUnk_02036114->kind], OFFSET_MODE_FLIP_XY);
    SpriteAnimOffset_Update(gUnk_02036114->sprites[1], gUnk_083828BC[gUnk_02036114->kind + 1], OFFSET_MODE_FLIP_XY);
}

// 0x0807C1A4
void Sub_0807C1A4(s16 cursorA, s16 endA, s16 cursorB, s16 endB)
{
    if (gUnk_02036114 == NULL)
        return;
    gUnk_02036114->sprites[0]->hidden = 0;
    gUnk_02036114->sprites[1]->hidden = 0;
    if (cursorA == endA)
        gUnk_02036114->sprites[0]->hidden = 1;
    if (cursorB == endB)
        gUnk_02036114->sprites[1]->hidden = 1;
    SpriteAnimOffset_Update(gUnk_02036114->sprites[0], gUnk_083828BC[gUnk_02036114->kind], OFFSET_MODE_FLIP_XY);
    SpriteAnimOffset_Update(gUnk_02036114->sprites[1], gUnk_083828BC[gUnk_02036114->kind + 1], OFFSET_MODE_FLIP_XY);
}

// 0x0807C218
void Sub_0807C218(void)
{
    s32 i;

    if (gUnk_02036114 == NULL)
        return;
    for (i = 0; i < 2; i++)
    {
        if (gUnk_02036114->sprites[i] != NULL)
            Sprite_Clear((struct Sprite *)gUnk_02036114->sprites[i]);
    }
    if (gUnk_02036114->kind == 8)
        Sub_080066B8(gUnk_02036114->tileNum, 4);
    else
        Sub_080066B8(gUnk_02036114->tileNum, 0x10);
    Free(gUnk_02036114);
    gUnk_02036114 = NULL;
}

// 0x0807C274
void Sub_0807C274(u8 hidden)
{
    gUnk_02036114->hidden = hidden;
}

// 0x0807C280
void Sub_0807C280(s16 x1, s16 y1, s16 x2, s16 y2)
{
    if (gUnk_02036114 != NULL)
    {
        gUnk_02036114->sprites[0]->x = x1;
        gUnk_02036114->sprites[0]->y = y1;
        gUnk_02036114->sprites[1]->x = x2;
        gUnk_02036114->sprites[1]->y = y2;
    }
}

// 0x0807C2B4
void Sub_0807C2B4(u8 kind)
{
    if (gUnk_02036114 != NULL)
        gUnk_02036114->kind = kind;
}

// 0x0807C2CC
void Sub_0807C2CC(s16 x, s16 y, u8 palSlot)
{
    gUnk_02036118 = AllocZeroed(sizeof(struct MenuCursor));
    gUnk_02036118->moving = FALSE;
    gUnk_02036118->tileNum = Sub_080065D0(0, 0x3FF, 0x10);
    Sub_08018E94(gUnk_08377B84, Sub_080C38EC(palSlot, 1), 0x20);
    Sprite_QueueTileCopy(gUnk_08377704, (void *)(Sprite_GetTileBase() + gUnk_02036118->tileNum * 32), 0x200);
    gUnk_02036118->sprite = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
    gUnk_02036118->sprite->oam.bits.shape = 0;
    gUnk_02036118->sprite->oam.bits.size = 2;
    gUnk_02036118->sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    gUnk_02036118->sprite->oam.bits.priority = 0;
    Sprite_SetTileNum((struct Sprite *)gUnk_02036118->sprite, gUnk_02036118->tileNum);
    SpriteAnim_Start(gUnk_02036118->sprite, 0, 0);
    SpriteAnimOffset_Update(gUnk_02036118->sprite, gUnk_0838290C[0], OFFSET_MODE_FLIP_XY);
}

// 0x0807C3DC
bool32 Sub_0807C3DC(void)
{
    if (!gUnk_02036118->moving)
        SpriteAnimOffset_Update(gUnk_02036118->sprite, gUnk_0838290C[0], OFFSET_MODE_FLIP_XY);
    return gUnk_02036118->moving;
}

// 0x0807C408
void Sub_0807C408(void)
{
    if (gUnk_02036118 != NULL)
    {
        if (gUnk_02036118->sprite != NULL)
            Sprite_Clear((struct Sprite *)gUnk_02036118->sprite);
        Sub_080066B8(gUnk_02036118->tileNum, 0x10);
        Free(gUnk_02036118);
        gUnk_02036118 = NULL;
    }
}

// 0x0807C43C
void Sub_0807C43C(u8 hidden)
{
    if (gUnk_02036118 != NULL)
        gUnk_02036118->sprite->hidden = hidden;
}

// 0x0807C458
void Sub_0807C458(struct Vec2s from, struct Vec2s to)
{
    Sub_0807C464(from, to, 0);
}

// 0x0807C464
void Sub_0807C464(struct Vec2s from, struct Vec2s to, s32 delay)
{
    gUnk_02036118->from = from;
    gUnk_02036118->to = to;
    gUnk_02036118->distance = Sub_0807697C(from, to);
    gUnk_02036118->moving = TRUE;
    gUnk_02036118->timer = 0;
    gUnk_02036118->delay = delay;
    Task_Create(Sub_0807C4A4, gUnk_02036118, 0x1800);
}

// 0x0807C4A4
void Sub_0807C4A4(struct Task *task, void *data)
{
    struct MenuCursor *cursor = data;
    s32 distance = Sub_0807697C(cursor->from, cursor->to);

    if (cursor->timer < cursor->delay)
    {
        cursor->timer++;
        return;
    }
    cursor->timer = cursor->delay;
    if (cursor->speed == 0.0f)
        cursor->speed = distance / 3;
    if (distance <= cursor->speed)
    {
        cursor->moving = FALSE;
        cursor->sprite->x = cursor->to.x;
        cursor->sprite->y = cursor->to.y;
        cursor->speed = 0.0f;
        Task_Destroy(task);
    }
    else
    {
        Sub_08076894(cursor->from, cursor->to, &cursor->step, cursor->speed, -1);
        cursor->from.x += cursor->step.x.part.whole;
        cursor->from.y += cursor->step.y.part.whole;
        cursor->sprite->x = cursor->from.x;
        cursor->sprite->y = cursor->from.y;
    }
}

// 0x0807C554
void Sub_0807C554(u8 palSlot, u8 index)
{
    Sub_08018E94(gUnk_08377B84[index], Sub_080C38EC(palSlot, 1), 0x20);
}

// 0x0807C584
void Sub_0807C584(u8 id, s16 x, s16 y, u8 palSlot, u8 spacing, u8 count)
{
    gUnk_0203611C[id] = AllocZeroed(sizeof(struct ListCursor));
    gUnk_0203611C[id]->x = x;
    gUnk_0203611C[id]->y = y;
    gUnk_0203611C[id]->count = count;
    gUnk_0203611C[id]->spacing = spacing;
    if (id == 0)
    {
        gUnk_0203611C[0]->tileNum = Sub_080065D0(0, 0x3FF, 4);
        Sub_08018E94(gUnk_083796C4, Sub_080C38EC(palSlot, 1), 0x20);
        Sprite_QueueTileCopy(gUnk_08377B04, (void *)(Sprite_GetTileBase() + gUnk_0203611C[0]->tileNum * 32), 0x200);
    }
    else
    {
        gUnk_0203611C[id]->tileNum = gUnk_0203611C[0]->tileNum;
    }
    gUnk_0203611C[id]->sprite = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
    gUnk_0203611C[id]->sprite->oam.bits.shape = 0;
    gUnk_0203611C[id]->sprite->oam.bits.size = 1;
    gUnk_0203611C[id]->sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    gUnk_0203611C[id]->sprite->oam.bits.priority = 0;
    Sprite_SetTileNum((struct Sprite *)gUnk_0203611C[id]->sprite, gUnk_0203611C[id]->tileNum);
    SpriteAnim_Start(gUnk_0203611C[id]->sprite, 0, 0);
    SpriteAnimOffset_Update(gUnk_0203611C[id]->sprite, gUnk_08382920[0], OFFSET_MODE_FLIP_XY);
}

// 0x0807C6CC
void Sub_0807C6CC(u8 id)
{
    if (gUnk_0203611C[id] != NULL)
    {
        if (gUnk_0203611C[id]->sprite != NULL)
            Sprite_Clear((struct Sprite *)gUnk_0203611C[id]->sprite);
        Sub_080066B8(gUnk_0203611C[id]->tileNum, 4);
        Free(gUnk_0203611C[id]);
        gUnk_0203611C[id] = NULL;
    }
}

// 0x0807C704
void Sub_0807C704(u8 id, u8 hidden)
{
    if (gUnk_0203611C[id] != NULL)
        gUnk_0203611C[id]->sprite->hidden = hidden;
}

// 0x0807C724
void Sub_0807C724(u8 id, u8 cursor)
{
    if (gUnk_0203611C[id] != NULL)
    {
        gUnk_0203611C[id]->sprite->y = gUnk_0203611C[id]->spacing * cursor + gUnk_0203611C[id]->y;
        if (gUnk_0203611C[id]->timer == 0)
        {
            if (gUnk_0203611C[id]->sprite->offsetX == 0)
                gUnk_0203611C[id]->sprite->offsetX = 2;
            else
                gUnk_0203611C[id]->sprite->offsetX = 0;
        }
        gUnk_0203611C[id]->timer++;
        gUnk_0203611C[id]->timer %= 8;
    }
}

// 0x0807C784
void Sub_0807C784(struct MenuIcon *icon, u8 index, s16 x, s16 y, u8 palSlot)
{
    struct SpriteObj *sprite;

    icon->index = index;
    icon->tileNum = Sub_080065D0(0, 0x3FF, 0x40);
    Sprite_QueueTileCopy(gUnk_083743C0[index].tiles, (void *)(Sprite_GetTileBase() + icon->tileNum * 32), 0x800);
    Sub_08018E94(gUnk_083743C0[index].palette, Sub_080C38EC(palSlot, 1), 0x20);
    sprite = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
    icon->sprite = sprite;
    sprite->oam.bits.shape = 0;
    sprite->oam.bits.size = 3;
    sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    sprite->oam.bits.priority = 1;
    Sprite_SetTileNum((struct Sprite *)sprite, icon->tileNum);
    SpriteAnim_Start(sprite, 0, 0);
}

// 0x0807C87C
void Sub_0807C87C(struct MenuIcon *icon)
{
    if (icon->sprite != NULL)
    {
        Sprite_Clear((struct Sprite *)icon->sprite);
        Sub_080066B8(icon->tileNum, 0x40);
    }
}

// 0x0807C898
u8 Sub_0807C898(u8 kind, s16 x, s16 y, u8 palSlot)
{
    s32 i;
    struct MenuButton *button;

    for (i = 0; i < MENU_BUTTON_COUNT; i++)
    {
        if (gUnk_02036124[i] == NULL)
        {
            gUnk_02036124[i] = AllocZeroed(sizeof(struct MenuButton));
            gUnk_02036124[i]->id = i;
            gUnk_02036124[i]->kind = kind;
            break;
        }
    }
    button = gUnk_02036124[i];
    button->tileNum = Sub_080065D0(0, 0x3FF, 0x18);
    Sprite_QueueTileCopy(gUnk_082C377C, (void *)(Sprite_GetTileBase() + button->tileNum * 32), 0x300);
    Sub_08018E94(gUnk_08362C70, Sub_080C38EC(palSlot, 1), 0x20);
    button->sprite = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
    button->sprite->oam.bits.shape = 0;
    button->sprite->oam.bits.size = 1;
    button->sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    button->sprite->oam.bits.priority = 0;
    Sprite_SetTileNum((struct Sprite *)button->sprite, button->tileNum);
    SpriteAnim_Start(button->sprite, 0, 0);
    SpriteAnim_ApplyFrame(button->sprite, gUnk_08382B74[button->kind]);
    return gUnk_02036124[i]->id;
}

// 0x0807C9BC
void Sub_0807C9BC(u8 id)
{
    if (gUnk_02036124[id] != NULL)
    {
        if (gUnk_02036124[id]->sprite != NULL)
        {
            Sprite_Clear((struct Sprite *)gUnk_02036124[id]->sprite);
            Sub_080066B8(gUnk_02036124[id]->tileNum, 0x18);
        }
        Free(gUnk_02036124[id]);
        gUnk_02036124[id] = NULL;
    }
}

// 0x0807C9F4
bool32 Sub_0807C9F4(u8 id)
{
    if (gUnk_02036124[id] == NULL || gUnk_02036124[id]->sprite->anim.event != ANIM_EVENT_END)
        return FALSE;
    gUnk_02036124[id]->pressed = FALSE;
    SpriteAnim_Start(gUnk_02036124[id]->sprite, 0, 0);
    return TRUE;
}

// 0x0807CA28
void Sub_0807CA28(u8 id)
{
    if (gUnk_02036124[id] != NULL)
    {
        gUnk_02036124[id]->pressed = TRUE;
        SpriteAnim_Start(gUnk_02036124[id]->sprite, 0, 0);
    }
}

// 0x0807CA50
void Sub_0807CA50(u8 id)
{
    if (gUnk_02036124[id] != NULL)
    {
        if (gUnk_02036124[id]->pressed)
            SpriteAnim_Update(gUnk_02036124[id]->sprite, gUnk_08382B74[gUnk_02036124[id]->kind + 2]);
        else
            SpriteAnim_Update(gUnk_02036124[id]->sprite, gUnk_08382B74[gUnk_02036124[id]->kind]);
    }
}

// 0x0807CA9C
void Sub_0807CA9C(u8 id, u8 hidden)
{
    if (gUnk_02036124[id] != NULL)
        gUnk_02036124[id]->sprite->hidden = hidden;
}

// 0x0807CABC
void Sub_0807CABC(u8 kind, s16 x, s16 y, u8 palSlot)
{
    struct SpriteObj *sprite;

    gUnk_02036130 = AllocZeroed(sizeof(struct MenuArrow));
    gUnk_02036130->kind = kind;
    gUnk_02036130->tileNum = Sub_080065D0(0, 0x3FF, 0x10);
    Sprite_QueueTileCopy(gUnk_08377904, (void *)(Sprite_GetTileBase() + gUnk_02036130->tileNum * 32), 0x200);
    Sub_08018E94(gUnk_083796C4, Sub_080C38EC(palSlot, 1), 0x20);
    sprite = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
    gUnk_02036130->sprite = sprite;
    sprite->oam.bits.shape = 0;
    sprite->oam.bits.size = 1;
    sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    sprite->oam.bits.priority = 0;
    Sprite_SetTileNum((struct Sprite *)sprite, gUnk_02036130->tileNum);
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnimOffset_ApplyFrame(sprite, gUnk_083828BC[gUnk_02036130->kind + 1], OFFSET_MODE_FLIP_XY);
}

// 0x0807CBD8
void Sub_0807CBD8(void)
{
    if (gUnk_02036130 != NULL)
        SpriteAnimOffset_Update(gUnk_02036130->sprite, gUnk_083828BC[gUnk_02036130->kind + 1], OFFSET_MODE_FLIP_XY);
}

// 0x0807CC04
void Sub_0807CC04(u8 hidden)
{
    if (gUnk_02036130 != NULL)
        gUnk_02036130->sprite->hidden = hidden;
}

// 0x0807CC20
void Sub_0807CC20(void)
{
    if (gUnk_02036130 != NULL)
    {
        if (gUnk_02036130->sprite != NULL)
            Sprite_Clear((struct Sprite *)gUnk_02036130->sprite);
        Sub_080066B8(gUnk_02036130->tileNum, 0x10);
        Free(gUnk_02036130);
        gUnk_02036130 = NULL;
    }
}
