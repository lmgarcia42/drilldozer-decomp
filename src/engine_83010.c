#include "engine_83010.h"

// Player step results
#define STATE_WAIT     0            // run the same step again next frame
#define STATE_NEXT     1            // Player.step was changed, run it right away
#define STATE_CHANGED  2            // the player entered another state

// Indices into gPlayerStates
#define PLAYER_STATE_FALL       0x02
#define PLAYER_STATE_4          0x04
#define PLAYER_STATE_5          0x05
#define PLAYER_STATE_HURT       0x06
#define PLAYER_STATE_9          0x09
#define PLAYER_STATE_10         0x10
#define PLAYER_STATE_11         0x11
#define PLAYER_STATE_CARRY      0x19
#define PLAYER_STATE_CARRY_FALL 0x1A
#define PLAYER_STATE_POSE_END   0x20
#define PLAYER_STATE_THROWN     0x21
#define PLAYER_STATE_THROWN_2   0x22

// Results of the movement function: axis that was stopped
#define MOVE_HIT_X     1
#define MOVE_HIT_Y     2

#define DIR_NONE       (-1)
#define DIR_UP         0
#define DIR_DOWN       1
#define DIR_LEFT       2
#define DIR_RIGHT      3

#define KEY_B          0x02
#define KEYS_LEFT_RIGHT 0x30

#define DRILL_NONE     0
#define DRILL_IDLE     1
#define DRILL_START    2
#define DRILL_TURN     3

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern struct Player *Sub_08011720(struct GameState *gs);
extern void Sub_08011834(struct Player *player, struct MapOffset *out);
extern u32 Sub_08011890(struct Player *player);                             // Was the player hit
extern void Sub_08011988(struct Player *player, u32 val5C, u32 val60);
extern void Sub_08011998(struct Player *player, s32 facing);
extern s32 Sub_080119C8(struct Player *player);                             // Facing direction
extern void Sub_080119D0(struct Player *player, s32 dir);
extern s32 Sub_080119D4(struct Player *player);
extern s32 Sub_080119D8(struct Player *player);
extern u16 Sub_080119F0(struct Player *player, u32 keys);
extern u16 Sub_08011A04(struct Player *player, u32 keys);
extern void Sub_08011A38(struct Player *player, u32 flags);
extern void Sub_08011A40(struct Player *player, u32 flags);
extern void Sub_08011AA0(struct Player *player, struct MapOffset *out);
extern void Sub_08011B34(struct Player *player);
extern void Sub_08017734(struct Player *player);
extern s32 Sub_08017800(struct Player *player);                             // Drill state
extern void Sub_08017884(struct Player *player, s32 state);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern u32 Sub_080210DC(s32 row, s32 column);
extern u8 Sub_08021118(s8 facing);
extern u8 Sub_08021128(s8 facing);
extern u8 Sub_080213C8(struct Player *player);
extern u8 Sub_080213E8(struct Player *player);
extern void Sub_080213F4(struct Player *player, s32 anim);
extern void Sub_08029E54(u16 song);
extern bool32 Sub_0802E4B8(struct Player *player, const PlayerStepFunc *steps);
extern void Sub_0802E55C(struct Player *player, struct MapRect *out);
extern bool32 Sub_0802F398(struct Player *player);                          // Is the player on the ground
extern u32 Sub_0802FAB4(struct Player *player);                             // Move
extern s32 Sub_0802FBE4(const struct FixedVec *vec);                        // Main direction of a vector
extern void Sub_0802FD6C(struct Player *player);
extern bool32 Sub_0802FD98(struct Player *player);
extern void Sub_0802FDB4(struct Player *player);
extern void Sub_0802FE5C(struct Player *player, s32 *arg1);
extern bool32 Sub_0802FF0C(struct Player *player);
extern void Sub_0802FF2C(struct Player *player, s32 state, s32 step);       // Enter a state
extern void Sub_08030154(struct Player *player);
extern s32 Sub_08030594(s32 facing, s32 direction);
extern s32 Sub_08031120(struct Player *player);
extern s32 Sub_0803112C(struct Player *player);
extern const struct PlayerAnim *Sub_08031138(s32 anim);
extern void Sub_0803210C(struct Player *player);
extern void Sub_080321EC(struct Player *player, s32 dir, s32 maxSpeed);
extern void Sub_08032248(struct Player *player, s32 dir);
extern void Sub_08032410(struct Player *player);
extern s32 Sub_080358DC(struct Player *player);
extern bool32 Sub_08036D44(struct Player *player);
extern u8 Sub_0803778C(struct Player *player);
extern bool32 Sub_08056564(struct Player *player);
extern bool32 Sub_08056D50(struct Player *player);
extern void Sub_0807F588(struct GameState *gs, s32 kind);
extern void Sub_08080094(struct Player *player, s32 dir);
extern bool32 Sub_08082B8C(struct GameState *gs, s32 direction);            // Drop the carried block
extern void Sub_080B34A0(struct Player *player, s32 arg);

