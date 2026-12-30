#include "engine_560b0.h"

extern void *memset(void *dest, s32 value, u32 size);
extern void *memcpy(void *dest, const void *src, u32 size);

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern bool32 Sub_0800B234(struct Room *room, u32 flag);
extern bool32 Sub_0800D408(struct Room *room, const struct MapRect *rect);
extern bool32 Sub_08010338(struct Room *room, const struct ProbeLine *line, struct MapRect *out);
extern bool32 Sub_08010344(struct Room *room, const struct ProbeLine *line);
extern struct Player *Sub_08011720(struct Room *room);
extern void Sub_08011834(struct Player *player, struct MapOffset *out);
extern u32 Sub_08011890(struct Player *player);
extern u32 Sub_080118A4(struct Player *player);
extern u32 Sub_080118FC(struct Player *player);
extern u32 Sub_08011964(struct Player *player);
extern u32 Sub_08011978(struct Player *player, u32 events);
extern void Sub_08011980(struct Player *player, u32 val);
extern void Sub_08011988(struct Player *player, u32 val5C, u32 val60);
extern void Sub_08011998(struct Player *player, u32 val);
extern u32 Sub_080119C8(struct Player *player);
extern void Sub_080119D0(struct Player *player, u32 val);
extern u32 Sub_080119D4(struct Player *player);
extern u32 Sub_080119D8(struct Player *player);
extern u16 Sub_080119F0(struct Player *player, u16 keys);
extern void Sub_08011A38(struct Player *player, u32 flags);
extern void Sub_08011A40(struct Player *player, u32 flags);
extern u32 Sub_08011A48(struct Player *player, u32 flags);
extern void Sub_08011A64(struct Player *player, u32 flags);
extern void Sub_08011A6C(struct Player *player, u32 flags);
extern u32 Sub_08011AC4(struct Player *player);
extern s32 Sub_0801758C(struct Player *player);
extern void Sub_08017734(struct Player *player);
extern s32 Sub_080177BC(struct Player *player);
extern s32 Sub_08017800(struct Player *player);
extern void Sub_08017884(struct Player *player, s32 mode);
extern void Sub_08020840(struct Player *player, void (*func)(struct Player *));
extern u8 Sub_080213C8(struct Player *player);
extern void Sub_080213F4(struct Player *player, s32 anim);
extern void Sub_08029E54(s32 sfx);
extern void Sub_0802A0B0(s32 sfx);
extern bool32 Sub_0802E4B8(struct Player *player, const PlayerStepFunc *steps);
extern void Sub_0802E664(struct Player *player, struct ProbeLine *out);
extern void Sub_0802E900(s32 index, const struct MapOffset *pos, struct MapRect *out);
extern bool32 Sub_0802EC54(struct Player *player, struct FixedVec *out);
extern bool32 Sub_0802F398(struct Player *player);
extern u32 Sub_0802F938(struct Player *player, struct FixedVec *delta);
extern u32 Sub_0802F9E4(struct Player *player, struct FixedVec *delta, const struct FixedVec *pos);
extern u32 Sub_0802FAB4(struct Player *player);
extern void Sub_0802FD6C(struct Player *player);
extern void Sub_0802FF2C(struct Player *player, s32 state, s32 step);
extern void Sub_08030114(struct Player *player, const struct MapOffset *pos);
extern void Sub_08030154(struct Player *player);
extern void Sub_08030274(struct Player *player, const struct FixedVec *delta);
extern u32 Sub_08030410(s32 index);
extern struct PlatformRider *Sub_080305B8(struct Player *player);
extern struct PlatformRider *Sub_080305C0(struct Room *room);
extern void Sub_08030610(struct Player *player, s32 x, s32 y);
extern void Sub_08075BC4(struct Player *player);
extern void Sub_0807EB3C(struct Player *player);
extern bool32 Sub_080EB308(struct Room *room, s32 dir, const struct MapRect *rect, struct MapRect *out);

// ---------------------------------------------------------------- Drill attachment

// 0x080560B0
void Sub_080560B0(struct PlatformRider *attach, struct Room *room, void *owner)
{
    memset(attach, 0, sizeof(struct PlatformRider));
    attach->room = room;
    attach->owner = owner;
}

// 0x080560CC
struct Room *Sub_080560CC(struct PlatformRider *attach)
{
    return attach->room;
}

// 0x080560D0
void *Sub_080560D0(struct PlatformRider *attach)
{
    return attach->owner;
}

// 0x080560D4
s32 Sub_080560D4(struct PlatformRider *attach)
{
    return attach->mode;
}

// 0x080560D8
struct Enemy *Sub_080560D8(struct PlatformRider *attach)
{
    return attach->enemy;
}

// 0x080560DC
const struct MapRect *Sub_080560DC(struct PlatformRider *attach)
{
    return attach->rect;
}

// 0x080560E0
void Sub_080560E0(struct PlatformRider *attach, struct MapRect *out)
{
    *out = *attach->rect;
}

