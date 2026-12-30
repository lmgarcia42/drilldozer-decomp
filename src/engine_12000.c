#include "engine_12000.h"

extern void Sub_08004224(const struct Unk08228254 *table);
extern const struct RoomObject *const *Sub_08009314(u32 a);
extern u32 Sub_0800C1E8(struct Room *room);
extern u32 Sub_0800CFA0(struct Room *room, s16 x, s16 y);
extern bool32 Sub_0800D20C(struct Room *room, const struct MapRect *rect);
extern u32 Sub_0800D814(struct Room *room, s16 x, s16 y);
extern bool32 Sub_0800D8EC(struct Room *room, u32 blockId, const struct MapRect *rect, struct MapRect *out);
extern s16 Sub_0800F810(s16 x);
extern s16 Sub_0800F840(s16 y);
extern void Sub_0800F7AC(struct MapOffset *out, s16 x, s16 y);                      // Round down to a block corner
extern u8 Sub_0800F908(struct Room *room, s16 x, s16 y);
extern u8 Sub_08011E4C(const struct MapRect *rect, u16 b, const struct MapRect *area, struct RoomObjectInfo *out, u32 max, u32 mode);
extern void Sub_08011E90(u8 index);
extern bool32 Sub_08011ED4(u32 index, u32 flag);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_0801B188(struct Room *room, struct RoomObjectInfo *object, u32 c);
extern const void *Sub_0801CEF8(u32 paletteId);
extern u32 Sub_0805A10C(u32 blockId);
extern u32 Sub_0805A324(void);
extern s32 Div(s32 num, s32 denom);
extern s32 Mod(s32 num, s32 denom);
extern s32 DivArm(s32 denom, s32 num);
extern int abs(int value);

// 0x08012008
void Sub_08012008(struct Room *room, const struct MapRect *rect, const struct MapRect *area, u16 d, RoomObjectFunc func)
{
    s32 count = Sub_08011E4C(rect, d, area, gUnk_020348BC, 32, 1);
    s32 i;

    for (i = 0; i < count; i++)
        func(room, &gUnk_020348BC[i], area);
}

// 0x08012058
void Sub_08012058(struct Room *room, const struct MapRect *rect, const struct MapRect *area, u16 d, RoomObjectFunc func)
{
    s32 count = Sub_08011E4C(rect, d, area, gUnk_020348BC, 32, 0);
    s32 i;

    for (i = 0; i < count; i++)
        func(room, &gUnk_020348BC[i], area);
}

// 0x080120A8
bool32 Sub_080120A8(const struct RoomItem *items, u16 id, const struct MapRect *rect, struct RoomItem *out, s32 *pos)
{
    s32 i;

    if (items == NULL)
        return FALSE;
    for (i = *pos; ; i++)
    {
        if (items[i].id == 0xFFFF)
        {
            *pos = i;
            return FALSE;
        }
        if (items[i].id == id && Sub_08012D04(rect, items[i].x, items[i].y) == TRUE)
        {
            *out = items[i];
            *pos = i;
            return TRUE;
        }
    }
}

// 0x0801211C
bool32 Sub_0801211C(const struct RoomItem *items, const struct MapRect *rect, struct RoomItem *out, s32 *pos)
{
    s32 i;

    if (items == NULL)
        return FALSE;
    for (i = *pos; ; i++)
    {
        if (items[i].id == 0xFFFF)
        {
            *pos = i;
            return FALSE;
        }
        if (Sub_08012D04(rect, items[i].x, items[i].y) == TRUE)
        {
            switch (items[i].id)
            {
            case 61:
            case 62:
            case 70:
            case 71:
                *out = items[i];
                *pos = i;
                return TRUE;
            }
        }
    }
}

// 0x08012194
bool32 Sub_08012194(const struct RoomItem *items, u8 b, struct RoomItem *out)
{
    s32 i;

    for (i = 0; ; i++)
    {
        if (items[i].id == 0xFFFF)
            return FALSE;
        if (items[i].unk8 == b)
        {
            *out = items[i];
            return TRUE;
        }
    }
}

// 0x080121D0
u8 Sub_080121D0(u16 roomId, u16 type, const void *arg, u32 filter)
{
    s32 pos = 0;

    return Sub_080121F8(roomId, type, &pos, arg, filter);
}

// 0x080121F8
u32 Sub_080121F8(u16 roomId, u16 type, s32 *pos, const void *arg, u32 filter)
{
    const struct RoomObject *objects;
    s32 i;

    if (*pos >= 0 && gRoomObjects[roomId].objects != NULL)
    {
        objects = gRoomObjects[roomId].objects;
        for (i = *pos; objects[i].type != OBJECT_TYPE_NONE; i++)
        {
            (*pos)++;
            if (objects[i].type == type && gObjectFilters[filter](&objects[i], i, arg))
                return i;
        }
        *pos = OBJECT_SEARCH_END;
    }
    if (gRoomObjects[roomId].extraObjects != NULL)
    {
        objects = gRoomObjects[roomId].extraObjects;
        for (i = *pos & OBJECT_SEARCH_MASK; objects[i].type != OBJECT_TYPE_NONE; i++)
        {
            (*pos)++;
            if (objects[i].type == type && gObjectFilters[filter](&objects[i], i + gRoomObjectCount, arg))
                return i + gRoomObjectCount;
        }
    }
    return OBJECT_NONE;
}

// 0x08012310
u32 Sub_08012310(struct Room *room, u32 type, s32 *pos, u32 value, u32 part)
{
    u32 roomId = Sub_0800C1E8(room);
    struct ObjectParamMatch match;

    match.value = value;
    match.part = part;
    return Sub_080121F8(roomId, type, pos, &match, 0);
}

// 0x08012368
u32 Sub_08012368(struct Room *room, u32 type, s32 *pos, const struct MapRect *rect)
{
    u32 roomId = Sub_0800C1E8(room);
    struct MapRect area = *rect;

    return Sub_080121F8(roomId, type, pos, &area, 1);
}

// 0x0801239C
u32 Sub_0801239C(struct Room *room, u32 type, s32 *pos)
{
    return Sub_080121F8(Sub_0800C1E8(room), type, pos, NULL, 2);
}

// 0x080123C8
bool32 Sub_080123C8(const struct RoomObject *object, u32 index, const struct ObjectParamMatch *match)
{
    u32 value = object->param;

    if (match->part == 1)
        value >>= 8;
    else if (match->part == 2)
        value &= 0xFF;
    if (value == match->value)
        return TRUE;
    return FALSE;
}

// 0x080123F0
bool32 Sub_080123F0(const struct RoomObject *object, u32 index, const struct MapRect *rect)
{
    if (Sub_08012D04(rect, object->x, object->y) == TRUE && Sub_08012588(index) > 0)
        return TRUE;
    return FALSE;
}

// 0x08012424
bool32 Sub_08012424(const struct RoomObject *object, u32 index, const void *arg)
{
    if (Sub_08011ED4(index, 2))
        return TRUE;
    return FALSE;
}

// 0x0801243C
u32 Sub_0801243C(u32 roomId, u32 type, s32 *pos, u32 extra)
{
    const struct RoomObject *objects;
    u32 base;
    s32 i;

    if (!extra)
    {
        objects = gRoomObjects[roomId].objects;
        base = 0;
    }
    else
    {
        objects = gRoomObjects[roomId].extraObjects;
        base = gRoomObjectCount;
    }
    if (objects == NULL)
        return OBJECT_NONE;
    for (i = *pos; objects[i].type != OBJECT_TYPE_NONE; i++)
    {
        (*pos)++;
        if (objects[i].type == type)
            return i + base;
    }
    return OBJECT_NONE;
}

// 0x080124B0
u32 Sub_080124B0(struct Room *room, u32 type, u32 *pos)
{
    u32 roomId = Sub_0800C1E8(room);
    s32 listPos;
    s32 start;
    u32 extra;
    u32 index;

    do
    {
        if (*pos < gRoomObjectCount)
        {
            extra = FALSE;
            listPos = *pos;
        }
        else
        {
            extra = TRUE;
            listPos = *pos - gRoomObjectCount;
        }
        start = listPos;
        index = Sub_0801243C(roomId, type, &listPos, extra);
        *pos += listPos - start;
        if (index != OBJECT_NONE)
            return index;
    } while (extra != TRUE);
    return OBJECT_NONE;
}

// 0x08012510
u32 Sub_08012510(struct Room *room, u32 type, u32 *pos, const struct MapRect *rect)
{
    struct RoomObjectInfo object;
    u32 index;

    do
    {
        index = Sub_080124B0(room, type, pos);
        if (index == OBJECT_NONE)
            return OBJECT_NONE;
        Sub_08012710(room, index, &object);
    } while (Sub_08012D04(rect, object.x, object.y) != TRUE);
    return index;
}

// 0x08012568
void Sub_08012568(u8 index, s16 hitPoints)
{
    if (index != OBJECT_NONE)
        gRoomObjectHitPoints[index] = hitPoints;
}

// 0x08012588
s16 Sub_08012588(u8 index)
{
    if (index == OBJECT_NONE)
        return 0;
    return gRoomObjectHitPoints[index];
}

// 0x080125AC
s16 Sub_080125AC(u8 index, s16 delta)
{
    if (index == OBJECT_NONE)
        return 0;
    gRoomObjectHitPoints[index] += delta;
    return gRoomObjectHitPoints[index];
}

// 0x080125DC
s16 Sub_080125DC(u16 roomId, u8 index)
{
    return Sub_08012688(Sub_080126FC(roomId, index));
}

