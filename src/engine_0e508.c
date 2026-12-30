#include "engine_0e508.h"

extern const struct RoomItem *Sub_08011FF0(u8 map);
extern void Sub_0801174C(struct GameState *gs, s16 *outX, s16 *outY);
extern u8 Sub_080118A8(struct GameState *gs);
extern void Sub_0802E57C(struct Room *room, struct MapRect *out);
extern bool32 Sub_0802F478(struct Room *room);

// 0x0800E508
s32 Sub_0800E508(struct GameState *gs)
{
    struct RoomItem item;
    struct MapRect rect;
    struct MapRect tmp;
    s32 pos = 0;
    s32 mode;
    const struct RoomItem *items;
    bool32 found;

    Sub_0800E9AC(gs, &rect);
    mode = GameState_GetUnk11(gs);

    if (gLastDoorPos.x != gLastDoorPos.y)
    {
        if (mode == 1 || mode == 2)
        {
            tmp = rect;
            if (mode == 1)
            {
                switch (gLastDoorId)
                {
                case 0x40:
                    tmp.top -= 32;
                    tmp.bottom += 32;
                    break;
                case 0x42:
                    tmp.left -= 32;
                    tmp.right += 32;
                    break;
                }
            }
            else
            {
                switch (gLastDoorId)
                {
                case 0x40:
                    tmp.top -= 224;
                    tmp.bottom += 224;
                    break;
                case 0x42:
                    tmp.left -= 224;
                    tmp.right += 224;
                    break;
                }
            }

            if (Sub_08012D40(&tmp, &gLastDoorPos) == TRUE)
                return -1;
            Sub_08012BAC(&gLastDoorPos, 0, 0);
        }
        else
        {
            if (Sub_08012D40(&rect, &gLastDoorPos) == TRUE)
                return -1;
            Sub_08012BAC(&gLastDoorPos, 0, 0);
        }
    }

    items = Sub_08011FF0(gs->map);
    pos = 0;

    if (mode == 1)
    {
        tmp = rect;
        tmp.top -= 32;
        tmp.bottom += 32;
        found = Sub_080120A8(items, 0x40, &tmp, &item, &pos);
        if (!found)
        {
            tmp = rect;
            tmp.left -= 32;
            tmp.right += 32;
            pos = 0;
            found = Sub_080120A8(items, 0x42, &tmp, &item, &pos);
        }
        if (found == TRUE)
            return item.unk8;
    }
    else if (mode == 2)
    {
        tmp = rect;
        tmp.top -= 224;
        tmp.bottom += 224;
        found = Sub_080120A8(items, 0x40, &tmp, &item, &pos);
        if (!found)
        {
            tmp = rect;
            tmp.left -= 224;
            tmp.right += 224;
            pos = 0;
            found = Sub_080120A8(items, 0x42, &tmp, &item, &pos);
        }
        if (found == TRUE)
            return item.unk8;
    }
    else if (Sub_080118A8(gs) == 4)
    {
        found = Sub_080120A8(items, 0x48, &rect, &item, &pos);
        if (found == TRUE)
            return item.unk8;
    }
    else if (Sub_0802F478((struct Room *)gs) == TRUE)
    {
        found = Sub_080120A8(items, 0x40, &rect, &item, &pos);
        if (!found)
        {
            pos = 0;
            found = Sub_080120A8(items, 0x42, &rect, &item, &pos);
        }
        if (found == TRUE)
            return item.unk8;
    }

    pos = 0;
    found = Sub_080120A8(items, 0x43, &rect, &item, &pos);
    if (!found)
    {
        struct MapRect rect2 = rect;

        rect2.left -= 48;
        rect2.right += 48;
        pos = 0;
        if (Sub_0800B434(gs) == TRUE)
            found = Sub_080120A8(items, 0x45, &rect2, &item, &pos);
    }
    if (!found)
    {
        tmp = rect;
        tmp.bottom = tmp.top + (tmp.bottom - tmp.top) / 2;
        tmp.top = tmp.bottom - 80;
        tmp.bottom += 80;
        pos = 0;
        found = Sub_080120A8(items, 0x4B, &tmp, &item, &pos);
    }

    if (found == TRUE)
        return item.unk8;
    return -1;
}

// 0x0800E81C
s32 Sub_0800E81C(struct GameState *gs)
{
    struct RoomItem item;
    struct MapRect rect;
    s32 pos = 0;
    const struct RoomItem *items;
    bool32 found;
    s32 mode;

    Sub_0800E9AC(gs, &rect);
    items = Sub_08011FF0(gs->map);
    found = Sub_080120A8(items, 0x40, &rect, &item, &pos);
    mode = GameState_GetUnk11(gs);

    if (mode == 1 || mode == 2)
    {
        struct MapRect tmp;

        if (!found)
        {
            tmp = rect;
            if (mode == 1)
            {
                tmp.top -= 32;
                tmp.bottom += 32;
            }
            else
            {
                tmp.top -= 224;
                tmp.bottom += 224;
            }
            pos = 0;
            found = Sub_080120A8(items, 0x43, &tmp, &item, &pos);
        }
        if (!found)
        {
            tmp = rect;
            if (mode == 1)
            {
                tmp.left -= 32;
                tmp.right += 32;
            }
            else
            {
                tmp.left -= 224;
                tmp.right += 224;
            }
            pos = 0;
            found = Sub_080120A8(items, 0x42, &tmp, &item, &pos);
        }
    }
    else
    {
        if (!found)
        {
            pos = 0;
            found = Sub_080120A8(items, 0x43, &rect, &item, &pos);
        }
        if (!found)
        {
            pos = 0;
            found = Sub_080120A8(items, 0x42, &rect, &item, &pos);
        }
        if (!found)
        {
            pos = 0;
            found = Sub_080120A8(items, 0x48, &rect, &item, &pos);
        }
    }

    if (!found)
    {
        pos = 0;
        if (Sub_0800B434(gs) == TRUE)
            found = Sub_080120A8(items, 0x45, &rect, &item, &pos);
    }

    if (found == TRUE)
    {
        Sub_08012BAC(&gLastDoorPos, item.x, item.y);
        gLastDoorId = item.id;
        return item.unk8;
    }
    return -1;
}

// 0x0800E9AC
void Sub_0800E9AC(struct GameState *gs, struct MapRect *out)
{
    struct MapOffset pos;
    s32 mode = GameState_GetUnk11(gs);

    if (mode == 1 || mode == 2)
    {
        Sub_0801174C(gs, &pos.x, &pos.y);
        Sub_08012C08(out, &pos, 16, 16);
    }
    else
    {
        Sub_0802E57C((struct Room *)gs, out);
    }
}
