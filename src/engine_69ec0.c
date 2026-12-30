#include "engine_69ec0.h"

// External subroutines (mapped via build/w29/ext_funcs.s or linked modules)
extern void RumbleMgr_StartPattern(u16 flagMask, u16 duration);
extern u32 Sub_0800C1E8(struct GameState *gs);
extern void Sub_0800CCA4(struct GameState *gs, u32 roomId, u32 warpId, void *pos, void *callback);
extern void Sub_0800E044(struct GameState *gs, struct Vec2s *out);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern bool32 Sub_08010BE0(void);
extern void Sub_08011728(struct GameState *gs, s16 *outX, s16 *outY);
extern void Sub_080117BC(struct GameState *gs, struct Vec2s *out);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08019084(u32 mask, s8 speed, u8 startY, u8 endY, u16 color);
extern void Sub_08019950(u32 mask, s32 level, u32 color);
extern u8 Sub_08019B88(void);
extern void Sub_0801A004(void);
extern void Sub_0801B680(void);
extern void Sub_08020E54(s32 paletteId);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_080215FC(struct GameState *gs, s32 priority);
extern const u8 *Sub_080225B8(void);
extern const u8 *Sub_080225C0(void);
extern void Sub_08029DF4(u8 speed);
extern void Sub_08029E54(u16 song);
extern void Sub_0802A0B0(u16 song);
extern void Sub_0802B0E8(s32 arg0);
extern void Sub_0802BEA0(void);
extern void Sub_08030190(struct GameState *gs, s16 x, s16 y);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);
extern void Sub_08038EF8(u32 enabled);
extern void Sub_0806D59C(struct GameState *gs, s32 cmd, const void *arg);
extern void Sub_080762F8(struct GameState *gs, u32 music);
extern void Sub_0807E4DC(void);
extern void Sub_080B024C(s32 map);
extern void Sub_080EDB80(struct GameState *gs, s32 arg1, s32 arg2);
extern void Sub_080EDBA8(void);

// 0x08069EC0
void Sub_08069EC0(struct Unk69EC0 *title, s32 palette)
{
    struct SpriteTemplate tpl = {1, 0, palette};
    const u8 *tiles;
    u32 i;

    title->tileNum = Sub_080065D0(0x19C, 0x264, 52);
    tiles = Sub_080225B8();
    Dma_RequestCopy(tiles, (void *)(Sprite_GetTileBase() + title->tileNum * 32), 0xD00, 0);
    Sub_08018E94(Sub_080225C0(), palette * 16 + 0x100, 32);
    /* FAKEMATCH: 0xFF30 instead of -208 keeps the constant in the literal pool */
    for (i = 0; i < TITLE_LETTER_COUNT; i++)
    {
        const struct Unk08339634 *letter = &gUnk_08339634[i];
        struct SpriteObj *sprite;

        sprite = (struct SpriteObj *)Sprite_Create(&tpl, 0xFF30 + letter->x, letter->y + 72, 1);
        Sprite_SetTileNum((struct Sprite *)sprite, letter->tile * 4 + title->tileNum);
        SpriteAnim_Start(sprite, 0, 0);
        sprite->hidden = 1;
        title->sprites[i] = sprite;
    }
}

// 0x08069F84
void Sub_08069F84(struct Unk69EC0 *title)
{
    s16 x = title->step * 16 - 208;
    u32 i;

    for (i = 0; i < TITLE_LETTER_COUNT; i++)
    {
        struct SpriteObj *sprite = title->sprites[i];

        sprite->x = gUnk_08339634[i].x + x;
        if (sprite->x < -8)
        {
            sprite->hidden = 1;
        }
        else
        {
            sprite->hidden = 0;
            SpriteAnim_Update(title->sprites[i], gUnk_0833962C);
        }
    }
    if (x < 32)
        title->step++;
}

// 0x08069FFC
void Sub_08069FFC(struct Unk69EC0 *title)
{
    u32 i;

    for (i = 0; i < TITLE_LETTER_COUNT; i++)
        Sprite_Clear((struct Sprite *)title->sprites[i]);
    Sub_080066B8(title->tileNum, 0x68);
}

