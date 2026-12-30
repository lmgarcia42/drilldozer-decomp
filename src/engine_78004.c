#include "engine_78004.h"

// External subroutines (mapped via ext_funcs.s or linked modules)
extern void CpuSet(const void *src, void *dst, u32 control);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08018EDC(s32 color, u16 offset, u32 size);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_08019B44(void);
extern void Sub_08019B54(s32 arg);
extern u8 Sub_08019B88(void);
extern void Sub_08019F64(u16 *palette, u16 count, u16 red, u16 green, u16 blue);
extern void Sub_08029BA8(void);
extern void Sub_08029E54(u16 song);
extern bool8 Sub_08029FC4(void);
extern void Sub_0802A0B0(u16 song);
extern void Sub_0802A180(void);
extern void Sub_0802C860(u8 windowId, u8 fontId, u8 x, u8 y, const u8 *colors, s8 speed, const u8 *str);
extern bool32 Sub_080486FC(void);
extern void *Sub_08048714(u8 bg, const void *src, u32 size, u16 offset, u8 isTilemap);
extern void Sub_0805CE10(struct GameState *gs, u8 mode);
extern void Sub_0805DA10(u8 palSlot);
extern void Sub_0805DA74(void);
extern void Sub_0805DB30(void);
extern void Sub_0805DB80(void);
extern void Sub_080762F8(struct GameState *gs, u32 music);
extern void Sub_0807ADF4(void);
extern void Sub_0807B020(s32 map);
extern s32 Sub_0807B02C(void);
extern void Sub_0807BC68(u8 kind, u16 x, u16 y, u8 palSlot);
extern void Sub_0807BE4C(u8 index);
extern void Sub_0807BEB0(void);
extern void Sub_0807BF00(u8 hidden);
extern void Sub_0807BF18(u8 kind, u16 x1, u16 y1, u16 x2, u16 y2, u8 palSlot);
extern void Sub_0807C0E4(u16 cursor, u16 first, u16 last);
extern void Sub_0807C218(void);
extern void Sub_0807C274(u8 hidden);
extern void Sub_0807C2CC(s16 x, s16 y, u8 palSlot);
extern bool32 Sub_0807C3DC(void);
extern void Sub_0807C408(void);
extern void Sub_0807C43C(u8 hidden);
extern void Sub_0807C458(struct Vec2s from, struct Vec2s to);
extern void Sub_0807C464(struct Vec2s from, struct Vec2s to, s32 delay);
extern u8 Sub_0807C898(u8 kind, u16 x, u16 y, u8 palSlot);
extern void Sub_0807C9BC(u8 id);
extern void Sub_0807CA28(u8 id);
extern void Sub_0807CA50(u8 id);
extern void Sub_0807CA9C(u8 id, u8 hidden);
extern void Sub_08097840(void);
extern void Sub_0809951C(void);
extern void Sub_080A2288(struct GameState *gs, s32 arg);
extern void Sub_080B6830(void (*callback)(void));
extern void Sub_080B6DB4(void);
extern void Sub_080BE1AC(void (*callback)(void));
extern void Sub_080C38A4(u8 bgSlot, u8 count);
extern u16 Sub_080C38D4(u8 slot, u8 isOffset);
extern u16 Sub_080C38EC(u8 slot, u8 isOffset);

// 0x08078004
const u16 *Sub_08078004(void)
{
    struct GameState *gs = GameState_Get();

    return gUnk_08374498[Sub_0800BF9C(gs)].palette;
}

// 0x08078020
bool32 Sub_08078020(s8 direction)
{
    struct GameState *gs;
    s32 items[13];
    s32 i;
    s32 count;
    s32 current;

    i = 0;
    gs = GameState_Get();
    current = Sub_0800BF9C(gs);
    count = 1;
    items[0] = i;
    for (i = 8; i <= 17; i++)
    {
        if (GameState_HasItem(gs, i) == TRUE)
            items[count++] = i - 7;
        else
            items[count] = ITEM_LIST_END;
    }
    if (direction == 0)
    {
        Sub_0800BFE0(gs, current);
        i = TRUE;
    }
    else
    {
        if (count == 1)
            return TRUE;
        for (i = 0; i < MODE_MENU_ITEM_COUNT; i++)
        {
            if (items[i] == current)
            {
                current = i;
                break;
            }
            if (items[i] == ITEM_LIST_END)
                return TRUE;
        }
        if (direction < 0)
        {
            current--;
            if (current < 0)
                current = count - 1;
        }
        else
        {
            current++;
            if (current >= count)
                current = 0;
        }
        Sub_08029E54(0x134);
        Sub_0800BFE0(gs, items[current]);
        i = TRUE;
    }
    if (i == TRUE)
    {
        Sub_08048714(1, gUnk_08374498[Sub_0800BF9C(gs)].tilemap, 0, 0, 0);
        Sub_08018E94(gUnk_08374498[Sub_0800BF9C(gs)].palette, 0x20, 0x20);
    }
    return TRUE;
}

