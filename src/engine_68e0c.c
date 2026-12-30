#include "engine_68e0c.h"

// External subroutines (mapped via build/w29/ext_funcs.s or linked modules)
extern void RumbleMgr_StartPattern(u16 flagMask, u16 duration);
extern void Sub_0800CCA4(struct GameState *gs, u32 roomId, u32 warpId, void *pos, void *callback);
extern void Sub_0800E044(struct GameState *gs, struct Vec2s *out);
extern void Sub_08011728(struct GameState *gs, s16 *outX, s16 *outY);
extern void Sub_080118BC(struct GameState *gs, u32 hide);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08019084(u32 mask, s8 speed, u8 startY, u8 endY, u16 color);
extern void Sub_08019950(u32 mask, s32 level, u32 color);
extern u8 Sub_08019B88(void);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_080215FC(struct GameState *gs, s32 priority);
extern void Sub_08029E54(u16 song);
extern void Sub_08030190(struct GameState *gs, s16 x, s16 y);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);
extern void Sub_08038EF8(u32 enabled);
extern bool32 Sub_080486FC(void);
extern bool32 Sub_080488A0(void *dest, const void *src);
extern void Sub_0805D8A8(struct GameState *gs, s16 x, s16 y, s32 arg3);
extern void Sub_0806405C(void);
extern void Sub_0806B830(struct GameState *gs, const void *script, s32 arg2);
extern s32 Sub_0806B864(void);
extern void Sub_0806D59C(struct GameState *gs, s32 cmd, const void *arg);
extern s32 Sub_0806D5F8(struct GameState *gs);
extern void Sub_0806D8DC(struct GameState *gs);
extern void Sub_080BA958(void (*cb)(void));
extern void Sub_080BA9C0(void (*cb)(void));
extern void Sub_080EDB80(struct GameState *gs, s32 arg1, s32 arg2);
extern void Sub_080EDBA8(void);

// 0x08068E0C
void Sub_08068E0C(struct GameState *gs)
{
    struct Vec2s pos;
    struct Vec2s cam;
    struct Unk680A0 *train;
    struct Unk68DC4 *work;
    s16 x;
    s16 y;

    Sub_08067400(gs, &pos, 0);
    Sub_0800E044(gs, &cam);
    x = cam.x - 240;
    y = pos.y;
    train = Task_GetArg(Sub_08068104(gs, 0, 3, 12, x, y, 1));
    work = AllocZeroed(sizeof(struct Unk68DC4));
    Task_Create((TaskFunc)Sub_08068DC4, work, 0x1801);
    work->gs = gs;
    work->state = 0;
    work->step = 0;
    Sub_08067400(gs, &work->target, 0);
    work->train = train;
    work->skippable = Sub_0800B4D0(work->gs, 1) | GameState_HasClearKey(work->gs);
    Sub_0800B380(gs, 1);
}

// 0x08068EA4
void Sub_08068EA4(struct Unk69328 *work, s32 state)
{
    work->step = 0;
    work->state = state;
}

// 0x08068EAC
void Sub_08068EAC(struct Unk69328 *work)
{
    struct Vec2s cam;
    struct Vec2i pt;

    Sub_080118BC(work->gs, 0);
    Sub_0806D59C(work->gs, 2, NULL);
    work->unk1D = 1;
    Sub_0800E044(work->gs, &cam);
    cam.x += 120;
    cam.y += 108;
    pt.x = cam.x;
    pt.y = cam.y - 13;
    GameState_ClearLockFlags(work->gs, 2);
    Sub_08030190(work->gs, cam.x + 20, cam.y);
    Sub_0806D59C(work->gs, 4, &pt);
    Sub_0806D59C(work->gs, 12, NULL);
    Sub_0802140C(work->gs, 0x4A);
}

// 0x08068F34
s32 Sub_08068F34(struct Unk69328 *work)
{
    if (work->skippable == 0 || Sub_08019B88() != 0 || (Input_GetKeyState()->pressed & 8) == 0)
        return 0;
    Sub_08068EA4(work, 4);
    return 1;
}