// 0x0806A020
s32 Sub_0806A020(struct Unk6ABD8 *work)
{
    if (work->skippable == 0 || Sub_08019B88() != 0 || (Input_GetKeyState()->pressed & 8) == 0)
        return 0;
    Sub_08019950(-1, 16, 0);
    work->state = work->stateCount - 2;
    work->step = 0;
    return 1;
}

// 0x0806A068
s32 Sub_0806A068(struct Unk6ABD8 *work)
{
    return 1;
}

// 0x0806A06C
s32 Sub_0806A06C(struct Unk6ABD8 *work)
{
    struct Vec2s cam;
    s32 type;
    s32 bg;
    s32 i;

    switch (work->step)
    {
    case 0:
        Sub_08019084(-1, -2, 0, 16, 0);
        Sub_080673E0(1);
        Sub_0802B0E8(1);
        work->step++;
        break;
    case 1:
        if (Sub_08019B88() != 0)
            break;
        if (work->map == 8)
            Sub_080762F8(work->gs, 0x159);
        else
            Sub_080762F8(work->gs, 0x14B);
        Sub_08038EF8(0);
        Sub_0802BEA0();
        Dma0_Disable();
        Sub_0801B680();
        Sub_0807E4DC();
        Sub_0800E044(work->gs, &cam);
        Sub_08030190(work->gs, cam.x - 32, cam.y + 120);
        Sub_080215FC(work->gs, 0);
        Sub_08020E54(0);
        Gfx_SetDispReg(0, 0x1040);
        Gfx_ClearDispRegBits(0, 0xE000);
        Gfx_SetDispReg(0x50, 0);
        work->step++;
        break;
    case 2:
        type = Map_GetType(Sub_0800C1E8(work->gs));
        if (type == 3 || type == 9)
        {
            Bg_SetAttribute(0, 7, 3);
            Bg_SetAttribute(1, 7, 2);
            Sub_080215FC(work->gs, 0);
            bg = 0;
        }
        else
        {
            bg = 2;
        }
        for (i = 0; i < 4; i++)
        {
            if (i != bg)
                Bg_HideAndSync(i);
        }
        Sub_08068378(work->gs, bg, 0, 0);
        Sub_08019084(-1, -2, 16, 0, 0);
        work->step++;
        break;
    case 3:
        if (Sub_08019B88() == 0)
            return 1;
        break;
    }
    return 0;
}

// 0x0806A1C8
s16 Sub_0806A1C8(s32 speed, s32 from, s32 to)
{
    s32 delta = to - from;
    s32 distance = delta < 0 ? -delta : delta;

    if (distance > speed)
    {
        if (to > from)
            return speed;
        delta = -speed;
    }
    return delta;
}

// 0x0806A1F0
s32 Sub_0806A1F0(struct Unk6ABD8 *work)
{
    struct Vec2s cam;
    struct Vec2s pos;
    s16 dx;
    s16 dy;

    switch (work->step)
    {
    case 0:
        GameState_ClearLockFlags(work->gs, 2);
        Sub_0802140C(work->gs, 9);
        work->step++;
        break;
    case 1:
        Sub_0800E044(work->gs, &cam);
        Sub_080117BC(work->gs, &pos);
        if (cam.x + 120 == pos.x && cam.y + 120 == pos.y)
            return 1;
        dx = Sub_0806A1C8(3, pos.x, cam.x + 120);
        dy = Sub_0806A1C8(2, pos.y, cam.y + 120);
        Sub_0803044C(work->gs, dx, dy);
        break;
    }
    return 0;
}

// 0x0806A298
s32 Sub_0806A298(struct Unk6ABD8 *work)
{
    s16 x;
    s16 y;
    struct Vec2s cam;
    struct Vec2s pos;

    switch (work->step)
    {
    case 0:
        Sub_0800E044(work->gs, &cam);
        Sub_080117BC(work->gs, &pos);
        work->train = Task_GetArg(Sub_08068104(work->gs, 1, 1, 13, cam.x - 240, pos.y - 6, 0));
        work->step++;
        break;
    case 1:
        Sub_080677C4(work->train, 4, 0);
        Sub_080677AC(work->train, &x, &y);
        Sub_0800E044(work->gs, &cam);
        if (cam.x < x)
        {
            Sub_080677E0(work->train, 1);
            work->timer = 0;
            work->step++;
        }
        break;
    case 2:
        if (++work->timer > 32)
        {
            Sub_080677E0(work->train, 0);
            return 1;
        }
        break;
    }
    return 0;
}

