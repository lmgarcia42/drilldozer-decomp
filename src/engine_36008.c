#include "engine_36008.h"

extern void *memset(void *s, s32 c, u32 n);
extern struct Task *Task_Create(void (*func)(struct Task *, void *), void *data, u32 priority);
extern void Task_Destroy(struct Task *task);
extern bool32 GameState_AreTasksStopped(struct Room *room);
extern bool32 Sub_0800B234(struct Room *room, u32 mask);
extern s32 Sub_0800B374(struct Room *room);
extern bool32 Sub_0800D0E0(struct Room *room, s32 y, const struct MapRect *rect);
extern bool32 Sub_0800D3AC(struct Room *room, const struct MapRect *rect, s32 arg2);
extern bool32 Sub_0800D548(struct Room *room, const struct MapRect *rect, s32 arg2);
extern u32 Sub_0800DA20(struct Room *room, const struct MapRect *rect, u32 flags, u8 direction, struct MapRect *out);
extern struct Player *Sub_08011720(struct Room *room);
extern void Sub_08011834(struct Player *player, struct MapOffset *out);
extern s32 Sub_080118A4(struct Player *player);
extern u8 Sub_080118A8(struct Room *room);
extern s32 Sub_080118FC(struct Player *player);
extern bool32 Sub_08011950(struct Player *player);
extern u32 Sub_08011978(struct Player *player, u32 mask);
extern void Sub_08011988(struct Player *player, s32 arg1, s32 arg2);
extern void Sub_08011998(struct Player *player, s32 facing);
extern s32 Sub_080119C8(struct Player *player);
extern void Sub_080119D0(struct Player *player, s32 arg1);
extern s32 Sub_080119D4(struct Player *player);
extern s32 Sub_080119D8(struct Player *player);
extern u16 Sub_08011A04(struct Player *player, u16 arg1);
extern void Sub_08011A1C(struct Player *player, s32 arg1);
extern u32 Sub_08011A48(struct Player *player, u32 mask);
extern void Sub_08011A64(struct Player *player, s32 arg1);
extern void Sub_08011B28(void);
extern bool32 Sub_08011B74(struct Player *player);
extern void Sub_08017734(struct Player *player);
extern s32 Sub_080177BC(struct Player *player);
extern s32 Sub_08017800(struct Player *player);
extern void Sub_08017884(struct Player *player, s32 arg1);
extern s16 Sub_080178E8(struct Player *player, s32 gear);
extern s32 Sub_08017D74(struct Player *player, s32 arg1, s32 arg2);
extern s32 Sub_08017DD8(struct Player *player);
extern void Sub_08017E00(struct Room *room, s32 arg1);
extern u8 Sub_08020F5C(s8 facing);
extern u8 Sub_08021030(s8 facing);
extern s32 Sub_080210DC(s32 dir, s32 facing);
extern u8 Sub_08021108(s8 facing);
extern u8 Sub_08021128(s8 facing);
extern u8 Sub_080213E8(struct Player *player);
extern void Sub_080213F4(struct Player *player, s32 anim);
extern void Sub_080215A4(struct Player *player, s32 arg1);
extern void Sub_080215B4(struct Player *player, s32 arg1);
extern void Sub_080215C4(struct Player *player, s32 arg1);
extern void Sub_0802196C(s32 side);
extern s32 Sub_08021990(u32 angle);
extern void Sub_080219B8(s32 arg0);
extern void Sub_08029E54(s32 sfx);
extern void Sub_0802A0B0(s32 arg0);
extern u8 Sub_0802E4B8(struct Player *player, const PlayerStateFunc *steps);
extern void Sub_0802E610(struct Player *player, u8 dir, struct MapRect *out);
extern void Sub_0802E738(s32 index, const struct MapOffset *pos, struct MapRect *out);
extern void Sub_0802E754(struct Player *player, struct MapRect *out);
extern void Sub_0802E8D0(const struct MapOffset *pos, struct MapRect *out);
extern bool32 Sub_0802ECC0(struct Player *player, const struct MapRect *body, s32 *kind);
extern bool32 Sub_0802F178(struct Player *player, const struct MapRect *rect);
extern bool32 Sub_0802F398(struct Player *player);
extern bool32 Sub_0802F488(struct Player *player);
extern s32 Sub_0802F804(struct Player *player);
extern void Sub_0802F8C4(struct Player *player, struct MapRect *out);
extern u32 Sub_0802FAB4(struct Player *player);
extern void Sub_0802FBA0(struct Player *player, const struct FixedVec *speed);
extern void Sub_0802FD6C(struct Player *player);
extern s32 Sub_0802FD98(struct Player *player);
extern void Sub_0802FDB4(struct Player *player);
extern void Sub_0802FE5C(struct Player *player, s32 *arg1);
extern s32 Sub_0802FF0C(struct Player *player);
extern void Sub_0802FF2C(struct Player *player, s32 state, s32 step);
extern void Sub_08030114(struct Player *player, const struct MapOffset *pos);
extern s32 Sub_08030410(s32 dir);
extern s32 Sub_080304C8(struct Room *room);
extern bool32 Sub_080304D8(struct Player *player);
extern bool32 Sub_0803052C(struct Player *player);
extern u16 Sub_0803056C(struct Player *player);
extern s32 Sub_08030570(s32 facing, s32 dir);
extern s32 Sub_08030594(s32 x, s32 y);
extern struct PlatformRider *Sub_080305B8(struct Player *player);
extern s32 Sub_08031120(struct Player *player);
extern void Sub_080320FC(struct Player *player);
extern void Sub_0803210C(struct Player *player);
extern void Sub_0803215C(struct Player *player, s32 dir, s32 accel);
extern void Sub_080321EC(struct Player *player, s32 dir, s32 accel);
extern void Sub_080322B0(struct Player *player, s32 dir);
extern s32 Sub_08032318(s32 kind, s32 idx);
extern s32 Sub_08032330(s32 kind, s32 idx);
extern s32 Sub_0803238C(s32 kind, s32 idx);
extern void Sub_08032474(s32 *value);
extern s32 Sub_080358DC(struct Player *player);
extern void Sub_08035EAC(struct Player *player);
extern void Sub_08035EE8(struct Player *player);
extern void Sub_08056150(struct PlatformRider *rider, s32 arg1, s32 arg2, s32 arg3);
extern bool32 Sub_08056564(struct Player *player);
extern bool32 Sub_08056D50(struct Player *player);
extern void Sub_0807F588(struct Room *room, s32 arg1);
extern void Sub_080804A8(s32 arg0, struct MapOffset *pos);
extern bool32 Sub_08083858(struct Player *player);
extern void Sub_080B342C(struct Player *player);
extern void Sub_080B34A0(struct Player *player, s32 arg1);

void Sub_08036008(struct Player *player, s32 arg1, s32 arg2)
{
    struct MapOffset pos;

    if (arg1 == 3 || arg1 == 0)
        return;

    pos.x = player->unk1A0.left + gUnk_082ADBBC[arg2].x;
    pos.y = player->unk1A0.top + gUnk_082ADBBC[arg2].y;
    Sub_080804A8(arg2, &pos);
}

void Sub_0803606C(struct Player *player, s32 arg1, s32 arg2, u32 arg3, const struct MapRect *rect)
{
    Sub_08036108(player, arg3);
    player->unk088 = arg1;
    player->unk08C = arg2;
    player->unk0AC = arg3;
    player->unk188 = *rect;
}

