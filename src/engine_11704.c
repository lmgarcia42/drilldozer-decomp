#include "engine_11704.h"

extern void Sub_0800E17C(s16 x, s16 y);
extern s32 Sub_080177BC(struct Player *player);
extern s32 Sub_08017800(struct Player *player);
extern void Sub_080215A4(struct Player *player, u32 flags);
extern void Sub_080215B4(struct Player *player, u32 flags);
extern void Sub_08029E54(u16 song);

// 0x08011704
void Sub_08011704(struct Player *player, s16 *dx, s16 *dy)
{
    Sub_08011600(player, dx, dy);
    Sub_0800E17C(*dx, *dy);
}

// 0x08011720
struct Player *Sub_08011720(struct Room *room)
{
    return room->player;
}

// 0x08011724
void Sub_08011724(struct Room *room, struct Player *player)
{
    room->player = player;
}

// 0x08011728
void Sub_08011728(struct Room *room, s16 *outX, s16 *outY)
{
    struct Player *player = Sub_08011720(room);

    *outX = player->pos.x;
    *outY = player->pos.y;
}

// 0x0801174C
void Sub_0801174C(struct Room *room, s16 *outX, s16 *outY)
{
    struct Player *player = Sub_08011720(room);
    s16 yOffset = -16;

    if (Sub_08011964(player) == 4 || Sub_08011950(player) == 1)
        yOffset += 4;
    *outX = player->pos.x;
    *outY = player->pos.y + yOffset;
}

// 0x0801179C
void Sub_0801179C(struct Room *room, struct MapOffset *out)
{
    struct Player *player = Sub_08011720(room);

    Sprite_GetScreenPos(player->spriteB, &out->x, &out->y);
}

// 0x080117BC
void Sub_080117BC(struct Room *room, struct MapOffset *out)
{
    *out = Sub_08011720(room)->pos;
}

// 0x080117D4
struct SpriteObj *Sub_080117D4(struct Room *room)
{
    return Sub_08011720(room)->spriteB;
}

// 0x080117E8
struct SpriteObj *Sub_080117E8(struct Room *room)
{
    return Sub_08011720(room)->spriteA;
}

// 0x080117FC
void Sub_080117FC(struct Room *room, u32 events)
{
    Sub_08011720(room)->events |= events;
}

// 0x08011810
void Sub_08011810(struct Room *room, u32 events)
{
    Sub_08011720(room)->events &= ~events;
}

// 0x08011824
void Sub_08011824(struct Player *player, struct MapRect *out)
{
    *out = player->unk158;
}

// 0x08011834
void Sub_08011834(struct Player *player, struct MapOffset *out)
{
    *out = player->pos;
}

// 0x08011840
void Sub_08011840(struct Player *player, struct MapOffset *out)
{
    *out = player->unk144;
}

// 0x0801184C
void Sub_0801184C(struct Player *player, const struct MapOffset *pos)
{
    player->unk144 = *pos;
}

// 0x08011858
void Sub_08011858(struct Room *room, const struct MapOffset *pos)
{
    Sub_0801184C(Sub_08011720(room), pos);
}

// 0x0801186C
void Sub_0801186C(struct Player *player, s32 *outX, s32 *outY)
{
    *outX = player->pos.x;
    *outY = player->pos.y;
}

// 0x08011890
u32 Sub_08011890(struct Player *player)
{
    return player->unk018;
}

// 0x08011894
u32 Sub_08011894(struct Room *room)
{
    return Sub_08011890(Sub_08011720(room));
}

// 0x080118A4
u32 Sub_080118A4(struct Player *player)
{
    return player->unk040;
}

// 0x080118A8
u8 Sub_080118A8(struct Room *room)
{
    return Sub_080118A4(Sub_08011720(room));
}