// 0x080125FC
void Sub_080125FC(u16 roomId)
{
    const struct RoomObject *objects;
    s32 i;

    objects = gRoomObjects[roomId].objects;
    if (objects != NULL)
    {
        for (i = 0; objects[i].type != OBJECT_TYPE_NONE; i++)
            gRoomObjectHitPoints[i] = Sub_08012688(objects[i].type);
    }
    objects = gRoomObjects[roomId].extraObjects;
    if (objects != NULL)
    {
        for (i = 0; objects[i].type != OBJECT_TYPE_NONE; i++)
            gRoomObjectHitPoints[gRoomObjectCount + i] = Sub_08012688(objects[i].type);
    }
}

// 0x08012688
s16 Sub_08012688(u16 type)
{
    if (type >= OBJECT_TYPE_COUNT)
        return 0;
    return gObjectTypes[type].hitPoints;
}

// 0x080126B4
u8 Sub_080126B4(u16 type)
{
    if (type >= OBJECT_TYPE_COUNT)
        return 0;
    return gObjectTypes[type].paletteId;
}

// 0x080126E0
u8 Sub_080126E0(struct Room *room, u8 index)
{
    return Sub_080126B4(Sub_080126FC(room->id, index));
}

// 0x080126FC
u16 Sub_080126FC(u16 roomId, u8 index)
{
    return Sub_0801273C(roomId, index)->type;
}

// 0x08012710
void Sub_08012710(struct Room *room, u8 index, struct RoomObjectInfo *out)
{
    const struct RoomObject *object = Sub_0801273C(room->id, index);

    out->type = object->type;
    out->x = object->x;
    out->y = object->y;
    out->param = object->param;
    out->index = index;
}

// 0x0801273C
const struct RoomObject *Sub_0801273C(u32 roomId, u8 index)
{
    return index >= gRoomObjectCount
        ? &gRoomObjects[roomId].extraObjects[index - gRoomObjectCount]
        : &gRoomObjects[roomId].objects[index];
}

// 0x08012784
void Sub_08012784(u16 roomId)
{
    s32 count = 0;
    u8 index;
    s32 i;

    for (index = 0; count < OBJECT_PALETTE_COUNT; index++)
    {
        const struct RoomObject *object = Sub_0801273C(roomId, index);
        s32 paletteId;

        if (object->type == OBJECT_TYPE_NONE)
            break;
        paletteId = Sub_080126B4(object->type);
        if (paletteId > 9)
        {
            for (i = 0; i < OBJECT_PALETTE_COUNT; i++)
            {
                if (gObjectPalettes[i] == OBJECT_PALETTE_FREE)
                {
                    gObjectPalettes[i] = paletteId;
                    count++;
                    break;
                }
                if (gObjectPalettes[i] == paletteId)
                    break;
            }
        }
    }
    for (i = 0; i < count; i++)
        Sub_08018E94(Sub_0801CEF8(gObjectPalettes[i]), i * 16 + 0x150, 32);
}

// 0x08012810
u32 Sub_08012810(u32 paletteId)
{
    s32 freeSlot = OBJECT_PALETTE_FREE;
    s32 i;

    if (paletteId == 0)
        return OBJECT_PALETTE_FREE;
    if (paletteId == 1)
        return 3;
    if (paletteId == 2)
        return 4;
    if (paletteId == 3)
        return 13;
    for (i = 0; i < OBJECT_PALETTE_COUNT; i++)
    {
        if (gObjectPalettes[i] == paletteId)
            return i + 5;
        if (gObjectPalettes[i] == OBJECT_PALETTE_FREE && freeSlot == OBJECT_PALETTE_FREE)
            freeSlot = i;
    }
    if (freeSlot != OBJECT_PALETTE_FREE)
    {
        gObjectPalettes[freeSlot] = paletteId;
        Sub_08018E94(Sub_0801CEF8(gObjectPalettes[freeSlot]), freeSlot * 16 + 0x150, 32);
        return freeSlot + 5;
    }
    return OBJECT_PALETTE_FREE;
}