// 0x0807811C
void Sub_0807811C(struct Task *task, struct ModeMenu *menu)
{
    gUnk_08374444[menu->state](task, menu);
    Sprite_BuildOam();
    Sub_08019B44();
}

// 0x0807813C
void Sub_0807813C(struct Task *task, struct ModeMenu *menu)
{
    Sub_08079144(menu);
    Sub_08019B54(1);
    Sub_080793C8(menu, MODE_MENU_STATE_LOAD);
}

// 0x0807815C
void Sub_0807815C(struct Task *task, struct ModeMenu *menu)
{
    if (Sub_08079254(menu) == TRUE)
        Sub_080793C8(menu, MODE_MENU_STATE_SHOW);
}

// 0x08078178
void Sub_08078178(struct Task *task, struct ModeMenu *menu)
{
    Bg_CopyToTilemapBuffer(0, gUnk_08365560, 0, 0);
    Sub_080793D0(menu);
    Window_PutTilemap(0);
    if (menu->mode == MODE_MENU_ENTER_START)
        Bg_FillTilemapRect(0, 0x4E, 0, 15, 30, 5, Sub_080C38D4(0, 1));
    Bg_CopyTilemapBufferToVram(0);
    Bg_ShowAndSync(0);
    Bg_CopyToTilemapBuffer(1, gUnk_083677D0, 0, 0);
    Bg_CopyTilemapBufferToVram(1);
    Bg_ShowAndSync(1);
    Bg_CopyToTilemapBuffer(2, gUnk_08366998, 0, 0);
    Bg_CopyTilemapBufferToVram(2);
    Bg_ShowAndSync(2);
    switch (menu->mode)
    {
    case MODE_MENU_ENTER_TITLE:
        Sub_08019084(-1, -4, 16, 0, 0xFFFF);
        Sub_08019B54(0);
        Sub_080793C8(menu, MODE_MENU_STATE_INPUT);
        break;
    case MODE_MENU_ENTER_BACK:
        Sub_08019084(-1, -4, 16, 0, 0xFFFF);
        Sub_08019B54(0);
        Sub_080793C8(menu, MODE_MENU_STATE_SLIDE_IN);
        break;
    case MODE_MENU_ENTER_START:
        Sub_08019084(-1, -4, 16, 0, 0xFFFF);
        Sub_08019B54(0);
        Sub_080793C8(menu, MODE_MENU_STATE_LOGO);
        break;
    }
}

// 0x080782A0
void Sub_080782A0(struct Task *task, struct ModeMenu *menu)
{
    struct KeyState *keys = Input_GetKeyState();

    if (Sub_08019B88())
        return;
    Sub_0807C0E4(menu->cursor, menu->minCursor, MODE_MENU_ENTRY_4);
    if (Sub_0807C3DC())
        return;
    if (keys->pressed & 0x10)
    {
        if (menu->cursor < MODE_MENU_ENTRY_4)
        {
            Sub_08029E54(0x128);
            Sub_0807C458(gUnk_08374420[menu->cursor], gUnk_08374420[menu->cursor + 1]);
            menu->cursor++;
            Sub_080793D0(menu);
            Sub_0807BE4C(menu->cursor);
            Sub_08079648(menu);
            Bg_CopyTilemapBufferToVram(0);
        }
        else
        {
            Sub_0802A0B0(0x107);
            Sub_08029E54(0x107);
        }
    }
    else if (keys->pressed & 0x20)
    {
        if (menu->cursor > menu->minCursor)
        {
            Sub_08029E54(0x128);
            Sub_0807C458(gUnk_08374420[menu->cursor], gUnk_08374420[menu->cursor - 1]);
            menu->cursor--;
            Sub_080793D0(menu);
            Sub_0807BE4C(menu->cursor);
            Sub_08079648(menu);
            Bg_CopyTilemapBufferToVram(0);
        }
        else
        {
            Sub_0802A0B0(0x107);
            Sub_08029E54(0x107);
        }
    }
    else if (keys->pressed & 1)
    {
        Sub_0807CA28(menu->button);
        switch (menu->cursor)
        {
        case MODE_MENU_ENTRY_0:
            Sub_08029E54(0xF5);
            break;
        case MODE_MENU_ENTRY_PLAY:
            Sub_08029E54(0xED);
            break;
        case MODE_MENU_ENTRY_2:
            Sub_08029E54(0xE0);
            break;
        case MODE_MENU_ENTRY_3:
            Sub_08029E54(0xF3);
            break;
        case MODE_MENU_ENTRY_4:
            Sub_08029E54(0xEB);
            break;
        default:
            Sub_08029E54(0x134);
            break;
        }
        menu->nextState = MODE_MENU_STATE_SLIDE_OUT;
        Sub_080793C8(menu, MODE_MENU_STATE_WAIT);
    }
    else if (menu->cursor == MODE_MENU_ENTRY_PLAY)
    {
        if (keys->repeated & 0x100)
            Sub_08078020(1);
        else if (keys->repeated & 0x200)
            Sub_08078020(-1);
    }
}

