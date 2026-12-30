#include "engine_7cc54.h"
#include "dma_heap.h"
#include "math_rng.h"
#include "engine_12000.h"
#include "engine_1a004.h"
#include "map_table_tilemap.h"

// Which background Sub_0800D79C is asked about (see engine_0c428.h)
#define BG_SLOT_LINKED  1
#define BG_SLOT_BACK    3
#define BG_FIELD_NUMBER 2

extern s32 Sub_0800D79C(struct Room *room, u32 slot, u32 field);
extern void Sub_0800E014(struct Room *room, struct MapRect *out);
extern void Sub_0800E044(struct Room *room, struct MapOffset *out);
extern void Sub_0800E1CC(s16 *x, s16 *y);
extern void Sub_0800F770(s16 x, s16 y);
extern void Sub_0800FCD8(struct Room *room, struct MapRect *out);
extern void Sub_0800FCFC(struct Room *room, struct MapRect *out);
extern void Sub_0800FD20(struct Room *room, const struct MapRect *rect);
extern bool32 Sub_0800FDF0(struct Room *room);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern void Sub_08011728(struct Room *room, s16 *outX, s16 *outY);
extern void Sub_080117BC(struct Room *room, struct MapOffset *out);
extern void Sub_08029E54(u16 song);
extern void Sub_0802A0B0(u16 song);
extern void Sub_0802B78C(s32 speed);
extern bool32 Sub_08048530(struct GameState *gs, u32 value, u32 part, struct MapOffset *outA, struct MapOffset *outB, s32 grow);
extern void Sub_08048A94(const u8 *src, s32 bg, s32 offset, s32 width, s32 height);
extern void Sub_08073160(struct GameState *gs, s32 sides);
extern s32 Div(s32 num, s32 denom);
extern const struct EnemyClass gUnk_08233D10;
extern void Sub_0800B380(struct GameState *gs, u32 value);
extern void Sub_0800CCA4(struct Room *room, u32 roomId, u32 warpId, struct MapOffset *pos, void *callback);
extern bool32 Sub_0800E18C(struct Room *room, s16 *x, s16 *y);
extern void Sub_08010E20(struct Room *room);
extern void Sub_0801174C(struct Room *room, s16 *outX, s16 *outY);
extern u8 Sub_080118A8(struct Room *room);
extern void Sub_08011A20(struct Room *room, u32 mode);
extern bool32 Sub_08012D40(const struct MapRect *rect, const struct MapOffset *point);
extern void Sub_080191F0(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern u8 Sub_08019B88(void);
extern void Sub_0802E57C(struct Room *room, struct MapRect *out);
extern bool32 Sub_080484E4(struct GameState *gs, u32 value, u32 part, struct MapOffset *out);

// 0x0807CC54
void Sub_0807CC54(void)
{
    u32 zero = 0;

    CpuSet(&zero, gUnk_02036134, (1 << 24) | (1 << 26) | (sizeof(gUnk_02036134) / 4));
}

// 0x0807CC74
s32 Sub_0807CC74(CallbackSlotFn update, CallbackSlotFn redraw, void *data)
{
    s32 i;

    for (i = 0; i < CALLBACK_SLOT_COUNT; i++)
    {
        if (gUnk_02036134[i].update == NULL && gUnk_02036134[i].redraw == NULL)
        {
            gUnk_02036134[i].update = update;
            gUnk_02036134[i].redraw = redraw;
            gUnk_02036134[i].data = data;
            return i;
        }
    }
    return -1;
}

// 0x0807CCB4
void Sub_0807CCB4(s32 index)
{
    gUnk_02036134[index].update = NULL;
    gUnk_02036134[index].redraw = NULL;
    gUnk_02036134[index].data = NULL;
}

// 0x0807CCD4
bool32 Sub_0807CCD4(CallbackSlotFn update, CallbackSlotFn redraw)
{
    s32 i;

    for (i = 0; i < CALLBACK_SLOT_COUNT; i++)
    {
        if (gUnk_02036134[i].update == update && gUnk_02036134[i].redraw == redraw)
        {
            Sub_0807CCB4(i);
            return TRUE;
        }
    }
    return FALSE;
}

// 0x0807CD14
void Sub_0807CD14(void *ctx)
{
    s32 i;

    for (i = 0; i < CALLBACK_SLOT_COUNT; i++)
    {
        if (gUnk_02036134[i].update != NULL)
            gUnk_02036134[i].update(ctx, gUnk_02036134[i].data);
    }
}

// 0x0807CD3C
void Sub_0807CD3C(void *ctx)
{
    s32 i;

    for (i = 0; i < CALLBACK_SLOT_COUNT; i++)
    {
        if (gUnk_02036134[i].redraw != NULL)
            gUnk_02036134[i].redraw(ctx, gUnk_02036134[i].data);
    }
}

// 0x0807CD78
void Sub_0807CD78(struct GameState *gs)
{
    struct ParallaxTask *task = Sub_0807CDF8(gs);

    Sub_0807D480(gs, task);
    task->anim = Sub_0807D690(gs);
    Sub_0807CC74(Sub_0807CDAC, Sub_0807CDC0, task);
}

// 0x0807CDAC
void Sub_0807CDAC(void *ctx, void *data)
{
    Sub_0802A0B0(0x45);
    Sub_0802A0B0(0xAE);
}

// 0x0807CDC0
void Sub_0807CDC0(void *ctx, void *data)
{
    struct ParallaxTask *task = data;

    Sub_0800F770(0x80, 0x100);
    if (!task->stopped)
    {
        if (!task->slowing)
            Sub_08029E54(0x45);
        else
            Sub_08029E54(0xAE);
    }
}

// The camera position is read through this: the compiler only loads it sign
// extended when it passes through an s32
static inline s32 Widen(s16 value)
{
    return value;
}

// 0x0807CDF8
struct ParallaxTask *Sub_0807CDF8(struct GameState *gs)
{
    const struct MapHeader *header = MapTable_GetParallaxHeader(GameState_GetMap(gs));
    s32 bg = Sub_0800D79C((struct Room *)gs, BG_SLOT_BACK, BG_FIELD_NUMBER);
    struct ParallaxTask *task;
    s16 x;
    s16 y;
    struct MapOffset camera;

    if (header == NULL || bg == -1)
        return NULL;

    task = AllocZeroed(sizeof(struct ParallaxTask));
    task->gs = gs;
    task->layer = bg;
    task->header = *header;
    gMapLayers[bg].map = &task->header;
    Sub_08048530(gs, 100, 2, &task->min, &task->max, 1);
    MapLayer_SetSpeed(&gMapLayers[bg], gUnk_08382DC8[0], 2);
    MapLayer_SetSpeed(&gMapLayers[bg], 0, 3);
    Sub_0800E1CC(&x, &y);
    Sub_0800F770(0x80, 0x100);
    Sub_08073160(gs, 2);
    Sub_0807D3A4(task);

    Sub_0800E044((struct Room *)gs, &camera);
    x = Widen(camera.x) >> 1;
    y = Widen(camera.y);
    while (x < gMapLayers[bg].bounds.left)
        x += gMapLayers[bg].bounds.right;
    while (x > gMapLayers[bg].bounds.right)
        x -= gMapLayers[bg].bounds.right;
    while (y < gMapLayers[bg].bounds.top)
        y += gMapLayers[bg].bounds.bottom;
    while (y > gMapLayers[bg].bounds.bottom)
        y -= gMapLayers[bg].bounds.bottom;
    MapLayer_DrawAt(&gMapLayers[bg], x, y);

    Task_Create(Sub_0807CFD4, task, 0x5FFF);
    Sub_08029E54(0x45);
    return task;
}

// 0x0807CFD4
void Sub_0807CFD4(struct Task *task, void *arg)
{
    struct ParallaxTask *parallax = arg;

    if (GameState_AreTasksStopped(parallax->gs))
    {
        Sub_0802A0B0(0x45);
        Sub_0802A0B0(0xAE);
        Free(parallax);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(parallax->gs, 0x20) == TRUE)
        return;

    if (!parallax->stopped)
    {
        struct MapRect camera;
        struct MapRect limits;

        Sub_0800E014((struct Room *)parallax->gs, &camera);
        Sub_0800FCD8((struct Room *)parallax->gs, &limits);
        if (!Sub_0800FDF0((struct Room *)parallax->gs) || limits.top < parallax->min.y || limits.bottom > parallax->max.y)
        {
            limits.top = parallax->min.y;
            limits.bottom = parallax->max.y;
            if (limits.top > camera.top)
                limits.top = camera.top;
            if (limits.bottom < camera.bottom)
                limits.bottom = camera.bottom;
            Sub_0800FD20((struct Room *)parallax->gs, &limits);
        }
    }
    if (!parallax->noMarker)
    {
        struct MapOffset pos;

        Sub_080117BC((struct Room *)parallax->gs, &pos);
        if (pos.x > parallax->speedUp.x)
        {
            parallax->speedLevel++;
            gMapLayers[parallax->layer].autoSpeedX = gUnk_08382DC8[parallax->speedLevel];
            Sub_0807D3A4(parallax);
        }
    }

    gUnk_0838308C[parallax->state](parallax);
    Sub_0802B78C(Div(-gMapLayers[parallax->layer].autoSpeedX, 0x100));
}

// 0x0807D118
void Sub_0807D118(struct ParallaxTask *task)
{
    s32 pos = 0;
    u32 index = Sub_08012310((struct Room *)task->gs, 0x94, &pos, task->section + 1, 0);

    if (index == 0xFF)
    {
        Sub_08012BAC(&task->next, 0, 0);
        task->state = 3;
    }
    else
    {
        struct RoomObjectInfo info;

        Sub_08012710((struct Room *)task->gs, index, &info);
        Sub_08012BAC(&task->next, info.x, info.y);
        task->state = 1;
    }
}

// 0x0807D180
void Sub_0807D180(struct ParallaxTask *task)
{
    s16 x;
    s16 y;

    Sub_08011728((struct Room *)task->gs, &x, &y);
    if (x > task->next.x)
        task->state = 2;
}

// 0x0807D1B0
void Sub_0807D1B0(struct ParallaxTask *task)
{
    if (task->step == 0)
    {
        if (gMapLayers[task->layer].x + 240 < gMapLayers[task->layer].bounds.right)
            task->step++;
    }
    else if (task->step == 1)
    {
        if (gMapLayers[task->layer].x + 240 >= gMapLayers[task->layer].bounds.right)
        {
            Sub_0807D400(task, task->section);
            task->section++;
            task->step++;
        }
    }
    else if (Sub_0807D47C(task) == TRUE)
    {
        task->step = 0;
        task->state = 0;
    }
}

// 0x0807D244
void Sub_0807D244(struct ParallaxTask *task)
{
    switch (task->step)
    {
    case 0:
        if (gMapLayers[task->layer].x > 240)
            break;
        Sub_08029E54(0xAE);
        task->speed = gUnk_08382DC8[task->speedLevel];
        Sub_0807D858(task->anim, 1);
        task->slowing = TRUE;
        task->step++;
        // fall through
    case 1:
    {
        s32 old = task->speed;

        task->speed = old - 8;
        gMapLayers[task->layer].autoSpeedX = task->speed;
        if (task->speed <= 0x2FF && old > 0x2FF)
            Sub_0807D858(task->anim, 1);
        if (task->speed <= 0x1FF && old > 0x1FF)
            Sub_0807D858(task->anim, 1);
        if (task->speed <= 0xFF)
            task->step++;
        break;
    }
    case 2:
    default:
    {
        struct MapRect limits;
        struct MapRect full;

        gMapLayers[task->layer].autoSpeedX = 0;
        MapLayer_SetSpeed(&gMapLayers[task->layer], 0, 3);
        Sub_08010A64(2, 1, 3, 1);
        Sub_0800FCD8((struct Room *)task->gs, &limits);
        Sub_0800FCFC((struct Room *)task->gs, &full);
        limits.top = full.top;
        limits.bottom = full.bottom;
        Sub_0800FD20((struct Room *)task->gs, &limits);
        Sub_0807D878(task->anim);
        Sub_0800F770(0x80, 0x100);
        Sub_0802A0B0(0xAE);
        Sub_08029E54(0x11C);
        task->stopped = TRUE;
        task->state = 4;
        break;
    }
    }
}

// 0x0807D3A0
void Sub_0807D3A0(struct ParallaxTask *task)
{
}

// 0x0807D3A4
void Sub_0807D3A4(struct ParallaxTask *task)
{
    s32 pos = 0;
    u32 index = Sub_08012310((struct Room *)task->gs, 0x94, &pos, task->speedLevel + 0x65, 0);

    if (index == 0xFF)
    {
        task->noMarker = TRUE;
    }
    else
    {
        struct RoomObjectInfo info;

        Sub_08012710((struct Room *)task->gs, index, &info);
        Sub_08012BAC(&task->speedUp, info.x, info.y);
    }
}

// 0x0807D400
void Sub_0807D400(struct ParallaxTask *task, u32 section)
{
    s32 right;

    task->header.blocks = gUnk_0838304C[section].blocks;
    task->header.width = gUnk_0838304C[section].width;
    task->header.height = gUnk_0838304C[section].height;
    task->header.left = gUnk_0838304C[section].left;
    right = gUnk_0838304C[section].right;
    task->header.right = right;
    task->header.top = gUnk_0838304C[section].top;
    task->header.bottom = gUnk_0838304C[section].bottom;
    MapLayer_SetMap(&gMapLayers[task->layer], &task->header);
    MapLayer_ReloadBlocks(&gMapLayers[task->layer]);
    // Keep the scroll position within a block, one screen left of the new map's end
    gMapLayers[task->layer].x = right + (s16)(gMapLayers[task->layer].x % 16 - 240);
}

// 0x0807D47C
bool32 Sub_0807D47C(struct ParallaxTask *task)
{
    return TRUE;
}

// 0x0807D480
void Sub_0807D480(struct GameState *gs, struct ParallaxTask *task)
{
    struct ParallaxWaves *waves = AllocZeroed(sizeof(struct ParallaxWaves));

    waves->gs = gs;
    waves->task = task;
    Sub_0807D640(waves);
    Task_Create(Sub_0807D4B0, waves, 0x2301);
}

// 0x0807D4B0
void Sub_0807D4B0(struct Task *task, void *arg)
{
    struct ParallaxWaves *waves = arg;
    u32 param = 0;
    u32 height = 0;
    s32 spawned = 0;

    if (GameState_AreTasksStopped(waves->gs) || waves->task->slowing)
    {
        Free(waves);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(waves->gs, 8) == TRUE)
        return;

    if (!waves->noMoreMarkers)
    {
        struct MapOffset pos;

        Sub_080117BC((struct Room *)waves->gs, &pos);
        if (pos.x > waves->next.x)
        {
            waves->wave++;
            waves->index = 0;
            waves->timer = 0;
            Sub_0807D640(waves);
        }
    }

    {
        const struct ParallaxSpawn *table = gUnk_08383010[waves->wave];
        struct MapRect camera;

        while (table[waves->index].typeId != PARALLAX_SPAWN_WAIT)
        {
            waves->timer++;
            if (waves->timer > table[waves->index].delay)
            {
                spawned++;
                param = gUnk_08382DD8[waves->task->speedLevel] >> 4;
                height = table[waves->index].param;
                Sub_0800E014((struct Room *)waves->gs, &camera);
                Sub_0801B298(waves->gs, table[waves->index].typeId, height << 8 | param,
                             camera.right + 32, camera.top + table[waves->index].y);
                waves->timer = 0;
                waves->index++;
                if (table[waves->index].typeId == PARALLAX_SPAWN_END)
                {
                    waves->index = 0;
                    break;
                }
            }
            if (table[waves->index].delay != 0)
                break;
        }

        if (spawned > 0)
            Sub_0801B358(&gUnk_08233D10, waves->gs, 0x149, height << 8 | param,
                         camera.right + 32, camera.top - 2, 0xC3);
    }
}

// 0x0807D640
void Sub_0807D640(struct ParallaxWaves *waves)
{
    s32 pos = 0;
    u32 index = Sub_08012310((struct Room *)waves->gs, 0x94, &pos, waves->wave + 0xC9, 0);

    if (index == 0xFF)
    {
        waves->noMoreMarkers = TRUE;
    }
    else
    {
        struct RoomObjectInfo info;

        Sub_08012710((struct Room *)waves->gs, index, &info);
        Sub_08012BAC(&waves->next, info.x, info.y);
    }
}

// 0x0807D690
struct ParallaxAnim *Sub_0807D690(struct GameState *gs)
{
    struct ParallaxAnim *anim = AllocZeroed(sizeof(struct ParallaxAnim));
    u32 i;

    anim->gs = gs;
    for (i = 0; i < PARALLAX_ANIM_COUNT; i++)
    {
        anim->tiles[i] = gUnk_08383FA0[i].tiles;
        anim->width[i] = gUnk_08383FA0[i].width;
        anim->height[i] = gUnk_08383FA0[i].height;
        anim->offset[i] = gUnk_08383FA0[i].offset;
        anim->frames[i] = gUnk_08383FA0[i].frames;
        anim->delay[i] = gUnk_08383FA0[i].delay;
    }
    Sub_0807CC74(NULL, Sub_0807D7F4, anim);
    Task_Create(Sub_0807D714, anim, 0x5808);
    return anim;
}

// 0x0807D714
void Sub_0807D714(struct Task *task, void *arg)
{
    struct ParallaxAnim *anim = arg;
    s32 bg;
    u32 i;

    if (GameState_AreTasksStopped(anim->gs) == TRUE)
    {
        Free(anim);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(anim->gs, 0x10) == TRUE)
        return;

    bg = Sub_0800D79C((struct Room *)anim->gs, BG_SLOT_LINKED, BG_FIELD_NUMBER);
    for (i = 0; i < PARALLAX_ANIM_COUNT; i++)
    {
        if (anim->paused[i] == TRUE)
            continue;
        anim->timer[i]++;
        if (anim->timer[i] <= anim->delay[i])
            continue;
        anim->timer[i] = 0;
        anim->frame[i]++;
        if (anim->frame[i] >= anim->frames[i])
            anim->frame[i] = 0;
        Sub_08048A94(anim->tiles[i] + anim->width[i] * anim->height[i] * (anim->frame[i] << 5), bg,
                     anim->offset[i], anim->width[i], anim->height[i]);
    }
}

// 0x0807D7F4
void Sub_0807D7F4(void *ctx, void *data)
{
    struct ParallaxAnim *anim = data;
    s32 bg = Sub_0800D79C((struct Room *)anim->gs, BG_SLOT_LINKED, BG_FIELD_NUMBER);
    u32 i;

    for (i = 0; i < PARALLAX_ANIM_COUNT; i++)
    {
        Sub_08048A94(anim->tiles[i] + anim->width[i] * anim->height[i] * (anim->frame[i] << 5), bg,
                     anim->offset[i], anim->width[i], anim->height[i]);
    }
}

// 0x0807D858
void Sub_0807D858(struct ParallaxAnim *anim, s32 amount)
{
    u32 i;

    for (i = 0; i < PARALLAX_ANIM_COUNT; i++)
        anim->delay[i] += amount;
}

// 0x0807D878
void Sub_0807D878(struct ParallaxAnim *anim)
{
    u32 i;

    for (i = 0; i < PARALLAX_ANIM_COUNT; i++)
        anim->paused[i] = TRUE;
}

// 0x0807D890
void Sub_0807D890(struct GameState *gs)
{
    struct ExitEvent *event = AllocZeroed(sizeof(struct ExitEvent));

    event->gs = gs;
    Sub_080484E4(gs, 0, 0, &event->start);
    Sub_080484E4(gs, 1, 0, &event->end);
    Task_Create(Sub_0807D8D0, event, 0x1801);
}

// 0x0807D8D0
void Sub_0807D8D0(struct Task *task, void *arg)
{
    struct ExitEvent *event = arg;
    s16 x;
    s16 y;
    s16 dx;
    s16 dy;
    struct MapRect rect;
    struct MapOffset camera;

    if (GameState_AreTasksStopped(event->gs))
    {
        Free(event);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(event->gs, 0x20) == TRUE)
        return;

    switch (event->step)
    {
    case 0:
        Sub_0802E57C((struct Room *)event->gs, &rect);
        if (Sub_08012D40(&rect, &event->start) == TRUE)
            event->step++;
        break;
    case 1:
        if (Sub_080118A8((struct Room *)event->gs) == 4)
        {
            Sub_0801174C((struct Room *)event->gs, &x, &y);
            if (event->start.y > y)
            {
                event->step = 0;
            }
            else
            {
                Sub_08011A20((struct Room *)event->gs, 0);
                Sub_08010E20((struct Room *)event->gs);
                Sub_0800B380(event->gs, 1);
                event->step++;
            }
        }
        break;
    case 2:
    {
        s16 distance;

        Sub_08011728((struct Room *)event->gs, &x, &y);
        Sub_0800E044((struct Room *)event->gs, &camera);
        distance = y - (s16)(camera.y + 40);
        if (distance > 0)
        {
            dx = 0;
            if (distance <= 7)
                dy = distance;
            else
                dy = 8;
            Sub_0800E18C((struct Room *)event->gs, &dx, &dy);
        }
        if (y > event->end.y)
        {
            Sub_080191F0(-1, -4, 0, 16, 0);
            event->step++;
        }
        break;
    }
    case 3:
        if (!Sub_08019B88())
        {
            Sub_0800CCA4((struct Room *)event->gs, 0x7A, 0xFF, NULL, NULL);
            event->step++;
        }
        break;
    }
}

// 0x0807DA10
s32 Sub_0807DA10(struct GameState *gs, s32 maxHp, s32 x, s32 y)
{
    s32 id = Sub_0807E048(gs, 10, maxHp, maxHp, 1);
    s32 pixels;

    if (id != -1)
    {
        Sub_0807E114(gUnk_030019B8[id]);
        pixels = Sub_0807E414(gUnk_030019B8[id], maxHp);
        Sub_0807E26C(gUnk_030019B8[id], pixels);
        Sub_0807E3CC(gUnk_030019B8[id], x, y);
        GAUGE_TASK(gUnk_030019B8[id]) = Task_Create(Sub_0807DD44, gUnk_030019B8[id], 0x5806);
    }
    return id;
}

// 0x0807DA84
s32 Sub_0807DA84(struct GameState *gs, s32 maxHp)
{
    s32 id = Sub_0807E048(gs, 16, maxHp, maxHp, 0);
    s32 pixels;

    if (id != -1)
    {
        Sub_0807E114(gUnk_030019B8[id]);
        pixels = Sub_0807E414(gUnk_030019B8[id], maxHp);
        Sub_0807E26C(gUnk_030019B8[id], pixels);
        Sub_0807E3CC(gUnk_030019B8[id], 120, 152);
        GAUGE_TASK(gUnk_030019B8[id]) = Task_Create(Sub_0807DD44, gUnk_030019B8[id], 0x5806);
    }
    return id;
}

// 0x0807DAEC
s32 Sub_0807DAEC(struct GameState *gs, s32 hp, s32 maxHp)
{
    s32 id = Sub_0807E048(gs, 16, maxHp, hp, 0);
    s32 pixels;

    if (id != -1)
    {
        Sub_0807E114(gUnk_030019B8[id]);
        pixels = Sub_0807E414(gUnk_030019B8[id], hp);
        Sub_0807E26C(gUnk_030019B8[id], pixels);
        Sub_0807E3CC(gUnk_030019B8[id], 120, 152);
        GAUGE_TASK(gUnk_030019B8[id]) = Task_Create(Sub_0807DD44, gUnk_030019B8[id], 0x5806);
        gUnk_030019B8[id]->state = GAUGE_STATE_SHOWN;
    }
    return id;
}

// 0x0807DB58
s32 Sub_0807DB58(struct GameState *gs, s32 unused, s32 hp, s32 x, s32 y)
{
    s32 id = Sub_0807E048(gs, 10, hp, hp, 1);
    s32 pixels;

    if (id != -1)
    {
        Sub_0807E114(gUnk_030019B8[id]);
        pixels = Sub_0807E414(gUnk_030019B8[id], hp);
        Sub_0807E26C(gUnk_030019B8[id], pixels);
        Sub_0807E3CC(gUnk_030019B8[id], x, y);
        GAUGE_TASK(gUnk_030019B8[id]) = Task_Create(Sub_0807DD44, gUnk_030019B8[id], 0x5806);
        gUnk_030019B8[id]->state = GAUGE_STATE_SHOWN;
    }
    return id;
}

// 0x0807DBD0
void Sub_0807DBD0(s32 id)
{
    struct HpGauge *gauge = gUnk_030019B8[id];

    if (gauge != NULL)
    {
        gauge->state = GAUGE_STATE_LEAVE;
        gauge->step = 0;
        gauge->timer = 0;
    }
}

// 0x0807DBF0
void Sub_0807DBF0(struct GameState *gs, s32 oldHp, s32 newHp, s32 maxHp)
{
    s32 id;

    for (id = 0; id < HP_GAUGE_COUNT; id++)
    {
        if (gUnk_030019B8[id] != NULL && GAUGE_AUTO_CLOSE(gUnk_030019B8[id]) == 1)
        {
            gUnk_030019B8[id]->maxHp = maxHp;
            gUnk_030019B8[id]->hp = oldHp;
            gUnk_030019B8[id]->pixels = Sub_0807E414(gUnk_030019B8[id], oldHp);
            gUnk_030019B8[id]->targetPixels = gUnk_030019B8[id]->pixels;
            break;
        }
    }
    if (id == HP_GAUGE_COUNT)
    {
        id = Sub_0807DB58(gs, oldHp, maxHp, 120, 148);
        GAUGE_AUTO_CLOSE(gUnk_030019B8[id]) = 1;
    }
    GAUGE_IDLE_TIMER(gUnk_030019B8[id]) = 0;
    Sub_0807DC90(id, oldHp, newHp);
    gUnk_030019B8[id]->state = GAUGE_STATE_SHOWN;
}

// 0x0807DC90
bool32 Sub_0807DC90(s32 id, s32 oldHp, s32 newHp)
{
    struct HpGauge *gauge = gUnk_030019B8[id];

    if (gauge == NULL)
        return FALSE;
    if (newHp > gauge->maxHp)
        newHp = gauge->maxHp;
    else if (newHp < 0)
        newHp = 0;
    Sub_0807E414(gauge, oldHp);
    gauge->targetPixels = Sub_0807E414(gauge, newHp);
    return TRUE;
}

// 0x0807DCD8
void Sub_0807DCD8(void)
{
    s32 i;

    for (i = 0; i < HP_GAUGE_COUNT; i++)
        gUnk_030019B8[i] = NULL;
}

// 0x0807DCF4
void Sub_0807DCF4(struct Task *task)
{
    s32 i;

    for (i = 0; i < HP_GAUGE_COUNT; i++)
    {
        if (gUnk_030019B8[i] != NULL)
            Sub_0807E004(task, gUnk_030019B8[i]);
    }
}

// 0x0807DD1C
void Sub_0807DD1C(struct Task *task)
{
    s32 i;

    for (i = 0; i < HP_GAUGE_COUNT; i++)
    {
        if (gUnk_030019B8[i] != NULL)
            Sub_0807E010(task, gUnk_030019B8[i]);
    }
}

// 0x0807DD44
void Sub_0807DD44(struct Task *task, void *arg)
{
    struct HpGauge *gauge = arg;
    s32 state;
    s32 i;

    if (GameState_AreTasksStopped(gauge->gs) == TRUE)
    {
        Sub_0807E0C8(task, gauge);
        return;
    }
    if (Sub_0800B234(gauge->gs, 8) == TRUE)
        return;

    state = gUnk_083845A8[gauge->state](gauge);
    if (state == GAUGE_STATE_END)
    {
        Sub_0807E0C8(task, gauge);
        i = 0;
        while (i < HP_GAUGE_COUNT && gUnk_030019B8[i] == NULL)
            i++;
    }
    else if (state != GAUGE_STATE_KEEP)
    {
        gauge->state = state;
        gauge->step = 0;
        gauge->timer = 0;
    }
}

// 0x0807DDC0
s32 Sub_0807DDC0(struct HpGauge *gauge)
{
    switch (gauge->step)
    {
    case 0:
        gauge->startX = gauge->x;
        gauge->startY = gauge->y;
        if (gauge->x <= 119)
            gauge->x -= 160;
        else
            gauge->x += 160;
        Sub_0807E26C(gauge, 0);
        gauge->step++;
        // fall through
    case 1:
        if (gauge->startX <= 119)
        {
            gauge->x += 12;
            if (gauge->x >= gauge->startX)
            {
                gauge->x = gauge->startX;
                gauge->step++;
            }
        }
        else
        {
            gauge->x -= 12;
            if (gauge->x <= gauge->startX)
            {
                gauge->x = gauge->startX;
                gauge->step++;
            }
        }
        Sub_0807E3CC(gauge, gauge->x, gauge->y);
        break;
    case 2:
        Sub_08029E54(0x54);
        gauge->step++;
        // fall through
    case 3:
    {
        s32 full = Sub_0807E414(gauge, gauge->maxHp);

        Sub_0807E414(gauge, gauge->timer);
        gauge->timer += full / 10;
        if (gauge->timer > full)
        {
            gauge->timer = full;
            gauge->step++;
        }
        Sub_0807E26C(gauge, gauge->timer);
        break;
    }
    default:
        return GAUGE_STATE_SHOWN;
    }
    return GAUGE_STATE_KEEP;
}

// 0x0807DE9C
s32 Sub_0807DE9C(struct HpGauge *gauge)
{
    if (gauge->pixels == gauge->targetPixels)
    {
        if (GAUGE_SHAKE_TIMER(gauge) != 0)
        {
            if (--GAUGE_SHAKE_TIMER(gauge) != 0)
                gauge->offsetY ^= 2;
            else
                gauge->offsetY = 0;
            Sub_0807E3CC(gauge, gauge->x, gauge->y);
        }
        if (GAUGE_AUTO_CLOSE(gauge) == 1)
        {
            if (++GAUGE_IDLE_TIMER(gauge) > 30)
                return GAUGE_STATE_END;
        }
    }
    else
    {
        if (gauge->pixels > gauge->targetPixels)
            gauge->pixels = gauge->targetPixels;
        else if (gauge->pixels < gauge->targetPixels)
            gauge->pixels++;
        Sub_0807E26C(gauge, gauge->pixels);
        gauge->offsetY ^= 2;
        GAUGE_SHAKE_TIMER(gauge) = 5;
        Sub_0807E3CC(gauge, gauge->x, gauge->y);
        if (gauge->pixels == 0)
        {
            if (GAUGE_AUTO_CLOSE(gauge) == 0)
                return GAUGE_STATE_LEAVE;
            return GAUGE_STATE_DEPLETE;
        }
    }
    return GAUGE_STATE_KEEP;
}
