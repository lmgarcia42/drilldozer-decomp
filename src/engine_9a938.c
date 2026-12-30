#include "engine_9a938.h"

#define A_BUTTON                0x0001
#define B_BUTTON                0x0002
#define DPAD_DOWN               0x0080
#define DPAD_OTHERS             0x0070

#define SOUND_DASH              0x15
#define SOUND_WIND_UP           0x7B
#define SOUND_RELEASE           0xA0
#define SOUND_WOUND_UP          0xEC
#define SOUND_RELEASE_2         0xED

// Indices into gPlayerStates
#define PLAYER_STATE_IDLE       0x00
#define PLAYER_STATE_WALK       0x01
#define PLAYER_STATE_FALL       0x02
#define PLAYER_STATE_JUMP       0x03
#define PLAYER_STATE_E          0x0E
#define PLAYER_STATE_13         0x13
#define PLAYER_STATE_DASH       0x24
#define PLAYER_STATE_WIND_UP    0x2A

#define PLAYER_ANIM_WIND_UP_R   0xAE
#define PLAYER_ANIM_WIND_UP_L   0xAF
#define PLAYER_ANIM_RELEASE_R   0xB0
#define PLAYER_ANIM_RELEASE_L   0xB1

// Results of the step functions
#define STEP_CONTINUE           0
#define STEP_NEXT               1
#define STEP_LEFT_STATE         2

// Results of the movement functions: axis that was stopped
#define MOVE_HIT_X              1
#define MOVE_HIT_Y              2

#define DASH_LENGTH             0x440000
#define DASH_EXIT_SPEED         0x30000
#define DASH_IMAGE_COUNT        17
#define DASH_IMAGE_TIME         8

#define WIND_UP_TIME            30

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern struct Player *Sub_08011720(struct GameState *gs);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);      // Position of the player
extern struct SpriteObj *Sub_080117D4(struct GameState *gs);
extern void Sub_08011834(struct Player *player, struct MapOffset *out);
extern u32 Sub_080118A4(struct Player *player);
extern u8 Sub_080118A8(struct GameState *gs);                               // State of the player
extern void Sub_08011988(struct Player *player, u32 val5C, u32 val60);
extern s32 Sub_080119C8(struct Player *player);
extern void Sub_080119D0(struct Player *player, u32 val);
extern u16 Sub_080119F0(struct Player *player, u16 keys);                   // Pressed keys
extern u16 Sub_08011A04(struct Player *player, u16 keys);                   // Held keys
extern u32 Sub_08011A48(struct Player *player, u32 flags);
extern s32 Sub_08017800(struct Player *player);
extern void Sub_08020DC0(struct GameState *gs, struct SpriteObj *sprite);
extern void Sub_08020F30(struct Player *player, s32 paletteId);
extern void Sub_08020F44(struct Player *player);
extern u8 Sub_080213C8(struct Player *player);
extern void Sub_080213F4(struct Player *player, s32 anim);
extern void Sub_08029E54(u16 song);
extern bool32 Sub_0802E4B8(struct Player *player, const DashStepFunc *steps);
extern bool32 Sub_0802F398(struct Player *player);                          // Is on the ground
extern bool32 Sub_0802F488(struct Player *player);                          // Is there a low ceiling
extern u32 Sub_0802FAB4(struct Player *player);
extern void Sub_0802FD6C(struct Player *player);
extern void Sub_0802FF2C(struct Player *player, s32 state, s32 step);
extern bool32 Sub_080304D8(struct Player *player);
extern bool32 Sub_0803052C(struct Player *player);
extern s32 Sub_08031120(struct Player *player);
extern void Sub_0803210C(struct Player *player);
extern bool32 Sub_08057A38(struct Player *player);
extern void Sub_080B34A0(struct Player *player, s32 arg);

// ---------------------------------------------------------------- Dash

// 0x0809A938
u8 Sub_0809A938(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_083E9CFC);
}

