#include "engine_31054.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
s32 Sub_0800B524(struct Room *room);
struct Player *Sub_08011720(struct Room *room);
s32 Sub_08011934(struct Player *player);
s32 Sub_08011950(struct Player *player);
bool32 Sub_08011978(struct Player *player, s32 arg);
void Sub_08011988(struct Player *player, s32 arg1, s32 arg2);
void Sub_08011998(struct Player *player, s32 dir);
s32 Sub_080119C8(struct Player *player);                                // Facing direction
void Sub_080119D0(struct Player *player, s32 dir);
s32 Sub_080119D4(struct Player *player);
s32 Sub_080119D8(struct Player *player);
u16 Sub_08011A04(struct Player *player, s32 keys);
u32 Sub_08011A48(struct Player *player, u32 flags);
void Sub_08011A64(struct Player *player, s32 arg);
void Sub_08011A6C(struct Player *player, s32 arg);
void Sub_08011B28(void);
void Sub_08011B34(struct Player *player);
void Sub_08011B50(struct Player *player);
bool32 Sub_08011B74(struct Player *player);
void Sub_08017734(struct Player *player);
s32 Sub_08017800(struct Player *player);
void Sub_08017884(struct Player *player, s32 animState);
u8 Sub_08020F5C(s8 facing);
u8 Sub_08020F6C(s8 facing);
u8 Sub_08020F7C(s8 facing);
u32 Sub_08020FBC(s32 row, s32 column);
u8 Sub_08021050(struct Player *player, s8 facing);
u32 Sub_080210DC(s32 row, s32 column);
u8 Sub_08021108(s8 facing);
u8 Sub_08021118(s8 facing);
u8 Sub_08021128(s8 facing);
u8 Sub_08021138(u8 kind, s16 frame, s8 facing);
u8 Sub_080213C8(struct Player *player);
u8 Sub_080213E8(struct Player *player);
void Sub_080213F4(struct Player *player, s32 anim);
u8 Sub_0802E4B8(struct Player *player, const PlayerStepFunc *steps);
s32 Sub_0802F398(struct Player *player);
s32 Sub_0802F488(struct Player *player);
u32 Sub_0802FAB4(struct Player *player);                                // Move, returns the blocked axes
void Sub_0802FB14(struct Player *player, const struct PlayerVec *speed);
void Sub_0802FD6C(struct Player *player);
s32 Sub_0802FD98(struct Player *player);
void Sub_0802FDB4(struct Player *player);
void Sub_0802FE08(struct Player *player);
void Sub_0802FE5C(struct Player *player, s32 arg);
s32 Sub_0802FE7C(struct Player *player);
s32 Sub_0802FE9C(struct Player *player);
void Sub_0802FEE4(struct Player *player, s32 arg, s32 dir);
s32 Sub_0802FF0C(struct Player *player);
void Sub_0802FF2C(struct Player *player, s32 state, s32 step);          // Change state
s32 Sub_0802FF7C(struct Player *player);
void Sub_08030154(struct Player *player);
s32 Sub_080304D8(struct Player *player);
s32 Sub_08030504(struct Player *player);
s32 Sub_0803052C(struct Player *player);
s32 Sub_08030594(s32 facing, s32 direction);
void Sub_08030F20(struct Player *player, s32 anim, s32 arg);
s32 Sub_080358DC(struct Player *player);
s32 Sub_08036D44(struct Player *player);
u8 Sub_0803778C(struct Player *player);
s32 Sub_08037908(struct Player *player);
s32 Sub_08037D04(struct Player *player);
s32 Sub_080385B0(struct Player *player);
s32 Sub_08056564(struct Player *player);
s32 Sub_08056D50(struct Player *player);
s32 Sub_08057A38(struct Player *player);
void Sub_08075BC4(struct Player *player);
void Sub_0807F40C(struct Room *room, s32 arg1, s32 arg2);
void Sub_0807F458(struct Room *room);
void Sub_0807F588(struct Room *room, s32 arg);
s32 Sub_08083858(struct Player *player);
s32 Sub_0809AD7C(struct Player *player);
s32 Sub_0809B648(struct Player *player);

// ---------------------------------------------------------------- Animation requests

void Sub_08031054(struct Player *player, s32 anim)
{
    if (player->prevAnim == PLAYER_ANIM_UNSET)
        Sub_08030F20(player, anim, 1);
}

bool32 Sub_08031078(struct Player *player)
{
    if (player->anim != PLAYER_ANIM_NONE && player->anim != player->unk1F8)
        return TRUE;
    return FALSE;
}