// 0x080560EC
void Sub_080560EC(struct PlatformRider *attach, struct Enemy *enemy, s32 mode)
{
    attach->mode = mode;
    attach->enemy = enemy;
}

// 0x080560F4
void Sub_080560F4(struct PlatformRider *attach, s32 (*func)(struct PlatformRider *))
{
    attach->unk14 = func;
}

// 0x080560F8
s32 Sub_080560F8(struct PlatformRider *attach, s32 arg1)
{
    if (attach->unk14 == NULL)
        return 2;
    return ((s32 (*)(struct PlatformRider *, s32))attach->unk14)(attach, arg1);
}

// 0x0805610C
void Sub_0805610C(struct PlatformRider *attach, s32 (*func)(struct PlatformRider *, struct Enemy *))
{
    attach->canAttach = func;
}

// 0x08056110
s32 Sub_08056110(struct PlatformRider *attach, struct Enemy *enemy)
{
    if (attach->canAttach != NULL && attach->mode != 4)
        return attach->canAttach(attach, enemy);
    return 0;
}

// 0x08056130
void Sub_08056130(struct PlatformRider *attach, void (*func)(struct PlatformRider *))
{
    attach->unk1C = func;
}

// 0x08056134
s32 Sub_08056134(struct PlatformRider *attach, s32 arg1, s32 arg2, s32 arg3)
{
    if (attach->unk1C == NULL)
        return 0;
    ((void (*)(struct PlatformRider *, s32, s32, s32))attach->unk1C)(attach, arg1, arg2, arg3);
    return 1;
}

// 0x0805614C
void Sub_0805614C(struct PlatformRider *attach, void (*func)(struct PlatformRider *, struct Enemy *, s32, const struct MapRect *))
{
    attach->onSet = func;
}

// 0x08056150
void Sub_08056150(struct PlatformRider *attach, struct Enemy *enemy, s32 mode, const struct MapRect *rect)
{
    if (mode == 5)
    {
        if (attach->mode != 4)
            return;
        attach->mode = 0;
        attach->enemy = enemy;
        attach->rect = rect;
        return;
    }
    if (attach->mode == 4)
        return;
    if (mode != 4 && attach->onSet != NULL)
    {
        attach->rect = rect;
        attach->onSet(attach, enemy, mode, rect);
        return;
    }
    attach->mode = mode;
    attach->enemy = enemy;
    attach->rect = rect;
}

// 0x0805618C
void Sub_0805618C(struct PlatformRider *attach, s32 (*func)(struct PlatformRider *))
{
    attach->getTurnState = func;
}

// 0x08056190
s32 Sub_08056190(struct PlatformRider *attach)
{
    if (attach->getTurnState == NULL)
        return 0;
    return attach->getTurnState(attach);
}

// 0x080561A4
bool32 Sub_080561A4(struct Enemy *enemy)
{
    struct PlatformRider *attach = Sub_080305C0(enemy->room);

    if (Sub_080560D8(attach) == enemy)
    {
        Sub_08056150(attach, NULL, 0, NULL);
        return TRUE;
    }
    return FALSE;
}

// 0x080561D0
bool32 Sub_080561D0(struct Room *room)
{
    struct PlatformRider *attach = Sub_080305C0(room);

    if (attach != NULL && Sub_080560D8(attach) != NULL)
    {
        Sub_08056150(attach, NULL, 0, NULL);
        return TRUE;
    }
    return FALSE;
}

// 0x080561FC
struct PlatformRider *Sub_080561FC(struct Enemy *enemy)
{
    struct PlatformRider *attach = Sub_080305C0(enemy->room);

    if (Sub_080560D8(attach) == enemy)
        return attach;
    return NULL;
}

// 0x0805621C
s32 Sub_0805621C(struct Enemy *enemy, s32 mode)
{
    struct PlatformRider *attach = Sub_080561FC(enemy);

    if (attach == NULL)
        return 0;
    if (attach->mode == mode)
    {
        Sub_08056150(attach, NULL, 0, NULL);
        return 1;
    }
    return 2;
}

// 0x0805624C
s32 Sub_0805624C(struct Enemy *enemy, s32 mode, const struct MapRect *rect)
{
    struct PlatformRider *attach = Sub_080305C0(enemy->room);

    if (Sub_080560D8(attach) == enemy)
    {
        if (attach->mode == mode)
            return 2;
    }
    else if (Sub_08056110(attach, enemy) != 1)
    {
        return 0;
    }
    Sub_08056150(attach, enemy, mode, rect);
    return 1;
}

// 0x08056294
s32 Sub_08056294(struct Enemy *enemy, const struct MapRect *rect)
{
    return Sub_0805624C(enemy, enemy->class->attachInfo->mode, rect);
}

// 0x080562A8
s32 Sub_080562A8(struct Enemy *enemy)
{
    struct PlatformRider *attach = Sub_080305C0(enemy->room);

    if (Sub_080560D8(attach) == enemy)
        return 2;
    if (Sub_08056110(attach, enemy) == 1)
        return 1;
    return 0;
}

