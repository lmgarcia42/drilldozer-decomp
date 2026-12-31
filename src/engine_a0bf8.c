#include "engine_a0bf8.h"
#include "input.h"
#include "text.h"

#define A_BUTTON            0x0001
#define B_BUTTON            0x0002
#define START_BUTTON        0x0008
#define DPAD_UP             0x0040
#define DPAD_DOWN           0x0080

#define SOUND_CANT_SAVE     0x107
#define SOUND_BOX_OPEN      0x125
#define SOUND_CANCEL        0x126
#define SOUND_CURSOR        0x128
#define SOUND_SAVED         0x12D
#define SOUND_SELECT        0x134
#define MUSIC_MENU          0x15E

#define BG_WINDOWS          0
#define BG_FRAME            1
#define BG_TITLE            2
#define BG_BACK             3
#define SCREEN_WIDTH        30
#define SCREEN_HEIGHT       20

#define WINDOW_ENTRIES      0
#define WINDOW_MESSAGE      1
#define WINDOW_TITLE        2

#define CURSOR_ENTRIES      0
#define CURSOR_BOX          1

#define BOX_BG              0
#define BOX_TILE_FILL       0x45

#define ITEM_CONNECT        0x12
#define COLOR_WHITE         0xFFFF
#define ENTRY_HEIGHT        13

#define PRINT_MESSAGE(id)   Sub_0802C860(WINDOW_MESSAGE, 2, 2, 2, gUnk_083F4C6C[0], 0, gUnk_083F4BF8[id])

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_08011004(struct GameState *gs);
extern void Sub_08010CA4(struct GameState *gs);
extern void Sub_08017BB0(struct GameState *gs);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08018EDC(s32 color, u16 offset, u32 size);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);  // Start a palette fade
extern void Sub_08019B44(void);
extern void Sub_08019B54(s32 arg);
extern u8 Sub_08019B88(void);                                               // Is a fade running
extern void Sub_0801AE20(void);
extern void Sub_0801B680(void);
extern void Sub_0801B6D4(void);
extern void Sub_08029BB4(u16 song);
extern void Sub_08029C44(u8 speed);
extern void Sub_08029D50(u8 speed);
extern void Sub_08029DF4(u8 speed);
extern void Sub_08029E54(u16 song);
extern void Sub_0802A0A0(void);
extern void Sub_0802BD14(void);
extern bool32 Sub_0802BD28(void);
extern s32 Sub_0802BEEC(void);                                              // Save the game
extern void Sub_0802C860(u8 windowId, u8 fontId, u8 x, u8 y, const u8 *colors, s8 speed, const u8 *str);
extern bool32 Sub_080486FC(void);                                           // Is a decompression running
extern void *Sub_08048714(u8 bg, const void *src, u32 size, u16 offset, u8 isTilemap);
extern void Sub_0805D130(u8 bg);
extern void Sub_0805D15C(s32 bg);
extern bool32 Sub_08063B64(s16 x, s16 y, u16 palSlot);                      // Prompt arrow
extern void Sub_08063C80(u8 hidden);
extern void Sub_08063C9C(void);
extern void Sub_08063CE8(void);
extern void Sub_08073864(struct GameState *gs);
extern void Sub_080738AC(struct GameState *gs);
extern void Sub_08076400(void);
extern void Sub_08079718(u8 mode);
extern void Sub_0807CD3C(void *ctx);
extern void Sub_0807E4DC(void);
extern void Sub_0807E56C(void);
extern void Sub_080C38A4(u8 bgSlot, u8 count);
extern u16 Sub_080C38D4(u8 slot, u8 isOffset);
extern void Sub_080C8CB4(struct GameState *gs);
extern void Sub_080ED964(struct GameState *gs, s32 arg1);

// 0x080A0BF8
void Sub_080A0BF8(struct Task *task, void *arg)
{
    struct GameMenu *menu = arg;
    u8 kind = menu->kind;

    if (gUnk_083F4CF0[MENU_PHASE(menu)](task, menu) == TRUE)
    {
        Sub_0807CA50(MENU_BUTTON_A(menu));
        Sub_0807CA50(MENU_BUTTON_B(menu));
    }
    if (kind != 1)
    {
        Sprite_BuildOam();
        Sub_08019B44();
    }
}

// ---------------------------------------------------------------- Phases

