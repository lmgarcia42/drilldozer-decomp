#include "engine_66104.h"

struct EnemySpawnMini
{
    u16 unk0;
    s16 x;
    s16 y;
    u16 unk6;
    u16 unk8;
    u16 unkA;
};

// External subroutines (mapped via build/w29/ext_funcs.s or linked modules)
extern void LZ77UnCompWram(const void *src, void *dst);
extern void Sub_0800E044(struct GameState *gs, struct Vec2s *out);
extern void Sub_0800E17C(s16 x, s16 y);
extern void *Sub_08011720(struct GameState *gs);
extern void Sub_08011728(struct GameState *gs, s16 *outX, s16 *outY);
extern s32 Sub_080119C8(void *player);
extern u32 Sub_08012310(struct GameState *gs, u32 type, s32 *pos, u32 value, u32 part);
extern void Sub_08012710(struct GameState *gs, u8 index, struct EnemySpawnMini *out);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08019084(u32 mask, s8 speed, u8 startY, u8 endY, u16 color);
extern void Sub_08019B54(s32 arg);
extern u8 Sub_08019B88(void);
extern void Sub_0801DFE4(s32 hidden);
extern void Sub_0801E004(u32 hidden);
extern void Sub_0802053C(struct GameState *gs, s32 bg, s32 palette, u16 *tilemap);
extern void Sub_080206A0(s32 palette, u8 *timer, u8 *step);
extern s32 Sub_08020DB0(struct GameState *gs);
extern void Sub_0802FBB4(struct GameState *gs, const struct Vec2i *speed);
extern void Sub_0802FBC8(struct GameState *gs, struct Vec2i *out);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_08038EF8(u32 enabled);
extern void Sub_08048294(s32 hidden);
extern bool32 Sub_080488A0(void *dest, const void *src);
extern bool32 Sub_0804891C(void);
extern void Sub_0804B25C(u32 hidden);
extern void Sub_080622EC(s32 arg0, u8 bg, u8 arg2, void *arg3);
extern void Sub_080623A8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 palette);
extern void Sub_08062450(s32 arg0);
extern void Sub_080624C4(s32 arg0);
extern s32 Sub_080624F4(void);
extern void Sub_080627A0(const void *text);
extern void Sub_080627BC(void);
extern s32 Sub_080627D4(void);
extern void Sub_08063B64(s32 arg0, s32 arg1, s32 arg2);
extern void Sub_08063C80(s32 arg0);
extern void Sub_08063C9C(s32 arg0);
extern void Sub_08063CE8(s32 arg0);
extern void Sub_0806405C(void);
extern void Sub_08064C14(struct GameState *gs, const void *data, s32 arg2, s32 arg3);
extern void Sub_08064CA0(struct Unk66104 *work);
extern s32 Sub_08064D1C(s32 arg);
extern s32 Sub_0806505C(struct GameState *gs);
extern void Sub_08066080(struct Task *task, void *arg);

// 0x08066104
void Sub_08066104(struct GameState *gs, s32 arg1, s32 arg2)
{
    struct Unk66104 *work = AllocZeroed(sizeof(struct Unk66104));

    Task_Create(Sub_08066080, work, 0x1801);
    work->gs = gs;
    work->unk04 = arg1;
    work->unk08 = 0;
    work->unk10 = 0;
    work->unk14 = 0;
    work->unk37 = arg2;
    Sub_08064CA0(work);
}

// 0x08066150
void Sub_08066150(struct GameState *gs)
{
    if (gs->unkEF != 0 && gs->unkF0 != 0)
    {
        Sub_0800B52C(gs, 0);
        if (GameFlag_Get(gs, 0x6E) == 0)
            Sub_08066104(gs, 1, Sub_0806505C(gs));
        else if (GameFlag_Get(gs, 0x71) == 0)
            Sub_08066104(gs, 5, Sub_0806505C(gs));
    }
    else if (GameFlag_Get(gs, 0x6E) == 0)
    {
        Sub_0800B52C(gs, 1);
        Sub_08066104(gs, 1, Sub_0806505C(gs));
    }
    else if (GameFlag_Get(gs, 0x71) == 0)
    {
        Sub_0800B52C(gs, 1);
        Sub_08066104(gs, 5, Sub_0806505C(gs));
    }
    else if (GameFlag_Get(gs, 0x6F) == 0)
    {
        if (gs->unkEF != 0)
            Sub_0800B52C(gs, 0);
        else
            Sub_0800B52C(gs, 1);
    }
}