void Sub_080310A0(struct Player *player)
{
    player->unk1FC = player->unk1F8;
    player->unk1F8 = player->anim;
    player->unk208 = player->prevAnim;
    player->prevAnim = PLAYER_ANIM_UNSET;
    player->unk20C = 0;
    player->anim = PLAYER_ANIM_NONE;
    player->unk210 = 0;
}

void Sub_080310E8(struct Player *player, s32 arg)
{
    Sub_080310A0(player);
    player->unk20C = arg;
}

s32 Sub_08031100(struct Player *player)
{
    if (Sub_08031078(player) == TRUE)
        return player->anim;
    return PLAYER_ANIM_NONE;
}

s32 Sub_08031120(struct Player *player)
{
    return player->unk1F8;
}

s32 Sub_0803112C(struct Player *player)
{
    return player->prevAnim;
}

const struct PlayerAnim *Sub_08031138(s32 anim)
{
    return gPlayerAnims[anim];
}

u32 Sub_08031148(struct Room *room, u32 mask)
{
    return Sub_08031138(Sub_08011720(room)->prevAnim)->flags & mask;
}

// ---------------------------------------------------------------- Standing

u8 Sub_08031168(struct Player *player)
{
    return Sub_0802E4B8(player, gPlayerStandSteps);
}

s32 Sub_0803117C(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08030154(player);
    player->unk05C = 0;
    player->sliding = 0;
    player->speedX.fixed = 0;
    player->speedY.fixed = 0;
    player->step = 1;
    if (Sub_08017800(player) != 0 && player->unk054 == 1)
        Sub_08017734(player);
    return STATE_NEXT;
}

