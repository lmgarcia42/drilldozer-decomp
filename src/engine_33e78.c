#include "engine_33e78.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
void Sub_08011988(struct Player *player, s32 arg1, s32 arg2);
s32 Sub_080119C8(struct Player *player);                                // Facing direction
void Sub_080119D0(struct Player *player, s32 dir);
s32 Sub_080119D4(struct Player *player);
void Sub_08011A64(struct Player *player, s32 arg);
void Sub_08011A6C(struct Player *player, s32 arg);
s32 Sub_08017800(struct Player *player);
void Sub_08017884(struct Player *player, s32 animState);
void Sub_08017E00(struct Room *room, s32 arg);
void Sub_08020F44(struct Player *player);
void Sub_0802196C(s32 paletteId);
u8 Sub_0802E4B8(struct Player *player, const PlayerStepFunc *steps);
void Sub_0802FD6C(struct Player *player);
void Sub_080302C0(struct Player *player, const struct MapOffset *step); // Move
struct PlatformRider *Sub_080305B8(struct Player *player);
s32 Sub_08035C70(struct Player *player, s32 dir, s32 backwards, const struct MapOffset *pos, struct MapOffset *step);
s32 Sub_08035E74(struct Player *player);
void Sub_08035EAC(struct Player *player);
void Sub_08035EC8(struct Player *player);
void Sub_08035F9C(struct Player *player);
void Sub_080360A0(struct Player *player, s32 backwards);
s32 Sub_080360A8(s32 facing, s32 dir);
void Sub_0803611C(struct Player *player);
void Sub_08036234(struct Player *player, struct MapOffset *out);        // Center of the player
void Sub_08036258(s32 dir, s32 backwards, s16 speed, struct MapOffset *out);
void Sub_080362B0(struct Player *player, s32 backwards, s32 gear, const struct MapOffset *step);
void Sub_08036308(struct Player *player);
s32 Sub_08036364(struct Player *player);
void Sub_08036414(struct Player *player, s32 arg);
void Sub_08036450(struct Player *player, s32 moving);
void Sub_0803649C(struct Player *player, s32 arg);
s32 Sub_080364EC(struct Player *player);
s32 Sub_08036520(struct Player *player);
void Sub_08056150(struct PlatformRider *rider, s32 arg1, s32 arg2, s32 arg3);
void Sub_080B34A0(struct Player *player, s32 arg);

u8 Sub_08033E78(struct Player *player)
{
    return Sub_0802E4B8(player, gPlayerTunnelSteps);
}

void Sub_08033E8C(struct Player *player)
{
    Sub_08056150(Sub_080305B8(player), 0, 5, 0);
    Sub_08035EC8(player);
    Sub_08017E00(player->room, 2);
    Sub_08020F44(player);
    Sub_080B34A0(player, 0);
    Sub_08011A6C(player, 9);
}

s32 Sub_08033EC8(struct Player *player)
{
    s32 kind;

    Sub_0802FD6C(player);
    Sub_08011988(player, 3, 0);
    Sub_08011A64(player, 9);
    Sub_08056150(Sub_080305B8(player), 0, 4, 0);
    Sub_080119D0(player, player->tunnelDir);
    Sub_08036308(player);
    Sub_0803649C(player, 0);
    player->sliding = 0;
    if (player->state != 4)
    {
        kind = Sub_080360A8(Sub_080119C8(player), Sub_080119D4(player));
        player->unk0A0 = gUnk_082ADBDC[kind];
        Sub_0802196C(kind);
        Sub_08036414(player, gUnk_08398160[kind].size >> 8);
        Sub_08035EAC(player);
    }
    Sub_080360A0(player, 0);
    Sub_0803611C(player);
    player->step = gUnk_082ADAA8[player->tunnelDir];
    return STATE_NEXT;
}

// Lines the player up with the middle of the tunnel
s32 Sub_08033F88(struct Player *player)
{
    struct MapOffset pos;
    struct MapOffset step;
    struct MapOffset center;
    s16 speed;

    if (Sub_08017800(player) == 1)
        Sub_08017884(player, 2);
    step.x = 0;
    step.y = 0;
    center.x = player->tunnelEntry.left + TUNNEL_CENTER;
    Sub_08036234(player, &pos);
    if (pos.x == center.x)
    {
        Sub_08035F9C(player);
        player->step = 2;
        return STATE_NEXT;
    }
    speed = TUNNEL_SPEED;
    if (pos.x > center.x)
    {
        step.x = -speed;
        if (pos.x + step.x < center.x)
            step.x = center.x - pos.x;
    }
    else if (pos.x < center.x)
    {
        step.x = speed;
        if (pos.x + step.x > center.x)
            step.x = center.x - pos.x;
    }
    Sub_080302C0(player, &step);
    pos.x += step.x;
    if (pos.x == center.x)
    {
        Sub_08035F9C(player);
        player->step = 2;
    }
    Sub_08036450(player, 1);
    return STATE_WAIT;
}

