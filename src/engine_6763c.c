#include "engine_6763c.h"

#define CPU_SET_SRC_FIXED (1 << 24)
#define CPU_SET_32BIT     (1 << 26)

// External subroutines (mapped via build/w29/ext_funcs.s or linked modules)
extern void CpuSet(const void *src, void *dst, u32 control);
extern void LZ77UnCompWram(const void *src, void *dst);
extern void Sub_0800CCA4(struct GameState *gs, u32 roomId, u32 warpId, void *pos, void *callback);
extern bool8 Sub_0800DDD4(struct GameState *gs, const struct Rect16 *rect);
extern void Sub_0800E014(struct GameState *gs, struct Rect16 *out);
extern void Sub_0800E044(struct GameState *gs, struct Vec2s *out);
extern void Sub_0800E278(struct GameState *gs, struct Vec2s *out);
extern void Sub_08011728(struct GameState *gs, s16 *outX, s16 *outY);
extern void Sub_080117BC(struct GameState *gs, struct Vec2s *out);
extern void Sub_08011A20(struct GameState *gs, u32 cameraMode);
extern void Sub_08012C08(struct Rect16 *out, const struct Vec2s *center, s32 width, s32 height);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08019084(u32 mask, s8 speed, u8 startY, u8 endY, u16 color);
extern u8 Sub_08019B88(void);
extern void Sub_0801E018(const struct Vec2s *offset);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_08029E54(u16 song);
extern void Sub_0802A0B0(u16 song);
extern void Sub_08030190(struct GameState *gs, s16 x, s16 y);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);
extern void Sub_080482F0(const struct Vec2s *pos);
extern bool32 Sub_080486FC(void);
extern void *Sub_08048714(u8 bg, const void *src, u32 size, u16 offset, u8 isTilemap);
extern bool32 Sub_08048938(struct GameState *gs);
extern void Sub_0804B26C(const struct Vec2s *offset);
extern void Sub_0805D8A8(struct GameState *gs, s16 x, s16 y, s32 arg3);
extern void Sub_0806405C(void);
extern void Sub_0806B820(struct GameState *gs);
extern s32 Sub_0806B864(void);
extern void Sub_080EDB80(struct GameState *gs, s32 arg1, s32 arg2);
extern void Sub_080EDBA8(void);

// 0x0806763C
void Sub_0806763C(struct GameState *gs, s32 mode, s32 arg2)
{
    struct Vec2s offset;

    if (gUnk_02036058 != NULL)
    {
        Task_Destroy(gUnk_02036058->task);
        Free(gUnk_02036058);
        gUnk_02036058 = NULL;
    }
    if (mode == 2)
    {
        offset.x = 0;
        offset.y = 0;
        Sub_080482F0(&offset);
        Sub_0804B26C(&offset);
        Sub_0801E018(&offset);
        return;
    }
    gUnk_02036058 = AllocZeroed(sizeof(struct Unk6763C));
    gUnk_02036058->gs = gs;
    gUnk_02036058->mode = mode;
    if (mode == 0)
    {
        gUnk_02036058->y.parts.whole = -24;
        offset.x = 0;
        offset.y = gUnk_02036058->y.parts.whole;
        Sub_080482F0(&offset);
        Sub_0804B26C(&offset);
        Sub_0801E018(&offset);
    }
    gUnk_02036058->task = Task_Create((TaskFunc)Sub_080676CC, gUnk_02036058, 0x5806);
}

// 0x080676CC
void Sub_080676CC(struct Task *task, struct Unk6763C *work)
{
    struct Vec2s offset;
    s32 done = 0;

    if (GameState_AreTasksStopped(work->gs) == 1)
    {
        Free(gUnk_02036058);
        gUnk_02036058 = NULL;
        Task_Destroy(task);
        return;
    }
    if (work->lockFlag != 0 && Sub_0800B234(work->gs, work->lockFlag) == 1)
        return;
    if (GameState_IsPlaying(work->gs) == 0)
        return;
    if (work->mode == 1)
    {
        work->y.raw -= 0x40000;
        if (work->y.parts.whole < -24)
            done = 1;
    }
    else
    {
        work->y.raw += 0x40000;
        if (work->y.raw > 0)
        {
            work->y.raw = 0;
            done = 1;
        }
    }
    offset.x = work->x.parts.whole;
    offset.y = work->y.parts.whole;
    Sub_080482F0(&offset);
    Sub_0804B26C(&offset);
    Sub_0801E018(&offset);
    if (done > 0)
    {
        Free(gUnk_02036058);
        gUnk_02036058 = NULL;
        Task_Destroy(task);
    }
}

// 0x08067784
s32 Sub_08067784(void)
{
    if (gUnk_02036058 != NULL)
        return 1;
    return 0;
}

// 0x080677A0
void Sub_080677A0(struct Unk680A0 *work, s32 state)
{
    work->state = state;
    work->step = 0;
}

// 0x080677A8
s32 Sub_080677A8(struct Unk680A0 *work)
{
    return work->state;
}