// ---------------------------------------------------------------- Wall-drilling state

// 0x080562D8
u8 Sub_080562D8(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_08304A68);
}

// 0x080562EC
void Sub_080562EC(struct Player *player)
{
    Sub_08020840(player, NULL);
    Sub_08030610(player, 0, 0);
    Sub_08011A6C(player, 9);
    Sub_08056150(Sub_080305B8(player), NULL, 5, NULL);
}

// 0x08056320
s32 Sub_08056320(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08030154(player);
    Sub_08020840(player, Sub_080569B4);
    player->unk074 = 0;
    player->speed.x.fixed = 0;
    player->speed.y.fixed = 0;
    player->unk100 = 1;
    Sub_08056594(player);
    Sub_08011A64(player, 9);
    Sub_08056150(Sub_080305B8(player), NULL, 4, NULL);
    player->step = 1;
    return 1;
}

// 0x08056380
s32 Sub_08056380(struct Player *player)
{
    s32 drillState;
    s32 res;

    if (Sub_08011890(player) == 1)
    {
        if (Sub_08011AC4(player) == 1)
            Sub_0802FF2C(player, 0x16, 0);
        else
            Sub_0802FF2C(player, 6, 0);
        return 2;
    }

    drillState = Sub_08017800(player);
    if (drillState == 4)
    {
        player->gear = Sub_080177BC(player);
        Sub_08017884(player, 4);
        if (Sub_08011AC4(player) == 1)
            Sub_0802FF2C(player, 0x18, 0);
        else if (Sub_080119D8(player) <= 1)
            Sub_0802FF2C(player, 7, 0);
        else
            Sub_0802FF2C(player, 0x1B, 0);
        return 2;
    }
    if (drillState != 3)
    {
        if (Sub_08011AC4(player) == 1)
            Sub_08075BC4(player);
        else
            Sub_0802FF2C(player, 2, 0);
        return 2;
    }

    res = Sub_08056520(player);
    if (res == 0)
    {
        if (Sub_08011AC4(player) == 1)
            Sub_08075BC4(player);
        else
            Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    if (res == 2)
    {
        if (Sub_08011AC4(player) == 1)
            Sub_0802FF2C(player, 0x17, 0);
        else
            Sub_0802FF2C(player, 0x14, 0);
        return 2;
    }

    if (Sub_08011964(player) == 0 && Sub_0802F398(player) == 0)
        Sub_08011980(player, 1);
    player->step = 2;
    return 1;
}

// 0x08056468
s32 Sub_08056468(struct Player *player)
{
    struct ProbeLine line;
    s32 dir;
    s32 dist = 0;

    player->speed.x.fixed = 0;
    player->speed.y.fixed = 0;
    Sub_0802E664(player, &line);
    dir = Sub_080119D8(player);
    Sub_080565F0(player, dir, &line);
    dist = Sub_080566C0(player, dir, &line);
    Sub_0805672C(player, dir, dist);
    Sub_0802FAB4(player);
    player->speed.x.fixed = 0;
    player->speed.y.fixed = 0;
    Sub_080213F4(player, Sub_080567CC(player));
    player->step = 1;
    return 0;
}

// 0x080564E8
bool32 Sub_080564E8(struct Player *player, const struct ProbeLine *line, struct MapRect *out)
{
    if (Sub_08011978(player, 0x40) != 0)
        return FALSE;
    if (Sub_08010338(player->room, line, out) == 0)
        return FALSE;
    if (Sub_08010344(player->room, line) == 1)
        return FALSE;
    return TRUE;
}

// 0x08056520
s32 Sub_08056520(struct Player *player)
{
    struct ProbeLine line;
    struct MapRect rect;

    Sub_0802E664(player, &line);
    if (Sub_080564E8(player, &line, &rect) == 0)
    {
        if (Sub_08011978(player, 2) != 0 && player->dirX == (s32)Sub_080119D8(player))
            return 2;
        return 0;
    }
    return 1;
}

// 0x08056564
bool32 Sub_08056564(struct Player *player)
{
    struct ProbeLine line;

    if (Sub_08017800(player) != 3)
        return FALSE;
    Sub_0802E664(player, &line);
    return Sub_080564E8(player, &line, &player->blockRect);
}

// 0x08056594
void Sub_08056594(struct Player *player)
{
    player->innerRect = player->blockRect;
    switch ((s32)Sub_080119D8(player))
    {
    case 0:
    case 1:
        player->innerRect.left += 8;
        player->innerRect.right -= 8;
        break;
    case 2:
    case 3:
    default:
        player->innerRect.top += 19;
        player->innerRect.bottom -= 13;
        break;
    }
}

// 0x080565F0
void Sub_080565F0(struct Player *player, s32 dir, const struct ProbeLine *line)
{
    s32 to;
    s32 from;

    switch (dir)
    {
    case 0:
    case 1:
        if (player->innerRect.left > line->x0)
        {
            to = player->innerRect.left;
            from = line->x0;
            player->speed.x.part.pixel += Sub_080566A4(to - from);
        }
        else if (player->innerRect.right < line->x0)
        {
            to = line->x0;
            from = player->innerRect.right;
            player->speed.x.part.pixel -= Sub_080566A4(to - from);
        }
        break;
    case 2:
    case 3:
        if (player->innerRect.top > line->y0)
        {
            to = player->innerRect.top;
            from = line->y0;
            player->speed.y.part.pixel += Sub_080566A4(to - from);
        }
        else if (player->innerRect.bottom < line->y0)
        {
            to = line->y0;
            from = player->innerRect.bottom;
            player->speed.y.part.pixel -= Sub_080566A4(to - from);
        }
        break;
    }
}

// 0x080566A4
s32 Sub_080566A4(s32 dist)
{
    if (dist < 0)
        dist = -dist;
    if (dist > 4)
        return 4;
    if (dist == 0)
        return 1;
    return dist;
}

// 0x080566C0
s32 Sub_080566C0(struct Player *player, s32 dir, const struct ProbeLine *line)
{
    s32 dist = 0;

    switch (dir)
    {
    case 0:
        dist = player->blockRect.bottom - line->y0;
        break;
    case 1:
        dist = line->y1 - player->blockRect.top;
        break;
    case 2:
        dist = player->blockRect.right - line->x0;
        break;
    case 3:
        dist = line->x1 - player->blockRect.left + 1;
        break;
    }
    return dist;
}

// 0x0805672C
void Sub_0805672C(struct Player *player, s32 dir, s32 dist)
{
    if (dist < 14)
    {
        switch (dir)
        {
        case 0:
            player->speed.y.part.pixel--;
            break;
        case 1:
            player->speed.y.part.pixel++;
            break;
        case 2:
            player->speed.x.part.pixel--;
            break;
        case 3:
            player->speed.x.part.pixel++;
            break;
        }
    }
    else if (dist > 14)
    {
        dist -= 14;
        if (dist > 4)
            dist = 4;
        switch (dir)
        {
        case 0:
            player->speed.y.part.pixel += dist;
            break;
        case 1:
            player->speed.y.part.pixel -= dist;
            break;
        case 2:
            player->speed.x.part.pixel += dist;
            break;
        case 3:
            player->speed.x.part.pixel -= dist;
            break;
        }
    }
}

// 0x080567CC
s32 Sub_080567CC(struct Player *player)
{
    s32 facing = Sub_080119C8(player);

    if (Sub_08011AC4(player) == 1)
    {
        switch ((s32)Sub_080119D8(player))
        {
        case 0:
            if (facing == 2)
                return 0x59;
            return 0x58;
        case 1:
            if (facing == 2)
                return 0x5A;
            return 0x5B;
        case 2:
            return 0x5C;
        case 3:
            return 0x5D;
        }
        return 0;
    }

    switch (Sub_080118FC(player))
    {
    case 0:
        if (facing == 2)
            return 0x12;
        return 0x13;
    case 1:
        if (facing == 2)
            return 0x14;
        return 0x15;
    case 2:
        if (Sub_08011964(player) == 1)
            return 0x3E;
        return 0x16;
    case 3:
        if (Sub_08011964(player) == 1)
            return 0x3F;
        return 0x17;
    case 4:
        return 0x1E;
    case 5:
        return 0x1F;
    }
    return 0;
}

// 0x0805689C
void Sub_0805689C(struct Room *room, struct MapRect *out)
{
    struct Player *player = Sub_08011720(room);
    u32 state = Sub_080118A4(player);

    if (state == 0x10)
    {
        *out = player->innerRect;
    }
    else if (state == 0x12)
    {
        Sub_080560E0(Sub_080305B8(player), out);
    }
}

// 0x080568D4
void Sub_080568D4(struct Player *player, s32 dir, s32 *step)
{
    s32 gear;
    s32 offset;

    *step &= 7;
    gear = Sub_080177BC(player);
    if (gear == 3)
        gear = 0;

    switch (dir)
    {
    case 2:
    case 3:
        offset = gUnk_08304AD4[gear][*step];
        player->sprites[0]->y += offset;
        player->sprites[0]->offsetY += offset;
        player->sprites[1]->y += offset;
        player->sprites[1]->offsetY += offset;
        player->sprites[2]->y += offset;
        player->sprites[2]->offsetY += offset;
        break;
    case 0:
    case 1:
        offset = gUnk_08304A74[gear][*step];
        player->sprites[0]->x += offset;
        player->sprites[0]->offsetX += offset;
        player->sprites[1]->x += offset;
        player->sprites[1]->offsetX += offset;
        player->sprites[2]->x += offset;
        player->sprites[2]->offsetX += offset;
        break;
    }
    (*step)++;
}

// 0x080569B4
void Sub_080569B4(struct Player *player)
{
    s32 step;

    if (Sub_0800B234(player->room, 1) == 0)
    {
        s32 dir = Sub_080119D8(player);
        step = player->timer;
        Sub_080568D4(player, dir, &step);
        player->timer = step;
    }
}

// ---------------------------------------------------------------- Spring-launch drilling state

// 0x080569EC
u8 Sub_080569EC(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_08304B48);
}