// 0x0809A94C
void Sub_0809A94C(struct Player *player)
{
    struct Entity *entity;

    Sub_08020F44(player);
    Sub_080B34A0(player, 0);
    /* FAKEMATCH: a real loop would load the address of the template only once */
again:
    entity = Sub_0807E694(gUnk_083E9D10.update);
    if (entity != NULL)
    {
        Sub_0807E4B4(entity);
        goto again;
    }
}

// 0x0809A97C
s32 Sub_0809A97C(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08011988(player, 0, 1);
    Sub_08020F30(player, 4);
    Sub_080B34A0(player, 6);
    player->unk074 = 0;
    player->speedY = 0;
    player->work.dash.facing = Sub_080119C8(player);
    if (player->work.dash.facing < FACING_RIGHT)
        player->work.dash.facing = FACING_RIGHT;
    Sub_080119D0(player, player->work.dash.facing);
    player->work.dash.imageDistance = gUnk_083E9E88[player->work.dash.imageCount];
    player->step = 1;
    Sub_08029E54(SOUND_DASH);
    Sub_0809B0E4(player, player->work.dash.facing);
    return STEP_NEXT;
}

// 0x0809AA00
s32 Sub_0809AA00(struct Player *player)
{
    s32 value;                                  // animation, then the result of the movement
    bool32 atTopSpeed;

    if (Sub_0809AC14(player) == TRUE)
        return STEP_LEFT_STATE;

    value = player->work.dash.facing == FACING_RIGHT ? 0x82 : 0x83;
    Sub_080213F4(player, value);
    atTopSpeed = Sub_0809ACA8(player);
    value = Sub_0802FAB4(player);
    Sub_0809AD40(player);
    if (value & MOVE_HIT_X)
    {
        player->speedX = 0;
        player->step = 4;
    }
    else if (atTopSpeed == TRUE)
    {
        player->step = 2;
        Sub_0809B288(player, player->work.dash.facing);
    }
    player->work.dash.canJump = TRUE;
    return STEP_CONTINUE;
}

// 0x0809AA78
s32 Sub_0809AA78(struct Player *player)
{
    s32 value;                                  // animation, then the results of the movement

    if (Sub_0809AC14(player) == TRUE)
        return STEP_LEFT_STATE;

    value = player->work.dash.facing == FACING_RIGHT ? 0x84 : 0x85;
    Sub_080213F4(player, value);
    value = Sub_0802FAB4(player);
    if (value & MOVE_HIT_X)
    {
        player->speedX = 0;
        player->step = 4;
    }
    else
    {
        Sub_0809ADB4(player);
        value = Sub_0809AD40(player);
        if (value == TRUE)
            player->step = 3;
    }
    player->work.dash.frames++;
    return STEP_CONTINUE;
}

// 0x0809AAE8
s32 Sub_0809AAE8(struct Player *player)
{
    s32 value;                                  // animation, then the result of the movement
    bool32 hasStopped;

    if (Sub_0809AC14(player) == TRUE)
        return STEP_LEFT_STATE;

    value = player->work.dash.facing == FACING_RIGHT ? 0x84 : 0x85;
    Sub_080213F4(player, value);
    hasStopped = Sub_0809ACF8(player);
    value = Sub_0802FAB4(player);
    Sub_0809AD40(player);
    if ((value & MOVE_HIT_X) || hasStopped == TRUE)
    {
        player->speedX = 0;
        player->step = 4;
    }
    player->work.dash.frames++;
    return STEP_CONTINUE;
}