void Sub_080360A0(struct Player *player, s32 arg1)
{
    player->unk09C = arg1;
}

s32 Sub_080360A8(s32 facing, s32 dir)
{
    s32 ret = dir;

    switch (ret)
    {
    case 0:
        if (facing == 2)
            return 3;
        else
            return 2;
    case 1:
        if (facing == 2)
            return 4;
        else
            return 5;
    case 2:
        return 0;
    case 3:
        return 1;
    }
    return ret;
}

s32 Sub_080360E8(struct Player *player, u32 mask)
{
    s32 i = 0;

    mask &= 0xFF;
    do
    {
        if (mask & 1)
            break;
        mask >>= 1;
        i++;
    } while (i < 8);
    return i;
}

void Sub_08036108(struct Player *player, u32 mask)
{
    player->unk090 = Sub_080360E8(player, mask);
}

void Sub_0803611C(struct Player *player)
{
    const struct MapRect *r = &gUnk_082ADC94[player->unk090];

    player->unk188.top += r->top;
    player->unk188.bottom += r->bottom;
    player->unk188.left += r->left;
    player->unk188.right += r->right;

    r = &gUnk_082ADCD4[player->unk088];
    player->unk188.top += r->top;
    player->unk188.bottom += r->bottom;
    player->unk188.left += r->left;
    player->unk188.right += r->right;
}

s32 Sub_0803619C(u32 flags)
{
    s32 i;

    flags >>= 14;
    i = 0;
    while (!(flags & 1))
    {
        i++;
        flags >>= 1;
    }
    return i;
}

void Sub_080361C0(u32 flags, struct MapRect *rect)
{
    const struct MapRect *r = &gUnk_082ADCF4[Sub_0803619C(flags)];

    rect->left += r->left;
    rect->right += r->right;
    rect->top += r->top;
    rect->bottom += r->bottom;
}

s32 Sub_080361F8(s32 idx)
{
    return gUnk_082ADD74[idx];
}

void Sub_08036208(struct Player *player, s32 arg1, s32 arg2, const struct MapRect *rect)
{
    player->unk094 = arg1;
    player->unk098 = arg2;
    player->unk190 = *rect;
}

void Sub_08036224(struct Player *player, const struct MapRect *rect)
{
    player->unk1A8 = *rect;
}

void Sub_08036234(struct Player *player, struct MapOffset *out)
{
    struct MapOffset pos;

    Sub_08011834(player, &pos);
    out->x = pos.x;
    out->y = pos.y - 15;
}

void Sub_08036258(s32 dir, s32 invert, s16 dist, struct MapOffset *out)
{
    out->x = 0;
    out->y = 0;
    switch (dir)
    {
    case 0:
        out->y = -dist;
        break;
    case 1:
        out->y = dist;
        break;
    case 2:
        out->x = -dist;
        break;
    case 3:
        out->x = dist;
        break;
    }
    if (invert == 1)
    {
        out->x = -out->x;
        out->y = -out->y;
    }
}

void Sub_080362B0(struct Player *player, s32 arg1, s32 arg2, const struct MapOffset *speed)
{
    player->unk09C = arg1;
    player->unk0A4 = arg2;
    player->speed.x.h.pixel = speed->x;
    player->speed.y.h.pixel = speed->y;
    player->delta = player->speed;
    player->delta.x.raw += player->extraSpeed.x.raw;
    player->delta.y.raw += player->extraSpeed.y.raw;
}

void Sub_08036308(struct Player *player)
{
    player->unk09C = 2;
    player->unk0A4 = 3;
    player->speed.x.raw = 0;
    player->speed.y.raw = 0;
    player->delta = player->speed;
    player->delta.x.raw += player->extraSpeed.x.raw;
    player->delta.y.raw += player->extraSpeed.y.raw;
    player->unk0C4 = 0;
}

s32 Sub_08036364(struct Player *player)
{
    s32 gear = Sub_080177BC(player);

    if (gear == 3)
        gear = 0;
    return gear;
}

s32 Sub_08036374(struct Player *player)
{
    u16 idx = Sub_08036430(player) >> 5;

    return gUnk_082ADE94[player->unk0A0][idx];
}

s32 Sub_0803639C(struct Room *room)
{
    if (Sub_080118A8(room) == 4)
        return Sub_08036374(Sub_08011720(room));
    else
        return Sub_080304C8(room);
}

s32 Sub_080363C4(struct Player *player)
{
    u16 idx = Sub_08036430(player) >> 5;

    return gUnk_082ADEDC[player->unk0A0][idx];
}

bool32 Sub_080363EC(struct Player *player, s32 arg1)
{
    s32 res = Sub_08017D74(player, arg1, 0);

    if (res == 2)
        return FALSE;
    if (res == 3)
    {
        if (Sub_08017DD8(player) == 3)
            return TRUE;
        return FALSE;
    }
    return TRUE;
}

void Sub_08036414(struct Player *player, u16 angle)
{
    player->unk0B8 = angle & 0xFF;
    Sub_08036438(player);
}

u16 Sub_08036430(struct Player *player)
{
    return player->unk0B8;
}

void Sub_08036438(struct Player *player)
{
    u16 angle = Sub_08036430(player);

    Sub_080219B8(Sub_08021990((u8)angle << 8));
}

void Sub_08036450(struct Player *player, s32 arg1)
{
    if (arg1 == 0)
    {
        if (player->unk0A0 == 0)
            Sub_080213F4(player, 32);
        else
            Sub_080213F4(player, 34);
    }
    else
    {
        if (player->unk0A0 == 0)
            Sub_080213F4(player, 33);
        else
            Sub_080213F4(player, 35);
    }
    Sub_08035EE8(player);
}

void Sub_0803649C(struct Player *player, s32 val)
{
    player->unk154.raw = val;
}

void Sub_080364A8(struct Player *player, s32 val)
{
    player->unk154.h.pixel = val;
    player->unk154.h.frac = 0;
}

void Sub_080364C0(struct Player *player)
{
    player->unk154.raw -= 0x8000;
    if (player->unk154.raw < 0)
        player->unk154.raw = 0;
}

s32 Sub_080364E0(struct Player *player)
{
    return player->unk154.h.pixel;
}

s32 Sub_080364EC(struct Player *player)
{
    s32 gear = Sub_08036364(player);
    s32 power = Sub_080178E8(player, gear);

    if (gear == 0)
        Sub_0803649C(player, 0);
    else
        Sub_080364A8(player, power);
    return power;
}

s32 Sub_08036520(struct Player *player)
{
    s32 gear;

    if (player->unk0C4 != 0)
        return 8;
    gear = Sub_080177BC(player);
    if (gear == 3)
        return Sub_080364E0(player);
    else
        return Sub_080178E8(player, gear);
}

s32 Sub_08036554(struct Player *player)
{
    s32 gear;
    s32 power;

    if (player->unk0C4 != 0)
        return 8;
    gear = Sub_080177BC(player);
    if (gear == 3)
        power = Sub_080364E0(player);
    else
        power = Sub_080178E8(player, gear);

    if (gear == 3)
    {
        Sub_080364C0(player);
    }
    else if (gear == 0)
    {
        Sub_0803649C(player, 0);
    }
    else
    {
        Sub_080364A8(player, power);
        Sub_080364C0(player);
    }
    return power;
}

