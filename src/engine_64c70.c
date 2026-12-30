#include "engine_64c70.h"

extern s32 Player_GetDrillGear(struct GameState *gs);
extern void RumbleMgr_Disable(void);
extern void RumbleMgr_Enable(void);
extern void RumbleMgr_StartPattern(u16 flagMask, u16 duration);
extern void Sub_0800CCA4(struct GameState *gs, u32 roomId, u32 warpId, void *pos, void *callback);
extern void Sub_0800E2A8(struct GameState *gs, const struct MapOffset *pos);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern bool32 Sub_08010BE0(void);
extern void Sub_08011728(struct GameState *gs, s16 *outX, s16 *outY);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_08011BA8(struct GameState *gs, s32 *out);
extern u32 Sub_08011ED4(u32 index, u32 flag);
extern u16 Sub_08015EDC(struct MapLayer *layer, s16 x, s16 y);
extern s32 Sub_080175A8(struct GameState *gs);
extern s32 Sub_080176D8(struct GameState *gs);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08017C88(struct GameState *gs, s32 hidden);
extern void Sub_08017E60(struct GameState *gs, s32 value);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08019084(u32 mask, s8 speed, u8 startY, u8 endY, u16 color);
extern void Sub_08019950(u32 mask, u8 level, u32 color);
extern void Sub_08019B54(s32 arg);
extern u8 Sub_08019B88(void);
extern void Sub_0801D8D4(void);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern bool8 Sub_08029F68(void);
extern void Sub_08030190(struct GameState *gs, s16 x, s16 y);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);
extern void Sub_08038EF8(u32 enabled);
extern void Sub_0806763C(struct GameState *gs, s32 mode, s32 arg2);
extern void Sub_080762F8(struct GameState *gs, u32 music);
extern void Sub_080EDB80(struct GameState *gs, s32 arg1, s32 arg2);
extern void Sub_080EDBA8(void);
extern void Sub_080EDBD0(s32 arg);

// 0x08064C70
s32 Sub_08064C70(struct GameState *gs, s16 x, s16 y)
{
    u16 pos = Sub_08015EDC((struct MapLayer *)gs->mapSize, x, y);

    return gBlockDurability[((struct MapLayer *)gs->mapSize)->map->attributes[pos]];
}

// 0x08064CA0
void Sub_08064CA0(struct StoryEvent *event)
{
    struct EnemySpawn spawn;
    s16 x;
    s16 y;
    s32 iter;
    u32 index;

    iter = 0;
    index = Sub_08012310(event->gs, 0x94, &iter, 0, 0);
    if (index != 0xFF)
    {
        Sub_08012710(event->gs, index, &spawn);
        event->goalPos.x = spawn.x;
        event->goalPos.y = spawn.y;
    }
    iter = 0;
    index = Sub_08012310(event->gs, 0x37, &iter, 0, 0);
    if (index != 0xFF)
        event->objectIndex = index;
    Sub_08011728(event->gs, &x, &y);
    event->goalRect.left = event->goalPos.x - 0x40;
    event->goalRect.right = event->goalPos.x - 0x28;
    event->goalRect.bottom = y;
    event->goalRect.top = y - 0x40;
}

// 0x08064D1C
bool32 Sub_08064D1C(s32 typeId)
{
    s32 pos = 0;
    struct Enemy *enemy = Sub_0801BC0C(&pos, typeId);

    if (enemy == NULL || enemy->hitPoints == enemy->maxHitPoints)
        return FALSE;
    return TRUE;
}

// 0x08064D54
bool32 Sub_08064D54(struct StoryEvent *event)
{
    if (!Sub_0800CFA0(event->gs, event->goalPos.x, event->goalPos.y)
     || !Sub_0800CFA0(event->gs, event->goalPos.x, event->goalPos.y - 0x20)
     || !Sub_0800CFA0(event->gs, event->goalPos.x, event->goalPos.y - 0x40))
        return TRUE;
    return FALSE;
}

// 0x08064DA4
bool32 Sub_08064DA4(struct StoryEvent *event)
{
    struct MapRect rect;

    Sub_0802E57C(event->gs, &rect);
    return Sub_08012D78(&rect, &event->goalRect);
}

