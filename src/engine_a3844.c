#include "engine_a2370.h"

#define TILES_ANY               0, 0x3FF        // range searched by Sub_080065D0

#define FRAME_TILE_COUNT        0x80
#define FRAME_END_TILE_COUNT    0x20
#define HAND_TILE_COUNT         0x30
#define MARK_TILE_COUNT         0x10
#define AREA_TILE_COUNT         0xE0

#define OBJ_TILE_ADDR_OF(item)  ((void *)(Sprite_GetTileBase() + (item)->tileNum * 32))

extern const struct AnimCmd gUnk_083FB864[];
extern const s16 gUnk_083FB850[2];                          // position of the first mark
extern const u16 gUnk_083F6110[];
extern const u8 gUnk_083F6130[];
extern const u8 gUnk_083F7130[];
extern const u8 gUnk_083F7530[];
extern const u16 gUnk_083F7B30[];
extern const u8 gUnk_083F96F0[];
extern const u8 gUnk_083FB310[];
extern const u16 gUnk_083FB510[];
extern const u8 gUnk_083FB62C[];                            // name of an empty file
extern const u8 gUnk_083FB638[];
extern const u8 gUnk_083FB63C[];
extern const u8 gUnk_083FB644[];                            // yes
extern const u8 gUnk_083FB648[];                            // no
extern const u8 *const gUnk_083FB658[];                     // text colors
extern const u8 *const gUnk_083FB6B8[];                     // messages
extern const u8 gUnk_083FB6CC[3];                           // text colors of the file names
extern const struct AnimOffsetCmd *const gUnk_083FB750[];   // by FileMenu.cursorAnim
extern const struct AnimOffsetCmd *const gUnk_083FB758[];
extern const struct AnimOffsetCmd *const gUnk_083FB780[];
extern const s16 gUnk_083FB784[];                           // y positions of the hand
extern const struct FileMenuLabel gUnk_083FB790[FILE_MENU_LABEL_COUNT];
extern const struct AnimCmd *const gUnk_083FB8B0[];         // by area
extern const u8 *const gUnk_0847344C[];                     // chapter names

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void *memcpy(void *dest, const void *src, unsigned long size);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern u16 Sub_080C38D4(u8 slot, u8 isOffset);
extern u16 Sub_080C38EC(u8 slot, u8 isOffset);

#define FILE_PALETTE(i)         Sub_080C38D4((i) + 3, 1)

// 0x080A3844
void Sub_080A3844(struct FileMenu *menu)
{
    s32 i;
    s32 cursor;
    s32 frontBg;
    s32 backBg;
    s32 cleared = 8;                            // first tile of the box of a cleared file

    if (menu->mode != FILE_MODE_NORMAL)
        cursor = menu->sourceFile;
    else
        cursor = menu->cursor;

    for (i = 0; i < FILE_COUNT; i++)
    {
        if (i == cursor)
        {
            backBg = 2;
            frontBg = 1;
        }
        else
        {
            backBg = 1;
            frontBg = 2;
        }
        if (!menu->files[i].isCleared)
        {
            Bg_FillTilemapRectRaw(backBg, 0, 4, i * 4, 26, 4);
            Bg_FillTilemapRect(frontBg, 0x01, 5, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x02, 6, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x03 + i * 32, 7, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x04 + i * 32, 8, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x05, 9, i * 4, 5, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x07, 14, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x05, 15, i * 4, 12, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x06, 27, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x21, 5, i * 4 + 1, 1, 2, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x22, 6, i * 4 + 1, 8, 2, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x27, 14, i * 4 + 1, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x47, 14, i * 4 + 2, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x22, 15, i * 4 + 1, 12, 2, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x26, 27, i * 4 + 1, 1, 2, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x61, 5, i * 4 + 3, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x62, 6, i * 4 + 3, 8, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x67, 14, i * 4 + 3, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x62, 15, i * 4 + 3, 12, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x66, 27, i * 4 + 3, 1, 1, FILE_PALETTE(i));
            if (!menu->files[i].exists)
            {
                Bg_FillTilemapRect(frontBg, 0x05, 14, i * 4, 1, 1, FILE_PALETTE(i));
                Bg_FillTilemapRect(frontBg, 0x25, 14, i * 4 + 1, 1, 2, FILE_PALETTE(i));
                Bg_FillTilemapRect(frontBg, 0x65, 14, i * 4 + 3, 1, 1, FILE_PALETTE(i));
            }
        }
        else
        {
            Bg_FillTilemapRectRaw(backBg, 0, 4, i * 4, 26, 4);
            Bg_FillTilemapRect(frontBg, cleared + 0x01, 5, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x02, 6, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x03 + i * 32, 7, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x04 + i * 32, 8, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x05, 9, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x11, 10, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x12, 11, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x13, 12, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, 0x14, 13, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x07, 14, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x05, 15, i * 4, 12, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x06, 27, i * 4, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x21, 5, i * 4 + 1, 1, 2, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x22, 6, i * 4 + 1, 8, 2, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x27, 14, i * 4 + 1, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x47, 14, i * 4 + 2, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x22, 15, i * 4 + 1, 12, 2, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x26, 27, i * 4 + 1, 1, 2, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x61, 5, i * 4 + 3, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x62, 6, i * 4 + 3, 8, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x67, 14, i * 4 + 3, 1, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x62, 15, i * 4 + 3, 12, 1, FILE_PALETTE(i));
            Bg_FillTilemapRect(frontBg, cleared + 0x66, 27, i * 4 + 3, 1, 1, FILE_PALETTE(i));
            if (!menu->files[i].exists)
            {
                Bg_FillTilemapRect(frontBg, cleared + 0x05, 14, i * 4, 1, 1, FILE_PALETTE(i));
                Bg_FillTilemapRect(frontBg, cleared + 0x25, 14, i * 4 + 1, 1, 2, FILE_PALETTE(i));
                Bg_FillTilemapRect(frontBg, cleared + 0x65, 14, i * 4 + 3, 1, 1, FILE_PALETTE(i));
            }
        }
    }
}