// 0x08066204
void Sub_08066204(struct GameState *gs)
{
    if (gs->unkEF != 0 && gs->unkF0 != 0)
    {
        Sub_0800B52C(gs, 0);
    }
    else if (GameFlag_Get(gs, 0x6E) == 0)
    {
        Sub_0800B52C(gs, 1);
    }
    else if (GameFlag_Get(gs, 0x6F) == 0)
    {
        if (gs->unkEF != 0)
            Sub_0800B52C(gs, 0);
        else
            Sub_0800B52C(gs, 1);
    }
}

// 0x08066260
void Sub_08066260(struct GameState *gs)
{
    if (gs->unkEF != 0 && gs->unkF0 != 0)
    {
        Sub_0800B52C(gs, 0);
    }
    else if (GameFlag_Get(gs, 0x6F) == 0)
    {
        if (gs->unkEF == 1)
        {
            Sub_0800B52C(gs, 0);
            Sub_08066104(gs, 9, 0);
        }
        else
        {
            s32 val;

            Sub_0800B52C(gs, 1);
            val = Sub_0800B6CC(gs, 6, 2);
            val |= GameState_HasClearKey(gs);
            Sub_08066104(gs, 7, val);
        }
    }
}

// 0x080662D8
void Sub_080662D8(struct GameState *gs)
{
    Sub_08066104(gs, 0, Sub_0806505C(gs));
}

// 0x080662F0
void Sub_080662F0(struct GameState *gs)
{
    GameFlag_Set(gs, 0x69);
    if (gs->unkEF == 0 || gs->unkF0 == 0)
        Task_Create((TaskFunc)Sub_08066328, gs, 0x1801);
}

// 0x08066328
void Sub_08066328(struct Task *task, struct GameState *gs)
{
    struct GameState *gsCopy = gs;

    if (GameState_AreTasksStopped(gs))
        Task_Destroy(task);
    if (Sub_0800B234(gs, 0x40) == 0)
    {
        if (Sub_08064D1C(0xE0) != 0 || Sub_08064D1C(0xE1) != 0)
        {
            GameFlag_Clear(gsCopy, 0x69);
            Task_Destroy(task);
        }
    }
}

// 0x08066374
void Sub_08066374(struct GameState *gs, s32 arg1)
{
    if (GameState_HasClearKey(gs) == 0)
        Sub_08064C14(gs, gUnk_0832EF84, arg1, 0);
    else
        Sub_08064C14(gs, gUnk_0832EFC0, arg1, 0);
}

// 0x080663AC
struct SpriteObj *Sub_080663AC(struct GameState *gs, s32 dir)
{
    s16 x;
    s16 y;
    struct SpriteObj *sprite;

    Sub_08011728(gs, &x, &y);
    if (dir != 2)
        x -= 10;
    else
        x += 10;
    gUnk_0203604C.priority = Sub_08020DB0(gs);
    sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_0203604C, x, y - 13, 0x83);
    Sprite_AllocTiles((struct Sprite *)sprite, gUnk_083306DC, 1, 0x19C, 0x264);
    SpriteAnim_Start(sprite, 0, 0);
    sprite->useCamera = 1;
    return sprite;
}

// 0x08066430
struct SpriteObj *Sub_08066430(struct GameState *gs, s32 dir)
{
    s16 x;
    s16 y;
    struct SpriteObj *sprite;

    Sub_08011728(gs, &x, &y);
    if (dir != 2)
        x -= 16;
    else
        x += 16;
    gUnk_02036050.priority = Sub_08020DB0(gs);
    sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_02036050, x, y - 27, 0x83);
    Sprite_AllocTiles((struct Sprite *)sprite, gUnk_083306DC, 1, 0x19C, 0x264);
    SpriteAnim_Start(sprite, 0, 0);
    sprite->useCamera = 1;
    sprite->hidden = 1;
    if (dir == 2)
        sprite->anim.hFlip = 1;
    return sprite;
}

// 0x080664BC
void Sub_080664BC(struct SpriteObj *sprite)
{
    Sub_080066B8(sprite->tileNum, sprite->tileCount);
    Sprite_Clear((struct Sprite *)sprite);
}

