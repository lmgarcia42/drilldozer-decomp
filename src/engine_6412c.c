#include "engine_6412c.h"

extern u8 Sub_080118A8(struct GameState *gs);
extern void Sub_08011728(struct GameState *gs, s16 *outX, s16 *outY);
extern s32 Sub_080175A8(struct GameState *gs);
extern void Sub_08017BB0(struct GameState *gs);
extern s32 Sub_08017DE4(struct GameState *gs);
extern void Sub_08019084(u32 mask, s8 speed, u8 startY, u8 endY, u16 color);
extern void Sub_08019B54(s32 arg);
extern u8 Sub_08019B88(void);
extern u8 Sub_080213D4(struct GameState *gs);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_080225C8(struct GameState *gs);
extern void Sub_0802268C(struct GameState *gs);
extern void Sub_08029B20(u16 song);
extern bool8 Sub_08029F68(void);
extern s32 Sub_0802BBF8(struct GameState *gs);
extern void Sub_0802BC14(struct GameState *gs, s32 delta);
extern void Sub_0806512C(struct GameState *gs);
extern void Sub_0806D59C(struct GameState *gs, s32 cmd, const void *arg);
extern s32 Sub_0806D5F8(struct GameState *gs);
extern void Sub_0806D8DC(struct GameState *gs);
extern void Sub_0807C584(u8 id, u16 x, u16 y, u8 arg3, s32 spacing, s32 count);
extern void Sub_0807C6CC(u8 id);
extern void Sub_0807C704(u8 id, u8 arg1);
extern void Sub_0807C724(u8 id, u8 cursor);

// 0x0806412C
s32 Sub_0806412C(struct DialogScript *script)
{
    switch (script->step)
    {
    case 0:
        script->sceneActive = TRUE;
        Sub_08066CAC(script->gs, script->sceneBg, script->scenePalette);
        script->step++;
        break;
    case 1:
        if (Sub_08066D00() == 1)
            Sub_08064B10(script);
        break;
    }
    return FALSE;
}

// 0x08064174
s32 Sub_08064174(struct DialogScript *script)
{
    switch (script->step)
    {
    case 0:
        Sub_08066D1C();
        script->step++;
        break;
    case 1:
        if (Sub_08066D00() == 3)
        {
            script->sceneActive = FALSE;
            Sub_08064B10(script);
        }
        break;
    }
    return FALSE;
}

// 0x080641B0
s32 Sub_080641B0(struct DialogScript *script)
{
    script->finished++;
    Sub_08064B10(script);
    return FALSE;
}

// 0x080641C4
s32 Sub_080641C4(struct DialogScript *script)
{
    if (script->cmd->arg1 == 2)
        script->playerScripted = TRUE;
    else if (script->cmd->arg1 == 3)
        script->playerScripted = FALSE;
    Sub_0806D59C(script->gs, script->cmd->arg1, (const void *)script->cmd->arg2);
    Sub_08064B10(script);
    return FALSE;
}

// 0x08064200
s32 Sub_08064200(struct DialogScript *script)
{
    if (Sub_0806D5F8(script->gs) == 1)
        Sub_08064B10(script);
    return FALSE;
}

// 0x0806421C
s32 Sub_0806421C(struct DialogScript *script)
{
    switch (script->step)
    {
    case 0:
        if (script->cmd->arg1 == 2)
            script->playerScripted = TRUE;
        else if (script->cmd->arg1 == 3)
            script->playerScripted = FALSE;
        Sub_0806D59C(script->gs, script->cmd->arg1, (const void *)script->cmd->arg2);
        script->step++;
        break;
    case 1:
        if (Sub_0806D5F8(script->gs) == 1)
            Sub_08064B10(script);
        break;
    }
    return FALSE;
}

// 0x08064274
s32 Sub_08064274(struct DialogScript *script)
{
    s32 anim = script->cmd->arg1;

    Sub_0802140C(script->gs, anim);
    Sub_08064B10(script);
    return FALSE;
}