// 0x08068F6C
s32 Sub_08068F6C(struct Unk69328 *work)
{
    switch (work->step)
    {
    case 0:
        Sub_08038EF8(0);
        Sub_080673E0(1);
        Gfx_ClearDispRegBits(0, 0xE000);
        Gfx_SetDispReg(0x50, 0);
        work->scrollTask = Sub_08068378(work->gs, 0, 13, 0x200);
        Sub_08018E94(gUnk_083395D0, 0, 2);
        work->step++;
        break;
    case 1:
    {
        struct Vec2s cam;

        Sub_0800E044(work->gs, &cam);
        work->train = Task_GetArg(Sub_08068104(work->gs, 0, 1, 14, cam.x, cam.y + 136, 0));
        work->step++;
        break;
    }
    case 2:
        Sub_080118BC(work->gs, 1);
        Sub_080677E0(work->train, 1);
        Sub_08067888(work->train, 0);
        if (work->skippable != 0)
            Sub_080EDB80(work->gs, 11, 0x19C);
        Sub_08068EA4(work, 1);
        break;
    }
    return 0;
}

// 0x0806903C
s32 Sub_0806903C(struct Unk69328 *work)
{
    if (Sub_08068F34(work) != 0)
        return 0;
    switch (work->step)
    {
    case 0:
        if (++work->timer > 32)
        {
            Sub_080677E0(work->train, 0);
            work->step++;
        }
        break;
    case 1:
    {
        s16 x;
        s16 y;
        struct Vec2s cam;

        Sub_080677C4(work->train, 2, 0);
        Sub_080677AC(work->train, &x, &y);
        Sub_0800E044(work->gs, &cam);
        if (x >= cam.x + 48)
            work->step++;
        break;
    }
    case 2:
        Sub_08019084(0x07E04000, -2, 0, 16, 0);
        work->step++;
        break;
    case 3:
        if (Sub_08019B88() == 0)
        {
            GameState_SetLockFlags(work->gs, 16);
            Sub_08068EAC(work);
            Sub_08068EA4(work, 2);
        }
        break;
    }
    return 0;
}

// 0x080690F8
s32 Sub_080690F8(struct Unk69328 *work)
{
    if (Sub_08068F34(work) != 0)
        return 0;
    switch (work->step)
    {
    case 0:
        Gfx_SetDispReg(0x48, 0x1C);
        Gfx_SetDispReg(0x4A, 0x1F);
        Gfx_SetDispRegBits(0, 0x2000);
        Gfx_SetDispReg(0x40, 0x7878);
        Gfx_SetDispReg(0x44, 0x5050);
        work->timer = 0;
        work->step++;
        break;
    case 1:
        Gfx_SetDispReg(0x40, ((120 - work->timer * 6) << 8) | (work->timer * 6 + 120));
        Gfx_SetDispReg(0x44, ((80 - work->timer * 4) << 8) | (work->timer * 4 + 80));
        if (++work->timer == 2)
        {
            Sub_080677A0(work->train, 3);
            work->train = NULL;
            Gfx_SetDispReg(0x4A, 0x0F);
            Gfx_SetDispReg(0x48, 0x1C);
        }
        if (work->timer > 12)
        {
            work->timer = 0;
            Sub_08068EA4(work, 3);
        }
        break;
    }
    return 0;
}

// 0x080691C4
s32 Sub_080691C4(struct Unk69328 *work)
{
    if (Sub_08068F34(work) != 0)
        return 0;
    switch (work->step)
    {
    case 0:
        if (Sub_0806D5F8(work->gs) != 0)
            work->step++;
        break;
    case 1:
        work->unk14 = Sub_08067374(work->gs, 3, 12, 136, 60);
        work->unk1E = 1;
        Sub_0806D59C(work->gs, 13, NULL);
        work->timer = 0;
        work->step++;
        break;
    case 2:
        if (++work->timer > 185)
            work->step++;
        break;
    case 3:
        if (Sub_0806D5F8(work->gs) != 0)
        {
            Sub_08067328(work->unk14, 1);
            Sub_08019084(-1, -2, 0, 16, 0);
            GameState_SetLockFlags(work->gs, 4);
            work->step++;
        }
        break;
    case 4:
        if (Sub_08019B88() == 0)
        {
            Sub_0806D59C(work->gs, 14, NULL);
            Sub_0806D59C(work->gs, 3, NULL);
            work->unk1D = 0;
            work->step++;
        }
        break;
    case 5:
        Sub_08068EA4(work, 5);
        break;
    }
    return 0;
}