s32 Sub_08034084(struct Player *player)
{
    struct MapOffset pos;
    struct MapOffset step;
    struct MapOffset center;
    s32 speed;

    if (Sub_08017800(player) == 1)
        Sub_08017884(player, 2);
    step.x = 0;
    step.y = 0;
    center.y = player->tunnelEntry.top + TUNNEL_CENTER;
    Sub_08036234(player, &pos);
    speed = Sub_080364EC(player);
    Sub_08036258(player->tunnelDir, 0, speed, &step);
    switch (Sub_08035C70(player, player->tunnelDir, 0, &pos, &step))
    {
    case 2:
        player->step = 17;
        return STATE_NEXT;
    case 3:
        player->step = 9;
        return STATE_NEXT;
    }
    pos.x += step.x;
    pos.y += step.y;
    Sub_080302C0(player, &step);
    Sub_080362B0(player, 0, Sub_08036364(player), &step);
    if (player->tunnelDir == DIR_UP)
    {
        if (pos.y <= center.y)
        {
            Sub_080B34A0(player, 7);
            player->step = 5;
        }
    }
    else
    {
        if (pos.y >= center.y)
        {
            Sub_080B34A0(player, 7);
            player->step = 5;
        }
    }
    Sub_08036450(player, 1);
    return STATE_WAIT;
}

s32 Sub_0803417C(struct Player *player)
{
    struct MapOffset pos;
    struct MapOffset step;
    struct MapOffset center;
    s16 speed;

    if (Sub_08017800(player) == 1)
        Sub_08017884(player, 2);
    step.x = 0;
    step.y = 0;
    center.y = player->tunnelEntry.top + TUNNEL_CENTER;
    Sub_08036234(player, &pos);
    if (pos.y == center.y)
    {
        Sub_08035F9C(player);
        player->step = 4;
        return STATE_NEXT;
    }
    speed = TUNNEL_SPEED;
    if (pos.y > center.y)
    {
        step.y = -speed;
        if (pos.y + step.y < center.y)
            step.y = center.y - pos.y;
    }
    else if (pos.y < center.y)
    {
        step.y = speed;
        if (pos.y + step.y > center.y)
            step.y = center.y - pos.y;
    }
    Sub_080302C0(player, &step);
    pos.y += step.y;
    if (pos.y == center.y)
    {
        Sub_08035F9C(player);
        player->step = 4;
    }
    Sub_08036450(player, 1);
    return STATE_WAIT;
}

s32 Sub_0803426C(struct Player *player)
{
    struct MapOffset pos;
    struct MapOffset step;
    struct MapOffset center;
    s32 speed;

    if (Sub_08017800(player) == 1)
        Sub_08017884(player, 2);
    step.x = 0;
    step.y = 0;
    center.x = player->tunnelEntry.left + TUNNEL_CENTER;
    Sub_08036234(player, &pos);
    speed = Sub_080364EC(player);
    Sub_08036258(player->tunnelDir, 0, speed, &step);
    switch (Sub_08035C70(player, player->tunnelDir, 0, &pos, &step))
    {
    case 2:
        player->step = 17;
        return STATE_NEXT;
    case 3:
        player->step = 9;
        return STATE_NEXT;
    }
    pos.x += step.x;
    pos.y += step.y;
    Sub_080302C0(player, &step);
    Sub_080362B0(player, 0, Sub_08036364(player), &step);
    if (player->tunnelDir == DIR_LEFT)
    {
        if (pos.x <= center.x)
        {
            Sub_080B34A0(player, 7);
            player->step = 5;
        }
    }
    else
    {
        if (pos.x >= center.x)
        {
            Sub_080B34A0(player, 7);
            player->step = 5;
        }
    }
    Sub_08036450(player, 1);
    return STATE_WAIT;
}

s32 Sub_08034364(struct Player *player)
{
    struct MapOffset pos;
    struct MapOffset step;
    s32 backwards;
    s32 dir;

    if (Sub_08017800(player) == 1)
        Sub_08017884(player, 2);
    backwards = Sub_08035E74(player);
    if (backwards == 2)
    {
        if (Sub_08036520(player) == 0)
        {
            player->step = 6;
            return STATE_NEXT;
        }
        backwards = player->tunnelBackwards;
    }
    dir = Sub_080119D4(player);
    Sub_08036234(player, &pos);
    Sub_08036258(dir, backwards, Sub_08036520(player), &step);
    switch (Sub_08035C70(player, dir, backwards, &pos, &step))
    {
    case 0:
        gUnk_03005448 = 0;
        player->step = 6;
        break;
    case 1:
        if (backwards == 0)
            player->step = 7;
        else
            player->step = 8;
        break;
    case 2:
        gUnk_03005448 = 1;
        player->step = 17;
        break;
    case 3:
        gUnk_03005448 = 2;
        if (backwards == 0)
            player->step = 9;
        else
            player->step = 10;
        break;
    case 4:
        if (backwards == 0)
            player->step = 11;
        else
            player->step = 14;
        break;
    }
    return STATE_NEXT;
}

s32 Sub_08034454(struct Player *player)
{
    Sub_08036308(player);
    Sub_0803649C(player, 0);
    Sub_08036450(player, 0);
    player->unk0C4 = 0;
    player->step = 5;
    return STATE_WAIT;
}
