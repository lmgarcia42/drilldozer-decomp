#include "engine_74334.h"

// Indices into gPlayerStates
#define PLAYER_STATE_10        0x10
#define PLAYER_STATE_SWIM      0x15
#define PLAYER_STATE_16        0x16
#define PLAYER_STATE_BOUNCE    0x17
#define PLAYER_STATE_TURN      0x1E
#define PLAYER_STATE_DASH      0x25

#define PLAYER_STATE_FLAG_SWIM 0x8

#define SONG_CURRENT           0x30

// Results of the movement functions: axis that was stopped
#define MOVE_HIT_X             1
#define MOVE_HIT_Y             2

#define FACING_RIGHT           2

#define FIRST_CURRENT_BLOCK    0xC6

#define WATER_DECEL            0x91A
#define SINK_ACCEL             0x6D3
#define SINK_MAX_SPEED         0x19999
#define BOUNCE_MIN_SPEED       0x3110C

struct PlayerState
{
    /* 0x0 */ u8 (*update)(struct Player *player);
    /* 0x4 */ void (*exit)(struct Player *player, s32 *nextState);
    /* 0x8 */ u32 flags;
};

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern u32 Sub_0800D814(struct Room *room, s16 x, s16 y);
extern struct Player *Sub_08011720(struct Room *room);
extern void Sub_08011834(struct Player *player, struct MapOffset *out);
extern u32 Sub_08011890(struct Player *player);
extern u32 Sub_080118A4(struct Player *player);
extern u32 Sub_08011978(struct Player *player, u32 events);
extern void Sub_08011988(struct Player *player, u32 val5C, u32 val60);
extern void Sub_08011990(struct Player *player, u32 val4C, u32 val50);
extern void Sub_08011998(struct Player *player, u32 val);
extern void Sub_080119B0(struct Player *player, u32 val);
extern u32 Sub_080119C8(struct Player *player);
extern u32 Sub_080119CC(struct Player *player);
extern void Sub_080119D0(struct Player *player, u32 val);
extern u32 Sub_080119D4(struct Player *player);
extern u32 Sub_080119D8(struct Player *player);
extern void Sub_08011A38(struct Player *player, u32 flags);
extern void Sub_08011A40(struct Player *player, u32 flags);
extern void Sub_08011AA0(struct Player *player, struct MapOffset *out);
extern s32 Sub_0801758C(struct Player *player);
extern void Sub_08017734(struct Player *player);
extern s32 Sub_080177BC(struct Player *player);
extern s32 Sub_08017800(struct Player *player);
extern void Sub_08017884(struct Player *player, s32 mode);
extern u8 Sub_080213C8(struct Player *player);
extern u8 Sub_080213E8(struct Player *player);
extern void Sub_080213F4(struct Player *player, s32 anim);
extern u32 Sub_08021430(struct Player *player, u32 mask);
extern void Sub_0802144C(struct Player *player, u32 value);
extern void Sub_08029E54(u16 song);
extern void Sub_0802A0B0(u16 song);
extern bool32 Sub_0802E4B8(struct Player *player, const SwimStepFunc *steps);
extern void Sub_0802E55C(struct Player *player, struct MapRect *out);
extern u32 Sub_0802FAB4(struct Player *player);
extern const struct PlayerState *Sub_0802FD58(s32 state);
extern void Sub_0802FD6C(struct Player *player);
extern void Sub_0802FD7C(struct Player *player);
extern void *Sub_0802FD90(struct Player *player);
extern void Sub_0802FF2C(struct Player *player, s32 state, s32 step);
extern void Sub_08030154(struct Player *player);
extern bool32 Sub_08038614(struct Player *player, s32 dir);
extern bool32 Sub_08056564(struct Player *player);
extern void Sub_0807F75C(struct Player *player);
extern void Sub_0807F9AC(struct Player *player, s32 arg);

static inline s32 Abs(s32 value)
{
    if (value < 0)
        value = -value;
    return value;
}

// Floating with the drill at rest
#define GET_IDLE_ANIM(anim, player, facing)             \
    switch (Sub_080119CC(player))                       \
    {                                                   \
    default:                                            \
        anim = 0x57;                                    \
        if (facing == FACING_RIGHT)                     \
            anim = 0x56;                                \
        break;                                          \
    case 0:                                             \
        anim = 0x52;                                    \
        if (facing == FACING_RIGHT)                     \
            anim = 0x53;                                \
        break;                                          \
    case 1:                                             \
        anim = 0x55;                                    \
        if (facing == FACING_RIGHT)                     \
            anim = 0x54;                                \
        break;                                          \
    }

// The same while the player turns
#define GET_TURN_ANIM(anim, player, facing)             \
    switch (Sub_080119CC(player))                       \
    {                                                   \
    default:                                            \
        anim = 0x63;                                    \
        if (facing == FACING_RIGHT)                     \
            anim = 0x62;                                \
        break;                                          \
    case 0:                                             \
        anim = 0x5E;                                    \
        if (facing == FACING_RIGHT)                     \
            anim = 0x5F;                                \
        break;                                          \
    case 1:                                             \
        anim = 0x61;                                    \
        if (facing == FACING_RIGHT)                     \
            anim = 0x60;                                \
        break;                                          \
    }

// Pushed back by a dash
#define GET_DASH_ANIM(anim, player, facing)             \
    switch (Sub_080119CC(player))                       \
    {                                                   \
    default:                                            \
        anim = 0x76;                                    \
        if (facing == FACING_RIGHT)                     \
            anim = 0x75;                                \
        break;                                          \
    case 0:                                             \
        anim = 0x71;                                    \
        if (facing == FACING_RIGHT)                     \
            anim = 0x72;                                \
        break;                                          \
    case 1:                                             \
        anim = 0x74;                                    \
        if (facing == FACING_RIGHT)                     \
            anim = 0x73;                                \
        break;                                          \
    }

// Drilling
#define GET_DRILL_ANIM(anim, dir, facing)               \
    switch (dir)                                        \
    {                                                   \
    case SWIM_DIR_UP:                                   \
        anim = 0x58;                                    \
        if (facing == FACING_RIGHT)                     \
            anim = 0x59;                                \
        break;                                          \
    case SWIM_DIR_DOWN:                                 \
        anim = 0x5B;                                    \
        if (facing == FACING_RIGHT)                     \
            anim = 0x5A;                                \
        break;                                          \
    case SWIM_DIR_LEFT:                                 \
        anim = 0x5C;                                    \
        break;                                          \
    case SWIM_DIR_RIGHT:                                \
        anim = 0x5D;                                    \
        break;                                          \
    }

