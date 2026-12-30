#include "engine_42c34.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
void Sub_0802B7E4(s32 priority);
void Sub_0802B7F4(s32 priority);
void Sub_08062284(struct GameState *gs, u16 scene);
void Sub_08066150(struct GameState *gs);
void Sub_08066204(struct GameState *gs);
void Sub_08066260(struct GameState *gs);
void Sub_080662D8(struct GameState *gs);
void Sub_080662F0(struct GameState *gs);
void Sub_08068E0C(struct GameState *gs);
void Sub_08069358(struct GameState *gs);
void Sub_08069E6C(struct GameState *gs);
void Sub_0806AF70(struct GameState *gs);
void Sub_0806B810(struct GameState *gs, s32 arg);
s32 Sub_0806B850(void);
void Sub_0806E954(struct GameState *gs, s32 arg);
void Sub_08073048(struct GameState *gs);
void Sub_0807CD78(struct GameState *gs);
void Sub_0807D890(struct GameState *gs);
void Sub_08084868(struct GameState *gs, s32 arg);
void Sub_0808ADE8(struct GameState *gs, s32 arg);
void Sub_0808CB3C(struct Task *task, struct TimerDisplay *display);
void Sub_08093BA4(struct GameState *gs);
void Sub_08095ADC(struct GameState *gs);
void Sub_0809F810(struct GameState *gs);
void Sub_080A0814(struct GameState *gs);
void Sub_080AB9DC(struct GameState *gs);
void Sub_080ACBD0(struct GameState *gs);
void Sub_080ACD70(struct GameState *gs);
void Sub_080AFB44(struct GameState *gs, s32 arg);
void Sub_080B2E54(struct GameState *gs, s32 x, s32 y, u16 *value);
void Sub_080B2EEC(s32 arg);
void Sub_080BF39C(struct GameState *gs);
void Sub_080BF3C4(struct GameState *gs);
void Sub_080D0DA0(struct GameState *gs);
void Sub_080D7954(struct GameState *gs);
void Sub_080DBF38(struct GameState *gs);
void Sub_080DDE6C(struct GameState *gs);
void Sub_080E1B10(struct GameState *gs);
void Sub_080E7B58(struct GameState *gs);
void Sub_080E8710(struct GameState *gs);
void Sub_080EAE18(struct GameState *gs);
void Sub_080EB374(struct GameState *gs);
void Sub_080EB7D4(struct GameState *gs, s32 arg);
void Sub_080EDC00(struct GameState *gs);
void Sub_080EEAE0(struct GameState *gs);
void Sub_080F1CA0(struct GameState *gs, s32 arg);
void Sub_080F1E1C(struct GameState *gs, s32 arg);
void Sub_080F1EAC(struct GameState *gs, s32 arg);
void Sub_080F1EC8(struct GameState *gs, s32 arg);
void Sub_080F1F00(struct GameState *gs, s32 arg);
void Sub_080F3CE4(struct GameState *gs);

void Sub_08042C34(struct GameState *gs)
{
    s32 pos = 0;

    Sub_0801BDC8(gs, Sub_0801243C(gs->map, 120, &pos, 1));
}

void Sub_08042C5C(struct GameState *gs)
{
    s32 pos = 0;

    Sub_0801BDC8(gs, Sub_0801243C(gs->map, 145, &pos, 1));
}

void Sub_08042C84(struct GameState *gs)
{
    s32 pos = 0;

    Sub_0801BDC8(gs, Sub_0801243C(gs->map, 146, &pos, 1));
    if (GameState_GetMap(gs) == 158)
        Sub_08084868(gs, 194);
}

void Sub_08042CBC(struct GameState *gs)
{
    s32 pos = 0;

    Sub_0801BDC8(gs, Sub_0801243C(gs->map, 164, &pos, 1));
    Sub_08084868(gs, 100);
}

void Sub_08042CEC(struct GameState *gs)
{
    Sub_08066150(gs);
}

void Sub_08042CF8(struct GameState *gs)
{
    Sub_08066204(gs);
}

void Sub_08042D04(struct GameState *gs)
{
    Sub_08066260(gs);
}

void Sub_08042D10(struct GameState *gs)
{
    Sub_080762F8(gs, 0);
    if (Sub_08010A44() == 70)
        Sub_0806E954(gs, 0);
    else
        Sub_0806E954(gs, 1);
    Sub_08011A20(gs, 0);
}

void Sub_08042D44(struct GameState *gs)
{
    Sub_080662F0(gs);
}

void Sub_08042D50(struct Task *task, struct SceneWait *wait)
{
    if (GameState_AreTasksStopped(wait->gs))
    {
        Free(wait);
        Task_Destroy(task);
        return;
    }
    switch (wait->step)
    {
    case 0:
        if (wait->condition(wait->gs))
            wait->step++;
        break;
    case 1:
        Sub_08062284(wait->gs, wait->scene);
        Free(wait);
        Task_Destroy(task);
        break;
    }
}