// 0x080677AC
void Sub_080677AC(struct Unk680A0 *work, s16 *outX, s16 *outY)
{
    *outX = work->pos.x;
    *outY = work->pos.y;
}

// 0x080677B8
void Sub_080677B8(struct Unk680A0 *work, s16 x, s16 y)
{
    work->pos.x = x;
    work->pos.y = y;
    work->prevPos = work->pos;
}

// 0x080677C4
void Sub_080677C4(struct Unk680A0 *work, s16 dx, s16 dy)
{
    work->prevPos = work->pos;
    work->pos.x += dx;
    work->pos.y += dy;
}

// 0x080677E0
void Sub_080677E0(struct Unk680A0 *work, u8 enabled)
{
    work->shakeXEnabled = enabled;
    work->shakeXTimer = 0;
}

// 0x080677E8
void Sub_080677E8(struct Unk680A0 *work, u8 timer)
{
    work->shakeYEnabled = 1;
    work->shakeYTimer = timer;
}

// 0x080677F0
void Sub_080677F0(struct Unk680A0 *work, struct Vec2s *out)
{
    *out = gUnk_08337024[work->type];
}

// 0x08067804
void Sub_08067804(struct Unk680A0 *work, struct Vec2s *out, s32 applyYShake)
{
    *out = gUnk_08337024[work->type];
    out->x += work->pos.x;
    out->y += work->pos.y;
    if (work->shakeXEnabled != 0)
        out->x += work->shake.x;
    if (applyYShake != 0)
        out->y += work->shake.y;
}

// 0x08067848
void Sub_08067848(struct Unk680A0 *work, s16 *outX, s16 *outY, s32 index)
{
    Sub_080677AC(work, outX, outY);
    *outX += gUnk_08336FFC[0][work->type * 5 + index].x;
    *outY += gUnk_08336FFC[0][work->type * 5 + index].y;
}

// 0x08067888
void Sub_08067888(struct Unk680A0 *work, u8 priority)
{
    work->priority = priority;
    Bg_SetAttribute(work->bg, 7, work->priority);
}

// 0x0806789C
void Sub_0806789C(struct Unk680A0 *work, u8 hidden)
{
    work->hidden = hidden;
}

// 0x080678A0
void Sub_080678A0(struct Unk680A0 *work)
{
    work->shake.x = 0;
    work->shake.y = 0;
    if (work->shakeYEnabled != 0)
    {
        if (work->shakeYTimer != 0)
        {
            work->shakeYTimer--;
            work->shakeYPhase = !work->shakeYPhase;
            work->shake.y = work->shakeYPhase * 8;
        }
        else
        {
            work->shakeYPhase = !work->shakeYPhase;
            work->shake.y = work->shakeYPhase;
        }
    }
    if (work->shakeXEnabled != 0)
    {
        work->shake.x = gUnk_0833702C[work->shakeXTimer];
        work->shakeXTimer++;
        if (work->shakeXTimer > 23)
            work->shakeXTimer = 0;
    }
}

// 0x08067908
void Sub_08067908(struct Unk680A0 *work)
{
    vu32 zero = 0;
    s32 i;

    CpuSet((void *)&zero, work->srcTilemap, CPU_SET_SRC_FIXED | CPU_SET_32BIT | (sizeof(work->srcTilemap) / 4));
    LZ77UnCompWram(gUnk_08335B88, work->srcTilemap);
    for (i = 0; i < 0x400; i++)
    {
        if (work->srcTilemap[i] == 0x3FF)
            work->srcTilemap[i] = 0;
        else
            work->srcTilemap[i] |= work->palette << 12;
    }
}

// 0x0806795C
void Sub_0806795C(struct Unk680A0 *work)
{
    s32 i;

    for (i = 0; i < 0x200; i++)
        work->srcTilemap[i] = (work->palette << 12) | i;
}

// 0x08067984
void Sub_08067984(struct GameState *gs, struct Vec2s *pos, struct Vec2s *out, s32 addExtra)
{
    struct Vec2s cam;

    Sub_0800E044(gs, &cam);
    out->x = cam.x - pos->x;
    out->y = cam.y - pos->y;
    if (addExtra != 0)
    {
        struct Vec2s extra;

        Sub_0800E278(gs, &extra);
        out->x += extra.x;
        out->y += extra.y;
    }
}

// 0x080679DC
void Sub_080679DC(struct Vec2s *pos, u16 *dst, u16 *src, u16 srcWidth, u16 srcHeight)
{
    vu32 zero;
    s16 x = pos->x;
    s16 y = pos->y;
    s16 startX;
    s16 countX;
    s16 startY;
    s16 countY;

    zero = 0;
    CpuSet((void *)&zero, dst, CPU_SET_SRC_FIXED | CPU_SET_32BIT | 0x200);
    if (x >= srcWidth * 8 || x < -240 || y >= srcHeight * 8 || y < -160)
        return;

    startX = x / 8;
    if (startX > 0)
    {
        countX = srcWidth - startX;
        if (countX > 30)
            countX = 30;
    }
    else
    {
        countX = startX + 30;
        startX = 0;
    }

    startY = y / 8;
    if (startY > 0)
    {
        countY = srcHeight - startY;
        if (countY > 30)
            countY = 30;
    }
    else
    {
        countY = startY + 30;
        startY = 0;
    }

    for (y = startY; y < startY + countY; y++)
    {
        for (x = startX; x < startX + countX; x++)
            dst[y * 32 + x] = src[srcWidth * y + x];
    }
}

