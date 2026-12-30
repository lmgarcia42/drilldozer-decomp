#include "engine_92f38.h"

extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_08015B18(s32 slot);
extern void Sub_08017BB0(struct GameState *gs);
extern void Sub_0802C860(u8 windowId, u8 fontId, u8 x, u8 y, const u8 *colors, s8 speed, const u8 *str);
extern s32 Sub_080304C8(struct GameState *gs);
extern u8 *Sub_0804ABB0(u8 *dest, s32 value, s32 mode, u8 n);

extern const struct DebugEnemyEntry gUnk_083C8CB4[];
extern const u8 *const gUnk_083C90EC[];
extern const u8 gUnk_083C9124[];
extern const struct WindowTemplate gUnk_083C9144[];
extern const u8 gUnk_083C9154[];
extern const u8 gUnk_083C915E[];
extern const u8 gUnk_083C9167[];

// 0x08092F38
void Sub_08092F38(struct GameState *gs)
{
    struct DebugSpawnMenu *menu = AllocZeroed(sizeof(*menu));

    menu->gs = gs;
    menu->index = 1;
    menu->unk0E = 0;
    menu->param = 0;
    Task_Create((TaskFunc)Sub_08092F64, menu, 50);
}

// 0x08092F64
void Sub_08092F64(struct Task *task, struct DebugSpawnMenu *menu)
{
    struct KeyState *keys = Input_GetKeyState();

    if (GameState_AreTasksStopped(menu->gs) == TRUE)
        menu->state = 3;
    switch (menu->state)
    {
    case 0:
        Sub_08015B18(15);
        Sub_08093364();
        Bg_ChangeX(1, 0, 0);
        Bg_ChangeY(1, 0, 0);
        Bg_ShowAndSync(1);
        menu->state++;
        break;
    case 1:
        Sub_08093230(menu->index, menu);
        Bg_CopyTilemapBufferToVram(1);
        menu->state++;
        break;
    case 2:
        if (keys->repeated & 0x20)
        {
            if (menu->cursor == 0)
            {
                while (1)
                {
                    menu->index--;
                    if (gUnk_083C8CB4[menu->index].typeId != 0xFF)
                        break;
                    if (menu->index <= 0)
                    {
                        menu->index = 0x25;
                        break;
                    }
                }
            }
            else if (menu->cursor == 1)
            {
                if (menu->unk0E != 0)
                    menu->unk0E--;
                else
                    menu->unk0E = 0xFF;
            }
            else if (menu->cursor == 2)
            {
                if (menu->param != 0)
                    menu->param--;
                else
                    menu->param = 0xFF;
            }
            menu->state = 1;
        }
        else if (keys->repeated & 0x10)
        {
            if (menu->cursor == 0)
            {
                while (1)
                {
                    menu->index++;
                    if (menu->index >= 0x26U)
                    {
                        menu->index = 1;
                        break;
                    }
                    if (gUnk_083C8CB4[menu->index].typeId != 0xFF)
                        break;
                }
            }
            else if (menu->cursor == 1)
            {
                menu->unk0E++;
                menu->unk0E %= 0x100;
            }
            else if (menu->cursor == 2)
            {
                menu->param++;
                menu->param %= 0x100;
            }
            menu->state = 1;
        }
        else if (keys->pressed & 0x200)
        {
            if (menu->cursor == 0)
            {
                while (1)
                {
                    menu->index--;
                    if (gUnk_083C8CB4[menu->index].typeId == 0xFF)
                    {
                        if (menu->index == 0)
                            menu->index = 0x25;
                        while (1)
                        {
                            menu->index--;
                            if (gUnk_083C8CB4[menu->index].typeId == 0xFF)
                            {
                                menu->index++;
                                break;
                            }
                        }
                        break;
                    }
                }
            }
            menu->state = 1;
        }
        else if (keys->pressed & 0x100)
        {
            if (menu->cursor == 0)
            {
                while (1)
                {
                    menu->index++;
                    if (gUnk_083C8CB4[menu->index].typeId == 0xFF)
                    {
                        menu->index++;
                        break;
                    }
                    if (menu->index >= 0x26U)
                    {
                        menu->index = 1;
                        break;
                    }
                }
            }
            menu->state = 1;
        }
        else if (keys->pressed & 0x40)
        {
            if (menu->cursor != 0)
                menu->cursor--;
            else
                menu->cursor = 2;
            menu->state = 1;
        }
        else if (keys->pressed & 0x80)
        {
            menu->cursor++;
            menu->cursor %= 3;
            menu->state = 1;
        }
        else if (keys->pressed & 1)
        {
            struct EnemySpawn spawn;
            struct MapOffset playerPos;
            struct Enemy *enemy;

            Sub_080117BC(menu->gs, &playerPos);
            if (Sub_080304C8(menu->gs) == 2)
                spawn.x = playerPos.x - 50;
            else
                spawn.x = playerPos.x + 50;
            spawn.y = playerPos.y;
            spawn.index = 0xFF;
            spawn.param = menu->param;
            spawn.type = gUnk_083C8CB4[menu->index].typeId;
            enemy = Sub_0801B188(menu->gs, &spawn, NULL);
            enemy->hitPoints = enemy->maxHitPoints;
            Sub_08029E54(0x26);
        }
        else if (keys->pressed & 6)
        {
            menu->state = 3;
        }
        break;
    case 3:
    default:
        Sub_080933E8();
        GameState_ClearLockFlags(menu->gs, 0x7F);
        Sub_08017BB0(menu->gs);
        Free(menu);
        Task_Destroy(task);
        break;
    case 4:
        Sub_080933E8();
        GameState_ClearLockFlags(menu->gs, 0x7F);
        Sub_08017BB0(menu->gs);
        GameState_SetState(menu->gs, 2);
        Free(menu);
        Task_Destroy(task);
        break;
    }
}