s32 Sub_08042DA8(struct GameState *gs)
{
    if (gs->unkF0 != 0)
        return TRUE;
    return FALSE;
}

void Sub_08042DBC(struct GameState *gs)
{
    struct SceneWait *wait;

    if (!GameFlag_Get(gs, 123) && gs->unkF0 == 0)
    {
        wait = AllocZeroed(sizeof(*wait));
        Task_Create((TaskFunc)Sub_08042D50, wait, 0x5807);
        wait->gs = gs;
        wait->step = 0;
        wait->scene = 5;
        wait->condition = Sub_08042DA8;
    }
}

void Sub_08042E04(struct GameState *gs)
{
    struct EnemySpawn object;
    s32 pos;
    struct MapOffset ends[2];
    s32 i;

    if (GameFlag_Get(gs, 108))
    {
        for (i = 0; i < 2; i++)
        {
            pos = 0;
            Sub_08012710(gs, Sub_08012310(gs, 148, &pos, i, 0), &object);
            Sub_08012BAC(&ends[i], object.x, object.y);
        }
        for (i = ends[0].y; i <= ends[1].y; i += 16)
        {
            Sub_0800EC90(gs, ends[0].x, i);
            Sub_0800EC90(gs, ends[0].x + 16, i);
        }
    }
}

void Sub_08042EB0(void)
{
}

void Sub_08042EB4(struct GameState *gs)
{
    Sub_080BF39C(gs);
}

void Sub_08042EC0(struct GameState *gs)
{
    Sub_080BF3C4(gs);
}

void Sub_08042ECC(struct GameState *gs)
{
    Sub_080662D8(gs);
}

void Sub_08042ED8(struct GameState *gs)
{
    Sub_08068E0C(gs);
}

void Sub_08042EE4(struct GameState *gs)
{
    Sub_08069358(gs);
}

void Sub_08042EF0(struct GameState *gs)
{
    Sub_080AFB44(gs, 1);
}

void Sub_08042EFC(struct GameState *gs)
{
    Sub_0807D890(gs);
}

void Sub_08042F08(struct GameState *gs)
{
    Sub_0807CD78(gs);
}

void Sub_08042F14(struct GameState *gs)
{
    struct TimerDisplay *display;
    struct MapOffset pos;
    s32 i, j;

    if (GameState_GetMap(gs) == 151 || GameState_GetMap(gs) == 152)
    {
        Sub_0808ADE8(gs, 3);
        GameVar_Set(gs, 3, 1500);
    }
    else
    {
        display = AllocZeroed(sizeof(*display));
        Task_Create((TaskFunc)Sub_0808CB3C, display, 0x5807);
        display->gs = gs;
        display->value = GameVar_Get(gs, 3);
        Sub_080B2E54(gs, 192, 144, &display->value);
        if (!(GameVar_Get(gs, 6) & 2))
        {
            i = GameVar_Get(gs, 6);
            i |= 2;
            GameVar_Set(gs, 6, i);
            Sub_080B2EEC(2);
        }
    }
    if (GameState_GetMap(gs) == 77)
    {
        for (i = 0; i < 3; i++)
        {
            switch (i)
            {
            case 0:
                if (GameVar_Get(gs, 0) != 0x8000)
                    continue;
                break;
            case 1:
                if (GameVar_Get(gs, 1) != 0x8000)
                    continue;
                break;
            case 2:
                if (GameVar_Get(gs, 0) == 0x8000 && GameVar_Get(gs, 1) == 0x8000)
                    continue;
                break;
            }
            for (j = 0; j < 4; j++)
            {
                pos.x = (gUnk_082BD390[i][0] + gUnk_082BD388[j][0]) * 16;
                pos.y = (gUnk_082BD390[i][1] + gUnk_082BD388[j][1]) * 16;
                Sub_0800F9D4(gs, &pos, gUnk_082BD358[i][j][0], 1);
                Sub_0800FA88(gs, &pos, gUnk_082BD358[i][j][1]);
            }
        }
    }
}

void Sub_080430AC(struct GameState *gs)
{
    Sub_08093BA4(gs);
}

void Sub_080430B8(struct GameState *gs)
{
    Sub_08073048(gs);
    Sub_08084868(gs, 53);
}

void Sub_080430D0(struct GameState *gs)
{
    Sub_0809F810(gs);
}

void Sub_080430DC(struct GameState *gs)
{
    Sub_080A0814(gs);
}

void Sub_080430E8(struct Task *task, struct IntroTask *intro)
{
    switch (intro->step)
    {
    case 0:
        if (GameState_IsPlaying(intro->gs) == TRUE)
            intro->step++;
        break;
    case 1:
        GameState_InitLockFlags(intro->gs, 120);
        Sub_0806B810(intro->gs, 0);
        intro->step++;
        break;
    case 2:
        if (Sub_0806B850() == 0)
        {
            GameState_ClearLockFlags(intro->gs, 120);
            GameFlag_Set(intro->gs, 100);
            Free(intro);
            Task_Destroy(task);
        }
        break;
    }
}