// 0x08078414
void Sub_08078414(struct Task *task, struct ModeMenu *menu)
{
    Sub_080793C8(menu, menu->nextState);
    Sub_0807CA50(menu->button);
}

// 0x0807842C
void Sub_0807842C(struct Task *task, struct ModeMenu *menu)
{
    s32 map;

    switch (menu->step)
    {
    case 0:
        menu->logos[0].sprite->hidden = 1;
        menu->logos[1].sprite->hidden = 1;
        menu->logoGlows[0].sprite->hidden = 1;
        menu->logoGlows[1].sprite->hidden = 1;
        Sub_08018EDC(0xFFFF, 0, 0x400);
        Sub_08019084(-1, -4, 0, 16, 0);
        menu->step++;
        // fallthrough
    case 1:
        if (!Sub_08019B88())
            menu->step++;
        break;
    case 2:
        Sub_08078A0C(menu->task, menu);
        map = Sub_0807B02C();
        Map_GetArea(map);
        switch (Map_GetType(map))
        {
        case 1:
            Sub_08009C08();
            break;
        case 3:
            Sub_080796F0();
            break;
        case 5:
            Sub_080B6830(Sub_080796F0);
            break;
        case 7:
            DebugMap_Set(Sub_0807B02C());
            break;
        case 9:
            Sub_080BE1AC(Sub_08079704);
            break;
        case 10:
            Sub_080B6DB4();
            break;
        default:
            Game_StartMap(Sub_0807B02C());
            break;
        }
        break;
    }
}

// 0x08078538
void Sub_08078538(struct ModeMenu *menu)
{
    s32 i;

    if (!menu->logoSwapped && !Sub_08019B88() && menu->logoStep == 1)
    {
        if (menu->swapTimer > 4)
        {
            menu->swapTimer -= 4;
        }
        else
        {
            menu->logoStep = 2;
            menu->logoSwapped = 1;
        }
    }
    if (menu->logoStep == 0)
    {
        menu->logoStep = 1;
        Sub_08019084(-1, -2, 0, 10, 0xFFFF);
    }
    if (!Sub_08019B88() && menu->logoStep == 2)
    {
        menu->logoStep = 3;
        Sub_08019084(-1, -2, 8, 0, 0xFFFF);
    }
    for (i = 0; i < MODE_MENU_LOGO_COUNT; i++)
    {
        if (menu->logoSwapped)
        {
            menu->logos[i].sprite->hidden = 1;
            menu->logos[i].sprite->oam.bits.objMode = 0;
            menu->logoGlows[i].sprite->hidden = 0;
            menu->logoGlows[i].sprite->oam.bits.objMode = 1;
        }
        else
        {
            menu->logos[i].sprite->hidden = 0;
            menu->logos[i].sprite->oam.bits.objMode = 1;
            menu->logoGlows[i].sprite->hidden = 1;
            menu->logoGlows[i].sprite->oam.bits.objMode = 0;
        }
        SpriteAnim_Update(menu->logos[i].sprite, gUnk_0836B3D8);
        SpriteAnim_Update(menu->logoGlows[i].sprite, gUnk_0836B3D8);
        if (!(menu->frame & 3) && menu->frame < 12)
            menu->logos[i].sprite->x++;
        SpriteAffine_Update(menu->logos[i].sprite->oam.bits.matrixNum, gUnk_0836B3E8);
    }
    menu->frame++;
    Sub_08078C80(menu);
}

// 0x0807868C
void Sub_0807868C(struct Task *task, struct ModeMenu *menu)
{
    if (menu->logoStep < 4)
    {
        switch (menu->step)
        {
        case 0:
            if (Sub_08019B88())
                break;
            Sub_08029E54(8);
            menu->step++;
            break;
        case 1:
            Sub_08078538(menu);
            if (Sub_08019B88() || menu->logoStep != 3)
                break;
            SpriteAffine_Start(menu->logos[0].sprite->oam.bits.matrixNum, 0, 0);
            SpriteAffine_Start(menu->logos[1].sprite->oam.bits.matrixNum, 0, 0);
            SpriteAffine_Start(menu->logoGlows[0].sprite->oam.bits.matrixNum, 0, 0);
            SpriteAffine_Start(menu->logoGlows[1].sprite->oam.bits.matrixNum, 0, 0);
            menu->step++;
            break;
        case 2:
            if (menu->timer < 20)
            {
                Bg_SetAffineParams(2, 0x7800, 0x5000, 120, menu->offsetY + 80, menu->scaleX << 2, menu->scaleY << 2, 0);
                Sub_0805DA74();
                Sub_0805DB30();
                Sub_08078F38(menu);
                if (menu->timer % 2)
                    menu->offsetY = 4;
                else
                    menu->offsetY = 0;
                menu->timer++;
            }
            else
            {
                menu->logoStep = 4;
                menu->timer = 0;
                menu->step = 0;
                menu->zoomTimer = 0;
            }
            break;
        }
    }
    else
    {
        Bg_SetAffineParams(2, 0x7800, 0x5000, 120, menu->offsetY + 80, menu->scaleX << 2, menu->scaleY << 2, 0);
        Sub_08078F38(menu);
        Sub_0805DA74();
        Sub_0805DB30();
        switch (menu->step)
        {
        case 0:
            menu->timer++;
            if (menu->scaleX == 0)
            {
                menu->step++;
                menu->timer = 0;
            }
            else
            {
                if (menu->scaleX == 40)
                {
                    menu->unk19 = 1;
                    Sub_08019084(-1, -4, 0, 16, 0xFFFF);
                }
                if (++menu->zoomTimer < 4)
                    menu->offsetY = 0;
                else if (menu->zoomTimer < 8)
                    menu->offsetY += 4;
                else
                    menu->offsetY += 8;
                menu->scaleX -= 2;
                menu->scaleY -= 2;
            }
            break;
        default:
            menu->timer++;
            if (menu->timer > 10)
            {
                Sub_0805DB80();
                Sub_080793C8(menu, MODE_MENU_STATE_START_GAME);
            }
            else if (menu->timer == 5)
            {
                Sub_0802A0B0(8);
            }
            break;
        }
    }
}