// 0x08093230
void Sub_08093230(u8 index, struct DebugSpawnMenu *menu)
{
    u8 buf[32];

    Window_FillPixels(0, 0xFF);
    Text_Print(0, 0, gUnk_083C9154, 2, 2, 0, NULL);
    Text_Print(0, 0, Sub_08092EA0(menu), 60, 2, 0, NULL);
    Sub_0802C860(0, 0, 12, 14, gUnk_083C90EC[menu->cursor == 0 ? 1 : 0], -1, gUnk_083C8CB4[index].name);
    Sub_0802C860(0, 0, 12, 26, gUnk_083C90EC[menu->cursor == 1 ? 1 : 0], -1, gUnk_083C915E);
    Sub_0804ABB0(buf, menu->unk0E, 2, 3);
    Sub_0802C860(0, 0, 80, 26, gUnk_083C90EC[menu->cursor == 1 ? 1 : 0], -1, buf);
    Sub_0804ABB0(buf, menu->param, 2, 3);
    Sub_0802C860(0, 0, 12, 38, gUnk_083C90EC[menu->cursor == 2 ? 1 : 0], -1, gUnk_083C9167);
    Sub_0802C860(0, 0, 80, 38, gUnk_083C90EC[menu->cursor == 2 ? 1 : 0], -1, buf);
    Window_CopyToVram(0, WINDOW_COPY_TILES);
}

// 0x08093364
void Sub_08093364(void)
{
    Bg_LoadTiles(1, gUnk_083C9124, 32, 0);
    Window_Init(gUnk_083C9144);
    Text_DeactivateAllPrinters();
    Bg_FillTilemapRectRaw(1, 0, 0, 0, 32, 32);
    Window_FillPixels(0, 0xFF);
    Window_FillPixels(1, 0xFF);
    Text_Print(0, 0, gUnk_083C9154, 2, 2, 0, NULL);
    Window_PutTilemap(0);
    Window_PutTilemap(1);
    Window_CopyToVram(0, WINDOW_COPY_TILES);
    Window_CopyToVram(1, WINDOW_COPY_TILES);
    Bg_CopyTilemapBufferToVram(1);
}

// 0x080933E8
void Sub_080933E8(void)
{
    Bg_FillTilemapRectRaw(1, 0, 0, 0, 32, 32);
    Bg_CopyTilemapBufferToVram(1);
    Window_FreeAll();
}
