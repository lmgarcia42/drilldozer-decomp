#include "engine_560b0.h"

// Two more player states: a hop straight up (0x080577FC) and a dash to the
// side the player is drilling in (0x08057AA0).

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern u32 Sub_08011978(struct Player *player, u32 events);
extern void Sub_08011988(struct Player *player, u32 val5C, u32 val60);
extern void Sub_08011998(struct Player *player, u32 val);
extern u32 Sub_080119C8(struct Player *player);
extern void Sub_080119D0(struct Player *player, u32 val);
extern u32 Sub_080119D8(struct Player *player);
extern void Sub_08011A64(struct Player *player, u32 flags);
extern void Sub_08011A6C(struct Player *player, u32 flags);
extern void Sub_08017734(struct Player *player);
extern s32 Sub_080177BC(struct Player *player);
extern s32 Sub_08017800(struct Player *player);
extern void Sub_08017884(struct Player *player, s32 mode);
extern u8 Sub_080213E8(struct Player *player);
extern void Sub_080213F4(struct Player *player, s32 anim);
extern bool32 Sub_0802E4B8(struct Player *player, const PlayerStepFunc *steps);
extern bool32 Sub_0802EC54(struct Player *player, struct FixedVec *out);
extern bool32 Sub_0802F398(struct Player *player);
extern bool32 Sub_0802F4E8(struct Player *player, const struct MapRect *rect);
extern void Sub_0802F8C4(struct Player *player, struct MapRect *out);
extern u32 Sub_0802FAB4(struct Player *player);
extern void Sub_0802FD6C(struct Player *player);
extern void Sub_0802FF2C(struct Player *player, s32 state, s32 step);
extern void Sub_08030154(struct Player *player);
extern struct PlatformRider *Sub_080305B8(struct Player *player);
extern void Sub_08032248(struct Player *player, s32 dir);
extern s32 Sub_080358DC(struct Player *player);
extern void Sub_0807F194(struct Room *room, s32 dir);

// ---------------------------------------------------------------- Hop

// 0x080577FC
u8 Sub_080577FC(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_08304BB4);
}

// 0x08057810
void Sub_08057810(struct Player *player)
{
    struct PlatformRider *attach = Sub_080305B8(player);

    if (Sub_080560D4(attach) == 4)
        Sub_08056150(attach, NULL, 5, NULL);
    Sub_08011A6C(player, 9);
}

// 0x0805783C
s32 Sub_0805783C(struct Player *player)
{
    struct PlatformRider *attach;

    Sub_0802FD6C(player);
    Sub_08030154(player);
    Sub_08011988(player, 1, 0);
    Sub_080119D0(player, 1);
    Sub_08011A64(player, 1);
    attach = Sub_080305B8(player);
    if (Sub_080560D8(attach) != NULL && Sub_080560D4(attach) != 1)
    {
        Sub_08056150(attach, NULL, 4, NULL);
        Sub_08011A64(player, 8);
    }
    player->unk074 = 0;
    player->speed.x.fixed = 0;
    player->speed.y.fixed = 0;
    if (Sub_0802F398(player) == 0)
    {
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }
    player->step = 1;
    return 1;
}

// 0x080578C8
s32 Sub_080578C8(struct Player *player)
{
    s32 drillState = Sub_08017800(player);

    if (drillState == 1)
    {
        if (player->dirX != -1)
            Sub_08011998(player, player->dirX);
        player->unk054 = drillState;
        Sub_08017884(player, 3);
    }
    player->step = 2;
    return 1;
}

// 0x080578FC
s32 Sub_080578FC(struct Player *player)
{
    struct FixedVec push;
    s32 res;

    if (player->dirX != -1)
        Sub_08032248(player, player->dirX);
    res = Sub_080119C8(player) == 2 ? 0x14 : 0x15;
    Sub_080213F4(player, res);
    player->speed.y.part.pixel = gUnk_08304B98[player->timer];
    player->timer++;
    if (player->speed.y.part.pixel <= 0 && Sub_0802EC54(player, &push) == 1 && player->speed.y.fixed >= push.y.fixed)
    {
        player->speed.y.fixed = 0;
        Sub_08017734(player);
        Sub_0802FF2C(player, 2, 0);
        return 2;
    }

    res = Sub_0802FAB4(player);
    player->unk100 -= player->speed.y.part.pixel;
    if (res & 1)
        player->speed.x.fixed = 0;
    if (res & 2)
    {
        if (Sub_08057A6C(player, &player->unk100) == 0)
        {
            player->speed.y.part.pixel = ~player->speed.y.part.pixel;
            Sub_08017734(player);
            res = Sub_080119C8(player) == 2 ? 0xE : 0xF;
            Sub_080213F4(player, res);
            Sub_0802FF2C(player, 2, 0);
        }
        else
        {
            player->speed.y.part.pixel = ~player->speed.y.part.pixel;
            Sub_080119D0(player, 1);
            Sub_08017884(player, 2);
            Sub_0802FF2C(player, 2, 0);
            return 0;
        }
    }
    else if (player->timer > 6)
    {
        Sub_080119D0(player, 1);
        Sub_08017884(player, 2);
        Sub_0802FF2C(player, 2, 0);
    }
    return 0;
}