// 0x08078870
void Sub_08078870(struct Task *task, struct ModeMenu *menu)
{
    switch (Sub_080794A8(menu))
    {
    case 0:
        break;
    case 1:
        Sub_08019084(-1, -4, 0, 16, 0xFFFF);
        break;
    case 2:
        Sub_080793C8(menu, MODE_MENU_STATE_LEAVE);
        gUnk_02036104 = menu->cursor;
        break;
    }
    Sub_0807CA50(menu->button);
    if (menu->step > 14)
        Sub_08078EC8(menu);
}

// 0x080788D0
void Sub_080788D0(struct Task *task, struct ModeMenu *menu)
{
    switch (Sub_0807956C(menu))
    {
    case 0:
    case 1:
        break;
    case 2:
        Sub_080793C8(menu, MODE_MENU_STATE_INPUT);
        break;
    }
}

// 0x080788F4
void Sub_080788F4(struct Task *task, struct ModeMenu *menu)
{
    struct GameState *gs = GameState_Get();

    if (Sub_08019B88())
        return;
    switch (menu->cursor)
    {
    case MODE_MENU_ENTRY_PLAY:
        switch (menu->step)
        {
        case 0:
            if (!Sub_0800B4D0(gs, 10) && Sub_0800B490(gs, 9) == TRUE)
            {
                menu->logos[0].sprite->hidden = 1;
                menu->logos[1].sprite->hidden = 1;
                menu->logoGlows[0].sprite->hidden = 1;
                menu->logoGlows[1].sprite->hidden = 1;
                Sub_0807945C(menu);
                Sub_08018EDC(0xFFFF, 0, 0x400);
                Sub_08019084(-1, 0, 0, 16, 0);
            }
            menu->step++;
            break;
        default:
            menu->step++;
            break;
        case 1:
            Sub_08078A0C(menu->task, menu);
            if (!Sub_0800B4D0(gs, 10) && Sub_0800B490(gs, 9) == TRUE)
            {
                Sub_0807B020(0xA1);
                Sub_080B6DB4();
            }
            else
            {
                Sub_08078AAC();
            }
            break;
        }
        break;
    case MODE_MENU_ENTRY_0:
        Sub_08078A0C(menu->task, menu);
        Sub_08078AA0();
        break;
    case MODE_MENU_ENTRY_2:
        Sub_08078A0C(menu->task, menu);
        Sub_08078AB8();
        break;
    case MODE_MENU_ENTRY_3:
        Sub_08078A0C(menu->task, menu);
        Sub_08078AC8();
        break;
    case MODE_MENU_ENTRY_4:
        Sub_08078A0C(menu->task, menu);
        Sub_08078AD4();
        break;
    }
}

// 0x08078A0C
void Sub_08078A0C(struct Task *task, struct ModeMenu *menu)
{
    Bg_ChangeX(0, 0, 0);
    Bg_ChangeY(0, 0, 0);
    Bg_ChangeX(1, 0, 0);
    Bg_ChangeY(1, 0, 0);
    Bg_ChangeX(2, 0, 0);
    Bg_ChangeY(2, 0, 0);
    Bg_ChangeX(3, 0, 0);
    Bg_ChangeY(3, 0, 0);
    Sub_08079228(menu);
    Sub_0807C408();
    Sub_08078C08(menu);
    Sub_08079034(menu);
    Sub_08079120(menu);
    Sub_0807BEB0();
    Sub_0807C218();
    Sub_0807C9BC(menu->button);
    Free(menu);
    Task_Destroy(task);
}

// 0x08078AA0
void Sub_08078AA0(void)
{
    Sub_08097840();
}

// 0x08078AAC
void Sub_08078AAC(void)
{
    Sub_0807ADF4();
}

