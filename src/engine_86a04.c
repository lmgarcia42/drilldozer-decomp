#include "engine_86928.h"

#define GAME_FLAG_LIFT_SCENE    0x69
#define SOUND_SCENE_RUMBLE      0x11D
#define SOUND_SCENE_CRASH       0xE3
#define MUSIC_SCENE_ALARM       0x154
#define MUSIC_SCENE_ESCAPE      0x162
#define SCENE_CAMERA_SPEED      0xA00

extern bool32 GameFlag_Get(struct GameState *gs, s32 flag);
extern void GameFlag_Set(struct GameState *gs, s32 flag);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern u8 Sub_0802A03C(void);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern bool32 Sub_080484E4(struct GameState *gs, u32 value, u32 part, struct MapOffset *out);
extern s16 Sub_080483B0(const struct MapOffset *from, const struct MapOffset *to, u16 speed, struct EnemyVec *velocity, u16 *angle);
extern void Sub_0800E044(struct GameState *gs, struct MapOffset *out);
extern bool32 Sub_0800E18C(struct GameState *gs, s16 *x, s16 *y);
extern void Sub_0806763C(struct GameState *gs, s32 mode, s32 arg2);
extern void Sub_0806B820(struct GameState *gs, s32 id);
extern bool32 Sub_0806B864(void);
extern s32 Sub_0807628C(struct GameState *gs);
extern struct Entity *Sub_080DC4A4(s32 x, s32 y, s32 arg2);
extern void Sub_080DC4D8(struct Entity *entity, s32 arg1);
extern struct Enemy *Sub_080E76AC(struct GameState *gs, s32 x, s32 y);
extern void Sub_080E76E0(struct Enemy *enemy, s32 arg1, s32 arg2);
extern void Sub_080E7718(struct Enemy *enemy, s32 arg1);

// 0x08086A04
s32 Sub_08086A04(struct LiftScene *scene)
{
    if (scene->step == 0)
    {
        Sub_0808701C(scene->gs, 0);
        return SCENE_NEXT;
    }
    return SCENE_RUN;
}

// 0x08086A20
s32 Sub_08086A20(struct LiftScene *scene)
{
    Sub_0808701C(scene->gs, 0);
    switch (scene->step)
    {
    case 0:
        scene->gs->keys.held = 0x10;
        if (++scene->timer2 > 50)
        {
            scene->gs->keys.pressed = 1;
            scene->gs->keys.held |= 1;
            scene->timer2 = 0;
            scene->step++;
        }
        break;
    case 1:
        scene->gs->keys.held = 0x11;
        if (++scene->timer2 > 25)
        {
            scene->timer2 = 0;
            scene->step++;
        }
        break;
    default:
        return SCENE_NEXT;
    }
    return SCENE_RUN;
}

// 0x08086A88
s32 Sub_08086A88(struct LiftScene *scene)
{
    switch (scene->step)
    {
    case 0:
        GameState_InitStickyLockFlags(scene->gs, 1);
        GameState_SetLockFlags(scene->gs, 1);
        Sub_0802140C(scene->gs, 1);
        scene->step++;
        break;
    case 1:
        if (++scene->timer > 10)
        {
            Sub_0802A0B0(SOUND_SCENE_RUMBLE);
            Sub_08029E54(SOUND_SCENE_CRASH);
            scene->timer = 0;
            scene->step++;
        }
        break;
    case 2:
        if (!Sub_0802A03C())
        {
            Sub_08029E54(SOUND_SCENE_RUMBLE);
            scene->step++;
        }
        break;
    case 3:
        Sub_0806B820(scene->gs, 6);
        Sub_0802140C(scene->gs, 0xBD);
        scene->step++;
        break;
    case 4:
        if (!Sub_0806B864())
            return SCENE_NEXT;
        break;
    }
    return SCENE_RUN;
}