s32 Sub_080365B8(struct Player *player)
{
    s32 gear;
    s32 power;

    if (player->unk0C4 != 0)
    {
        gear = 2;
    }
    else
    {
        gear = Sub_080177BC(player);
        if (gear == 3)
        {
            power = Sub_080364E0(player);
            if (power != 0)
                Sub_080364C0(player);
            return Sub_0803661C(power);
        }
        if (gear == 0)
        {
            Sub_0803649C(player, 0);
            return 1;
        }
    }
    power = Sub_080178E8(player, gear);
    Sub_080364A8(player, power);
    Sub_080364C0(player);
    return Sub_0803661C(power);
}

s32 Sub_0803661C(s32 power)
{
    if (power <= 1)
        return 1;
    else if (power <= 3)
        return 2;
    else
        return 3;
}

s32 Sub_08036634(struct Room *room)
{
    struct Player *player = Sub_08011720(room);

    if (Sub_080118A4(player) != 4)
        return 0;
    return gUnk_082ADB64[player->step];
}

void Sub_0803665C(struct Room *room, s32 arg1)
{
    struct Player *player = Sub_08011720(room);

    player->step = 19;
    player->unk0C0 = arg1;
}

s32 Sub_08036674(s32 step, s32 cur, s32 target)
{
    if (step < 0)
        step = -step;
    if (cur == target)
        return 0;
    if (target > cur)
    {
        if (target < cur + step)
            step = target - cur;
    }
    else
    {
        step = -step;
        if (target > cur + step)
            step = target - cur;
    }
    return step;
}

bool32 Sub_080366A4(s32 dir, struct MapOffset *delta, const struct MapOffset *pos, const struct MapRect *rect)
{
    struct MapOffset target;
    const struct MapOffset *off;

    target.x = rect->left + 16;
    target.y = rect->top + 16;
    off = &gUnk_082ADBCC[dir];
    target.x += off->x;
    target.y += off->y;
    if (off->x != 0)
    {
        delta->y = 0;
        delta->x = Sub_08036674(delta->x, pos->x, target.x);
        if (target.x == pos->x + delta->x)
            return TRUE;
        else
            return FALSE;
    }
    else
    {
        delta->x = 0;
        delta->y = Sub_08036674(delta->y, pos->y, target.y);
        if (target.y == pos->y + delta->y)
            return TRUE;
        else
            return FALSE;
    }
}

void Sub_08036744(struct Player *player, s32 amount)
{
    if (player->unk0C4 != 0)
    {
        if (amount < 0)
            amount = -amount;
        player->unk0C4 -= amount;
        if (player->unk0C4 < 0)
            player->unk0C4 = 0;
        if (player->unk0C4 == 0)
            Sub_08017E00(player->room, 2);
    }
}

s32 Sub_08036778(struct Room *room)
{
    return Sub_08011720(room)->unk09C;
}

s32 Sub_08036788(struct Room *room)
{
    return Sub_08011720(room)->unk08C;
}

void Sub_08036798(struct Player *player, const struct MapOffset *pos, s32 arg2, s32 facing, s32 arg4, s32 arg5)
{
    Sub_0802FD6C(player);
    Sub_08036308(player);
    Sub_0803649C(player, 0);
    Sub_08011988(player, 3, 0);
    Sub_08011A64(player, 9);
    Sub_080B34A0(player, 8);
    Sub_080B342C(player);
    Sub_08056150(Sub_080305B8(player), 0, 4, 0);
    Sub_08011998(player, facing);
    Sub_080119D0(player, arg2);
    player->unk08C = arg5;
    if (facing == 2)
        facing = 0;
    else
        facing = 1;
    player->unk0A0 = facing;
    Sub_0802196C(facing);
    Sub_08036414(player, gUnk_082ADEF4[facing][Sub_080119D4(player)]);
    Sub_08035EAC(player);
    Sub_080360A0(player, arg4);
    Sub_08030114(player, pos);
    Sub_08036450(player, 0);
    Sub_0802FF2C(player, 4, 5);
}

void Sub_08036860(struct Room *room, const struct MapOffset *pos, s32 arg2, s32 facing, s32 arg4, s32 arg5)
{
    Sub_08036798(Sub_08011720(room), pos, arg2, facing, arg4, arg5);
}

void Sub_08036894(void)
{
}

void Sub_08036898(void)
{
}

void Sub_0803689C(struct Room *room)
{
    memset(&gUnk_020359D4, 0, sizeof(gUnk_020359D4));
    gUnk_020359D4.room = room;
    gUnk_020359D4.unk8_0 = 16;
    gUnk_020359D4.unk8_5 = 1;
    gUnk_020359D4.unkA_3 = 0;
    gUnk_020359D4.task = Task_Create((void (*)(struct Task *, void *))Sub_08036908, &gUnk_020359D4, 0x5807);
}

void Sub_080368F4(void)
{
    Sub_0803693C(&gUnk_020359D4, 1);
}

void Sub_08036908(struct Task *task, struct Unk020359D4 *data)
{
    if (GameState_AreTasksStopped(data->room) == TRUE)
    {
        Task_Destroy(task);
    }
    else if (Sub_0800B234(data->room, 4) != TRUE)
    {
        Sub_0803693C(data, 0);
    }
}

void Sub_0803693C(struct Unk020359D4 *data, s32 arg1)
{
}

u8 Sub_08036940(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_082AE158);
}