// 0x08078AB8
void Sub_08078AB8(void)
{
    Sub_0805CE10(GameState_Get(), 0);
}

// 0x08078AC8
void Sub_08078AC8(void)
{
    Sub_0809951C();
}

// 0x08078AD4
void Sub_08078AD4(void)
{
    Sub_080A2288(GameState_Get(), 0);
}

// 0x08078AE4
void Sub_08078AE4(struct ModeMenu *menu)
{
    s32 i;
    struct SpriteObj *sprite;

    for (i = 0; i < MODE_MENU_ICON_COUNT; i++)
    {
        menu->icons[i].tileNum = Sub_080065D0(0, 0x3FF, 0x40);
        Sprite_QueueTileCopy(gUnk_083743C0[i].tiles, (void *)(Sprite_GetTileBase() + menu->icons[i].tileNum * 32), 0x800);
        Sub_08018E94(gUnk_083743C0[i].palette, Sub_080C38EC(i + 12, 1), 0x20);
        sprite = (struct SpriteObj *)Sprite_Alloc(gUnk_08374434[i].x, gUnk_08374434[i].y, 0);
        menu->icons[i].sprite = sprite;
        sprite->priority = gUnk_083744F0[i];
        sprite->oam.bits.shape = 0;
        sprite->oam.bits.size = 3;
        sprite->oam.bits.paletteNum = Sub_080C38EC(i + 12, 0);
        sprite->oam.bits.priority = 2;
        Sprite_SetTileNum((struct Sprite *)sprite, menu->icons[i].tileNum);
        SpriteAnim_Start(sprite, 0, 0);
    }
    if (menu->minCursor == MODE_MENU_ENTRY_PLAY)
        menu->icons[0].sprite->hidden = 1;
}

// 0x08078C08
void Sub_08078C08(struct ModeMenu *menu)
{
    s32 i;

    for (i = 0; i < MODE_MENU_ICON_COUNT; i++)
    {
        if (menu->icons[i].sprite != NULL)
        {
            Sprite_Clear((struct Sprite *)menu->icons[i].sprite);
            Sub_080066B8(menu->icons[i].tileNum, 0x40);
        }
    }
}

// 0x08078C38
const void *Sub_08078C38(u8 index)
{
    return gUnk_083743C0[index].tiles;
}

// 0x08078C50
const u16 *Sub_08078C50(u8 index)
{
    return gUnk_083743C0[index].palette;
}

// 0x08078C68
const struct AnimCmd *Sub_08078C68(u8 index)
{
    return gUnk_083743C0[index].anim;
}

// 0x08078C80
void Sub_08078C80(struct ModeMenu *menu)
{
    Gfx_SetDispReg(0x50, 0x1540);
    Gfx_SetDispReg(0x52, 0x60C);
}

// 0x08078C9C
void Sub_08078C9C(struct ModeMenu *menu)
{
    s32 i;
    struct SpriteObj *sprite;
    u16 tileNum = Sub_080065D0(0, 0x3FF, 0xC0);

    Sprite_QueueTileCopy(gUnk_08369A80, (void *)(Sprite_GetTileBase() + tileNum * 32), 0x1800);
    Sub_08018E94(gUnk_0836B280, Sub_080C38EC(6, 1), 0x20);
    for (i = 0; i < MODE_MENU_LOGO_COUNT; i++)
    {
        menu->logos[i].tileNum = tileNum;
        menu->logos[i].sprite = (struct SpriteObj *)Sprite_Alloc(gUnk_083743BA[i], 81, gUnk_083743BE[i]);
        sprite = menu->logos[i].sprite;
        sprite->centerX = -64;
        sprite->centerY = -64;
        sprite->oam.bits.shape = 0;
        sprite->oam.bits.size = 3;
        sprite->oam.bits.paletteNum = Sub_080C38EC(6, 0);
        sprite->oam.bits.priority = 1;
        sprite->oam.bits.affineMode = 3;
        sprite->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 26);
        sprite->oam.bits.objMode = 1;
        SpriteAffine_Start(sprite->oam.bits.matrixNum, 0, 0);
        sprite->hidden = 1;
        Sprite_SetTileNum((struct Sprite *)sprite, menu->logos[i].tileNum);
        SpriteAnim_Start(sprite, 0, 0);
    }
    for (i = 0; i < MODE_MENU_LOGO_COUNT; i++)
    {
        menu->logoGlows[i].tileNum = tileNum;
        menu->logoGlows[i].sprite = (struct SpriteObj *)Sprite_Alloc(gUnk_083743BA[i], 81, gUnk_083743BE[i] + 10);
        sprite = menu->logoGlows[i].sprite;
        sprite->centerX = -64;
        sprite->centerY = -64;
        sprite->oam.bits.shape = 0;
        sprite->oam.bits.size = 3;
        sprite->oam.bits.paletteNum = Sub_080C38EC(6, 0);
        sprite->oam.bits.priority = 0;
        sprite->oam.bits.affineMode = 3;
        sprite->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 26);
        sprite->oam.bits.objMode = 0;
        SpriteAffine_Start(sprite->oam.bits.matrixNum, 0, 0);
        sprite->hidden = 1;
        Sprite_SetTileNum((struct Sprite *)sprite, menu->logoGlows[i].tileNum);
        SpriteAnim_Start(sprite, 0, 0);
    }
    Sub_08078C80(menu);
}