// ---------------------------------------------------------------- Swimming

// 0x08074334
u8 Sub_08074334(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_0836307C);
}

// 0x08074348
void Sub_08074348(struct Player *player, s32 *nextState)
{
    if (!(Sub_0802FD58(*nextState)->flags & PLAYER_STATE_FLAG_SWIM))
    {
        struct SwimWork *work;

        Sub_08011A40(player, 4);
        work = Sub_0802FD90(player);
        if (work->soundPlaying == TRUE)
            Sub_0802A0B0(SONG_CURRENT);
    }
}

// 0x0807437C
s32 Sub_0807437C(struct Player *player)
{
    Sub_0802FD7C(player);
    Sub_080119B0(player, -1);
    Sub_08011A38(player, 4);
    player->unk074 = 0;
    player->speed.x = 0;
    player->speed.y = 0;
    player->bubbleState = 0;
    player->bubblePattern = 0;
    player->bubbleIndex = 0;
    player->bubbleTimer = 0;
    player->step = 1;
    return 1;
}

// 0x080743C4
s32 Sub_080743C4(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08030154(player);
    Sub_08011988(player, 4, 1);
    player->step = 2;
    return 1;
}

// 0x080743E8
s32 Sub_080743E8(struct Player *player)
{
    s32 drill;

    Sub_080751B0(player, Sub_0802FD90(player));
    if (Sub_08011890(player) == TRUE)
    {
        Sub_0802FF2C(player, PLAYER_STATE_16, 0);
        return 2;
    }
    drill = Sub_08017800(player);
    if (drill == 5)
    {
        Sub_08017884(player, 6);
    }
    else if (drill == 1)
    {
        Sub_08017884(player, 3);
        Sub_08075B48(player);
    }
    else if (drill == 2 && Sub_080213E8(player) == TRUE)
    {
        Sub_08017884(player, 2);
    }

    if (drill == 3)
        player->step = 4;
    else
        player->step = 3;
    return 1;
}

// 0x08074468
s32 Sub_08074468(struct Player *player)
{
    s32 value;
    s32 facing;

    Sub_0807583C(player, Sub_0802FD90(player));
    value = Sub_08017800(player);
    if (value == 0)
    {
        bool32 turned = Sub_08075AAC(player, NULL);

        facing = Sub_080119C8(player);
        if (Sub_08021430(player, 0x1001))
        {
            GET_TURN_ANIM(value, player, facing);
        }
        else if (turned == TRUE || (!Sub_080213C8(player) && (player->anim >= 0x5E && player->anim <= 0x63)))
        {
            GET_TURN_ANIM(value, player, facing);
        }
        else
        {
            GET_IDLE_ANIM(value, player, facing);
        }
        Sub_080213F4(player, value);
    }
    else
    {
        value = 0;
        facing = Sub_080119C8(player);
        GET_DRILL_ANIM(value, (s32)Sub_080119D8(player), facing);
        Sub_080213F4(player, value);
    }
    player->step = 2;
    return 0;
}

// 0x0807458C
s32 Sub_0807458C(struct Player *player)
{
    struct SwimWork *work;

    if (Sub_08056564(player) == TRUE)
    {
        Sub_0802FF2C(player, PLAYER_STATE_10, 0);
        return 2;
    }
    work = Sub_0802FD90(player);
    work->drillMode = Sub_08075B74(player);
    if (work->drillMode == SWIM_DRILL_HIT)
    {
        Sub_0802FF2C(player, PLAYER_STATE_BOUNCE, 0);
        return 2;
    }
    player->step = 5;
    return 1;
}

// 0x080745CC
s32 Sub_080745CC(struct Player *player)
{
    struct SwimWork *work = Sub_0802FD90(player);
    s32 dir = Sub_080119D8(player);
    s32 value;

    if (player->directionX != -1)
        player->drillDir = player->directionX;
    else if (player->directionY != -1)
        player->drillDir = player->directionY;
    else
        player->drillDir = dir;

    value = Sub_0801758C(player);
    Sub_08075A90(value, &dir);
    Sub_080758A4(player, work, dir);

    value = 0;
    dir = Sub_080119C8(player);
    switch ((s32)Sub_080119D8(player))
    {
    case SWIM_DIR_UP:
        if (dir == FACING_RIGHT)
            value = 0x59;
        else
            value = 0x58;
        break;
    case SWIM_DIR_DOWN:
        if (dir == FACING_RIGHT)
            value = 0x5A;
        else
            value = 0x5B;
        break;
    case SWIM_DIR_LEFT:
        value = 0x5C;
        break;
    case SWIM_DIR_RIGHT:
        value = 0x5D;
        break;
    }
    Sub_080213F4(player, value);
    player->step = 2;
    return 0;
}

// ---------------------------------------------------------------- Hit

// 0x08074684
u8 Sub_08074684(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_08363094);
}

// 0x08074698
s32 Sub_08074698(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08017734(player);
    Sub_0802FD90(player);
    Sub_08075428(Sub_08075BD4(player), &player->speed);
    player->unk018 = 1;
    player->unk074 = 0;
    player->step = 1;
    return 1;
}

// 0x080746D0
s32 Sub_080746D0(struct Player *player)
{
    struct SwimWork *work = Sub_0802FD90(player);
    s32 value;

    Sub_080751B0(player, work);
    value = Sub_08017800(player);
    if (value == 1)
        Sub_08017884(player, 1);
    Sub_0807583C(player, work);
    value = Sub_0802FAB4(player);
    if (value & MOVE_HIT_X)
        player->speed.x = 0;
    if (value & MOVE_HIT_Y)
        player->speed.y = 0;
    if (Sub_080119C8(player) == FACING_RIGHT)
        Sub_080213F4(player, 0x64);
    else
        Sub_080213F4(player, 0x65);
    if (++player->vars[0] > 14)
        Sub_0802FF2C(player, PLAYER_STATE_SWIM, 0);
    return 0;
}