// 0x08067B14
void Sub_08067B14(struct Unk680A0 *work)
{
    struct Vec2s worldPos = work->pos;
    struct Vec2s screenPos;

    worldPos.x += work->shake.x;
    worldPos.y += work->shake.y;
    Sub_08067984(work->gs, &worldPos, &screenPos, work->unk1D);
    Sub_080679DC(&screenPos, work->dstTilemap, work->srcTilemap, 32, 32);
    Bg_ChangeX(work->bg, screenPos.x << 8, 0);
    Bg_ChangeY(work->bg, screenPos.y << 8, 0);
    Bg_CopyToTilemapRect(work->bg, work->dstTilemap, 0, 0, 32, 32);
    Bg_CopyTilemapBufferToVram(work->bg);
}

// 0x08067BB4
struct SpriteObj *Sub_08067BB4(const struct SpriteTemplate *tpl, u8 priority, const struct Vec2s *pos, const struct SpriteFrameTiles *tiles)
{
    u8 tileCount = gUnk_08336F40[tpl->shapeSize];
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(tpl, pos->x, pos->y, priority);

    Sprite_AllocTiles((struct Sprite *)sprite, tiles, tileCount, 0x19C, 0x264);
    SpriteAnim_Start(sprite, 0, 0);
    sprite->useCamera = 1;
    sprite->hidden = 1;
    return sprite;
}

// 0x08067C0C
void Sub_08067C0C(struct SpriteObj **spritePtr)
{
    if (*spritePtr != NULL)
    {
        Sub_080066B8((*spritePtr)->tileNum, (*spritePtr)->tileCount);
        Sprite_Clear((struct Sprite *)(*spritePtr));
        *spritePtr = NULL;
    }
}

// 0x08067C30
s32 Sub_08067C30(struct Unk680A0 *work, struct SpriteObj *sprite, const struct Vec2s *offset, s32 applyYShake)
{
    struct Rect16 rect;
    s32 ret;

    sprite->oam.bits.priority = work->priority;
    gUnk_030019B0.x = offset->x + work->pos.x;
    gUnk_030019B0.y = offset->y + work->pos.y;
    if (work->shakeXEnabled != 0)
        gUnk_030019B0.x += work->shake.x;
    if (applyYShake != 0)
        gUnk_030019B0.y += work->shake.y;
    Sub_08012C08(&rect, &gUnk_030019B0, 16, 16);
    if (Sub_0800DDD4(work->gs, &rect) == 0)
    {
        sprite->hidden = 1;
        ret = 0;
    }
    else
    {
        sprite->x = gUnk_030019B0.x;
        sprite->y = gUnk_030019B0.y;
        sprite->hidden = 0;
        ret = 1;
    }
    return ret;
}

// 0x08067CBC
void Sub_08067CBC(struct Unk680A0 *work, struct SpriteObj *sprite, const struct Vec2s *offset, const struct AnimCmd *anim, s32 applyYShake)
{
    if (Sub_08067C30(work, sprite, offset, applyYShake) != 0)
        SpriteAnim_Update(sprite, anim);
}

// 0x08067CDC
void Sub_08067CDC(struct Unk680A0 *work, struct SpriteObj *sprite, const struct Vec2s *offset, const struct AnimOffsetCmd *anim, s32 applyYShake)
{
    if (Sub_08067C30(work, sprite, offset, applyYShake) != 0)
        SpriteAnimOffset_Update(sprite, anim, 0);
}

// 0x08067CFC
void Sub_08067CFC(struct Unk680A0 *work)
{
    s32 i;

    for (i = 0; i < 5; i++)
        work->wheelSprites[i] = Sub_08067BB4(&gUnk_08336F4C, 0x98, &gUnk_08336FFC[work->type][i], gUnk_08336F50);
}

// 0x08067D3C
void Sub_08067D3C(struct Unk680A0 *work)
{
    s32 i;

    for (i = 0; i < 5; i++)
    {
        if (work->unk16 == 0)
            Sub_08067CDC(work, work->wheelSprites[i], &gUnk_08336FFC[work->type][i], gUnk_08336F60, 0);
        else
            Sub_08067CDC(work, work->wheelSprites[i], &gUnk_08336FFC[work->type][i], gUnk_08336F78, 0);
    }
}

// 0x08067DA0
void Sub_08067DA0(struct Unk680A0 *work)
{
    work->spr0 = Sub_08067BB4(&gUnk_08336F90, 0x96, &gUnk_08336FEC, gUnk_08336F94);
}