// 0x08056A00
void Sub_08056A00(struct Player *player)
{
    Sub_08011A6C(player, 1);
}

// 0x08056A0C
s32 Sub_08056A0C(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08011988(player, 1, 1);
    Sub_08011A64(player, 1);
    player->unk074 = 0;
    player->speed.x.fixed = 0;
    player->speed.y.fixed = 0;
    player->turnState = 0x200;
    if (Sub_0801758C(player) == 0)
        player->turnState = 0x100;
    player->step = 1;
    return 1;
}

// 0x08056A5C
s32 Sub_08056A5C(struct Player *player)
{
    s32 drillState = Sub_08017800(player);

    if (drillState == 3 && (u16)Sub_080119F0(player, (u16)player->turnState) != 0 && Sub_08056E44(player) == 1)
    {
        player->chargeGear = Sub_080177BC(player);
        player->step = 3;
        return 1;
    }
    if (drillState == 4)
    {
        if (Sub_08056E44(player) == 1)
        {
            player->chargeGear = Sub_080177BC(player);
            player->step = 3;
            return 1;
        }
        Sub_08017884(player, 5);
    }
    else if (drillState != 3)
    {
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    player->step = 2;
    return 1;
}

// 0x08056AE4
s32 Sub_08056AE4(struct Player *player)
{
    struct MapOffset pos;
    struct MapRect rect;
    struct FixedVec delta;
    s32 dir;
    s16 curY;
    s16 targetY;
    s16 curX;
    s16 targetX;

    dir = Sub_080119D4(player);
    Sub_08011834(player, &pos);
    Sub_0802E900(dir, &pos, &rect);
    dir = Sub_080119D8(player);
    delta.x.fixed = 0;
    delta.y.fixed = 0;

    curY = rect.bottom;
    targetY = player->springRect.top + 6;
    if (curY > targetY)
    {
        delta.y.part.pixel = -4;
        if (curY + delta.y.part.pixel < targetY)
            delta.y.part.pixel = targetY - curY;
    }
    else if (curY < targetY)
    {
        delta.y.part.pixel = 4;
        if (curY + delta.y.part.pixel > targetY)
            delta.y.part.pixel = targetY - curY;
    }

    {
        u16 left = rect.left;
        u16 right = rect.right;
        const s16 *springLeft = &player->springRect.left;
        /* FAKEMATCH: the edge of the spring is loaded into r2 without these two registers */
        register const s16 *springRight asm("r1") = &player->springRect.right;
        register u16 edge asm("r1");

        if (dir == 2)
        {
            curX = left + 8;
            edge = *springRight;
            targetX = edge;
        }
        else
        {
            curX = right - 8;
            edge = *springLeft;
            targetX = edge;
        }
    }
    if (curX > targetX)
    {
        delta.x.part.pixel = -4;
        if (curX + delta.x.part.pixel < targetX)
            delta.x.part.pixel = targetX - curX;
    }
    else if (curX < targetX)
    {
        delta.x.part.pixel = 4;
        if (curX + delta.x.part.pixel > targetX)
            delta.x.part.pixel = targetX - curX;
    }

    Sub_0802F938(player, &delta);
    Sub_08030274(player, &delta);
    Sub_08056E88(player);
    Sub_08056DF4(player);
    player->step = 1;
    return 0;
}

// 0x08056C00
s32 Sub_08056C00(struct Player *player)
{
    Sub_08011988(player, 1, 0);
    player->speed.y.part.pixel = -1;
    player->springGear = Sub_080177BC(player);
    Sub_08017734(player);
    Sub_0802A0B0(0x11B);
    Sub_08029E54(0x8A);
    player->step = 4;
    return 1;
}

// 0x08056C4C
s32 Sub_08056C4C(struct Player *player)
{
    s16 maxSpeed[3] = {-8, -8, -8};
    s32 limit;

    Sub_08017734(player);
    player->speed.y.fixed -= 0x40000;
    limit = maxSpeed[player->springGear];
    if (player->speed.y.part.pixel < limit)
    {
        player->speed.y.part.pixel = limit;
        limit = 0;
    }
    Sub_08056EC0(player);
    if (Sub_0802FAB4(player) & 2)
    {
        player->speed.y.part.pixel = -player->speed.y.part.pixel;
        Sub_0802FF2C(player, 2, 0);
    }
    else
    {
        if (limit == 0)
            player->step = 5;
        Sub_08056E58(player);
    }
    return 0;
}

// 0x08056CD8
s32 Sub_08056CD8(struct Player *player)
{
    s32 maxDist[3] = {93, 143, 193};
    s32 res;

    Sub_08017734(player);
    Sub_08056EC0(player);
    res = Sub_0802FAB4(player);
    if (res & 2)
    {
        player->speed.y.part.pixel = -player->speed.y.part.pixel;
        Sub_0802FF2C(player, 2, 0);
    }
    else
    {
        res = Sub_08056E58(player);
        if (res >= maxDist[player->springGear])
            Sub_0802FF2C(player, 2, 0);
    }
    return 0;
}

// 0x08056D50
bool32 Sub_08056D50(struct Player *player)
{
    struct MapOffset pos;
    struct MapRect rect;
    struct MapRect out;
    u32 dir;

    dir = Sub_080119D4(player);
    if (dir <= 1)
        return FALSE;
    Sub_08011834(player, &pos);
    Sub_0802E900(dir, &pos, &rect);
    dir = Sub_080119D8(player);
    if (Sub_080EB308(player->room, dir, &rect, &out) == 0)
        return FALSE;
    player->springRect = out;
    if (dir == 2)
    {
        if (rect.right <= out.right)
            return TRUE;
        rect.top = out.top + 1;
        rect.bottom = out.bottom - 1;
        rect.left = out.right;
    }
    else
    {
        if (rect.left >= out.left)
            return TRUE;
        rect.top = out.top + 1;
        rect.bottom = out.bottom - 1;
        rect.right = out.left;
    }
    if (Sub_0800D408(player->room, &rect) == 1)
        return FALSE;
    return TRUE;
}

// 0x08056DF4
void Sub_08056DF4(struct Player *player)
{
    s32 limit;

    if (++player->timer > 4)
        player->timer = 4;
    player->turnDir++;
    limit = gUnk_08304B60[Sub_080177BC(player)];
    if (player->turnDir >= limit)
    {
        player->turnDir = 0;
        Sub_08029E54(0x137);
    }
}

// 0x08056E44
bool32 Sub_08056E44(struct Player *player)
{
    if (player->timer > 3)
        return TRUE;
    return FALSE;
}

// 0x08056E58
s32 Sub_08056E58(struct Player *player)
{
    s16 dy = player->speed.y.part.pixel;

    if (dy > 0)
        dy = -dy;
    player->unk100 -= dy;
    return player->unk100;
}

// 0x08056E88
void Sub_08056E88(struct Player *player)
{
    s32 anim = Sub_080119D8(player);

    if (Sub_08056E44(player) == 1)
    {
        if (anim == 2)
            anim = 0x36;
        else
            anim = 0x37;
    }
    else
    {
        if (anim == 2)
            anim = 0x3E;
        else
            anim = 0x3F;
    }
    Sub_080213F4(player, anim);
}

// 0x08056EC0
void Sub_08056EC0(struct Player *player)
{
    s32 anim = Sub_080119D8(player);

    if (anim == 2)
        anim = player->springGear + 0x38;
    else
        anim = player->springGear + 0x3B;
    Sub_080213F4(player, anim);
}

// ---------------------------------------------------------------- Mechanism-drilling state

// 0x08056EF4
u8 Sub_08056EF4(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_08304B6C);
}