// ---------------------------------------------------------------- Bounce

// 0x08074768
u8 Sub_08074768(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_0836309C);
}

// 0x0807477C
s32 Sub_0807477C(struct Player *player)
{
    const struct SwimGearTable *table;
    s32 value;

    Sub_0802FD6C(player);
    Sub_0807F75C(player);
    Sub_0802FD90(player);
    value = Sub_080119D8(player);
    table = &gUnk_0836326C[value];
    player->vars[V_BOUNCE_DIR] = value;
    value = Sub_080177BC(player);
    player->vars[V_BOUNCE_LEFT] = gUnk_083632B8[value];
    if (table->x != NULL)
    {
        player->speed.x = table->x[value];
        player->vars[V_BOUNCE_SPEED] = player->speed.x;
    }
    if (table->y != NULL)
    {
        player->speed.y = table->y[value];
        player->vars[V_BOUNCE_SPEED] = player->speed.x;     // BUG: always 0, speed.y was meant
    }
    player->step = 1;
    return 1;
}

// 0x08074808
s32 Sub_08074808(struct Player *player)
{
    s32 drill;

    if (Sub_08011890(player) == TRUE)
    {
        Sub_0802FF2C(player, PLAYER_STATE_16, 0);
        return 2;
    }
    drill = Sub_08017800(player);
    if (drill == 5)
    {
        Sub_08017884(player, 6);
    }
    else if (drill == 1)
    {
        Sub_08017884(player, 3);
        Sub_08075B48(player);
    }
    else if (drill == 2 && Sub_080213E8(player) == TRUE)
    {
        Sub_08017884(player, 2);
    }

    if (drill == 3)
    {
        if (Sub_08056564(player) == TRUE)
        {
            Sub_0802FF2C(player, PLAYER_STATE_10, 0);
            return 2;
        }
        drill = Sub_08075B74(player);
        if (drill == SWIM_DRILL_BLOCKED || drill == SWIM_DRILL_SLOW)
        {
            Sub_0802FF2C(player, PLAYER_STATE_SWIM, 1);
            return 2;
        }
    }
    Sub_080751B0(player, Sub_0802FD90(player));
    player->step = 2;
    return 1;
}

// 0x080748B0
s32 Sub_080748B0(struct Player *player)
{
    struct SwimWork *work = Sub_0802FD90(player);
    s32 value;
    s32 facing;

    player->step = 1;
    value = Sub_080759F8(player, work, player->vars[V_BOUNCE_DIR], player->vars[V_BOUNCE_SPEED], &player->vars[V_BOUNCE_LEFT]);
    if ((value & MOVE_HIT_X)
        && (player->vars[V_BOUNCE_DIR] == SWIM_DIR_LEFT || player->vars[V_BOUNCE_DIR] == SWIM_DIR_RIGHT))
        Sub_0802FF2C(player, PLAYER_STATE_SWIM, 1);
    if ((value & MOVE_HIT_Y)
        && (player->vars[V_BOUNCE_DIR] == SWIM_DIR_UP || player->vars[V_BOUNCE_DIR] == SWIM_DIR_DOWN))
        Sub_0802FF2C(player, PLAYER_STATE_SWIM, 1);
    if (player->vars[V_BOUNCE_LEFT] <= 0)
        Sub_0802FF2C(player, PLAYER_STATE_SWIM, 1);

    value = Sub_08017800(player);
    if (value == 0)
    {
        facing = Sub_080119C8(player);
        GET_IDLE_ANIM(value, player, facing);
        Sub_080213F4(player, value);
    }
    else
    {
        value = 0;
        facing = Sub_080119C8(player);
        GET_DRILL_ANIM(value, (s32)Sub_080119D8(player), facing);
        Sub_080213F4(player, value);
    }
    return 0;
}

// 0x080749C4
u8 Sub_080749C4(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_083630A8);
}

// 0x080749D8
s32 Sub_080749D8(struct Player *player)
{
    s32 dir;

    Sub_0802FD90(player);
    dir = Sub_080119D8(player);
    player->speed = gUnk_083632C4[dir];
    player->vars[V_BOUNCE_DIR] = dir;
    player->vars[V_BOUNCE_LEFT] = gUnk_083632E4[Sub_080177BC(player)];
    player->step = 1;
    return 1;
}

// 0x08074A28
s32 Sub_08074A28(struct Player *player)
{
    if (Sub_08011890(player) == TRUE)
    {
        Sub_0802FF2C(player, PLAYER_STATE_16, 0);
        return 2;
    }
    Sub_080751B0(player, Sub_0802FD90(player));
    if (Sub_08017800(player) != 0)
        Sub_08017734(player);
    player->step = 2;
    return 1;
}

// 0x08074A6C
s32 Sub_08074A6C(struct Player *player)
{
    s32 facing = Sub_080119C8(player);
    s32 value;

    GET_TURN_ANIM(value, player, facing);
    Sub_080213F4(player, value);
    value = Sub_0802FAB4(player);
    if (value & MOVE_HIT_X)
    {
        player->speed.x = 0;
        if (player->vars[V_BOUNCE_DIR] == SWIM_DIR_LEFT || player->vars[V_BOUNCE_DIR] == SWIM_DIR_RIGHT)
        {
            Sub_0802FF2C(player, PLAYER_STATE_SWIM, 1);
            return 0;
        }
    }
    if (value & MOVE_HIT_Y)
    {
        player->speed.y = 0;
        if (player->vars[V_BOUNCE_DIR] == SWIM_DIR_UP || player->vars[V_BOUNCE_DIR] == SWIM_DIR_DOWN)
        {
            Sub_0802FF2C(player, PLAYER_STATE_SWIM, 1);
            return 0;
        }
    }
    if (--player->vars[V_BOUNCE_LEFT] <= 0)
    {
        Sub_0802FF2C(player, PLAYER_STATE_SWIM, 1);
        return 0;
    }
    player->step = 1;
    return 0;
}

// ---------------------------------------------------------------- Dash

// 0x08074B14
u8 Sub_08074B14(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_083630B4);
}