// 0x080A0C3C
bool32 Sub_080A0C3C(struct Task *task, struct GameMenu *menu)
{
    Dma_RequestFill(0, (void *)0x06000000, 0x8000, 1);
    Dma_RequestFill(0, (void *)0x06008000, 0x8000, 1);
    Sub_08018EDC(0, 0, 0x400);
    Sub_08019B54(1);
    Gfx_SetDispReg(0, 0);
    Gfx_InitBgSystem();
    Bg_InitFromTemplates(0, gUnk_083F4CE0, ARRAY_COUNT(gUnk_083F4CE0));
    Bg_ChangeX(0, 0, 0);
    Bg_ChangeY(0, 0, 0);
    Bg_ChangeX(1, 0, 0);
    Bg_ChangeY(1, 0, 0);
    Bg_ChangeX(2, 0, 0);
    Bg_ChangeY(2, 0, 0);
    Bg_ChangeX(3, 0, 0);
    Bg_ChangeY(3, 0, 0);
    switch (Sub_080A184C(menu))
    {
    case 3:
        Window_Init(gUnk_083F4CA0);
        break;
    case 4:
        Window_Init(gUnk_083F4C80);
        break;
    case 5:
        Window_Init(gUnk_083F4CC0);
        break;
    }
    Text_DeactivateAllPrinters();
    Gfx_SetDispReg(0, 0x1040);
    Bg_SetTilemapBuffer(BG_TITLE, MENU_TILEMAP(menu, 0));
    Bg_SetTilemapBuffer(BG_BACK, MENU_TILEMAP(menu, 1));
    Bg_SetTilemapBuffer(BG_FRAME, MENU_TILEMAP(menu, 2));
    Bg_SetTilemapBuffer(BG_WINDOWS, MENU_TILEMAP(menu, 3));
    Sub_080A1878(menu, MENU_PHASE_LOAD);
    return FALSE;
}

// 0x080A0D70
bool32 Sub_080A0D70(struct Task *task, struct GameMenu *menu)
{
    if (Sub_080A1880(menu) == TRUE)
    {
        Sub_080A1878(menu, MENU_PHASE_DRAW);
        return TRUE;
    }
    return FALSE;
}

