#include "engine_4804c.h"
#include "math_rng.h"

#define DISPLAY_CENTER_X   120
#define DISPLAY_CENTER_Y   80

#define OBJECT_INDEX_NONE  0xFF
#define TASK_PRIORITY_GFX  0x100

#define OBJ_VRAM_ADDR(tile) ((void *)(0x06010000 + (tile) * 32))
#define CPU_FILL32(size)    (0x05000000 | ((size) / 4))

#define abs(x) ((x) < 0 ? -(x) : (x))

struct ObjAffineDstData
{
    s16 pa;
    s16 pb;
    s16 pc;
    s16 pd;
};

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern u16 ArcTan2(s16 x, s16 y);
extern u16 Sqrt(u32 value);
extern s32 Mod(s32 num, s32 denom);
extern void CpuSet(const void *src, void *dst, u32 control);
extern void LZ77UnCompWram(const void *src, void *dst);
extern void ObjAffineSet(const struct ObjAffineSrcData *src, struct ObjAffineDstData *dst, s32 count, s32 offset);
extern bool8 Sub_0800DDD4(struct GameState *gs, const struct MapRect *rect);        // Is on screen
extern void Sub_0800E044(struct GameState *gs, struct MapOffset *out);              // Camera position
extern bool32 Sub_0800E18C(struct GameState *gs, s16 *x, s16 *y);         // Move the camera
extern u8 Sub_080118A8(struct GameState *gs);
extern void Sub_08011A20(struct GameState *gs, u32 cameraMode);
extern void Sub_08011A84(struct GameState *gs, const struct MapRect *rect);
extern u32 Sub_08012310(struct GameState *gs, u32 type, s32 *pos, u32 value, u32 part); // Find a room object
extern void Sub_08012710(struct GameState *gs, u8 index, struct RoomObject *out);
extern void Sub_08012BAC(struct MapOffset *point, s16 x, s16 y);
extern bool32 Sub_08012D78(const struct MapRect *a, const struct MapRect *b);       // Do rectangles overlap
extern s32 Sub_080175A8(struct GameState *gs);
extern s32 Sub_08017604(struct GameState *gs, struct MapRect *out);
extern void Sub_08017780(struct GameState *gs);
extern s32 Player_GetDrillGear(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern bool32 Sub_0801DE88(s16 amount);                                             // Change player energy
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_0802E590(struct GameState *gs, struct MapRect *out, s32 index);
extern bool32 Sub_0802F478(struct GameState *gs);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);
extern s32 Sub_080304C8(struct GameState *gs);

// ---------------------------------------------------------------- Gear icons

// 0x0804804C
void Sub_0804804C(struct GearIcons *icons, s32 index)
{
    const struct MapOffset *offsets = gUnk_082CA11C;
    s32 count = gUnk_082CA15C[2];
    struct MapOffset shake;

    if (icons->shakeSteps[index] >= count)
        icons->shakeSteps[index] = 0;
    Sub_08012BAC(&shake, offsets[icons->shakeSteps[index]].x, offsets[icons->shakeSteps[index]].y);
    icons->sprites[index]->x = (gUnk_082CA0AC[index].x + shake.x) + icons->pos.x;
    icons->sprites[index]->y = (gUnk_082CA0AC[index].y + shake.y) + icons->pos.y;
}

// 0x080480C4
void Sub_080480C4(struct GearIcons *icons, s32 index)
{
    Sub_0804804C(icons, index);
    icons->timers[index]++;
    icons->shakeSteps[index]++;
}

// 0x080480EC
void Sub_080480EC(void)
{
    if (gUnk_02035A74 != NULL)
    {
        struct GearIcons *icons = gUnk_02035A74;
        s32 i;

        for (i = 0; i < GEAR_ICON_COUNT; i++)
        {
            Sub_080066B8(icons->sprites[i]->tileNum, icons->sprites[i]->tileCount);
            Sprite_Clear((struct Sprite *)icons->sprites[i]);
        }
        Task_Destroy(icons->task);
        Free(gUnk_02035A74);
        gUnk_02035A74 = NULL;
    }
}