u8 Sub_08036954(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08011988(player, 1, 0);
    player->unk074 = 0;
    player->unk06C = 1;
    if (player->unk084 == 1)
    {
        player->step = 4;
    }
    else if (player->unk084 == 2)
    {
        player->step = 1;
    }
    else
    {
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    return 0;
}

u8 Sub_0803699C(struct Player *player)
{
    struct Arr3 vals = gUnk_082AE14C;

    player->speed.y.h.pixel = -6;
    player->speed.y.h.frac = 0;
    player->unk0FC = vals.v[player->unk080];
    player->step = 2;
    return 1;
}

u8 Sub_080369E8(struct Player *player)
{
    s32 drillState = Sub_08017800(player);

    if (drillState == 1)
    {
        if (player->unk008 != -1)
            Sub_08011998(player, player->unk008);
        player->unk054 = Sub_08030594(Sub_080119C8(player), player->unk004);
        Sub_08017884(player, 3);
    }
    if (drillState == 2)
    {
        if (Sub_080213E8(player) == TRUE)
            Sub_08017884(player, 2);
    }
    if (drillState == 3)
    {
        if (Sub_080358DC(player) == 2)
        {
            Sub_0802FF2C(player, 4, 0);
            return 2;
        }
    }
    player->step = 3;
    return 1;
}

u8 Sub_08036A60(struct Player *player)
{
    s32 drillState = Sub_08017800(player);

    if (player->unk008 != -1)
    {
        Sub_080322B0(player, player->unk008);
        if (drillState == 0)
            Sub_08011998(player, player->unk008);
    }
    if (drillState == 0)
    {
        Sub_080213F4(player, Sub_08021108(Sub_080119C8(player)));
    }
    else
    {
        s32 dir = Sub_080119D4(player);
        Sub_080213F4(player, Sub_080210DC(dir, Sub_080119C8(player)));
    }
    drillState = Sub_0802FAB4(player);
    if (drillState & 1)
        player->speed.x.raw = 0;
    if (drillState & 2)
    {
        Sub_08032474(&player->speed.y.raw);
        Sub_0802FF2C(player, 2, 0);
        return 0;
    }
    if (player->unk0FC == 0)
    {
        player->speed.y.raw += 0x20000;
        if (player->speed.y.h.pixel >= 0)
        {
            player->speed.y.h.pixel = 0;
            Sub_0802FF2C(player, 2, 0);
            return 0;
        }
    }
    if (player->unk0FC != 0)
        player->unk0FC--;
    player->step = 2;
    return 0;
}

u8 Sub_08036B4C(struct Player *player)
{
    struct Arr3 vals = gUnk_082AE14C;

    Sub_08017734(player);
    player->speed.y.h.pixel = -4;
    player->speed.y.h.frac = 0;
    player->unk0FC = vals.v[player->unk080];
    player->unk100 = 0;
    player->step = 5;
    return 1;
}

u8 Sub_08036BA4(struct Player *player)
{
    if (Sub_08017800(player) != 0)
        Sub_08017884(player, 1);
    player->step = 6;
    return 1;
}

u8 Sub_08036BC4(struct Player *player)
{
    s32 dir;
    u32 hit;

    if (player->unk008 != -1)
    {
        Sub_080322B0(player, player->unk008);
        Sub_08011998(player, player->unk008);
    }
    dir = Sub_080119D4(player);
    Sub_080213F4(player, Sub_080210DC(dir, Sub_080119C8(player)));
    hit = Sub_0802FAB4(player);
    player->unk100 += player->speed.y.h.pixel;
    if (hit & 1)
        player->speed.x.raw = 0;
    if (hit & 2)
    {
        Sub_08032474(&player->speed.y.raw);
        player->step = 7;
    }
    else
    {
        if (player->unk0FC == 0)
        {
            player->speed.y.raw += 0x10000;
            if (player->speed.y.h.pixel >= 0)
            {
                player->speed.y.h.pixel = 0;
                player->step = 7;
                return 0;
            }
        }
        if (player->unk0FC != 0)
            player->unk0FC--;
        player->step = 5;
    }
    return 0;
}

u8 Sub_08036C88(struct Player *player)
{
    if (Sub_08017800(player) != 0)
        Sub_08017884(player, 1);
    player->step = 8;
    return 1;
}

u8 Sub_08036CA8(struct Player *player)
{
    u32 hit;

    Sub_0802FE5C(player, &player->unk10C);
    if (player->unk008 != -1)
    {
        Sub_080322B0(player, player->unk008);
        Sub_08011998(player, player->unk008);
    }
    hit = Sub_0802FAB4(player);
    player->unk100 += player->speed.y.h.pixel;
    if (hit & 1)
        player->speed.x.raw = 0;
    Sub_080213F4(player, Sub_08021128(Sub_080119C8(player)));
    if (hit & 2)
    {
        Sub_0802FF2C(player, 1, 0);
        return 0;
    }
    if (player->unk100 >= 0)
    {
        Sub_0802FF2C(player, 2, 0);
        return 0;
    }
    player->step = 7;
    return 0;
}

bool32 Sub_08036D44(struct Player *player)
{
    s32 val = Sub_08017800(player);

    if (val == 3)
    {
        player->unk080 = Sub_080177BC(player);
        if (player->unk080 != 3)
        {
            val = Sub_08036D80(player);
            player->unk084 = val;
            if (val != 0)
                return TRUE;
        }
    }
    return FALSE;
}

s32 Sub_08036D80(struct Player *player)
{
    struct MapOffset pos;
    struct MapRect rect;
    s32 kind;
    struct MapRect outRect;
    s32 dir = Sub_080118FC(player);

    if (dir != 1)
        return 0;
    if (Sub_08011978(player, 0x3B) != 0)
        return 2;
    Sub_08011834(player, &pos);
    Sub_0802E8D0(&pos, &rect);
    player->unk1C0 = rect;
    if (Sub_0802ECC0(player, &rect, &kind) == TRUE && kind == 1)
        return 1;
    Sub_0802E738(dir, &pos, &rect);
    if (Sub_0800DA20(player->room, &rect, 0xFF, 1, &outRect) != 0 || Sub_08011978(player, 4) == 0)
        return 0;
    return 1;
}

u8 Sub_08036E0C(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_082AE17C);
}

u8 Sub_08036E20(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08017734(player);
    player->unk018 = 1;
    player->unk074 = 0;
    if (player->speed.x.h.pixel < 0)
        player->unk0FC = 2;
    else if (player->speed.x.h.pixel > 0)
        player->unk0FC = 3;
    else
        player->unk0FC = Sub_080119C8(player);
    player->unk104 = Sub_0800B374(player->room);
    player->speed.x.raw = 0;
    player->speed.y.raw = 0;
    if (Sub_08011950(player) == TRUE && Sub_0802F488(player) == TRUE)
    {
        player->step = 2;
        return 1;
    }
    Sub_08011988(player, 6, 0);
    player->step = 1;
    return 1;
}

u8 Sub_08036EB4(struct Player *player)
{
    s32 val;

    val = Sub_08017800(player);
    if (val == 1)
        Sub_08017884(player, 1);

    player->speed = gUnk_082AE28C[player->unk100];
    player->unk100++;
    if (player->unk0FC == 2)
        player->speed.x.raw = -player->speed.x.raw;

    switch (player->unk104)
    {
    case 1:
        if (Sub_080119C8(player) == 2)
            Sub_080213F4(player, 139);
        else
            Sub_080213F4(player, 140);
        Sub_080215A4(player, 4);
        break;
    case 0:
    default:
        val = Sub_080119C8(player);
        if (Sub_08011A48(player, 32) == 0)
        {
            if (val == 2)
                val = 24;
            else
                val = 25;
        }
        else
        {
            if (val == 2)
                val = 182;
            else
                val = 183;
        }
        Sub_080213F4(player, val);
        break;
    }
    val = Sub_0802FAB4(player);
    if (val & 1)
        player->speed.x.raw = 0;
    if (val & 2)
    {
        player->speed.y.raw = 0;
        Sub_0802FF2C(player, 1, 0);
    }
    else if (player->unk100 >= 16)
    {
        Sub_0802FF2C(player, 2, 0);
    }
    return 0;
}

u8 Sub_08036FC0(struct Player *player)
{
    s32 val;

    val = Sub_0802F398(player);
    if (val == 0)
    {
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    val = Sub_08017800(player);
    if (val == 1)
        Sub_08017884(player, 1);
    player->unk100++;
    val = Sub_0802FAB4(player);
    if (val & 1)
        player->speed.x.raw = 0;
    if (val & 2)
        player->speed.y.raw = 0;
    val = Sub_080119C8(player);
    if (val == 2)
        val = 4;
    else
        val = 5;
    Sub_080213F4(player, val);
    if (player->unk100 >= 16)
        Sub_0802FF2C(player, 0, 0);
    return 0;
}

u8 Sub_08037060(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_082AE188);
}

u8 Sub_08037074(struct Player *player)
{
    Sub_08017734(player);
    player->unk018 = 1;
    player->unk074 = 0;
    if (player->speed.x.h.pixel < 0)
        player->unk0FC = 2;
    else if (player->speed.x.h.pixel > 0)
        player->unk0FC = 3;
    else
        player->unk0FC = Sub_080119C8(player);
    player->unk100 = 0;
    player->unk104 = Sub_0800B374(player->room);
    if (Sub_08011950(player) == TRUE && Sub_0802F488(player) == TRUE)
    {
        player->speed.x.raw = 0;
        player->speed.y.raw = 0;
        player->step = 2;
    }
    else
    {
        Sub_08011988(player, 6, 0);
        player->step++;
    }
    return 1;
}