// 0x0806A358
s32 Sub_0806A358(struct Unk6ABD8 *work)
{
    s16 x;
    s16 y;
    struct Vec2s cam;
    struct Vec2s pos;

    switch (work->step)
    {
    case 0:
        Sub_0800E044(work->gs, &cam);
        Sub_080117BC(work->gs, &pos);
        work->train = Task_GetArg(Sub_08068104(work->gs, 0, 1, 13, cam.x - 240, pos.y - 6, 0));
        work->step++;
        break;
    case 1:
        Sub_080677C4(work->train, 4, 0);
        Sub_080677AC(work->train, &x, &y);
        Sub_0800E044(work->gs, &cam);
        if (cam.x - 16 < x)
        {
            Sub_080677E0(work->train, 1);
            work->timer = 0;
            work->step++;
        }
        break;
    case 2:
        if (++work->timer > 32)
        {
            Sub_080677E0(work->train, 0);
            return 1;
        }
        break;
    }
    return 0;
}

// 0x0806A41C
s32 Sub_0806A41C(struct Unk6ABD8 *work)
{
    s16 x;
    s16 y;
    struct Vec2s offset;

    Sub_080677C4(work->train, 4, 0);
    switch (work->step)
    {
    case 0:
        work->hopIndex = 0;
        Sub_0802140C(work->gs, 11);
        work->step++;
        break;
    case 1:
        Sub_080677AC(work->train, &x, &y);
        Sub_080677F0(work->train, &offset);
        x += offset.x;
        y += offset.y;
        Sub_0803044C(work->gs, work->hopIndex & 1, gUnk_08339660[work->hopIndex]);
        if (work->hopIndex > 17)
        {
            work->hopIndex = 0;
            Sub_080215FC(work->gs, Bg_GetInfo(1, 7) + 1);
            Sub_0802140C(work->gs, 1);
            Sub_08030190(work->gs, x, y);
            return 1;
        }
        work->hopIndex++;
        break;
    }
    return 0;
}

// 0x0806A4E0
s32 Sub_0806A4E0(struct Unk6ABD8 *work)
{
    s16 x;
    s16 y;
    struct Vec2s offset;

    switch (work->step)
    {
    case 0:
        Sub_080677C4(work->train, 2, 0);
        work->hopIndex = 0;
        Sub_0802140C(work->gs, 11);
        work->step++;
        break;
    case 1:
        Sub_080677C4(work->train, 4, 0);
        Sub_080677AC(work->train, &x, &y);
        Sub_080677F0(work->train, &offset);
        x += offset.x;
        y += offset.y;
        Sub_0803044C(work->gs, 1, gUnk_08339686[work->hopIndex]);
        if (work->hopIndex > 15)
        {
            work->hopIndex = 0;
            Sub_080215FC(work->gs, Bg_GetInfo(1, 7) + 1);
            Sub_0802140C(work->gs, 1);
            Sub_08030190(work->gs, x, y);
            Sub_0803044C(work->gs, 0, 0);
            return 1;
        }
        work->hopIndex++;
        break;
    }
    return 0;
}

// 0x0806A5B4
s32 Sub_0806A5B4(struct Unk6ABD8 *work)
{
    s16 x;
    s16 y;
    struct Vec2s cam;

    Sub_0800E044(work->gs, &cam);
    Sub_080677C4(work->train, 4, 0);
    Sub_080677AC(work->train, &x, &y);
    if (cam.x + 240 > x)
    {
        if (work->hopIndex < 14)
        {
            Sub_0803044C(work->gs, 4, gUnk_083396A8[work->hopIndex]);
            work->hopIndex++;
        }
        else
        {
            Sub_0803044C(work->gs, 4, 1);
        }
    }
    else
    {
        Sub_080677A0(work->train, 3);
        return 1;
    }
    return 0;
}

// 0x0806A634
s32 Sub_0806A634(struct Unk6ABD8 *work)
{
    s16 x;
    s16 y;
    struct Vec2s cam;

    Sub_0800E044(work->gs, &cam);
    Sub_080677C4(work->train, 4, 0);
    Sub_080677AC(work->train, &x, &y);
    if (cam.x + 240 > x)
    {
        Sub_0803044C(work->gs, 4, 0);
        return 0;
    }
    Sub_080677A0(work->train, 3);
    return 1;
}