// 0x08074B28
s32 Sub_08074B28(struct Player *player)
{
    s32 dir;

    Sub_0802FD90(player);
    dir = Sub_080119D8(player);
    Sub_08017734(player);
    player->speed = gUnk_08363310[dir];
    player->vars[V_DASH_DIR] = gUnk_083631D4[dir];
    player->vars[V_DASH_STOP_HIT] = gUnk_08363330[dir];
    player->vars[V_DASH_LEFT] = 0x600000;
    if (player->vars[V_DASH_STOP_HIT] == MOVE_HIT_Y)
        player->vars[V_DASH_SPEED] = player->speed.y;
    else
        player->vars[V_DASH_SPEED] = player->speed.x;
    player->step = 1;
    return 1;
}

// 0x08074BB4
s32 Sub_08074BB4(struct Player *player)
{
    if (Sub_08011890(player) == TRUE)
    {
        Sub_0802FF2C(player, PLAYER_STATE_16, 0);
        return 2;
    }
    Sub_080751B0(player, Sub_0802FD90(player));
    if (Sub_08017800(player) == 1)
        Sub_08017884(player, 1);
    player->step = 2;
    return 1;
}

// 0x08074BFC
s32 Sub_08074BFC(struct Player *player)
{
    s32 *dir = &player->vars[V_DASH_DIR];
    struct SwimWork *work = Sub_0802FD90(player);
    u32 hits = Sub_080759F8(player, work, *dir, player->vars[V_DASH_SPEED], &player->vars[V_DASH_LEFT]);
    s32 facing = Sub_080119C8(player);
    s32 anim;

    GET_DASH_ANIM(anim, player, facing);
    Sub_080213F4(player, anim);
    if ((hits & player->vars[V_DASH_STOP_HIT]) || player->vars[V_DASH_LEFT] == 0)
        Sub_0802FF2C(player, PLAYER_STATE_SWIM, 1);
    else
        player->step = 1;
    return 0;
}

// ---------------------------------------------------------------- Turn to a point

// 0x08074C94
u8 Sub_08074C94(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_083630C0);
}

// 0x08074CA8
s32 Sub_08074CA8(struct Player *player)
{
    struct MapOffset pos;
    s32 value;
    s32 x;

    Sub_0802FD90(player);
    value = SWIM_DIR_LEFT;
    x = player->vars[V_TURN_X];
    Sub_08011834(player, &pos);
    if (pos.x < x)
        value = SWIM_DIR_RIGHT;
    player->vars[V_TURN_DIR] = value;
    Sub_08011990(player, value, -1);
    value = Sub_08017800(player);
    if (value != 0)
        Sub_080119D0(player, value);
    player->speed.y = 0;
    player->step = 1;
    return 1;
}

// 0x08074D0C
s32 Sub_08074D0C(struct Player *player)
{
    s32 drill;

    if (Sub_08011890(player) == TRUE)
    {
        Sub_0802FF2C(player, PLAYER_STATE_16, 0);
        return 2;
    }
    drill = Sub_08017800(player);
    if (drill == 5)
    {
        Sub_08017884(player, 6);
    }
    else if (drill == 1)
    {
        Sub_08017884(player, 3);
        Sub_080119D0(player, player->vars[V_TURN_DIR]);
    }
    else if (drill == 2 && Sub_080213E8(player) == TRUE)
    {
        Sub_08017884(player, 2);
    }

    if (drill == 3)
        player->step = 3;
    else
        player->step = 2;
    return 1;
}

// 0x08074D84
s32 Sub_08074D84(struct Player *player)
{
    s32 value = Sub_0802FAB4(player);
    s32 facing;

    if (value & MOVE_HIT_X)
        player->speed.x = 0;
    if (value & MOVE_HIT_Y)
        player->speed.y = 0;

    value = Sub_08017800(player);
    if (value == 0)
    {
        facing = Sub_080119C8(player);
        if (Sub_08021430(player, 0x1001)
            || (!Sub_080213C8(player) && (player->anim >= 0x5E && player->anim <= 0x63)))
        {
            value = 0x63;
            if (facing == FACING_RIGHT)
                value = 0x62;
        }
        else
        {
            value = 0x57;
            if (facing == FACING_RIGHT)
                value = 0x56;
        }
        Sub_080213F4(player, value);
    }
    else
    {
        value = 0;
        facing = Sub_080119C8(player);
        switch (Sub_080119D8(player))
        {
        case SWIM_DIR_LEFT:
            value = 0x5C;
            break;
        case SWIM_DIR_RIGHT:
            value = 0x5D;
            break;
        }
        Sub_080213F4(player, value);
    }
    player->step = 1;
    return 0;
}

// 0x08074E40
s32 Sub_08074E40(struct Player *player)
{
    if (Sub_08056564(player) == TRUE)
    {
        Sub_0802FF2C(player, PLAYER_STATE_10, 0);
        return 2;
    }
    player->vars[V_TURN_DRILL_MODE] = Sub_08075B74(player);
    if (player->vars[V_TURN_DRILL_MODE] == SWIM_DRILL_HIT)
    {
        Sub_0802FF2C(player, PLAYER_STATE_BOUNCE, 0);
        return 2;
    }
    player->step = 4;
    return 1;
}

// 0x08074E80
s32 Sub_08074E80(struct Player *player)
{
    s32 dir;
    s32 value;

    Sub_0802FD90(player);
    dir = Sub_080119D8(player);
    value = Sub_0801758C(player);
    Sub_08075A90(value, &dir);

    if (player->directionX != -1)
        player->drillDir = player->directionX;
    else if (player->directionY != -1)
        player->drillDir = player->directionY;
    else
        player->drillDir = Sub_080119D8(player);

    if (player->vars[V_TURN_DRILL_MODE] == SWIM_DRILL_NORMAL)
    {
        value = Sub_080177BC(player);
        Sub_08075388(&player->speed, dir, value);
    }
    else if (player->vars[V_TURN_DRILL_MODE] == SWIM_DRILL_SLOW)
    {
        player->speed = gUnk_083632F0[Sub_080119D8(player)];
    }
    else
    {
        player->speed.x = 0;
        player->speed.y = 0;
    }

    value = Sub_0802FAB4(player);
    if (value & MOVE_HIT_X)
        player->speed.x = 0;
    if (value & MOVE_HIT_Y)
        player->speed.y = 0;

    value = 0;
    dir = Sub_080119C8(player);
    switch (Sub_080119D8(player))
    {
    case SWIM_DIR_LEFT:
        value = 0x5C;
        break;
    case SWIM_DIR_RIGHT:
        value = 0x5D;
        break;
    }
    Sub_080213F4(player, value);
    player->step = 1;
    return 0;
}