// 0x080692B0
s32 Sub_080692B0(struct Unk69328 *work)
{
    switch (work->step)
    {
    case 0:
        GameState_SetLockFlags(work->gs, 4);
        Sub_08019950(-1, 16, 0);
        if (work->unk1E != 0)
            Sub_08067338();
        Sub_08068350();
        work->step++;
        break;
    case 1:
        if (work->unk1D != 0)
            Sub_0806D8DC(work->gs);
        if (work->train != NULL)
            Sub_080677A0(work->train, 3);
        Sub_08068EA4(work, 5);
        break;
    }
    return 0;
}

// 0x08069314
s32 Sub_08069314(struct Unk69328 *work)
{
    if (work->skippable != 0)
        Sub_080EDBA8();
    return 1;
}

// 0x08069328
void Sub_08069328(struct Task *task, struct Unk69328 *work)
{
    if (gUnk_083395D4[work->state](work) != 0)
    {
        DebugMap_Warp(work->gs);
        Task_DestroyWithData(task);
    }
}

// 0x08069358
void Sub_08069358(struct GameState *gs)
{
    struct Unk69328 *work = Task_GetArg(Task_CreateWithData((TaskFunc)Sub_08069328, sizeof(struct Unk69328), 0x1801));

    work->gs = gs;
    work->skippable = Sub_0800B4D0(gs, Map_GetType(DebugMap_Get())) | GameState_HasClearKey(gs);
    GameState_SetLockFlags(gs, 0xFFFB);
    GameState_InitStickyLockFlags(gs, 0x41);
}

// 0x080693B0
void Sub_080693B0(struct Unk69E38 *work, s32 state)
{
    work->menuStep = 0;
    work->step = 0;
    work->state = state;
}

// 0x080693BC
void Sub_080693BC(struct Unk69E38 *work)
{
    Sub_08038EF8(0);
    Sub_080673E0(1);
    Gfx_ClearDispRegBits(0, 0xE000);
    Gfx_SetDispReg(0x50, 0);
    work->scrollTask = Sub_08068378(work->gs, 0, 9, 0x200);
    Sub_08018E94(gUnk_083395FC, 0, 2);
}

// 0x08069404
void Sub_08069404(struct Unk69E38 *work)
{
    struct Vec2s pos;

    Sub_08067804(work->train, &pos, 1);
    Sub_08030190(work->gs, pos.x + work->offset.x, pos.y + work->offset.y);
}

// 0x0806943C
s32 Sub_0806943C(struct Unk69E38 *work, s32 nextState)
{
    if (work->skippable == 0 || Sub_08019B88() != 0 || (Input_GetKeyState()->pressed & 8) == 0)
        return 0;
    Sub_080693B0(work, nextState);
    return 1;
}

// 0x08069474
struct SpriteObj *Sub_08069474(u16 tileNum, s16 x, s16 y, const struct AnimCmd *anim)
{
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_08339600, x, y, 0);

    sprite->oam.bits.tileNum = tileNum;
    sprite->tileNum = tileNum;
    sprite->tileCount = 64;
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnim_ApplyFrame(sprite, anim);
    SpriteAnim_Update(sprite, anim);
    return sprite;
}

// 0x080694D4
void Sub_080694D4(struct Unk69E38 *work)
{
    s16 x;
    s16 y;

    Sub_08011728(work->gs, &x, &y);
    work->spr0 = Sub_08069474(work->tileNum, x, y - 48, gUnk_083395EC);
    work->spr1 = Sub_08069474(work->tileNum, x - 32, y - 48, gUnk_083395F4);
    Sub_0805D8A8(work->gs, x, y - 32, 0);
}

// 0x08069544
void Sub_08069544(struct Unk69E38 *work)
{
    if (work->tileNum != 0)
    {
        Sub_080066B8(work->tileNum, 64);
        work->tileNum = 0;
    }
    if (work->spr0 != NULL)
    {
        Sprite_Clear((struct Sprite *)work->spr0);
        work->spr0 = NULL;
    }
    if (work->spr1 != NULL)
    {
        Sprite_Clear((struct Sprite *)work->spr1);
        work->spr1 = NULL;
    }
}

// 0x0806957C
s32 Sub_0806957C(struct Unk69E38 *work)
{
    switch (work->step)
    {
    case 0:
        Sub_080693BC(work);
        work->step++;
        break;
    case 1:
        Sub_0802140C(work->gs, 1);
        Sub_080118BC(work->gs, 0);
        if (work->skippable != 0)
            Sub_080EDB80(work->gs, 11, 0x19C);
        Sub_080693B0(work, 1);
        break;
    }
    return 0;
}