s32 Sub_080311C0(struct Player *player)
{
    s32 drillState;
    u32 carrying;
    s32 facing;

    if (Sub_0802F398(player) == 0)
    {
        Sub_0802FF2C(player, 2, 0);
        return STATE_CHANGED;
    }
    carrying = Sub_08011A48(player, 0x20);
    drillState = Sub_08017800(player);
    if (drillState == 4)
    {
        if (Sub_08011950(player) == 1 || Sub_080119D8(player) == 0)
        {
            Sub_08017884(player, 5);
        }
        else
        {
            Sub_08017884(player, 4);
            Sub_0802FF2C(player, 7, 0);
            return STATE_CHANGED;
        }
    }
    if (drillState == 5)
    {
        Sub_08017884(player, 6);
        Sub_0802FF2C(player, 3, 0);
        return STATE_CHANGED;
    }
    if (drillState == 1)
    {
        if (player->crouching == 1)
        {
            if (Sub_0802F488(player) == 0 && Sub_08057A38(player) == 1)
            {
                Sub_0802FF2C(player, 19, 0);
                return STATE_CHANGED;
            }
            Sub_080119D0(player, DIR_DOWN);
            Sub_08017884(player, 1);
        }
        else
        {
            if (player->keysHeld & KEY_DPAD_UP)
                Sub_080119D0(player, DIR_UP);
            else
                Sub_080119D0(player, Sub_080119C8(player));
            Sub_08017884(player, 3);
        }
    }
    if (drillState == 2 && Sub_080213E8(player) == 1)
        Sub_08017884(player, 2);
    if (drillState == 3)
    {
        if (Sub_080358DC(player) == 2)
        {
            Sub_0802FF2C(player, 4, 0);
            return STATE_CHANGED;
        }
        if (Sub_08056D50(player) == 1)
        {
            Sub_0802FF2C(player, 17, 0);
            return STATE_CHANGED;
        }
        if (Sub_08037908(player) == 1)
        {
            Sub_0802FF2C(player, 10, 0);
            return STATE_CHANGED;
        }
        if (Sub_080385B0(player) == 1)
        {
            Sub_0802FF2C(player, 15, 0);
            return STATE_CHANGED;
        }
        if (Sub_08056564(player) == 1)
        {
            Sub_0802FF2C(player, 16, 0);
            return STATE_CHANGED;
        }
        if (player->keysHeld & KEY_DPAD_DOWN)
            Sub_08017734(player);
    }
    if (drillState == 0)
    {
        if (Sub_080304D8(player) == 1 && Sub_08011950(player) != 1)
        {
            Sub_0802FF2C(player, 3, 0);
            return STATE_CHANGED;
        }
        if (Sub_08011950(player) == 1)
        {
            if (Sub_08011A04(player, 0x80) == 0 && Sub_0802F488(player) == 0)
                player->crouching = 0;
            else if (Sub_08011A04(player, 0x20) != 0)
                Sub_08011998(player, DIR_LEFT);
            else if (Sub_08011A04(player, 0x10) != 0)
                Sub_08011998(player, DIR_RIGHT);
        }
        if (player->keysHeld & KEY_DPAD_DOWN)
            player->crouching = 1;
        if (Sub_0809AD7C(player) == 1)
        {
            Sub_0802FF2C(player, 36, 0);
            return STATE_CHANGED;
        }
        if (player->crouching != 1)
        {
            if (Sub_08011A04(player, 0xC0) == 0 && Sub_08011A04(player, 0x30) != 0)
            {
                Sub_0802FF2C(player, 1, 0);
                return STATE_CHANGED;
            }
            if (carrying)
            {
                if (Sub_0809B648(player) == 1)
                {
                    Sub_0802FF2C(player, 42, 0);
                    return STATE_CHANGED;
                }
            }
            else if (Sub_08011A48(player, 1) == 0)
            {
                if (Sub_0803052C(player) == 1)
                {
                    Sub_0802FF2C(player, 14, 0);
                    return STATE_CHANGED;
                }
            }
            else if (Sub_08083858(player) == 1)
            {
                Sub_0802FF2C(player, 31, 0);
                return STATE_CHANGED;
            }
        }
        if (!carrying && !(player->keysHeld & KEY_DPAD_ANY) && Sub_08037D04(player) == 1)
        {
            Sub_0802FF2C(player, 11, 0);
            return STATE_CHANGED;
        }
    }

    Sub_0802FAB4(player);
    if (Sub_0800B524(player->room) == 1)
        player->timer++;
    facing = Sub_080119C8(player);
    if (drillState == 0)
    {
        if (!carrying)
        {
            if (player->crouching == 1)
            {
                Sub_080213F4(player, Sub_08020F7C(facing));
                player->timer = 0;
            }
            else if (player->keysHeld & KEY_DPAD_UP)
            {
                Sub_080213F4(player, Sub_08020F6C(facing));
                player->timer = 0;
            }
            else if (player->timer > 13)
            {
                if (Sub_080119C8(player) == DIR_LEFT)
                    Sub_080213F4(player, 76);
                else
                    Sub_080213F4(player, 77);
            }
            else
            {
                Sub_080213F4(player, Sub_08020F5C(facing));
            }
        }
        else
        {
            if (player->crouching == 1)
                Sub_080213F4(player, gUnk_0827C93C[facing]);
            else
                Sub_080213F4(player, gUnk_0827C94C[facing]);
        }
    }
    else
    {
        Sub_080213F4(player, Sub_08020FBC(Sub_080119D4(player), Sub_080119C8(player)));
        player->timer = 0;
    }
    return STATE_WAIT;
}

// ---------------------------------------------------------------- Walking

u8 Sub_08031510(struct Player *player)
{
    return Sub_0802E4B8(player, gPlayerWalkSteps);
}

s32 Sub_08031524(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08011988(player, 0, 0);
    player->sliding = 0;
    player->speedY.fixed = 0;
    if (player->unk054 == 1)
        Sub_08017734(player);
    player->step = 1;
    if (player->state == 2 || player->state == 3)
        player->step = 4;
    return STATE_NEXT;
}