// 0x08078EC8
void Sub_08078EC8(struct ModeMenu *menu)
{
    s32 i;

    if (menu->mode == MODE_MENU_ENTER_START)
    {
        if (menu->swapTimer > 3)
        {
            menu->swapTimer -= 3;
        }
        else
        {
            menu->swapTimer = 0;
            menu->logoSwapped = 1;
        }
    }
    for (i = 0; i < MODE_MENU_LOGO_COUNT; i++)
    {
        if (!menu->logoSwapped)
            menu->logos[i].sprite->hidden = 0;
        else
            menu->logos[i].sprite->hidden = 0;
        menu->logoGlows[i].sprite->hidden = 1;
        SpriteAnim_Update(menu->logos[i].sprite, gUnk_0836B3A0);
        SpriteAnim_Update(menu->logoGlows[i].sprite, gUnk_0836B3B0);
    }
    Sub_08078C80(menu);
}

// 0x08078F38
void Sub_08078F38(struct ModeMenu *menu)
{
    s32 i;

    for (i = 0; i < MODE_MENU_LOGO_COUNT; i++)
    {
        menu->logos[i].sprite->y = menu->offsetY - (s16)(menu->scaleY / 8 - 88);
        menu->logoGlows[i].sprite->y = menu->offsetY - (s16)(menu->scaleY / 8 - 88);
        if (menu->scaleX == 0x40)
        {
            SpriteAffine_Update(menu->logos[i].sprite->oam.bits.matrixNum, gUnk_0836B3B8);
            SpriteAffine_Update(menu->logoGlows[i].sprite->oam.bits.matrixNum, gUnk_0836B3B8);
        }
        else
        {
            menu->logoGlows[0].sprite->x = (s16)(menu->scaleX + gUnk_083743BA[0] - 46) - menu->scaleX / 4;
            menu->logoGlows[1].sprite->x = (s16)(gUnk_083743BA[1] - menu->scaleX + 55) + menu->scaleX / 8;
            SpriteAffine_Update(menu->logos[i].sprite->oam.bits.matrixNum, gUnk_0836B3E8);
            SpriteAffine_Update(menu->logoGlows[i].sprite->oam.bits.matrixNum, gUnk_0836B3E8);
        }
    }
    Sub_08078C80(menu);
}

// 0x08079034
void Sub_08079034(struct ModeMenu *menu)
{
    s32 i;

    Sub_080066B8(menu->logos[0].tileNum, 0xC0);
    for (i = 0; i < MODE_MENU_LOGO_COUNT; i++)
    {
        if (menu->logos[i].sprite != NULL)
            Sprite_Clear((struct Sprite *)menu->logos[i].sprite);
        if (menu->logoGlows[i].sprite != NULL)
            Sprite_Clear((struct Sprite *)menu->logoGlows[i].sprite);
    }
}

// 0x08079074
void Sub_08079074(struct ModeMenu *menu)
{
    struct SpriteObj *sprite;
    u8 priority = 0;

    menu->label.tileNum = Sub_080065D0(0, 0x3FF, 8);
    Sprite_QueueTileCopy(gUnk_0836B2A0, (void *)(Sprite_GetTileBase() + menu->label.tileNum * 32), 0x100);
    sprite = (struct SpriteObj *)Sprite_Alloc(202, 126, 0);
    menu->label.sprite = sprite;
    sprite->priority = priority;
    sprite->oam.bits.shape = 1;
    sprite->oam.bits.size = 2;
    sprite->oam.bits.paletteNum = Sub_080C38EC(7, 0);
    sprite->oam.bits.priority = 0;
    Sprite_SetTileNum((struct Sprite *)sprite, menu->label.tileNum);
    SpriteAnim_Start(sprite, 0, 0);
}

// 0x08079120
void Sub_08079120(struct ModeMenu *menu)
{
    if (menu->label.sprite != NULL)
    {
        Sprite_Clear((struct Sprite *)menu->label.sprite);
        Sub_080066B8(menu->label.tileNum, 8);
    }
}

// 0x08079144
void Sub_08079144(struct ModeMenu *menu)
{
    Gfx_SetDispReg(0, 0);
    Gfx_InitBgSystem();
    Bg_InitFromTemplates(1, gUnk_08374400, 3);
    Bg_ChangeX(0, 0, 0);
    Bg_ChangeY(0, 0, 0);
    Bg_ChangeX(1, 0, 0);
    Bg_ChangeY(1, 0x400, 0);
    Bg_ChangeX(2, 0, 0);
    Bg_ChangeY(2, 0, 0);
    Bg_ChangeX(3, 0, 0);
    Bg_ChangeY(3, 0, 0);
    Bg_SetAffineParams(2, 0x7800, 0x5000, 120, 80, menu->scaleX << 2, menu->scaleY << 2, 0);
    Window_Init(gUnk_083743F0);
    Text_DeactivateAllPrinters();
    Gfx_SetDispReg(0, 0x1040);
    Bg_SetTilemapBuffer(0, menu->tilemap0);
    Bg_SetTilemapBuffer(1, menu->tilemap1);
    Bg_SetTilemapBuffer(2, menu->tilemap2);
}