// 0x08067DC4
void Sub_08067DC4(struct Unk680A0 *work)
{
    work->spr1 = Sub_08067BB4(&gUnk_08336FC0, 0x97, &gUnk_08336FF4, gUnk_08336FC4);
}

// 0x08067DE8
void Sub_08067DE8(struct Unk680A0 *work)
{
    work->spr2 = Sub_08067BB4(&gUnk_08336FD4, 0x99, &gUnk_08336FF8, gUnk_08336FD8);
}

// 0x08067E0C
void Sub_08067E0C(struct Unk680A0 *work)
{
    if (work->unk15 == 0)
        Sub_08067CBC(work, work->spr0, &gUnk_08336FEC, gUnk_08336FAC, 1);
    else
        Sub_08067CBC(work, work->spr0, &gUnk_08336FF0, gUnk_08336FB4, 0);
    if (work->type == 1)
        work->spr0->hidden = 1;
}

// 0x08067E60
void Sub_08067E60(struct Unk680A0 *work)
{
    Sub_08067CBC(work, work->spr1, &gUnk_08336FF4, gUnk_08336FCC, 1);
}

// 0x08067E84
void Sub_08067E84(struct Unk680A0 *work)
{
    Sub_08067CBC(work, work->spr2, &gUnk_08336FF8, gUnk_08336FE0, 1);
    work->spr2->oam.bits.priority = work->priority + 1;
    if (work->type == 1)
        work->spr2->hidden = 1;
}

// 0x08067ED0
void Sub_08067ED0(struct Unk680A0 *work)
{
    Sub_08067B14(work);
    Sub_08067D3C(work);
    if (work->type == 0)
    {
        Sub_08067E84(work);
        Sub_08067E0C(work);
        Sub_08067E60(work);
    }
    Sub_080678A0(work);
}

// 0x08067F04
void Sub_08067F04(struct Unk680A0 *work)
{
    s32 i;

    for (i = 0; i < 5; i++)
        Sub_08067C0C(&work->wheelSprites[i]);
    if (work->type == 0)
    {
        Sub_08067C0C(&work->spr0);
        Sub_08067C0C(&work->spr1);
        Sub_08067C0C(&work->spr2);
    }
}

// 0x08067F40
void Sub_08067F40(struct Unk680A0 *work)
{
    struct KeyState *keys = Input_GetKeyState();

    if (keys->held & 0x200)
        Sub_080677C4(work, -4, 0);
    else if (keys->held & 0x100)
        Sub_080677C4(work, 4, 0);
}

// 0x08067F7C
s32 Sub_08067F7C(struct Unk680A0 *work)
{
    switch (work->step)
    {
    case 0:
        Bg_HideAndSync(work->bg);
        Bg_SetAttribute(work->bg, 7, work->priority);
        Bg_SetAttribute(work->bg, 1, 2);
        Bg_SetAttribute(work->bg, 2, 29);
        Bg_SetAttribute(work->bg, 3, 0);
        if (work->type == 0)
        {
            Sub_08048714(work->bg, gUnk_08334DE0, 0, 0, 0);
            Sub_08018E94(gUnk_08333940, work->palette * 16, 32);
            Sub_08067908(work);
        }
        else
        {
            Sub_08048714(work->bg, gUnk_08335F2C, 0, 0, 0);
            Sub_08018E94(gUnk_08335F0C, work->palette * 16, 32);
            Sub_0806795C(work);
        }
        Sub_08018E94(gUnk_08333960, 0x150, 0x80);
        work->step++;
        break;
    case 1:
        if (Sub_080486FC() == 0)
        {
            Sub_08067B14(work);
            work->step++;
        }
        break;
    case 2:
        Bg_ShowAndSync(work->bg);
        if (work->type == 0)
        {
            Sub_08067DA0(work);
            Sub_08067DC4(work);
            Sub_08067DE8(work);
        }
        Sub_08067CFC(work);
        Sub_080677A0(work, 1);
        break;
    }
    return 0;
}

// 0x08068080
s32 Sub_08068080(struct Unk680A0 *work)
{
    work->shakeYEnabled = 1;
    work->unk15 = 0;
    work->unk16 = 0;
    return 0;
}

// 0x08068090
s32 Sub_08068090(struct Unk680A0 *work)
{
    work->shakeYEnabled = 1;
    work->unk15 = 1;
    work->unk16 = 1;
    return 0;
}

// 0x0806809C
s32 Sub_0806809C(struct Unk680A0 *work)
{
    return 1;
}

// 0x080680A0
void Sub_080680A0(struct Task *task, struct Unk680A0 *work)
{
    if (GameState_AreTasksStopped(work->gs) != 0 || gUnk_0833705C[work->state](work) != 0)
    {
        Sub_08067F04(work);
        Bg_HideAndSync(work->bg);
        Task_Destroy(work->drawTask);
        Free(work);
        Task_Destroy(task);
    }
}

