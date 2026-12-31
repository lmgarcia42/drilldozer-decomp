#include "engine_a2370.h"
#include "rumble_mgr.h"
#include "game_init.h"
#include "title_screen.h"

#define START_BUTTON            0x0008
#define DPAD_RIGHT              0x0010
#define DPAD_LEFT               0x0020
#define DPAD_UP                 0x0040
#define DPAD_DOWN               0x0080

#define SOUND_BOX_OPEN          0x125
#define SOUND_CANCEL            0x126
#define SOUND_CURSOR            0x128
#define SOUND_SAVED             0x12D
#define SOUND_CONFIRM           0x134

#define BLINK_TIME              12

// Pixels per frame
#define FILE_SLIDE_RIGHT        4
#define FILE_SLIDE_LEFT         10

#define COLOR_BLACK             0x0000
#define COLOR_WHITE             0xFFFF

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08018EDC(s32 color, u16 offset, u32 size);
extern void Sub_08019078(void);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_08019B44(void);
extern void Sub_08019B54(s32 arg);
extern u8 Sub_08019B88(void);
extern void Sub_08029C5C(u8 speed);
extern void Sub_08029D68(u8 speed);
extern void Sub_08079718(u8 mode);
extern void Sub_080C38A4(u8 bgSlot, u8 count);
extern u16 Sub_080C38D4(u8 slot, u8 isOffset);

// 0x080A2370
void Sub_080A2370(struct Task *task, struct FileMenu *menu)
{
    if (!gUnk_083FB694[menu->state](task, menu))
        return;

    if (!menu->isLeaving)
    {
        if (menu->blinkTimer == BLINK_TIME)
        {
            Sub_08018E94(gUnk_083F4DD4, 0x10, 0x20);
        }
        else if (menu->blinkTimer == BLINK_TIME * 2)
        {
            menu->blinkTimer = 0;
            Sub_08018E94(gUnk_083F4D34, 0x10, 0x20);
        }
        menu->blinkTimer++;
    }
    Sub_0807CA50(menu->confirmButton);
    Sub_0807CA50(menu->cancelButton);
    Sprite_BuildOam();
    Sub_08019B44();
    RumbleMgr_Update((struct RumblePlayerRef *)menu->gs, 1);
}

// 0x080A23EC
bool32 Sub_080A23EC(struct Task *task, struct FileMenu *menu)
{
    Dma_RequestFill(0, (void *)VRAM, 0x8000, 1);
    Dma_RequestFill(0, (void *)(VRAM + 0x8000), 0x8000, 1);
    Sub_08018EDC(0, 0, 0x400);
    Gfx_SetDispReg(0, 0);
    Gfx_InitBgSystem();
    Sub_08019078();
    Sprite_InitSystem(0);
    Bg_InitFromTemplates(0, gUnk_083FB684, 4);
    Bg_ChangeX(0, 0, 0);
    Bg_ChangeY(0, 0, 0);
    Bg_ChangeX(1, 0, 0);
    Bg_ChangeY(1, 0, 0);
    Bg_ChangeX(2, 0, 0);
    Bg_ChangeY(2, 0, 0);
    Bg_ChangeX(3, 0, 0);
    Bg_ChangeY(3, 0, 0);
    Window_Init(gUnk_083FB664);
    Text_DeactivateAllPrinters();
    Gfx_SetDispReg(0, 0x1040);
    Irq_EnableFlags(0x2005);
    Bg_SetTilemapBuffer(1, menu->tilemap1);
    Bg_SetTilemapBuffer(2, menu->tilemap2);
    Bg_SetTilemapBuffer(3, menu->tilemap3);
    Bg_SetTilemapBuffer(0, menu->tilemap0);
    Sub_08019B54(1);
    Sub_080A330C(menu, FILE_MENU_LOAD);
    return FALSE;
}

// 0x080A2500
bool32 Sub_080A2500(struct Task *task, struct FileMenu *menu)
{
    if (Sub_080A3330(menu) == TRUE)
    {
        Sub_080A330C(menu, FILE_MENU_SHOW);
        return TRUE;
    }
    return FALSE;
}