u8 Sub_0803710C(struct Player *player)
{
    s32 val;

    val = Sub_08017800(player);
    if (val == 1)
        Sub_08017884(player, 1);
    if (Sub_0802F398(player) == TRUE)
        Sub_0802FDB4(player);
    Sub_0802FE5C(player, &player->unk100);
    player->unk100++;
    switch (player->unk104)
    {
    case 1:
        if (Sub_080119C8(player) == 2)
            Sub_080213F4(player, 139);
        else
            Sub_080213F4(player, 140);
        Sub_080215A4(player, 4);
        break;
    case 0:
    default:
        if (Sub_080119C8(player) == 2)
            Sub_080213F4(player, 24);
        else
            Sub_080213F4(player, 25);
        break;
    }
    val = Sub_0802FAB4(player);
    if (val & 1)
        player->speed.x.raw = 0;
    if (val & 2)
        player->speed.y.raw = 0;
    if (player->unk100 >= player->unk118)
        Sub_0802FF2C(player, 2, 0);
    return 0;
}

u8 Sub_080371EC(struct Player *player)
{
    s32 val;

    val = Sub_0802F398(player);
    if (val == 0)
    {
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    val = Sub_08017800(player);
    if (val == 1)
        Sub_08017884(player, 1);
    Sub_0802FDB4(player);
    Sub_0802FE5C(player, &player->unk100);
    player->unk100++;
    val = Sub_0802FAB4(player);
    if (val & 1)
        player->speed.x.raw = 0;
    if (val & 2)
        player->speed.y.raw = 0;
    val = Sub_080119C8(player);
    if (val == 2)
        val = 4;
    else
        val = 5;
    Sub_080213F4(player, val);
    if (player->unk100 >= player->unk118)
        Sub_0802FF2C(player, 2, 0);
    return 0;
}

void Sub_080372A4(struct Room *room, const s32 *speedX, const s32 *speedY, s32 duration)
{
    struct FixedVec vec;
    struct Player *player = Sub_08011720(room);

    Sub_0802FF2C(player, 28, 0);
    vec.x.raw = *speedX;
    vec.y.raw = *speedY;
    Sub_0802FBA0(player, &vec);
    player->unk118 = duration;
}

void Sub_080372E8(struct Player *player)
{
    if (player->unk014 == 0 || Sub_0800B234(player->room, 3) != 0)
        Sub_080215B4(player, 4);
    else
        Sub_080215C4(player, 4);
}

u8 Sub_08037318(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_082AE1B0);
}

u8 Sub_0803732C(struct Player *player)
{
    struct Arr3 durations = gUnk_082AE194;
    struct OffsetArr4 offsets = gUnk_082AE1A0;
    s32 gear;

    Sub_08029E54(20);
    Sub_0802FD6C(player);
    Sub_08011988(player, 2, 0);
    player->unk074 = 0;
    player->speed.x.raw = 0;
    player->speed.y.raw = 0;
    player->unk0FC = Sub_08030410(Sub_080119D8(player));
    player->speed.x.h.pixel = offsets.v[player->unk0FC].x;
    player->speed.y.h.pixel = offsets.v[player->unk0FC].y;
    gear = Sub_080177BC(player);
    if (gear == 3)
        gear = 0;
    player->unk100 = durations.v[gear];
    Sub_08017734(player);
    player->step = 2;
    return 1;
}

u8 Sub_080373D8(struct Player *player)
{
    if (Sub_08017800(player) != 0)
        Sub_08017734(player);
    player->step = 2;
    return 1;
}

u8 Sub_080373F8(struct Player *player)
{
    s32 val;

    val = Sub_080119C8(player);
    switch (player->unk0FC)
    {
    case 0:
        if (val == 2)
            Sub_080213F4(player, 26);
        else
            Sub_080213F4(player, 27);
        break;
    case 1:
        if (val == 2)
            Sub_080213F4(player, 26);
        else
            Sub_080213F4(player, 27);
        break;
    case 2:
    case 3:
        if (val == 2)
            Sub_080213F4(player, 26);
        else
            Sub_080213F4(player, 27);
        break;
    }

    val = Sub_0802FAB4(player);
    switch (player->unk0FC)
    {
    case 0:
    case 1:
        if (val & 2)
        {
            Sub_0802FF2C(player, 0, 0);
            return 0;
        }
        break;
    case 2:
    case 3:
        if (val & 1)
        {
            Sub_0802FF2C(player, 0, 0);
            return 0;
        }
        break;
    }

    if (player->unk0FC == 2 || player->unk0FC == 3)
    {
        val = player->speed.x.h.pixel;
        if (val < 0)
            val = -val;
        if (val > 7)
            val = 0;
        else if (val > 5)
            val = 2;
        else if (val > 3)
            val = 3;
        else if (val > 1)
            val = 4;
        else
            val = 5;

        player->unk104++;
        if (player->unk104 >= val)
        {
            if (Sub_0802F398(player) == TRUE)
                Sub_0807F588(player->room, 1);
            player->unk104 = 0;
        }
    }

    if (player->unk100 != 0)
    {
        player->unk100--;
        switch (player->unk0FC)
        {
        case 0:
            if (player->speed.y.h.pixel > -8)
                player->speed.y.h.pixel -= 2;
            break;
        case 1:
            if (player->speed.y.h.pixel < 8)
                player->speed.y.h.pixel += 2;
            break;
        case 2:
            if (player->speed.x.h.pixel > -8)
                player->speed.x.h.pixel -= 2;
            break;
        case 3:
            if (player->speed.x.h.pixel < 8)
                player->speed.x.h.pixel += 2;
            break;
        }
        player->step = 1;
        return 0;
    }

    if (player->speed.x.h.pixel == 0 && player->speed.y.h.pixel == 0)
    {
        Sub_0802FF2C(player, 0, 0);
        return 0;
    }
    switch (player->unk0FC)
    {
    case 0:
        if (player->speed.y.h.pixel < 0)
            player->speed.y.h.pixel += 2;
        break;
    case 1:
        if (player->speed.y.h.pixel > 0)
            player->speed.y.h.pixel -= 2;
        break;
    case 2:
        if (player->speed.x.h.pixel < 0)
            player->speed.x.h.pixel += 2;
        /* fallthrough */
    case 3:
        if (player->speed.x.h.pixel > 0)
            player->speed.x.h.pixel -= 2;
        break;
    }
    player->step = 1;
    return 0;
}

u8 Sub_080375E0(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_082AE1BC);
}

u8 Sub_080375F4(struct Player *player)
{
    Sub_08011988(player, 1, 0);
    player->unk074 = 0;
    player->step = 1;
    return 1;
}