// 0x080664D4
void Sub_080664D4(struct Task *task, struct Unk664D4 *work)
{
    Input_GetKeyState();
    switch (work->step)
    {
    case 0:
        work->dir = Sub_080119C8(Sub_08011720(work->gs));
        work->spr0 = Sub_080663AC(work->gs, work->dir);
        work->spr1 = Sub_08066430(work->gs, work->dir);
        work->step++;
        work->timer = 0;
        break;
    case 1:
        work->timer++;
        work->spr0->offsetY = -(work->timer / 2);
        if (work->timer > 16)
        {
            work->spr1->hidden = 0;
            work->step++;
        }
        break;
    case 2:
        break;
    }
    SpriteAnim_Update(work->spr0, gUnk_08330714);
    if (work->spr1->hidden == 0)
        SpriteAnim_Update(work->spr1, gUnk_0833071C);
}

// 0x08066560
void Sub_08066560(struct Task *task)
{
    struct Unk664D4 *work = Task_GetArg(task);

    Sub_080664BC(work->spr0);
    Sub_080664BC(work->spr1);
    Task_DestroyWithData(task);
}

// 0x08066584
struct Task *Sub_08066584(struct GameState *gs)
{
    struct Task *task = Task_CreateWithData((TaskFunc)Sub_080664D4, sizeof(struct Unk664D4), 0x3000);
    struct Unk664D4 *work = Task_GetArg(task);

    work->gs = gs;
    work->step = 0;
    return task;
}

// 0x080665AC
s32 Sub_080665AC(struct Task *task)
{
    struct Unk664D4 *work = Task_GetArg(task);

    if (work->step != 2)
        return 1;
    return 0;
}

// 0x080665C4
void Sub_080665C4(struct Task *task, struct Unk665C4 *work)
{
    s32 i;

    switch (work->step)
    {
    case 0:
        work->tileNum = Sub_080065D0(0x19C, 0x264, 32);
        Sub_080488A0((void *)(Sprite_GetTileBase() + work->tileNum * 32), gUnk_08330734);
        Sub_08018E94(gUnk_0833099C, 0x1A0, 32);
        for (i = 0; i < 4; i++)
        {
            struct SpriteObj *spr = Sprite_CreateRetry(&gUnk_083329DC, i * 32 + 76, 140, 20);

            Sprite_SetTileNum((struct Sprite *)spr, work->tileNum + i * 8);
            SpriteAnim_Start(spr, 0, 0);
            SpriteAnim_ApplyFrame(spr, gUnk_083329E0);
            spr->hidden = 1;
            work->sprites[i] = spr;
        }
        Sub_08018E94(gUnk_083329BC, 0x1B0, 32);
        work->sprite4 = Sprite_CreateRetry(&gUnk_08332A40, 28, 128, 20);
        Sprite_AllocTiles((struct Sprite *)work->sprite4, gUnk_08332A44, 64, 0x19C, 0x264);
        work->sprite4->hidden = 1;
        work->step++;
        break;
    case 1:
        if (Sub_0804891C() == 0)
            work->step++;
        break;
    case 2:
        for (i = 0; i < 4; i++)
            work->sprites[i]->hidden = 1;
        break;
    case 3:
    {
        u8 hidden;

        if (work->timer <= 9)
            hidden = 0;
        else
            hidden = 1;
        for (i = 0; i < 4; i++)
        {
            work->sprites[i]->hidden = hidden;
            SpriteAnim_Update(work->sprites[i], gUnk_083329E0);
        }
        work->timer++;
        if (work->timer > 19)
            work->timer = 0;
        SpriteAnim_Update(work->sprite4, gUnk_08332A38[work->unk1C]);
        break;
    }
    }
}

// 0x0806673C
s32 Sub_0806673C(struct Task *task)
{
    struct Unk665C4 *work = Task_GetArg(task);
    s32 ret;

    if (work->step == 2)
    {
        work->step = 3;
        work->timer = 0;
        work->sprite4->hidden = 0;
        ret = 1;
    }
    else
    {
        ret = 0;
    }
    return ret;
}

// 0x08066764
s32 Sub_08066764(struct Task *task)
{
    struct Unk665C4 *work = Task_GetArg(task);
    s32 ret;

    if (work->step == 3)
    {
        work->step = 2;
        work->timer = 0;
        work->sprite4->hidden = 1;
        ret = 1;
    }
    else
    {
        ret = 0;
    }
    return ret;
}