// 0x080A2524
bool32 Sub_080A2524(struct Task *task, struct FileMenu *menu)
{
    Bg_FillTilemapRectRaw(3, 0, 0, 0, 30, 20);
    Bg_FillTilemapRectRaw(1, 0, 0, 0, 30, 20);
    Bg_FillTilemapRectRaw(2, 0, 0, 0, 30, 20);
    Bg_FillTilemapRectRaw(0, 0, 0, 0, 30, 20);
    Bg_CopyToTilemapBuffer(3, gUnk_083F58B0, 0, 0);
    Sub_080A381C(menu);
    Sub_080A372C(menu);
    Sub_080A3FF4(menu);
    Bg_CopyTilemapBufferToVram(1);
    Bg_CopyTilemapBufferToVram(2);
    Bg_CopyTilemapBufferToVram(3);
    Bg_CopyTilemapBufferToVram(0);
    Bg_ShowAndSync(1);
    Bg_ShowAndSync(2);
    Bg_ShowAndSync(3);
    Bg_ShowAndSync(0);
    Sub_08019084(-1, -4, 16, 0, COLOR_WHITE);
    Sub_08019B54(0);
    Sub_080A330C(menu, FILE_MENU_SELECT);
    return TRUE;
}

// 0x080A25F0
bool32 Sub_080A25F0(struct Task *task, struct FileMenu *menu)
{
    s32 i;

    if (Sub_08019B88())
        return TRUE;

    switch (menu->step)
    {
    case 0:
        menu->isLeaving = TRUE;
        if (menu->files[menu->cursor].exists)
        {
            if (Sub_0802C690(menu->cursor) == 1)
                Sub_08019084(-1, -4, 0, 16, COLOR_BLACK);
            else
                Sub_08019084(-1, -4, 0, 16, COLOR_WHITE);
        }
        else
        {
            Sub_08019084(-1, -4, 0, 16, COLOR_BLACK);
        }
        menu->step++;
        break;
    case 1:
        for (i = 0; i < FILE_COUNT; i++)
            Window_Remove(menu->windowIds[i]);
        Window_FreeAll();
        Bg_UnsetTilemapBuffer(1);
        Bg_UnsetTilemapBuffer(2);
        Bg_UnsetTilemapBuffer(3);
        Bg_UnsetTilemapBuffer(0);
        Sub_0807C9BC(menu->confirmButton);
        Sub_0807C9BC(menu->cancelButton);
        Sub_080A4670(&menu->frame, &menu->frameEnd);
        Sub_080A47FC(&menu->hand);
        Sub_080A4BA0(menu);
        Sub_080A50E4(menu);
        Sub_080A4D54(menu);
        Sub_080A4F10(menu);
        if (menu->files[menu->cursor].exists)
        {
            if (Sub_0802C690(menu->cursor) == 1)
            {
                if (menu->startsNewGame)
                    Game_StartNew();
                else
                    Sub_08009BDC();
            }
            else
            {
                Sub_0802C04C();
                Sub_08079718(0);
            }
        }
        else
        {
            if (menu->files[menu->cursor].isCleared == TRUE)
                GameState_SetClearKey(menu->gs);
            Sub_08009BDC();
        }
        Free(menu);
        Task_Destroy(task);
        break;
    }
    return FALSE;
}

// 0x080A2760
bool32 Sub_080A2760(struct Task *task, struct FileMenu *menu)
{
    s32 i;

    if (Sub_08019B88())
        return TRUE;

    switch (menu->step)
    {
    case 0:
        menu->isLeaving = TRUE;
        Sub_08019084(-1, -4, 0, 16, COLOR_WHITE);
        menu->step++;
        break;
    case 1:
        for (i = 0; i < FILE_COUNT; i++)
            Window_Remove(menu->windowIds[i]);
        Window_FreeAll();
        Bg_UnsetTilemapBuffer(1);
        Bg_UnsetTilemapBuffer(2);
        Bg_UnsetTilemapBuffer(3);
        Bg_UnsetTilemapBuffer(0);
        Sub_0807C9BC(menu->confirmButton);
        Sub_0807C9BC(menu->cancelButton);
        Sub_080A4670(&menu->frame, &menu->frameEnd);
        Sub_080A47FC(&menu->hand);
        Sub_080A4BA0(menu);
        Sub_080A50E4(menu);
        gUnk_02039188 = 1;
        gUnk_02039189 = menu->stereo;
        gUnk_0203918A = menu->rumble;
        GameState_SetStereoMode(menu->gs, menu->stereo);
        GameState_SetUnk0D(menu->gs, menu->rumble);
        Free(menu);
        Task_Destroy(task);
        Sub_080324A4();
        break;
    }
    return FALSE;
}

