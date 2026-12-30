#include "engine_11ba8.h"
#include "irq_dma.h"
#include "dma_heap.h"

struct PlayerSettleTask
{
    /* 0x0 */ s32 skipFrame;
    /* 0x4 */ s32 step;
    /* 0x8 */ s32 *done;
    /* 0xC */ struct Room *room;
};

typedef bool32 (*PlayerSettleStepFunc)(struct PlayerSettleTask *data);

extern s32 GameState_AreTasksStopped(struct Room *room);
extern void GameState_SetLockFlags(struct Room *room, u16 mask);
extern void Sub_08010E10(struct Room *room);
extern void Sub_08010E20(struct Room *room);
extern u8 Sub_080118A8(struct Room *room);
extern void Sub_08017780(struct Room *room);
extern bool32 Sub_0802F478(struct Room *room);
extern void Sub_0802FBB4(struct Room *room, const struct FixedPoint *speed);
extern void Sub_0802FBC8(struct Room *room, struct FixedPoint *out);
extern void Sub_0802FF64(struct Room *room, s32 state);
extern void *memset(void *dst, int val, u32 size);

static void Sub_08011BE8(struct Task *task, void *arg);
static bool32 Sub_08011C54(struct PlayerSettleTask *data);
static bool32 Sub_08011CB8(struct PlayerSettleTask *data);

static const PlayerSettleStepFunc sPlayerSettleSteps[] =
{
    Sub_08011C54,
    Sub_08011CB8,
};

// 0x08011BA8
void Sub_08011BA8(struct Room *room, s32 *done)
{
    struct PlayerSettleTask *data = AllocZeroed(sizeof(struct PlayerSettleTask));
    TaskFunc func;
    struct Task *task;

    data->room = room;
    data->done = done;
    *done = 0;
    func = Sub_08011BE8;
    task = Task_Create(func, data, 0x1801);
    func(task, data);
    if (*done == 0)
        data->skipFrame = 1;
}

// 0x08011BE8
static void Sub_08011BE8(struct Task *task, void *arg)
{
    struct PlayerSettleTask *data = arg;

    if (GameState_AreTasksStopped(data->room) == TRUE)
    {
        Free(data);
        Task_Destroy(task);
        return;
    }
    if (data->skipFrame == TRUE)
    {
        data->skipFrame = FALSE;
        return;
    }
    if (sPlayerSettleSteps[data->step](data) == TRUE)
    {
        Sub_08010E10(data->room);
        GameState_SetLockFlags(data->room, 1);
        *data->done = 1;
        Free(data);
        Task_Destroy(task);
    }
}

// 0x08011C54
static bool32 Sub_08011C54(struct PlayerSettleTask *data)
{
    struct FixedPoint speed;
    u8 state;

    Sub_08017780(data->room);
    Sub_08010E20(data->room);
    state = Sub_080118A8(data->room);
    if (state == 0)
        return TRUE;
    if (state != 3)
    {
        state = 0;
        if (Sub_0802F478(data->room) == FALSE)
            state = 2;
        Sub_0802FF64(data->room, state);
    }
    Sub_0802FBC8(data->room, &speed);
    speed.x = 0;
    Sub_0802FBB4(data->room, &speed);
    data->step++;
    return FALSE;
}

// 0x08011CB8
static bool32 Sub_08011CB8(struct PlayerSettleTask *data)
{
    u8 state = Sub_080118A8(data->room);

    if (state == 0)
        return TRUE;
    if (state == 11)
    {
        Sub_0802FF64(data->room, 0);
        return TRUE;
    }
    return FALSE;
}

// 0x08011CE4
void Sub_08011CE4(struct MapOffset *speed, vu16 *timer)
{
    (*timer)++;
    speed->y += (s8)(*timer >> 1);
    if (speed->y > 8)
        speed->y = 8;
    if (*timer > 2)
        *timer = 0;
}