// 0x080A3F98
void Sub_080A3F98(struct FileMenu *menu)
{
    Window_FillPixels(2, 0x66);
    Sub_0802C860(2, 2, 16, 2, gUnk_083FB658[2], 0, gUnk_083FB644);
    Sub_0802C860(2, 2, 16, 15, gUnk_083FB658[2], 0, gUnk_083FB648);
    Window_CopyToVram(2, WINDOW_COPY_TILES);
    Window_PutTilemap(2);
}

// 0x080A3FF4
void Sub_080A3FF4(struct FileMenu *menu)
{
    Window_FillPixels(0, 0);
    Sub_0802C860(0, 0, 8, 6, gUnk_083FB658[0], 0, gUnk_083FB638);
    Sub_0802C860(0, 0, 0, 18, gUnk_083FB658[0], 0, gUnk_083FB63C);
    Window_CopyToVram(0, WINDOW_COPY_TILES);
    Window_PutTilemap(0);
}

// 0x080A4050
void Sub_080A4050(struct FileMenu *menu, u8 message)
{
    Window_FillPixels(1, 0xFF);
    Sub_0802C860(1, 2, 2, 2, gUnk_083FB658[0], 0, gUnk_083FB6B8[message]);
    Window_CopyToVram(1, WINDOW_COPY_TILES);
    Window_PutTilemap(1);
}

// 0x080A40A0
void Sub_080A40A0(struct FileMenu *menu)
{
    struct WindowTemplate template;
    s32 cursor;
    s32 i;
    u16 tile = 0x80;

    if (menu->mode != FILE_MODE_NORMAL)
        cursor = menu->sourceFile;
    else
        cursor = menu->cursor;
    if (menu->cursor >= FILE_COUNT && menu->mode == FILE_MODE_NORMAL)
        return;

    for (i = 0; i < FILE_COUNT; i++)
    {
        if (menu->windowIds[i] != WINDOW_NONE)
        {
            Window_Remove(menu->windowIds[i]);
            menu->windowIds[i] = WINDOW_NONE;
        }
    }
    for (i = 0; i < FILE_COUNT; i++)
    {
        if (i == cursor)
            template.bg = 1;
        else
            template.bg = 2;
        if (i == 0 && menu->lastCursor >= FILE_COUNT)
            template.bg = 1;
        if (menu->files[i].exists)
        {
            template.left = 15;
            template.width = 11;
            template.height = 2;
        }
        else
        {
            template.left = 9;
            template.width = 12;
            template.height = 2;
        }
        template.top = i * 4 + 1;
        template.palette = 15;
        template.baseTile = tile;
        tile += template.width * template.height;
        menu->windowIds[i] = Window_Add(&template);
    }
}