// 0x08079228
void Sub_08079228(struct ModeMenu *menu)
{
    Gfx_SetDispReg(0x50, 0);
    Gfx_SetDispReg(0x52, 0);
    Bg_UnsetTilemapBuffer(0);
    Bg_UnsetTilemapBuffer(1);
    Bg_UnsetTilemapBuffer(2);
    Window_FreeAll();
}

// 0x08079254
bool32 Sub_08079254(struct ModeMenu *menu)
{
    switch (menu->step)
    {
    case 0:
        Sub_08018E94(gUnk_08364E48, 0, 0xA0);
        break;
    case 1:
        Sub_080C38A4(2, 15);
        break;
    case 2:
        break;
    case 3:
        Sub_08048714(0, gUnk_08364F08, 0, 0, 0);
        break;
    case 4:
        Sub_08078020(0);
        break;
    case 5:
        Sub_08048714(2, gUnk_08365BA0, 0, 0, 0);
        break;
    case 6:
        Sub_08078C9C(menu);
        break;
    case 7:
        Sub_08078AE4(menu);
        break;
    case 8:
        Sub_0807BC68(menu->cursor, 16, 124, 7);
        break;
    case 9:
        Sub_08079074(menu);
        break;
    case 10:
        menu->button = Sub_0807C898(0, 184, 123, 5);
        break;
    case 11:
        Sub_0807BF18(0, 0, 124, 100, 124, 7);
        Sub_0807C0E4(menu->cursor, menu->minCursor, MODE_MENU_ENTRY_4);
        break;
    case 12:
        switch (menu->mode)
        {
        case MODE_MENU_ENTER_TITLE:
        default:
            Sub_0807C2CC(gUnk_08374420[MODE_MENU_ENTRY_PLAY].x, gUnk_08374420[MODE_MENU_ENTRY_PLAY].y, 8);
            break;
        case MODE_MENU_ENTER_BACK:
            Sub_08079418(menu);
            Sub_0807C2CC(gUnk_0837440C[0].x, gUnk_0837440C[0].y, 8);
            break;
        case MODE_MENU_ENTER_START:
            Sub_08079418(menu);
            Sub_0807945C(menu);
            Sub_0807C2CC(gUnk_0837440C[0].x, gUnk_0837440C[0].y, 8);
            Sub_0805DA10(9);
            break;
        }
        break;
    default:
        if (Sub_080486FC() == TRUE)
            return FALSE;
        Sub_08079648(menu);
        return TRUE;
    }
    menu->step++;
    return FALSE;
}

// 0x080793C8
void Sub_080793C8(struct ModeMenu *menu, u32 state)
{
    menu->state = state;
    menu->step = 0;
}

// 0x080793D0
void Sub_080793D0(struct ModeMenu *menu)
{
    s8 speed = 0;

    Window_FillPixels(0, 0xFF);
    Sub_0802C860(0, 2, 16, 0, gUnk_083743B4, speed, gUnk_08364E34[menu->cursor]);
    Window_CopyToVram(0, WINDOW_COPY_TILES);
}

// 0x08079418
void Sub_08079418(struct ModeMenu *menu)
{
    s32 i;
    s32 x = 0;

    for (i = 0; i < MODE_MENU_ICON_COUNT; i++)
        menu->icons[i].sprite->x = gUnk_083744F4[i][ICON_X_CLOSED];
    menu->bgSpeed = 20;
    for (i = 0; i < menu->bgSpeed + 1; i++)
        x += i;
    Bg_ChangeX(1, x << 8, 0);
}

// 0x0807945C
void Sub_0807945C(struct ModeMenu *menu)
{
    s32 i;

    for (i = 0; i < MODE_MENU_ICON_COUNT; i++)
        menu->icons[i].sprite->hidden = 1;
    menu->label.sprite->hidden = 1;
    Sub_0807C43C(1);
    Sub_0807BF00(1);
    Sub_0807C274(1);
    Sub_0807C0E4(menu->cursor, menu->minCursor, MODE_MENU_ENTRY_4);
    Sub_0807CA9C(menu->button, 1);
}