// 0x080118BC
void Sub_080118BC(struct Room *room, u32 hide)
{
    struct Player *player = Sub_08011720(room);

    if (hide == 1)
    {
        Sub_080215A4(player, 1);
        player->spriteA->hidden = 1;
        player->spriteB->hidden = 1;
        player->spriteC->hidden = 1;
    }
    else
    {
        Sub_080215B4(player, 1);
    }
}

// 0x080118FC
u32 Sub_080118FC(struct Player *player)
{
    if (Sub_08011950(player) == 1)
    {
        if (player->unk054 == 2)
            return 4;
        if (player->unk054 == 3)
            return 5;
    }
    return player->unk054;
}

// 0x08011924
u32 Sub_08011924(struct Room *room)
{
    return Sub_080118FC(Sub_08011720(room));
}

// 0x08011934
u32 Sub_08011934(struct Player *player)
{
    u32 ret;

    if (Sub_08017800(player) == 3)
        ret = Sub_080118FC(player);
    else
        ret = 6;
    return ret;
}

// 0x08011950
u32 Sub_08011950(struct Player *player)
{
    return player->unk060;
}

// 0x08011954
u32 Sub_08011954(struct Room *room)
{
    return Sub_08011950(Sub_08011720(room));
}

// 0x08011964
u32 Sub_08011964(struct Player *player)
{
    return player->unk05C;
}

// 0x08011968
u32 Sub_08011968(struct Room *room)
{
    return Sub_08011964(Sub_08011720(room));
}

// 0x08011978
u32 Sub_08011978(struct Player *player, u32 events)
{
    return player->events & events;
}

// 0x08011980
void Sub_08011980(struct Player *player, u32 val)
{
    player->unk05C = val;
}

// 0x08011984
void Sub_08011984(struct Player *player, u32 val)
{
    player->unk060 = val;
}

// 0x08011988
void Sub_08011988(struct Player *player, u32 val5C, u32 val60)
{
    player->unk05C = val5C;
    player->unk060 = val60;
}

// 0x08011990
void Sub_08011990(struct Player *player, u32 val4C, u32 val50)
{
    player->unk04C = val4C;
    player->unk050 = val50;
}

// 0x08011998
void Sub_08011998(struct Player *player, u32 val)
{
    player->unk04C = val;
}

// 0x0801199C
void Sub_0801199C(struct Room *room, u32 val)
{
    Sub_08011998(Sub_08011720(room), val);
}

// 0x080119B0
void Sub_080119B0(struct Player *player, u32 val)
{
    player->unk050 = val;
}

// 0x080119B4
void Sub_080119B4(struct Room *room, u32 val)
{
    Sub_080119B0(Sub_08011720(room), val);
}

// 0x080119C8
u32 Sub_080119C8(struct Player *player)
{
    return player->unk04C;
}

// 0x080119CC
u32 Sub_080119CC(struct Player *player)
{
    return player->unk050;
}

// 0x080119D0
void Sub_080119D0(struct Player *player, u32 val)
{
    player->unk054 = val;
}

// 0x080119D4
u32 Sub_080119D4(struct Player *player)
{
    return player->unk054;
}

// 0x080119D8
u32 Sub_080119D8(struct Player *player)
{
    u32 dir = Sub_080119D4(player);

    if (dir == 4)
        return 2;
    if (dir == 5)
        return 3;
    return dir;
}

// 0x080119F0
u32 Sub_080119F0(struct Player *player, u32 mask)
{
    return player->keysPressed & mask;
}

// 0x080119F8
u16 Sub_080119F8(struct Room *room)
{
    return Sub_08011720(room)->keysPressed;
}

// 0x08011A04
u32 Sub_08011A04(struct Player *player, u32 mask)
{
    return player->keysHeld & mask;
}

// 0x08011A0C
u16 Sub_08011A0C(struct Room *room)
{
    return Sub_08011720(room)->keysHeld;
}

// 0x08011A18
u32 Sub_08011A18(struct Player *player)
{
    return player->cameraMode;
}