// 0x080695CC
s32 Sub_080695CC(struct Unk69E38 *work)
{
    s16 x;
    s16 y;
    struct Vec2s cam;

    if (Sub_0806943C(work, 4) != 0)
    {
        Sub_0806789C(work->train, 1);
        return 0;
    }
    switch (work->step)
    {
    case 0:
        Sub_0800E044(work->gs, &cam);
        work->train = Task_GetArg(Sub_08068104(work->gs, 0, 3, 10, cam.x - 240, cam.y + 136, 0));
        work->step++;
        break;
    case 1:
        Sub_080677C4(work->train, 4, 0);
        Sub_080677AC(work->train, &x, &y);
        Sub_08069404(work);
        Sub_0800E044(work->gs, &cam);
        if (cam.x - 16 < x)
        {
            Sub_080677E0(work->train, 1);
            work->timer = 0;
            work->step++;
        }
        break;
    case 2:
        work->timer++;
        Sub_08069404(work);
        if (work->timer > 32)
        {
            Sub_080677E0(work->train, 0);
            Sub_080693B0(work, 2);
        }
        break;
    }
    return 0;
}

// 0x080696A8
s32 Sub_080696A8(struct Unk69E38 *work)
{
    if (Sub_0806943C(work, 4) != 0)
        return 0;
    Sub_08069404(work);
    switch (work->step)
    {
    case 0:
        Sub_0806B830(work->gs, &gUnk_0834B0C4, 0);
        GameState_ClearLockFlags(work->gs, 2);
        work->step++;
        break;
    case 1:
        if (Sub_0806B864() == 0)
        {
            work->timer = 0;
            work->step++;
        }
        break;
    case 2:
        if (++work->timer > 30)
        {
            Sub_0806B830(work->gs, &gUnk_0834B0E4, 0);
            GameState_ClearLockFlags(work->gs, 2);
            work->step++;
        }
        break;
    case 3:
        if (Sub_0806B864() == 0)
            Sub_080693B0(work, 3);
        break;
    }
    return 0;
}

// 0x08069730
s32 Sub_08069730(struct Unk69E38 *work)
{
    if (Sub_0806943C(work, 4) != 0)
    {
        Sub_0806789C(work->train, 1);
        return 0;
    }
    switch (work->step)
    {
    case 0:
    {
        s16 x;
        s16 y;
        struct Vec2s cam;

        Sub_080677C4(work->train, 4, 0);
        Sub_080677AC(work->train, &x, &y);
        Sub_08069404(work);
        Sub_080118BC(work->gs, 0);
        Sub_0800E044(work->gs, &cam);
        if (cam.x + 240 < x)
        {
            Sub_080677E0(work->train, 1);
            work->timer = 0;
            work->step++;
        }
        break;
    }
    case 1:
        Sub_080693B0(work, 4);
        break;
    }
    return 0;
}

// 0x080697B8
void Sub_080697B8(void)
{
    Sub_08019084(-1, -2, 0, 16, 0xFFFF);
}

// 0x080697DC
s32 Sub_080697DC(struct GameState *gs)
{
    struct Unk69E38 *work = gUnk_02036060;

    switch (work->menuStep)
    {
    case 0:
        if (Sub_08019B88() == 0)
            work->menuStep++;
        break;
    case 1:
        Sub_0806405C();
        GameState_SetLockFlags(gs, 0x7F);
        if (work->skippable != 0)
            Sub_080EDBA8();
        work->menuStep++;
        break;
    case 2:
        Sub_080677A0(work->train, 3);
        Sub_08068350();
        work->menuStep++;
        break;
    case 3:
        work->menuStep++;
        break;
    case 4:
        return 1;
    }
    return 0;
}

// 0x08069854
void Sub_08069854(void)
{
    struct GameState *gs = gUnk_02036060->gs;

    GameState_ResetLockFlags(gs);
    GameState_InitLockFlags(gs, 7);
    GameState_InitStickyLockFlags(gs, 7);
    GameState_SetState(gs, 7);
}

// 0x08069884
void Sub_08069884(void)
{
    Sub_080BA958(Sub_08069854);
}