// 0x0806A68C
s32 Sub_0806A68C(struct Unk6ABD8 *work)
{
    switch (work->step)
    {
    case 0:
        Sub_08069EC0(&work->title, 13);
        work->timer = 0;
        work->step++;
        break;
    case 1:
        Sub_08069F84(&work->title);
        if (++work->timer > 135)
        {
            work->timer = 0;
            work->step++;
        }
        break;
    case 2:
        work->timer++;
        if ((Input_GetKeyState()->pressed & 1) || work->timer > 225)
        {
            Sub_08019084(-1, -2, 0, 16, 0);
            work->step++;
        }
        break;
    case 3:
        if (Sub_08019B88() == 0)
        {
            Sub_08069FFC(&work->title);
            return 1;
        }
        break;
    }
    return 0;
}

// 0x0806A72C
s32 Sub_0806A72C(struct Unk6ABD8 *work)
{
    s16 x;
    s16 y;
    struct Vec2s pos;

    switch (work->step)
    {
    case 0:
        Sub_0800E044(work->gs, &pos);
        work->train = Task_GetArg(Sub_08068104(work->gs, 1, 1, 13, pos.x, pos.y + 120, 0));
        Sub_080677AC(work->train, &x, &y);
        Sub_080677F0(work->train, &pos);
        Sub_08030190(work->gs, pos.x + x, pos.y + y);
        Sub_080215FC(work->gs, Bg_GetInfo(1, 7) + 1);
        Sub_08019084(-1, -2, 16, 0, 0);
        work->step++;
        break;
    case 1:
        if (Sub_08019B88() == 0)
        {
            if (work->skippable != 0)
                Sub_080EDB80(work->gs, 12, 0x19C);
            Sub_080677E0(work->train, 0);
            work->timer = 0;
            work->step++;
        }
        break;
    case 2:
        return 1;
    }
    return 0;
}

// 0x0806A814
s32 Sub_0806A814(struct Unk6ABD8 *work)
{
    s16 x;
    s16 y;

    if (Sub_0806A020(work) != 0)
        return 1;
    switch (work->step)
    {
    case 0:
        /* FAKEMATCH: the original call passes two arguments that Sub_080685F4 does not take */
        work->unk58 = ((struct Task *(*)(struct GameState *, struct Unk680A0 *, s32, s32))Sub_080685F4)(work->gs, work->train, 32, 72);
        work->timer = 0;
        work->step++;
        break;
    case 1:
        Sub_080677C4(work->train, 0, 1);
        Sub_08011728(work->gs, &x, &y);
        Sub_08030190(work->gs, x, y + 1);
        if (++work->timer > 31)
        {
            Sub_08029E54(87);
            work->timer = 0;
            work->step++;
        }
        break;
    case 2:
        Sub_080685C8(work->unk58, 0, -1);
        if (++work->timer > 41)
        {
            Sub_0802A0B0(87);
            Sub_08029E54(18);
            work->timer = 0;
            work->step++;
        }
        break;
    case 3:
        return 1;
    }
    return 0;
}

// 0x0806A8C8
s32 Sub_0806A8C8(struct Unk6ABD8 *work)
{
    s16 x;
    s16 y;
    s32 i;

    if (Sub_0806A020(work) != 0)
        return 1;
    switch (work->step)
    {
    case 0:
        Sub_08011728(work->gs, &x, &y);
        for (i = 0; i < 4; i++)
            work->unk5C[i] = Sub_080688B8(work->gs, x + gUnk_083396C4[i], y + 20, x + gUnk_083396C4[i] <= x);
        work->step++;
        break;
    case 1:
        for (i = 0; i < 2; i++)
            Sub_0806886C(work->unk5C[i], 2);
        Sub_08029E54(145);
        work->timer = 0;
        work->step++;
        break;
    case 2:
        if (++work->timer > 14)
        {
            Sub_0802140C(work->gs, 0);
            for (i = 2; i < 4; i++)
                Sub_0806886C(work->unk5C[i], 2);
            Sub_08029E54(145);
            work->timer = 0;
            work->step++;
        }
        break;
    case 3:
        if (++work->timer > 14)
        {
            Sub_0802140C(work->gs, 1);
            work->timer = 0;
            work->step++;
        }
        break;
    case 4:
        if (++work->timer > 14)
            return 1;
        break;
    }
    return 0;
}