// 0x080A0D94
bool32 Sub_080A0D94(struct Task *task, struct GameMenu *menu)
{
    Bg_FillTilemapRectRaw(BG_TITLE, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    Bg_FillTilemapRectRaw(BG_BACK, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    Bg_FillTilemapRectRaw(BG_FRAME, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    Bg_FillTilemapRectRaw(BG_WINDOWS, 0, 0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    Bg_CopyToTilemapBuffer(BG_BACK, gUnk_083F3F20, 0, 0);
    switch (Sub_080A184C(menu))
    {
    case 3:
        Bg_CopyToTilemapBuffer(BG_FRAME, gUnk_083F424C, 0, 0);
        break;
    case 4:
        Bg_CopyToTilemapBuffer(BG_FRAME, gUnk_083F40E0, 0, 0);
        break;
    case 5:
        Bg_CopyToTilemapBuffer(BG_FRAME, gUnk_083F43B8, 0, 0);
        break;
    }
    Sub_0805D130(BG_TITLE);
    Sub_080A1990(menu);
    Sub_080A1A50(menu);
    Sub_080A1A04(menu);
    Window_CopyToVram(WINDOW_ENTRIES, WINDOW_COPY_TILES);
    Window_CopyToVram(WINDOW_TITLE, WINDOW_COPY_TILES);
    Window_CopyToVram(WINDOW_MESSAGE, WINDOW_COPY_TILES);
    Window_PutTilemap(WINDOW_ENTRIES);
    Window_PutTilemap(WINDOW_TITLE);
    Window_PutTilemap(WINDOW_MESSAGE);
    Bg_CopyTilemapBufferToVram(BG_TITLE);
    Bg_CopyTilemapBufferToVram(BG_BACK);
    Bg_CopyTilemapBufferToVram(BG_FRAME);
    Bg_CopyTilemapBufferToVram(BG_WINDOWS);
    Bg_ShowAndSync(BG_TITLE);
    Bg_ShowAndSync(BG_BACK);
    Bg_ShowAndSync(BG_FRAME);
    Bg_ShowAndSync(BG_WINDOWS);
    if (menu->kind == 0 || menu->openedAs > 1)
        Sub_08019084(-1, -4, 16, 0, COLOR_WHITE);
    else
        Sub_08019084(-1, -4, 16, 0, 0);
    Sub_08019B54(0);
    Sub_080A1878(menu, MENU_PHASE_SELECT);
    return TRUE;
}

// 0x080A0EFC
// Goes back to where the menu was opened, or leaves the level
bool32 Sub_080A0EFC(struct Task *task, struct GameMenu *menu)
{
    if (Sub_08019B88())
        return TRUE;

    switch (MENU_STEP(menu))
    {
    case 0:
        if (!Sub_0807C9F4(MENU_BUTTON_A(menu)) || !Sub_0807C9F4(MENU_BUTTON_B(menu)))
            return TRUE;
        if (!MENU_FADES_BLACK(menu))
            Sub_08019084(-1, -4, 0, 16, COLOR_WHITE);
        else
            Sub_08019084(-1, -4, 0, 16, 0);
        Bg_UnsetTilemapBuffer(BG_TITLE);
        Bg_UnsetTilemapBuffer(BG_BACK);
        Bg_UnsetTilemapBuffer(BG_FRAME);
        Bg_UnsetTilemapBuffer(BG_WINDOWS);
        Window_FreeAll();
        MENU_STEP(menu)++;
        break;
    case 1:
        Sub_0807C9BC(MENU_BUTTON_A(menu));
        Sub_0807C9BC(MENU_BUTTON_B(menu));
        Sub_0807BEB0();
        Sub_08063CE8();
        Sub_0807C87C(MENU_ICON(menu));
        Sub_0807C6CC(CURSOR_ENTRIES);
        Sub_08017BB0(menu->gs);
        MENU_STEP(menu)++;
        break;
    case 2:
        if (MENU_EXIT(menu) == MENU_EXIT_LEAVE)
        {
            gUnk_02039186 = 0;
            MENU_STEP(menu)++;
            break;
        }
        if (MENU_EXIT(menu) == MENU_EXIT_BACK)
        {
            if (menu->kind == 1)
            {
                Sub_08029BB4(MUSIC_MENU);
                Sub_0802A0A0();
                gUnk_02039186 = 0;
                GameState_SetState(menu->gs, 7);
            }
            else
            {
                Sub_08079718(1);
            }
        }
        else if (MENU_EXIT(menu) == MENU_EXIT_RESET)
        {
            gUnk_02039186 = 0;
            Main_SoftReset();
        }
        Free(menu);
        Task_Destroy(task);
        break;
    case 3:
        Sub_08076400();
        Sub_08029DF4(4);
        Sub_08019B54(1);
        MENU_STEP(menu)++;
        break;
    case 4:
        Sprite_InitAffinePool(0);
        gUnk_02039184 = TRUE;
        Sub_08011004(menu->gs);
        Sub_0801B6D4();
        Sub_0807E56C();
        gUnk_02039184 = FALSE;
        MENU_STEP(menu)++;
        break;
    case 5:
        gUnk_02039184 = TRUE;
        Sub_080738AC(menu->gs);
        Sub_0807CD3C(menu->gs);
        gUnk_02039184 = FALSE;
        MENU_STEP(menu)++;
        break;
    case 6:
        if (!Sub_08019B88())
        {
            GameState_StopTasks(menu->gs);
            MENU_STEP(menu)++;
        }
        break;
    case 7:
        if (menu->gs->updateTask == NULL && menu->gs->drawTask == NULL)
            MENU_STEP(menu)++;
        break;
    case 8:
        Sub_0801B680();
        Sub_0807E4DC();
        Sub_0801AE20();
        Sub_08073864(menu->gs);
        Sub_08010CA4(menu->gs);
        Task_Destroy(menu->gs->task);
        Task_Destroy(task);
        Free(menu);
        Dma0_Disable();
        Sub_08079718(0);
        break;
    }
    return FALSE;
}

// 0x080A1108
bool32 Sub_080A1108(struct Task *task, struct GameMenu *menu)
{
    struct KeyState *keys = Input_GetKeyState();

    if (Sub_08019B88())
        return FALSE;

    switch (MENU_STEP(menu))
    {
    case 0:
        if (MENU_ICON(menu)->sprite->x + 7 < 0)
        {
            MENU_ICON(menu)->sprite->x += 7;
        }
        else
        {
            MENU_ICON(menu)->sprite->x = 0;
            MENU_STEP(menu)++;
        }
        break;
    case 1:
        if (keys->pressed & A_BUTTON)
        {
            Sub_0807CA28(MENU_BUTTON_A(menu));
            switch (gUnk_083F4C1C[menu->entries[MENU_CURSOR(menu)]].action)
            {
            case MENU_ACTION_SAVE:
                // FAKEMATCH: the ROM uses the result as an int, game_state.h declares it u8
                if (((bool32 (*)(struct GameState *))Sub_0800B444)(menu->gs) == TRUE)
                {
                    Sub_08029E54(SOUND_CANT_SAVE);
                    Window_FillPixels(WINDOW_MESSAGE, 0xFF);
                    PRINT_MESSAGE(8);
                }
                else
                {
                    Sub_080A1878(menu, MENU_PHASE_SAVE);
                }
                break;
            case MENU_ACTION_CONNECT:
                Sub_080A1878(menu, MENU_PHASE_CONNECT);
                break;
            case MENU_ACTION_LEAVE:
                Sub_080A1878(menu, MENU_PHASE_LEAVE);
                break;
            case MENU_ACTION_OPTIONS:
                Sub_08029E54(SOUND_SELECT);
                Sub_080A1878(menu, MENU_PHASE_OPTIONS);
                MENU_FADES_BLACK(menu) = FALSE;
                break;
            case MENU_ACTION_BACK:
                Sub_08029E54(SOUND_CANCEL);
                Sub_080A1878(menu, MENU_PHASE_CLOSE);
                if (menu->kind == 0)
                    MENU_FADES_BLACK(menu) = FALSE;
                else
                    MENU_FADES_BLACK(menu) = TRUE;
                break;
            }
        }
        else if (keys->pressed & (B_BUTTON | START_BUTTON))
        {
            Sub_08029E54(SOUND_CANCEL);
            Sub_0807CA28(MENU_BUTTON_B(menu));
            if (menu->kind != 0)
                MENU_FADES_BLACK(menu) = TRUE;
            else
                MENU_FADES_BLACK(menu) = FALSE;
            Sub_080A1878(menu, MENU_PHASE_CLOSE);
        }
        else if (keys->pressed & DPAD_DOWN)
        {
            Sub_08029E54(SOUND_CURSOR);
            MENU_CURSOR(menu)++;
            MENU_CURSOR(menu) %= menu->entryCount;
            Sub_080A1A04(menu);
        }
        else if (keys->pressed & DPAD_UP)
        {
            Sub_08029E54(SOUND_CURSOR);
            if (MENU_CURSOR(menu) == 0)
                MENU_CURSOR(menu) = menu->entryCount - 1;
            else
                MENU_CURSOR(menu)--;
            Sub_080A1A04(menu);
        }
        Sub_0807C724(CURSOR_ENTRIES, MENU_CURSOR(menu));
        break;
    }
    return TRUE;
}

// 0x080A12C4
// Asks whether to save, then saves
bool32 Sub_080A12C4(struct Task *task, struct GameMenu *menu)
{
    struct KeyState *keys = Input_GetKeyState();

    switch (MENU_STEP(menu))
    {
    case 0:
        if (Sub_080A1EE8(menu) == TRUE)
        {
            MENU_BOX_CURSOR(menu) = 0;
            Sub_0807C584(CURSOR_BOX, 94, 71, 4, ENTRY_HEIGHT, 0);
            Sub_0807C724(CURSOR_BOX, MENU_BOX_CURSOR(menu));
            MENU_STEP(menu)++;
        }
        break;
    case 1:
        if (keys->pressed & A_BUTTON)
        {
            if (MENU_BOX_CURSOR(menu) != 0)
            {
                MENU_EXIT(menu) = MENU_EXIT_RESET;
                MENU_NEXT_PHASE(menu) = MENU_PHASE_CLOSE;
            }
            else
            {
                MENU_NEXT_PHASE(menu) = MENU_PHASE_SELECT;
            }
            Window_FillPixels(WINDOW_MESSAGE, 0xFF);
            PRINT_MESSAGE(5);
            MENU_STEP(menu) = 3;
        }
        else if (keys->pressed & B_BUTTON)
        {
            Sub_0807CA28(MENU_BUTTON_B(menu));
            MENU_NEXT_PHASE(menu) = MENU_PHASE_SELECT;
            menu->boxStep = 0;
            MENU_STEP(menu) = 2;
        }
        else if (keys->pressed & DPAD_UP)
        {
            Sub_08029E54(SOUND_CURSOR);
            MENU_BOX_CURSOR(menu) ^= 1;
        }
        else if (keys->pressed & DPAD_DOWN)
        {
            Sub_08029E54(SOUND_CURSOR);
            MENU_BOX_CURSOR(menu) ^= 1;
        }
        Sub_0807C724(CURSOR_BOX, MENU_BOX_CURSOR(menu));
        break;
    case 2:
        if (MENU_BOX_CURSOR(menu) == 1 && MENU_NEXT_PHASE(menu) == MENU_PHASE_CLOSE)
        {
            Sub_080A1878(menu, MENU_NEXT_PHASE(menu));
        }
        else if (Sub_080A204C(menu) == TRUE)
        {
            if (MENU_BOX_CHOICE(menu) != 1)
                Sub_080A1A04(menu);
            if (MENU_NEXT_PHASE(menu) == MENU_PHASE_CLOSE)
            {
                if (menu->kind == 0)
                    MENU_FADES_BLACK(menu) = FALSE;
                else
                    MENU_FADES_BLACK(menu) = TRUE;
            }
            Sub_080A1878(menu, MENU_NEXT_PHASE(menu));
        }
        break;
    case 3:
        if (menu->kind == 1)
            Sub_080C8CB4(menu->gs);
        Sub_08029C44(1);
        MENU_TIMER(menu) = 30;
        MENU_STEP(menu) = 4;
        break;
    case 4:
        if (--MENU_TIMER(menu) == 0)
        {
            MENU_SAVE_RESULT(menu) = Sub_0802BEEC();
            MENU_TIMER(menu) = 15;
            MENU_STEP(menu) = 5;
        }
        break;
    case 5:
        if (--MENU_TIMER(menu) == 0)
        {
            Window_FillPixels(WINDOW_MESSAGE, 0xFF);
            MENU_TIMER(menu) = 0;
            MENU_STEP(menu) = 6;
        }
        break;
    case 6:
        Sub_08029D50(1);
        MENU_TIMER(menu) = 17;
        MENU_STEP(menu) = 7;
        Sub_08029E54(SOUND_SAVED);
        break;
    case 7:
        if (--MENU_TIMER(menu) != 0)
            break;
        if (MENU_SAVE_RESULT(menu) == TRUE)
            PRINT_MESSAGE(6);
        else
            PRINT_MESSAGE(7);
        MENU_TIMER(menu) = 0;
        MENU_STEP(menu) = 8;
        Sub_08063C80(FALSE);
        // fallthrough
    case 8:
        Sub_08063C9C();
        if ((keys->pressed & (A_BUTTON | B_BUTTON)) || (MENU_BOX_CURSOR(menu) == 1 && ++MENU_TIMER(menu) > 60))
        {
            MENU_BOX_CHOICE(menu) = MENU_BOX_CURSOR(menu);
            if (MENU_TIMER(menu) <= 60)
            {
                if (keys->pressed & A_BUTTON)
                    Sub_0807CA28(MENU_BUTTON_A(menu));
                else
                    Sub_0807CA28(MENU_BUTTON_B(menu));
            }
            Sub_08063C80(TRUE);
            menu->boxStep = 0;
            MENU_STEP(menu) = 2;
        }
        break;
    }
    return TRUE;
}

// 0x080A1558
bool32 Sub_080A1558(struct Task *task, struct GameMenu *menu)
{
    struct KeyState *keys = Input_GetKeyState();

    switch (MENU_STEP(menu))
    {
    case 0:
        if (Sub_080A1C08(menu) == TRUE)
        {
            MENU_BOX_CURSOR(menu) = 1;
            Sub_0807C584(CURSOR_BOX, 174, 71, 4, ENTRY_HEIGHT, 0);
            Sub_0807C724(CURSOR_BOX, MENU_BOX_CURSOR(menu));
            MENU_STEP(menu) = 1;
        }
        break;
    case 1:
        if (keys->pressed & A_BUTTON)
        {
            if (MENU_BOX_CURSOR(menu) != 0)
            {
                MENU_NEXT_PHASE(menu) = MENU_PHASE_SELECT;
                MENU_STEP(menu) = 2;
            }
            else
            {
                MENU_STEP(menu) = 250;
            }
        }
        else if (keys->pressed & B_BUTTON)
        {
            Sub_0807CA28(MENU_BUTTON_B(menu));
            MENU_NEXT_PHASE(menu) = MENU_PHASE_SELECT;
            MENU_STEP(menu) = 2;
        }
        else if (keys->pressed & DPAD_UP)
        {
            Sub_08029E54(SOUND_CURSOR);
            MENU_BOX_CURSOR(menu) ^= 1;
        }
        else if (keys->pressed & DPAD_DOWN)
        {
            Sub_08029E54(SOUND_CURSOR);
            MENU_BOX_CURSOR(menu) ^= 1;
        }
        Sub_0807C724(CURSOR_BOX, MENU_BOX_CURSOR(menu));
        break;
    case 2:
        if (Sub_080A1D6C(menu) == TRUE)
            Sub_080A1878(menu, MENU_NEXT_PHASE(menu));
        break;
    case 250:
        if (Sub_080A1D6C(menu) == TRUE)
        {
            Sub_0802BD14();
            MENU_STEP(menu) = 251;
        }
        break;
    case 251:
        if (Sub_0802BD28() == TRUE)
            Sub_080A1878(menu, MENU_PHASE_SELECT);
        break;
    }
    return TRUE;
}

// 0x080A1654
// Asks whether to leave the level
bool32 Sub_080A1654(struct Task *task, struct GameMenu *menu)
{
    struct KeyState *keys = Input_GetKeyState();

    switch (MENU_STEP(menu))
    {
    case 0:
        if (Sub_080A1C08(menu) == TRUE)
        {
            MENU_BOX_CURSOR(menu) = 1;
            Sub_0807C584(CURSOR_BOX, 174, 71, 4, ENTRY_HEIGHT, 0);
            Sub_0807C724(CURSOR_BOX, MENU_BOX_CURSOR(menu));
            MENU_STEP(menu)++;
        }
        break;
    case 1:
        if (keys->pressed & A_BUTTON)
        {
            Sub_0807CA28(MENU_BUTTON_A(menu));
            if (MENU_BOX_CURSOR(menu) == 0)
            {
                MENU_EXIT(menu) = MENU_EXIT_LEAVE;
                MENU_NEXT_PHASE(menu) = MENU_PHASE_CLOSE;
            }
            else
            {
                MENU_NEXT_PHASE(menu) = MENU_PHASE_SELECT;
            }
            MENU_STEP(menu)++;
        }
        else if (keys->pressed & B_BUTTON)
        {
            Sub_0807CA28(MENU_BUTTON_B(menu));
            MENU_NEXT_PHASE(menu) = MENU_PHASE_SELECT;
            MENU_STEP(menu)++;
        }
        else if (keys->pressed & DPAD_UP)
        {
            Sub_08029E54(SOUND_CURSOR);
            MENU_BOX_CURSOR(menu) ^= 1;
        }
        else if (keys->pressed & DPAD_DOWN)
        {
            Sub_08029E54(SOUND_CURSOR);
            MENU_BOX_CURSOR(menu) ^= 1;
        }
        Sub_0807C724(CURSOR_BOX, MENU_BOX_CURSOR(menu));
        break;
    case 2:
        if (Sub_080A1D6C(menu) == TRUE)
        {
            if (MENU_NEXT_PHASE(menu) == MENU_PHASE_CLOSE)
            {
                if (menu->kind == 0)
                    MENU_FADES_BLACK(menu) = FALSE;
                else
                    MENU_FADES_BLACK(menu) = TRUE;
            }
            Sub_080A1878(menu, MENU_NEXT_PHASE(menu));
        }
        break;
    }
    return TRUE;
}

// 0x080A173C
bool32 Sub_080A173C(struct Task *task, struct GameMenu *menu)
{
    u8 kind = menu->kind;
    struct GameState *gs = menu->gs;

    if (Sub_08019B88())
        return TRUE;

    switch (MENU_STEP(menu))
    {
    case 0:
        if (!Sub_0807C9F4(MENU_BUTTON_A(menu)) || !Sub_0807C9F4(MENU_BUTTON_B(menu)))
            return TRUE;
        if (!MENU_FADES_BLACK(menu))
            Sub_08019084(-1, -4, 0, 16, COLOR_WHITE);
        else
            Sub_08019084(-1, -4, 0, 16, 0);
        Bg_UnsetTilemapBuffer(BG_TITLE);
        Bg_UnsetTilemapBuffer(BG_BACK);
        Bg_UnsetTilemapBuffer(BG_FRAME);
        Bg_UnsetTilemapBuffer(BG_WINDOWS);
        Window_FreeAll();
        MENU_STEP(menu)++;
        break;
    case 1:
        Sub_0807C9BC(MENU_BUTTON_A(menu));
        Sub_0807C9BC(MENU_BUTTON_B(menu));
        Sub_0807BEB0();
        Sub_08063CE8();
        Sub_0807C87C(MENU_ICON(menu));
        Sub_0807C6CC(CURSOR_ENTRIES);
        Sub_08017BB0(menu->gs);
        MENU_STEP(menu)++;
        break;
    case 2:
        Free(menu);
        Task_Destroy(task);
        if (kind == 0)
            Sub_080ED964(gs, 0);
        else
            Sub_080ED964(gs, 1);
        break;
    }
    return FALSE;
}

// ---------------------------------------------------------------- Helpers

// 0x080A184C
s32 Sub_080A184C(struct GameMenu *menu)
{
    bool32 canConnect = FALSE;

    if (GameState_HasItem(menu->gs, ITEM_CONNECT) == TRUE)
        canConnect = TRUE;
    if (menu->kind == 0 && !canConnect)
        return 3;
    return 4;
}

// 0x080A1878
void Sub_080A1878(struct GameMenu *menu, u32 phase)
{
    MENU_PHASE(menu) = phase;
    MENU_STEP(menu) = 0;
}

// 0x080A1880
bool32 Sub_080A1880(struct GameMenu *menu)
{
    switch (MENU_STEP(menu))
    {
    case 0:
        Sub_080C38A4(0, 15);
        break;
    case 1:
        Sub_08018E94(gUnk_083F49D4, 0, 0x80);
        break;
    case 2:
        break;
    case 3:
        Sub_0805D15C(BG_TITLE);
        break;
    case 4:
        Sub_08048714(BG_BACK, gUnk_083F4524, 0, 0, 0);
        break;
    default:
        if (Sub_080486FC())
            return FALSE;
        MENU_BUTTON_A(menu) = Sub_0807C898(0, 188, 134, 0);
        MENU_BUTTON_B(menu) = Sub_0807C898(1, 175, 144, 1);
        Sub_0807BC68(4, 8, 4, 3);
        Sub_0807C784(MENU_ICON(menu), 3, -68, 36, 2);
        Sub_08063B64(155, 143, 5);
        Sub_08063C80(TRUE);
        if (Sub_080A184C(menu) == 5)
            Sub_0807C584(CURSOR_ENTRIES, 90, 34, 4, ENTRY_HEIGHT, 0);
        else
            Sub_0807C584(CURSOR_ENTRIES, 90, 42, 4, ENTRY_HEIGHT, 0);
        return TRUE;
    }
    MENU_STEP(menu)++;
    return FALSE;
}

// 0x080A1990
void Sub_080A1990(struct GameMenu *menu)
{
    s32 i;
    s32 entry = 0;

    Window_FillPixels(WINDOW_ENTRIES, 0x66);
    for (i = 0; i < menu->entryCount; entry++, i++)
        Sub_0802C860(WINDOW_ENTRIES, 2, 20, i * ENTRY_HEIGHT + 3, gUnk_083F4C6C[2], 0, gUnk_083F4C1C[menu->entries[entry]].label);
}

// 0x080A1A04
void Sub_080A1A04(struct GameMenu *menu)
{
    u8 cursor = MENU_CURSOR(menu);

    Window_FillPixels(WINDOW_MESSAGE, 0xFF);
    Sub_0802C860(WINDOW_MESSAGE, 2, 2, 2, gUnk_083F4C6C[0], 0, gUnk_083F4C1C[menu->entries[cursor]].description);
}

// 0x080A1A50
void Sub_080A1A50(struct GameMenu *menu)
{
    Window_FillPixels(WINDOW_TITLE, 0);
    Sub_0802C860(WINDOW_TITLE, 0, 8, 6, gUnk_083F4C6C[4], 0, gUnk_083F4A54);
    Sub_0802C860(WINDOW_TITLE, 0, 0, 18, gUnk_083F4C6C[4], 0, gUnk_083F4A58);
}

// 0x080A1AA0
void Sub_080A1AA0(struct GameMenu *menu)
{
    struct WindowTemplate template;

    template.bg = BOX_BG;
    template.left = 22;
    template.top = 9;
    template.width = 7;
    template.height = 4;
    template.palette = 15;
    template.baseTile = 0x16B;
    menu->boxWindowId = Window_Add(&template);
    Window_FillPixels(menu->boxWindowId, 0x66);
    Sub_0802C860(menu->boxWindowId, 2, 16, 2, gUnk_083F4C6C[2], 0, gUnk_083F4AAC);
    Sub_0802C860(menu->boxWindowId, 2, 16, 15, gUnk_083F4C6C[2], 0, gUnk_083F4AB0);
}

// 0x080A1B54
void Sub_080A1B54(struct GameMenu *menu)
{
    struct WindowTemplate template;

    template.bg = BOX_BG;
    template.left = 12;
    template.top = 9;
    template.width = 17;
    template.height = 4;
    template.palette = 15;
    template.baseTile = 0x16B;
    menu->boxWindowId = Window_Add(&template);
    Window_FillPixels(menu->boxWindowId, 0x66);
    Sub_0802C860(menu->boxWindowId, 2, 16, 2, gUnk_083F4C6C[2], 0, gUnk_083F4A8C);
    Sub_0802C860(menu->boxWindowId, 2, 16, 15, gUnk_083F4C6C[2], 0, gUnk_083F4A9C);
}

// 0x080A1C08
bool32 Sub_080A1C08(struct GameMenu *menu)
{
    u16 palette = Sub_080C38D4(3, 1);

    switch (menu->boxStep)
    {
    case 0:
        Sub_08029E54(SOUND_BOX_OPEN);
        Bg_FillTilemapRect(BOX_BG, BOX_TILE_FILL, 24, 10, 3, 2, palette);
        break;
    case 1:
        Bg_FillTilemapRect(BOX_BG, BOX_TILE_FILL, 23, 10, 5, 2, palette);
        break;
    case 2:
        Bg_FillTilemapRect(BOX_BG, BOX_TILE_FILL, 22, 9, 7, 4, palette);
        Sub_080A1AA0(menu);
        Window_CopyToVram(menu->boxWindowId, WINDOW_COPY_BOTH);
        Window_PutTilemap(menu->boxWindowId);
        break;
    case 3:
        Bg_FillTilemapRect(BOX_BG, 0x46, 21, 8, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x47, 22, 8, 7, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x48, 29, 8, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x49, 21, 9, 1, 5, palette);
        Bg_FillTilemapRect(BOX_BG, 0x69, 29, 9, 1, 5, palette);
        Bg_FillTilemapRect(BOX_BG, 0x66, 21, 13, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x67, 22, 13, 7, 1, palette);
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

// 0x080A1D6C
bool32 Sub_080A1D6C(struct GameMenu *menu)
{
    u16 palette = Sub_080C38D4(3, 1);

    switch (menu->boxStep)
    {
    case 0:
        Sub_08029E54(SOUND_CANCEL);
        Sub_0807C6CC(CURSOR_BOX);
        Window_ClearTilemap(menu->boxWindowId);
        Window_CopyToVram(menu->boxWindowId, WINDOW_COPY_BOTH);
        Window_Remove(menu->boxWindowId);
        menu->boxWindowId = WINDOW_NONE;
        Bg_FillTilemapRect(BOX_BG, BOX_TILE_FILL, 23, 9, 6, 4, palette);
        break;
    case 1:
        Bg_FillTilemapRect(BOX_BG, 0, 21, 8, 9, 6, palette);
        Bg_FillTilemapRect(BOX_BG, BOX_TILE_FILL, 23, 10, 5, 2, palette);
        Bg_FillTilemapRect(BOX_BG, 0x46, 22, 9, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x49, 22, 10, 1, 2, palette);
        Bg_FillTilemapRect(BOX_BG, 0x66, 22, 12, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x48, 28, 9, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x69, 28, 10, 1, 2, palette);
        Bg_FillTilemapRect(BOX_BG, 0x68, 28, 12, 1, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x47, 23, 9, 5, 1, palette);
        Bg_FillTilemapRect(BOX_BG, 0x67, 23, 12, 5, 1, palette);
        break;
    case 2:
        Bg_FillTilemapRect(BOX_BG, 0, 21, 8, 9, 6, palette);
        break;
    default:
        menu->boxStep = 0;
        return TRUE;
    }
    menu->boxStep++;
    Bg_CopyTilemapBufferToVram(BOX_BG);
    return FALSE;
}