// 0x08066788
void Sub_08066788(struct Task *task)
{
    struct Unk665C4 *work = Task_GetArg(task);
    s32 i;

    Sub_080066B8(work->tileNum, 32);
    for (i = 0; i < 4; i++)
        Sprite_Clear((struct Sprite *)work->sprites[i]);
    Sprite_Destroy(work->sprite4);
    Free(work);
    Task_Destroy(task);
}

// 0x080667C4
struct Task *Sub_080667C4(s32 arg)
{
    struct Unk665C4 *work = AllocZeroed(sizeof(struct Unk665C4));
    struct Task *task = Task_Create((TaskFunc)Sub_080665C4, work, 0x5806);

    work->unk1C = arg;
    return task;
}

// 0x080667EC
void Sub_080667EC(s32 palette, u16 *dst)
{
    u16 palBits = palette << 12;
    s32 y;
    s32 x;

    for (y = 0; y < 32; y++)
    {
        for (x = 0; x < 32; x++)
        {
            u16 tile = (x % 8) + (y % 8) * 8;

            if (((x / 8) + (y / 8)) & 1)
                tile += 64;
            dst[y * 32 + x] = tile | palBits;
        }
    }
}

// 0x0806685C
void Sub_0806685C(struct Unk66C00 *work)
{
    LZ77UnCompWram(gUnk_08332A84, work->tiles);
    Bg_LoadTiles(work->bg, work->tiles, 0x800, 64);
}

// 0x08066890
void Sub_08066890(struct Unk66C00 *work, s32 index)
{
    Sub_08018E94(&gUnk_08333864[gUnk_08332A74[index].unk2 * 32], work->palette * 16, 32);
}

// 0x080668C0
void Sub_080668C0(struct Unk66C00 *work, s32 index)
{
    const void *src;

    src = &work->tiles[gUnk_08332A74[index].unk0 * 0x800];
    Bg_LoadTiles(work->bg, src, 0x800, 0);
    src = &work->tiles[gUnk_08332A74[index].unk1 * 0x800];
    Bg_LoadTiles(work->bg, src, 0x800, 64);
}

// 0x0806691C
s32 Sub_0806691C(struct Unk66C00 *work)
{
    switch (work->step)
    {
    case 0:
        Sub_08019084(0xFFFF, -2, 0, 16, 0xFFFF);
        Sub_080673E0(1);
        work->step++;
        break;
    case 1:
        if (Sub_08019B88() == 0)
        {
            Sub_08038EF8(0);
            Sub_08019B54(1);
            Sub_0806685C(work);
            Sub_080667EC(work->palette, work->tilemap);
            Bg_LoadTilemap(work->bg, work->tilemap, 0x800, 0);
            work->step++;
        }
        break;
    case 2:
        Sub_08066890(work, 0);
        Sub_080668C0(work, 0);
        Sub_08019084(0xFFFF, -2, 16, 0, 0xFFFF);
        Sub_08019B54(0);
        work->active = 1;
        work->step++;
        break;
    case 3:
        if (Sub_08019B88() == 0)
            return 1;
        break;
    }
    return 0;
}

// 0x08066A04
s32 Sub_08066A04(struct Unk66C00 *work)
{
    switch (work->step)
    {
    case 0:
        Sub_08019084(0xFFFF, -2, 0, 16, 0xFFFF);
        work->step++;
        break;
    case 1:
        if (Sub_08019B88() == 0)
        {
            MapLayer_LoadTiles((struct MapLayer *)work->gs->mapSize);
            MapLayers_Update();
            Sub_08038EF8(1);
            Sub_080673E0(0);
            Sub_08019084(0xFFFF, -2, 16, 0, 0xFFFF);
            work->active = 0;
            work->step++;
        }
        break;
    case 2:
        if (Sub_08019B88() == 0)
            return 1;
        break;
    }
    return 0;
}