u8 Sub_08037610(struct Player *player)
{
    s32 res;

    res = Sub_08017800(player);
    if (res != 3)
    {
        Sub_080320FC(player);
        return 2;
    }
    if (Sub_080358DC(player) == 2)
    {
        Sub_0802FF2C(player, 4, 0);
        return 2;
    }
    if (Sub_08056D50(player) == TRUE)
    {
        Sub_0802FF2C(player, 17, 0);
        return 2;
    }
    if (Sub_08056564(player) == TRUE)
    {
        Sub_0802FF2C(player, 16, 0);
        return 2;
    }
    res = Sub_08032330(player->unk070, player->unk0FC);
    if (res == 0)
    {
        player->step = 2;
    }
    else if (res == 1)
    {
        player->step = 3;
    }
    else
    {
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    return 1;
}

u8 Sub_08037688(struct Player *player)
{
    u32 hit;

    if (player->unk0FC <= 3)
        player->unk070 = 1;
    if (Sub_080119D8(player) == 2)
        Sub_080213F4(player, 28);
    else
        Sub_080213F4(player, 29);
    player->speed.y.raw = Sub_08032318(player->unk070, player->unk0FC) >> 1;
    hit = Sub_0802FAB4(player);
    if (hit & 1)
        player->speed.x.raw = 0;
    if (hit & 2)
        player->unk0FC = Sub_0803238C(player->unk070, player->unk0FC);
    else
        player->unk0FC++;
    player->step = 1;
    return 0;
}

u8 Sub_08037708(struct Player *player)
{
    u32 hit;

    if (Sub_080119D8(player) == 2)
        Sub_080213F4(player, 28);
    else
        Sub_080213F4(player, 29);
    player->speed.y.raw = Sub_08032318(player->unk070, player->unk0FC) >> 1;
    hit = Sub_0802FAB4(player);
    if (hit & 1)
        player->speed.x.raw = 0;
    if (hit & 2)
    {
        Sub_0802FF2C(player, 1, 0);
    }
    else
    {
        player->unk0FC++;
        hit = Sub_08032330(player->unk070, player->unk0FC);
        if (hit == 2)
            Sub_0802FF2C(player, 9, 0);
        else
            player->step = 1;
    }
    return 0;
}

u8 Sub_0803778C(struct Player *player)
{
    struct MapRect rect;
    u8 val;

    val = Sub_08017800(player);
    if (val != 3)
        return FALSE;
    if (Sub_080213E8(player) == 0)
        return FALSE;
    val = Sub_080119D4(player);
    if (val != 2 && val != 3)
        return FALSE;
    Sub_0802E610(player, val, &rect);
    if (Sub_0800D3AC(player->room, &rect, 0) == TRUE)
        return TRUE;
    return FALSE;
}

u8 Sub_080377E4(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_082AE1CC);
}

u8 Sub_080377F8(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08011988(player, 1, 0);
    player->unk074 = 0;
    player->step = 1;
    return 1;
}

u8 Sub_08037818(struct Player *player)
{
    if (Sub_08017800(player) != 3)
    {
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    if (Sub_080358DC(player) == 2)
    {
        Sub_0802FF2C(player, 4, 0);
        return 2;
    }
    if (Sub_08056D50(player) == TRUE)
    {
        Sub_0802FF2C(player, 17, 0);
        return 2;
    }
    if (!Sub_0803778C(player))
    {
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    if (Sub_08056564(player) == TRUE)
    {
        Sub_0802FF2C(player, 16, 0);
        return 2;
    }
    player->step = 2;
    return 1;
}

u8 Sub_08037880(struct Player *player)
{
    u32 hit;

    Sub_0802FE5C(player, &player->unk0FC);
    if (player->speed.y.h.pixel > 4)
        player->speed.y.raw = 0x40000;
    if (Sub_080119D8(player) == 2)
        Sub_080213F4(player, 28);
    else
        Sub_080213F4(player, 29);
    hit = Sub_0802FAB4(player);
    if (hit & 1)
        player->speed.x.raw = 0;
    if ((hit & 2) && player->speed.y.raw >= 0)
        Sub_0802FF2C(player, 1, 0);
    else
        player->step = 1;
    return 0;
}

bool32 Sub_08037908(struct Player *player)
{
    struct MapRect rect;
    s32 dir;

    if (!Sub_080213E8(player))
        return FALSE;
    if (Sub_08017800(player) != 3)
        return FALSE;
    dir = Sub_080119D4(player);
    if (dir == -1 || dir == 0 || dir == 1)
        return FALSE;
    if (player->unk002 & 0x80)
        return FALSE;
    if (Sub_08011978(player, 0x80) != 0)
        return TRUE;
    Sub_0802E754(player, &rect);
    return Sub_0800D548(player->room, &rect, 0);
}

u8 Sub_08037968(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_082AE228);
}

u8 Sub_0803797C(struct Player *player)
{
    struct Arr4 speeds = gUnk_082AE1D8;
    s32 val;

    val = Sub_080119D4(player);
    if (val == 4)
        val = 2;
    else if (val == 5)
        val = 3;
    Sub_0802FD6C(player);
    player->unk05C = 0;
    player->unk074 = 0;
    player->speed.x.raw = speeds.v[val];
    player->speed.y.raw = 0;
    player->unk0FC = val;
    val = Sub_08031120(player);
    if (val == 28)
        Sub_080213F4(player, 22);
    else if (val == 29)
        Sub_080213F4(player, 23);
    player->step = 1;
    return 1;
}

u8 Sub_08037A00(struct Player *player)
{
    if (!Sub_08037908(player))
    {
        player->speed.x.raw = 0;
        Sub_0802FF2C(player, 0, 0);
        return 2;
    }
    player->step = 2;
    return 1;
}

u8 Sub_08037A30(struct Player *player)
{
    if (!(Sub_0802FAB4(player) & 1))
    {
        player->unk108 = player->speed.x.raw;
        player->step = 3;
    }
    else
    {
        player->speed.x.raw = 0;
        Sub_0802FF2C(player, 0, 0);
    }
    return 0;
}

u8 Sub_08037A74(struct Player *player)
{
    struct Arr4x4 table = gUnk_082AE1E8;
    s32 val;

    val = Sub_0802F398(player);
    if (val == 0)
    {
        player->speed.x.raw = 0;
        Sub_08017734(player);
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    val = Sub_08037908(player);
    if (val == 0)
    {
        player->speed.x.raw = 0;
        Sub_0802FF2C(player, 0, 0);
        return 2;
    }
    player->speed.x.raw = table.v[player->unk0FC][player->unk100];
    val = Sub_0802FAB4(player);
    if (val & 1)
    {
        player->speed.x.raw = 0;
        Sub_0802FF2C(player, 0, 0);
    }
    else
    {
        player->unk100++;
        if (player->unk100 > 3)
        {
            player->speed.x.raw = player->unk108;
            player->step = 4;
        }
    }
    return 0;
}

u8 Sub_08037B30(struct Player *player)
{
    player->unk100 = 1;
    player->unk104 = 0;
    player->step = 5;
    return 1;
}

u8 Sub_08037B50(struct Player *player)
{
    if (!Sub_0802F398(player))
    {
        player->speed.x.raw = 0;
        Sub_08017734(player);
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    if (!Sub_08037908(player))
    {
        player->speed.x.raw = 0;
        Sub_0802FF2C(player, 0, 0);
        return 2;
    }
    player->speed.x.raw = 0;
    Sub_0802FAB4(player);
    player->speed.x.raw = player->unk108;
    player->unk148.x = player->unk100;
    player->unk100 ^= 1;
    player->unk104++;
    if (player->unk104 > 4)
    {
        player->unk148.x = 0;
        player->step = 1;
    }
    return 0;
}

u8 Sub_08037BE4(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_082AE240);
}

u8 Sub_08037BF8(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08011988(player, 0, 0);
    player->unk074 = 0;
    player->speed.x.raw = 0;
    player->speed.y.raw = 0;
    player->step = 1;
    Sub_08017734(player);
    if (Sub_080119C8(player) == 2)
        Sub_080213F4(player, 36);
    else
        Sub_080213F4(player, 37);
    if (Sub_08011A48(player, 1) == 0)
    {
        Sub_0802A0B0(38);
        Sub_08029E54(0xEF);
    }
    return 1;
}

u8 Sub_08037C64(struct Player *player)
{
    if (!Sub_08037D04(player))
    {
        Sub_0802FF2C(player, 0, 0);
        return 2;
    }
    if (!Sub_0802F398(player))
    {
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    if (Sub_08017800(player) != 0)
    {
        Sub_080119D0(player, -1);
        Sub_0802FF2C(player, 0, 0);
        return 2;
    }
    if (Sub_080304D8(player) == TRUE)
    {
        Sub_0802FF2C(player, 3, 0);
        return 2;
    }
    if (player->unk002 & 0xF0)
    {
        Sub_0802FF2C(player, 0, 0);
        return 2;
    }
    if (Sub_08011A48(player, 1) == 0)
    {
        if (Sub_0803052C(player) == TRUE)
        {
            Sub_0802FF2C(player, 14, 0);
            return 2;
        }
    }
    else
    {
        if (Sub_08083858(player) == TRUE)
        {
            Sub_0802FF2C(player, 31, 0);
            return 2;
        }
    }
    Sub_0802FAB4(player);
    return 0;
}

bool32 Sub_08037D04(struct Player *player)
{
    struct MapRect rect;
    s32 kind;
    s32 halfW;

    Sub_0802F8C4(player, &rect);
    rect.top = rect.bottom;
    rect.bottom += 2;
    halfW = (rect.right - rect.left) >> 1;
    if (Sub_080119C8(player) == 2)
        rect.right = rect.left + halfW;
    else
        rect.left = rect.right - halfW;
    if (Sub_0802ECC0(player, &rect, &kind) == TRUE)
        return FALSE;
    kind = Sub_0800D0E0(player->room, rect.top - 1, &rect);
    if (kind == TRUE)
        return FALSE;
    kind = Sub_0802F178(player, &rect);
    if (kind == TRUE)
        return FALSE;
    kind = Sub_0802F488(player);
    if (kind == TRUE)
        return FALSE;
    return TRUE;
}

u8 Sub_08037D90(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_082AE248);
}

u8 Sub_08037DA4(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08011988(player, 1, 0);
    player->unk074 = 0;
    player->speed.x.raw = 0;
    player->speed.y.raw = 0;
    Sub_08017734(player);
    player->step = 1;
    return 1;
}

u8 Sub_08037DD8(struct Player *player)
{
    s32 drill;

    drill = Sub_08017800(player);
    if (drill == 1)
    {
        if (player->unk008 != -1)
            Sub_08011998(player, player->unk008);
        player->unk054 = Sub_08030570(Sub_080119C8(player), player->unk008);
        Sub_08017884(player, 3);
    }
    if (drill == 2 && Sub_080213E8(player) == 1)
        Sub_08017884(player, 2);
    if (drill == 0)
    {
        s32 dir = player->unk008;

        if (dir != -1)
            Sub_08011998(player, dir);
        if (player->unk008 != -1)
            Sub_080213F4(player, Sub_08021030(Sub_080119C8(player)));
        else
            Sub_080213F4(player, Sub_08020F5C(Sub_080119C8(player)));
    }
    else
    {
        s32 dir = Sub_080119D4(player);

        Sub_080213F4(player, Sub_080210DC(dir, Sub_080119C8(player)));
    }
    Sub_0802FE5C(player, &player->unk0FC);
    drill = Sub_0802FAB4(player);
    if (drill & 2)
        player->speed.y.raw = 0;
    return 0;
}

u8 Sub_08037EB8(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_082AE250);
}

u8 Sub_08037ECC(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08011988(player, 0, 0);
    Sub_08017734(player);
    player->unk074 = 0;
    player->speed.x.raw = 0;
    player->speed.y.raw = 0;
    player->step = 1;
    return 1;
}

u8 Sub_08037F00(struct Player *player)
{
    s32 drill;

    drill = Sub_08017800(player);
    if (drill == 1)
    {
        Sub_080119D0(player, Sub_080119C8(player));
        Sub_08017884(player, 3);
    }
    if (drill == 2 && Sub_080213E8(player) == 1)
        Sub_08017884(player, 2);
    if (drill != 0)
    {
        if (Sub_080119D4(player) == 2)
            Sub_080213F4(player, 42);
        else
            Sub_080213F4(player, 43);
    }
    else
    {
        if (Sub_080119C8(player) == 2)
            Sub_080213F4(player, 80);
        else
            Sub_080213F4(player, 81);
    }
    return 0;
}

u8 Sub_08037F84(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_082AE258);
}