// 0x08069894
void Sub_08069894(void)
{
    struct Unk69E38 *work = gUnk_02036060;
    struct Vec2s cam;

    Sub_080693BC(work);
    Sub_0800E044(work->gs, &cam);
    work->train = Task_GetArg(Sub_08068104(work->gs, 0, 1, 14, cam.x, cam.y + 200, 0));
    Sub_080677E0(work->train, 1);
    Sub_08069404(work);
    Sub_0802140C(work->gs, 1);
    GameState_ResetStickyLockFlags(work->gs);
    GameState_SetLockFlags(work->gs, 1);
    GameState_ClearLockFlags(work->gs, 2);
    if (work->skippable != 0)
        Sub_080EDB80(work->gs, 11, 0x19C);
    Sub_08019084(-1, -2, 16, 0, 0xFFFF);
}

// 0x08069934
s32 Sub_08069934(void)
{
    struct Unk69E38 *work = gUnk_02036060;

    Sub_08069404(work);
    if (Sub_08019B88() == 0)
    {
        GameState_ResetStickyLockFlags(work->gs);
        GameState_InitStickyLockFlags(work->gs, 1);
        GameState_SetLockFlags(work->gs, 1);
        GameState_ClearLockFlags(work->gs, 2);
        Sub_080215FC(work->gs, Bg_GetInfo(1, 7) + 1);
        Sub_080693B0(work, 6);
        return 1;
    }
    return 0;
}

// 0x0806999C
s32 Sub_0806999C(struct Unk69E38 *work)
{
    switch (work->step)
    {
    case 0:
        Game_OpenMenu(work->gs, 4);
        Game_SetMenuCallback(work->gs, 0, Sub_080697B8);
        Game_SetMenuCallback(work->gs, 1, Sub_080697DC);
        Game_SetMenuCallback(work->gs, 2, Sub_08069884);
        Game_SetMenuCallback(work->gs, 3, Sub_08069894);
        Game_SetMenuCallback(work->gs, 4, Sub_08069934);
        work->step++;
        break;
    case 1:
        if (Sub_08019B88() == 0)
            work->step++;
        break;
    case 2:
        break;
    }
    return 0;
}

// 0x08069A18
s32 Sub_08069A18(struct Unk69E38 *work)
{
    s16 x;
    s16 y;
    struct Vec2s cam;

    if (Sub_0806943C(work, 8) != 0)
        return 0;
    switch (work->step)
    {
    case 0:
        work->step++;
        break;
    case 1:
        Sub_08069404(work);
        if (Sub_08019B88() == 0)
        {
            work->timer = 0;
            work->step++;
        }
        break;
    case 2:
        work->timer++;
        Sub_08069404(work);
        if (work->timer > 30)
        {
            Sub_080677E0(work->train, 0);
            work->timer = 0;
            work->step++;
        }
        break;
    case 3:
        Sub_080677C4(work->train, 8, 0);
        Sub_08069404(work);
        if (++work->timer > 4)
        {
            GameState_ClearLockFlags(work->gs, 4);
            Sub_0802140C(work->gs, 11);
            Sub_08011728(work->gs, &x, &y);
            Sub_0805D8A8(work->gs, x, y, 0);
            Sub_08029E54(0x122);
            RumbleMgr_StartPattern(4, 10);
            work->step++;
        }
        break;
    case 4:
        Sub_0803044C(work->gs, 8, -8);
        Sub_080677C4(work->train, 8, 0);
        Sub_080677AC(work->train, &x, &y);
        Sub_0800E044(work->gs, &cam);
        if (cam.x + 240 < x)
        {
            Sub_080677E0(work->train, 1);
            work->timer = 0;
            work->step++;
        }
        break;
    case 5:
        Sub_080693B0(work, 8);
        break;
    }
    return 0;
}

// 0x08069B4C
s32 Sub_08069B4C(struct Unk69E38 *work)
{
    if (Sub_0806943C(work, 8) != 0)
    {
        if (work->tileNum != 0)
        {
            Sub_080066B8(work->tileNum, 64);
            work->tileNum = 0;
        }
        return 0;
    }
    switch (work->step)
    {
    case 0:
        work->tileNum = Sub_080065D0(0x19C, 0x264, 64);
        Sub_080488A0((void *)(Sprite_GetTileBase() + work->tileNum * 32), gUnk_08432BA8);
        Sub_08018E94(gUnk_08432ED4, 0x1A0, 32);
        work->step++;
        break;
    case 1:
        Sub_08069404(work);
        if (Sub_08019B88() == 0 && Sub_080486FC() == 0)
        {
            work->timer = 0;
            work->step++;
        }
        break;
    case 2:
        work->timer++;
        Sub_08069404(work);
        if (work->timer > 30)
        {
            Sub_080677E0(work->train, 0);
            work->timer = 0;
            work->step++;
        }
        break;
    case 3:
        work->offset.y++;
        Sub_08069404(work);
        if (work->offset.y > 15)
            Sub_080693B0(work, 7);
        break;
    }
    return 0;
}