// 0x080A2870
bool32 Sub_080A2870(struct Task *task, struct FileMenu *menu)
{
    u8 oldCursor = menu->cursor;
    struct KeyState *keys = Input_GetKeyState();

    if (Sub_08019B88())
        return TRUE;

    switch (menu->step)
    {
    case 0:
        menu->cursor = menu->lastCursor;
        Sub_080A381C(menu);
        Sub_080A372C(menu);
        menu->step++;
        break;
    case 1:
        if (keys->pressed & DPAD_DOWN)
        {
            if (menu->cursor < menu->lastEntry)
            {
                menu->cursor++;
                Sub_08029E54(SOUND_CURSOR);
            }
            if (menu->cursor == FILE_MENU_ENTRY_ACTION && !menu->anyFile)
                menu->cursor = FILE_MENU_ENTRY_SOUND;
        }
        else if (keys->pressed & DPAD_UP)
        {
            if (menu->cursor != 0)
            {
                menu->cursor--;
                if (menu->cursor == FILE_MENU_ENTRY_ACTION && !menu->anyFile)
                    menu->cursor = FILE_COUNT - 1;
                Sub_08029E54(SOUND_CURSOR);
            }
        }
        else if (keys->pressed & DPAD_LEFT)
        {
            switch (menu->cursor)
            {
            case FILE_MENU_ENTRY_ACTION:
                menu->action ^= 1;
                break;
            case FILE_MENU_ENTRY_SOUND:
                menu->stereo ^= 1;
                GameState_SetStereoMode(menu->gs, menu->stereo);
                break;
            case FILE_MENU_ENTRY_RUMBLE:
                menu->rumble ^= 1;
                GameState_SetUnk0D(menu->gs, menu->rumble);
                break;
            default:
                return TRUE;
            }
            Sub_08029E54(SOUND_CURSOR);
            break;
        }
        else if (keys->pressed & DPAD_RIGHT)
        {
            switch (menu->cursor)
            {
            case FILE_MENU_ENTRY_ACTION:
                menu->action ^= 1;
                break;
            case FILE_MENU_ENTRY_SOUND:
                menu->stereo ^= 1;
                GameState_SetStereoMode(menu->gs, menu->stereo);
                break;
            case FILE_MENU_ENTRY_RUMBLE:
                menu->rumble ^= 1;
                GameState_SetUnk0D(menu->gs, menu->rumble);
                break;
            default:
                return TRUE;
            }
            Sub_08029E54(SOUND_CURSOR);
            break;
        }
        else if (keys->pressed & A_BUTTON)
        {
            Sub_0807CA28(0);
            menu->lastCursor = menu->cursor;
            switch (menu->cursor)
            {
            case 0:
            case 1:
            case 2:
                Sub_080A330C(menu, FILE_MENU_SLIDE_OUT);
                GameState_SetUnk0E(menu->gs, menu->cursor);
                Sub_08029E54(SOUND_CONFIRM);
                break;
            case FILE_MENU_ENTRY_ACTION:
                if (menu->action == 0)
                    Sub_080A330C(menu, FILE_MENU_COPY);
                else
                    Sub_080A330C(menu, FILE_MENU_ERASE);
                Sub_08029E54(SOUND_CONFIRM);
                break;
            }
            break;
        }
        else if (keys->pressed & B_BUTTON)
        {
            Sub_080A330C(menu, FILE_MENU_BACK);
            Sub_08029E54(SOUND_CANCEL);
        }
        else
        {
            // Turns a new file into one with the game cleared, or back
            if (keys->held & L_BUTTON)
            {
                if (keys->held & R_BUTTON)
                {
                    if ((keys->held & START_BUTTON) && Sub_0802C810() == TRUE
                     && !menu->files[menu->cursor].exists && !menu->secretPressed && menu->cursor < FILE_COUNT)
                    {
                        menu->secretPressed = TRUE;
                        menu->files[menu->cursor].isCleared ^= 1;
                        Sub_080A381C(menu);
                        Sub_08029E54(SOUND_CONFIRM);
                    }
                }
            }
            if (keys->held == 0)
                menu->secretPressed = FALSE;
            break;
        }
        // fallthrough
    case 2:
        Sub_080A381C(menu);
        Sub_080A372C(menu);
        break;
    }
    Sub_080A4D00(menu);
    Sub_080A4580(&menu->frame, &menu->frameEnd, menu, menu->cursor, oldCursor, menu->mode);
    Sub_080A47AC(&menu->hand, menu->cursor, menu->mode);
    Sub_080A4914(menu, 8);
    return TRUE;
}