// ---------------------------------------------------------------- Carrying a block

// 0x08083010
u8 Sub_08083010(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_0839255C);
}

// 0x08083024
void Sub_08083024(struct Player *player, s32 *nextState)
{
    Sub_08017C24(player->gs, 0);
}

// 0x08083034
s32 Sub_08083034(struct Player *player)
{
    Sub_08030154(player);
    Sub_08011988(player, 0, 0);
    Sub_08017C24(player->gs, 3);
    player->sliding = 0;
    player->speed.x.fixed = 0;
    player->speed.y.fixed = 0;
    player->stepSoundTimer = 0;
    player->step = 1;
    return STATE_NEXT;
}

// 0x08083070
s32 Sub_08083070(struct Player *player)
{
    if (!Sub_0802F398(player))
    {
        Sub_0802FF2C(player, PLAYER_STATE_CARRY_FALL, 0);
        return STATE_CHANGED;
    }
    if (Sub_08011890(player) == TRUE)
    {
        s32 direction = Sub_080832E4(player);

        Sub_08082B8C(player->gs, direction);
        Sub_0802FF2C(player, PLAYER_STATE_HURT, 0);
        return STATE_CHANGED;
    }
    if (Sub_08011A04(player, KEYS_LEFT_RIGHT))
        player->step = 3;
    else
        player->step = 2;
    return STATE_NEXT;
}

// 0x080830C8
s32 Sub_080830C8(struct Player *player)
{
    bool32 turning = FALSE;
    s32 result;

    if (Sub_0802FD98(player))
    {
        turning = TRUE;
        Sub_0802FDB4(player);
    }
    result = Sub_0802FAB4(player);
    if (result & MOVE_HIT_X)
        player->speed.x.fixed = 0;
    result = Sub_080119C8(player);
    if (turning == TRUE)
    {
        if (result == DIR_LEFT)
            result = 0x6D;
        else
            result = 0x6E;
    }
    else
    {
        if (result == DIR_LEFT)
            result = 0x6B;
        else
            result = 0x6C;
    }
    Sub_080213F4(player, result);
    player->step = 1;
    return STATE_WAIT;
}

// 0x0808312C
s32 Sub_0808312C(struct Player *player)
{
    s32 result;

    Sub_08011998(player, player->dirX);
    Sub_080321EC(player, player->dirX, 0x20000);
    result = Sub_0802FAB4(player);
    if (result & MOVE_HIT_X)
        player->speed.x.fixed = 0;
    result = Sub_080119C8(player);
    if (result == DIR_LEFT)
        result = 0x6D;
    else
        result = 0x6E;
    Sub_080213F4(player, result);
    Sub_08032410(player);
    player->step = 1;
    return STATE_WAIT;
}

// ---------------------------------------------------------------- Falling with a block

// 0x08083188
u8 Sub_08083188(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_0839256C);
}

// 0x0808319C
void Sub_0808319C(struct Player *player, s32 *nextState)
{
    Sub_08017C24(player->gs, 0);
}

// 0x080831AC
s32 Sub_080831AC(struct Player *player)
{
    Sub_08011988(player, 1, 0);
    Sub_08017C24(player->gs, 3);
    player->sliding = 0;
    player->step = 1;
    return STATE_NEXT;
}