// Makes the swimming player turn to a point
// 0x08074F90
bool32 Sub_08074F90(struct Room *room, const struct MapOffset *pos)
{
    struct Player *player = Sub_08011720(room);
    u32 state = Sub_080118A4(player);
    bool32 result;

    if (state == PLAYER_STATE_TURN)
    {
        result = TRUE;
    }
    else if (state == PLAYER_STATE_SWIM)
    {
        Sub_0802FF2C(player, PLAYER_STATE_TURN, 0);
        player->vars[V_TURN_X] = pos->x;
        player->vars[V_TURN_Y] = pos->y;
        result = TRUE;
    }
    else
    {
        result = FALSE;
    }
    return result;
}

// ---------------------------------------------------------------- Pushed away

// 0x08074FD8
u8 Sub_08074FD8(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_083630D4);
}

// 0x08074FEC
s32 Sub_08074FEC(struct Player *player)
{
    struct SwimWork *work = Sub_0802FD90(player);
    s32 dir = work->dashDir;

    Sub_08017734(player);
    player->speed = gUnk_08363310[dir];
    player->vars[V_DASH_DIR] = gUnk_083631D4[dir];
    player->vars[V_DASH_STOP_HIT] = gUnk_08363330[dir];
    player->vars[V_DASH_LEFT] = 0x600000;
    if (player->vars[V_DASH_STOP_HIT] == MOVE_HIT_Y)
        player->vars[V_DASH_SPEED] = player->speed.y;
    else
        player->vars[V_DASH_SPEED] = player->speed.x;
    player->step = 1;
    return 1;
}

// 0x08075070
s32 Sub_08075070(struct Player *player)
{
    Sub_080751B0(player, Sub_0802FD90(player));
    if (Sub_08017800(player) == 1)
        Sub_08017884(player, 1);
    player->step = 2;
    return 1;
}

// 0x080750A0
void Sub_080750A0(struct Room *room, s32 dir)
{
    struct Player *player = Sub_08011720(room);
    struct SwimWork *work = Sub_0802FD90(player);

    work->dashDir = dir;
    Sub_0802FF2C(player, PLAYER_STATE_DASH, 0);
}

// ---------------------------------------------------------------- Current blocks

// 0x080750C0
u32 Sub_080750C0(u32 block)
{
    block -= FIRST_CURRENT_BLOCK;
    if (block > 7)
        block = CURRENT_KIND_NONE;
    return block;
}

// Side of a one block wide current the player is at the edge of
// 0x080750D0
s32 Sub_080750D0(struct Player *player, u32 kind, const struct MapOffset *posPtr)
{
    struct MapOffset pos = *posPtr;
    u32 a;
    u32 b;

    switch (kind)
    {
    case 0:
    case 1:
    case 4:
    case 5:
        a = Sub_0800D814(player->room, pos.x - 16, pos.y);
        a = Sub_080750C0(a);
        b = Sub_080750C0(Sub_0800D814(player->room, pos.x + 16, pos.y));
        if (kind == a)
        {
            if (kind != b)
                return SWIM_DIR_LEFT;
        }
        else if (kind == b)
        {
            return SWIM_DIR_RIGHT;
        }
        break;
    case 2:
    case 3:
    case 6:
    case 7:
        a = Sub_0800D814(player->room, pos.x, pos.y - 16);
        a = Sub_080750C0(a);
        b = Sub_080750C0(Sub_0800D814(player->room, pos.x, pos.y + 16));
        if (kind == a)
        {
            if (kind != b)
                return SWIM_DIR_UP;
        }
        else if (kind == b)
        {
            return SWIM_DIR_DOWN;
        }
        break;
    }
    return -1;
}

// 0x080751B0
void Sub_080751B0(struct Player *player, struct SwimWork *work)
{
    struct MapOffset pos;
    u32 block;

    Sub_08011834(player, &pos);
    pos.y -= 10;
    block = Sub_0800D814(player->room, pos.x, pos.y);
    player->prevBlock = player->block;
    player->block = block;
    work->currentKind = Sub_080750C0(block);
    work->currentDir = gUnk_08363480[work->currentKind];
    work->pos = pos;
    if (work->currentKind == CURRENT_KIND_NONE)
    {
        if (work->soundPlaying)
        {
            work->soundPlaying = FALSE;
            Sub_0802A0B0(SONG_CURRENT);
        }
    }
    else if (!work->soundPlaying)
    {
        work->soundPlaying = TRUE;
        Sub_08029E54(SONG_CURRENT);
    }
}

// 0x08075224
bool32 Sub_08075224(struct Player *player)
{
    struct SwimWork *work = Sub_0802FD90(player);

    if (work->currentKind == CURRENT_KIND_NONE)
        return FALSE;
    return TRUE;
}

// 0x0807523C
void Sub_0807523C(struct Player *player)
{
    struct SwimWork *work = Sub_0802FD90(player);

    work->soundPlaying = FALSE;
}

// ---------------------------------------------------------------- Speed

// 0x0807524C
void Sub_0807524C(s32 *speed, s32 decel)
{
    if (*speed > 0)
    {
        *speed -= decel;
        if (*speed < 0)
            *speed = 0;
    }
    else if (*speed < 0)
    {
        *speed += decel;
        if (*speed > 0)
            *speed = 0;
    }
}

// 0x08075274
void Sub_08075274(s32 *speed)
{
    Sub_0807524C(speed, WATER_DECEL);
}

// 0x08075284
void Sub_08075284(struct SwimVec *speed)
{
    if (speed->y >= 0 && speed->y <= SINK_MAX_SPEED)
    {
        speed->y += SINK_ACCEL;
        if (speed->y > SINK_MAX_SPEED)
            speed->y = SINK_MAX_SPEED;
    }
}