s32 Sub_08031568(struct Player *player)
{
    s32 drillState;
    u32 carrying;

    if (Sub_0802F398(player) == 0)
    {
        Sub_0802FF2C(player, 2, 0);
        return STATE_CHANGED;
    }
    drillState = Sub_08017800(player);
    if (drillState == 4)
    {
        if (Sub_08011950(player) == 1 || Sub_080119D8(player) == 0)
        {
            Sub_08017884(player, 5);
        }
        else
        {
            Sub_08017884(player, 4);
            Sub_0802FF2C(player, 7, 0);
            return STATE_CHANGED;
        }
    }
    if (drillState == 5)
    {
        Sub_08017884(player, 6);
        Sub_0802FF2C(player, 3, 0);
        return STATE_CHANGED;
    }
    if (drillState == 1)
    {
        if (player->crouching == 1)
        {
            if (Sub_08057A38(player) == 1)
            {
                Sub_0802FF2C(player, 19, 0);
                return STATE_CHANGED;
            }
            Sub_08017884(player, 1);
        }
        else
        {
            if (player->keysHeld & KEY_DPAD_UP)
                Sub_080119D0(player, DIR_UP);
            else
                Sub_080119D0(player, Sub_080119C8(player));
            Sub_08017884(player, 3);
        }
    }
    if (drillState == 2 && Sub_080213E8(player) == 1)
        Sub_08017884(player, 2);
    if (drillState == 3)
    {
        if (Sub_08011978(player, 184))
        {
            Sub_0802FF2C(player, 0, 0);
            return STATE_CHANGED;
        }
        if (Sub_080358DC(player) == 2)
        {
            Sub_0802FF2C(player, 4, 0);
            return STATE_CHANGED;
        }
        if (Sub_08056D50(player) == 1)
        {
            Sub_0802FF2C(player, 17, 0);
            return STATE_CHANGED;
        }
        if (Sub_08037908(player) == 1)
        {
            Sub_0802FF2C(player, 10, 0);
            return STATE_CHANGED;
        }
        if (Sub_080385B0(player) == 1)
        {
            Sub_0802FF2C(player, 15, 0);
            return STATE_CHANGED;
        }
        if (Sub_08056564(player) == 1)
        {
            Sub_0802FF2C(player, 16, 0);
            return STATE_CHANGED;
        }
        if (player->keysHeld & KEY_DPAD_DOWN)
            Sub_08017734(player);
    }
    carrying = Sub_08011A48(player, 0x20);
    if (drillState == 0)
    {
        if (Sub_080304D8(player) == 1)
        {
            Sub_0802FF2C(player, 3, 0);
            return STATE_CHANGED;
        }
        if (Sub_08011A04(player, 0x80) != 0)
        {
            player->crouching = 1;
            Sub_0802FF2C(player, 0, 0);
            return STATE_CHANGED;
        }
        if (carrying)
        {
            if (Sub_0809B648(player) == 1)
            {
                Sub_0802FF2C(player, 42, 0);
                return STATE_CHANGED;
            }
        }
        else if (Sub_08011A48(player, 1) == 0)
        {
            if (Sub_0803052C(player) == 1 && Sub_08011A04(player, 0xF0) == 0)
            {
                Sub_0802FF2C(player, 14, 0);
                return STATE_CHANGED;
            }
        }
        else if (Sub_08083858(player) == 1 && Sub_08011A04(player, 0xF0) == 0)
        {
            Sub_0802FF2C(player, 31, 0);
            return STATE_CHANGED;
        }
    }
    if (drillState == 0)
        player->step = 2;
    else
        player->step = 3;
    return STATE_NEXT;
}

s32 Sub_08031750(struct Player *player)
{
    s32 facing;

    if (player->dirY == DIR_UP)
    {
        Sub_0803210C(player);
        if (player->dirX != DIR_NONE)
            Sub_08011998(player, player->dirX);
    }
    else if (player->dirX == DIR_NONE)
    {
        if (Sub_0802FF0C(player) == 1)
        {
            player->sliding = 1;
            Sub_0803210C(player);
        }
        else
        {
            player->speedX.fixed = 0;
        }
    }
    else
    {
        Sub_08011998(player, player->dirX);
        Sub_08032238(player, player->dirX);
    }
    if (Sub_0802FAB4(player) & 1)
        player->speedX.fixed = 0;
    facing = Sub_080119C8(player);
    if (Sub_08011A48(player, 0x20) == 0)
    {
        if (player->dirY == DIR_UP)
            Sub_080213F4(player, Sub_08020F6C(facing));
        else
            Sub_080213F4(player, Sub_08021050(player, facing));
    }
    else
    {
        Sub_080213F4(player, gUnk_0827C95C[facing]);
    }
    if (player->dirY == DIR_NONE && player->dirX != DIR_NONE)
        player->step = 1;
    else
        Sub_08032134(player, 0, 1);
    Sub_08032410(player);
    return STATE_WAIT;
}

s32 Sub_08031840(struct Player *player)
{
    Sub_0803210C(player);
    if (Sub_0802FAB4(player) & 1)
        player->speedX.fixed = 0;
    Sub_080213F4(player, Sub_08020FBC(Sub_080119D4(player), Sub_080119C8(player)));
    Sub_08032134(player, 0, 1);
    return STATE_WAIT;
}