// 0x080831D0
s32 Sub_080831D0(struct Player *player)
{
    if (Sub_08011890(player) == TRUE)
    {
        s32 direction = Sub_080832E4(player);

        Sub_08082B8C(player->gs, direction);
        Sub_0802FF2C(player, PLAYER_STATE_HURT, 0);
        return STATE_CHANGED;
    }
    player->step = 2;
    return STATE_NEXT;
}

// 0x08083204
s32 Sub_08083204(struct Player *player)
{
    s32 result;

    Sub_0802FE5C(player, &player->work.carry.unk0);
    result = Sub_08017800(player);
    if (player->dirX != DIR_NONE)
    {
        Sub_08032248(player, player->dirX);
        if (result == DRILL_NONE)
            Sub_08011998(player, player->dirX);
    }
    result = Sub_080119C8(player);
    if (result == DIR_LEFT)
        result = 0x6B;
    else
        result = 0x6C;
    Sub_080213F4(player, result);
    result = Sub_0802FAB4(player);
    if (result & MOVE_HIT_X)
        player->speed.x.fixed = 0;
    if (result & MOVE_HIT_Y)
    {
        player->speed.y.fixed = 0;
        Sub_08011B34(player);
        Sub_0807F588(player->gs, 0);
        Sub_0802FF2C(player, PLAYER_STATE_CARRY, 1);
        Sub_08017C24(player->gs, 3);
    }
    else
    {
        player->step = 1;
    }
    return STATE_WAIT;
}

// 0x080832A8
void Sub_080832A8(struct GameState *gs, struct Enemy *block, u32 arg2)
{
    struct Player *player = Sub_08011720(gs);

    Sub_0802FF2C(player, PLAYER_STATE_CARRY, 0);
    player->work.carry.unk0 = arg2;
    player->work.carry.block = block;
}

// 0x080832D0
struct Enemy *Sub_080832D0(struct GameState *gs)
{
    return Sub_08011720(gs)->work.carry.block;
}

// Side of the player the last hit pushes the block to
// 0x080832E4
s32 Sub_080832E4(struct Player *player)
{
    struct MapOffset hitPos;
    struct MapOffset pos;
    struct MapRect body;

    Sub_08011AA0(player, &hitPos);
    Sub_08011834(player, &pos);
    Sub_0802E55C(player, &body);
    if (pos.x > hitPos.x)
        return DIR_RIGHT;
    return DIR_LEFT;
}

// Vertical movement of the carried block while walking
// 0x08083320
s32 Sub_08083320(struct GameState *gs)
{
    struct Player *player = Sub_08011720(gs);
    s32 offset = 0;
    s32 anim = Sub_08031120(player);

    if (anim == 0x6D || anim == 0x6E)
    {
        const struct AnimOffsetCmd *frames = Sub_08031138(Sub_0803112C(player))->frames;
        s32 frame = player->sprites[0]->anim.index;

        if (frame > 6)
            frame--;
        offset = frames[frame].y - 1;
    }
    return offset;
}

// ---------------------------------------------------------------- Geared jump

// 0x08083364
u8 Sub_08083364(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_08392578);
}

// 0x08083378
s32 Sub_08083378(struct Player *player)
{
    s32 facing;

    Sub_0802FD6C(player);
    Sub_08011988(player, 1, 0);
    Sub_08017734(player);
    player->sliding = 0;
    player->airTurn = 1;
    facing = Sub_080119D8(player);
    Sub_08083648(player, facing, player->gear);
    player->work.jump.facing = facing;
    player->work.jump.gear = player->gear;
    player->work.jump.framesLeft = Sub_0808368C(player->gear);
    player->work.jump.effectFrames = Sub_0808369C(player->gear);
    player->work.jump.drillDelay = 6;
    Sub_08029E54(117);
    player->step = 1;
    return STATE_NEXT;
}