// 0x08048134
void Sub_08048134(struct GearIcons *icons, s32 index)
{
    if (((icons->shownMask >> index) & 1) == 0)
    {
        SpriteAnim_Start(icons->sprites[index], 0, 0);
        icons->sprites[index]->oam.bits.affineMode = 0;
        icons->unk1C[index] = 0;
        icons->sprites[index]->priority = 23;
        icons->sprites[index]->x = gUnk_082CA0AC[index].x + icons->pos.x;
        icons->sprites[index]->y = gUnk_082CA0AC[index].y + icons->pos.y;
        icons->timers[index] = 0;
        SpriteAnimOffset_Update(icons->sprites[index], gUnk_082CA99C, OFFSET_MODE_FLIP_XY);
        icons->sprites[index]->oam.bits.matrixNum = 3;
        icons->shownMask |= 1 << index;
    }
}

// 0x080481F0
void Sub_080481F0(struct GameState *gs)
{
    s32 gearCount = GameState_GetGearCount(gs);
    s32 i;

    for (i = 0; i < gearCount; i++)
        gUnk_02035A74->sprites[i + 1]->hidden = FALSE;
    for (; i < GEAR_ICON_COUNT; i++)
        gUnk_02035A74->sprites[i + 1]->hidden = TRUE;
    gUnk_02035A74->sprites[0]->hidden = FALSE;
}

// 0x08048248
void Sub_08048248(struct GameState *gs)
{
    if (Player_GetDrillGear(gs) == 3)
    {
        gUnk_02035A74->unk14 = 1;
        gUnk_02035A74->unk22_1 = 0;
        gUnk_02035A74->unk22_0 = 0;
    }
}

// 0x08048278
void Sub_08048278(struct GameState *gs, struct MapOffset *out)
{
    *out = gUnk_082CA0AC[GameState_GetGearCount(gs)];
}

// 0x08048294
void Sub_08048294(s32 hidden)
{
    struct GearIcons *icons = gUnk_02035A74;
    s32 i;

    if (hidden == TRUE)
    {
        for (i = 0; i < GEAR_ICON_COUNT; i++)
            icons->sprites[i]->hidden = hidden;
    }
    else
    {
        Sub_080481F0(icons->gs);
    }
    SpriteAffine_SaveState(3, &icons->affine);
}

// 0x080482D0
void Sub_080482D0(s32 index, s32 hidden)
{
    if (index < GEAR_ICON_COUNT)
        gUnk_02035A74->sprites[index]->hidden = hidden;
}

// 0x080482F0
void Sub_080482F0(const struct MapOffset *pos)
{
    if (gUnk_02035A74 != NULL)
    {
        struct GearIcons *icons = gUnk_02035A74;
        s32 current;
        s32 i;

        icons->pos = *pos;
        current = Player_GetDrillGear(icons->gs);
        if (current != 3)
        {
            s32 gear = current;

            for (i = 0; i < GEAR_ICON_COUNT; i++)
            {
                if (i != gear)
                {
                    icons->sprites[i]->x = gUnk_082CA0AC[i].x + icons->pos.x;
                    icons->sprites[i]->y = gUnk_082CA0AC[i].y + icons->pos.y;
                }
            }
            Sub_0804804C(icons, gear);
        }
        else
        {
            for (i = 0; i < GEAR_ICON_COUNT; i++)
            {
                icons->sprites[i]->x = gUnk_082CA0AC[i].x + icons->pos.x;
                icons->sprites[i]->y = gUnk_082CA0AC[i].y + icons->pos.y;
            }
        }
    }
}

// ---------------------------------------------------------------- Geometry, damage and room objects

// 0x08048390
u32 Sub_08048390(s32 x, s32 y)
{
    return Sqrt((x * x + y * y) << 4) >> 2;
}

// 0x080483B0
s32 Sub_080483B0(const struct MapOffset *from, const struct MapOffset *to, u16 speed, struct Vec2i *velocity, u16 *angle)
{
    s16 dx = from->x - to->x;
    s16 dy = from->y - to->y;
    u16 direction = Sub_08048600(dx, dy);
    s32 frames = (s32)(Sub_08048390(abs(dx), abs(dy)) << 8) / speed;

    velocity->x = (abs(dx) << 16) / frames;
    velocity->y = (abs(dy) << 16) / frames;
    if (dx > 0)
        velocity->x = -velocity->x;
    if (dy > 0)
        velocity->y = -velocity->y;
    *angle = direction;
    return frames;
}