// 0x08056F08
void Sub_08056F08(struct Player *player)
{
    struct PlatformRider *attach;

    Sub_08020840(player, NULL);
    Sub_08030610(player, 0, 0);
    attach = Sub_080305B8(player);
    Sub_08056150(attach, NULL, 0, NULL);
    Sub_0805618C(attach, NULL);
    Sub_08011A40(player, 8);
    Sub_08011A6C(player, 0x1D);
}

// 0x08056F4C
s32 Sub_08056F4C(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08030154(player);
    Sub_08011988(player, 1, 0);
    Sub_08020840(player, Sub_080569B4);
    Sub_08011A64(player, 0xD);
    Sub_0805618C(Sub_080305B8(player), Sub_0805735C);
    player->unk074 = 0;
    player->speed.x.fixed = 0;
    player->speed.y.fixed = 0;
    player->unk100 = 1;
    player->step = 1;
    return 1;
}

// 0x08056FAC
s32 Sub_08056FAC(struct Player *player)
{
    struct PlatformRider *attach = Sub_080305B8(player);
    s32 drillState;

    if (Sub_080560D8(attach) == NULL)
    {
        if (Sub_08011A48(player, 4) == 0)
            Sub_0802FF2C(player, 2, 0);
        else
            Sub_08075BC4(player);
        return 0;
    }

    drillState = Sub_08017800(player);
    if (drillState == 4)
    {
        if (Sub_08011A48(player, 4) == 0)
        {
            player->gear = Sub_080177BC(player);
            Sub_08017884(player, 4);
            if (Sub_080119D8(player) <= 1)
                Sub_0802FF2C(player, 7, 0);
            else
                Sub_0802FF2C(player, 0x1B, 0);
        }
        else
        {
            Sub_0802FF2C(player, 0x18, 0);
        }
        return 2;
    }
    if (drillState != 3)
    {
        if (Sub_08011A48(player, 4) == 0)
            Sub_0802FF2C(player, 2, 0);
        else
            Sub_08075BC4(player);
        return 2;
    }

    player->step = 2;
    if (Sub_080560D4(attach) == 3)
    {
        s32 key = Sub_080119D4(player);

        if (key == 2)
            key = 0x20;
        else if (key == 3)
            key = 0x10;
        else
            return 1;
        if (Sub_080119F0(player, key) != 0)
            player->step = 3;
    }
    return 1;
}