// 0x080680EC
void Sub_080680EC(struct Task *task, struct Unk680A0 *work)
{
    if (work->state != 0 && work->hidden == 0)
        Sub_08067ED0(work);
}

// 0x08068104
struct Task *Sub_08068104(struct GameState *gs, s32 type, s32 bg, s32 palette, s16 x, s16 y, s32 unk1D)
{
    struct Unk680A0 *work = AllocZeroed(sizeof(struct Unk680A0));
    struct Task *task = Task_Create((TaskFunc)Sub_080680A0, work, 0x2300);

    work->gs = gs;
    work->type = type;
    work->hidden = 0;
    work->state = 0;
    work->priority = 1;
    work->unk1D = unk1D;
    work->bg = bg;
    work->palette = palette;
    work->pos.x = x;
    if (type == 0)
        work->pos.y = y - 136;
    else
        work->pos.y = y - 96;
    work->prevPos = work->pos;
    work->drawTask = Task_Create((TaskFunc)Sub_080680EC, work, 0x3003);
    return task;
}

// 0x080681A4
void Sub_080681A4(void)
{
    struct Unk682C0 *work = gUnk_0203605C;

    if (work != NULL)
        *(vu16 *)(0x04000000 + gBgHofsRegs[work->bg]) = gUnk_03005450[work->bufIdx][0];
    Dma0_ApplyVBlank();
}

// 0x080681E4
void Sub_080681E4(struct Unk682C0 *work)
{
    u16 *buf;
    s32 i;
    s32 j;

    work->bufIdx = 0;
    buf = gUnk_03005450[0];
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 8; j++)
            buf[i * 8 + j] = 0;
    }
    buf = gUnk_03005450[1];
    for (i = 0; i < 20; i++)
    {
        u16 val = gUnk_0833808C[i];

        for (j = 0; j < 8; j++)
            buf[i * 8 + j] = val >> 8;
    }
}

// 0x08068248
void Sub_08068248(struct Unk682C0 *work)
{
    u16 *buf;
    s32 i;
    s32 j;

    if (work->bufIdx != 0)
        buf = gUnk_03005450[0];
    else
        buf = gUnk_03005450[1];
    for (i = 0; i < 20; i++)
    {
        work->lineScroll[i] += gUnk_0833808C[i];
        for (j = 0; j < 8; j++)
            buf[i * 8 + j] = work->lineScroll[i] >> 8;
    }
    Dma0_SetParam(0, (u32)&buf[1]);
    work->bufIdx = !work->bufIdx;
}

// 0x080682C0
void Sub_080682C0(struct Task *task, struct Unk682C0 *work)
{
    s32 i;

    if (GameState_AreTasksStopped(work->gs) != 0)
    {
        Sub_08068350();
        return;
    }
    switch (work->step)
    {
    case 0:
        work->tilemap = AllocZeroed(0x800);
        for (i = 0; i < 0x400; i++)
            work->tilemap[i] = (gUnk_0833788C[i] + work->baseTile) | (work->palette << 12);
        Sub_080681E4(work);
        Bg_LoadTilemap(work->bg, work->tilemap, 0x800, 0);
        work->step++;
        break;
    case 1:
        Bg_ShowAndSync(work->bg);
        Free(work->tilemap);
        work->step++;
        break;
    case 2:
        Sub_08068248(work);
        break;
    }
}

// 0x08068350
void Sub_08068350(void)
{
    struct Task *task = gUnk_0203605C->task;

    Dma0_Disable();
    Free(gUnk_0203605C);
    gUnk_0203605C = NULL;
    Task_Destroy(task);
}

// 0x08068378
struct Task *Sub_08068378(struct GameState *gs, s32 bg, s32 palette, s32 baseTile)
{
    struct Dma0Config cfg;
    vu16 zero;
    struct Unk682C0 *work;
    struct Task *task;

    Bg_ChangeX(bg, 0, 0);
    Bg_ChangeY(bg, 0, 0);
    Bg_LoadTiles(bg, gUnk_0833706C, 0x800, baseTile);
    Sub_08018E94(gUnk_0833786C, palette * 16, 32);
    zero = 0;
    CpuSet((void *)&zero, gUnk_03005450[0], CPU_SET_SRC_FIXED | 160);
    cfg.dst = 0x04000000 + gBgHofsRegs[bg];
    cfg.src = (u32)&gUnk_03005450[0][1];
    cfg.cnt = 0xA2600001;
    Dma0_Init(&cfg);
    Irq_SetVBlankCallback(Sub_080681A4);
    Dma0_Enable();
    work = AllocZeroed(sizeof(struct Unk682C0));
    task = Task_Create((TaskFunc)Sub_080682C0, work, 0x3003);
    work->gs = gs;
    work->task = task;
    work->bg = bg;
    work->baseTile = baseTile;
    work->palette = palette;
    gUnk_0203605C = work;
    return task;
}