// 0x08066AA4
void Sub_08066AA4(struct Unk66C00 *work)
{
    switch (work->unk4015)
    {
    case 0:
        work->unk4016++;
        if (work->unk4016 > 29)
            work->unk4016 = 0;
        if ((u8)(work->unk4016 % 15u) == 0)
        {
            if ((work->unk4016 / 15u) & 1)
                Sub_080668C0(work, 1);
            else
                Sub_080668C0(work, 0);
        }
        break;
    case 1:
        Sub_08066890(work, work->unk4014);
        work->unk4016 = 0;
        work->unk4015++;
    case 2:
        work->unk4016++;
        if ((u8)(work->unk4016 % 15u) == 0)
        {
            if ((work->unk4016 / 15u) & 1)
                Sub_080668C0(work, work->unk4014);
            else
                Sub_080668C0(work, 0);
        }
        if (work->unk4016 > 59)
        {
            if (work->unk4014 == 3)
                work->unk4015++;
            else
                work->unk4016 = 0;
        }
        break;
    case 3:
        Sub_08066890(work, 0);
        Sub_080668C0(work, 0);
        work->unk4015 = 0;
        break;
    }
}

// 0x08066BC4
void Sub_08066BC4(struct Unk66C00 *work, s32 arg1)
{
    work->unk4014 = arg1;
    work->unk4015 = 1;
    work->unk4016 = 0;
}

// 0x08066BE8
void Sub_08066BE8(struct Unk66C00 *work, s32 state)
{
    work->state = state;
    work->step = 0;
}

// 0x08066C00
void Sub_08066C00(struct Task *task, struct Unk66C00 *work)
{
    switch (work->state)
    {
    case 0:
        if (Sub_0806691C(work) != 0)
            Sub_08066BE8(work, 1);
        break;
    case 1:
        break;
    case 2:
        if (Sub_08066A04(work) != 0)
        {
            Free(work);
            Task_Destroy(task);
            return;
        }
        break;
    }
    if (work->active != 0)
    {
        Sub_08066AA4(work);
        Bg_ChangeX(work->bg, 0x100, 1);
        Bg_ChangeY(work->bg, 0x100, 1);
    }
}

// 0x08066C8C
struct Unk66C00 *Sub_08066C8C(void)
{
    struct Task *task = Task_FindByFunc((TaskFunc)Sub_08066C00);
    struct Unk66C00 *work;

    if (task != NULL)
        work = Task_GetArg(task);
    else
        work = NULL;
    return work;
}

// 0x08066CAC
void Sub_08066CAC(struct GameState *gs, u8 bg, u8 palette)
{
    struct Unk66C00 *work = AllocZeroed(sizeof(struct Unk66C00));

    Task_Create((TaskFunc)Sub_08066C00, work, 0x1802);
    work->gs = gs;
    work->bg = bg;
    work->palette = palette;
}

// 0x08066D00
s32 Sub_08066D00(void)
{
    struct Unk66C00 *work = Sub_08066C8C();
    s32 state;

    if (work == NULL)
        state = 3;
    else
        state = work->state;
    return state;
}

// 0x08066D1C
void Sub_08066D1C(void)
{
    struct Unk66C00 *work = Sub_08066C8C();

    if (work != NULL)
        Sub_08066BE8(work, 2);
}

// 0x08066D30
void Sub_08066D30(s32 arg)
{
    struct Unk66C00 *work = Sub_08066C8C();

    if (work != NULL)
        Sub_08066BC4(work, arg);
}

// 0x08066D48
void Sub_08066D48(void)
{
    struct Task *task = Task_FindByFunc((TaskFunc)Sub_08066C00);

    if (task != NULL)
        Task_DestroyWithData(task);
}

// 0x08066D60
struct Unk670C8 *Sub_08066D60(void)
{
    struct Task *task = Task_FindByFunc((TaskFunc)Sub_080670C8);
    struct Unk670C8 *work;

    if (task != NULL)
        work = Task_GetArg(task);
    else
        work = NULL;
    return work;
}

// 0x08066D80
void Sub_08066D80(struct Unk670C8 *work, s32 state)
{
    work->state = state;
    work->step = 0;
}

// 0x08066D88
void Sub_08066D88(struct Unk670C8 *work)
{
    Bg_FillTilemapRectRaw(work->bg, 0, 0, 0, 32, 32);
    Bg_FillTilemapRectRaw(work->bg, (work->palette << 12) | 1, 0, 1, 32, 6);
}

// 0x08066DC4
void Sub_08066DC4(u8 winHHi, u8 winHLo, u8 winVHi, u8 winVLo)
{
    Gfx_SetDispReg(0x48, 0);
    Gfx_SetDispReg(0x4A, 0x3F);
    Gfx_SetDispReg(0x40, (winHHi << 8) | winHLo);
    Gfx_SetDispReg(0x44, (winVHi << 8) | winVLo);
    Gfx_SetDispRegBits(0x00, 0x2000);
}