u8 Sub_08037F98(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08011988(player, 0, 0);
    Sub_08017734(player);
    player->unk074 = 0;
    player->speed.x.raw = 0;
    player->speed.y.raw = 0;
    player->step = 1;
    return 1;
}

u8 Sub_08037FCC(struct Player *player)
{
    s32 drill;
    s32 facing;

    drill = Sub_08017800(player);
    if (drill == 1)
    {
        Sub_080119D0(player, 0);
        Sub_08017884(player, 3);
    }
    if (drill == 2 && Sub_080213E8(player) == 1)
        Sub_08017884(player, 2);
    facing = Sub_080119C8(player);
    if (drill != 0)
    {
        if (facing == 2)
            drill = 0xB8;
        else
            drill = 0xBA;
    }
    else
    {
        if (facing == 2)
            drill = 0xB9;
        else
            drill = 0xBB;
    }
    Sub_080213F4(player, drill);
    return 0;
}

u8 Sub_08038030(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_082AE260);
}

void Sub_08038044(struct Player *player)
{
    player->unk14C = 0;
    player->unk14E = 0;
    Sub_08011A1C(player, 3);
}

u8 Sub_08038064(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08011988(player, 0, 0);
    Sub_08011A1C(player, 2);
    Sub_08029E54(0xEC);
    player->unk0FC = -1;
    player->unk14C = 0;
    player->unk14E = 0;
    player->unk150 = 0;
    player->unk152 = 0;
    if (Sub_0802FF0C(player) == 0)
        player->step = 2;
    else
        player->step = 1;
    return 1;
}