// 0x08048450
bool32 Sub_08048450(struct GameState *gs, s32 amount, const struct MapRect *rect, s32 arg3)
{
    if (Sub_0801DE88(amount) == TRUE)
        return TRUE;
    if (amount < 0)
    {
        GameState_SetInvincible(gs, 60);
        Sub_08011A84(gs, rect);
        Sub_0800B368(gs, arg3);
    }
    return FALSE;
}

// 0x08048490
bool32 Sub_08048490(struct GameState *gs, s32 amount, const struct MapRect *rect, s32 arg3)
{
    if (GameState_IsInvincible(gs) == TRUE)
        return FALSE;
    return Sub_08048450(gs, amount, rect, arg3);
}

// 0x080484B8
bool32 Sub_080484B8(struct GameState *gs)
{
    u8 state = Sub_080118A8(gs);
    u32 i;

    for (i = 0; i < ARRAY_COUNT(gUnk_082CAACC); i++)
    {
        if (gUnk_082CAACC[i] == state)
            return TRUE;
    }
    return FALSE;
}

// 0x080484E4
bool32 Sub_080484E4(struct GameState *gs, u32 value, u32 part, struct MapOffset *out)
{
    struct RoomObject object;
    s32 pos = 0;
    u32 index = Sub_08012310(gs, 148, &pos, value, part);

    if (index == OBJECT_INDEX_NONE)
        return FALSE;
    Sub_08012710(gs, index, &object);
    Sub_08012BAC(out, object.x, object.y);
    return TRUE;
}

// 0x08048530
bool32 Sub_08048530(struct GameState *gs, u32 value, u32 part, struct MapOffset *outA, struct MapOffset *outB, s32 grow)
{
    struct RoomObject objectA;
    struct RoomObject objectB;
    s32 pos = 0;
    u32 indexA;
    u32 indexB;

    indexA = Sub_08012310(gs, 83, &pos, value, part);
    if (indexA == OBJECT_INDEX_NONE)
        return FALSE;
    pos = 0;
    indexB = Sub_08012310(gs, 84, &pos, value, part);
    if (indexB == OBJECT_INDEX_NONE)
        return FALSE;
    Sub_08012710(gs, indexA, &objectA);
    Sub_08012710(gs, indexB, &objectB);
    Sub_08012BAC(outA, objectA.x, objectA.y);
    Sub_08012BAC(outB, objectB.x, objectB.y);
    if (grow == TRUE)
    {
        outA->x -= 8;
        outA->y -= 8;
        outB->x += 8;
        outB->y += 8;
    }
    return TRUE;
}

// 0x080485E8
u16 Sub_080485E8(s16 x, s16 y)
{
    return ArcTan2(x, y);
}

// 0x08048600
u16 Sub_08048600(s16 x, s16 y)
{
    u16 angle = Sub_080485E8(x, y);

    return -angle;
}

// 0x08048618
void Sub_08048618(struct MapRect *out, const struct MapOffset *pos, const struct MapRect *rect)
{
    out->left = pos->x + rect->left;
    out->right = pos->x + rect->right;
    out->top = pos->y + rect->top;
    out->bottom = pos->y + rect->bottom;
}

// 0x0804863C
s32 Sub_0804863C(s32 center, s32 height, u8 matrixNum)
{
    struct ObjAffineSrcData src;
    struct ObjAffineDstData matrix;
    s32 top;
    s32 scaled;

    SpriteAffine_GetSrc(matrixNum, &src);
    ObjAffineSet(&src, &matrix, 1, 2);
    top = center - height * 2;
    scaled = (top << 8) / matrix.pd;
    if (scaled > center * 2)
        scaled = center * 2;
    return -((top - scaled) / 2);
}

// 0x08048684
u16 Sub_08048684(void)
{
    return Sub_080065D0(412, 612, 16);
}