// 0x08069C24
s32 Sub_08069C24(struct Unk69E38 *work)
{
    s16 x;
    s16 y;
    struct Vec2s cam;

    if (Sub_0806943C(work, 8) != 0)
    {
        Sub_08069544(work);
        return 0;
    }
    switch (work->step)
    {
    case 0:
        if (++work->timer > 10)
        {
            Sub_080694D4(work);
            GameState_ClearLockFlags(work->gs, 4);
            Sub_0802140C(work->gs, 11);
            Sub_08011728(work->gs, &x, &y);
            Sub_08029E54(0x122);
            RumbleMgr_StartPattern(1, 10);
            Sub_080677E8(work->train, 10);
            work->timer = 0;
            work->step++;
        }
        break;
    case 1:
        if (work->timer <= 2 && ++work->timer == 3)
            Sub_08069544(work);
        Sub_0803044C(work->gs, 8, -8);
        Sub_08011728(work->gs, &x, &y);
        Sub_0800E044(work->gs, &cam);
        if (cam.x + 240 < x)
        {
            Sub_080677E0(work->train, 1);
            work->timer = 0;
            work->step++;
        }
        break;
    case 2:
        Sub_080693B0(work, 8);
        break;
    }
    return 0;
}

// 0x08069D10
void Sub_08069D10(void)
{
    Sub_080BA9C0(Sub_08069854);
}

// 0x08069D20
void Sub_08069D20(void)
{
    struct Unk69E38 *work = gUnk_02036060;
    struct Vec2s cam;

    Sub_0800E044(work->gs, &cam);
    work->train = Task_GetArg(Sub_08068104(work->gs, 0, 1, 14, cam.x, cam.y + 136, 0));
    Sub_08067804(work->train, &cam, 1);
    Sub_08030190(work->gs, cam.x, cam.y);
}

// 0x08069D7C
s32 Sub_08069D7C(void)
{
    if (Sub_08019B88() == 0)
    {
        Sub_080693B0(gUnk_02036060, 9);
        return 1;
    }
    return 0;
}

// 0x08069DA0
s32 Sub_08069DA0(struct Unk69E38 *work)
{
    switch (work->step)
    {
    case 0:
        Game_OpenMenu(work->gs, 4);
        Game_SetMenuCallback(work->gs, 0, Sub_080697B8);
        Game_SetMenuCallback(work->gs, 1, Sub_080697DC);
        Game_SetMenuCallback(work->gs, 2, Sub_08069D10);
        Game_SetMenuCallback(work->gs, 3, Sub_08069D20);
        Game_SetMenuCallback(work->gs, 4, Sub_08069D7C);
        work->step++;
        break;
    case 1:
        if (Sub_08019B88() == 0)
            work->step++;
        break;
    case 2:
        break;
    }
    return 0;
}

// 0x08069E1C
s32 Sub_08069E1C(struct Unk69E38 *work)
{
    Sub_0800CCA4(work->gs, 0xAA, 0xFF, NULL, NULL);
    return 1;
}

// 0x08069E38
void Sub_08069E38(struct Task *task, struct Unk69E38 *work)
{
    if (gUnk_08339604[work->state](work) != 0)
    {
        Task_DestroyWithData(task);
        gUnk_02036060 = NULL;
    }
}

// 0x08069E6C
void Sub_08069E6C(struct GameState *gs)
{
    struct Task *task = Task_CreateWithData((TaskFunc)Sub_08069E38, sizeof(struct Unk69E38), 0x1801);

    gUnk_02036060 = Task_GetArg(task);
    gUnk_02036060->gs = gs;
    gUnk_02036060->skippable = Sub_0800B4D0(gs, 11) | GameState_HasClearKey(gs);
    GameState_SetLockFlags(gs, 0xFFFD);
    GameState_InitStickyLockFlags(gs, 0x41);
}