// 0x080833F0
s32 Sub_080833F0(struct Player *player)
{
    s32 drillState = Sub_08017800(player);

    if (player->work.jump.drillDelay != 0)
    {
        if (drillState != DRILL_NONE)
            Sub_08017734(player);
        drillState = DRILL_NONE;
    }
    else if (drillState == DRILL_IDLE)
    {
        if (player->dirX != DIR_NONE)
            Sub_08011998(player, player->dirX);
        Sub_080119D0(player, Sub_08030594(Sub_080119C8(player), player->direction));
        Sub_08017884(player, 3);
    }
    else
    {
        if (player->dirX != DIR_NONE)
            Sub_08011998(player, player->dirX);
    }
    if (drillState == DRILL_START && Sub_080213E8(player) == TRUE)
        Sub_08017884(player, 2);
    if (drillState == DRILL_TURN)
    {
        if (Sub_080358DC(player) == 2)
        {
            Sub_0802FF2C(player, PLAYER_STATE_4, 0);
            return STATE_CHANGED;
        }
        if (Sub_08056D50(player) == TRUE)
        {
            Sub_0802FF2C(player, PLAYER_STATE_11, 0);
            return STATE_CHANGED;
        }
        if (Sub_08056564(player) == TRUE)
        {
            Sub_0802FF2C(player, PLAYER_STATE_10, 0);
            return STATE_CHANGED;
        }
        if (Sub_08036D44(player) == TRUE)
        {
            Sub_0802FF2C(player, PLAYER_STATE_5, 0);
            return STATE_CHANGED;
        }
        if (Sub_0803778C(player) == TRUE)
        {
            Sub_0802FF2C(player, PLAYER_STATE_9, 0);
            return STATE_CHANGED;
        }
    }
    player->step = 2;
    return STATE_NEXT;
}

// 0x080834DC
s32 Sub_080834DC(struct Player *player)
{
    s32 result = Sub_08017800(player);

    if (result == DRILL_NONE)
    {
        s32 facing = Sub_080119C8(player);

        if (facing == player->work.jump.facing)
        {
            if (facing == DIR_LEFT)
                Sub_080213F4(player, 0x1A);
            else
                Sub_080213F4(player, 0x1B);
        }
        else
        {
            if (player->speed.y.part.pixel <= 0)
                Sub_080213F4(player, Sub_08021118(facing));
            else
                Sub_080213F4(player, Sub_08021128(facing));
        }
    }
    else
    {
        s32 dir = Sub_080119D4(player);

        Sub_080213F4(player, Sub_080210DC(dir, Sub_080119C8(player)));
    }
    result = Sub_0802FAB4(player);
    if (result & MOVE_HIT_X)
        player->speed.x.fixed = 0;
    if (result & MOVE_HIT_Y)
    {
        if (player->speed.y.fixed < 0)
        {
            player->speed.y.fixed -= player->speed.y.fixed >> 1;
            player->speed.y.fixed -= player->speed.y.fixed >> 1;
            if (player->speed.y.fixed < 0)
                player->speed.y.fixed = 0;
        }
        Sub_0802FF2C(player, PLAYER_STATE_FALL, 0);
        return STATE_WAIT;
    }
    Sub_08083668(player, player->work.jump.gear);
    if (player->work.jump.effectTimer == 0)
        Sub_08080094(player, player->work.jump.facing);
    player->step = 3;
    return STATE_NEXT;
}

// 0x080835E0
s32 Sub_080835E0(struct Player *player)
{
    if (player->work.jump.framesLeft != 0)
        player->work.jump.framesLeft--;
    if (player->work.jump.effectTimer <= 0)
        player->work.jump.effectTimer = 4;
    if (player->work.jump.effectFrames != 0)
    {
        player->work.jump.effectFrames--;
        player->work.jump.effectTimer--;
    }
    if (player->work.jump.drillDelay != 0)
        player->work.jump.drillDelay--;
    if (player->work.jump.framesLeft == 0)
        Sub_0802FF2C(player, PLAYER_STATE_FALL, 0);
    else
        player->step = 1;
    return STATE_WAIT;
}

// 0x08083648
void Sub_08083648(struct Player *player, s32 facing, s32 gear)
{
    const struct FixedVec *speeds = gUnk_083925EC[facing];

    player->speed = speeds[gear];
}

// 0x08083668
void Sub_08083668(struct Player *player, s32 gear)
{
    gUnk_030056FC = gUnk_083925FC[gear];
    player->speed.y.fixed += gUnk_030056FC;
}