// 0x08066E24
s32 Sub_08066E24(struct Unk670C8 *work)
{
    switch (work->step)
    {
    case 0:
        Sub_080622EC(0, work->bg, work->unk11 + 2, work->unk2C);
        Sub_080623A8(3, 1, 24, 6, work->palette);
        Sub_08062450(0xEE);
        Sub_080624C4(0);
        work->step++;
        break;
    case 1:
        if (Sub_080624F4() != 0)
            work->step++;
        break;
    case 2:
        Sub_08018E94(gUnk_08333926, 0, 2);
        Sub_08018E94(gUnk_08333926, work->palette * 16 + 14, 2);
        Sub_08018E94(gUnk_08333926, work->palette * 16 + 15, 2);
        Bg_LoadTiles(work->bg, gUnk_083338C4, 64, work->unk11);
        work->step++;
        break;
    case 3:
        Sub_08066D80(work, 1);
        break;
    }
    return 0;
}

// 0x08066ED8
s32 Sub_08066ED8(struct Unk670C8 *work)
{
    u16 center = 32;

    switch ((u32)work->step)
    {
    case 0:
        work->winOffset = 0;
        Bg_HideAndSync(work->bg);
        Sub_08066DC4(0, 255, center, center);
        work->step++;
        break;
    case 1:
        work->winOffset += 2;
        Gfx_SetDispReg(0x44, (u16)(((center - work->winOffset) << 8) | (center + work->winOffset)));
        if (work->winOffset > 23)
            work->step++;
        break;
    case 2:
        Sub_08066D88(work);
        work->step++;
        break;
    case 3:
        Sub_080627BC();
        Window_PutTilemap(work->windowId);
        work->step++;
        break;
    case 4:
        Bg_CopyTilemapBufferToVram(work->bg);
        Bg_ShowAndSync(work->bg);
        work->step++;
        break;
    case 5:
        Gfx_ClearDispRegBits(0x00, 0x2000);
        Sub_08066D80(work, 4);
        break;
    }
    return 0;
}

// 0x08066F8C
s32 Sub_08066F8C(struct Unk670C8 *work)
{
    Sub_08066D88(work);
    Sub_08066D80(work, 4);
    return 0;
}

// 0x08066FA4
s32 Sub_08066FA4(struct Unk670C8 *work)
{
    switch (work->step)
    {
    case 0:
        work->winOffset = 240;
        Sub_080627A0(work->text);
        Bg_CopyTilemapBufferToVram(work->bg);
        Bg_ShowAndSync(work->bg);
        work->text = NULL;
        Sub_08066DC4(0, 255, 8, 56);
        work->step++;
        break;
    case 1:
        work->winOffset -= 8;
        Bg_ChangeX(work->bg, (u16)(-work->winOffset) << 8, 0);
        Gfx_SetDispReg(0x40, work->winOffset);
        if (work->winOffset == 0)
        {
            Gfx_ClearDispRegBits(0x00, 0x2000);
            Sub_08066D80(work, 4);
        }
        break;
    }
    return 0;
}

// 0x08067020
s32 Sub_08067020(struct Unk670C8 *work)
{
    if (work->closeFlag != 0)
    {
        Sub_08066D80(work, 5);
    }
    else if (work->text != NULL)
    {
        if (work->unk14 != 0)
        {
            Sub_08066D80(work, 3);
        }
        else
        {
            Sub_080627A0(work->text);
            Bg_CopyTilemapBufferToVram(work->bg);
            Bg_ShowAndSync(work->bg);
            work->text = NULL;
        }
    }
    else if (work->textList != NULL)
    {
        if (work->listTimer == 0)
        {
            work->listTimer = 60;
            work->text = work->textList[work->listIndex];
            Sub_08066D80(work, 3);
            work->listIndex++;
            if (work->textList[work->listIndex] == NULL)
                work->listIndex = 0;
        }
        work->listTimer--;
    }
    return 0;
}

// 0x080670A4
s32 Sub_080670A4(struct Unk670C8 *work)
{
    if (work->step != 0)
        return 1;
    if (Sub_080627D4() != 0)
        work->step++;
    return 0;
}