// 0x0804869C
void Sub_0804869C(u16 tileNum)
{
    Sub_080066B8(tileNum, 16);
}

// 0x080486AC
s32 Sub_080486AC(struct GameState *gs, s16 x)
{
    struct MapOffset camera;

    Sub_0800E044(gs, &camera);
    if (x < camera.x + DISPLAY_CENTER_X)
        return 2;
    return 3;
}

// ---------------------------------------------------------------- Loading compressed graphics

// 0x080486D8
void Sub_080486D8(void)
{
    s32 i;

    for (i = 0; i < TEMP_GFX_BUFFER_COUNT; i++)
        gUnk_02035AD0[i] = NULL;
    gUnk_02035ACC = 0;
}

// 0x080486FC
bool32 Sub_080486FC(void)
{
    if (!Bg_IsDmaBusy())
        return FALSE;
    return TRUE;
}

// 0x08048714
void *Sub_08048714(u8 bg, const void *src, u32 size, u16 offset, u8 isTilemap)
{
    u32 fullSize;
    void *buffer;

    if (gUnk_02035ACC == 0)
        Task_Create((TaskFunc)Sub_0804880C, NULL, TASK_PRIORITY_GFX);
    if (gUnk_02035ACC < TEMP_GFX_BUFFER_COUNT)
    {
        buffer = Sub_080487A4(src, &fullSize);
        if (size == 0)
            size = fullSize;
        if (buffer != NULL)
        {
            Sub_080487D4(bg, buffer, size, offset, isTilemap);
            gUnk_02035AD0[gUnk_02035ACC++] = buffer;
        }
        return buffer;
    }
    return NULL;
}

// 0x080487A4
void *Sub_080487A4(const void *src, u32 *size)
{
    void *buffer;

    ((u8 *)size)[0] = ((const u8 *)src)[1];
    ((u8 *)size)[1] = ((const u8 *)src)[2];
    ((u8 *)size)[2] = ((const u8 *)src)[3];
    ((u8 *)size)[3] = 0;
    buffer = Alloc(*size);
    if (buffer != NULL)
        LZ77UnCompWram(src, buffer);
    return buffer;
}

// 0x080487D4
u16 Sub_080487D4(u8 bg, const void *src, u16 size, u16 offset, u8 isTilemap)
{
    switch (isTilemap)
    {
    case 0:
    default:
        return Bg_LoadTiles(bg, src, size, offset);
    case 1:
        return Bg_LoadTilemap(bg, src, size, offset);
    }
}

// 0x0804880C
void Sub_0804880C(struct Task *task, void *arg)
{
    s32 i;

    if (!Sub_080486FC())
    {
        if (gUnk_02035ACC != 0)
        {
            for (i = 0; i < gUnk_02035ACC; i++)
            {
                Free(gUnk_02035AD0[i]);
                gUnk_02035AD0[i] = NULL;
            }
            gUnk_02035ACC = 0;
        }
        Task_Destroy(task);
    }
}

// 0x08048858
void Sub_08048858(struct Task *task, struct GfxCopy *copy)
{
    if (copy->request != -1)
    {
        if (Dma_CheckRequest(copy->request) == 0)
        {
            Free(copy->buffer);
            Free(copy);
            Task_Destroy(task);
        }
    }
    else
    {
        copy->request = Dma_RequestCopy(copy->buffer, copy->dest, copy->size, 0);
    }
}

// 0x080488A0
bool32 Sub_080488A0(void *dest, const void *src)
{
    u32 size;
    struct GfxCopy *copy;
    struct Task *task;

    copy = Alloc(sizeof(*copy));
    if (copy != NULL)
    {
        task = Task_Create((TaskFunc)Sub_08048858, copy, TASK_PRIORITY_GFX);
        if (task == NULL)
        {
            Free(copy);
        }
        else
        {
            copy->buffer = Sub_080487A4(src, &size);
            if (copy->buffer != NULL)
            {
                copy->dest = dest;
                copy->size = size;
                LZ77UnCompWram(src, copy->buffer);
                copy->request = Dma_RequestCopy(copy->buffer, dest, size, 0);
                return TRUE;
            }
            Free(copy);
            Task_Destroy(task);
        }
    }
    return FALSE;
}