// 0x080794A8
s32 Sub_080794A8(struct ModeMenu *menu)
{
    s32 i;

    if (menu->icons[0].sprite->x > gUnk_083744F4[0][ICON_X_CLOSED])
        menu->icons[0].sprite->x -= menu->step;
    for (i = 1; i < MODE_MENU_ICON_COUNT; i++)
    {
        if (menu->icons[i].sprite->x < gUnk_083744F4[i][ICON_X_CLOSED])
            menu->icons[i].sprite->x += menu->step;
    }
    Bg_ChangeX(1, menu->bgSpeed << 8, 1);
    menu->bgSpeed = menu->bgSpeed < 20 ? menu->bgSpeed + 1 : 20;
    if (!Sub_0807C3DC() && menu->step == 0)
        Sub_0807C458(gUnk_08374420[menu->cursor], gUnk_0837440C[menu->cursor]);
    menu->step++;
    if (menu->step <= 24)
    {
        if (menu->step == 15)
            return 1;
        return 0;
    }
    return 2;
}

// 0x0807956C
s32 Sub_0807956C(struct ModeMenu *menu)
{
    s32 i;

    if (menu->icons[0].sprite->x < gUnk_083744F4[0][ICON_X_OPEN])
        menu->icons[0].sprite->x += menu->step;
    else
        menu->icons[0].sprite->x = gUnk_083744F4[0][ICON_X_OPEN];
    for (i = 1; i < MODE_MENU_ICON_COUNT; i++)
    {
        if (menu->icons[i].sprite->x > gUnk_083744F4[i][ICON_X_OPEN])
            menu->icons[i].sprite->x -= menu->step;
        else
            menu->icons[i].sprite->x = gUnk_083744F4[i][ICON_X_OPEN];
    }
    Bg_ChangeX(1, menu->bgSpeed << 8, 2);
    menu->bgSpeed = menu->bgSpeed > 0 ? menu->bgSpeed - 1 : 0;
    if (!Sub_0807C3DC() && menu->step == 0)
        Sub_0807C464(gUnk_0837440C[menu->cursor], gUnk_08374420[menu->cursor], 30);
    menu->step++;
    if (menu->step <= 24)
    {
        if (menu->step == 15)
            return 1;
        return 0;
    }
    return 2;
}

// 0x08079648
void Sub_08079648(struct ModeMenu *menu)
{
    u16 palette[32];
    s32 i;
    u16 selected;

    CpuSet(Sub_08078004(), palette, 16);
    if (menu->cursor != MODE_MENU_ENTRY_PLAY)
        Sub_08019F64(palette, 16, 0x9C, 0x9C, 0x9C);
    Sub_08018E94(palette, Sub_080C38D4(2, 0), 0x20);
    selected = menu->cursor > MODE_MENU_ENTRY_PLAY ? menu->cursor - 1 : menu->cursor;
    for (i = 0; i < MODE_MENU_ICON_COUNT; i++)
    {
        CpuSet(gUnk_083743C0[i].palette, palette, 16);
        if (i != selected || menu->cursor == MODE_MENU_ENTRY_PLAY)
            Sub_08019F64(palette, 16, 0x9C, 0x9C, 0x9C);
        Sub_08018E94(palette, Sub_080C38EC(i + 12, 1), 0x20);
    }
}

// 0x080796F0
void Sub_080796F0(void)
{
    DebugMap_Set(Sub_0807B02C());
}

// 0x08079704
void Sub_08079704(void)
{
    Game_StartMap(Sub_0807B02C());
}

// 0x08079718
void Sub_08079718(u8 mode)
{
    struct ModeMenu *menu = AllocZeroed(sizeof(struct ModeMenu));
    struct GameState *gs = GameState_Get();
    s32 i;

    Sub_08029BA8();
    Sub_0800B450(gs, 0);
    GameState_ResetRun(gs);
    Sub_0802A180();
    gs->running = 0;
    menu->state = MODE_MENU_STATE_INIT;
    menu->step = 0;
    menu->mode = mode;
    menu->swapTimer = 16;
    menu->logoSwapped = 0;
    menu->zoomTimer = 0;
    menu->scaleX = 0x40;
    menu->scaleY = 0x40;
    Gfx_SetDispReg(0x50, 0);
    Gfx_SetDispReg(0x52, 0);
    Sprite_InitAffinePool(0);
    Sub_0800686C();
    for (i = 0; i <= 30; i++)
        Sprite_ResetMatrix(i);
    if (Sub_0800B490(gs, 2) == TRUE)
        menu->minCursor = MODE_MENU_ENTRY_0;
    else
        menu->minCursor = MODE_MENU_ENTRY_PLAY;
    switch (menu->mode)
    {
    case MODE_MENU_ENTER_START:
        break;
    case MODE_MENU_ENTER_BACK:
        if (!Sub_08029FC4() || gs->unk22 != MODE_MENU_SONG)
            Sub_080762F8(gs, MODE_MENU_SONG);
        menu->cursor = gUnk_02036104;
        break;
    case MODE_MENU_ENTER_TITLE:
        Sub_0800BE9C(gs);
        // fallthrough
    default:
        if (gs->unk22 != MODE_MENU_SONG)
            Sub_080762F8(gs, MODE_MENU_SONG);
        menu->cursor = MODE_MENU_ENTRY_PLAY;
        break;
    }
    menu->task = Task_Create((TaskFunc)Sub_0807811C, menu, 50);
}