// 0x08086B34
s32 Sub_08086B34(struct LiftScene *scene)
{
    struct MapOffset pos;
    s16 x;
    s16 y;
    u16 angle;

    switch (scene->step)
    {
    case 0:
        Sub_0802140C(scene->gs, 3);
        scene->step++;
        break;
    case 1:
        if (++scene->timer > 20)
            scene->step++;
        break;
    case 2:
        Sub_08011A20(scene->gs, 0);
        Sub_08087030(scene);
        Sub_0800E044(scene->gs, &pos);
        scene->frames = Sub_080483B0(&pos, &scene->target, SCENE_CAMERA_SPEED, &scene->velocity, &angle);
        scene->step++;
        break;
    case 3:
        x = scene->velocity.x.part.pixel;
        y = scene->velocity.y.part.pixel;
        scene->timer2++;
        if (--scene->frames <= 0 || Sub_0800E18C(scene->gs, &x, &y) == 1)
        {
            Sub_080762F8(scene->gs, MUSIC_SCENE_ESCAPE);
            scene->step++;
        }
        break;
    case 4:
        Sub_0806B820(scene->gs, 7);
        Sub_0802140C(scene->gs, 0xBD);
        scene->step++;
        break;
    case 5:
        if (!Sub_0806B864())
            scene->step++;
        break;
    case 6:
        x = -scene->velocity.x.part.pixel;
        y = -scene->velocity.y.part.pixel;
        if (--scene->timer2 <= 0 || Sub_0800E18C(scene->gs, &x, &y) == 1)
            scene->step++;
        break;
    default:
        Sub_08011A20(scene->gs, 1);
        Sub_0808708C(scene);
        return SCENE_NEXT;
    }
    return SCENE_RUN;
}

// 0x08086C58
s32 Sub_08086C58(struct LiftScene *scene)
{
    switch (scene->step)
    {
    case 0:
        Sub_08085F2C(scene->gs);
        Sub_0802140C(scene->gs, 1);
        scene->step++;
        break;
    case 1:
        if (++scene->timer == 20)
            Sub_08029E54(SOUND_SCENE_RUMBLE);
        if (scene->timer > 140)
        {
            Sub_0806B820(scene->gs, 8);
            Sub_0802140C(scene->gs, 0xBD);
            scene->step++;
        }
        break;
    case 2:
        if (!Sub_0806B864())
            scene->step++;
        break;
    default:
        return SCENE_NEXT;
    }
    return SCENE_RUN;
}

// 0x08086CD0
s32 Sub_08086CD0(struct LiftScene *scene)
{
    Sub_0808701C(scene->gs, 0);
    switch (scene->step)
    {
    case 0:
        GameState_ResetStickyLockFlags(scene->gs);
        GameState_ClearLockFlags(scene->gs, 1);
        scene->step++;
        break;
    case 1:
        scene->gs->keys.held = 0x10;
        if (++scene->timer > 45)
        {
            scene->timer = 0;
            scene->step++;
        }
        break;
    case 2:
        scene->gs->keys.pressed = 0x100;
        scene->gs->keys.held = 0x100;
        scene->step++;
        break;
    case 3:
        scene->gs->keys.held = 0x100;
        if (++scene->timer > 20)
            scene->step++;
        break;
    default:
        return SCENE_NEXT;
    }
    return SCENE_RUN;
}

// 0x08086D58
s32 Sub_08086D58(struct LiftScene *scene)
{
    switch (scene->step)
    {
    case 0:
        Sub_0800B380(scene->gs, 0);
        Sub_080762F8(scene->gs, MUSIC_SCENE_ALARM);
        Sub_0806763C(scene->gs, 0, 0);
        Sub_080673E0(0);
        scene->step++;
        break;
    case 1:
        if (Task_FindByFunc(Sub_08085F74) == NULL)
        {
            Sub_0800B380(scene->gs, 1);
            Sub_0806763C(scene->gs, 1, 0);
            scene->step++;
        }
        break;
    case 2:
        Sub_0808701C(scene->gs, 0);
        if (++scene->timer > 50)
            scene->step++;
        break;
    default:
        Sub_0808701C(scene->gs, 0);
        return SCENE_NEXT;
    }
    return SCENE_RUN;
}