// 0x0808368C
s32 Sub_0808368C(s32 gear)
{
    return gUnk_08392608[gear];
}

// 0x0808369C
s32 Sub_0808369C(s32 gear)
{
    return gUnk_08392614[gear];
}

// ---------------------------------------------------------------- Pose held on the ground

// 0x080836AC
u8 Sub_080836AC(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_08392588);
}

// 0x080836C0
void Sub_080836C0(struct Player *player, s32 *nextState)
{
    if (*nextState != PLAYER_STATE_POSE_END)
    {
        Sub_08011A40(player, 2);
        Sub_080B34A0(player, 0);
    }
}

// 0x080836E0
s32 Sub_080836E0(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08017734(player);
    Sub_08011988(player, 0, 0);
    if (!Sub_0802FF0C(player))
        player->step = 2;
    else
        player->step = 1;
    return STATE_NEXT;
}

// 0x08083714
s32 Sub_08083714(struct Player *player)
{
    if (!Sub_0802F398(player))
    {
        Sub_0802FF2C(player, PLAYER_STATE_FALL, 0);
        return STATE_CHANGED;
    }
    Sub_0803210C(player);
    Sub_0802FAB4(player);
    player->speed.x.fixed = 0;
    if (!Sub_0802FD98(player))
        player->step = 2;
    if (Sub_080119C8(player) == DIR_LEFT)
        Sub_080213F4(player, 6);
    else
        Sub_080213F4(player, 7);
    return STATE_WAIT;
}

// 0x08083778
s32 Sub_08083778(struct Player *player)
{
    Sub_08029E54(36);
    Sub_080B34A0(player, 1);
    player->sliding = 0;
    player->speed.x.fixed = 0;
    player->speed.y.fixed = 0;
    if (Sub_080119C8(player) == DIR_LEFT)
        Sub_080213F4(player, 0x77);
    else
        Sub_080213F4(player, 0x78);
    player->step = 3;
    return STATE_NEXT;
}

// 0x080837C4
s32 Sub_080837C4(struct Player *player)
{
    if (!Sub_0802F398(player))
    {
        Sub_0802FF2C(player, PLAYER_STATE_FALL, 0);
        return STATE_CHANGED;
    }
    if (Sub_08017800(player) != DRILL_IDLE)
        Sub_08017884(player, 1);
    Sub_0802FAB4(player);
    player->step = 4;
    return STATE_NEXT;
}

// 0x08083804
s32 Sub_08083804(struct Player *player)
{
    if (player->work.timer <= 5 && ++player->work.timer > 5)
        Sub_08011A38(player, 2);
    if (Sub_080213C8(player) == TRUE && Sub_080119F0(player, KEY_B))
        Sub_0802FF2C(player, PLAYER_STATE_POSE_END, 0);
    else
        player->step = 3;
    return STATE_WAIT;
}

// 0x08083858
bool32 Sub_08083858(struct Player *player)
{
    if (Sub_08011A04(player, KEY_B))
        return TRUE;
    return FALSE;
}

// 0x08083870
u8 Sub_08083870(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_0839259C);
}

// 0x08083884
void Sub_08083884(struct Player *player, s32 *nextState)
{
    Sub_08011A40(player, 2);
    Sub_080B34A0(player, 0);
}

// 0x0808389C
s32 Sub_0808389C(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08017734(player);
    Sub_08011988(player, 0, 0);
    Sub_080B34A0(player, 2);
    player->sliding = 0;
    player->speed.x.fixed = 0;
    player->speed.y.fixed = 0;
    if (Sub_080119C8(player) == DIR_LEFT)
        Sub_080213F4(player, 0x79);
    else
        Sub_080213F4(player, 0x7A);
    player->step = 1;
    return STATE_NEXT;
}

// 0x080838F4
s32 Sub_080838F4(struct Player *player)
{
    if (!Sub_0802F398(player))
    {
        Sub_0802FF2C(player, PLAYER_STATE_FALL, 0);
        return STATE_CHANGED;
    }
    if (Sub_08017800(player) != DRILL_IDLE)
        Sub_08017884(player, 1);
    Sub_0802FAB4(player);
    player->step = 2;
    return STATE_NEXT;
}