// 0x0805708C
s32 Sub_0805708C(struct Player *player)
{
    struct ProbeLine line;
    struct MapRect rect;
    s32 dir;
    s32 dist;

    Sub_0802EC54(player, &player->speed);
    Sub_0802E664(player, &line);
    line.x0 += player->speed.x.part.pixel;
    line.x1 += player->speed.x.part.pixel;
    line.y0 += player->speed.y.part.pixel;
    line.y1 += player->speed.y.part.pixel;
    Sub_080560E0(Sub_080305B8(player), &rect);
    dir = Sub_080119D8(player);
    Sub_080574C4(dir, &rect);
    dist = Sub_08057534(dir, &line, &rect);
    Sub_0805762C(player, dir, dist, &rect);
    Sub_08057580(player, dir, &line, &rect);
    Sub_0802FAB4(player);
    player->speed.x.fixed = 0;
    player->speed.y.fixed = 0;
    Sub_080213F4(player, Sub_080567CC(player));
    player->step = 1;
    return 0;
}

// 0x08057158
s32 Sub_08057158(struct Player *player)
{
    s32 anim;

    Sub_08011A38(player, 8);
    Sub_08011A6C(player, 0x10);
    anim = Sub_080119D4(player);
    if (anim == 2)
    {
        anim = 0x7D;
        player->turnState = 2;
        player->turnDir = 2;
    }
    else
    {
        anim = 0x7E;
        player->turnState = 1;
        player->turnDir = 3;
    }
    Sub_080213F4(player, anim);
    Sub_080576FC(player, player->turnState);
    Sub_08029E54(0xC1);
    player->step = 4;
    return 1;
}