// 0x0809AB54
s32 Sub_0809AB54(struct Player *player)
{
    s32 value;                                  // is there a low ceiling, then the animation

    if (Sub_0809AC14(player) == TRUE)
        return STEP_LEFT_STATE;

    if (!Sub_0802F398(player))
    {
        Sub_0809AE34(player, PLAYER_STATE_FALL);
        return STEP_LEFT_STATE;
    }
    value = Sub_0802F488(player);
    if (Sub_08011A04(player, DPAD_DOWN) != DPAD_DOWN && Sub_08011A04(player, DPAD_OTHERS) && !value)
    {
        Sub_0809AE34(player, PLAYER_STATE_WALK);
        return STEP_LEFT_STATE;
    }
    if (Sub_0803052C(player) == TRUE && !value)
    {
        Sub_0809AE34(player, PLAYER_STATE_E);
        return STEP_LEFT_STATE;
    }

    Sub_0802FAB4(player);
    value = player->work.dash.facing == FACING_RIGHT ? 0x86 : 0x87;
    Sub_080213F4(player, value);
    if (++player->work.dash.stopTimer > 7)
        Sub_0809AE34(player, PLAYER_STATE_IDLE);
    player->work.dash.frames++;
    player->work.dash.stopped = TRUE;
    return STEP_CONTINUE;
}

// 0x0809AC14
// Actions that end the dash early
bool32 Sub_0809AC14(struct Player *player)
{
    s32 drillState = Sub_08017800(player);
    bool32 isLow = Sub_0802F488(player);

    switch (drillState)
    {
    case 0:
        break;
    case 1:
        if (isLow)
            break;
        if (Sub_08011A04(player, DPAD_DOWN) && Sub_08057A38(player) == TRUE)
        {
            Sub_0809AE34(player, PLAYER_STATE_13);
            return TRUE;
        }
        if (!Sub_0802F398(player))
            player->speedX = 0;
        Sub_0809AE34(player, PLAYER_STATE_WALK);
        return TRUE;
    }
    if (player->work.dash.canJump == TRUE && Sub_08011A04(player, DPAD_DOWN) != DPAD_DOWN
     && Sub_080304D8(player) == TRUE && !isLow)
    {
        Sub_0809AE34(player, PLAYER_STATE_JUMP);
        return TRUE;
    }
    return FALSE;
}