// 0x08057A38
bool32 Sub_08057A38(struct Player *player)
{
    struct MapRect rect;

    Sub_0802F8C4(player, &rect);
    rect.top -= 2;
    rect.bottom = rect.top + 2;
    if (Sub_0802F4E8(player, &rect) != 0)
        return FALSE;
    return TRUE;
}

// 0x08057A6C
bool32 Sub_08057A6C(struct Player *player, const s32 *height)
{
    struct MapRect rect;

    Sub_0802F8C4(player, &rect);
    if (*height >= 31 - (rect.bottom - rect.top))
        return TRUE;
    return FALSE;
}

// ---------------------------------------------------------------- Dash

// 0x08057AA0
u8 Sub_08057AA0(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_08304BDC);
}

// 0x08057AB4
void Sub_08057AB4(struct Player *player)
{
    Sub_08011A6C(player, 1);
}

// 0x08057AC0
s32 Sub_08057AC0(struct Player *player)
{
    s32 lengths[3] = {4, 8, 13};
    struct MapOffset speeds[4] = {{0, 0}, {0, 0}, {-4, 0}, {4, 0}};
    s32 gear;

    Sub_0802FD6C(player);
    Sub_08030154(player);
    Sub_08011988(player, 1, 0);
    Sub_08011A64(player, 1);
    player->unk074 = 0;
    player->speed.x.fixed = 0;
    player->speed.y.fixed = 0;
    player->timer = Sub_080119D8(player);
    player->speed.x.part.pixel = speeds[player->timer].x;
    player->speed.y.part.pixel = speeds[player->timer].y;
    Sub_0807F194(player->room, player->timer);
    gear = Sub_080177BC(player);
    if (gear == 3)
        gear = 0;
    player->unk100 = lengths[gear];
    player->step = 1;
    return 1;
}

// 0x08057B70
s32 Sub_08057B70(struct Player *player)
{
    s32 drillState = Sub_08017800(player);

    if (drillState == 1)
    {
        if (player->dirY != -1)
            Sub_080119D0(player, player->dirY);
        else
            Sub_080119D0(player, player->timer);
        Sub_08017884(player, 3);
    }
    if (drillState == 2 && Sub_080213E8(player) == 1)
        Sub_08017884(player, 2);
    if (drillState == 3)
    {
        if (Sub_080358DC(player) == 2)
        {
            Sub_0802FF2C(player, 4, 0);
            return 2;
        }
        if (Sub_08056D50(player) == 1)
        {
            Sub_0802FF2C(player, 0x11, 0);
            return 2;
        }
        if (Sub_08056564(player) == 1)
        {
            Sub_0802FF2C(player, 0x10, 0);
            return 2;
        }
        if (Sub_08011978(player, 0xA8) != 0)
        {
            Sub_0802FF2C(player, 2, 0);
            player->speed.x.fixed = 0;
            return 2;
        }
    }
    player->step = 2;
    return 1;
}

// 0x08057C2C
s32 Sub_08057C2C(struct Player *player)
{
    s32 res = Sub_0802FAB4(player);

    if (res & 1)
    {
        player->speed.x.fixed = 0;
        Sub_0802FF2C(player, 2, 0);
    }
    else if (player->unk100 != 0)
    {
        player->unk100--;
    }
    else
    {
        if (player->timer == 2)
            player->speed.x.part.pixel += 2;
        else
            player->speed.x.part.pixel -= 2;
        if (player->speed.x.part.pixel == 0)
        {
            player->speed.x.fixed = 0;
            Sub_0802FF2C(player, 2, 0);
        }
    }

    res = Sub_08017800(player);
    if (res == 0)
    {
        if (Sub_080119C8(player) == 2)
            Sub_080213F4(player, 0xA);
        else
            Sub_080213F4(player, 0xB);
    }
    else
    {
        if (Sub_080119D8(player) == 2)
            Sub_080213F4(player, 0x16);
        else
            Sub_080213F4(player, 0x17);
    }
    player->step = 1;
    return 0;
}