// 0x080A2AAC
bool32 Sub_080A2AAC(struct Task *task, struct FileMenu *menu)
{
    s32 i;

    if (Sub_08019B88())
        return TRUE;

    switch (menu->step)
    {
    case 0:
        Sub_080A381C(menu);
        Sub_080A372C(menu);
        menu->step++;
        break;
    case 1:
        Bg_ChangeX(1, (menu->slide - FILE_SLIDE_RIGHT) << 8, 0);
        menu->frame.sprite->x += FILE_SLIDE_RIGHT;
        Sub_080A3468(menu->frame.sprite);
        menu->frameEnd.sprite->x += FILE_SLIDE_RIGHT;
        Sub_080A3468(menu->frameEnd.sprite);
        menu->marks[menu->cursor].sprite->hidden = TRUE;
        for (i = 0; i < FILE_ICON_COUNT; i++)
        {
            menu->icons[menu->cursor][i].sprite->x += FILE_SLIDE_RIGHT;
            Sub_080A3468(menu->icons[menu->cursor][i].sprite);
        }
        menu->areas[menu->cursor].sprite->x += FILE_SLIDE_RIGHT;
        menu->step++;
        break;
    case 2:
        Bg_ChangeX(1, (menu->slide + FILE_SLIDE_LEFT) << 8, 0);
        menu->frame.sprite->x -= FILE_SLIDE_LEFT;
        Sub_080A3468(menu->frame.sprite);
        menu->frameEnd.sprite->x -= FILE_SLIDE_LEFT;
        Sub_080A3468(menu->frameEnd.sprite);
        for (i = 0; i < FILE_ICON_COUNT; i++)
        {
            menu->icons[menu->cursor][i].sprite->x -= FILE_SLIDE_LEFT;
            Sub_080A3468(menu->icons[menu->cursor][i].sprite);
        }
        menu->areas[menu->cursor].sprite->x -= FILE_SLIDE_LEFT;
        menu->slide += FILE_SLIDE_LEFT;
        if (menu->frameEnd.sprite->hidden)
            menu->step++;
        break;
    default:
        if (menu->files[menu->cursor].exists)
            menu->startsNewGame = TRUE;
        Sub_080A330C(menu, FILE_MENU_START_FILE);
        break;
    }
    return TRUE;
}