// 0x080571CC
s32 Sub_080571CC(struct Player *player)
{
    u8 res = Sub_08057374(player);

    if (res != 0)
    {
        Sub_08011A40(player, 8);
        return res;
    }
    res = Sub_080213C8(player);
    if (res == 1)
    {
        Sub_080213F4(player, 0x7F);
        player->turnState = 3;
        player->step = 5;
    }
    Sub_08057794(player, player->turnState, player->turnDir);
    return 0;
}

// 0x08057228
s32 Sub_08057228(struct Player *player)
{
    s32 res = Sub_08057374(player);

    if (res != 0)
    {
        Sub_08011A40(player, 8);
        return res;
    }
    res = Sub_080213C8(player);
    if (res == 1)
    {
        s32 dir = Sub_080119D4(player);

        if (dir == 2)
        {
            dir = 3;
            res = 0x7E;
            player->turnState = 1;
        }
        else
        {
            dir = 2;
            res = 0x7D;
            player->turnState = 2;
        }
        Sub_08011998(player, dir);
        Sub_080119D0(player, dir);
        Sub_080213F4(player, res);
        player->step = 6;
    }
    Sub_08057794(player, player->turnState, player->turnDir);
    return 0;
}

// 0x080572B4
s32 Sub_080572B4(struct Player *player)
{
    s32 res = Sub_08057374(player);

    if (res != 0)
    {
        Sub_08011A40(player, 8);
        return res;
    }
    if (Sub_080213C8(player) == 0)
    {
        Sub_08057794(player, player->turnState, player->turnDir);
        return 0;
    }
    res = Sub_080573C0(player, Sub_080119D4(player));
    if (res == 0)
    {
        Sub_080213F4(player, Sub_080567CC(player));
        player->turnState = 0;
        player->step = 1;
        Sub_08011A40(player, 8);
        res = Sub_080177BC(player);
        if (res == 1 || res == 2)
            Sub_0807EB3C(player);
    }
    else
    {
        player->step = 4;
        player->turnDir = Sub_08030410(player->turnDir);
    }
    return 0;
}

// 0x0805735C
s32 Sub_0805735C(struct PlatformRider *attach)
{
    return Sub_08011720(Sub_080560CC(attach))->turnState;
}

// 0x08057374
u8 Sub_08057374(struct Player *player)
{
    if (Sub_080560D8(Sub_080305B8(player)) == NULL)
    {
        if (Sub_08011A48(player, 4) == 0)
            Sub_0802FF2C(player, 2, 0);
        else
            Sub_08075BC4(player);
        return 2;
    }
    if (Sub_08017800(player) == 4)
        Sub_08017884(player, 5);
    return 0;
}

