#include "engine_a1ee8.h"

#define SOUND_BOX_OPEN      0x125
#define SOUND_BOX_CLOSE     0x126

#define BOX_BG              0
#define BOX_TILE_FILL       0x45

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_08029B20(u16 song);
extern void Sub_08029E54(u16 song);
extern void Sub_0802A180(void);
extern void Sub_0807C6CC(u8 id);
extern void Sub_080A0BF8(struct Task *task, void *arg);
extern s32 Sub_080A184C(struct GameMenu *menu);              // Number of entries
extern void Sub_080A1B54(struct GameMenu *menu);
extern u16 Sub_080C38D4(u8 slot, u8 isOffset);

// 0x080A1EE8
bool32 Sub_080A1EE8(struct GameMenu *menu)
{
    u16 palette = Sub_080C38D4(3, 1);

    switch (menu->boxStep)
    {
    case 0:
        Sub_08029E54(SOUND_BOX_OPEN);
        Bg_FillTilemapRect(BOX_BG, BOX_TILE_FILL, 14, 10, 6, 2, palette);
        break;
    case 1:
        Bg_FillTilemapRect(BOX_BG, BOX_TILE_FILL, 13, 10, 11, 2, palette);
        break;
    case 2:
        Bg_FillTilemapRect(BOX_BG, BOX_TILE_FILL, 12, 9, 16, 4, palette);
        Sub_080A1B54(menu);
        Window_CopyToVram(menu->boxWindowId, WINDOW_COPY_BOTH);
        Window_PutTilemap(menu->boxWindowId);
        break;
    case 3:
        Bg_FillTilemapRect(BOX_BG, 0x46, 11, 8, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x47, 12, 8, 17, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x48, 29, 8, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x49, 11, 9, 1, 5, palette);
        Bg_FillTilemapRect(BOX_BG, 0x69, 29, 9, 1, 5, palette);
        Bg_FillTilemapRect(BOX_BG, 0x66, 11, 13, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x67, 12, 13, 17, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x68, 29, 13, 1, 1, palette);
        break;
    default:
        menu->boxStep = 0;
        return TRUE;
    }
    menu->boxStep++;
    Bg_CopyTilemapBufferToVram(BOX_BG);
    return FALSE;
}

// 0x080A204C
bool32 Sub_080A204C(struct GameMenu *menu)
{
    u16 palette = Sub_080C38D4(3, 1);

    switch (menu->boxStep)
    {
    case 0:
        Sub_08029E54(SOUND_BOX_CLOSE);
        Sub_0807C6CC(1);
        Window_ClearTilemap(menu->boxWindowId);
        Window_CopyToVram(menu->boxWindowId, WINDOW_COPY_BOTH);
        Window_Remove(menu->boxWindowId);
        menu->boxWindowId = WINDOW_NONE;
        Bg_FillTilemapRect(BOX_BG, BOX_TILE_FILL, 12, 9, 17, 4, palette);
        break;
    case 1:
        Bg_FillTilemapRect(BOX_BG, 0, 11, 8, 19, 6, palette);
        Bg_FillTilemapRect(BOX_BG, BOX_TILE_FILL, 13, 10, 15, 2, palette);
        Bg_FillTilemapRect(BOX_BG, 0x46, 12, 9, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x49, 12, 10, 1, 2, palette);
        Bg_FillTilemapRect(BOX_BG, 0x66, 12, 12, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x48, 28, 9, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x69, 28, 10, 1, 2, palette);
        Bg_FillTilemapRect(BOX_BG, 0x68, 28, 12, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x47, 13, 9, 15, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x67, 13, 12, 15, 1, palette);
        break;
    case 2:
        Bg_FillTilemapRect(BOX_BG, 0, 11, 8, 19, 6, palette);
        Bg_FillTilemapRect(BOX_BG, BOX_TILE_FILL, 15, 10, 11, 2, palette);
        Bg_FillTilemapRect(BOX_BG, 0x46, 14, 9, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x49, 14, 10, 1, 2, palette);
        Bg_FillTilemapRect(BOX_BG, 0x66, 14, 12, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x48, 26, 9, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x69, 26, 10, 1, 2, palette);
        Bg_FillTilemapRect(BOX_BG, 0x68, 26, 12, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x47, 15, 9, 11, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x67, 15, 12, 11, 1, palette);
        break;
    case 3:
        Bg_FillTilemapRect(BOX_BG, 0, 11, 8, 19, 6, palette);
        break;
    default:
        menu->boxStep = 0;
        return TRUE;
    }
    menu->boxStep++;
    Bg_CopyTilemapBufferToVram(BOX_BG);
    return FALSE;
}

// 0x080A2288
void Sub_080A2288(struct GameState *gs, u8 kind)
{
    struct GameMenu *menu;
    s32 i;

    menu = AllocZeroed(sizeof(*menu));
    Dma0_Disable();
    Sub_0802A180();
    menu->gs = gs;
    menu->unk08 = 0;
    menu->unk09 = 0;
    menu->openedAs = kind;
    menu->kind = kind;
    menu->unk10 = 0;
    menu->unk13 = 0;
    if (kind == 2)
        menu->kind = 0;
    if (menu->kind == 3)
        menu->kind = 1;
    if (gUnk_02039186 == 0)
        gUnk_02039186 = menu->gs->unk22;
    Sub_08029B20(0x15E);
    menu->entryCount = Sub_080A184C(menu);
    for (i = 0; i < GAME_MENU_ENTRY_COUNT; i++)
        menu->entries[i] = i;
    switch (Sub_080A184C(menu))
    {
    case 3:
        menu->entries[2] = 4;
        break;
    case 4:
        if (menu->kind == 0)
            menu->entries[2] = 3;
        menu->entries[3] = 4;
        break;
    case 5:
        break;
    }
    Gfx_ClearDispRegBits(0x50, 0xC0);
    menu->task = Task_Create(Sub_080A0BF8, menu, 0x1801);
}

// 0x080A2340
void Sub_080A2340(struct GameState *gs)
{
    Game_OpenMenu(gs, 3);
}

// 0x080A234C
void Sub_080A234C(void)
{
    gUnk_02039184 = 0;
}

// 0x080A2358
u8 Sub_080A2358(void)
{
    return gUnk_02039184;
}

// 0x080A2364
void Sub_080A2364(void)
{
    gUnk_02039188 = 0;
}