void Sub_08043154(struct GameState *gs)
{
    struct IntroTask *intro;

    if (!GameFlag_Get(gs, 100))
    {
        intro = AllocZeroed(sizeof(*intro));
        intro->gs = gs;
        Task_Create((TaskFunc)Sub_080430E8, intro, 0x1801);
    }
}

void Sub_08043184(struct GameState *gs)
{
    Sub_080AB9DC(gs);
}

void Sub_08043190(struct GameState *gs)
{
    Sub_080D0DA0(gs);
}

void Sub_0804319C(void)
{
}

void Sub_080431A0(struct GameState *gs)
{
    Sub_0806AF70(gs);
}

void Sub_080431AC(struct GameState *gs)
{
    Sub_080ACBD0(gs);
}

void Sub_080431B8(struct GameState *gs)
{
    Sub_080ACD70(gs);
}

void Sub_080431C4(void)
{
}

void Sub_080431C8(struct GameState *gs)
{
    if (!GameFlag_Get(gs, 102))
    {
        Sub_0800B450(gs, 1);
        Sub_08010E20(gs);
        Sub_080EAE18(gs);
        Sub_080EB7D4(gs, 101);
    }
    else
    {
        if (!GameFlag_Get(gs, 101))
            Sub_080673E0(1);
        Sub_08010E20(gs);
    }
}

void Sub_08043214(struct GameState *gs)
{
    Sub_0800B450(gs, 1);
    Sub_080D7954(gs);
}

void Sub_0804322C(struct GameState *gs)
{
    Sub_080DBF38(gs);
}

void Sub_08043238(struct GameState *gs)
{
    Sub_080DDE6C(gs);
}

void Sub_08043244(struct GameState *gs)
{
    Sub_080E1B10(gs);
}

void Sub_08043250(struct GameState *gs)
{
    Sub_0802B7E4(2);
    Sub_0802B7F4(2);
    Sub_080215FC(gs, 2);
    Sub_0801C164(2);
    if (GameState_GetMap(gs) == 170 && !GameFlag_Get(gs, 103))
    {
        Sub_0800B380(gs, 1);
        Sub_08010E20(gs);
        Sub_080673E0(1);
        Task_Create((TaskFunc)Sub_080432B0, gs, 0x1801);
    }
}

void Sub_080432B0(struct Task *task, struct GameState *gs)
{
    if (GameState_AreTasksStopped(gs))
    {
        Task_Destroy(task);
    }
    else if (Sub_0806B850() == 1)
    {
        Sub_0800B380(gs, 0);
        Sub_08010E10(gs);
        Task_Destroy(task);
    }
}

void Sub_080432EC(struct GameState *gs)
{
    Sub_08069E6C(gs);
}

void Sub_080432F8(struct GameState *gs)
{
    Sub_080E7B58(gs);
}

void Sub_08043304(struct GameState *gs)
{
    Sub_080E8710(gs);
    Sub_080EB374(gs);
}

void Sub_08043318(struct GameState *gs)
{
    Sub_080EAE18(gs);
    Sub_080EB7D4(gs, 101);
    if (GameState_GetMap(gs) == 164)
        Sub_08084868(gs, 1);
}

void Sub_08043340(struct GameState *gs)
{
    Sub_08010E20(gs);
    Sub_080673E0(1);
    Sub_0800B380(gs, 1);
}

void Sub_0804335C(struct GameState *gs)
{
    if (GameFlag_Get(gs, 105) == TRUE)
    {
        GameFlag_Set(gs, 50);
    }
    else
    {
        Sub_08010E20(gs);
        Sub_080673E0(1);
    }
}

void Sub_08043388(struct GameState *gs)
{
    Sub_080F3CE4(gs);
    Sub_08084868(gs, 198);
}

void Sub_080433A0(struct GameState *gs)
{
    Sub_08095ADC(gs);
}

void Sub_080433AC(struct GameState *gs)
{
    Sub_080EDC00(gs);
}

void Sub_080433B8(struct GameState *gs)
{
    Sub_080EEAE0(gs);
}

void Sub_080433C4(struct GameState *gs)
{
    Sub_080F1CA0(gs, GameState_GetMap(gs));
}

void Sub_080433DC(struct GameState *gs)
{
    Sub_080F1E1C(gs, GameState_GetMap(gs));
}

void Sub_080433F4(struct GameState *gs)
{
    Sub_080F1EAC(gs, GameState_GetMap(gs));
}

void Sub_0804340C(struct GameState *gs)
{
    Sub_080F1EC8(gs, GameState_GetMap(gs));
}

void Sub_08043424(struct GameState *gs)
{
    Sub_080F1F00(gs, GameState_GetMap(gs));
}

void Sub_0804343C(struct GameState *gs)
{
    if (Sub_0800B6CC(gs, 9, 2) != 0)
        GameFlag_Set(gs, 121);
}