// 0x08068450
void Sub_08068450(struct Unk68518 *work)
{
    if (work->parent != NULL)
    {
        Sub_08067CBC(work->parent, work->sprite, &work->pos, gUnk_0833952C[work->animId], 1);
    }
    else
    {
        if (work->anchor != NULL)
        {
            struct Rect16 rect;

            gUnk_030019B4.x = work->pos.x + work->anchor->x;
            gUnk_030019B4.y = work->pos.y + work->anchor->y;
            Sub_08012C08(&rect, &gUnk_030019B4, 16, 16);
            if (Sub_0800DDD4(work->gs, &rect) != 0)
            {
                work->sprite->x = gUnk_030019B4.x;
                work->sprite->y = gUnk_030019B4.y;
                work->sprite->hidden = 0;
            }
            else
            {
                work->sprite->hidden = 1;
            }
        }
        else
        {
            gUnk_030019B4 = work->pos;
            work->sprite->hidden = 0;
        }
        SpriteAnim_Update(work->sprite, gUnk_0833952C[work->animId]);
    }
    work->sprite->oam.bits.priority = work->bgPriority;
    work->sprite->priority = work->oamPriority;
}

// 0x08068518
void Sub_08068518(struct Task *task, struct Unk68518 *work)
{
    if (GameState_AreTasksStopped(work->gs) != 0)
    {
        Sub_08067C0C(&work->sprite);
        Task_DestroyWithData(task);
        return;
    }
    work->pos.x += work->vel.x;
    work->pos.y += work->vel.y;
    Sub_08068450(work);
}

// 0x08068554
void Sub_08068554(struct Task *task, u32 cmd)
{
    struct Unk68518 *work = Task_GetArg(task);

    switch (cmd)
    {
    case 0:
        Sub_08067C0C(&work->sprite);
        Task_DestroyWithData(task);
        break;
    case 1:
        goto set_anim;
    case 2:
    set_anim:
        work->animId = cmd;
        SpriteAnim_Start(work->sprite, 0, 0);
        break;
    case 3:
        work->animId = cmd;
        SpriteAnim_Start(work->sprite, 0, 0);
        break;
    }
}

// 0x080685A0
void Sub_080685A0(struct Task *task, u8 bgPriority, u8 oamPriority)
{
    struct Unk68518 *work = Task_GetArg(task);

    work->bgPriority = bgPriority;
    work->oamPriority = oamPriority;
}

// 0x080685BC
struct SpriteObj *Sub_080685BC(struct Task *task)
{
    struct Unk68518 *work = Task_GetArg(task);

    return work->sprite;
}

// 0x080685C8
void Sub_080685C8(struct Task *task, s16 dx, s16 dy)
{
    struct Unk68518 *work = Task_GetArg(task);

    work->pos.x += dx;
    work->pos.y += dy;
}

// 0x080685F4
struct Task *Sub_080685F4(struct GameState *gs, struct Unk680A0 *parent)
{
    struct Unk68518 *work = AllocZeroed(sizeof(struct Unk68518));
    struct Task *task = Task_Create((TaskFunc)Sub_08068518, work, 0x3004);

    work->gs = gs;
    work->parent = parent;
    work->unk04 = 0;
    work->pos.x = gUnk_0833953C.x;
    work->pos.y = gUnk_0833953C.y;
    work->animId = 0;
    work->bgPriority = 2;
    work->oamPriority = 0x7F;
    work->sprite = Sub_08067BB4(&gUnk_083394D8, 0x7F, &work->pos, gUnk_083394DC);
    work->sprite->hidden = 1;
    work->sprite->useCamera = 1;
    Sub_08018E94(gUnk_083394B4, 0x1A0, 32);
    return task;
}

// 0x08068678
struct Task *Sub_08068678(struct GameState *gs, u8 palette, s16 x, s16 y)
{
    struct SpriteTemplate tpl = gUnk_083394D8;
    struct Unk68518 *work;
    struct Task *task;

    tpl.paletteNum = palette;
    work = AllocZeroed(sizeof(struct Unk68518));
    task = Task_Create((TaskFunc)Sub_08068518, work, 0x3004);
    work->gs = gs;
    work->parent = NULL;
    work->unk04 = 0;
    work->pos.x = x;
    work->pos.y = y;
    work->animId = 0;
    work->bgPriority = 1;
    work->oamPriority = 0x7F;
    work->sprite = Sub_08067BB4(&tpl, 0x7F, &work->pos, gUnk_083394DC);
    work->sprite->hidden = 1;
    work->sprite->useCamera = 1;
    Sub_08018E94(gUnk_083394B4, palette * 16 + 0x100, 32);
    return task;
}