// 0x0804891C
bool32 Sub_0804891C(void)
{
    if (Task_FindByFunc((TaskFunc)Sub_08048858) == NULL)
        return FALSE;
    return TRUE;
}

// ---------------------------------------------------------------- Player and screen queries

// 0x08048938
bool32 Sub_08048938(struct GameState *gs)
{
    if (Sub_080175A8(gs) == 2 && Sub_0802F478(gs) == TRUE && Sub_080118A8(gs) != 36)
        return TRUE;
    return FALSE;
}

// 0x08048968
bool32 Sub_08048968(struct GameState *gs)
{
    s32 type = GameState_GetUnk11(gs);

    if (type != 1 && type != 2 && Sub_0802F478(gs) != TRUE)
        return FALSE;
    return TRUE;
}

// 0x0804898C
void Sub_0804898C(struct GameState *gs)
{
    Sub_08017780(gs);
    Sub_08017C24(gs, 3);
    Sub_08017C24(gs, 0);
    Sub_0802FF64(gs, 0);
    if (Sub_080304C8(gs) == 2)
        Sub_0802140C(gs, 0);
    else
        Sub_0802140C(gs, 1);
}

// 0x080489D0
bool32 Sub_080489D0(struct GameState *gs, const struct MapRect *rect)
{
    struct MapRect body;

    Sub_0802E590(gs, &body, 0);
    if (Sub_08012D78(rect, &body) == TRUE)
    {
        if (body.left < rect->left)
            Sub_0803044C(gs, -(body.right - rect->left + 1), 0);
        else
            Sub_0803044C(gs, rect->right - body.left, 0);
        return TRUE;
    }
    return FALSE;
}

// 0x08048A30
bool32 Sub_08048A30(struct GameState *gs, const struct MapRect *rect)
{
    struct MapRect drill;

    if (Sub_08017604(gs, &drill) != 2 && Sub_08012D78(rect, &drill))
        return TRUE;
    return FALSE;
}

// 0x08048A5C
s32 Sub_08048A5C(s32 value)
{
    switch (value)
    {
    default:
        return -1;
    case 0:
        return 2;
    case 1:
        return 3;
    }
}

// 0x08048A78
s32 Sub_08048A78(s32 value)
{
    switch (value)
    {
    default:
        return -1;
    case 0:
        return 1;
    case 1:
        return 0;
    }
}

// 0x08048A94
void Sub_08048A94(const u8 *src, s32 bg, s32 offset, s32 width, s32 height)
{
    s32 rowSize = width * 32;
    s32 i;

    for (i = 0; i < height; i++)
        Bg_LoadTiles(bg, src + i * rowSize, rowSize, offset + i * 32);
}

// 0x08048AD8
s8 Sub_08048AD8(s32 index)
{
    return gUnk_082CAAE0[index];
}

// 0x08048AE8
bool32 Sub_08048AE8(struct GameState *gs, const struct SpriteObj *sprite, u8 halfWidth, u8 halfHeight)
{
    struct MapRect rect = {
        sprite->y - halfHeight,
        sprite->y + halfHeight,
        sprite->x - halfWidth,
        sprite->x + halfWidth,
    };

    return Sub_0800DDD4(gs, &rect);
}

// 0x08048B48
bool32 Sub_08048B48(struct GameState *gs, struct SpriteObj *sprite, u8 halfWidth, u8 halfHeight)
{
    if (Sub_08048AE8(gs, sprite, halfWidth, halfHeight) == TRUE)
    {
        sprite->hidden = FALSE;
        return TRUE;
    }
    sprite->hidden = TRUE;
    return FALSE;
}

// ---------------------------------------------------------------- Camera pan