// 0x08086DEC
s32 Sub_08086DEC(struct LiftScene *scene)
{
    struct MapOffset pos;
    s16 x;
    s16 y;
    u16 angle;
    s32 i;

    Sub_0808701C(scene->gs, 0);
    switch (scene->step)
    {
    case 0:
        Sub_08011A20(scene->gs, 0);
        Sub_08087030(scene);
        Sub_0800E044(scene->gs, &pos);
        scene->frames = Sub_080483B0(&pos, &scene->target, SCENE_CAMERA_SPEED, &scene->velocity, &angle);
        scene->velocity.x.fixed = 0;
        scene->step++;
        break;
    case 1:
        x = scene->velocity.x.part.pixel;
        y = scene->velocity.y.part.pixel;
        scene->timer2++;
        if (--scene->frames <= 0 || Sub_0800E18C(scene->gs, &x, &y) == 1)
            scene->step++;
        break;
    case 2:
        Sub_0806B820(scene->gs, 10);
        Sub_0802140C(scene->gs, 0xBD);
        scene->step++;
        break;
    case 3:
    case 5:
        if (!Sub_0806B864())
            scene->step++;
        break;
    case 4:
        Sub_0806B820(scene->gs, 11);
        Sub_0802140C(scene->gs, 0xBD);
        scene->step++;
        break;
    case 6:
        Sub_080DC4D8(scene->fx, 5);
        for (i = 0; i < SCENE_CHUNK_COUNT; i++)
            Sub_080E76E0(scene->chunks[i], 3, 0);
        scene->step++;
        break;
    case 7:
        scene->fx->x += 2;
        scene->chunks[0]->pos.x += 4;
        scene->chunks[1]->pos.x += 2;
        scene->chunks[2]->pos.x += 3;
        if (++scene->timer > 60)
        {
            Sub_080762F8(scene->gs, Sub_0807628C(scene->gs));
            scene->step++;
        }
        break;
    case 8:
        x = -scene->velocity.x.part.pixel;
        y = -scene->velocity.y.part.pixel;
        if (--scene->timer2 <= 0 || Sub_0800E18C(scene->gs, &x, &y) == 1)
            scene->step++;
        break;
    default:
        Sub_08011A20(scene->gs, 1);
        Sub_0808708C(scene);
        return SCENE_NEXT;
    }
    return SCENE_RUN;
}

// 0x08086F54
s32 Sub_08086F54(struct LiftScene *scene)
{
    Sub_0808701C(scene->gs, 0);
    switch (scene->step)
    {
    case 0:
        if (++scene->timer > 30)
        {
            scene->timer = 0;
            scene->step++;
        }
        break;
    case 1:
        Sub_0806B820(scene->gs, 12);
        Sub_0802140C(scene->gs, 0xBD);
        scene->step++;
        break;
    case 2:
        if (!Sub_0806B864())
            scene->step++;
        break;
    case 3:
        GameState_ResetStickyLockFlags(scene->gs);
        GameState_ClearLockFlags(scene->gs, 1);
        scene->step++;
        break;
    case 4:
        if (++scene->timer > 10)
        {
            scene->gs->keys.pressed = 2;
            scene->timer = 0;
            scene->step++;
        }
        break;
    default:
        if (++scene->timer > 30)
        {
            GameFlag_Set(scene->gs, GAME_FLAG_LIFT_SCENE);
            Sub_0800B380(scene->gs, 0);
            Sub_0806763C(scene->gs, 0, 0);
            return SCENE_DONE;
        }
        break;
    }
    return SCENE_RUN;
}

// 0x0808701C
void Sub_0808701C(struct GameState *gs, u16 mask)
{
    gs->keys.held &= mask;
    gs->keys.pressed &= mask;
}

// 0x08087030
void Sub_08087030(struct LiftScene *scene)
{
    s32 i;

    scene->fx = Sub_080DC4A4(scene->floorPos.x, scene->floorPos.y - 0x12, 10);
    Sub_0807E5CC(scene->fx, 1);
    Sub_0807E5F8(scene->fx, 8);
    for (i = 0; i < SCENE_CHUNK_COUNT; i++)
    {
        scene->chunks[i] = Sub_080E76AC(scene->gs, scene->floorPos.x + (i + 2) * 16, scene->floorPos.y - 8);
        Sub_080E7718(scene->chunks[i], 0xA0 - i);
    }
}

// 0x0808708C
void Sub_0808708C(struct LiftScene *scene)
{
    s32 i;

    Sub_0807E4B4(scene->fx);
    for (i = 0; i < SCENE_CHUNK_COUNT; i++)
        Sub_0801B1C4(scene->chunks[i]);
}