s32 Sub_08031890(struct Player *player)
{
    s32 facing;

    if (player->timer != 0 && Sub_080213C8(player) == 1)
    {
        Sub_0802FF2C(player, 0, 0);
        return STATE_CHANGED;
    }
    if (Sub_0802F398(player) == 0)
    {
        Sub_0802FF2C(player, 2, 0);
        return STATE_CHANGED;
    }
    if (Sub_0802FE7C(player) != 0 || Sub_08017800(player) != 0)
    {
        Sub_0802FD6C(player);
        player->step = 1;
        return STATE_NEXT;
    }
    if (Sub_080304D8(player) == 1)
    {
        Sub_0802FF2C(player, 3, 0);
        return STATE_CHANGED;
    }
    if (player->dirX != DIR_NONE || player->dirY != DIR_NONE)
    {
        Sub_0802FD6C(player);
        player->step = 1;
        return STATE_NEXT;
    }
    Sub_0802FAB4(player);
    facing = Sub_080119C8(player);
    if (player->timer == 0)
    {
        if (Sub_08011A48(player, 0x20) == 0)
        {
            if (facing == DIR_LEFT)
                Sub_080213F4(player, 16);
            else
                Sub_080213F4(player, 17);
        }
        else
        {
            Sub_080213F4(player, gUnk_0827C96C[facing]);
        }
        player->timer++;
    }
    return STATE_WAIT;
}

// ---------------------------------------------------------------- Falling

u8 Sub_08031968(struct Player *player)
{
    return Sub_0802E4B8(player, gPlayerFallSteps);
}

s32 Sub_0803197C(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08011988(player, 1, 0);
    player->sliding = 0;
    player->step = 2;
    return STATE_NEXT;
}

s32 Sub_080319A0(struct Player *player)
{
    s32 frames;

    Sub_0803197C(player);
    frames = -player->speedY.fixed;
    frames /= 0x18000;
    player->timer = frames;
    player->speedY.fixed = 0;
    return STATE_NEXT;
}

s32 Sub_080319CC(struct Player *player)
{
    s32 drillState = Sub_08017800(player);

    if (drillState == 1)
    {
        if (player->dirX != DIR_NONE)
            Sub_08011998(player, player->dirX);
        Sub_080119D0(player, Sub_08030594(Sub_080119C8(player), player->direction));
        Sub_08017884(player, 3);
    }
    if (drillState == 2 && Sub_080213E8(player) == 1)
        Sub_08017884(player, 2);
    if (drillState == 3)
    {
        if (Sub_080358DC(player) == 2)
        {
            Sub_0802FF2C(player, 4, 0);
            return STATE_CHANGED;
        }
        if (Sub_08056D50(player) == 1)
        {
            Sub_0802FF2C(player, 17, 0);
            return STATE_CHANGED;
        }
        if (Sub_08056564(player) == 1)
        {
            Sub_0802FF2C(player, 16, 0);
            return STATE_CHANGED;
        }
        if (Sub_08036D44(player) == 1)
        {
            Sub_0802FF2C(player, 5, 0);
            return STATE_CHANGED;
        }
        if (Sub_0803778C(player) == 1)
        {
            Sub_0802FF2C(player, 9, 0);
            return STATE_CHANGED;
        }
        if (player->timer != 0 && Sub_080119D8(player) == 0 && Sub_08011978(player, 127))
            player->timer = 0;
    }
    player->step = 3;
    return STATE_NEXT;
}

s32 Sub_08031AB0(struct Player *player)
{
    s32 result;
    s32 facing;
    s32 speedY;

    if (player->timer == 0)
        Sub_0802FE5C(player, 0);
    else
        player->timer--;
    result = Sub_08017800(player);
    if (player->dirX != DIR_NONE)
    {
        Sub_08032248(player, player->dirX);
        if (result == 0)
            Sub_08011998(player, player->dirX);
    }
    facing = Sub_080119C8(player);
    if (result == 0)
    {
        if (Sub_08011A48(player, 0x20) == 0)
        {
            if (player->speedY.part.pixel <= 0)
                Sub_080213F4(player, Sub_08021118(facing));
            else
                Sub_080213F4(player, Sub_08021128(facing));
        }
        else
        {
            if (player->speedY.part.pixel <= 0)
                Sub_080213F4(player, gUnk_0827C98C[facing]);
            else
                Sub_080213F4(player, gUnk_0827C99C[facing]);
        }
    }
    else
    {
        Sub_080213F4(player, Sub_080210DC(Sub_080119D4(player), Sub_080119C8(player)));
    }

    speedY = player->speedY.fixed;
    if (speedY >= 0 && player->speedY.part.pixel == 0)
        player->speedY.fixed = 0x10000;
    result = Sub_0802FAB4(player);
    player->speedY.fixed = speedY;
    if (result & 1)
        player->speedX.fixed = 0;
    if (result & 2)
    {
        if (player->timer == 0 && player->speedY.fixed >= 0)
        {
            Sub_08011B34(player);
            Sub_0807F588(player->room, 0);
            Sub_0802FF2C(player, 1, 0);
            if (Sub_08011934(player) == 1)
            {
                Sub_080213F4(player, Sub_08021138(player->jumpKind, player->timer, Sub_080119C8(player)));
                Sub_08017734(player);
            }
            return STATE_WAIT;
        }
        if (player->speedY.fixed < 0)
        {
            if (player->timer == 0)
            {
                result = -player->speedY.fixed;
                result /= 0x18000;
                player->timer = result;
            }
            player->speedY.fixed = 0;
        }
    }
    player->step = 2;
    return STATE_WAIT;
}