// 0x0809ACA8
// Speeds up; returns TRUE at top speed
bool32 Sub_0809ACA8(struct Player *player)
{
    s32 index = player->work.dash.facing - FACING_RIGHT;
    s32 topSpeed;

    player->speedX += gUnk_083E9E78[index].x;
    topSpeed = gUnk_083E9E68[index].x;
    if (index == 0)
    {
        if (player->speedX <= topSpeed)
        {
            player->speedX = topSpeed;
            return TRUE;
        }
    }
    else
    {
        if (player->speedX >= topSpeed)
        {
            player->speedX = topSpeed;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x0809ACF8
// Slows down; returns TRUE after stopping
bool32 Sub_0809ACF8(struct Player *player)
{
    s32 index = player->work.dash.facing - FACING_RIGHT;

    player->speedX -= gUnk_083E9E78[index].x;
    if (index == 0)
    {
        if (player->speedX >= 0)
        {
            player->speedX = 0;
            return TRUE;
        }
    }
    else
    {
        if (player->speedX <= 0)
        {
            player->speedX = 0;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x0809AD40
bool32 Sub_0809AD40(struct Player *player)
{
    s32 speed = player->speedX;

    if (player->work.dash.facing == FACING_RIGHT)
        speed = -speed;
    player->work.dash.distance += speed;
    if (player->work.dash.distance >= DASH_LENGTH)
        return TRUE;
    return FALSE;
}

// 0x0809AD7C
// Can the player start to dash
bool32 Sub_0809AD7C(struct Player *player)
{
    if (!Sub_08011A48(player, 0x21) && Sub_08011A04(player, DPAD_DOWN) && Sub_080119F0(player, A_BUTTON))
        return TRUE;
    return FALSE;
}

// 0x0809ADB4
void Sub_0809ADB4(struct Player *player)
{
    s32 speed;

    if (player->work.dash.imageCount < DASH_IMAGE_COUNT)
    {
        speed = player->speedX;
        if (player->work.dash.facing == FACING_RIGHT)
            speed = -speed;
        player->work.dash.imageDistance -= speed;
        if (player->work.dash.imageDistance <= 0)
        {
            Sub_0807E46C(&gUnk_083E9D10, 0, 0, player->work.dash.imageCount, (u32)&player->work.dash.frames);
            player->work.dash.imageCount++;
            player->work.dash.imageDistance = gUnk_083E9E88[player->work.dash.imageCount];
            if (player->work.dash.imageCount & 1)
                Sub_0809B3BC(player, player->work.dash.facing);
        }
    }
}

// 0x0809AE34
void Sub_0809AE34(struct Player *player, s32 state)
{
    if (player->speedX > DASH_EXIT_SPEED)
        player->speedX = DASH_EXIT_SPEED;
    else if (player->speedX < -DASH_EXIT_SPEED)
        player->speedX = -DASH_EXIT_SPEED;
    Sub_0802FF2C(player, state, 0);
}

// ---------------------------------------------------------------- Afterimages of the dash

// 0x0809AE64
bool32 Sub_0809AE64(struct Entity *entity, struct AfterimageFx *fx)
{
    if (!Sub_0809AF48(entity, fx))
        return FALSE;
    fx->sprite->hidden = TRUE;
    return TRUE;
}

// 0x0809AE80
void Sub_0809AE80(struct Entity *entity, struct AfterimageFx *fx)
{
    Sprite_Clear((struct Sprite *)fx->sprite);
}

// 0x0809AE8C
void Sub_0809AE8C(struct Entity *entity, struct AfterimageFx *fx)
{
    fx->hidden = fx->sprite->hidden;
    fx->oam = fx->sprite->oam.hw;
    Sprite_Clear((struct Sprite *)fx->sprite);
}

// 0x0809AEA4
void Sub_0809AEA4(struct Entity *entity, struct AfterimageFx *fx)
{
    if (!Sub_0809AF48(entity, fx))
    {
        Sub_0807E5AC(entity);
    }
    else
    {
        Sub_0809AF74(entity, fx);
        fx->sprite->hidden = fx->hidden;
    }
}

// 0x0809AED0
void Sub_0809AED0(struct Entity *entity, struct AfterimageFx *fx)
{
    if (!fx->isPlaced)
    {
        fx->isPlaced = TRUE;
        fx->position = SPRITE_POSITION(Sub_080117D4(ENTITY_GS(entity)));
    }
    if (Sub_080118A8(ENTITY_GS(entity)) != PLAYER_STATE_DASH || fx->timer >= DASH_IMAGE_TIME)
    {
        Sub_0807E4B4(entity);
        return;
    }
    if (++fx->timer >= DASH_IMAGE_TIME)
    {
        u32 flicker = Sub_0807E628(entity) & 1;

        fx->sprite->hidden = flicker;
        Sub_0809AF74(entity, fx);
        Sub_0807EAC0(fx->sprite);
    }
    else
    {
        Sub_0809AF74(entity, fx);
        Sub_0807EAA0(fx->sprite);
    }
}

// 0x0809AF48
bool32 Sub_0809AF48(struct Entity *entity, struct AfterimageFx *fx)
{
    fx->sprite = (struct SpriteObj *)Sprite_Alloc(0, 0, 0x95 - ENTITY_ARG(entity));
    if (fx->sprite == NULL)
        return FALSE;
    fx->sprite->useCamera = TRUE;
    return TRUE;
}

// 0x0809AF74
void Sub_0809AF74(struct Entity *entity, struct AfterimageFx *fx)
{
    fx->sprite->oam.hw = Sub_080117D4(ENTITY_GS(entity))->oam.hw;
    fx->sprite->oam.bits.paletteNum = 1;
    SPRITE_POSITION(fx->sprite) = fx->position;
}

// ---------------------------------------------------------------- Start of the dash

// 0x0809AFA8
bool32 Sub_0809AFA8(struct Entity *entity, struct DashStartFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_083E9D70, entity->x, entity->y, 0x96);
    if (fx->sprite == NULL)
        return FALSE;
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_Start(fx->sprite, 0, 0);
    return TRUE;
}

// 0x0809AFE4
void Sub_0809AFE4(struct Entity *entity, struct DashStartFx *fx)
{
    Sub_0807E98C(fx->sprite);
}

// 0x0809AFF0
void Sub_0809AFF0(struct Entity *entity, struct DashStartFx *fx)
{
    fx->hidden = fx->sprite->hidden;
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x0809B010
void Sub_0809B010(struct Entity *entity, struct DashStartFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_083E9D70, entity->x, entity->y, 0x96);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    fx->sprite->hidden = fx->hidden;
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_083E9D38, 0);
    Sub_0807EA14(entity, fx->sprite);
    Sub_0807EAC0(fx->sprite);
}

// 0x0809B070
void Sub_0809B070(struct Entity *entity, struct DashStartFx *fx)
{
    if (fx->step == 0)
    {
        if (ENTITY_ARG(entity) == FACING_RIGHT)
            fx->sprite->anim.hFlip = TRUE;
        SpriteAnim_Start(fx->sprite, 0, 0);
        fx->step++;
    }
    if (fx->delay == 0)
    {
        fx->sprite->hidden = FALSE;
        SpriteAnimOffset_Update(fx->sprite, gUnk_083E9D38, 0);
        if (fx->sprite->anim.event == 4)
            fx->delay = 1;
    }
    else
    {
        fx->sprite->hidden = TRUE;
        fx->delay--;
    }
    Sub_0807EAF0(entity, fx->sprite);
    if (fx->sprite->anim.event == 1)
        Sub_0807E4B4(entity);
}

// 0x0809B0E4
void Sub_0809B0E4(struct Player *player, s32 facing)
{
    struct MapOffset pos;

    Sub_08011834(player, &pos);
    pos.y -= 12;
    if (facing == FACING_RIGHT)
        pos.x += 20;
    else
        pos.x -= 20;
    Sub_0807E46C(&gUnk_083E9D7C, pos.x, pos.y, facing, 0);
}

// ---------------------------------------------------------------- In front of the dashing player

// 0x0809B134
bool32 Sub_0809B134(struct Entity *entity, struct DashFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_083E9DBC, entity->x, entity->y, 0x7F);
    if (fx->sprite == NULL)
        return FALSE;
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_Start(fx->sprite, 0, 0);
    return TRUE;
}

// 0x0809B170
void Sub_0809B170(struct Entity *entity, struct DashFx *fx)
{
    Sub_0807E98C(fx->sprite);
}

// 0x0809B17C
void Sub_0809B17C(struct Entity *entity, struct DashFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x0809B194
void Sub_0809B194(struct Entity *entity, struct DashFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_083E9DBC, entity->x, entity->y, 0x7F);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_083E9DA4, 0);
    Sub_0807EA14(entity, fx->sprite);
    Sub_0807EAC0(fx->sprite);
}

// 0x0809B1F0
void Sub_0809B1F0(struct Entity *entity, struct DashFx *fx)
{
    struct MapOffset pos;

    if (Sub_0807E628(entity) == TRUE || Sub_080118A8(ENTITY_GS(entity)) != PLAYER_STATE_DASH)
    {
        Sub_0807E4B4(entity);
        return;
    }
    if (fx->step == 0)
    {
        if (ENTITY_ARG(entity) == FACING_RIGHT)
            fx->sprite->anim.hFlip = TRUE;
        SpriteAnim_Start(fx->sprite, 0, 0);
        fx->step++;
    }
    Sub_080117BC(ENTITY_GS(entity), &pos);
    if (ENTITY_ARG(entity) == FACING_RIGHT)
        pos.x += 18;
    else
        pos.x -= 18;
    entity->x = pos.x;
    entity->y = pos.y - 12;
    SpriteAnimOffset_Update(fx->sprite, gUnk_083E9DA4, 0);
    Sub_0807EADC(entity, fx->sprite);
}

// 0x0809B288
void Sub_0809B288(struct Player *player, s32 facing)
{
    Sub_0807E46C(&gUnk_083E9DC8, 0, 0, facing, (u32)&player->work.dash.stopped);
}

// ---------------------------------------------------------------- Dust of the dash

// 0x0809B2AC
bool32 Sub_0809B2AC(struct Entity *entity, struct DashFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D988, entity->x, entity->y, 0x83);
    if (fx->sprite == NULL)
        return FALSE;
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_Start(fx->sprite, 0, 0);
    return TRUE;
}

// 0x0809B2E8
void Sub_0809B2E8(struct Entity *entity, struct DashFx *fx)
{
    Sub_0807E98C(fx->sprite);
}

// 0x0809B2F4
void Sub_0809B2F4(struct Entity *entity, struct DashFx *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x0809B30C
void Sub_0809B30C(struct Entity *entity, struct DashFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D988, entity->x, entity->y, 0x83);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    Sub_08020DC0(ENTITY_GS(entity), fx->sprite);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_083E9DF0, 0);
    Sub_0807EA14(entity, fx->sprite);
    Sub_0807EAC0(fx->sprite);
}