// 0x080A2C0C
bool32 Sub_080A2C0C(struct Task *task, struct FileMenu *menu)
{
    struct KeyState *keys = Input_GetKeyState();
    s32 i;

    if (Sub_08019B88())
        return TRUE;

    switch (menu->step)
    {
    case 0:
        menu->pickingTarget = FALSE;
        menu->sourceFile = 0;
        menu->targetFile = 0;
        for (i = 0; i < FILE_COUNT; i++)
        {
            if (menu->files[i].exists)
                break;
            menu->sourceFile++;
        }
        Bg_CopyToTilemapBuffer(0, gUnk_083F5FFC, 0, 0);
        Sub_080A3FF4(menu);
        Sub_080A4050(menu, 0);
        Bg_CopyTilemapBufferToVram(0);
        Sub_080A381C(menu);
        Sub_080A372C(menu);
        menu->step++;
        break;
    case 1:
        if (!menu->pickingTarget)
        {
            Sub_080A47AC(&menu->hand, menu->sourceFile, menu->mode);
            if (keys->pressed & DPAD_UP)
            {
                for (i = menu->sourceFile; i >= 0; i--)
                {
                    if (menu->files[i].exists && i != menu->sourceFile)
                    {
                        menu->sourceFile = i;
                        Sub_08029E54(SOUND_CURSOR);
                        break;
                    }
                }
            }
            else if (keys->pressed & DPAD_DOWN)
            {
                for (i = menu->sourceFile; i < FILE_COUNT; i++)
                {
                    if (menu->files[i].exists && i != menu->sourceFile)
                    {
                        menu->sourceFile = i;
                        Sub_08029E54(SOUND_CURSOR);
                        break;
                    }
                }
            }
            else if (keys->pressed & A_BUTTON)
            {
                Sub_0807CA28(0);
                Sub_08029E54(SOUND_CONFIRM);
                for (i = 0; i < FILE_COUNT; i++)
                {
                    if (i != menu->sourceFile)
                    {
                        menu->targetFile = i;
                        break;
                    }
                }
                Sub_080A4050(menu, 1);
                menu->pickingTarget = TRUE;
            }
            else if (keys->pressed & B_BUTTON)
            {
                Sub_08029E54(SOUND_CANCEL);
                menu->sourceFile = menu->lastCursor;
                Sub_080A330C(menu, FILE_MENU_SELECT);
                Sub_0807CA28(1);
                menu->pickingTarget = FALSE;
                Bg_FillTilemapRectRaw(0, 0, 0, 0, 30, 20);
                Sub_080A3FF4(menu);
                Bg_CopyTilemapBufferToVram(0);
            }
            else
            {
                break;
            }
        }
        else
        {
            Sub_080A47AC(&menu->hand, menu->targetFile, menu->mode);
            if (keys->pressed & DPAD_UP)
            {
                for (i = menu->targetFile; i >= 0; i--)
                {
                    if (i != menu->targetFile && i != menu->sourceFile)
                    {
                        menu->targetFile = i;
                        Sub_08029E54(SOUND_CURSOR);
                        break;
                    }
                }
            }
            else if (keys->pressed & DPAD_DOWN)
            {
                for (i = menu->targetFile; i < FILE_COUNT; i++)
                {
                    if (i != menu->targetFile && i != menu->sourceFile)
                    {
                        menu->targetFile = i;
                        Sub_08029E54(SOUND_CURSOR);
                        break;
                    }
                }
            }
            else if (keys->pressed & A_BUTTON)
            {
                Sub_0807CA28(0);
                if (menu->files[menu->targetFile].exists)
                {
                    Sub_080A4050(menu, 2);
                    menu->step = 3;
                }
                else
                {
                    Sub_08029E54(SOUND_CONFIRM);
                    menu->step = 6;
                }
            }
            else if (keys->pressed & B_BUTTON)
            {
                Sub_0807CA28(1);
                menu->pickingTarget = FALSE;
                Sub_080A4050(menu, 0);
                Sub_08029E54(SOUND_CANCEL);
            }
            else
            {
                break;
            }
        }
        // fallthrough
    case 2:
        Sub_080A381C(menu);
        Sub_080A372C(menu);
        break;
    case 3:
        if (Sub_080A3480(menu))
        {
            menu->choice = 1;
            Sub_0807C584(0, 0xAE, 0x47, 4, 13, 0);
            Sub_0807C724(0, menu->choice);
            menu->step = 5;
        }
        break;
    case 5:
        if (keys->pressed & A_BUTTON)
        {
            menu->step = 4;
            if (menu->choice != 0)
                menu->nextStep = 1;
            else
                menu->nextStep = 6;
        }
        else if (keys->pressed & B_BUTTON)
        {
            menu->step = 4;
            menu->nextStep = 1;
        }
        else
        {
            if (keys->pressed & DPAD_UP)
            {
                Sub_08029E54(SOUND_CURSOR);
                menu->choice ^= 1;
            }
            else if (keys->pressed & DPAD_DOWN)
            {
                Sub_08029E54(SOUND_CURSOR);
                menu->choice ^= 1;
            }
            Sub_0807C724(0, menu->choice);
        }
        break;
    case 4:
        if (Sub_080A35D4(menu))
        {
            menu->step = menu->nextStep;
            if (menu->step == 1)
                Sub_080A4050(menu, 1);
        }
        break;
    case 6:
        Sub_080A47AC(&menu->hand, menu->targetFile, menu->mode);
        Sub_08029C5C(1);
        gUnk_03005710 = 30;
        menu->step = 7;
        break;
    case 7:
        if (--gUnk_03005710 == 0)
        {
            Sub_0802C2F4(menu->sourceFile, menu->targetFile);
            gUnk_03005710 = 15;
            menu->step = 8;
        }
        break;
    case 8:
        if (--gUnk_03005710 == 0)
        {
            Sub_08029D68(1);
            gUnk_03005710 = 25;
            Sub_08029E54(SOUND_SAVED);
            menu->step = 9;
        }
        break;
    case 9:
        if (--gUnk_03005710 == 0)
            menu->step = 10;
        break;
    case 10:
        menu->pickingTarget = FALSE;
        Sub_080A4300(menu);
        Bg_FillTilemapRectRaw(0, 0, 0, 0, 30, 20);
        Sub_080A3FF4(menu);
        Bg_CopyTilemapBufferToVram(0);
        Sub_080A381C(menu);
        Sub_080A372C(menu);
        Sub_080A330C(menu, FILE_MENU_SELECT);
        break;
    }
    Sub_080A4914(menu, 8);
    return TRUE;
}