void Sub_08031C68(struct Player *player)
{
    Sub_0802FF2C(player, 2, 1);
}

// ---------------------------------------------------------------- Jumping

u8 Sub_08031C78(struct Player *player)
{
    return Sub_0802E4B8(player, gPlayerJumpSteps);
}

void Sub_08031C8C(struct Player *player)
{
    Sub_08011A6C(player, 1);
}

s32 Sub_08031C98(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08011988(player, 1, 0);
    Sub_08011A64(player, 1);
    player->speedY.fixed = 0;
    player->airTurn = 0;
    player->sliding = 0;
    player->step = 2;
    player->jumpKind = 0;
    if (Sub_08011A48(player, 1) != 0)
        player->jumpKind = 2;
    Sub_08011B50(player);
    return STATE_NEXT;
}

s32 Sub_08031CE4(struct Player *player)
{
    Sub_08031C98(player);
    player->step = 3;
    Sub_08011B50(player);
    Sub_0807F40C(player->room, 10, 16);
    return STATE_NEXT;
}

s32 Sub_08031D08(struct Player *player)
{
    s32 facing;
    struct PlayerVec speed;

    if (Sub_0802F398(player) == 0)
    {
        Sub_0802FF2C(player, 2, 0);
        return STATE_CHANGED;
    }
    player->timer++;
    if (player->jumpKind == 0 && Sub_08030504(player) == 0)
        player->jumpKind = 1;
    speed.x = 0;
    speed.y = 0;
    Sub_0802FB14(player, &speed);
    facing = Sub_080119C8(player);
    if (Sub_08011A48(player, 0x20) == 0)
        Sub_080213F4(player, Sub_08021108(facing));
    else
        Sub_080213F4(player, gUnk_0827C97C[facing]);
    if (player->timer > 1)
    {
        player->timer = 0;
        player->step = 3;
        Sub_0807F458(player->room);
    }
    return STATE_WAIT;
}

s32 Sub_08031DAC(struct Player *player)
{
    s32 result = Sub_08017800(player);

    if (result == 1)
    {
        if (player->dirX != DIR_NONE)
            Sub_08011998(player, player->dirX);
        Sub_080119D0(player, Sub_08030594(Sub_080119C8(player), player->direction));
        Sub_08017884(player, 3);
    }
    if (result == 2 && Sub_080213E8(player) == 1)
        Sub_08017884(player, 2);
    if (result == 3)
    {
        if (Sub_0803778C(player) == 1)
        {
            Sub_0802FF2C(player, 8, 0);
            return STATE_CHANGED;
        }
        if (Sub_080358DC(player) == 2)
        {
            Sub_0802FF2C(player, 4, 0);
            return STATE_CHANGED;
        }
        if (Sub_08056D50(player) == 1)
        {
            Sub_0802FF2C(player, 17, 0);
            return STATE_CHANGED;
        }
        if (Sub_08056564(player) == 1)
        {
            Sub_0802FF2C(player, 16, 0);
            return STATE_CHANGED;
        }
        if (Sub_08036D44(player) == 1)
        {
            Sub_0802FF2C(player, 5, 0);
            return STATE_CHANGED;
        }
    }
    result = Sub_08032330(player->jumpKind, player->timer);
    if (result == 0)
    {
        player->step = 4;
    }
    else if (result != 1)
    {
        Sub_0802FF2C(player, 2, 0);
        return STATE_CHANGED;
    }
    else
    {
        player->step = 5;
    }
    return STATE_NEXT;
}