// 0x080A41EC
void Sub_080A41EC(struct FileMenu *menu)
{
    u8 colors[3];
    u8 text[20];
    s32 cursor;
    s32 i;
    u8 fill;

    memcpy(colors, gUnk_083FB6CC, sizeof(colors));
    if (menu->mode != FILE_MODE_NORMAL)
        cursor = menu->sourceFile;
    else
        cursor = menu->cursor;

    for (i = 0; i < FILE_COUNT; i++)
    {
        if (i == menu->targetFile && menu->pickingTarget == TRUE && menu->mode == FILE_MODE_COPY)
        {
            colors[0] = 12;
            fill = 0xCC;
        }
        else if (i == cursor)
        {
            colors[0] = 13;
            fill = 0xDD;
        }
        else
        {
            colors[0] = 14;
            fill = 0xEE;
        }
        if (menu->files[i].exists)
        {
            if (Sub_0802C690(i) == 1)
                Sub_0804AABC(text, Sub_0805CFF8(menu->files[i].map));
            else
                Sub_0804AABC(text, gUnk_0847344C[menu->files[i].chapter]);
        }
        else
        {
            Sub_0804AABC(text, gUnk_083FB62C);
        }
        Window_FillPixels(menu->windowIds[i], fill);
        Sub_0802C860(menu->windowIds[i], 0, 0, 0, colors, 0, text);
        Window_CopyToVram(menu->windowIds[i], WINDOW_COPY_BOTH);
        Window_PutTilemap(menu->windowIds[i]);
    }
}

// 0x080A4300
void Sub_080A4300(struct FileMenu *menu)
{
    s32 i;

    if (!menu->hasSave)
        return;

    Sub_0802C010();
    GameState_SetStereoMode(menu->gs, menu->stereo);
    GameState_SetUnk0D(menu->gs, menu->rumble);
    for (i = 0; i < FILE_COUNT; i++)
    {
        if (Sub_0802C0E8(i) == 1)
            menu->files[i].exists = TRUE;
        else
            menu->files[i].exists = FALSE;
        menu->files[i].isCleared = Sub_0802C6A8(i);
        menu->files[i].isMarked = Sub_0802C730(i);
        menu->files[i].iconCount = Sub_0802C648(i);
        menu->files[i].map = Sub_0802C678(i);
        menu->files[i].chapter = Sub_0802C6E4(i);
    }
    menu->anyFile = FALSE;
    for (i = 0; i < FILE_COUNT; i++)
    {
        if (menu->files[i].exists)
        {
            menu->anyFile = TRUE;
            break;
        }
    }
    if (!menu->anyFile)
    {
        menu->lastCursor = 0;
        menu->cursor = 0;
    }
    Sub_080A50E4(menu);
    Sub_080A4F40(menu, 6);
    Sub_080A4D54(menu);
    Sub_080A4BDC(menu, 5);
    Sub_080A4F10(menu);
    Sub_080A4D84(menu, 8);
}

// 0x080A43E0
void Sub_080A43E0(struct FileSprite *frame, struct FileSprite *frameEnd, s16 x, s16 y, u8 palSlot)
{
    struct SpriteObj *sprite;
    struct SpriteObj *endSprite;

    frame->tileNum = Sub_080065D0(TILES_ANY, FRAME_TILE_COUNT);
    Sprite_QueueTileCopy(gUnk_083F6130, OBJ_TILE_ADDR_OF(frame), FRAME_TILE_COUNT * 32);
    Sub_08018E94(gUnk_083F6110, Sub_080C38EC(palSlot, 1), 0x20);
    sprite = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
    frame->sprite = sprite;
    sprite->priority = 0;
    sprite->oam.bits.shape = 0;
    sprite->oam.bits.size = 3;
    sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    sprite->oam.bits.priority = 0;
    Sprite_SetTileNum((struct Sprite *)sprite, frame->tileNum);
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnimOffset_ApplyFrame(sprite, gUnk_083FB750[0], OFFSET_MODE_FLIP_XY);

    frameEnd->tileNum = Sub_080065D0(TILES_ANY, FRAME_END_TILE_COUNT);
    Sprite_QueueTileCopy(gUnk_083F7130, OBJ_TILE_ADDR_OF(frameEnd), FRAME_END_TILE_COUNT * 32);
    endSprite = (struct SpriteObj *)Sprite_Alloc(x + 0xCC, y + 0x20, 0);
    frameEnd->sprite = endSprite;
    endSprite->priority = 0;
    endSprite->oam.bits.shape = 0;
    endSprite->oam.bits.size = 2;
    endSprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    endSprite->oam.bits.priority = 0;
    Sprite_SetTileNum((struct Sprite *)endSprite, frameEnd->tileNum);
    SpriteAnim_Start(endSprite, 0, 0);
    SpriteAnimOffset_ApplyFrame(endSprite, gUnk_083FB758[0], OFFSET_MODE_FLIP_XY);
}