// 0x08064290
s32 Sub_08064290(struct DialogScript *script)
{
    s32 anim = script->cmd->arg1;

    switch (script->step)
    {
    case 0:
        Sub_0802140C(script->gs, anim);
        script->step++;
        break;
    case 1:
        if (Sub_080213D4(script->gs) == 1)
            Sub_08064B10(script);
        break;
    }
    return FALSE;
}

// 0x080642D0
s32 Sub_080642D0(struct DialogScript *script)
{
    u32 visible = script->cmd->arg1;

    Sub_08063C80(visible == 0);
    if (script->keys->pressed & 3)
    {
        Sub_08063C80(TRUE);
        Sub_08064B10(script);
    }
    return FALSE;
}

// 0x08064308
s32 Sub_08064308(struct DialogScript *script)
{
    const struct DialogLayout *layout = &gUnk_0832EEF8[script->cmd->arg1];

    switch (script->step)
    {
    case 0:
        Sub_080622EC(FALSE, script->bg, 0, &script->win);
        Sub_08062408(layout->frameStyle, script->paletteSlot);
        Sub_080623A8(layout->left, layout->top, layout->width, layout->height, 13);
        Sub_08062430(1);
        script->step++;
        break;
    case 1:
        if (Sub_080624F4())
            script->step++;
        break;
    case 2:
        if (Sub_08062700())
        {
            Sub_08063B64(layout->arrowX, layout->arrowY, 2);
            Sub_08063C80(TRUE);
            Sub_08063E10(16, 12, layout->portraitId, 14);
            script->showArrow = TRUE;
            script->skipDelay = FALSE;
            if (layout->portraitId == 0xFF)
            {
                Sub_08063FA0(TRUE);
                Sub_08064B10(script);
            }
            else
            {
                Sub_08063E38(layout->portraitId, 14);
                script->step++;
            }
        }
        break;
    case 3:
        if (!Sub_0806403C())
            Sub_08064B10(script);
        break;
    }
    return FALSE;
}

// 0x080643E8
s32 Sub_080643E8(struct DialogScript *script)
{
    switch (script->step)
    {
    case 0:
        Sub_08063FA0(TRUE);
        Sub_08063C80(TRUE);
        Sub_08062AB8(script->win.windowId);
        Sub_08063F74();
        Sub_08064020();
        Sub_08063CE8();
        script->showArrow = FALSE;
        script->skipDelay = FALSE;
        script->step++;
        break;
    case 1:
        if (Sub_08062760())
            script->step++;
        break;
    case 2:
        if (Sub_080627D4())
            Sub_08064B10(script);
        break;
    }
    return FALSE;
}

// 0x08064454
s32 Sub_08064454(struct DialogScript *script)
{
    const struct DialogLayout *layout = &gUnk_0832EEF8[script->cmd->arg1];

    switch (script->step)
    {
    case 0:
        Sub_08062AB8(script->win.windowId);
        Sub_08063F74();
        Sub_08063E38(layout->portraitId, 14);
        script->step++;
        break;
    case 1:
        if (!Sub_0806403C())
        {
            script->skipDelay = FALSE;
            Sub_08064B10(script);
        }
        break;
    }
    return FALSE;
}

// 0x080644AC
s32 Sub_080644AC(struct DialogScript *script)
{
    const u8 *str = (const u8 *)script->cmd->arg1;
    u32 mode = script->cmd->arg2;

    switch (script->step)
    {
    case 0:
        Sub_080627BC();
        script->delayTimer = 0;
        script->step++;
    case 1:
        script->delayTimer++;
        if (!script->skipDelay || script->delayTimer > 4)
            script->step++;
        break;
    case 2:
        if (Sub_080627A0(str))
        {
            Sub_08063C80(mode == 0);
            script->step++;
        }
        break;
    case 3:
        if (script->keys->pressed & 3)
        {
            if (mode == 1)
            {
                script->skipDelay = TRUE;
                Sub_08029E54(0x128);
            }
            Sub_08063C80(TRUE);
            Sub_08064B10(script);
        }
        break;
    }
    return FALSE;
}