// 0x0809B368
void Sub_0809B368(struct Entity *entity, struct DashFx *fx)
{
    if (fx->step == 0)
    {
        if (ENTITY_ARG(entity) == FACING_RIGHT)
            fx->sprite->anim.hFlip = TRUE;
        SpriteAnim_Start(fx->sprite, 0, 0);
        fx->step++;
    }
    SpriteAnimOffset_Update(fx->sprite, gUnk_083E9DF0, 0);
    Sub_0807EADC(entity, fx->sprite);
    if (fx->sprite->anim.event == 1)
        Sub_0807E4B4(entity);
}

// 0x0809B3BC
void Sub_0809B3BC(struct Player *player, s32 facing)
{
    struct MapOffset pos;

    Sub_08011834(player, &pos);
    Sub_0807E46C(&gUnk_083E9E18, pos.x, pos.y, facing, 0);
}

// ---------------------------------------------------------------- Winding up the drill

// 0x0809B3EC
u8 Sub_0809B3EC(struct Player *player)
{
    return Sub_0802E4B8(player, gUnk_083E9E58);
}

// 0x0809B400
void Sub_0809B400(struct Player *player)
{
    Sub_080B34A0(player, 0);
}

// 0x0809B40C
s32 Sub_0809B40C(struct Player *player)
{
    Sub_0802FD6C(player);
    Sub_08011988(player, 0, 0);
    Sub_08029E54(SOUND_WIND_UP);
    player->unk074 = 0;
    player->speedY = 0;
    player->step = 1;
    return STEP_NEXT;
}