// 0x080A2FF8
bool32 Sub_080A2FF8(struct Task *task, struct FileMenu *menu)
{
    struct KeyState *keys = Input_GetKeyState();
    s32 i;

    if (Sub_08019B88())
        return TRUE;

    switch (menu->step)
    {
    case 0:
        menu->sourceFile = 0;
        for (i = 0; i < FILE_COUNT; i++)
        {
            if (menu->files[i].exists)
                break;
            menu->sourceFile++;
        }
        Bg_CopyToTilemapBuffer(0, gUnk_083F5FFC, 0, 0);
        Sub_080A3FF4(menu);
        Sub_080A4050(menu, 3);
        Bg_CopyTilemapBufferToVram(0);
        Sub_080A381C(menu);
        Sub_080A372C(menu);
        menu->step++;
        break;
    case 1:
        Sub_080A47AC(&menu->hand, menu->sourceFile, menu->mode);
        if (keys->pressed & DPAD_UP)
        {
            for (i = menu->sourceFile; i >= 0; i--)
            {
                if (menu->files[i].exists && i != menu->sourceFile)
                {
                    menu->sourceFile = i;
                    Sub_08029E54(SOUND_CURSOR);
                    break;
                }
            }
        }
        else if (keys->pressed & DPAD_DOWN)
        {
            for (i = menu->sourceFile; i < FILE_COUNT; i++)
            {
                if (menu->files[i].exists && i != menu->sourceFile)
                {
                    menu->sourceFile = i;
                    Sub_08029E54(SOUND_CURSOR);
                    break;
                }
            }
        }
        else if (keys->pressed & A_BUTTON)
        {
            Sub_0807CA28(0);
            menu->step = 3;
            Sub_080A4050(menu, 4);
        }
        else if (keys->pressed & B_BUTTON)
        {
            Sub_08029E54(SOUND_CANCEL);
            menu->sourceFile = menu->lastCursor;
            Sub_080A330C(menu, FILE_MENU_SELECT);
            Sub_0807CA28(1);
            Bg_FillTilemapRectRaw(0, 0, 0, 0, 30, 20);
            Sub_080A3FF4(menu);
            Bg_CopyTilemapBufferToVram(0);
        }
        else
        {
            break;
        }
        // fallthrough
    case 2:
        Sub_080A381C(menu);
        Sub_080A372C(menu);
        break;
    case 3:
        if (Sub_080A3480(menu))
        {
            menu->choice = 1;
            Sub_0807C584(0, 0xAE, 0x47, 4, 13, 0);
            Sub_0807C724(0, menu->choice);
            menu->step = 4;
        }
        break;
    case 4:
        if (keys->pressed & A_BUTTON)
        {
            menu->step = 5;
            if (menu->choice != 0)
                menu->nextStep = 1;
            else
                menu->nextStep = 6;
        }
        else if (keys->pressed & B_BUTTON)
        {
            menu->step = 5;
            menu->nextStep = 1;
        }
        else if (keys->pressed & DPAD_UP)
        {
            menu->choice ^= 1;
            Sub_08029E54(SOUND_CURSOR);
        }
        else if (keys->pressed & DPAD_DOWN)
        {
            menu->choice ^= 1;
            Sub_08029E54(SOUND_CURSOR);
        }
        Sub_0807C724(0, menu->choice);
        break;
    case 5:
        if (Sub_080A35D4(menu))
        {
            menu->step = menu->nextStep;
            if (menu->step == 1)
                Sub_080A4050(menu, 3);
        }
        break;
    case 6:
        Sub_08029C5C(1);
        gUnk_03005710 = 30;
        menu->step = 7;
        break;
    case 7:
        if (--gUnk_03005710 == 0)
        {
            Sub_0802C33C(menu->sourceFile);
            gUnk_03005710 = 15;
            menu->step = 8;
        }
        break;
    case 8:
        if (--gUnk_03005710 == 0)
        {
            Sub_08029D68(1);
            gUnk_03005710 = 25;
            Sub_08029E54(SOUND_SAVED);
            menu->step = 9;
        }
        break;
    case 9:
        if (--gUnk_03005710 == 0)
            menu->step = 10;
        break;
    case 10:
        Bg_FillTilemapRectRaw(0, 0, 0, 0, 30, 20);
        Sub_080A4300(menu);
        Sub_080A3FF4(menu);
        Bg_CopyTilemapBufferToVram(0);
        Sub_080A381C(menu);
        Sub_080A372C(menu);
        Sub_080A330C(menu, FILE_MENU_SELECT);
        break;
    }
    Sub_080A4914(menu, 8);
    return TRUE;
}