// 0x080A4580
void Sub_080A4580(struct FileSprite *frame, struct FileSprite *frameEnd, struct FileMenu *menu, u8 cursor, u8 oldCursor, u8 mode)
{
    struct SpriteObj *sprite;

    if (frame->sprite == NULL || frameEnd->sprite == NULL)
        return;

    if (mode != FILE_MODE_NORMAL)
    {
        frame->sprite->hidden = TRUE;
        frameEnd->sprite->hidden = TRUE;
        return;
    }
    if (cursor != oldCursor)
    {
        menu->cursorAnim = 1;
        SpriteAnim_Start(frame->sprite, 0, 0);
        SpriteAnim_Start(frameEnd->sprite, 0, 0);
    }
    if (frame->sprite->anim.event == ANIM_EVENT_END)
    {
        menu->cursorAnim = 0;
        SpriteAnim_Start(frame->sprite, 0, 0);
        SpriteAnim_Start(frameEnd->sprite, 0, 0);
    }
    sprite = frame->sprite;
    sprite->x = -1;
    sprite->y = cursor * 32 - 28;
    SpriteAnimOffset_Update(sprite, gUnk_083FB750[menu->cursorAnim], OFFSET_MODE_FLIP_XY);
    sprite = frameEnd->sprite;
    sprite->x = frame->sprite->x + 0xCC;
    sprite->y = frame->sprite->y + 0x20;
    SpriteAnimOffset_Update(sprite, gUnk_083FB758[menu->cursorAnim], OFFSET_MODE_FLIP_XY);
    if (cursor < FILE_COUNT)
    {
        frame->sprite->hidden = FALSE;
        frameEnd->sprite->hidden = FALSE;
    }
    else
    {
        frame->sprite->hidden = TRUE;
        frameEnd->sprite->hidden = TRUE;
    }
}

// 0x080A4670
void Sub_080A4670(struct FileSprite *frame, struct FileSprite *frameEnd)
{
    if (frame->sprite != NULL && frameEnd->sprite != NULL)
    {
        Sub_080066B8(frame->tileNum, FRAME_TILE_COUNT);
        Sub_080066B8(frameEnd->tileNum, FRAME_END_TILE_COUNT);
        if (frame->sprite != NULL)
            Sprite_Clear((struct Sprite *)frame->sprite);
        if (frameEnd->sprite != NULL)
            Sprite_Clear((struct Sprite *)frameEnd->sprite);
    }
}

// 0x080A46AC
void Sub_080A46AC(struct FileSprite *hand, s16 x, s16 y, u8 palSlot)
{
    struct SpriteObj *sprite;

    hand->tileNum = Sub_080065D0(TILES_ANY, HAND_TILE_COUNT);
    Sprite_QueueTileCopy(gUnk_083F7530, OBJ_TILE_ADDR_OF(hand), HAND_TILE_COUNT * 32);
    Sub_08018E94(gUnk_083796C4, Sub_080C38EC(palSlot, 1), 0x20);
    sprite = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
    hand->sprite = sprite;
    sprite->priority = 0;
    sprite->oam.bits.shape = 0;
    sprite->oam.bits.size = 2;
    sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    sprite->oam.bits.priority = 1;
    Sprite_SetTileNum((struct Sprite *)sprite, hand->tileNum);
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnimOffset_ApplyFrame(sprite, gUnk_083FB780[0], OFFSET_MODE_FLIP_XY);
}

// 0x080A47AC
void Sub_080A47AC(struct FileSprite *hand, u8 file, u8 mode)
{
    struct SpriteObj *sprite;

    if (hand->sprite == NULL)
        return;

    sprite = hand->sprite;
    if (mode == FILE_MODE_NORMAL)
    {
        if (file < FILE_COUNT)
            sprite->hidden = TRUE;
        else
            sprite->hidden = FALSE;
    }
    else
    {
        sprite->hidden = FALSE;
    }
    sprite->x = 0;
    sprite->y = gUnk_083FB784[file];
    SpriteAnimOffset_Update(sprite, gUnk_083FB780[0], OFFSET_MODE_FLIP_XY);
}