// 0x080752A8
void Sub_080752A8(struct SwimVec *speed)
{
    if (speed->x > 0)
    {
        speed->x -= WATER_DECEL;
        if (speed->x < 0)
            speed->x = 0;
    }
    else if (speed->x < 0)
    {
        speed->x += WATER_DECEL;
        if (speed->x > 0)
            speed->x = 0;
    }

    if (speed->y < 0)
    {
        speed->y += WATER_DECEL;
        if (speed->y > 0)
            speed->y = 0;
    }
    else if (speed->y > SINK_MAX_SPEED)
    {
        speed->y -= WATER_DECEL;
        if (speed->y < SINK_MAX_SPEED)
            speed->y = SINK_MAX_SPEED;
    }
}

// 0x08075318
void Sub_08075318(s32 *speed, s32 accel, s32 max, s32 decel)
{
    if (decel < 0)
        decel = -decel;
    if (max < 0)
        max = -max;

    if (*speed > max || *speed < -max)
        Sub_0807524C(speed, decel);

    if (*speed < max && *speed > -max)
    {
        *speed += accel;
        if (*speed > max)
            *speed = max;
        else if (*speed < -max)
            *speed = -max;
    }
    else if (*speed > max)
    {
        if (accel < 0)
        {
            *speed += accel;
            if (*speed < -max)
                *speed = -max;
        }
    }
    else if (accel > 0)
    {
        *speed += accel;
        if (*speed > max)
            *speed = max;
    }
}

// 0x08075388
void Sub_08075388(struct SwimVec *speed, s32 dir, s32 gear)
{
    const struct SwimGearTable *accel;
    s32 max;

    if (gear == 3)
        return;

    max = gUnk_0836317C[gear];
    accel = &gUnk_0836313C[dir];
    if (accel->x == NULL)
    {
        if (speed->x > max || speed->x < -max)
            Sub_08075274(&speed->x);
    }
    else
    {
        Sub_08075318(&speed->x, accel->x[gear], max, WATER_DECEL);
    }

    if (accel->y == NULL)
    {
        if (speed->y > max || speed->y < -max)
            Sub_08075274(&speed->y);
    }
    else
    {
        Sub_08075318(&speed->y, accel->y[gear], max, WATER_DECEL);
    }
}

// 0x08075404
void Sub_08075404(s32 *speed)
{
    *speed = -(*speed >> 2);
}

// 0x08075410
void Sub_08075410(s32 *speed)
{
    *speed = -(*speed >> 2);
}

// 0x0807541C
void Sub_0807541C(s32 *speed)
{
    *speed = -(*speed >> 1);
}

// 0x08075428
void Sub_08075428(s32 dir, struct SwimVec *speed)
{
    switch (dir)
    {
    case SWIM_DIR_UP:
        if (speed->y < BOUNCE_MIN_SPEED)
            speed->y = BOUNCE_MIN_SPEED;
        Sub_08075410(&speed->y);
        Sub_0807541C(&speed->x);
        break;
    case SWIM_DIR_DOWN:
        if (speed->y > -BOUNCE_MIN_SPEED)
            speed->y = -BOUNCE_MIN_SPEED;
        Sub_08075410(&speed->y);
        Sub_0807541C(&speed->x);
        break;
    case SWIM_DIR_LEFT:
        if (speed->x < BOUNCE_MIN_SPEED)
            speed->x = BOUNCE_MIN_SPEED;
        Sub_08075410(&speed->x);
        Sub_0807541C(&speed->y);
        break;
    case SWIM_DIR_RIGHT:
        if (speed->x > -BOUNCE_MIN_SPEED)
            speed->x = -BOUNCE_MIN_SPEED;
        Sub_08075410(&speed->x);
        Sub_0807541C(&speed->y);
        break;
    }
}

// 0x080754B4
s32 Sub_080754B4(s32 value)
{
    value -= value >> 1;
    value += value >> 1;
    return value;
}

// 0x080754C0
void Sub_080754C0(s32 *speed, s32 accel, s32 max)
{
    if (max < 0)
    {
        if (*speed > max)
        {
            *speed += accel;
            if (*speed < max)
                *speed = max;
        }
        else if (*speed < max)
        {
            *speed -= accel;
            if (*speed > max)
                *speed = max;
        }
    }
    else if (max > 0)
    {
        if (*speed < max)
        {
            *speed += accel;
            if (*speed > max)
                *speed = max;
        }
        else if (*speed > max)
        {
            *speed -= accel;
            if (*speed < max)
                *speed = max;
        }
    }
    else
    {
        Sub_08075274(speed);
    }
}

// 0x0807550C
void Sub_0807550C(u32 kind, struct SwimVec *speed)
{
    const struct SwimVec *max = &gUnk_08363380[kind];
    const struct SwimVec *accel = &gUnk_08363340[kind];

    Sub_080754C0(&speed->x, accel->x, max->x);
}

// 0x08075530
void Sub_08075530(u32 kind, struct SwimVec *speed)
{
    const struct SwimVec *max = &gUnk_08363380[kind];
    const struct SwimVec *accel = &gUnk_08363340[kind];

    Sub_080754C0(&speed->y, accel->y, max->y);
}

// 0x08075558
void Sub_08075558(u32 kind, struct SwimVec *speed)
{
    Sub_0807550C(kind, speed);
    Sub_08075530(kind, speed);
}

// 0x08075570
bool32 Sub_08075570(s32 a, s32 b)
{
    if (a < 0)
        a = -a;
    if (b < 0)
        b = -b;
    if (a > b)
        return FALSE;
    return TRUE;
}

// 0x0807558C
void Sub_0807558C(s32 *speed, s32 accelA, s32 maxA, s32 accelB, s32 maxB)
{
    s32 max;
    s32 decel;

    if (!Sub_08075570(accelA, accelB))
    {
        decel = accelB;
        max = maxA + maxB;
        if (maxA < 0)
        {
            if (max < maxA)
                max = maxA;
        }
        else if (maxA > 0)
        {
            if (max > maxA)
                max = maxA;
        }
        Sub_08075318(speed, accelA, max, decel);
    }
    else
    {
        decel = accelA;
        max = maxB + maxA;
        if (maxB < 0)
        {
            if (max < maxB)
                max = maxB;
        }
        else if (maxB > 0)
        {
            if (max > maxB)
                max = maxB;
        }
        Sub_08075318(speed, accelB, max, decel);
    }
}