// 0x080A330C
void Sub_080A330C(struct FileMenu *menu, u8 state)
{
    menu->state = state;
    menu->step = 0;
    switch (state)
    {
    case FILE_MENU_COPY:
        menu->mode = FILE_MODE_COPY;
        break;
    case FILE_MENU_ERASE:
        menu->mode = FILE_MODE_ERASE;
        break;
    default:
        menu->mode = FILE_MODE_NORMAL;
        break;
    }
}

// 0x080A3330
bool32 Sub_080A3330(struct FileMenu *menu)
{
    switch (menu->step)
    {
    case 0:
        Sub_080C38A4(4, 15);
        break;
    case 1:
        Sub_08018E94(gUnk_083F4D14, 0, 0xC0);
        Sub_080A372C(menu);
        break;
    case 2:
        break;
    case 3:
        Sub_08048714(3, gUnk_083F4DF4, 0, 0, 0);
        break;
    case 4:
        Sub_08048714(1, gUnk_083F53CC, 0, 0, 0);
        break;
    case 5:
        Sub_08048714(0, gUnk_083F570C, 0, 0, 0);
        break;
    default:
        if (Sub_080486FC())
            return FALSE;
        menu->confirmButton = Sub_0807C898(0, 0xBC, 0x86, 0);
        menu->cancelButton = Sub_0807C898(1, 0xAF, 0x90, 1);
        Sub_080A43E0(&menu->frame, &menu->frameEnd, -1, -28, 2);
        Sub_080A46AC(&menu->hand, 0, 0, 3);
        Sub_080A4580(&menu->frame, &menu->frameEnd, menu, menu->cursor, menu->cursor, menu->mode);
        Sub_080A47AC(&menu->hand, menu->cursor, menu->mode);
        Sub_080A4820(menu, 8);
        Sub_080A4914(menu, 8);
        Sub_080A4F40(menu, 6);
        Sub_080A4BDC(menu, 5);
        Sub_080A4D84(menu, 8);
        return TRUE;
    }
    menu->step++;
    return FALSE;
}

// 0x080A3468
void Sub_080A3468(struct SpriteObj *sprite)
{
    if (sprite->x + 32 < 0)
        sprite->hidden = TRUE;
}