// 0x080670C8
void Sub_080670C8(struct Task *task, struct Unk670C8 *work)
{
    if (gUnk_08333928[work->state](work) != 0)
    {
        if (work->unk0C != 0)
            Sub_08063CE8(work->unk0C);
        Task_DestroyWithData(task);
    }
    else if (work->unk0C != 0)
    {
        Sub_08063C9C(work->unk0C);
    }
}

// 0x08067108
void Sub_08067108(u8 bg, u8 arg1, u8 palette)
{
    struct Unk670C8 *work = AllocZeroed(sizeof(struct Unk670C8));

    Task_Create((TaskFunc)Sub_080670C8, work, 0x1801);
    work->state = 0;
    work->step = 0;
    work->closeFlag = 0;
    work->bg = bg;
    work->unk11 = arg1;
    work->palette = palette;
    work->text = NULL;
}

// 0x0806715C
void Sub_0806715C(const void *text)
{
    struct Unk670C8 *work = Sub_08066D60();

    work->text = text;
    work->unk14 = 0;
}

// 0x08067170
void Sub_08067170(const void *text)
{
    struct Unk670C8 *work = Sub_08066D60();

    work->text = text;
    work->unk14 = 1;
}

// 0x08067184
void Sub_08067184(const void *const *textList)
{
    struct Unk670C8 *work = Sub_08066D60();

    work->textList = textList;
    work->listTimer = 0;
    work->listIndex = 0;
}

// 0x0806719C
void Sub_0806719C(void)
{
    struct Unk670C8 *work = Sub_08066D60();

    work->closeFlag = 1;
}

// 0x080671AC
s32 Sub_080671AC(void)
{
    struct Unk670C8 *work = Sub_08066D60();

    if (work == NULL)
        return 0;
    if (work->state == 4)
        return 1;
    return 2;
}

// 0x080671CC
void Sub_080671CC(void)
{
    struct Unk670C8 *work = Sub_08066D60();

    if (work != NULL && work->unk0C == 0)
    {
        work->unk0C = 1;
        Sub_08063B64(0xE0, 40, 2);
        Sub_08063C80(0);
    }
}

// 0x080671F8
void Sub_080671F8(void)
{
    struct Unk670C8 *work = Sub_08066D60();

    if (work != NULL && work->unk0C != 0)
    {
        work->unk0C = 0;
        Sub_08063CE8(0);
    }
}

// 0x08067218
void Sub_08067218(void)
{
    struct Task *task = Task_FindByFunc((TaskFunc)Sub_080670C8);

    if (task != NULL)
    {
        Task_DestroyWithData(task);
        Sub_0806405C();
    }
}

// 0x08067234
void Sub_08067234(struct Unk6727C *work)
{
    if (work->paused == 0)
        Sub_080206A0(work->palette, &work->animTimer, &work->animStep);
}

// 0x08067250
s32 Sub_08067250(struct Unk6727C *work)
{
    s32 ret;

    if (work->unk08 != 0)
    {
        ret = 0;
    }
    else
    {
        Sub_0802053C(work->gs, work->bg, work->palette, work->tilemap);
        Bg_ShowAndSync(work->bg);
        ret = 1;
    }
    return ret;
}

// 0x0806727C
void Sub_0806727C(struct Task *task, struct Unk6727C *work)
{
    struct Unk6727C *w = work;

    switch (w->step)
    {
    case 0:
        Bg_HideAndSync(w->bg);
        w->savedPriority = Bg_GetInfo(w->bg, 7);
        Bg_SetAttribute(w->bg, 7, 1);
        w->step++;
        break;
    case 1:
        w->delay--;
        if (w->delay == 0)
            w->step++;
        break;
    case 2:
        if (Sub_08067250(w) != 0)
        {
            w->unk08 = 0;
            w->step++;
        }
        break;
    case 3:
        Sub_08067234(w);
        if (w->duration != 0)
        {
            w->duration--;
            if (w->duration == 0)
                w->step++;
        }
        break;
    case 4:
        Bg_HideAndSync(w->bg);
        Bg_SetAttribute(w->bg, 7, w->savedPriority);
        Free(work);
        Task_Destroy(task);
        gUnk_02036054 = NULL;
        break;
    }
}

// 0x08067328
void Sub_08067328(struct Task *task, s32 paused)
{
    struct Unk6727C *work = Task_GetArg(task);

    work->paused = paused;
}