// 0x080755F4
void Sub_080755F4(u32 kind, s32 currentDir, s32 dir, s32 gear, struct SwimVec *speed)
{
    const struct SwimVec *currentMax = &gUnk_08363380[kind];
    const struct SwimVec *currentAccel = &gUnk_08363340[kind];
    const struct SwimGearTable *max = &gUnk_08363194[dir];
    const struct SwimGearTable *accel = &gUnk_0836313C[dir];
    const s32 *accelByGear;
    const s32 *maxByGear;

    accelByGear = accel->x;
    if (accelByGear == NULL)
    {
        Sub_080754C0(&speed->x, currentAccel->x, currentMax->x);
    }
    else if (currentAccel->x == 0)
    {
        accelByGear += gear;
        maxByGear = max->x + gear;
        Sub_08075318(&speed->x, Sub_080754B4(*accelByGear), Sub_080754B4(*maxByGear), WATER_DECEL);
    }
    else
    {
        accelByGear += gear;
        maxByGear = max->x + gear;
        Sub_0807558C(&speed->x, *accelByGear, *maxByGear, currentAccel->x, currentMax->x);
    }

    accelByGear = accel->y;
    if (accelByGear == NULL)
    {
        Sub_080754C0(&speed->y, currentAccel->y, currentMax->y);
    }
    else if (currentAccel->y == 0)
    {
        accelByGear += gear;
        maxByGear = max->y + gear;
        Sub_08075318(&speed->y, Sub_080754B4(*accelByGear), Sub_080754B4(*maxByGear), WATER_DECEL);
    }
    else
    {
        accelByGear += gear;
        maxByGear = max->y + gear;
        Sub_0807558C(&speed->y, *accelByGear, *maxByGear, currentAccel->y, currentMax->y);
    }
}

// 0x0807570C
void Sub_0807570C(u32 kind, s32 side, struct SwimVec *speed)
{
    const struct SwimVec *accel = &gUnk_08363400[kind][side];
    const struct SwimVec *max = &gUnk_08363460[kind][side];

    if (max->x < 0)
    {
        if (speed->x > max->x)
        {
            speed->x += accel->x;
            if (speed->x < max->x)
                speed->x = max->x;
        }
    }
    else if (max->x > 0)
    {
        if (speed->x < max->x)
        {
            speed->x += accel->x;
            if (speed->x > max->x)
                speed->x = max->x;
        }
    }

    if (max->y < 0)
    {
        if (speed->y > max->y)
        {
            speed->y += accel->y;
            if (speed->y < max->y)
                speed->y = max->y;
        }
    }
    else if (max->y > 0)
    {
        if (speed->y < max->y)
        {
            speed->y += accel->y;
            if (speed->y > max->y)
                speed->y = max->y;
        }
    }
}

// 0x08075798
void Sub_08075798(struct Player *player, struct SwimWork *work)
{
    s32 side = Sub_080750D0(player, work->currentKind, &work->pos);

    if (side != -1)
        Sub_0807570C(work->currentKind, side, &player->speed);
    else if (work->currentDir == SWIM_DIR_UP || work->currentDir == SWIM_DIR_DOWN)
        Sub_08075274(&player->speed.x);
    else
        Sub_08075274(&player->speed.y);
}

// 0x080757E4
void Sub_080757E4(struct Player *player, struct SwimWork *work, s32 dir)
{
    s32 side = Sub_080750D0(player, work->currentKind, &work->pos);

    if (side != -1)
    {
        Sub_0807570C(work->currentKind, side, &player->speed);
    }
    else if (work->currentDir == SWIM_DIR_UP || work->currentDir == SWIM_DIR_DOWN)
    {
        if (dir != SWIM_DIR_LEFT && dir != SWIM_DIR_RIGHT)
            Sub_08075274(&player->speed.x);
    }
    else
    {
        if (dir != SWIM_DIR_UP && dir != SWIM_DIR_DOWN)
            Sub_08075274(&player->speed.y);
    }
}

// 0x0807583C
u32 Sub_0807583C(struct Player *player, struct SwimWork *work)
{
    u32 hits;

    if (work->currentKind == CURRENT_KIND_NONE)
    {
        Sub_080752A8(&player->speed);
        Sub_08075284(&player->speed);
    }
    else
    {
        Sub_08075558(work->currentKind, &player->speed);
        Sub_08075798(player, work);
    }

    hits = Sub_0802FAB4(player);
    if (hits & MOVE_HIT_X)
        Sub_08075404(&player->speed.x);
    if (hits & MOVE_HIT_Y)
        Sub_08075404(&player->speed.y);
    return hits;
}

// 0x080758A4
u32 Sub_080758A4(struct Player *player, struct SwimWork *work, s32 dir)
{
    u32 hits;

    if (work->currentKind == CURRENT_KIND_NONE)
    {
        if (work->drillMode == SWIM_DRILL_NORMAL)
        {
            Sub_08075388(&player->speed, dir, Sub_080177BC(player));
            if (dir == SWIM_DIR_UP || dir == SWIM_DIR_DOWN)
                Sub_08075274(&player->speed.x);
            else
                Sub_08075274(&player->speed.y);
        }
        else if (work->drillMode == SWIM_DRILL_SLOW)
        {
            player->speed = gUnk_083632F0[Sub_080119D8(player)];
        }
        else
        {
            player->speed.x = 0;
            player->speed.y = 0;
        }
    }
    else
    {
        if (work->drillMode == SWIM_DRILL_NORMAL)
        {
            s32 gear = Sub_080177BC(player);

            Sub_080755F4(work->currentKind, work->currentDir, dir, gear, &player->speed);
            Sub_080757E4(player, work, dir);
        }
        else if (work->drillMode == SWIM_DRILL_SLOW)
        {
            player->speed = gUnk_083632F0[Sub_080119D8(player)];
        }
        else
        {
            player->speed.x = 0;
            player->speed.y = 0;
        }
    }

    hits = Sub_0802FAB4(player);
    if (hits & MOVE_HIT_X)
    {
        if (dir == SWIM_DIR_UP || dir == SWIM_DIR_DOWN)
            Sub_08075404(&player->speed.x);
        else
            player->speed.x = 0;
    }
    if (hits & MOVE_HIT_Y)
    {
        if (dir == SWIM_DIR_LEFT || dir == SWIM_DIR_RIGHT)
            Sub_08075404(&player->speed.y);
        else
            player->speed.y = 0;
    }
    return hits;
}