// 0x080573C0
bool32 Sub_080573C0(struct Player *player, s32 dir)
{
    struct MapRect rect;
    struct FixedVec pos;
    struct FixedVec delta;
    struct MapOffset target;
    struct MapOffset start;

    Sub_080560E0(Sub_080305B8(player), &rect);
    Sub_080574C4(dir, &rect);
    target.x = rect.left + ((rect.right - rect.left) >> 1);
    target.y = rect.top + ((rect.bottom - rect.top) >> 1);
    target.y += 14;
    start = target;
    if (dir == 2)
    {
        target.x += 28;
        start.x -= 8;
    }
    else
    {
        target.x -= 28;
        start.x += 8;
    }
    pos.x.fixed = 0;
    pos.x.part.pixel = start.x;
    pos.y.fixed = 0;
    pos.y.part.pixel = start.y;
    delta.x.fixed = 0;
    delta.x.part.pixel = target.x - start.x;
    delta.y.fixed = 0;
    delta.y.part.pixel = target.y - start.y;
    Sub_08011A6C(player, 0x10);
    if (Sub_0802F9E4(player, &delta, &pos) != 0)
    {
        Sub_08011A64(player, 0x10);
        return TRUE;
    }
    Sub_08030114(player, &target);
    return FALSE;
}

// 0x080574C4
void Sub_080574C4(s32 dir, struct MapRect *rect)
{
    s16 half;

    switch (dir)
    {
    case 0:
    case 1:
        half = rect->right - rect->left;
        rect->right = rect->left = rect->left + (half >> 1);
        if (half > 8)
            half = 8;
        rect->left -= half;
        rect->right += half;
        break;
    case 2:
    case 3:
        half = rect->bottom - rect->top;
        rect->bottom = rect->top = rect->top + (half >> 1);
        if (half > 8)
            half = 8;
        rect->top -= half;
        rect->bottom += half;
        break;
    }
}

// 0x08057534
s32 Sub_08057534(s32 dir, const struct ProbeLine *line, const struct MapRect *rect)
{
    s32 dist = 0;

    switch (dir)
    {
    case 0:
        dist = rect->bottom - line->y0;
        break;
    case 1:
        dist = line->y1 - rect->top;
        break;
    case 2:
        dist = rect->right - line->x0;
        break;
    case 3:
        dist = line->x1 - rect->left;
        break;
    }
    return dist;
}

// 0x08057580
void Sub_08057580(struct Player *player, s32 dir, const struct ProbeLine *line, const struct MapRect *rect)
{
    s16 cx = rect->left + ((rect->right - rect->left) >> 1);
    s16 cy = rect->top + ((rect->bottom - rect->top) >> 1);

    switch (dir)
    {
    case 0:
    case 1:
        if (cx > line->x0)
            player->speed.x.part.pixel += Sub_080566A4(cx - line->x0);
        else if (cx < line->x0)
            player->speed.x.part.pixel -= Sub_080566A4(line->x0 - cx);
        break;
    case 2:
    case 3:
        if (cy > line->y0)
            player->speed.y.part.pixel += Sub_080566A4(cy - line->y0);
        else if (cy < line->y0)
            player->speed.y.part.pixel -= Sub_080566A4(line->y0 - cy);
        break;
    }
}

// 0x0805762C
void Sub_0805762C(struct Player *player, s32 dir, s32 dist, const struct MapRect *rect)
{
    s32 size = 0;

    switch (dir)
    {
    case 0:
    case 1:
        size = rect->bottom - rect->top;
        break;
    case 2:
    case 3:
        size = rect->right - rect->left;
        break;
    }
    if (size > 14)
        size = 14;
    if (dist < size)
    {
        switch (dir)
        {
        case 0:
            player->speed.y.part.pixel--;
            break;
        case 1:
            player->speed.y.part.pixel++;
            break;
        case 2:
            player->speed.x.part.pixel--;
            break;
        case 3:
            player->speed.x.part.pixel++;
            break;
        }
    }
    else if (dist > size)
    {
        dist -= size;
        if (dist > 4)
            dist = 4;
        switch (dir)
        {
        case 0:
            player->speed.y.part.pixel += dist;
            break;
        case 1:
            player->speed.y.part.pixel -= dist;
            break;
        case 2:
            player->speed.x.part.pixel += dist;
            break;
        case 3:
            player->speed.x.part.pixel -= dist;
            break;
        }
    }
}

// 0x080576FC
void Sub_080576FC(struct Player *player, s32 turnState)
{
    struct MapRect rect;
    struct MapOffset pos;

    if (turnState != 0)
    {
        Sub_080560E0(Sub_080305B8(player), &rect);
        pos.x = rect.left + ((rect.right - rect.left) >> 1);
        pos.y = rect.top + ((rect.bottom - rect.top) >> 1);
        pos.x += gUnk_08304B88[turnState].x;
        pos.y += gUnk_08304B88[turnState].y;
        Sub_08030114(player, &pos);
    }
}

// 0x08057794
void Sub_08057794(struct Player *player, s32 turnState, s32 dir)
{
    struct MapRect rect;
    struct MapOffset pos;

    if (turnState != 0)
    {
        Sub_080560E0(Sub_080305B8(player), &rect);
        Sub_08011834(player, &pos);
        if (dir == 2)
            pos.x -= 8;
        else
            pos.x += 8;
        pos.y = rect.top + ((rect.bottom - rect.top) >> 1);
        pos.y += gUnk_08304B88[turnState].y;
        Sub_08030114(player, &pos);
    }
}