s32 Sub_08031E8C(struct Player *player)
{
    s32 result = Sub_08017800(player);

    if (player->timer <= 3 && player->jumpKind == 0 && Sub_08030504(player) == 0)
        player->jumpKind = 1;
    if (player->dirX != DIR_NONE)
    {
        Sub_08032248(player, player->dirX);
        if (result == 0)
            Sub_08011998(player, player->dirX);
    }
    if (result == 0)
    {
        if (Sub_08011A48(player, 0x20) == 0)
            Sub_080213F4(player, Sub_08021138(player->jumpKind, player->timer, Sub_080119C8(player)));
        else
            Sub_080213F4(player, Sub_0803243C(player->jumpKind, player->timer, Sub_080119C8(player)));
    }
    else
    {
        Sub_080213F4(player, Sub_080210DC(Sub_080119D4(player), Sub_080119C8(player)));
    }
    player->speedY.fixed = Sub_08032318(player->jumpKind, player->timer);
    result = Sub_0802FAB4(player);
    if (result & 1)
        player->speedX.fixed = 0;
    if (!(result & 2))
    {
        player->timer++;
        player->step = 3;
    }
    else
    {
        Sub_08031C68(player);
    }
    return STATE_WAIT;
}

s32 Sub_08031F98(struct Player *player)
{
    s32 result = Sub_08017800(player);

    if (player->dirX != DIR_NONE)
    {
        Sub_08032248(player, player->dirX);
        if (result == 0)
            Sub_08011998(player, player->dirX);
    }
    if (result == 0)
    {
        if (Sub_08011A48(player, 0x20) == 0)
            Sub_080213F4(player, Sub_08021138(player->jumpKind, player->timer, Sub_080119C8(player)));
        else
            Sub_080213F4(player, Sub_0803243C(player->jumpKind, player->timer, Sub_080119C8(player)));
    }
    else
    {
        Sub_080213F4(player, Sub_080210DC(Sub_080119D4(player), Sub_080119C8(player)));
    }
    player->speedY.fixed = Sub_08032318(player->jumpKind, player->timer);
    result = Sub_0802FAB4(player);
    if (result & 1)
        player->speedX.fixed = 0;
    if (result & 2)
    {
        Sub_08011B34(player);
        Sub_0807F588(player->room, 0);
        Sub_0802FF2C(player, 1, 0);
        if (Sub_08011934(player) == 1)
        {
            Sub_080213F4(player, Sub_08021138(player->jumpKind, player->timer, Sub_080119C8(player)));
            Sub_08017734(player);
        }
    }
    else
    {
        player->timer++;
        result = Sub_08032330(player->jumpKind, player->timer);
        if (result == 2)
            Sub_0802FF2C(player, 2, 0);
        else
            player->step = 3;
    }
    return STATE_WAIT;
}

void Sub_080320EC(struct Player *player)
{
    Sub_0802FF2C(player, 3, 1);
}

void Sub_080320FC(struct Player *player)
{
    Sub_0802FF2C(player, 3, 3);
}

// ---------------------------------------------------------------- Horizontal movement

void Sub_0803210C(struct Player *player)
{
    if (Sub_0802FF0C(player) == 1)
    {
        player->sliding = 1;
        Sub_0802FDB4(player);
    }
    else
    {
        player->speedX.fixed = 0;
        player->sliding = 0;
    }
}

void Sub_08032134(struct Player *player, s32 state, s32 step)
{
    if (Sub_0802FD98(player) == 0)
    {
        player->sliding = 0;
        Sub_0802FF2C(player, state, 0);
    }
    else
    {
        player->step = step;
    }
}

void Sub_0803215C(struct Player *player, s32 dir, s32 maxSpeed)
{
    if (dir == DIR_LEFT)
    {
        if (player->speedX.part.pixel == 0)
        {
            player->speedX.fixed = -0x10000;
        }
        else
        {
            player->speedX.fixed -= 0x4000;
            if (Sub_0802FE9C(player) > maxSpeed)
                player->speedX.fixed = -maxSpeed;
        }
    }
    else if (dir == DIR_RIGHT)
    {
        if (player->speedX.part.pixel == 0)
        {
            player->speedX.fixed = 0x10000;
        }
        else
        {
            player->speedX.fixed += 0x4000;
            if (Sub_0802FE9C(player) > maxSpeed)
                player->speedX.fixed = maxSpeed;
        }
    }
}