// 0x08011A1C
void Sub_08011A1C(struct Player *player, u32 mode)
{
    player->cameraMode = mode;
}

// 0x08011A20
void Sub_08011A20(struct Room *room, u32 mode)
{
    Sub_08011A1C(Sub_08011720(room), mode);
}

// 0x08011A34
void Sub_08011A34(struct Player *player, u32 flags)
{
    player->flags = flags;
}

// 0x08011A38
void Sub_08011A38(struct Player *player, u32 flags)
{
    player->flags |= flags;
}

// 0x08011A40
void Sub_08011A40(struct Player *player, u32 flags)
{
    player->flags &= ~flags;
}

// 0x08011A48
u32 Sub_08011A48(struct Player *player, u32 flags)
{
    return player->flags & flags;
}

// 0x08011A50
u32 Sub_08011A50(struct Room *room, u32 flags)
{
    return Sub_08011A48(Sub_08011720(room), flags);
}

// 0x08011A64
void Sub_08011A64(struct Player *player, u32 flags)
{
    player->unk078 |= flags;
}

// 0x08011A6C
void Sub_08011A6C(struct Player *player, u32 flags)
{
    player->unk078 &= ~flags;
}

// 0x08011A74
void Sub_08011A74(struct Player *player, u32 flags)
{
    player->unk078 = flags;
}

// 0x08011A78
u32 Sub_08011A78(struct Player *player)
{
    return player->unk078;
}

// 0x08011A7C
u32 Sub_08011A7C(struct Player *player, u32 flags)
{
    return player->unk078 & flags;
}

// 0x08011A84
void Sub_08011A84(struct Room *room, const struct MapRect *rect)
{
    if (rect != NULL)
        Sub_08011720(room)->unk028 = *rect;
}

// 0x08011AA0
void Sub_08011AA0(struct Player *player, struct MapOffset *out)
{
    out->x = (player->unk028.left + player->unk028.right) >> 1;
    out->y = (player->unk028.top + player->unk028.bottom) >> 1;
}

// 0x08011AC4
u8 Sub_08011AC4(struct Player *player)
{
    return player->room->unk11;
}

// 0x08011ACC
void Sub_08011ACC(struct Player *player)
{
    s32 gear = Sub_080177BC(player);

    if (gear != 3 && Sub_08011978(player, 0xE4))
    {
        if (player->unk024 == 0)
            Sub_08011B40(player);
        player->unk024++;
        switch (gear)
        {
        case 0:
            gear = 8;
            break;
        case 1:
            gear = 6;
            break;
        case 2:
            gear = 4;
            break;
        }
        if (player->unk024 >= gear)
            player->unk024 = 0;
    }
    else
    {
        player->unk024 = 0;
    }
}

// 0x08011B28
void Sub_08011B28(void)
{
    Sub_08029E54(0x3A);
}

// 0x08011B34
void Sub_08011B34(struct Player *player)
{
    Sub_08011B78(player, 0xCA);
}

// 0x08011B40
void Sub_08011B40(struct Player *player)
{
    Sub_08011B78(player, 0x11F);
}

// 0x08011B50
void Sub_08011B50(struct Player *player)
{
    Sub_08011B78(player, 0x75);
}

// 0x08011B5C
void Sub_08011B5C(struct Player *player, u32 muted)
{
    player->muted = muted;
}

// 0x08011B60
void Sub_08011B60(struct Room *room, u32 muted)
{
    Sub_08011B5C(Sub_08011720(room), muted);
}

// 0x08011B74
u32 Sub_08011B74(struct Player *player)
{
    return player->muted;
}

// 0x08011B78
void Sub_08011B78(struct Player *player, u32 song)
{
    if (Sub_08011B74(player) == 0)
        Sub_08029E54(song);
}

// 0x08011B94
void Sub_08011B94(struct Room *room, u32 song)
{
    Sub_08011B78(Sub_08011720(room), song);
}