// Subtracts the way made from *left. Returns TRUE when nothing is left.
// 0x080759C8
bool32 Sub_080759C8(s32 speed, s32 prevSpeed, s32 *left)
{
    s32 diff = prevSpeed - speed;

    if (prevSpeed < 0)
        prevSpeed = -prevSpeed;
    if (diff < 0)
        diff = -diff;
    if (prevSpeed < diff)
        diff -= prevSpeed;
    prevSpeed += diff;
    *left -= prevSpeed;
    if (*left <= 0)
    {
        *left = 0;
        return TRUE;
    }
    return FALSE;
}

// 0x080759F8
u32 Sub_080759F8(struct Player *player, struct SwimWork *work, s32 dir, s32 prevSpeed, s32 *left)
{
    u32 hits;
    s32 speed;

    if (work->currentKind != CURRENT_KIND_NONE)
    {
        Sub_08075558(work->currentKind, &player->speed);
        Sub_080757E4(player, work, dir);
    }

    speed = player->speed.y;
    if (dir >= SWIM_DIR_LEFT)
        speed = player->speed.x;
    Sub_080759C8(speed, prevSpeed, left);

    hits = Sub_0802FAB4(player);
    if (hits & MOVE_HIT_X)
    {
        if (dir == SWIM_DIR_UP || dir == SWIM_DIR_DOWN)
            Sub_08075404(&player->speed.x);
        else
            player->speed.x = 0;
    }
    if (hits & MOVE_HIT_Y)
    {
        if (dir == SWIM_DIR_LEFT || dir == SWIM_DIR_RIGHT)
            Sub_08075404(&player->speed.y);
        else
            player->speed.y = 0;
    }
    return hits;
}

// ---------------------------------------------------------------- Direction

// 0x08075A90
void Sub_08075A90(s32 mode, s32 *dir)
{
    if (mode == 0)
        *dir = gUnk_083631D4[*dir];
}

// Turns the player to the held direction. Returns TRUE when the facing changed.
// 0x08075AAC
bool32 Sub_08075AAC(struct Player *player, s32 *drillDir)
{
    const struct SwimTurn *turn;
    bool32 turned;

    if (player->direction == -1)
    {
        s32 dir = Sub_080119CC(player);

        if (dir == -1)
            dir = Sub_080119C8(player);
        if (dir == 2)
            dir = 4;
        else if (dir == 3)
            dir = 5;
        if (drillDir != NULL)
            *drillDir = dir;
        return FALSE;
    }

    turned = FALSE;
    turn = &gUnk_083631F4[player->direction];
    if (turn->facing != SWIM_TURN_KEEP)
    {
        turned = (Sub_080119C8(player) != turn->facing);
        Sub_08011998(player, turn->facing);
    }
    if (turn->facingY != SWIM_TURN_KEEP)
    {
        if (Sub_080119CC(player) != turn->facingY)
            turned = TRUE;
        Sub_080119B0(player, turn->facingY);
    }
    if (drillDir != NULL)
        *drillDir = turn->drillDir;
    return turned;
}

// 0x08075B48
void Sub_08075B48(struct Player *player)
{
    s32 dir;

    Sub_08075AAC(player, &dir);
    Sub_080119D0(player, dir);
    player->drillDir = Sub_080119D8(player);
}

// 0x08075B74
s32 Sub_08075B74(struct Player *player)
{
    if (Sub_08011978(player, 0x12))
        return SWIM_DRILL_HIT;
    if (Sub_08011978(player, ~4))
        return SWIM_DRILL_BLOCKED;
    if (Sub_08011978(player, 4) && Sub_08038614(player, Sub_080119D4(player)) == TRUE)
        return SWIM_DRILL_SLOW;
    return SWIM_DRILL_NORMAL;
}

// 0x08075BC4
void Sub_08075BC4(struct Player *player)
{
    Sub_0802FF2C(player, PLAYER_STATE_SWIM, 1);
}

// 0x08075BD4
s32 Sub_08075BD4(struct Player *player)
{
    struct MapOffset hitPos;
    struct MapOffset pos;
    struct MapRect rect;
    s32 dx;
    s32 dy;

    Sub_08011AA0(player, &hitPos);
    Sub_08011834(player, &pos);
    Sub_0802E55C(player, &rect);
    pos.y -= (rect.bottom - rect.top) >> 1;
    dx = Abs(pos.x - hitPos.x);
    dy = Abs(pos.y - hitPos.y);
    if (dx > dy)
    {
        if (pos.x > hitPos.x)
            return SWIM_DIR_RIGHT;
        return SWIM_DIR_LEFT;
    }
    if (pos.y > hitPos.y)
        return SWIM_DIR_DOWN;
    return SWIM_DIR_UP;
}

// 0x08075C60
void Sub_08075C60(struct Room *room, s32 dir)
{
    struct Player *player = Sub_08011720(room);
    s32 anim = 0;
    s32 facing = Sub_080119C8(player);

    GET_DRILL_ANIM(anim, dir, facing);
    Sub_080213F4(player, anim);
    Sub_0802144C(player, dir);
}

// Bubbles, released in one of four random rhythms
// 0x08075CB8
void Sub_08075CB8(struct Player *player)
{
    s32 value;

    switch (player->bubbleState)
    {
    case 0:
        value = Random();
        player->bubblePattern = value & 3;
        player->bubbleIndex = 0;
        player->bubbleTimer = (value & 0x7F) + 16;
        player->bubbleSeed = value;
        player->bubbleState++;
        // fallthrough
    case 1:
        if (--player->bubbleTimer <= 0)
        {
            player->bubbleTimer = 0;
            player->bubbleState++;
        }
        break;
    case 2:
        player->bubbleTimer++;
        value = gUnk_08363114[player->bubblePattern][player->bubbleIndex];
        if (player->bubbleTimer >= value)
        {
            Sub_0807F9AC(player, player->bubbleSeed);
            player->bubbleSeed >>= 1;
            player->bubbleIndex++;
            player->bubbleTimer = 0;
            value = gUnk_08363114[player->bubblePattern][player->bubbleIndex];
            if (value == -1)
                player->bubbleState = 0;
        }
        break;
    }
}