// 0x08064DC4
bool32 Sub_08064DC4(struct StoryEvent *event, s32 *success)
{
    switch (event->timer)
    {
    case 0:
        if (Sub_080175A8(event->gs) != 2)
            event->timer++;
        break;
    case 1:
        if (Sub_080176D8(event->gs) == 4)
        {
            Sub_08029E54(0x106);
            Sub_08066D30(2);
            event->tryCount = 0;
            event->timer = 0;
            *success = TRUE;
            return TRUE;
        }
        if (Sub_080175A8(event->gs) == 2)
        {
            Sub_08066D30(3);
            Sub_08029E54(0x107);
            if (++event->tryCount == 3)
            {
                event->tryCount = 0;
                event->timer = 0;
                *success = FALSE;
                return TRUE;
            }
            event->timer = 0;
        }
        break;
    }
    return FALSE;
}

// 0x08064E48
u32 Sub_08064E48(struct StoryEvent *event)
{
    switch (event->timer)
    {
    case 0:
        if (Sub_080175A8(event->gs) != 2)
            event->timer++;
        break;
    case 1:
        if (Player_GetDrillGear(event->gs) == 1)
        {
            event->timer = 2;
        }
        else if (Sub_080175A8(event->gs) == 2)
        {
            Sub_08066D30(3);
            Sub_08029E54(0x107);
            if (++event->tryCount == 3)
            {
                event->tryCount = 0;
                event->timer = 0;
                return 1;
            }
            event->timer = 0;
        }
        break;
    case 2:
        if (Sub_080176D8(event->gs) == 8)
        {
            Sub_08029E54(0x106);
            Sub_08066D30(2);
            event->tryCount = 0;
            event->timer = 0;
            return 3;
        }
        if (Sub_080175A8(event->gs) == 2)
        {
            Sub_08066D30(3);
            Sub_0802A0B0(0xC6);
            Sub_08029E54(0x107);
            event->tryCount = 0;
            event->timer = 0;
            return 2;
        }
        break;
    }
    return 0;
}

// 0x08064F10
void Sub_08064F10(struct StoryEvent *event, s32 state)
{
    event->state = state;
    event->timer = 0;
}

// 0x08064F18
void Sub_08064F18(struct StoryEvent *event, s32 scene)
{
    event->scene = scene;
    event->state = 0;
    event->timer = 0;
}

// 0x08064F24
bool32 Sub_08064F24(struct StoryEvent *event, u32 duration)
{
    if (++event->timer >= duration)
    {
        event->timer = 0;
        return TRUE;
    }
    return FALSE;
}

// 0x08064F40
void Sub_08064F40(struct StoryEvent *event, const struct DialogCmd *cmds, s32 nextState)
{
    Sub_08064C14(event->gs, cmds, &event->dialogResult, event->skippable);
    event->dialogActive = TRUE;
    event->dialogResult = 0;
    event->nextState = nextState;
}