// 0x08083934
s32 Sub_08083934(struct Player *player)
{
    if (player->work.timer <= 5 && ++player->work.timer > 5)
        Sub_08011A40(player, 2);
    if (Sub_080213C8(player) == TRUE)
        Sub_0802FF2C(player, 0, 0);
    else
        player->step = 1;
    return STATE_WAIT;
}

// ---------------------------------------------------------------- Thrown

// 0x08083978
u8 Sub_08083978(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_083925A8);
}

// 0x0808398C
void Sub_0808398C(struct Player *player, s32 *nextState)
{
}

// 0x08083990
s32 Sub_08083990(struct Player *player)
{
    Sub_08017734(player);
    player->sliding = 0;
    player->speed.x.fixed = player->work.thrown.speed.x.fixed;
    player->speed.y.fixed = player->work.thrown.speed.y.fixed;
    player->work.thrown.direction = Sub_0802FBE4(&player->speed);
    player->step = 1;
    return STATE_NEXT;
}

// 0x080839D0
s32 Sub_080839D0(struct Player *player)
{
    if (Sub_08017800(player) != DRILL_NONE)
        Sub_08017734(player);
    player->step = 2;
    return STATE_NEXT;
}

// 0x080839F0
s32 Sub_080839F0(struct Player *player)
{
    s32 direction;
    s32 distance;
    u32 hit;

    Sub_080213F4(player, player->work.thrown.anim);
    direction = player->work.thrown.direction;
    hit = Sub_0802FAB4(player);
    if (hit & MOVE_HIT_X)
    {
        player->speed.x.fixed = 0;
        if (direction == DIR_LEFT || direction == DIR_RIGHT)
        {
            Sub_0802FF2C(player, PLAYER_STATE_FALL, 0);
            return STATE_WAIT;
        }
    }
    if (hit & MOVE_HIT_Y)
    {
        player->speed.y.fixed = 0;
        if (direction == DIR_UP || direction == DIR_DOWN)
        {
            Sub_0802FF2C(player, PLAYER_STATE_FALL, 0);
            return STATE_WAIT;
        }
    }
    if (direction == DIR_LEFT || direction == DIR_RIGHT)
        distance = player->speed.x.fixed;
    else
        distance = player->speed.y.fixed;
    if (distance < 0)
        distance = -distance;
    player->work.thrown.distance -= distance;
    if (player->work.thrown.distance <= 0)
        Sub_0802FF2C(player, PLAYER_STATE_FALL, 0);
    return STATE_WAIT;
}

// 0x08083A88
void Sub_08083A88(struct GameState *gs, const struct FixedVec *speed, s32 distance, s32 anim)
{
    struct Player *player = Sub_08011720(gs);

    Sub_0802FF2C(player, PLAYER_STATE_THROWN, 0);
    player->work.thrown.speed.x.fixed = speed->x.fixed;
    player->work.thrown.speed.y.fixed = speed->y.fixed;
    player->work.thrown.distance = distance;
    player->work.thrown.anim = anim;
}

// 0x08083AC8
void Sub_08083AC8(struct GameState *gs, const struct FixedVec *speed, s32 distance, s32 anim)
{
    struct Player *player = Sub_08011720(gs);

    Sub_0802FF2C(player, PLAYER_STATE_THROWN_2, 0);
    player->work.thrown.speed.x.fixed = speed->x.fixed;
    player->work.thrown.speed.y.fixed = speed->y.fixed;
    player->work.thrown.distance = distance;
    player->work.thrown.anim = anim;
}

// ---------------------------------------------------------------- Idle state

// 0x08083B08
u8 Sub_08083B08(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_083925B4);
}

// 0x08083B1C
s32 Sub_08083B1C(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08017734(player);
    Sub_08011988(player, 0, 0);
    player->step++;
    return STATE_NEXT;
}

// 0x08083B44
s32 Sub_08083B44(struct Player *player)
{
    Sub_08017734(player);
    return STATE_WAIT;
}