// 0x0806872C
void Sub_0806872C(struct Task *task, void *arg)
{
    struct SpriteTemplate tpl = { 2, 2, 0 };
    struct Unk6872C *work = arg;

    switch (work->step)
    {
    case 0:
        tpl.paletteNum = 9;
        work->sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&tpl, work->pos.x, work->pos.y, 0x7F);
        Sprite_AllocTiles((struct Sprite *)work->sprite, gUnk_0831662C, 16, 0x19C, 0x264);
        SpriteAnim_Start(work->sprite, 0, 0);
        work->sprite->useCamera = 1;
        work->sprite->hidden = 0;
        work->anim = 0;
        work->step = 1;
        break;
    case 1:
        break;
    case 2:
        work->timer = 0;
        work->anim = 0;
        work->step = 3;
    case 3:
        work->pos.y += gUnk_08339544[work->timer];
        work->timer++;
        if (work->timer > 11)
        {
            work->anim = 0;
            work->step = 1;
        }
        break;
    case 4:
        work->timer = 0;
        work->anim = 4;
        work->unk0F = 0;
        work->step = 5;
    case 5:
        if (work->dir != 0)
            work->pos.x++;
        else
            work->pos.x--;
        break;
    case 6:
        Sub_080066B8(work->sprite->tileNum, work->sprite->tileCount);
        Sprite_Clear((struct Sprite *)work->sprite);
        Task_DestroyWithData(task);
        return;
    }
    work->sprite->x = work->pos.x;
    work->sprite->y = work->pos.y;
    SpriteAnimOffset_Update(work->sprite, gUnk_083168A4[work->anim + work->dir], 0);
}

// 0x0806886C
void Sub_0806886C(struct Task *task, u32 step)
{
    struct Unk6872C *work = Task_GetArg(task);

    work->step = step;
}

// 0x0806887C
void Sub_0806887C(struct Task *task, s32 anim)
{
    struct Unk6872C *work = Task_GetArg(task);

    if (work->sprite != NULL)
    {
        work->anim = anim;
        SpriteAnim_Start(work->sprite, 0, 0);
        SpriteAnimOffset_Update(work->sprite, gUnk_083168A4[work->anim + work->dir], 0);
    }
}

// 0x080688B8
struct Task *Sub_080688B8(struct GameState *gs, s16 x, s16 y, s32 dir)
{
    struct Unk6872C *work;
    struct Task *task;

    Sub_08018E94(gUnk_08234BAC, 0x190, 32);
    work = AllocZeroed(sizeof(struct Unk6872C));
    task = Task_Create((TaskFunc)Sub_0806872C, work, 0x2000);
    work->gs = gs;
    work->dir = dir;
    work->pos.x = x;
    work->pos.y = y;
    return task;
}

// 0x08068910
struct SpriteObj *Sub_08068910(struct Task *task)
{
    struct Unk6872C *work = Task_GetArg(task);

    return work->sprite;
}

// 0x0806891C
void Sub_0806891C(struct Unk68DC4 *work)
{
    work->state++;
    work->step = 0;
}

// 0x08068928
s32 Sub_08068928(struct Unk68DC4 *work)
{
    if (gUnk_08339550[work->state].skippable != 0 && work->skippable != 0)
        return 1;
    return 0;
}

// 0x08068950
void Sub_08068950(struct Task *task, struct Unk68DC4 *work)
{
    if (Sub_08068928(work) != 0 && Sub_08019B88() == 0 && (Input_GetKeyState()->pressed & 8))
    {
        Task_SetFunc(task, (TaskFunc)Sub_08068D4C);
        work->step = 0;
    }
}

// 0x08068990
s32 Sub_08068990(struct Unk68DC4 *work)
{
    s16 x;
    s16 y;
    struct Vec2s off;

    switch (work->step)
    {
    case 0:
        Sub_08029E54(115);
        Sub_080673E0(1);
        GameState_SetLockFlags(work->gs, 0x7F);
        Sub_08011A20(work->gs, 0);
        work->step++;
        break;
    case 1:
        if (Sub_080677A8(work->train) != 0)
        {
            Sub_080677AC(work->train, &x, &y);
            Sub_080677F0(work->train, &off);
            x += off.x;
            y += off.y;
            Sub_08030190(work->gs, x, y);
            Sub_0802140C(work->gs, 0);
            work->step++;
        }
        break;
    case 2:
        if (Sub_08019B88() == 0)
        {
            GameState_ClearLockFlags(work->gs, 0x7F);
            GameState_InitLockFlags(work->gs, 1);
            if (work->skippable != 0)
                Sub_080EDB80(work->gs, 12, 0x19C);
            Sub_0806891C(work);
        }
        break;
    }
    return 0;
}

// 0x08068A5C
s32 Sub_08068A5C(struct Unk68DC4 *work)
{
    s16 x;
    s16 y;

    switch (work->step)
    {
    case 0:
        Sub_0803044C(work->gs, 8, 0);
        Sub_080677C4(work->train, 8, 0);
        Sub_080677AC(work->train, &x, &y);
        if (x >= work->target.x - 16)
        {
            Sub_08029E54(116);
            Sub_08067848(work->train, &x, &y, 0);
            Sub_0805D8A8(work->gs, x, y, 0);
            work->timer = 0;
            work->step++;
        }
        break;
    case 1:
        Sub_0803044C(work->gs, 4, 0);
        Sub_080677C4(work->train, 4, 0);
        Sub_080677AC(work->train, &x, &y);
        if (x >= work->target.x)
        {
            Sub_080677A0(work->train, 2);
            Sub_0806891C(work);
        }
        break;
    }
    return 0;
}

