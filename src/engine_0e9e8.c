#include "engine_0e9e8.h"

extern void Sub_0800EBDC(u16 map, const struct MapOffset *pos, struct MapOffset *out);
extern u8 Sub_08011D14(u16 map, u16 type, struct RoomObjectInfo *out);
extern const struct RoomItem *Sub_08011FF0(u16 map);
extern u16 Sub_08076264(struct Room *room, u16 map);

// 0x0800E9E8
s32 Sub_0800E9E8(struct Room *room, s32 entrance, struct MapOffset *outPos)
{
    struct RoomItem item0;
    struct RoomItem item1;
    struct RoomItem item2;
    struct MapRect rect;
    s32 pos = 0;
    struct MapOffset spawnPos;
    struct MapOffset camPos;
    u16 music;
    u16 destMap;

    Sub_08012194(Sub_08011FF0(room->id), entrance, &item2);
    if (gUnk_02034758.active == 1)
    {
        Sub_0800E9AC((struct GameState *)room, &rect);
        if (Sub_0801211C(Sub_08011FF0(room->id), &rect, &item0, &pos) == TRUE)
        {
            outPos->x = item0.x;
            outPos->y = item0.y;
            gSpawnInfo = gUnk_02034758.spawn;
            gUnk_02034758.active = 0;
            return gSpawnInfo.map;
        }
        return -1;
    }

    Sub_08012194(Sub_08011FF0(item2.destMap), item2.destId, &item1);
    spawnPos.x = item1.x;
    spawnPos.y = item1.y;
    Sub_0800EBDC(item2.destMap, &spawnPos, &camPos);

    music = Sub_08076264(room, item2.destMap);
    gSpawnInfo.map = item2.destMap;
    gSpawnInfo.entrance = item2.destId;
    gSpawnInfo.x = spawnPos.x;
    gSpawnInfo.y = spawnPos.y;
    gSpawnInfo.unk0 = camPos.x;
    gSpawnInfo.unk2 = camPos.y;
    gSpawnInfo.unkA = music;
    gSpawnInfo.unkC = 0;

    outPos->x = item2.x;
    outPos->y = item2.y;

    destMap = item2.destMap;
    if (item2.id == 0x46 || item2.id == 0x47)
    {
        gUnk_02034758.active = 1;
        gUnk_02034758.warpType = item2.id;
        gUnk_02034758.spawn = gSpawnInfo;
        gUnk_02034758.spawn.unkA = Sub_08076264(room, item2.destMap);

        Sub_08012194(Sub_08011FF0(5), 0, &item1);
        spawnPos.x = item1.x;
        spawnPos.y = item1.y;

        music = Sub_08076264(room, 5);
        gSpawnInfo.map = 5;
        gSpawnInfo.entrance = 0;
        gSpawnInfo.x = spawnPos.x;
        gSpawnInfo.y = spawnPos.y;
        gSpawnInfo.unk0 = 0;
        gSpawnInfo.unk2 = 0;
        gSpawnInfo.unkA = music;
        gSpawnInfo.unkC = 0;
        destMap = 5;
    }
    return destMap;
}

// 0x0800EB70
s32 Sub_0800EB70(u32 map, s32 entrance, struct MapOffset *out)
{
    struct RoomObjectInfo obj;
    struct RoomItem item;

    if (entrance != ENTRANCE_NONE)
    {
        Sub_08012194(Sub_08011FF0(map), entrance, &item);
        out->x = item.x;
        out->y = item.y;
        return entrance;
    }
    if (Sub_08011D14(map, 0x2C, &obj) == TRUE)
    {
        out->x = obj.x;
        out->y = obj.y;
        return ENTRANCE_NONE;
    }
    else
    {
        const struct RoomItem *items = Sub_08011FF0(map);

        out->x = items->x;
        out->y = items->y;
        return 0;
    }
}
