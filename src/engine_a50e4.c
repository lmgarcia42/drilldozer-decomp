#include "engine_a2370.h"

#define SONG_FILE_MENU          0x14D
#define ICON_TILE_COUNT         2

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_08029E34(u16 song);

// 0x080A50E4
void Sub_080A50E4(struct FileMenu *menu)
{
    s32 i;
    s32 j;
    struct DrillIcon *icon;

    Sub_080066B8(menu->icons[0][1].tileNum, ICON_TILE_COUNT);
    for (i = 0; i < FILE_COUNT; i++)
    {
        for (j = 0; j < FILE_ICON_COUNT; j++)
        {
            icon = &menu->icons[i][j];
            if (j == 0)
                Sub_0805D10C(icon);
            else if (icon->sprite != NULL)
                Sprite_Clear((struct Sprite *)icon->sprite);
        }
    }
}

// 0x080A512C
void Sub_080A512C(void)
{
    struct FileMenu *menu;
    s32 fileCount = 0;
    s32 i;

    menu = AllocZeroed(sizeof(*menu));
    menu->gs = GameState_Get();
    menu->state = FILE_MENU_INIT;
    menu->step = 0;
    menu->slide = 0;
    menu->mode = FILE_MODE_NORMAL;
    menu->cursor = 0;
    menu->lastCursor = 0;
    menu->stereo = 0;
    GameState_ClearMapArea(menu->gs);
    menu->lastEntry = FILE_MENU_ENTRY_RUMBLE;
    menu->hasSave = TRUE;
    if (!Sub_0802C0B4())
        menu->hasSave = FALSE;
    if (menu->hasSave == TRUE)
    {
        if (!Sub_0802C010())
            menu->hasSave = FALSE;
        for (i = 0; i < FILE_COUNT; i++)
        {
            if (Sub_0802C0E8(i) == 1)
                fileCount++;
        }
        if (fileCount == 0)
            Sub_0802C780();
        menu->cursor = Sub_0802C84C();
        menu->lastCursor = Sub_0802C84C();
        menu->stereo = Sub_0802C7E8();
        menu->rumble = Sub_0802C7FC();
        if (menu->cursor >= FILE_COUNT || menu->lastCursor >= FILE_COUNT)
        {
            menu->cursor = 0;
            menu->lastCursor = 0;
        }
        if (menu->stereo > 1)
            menu->stereo = 0;
        if (menu->rumble > 1)
            menu->rumble = 0;
    }
    for (i = 0; i < FILE_COUNT; i++)
    {
        menu->windowIds[i] = WINDOW_NONE;
        if (menu->hasSave)
        {
            if (Sub_0802C0E8(i) == 1)
                menu->files[i].exists = TRUE;
            menu->files[i].isMarked = Sub_0802C730(i);
            menu->files[i].iconCount = Sub_0802C648(i);
            menu->files[i].map = Sub_0802C678(i);
            menu->files[i].chapter = Sub_0802C6E4(i);
            menu->files[i].isCleared = Sub_0802C6A8(i);
        }
    }
    if (!Sub_0802C810())
    {
        menu->files[0].isCleared = FALSE;
        menu->files[1].isCleared = FALSE;
        menu->files[2].isCleared = FALSE;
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
    if (gUnk_02039188)
    {
        menu->stereo = gUnk_02039189;
        menu->rumble = gUnk_0203918A;
        if (menu->stereo > 1)
            menu->stereo = 0;
        if (menu->rumble > 1)
            menu->rumble = 0;
        gUnk_02039188 = 0;
    }
    GameState_SetStereoMode(menu->gs, menu->stereo);
    GameState_SetUnk0D(menu->gs, menu->rumble);
    Sub_08029E34(SONG_FILE_MENU);
    menu->task = Task_Create((TaskFunc)Sub_080A2370, menu, 0x1801);
}