// 0x08048B70
void Sub_08048B70(struct GameState *gs, struct MapOffset *target, s32 relative, s32 speed)
{
    Sub_08011A20(gs, 0);
    if (gUnk_02035A78.task == NULL)
    {
        if (relative == 0)
        {
            Sub_0800E044(gs, target);
            target->x += DISPLAY_CENTER_X;
            target->y += DISPLAY_CENTER_Y;
        }
        else
        {
            gUnk_02035A78.lastTarget = *target;
        }
        gUnk_02035A78.target = target;
        gUnk_02035A78.gs = gs;
        gUnk_02035A78.relative = relative;
        if (speed > 16)
            speed = 16;
        gUnk_02035A78.speed = speed;
        gUnk_02035A78.task = Task_Create((TaskFunc)Sub_08048C24, &gUnk_02035A78, 0x2100);
    }
}

// 0x08048BE4
void Sub_08048BE4(void)
{
    if (gUnk_02035A78.task != NULL)
    {
        Task_Destroy(gUnk_02035A78.task);
        gUnk_02035A78.task = NULL;
        Sub_08011A20(gUnk_02035A78.gs, 1);
    }
}

// 0x08048C08
bool32 Sub_08048C08(void)
{
    if (gUnk_02035A78.task == NULL)
        return FALSE;
    return TRUE;
}

// 0x08048C24
void Sub_08048C24(struct Task *task, struct CameraPan *pan)
{
    s16 deltaX, deltaY;
    struct MapOffset camera;

    if (GameState_AreTasksStopped(pan->gs) == TRUE)
    {
        Task_Destroy(task);
        gUnk_02035A78.task = NULL;
        return;
    }
    if (pan->relative == 0)
    {
        Sub_0800E044(pan->gs, &camera);
        camera.x += DISPLAY_CENTER_X;
        camera.y += DISPLAY_CENTER_Y;
        deltaX = pan->target->x - camera.x;
        deltaY = pan->target->y - camera.y;
    }
    else
    {
        deltaX = pan->target->x - pan->lastTarget.x;
        deltaY = pan->target->y - pan->lastTarget.y;
        pan->lastTarget = *pan->target;
    }
    if (deltaX > pan->speed)
        deltaX = pan->speed;
    else if (deltaX < -pan->speed)
        deltaX = -pan->speed;
    if (deltaY > pan->speed)
        deltaY = pan->speed;
    else if (deltaY < -pan->speed)
        deltaY = -pan->speed;
    Sub_0800E18C(pan->gs, &deltaX, &deltaY);
}

// ---------------------------------------------------------------- Jointed chains

// 0x08048CE4 (cyclic coordinate descent towards the target, then forward kinematics)
void Sub_08048CE4(s32 count, s16 *xs, s16 *ys, s16 *angles, u8 step, const s16 *maxAngles, const s16 *minAngles, s16 length, s16 targetX, s16 targetY, u8 *moves)
{
    s32 i;
    s32 targetDx, targetDy;
    s32 tipDx, tipDy;
    s32 upX, upY;
    s32 downX, downY;
    s32 current, up, down;
    s32 sine, cosine;
    s64 x, y;
    s64 newX, newY;
    u8 upStep, downStep;

    *moves = 0;
    for (i = 1; i < count; i++)
    {
        upX = 0;
        upY = 0;
        downX = 0;
        downY = 0;
        targetDx = targetX - xs[i];
        targetDy = targetY - ys[i];
        tipDx = xs[0] - xs[i];
        tipDy = ys[0] - ys[i];
        current = tipDx * targetDx + tipDy * targetDy;
        current <<= 12;
        if (maxAngles[i] != ANGLE_UNLIMITED && angles[i] + step > maxAngles[i])
            upStep = maxAngles[i] - angles[i];
        else
            upStep = step;
        if (minAngles[i] != ANGLE_UNLIMITED && angles[i] - step < minAngles[i])
            downStep = angles[i] - minAngles[i];
        else
            downStep = step;
        if (maxAngles[i] == ANGLE_UNLIMITED || angles[i] + upStep <= maxAngles[i])
        {
            cosine = Sub_08049500(upStep);
            sine = Sub_0804947C(upStep);
            upX = tipDx * cosine - tipDy * sine;
            upY = tipDx * sine + tipDy * cosine;
            up = targetDx * upX + targetDy * upY;
        }
        else
        {
            up = current;
        }
        if (minAngles[i] == ANGLE_UNLIMITED || angles[i] - downStep >= minAngles[i])
        {
            cosine = Sub_08049500(downStep);
            sine = Sub_0804947C(downStep);
            downX = tipDx * cosine + tipDy * sine;
            downY = tipDx * -sine + tipDy * cosine;
            down = targetDx * downX + targetDy * downY;
        }
        else
        {
            down = current;
        }
        if (up > current && up > down)
        {
            angles[i] += upStep;
            xs[0] = xs[i] + upX / 4096;
            ys[0] = ys[i] + upY / 4096;
            (*moves)++;
        }
        if (down > current && down > up)
        {
            angles[i] -= downStep;
            xs[0] = xs[i] + downX / 4096;
            ys[0] = ys[i] + downY / 4096;
            (*moves)++;
        }
        if (angles[i] < 0)
            angles[i] = 360 - angles[i];
        else if (angles[i] > 360)
            angles[i] -= 360;
    }

    x = length << 12;
    y = 0;
    for (i = count - 2; i >= 0; i--)
    {
        cosine = Sub_08049500(angles[i + 1]);
        sine = Sub_0804947C(angles[i + 1]);
        newX = (s64)cosine * x - (s64)sine * y;
        newY = (s64)sine * x + (s64)cosine * y;
        xs[i] = xs[i + 1] + newX / (1 << 24);
        ys[i] = ys[i + 1] + newY / (1 << 24);
        x = newX / 4096;
        y = newY / 4096;
    }
}