// 0x080A47FC
void Sub_080A47FC(struct FileSprite *hand)
{
    if (hand->sprite != NULL)
    {
        Sub_080066B8(hand->tileNum, HAND_TILE_COUNT);
        if (hand->sprite != NULL)
            Sprite_Clear((struct Sprite *)hand->sprite);
    }
}

// 0x080A4820
void Sub_080A4820(struct FileMenu *menu, u8 palSlot)
{
    struct FileSprite *item;
    const struct FileMenuLabel *label;
    struct SpriteObj *sprite;
    u8 shape;
    u8 size;
    s32 i;

    Sub_08018E94(gUnk_083F7B30, Sub_080C38EC(palSlot, 1), 0x40);
    for (i = 0; i < FILE_MENU_LABEL_COUNT; i++)
    {
        const struct FileMenuLabel *labels = gUnk_083FB790;

        item = &menu->labels[i];
        label = &labels[i];
        item->tileNum = Sub_080065D0(TILES_ANY, label->size / 32);
        Sprite_QueueTileCopy(label->tiles, OBJ_TILE_ADDR_OF(item), label->size);
        shape = label->shape;
        size = label->objSize;
        sprite = (struct SpriteObj *)Sprite_Alloc(label->x, label->y, 0);
        item->sprite = sprite;
        sprite->priority = 0;
        sprite->oam.bits.shape = shape;
        sprite->oam.bits.size = size;
        sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        sprite->oam.bits.priority = 0;
        Sprite_SetTileNum((struct Sprite *)sprite, item->tileNum);
        SpriteAnim_Start(sprite, 0, 0);
    }
}

// 0x080A4914
void Sub_080A4914(struct FileMenu *menu, u8 palSlot)
{
    struct SpriteObj *sprite;
    s32 i;

    if (menu->mode != FILE_MODE_NORMAL)
    {
        for (i = 0; i < FILE_MENU_LABEL_COUNT; i++)
            menu->labels[i].sprite->hidden = TRUE;
        return;
    }
    for (i = 0; i < FILE_MENU_LABEL_COUNT; i++)
    {
        sprite = menu->labels[i].sprite;
        sprite->hidden = FALSE;
        if (gUnk_083FB790[i].entry == menu->cursor)
        {
            sprite->offsetX = -8;
            sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        }
        else
        {
            sprite->offsetX = 0;
            sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot + 1, 0);
        }
    }

    // The choice that is not set is grayed out
    if (menu->action == 0)
    {
        menu->labels[1].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        menu->labels[2].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        menu->labels[3].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot + 1, 0);
    }
    else
    {
        menu->labels[1].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot + 1, 0);
        menu->labels[2].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        menu->labels[3].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    }
    if (menu->stereo == 1)
    {
        menu->labels[5].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        menu->labels[6].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        menu->labels[7].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot + 1, 0);
    }
    else
    {
        menu->labels[5].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot + 1, 0);
        menu->labels[6].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        menu->labels[7].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    }
    if (menu->lastEntry == FILE_MENU_ENTRY_SOUND)
    {
        for (i = 8; i < FILE_MENU_LABEL_COUNT; i++)
            menu->labels[i].sprite->hidden = TRUE;
    }
    else if (menu->rumble == 0)
    {
        menu->labels[9].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        menu->labels[10].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        menu->labels[11].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot + 1, 0);
    }
    else
    {
        menu->labels[9].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot + 1, 0);
        menu->labels[10].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        menu->labels[11].sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    }
}

// 0x080A4BA0
void Sub_080A4BA0(struct FileMenu *menu)
{
    struct FileSprite *labels = menu->labels;
    s32 i;

    if (labels->sprite != NULL)
    {
        for (i = 0; i < FILE_MENU_LABEL_COUNT; i++)
        {
            Sub_080066B8(labels[i].tileNum, gUnk_083FB790[i].size / 32);
            if (labels[i].sprite != NULL)
                Sprite_Clear((struct Sprite *)labels[i].sprite);
        }
    }
}