// 0x0809B43C
s32 Sub_0809B43C(struct Player *player)
{
    if (Sub_0809B5B8(player, TRUE, TRUE) == 1)
        return STEP_LEFT_STATE;

    player->work.windUp.timer++;
    if (++player->work.windUp.soundTimer > gUnk_083E9E40[player->work.windUp.soundIndex])
    {
        player->work.windUp.soundTimer = 0;
        if (++player->work.windUp.soundIndex > 5)
            player->work.windUp.soundIndex = 5;
        Sub_08029E54(SOUND_WIND_UP);
    }
    if (Sub_080119C8(player) == FACING_RIGHT)
        Sub_080213F4(player, PLAYER_ANIM_WIND_UP_R);
    else
        Sub_080213F4(player, PLAYER_ANIM_WIND_UP_L);
    if (player->work.windUp.timer >= WIND_UP_TIME)
    {
        player->work.windUp.timer = 0;
        player->step = 2;
        Sub_080B34A0(player, 5);
        Sub_08029E54(SOUND_WOUND_UP);
    }
    return STEP_CONTINUE;
}

// 0x0809B4D8
s32 Sub_0809B4D8(struct Player *player)
{
    s32 facing;
    s32 anim;

    if (Sub_0809B5B8(player, FALSE, TRUE) == 1)
        return STEP_LEFT_STATE;

    if (++player->work.windUp.soundTimer > gUnk_083E9E40[player->work.windUp.soundIndex])
    {
        player->work.windUp.soundTimer = 0;
        if (++player->work.windUp.soundIndex > 5)
            player->work.windUp.soundIndex = 5;
        Sub_08029E54(SOUND_WIND_UP);
    }
    facing = Sub_080119C8(player);
    if (Sub_08011A04(player, B_BUTTON))
    {
        anim = PLAYER_ANIM_WIND_UP_L;
        if (facing == FACING_RIGHT)
            anim = PLAYER_ANIM_WIND_UP_R;
    }
    else
    {
        Sub_080B34A0(player, 0);
        Sub_08029E54(SOUND_RELEASE_2);
        Sub_08029E54(SOUND_RELEASE);
        player->step = 3;
        anim = PLAYER_ANIM_RELEASE_L;
        if (facing == FACING_RIGHT)
            anim = PLAYER_ANIM_RELEASE_R;
    }
    Sub_080213F4(player, anim);
    return STEP_CONTINUE;
}