// 0x0806454C
s32 Sub_0806454C(struct DialogScript *script)
{
    const u8 *str = (const u8 *)script->cmd->arg1;

    switch (script->step)
    {
    case 0:
        Sub_080627BC();
        script->delayTimer = 0;
        script->step++;
    case 1:
        script->delayTimer++;
        if (!script->skipDelay || script->delayTimer > 5)
            script->step++;
        break;
    case 2:
        if (Sub_080627A0(str))
        {
            script->skipDelay = TRUE;
            Sub_08063C80(TRUE);
            Sub_08064B10(script);
        }
        break;
    }
    return FALSE;
}

// 0x080645C0
s32 Sub_080645C0(struct DialogScript *script)
{
    if (++script->step > script->cmd->arg1)
        Sub_08064B10(script);
    return FALSE;
}

// 0x080645E0
s32 Sub_080645E0(struct DialogScript *script)
{
    switch (script->step)
    {
    case 0:
        script->gs->keys.pressed = 0x100;
        script->gs->keys.held = 0;
        script->step++;
        break;
    case 1:
        script->gs->keys.pressed = 0;
        script->gs->keys.held = 0x100;
        if (Sub_080175A8(script->gs) != 2)
            script->step++;
        break;
    case 2:
        script->gs->keys.pressed = 0;
        script->gs->keys.held = 0x100;
        if (Sub_080175A8(script->gs) == 2)
        {
            Sub_08064B10(script);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// 0x08064654
s32 Sub_08064654(struct DialogScript *script)
{
    switch (script->step)
    {
    case 0:
        script->gs->keys.pressed = 0;
        script->gs->keys.held = 0;
        script->step++;
        break;
    case 1:
        script->gs->keys.pressed = 0x100;
        script->gs->keys.held = 0x100;
        script->step++;
        break;
    case 2:
        script->gs->keys.pressed = 0;
        script->gs->keys.held = 0x100;
        if (Sub_08017DE4(script->gs) == 3)
        {
            Sub_08064B10(script);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// 0x080646B0
s32 Sub_080646B0(struct DialogScript *script)
{
    switch (script->step)
    {
    case 0:
        script->gs->keys.pressed = 0;
        script->gs->keys.held = 0;
        script->step++;
        break;
    case 1:
        script->gs->keys.pressed = 0x100;
        script->gs->keys.held = 0x100;
        script->step++;
        break;
    default:
        script->gs->keys.pressed = 0;
        script->gs->keys.held = 0x100;
        if (Sub_080175A8(script->gs) == 2)
        {
            Sub_08064B10(script);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// 0x08064700
s32 Sub_08064700(struct DialogScript *script)
{
    GameState_SetLockFlags(script->gs, script->cmd->arg1);
    Sub_08064B10(script);
    return TRUE;
}

// 0x0806471C
s32 Sub_0806471C(struct DialogScript *script)
{
    GameState_ClearLockFlags(script->gs, script->cmd->arg1);
    Sub_08064B10(script);
    return TRUE;
}

// 0x08064738
s32 Sub_08064738(struct DialogScript *script)
{
    Sub_08019084(-1, script->cmd->arg1, 16, 0, 0);
    Sub_08019B54(FALSE);
    Sub_08064B10(script);
    return TRUE;
}

// 0x0806476C
s32 Sub_0806476C(struct DialogScript *script)
{
    if (!Sub_08019B88())
        Sub_08064B10(script);
    return FALSE;
}

// 0x08064788
s32 Sub_08064788(struct DialogScript *script)
{
    script->cmd = (const struct DialogCmd *)script->cmd->arg1;
    return TRUE;
}

// 0x08064794
s32 Sub_08064794(struct DialogScript *script)
{
    switch (script->step)
    {
    case 0:
        if (script->cmd->arg1 != 0)
            Sub_08029E54(script->cmd->arg1);
        if (script->cmd->arg2 != 0)
            Sub_08064B10(script);
        else
            script->step++;
        break;
    case 1:
        if (!Sub_08029F68())
            Sub_08064B10(script);
        break;
    }
    return FALSE;
}

// 0x080647E4
s32 Sub_080647E4(struct DialogScript *script)
{
    s16 x;
    s16 y;
    struct { s32 x; s32 y; } pos;

    Sub_08011728(script->gs, &x, &y);
    pos.x = x - 20;
    pos.y = y - 13;
    Sub_0806D59C(script->gs, 4, &pos);
    Sub_08064B10(script);
    return FALSE;
}

// 0x08064824
s32 Sub_08064824(struct DialogScript *script)
{
    switch (script->step)
    {
    case 0:
        Sub_08067108(script->bg, 0, script->paletteSlot);
        script->step++;
        break;
    case 1:
        if (Sub_080671AC() == 1)
            Sub_08064B10(script);
        break;
    }
    return FALSE;
}

// 0x08064864
s32 Sub_08064864(struct DialogScript *script)
{
    switch (script->step)
    {
    case 0:
        Sub_0806719C();
        script->step++;
        break;
    case 1:
        if (Sub_080671AC() == 0)
            Sub_08064B10(script);
        break;
    }
    return FALSE;
}

// 0x08064898
s32 Sub_08064898(struct DialogScript *script)
{
    if (script->cmd->arg2 != 0)
        Sub_0806715C((const void *)script->cmd->arg1);
    else
        Sub_08067170((const void *)script->cmd->arg1);
    Sub_08064B10(script);
    return FALSE;
}

// 0x080648C0
s32 Sub_080648C0(struct DialogScript *script)
{
    if (Sub_080671AC() == 1)
        Sub_08064B10(script);
    return FALSE;
}

// 0x080648DC
s32 Sub_080648DC(struct DialogScript *script)
{
    switch (script->step)
    {
    case 0:
        Sub_080671CC();
        script->showArrow = TRUE;
        script->step++;
        break;
    case 1:
        if (script->keys->pressed & 3)
        {
            Sub_08029E54(0x128);
            Sub_080671F8();
            script->showArrow = FALSE;
            Sub_08064B10(script);
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// 0x08064934
s32 Sub_08064934(struct DialogScript *script)
{
    Sub_080671CC();
    Sub_08064B10(script);
    return TRUE;
}

// 0x0806494C
s32 Sub_0806494C(struct DialogScript *script)
{
    Sub_08067374(script->gs, 0, 12, script->cmd->arg1, script->cmd->arg2);
    Sub_08064B10(script);
    return FALSE;
}

// 0x08064974
s32 Sub_08064974(struct DialogScript *script)
{
    s32 cost;

    switch (script->step)
    {
    case 0:
        Sub_0806380C(gUnk_08345950, gUnk_0834595C);
        Sub_08063908();
        Sub_0807C584(0, 12, 84, 0, 16, 2);
        Sub_0807C704(0, 0);
        Sub_080225C8(script->gs);
        script->choiceCursor = 0;
        script->step++;
        break;
    case 1:
        if (script->keys->pressed & 1)
        {
            if (script->choiceCursor == 1)
            {
                Sub_08029E54(0x126);
                gUnk_02035884 = 1;
            }
            else
            {
                cost = !GameState_HasClearKey(script->gs) ? 50 : 10;
                if (Sub_0802BBF8(script->gs) >= cost)
                {
                    Sub_08029B20(0xB7);
                    Sub_0802BC14(script->gs, -cost);
                    Sub_0802268C(script->gs);
                    gUnk_02035884 = 0;
                }
                else
                {
                    gUnk_02035884 = 2;
                    Sub_08029E54(0x126);
                }
            }
            Sub_0807C704(0, 1);
            script->step++;
        }
        else if (script->keys->pressed & 0xC0)
        {
            Sub_08029E54(0x128);
            script->choiceCursor ^= 1;
        }
        else if (script->keys->pressed & 2)
        {
            Sub_08029E54(0x128);
            script->choiceCursor = 1;
        }
        Sub_0807C724(0, script->choiceCursor);
        break;
    case 2:
        Sub_0807C6CC(0);
        Sub_08063A38();
        script->step++;
        break;
    case 3:
        switch (gUnk_02035884)
        {
        case 0:
            script->cmd = (const struct DialogCmd *)script->cmd->arg1;
            break;
        case 2:
            script->cmd = gUnk_0832EF60;
            break;
        default:
            script->cmd = (const struct DialogCmd *)script->cmd->arg2;
            break;
        }
        script->step = 0;
        return TRUE;
    }
    return FALSE;
}

// 0x08064AEC
s32 Sub_08064AEC(struct DialogScript *script)
{
    Sub_0806512C(script->gs);
    MapLayers_Update();
    Sub_08029E54(0x81);
    Sub_08064B10(script);
    return FALSE;
}

// 0x08064B10
void Sub_08064B10(struct DialogScript *script)
{
    script->cmd++;
    script->step = 0;
}

// 0x08064B1C
s32 Sub_08064B1C(struct DialogScript *script)
{
    return gUnk_0833046C[script->cmd->op].func(script);
}

// 0x08064B38
void Sub_08064B38(struct Task *task, struct DialogScript *script)
{
    script->keys = Input_GetKeyState();
    if (script->skippable && (script->keys->pressed & 8))
    {
        Sub_0806D59C(script->gs, 11, gUnk_0832FBC8);
        Sub_0806405C();
        Sub_08067338();
        if (script->playerScripted)
            Sub_0806D8DC(script->gs);
        if (script->result != NULL)
            *script->result = 2;
        Sub_08017BB0(script->gs);
        GameState_ClearLockFlags(script->gs, 0x10);
        Task_DestroyWithData(task);
        return;
    }
    Sub_08064118(script->gs, script->keyMask);
    switch (script->finished)
    {
    case 0:
        while (Sub_08064B1C(script))
            ;
        break;
    case 1:
        if (script->result != NULL)
            *script->result = 1;
        Sub_08017BB0(script->gs);
        GameState_ClearLockFlags(script->gs, 0x10);
        Task_DestroyWithData(task);
        return;
    }
    if (script->showArrow == TRUE)
    {
        Sub_08063FBC();
        Sub_08063C9C();
    }
}

// 0x08064BEC
bool32 Sub_08064BEC(struct GameState *gs)
{
    s32 gear = Sub_080118A8(gs);

    if (gear <= 1 && Sub_080175A8(gs) == 2)
        return TRUE;
    return FALSE;
}

// 0x08064C14
void Sub_08064C14(struct GameState *gs, const struct DialogCmd *cmds, s32 *result, u32 skippable)
{
    struct DialogScript *script = Task_GetArg(Task_CreateWithData((TaskFunc)Sub_08064B38, sizeof(struct DialogScript), 0x1800));
    s32 noResult = FALSE;

    script->finished = 0;
    script->step = 0;
    script->gs = gs;
    script->cmd = cmds;
    script->showArrow = FALSE;
    script->result = result;
    if (result == NULL)
        noResult = TRUE; /* FAKEMATCH: unused flag, the original has a dead branch here */
    script->keyMask = 0;
    script->bg = 0;
    script->paletteSlot = 12;
    script->sceneBg = 2;
    script->scenePalette = 11;
    script->skippable = skippable;
}