#define APPROACH(value, target, speed)                                      \
    ((target) >= (value) + (speed) ? (value) + (speed)                      \
     : (value) + ((target) <= (value) - (speed) ? -(speed) : 0))

// 0x08049114 (move the first joint, then relax the ones in between)
void Sub_08049114(s16 *xs, s16 *ys, s32 count, s16 targetX, s16 targetY, s16 speed, s16 maxLength, s32 iterations)
{
    float x = xs[0];
    float y = ys[0];
    float endX = xs[count - 1];
    float endY = ys[count - 1];
    float dx, dy;
    float length;
    s32 i, j;

    x = APPROACH(x, targetX, speed);
    y = APPROACH(y, targetY, speed);
    dx = x - endX;
    dy = y - endY;
    length = Sqrt(dx * dx + dy * dy);
    if (length > maxLength)
    {
        x = dx * maxLength / length + endX;
        y = dy * maxLength / length + endY;
    }
    xs[0] = x;
    ys[0] = y;
    for (i = 0; i < iterations; i++)
    {
        for (j = 1; j < count - 1; j++)
        {
            xs[j] = (xs[j - 1] + xs[j + 1]) / 2;
            ys[j] = (ys[j - 1] + ys[j + 1]) / 2;
        }
    }
}

// 0x0804934C
void Sub_0804934C(s32 count, struct SpriteObj **sprites, const s16 *xs, const s16 *ys, const s16 *angles)
{
    s32 i, j;

    for (i = 0; i < count - 1; i++)
    {
        s32 angle = 0;
        u16 rotation;

        for (j = i + 1; j < count; j++)
            angle += angles[j];
        if (angle < 0)
            angle = 360 - Mod(-angle, 360);
        else if (angle > 360)
            angle = Mod(angle, 360);
        rotation = -((angle * 256 / 360) << 8);
        SpriteAffine_SetAndApply(sprites[i]->oam.bits.matrixNum, 0x100, 0x100, rotation);
    }
    for (i = 0; i < count - 1; i++)
    {
        s32 distance;
        s32 halfWidth, halfHeight;

        distance = xs[i] - xs[i + 1];
        if (distance < 0)
            distance = -distance;
        halfWidth = distance / 2;
        distance = ys[i] - ys[i + 1];
        if (distance < 0)
            distance = -distance;
        halfHeight = distance / 2;
        if (xs[i] < xs[i + 1])
            sprites[i]->x = xs[i] + halfWidth;
        else
            sprites[i]->x = xs[i] - halfWidth;
        if (ys[i] < ys[i + 1])
            sprites[i]->y = ys[i] + halfHeight;
        else
            sprites[i]->y = ys[i] - halfHeight;
    }
}