// 0x08064F68
bool32 Sub_08064F68(struct StoryEvent *event)
{
    if (event->dialogActive == TRUE)
    {
        if (event->dialogResult == 1)
        {
            event->dialogActive = FALSE;
            event->state = event->nextState;
            return TRUE;
        }
        else if (event->dialogResult == 2)
        {
            event->dialogActive = FALSE;
            event->state = event->nextState;
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

// 0x08064F98
void Sub_08064F98(struct StoryEvent *event)
{
    if (event->skippable)
        Sub_080EDB80(event->gs, 12, 0x19C);
}

// 0x08064FB4
bool32 Sub_08064FB4(struct StoryEvent *event)
{
    struct KeyState *keys = Input_GetKeyState();

    if (event->skippable && (keys->pressed & 8))
        return TRUE;
    return FALSE;
}

// 0x08064FDC
void Sub_08064FDC(struct StoryEvent *event)
{
    if (event->skippable)
        Sub_080EDBA8();
}

// 0x08064FF0
void Sub_08064FF0(struct StoryEvent *event, s32 arg1)
{
    if (event->skippable)
        Sub_080EDBD0(arg1);
}

// 0x08065004
void Sub_08065004(struct StoryEvent *event)
{
    Sub_0801A004();
    Sub_08019950(-1, 16, 0);
}

// 0x0806501C
bool32 Sub_0806501C(struct StoryEvent *event)
{
    switch (event->timer)
    {
    case 0:
        event->fadeLevel = 16;
        event->timer = 1;
        break;
    case 1:
        event->fadeLevel -= 2;
        Sub_08019950(-1, event->fadeLevel, 0);
        if (event->fadeLevel == 0)
            return TRUE;
        break;
    }
    return FALSE;
}

// 0x0806505C
bool32 Sub_0806505C(struct GameState *gs)
{
    if (Sub_0800B4D0(gs, 1) || GameState_HasClearKey(gs))
        return TRUE;
    return FALSE;
}

// 0x08065080
s32 Sub_08065080(struct StoryEvent *event)
{
    Sub_08064118(event->gs, 0);
    switch (event->timer)
    {
    case 0:
        if (Sub_08064BEC(event->gs))
            event->timer++;
        break;
    case 1:
        event->timer = 2;
        break;
    case 2:
        event->gs->keys.pressed = 0x100;
        event->gs->keys.held = 0x100;
        event->timer++;
        break;
    case 3:
        event->gs->keys.pressed = 0;
        event->gs->keys.held = 0x110;
        break;
    }
    return 0;
}

// 0x080650E4
void Sub_080650E4(struct GameState *gs)
{
    struct MapOffset cam;
    struct MapOffset pos;

    Sub_080117BC(gs, &cam);
    Sub_08067400(gs, (struct Vec2s *)&pos, 0);
    pos.x = pos.x - cam.x + gs->unk16 + 1;
    pos.y = pos.y - cam.y + gs->unk18 - 1;
    Sub_0800E2A8(gs, &pos);
}

// 0x0806512C
void Sub_0806512C(struct GameState *gs)
{
    struct MapOffset center;
    struct MapOffset pos;

    Sub_08067400(gs, (struct Vec2s *)&center, 0);
    for (pos.y = center.y; pos.y <= center.y + 0x30; pos.y += 16)
    {
        for (pos.x = center.x - 0x20; pos.x <= center.x + 0x20; pos.x += 16)
            Sub_0800F9D4(gs, &pos, 0, 1);
    }
}

// 0x080651C0
void Sub_080651C0(struct StoryEvent *event)
{
    struct MapOffset playerPos;
    struct MapOffset target;
    s32 durability;

    Sub_08064118(event->gs, 0);
    switch (event->state)
    {
    case 0:
        Sub_0800B380(event->gs, 1);
        Sub_080673E0(TRUE);
        Sub_08017C88(event->gs, 1);
        Sub_08011A20(event->gs, 0);
        Sub_080650E4(event->gs);
        Sub_080117BC(event->gs, &event->breakPos);
        event->breakPos.x += 0x30;
        event->state = 1;
        break;
    case 1:
        if (!Sub_08019B88())
        {
            Sub_08064F98(event);
            GameState_ClearLockFlags(event->gs, 1);
            event->state = 2;
            event->timer = 0;
        }
        break;
    case 2:
        if (Sub_08064FB4(event))
        {
            Sub_08019084(-1, -2, 0, 16, 0);
            event->state = 8;
        }
        else
        {
            Sub_08065080(event);
            durability = Sub_0800F870(event->gs, event->breakPos.x, event->breakPos.y);
            if (!Sub_0800CFA0(event->gs, event->breakPos.x, event->breakPos.y))
            {
                Sub_08010A64(9, 0, 18, 0);
                event->state = 3;
            }
            else if (durability < Sub_08064C70(event->gs, event->breakPos.x, event->breakPos.y))
            {
                if (!Sub_08010BE0())
                    Sub_08010A64(1, 0, 1, 8);
            }
        }
        break;
    case 3:
        if (Sub_08064FB4(event))
        {
            Sub_08019084(-1, -2, 0, 16, 0);
            event->state = 8;
        }
        else
        {
            Sub_08065080(event);
            Sub_080117BC(event->gs, &playerPos);
            Sub_08067400(event->gs, (struct Vec2s *)&target, 0);
            if (playerPos.x >= target.x)
            {
                Sub_08067440(event->gs);
                Sub_0802140C(event->gs, 1);
                event->state = 4;
            }
        }
        break;
    case 4:
        if (Sub_08064FB4(event))
        {
            Sub_08019084(-1, -2, 0, 16, 0);
            event->state = 8;
        }
        else
        {
            GameState_SetLockFlags(event->gs, 0x7D);
            GameState_InitStickyLockFlags(event->gs, 0x6D);
            Sub_08064F40(event, gUnk_08330334, 6);
        }
        break;
    case 6:
        if (Sub_08064FB4(event))
        {
            Sub_08019084(-1, -2, 0, 16, 0);
            event->state = 8;
        }
        else if (Sub_08064F24(event, 2))
        {
            Sub_08011A20(event->gs, 1);
            Sub_0802140C(event->gs, 25);
            Sub_08029E54(0x1B);
            event->state = 7;
        }
        break;
    case 7:
        if (Sub_08064FB4(event))
        {
            Sub_08019084(-1, -2, 0, 16, 0);
            event->state = 8;
        }
        else
        {
            Sub_0803044C(event->gs, 0, 8);
            if (Sub_08064F24(event, 30))
            {
                Sub_08019084(-1, -2, 0, 16, 0);
                event->state = 8;
            }
        }
        break;
    case 8:
        if (!Sub_08019B88())
        {
            Sub_08064FDC(event);
            Sub_08017C88(event->gs, 0);
            Sub_0800CCA4(event->gs, 6, 0xFF, NULL, NULL);
            Sub_08064F18(event, 11);
        }
        break;
    }
}

// 0x08065434
void Sub_08065434(struct GameState *gs, u8 *savedPriority)
{
    *savedPriority = Bg_GetInfo(2, 7);
    Sub_08018E94(gUnk_083305DC, 0xB0, 0x20);
    Bg_SetAttribute(2, 7, 1);
    Bg_FillTilemapRectRaw(2, 0xB000, 0, 0, 32, 32);
    Bg_CopyTilemapBufferToVram(2);
    Bg_LoadTiles(2, gUnk_083305FC, 0x20, 0);
    Bg_ShowAndSync(2);
}

// 0x08065494
void Sub_08065494(struct GameState *gs, u8 *savedPriority)
{
    Bg_SetAttribute(2, 7, *savedPriority);
}

// 0x080654A4
void Sub_080654A4(struct StoryEvent *event)
{
    struct MapOffset pos;

    switch (event->state)
    {
    case 0:
        Sub_08064CA0(event);
        Sub_0800B380(event->gs, 1);
        Sub_080673E0(TRUE);
        Sub_08065434(event->gs, &event->savedPriority);
        GameState_SetLockFlags(event->gs, 0x7D);
        GameState_InitStickyLockFlags(event->gs, 0x7D);
        Sub_080117BC(event->gs, &pos);
        pos.y -= 0x78;
        Sub_0802140C(event->gs, 25);
        Sub_08030190(event->gs, pos.x, pos.y);
        event->state++;
        break;
    case 1:
        if (!Sub_08019B88())
        {
            Sub_08064F98(event);
            Sub_0802140C(event->gs, 25);
            Sub_08029E54(0xAB);
            Sub_08029E54(0x104);
            event->state++;
        }
        break;
    case 2:
        if (Sub_08064FB4(event))
        {
            Sub_08064F10(event, 4);
        }
        else
        {
            Sub_0802140C(event->gs, 25);
            Sub_0803044C(event->gs, 0, 8);
            Sub_080117BC(event->gs, &pos);
            if (pos.y >= event->goalRect.bottom + 0x60)
                event->state++;
        }
        break;
    case 3:
        if (Sub_08064FB4(event))
        {
            Sub_08064F10(event, 4);
        }
        else if (Sub_08064F24(event, 90) == TRUE)
        {
            RumbleMgr_StartPattern(4, 75);
            RumbleMgr_StartPattern(1, 100);
            Sub_08029E54(0x105);
            Sub_08064F10(event, 5);
        }
        break;
    case 5:
        if (Sub_08064FB4(event))
        {
            Sub_08064F10(event, 4);
        }
        else if (!Sub_08029F68() && Sub_08064F24(event, 90))
        {
            Sub_08064F40(event, gUnk_0832FBCC, 4);
        }
        break;
    case 4:
        Sub_08019084(-1, -2, 0, 16, 0);
        Sub_08064F10(event, 6);
        break;
    case 6:
        if (!Sub_08019B88())
        {
            Sub_08064FDC(event);
            Sub_08065494(event->gs, &event->savedPriority);
            MapLayer_LoadTiles((struct MapLayer *)event->gs->mapSize);
            MapLayers_Update();
            Sub_080117BC(event->gs, &pos);
            pos.y = event->goalRect.bottom;
            Sub_08030190(event->gs, pos.x, pos.y);
            Sub_08064F18(event, 2);
        }
        break;
    }
}

// 0x08065680
void Sub_08065680(struct StoryEvent *event)
{
    Sub_08017780(event->gs);
    Sub_08017C24(event->gs, 3);
    Sub_08017C24(event->gs, 0);
    Sub_08065004(event);
    Sub_08067218();
    Sub_08066D48();
    Sub_08064FDC(event);
    Sub_08066788(event->promptTask);
    MapLayer_LoadTiles((struct MapLayer *)event->gs->mapSize);
    MapLayers_Update();
    Sub_08038EF8(TRUE);
    Sub_080673E0(FALSE);
}

// 0x080656D4
void Sub_080656D4(struct StoryEvent *event)
{
    s32 success;

    Sub_08017E60(event->gs, 1);
    switch (event->state)
    {
    case 0:
    case 8:
    case 9:
        break;
    default:
        if (event->dialogResult == 2 || Sub_08064FB4(event))
        {
            Sub_08065680(event);
            Sub_08064F10(event, 8);
            return;
        }
        break;
    }
    switch (event->state)
    {
    case 0:
        Sub_08064118(event->gs, 0);
        if (Sub_08064F24(event, 30) == TRUE)
        {
            Sub_08064F98(event);
            GameState_SetLockFlags(event->gs, 0x78);
            GameState_InitStickyLockFlags(event->gs, 0x78);
            event->promptTask = Sub_080667C4(0);
            Sub_08064F40(event, gUnk_0832FE60, 1);
        }
        break;
    case 1:
        Sub_08064118(event->gs, 0x300);
        GameState_ResetLockFlags(event->gs);
        GameState_SetLockFlags(event->gs, 0x78);
        GameState_InitStickyLockFlags(event->gs, 0x78);
        Sub_0806715C(gUnk_0832F3A0);
        Sub_08064F10(event, 2);
        break;
    case 2:
        Sub_08064118(event->gs, 0x300);
        if (Sub_0806673C(event->promptTask))
        {
            Sub_08064FF0(event, 0);
            Sub_08064F10(event, 3);
        }
        break;
    case 3:
        Sub_08064118(event->gs, 0x300);
        if (Sub_08064DC4(event, &success) == TRUE)
        {
            Sub_08066764(event->promptTask);
            Sub_08064FF0(event, 1);
            if (success)
                Sub_08064F10(event, 4);
            else
                Sub_08064F10(event, 5);
        }
        break;
    case 4:
        Sub_08064118(event->gs, 0);
        if (Sub_08064F24(event, 20) == TRUE)
        {
            GameState_SetLockFlags(event->gs, 0x7F);
            Sub_08064F40(event, gUnk_0832FF44, 7);
        }
        break;
    case 5:
        Sub_08064118(event->gs, 0);
        if (Sub_08064F24(event, 10))
        {
            GameState_SetLockFlags(event->gs, 0x7F);
            Sub_08064F40(event, gUnk_0832FF14, 6);
        }
        break;
    case 6:
        if (Input_GetKeyState()->pressed & 0x303)
        {
            Sub_080671F8();
            Sub_08064F10(event, 1);
        }
        break;
    case 7:
        Sub_08064FDC(event);
        GameState_ResetLockFlags(event->gs);
        Sub_0800B380(event->gs, 0);
        Sub_08066788(event->promptTask);
        GameFlag_Set(event->gs, 0x6E);
        Sub_0800B6CC(event->gs, 5, 0);
        Sub_08064F18(event, 5);
        break;
    case 8:
        event->timer = 0;
        Sub_08064F10(event, 9);
        break;
    case 9:
        if (Sub_0806501C(event))
        {
            GameState_ResetLockFlags(event->gs);
            Sub_0800B380(event->gs, 0);
            GameFlag_Set(event->gs, 0x6E);
            Sub_08064F18(event, 5);
        }
        break;
    }
}

// 0x08065920
void Sub_08065920(struct StoryEvent *event)
{
    Sub_08017E60(event->gs, 1);
    switch (event->state)
    {
    case 0:
    case 1:
    case 11:
    case 12:
        break;
    default:
        if (event->dialogResult == 2 || Sub_08064FB4(event))
        {
            Sub_08065680(event);
            Sub_08064F10(event, 11);
            return;
        }
        break;
    }
    switch (event->state)
    {
    case 0:
        Sub_08064118(event->gs, 0);
        if (!Sub_0800B234(event->gs, 1))
        {
            Sub_0801D8D4();
            Sub_08067440(event->gs);
            Sub_08064F10(event, 1);
        }
        break;
    case 1:
        Sub_08064118(event->gs, 0);
        if (Sub_08064F24(event, 40) == TRUE)
        {
            RumbleMgr_Disable();
            Sub_08064F98(event);
            Sub_0801D8D4();
            GameState_SetLockFlags(event->gs, 0x78);
            GameState_InitStickyLockFlags(event->gs, 0x78);
            event->promptTask = Sub_080667C4(1);
            Sub_08064F40(event, gUnk_083301CC, 2);
        }
        break;
    case 2:
        Sub_08064118(event->gs, 0x300);
        if (Input_GetKeyState()->pressed & 0x303)
        {
            RumbleMgr_Enable();
            GameState_ResetLockFlags(event->gs);
            GameState_SetLockFlags(event->gs, 0x78);
            GameState_InitStickyLockFlags(event->gs, 0x78);
            Sub_080671F8();
            Sub_0806715C(gUnk_0832F9EC);
            Sub_08064F10(event, 3);
        }
        Sub_0806673C(event->promptTask);
        Sub_08064FF0(event, 0);
        break;
    case 3:
        Sub_08064118(event->gs, 0x300);
        switch (Sub_08064E48(event))
        {
        case 0:
            break;
        case 1:
            Sub_08066764(event->promptTask);
            Sub_08064FF0(event, 1);
            Sub_08064F10(event, 4);
            break;
        case 2:
            Sub_08066764(event->promptTask);
            Sub_08064FF0(event, 1);
            Sub_08064F10(event, 6);
            break;
        case 3:
            Sub_08066764(event->promptTask);
            Sub_08064FF0(event, 1);
            Sub_08064F10(event, 8);
            break;
        }
        break;
    case 4:
        Sub_08064118(event->gs, 0);
        if (Sub_08064F24(event, 30) == TRUE)
            Sub_08064F10(event, 5);
        break;
    case 5:
        if (!Sub_0800B234(event->gs, 1) && Sub_08064BEC(event->gs) == TRUE)
        {
            GameState_SetLockFlags(event->gs, 0x7F);
            Sub_08064F40(event, gUnk_08330154, 2);
        }
        break;
    case 6:
        Sub_08064118(event->gs, 0);
        if (Sub_08064F24(event, 30) == TRUE)
            Sub_08064F10(event, 7);
        break;
    case 7:
        if (!Sub_0800B234(event->gs, 1) && Sub_08064BEC(event->gs) == TRUE)
        {
            GameState_SetLockFlags(event->gs, 0x7F);
            Sub_08064F40(event, gUnk_08330190, 2);
        }
        break;
    case 8:
        Sub_08064118(event->gs, 0x300);
        if (Sub_080175A8(event->gs) == 2)
            Sub_08064F10(event, 9);
        break;
    case 9:
        Sub_08064118(event->gs, 0);
        if (Sub_08064F24(event, 10) == TRUE)
        {
            GameState_SetLockFlags(event->gs, 0x7F);
            Sub_08064F40(event, gUnk_0833022C, 10);
        }
        break;
    case 10:
        GameState_ResetLockFlags(event->gs);
        Sub_0800B380(event->gs, 0);
        Sub_0800B52C(event->gs, 0);
        Sub_0800B6CC(event->gs, 6, 0);
        Sub_08064FDC(event);
        Sub_08066788(event->promptTask);
        Sub_08064F18(event, 9);
        break;
    case 11:
        event->timer = 0;
        RumbleMgr_Enable();
        Sub_08064F10(event, 12);
        break;
    case 12:
        if (Sub_0806501C(event))
        {
            GameState_ResetLockFlags(event->gs);
            Sub_0800B380(event->gs, 0);
            Sub_0800B52C(event->gs, 0);
            Sub_08064F18(event, 9);
        }
        break;
    }
}

// 0x08065C3C
void Sub_08065C3C(struct StoryEvent *event)
{
    Sub_08064FDC(event);
    GameState_ResetLockFlags(event->gs);
    Sub_080673E0(FALSE);
    Sub_0806763C(event->gs, 0, 0);
    Sub_0800B380(event->gs, 0);
    if (event->gs->unkEF && event->gs->unkF0)
        Sub_080762F8(event->gs, 0x14F);
    else
        Sub_080762F8(event->gs, 0x151);
}

// 0x08065C9C
void Sub_08065C9C(struct StoryEvent *event)
{
    struct MapOffset warpPos;

    switch (event->state)
    {
    case 0:
        Sub_08019B54(TRUE);
        GameState_ResetLockFlags(event->gs);
        GameState_SetLockFlags(event->gs, 1);
        Sub_080117BC(event->gs, &event->resumePos);
        event->resumePos.x -= 20;
        warpPos.x = event->gs->unk16 - 21;
        warpPos.y = event->gs->unk18;
        Sub_0800E2A8(event->gs, &warpPos);
        Sub_08064F10(event, 1);
        break;
    case 1:
        Sub_08064F98(event);
        GameState_SetLockFlags(event->gs, 0x7D);
        GameState_InitStickyLockFlags(event->gs, 0x7D);
        Sub_08064F40(event, gUnk_0832FC14, 2);
        break;
    case 2:
        if (event->dialogResult == 2)
        {
            Sub_08065004(event);
            Sub_08064F10(event, 3);
        }
        else
        {
            Sub_08065C3C(event);
            Sub_0800B4F0(event->gs, 1);
            Sub_08064F18(event, 3);
        }
        break;
    case 3:
        Sub_0802140C(event->gs, 0x4D);
        Sub_08030190(event->gs, event->resumePos.x, event->resumePos.y);
        event->timer = 0;
        Sub_08064F10(event, 4);
        break;
    case 4:
        if (Sub_0806501C(event))
        {
            Sub_08065C3C(event);
            Sub_08064F18(event, 3);
        }
        break;
    }
}

// 0x08065DD0
void Sub_08065DD0(struct StoryEvent *event)
{
    switch (event->state)
    {
    case 0:
        Sub_08064118(event->gs, 0);
        if (Sub_08064F24(event, 60) == TRUE)
        {
            GameFlag_Set(event->gs, 0x71);
            GameState_SetLockFlags(event->gs, 0x78);
            GameState_InitStickyLockFlags(event->gs, 0x78);
            event->skippable = FALSE;
            Sub_08064F40(event, gUnk_0832FF98, 1);
        }
        break;
    case 1:
        GameState_ResetLockFlags(event->gs);
        Sub_0800B380(event->gs, 0);
        Sub_08064F18(event, 11);
        break;
    }
}

// 0x08065E40
void Sub_08065E40(struct StoryEvent *event)
{
    switch (event->state)
    {
    case 0:
        event->skippable = Sub_0800B6CC(event->gs, 5, 2) | GameState_HasClearKey(event->gs);
        if (event->gs->unkEF && event->gs->unkF0)
        {
            GameFlag_Set(event->gs, 0x6E);
            Sub_08064F18(event, 5);
        }
        else
        {
            Sub_08064F10(event, 1);
        }
        break;
    case 1:
        if (Sub_08064DA4(event) == TRUE && !Sub_0800B234(event->gs, 1))
        {
            Sub_0800B380(event->gs, 1);
            event->waitFlag = 0xFF;
            Sub_08017780(event->gs);
            Sub_08017C24(event->gs, 3);
            Sub_08017C24(event->gs, 0);
            Sub_08011BA8(event->gs, &event->waitFlag);
            Sub_08064F10(event, 2);
        }
        break;
    case 2:
        if (event->waitFlag != 0)
            Sub_08064F18(event, 4);
        break;
    }
}

// 0x08065F08
void Sub_08065F08(struct StoryEvent *event)
{
    if (Sub_08064D54(event) == TRUE && !Sub_0800B234(event->gs, 1))
    {
        Sub_0800B380(event->gs, 1);
        Sub_08064F18(event, 6);
    }
}

// 0x08065F38
void Sub_08065F38(struct StoryEvent *event)
{
    switch (event->state)
    {
    case 0:
        Sub_08064CA0(event);
        event->state++;
        break;
    case 1:
        if (event->gs->unkEF == 1)
        {
            Sub_0800B380(event->gs, 1);
            Sub_08064F18(event, 8);
        }
        break;
    }
}

// 0x08065F78
void Sub_08065F78(struct StoryEvent *event)
{
    s32 iter = 0;

    if (Sub_0800B490(event->gs, 1))
    {
        Sub_08064F18(event, 11);
    }
    else if (Sub_08011ED4(Sub_08012310(event->gs, 0xE0, &iter, 0, 1), 2) && !Sub_0800B234(event->gs, 1))
    {
        Sub_0800B380(event->gs, 1);
        Sub_08064F18(event, 10);
    }
}

// 0x08065FD8
void Sub_08065FD8(struct StoryEvent *event)
{
    s32 pos;

    switch (event->state)
    {
    case 0:
        pos = 0;
        if (Sub_0801BC0C(&pos, 0xE0) == NULL)
            Sub_08064F10(event, 1);
        break;
    case 1:
        Sub_08064118(event->gs, 0);
        if (Sub_08064F24(event, 30))
        {
            GameState_ResetLockFlags(event->gs);
            GameState_SetLockFlags(event->gs, 0x78);
            GameState_InitStickyLockFlags(event->gs, 0x78);
            event->skippable = FALSE;
            Sub_08064F40(event, gUnk_083302C8, 2);
        }
        break;
    case 2:
        GameFlag_Set(event->gs, 0x6F);
        GameState_ResetLockFlags(event->gs);
        Sub_0800B380(event->gs, 0);
        Sub_08064F18(event, 11);
        break;
    }
}

// 0x08066078
void Sub_08066078(struct StoryEvent *event)
{
    event->finished = TRUE;
}

// 0x08066080
void Sub_08066080(struct Task *task, void *arg)
{
    struct StoryEvent *event = arg;

    if (GameState_AreTasksStopped(event->gs))
    {
        Free(arg);
        Task_Destroy(task);
    }
    else if (!Sub_08064F68(event))
    {
        gUnk_0833057C[event->scene].func(event);
        if (event->finished)
        {
            Free(event);
            Task_Destroy(task);
        }
    }
}

// 0x080660D8
bool32 Sub_080660D8(void)
{
    struct Task *task = Task_FindByFunc(Sub_08066080);

    if (task != NULL)
    {
        struct StoryEvent *event = Task_GetArg(task);

        if (event->scene == 4 || event->scene == 8)
            return TRUE;
    }
    return FALSE;
}