// 0x0806AA0C
s32 Sub_0806AA0C(struct Unk6ABD8 *work)
{
    s32 i;

    if (Sub_0806A020(work) != 0)
        return 1;
    switch (work->step)
    {
    case 0:
        Sub_08029E54(247);
        Sub_08068554(work->unk58, 2);
        work->timer++;
        work->step++;
        break;
    case 1:
        if (++work->timer > 29)
        {
            for (i = 0; i < 4; i++)
                Sub_0806886C(work->unk5C[i], 4);
            Sub_08029E54(0x112);
            work->timer = 0;
            work->step++;
        }
        break;
    case 2:
        if (++work->timer > 16)
        {
            Sub_0802140C(work->gs, 25);
            RumbleMgr_StartPattern(4, 10);
            for (i = 0; i < 4; i++)
                Sub_0806886C(work->unk5C[i], 1);
            Sub_08029E54(0x112);
            Sub_08029E54(111);
            work->timer = 0;
            work->step++;
        }
        break;
    case 3:
        if (++work->timer == 2)
            Sub_08029E54(240);
        if (work->timer > 10)
        {
            Sub_08019084(-1, 2, 0, 16, 0);
            work->timer = 0;
            work->step++;
        }
        break;
    case 4:
        if (Sub_08019B88() == 0)
            return 1;
        break;
    }
    return 0;
}

// 0x0806AB20
s32 Sub_0806AB20(struct Unk6ABD8 *work)
{
    Sub_08068350();
    return 1;
}

// 0x0806AB2C
s32 Sub_0806AB2C(struct Unk6ABD8 *work)
{
    s32 i;

    for (i = 0; i < 4; i++)
        Sub_0806886C(work->unk5C[i], 6);
    Sub_08068554(work->unk58, 0);
    Sub_080677A0(work->train, 3);
    if (work->skippable != 0)
        Sub_080EDBA8();
    Sub_08068350();
    return 1;
}

// 0x0806AB70
s32 Sub_0806AB70(struct Unk6ABD8 *work)
{
    Sub_080B024C(work->map);
    Sub_0800CCA4(work->gs, 0xB3, 0xFF, NULL, NULL);
    return 1;
}

// 0x0806AB98
s32 Sub_0806AB98(struct Unk6ABD8 *work)
{
    Sub_080B024C(work->map);
    Sub_0800CCA4(work->gs, 0xB4, 0xFF, NULL, NULL);
    return 1;
}

// 0x0806ABC0
s32 Sub_0806ABC0(struct Unk6ABD8 *work)
{
    Game_ExitTo(work->gs, work->map, NULL, 2);
    return 1;
}

// 0x0806ABD8
void Sub_0806ABD8(struct Task *task, void *arg)
{
    struct Unk6ABD8 *work = arg;

    if (work->funcs[work->state](work) != 0)
    {
        work->step = 0;
        work->state++;
    }
    if (work->state >= work->stateCount)
    {
        work->onDone(work);
        Task_DestroyWithData(task);
    }
}

// 0x0806AC1C
void Sub_0806AC1C(struct GameState *gs, s32 map)
{
    struct Unk6ABD8 *work = Task_GetArg(Task_CreateWithData(Sub_0806ABD8, sizeof(struct Unk6ABD8), 0x1801));

    work->gs = gs;
    work->map = map;
    work->funcs = gUnk_083396C8;
    work->stateCount = 8;
    switch (map)
    {
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
        work->onDone = Sub_0806ABC0;
        break;
    default:
        work->onDone = Sub_0806AB70;
        break;
    }
    Sub_08029DF4(4);
    GameState_SetLockFlags(gs, 0xFFFD);
}

// 0x0806AC7C
void Sub_0806AC7C(struct GameState *gs, s32 map)
{
    struct Unk6ABD8 *work = Task_GetArg(Task_CreateWithData(Sub_0806ABD8, sizeof(struct Unk6ABD8), 0x1801));

    work->gs = gs;
    work->map = map;
    work->funcs = gUnk_083396E8;
    work->stateCount = 12;
    work->onDone = Sub_0806AB98;
    work->skippable = Sub_0800B490(gs, map) | GameState_HasClearKey(gs);
    Sub_08029DF4(4);
    GameState_SetLockFlags(gs, 0xFFFD);
}