// 0x080A3480
bool32 Sub_080A3480(struct FileMenu *menu)
{
    u16 palette = Sub_080C38D4(2, 1);
    s32 width;

    switch (menu->slide)
    {
    case 0:
        Sub_08029E54(SOUND_BOX_OPEN);
        Bg_FillTilemapRect(0, 0x06, 24, 10, 3, 2, palette);
        break;
    case 1:
        Bg_FillTilemapRect(0, 0x06, 23, 10, 5, 2, palette);
        break;
    case 2:
        Bg_FillTilemapRect(0, 0x06, 22, 9, 7, 4, palette);
        Sub_080A3F98(menu);
        break;
    case 3:
        width = 7;
        Bg_FillTilemapRect(0, 0x07, 21, 8, 1, 1, palette);
        Bg_FillTilemapRect(0, 0x08, 22, 8, width, 1, palette);
        Bg_FillTilemapRect(0, 0x09, 29, 8, 1, 1, palette);
        Bg_FillTilemapRect(0, 0x0A, 21, 9, 1, 5, palette);
        Bg_FillTilemapRect(0, 0x2A, 29, 9, 1, 5, palette);
        Bg_FillTilemapRect(0, 0x27, 21, 13, 1, 1, palette);
        Bg_FillTilemapRect(0, 0x28, 22, 13, width, 1, palette);
        Bg_FillTilemapRect(0, 0x29, 29, 13, 1, 1, palette);
        break;
    default:
        menu->slide = 0;
        return TRUE;
    }
    menu->slide++;
    Bg_CopyTilemapBufferToVram(0);
    return FALSE;
}

// 0x080A35D4
bool32 Sub_080A35D4(struct FileMenu *menu)
{
    u16 palette = Sub_080C38D4(2, 1);
    s32 size = 6;

    switch (menu->slide)
    {
    case 0:
        Sub_08029E54(SOUND_CANCEL);
        Sub_0807C6CC(0);
        Bg_FillTilemapRect(0, 0x06, 22, 9, size, 4, palette);
        break;
    case 1:
        Bg_FillTilemapRect(0, 0x00, 21, 8, 9, size, palette);
        Bg_FillTilemapRect(0, 0x06, 23, 10, 5, 2, palette);
        Bg_FillTilemapRect(0, 0x07, 22, 9, 1, 1, palette);
        Bg_FillTilemapRect(0, 0x0A, 22, 10, 1, 2, palette);
        Bg_FillTilemapRect(0, 0x27, 22, 12, 1, 1, palette);
        Bg_FillTilemapRect(0, 0x09, 28, 9, 1, 1, palette);
        Bg_FillTilemapRect(0, 0x2A, 28, 10, 1, 2, palette);
        Bg_FillTilemapRect(0, 0x29, 28, 12, 1, 1, palette);
        Bg_FillTilemapRect(0, 0x08, 23, 9, 5, 1, palette);
        Bg_FillTilemapRect(0, 0x28, 23, 12, 5, 1, palette);
        break;
    case 2:
        Bg_FillTilemapRect(0, 0x00, 21, 8, 9, size, palette);
        break;
    default:
        menu->slide = 0;
        return TRUE;
    }
    menu->slide++;
    Bg_CopyTilemapBufferToVram(0);
    return FALSE;
}

// 0x080A372C
void Sub_080A372C(struct FileMenu *menu)
{
    u8 cursor;
    s32 i;

    if (menu->mode != FILE_MODE_NORMAL)
        cursor = menu->sourceFile;
    else
        cursor = menu->cursor;

    if (menu->mode != FILE_MODE_COPY)
    {
        for (i = 0; i < FILE_COUNT; i++)
        {
            if (i == cursor)
                Sub_08018E94(gUnk_083F4D74, Sub_080C38D4(i + 3, 0), 0x20);
            else
                Sub_08018E94(gUnk_083F4D94, Sub_080C38D4(i + 3, 0), 0x20);
        }
    }
    else
    {
        for (i = 0; i < FILE_COUNT; i++)
        {
            if (i == cursor)
            {
                Sub_08018E94(gUnk_083F4D74, Sub_080C38D4(i + 3, 0), 0x20);
            }
            else if (i == menu->targetFile)
            {
                if (!menu->pickingTarget)
                    Sub_08018E94(gUnk_083F4D94, Sub_080C38D4(i + 3, 0), 0x20);
                else
                    Sub_08018E94(gUnk_083F4DB4, Sub_080C38D4(i + 3, 0), 0x20);
            }
            else
            {
                Sub_08018E94(gUnk_083F4D94, Sub_080C38D4(i + 3, 0), 0x20);
            }
        }
    }
}

// 0x080A381C
void Sub_080A381C(struct FileMenu *menu)
{
    Sub_080A40A0(menu);
    Sub_080A3844(menu);
    Sub_080A41EC(menu);
    Bg_CopyTilemapBufferToVram(1);
    Bg_CopyTilemapBufferToVram(2);
}