// 0x0809B578
s32 Sub_0809B578(struct Player *player)
{
    if (Sub_0809B5B8(player, FALSE, FALSE) == 1)
        return STEP_LEFT_STATE;

    player->work.windUp.releaseTimer++;
    if (Sub_080213C8(player) == TRUE)
        Sub_0802FF2C(player, PLAYER_STATE_IDLE, 0);
    return STEP_CONTINUE;
}

// 0x0809B5B8
s32 Sub_0809B5B8(struct Player *player, s32 needsButton, s32 canJump)
{
    u32 hit;

    if (!Sub_0802F398(player))
    {
        Sub_0802FF2C(player, PLAYER_STATE_FALL, 0);
        return 1;
    }
    if (needsButton == TRUE && !Sub_08011A04(player, B_BUTTON))
    {
        Sub_0802FF2C(player, PLAYER_STATE_IDLE, 0);
        return 1;
    }
    if (canJump == TRUE && Sub_080119F0(player, A_BUTTON))
    {
        Sub_0802FF2C(player, PLAYER_STATE_JUMP, 0);
        return 2;
    }
    Sub_0803210C(player);
    hit = Sub_0802FAB4(player);
    if (hit & MOVE_HIT_X)
        player->speedX = 0;
    if (hit & MOVE_HIT_Y)
        player->speedY = 0;
    return 0;
}

// 0x0809B648
// Can the player start to wind up
bool32 Sub_0809B648(struct Player *player)
{
    if (Sub_080119F0(player, B_BUTTON))
        return TRUE;
    return FALSE;
}

// 0x0809B660
// Does the released drill reach that far
s32 Sub_0809B660(struct GameState *gs, s32 distance)
{
    struct Player *player = Sub_08011720(gs);
    s32 anim;
    s32 frame;

    if (Sub_080118A4(player) != PLAYER_STATE_WIND_UP)
        return 0;
    anim = Sub_08031120(player);
    if (anim != PLAYER_ANIM_RELEASE_R && anim != PLAYER_ANIM_RELEASE_L)
        return 0;
    frame = player->sprites[0]->anim.index;
    if (frame > gUnk_08398034)
        return 0;
    if (frame == gUnk_08398034)
        return 2;
    if (gUnk_08398038 >= distance && gUnk_08398038 - player->work.windUp.releaseTimer > distance)
        return 0;
    return 1;
}