// 0x0806ACE0
void Sub_0806ACE0(struct Task *task, struct Unk6ACE0 *work)
{
    s16 x;
    s16 y;
    struct Vec2i pos;

    if (work->skippable != 0 && work->state > 2 && work->state <= 6 && (Input_GetKeyState()->pressed & 8))
    {
        Sub_0801A004();
        Sub_08019950(-1, 16, 0);
        Sub_080EDBA8();
        work->state = 8;
        return;
    }
    Sub_0802140C(work->gs, 70);
    switch (work->state)
    {
    case 0:
        Sub_080673E0(1);
        Sub_0802140C(work->gs, 70);
        Sub_0806D59C(work->gs, 2, NULL);
        Sub_08011728(work->gs, &x, &y);
        pos.x = x - 60;
        pos.y = y - 17;
        Sub_0806D59C(work->gs, 4, &pos);
        Sub_08030190(work->gs, x, y - 8);
        work->unk08 = Sub_08068678(work->gs, 12, 200, 96);
        work->state++;
        break;
    case 1:
        GameState_SetLockFlags(work->gs, 2);
        Sub_08018E94(gUnk_08339F18, 0x1B0, 32);
        Sub_08011728(work->gs, &x, &y);
        work->sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_08339F38, 120, -32, 127);
        work->sprite->oam.bits.paletteNum = 11;
        work->sprite->oam.bits.priority = 0;
        Sprite_AllocTiles((struct Sprite *)work->sprite, gUnk_08339F44, 64, 0x19C, 0x264);
        SpriteAnim_Start(work->sprite, 0, 0);
        SpriteAnim_Update(work->sprite, gUnk_08339F3C);
        work->sprite->useCamera = 1;
        work->sprite->hidden = 0;
        work->state++;
        break;
    case 2:
        if (Sub_08019B88() == 0)
        {
            if (work->skippable != 0)
                Sub_080EDB80(work->gs, 10, 0x19C);
            work->timer = 0;
            work->state++;
        }
        break;
    case 3:
        if (++work->timer > 60)
        {
            work->timer = 0;
            work->state++;
        }
        break;
    case 4:
        work->sprite->y += gUnk_08339F4C[work->timer];
        SpriteAnim_Update(work->sprite, gUnk_08339F3C);
        if (++work->timer >= ARRAY_COUNT(gUnk_08339F4C))
        {
            Sub_08029E54(0x11C);
            Sub_08010A64(8, 1, 18, 0);
            work->timer = 0;
            work->state++;
        }
        break;
    case 5:
        if (Sub_08010BE0() != 0)
        {
            Sub_08068554(work->unk08, 1);
            Sub_08029E54(247);
            work->timer = 0;
            work->state++;
        }
        break;
    case 6:
        if (++work->timer > 60)
        {
            Sub_08019084(-1, -2, 0, 16, 0);
            work->state++;
        }
        break;
    case 7:
        if (Sub_08019B88() == 0)
            work->state++;
        break;
    case 8:
        Sub_0806D59C(work->gs, 3, NULL);
        Sub_080066B8(work->sprite->tileNum, work->sprite->tileCount);
        Sprite_Clear((struct Sprite *)work->sprite);
        Sub_08068554(work->unk08, 0);
        work->state++;
        break;
    case 9:
        Sub_0800CCA4(work->gs, 0xB3, 0xFF, NULL, NULL);
        work->state++;
        break;
    case 10:
        Task_DestroyWithData(task);
        break;
    }
}

// 0x0806AF70
void Sub_0806AF70(struct GameState *gs)
{
    struct Unk6ACE0 *work = AllocZeroed(sizeof(struct Unk6ACE0));

    Task_Create((TaskFunc)Sub_0806ACE0, work, 0x3003);
    work->gs = gs;
    work->skippable = Sub_0800B490(gs, 8) | GameState_HasClearKey(gs);
    GameState_SetLockFlags(work->gs, 0x6D);
    GameState_InitStickyLockFlags(work->gs, 0x6D);
}
