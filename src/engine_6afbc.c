#include "engine_6afbc.h"

// External subroutines (mapped via build/w29/ext_funcs.s or linked modules)
extern void RumbleMgr_StartPattern(u16 flagMask, u16 duration);
extern void RumbleMgr_StopAll(void);
extern void Sub_0800DDB4(struct GameState *gs, s16 x, s16 y, s16 *outX, s16 *outY);
extern void Sub_0800E044(struct GameState *gs, struct Vec2s *out);
extern void Sub_08010E10(struct GameState *gs);
extern void Sub_08010E20(struct GameState *gs);
extern void Sub_080117BC(struct GameState *gs, struct Vec2s *out);
extern u8 Sub_080118A8(struct GameState *gs);
extern u32 Sub_08011A50(struct GameState *gs, u32 flags);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017BB0(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_08029E54(u16 song);
extern bool32 Sub_0802F478(struct GameState *gs);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern s32 Sub_080304C8(struct GameState *gs);
extern void Sub_080323AC(struct GameState *gs, s32 speedX, s32 speedY);
extern const struct DialogScript *Sub_0806F520(struct GameState *gs, u32 id);
extern const struct DialogScript *Sub_0806F568(struct GameState *gs, u32 id);
extern void Sub_08073EB0(s32 arg0);

// 0x0806AFBC
void Sub_0806AFBC(struct Task *task, struct DialogTask *work)
{
    struct KeyState *keys = Input_GetKeyState();

    if (work->state != 0 && (keys->pressed & 2))
    {
        Sub_08063DDC();
        Sub_08029E54(189);
        Sub_08029E54(0x128);
        RumbleMgr_StopAll();
        GameState_SetLockFlags(work->gs, 0x7F);
        Sub_08073EB0(1);
        work->state = 0xFF;
    }
    else
    {
        Sub_08063D9C();
    }
    switch (work->state)
    {
    case 0:
        GameState_SetLockFlags(work->gs, 1);
        if (--work->timer == 0)
        {
            Sub_08029E54(0x129);
            if (GameState_GetUnk11(work->gs) == 0)
                Sub_0802FF64(work->gs, 0);
            Sub_08073EB0(0);
            work->unk118 = Sub_08066584(work->gs);
            Sub_08063D80(0);
            work->timer = 0;
            work->state++;
        }
        break;
    case 1:
        if (work->timer == 0 || work->timer == 15)
            RumbleMgr_StartPattern(4, 10);
        work->timer++;
        if (Sub_080665AC(work->unk118) == 0)
        {
            GameState_SetLockFlags(work->gs, 0x7F);
            Sub_08073EB0(1);
            work->state++;
        }
        break;
    default:
        Task_SetFunc(task, (TaskFunc)Sub_0806B0C4);
        work->state = 0;
        work->step = 0;
        break;
    case 2:
        break;
    }
}

// 0x0806B0C4
void Sub_0806B0C4(struct Task *task, struct DialogTask *work)
{
    gUnk_08339F5C[work->state](task, work);
    Sub_08063C9C();
    Sub_08063FBC();
}

// 0x0806B0E4
void Sub_0806B0E4(struct Task *task, struct DialogTask *work)
{
    if (Sub_080624F4() != 0)
    {
        Sub_08063B64(214, 49, 2);
        Sub_0806B524(task, work, 1);
    }
}

// 0x0806B10C
void Sub_0806B10C(struct Task *task, struct DialogTask *work)
{
    if (Sub_08062700() != 0)
    {
        /* FAKEMATCH: the original call passes two arguments that Sub_08063E10 does not take */
        ((bool32 (*)(s16, s16, u16, u16))Sub_08063E10)(16, 12, work->script->portrait, 14);
        Sub_08063E38(work->script->portrait, 14);
        Sub_0806B524(task, work, 3);
    }
}

// 0x0806B144
void Sub_0806B144(struct Task *task, struct DialogTask *work)
{
    Sub_0806B524(task, work, 3);
}

// 0x0806B150
void Sub_0806B150(struct Task *task, struct DialogTask *work)
{
    struct KeyState *keys = Input_GetKeyState();

    switch (work->step)
    {
    case 0:
        if (Sub_0806403C() == 0 && ++work->delay > 4)
        {
            work->delay = 0;
            work->textDone = Sub_08062684(work->script->type, work->script->text, work->text, &work->textPos);
            Sub_080627A0(work->text);
            work->step++;
        }
        break;
    case 1:
        work->keyTimer++;
        if ((keys->pressed & 3) && work->keyTimer > 6)
        {
            work->keyTimer = 0;
            if (work->textDone)
            {
                Sub_080627BC();
                work->step = 0;
                Sub_08029E54(0x128);
            }
            else
            {
                work->step = 2;
            }
        }
        break;
    case 2:
        switch (work->script->next)
        {
        case DIALOG_NEXT_END:
            Sub_08063CE8();
            Sub_08063F74();
            Sub_0806B534(work);
            Sub_0806B524(task, work, 4);
            break;
        case DIALOG_NEXT_MESSAGE:
            work->textPos = 0;
            work->delay = 5;
            switch (work->kind)
            {
            case DIALOG_KIND_A:
                work->script = Sub_0806F520(work->gs, work->script->nextId);
                break;
            case DIALOG_KIND_B:
                work->script = Sub_0806F568(work->gs, work->script->nextId);
                break;
            case DIALOG_KIND_LIST:
                work->script++;
                break;
            }
            Sub_0806B524(task, work, 7);
            break;
        }
        break;
    }
    if (Sub_0806B52C(work) == 1)
        Sub_08063C80(0);
    else
        Sub_08063C80(1);
}

// 0x0806B280
void Sub_0806B280(struct Task *task, struct DialogTask *work)
{
    if (Sub_08062760() != 0)
    {
        Sub_08064020();
        Sub_0806B524(task, work, 5);
    }
}

// 0x0806B2A4
void Sub_0806B2A4(struct Task *task, struct DialogTask *work)
{
    if (Sub_080627D4() != 0)
    {
        if (work->script->type == 1 && work->unk118 != NULL)
            Sub_08066560(work->unk118);
        GameState_ClearLockFlags(work->gs, 0x7F);
        Sub_08017BB0(work->gs);
        Free(work);
        Sub_0806B878(NULL);
        Task_Destroy(task);
    }
}

// 0x0806B2F0
void Sub_0806B2F0(void)
{
    struct DialogTask *work = gUnk_02036064;

    if (work->script->type == 1 && work->unk118 != NULL)
        Sub_08066560(work->unk118);
    Sub_08063DDC();
    GameState_ClearLockFlags(work->gs, 0x7F);
    Sub_08017BB0(work->gs);
    Task_Destroy(work->task);
    Free(work);
    Sub_0806B878(NULL);
}

// 0x0806B344
void Sub_0806B344(struct Task *task, struct DialogTask *work)
{
    if (Input_GetKeyState()->pressed & 3)
    {
        Sub_08029E54(0x128);
        Sub_0806B524(task, work, 3);
    }
}

// 0x0806B370
void Sub_0806B370(struct Task *task, struct DialogTask *work)
{
    switch (work->step)
    {
    case 0:
        Sub_080627BC();
        Sub_08063F74();
        Sub_08063E38(work->script->portrait, 14);
        work->step++;
        break;
    case 1:
        if (Sub_0806403C() == 0)
            work->step++;
        break;
    case 2:
        Sub_0806B524(task, work, 3);
        break;
    }
}

// 0x0806B3BC
void Sub_0806B3BC(struct GameState *gs, u8 id, s32 kind)
{
    struct DialogTask *work;
    s16 x;
    s16 y;
    struct Vec2s pos;

    work = AllocZeroed(sizeof(struct DialogTask));
    Sub_0806B878(work);
    work->kind = kind;
    work->id = id;
    work->delay = 5;
    Sub_080117BC(gs, &pos);
    Sub_0800DDB4(gs, pos.x, pos.y, &x, &y);
    /* FAKEMATCH: the original call passes an argument that Sub_08063D1C does not take */
    ((bool32 (*)(s16, s16, u16))Sub_08063D1C)(x, y - 46, 14);
    Sub_08063D80(1);
    work->win.bg = 1;
    work->gs = gs;
    work->timer = 1;
    Sub_080622EC(0, 1, 0, &work->win);
    Sub_080623EC();
    Sub_08062430(1);
    switch (work->kind)
    {
    case DIALOG_KIND_A:
        GameState_SetLockFlags(work->gs, 1);
        work->script = Sub_0806F520(work->gs, work->id);
        break;
    case DIALOG_KIND_B:
        GameState_SetLockFlags(work->gs, 1);
        work->script = Sub_0806F568(work->gs, work->id);
        break;
    case DIALOG_KIND_LIST:
        break;
    }
    if (GameState_GetUnk11(work->gs) == 0 && Sub_080118A8(work->gs) != 4)
    {
        s32 facing = Sub_080304C8(work->gs);

        if (facing == 2)
        {
            if (Sub_08011A50(work->gs, 0x20) != 0)
                Sub_0802140C(work->gs, 159);
            else
                Sub_0802140C(work->gs, 0);
        }
        else if (facing == 3)
        {
            if (Sub_08011A50(work->gs, 0x20) != 0)
                Sub_0802140C(work->gs, 160);
            else
                Sub_0802140C(work->gs, 1);
        }
    }
    Sub_08017780(work->gs);
    Sub_08017C24(work->gs, 3);
    Sub_08017C24(work->gs, 0);
    if (work->script->type == 1)
    {
        work->task = Task_Create((TaskFunc)Sub_0806AFBC, work, 0x1000);
    }
    else
    {
        Sub_08063DDC();
        work->task = Task_Create((TaskFunc)Sub_0806B0C4, work, 0x1000);
    }
}

// 0x0806B524
void Sub_0806B524(struct Task *task, struct DialogTask *work, s32 state)
{
    work->state = state;
    work->step = 0;
}

// 0x0806B52C
s32 Sub_0806B52C(struct DialogTask *work)
{
    return work->textDone;
}

// 0x0806B534
void Sub_0806B534(struct DialogTask *work)
{
}

// 0x0806B538
void Sub_0806B538(struct GameState *gs, const struct DialogEvent *event, const void *pos)
{
    struct DialogCameraWait *work = AllocZeroed(sizeof(struct DialogCameraWait));

    work->gs = gs;
    work->id = event->id;
    Sub_08010E20(gs);
    GameState_SetLockFlags(gs, 0x28);
    Task_Create((TaskFunc)Sub_0806B574, work, 0xFFF);
}

// 0x0806B574
void Sub_0806B574(struct Task *task, struct DialogCameraWait *work)
{
    union CameraPos cam;

    if (GameState_AreTasksStopped(work->gs) == 1)
    {
        Free(work);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(work->gs, 0x40) == 1)
        return;
    switch (work->step)
    {
    case 0:
        Sub_0800E044(work->gs, &work->cam.pos);
        work->step++;
        break;
    case 1:
        Sub_0800E044(work->gs, &cam.pos);
        if (cam.packed == work->cam.packed)
            work->step++;
        else
            work->cam.packed = cam.packed;
        break;
    case 2:
        Sub_08010E10(work->gs);
        Sub_0806B810(work->gs, work->id);
        Free(work);
        Task_Destroy(task);
        break;
    }
}

// 0x0806B600
void Sub_0806B600(struct GameState *gs, const struct DialogEvent *event)
{
    Sub_0806B810(gs, event->id);
    GameState_SetLockFlags(gs, 0x7F);
}

// 0x0806B618
void Sub_0806B618(struct GameState *gs, const struct DialogEvent *event, const void *pos)
{
    if (Sub_0802F478(gs) == 1)
    {
        Sub_0806B538(gs, event, pos);
    }
    else
    {
        struct DialogLandWait *work;

        Sub_08010E20(gs);
        Sub_080323AC(gs, 0, 0);
        work = AllocZeroed(sizeof(struct DialogLandWait));
        work->gs = gs;
        work->event = event;
        Task_Create(Sub_0806B668, work, 0x1801);
    }
}

// 0x0806B668
void Sub_0806B668(struct Task *task, void *arg)
{
    struct DialogLandWait *work = arg;

    if (GameState_AreTasksStopped(work->gs) == 1)
    {
        Free(work);
        Task_Destroy(task);
        return;
    }
    if (Sub_0802F478(work->gs) == 1)
    {
        s32 pos;

        GameState_SetLockFlags(work->gs, 1);
        Sub_08010E10(work->gs);
        pos = 0;
        Sub_0806B538(work->gs, work->event, &pos);
        Free(work);
        Task_Destroy(task);
    }
}

// 0x0806B6C4
void Sub_0806B6C4(struct GameState *gs, const struct DialogEvent *event)
{
    struct DialogEnemyPause *work = AllocZeroed(sizeof(struct DialogEnemyPause));
    struct Enemy *enemy;
    s32 index;

    work->gs = gs;
    work->event = event;
    GameState_SetLockFlags(gs, 1);
    index = 0;
    while ((enemy = Sub_0801BC0C(&index, 138)) != NULL)
        enemy->state |= ENEMY_STATE_DISABLED;
    index = 0;
    while ((enemy = Sub_0801BC0C(&index, 288)) != NULL)
        enemy->state |= ENEMY_STATE_DISABLED;
    Task_Create((TaskFunc)Sub_0806B734, work, 0x1801);
}

// 0x0806B734
void Sub_0806B734(struct Task *task, struct DialogEnemyPause *work)
{
    s32 pos;
    s32 index;
    struct Enemy *enemy;

    if (GameState_AreTasksStopped(work->gs) == 1)
    {
        Free(work);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(work->gs, 0x40) == 1)
        return;
    switch (work->step)
    {
    case 0:
        if (++work->timer > 30)
        {
            pos = 0;
            Sub_0806B538(work->gs, work->event, &pos);
            work->step++;
        }
        break;
    case 1:
        if (Sub_0806B850() == 1)
            work->step++;
        break;
    default:
        if (Sub_0806B850() == 0)
        {
            index = 0;
            while ((enemy = Sub_0801BC0C(&index, 138)) != NULL)
                enemy->state ^= ENEMY_STATE_DISABLED;
            index = 0;
            while ((enemy = Sub_0801BC0C(&index, 288)) != NULL)
                enemy->state ^= ENEMY_STATE_DISABLED;
            Free(work);
            Task_Destroy(task);
        }
        break;
    }
}

// 0x0806B7EC
void Sub_0806B7EC(struct GameState *gs, const struct DialogEvent *event)
{
    Sub_0806B810(gs, event->id);
    Sub_0806B884()->timer = 30;
}

// 0x0806B800
void Sub_0806B800(s32 timer)
{
    Sub_0806B884()->timer = timer;
}

// 0x0806B810
void Sub_0806B810(struct GameState *gs, s32 id)
{
    Sub_0806B3BC(gs, id, DIALOG_KIND_A);
}

// 0x0806B820
void Sub_0806B820(struct GameState *gs, s32 id)
{
    Sub_0806B3BC(gs, id, DIALOG_KIND_B);
}

// 0x0806B830
void Sub_0806B830(struct GameState *gs, const struct DialogScript *list, u8 index)
{
    Sub_0806B3BC(gs, index, DIALOG_KIND_LIST);
    Sub_0806B884()->script = &list[index];
}

// 0x0806B850
s32 Sub_0806B850(void)
{
    return gUnk_02036064 != NULL;
}

// 0x0806B864
bool32 Sub_0806B864(void)
{
    return gUnk_02036064 != NULL;
}

// 0x0806B878
void Sub_0806B878(struct DialogTask *work)
{
    gUnk_02036064 = work;
}

// 0x0806B884
struct DialogTask *Sub_0806B884(void)
{
    return gUnk_02036064;
}