// 0x08068B14
s32 Sub_08068B14(struct Unk68DC4 *work)
{
    struct Vec2s target;

    switch (work->step)
    {
    case 0:
        work->timer++;
        if (work->timer > 30)
        {
            Sub_080117BC(work->gs, &target);
            target.x -= 120;
            target.y -= 120;
            Sub_080675B8(work->gs, &target, 4);
            work->step++;
        }
        break;
    case 1:
        if (Sub_08067608() != 0)
            work->step++;
        break;
    case 2:
        Sub_0806891C(work);
        break;
    }
    return 0;
}

// 0x08068B80
s32 Sub_08068B80(struct Unk68DC4 *work)
{
    switch (work->step)
    {
    case 0:
        Sub_08011A20(work->gs, 1);
        Sub_0802140C(work->gs, 1);
        work->timer = 0;
        work->step++;
        break;
    case 1:
        work->gs->keys.held = 0;
        work->gs->keys.pressed = 0;
        work->timer++;
        if (work->timer > 29)
        {
            GameState_ClearLockFlags(work->gs, 1);
            work->step++;
        }
        else
        {
            break;
        }
    case 2:
        work->gs->keys.held = 0;
        work->gs->keys.pressed = 0;
        if (Sub_08048938(work->gs) != 0)
        {
            Sub_0802140C(work->gs, 1);
            work->timer = 0;
            work->step++;
        }
        break;
    case 3:
        work->gs->keys.held = 0;
        work->gs->keys.pressed = 0;
        work->timer++;
        if (work->timer > 30)
        {
            work->timer = 0;
            work->step++;
            Sub_0806891C(work);
        }
        break;
    }
    return 0;
}

// 0x08068C1C
s32 Sub_08068C1C(struct Unk68DC4 *work)
{
    struct Vec2s pos;
    struct Rect16 rect;

    work->gs->keys.held = 0x10;
    work->gs->keys.pressed = 0;
    Sub_08011728(work->gs, &pos.x, &pos.y);
    Sub_0800E014(work->gs, &rect);
    work->timer++;
    if (work->timer > 19)
    {
        GameState_SetLockFlags(work->gs, 1);
        Sub_0802140C(work->gs, 1);
        work->timer = 0;
        Sub_0806891C(work);
    }
    return 0;
}

// 0x08068C70
s32 Sub_08068C70(struct Unk68DC4 *work)
{
    work->gs->keys.held = 0;
    work->gs->keys.pressed = 0;
    Sub_0806B820(work->gs);
    Sub_0806891C(work);
    return 0;
}

// 0x08068C94
s32 Sub_08068C94(struct Unk68DC4 *work)
{
    struct Vec2s pos;
    struct Rect16 rect;

    if (Sub_0806B864() != 1)
    {
        work->gs->keys.held = 0x10;
        work->gs->keys.pressed = 0;
        Sub_08011728(work->gs, &pos.x, &pos.y);
        Sub_0800E014(work->gs, &rect);
        if (rect.unk6 + 32 < pos.x)
            Sub_0806891C(work);
    }
    return 0;
}

// 0x08068CE4
s32 Sub_08068CE4(struct Unk68DC4 *work)
{
    work->gs->keys.held = 0;
    work->gs->keys.pressed = 0;
    switch (work->step)
    {
    case 0:
        Sub_08019084(0xFFFFFFFF, -2, 0, 16, 0);
        work->step++;
        break;
    case 1:
        if (Sub_08019B88() == 0)
        {
            GameState_SetLockFlags(work->gs, 0x7F);
            Sub_0800CCA4(work->gs, 0x4A, 0xFF, NULL, NULL);
            return 1;
        }
        break;
    }
    return 0;
}

// 0x08068D4C
void Sub_08068D4C(struct Task *task, struct Unk68DC4 *work)
{
    switch (work->step)
    {
    case 0:
        Sub_0802A0B0(115);
        Sub_080EDBA8();
        Sub_08067624();
        GameState_SetLockFlags(work->gs, 0x7F);
        Sub_08019084(0xFFFFFFFF, -2, 0, 16, 0);
        work->step++;
        break;
    case 1:
        if (Sub_08019B88() == 0)
        {
            Sub_0806405C();
            GameState_SetLockFlags(work->gs, 0x7F);
            Sub_0800CCA4(work->gs, 0x4A, 0xFF, NULL, NULL);
            Task_DestroyWithData(task);
        }
        break;
    }
}

// 0x08068DC4
void Sub_08068DC4(struct Task *task, struct Unk68DC4 *work)
{
    if (gUnk_08339550[work->state].func(work) != 0)
    {
        if (work->skippable != 0)
            Sub_080EDBA8();
        Free(work);
        Task_Destroy(task);
    }
    else
    {
        Sub_08068950(task, work);
    }
}