// 0x08067338
void Sub_08067338(void)
{
    if (gUnk_02036054 != NULL)
    {
        struct Unk6727C *work = Task_GetArg(gUnk_02036054);

        Bg_HideAndSync(work->bg);
        if (work->savedPriority != 0xFF)
            Bg_SetAttribute(work->bg, 7, work->savedPriority);
        Task_DestroyWithData(gUnk_02036054);
        gUnk_02036054 = NULL;
    }
}

// 0x08067374
struct Task *Sub_08067374(struct GameState *gs, u8 bg, u8 palette, s32 delay, s32 duration)
{
    struct Unk6727C *work = AllocZeroed(sizeof(struct Unk6727C));
    struct Task *task = Task_Create((TaskFunc)Sub_0806727C, work, 0x5806);

    work->gs = gs;
    work->step = 0;
    work->unk08 = 0;
    work->paused = 0;
    work->bg = bg;
    work->palette = palette;
    work->delay = delay;
    work->duration = duration;
    work->savedPriority = 0xFF;
    work->animStep = 0;
    work->animTimer = 0;
    gUnk_02036054 = task;
    return task;
}

// 0x080673E0
void Sub_080673E0(s32 hidden)
{
    Sub_08048294(hidden);
    Sub_0804B25C(hidden);
    Sub_0801DFE4(hidden);
    Sub_0801E004(hidden);
}

// 0x08067400
void Sub_08067400(struct GameState *gs, struct Vec2s *out, u16 arg2)
{
    s32 pos = 0;
    struct EnemySpawnMini spawn;
    u32 idx = Sub_08012310(gs, 0x94, &pos, arg2, 0);

    if (idx != 0xFF)
    {
        Sub_08012710(gs, idx, &spawn);
        out->x = spawn.x;
        out->y = spawn.y;
    }
}

// 0x08067440
void Sub_08067440(struct GameState *gs)
{
    struct Vec2i speed;

    Sub_08017780(gs);
    Sub_08017C24(gs, 3);
    Sub_08017C24(gs, 0);
    Sub_0802FF64(gs, 0);
    Sub_0802FBC8(gs, &speed);
    speed.x = 0;
    Sub_0802FBB4(gs, &speed);
}

// 0x08067480
void Sub_08067480(struct GameState *gs, struct Vec2s *target, struct FixedVec2 *pos, struct FixedVec2 *vel, s32 speed)
{
    struct Vec2s cur;
    s32 frames;

    Sub_0800E044(gs, &cur);
    frames = (target->x - cur.x) / speed;
    pos->x.raw = cur.x << 16;
    pos->y.raw = cur.y << 16;
    vel->x.raw = ((target->x - cur.x) << 16) / frames;
    vel->y.raw = ((target->y - cur.y) << 16) / frames;
}

// 0x08067500
s32 Sub_08067500(struct GameState *gs, struct Vec2s *target, struct FixedVec2 *pos, struct FixedVec2 *vel)
{
    struct Vec2s cur;

    Sub_0800E044(gs, &cur);
    if (target->x <= cur.x && target->y <= cur.y)
    {
        Sub_0800E17C(target->x - cur.x, target->y - cur.y);
        return 1;
    }
    pos->x.raw += vel->x.raw;
    pos->y.raw += vel->y.raw;
    Sub_0800E17C(pos->x.parts.whole - cur.x, pos->y.parts.whole - cur.y);
    return 0;
}

// 0x0806758C
void Sub_0806758C(struct Task *task, struct Unk6758C *work)
{
    if (Sub_08067500(work->gs, &work->target, &work->pos, &work->vel) != 0)
    {
        Free(work);
        Task_Destroy(task);
    }
}

// 0x080675B8
void Sub_080675B8(struct GameState *gs, struct Vec2s *target, s32 speed)
{
    struct Unk6758C *work = AllocZeroed(sizeof(struct Unk6758C));

    Task_Create((TaskFunc)Sub_0806758C, work, 0x1801);
    work->gs = gs;
    work->target = *target;
    Sub_08067480(gs, target, &work->pos, &work->vel, speed);
}

// 0x08067608
s32 Sub_08067608(void)
{
    if (Task_FindByFunc((TaskFunc)Sub_0806758C) == NULL)
        return 1;
    return 0;
}

// 0x08067624
void Sub_08067624(void)
{
    struct Task *task = Task_FindByFunc((TaskFunc)Sub_0806758C);

    if (task != NULL)
        Task_DestroyWithData(task);
}