// 0x0804947C
s16 Sub_0804947C(s16 degrees)
{
    u16 index;
    s16 value;
    s32 half;

    while (degrees > 360)
        degrees -= 360;
    while (degrees < 0)
        degrees += 360;
    index = degrees % 180;
    half = (degrees / 180) & 1;
    value = gUnk_082CAAE8[index];
    if (half != 0)
        return -value;
    return value;
}

// 0x08049500
s16 Sub_08049500(s16 degrees)
{
    while (degrees > 360)
        degrees -= 360;
    while (degrees < 0)
        degrees += 360;
    return SinDeg(degrees + 90);
}

// ---------------------------------------------------------------- OBJ tile cache

// 0x0804955C
void Sub_0804955C(void)
{
    u32 zero = 0;

    CpuSet(&zero, gUnk_02035A8C, CPU_FILL32(sizeof(gUnk_02035A8C)));
}

// 0x0804957C
void Sub_0804957C(void)
{
    s32 i;

    for (i = 0; i < TILE_CACHE_SIZE; i++)
    {
        if (gUnk_02035A8C[i].tiles != NULL)
            Sub_080066B8(gUnk_02035A8C[i].tileNum, gUnk_02035A8C[i].size / 32);
    }
}

// 0x080495A4
void Sub_080495A4(void)
{
    s32 i;

    for (i = 0; i < TILE_CACHE_SIZE; i++)
    {
        if (gUnk_02035A8C[i].tiles != NULL)
        {
            u16 tileNum = Sub_080065D0(412, 612, gUnk_02035A8C[i].size / 32);

            Dma_RequestCopy(gUnk_02035A8C[i].tiles, OBJ_VRAM_ADDR(tileNum), gUnk_02035A8C[i].size, DMA_REQUEST_32BIT);
            gUnk_02035A8C[i].tileNum = tileNum;
        }
    }
}

// 0x080495F0
s32 Sub_080495F0(const void *tiles, s32 tileNum, s32 size)
{
    s32 i;

    for (i = 0; i < TILE_CACHE_SIZE; i++)
    {
        if (gUnk_02035A8C[i].tiles == NULL)
        {
            gUnk_02035A8C[i].tiles = tiles;
            gUnk_02035A8C[i].tileNum = tileNum;
            gUnk_02035A8C[i].size = size;
            return i;
        }
    }
    return TILE_CACHE_NONE;
}

// 0x08049624
s32 Sub_08049624(const void *tiles)
{
    s32 i;

    for (i = 0; i < TILE_CACHE_SIZE; i++)
    {
        if (gUnk_02035A8C[i].tiles == tiles)
            return gUnk_02035A8C[i].tileNum;
    }
    return TILE_CACHE_NONE;
}

// 0x0804964C
bool32 Sub_0804964C(const void *tiles)
{
    s32 i;

    for (i = 0; i < TILE_CACHE_SIZE; i++)
    {
        if (gUnk_02035A8C[i].tiles == tiles)
        {
            Sub_080066B8(gUnk_02035A8C[i].tileNum, gUnk_02035A8C[i].size / 32);
            gUnk_02035A8C[i].tiles = NULL;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x08049680
s32 Sub_08049680(const void *tiles, s32 size, s32 allocSize)
{
    s32 tileNum = Sub_08049624(tiles);

    if (tileNum == TILE_CACHE_NONE)
    {
        tileNum = Sub_080065D0(412, 612, allocSize / 32);
        Sub_080495F0(tiles, tileNum, allocSize);
        Dma_RequestCopy(tiles, OBJ_VRAM_ADDR(tileNum), size, DMA_REQUEST_32BIT);
    }
    return tileNum;
}

// 0x080496DC
bool32 Sub_080496DC(const void *tiles)
{
    if (Sub_08049624(tiles) == TILE_CACHE_NONE)
        return FALSE;
    Sub_0804964C(tiles);
    return TRUE;
}

// 0x08049700
s32 Sub_08049700(const void *tiles, s32 size)
{
    return Sub_08049680(tiles, size, 0x200);
}