// 0x08011D14
bool32 Sub_08011D14(u16 roomId, u16 type, struct RoomObjectInfo *out)
{
    const struct RoomObject *obj = gRoomObjects[roomId].extraObjects;

    s32 i;

    if (obj == NULL)
        return FALSE;

    for (i = 0; obj[i].type != OBJECT_TYPE_NONE; i++)
    {
        if (obj[i].type == type)
        {
            out->type = obj[i].type;
            out->x = obj[i].x;
            out->y = obj[i].y;
            out->param = obj[i].param;
            out->index = 0;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x08011D74
u8 Sub_08011D74(const struct RoomObject *objects, u16 type, const struct MapRect *rect, struct RoomObjectInfo *out, u8 maxCount, u8 isExtra)
{
    u8 count;
    u8 i;
    u8 baseIndex = 0;
    s32 objType;

    if (objects == NULL)
        return 0;

    count = 0;
    i = 0;
    if (isExtra == 1)
        baseIndex = gRoomObjectCount;

    for (; objects->type != OBJECT_TYPE_NONE; i++, objects++)
    {
        if (type == 0xFE || (objType = objects->type) == type)
        {
            u16 x = objects->x;
            u16 y = objects->y;

            if (rect->left <= x && rect->right >= x && rect->top <= y && rect->bottom >= y)
            {
                if (count < maxCount && Sub_08011EB0(i) == 0)
                {
                    out[count].type = objects->type;
                    out[count].x = x;
                    out[count].y = y;
                    out[count].param = objects->param;
                    out[count].index = baseIndex + i;
                    count++;
                    if (count >= maxCount)
                        break;
                }
            }
        }
    }
    return count;
}

// 0x08011E4C
u8 Sub_08011E4C(const struct RoomObject *objects, u16 type, const struct MapRect *rect, struct RoomObjectInfo *out, u32 maxCount, u32 isExtra)
{
    u8 count = Sub_08011D74(objects, type, rect, out, maxCount, isExtra);
    s32 i;

    for (i = 0; i < count; i++)
        Sub_08011E90(out[i].index);
    return count;
}

// 0x08011E90
void Sub_08011E90(u8 index)
{
    if (index != OBJECT_NONE)
        gRoomObjectFlags[index] |= 1;
}

// 0x08011EB0
u8 Sub_08011EB0(u8 index)
{
    if (index == OBJECT_NONE)
        return 0;
    else
        return gRoomObjectFlags[index] & 3;
}

// 0x08011ED4
u32 Sub_08011ED4(u32 index, u32 flag)
{
    if (index == OBJECT_NONE)
        return 0;
    else
        return gRoomObjectFlags[index] & flag;
}

// 0x08011EF4
void Sub_08011EF4(u8 index)
{
    if (index != OBJECT_NONE)
        gRoomObjectFlags[index] = 0;
}

// 0x08011F10
void Sub_08011F10(u8 index)
{
    if (index != OBJECT_NONE)
        gRoomObjectFlags[index] &= ~1;
}

// 0x08011F30
void Sub_08011F30(u8 index)
{
    if (index != OBJECT_NONE)
        gRoomObjectFlags[index] &= ~2;
}

// 0x08011F50
void Sub_08011F50(u8 index)
{
    if (index != OBJECT_NONE)
        gRoomObjectFlags[index] |= 2;
}

// 0x08011F70
void Sub_08011F70(u16 roomId)
{
    const struct RoomObject *obj;
    s32 count;

    memset(gRoomObjectFlags, 0, sizeof(gRoomObjectFlags));
    obj = Sub_08011FD8(roomId);
    for (count = 0; count < 256 && obj[count].type != OBJECT_TYPE_NONE; count++)
        ;
    gRoomObjectCount = count;
}

// 0x08011FC0
const struct RoomObject *Sub_08011FC0(u16 roomId)
{
    return gRoomObjects[roomId].extraObjects;
}

// 0x08011FD8
const struct RoomObject *Sub_08011FD8(u16 roomId)
{
    return gRoomObjects[roomId].objects;
}

// 0x08011FF0
const struct RoomItem *Sub_08011FF0(u16 roomId)
{
    return gRoomObjects[roomId].items;
}