void Sub_080321EC(struct Player *player, s32 dir, s32 maxSpeed)
{
    player->sliding = 0;
    if (Sub_0802FF7C(player) != dir)
    {
        if (Sub_0802FF0C(player) == 1)
        {
            player->sliding = 1;
            Sub_0802FE08(player);
        }
        else
        {
            player->speedX.fixed = 0;
            Sub_0803215C(player, dir, maxSpeed);
        }
    }
    else
    {
        Sub_0803215C(player, dir, maxSpeed);
    }
}

void Sub_08032238(struct Player *player, s32 dir)
{
    Sub_080321EC(player, dir, PLAYER_MAX_WALK_SPEED);
}

void Sub_08032248(struct Player *player, s32 dir)
{
    s32 speed;

    player->sliding = 0;
    speed = Sub_0802FE7C(player);
    if (Sub_0802FF7C(player) == dir && speed != 0)
    {
        if (player->airTurn != 1)
        {
            player->airTurn = 2;
            Sub_0802FEE4(player, 3, dir);
        }
    }
    else if (speed == 0)
    {
        player->airTurn = 1;
        Sub_0802FEE4(player, 2, dir);
    }
    else
    {
        Sub_0802FDB4(player);
        if (Sub_0802FD98(player) == 0)
            Sub_0803215C(player, dir, PLAYER_MAX_WALK_SPEED);
    }
}

void Sub_080322B0(struct Player *player, s32 dir)
{
    s32 speed;

    player->sliding = 0;
    speed = Sub_0802FE7C(player);
    if (Sub_0802FF7C(player) == dir && speed != 0)
    {
        if (player->airTurn != 1)
        {
            player->airTurn = 2;
            Sub_0802FEE4(player, 3, dir);
        }
    }
    else if (speed == 0)
    {
        player->airTurn = 1;
        Sub_0802FEE4(player, 2, dir);
    }
    else
    {
        Sub_0802FDB4(player);
        if (Sub_0802FD98(player) == 0)
            Sub_0803215C(player, dir, PLAYER_MAX_WALK_SPEED);
    }
}

// ---------------------------------------------------------------- Jump curves

s32 Sub_08032318(s32 kind, s32 frame)
{
    return gJumpCurves[kind][frame] << 16;
}

// 0: rising, 1: coming down, 2: the curve has ended
s32 Sub_08032330(s32 kind, s32 frame)
{
    s32 length = gJumpLengths[kind];

    if (frame < length >> 1)
        return 0;
    if (frame >= length)
        return 2;
    return 1;
}

// 0: rising, 1: near the top, 2: coming down
u8 Sub_0803235C(s32 kind, s32 frame)
{
    s16 length = gJumpLengths[kind];
    s32 half = length >> 1;

    if (frame < half - 2)
        return 0;
    if (frame > half + 1)
        return 2;
    return 1;
}

s32 Sub_0803238C(s32 kind, s32 frame)
{
    s32 length = gJumpLengths[kind];

    if (frame < length >> 1)
    {
        s32 elapsed = frame + 1;

        length -= elapsed;
    }
    return length;
}

void Sub_080323AC(struct Room *room, s32 speedX, s32 speedY)
{
    struct Player *player = Sub_08011720(room);

    player->speedX.fixed = 0;
    player->speedX.part.pixel = speedX;
    player->speedY.fixed = 0;
    player->speedY.part.pixel = speedY;
    Sub_0802FF2C(player, 2, 0);
}

void Sub_080323E8(struct Room *room, const struct PlayerVec *speed)
{
    struct Player *player = Sub_08011720(room);

    player->speedX.fixed = speed->x;
    player->speedY.fixed = speed->y;
    Sub_08075BC4(player);
}

void Sub_08032410(struct Player *player)
{
    if (Sub_08011B74(player) != 1)
    {
        if (player->stepSoundTimer == 0)
            Sub_08011B28();
        if (++player->stepSoundTimer > 9)
            player->stepSoundTimer = 0;
    }
}

u8 Sub_0803243C(s32 kind, s32 frame, s32 facing)
{
    u8 phase = Sub_0803235C(kind, frame);

    if (phase == 0)
        return gUnk_0827C97C[facing];
    if (phase == 1)
        return gUnk_0827C98C[facing];
    return gUnk_0827C99C[facing];
}

void Sub_08032474(s32 *value)
{
    if (*value < 0)
        *value = 0;
    *value -= *value >> 2;
    *value -= *value >> 1;
    *value -= *value >> 1;
    *value -= *value >> 1;
    if (*value < 0)
        *value = 0;
}