u8 Sub_080380C8(struct Player *player)
{
    if (!Sub_0802F398(player))
    {
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    Sub_0803210C(player);
    Sub_0802FAB4(player);
    player->speed.x.raw = 0;
    if (Sub_0802FD98(player) == 0)
        player->step = 2;
    if (Sub_080119C8(player) == 2)
        Sub_080213F4(player, 44);
    else
        Sub_080213F4(player, 45);
    return 0;
}

u8 Sub_0803812C(struct Player *player)
{
    player->unk074 = 0;
    player->speed.x.raw = 0;
    player->speed.y.raw = 0;
    player->unk0FC = -1;
    player->step = 3;
    return 1;
}

u8 Sub_08038154(struct Player *player)
{
    if (!Sub_0802F398(player))
    {
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    if (Sub_08017800(player) != 0)
    {
        Sub_0802FF2C(player, 0, 0);
        return 2;
    }
    if (Sub_080304D8(player) == TRUE)
    {
        Sub_0802FF2C(player, 3, 0);
        return 2;
    }
    if (Sub_08011A04(player, Sub_0803056C(player)) == 0)
    {
        Sub_0802FF2C(player, 0, 0);
        return 2;
    }
    if (player->unk00C == 0)
        player->step = 4;
    else if (player->unk00C == 1)
        player->step = 5;
    else
        player->step = 6;
    return 1;
}

u8 Sub_080381C4(struct Player *player)
{
    s32 anim;

    if (player->unk0FC != 0)
        Sub_08029E54(0x5C);
    player->unk0FC = 0;
    player->unk100++;
    anim = (Sub_080119C8(player) == 2) ? 46 : 47;
    Sub_080213F4(player, anim);
    Sub_0802FAB4(player);
    if (player->unk100 <= 14)
        return 0;
    player->unk100 = 15;
    player->step = 7;
    return 1;
}

u8 Sub_0803821C(struct Player *player)
{
    s32 anim;

    if (player->unk0FC != 1)
        Sub_08029E54(0x5C);
    player->unk0FC = 1;
    player->unk100++;
    anim = (Sub_080119C8(player) == 2) ? 48 : 49;
    Sub_080213F4(player, anim);
    Sub_0802FAB4(player);
    if (player->unk100 <= 14)
        return 0;
    player->unk100 = 15;
    player->step = 7;
    return 1;
}

u8 Sub_08038274(struct Player *player)
{
    s32 facing;
    s32 anim;

    facing = Sub_080119C8(player);
    player->unk0FC = -1;
    if (player->unk152 == 0)
    {
        player->unk14E = 0;
        player->unk100 = 0;
        if (facing == 2)
        {
            anim = 44;
            if (player->unk008 == 2)
                anim = 155;
            else if (player->unk008 == 3)
                anim = 153;
        }
        else
        {
            anim = 45;
            if (player->unk008 == 3)
                anim = 156;
            else if (player->unk008 == 2)
                anim = 154;
        }
    }
    else if (player->unk152 > 0)
    {
        s32 rest;

        player->unk14E = -2;
        rest = player->unk152;
        anim = rest + player->unk14E;
        if (anim < 0)
            player->unk14E = rest;
        anim = (facing == 2) ? 48 : 49;
    }
    else
    {
        player->unk14E = 2;
        anim = player->unk152 + player->unk14E;
        if (anim > 0)
            player->unk14E = 2 - anim;
        anim = (facing == 2) ? 46 : 47;
    }
    if (Sub_08031120(player) != anim)
        Sub_08029E54(0x5C);
    Sub_080213F4(player, anim);
    Sub_0802FAB4(player);
    player->step = 3;
    return 0;
}

u8 Sub_08038350(struct Player *player)
{
    player->unk14E = 2;
    if (player->unk0FC == 0)
        player->unk14E = -player->unk14E;
    player->step = 3;
    return 0;
}

u8 Sub_08038378(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_082AE280);
}

u8 Sub_0803838C(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08011988(player, 0, 0);
    player->unk074 = 0;
    player->speed.y.raw = 0;
    player->step = 1;
    return 1;
}

u8 Sub_080383B4(struct Player *player)
{
    s32 val;

    val = Sub_08017800(player);
    if (val == 4)
    {
        Sub_08017884(player, 4);
        Sub_0802FF2C(player, 7, 0);
        return 2;
    }
    if (val == 5)
    {
        Sub_08017884(player, 6);
        Sub_0802FF2C(player, 3, 0);
        return 2;
    }
    if (player->unk002 & 0x80)
        Sub_08017734(player);
    if (val != 3)
    {
        Sub_0802FF2C(player, 1, 0);
        return 2;
    }
    if (Sub_080358DC(player) == 2)
    {
        Sub_0802FF2C(player, 4, 0);
        return 2;
    }
    if (Sub_08056D50(player) == TRUE)
    {
        Sub_0802FF2C(player, 17, 0);
        return 2;
    }
    val = Sub_080119D4(player);
    if (val != 2 && val != 3)
    {
        Sub_0802FF2C(player, 1, 0);
        return 2;
    }
    if (Sub_08011978(player, 0x9B) != 0)
    {
        Sub_0802FF2C(player, 1, 0);
        return 2;
    }
    if (Sub_08038614(player, val) == TRUE)
    {
        if ((val == 2 && player->unk008 != 3) || (val == 3 && player->unk008 != 2))
        {
            Sub_0802FF2C(player, 1, 0);
            return 2;
        }
    }
    val = Sub_0802F804(player);
    if (val != 2 && val != 3 && Sub_08037908(player) == TRUE)
    {
        Sub_0802FF2C(player, 10, 0);
        return 2;
    }
    if (Sub_080358DC(player) == 2)
    {
        Sub_0802FF2C(player, 4, 0);
        return 2;
    }
    if (!Sub_0802F398(player))
    {
        Sub_08017734(player);
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    player->step = 2;
    return 1;
}

u8 Sub_080384C0(struct Player *player)
{
    s32 dir;
    s32 moveDir;
    s32 anim;
    s32 interval;

    dir = Sub_080119D8(player);
    if (player->unk008 == -1)
    {
        Sub_0803210C(player);
    }
    else if (player->unk204 == 132 || player->unk204 == 133
             || player->unk204 == 124 || player->unk204 == 125
             || player->unk204 == 126 || player->unk204 == 127
             || player->unk204 == 128 || player->unk204 == 129)
    {
        Sub_0803215C(player, player->unk008, 0x10000);
        player->unk074 = 0;
    }
    else if (dir != player->unk008)
    {
        Sub_080321EC(player, player->unk008, 0x10000);
    }
    else
    {
        Sub_080321EC(player, dir, 0x20000);
    }
    anim = Sub_0802FAB4(player);
    if (anim & 1)
        player->speed.x.raw = 0;
    moveDir = player->unk008;
    if (moveDir == -1)
        moveDir = Sub_080119C8(player);
    if (dir == 2)
    {
        if (moveDir == 2)
        {
            anim = 50;
            interval = 13;
        }
        else
        {
            anim = 52;
            interval = 16;
        }
    }
    else
    {
        if (moveDir == 3)
        {
            anim = 51;
            interval = 13;
        }
        else
        {
            anim = 53;
            interval = 16;
        }
    }
    Sub_080213F4(player, anim);
    Sub_08038648(player, interval);
    if (Sub_0802FD98(player) == 0)
        Sub_0802FF2C(player, 0, 0);
    else
        player->step = 1;
    return 0;
}

bool32 Sub_080385B0(struct Player *player)
{
    s32 dir;

    if (Sub_08017800(player) != 3)
        return FALSE;
    dir = Sub_080119D4(player);
    if (dir != 2 && dir != 3)
        return FALSE;
    if (Sub_08011978(player, 0x9B) != 0)
        return FALSE;
    if (Sub_08038614(player, dir) == TRUE)
    {
        if (dir == 2 && player->unk008 != 3)
            return FALSE;
        if (dir == 3 && player->unk008 != 2)
            return FALSE;
    }
    if (player->unk008 == -1 && Sub_0802FD98(player) == 0)
        return FALSE;
    return TRUE;
}

bool32 Sub_08038614(struct Player *player, s32 dir)
{
    s32 val;

    if (Sub_08011978(player, 4) == 0)
        return FALSE;
    if (Sub_08011978(player, 0x100) != 0)
        return FALSE;
    val = Sub_0802F804(player);
    if (val == 2 || val == 3)
        return FALSE;
    return TRUE;
}

void Sub_08038648(struct Player *player, s32 arg1)
{
    if (Sub_08011B74(player) == TRUE)
        return;
    if (player->unk0F4 == 0)
        Sub_08011B28();
    player->unk0F4++;
    if (player->unk0F4 >= arg1)
        player->unk0F4 = 0;
}