// 0x080A4BDC
void Sub_080A4BDC(struct FileMenu *menu, u8 palSlot)
{
    struct FileSprite *mark;
    struct SpriteObj *sprite;
    u16 tileNum;
    s32 i;
    s16 x;
    s16 y;

    Sub_08018E94(gUnk_083FB510, Sub_080C38EC(palSlot, 1), 0x20);
    tileNum = Sub_080065D0(TILES_ANY, MARK_TILE_COUNT);
    Sprite_QueueTileCopy(gUnk_083FB310, (void *)(Sprite_GetTileBase() + tileNum * 32), MARK_TILE_COUNT * 32);
    for (i = 0; i < FILE_COUNT; i++)
    {
        x = gUnk_083FB850[0];
        y = gUnk_083FB850[1] + i * 32;
        mark = &menu->marks[i];
        mark->tileNum = tileNum;
        sprite = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
        mark->sprite = sprite;
        sprite->priority = 0;
        sprite->oam.bits.shape = 0;
        sprite->oam.bits.size = 1;
        sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        sprite->oam.bits.priority = 0;
        Sprite_SetTileNum((struct Sprite *)sprite, mark->tileNum);
        SpriteAnim_Start(sprite, 0, 0);
        SpriteAnim_ApplyFrame(sprite, gUnk_083FB864);
        if (!menu->files[i].isMarked)
            sprite->hidden = TRUE;
        if (!menu->files[i].exists)
            sprite->hidden = TRUE;
    }
}

// 0x080A4D00
void Sub_080A4D00(struct FileMenu *menu)
{
    s32 i;

    for (i = 0; i < FILE_COUNT; i++)
    {
        if (!menu->files[i].isMarked || !menu->files[i].exists)
            menu->marks[i].sprite->hidden = TRUE;
        else
            menu->marks[i].sprite->hidden = FALSE;
        SpriteAnim_Update(menu->marks[i].sprite, gUnk_083FB864);
    }
}

// 0x080A4D54
void Sub_080A4D54(struct FileMenu *menu)
{
    struct FileSprite *marks = menu->marks;
    s32 i;

    if (marks->sprite != NULL)
    {
        Sub_080066B8(marks->tileNum, MARK_TILE_COUNT);
        for (i = 0; i < FILE_COUNT; i++)
        {
            if (marks[i].sprite != NULL)
                Sprite_Clear((struct Sprite *)marks[i].sprite);
        }
    }
}

// 0x080A4D84
void Sub_080A4D84(struct FileMenu *menu, u8 palSlot)
{
    struct SpriteObj *sprite;
    u16 tileNum;
    s32 i;

    tileNum = Sub_080065D0(TILES_ANY, AREA_TILE_COUNT);
    Sprite_QueueTileCopy(gUnk_083F96F0, (void *)(Sprite_GetTileBase() + tileNum * 32), AREA_TILE_COUNT * 32);
    for (i = 0; i < FILE_COUNT; i++)
    {
        struct FileSprite *area = &menu->areas[i];
        s16 x = gUnk_083FB850[0] + 49;
        s16 y = gUnk_083FB850[1] + i * 32 + 3;
        s32 areaId;

        area->tileNum = tileNum;
        sprite = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
        area->sprite = sprite;
        sprite->priority = 0;
        sprite->oam.bits.shape = 1;
        sprite->oam.bits.size = 3;
        sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        sprite->oam.bits.priority = 0;
        Sprite_SetTileNum((struct Sprite *)sprite, area->tileNum);
        SpriteAnim_Start(sprite, 0, 0);
        areaId = Map_GetArea(menu->files[i].map);
        SpriteAnim_ApplyFrame(sprite, gUnk_083FB8B0[areaId]);
        if (Sub_0802C690(i) != 1)
            sprite->hidden = TRUE;
        if (!menu->files[i].exists)
            sprite->hidden = TRUE;
    }
}

// 0x080A4EA0
void Sub_080A4EA0(struct FileMenu *menu)
{
    struct SpriteObj *sprite;
    s32 area;
    s32 i;

    if (menu->areas[0].sprite == NULL)
        return;

    for (i = 0; i < FILE_COUNT; i++)
    {
        area = Map_GetArea(menu->files[i].map);
        sprite = menu->areas[i].sprite;
        SpriteAnim_ApplyFrame(sprite, gUnk_083FB8B0[area]);
        if (Sub_0802C690(i) != 1)
            sprite->hidden = TRUE;
        if (!menu->files[i].exists)
            sprite->hidden = TRUE;
    }
}

// 0x080A4F10
void Sub_080A4F10(struct FileMenu *menu)
{
    struct FileSprite *areas = menu->areas;
    s32 i;

    if (areas->sprite != NULL)
    {
        Sub_080066B8(areas->tileNum, AREA_TILE_COUNT);
        for (i = 0; i < FILE_COUNT; i++)
        {
            if (areas[i].sprite != NULL)
                Sprite_Clear((struct Sprite *)areas[i].sprite);
        }
    }
}