// 0x08012884
bool32 Sub_08012884(u32 paletteId)
{
    s32 i;

    for (i = 0; i < OBJECT_PALETTE_COUNT; i++)
    {
        if (gObjectPalettes[i] == paletteId)
        {
            gObjectPalettes[i] |= OBJECT_PALETTE_FREE;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x080128B0
u32 Sub_080128B0(u16 type)
{
    return Sub_08012810(Sub_080126B4(type));
}

// 0x080128C8
u32 Sub_080128C8(u32 paletteId)
{
    s32 i;

    if (paletteId == 1)
        return 3;
    if (paletteId == 2)
        return 4;
    if (paletteId == 3)
        return 13;
    for (i = 0; i < OBJECT_PALETTE_COUNT; i++)
    {
        if (gObjectPalettes[i] == paletteId)
            return i + 5;
    }
    return OBJECT_PALETTE_FREE;
}

// 0x08012904
u32 Sub_08012904(u16 type)
{
    return Sub_080128C8(Sub_080126B4(type));
}

// 0x0801291C
void Sub_0801291C(void)
{
    s32 i;

    for (i = 0; i < OBJECT_PALETTE_COUNT; i++)
        gObjectPalettes[i] |= OBJECT_PALETTE_FREE;
}

// 0x0801293C
bool32 Sub_0801293C(u16 type)
{
    u32 paletteId = Sub_080126B4(type);

    if (paletteId >= 10 && paletteId <= 134)
        return TRUE;
    return FALSE;
}

// 0x0801295C
u32 Sub_0801295C(s32 type, s32 i)
{
    if (type >= OBJECT_TYPE_COUNT)
        return 0;
    return gObjectTypes[type].unk2[i];
}

// 0x0801298C
u32 Sub_0801298C(s32 type, s32 i)
{
    if (type >= OBJECT_TYPE_COUNT)
        return 3;
    return gObjectTypes[type].unk5[i];
}

// 0x080129BC
u32 Sub_080129BC(struct Room *room, u32 index)
{
    const struct RoomObject *const *list = Sub_08009314(room->unk10);
    const struct RoomObject *object = Sub_0801273C(room->id, index);
    u32 id = 160;
    s32 i;

    for (i = 0; list[i] != NULL; i++)
    {
        if (list[i] == object)
            return id;
        id++;
    }
    return 0;
}

// 0x08012A00
bool32 Sub_08012A00(s32 type)
{
    if (type >= OBJECT_TYPE_COUNT || !gObjectTypes[type].unkA_0)
        return FALSE;
    return TRUE;
}

// 0x08012A30
u32 Sub_08012A30(s32 type)
{
    if (type >= OBJECT_TYPE_COUNT)
        return 0;
    return gObjectTypes[type].unk8;
}

// 0x08012A58
const struct ObjectType *Sub_08012A58(s32 type)
{
    if (type >= OBJECT_TYPE_COUNT)
        return NULL;
    return &gObjectTypes[type];
}

// 0x08012A80
bool32 Sub_08012A80(struct Room *room, struct MapRect *out, u32 value)
{
    struct RoomObjectInfo first;
    struct RoomObjectInfo second;
    s32 pos;
    u32 index;

    pos = 0;
    index = Sub_08012310(room, 83, &pos, value, 0);
    if (index != OBJECT_NONE)
    {
        Sub_08012710(room, index, &first);
        pos = 0;
        index = Sub_08012310(room, 84, &pos, value, 0);
        if (index != OBJECT_NONE)
        {
            Sub_08012710(room, index, &second);
            Sub_08012B84(out, first.x - 8, first.y - 8, second.x + 8, second.y + 8);
            return TRUE;
        }
    }
    return FALSE;
}

// 0x08012B10
void Sub_08012B10(struct Room *room)
{
    struct RoomObjectInfo object;
    s32 pos;
    u32 i;
    u32 extra;
    u32 index;

    for (i = 0; i < 35; i++)
    {
        pos = 0;
        extra = FALSE;
        for (;;)
        {
            index = Sub_0801243C(room->id, gUnk_08227FE0[i], &pos, extra);
            if (index == OBJECT_NONE)
            {
                if (!extra)
                {
                    pos = 0;
                    extra = TRUE;
                    continue;
                }
                break;
            }
                Sub_08012710(room, index, &object);
                Sub_08011E90(index);
                Sub_0801B188(room, &object, 0);
        }
    }
}

// 0x08012B84
void Sub_08012B84(struct MapRect *rect, s16 left, s16 top, s16 right, s16 bottom)
{
    rect->top = top;
    rect->bottom = bottom;
    rect->left = left;
    rect->right = right;
}

// 0x08012B98
void Sub_08012B98(struct ProbeLine *line, s16 x0, s16 y0, s16 x1, s16 y1)
{
    line->x0 = x0;
    line->y0 = y0;
    line->x1 = x1;
    line->y1 = y1;
}

// 0x08012BAC
void Sub_08012BAC(struct MapOffset *point, s16 x, s16 y)
{
    point->x = x;
    point->y = y;
}

// 0x08012BB4
void Sub_08012BB4(struct ProbeLine *line, s16 x, s16 y, s16 dx, s16 dy)
{
    line->x0 = x;
    line->y0 = y;
    line->x1 = x + dx;
    line->y1 = y + dy;
}

// 0x08012BE4
void Sub_08012BE4(struct MapRect *rect, s16 dx, s16 dy)
{
    rect->left += dx;
    rect->right += dx;
    rect->top += dy;
    rect->bottom += dy;
}

// 0x08012C08
void Sub_08012C08(struct MapRect *out, const struct MapOffset *center, s16 width, s16 height)
{
    if (width > 0)
    {
        out->left = center->x - width;
        out->right = center->x + width;
    }
    else
    {
        out->left = center->x + width;
        out->right = center->x - width;
    }
    if (height > 0)
    {
        out->top = center->y - height;
        out->bottom = center->y + height;
    }
    else
    {
        out->top = center->y + height;
        out->bottom = center->y - height;
    }
}

// 0x08012C50
void Sub_08012C50(struct MapRect *out, const struct MapRect *rect, s16 dx, s16 dy)
{
    if (dx < 0)
    {
        out->left = rect->left + dx;
        out->right = rect->right;
    }
    else
    {
        out->left = rect->left;
        out->right = rect->right + dx;
    }
    if (dy < 0)
    {
        out->top = rect->top + dy;
        out->bottom = rect->bottom;
    }
    else
    {
        out->top = rect->top;
        out->bottom = rect->bottom + dy;
    }
}

// 0x08012C98
s32 Sub_08012C98(s16 dx, s16 dy)
{
    if (dx > 0)
    {
        if (dy > 0)
            return 7;
        if (dy < 0)
            return 5;
        return 3;
    }
    if (dx < 0)
    {
        if (dy > 0)
            return 6;
        if (dy < 0)
            return 4;
        return 2;
    }
    if (dy > 0)
        return 1;
    if (dy < 0)
        return 0;
    return -1;
}

// 0x08012CF8
u32 Sub_08012CF8(u32 direction)
{
    return gUnk_08228034[direction];
}

// 0x08012D04
bool32 Sub_08012D04(const struct MapRect *rect, s16 x, s16 y)
{
    if (rect->left <= x && rect->right >= x && rect->top <= y && rect->bottom >= y)
        return TRUE;
    return FALSE;
}

// 0x08012D40
bool32 Sub_08012D40(const struct MapRect *rect, const struct MapOffset *point)
{
    if (rect->left <= point->x && rect->right >= point->x && rect->top <= point->y && rect->bottom >= point->y)
        return TRUE;
    return FALSE;
}

// 0x08012D78
bool32 Sub_08012D78(const struct MapRect *a, const struct MapRect *b)
{
    if (a->left <= b->right && b->left <= a->right && a->top <= b->bottom && b->top <= a->bottom)
        return TRUE;
    return FALSE;
}

// 0x08012DBC
bool32 Sub_08012DBC(const struct MapRect *rect, const struct ProbeLine *line)
{
    s32 slope;
    s32 pos;

    if (line->x0 == line->x1)
    {
        if (rect->left <= line->x0 && line->x0 <= rect->right
         && (rect->bottom >= line->y0 || rect->bottom >= line->y1)
         && (rect->top <= line->y0 || rect->top <= line->y1))
            return TRUE;
    }
    else if (line->y0 == line->y1)
    {
        if (rect->top <= line->y0 && line->y0 <= rect->bottom
         && (rect->right >= line->x0 || rect->right >= line->x1)
         && (rect->left <= line->x0 || rect->left <= line->x1))
            return TRUE;
    }
    else
    {
        if (rect->left <= line->x0 && rect->right >= line->x0 && rect->top <= line->y0 && rect->bottom >= line->y0)
            return TRUE;
        if (rect->left <= line->x1 && rect->right >= line->x1 && rect->top <= line->y1 && rect->bottom >= line->y1)
            return TRUE;

        slope = DivArm(line->x0 - line->x1, (line->y0 - line->y1) << 16);
        if ((line->x0 >= rect->right && rect->right >= line->x1) || (line->x1 >= rect->right && rect->right >= line->x0))
        {
            pos = line->y0 + (((rect->right - line->x0) * slope) >> 16);
            if (rect->top <= pos && pos <= rect->bottom)
                return TRUE;
        }
        if ((line->x0 >= rect->left && rect->left >= line->x1) || (line->x1 >= rect->left && rect->left >= line->x0))
        {
            pos = line->y0 + (((rect->left - line->x0) * slope) >> 16);
            if (rect->top <= pos && pos <= rect->bottom)
                return TRUE;
        }
        slope = DivArm(line->y0 - line->y1, (line->x0 - line->x1) << 16);
        if ((line->y0 >= rect->top && rect->top >= line->y1) || (line->y1 >= rect->top && rect->top >= line->y0))
        {
            pos = line->x0 + (((rect->top - line->y0) * slope) >> 16);
            if (rect->left <= pos && pos <= rect->right)
                return TRUE;
        }
        if ((line->y0 >= rect->bottom && rect->bottom >= line->y1) || (line->y1 >= rect->bottom && rect->bottom >= line->y0))
        {
            pos = line->x0 + (((rect->bottom - line->y0) * slope) >> 16);
            if (rect->left <= pos && pos <= rect->right)
                return TRUE;
        }
    }
    return FALSE;
}

// 0x08012FF4
bool32 Sub_08012FF4(const struct ProbeLine *a, const struct ProbeLine *b)
{
    s32 side = Sub_08013068(a, b->x0, b->y0);

    if (side * Sub_08013068(a, b->x1, b->y1) > 0)
        return FALSE;
    side = Sub_08013068(b, a->x0, a->y0);
    if (side * Sub_08013068(b, a->x1, a->y1) > 0)
        return FALSE;
    return TRUE;
}

// 0x08013050
s32 Sub_08013050(const struct ProbeLine *line, const struct MapOffset *point)
{
    return Sub_08013068(line, point->x, point->y);
}

// 0x08013068
s32 Sub_08013068(const struct ProbeLine *line, s16 x, s16 y)
{
    s32 cross = x * (line->y0 - line->y1) + line->x0 * (line->y1 - y) + line->x1 * (y - line->y0);

    if (cross > 0)
        return 1;
    if (cross < 0)
        return -1;
    return 0;
}

// 0x080130AC
bool32 Sub_080130AC(const struct MapRect *inner, const struct MapRect *outer, s16 *dx, s16 *dy)
{
    bool32 clamped = FALSE;

    if (*dx < 0)
    {
        if (inner->left + *dx <= outer->left)
        {
            *dx = outer->left - inner->left + 1;
            clamped = TRUE;
        }
    }
    else if (*dx > 0)
    {
        if (inner->right + *dx >= outer->right)
        {
            *dx = outer->right - inner->right - 1;
            clamped = TRUE;
        }
    }
    if (*dy < 0)
    {
        if (inner->top + *dy <= outer->top)
        {
            *dy = outer->top - inner->top + 1;
            clamped = TRUE;
        }
    }
    else if (*dy > 0)
    {
        if (inner->bottom + *dx >= outer->bottom)   // BUG: should be *dy
        {
            *dy = outer->bottom - inner->bottom - 1;
            clamped = TRUE;
        }
    }
    return clamped;
}

// 0x08013148
bool32 Sub_08013148(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    *dy = b->bottom - a->top + 1;
    return TRUE;
}

// 0x08013158
bool32 Sub_08013158(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    *dy = b->top - a->bottom - 1;
    return TRUE;
}

// 0x08013168
bool32 Sub_08013168(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    *dx = b->right - a->left + 1;
    return TRUE;
}

// 0x08013178
bool32 Sub_08013178(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    *dx = b->left - a->right - 1;
    return TRUE;
}

// 0x08013188
bool32 Sub_08013188(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct ProbeLine line;
    s32 side;
    s16 x;
    s16 y;

    Sub_08012BB4(&line, a->right, a->top, *dx, *dy);
    if (Sub_08013068(&line, b->left, b->bottom) > 0)
        return FALSE;
    Sub_08012BB4(&line, a->left, a->bottom, *dx, *dy);
    if (Sub_08013068(&line, b->right, b->top) < 0)
        return FALSE;
    Sub_08012BB4(&line, a->left, a->top, *dx, *dy);
    side = Sub_08013068(&line, b->right, b->bottom);
    if (side == 0)
    {
        x = b->right - a->left + 1;
        y = b->bottom - a->top + 1;
    }
    else if (side > 0)
    {
        y = b->bottom - a->top + 1;
        x = *dx * y / *dy;
    }
    else
    {
        x = b->right - a->left + 1;
        y = *dy * x / *dx;
    }
    *dx = x;
    *dy = y;
    return TRUE;
}

// 0x080132A0
bool32 Sub_080132A0(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct ProbeLine line;
    s32 side;
    s16 x;
    s16 y;

    Sub_08012BB4(&line, a->left, a->top, *dx, *dy);
    if (Sub_08013068(&line, b->right, b->bottom) > 0)
        return FALSE;
    Sub_08012BB4(&line, a->right, a->bottom, *dx, *dy);
    if (Sub_08013068(&line, b->left, b->top) < 0)
        return FALSE;
    Sub_08012BB4(&line, a->left, a->bottom, *dx, *dy);
    side = Sub_08013068(&line, b->right, b->top);
    if (side == 0)
    {
        x = b->right - a->left + 1;
        y = b->top - a->bottom - 1;
    }
    else if (side < 0)
    {
        y = b->top - a->bottom - 1;
        x = *dx * y / *dy;
    }
    else
    {
        x = b->right - a->left + 1;
        y = *dy * x / *dx;
    }
    *dx = x;
    *dy = y;
    return TRUE;
}

// 0x080133B8
bool32 Sub_080133B8(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct ProbeLine line;
    s32 side;
    s16 x;
    s16 y;

    Sub_08012BB4(&line, a->left, a->top, *dx, *dy);
    if (Sub_08013068(&line, b->right, b->bottom) < 0)
        return FALSE;
    Sub_08012BB4(&line, a->right, a->bottom, *dx, *dy);
    if (Sub_08013068(&line, b->left, b->top) > 0)
        return FALSE;
    Sub_08012BB4(&line, a->right, a->top, *dx, *dy);
    side = Sub_08013068(&line, b->left, b->bottom);
    if (side == 0)
    {
        x = b->left - a->right - 1;
        y = b->bottom - a->top + 1;
    }
    else if (side < 0)
    {
        y = b->bottom - a->top + 1;
        x = *dx * y / *dy;
    }
    else
    {
        x = b->left - a->right - 1;
        y = *dy * x / *dx;
    }
    *dx = x;
    *dy = y;
    return TRUE;
}

// 0x080134D0
bool32 Sub_080134D0(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct ProbeLine line;
    s32 side;
    s16 x;
    s16 y;

    Sub_08012BB4(&line, a->right, a->top, *dx, *dy);
    if (Sub_08013068(&line, b->left, b->bottom) < 0)
        return FALSE;
    Sub_08012BB4(&line, a->left, a->bottom, *dx, *dy);
    if (Sub_08013068(&line, b->right, b->top) > 0)
        return FALSE;
    Sub_08012BB4(&line, a->right, a->bottom, *dx, *dy);
    side = Sub_08013068(&line, b->left, b->top);
    if (side == 0)
    {
        x = b->left - a->right - 1;
        y = b->top - a->bottom - 1;
    }
    else if (side < 0)
    {
        x = b->left - a->right - 1;
        y = *dy * x / *dx;
    }
    else
    {
        y = b->top - a->bottom - 1;
        x = *dx * y / *dy;
    }
    *dx = x;
    *dy = y;
    return TRUE;
}

// 0x080135E8
bool32 Sub_080135E8(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    if (Sub_08012D78(a, b) != TRUE)
    {
        struct MapRect swept = *a;

        Sub_08012C50(&swept, a, *dx, *dy);
        if (Sub_08012D78(&swept, b))
        {
            s32 direction = Sub_08012C98(*dx, *dy);

            return gRectPushFuncs[direction](a, b, dx, dy);
        }
    }
    return FALSE;
}

// 0x08013660
s16 Sub_08013660(const struct MapRect *rect, s16 x)
{
    s16 y;

    if (rect->bottom - rect->top <= 7)
        y = rect->bottom - (s16)(x % 16) / 2;
    else
        y = rect->bottom - x % 16;
    return y;
}

// 0x080136B8
s16 Sub_080136B8(const struct MapRect *rect, s16 x)
{
    s16 y;

    if (rect->bottom - rect->top <= 7)
        y = rect->top + (s16)(x % 16) / 2;
    else
        y = rect->top + x % 16;
    return y;
}

// 0x08013718
s16 Sub_08013718(const struct MapRect *rect, s16 y)
{
    s16 x;

    if (rect->bottom - rect->top <= 7)
    {
        s32 offset = (s16)(y % 8) * 2 + 1;

        x = rect->right - offset;
    }
    else
        x = rect->right - y % 16;
    return x;
}

// 0x08013774
s16 Sub_08013774(const struct MapRect *rect, s16 y)
{
    s16 x;

    if (rect->bottom - rect->top <= 7)
        x = rect->left + (s16)(y % 8) * 2;
    else
        x = rect->left + y % 16;
    return x;
}

// 0x080137C8
bool32 Sub_080137C8(const struct MapRect *rect, const struct MapOffset *points, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++)
    {
        if ((i == 0 || points[i].y != points[i - 1].y) && Sub_08013718(rect, points[i].y) != points[i].x)
            return FALSE;
        if (Sub_08013660(rect, points[i].x) != points[i].y)
            return FALSE;
    }
    return TRUE;
}

// 0x08013834
bool32 Sub_08013834(const struct MapRect *rect, const struct MapOffset *points, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++)
    {
        if ((i == 0 || points[i].y != points[i - 1].y) && Sub_08013774(rect, points[i].y) != points[i].x)
            return FALSE;
        if (Sub_080136B8(rect, points[i].x) != points[i].y)
            return FALSE;
    }
    return TRUE;
}

// 0x080138A0
bool32 Sub_080138A0(struct MapOffset *out, const struct ProbeLine *line, SlopeSideFunc isBelow, s16 offset)
{
    s16 y = line->y0;
    s16 x = line->x0;
    s32 stepX = line->x0 < line->x1 ? 1 : -1;
    s32 stepY = line->y0 < line->y1 ? 1 : -1;
    s16 dx = abs(line->x0 - line->x1);
    s16 dy = abs(line->y0 - line->y1);
    s32 error;

    if (dx >= dy)
    {
        error = -dx;
        while (x != line->x1)
        {
            x += stepX;
            error += dy * 2;
            if (error >= 0)
            {
                error -= dx * 2;
                y += stepY;
            }
            if (isBelow(x, y, offset) == TRUE)
            {
                if (isBelow(x, y - 1, offset) == FALSE)
                {
                    out->x = x;
                    out->y = y;
                }
                else
                {
                    out->x = x - stepX;
                    out->y = y;
                }
                return TRUE;
            }
        }
    }
    else
    {
        error = -dy;
        while (y != line->y1)
        {
            y += stepY;
            error += dx * 2;
            if (error >= 0)
            {
                error -= dy * 2;
                x += stepX;
            }
            if (isBelow(x, y, offset) == TRUE)
            {
                if (isBelow(x, y - 1, offset) == FALSE)
                {
                    out->x = x;
                    out->y = y;
                }
                else
                {
                    out->x = x - stepX;
                    out->y = y;
                }
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x08013A54
bool32 Sub_08013A54(s16 x, s16 y, s16 offset)
{
    bool32 result = FALSE;

    if (y >= -x + offset)
        result = TRUE;
    return result;
}

// 0x08013A74
bool32 Sub_08013A74(s16 x, s16 y, s16 offset)
{
    bool32 result = FALSE;

    if (y >= x + offset)
        result = TRUE;
    return result;
}

// 0x08013A94
bool32 Sub_08013A94(s16 x, s16 y, s16 offset)
{
    bool32 result = FALSE;

    if (y >= -x / 2 + offset)
        result = TRUE;
    return result;
}

// 0x08013ABC
bool32 Sub_08013ABC(s16 x, s16 y, s16 offset)
{
    bool32 result = FALSE;

    if (y >= x / 2 + offset)
        result = TRUE;
    return result;
}

// 0x08013AE4
SlopeSideFunc Sub_08013AE4(const struct ProbeLine *line, s16 *offset)
{
    s16 dx = abs(line->x0 - line->x1);
    s16 dy = abs(line->y0 - line->y1);
    u16 x = line->x0;
    s16 stepX = line->x0 < line->x1 ? 1 : -1;
    u16 y = line->y0;
    s16 stepY = line->y0 < line->y1 ? 1 : -1;

    if (dx == dy)
    {
        if (stepX * stepY < 0)
        {
            *offset = y + x;
            return Sub_08013A54;
        }
        else
        {
            *offset = y - x;
            return Sub_08013A74;
        }
    }
    else
    {
        if (stepX * stepY < 0)
        {
            *offset = y + line->x0 / 2;
            return Sub_08013A94;
        }
        else
        {
            *offset = y - line->x0 / 2;
            return Sub_08013ABC;
        }
    }
}

// 0x08013BB4
bool32 Sub_08013BB4(struct MapOffset *out, const struct ProbeLine *line, const struct ProbeLine *slope)
{
    s16 offset;
    SlopeSideFunc isBelow = Sub_08013AE4(slope, &offset);

    return Sub_080138A0(out, line, isBelow, offset);
}

// 0x08013BDC
u32 Sub_08013BDC(const struct ProbeLine *slope, s16 x, s16 y, s16 *dx, s16 *dy)
{
    struct ProbeLine path;
    struct MapOffset hit;

    Sub_08012B98(&path, x, y, x + *dx, y + *dy);
    if (!Sub_08013BB4(&hit, &path, slope))
        return 0;
    *dx = hit.x - x;
    *dy = hit.y - y - 1;
    return 2;
}

// 0x08013C48
u32 Sub_08013C48(s32 slope, const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct MapRect swept = *a;

    Sub_08012C50(&swept, a, *dx, *dy);
    if (!Sub_08012D78(&swept, b))
        return 0;
    return gUnk_0822805C[slope](a, b, dx, dy);
}

// 0x08013CA0
bool32 Sub_08013CA0(const struct MapRect *rect, s16 dx, s16 dy, const struct ProbeLine *line)
{
    struct ProbeLine path;

    if (line->x0 >= MIN(rect->left, rect->left + dx) && MAX(rect->right, rect->right + dx) >= line->x0)
    {
        Sub_08012BB4(&path, rect->right, rect->bottom, dx, dy);
        if (Sub_08013068(&path, line->x0, line->y0) >= 0)
        {
            Sub_08012BB4(&path, rect->left, rect->top, dx, dy);
            if (Sub_08013068(&path, line->x0, line->y1) <= 0)
                return TRUE;
        }
    }
    return FALSE;
}

// 0x08013D2C
bool32 Sub_08013D2C(const struct MapRect *rect, s16 dx, s16 dy, const struct ProbeLine *line)
{
    struct ProbeLine path;

    if (line->x0 >= rect->left && rect->right + dx >= line->x0)
    {
        Sub_08012BB4(&path, rect->left, rect->bottom, dx, dy);
        if (Sub_08013068(&path, line->x0, line->y0) <= 0)
        {
            Sub_08012BB4(&path, rect->right, rect->top, dx, dy);
            if (Sub_08013068(&path, line->x0, line->y1) >= 0)
                return TRUE;
        }
    }
    return FALSE;
}

// 0x08013DB4
bool32 Sub_08013DB4(const struct MapRect *rect, s16 dx, s16 dy, const struct ProbeLine *line)
{
    struct ProbeLine path;

    if (line->y0 >= MIN(rect->top, rect->top + dy) && MAX(rect->bottom, rect->bottom + dy) >= line->y0)
    {
        Sub_08012BB4(&path, rect->left, rect->bottom, dx, dy);
        if (Sub_08013068(&path, line->x1, line->y0) >= 0)
        {
            Sub_08012BB4(&path, rect->right, rect->top, dx, dy);
            if (Sub_08013068(&path, line->x0, line->y0) <= 0)
                return TRUE;
        }
    }
    return FALSE;
}

// 0x08013E40
bool32 Sub_08013E40(const struct MapRect *rect, s16 dx, s16 dy, const struct ProbeLine *line)
{
    struct ProbeLine path;

    if (line->y0 >= MIN(rect->top, rect->top + dy) && MAX(rect->bottom, rect->bottom + dy) >= line->y0)
    {
        Sub_08012BB4(&path, rect->left, rect->top, dx, dy);
        if (Sub_08013068(&path, line->x1, line->y0) >= 0)
        {
            Sub_08012BB4(&path, rect->right, rect->bottom, dx, dy);
            if (Sub_08013068(&path, line->x0, line->y0) <= 0)
                return TRUE;
        }
    }
    return FALSE;
}

// 0x08013ECC
u32 Sub_08013ECC(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct ProbeLine side;
    struct ProbeLine slope;

    Sub_08012B98(&side, b->right, b->top, b->right, b->bottom);
    if (Sub_08013CA0(a, *dx, *dy, &side) == TRUE)
        return Sub_080132A0(a, b, dx, dy) == TRUE;
    Sub_08012B98(&slope, b->left, b->bottom, b->right, b->top);
    if (Sub_08013BDC(&slope, a->right, a->bottom, dx, dy) == 2)
        return 2;
    return 0;
}

// 0x08013F68
u32 Sub_08013F68(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    if (a->top > b->bottom || a->left > b->right)
        return Sub_08013148(a, b, dx, dy) == TRUE;
    return 0;
}

// 0x08013FA4
u32 Sub_08013FA4(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct ProbeLine side;
    struct ProbeLine slope;

    Sub_08012B98(&side, b->left, b->bottom, b->right, b->bottom);
    if (Sub_08013E40(a, *dx, *dy, &side) == TRUE)
        return Sub_080133B8(a, b, dx, dy) == TRUE;
    Sub_08012B98(&slope, b->left, b->bottom, b->right, b->top);
    if (Sub_08013BDC(&slope, a->right, a->bottom, dx, dy) == 2)
        return 2;
    return 0;
}

// 0x0801403C
u32 Sub_0801403C(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct ProbeLine slope;
    struct ProbeLine path;
    s16 x;
    s16 y;

    Sub_08012B98(&slope, b->left, b->bottom, b->right, b->top);
    if (Sub_08013068(&slope, a->right + *dx, a->bottom + *dy) < 0)
        return 0;
    Sub_08012BB4(&path, a->right, a->top, *dx, *dy);
    if (Sub_08013068(&path, b->left, b->bottom) < 0)
        return 0;
    Sub_08012BB4(&path, a->left, a->bottom, *dx, *dy);
    if (Sub_08013068(&path, b->right, b->top) > 0)
        return 0;
    Sub_08012B98(&slope, b->left, b->bottom, b->right, b->top);
    if (Sub_08013BDC(&slope, a->right, a->bottom, dx, dy) != 2)
    {
        Sub_08012BB4(&path, a->right, a->bottom, *dx, *dy);
        if (Sub_08013068(&path, b->right, b->top) > 0)
        {
            y = b->top - a->bottom - 1;
            x = *dx * y / *dy;
        }
        else if (Sub_08013068(&path, b->left, b->bottom) < 0)
        {
            x = b->left - a->right - 1;
            y = *dy * x / *dx;
        }
        else
        {
            return 0;
        }
        *dx = x;
        *dy = y;
    }
    return 2;
}

// 0x080141CC
u32 Sub_080141CC(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    if (a->left > b->right)
        return Sub_08013168(a, b, dx, dy) == TRUE;
    return 0;
}

// 0x080141FC
u32 Sub_080141FC(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    if (a->bottom > b->bottom)
    {
        *dx = b->left - a->right - 1;
        return 2;
    }
    else
    {
        s16 x = Sub_08013718(b, a->bottom);

        if (x > a->right + *dx)
            return 0;
        *dx = x - a->right - 1;
        return 2;
    }
}

// 0x0801424C
u32 Sub_0801424C(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    if (a->top > b->bottom)
        return Sub_08013148(a, b, dx, dy) == TRUE;
    return 0;
}

// 0x0801427C
u32 Sub_0801427C(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    if (a->right > b->right)
    {
        *dy = b->top - a->bottom - 1;
        return 2;
    }
    else
    {
        s16 y = Sub_08013660(b, a->right);

        if (y > a->bottom + *dy)
            return 0;
        *dy = y - a->bottom - 1;
        return 2;
    }
}

// 0x080142CC
u32 Sub_080142CC(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    s32 direction = Sub_08012C98(*dx, *dy);

    gUnk_03001238 = direction;
    return gUnk_08228074[direction](a, b, dx, dy);
}

// 0x08014314
u32 Sub_08014314(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct ProbeLine side;
    struct ProbeLine slope;

    Sub_08012B98(&side, b->left, b->top, b->left, b->bottom);
    if (Sub_08013D2C(a, *dx, *dy, &side) == TRUE)
        return Sub_080133B8(a, b, dx, dy) == TRUE;
    Sub_08012B98(&slope, b->left, b->top, b->right, b->bottom);
    if (Sub_08013BDC(&slope, a->left, a->bottom, dx, dy) == 2)
        return 2;
    return 0;
}

// 0x080143B0
u32 Sub_080143B0(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct ProbeLine side;
    struct ProbeLine slope;

    Sub_08012B98(&side, b->left, b->bottom, b->right, b->bottom);
    if (Sub_08013DB4(a, *dx, *dy, &side) == TRUE)
        return Sub_08013188(a, b, dx, dy) == TRUE;
    Sub_08012B98(&slope, b->left, b->top, b->right, b->bottom);
    if (Sub_08013BDC(&slope, a->left, a->bottom, dx, dy) == 2)
        return 2;
    return 0;
}

// 0x08014448
u32 Sub_08014448(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct ProbeLine slope;
    struct ProbeLine path;
    s16 x;
    s16 y;

    Sub_08012B98(&slope, b->left, b->top, b->right, b->bottom);
    if (Sub_08013BDC(&slope, a->left, a->bottom, dx, dy) != 2)
    {
        Sub_08012BB4(&path, a->left, a->top, *dx, *dy);
        if (Sub_08013068(&path, b->right, b->bottom) > 0)
            return 0;
        Sub_08012BB4(&path, a->right, a->bottom, *dx, *dy);
        if (Sub_08013068(&path, b->left, b->top) < 0)
            return 0;
        Sub_08012B98(&slope, b->left, b->top, b->right, b->bottom);
        if (Sub_08013068(&slope, a->left + *dx, a->bottom + *dy) < 0)
            return 0;
        Sub_08012BB4(&path, a->left, a->bottom, *dx, *dy);
        if (Sub_08013068(&path, b->left, b->top) < 0)
        {
            y = b->top - a->bottom - 1;
            x = *dx * y / *dy;
        }
        else if (Sub_08013068(&path, b->right, b->bottom) > 0)
        {
            x = b->left - a->right + 1;
            y = *dy * x / *dx;
        }
        else
        {
            return 0;
        }
        *dx = x;
        *dy = y;
    }
    return 2;
}

// 0x080145D8
u32 Sub_080145D8(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    if (a->bottom > b->bottom)
    {
        *dx = b->right - a->left + 1;
        return 2;
    }
    else
    {
        s16 x = Sub_08013774(b, a->bottom);

        if (x < a->left + *dx)
            return 0;
        *dx = x - a->left + 1;
        return 2;
    }
}

// 0x08014624
u32 Sub_08014624(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    if (a->right < b->left || a->top > b->bottom)
        return Sub_080133B8(a, b, dx, dy) == TRUE;
    return 0;
}

// 0x08014660
u32 Sub_08014660(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    if (a->right < b->left)
        return Sub_08013178(a, b, dx, dy) == TRUE;
    return 0;
}

// 0x08014690
u32 Sub_08014690(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    if (a->top > b->bottom)
        return Sub_08013148(a, b, dx, dy) == TRUE;
    return 0;
}

// 0x080146C0
u32 Sub_080146C0(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    if (a->left < b->left)
    {
        *dy = b->top - a->bottom - 1;
        return 2;
    }
    else
    {
        s16 y = Sub_080136B8(b, a->left);

        if (y > a->bottom + *dy)
            return 0;
        *dy = y - a->bottom - 1;
        return 2;
    }
}

// 0x08014710
u32 Sub_08014710(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    s32 direction = Sub_08012C98(*dx, *dy);

    return gUnk_08228094[direction](a, b, dx, dy);
}

// 0x08014750
u32 Sub_08014750(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct MapRect half = *b;

    half.top += 8;
    return Sub_080142CC(a, &half, dx, dy);
}

// 0x08014784
u32 Sub_08014784(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct MapRect half = *b;

    half.bottom -= 8;
    return Sub_080142CC(a, &half, dx, dy);
}

// 0x080147B4
u32 Sub_080147B4(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct MapRect half = *b;

    half.bottom -= 8;
    return Sub_08014710(a, &half, dx, dy);
}

// 0x080147E4
u32 Sub_080147E4(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct MapRect half = *b;

    half.top += 8;
    return Sub_08014710(a, &half, dx, dy);
}

// 0x08014818
bool32 Sub_08014818(const struct MapRect *a, const struct MapRect *b, s16 *dx, s16 *dy)
{
    struct ProbeLine path;

    if (*dy <= 0)
        return FALSE;
    if (*dx < 0)
    {
        Sub_08012BB4(&path, a->left, a->bottom, *dx, *dy);
        if (Sub_08013068(&path, b->right, b->top) > 0)
            return FALSE;
    }
    else
    {
        Sub_08012BB4(&path, a->right, a->bottom, *dx, *dy);
        if (Sub_08013068(&path, b->left, b->top) < 0)
            return FALSE;
    }
    return Sub_080135E8(a, b, dx, dy);
}

// 0x080148A8
u32 Sub_080148A8(struct Room *room, const struct MapRect *rect, s16 *dx, s16 *dy)
{
    struct MapRect swept = *rect;
    struct MapRect block;
    s32 x, y;
    s32 left, right, top, bottom;
    u32 result;

    Sub_08012C50(&swept, rect, *dx, *dy);
    if (!Sub_0800D20C(room, &swept))
        return 0;
    result = 0;
    left = Sub_0800F810(swept.left);
    right = Sub_0800F810(swept.right);
    top = Sub_0800F840(swept.top);
    bottom = Sub_0800F840(swept.bottom);
    for (x = left; x <= right; x += 16)
    {
        for (y = top; y <= bottom; y += 16)
        {
            if (Sub_0800CFA0(room, x, y))
            {
                Sub_08012B84(&block, x, y, x + 15, y + 15);
                if (Sub_080135E8(rect, &block, dx, dy) == TRUE)
                    result = 1;
            }
        }
    }
    return result;
}

// 0x080149A8
u32 Sub_080149A8(struct Room *room, const struct MapRect *rect, s16 *dx, s16 *dy)
{
    struct MapRect swept = *rect;
    struct MapRect block;
    s32 x, y;
    s32 left, right, top, bottom;
    u32 result;

    Sub_08012C50(&swept, rect, *dx, *dy);
    if (!Sub_0800D20C(room, &swept))
        return 0;
    result = 0;
    left = Sub_0800F810(swept.left);
    right = Sub_0800F810(swept.right);
    top = Sub_0800F840(swept.top);
    bottom = Sub_0800F840(swept.bottom);
    for (x = left; x <= right; x += 16)
    {
        for (y = top; y <= bottom; y += 16)
        {
            if (*dx == 0 && *dy == 0)
                return result;
            if (Sub_0800CFA0(room, x, y))
            {
                s32 slope;

                Sub_08012B84(&block, x, y, x + 15, y + 15);
                slope = Sub_08014D60(room, x, y);
                if (slope == -1)
                {
                    if (Sub_080135E8(rect, &block, dx, dy) == TRUE)
                        result = 1;
                }
                else
                {
                    u32 hit = Sub_08013C48(slope, rect, &block, dx, dy);

                    if (hit)
                        result = hit;
                }
            }
        }
    }
    return result;
}

// 0x08014AF8
u32 Sub_08014AF8(struct Room *room, const struct MapRect *rect, s16 *dx, s16 *dy)
{
    struct MapRect swept = *rect;
    struct MapRect block;
    s32 x, y;
    s32 left, right, top, bottom;
    u32 result;

    Sub_08012C50(&swept, rect, *dx, *dy);
    if (!Sub_0800D20C(room, &swept))
        return 0;
    Sub_0800D8EC(room, 177, rect, &block);
    result = 0;
    left = Sub_0800F810(swept.left);
    right = Sub_0800F810(swept.right);
    top = Sub_0800F840(swept.top);
    bottom = Sub_0800F840(swept.bottom);
    for (x = left; x <= right; x += 16)
    {
        for (y = top; y <= bottom; y += 16)
        {
            if (*dx == 0 && *dy == 0)
                return result;
            if (Sub_0800CFA0(room, x, y))
            {
                if (Sub_0800D814(room, x, y) == 177)
                {
                    Sub_08012B84(&block, x, y, x + 15, y + 15);
                    if (Sub_08014818(rect, &block, dx, dy) == TRUE)
                        result = 1;
                }
                else if (Sub_08014D60(room, x, y) == -1)
                {
                    Sub_08012B84(&block, x, y, x + 15, y + 15);
                    if (Sub_080135E8(rect, &block, dx, dy) == TRUE)
                        result = 1;
                }
            }
        }
    }
    return result;
}

// 0x08014C78
u32 Sub_08014C78(struct Room *room, s16 x, s16 y, s16 *dx, s16 *dy)
{
    struct MapRect rect;

    Sub_08012B84(&rect, x, y, x, y);
    return Sub_080149A8(room, &rect, dx, dy);
}

// 0x08014CB4
s32 Sub_08014CB4(struct Room *room, s16 x, s16 y)
{
    u32 blockId = Sub_0800F908(room, x, y);
    s16 column = x % 16;
    s32 height;

    switch (blockId)
    {
    case 2:
        height = gSlopeHeights0[column];
        break;
    case 3:
        height = gSlopeHeights1[column];
        break;
    case 4:
        height = gSlopeHeights2[column];
        break;
    case 5:
        height = gSlopeHeights3[column];
        break;
    case 6:
        height = gSlopeHeights4[column];
        break;
    case 7:
        height = gSlopeHeights5[column];
        break;
    default:
        height = Sub_0800CFA0(room, column, y) == TRUE ? 16 : 0;     // BUG: passes the column instead of x
        break;
    }
    return height;
}

// 0x08014D60
s32 Sub_08014D60(struct Room *room, s16 x, s16 y)
{
    switch (Sub_0800F908(room, x, y))
    {
    case 2:
        return 0;
    case 4:
        return 1;
    case 5:
        return 2;
    case 3:
        return 3;
    case 6:
        return 4;
    case 7:
        return 5;
    }
    return -1;
}

// 0x08014DC0
u32 Sub_08014DC0(struct Room *room, s16 x, s16 y)
{
    if (!Sub_0800CFA0(room, x, y))
        return 0;
    switch (Sub_08014D60(room, x, y))
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        if (Sub_08014CB4(room, x, y) + y % 16 <= 15)
            return 0;
        return 2;
    }
    return 1;
}

// 0x08014E20
u32 Sub_08014E20(struct Room *room, s16 x, s16 y)
{
    if (!Sub_0800CFA0(room, x, y))
        return GROUND_NONE;
    switch (Sub_0800F908(room, x, y))
    {
    case 2:
    case 4:
    case 5:
        return GROUND_SLOPE_UP;
    case 3:
    case 6:
    case 7:
        return GROUND_SLOPE_DOWN;
    case 177:
        return GROUND_PLATFORM;
    }
    return GROUND_SOLID;
}

// 0x08014E7C
s16 Sub_08014E7C(struct Room *room, s16 x, s16 y)
{
    u32 kind = Sub_08014E20(room, x, y);
    u32 above = Sub_08014E20(room, x, y - 16);
    u32 below = Sub_08014E20(room, x, y + 16);
    s16 bottom;

    switch (kind)
    {
    case GROUND_NONE:
    case GROUND_PLATFORM:
        switch (below)
        {
        case GROUND_NONE:
            return y;
        case GROUND_SOLID:
        case GROUND_PLATFORM:
            bottom = (y + 16) / 16 * 16;
            return bottom - 1;
        case GROUND_SLOPE_DOWN:
        case GROUND_SLOPE_UP:
            bottom = (y + 32) / 16 * 16;
            bottom -= Sub_08014CB4(room, x, y + 16);
            return bottom - 1;
        }
    case GROUND_SOLID:
        switch (above)
        {
        case GROUND_NONE:
        case GROUND_PLATFORM:
            bottom = y / 16 * 16;
            return bottom - 1;
        case GROUND_SOLID:
            return y;
        case GROUND_SLOPE_DOWN:
        case GROUND_SLOPE_UP:
            bottom = y / 16 * 16;
            bottom -= Sub_08014CB4(room, x, y - 16);
            return bottom - 1;
        }
    case GROUND_SLOPE_DOWN:
    case GROUND_SLOPE_UP:
        bottom = (y + 16) / 16 * 16;
        bottom -= Sub_08014CB4(room, x, y);
        return bottom - 1;
    }
    return y;
}

// 0x08015010
s16 Sub_08015010(struct Room *room, u16 x, u16 y)
{
    u16 ground = Sub_08014E7C(room, x, y);

    return ground - y;
}

// 0x08015030
s32 Sub_08015030(s32 x, s32 speed)
{
    if (speed < 0)
        return -(x % BLOCK_FIXED);
    else
        return BLOCK_FIXED - PIXEL_FIXED - x % BLOCK_FIXED;
}

// 0x0801506C
s32 Sub_0801506C(s32 x, s32 speed)
{
    if (speed < 0)
        return -(x % BLOCK_FIXED) - PIXEL_FIXED;
    else
        return BLOCK_FIXED - x % BLOCK_FIXED;
}

// 0x080150B0
void Sub_080150B0(struct MapRect *out, const struct MapRect *rect)
{
    s16 center;
    s16 halfWidth;

    *out = *rect;
    center = (rect->left + rect->right) / 2;
    halfWidth = rect->right - center;
    out->bottom -= halfWidth;
    if (out->bottom < out->top)
        out->bottom = out->top;
}

// 0x080150F4
u32 Sub_080150F4(struct Room *room, const struct MapRect *rect, s16 *dx, s16 *dy)
{
    struct MapRect body;

    Sub_080150B0(&body, rect);
    return Sub_08014AF8(room, &body, dx, dy);
}

// 0x08015118
u32 Sub_08015118(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel, s32 dir, s32 dist)
{
    if (vel->x * dir > 0)
    {
        vel->y = vel->x * dir;
    }
    else
    {
        switch (Sub_08014E20(room, (pos->x + vel->x) >> 16, ((pos->y + vel->x) >> 16) + dir * 16))
        {
        case GROUND_NONE:
            vel->y = vel->x * dir;
            break;
        case GROUND_SOLID:
        case GROUND_PLATFORM:
            vel->y = dist * dir;
            break;
        case GROUND_SLOPE_DOWN:
        case GROUND_SLOPE_UP:
            vel->y = dist * dir;
            dist = Sub_0801506C(pos->x, vel->x);
            vel->y -= dir * (vel->x - dist);
            return 2;
        }
    }
    return 0;
}

// 0x080151B0
u32 Sub_080151B0(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel, s32 dir, s32 dist)
{
    if (vel->x * dir < 0)
    {
        vel->x = dist;
        vel->y = dir * dist;
        return 1;
    }
    switch (Sub_08014E20(room, (pos->x + vel->x) >> 16, pos->y >> 16))
    {
    case GROUND_SOLID:
        vel->x = dist;
        vel->y = dir * dist;
        return 1;
    case GROUND_NONE:
    case GROUND_PLATFORM:
        dist = Sub_0801506C(pos->x, vel->x);
        vel->y = dir * dist;
        break;
    case GROUND_SLOPE_DOWN:
    case GROUND_SLOPE_UP:
        vel->y = dist * dir;
        dist = Sub_0801506C(pos->x, vel->x);
        vel->y -= dist * dir;
        return 2;
    }
    return 0;
}

// 0x08015240
u32 Sub_08015240(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel, s32 dir, s32 dist)
{
    if (vel->x * dir < 0)
        return Sub_08015118(room, rect, pos, vel, dir, dist);
    else
        return Sub_080151B0(room, rect, pos, vel, dir, dist);
}

// 0x08015278
u32 Sub_08015278(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel, u32 slope)
{
    s16 dir = -1;
    s32 dist;

    if (slope == GROUND_SLOPE_DOWN)
        dir = 1;

    if ((pos->x >> 16) / 16 == ((pos->x + vel->x) >> 16) / 16)
    {
        vel->y = dir * vel->x;
        return 2;
    }
    dist = Sub_08015030(pos->x, vel->x);
    switch (Sub_08014E20(room, (pos->x + vel->x) >> 16, (pos->y + dir * vel->x) >> 16))
    {
    case GROUND_SLOPE_DOWN:
    case GROUND_SLOPE_UP:
        vel->y = dir * vel->x;
        return 2;
    case GROUND_NONE:
        return Sub_08015118(room, rect, pos, vel, dir, dist);
    case GROUND_SOLID:
        return Sub_080151B0(room, rect, pos, vel, dir, dist);
    case GROUND_PLATFORM:
        return Sub_08015240(room, rect, pos, vel, dir, dist);
    }
    return 0;
}

// 0x0801535C
u32 Sub_0801535C(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel)
{
    u32 kind;
    s32 dist;

    if ((pos->x >> 16) / 16 != ((pos->x + vel->x) >> 16) / 16)
    {
        kind = Sub_08014E20(room, (pos->x + vel->x) >> 16, pos->y >> 16);
        dist = Sub_08015030(pos->x, vel->x);
        switch (kind)
        {
        case GROUND_SOLID:
            vel->x = dist;
            return 1;
        case GROUND_SLOPE_DOWN:
        case GROUND_SLOPE_UP:
            vel->y = -abs(vel->x - dist);
            return 2;
        case GROUND_NONE:
        case GROUND_PLATFORM:
            dist = Sub_0801506C(pos->x, vel->x);
            kind = Sub_08014E20(room, (pos->x + dist) >> 16, (pos->y >> 16) + 1);
            if (kind == GROUND_SLOPE_DOWN || kind == GROUND_SLOPE_UP)
            {
                vel->y = abs(vel->x - dist);
                return 2;
            }
            break;
        }
    }
    return 0;
}

// 0x0801541C
u32 Sub_0801541C(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel)
{
    u32 result = 0;
    s16 dx, dy;

    switch (Sub_08014E20(room, pos->x >> 16, (pos->y >> 16) + 1))
    {
    case GROUND_NONE:
        result = 0;
        break;
    case GROUND_SOLID:
    case GROUND_PLATFORM:
        result = Sub_0801535C(room, rect, pos, vel);
        break;
    case GROUND_SLOPE_DOWN:
        result = Sub_08015278(room, rect, pos, vel, GROUND_SLOPE_DOWN);
        break;
    case GROUND_SLOPE_UP:
        result = Sub_08015278(room, rect, pos, vel, GROUND_SLOPE_UP);
        break;
    }
    dx = ((pos->x + vel->x) >> 16) - (pos->x >> 16);
    dy = ((pos->y + vel->y) >> 16) - (pos->y >> 16);
    if (Sub_080150F4(room, rect, &dx, &dy) == 1)
    {
        vel->x = dx << 16;
        vel->y = dy << 16;
        return 1;
    }
    if (result == 1)
        return 1;
    return 0;
}

// 0x080154F4
u32 Sub_080154F4(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel)
{
    register u32 flags asm("sl") = 0;          // FAKEMATCH: natural allocation swaps r9 and r10 with moved
    u32 moved = 0;
    u32 pushed = 0;
    s32 kind = Sub_08014E20(room, pos->x >> 16, (pos->y >> 16) + 1);
    s16 dx, dy;

    switch (kind)
    {
    case GROUND_NONE:
        dx = ((pos->x + vel->x) >> 16) - (pos->x >> 16);
        dy = ((pos->y + vel->y) >> 16) - (pos->y >> 16);
        if (Sub_08014AF8(room, rect, &dx, &dy) == 1)
        {
            vel->x = dx << 16;
            vel->y = dy << 16;
            return 1;
        }
        return 0;
    case GROUND_SOLID:
    case GROUND_PLATFORM:
        moved = Sub_0801535C(room, rect, pos, vel);
        break;
    case GROUND_SLOPE_DOWN:
        flags |= 2;
        moved = Sub_08015278(room, rect, pos, vel, GROUND_SLOPE_DOWN);
        break;
    case GROUND_SLOPE_UP:
        flags |= 2;
        moved = Sub_08015278(room, rect, pos, vel, GROUND_SLOPE_UP);
        break;
    }
    dx = ((pos->x + vel->x) >> 16) - (pos->x >> 16);
    dy = ((pos->y + vel->y) >> 16) - (pos->y >> 16);
    switch (kind)
    {
    case GROUND_PLATFORM:
        pushed = Sub_08014AF8(room, rect, &dx, &dy);
        break;
    case GROUND_SOLID:
        pushed = Sub_080150F4(room, rect, &dx, &dy);
        break;
    case GROUND_SLOPE_DOWN:
    case GROUND_SLOPE_UP:
        pushed = Sub_080150F4(room, rect, &dx, &dy);
        break;
    }
    switch (moved)
    {
    case 1:
        flags |= 1;
    case 2:
        flags |= 2;
        break;
    case 0:
        break;
    }
    switch (pushed)
    {
    case 1:
        flags |= 1;
    case 2:
        flags |= 2;
        break;
    case 0:
        break;
    }
    if (flags & 1)
    {
        vel->x = dx << 16;
        vel->y = dy << 16;
    }
    return flags;
}

// 0x08015694
u32 Sub_08015694(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel)
{
    s16 dx = ((pos->x + vel->x) >> 16) - (pos->x >> 16);
    s16 dy = ((pos->y + vel->y) >> 16) - (pos->y >> 16);

    if (Sub_080150F4(room, rect, &dx, &dy) == 1)
    {
        vel->x = dx << 16;
        vel->y = dy << 16;
        return 1;
    }
    return 0;
}

// 0x080156E8
u32 Sub_080156E8(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel)
{
    s16 dx = ((pos->x + vel->x) >> 16) - (pos->x >> 16);
    s16 dy = ((pos->y + vel->y) >> 16) - (pos->y >> 16);

    if (Sub_08014AF8(room, rect, &dx, &dy) == 1)
    {
        vel->x = dx << 16;
        vel->y = dy << 16;
        return 1;
    }
    return 0;
}

// 0x0801573C
u32 Sub_0801573C(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel)
{
    s16 x = pos->x >> 16;
    s16 y = pos->y >> 16;
    s16 dx = ((pos->x + vel->x) >> 16) - x;
    s16 dy = ((pos->y + vel->y) >> 16) - y;
    struct MapRect body;
    u32 kind;
    u32 result;

    // FAKEMATCH: the unsigned zero keeps dx and dy from being added as 16-bit values
    kind = Sub_08014E20(room, x + dx + 0u, y + dy + 0u);
    switch (kind)
    {
    case GROUND_NONE:
    case GROUND_SOLID:
    case GROUND_PLATFORM:
        if (Sub_08014AF8(room, rect, &dx, &dy) == 1)
        {
            vel->x = dx << 16;
            vel->y = dy << 16;
            return 1;
        }
        break;
    case GROUND_SLOPE_DOWN:
    case GROUND_SLOPE_UP:
        Sub_080150B0(&body, rect);
        result = Sub_08014AF8(room, &body, &dx, &dy);
        if (Sub_08014DC0(room, x + dx, y + dy) == 0)
        {
            vel->x = dx << 16;
            vel->y = dy << 16;
            return result;
        }
        if (result == 1)
        {
            vel->x = dx << 16;
            vel->y = dy << 16;
        }
        dy = Sub_08015010(room, x + dx, y);
        vel->x = dx << 16;
        vel->y = dy << 16;
        return 2;
    }
    return 0;
}

// 0x08015898
u32 Sub_08015898(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel)
{
    s16 x = pos->x >> 16;
    s16 y = pos->y >> 16;
    s16 dx = ((pos->x + vel->x) >> 16) - x;
    s16 dy = ((pos->y + vel->y) >> 16) - y;
    u32 kind;
    u32 result;

    // FAKEMATCH: the unsigned zero keeps dx and dy from being added as 16-bit values
    kind = Sub_08014E20(room, x + dx + 0u, y + dy + 0u);
    switch (kind)
    {
    case GROUND_SOLID:
    case GROUND_SLOPE_DOWN:
    case GROUND_SLOPE_UP:
    case GROUND_PLATFORM:
        result = Sub_08014C78(room, x, y, &dx, &dy);
        if (result != 0)
            break;
        result = Sub_080150F4(room, rect, &dx, &dy);
        if (result != 0)
            goto snap;
        goto none;
    case GROUND_NONE:
        result = Sub_08014AF8(room, rect, &dx, &dy);
        if (result == 0)
            goto none;
        vel->x = dx << 16;
        vel->y = dy << 16;
        return 1;
    default:
        goto none;
    }
    result = Sub_080150F4(room, rect, &dx, &dy);
    if (result == 0)
        result = 2;
snap:
    dy = Sub_08015010(room, x + dx, y);
    vel->x = dx << 16;
    vel->y = dy << 16;
    if (result == 1)
        return 1;
    return 2;
none:
    return 0;
}

// 0x080159B4
u32 Sub_080159B4(struct Room *room, const struct MapRect *rect, const struct FixedPoint *pos, struct FixedPoint *vel)
{
    gUnk_02034C48 = Sub_08014E20(room, pos->x >> 16, pos->y >> 16);
    switch (gUnk_02034C48)
    {
    case GROUND_NONE:
    case GROUND_PLATFORM:
        return Sub_0801573C(room, rect, pos, vel);
    case GROUND_SOLID:
    case GROUND_SLOPE_DOWN:
    case GROUND_SLOPE_UP:
        return Sub_08015898(room, rect, pos, vel);
    }
    return 0;
}

// 0x08015A08
void Sub_08015A08(void)
{
    Sub_08004224(gUnk_08228254);
}

// 0x08015A18
u8 Sub_08015A18(u8 index, u8 field)
{
    u8 result = 0;

    switch (field)
    {
    case 0:
        result = gUnk_08228254[index].unk4;
        break;
    case 1:
        result = gUnk_08228254[index].unk5;
        break;
    case 2:
        result = gUnk_08228254[index].unk6;
        break;
    case 3:
        result = gUnk_08228254[index].unk7;
        break;
    case 4:
        result = gUnk_08228254[index].unk8_0;
        break;
    case 5:
        result = gUnk_08228254[index].unk8_4;
        break;
    case 6:
        result = gUnk_08228254[index].unk9_0;
        break;
    case 7:
        result = gUnk_08228254[index].unk9_4;
        break;
    }
    return result;
}

// 0x08015B00
u8 Sub_08015B00(u8 index, u8 field)
{
    return gUnk_0822829C[index][field];
}

// 0x08015B18
void Sub_08015B18(s32 slot)
{
    Sub_08018E94(gUnk_08228234, slot * 16, 32);
}

// 0x08015B30
u8 Sub_08015B30(struct MapLayer *layer, u8 kind, s16 x, s16 y)
{
    u8 result = 0;
    u16 position;

    if (OUTSIDE_LIMITS(layer, x, y))
    {
        if (kind == 0)
            result = 1;
        else if (kind == 1)
            result = BLOCK_OUTSIDE;
    }
    else
    {
        s16 column = Mod(x / 16, layer->map->width);
        s16 row = y / 16;

        position = column + row * layer->map->width;
        position = Mod(position, layer->map->width * layer->map->height);
        switch (kind)
        {
        case 0:
            result = Sub_08015D14(MapBlock_GetId(position));
            break;
        case 1:
            result = MapBlock_GetId(position);
            break;
        }
    }
    return result;
}

// 0x08015BEC
u8 Sub_08015BEC(struct MapLayer *layer, s16 x, s16 y)
{
    if (OUTSIDE_LIMITS(layer, x, y))
        return BLOCK_OUTSIDE;
    return MapBlock_GetId(Sub_08015EDC(layer, x, y));
}

// 0x08015C38
u8 Sub_08015C38(struct MapLayer *layer, s16 x, s16 y)
{
    if (OUTSIDE_MAP(layer, x, y))
        return BLOCK_OUTSIDE;
    return MapBlock_GetId(Sub_08015EDC(layer, x, y));
}

// 0x08015C7C
u8 Sub_08015C7C(struct MapLayer *layer, s16 x, s16 y)
{
    if (OUTSIDE_LIMITS(layer, x, y))
        return BLOCK_OUTSIDE;
    return MapLayer_GetAttribute(layer, Sub_08015EDC(layer, x, y));
}

// 0x08015CCC
u8 Sub_08015CCC(struct MapLayer *layer, s16 x, s16 y)
{
    if (OUTSIDE_MAP(layer, x, y))
        return BLOCK_OUTSIDE;
    return MapLayer_GetAttribute(layer, Sub_08015EDC(layer, x, y));
}

// 0x08015D14
bool32 Sub_08015D14(u32 blockId)
{
    if (blockId == 192 || blockId == 193)
    {
        if (Sub_0805A10C(blockId) == TRUE)
            return TRUE;
        return FALSE;
    }
    if (blockId == 197)
    {
        if (Sub_0805A324() == TRUE)
            return TRUE;
        return FALSE;
    }
    return gBlockProps[blockId].unk0_0;
}

// 0x08015D54
u16 Sub_08015D54(struct MapLayer *layer, u32 position)
{
    if (layer->blockBuffer == NULL)
    {
        const u8 *blocks;

        if (!layer->isLinked)
            blocks = layer->map->blocks;
        else
            blocks = layer->map->linkedBlocks;
        return blocks[position];
    }
    return ((const u16 *)layer->blockBuffer)[position];
}

// 0x08015D88
bool32 Sub_08015D88(struct MapLayer *layer, const struct MapRect *rect)
{
    struct MapRect blocks;
    s16 x, y;

    blocks.top = Div(rect->top, 16);
    blocks.bottom = Div(rect->bottom, 16);
    blocks.left = Div(rect->left, 16);
    blocks.right = Div(rect->right, 16);
    if (Mod(rect->bottom, 16) != 0)
        blocks.bottom++;
    if (Mod(rect->right, 16) != 0)
        blocks.right++;
    for (y = blocks.top; y < blocks.bottom; y++)
    {
        for (x = blocks.left; x < blocks.right; x++)
        {
            if (Sub_08015B30(layer, 0, x * 16, y * 16))
                return TRUE;
        }
    }
    return FALSE;
}

// 0x08015EB8
s16 Sub_08015EB8(struct MapLayer *layer, u8 vertical)
{
    if (!vertical)
        return layer->x;
    else
        return layer->y;
}

// 0x08015ED0
u16 Sub_08015ED0(struct Room *room)
{
    return room->layer->map->tileset->tileCount;
}

// 0x08015EDC
u16 Sub_08015EDC(struct MapLayer *layer, s16 x, s16 y)
{
    s16 blockX = x / 16;
    s16 position = y / 16;

    position *= layer->map->width;
    return position + blockX;
}

// 0x08015F18
void Sub_08015F18(struct MapLayer *layer, u16 position, struct MapOffset *out)
{
    s32 width = layer->map->width;

    out->x = Mod(position, width) * 16;
    out->y = Div(position, width) * 16;
}

// 0x08015F48
u16 Sub_08015F48(struct MapLayer *layer, s32 blockX, s32 blockY)
{
    return blockX + blockY * layer->map->width;
}

// 0x08015F5C
s32 Sub_08015F5C(s16 x)
{
    return x / 16;
}

// 0x08015F70
s32 Sub_08015F70(s16 y)
{
    return y / 16;
}

// 0x08015F84
u16 Sub_08015F84(struct MapLayer *layer)
{
    return layer->map->width;
}

// 0x08015F8C
u16 Sub_08015F8C(struct MapLayer *layer)
{
    return layer->map->height;
}

// 0x08015F94
void Sub_08015F94(struct MapLayer *layer, u16 position, struct MapOffset *out)
{
    u16 width = Sub_08015F84(layer);

    out->x = Mod(position, width) * 16;
    out->y = Div(position, width) * 16;
}

// 0x08015FC8
bool32 Sub_08015FC8(struct MapLayer *layer, s16 x, s16 y)
{
    struct MapOffset pos;
    struct MapOffset screen;

    Sub_0800F7AC(&pos, x, y);
    Sub_0800F7AC(&screen, layer->x, layer->y);
    if (pos.x < screen.x || pos.y < screen.y || pos.x > screen.x + 240 || pos.y > screen.y + 176)
        return FALSE;
    return TRUE;
}
