#include "engine_ac084.h"
#include "engine_6763c.h"

#define SOUND_WALK              0x5C
#define SOUND_CAPSULE           0xB1

#define SONG_CAPSULE            0x15B
#define SONG_DEFAULT            0x180

#define GAME_FLAG_LOOKED_AROUND 0x68
#define GAME_FLAG_BOSS_SEEN     0x69
#define SEEN_DARK_ROOM          9

#define ENEMY_TYPE_NPC          0xD2
#define ENEMY_TYPE_CAPSULE      0xE2
#define OBJECT_NONE             0xFF
#define PALETTE_LIGHT           0xB1
#define PALETTE_MASK_PLAYER     0x10000

#define KEY_START               0x0008

#define TASK_PRIORITY_SCENE     0x1801

#define NPC_DARK                8

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_0800CCA4(struct GameState *gs, u32 roomId, u32 warpId, void *pos, void *callback);
extern void Sub_0800E044(struct GameState *gs, struct MapOffset *out);      // Camera position
extern bool32 Sub_0800E18C(struct GameState *gs, s16 *x, s16 *y);           // Move the camera
extern void Sub_0800E2A8(struct GameState *gs, const struct MapOffset *pos);
extern void Sub_08010E10(struct GameState *gs);
extern void Sub_08010E20(struct GameState *gs);
extern struct Player *Sub_08011720(struct GameState *gs);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);      // Player position
extern u8 Sub_080118A8(struct GameState *gs);                               // State of the player
extern void Sub_080118BC(struct GameState *gs, u32 hide);
extern void Sub_08011A40(struct Player *player, u32 flags);
extern void Sub_08011B28(void);
extern bool32 Sub_08012884(u32 paletteId);                                  // Release palette
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern u8 Sub_08019B88(void);                                               // Fade active?
extern void Sub_08019DC8(u32 mask, u8 level, u32 color);                    // Fade palettes
extern u8 Sub_080213D4(struct GameState *gs);                               // Player animation done?
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_08029DF4(u8 speed);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);
extern s32 Sub_080304C8(struct GameState *gs);                              // Facing of the player
extern void Sub_0806B810(struct GameState *gs, s32 id);
extern bool32 Sub_0806B864(void);
extern s32 Sub_0807628C(struct GameState *gs);
extern void Sub_080762F8(struct GameState *gs, u32 music);
extern void Sub_0807640C(struct GameState *gs, s32 song, u8 speed);
extern void Sub_080B3B7C(struct GameState *gs);
extern struct Enemy *Sub_080C1BD0(struct GameState *gs, u32 typeId, u32 param, s16 x, s16 y);
extern void Sub_080C1C14(struct Enemy *capsule);
extern void Sub_080C1CB8(struct Enemy *capsule, u8 priority);
extern void Sub_080C1EE0(struct Enemy *capsule, s32 arg1);
extern void Sub_080EDB80(struct GameState *gs, s32 arg1, s32 arg2);
extern void Sub_080EDBA8(void);

// ---------------------------------------------------------------- Camera looks up

// 0x080AC084
void Sub_080AC084(struct GameState *gs, u32 arg1, const struct MapOffset *pos)
{
    struct LookUpScene *scene = AllocZeroed(sizeof(struct LookUpScene));
    s32 searchPos;

    scene->gs = gs;
    scene->pos = *pos;
    Sub_0800B380(gs, 1);
    GameState_SetLockFlags(gs, 1);
    Sub_08011A20(gs, 0);
    searchPos = 0;
    scene->npc = Sub_0801BC0C(&searchPos, ENEMY_TYPE_NPC);
    Task_Create(Sub_080AC0DC, scene, TASK_PRIORITY_SCENE);
}

// 0x080AC0DC
void Sub_080AC0DC(struct Task *task, void *data)
{
    struct LookUpScene *scene = data;
    s32 result;

    do
        result = gUnk_08414040[scene->step](scene);
    while (result == SCENE_CONTINUE);
    if (result == SCENE_END)
    {
        Free(scene);
        Task_Destroy(task);
    }
}

// 0x080AC110
s32 Sub_080AC110(struct LookUpScene *scene)
{
    s32 facing = Sub_080304C8(scene->gs);

    if (facing == 2)
        facing = 0;
    else
        facing = 1;
    Sub_0802140C(scene->gs, facing);
    Sub_0806763C(scene->gs, 1, 0);
    scene->step = 1;
    return SCENE_WAIT;
}

// 0x080AC144
s32 Sub_080AC144(struct LookUpScene *scene)
{
    if (++scene->timer >= 30)
    {
        scene->timer = 0;
        scene->step = 2;
    }
    return SCENE_WAIT;
}

// 0x080AC160
s32 Sub_080AC160(struct LookUpScene *scene)
{
    Sub_0800E044(scene->gs, &scene->camera);
    scene->step = 3;
    return SCENE_CONTINUE;
}

// 0x080AC17C
s32 Sub_080AC17C(struct LookUpScene *scene)
{
    s16 dx = 0;
    s16 dy = -1;
    bool32 isBlocked = Sub_0800E18C(scene->gs, &dx, &dy);

    scene->moved.x += dx;
    scene->moved.y += dy;
    if (isBlocked == TRUE || scene->moved.y <= -88)
        scene->step = 4;
    return SCENE_WAIT;
}

// 0x080AC1D0
s32 Sub_080AC1D0(struct LookUpScene *scene)
{
    if (++scene->timer >= 30)
    {
        scene->timer = 0;
        scene->step = 5;
    }
    return SCENE_WAIT;
}

// 0x080AC1EC
s32 Sub_080AC1EC(struct LookUpScene *scene)
{
    s32 darkness = Sub_080ABE54(scene->npc);

    if (++scene->timer > 2)
    {
        darkness--;
        if (darkness < 0)
            darkness = 0;
        scene->timer = 0;
    }
    Sub_080ABE64(darkness);
    Sub_080ABE5C(scene->npc, darkness);
    if (darkness == 0)
        scene->step = 6;
    return SCENE_WAIT;
}

// 0x080AC22C
s32 Sub_080AC22C(struct LookUpScene *scene)
{
    if (++scene->timer >= 15)
    {
        scene->timer = 0;
        scene->step = 7;
        Sub_080ABF00(scene->npc, 1);
    }
    return SCENE_WAIT;
}

// 0x080AC250
s32 Sub_080AC250(struct LookUpScene *scene)
{
    if (Sub_080ABF18(scene->npc) == TRUE)
    {
        Sub_080ABF00(scene->npc, 0);
        scene->step = 8;
    }
    return SCENE_WAIT;
}

// 0x080AC274
s32 Sub_080AC274(struct LookUpScene *scene)
{
    if (++scene->timer >= 30)
    {
        scene->timer = 0;
        scene->step = 9;
    }
    return SCENE_WAIT;
}

// 0x080AC290
s32 Sub_080AC290(struct LookUpScene *scene)
{
    u32 darkness = Sub_080ABE54(scene->npc);

    if (++scene->timer > 2)
    {
        darkness++;
        if (darkness > NPC_DARK)
            darkness = NPC_DARK;
        scene->timer = 0;
    }
    Sub_080ABE64(darkness);
    Sub_080ABE5C(scene->npc, darkness);
    if (darkness == NPC_DARK)
        scene->step = 10;
    return SCENE_WAIT;
}

// 0x080AC2D0
s32 Sub_080AC2D0(struct LookUpScene *scene)
{
    if (++scene->timer >= 15)
    {
        scene->timer = 0;
        scene->step = 11;
    }
    return SCENE_WAIT;
}

// 0x080AC2EC
s32 Sub_080AC2EC(struct LookUpScene *scene)
{
    s16 dx = 0;
    s16 dy = 2;

    if (scene->moved.y + 2 > 0)
        dy = -scene->moved.y;
    scene->moved.y += dy;
    if (Sub_0800E18C(scene->gs, &dx, &dy) == TRUE || scene->moved.y == 0)
        scene->step = 12;
    return SCENE_WAIT;
}

// 0x080AC33C
s32 Sub_080AC33C(struct LookUpScene *scene)
{
    if (++scene->timer < 15)
        return SCENE_WAIT;
    Sub_0800B380(scene->gs, 0);
    GameState_ClearLockFlags(scene->gs, 1);
    Sub_08011A20(scene->gs, 1);
    Sub_0806763C(scene->gs, 0, 0);
    return SCENE_END;
}

// ---------------------------------------------------------------- Capsule

// 0x080AC378
void Sub_080AC378(struct GameState *gs, u32 arg1, const struct MapOffset *pos)
{
    struct CapsuleScene *scene = AllocZeroed(sizeof(struct CapsuleScene));
    s32 searchPos;

    scene->gs = gs;
    scene->pos = *pos;
    Sub_08029DF4(2);
    Sub_0800B380(gs, 1);
    GameState_SetLockFlags(gs, 1);
    GameState_ClearLockFlags(gs, 4);
    Sub_0806763C(scene->gs, 1, 0);
    searchPos = 0;
    scene->npc = Sub_0801BC0C(&searchPos, ENEMY_TYPE_NPC);
    scene->target.x = scene->npc->pos.x - 64;
    scene->target.y = scene->npc->pos.y;
    Task_Create(Sub_080AC3E8, scene, TASK_PRIORITY_SCENE);
}

// 0x080AC3E8
void Sub_080AC3E8(struct Task *task, void *data)
{
    struct CapsuleScene *scene = data;
    s32 result;

    do
        result = gUnk_08414074[scene->step](scene);
    while (result == SCENE_CONTINUE);
    if (result == SCENE_END)
    {
        Free(scene);
        Task_Destroy(task);
    }
}

// 0x080AC41C
s32 Sub_080AC41C(struct CapsuleScene *scene)
{
    struct MapOffset player;
    s32 anim;

    Sub_080117BC(scene->gs, &player);
    if (player.x < scene->target.x)
    {
        anim = 7;
        scene->facing = 3;
    }
    else
    {
        anim = 6;
        scene->facing = 2;
    }
    Sub_0802140C(scene->gs, anim);
    scene->step = 1;
    return SCENE_CONTINUE;
}

// 0x080AC458
// The player walks to the target
s32 Sub_080AC458(struct CapsuleScene *scene)
{
    struct MapOffset player;

    Sub_080117BC(scene->gs, &player);
    scene->move.x = 0;
    scene->move.y = 0;
    if (player.x < scene->target.x)
    {
        scene->move.x = 3;
        if (player.x + scene->move.x > scene->target.x)
            scene->move.x = scene->target.x - player.x;
    }
    else if (player.x > scene->target.x)
    {
        scene->move.x = -3;
        if (player.x + scene->move.x < scene->target.x)
            scene->move.x = player.x - scene->target.x;
    }
    Sub_0803044C(scene->gs, scene->move.x, scene->move.y);
    if (++scene->timer == 4)
        Sub_080ABF00(scene->npc, 2);
    if (scene->timer % 10 == 0)
        Sub_08011B28();
    if (scene->move.x == 0)
    {
        s32 anim;

        scene->timer = 0;
        anim = scene->facing != 2;
        Sub_0802140C(scene->gs, anim);
        scene->step = 2;
    }
    return SCENE_WAIT;
}

// 0x080AC514
s32 Sub_080AC514(struct CapsuleScene *scene)
{
    if (++scene->timer > 30)
    {
        scene->timer = 0;
        scene->step = 3;
        Sub_080ABF00(scene->npc, 7);
    }
    return SCENE_WAIT;
}

// 0x080AC538
s32 Sub_080AC538(struct CapsuleScene *scene)
{
    if (++scene->timer > 3)
    {
        scene->timer = 0;
        scene->darkness++;
        Sub_08019DC8(PALETTE_MASK_PLAYER, scene->darkness, 0);
        if (scene->darkness >= NPC_DARK)
            scene->step = 4;
    }
    return SCENE_WAIT;
}

// 0x080AC570
s32 Sub_080AC570(struct CapsuleScene *scene)
{
    if (++scene->timer > 30)
    {
        scene->timer = 0;
        scene->step = 5;
    }
    return SCENE_WAIT;
}

// 0x080AC58C
s32 Sub_080AC58C(struct CapsuleScene *scene)
{
    struct MapOffset pos;

    Sub_080117BC(scene->gs, &pos);
    scene->capsule = Sub_080C1BD0(scene->gs, ENEMY_TYPE_CAPSULE, 1, pos.x - 12, pos.y - 20);
    Sub_080C1CB8(scene->capsule, 0x7F);
    scene->step = 6;
    return SCENE_CONTINUE;
}

// 0x080AC5D0
s32 Sub_080AC5D0(struct CapsuleScene *scene)
{
    if (++scene->timer >= 90)
        Sub_080C1EE0(scene->capsule, scene->timer & 1);
    if (scene->timer == 120)
        Sub_080C1C14(scene->capsule);
    if (scene->timer >= 150)
    {
        scene->timer = 0;
        scene->step = 7;
    }
    return SCENE_WAIT;
}

// 0x080AC60C
s32 Sub_080AC60C(struct CapsuleScene *scene)
{
    struct MapOffset pos;

    Sub_080117BC(scene->gs, &pos);
    scene->blinkTime = 8;
    scene->blinkTimer = 0;
    Sub_08029E54(SOUND_CAPSULE);
    scene->light = Sub_0807E46C(&gUnk_08414114, pos.x - 8, pos.y - 32, 0, 0);
    Sub_080ACB78(scene->light, scene->blinkTime);
    scene->step = 8;
    return SCENE_CONTINUE;
}

// 0x080AC668
s32 Sub_080AC668(struct CapsuleScene *scene)
{
    if (++scene->blinkTimer > scene->blinkTime * 2)
    {
        scene->blinkTimer = 0;
        scene->blinkTime--;
        Sub_080ACB78(scene->light, scene->blinkTime);
        if (scene->blinkTime <= 1)
            scene->step = 9;
    }
    return SCENE_WAIT;
}

// 0x080AC69C
s32 Sub_080AC69C(struct CapsuleScene *scene)
{
    if (++scene->timer == 40)
        Sub_080762F8(scene->gs, SONG_CAPSULE);
    if (scene->timer > 155)
    {
        scene->timer = 0;
        scene->step = 10;
    }
    return SCENE_WAIT;
}

// 0x080AC6CC
s32 Sub_080AC6CC(struct CapsuleScene *scene)
{
    struct MapOffset player;

    scene->npc->fixedPos.x.part.pixel = scene->npc->pos.x;
    scene->npc->fixedPos.y.part.pixel = scene->npc->pos.y;
    Sub_080117BC(scene->gs, &player);
    scene->target.x = player.x + 20;
    scene->target.y = player.y;
    scene->step = 11;
    Sub_080ABF00(scene->npc, 4);
    return SCENE_CONTINUE;
}

// 0x080AC710
s32 Sub_080AC710(struct CapsuleScene *scene)
{
    struct Enemy *npc = scene->npc;

    if (npc->pos.x < scene->target.x)
    {
        npc->fixedPos.x.fixed += 0x8000;
        npc->pos.x = npc->fixedPos.x.part.pixel;
        if (npc->pos.x > scene->target.x)
            npc->pos.x = scene->target.x;
    }
    else if (npc->pos.x > scene->target.x)
    {
        npc->fixedPos.x.fixed -= 0x8000;
        npc->pos.x = npc->fixedPos.x.part.pixel;
        if (npc->pos.x < scene->target.x)
            npc->pos.x = scene->target.x;
    }
    if (++scene->timer > 15)
    {
        scene->timer = 0;
        scene->step = 12;
        Sub_080ABF00(scene->npc, 7);
    }
    return SCENE_WAIT;
}

// 0x080AC790
s32 Sub_080AC790(struct CapsuleScene *scene)
{
    if (++scene->timer >= 30)
    {
        scene->timer = 0;
        scene->step = 13;
        Sub_080ABF00(scene->npc, 3);
    }
    return SCENE_WAIT;
}

// 0x080AC7B4
s32 Sub_080AC7B4(struct CapsuleScene *scene)
{
    struct Enemy *npc;

    if (scene->timer < 4)
        scene->timer++;
    else
        Sub_080ACB8C(scene);
    npc = scene->npc;
    if (npc->pos.x < scene->target.x)
    {
        npc->fixedPos.x.fixed += 0x18000;
        npc->pos.x = npc->fixedPos.x.part.pixel;
        if (npc->pos.x > scene->target.x)
            npc->pos.x = scene->target.x;
    }
    else if (npc->pos.x > scene->target.x)
    {
        npc->fixedPos.x.fixed -= 0x18000;
        npc->pos.x = npc->fixedPos.x.part.pixel;
        if (npc->pos.x < scene->target.x)
            npc->pos.x = scene->target.x;
    }
    else
    {
        npc->spawnPos = npc->pos;
        Sub_080ABF00(scene->npc, 7);
        Sub_08029DF4(2);
        scene->timer = 0;
        scene->step = 14;
    }
    return SCENE_WAIT;
}

// 0x080AC84C
s32 Sub_080AC84C(struct CapsuleScene *scene)
{
    if (Sub_080ACB8C(scene) == TRUE && ++scene->timer >= 60)
    {
        scene->timer = 0;
        scene->step = 15;
    }
    return SCENE_WAIT;
}

// 0x080AC874
s32 Sub_080AC874(struct CapsuleScene *scene)
{
    if (++scene->timer > 3)
    {
        scene->timer = 0;
        scene->darkness--;
        Sub_08019DC8(PALETTE_MASK_PLAYER, scene->darkness, 0);
        if (scene->darkness == 0)
            scene->step = 16;
    }
    return SCENE_WAIT;
}

// 0x080AC8AC
s32 Sub_080AC8AC(struct CapsuleScene *scene)
{
    if (++scene->timer > 30)
    {
        scene->timer = 0;
        scene->step = 17;
    }
    return SCENE_WAIT;
}

// 0x080AC8C8
s32 Sub_080AC8C8(struct CapsuleScene *scene)
{
    Sub_0802140C(scene->gs, 0x7B);
    scene->step = 18;
    return SCENE_CONTINUE;
}

// 0x080AC8E0
s32 Sub_080AC8E0(struct CapsuleScene *scene)
{
    if (Sub_080213D4(scene->gs) == TRUE)
    {
        scene->step = 19;
        Sub_080ABF00(scene->npc, 9);
    }
    return SCENE_WAIT;
}

// 0x080AC908
s32 Sub_080AC908(struct CapsuleScene *scene)
{
    if ((s32)Sub_080ABF30(scene->npc) > 10)
    {
        scene->step = 20;
        Sub_0802140C(scene->gs, 0x7C);
    }
    return SCENE_WAIT;
}

// 0x080AC92C
s32 Sub_080AC92C(struct CapsuleScene *scene)
{
    if (Sub_080213D4(scene->gs) == TRUE)
    {
        Sub_0801B1C4(scene->npc);
        scene->gs->unkF3 = 0;
        Sub_08011A40(Sub_08011720(scene->gs), 1);
        Gfx_SetDispReg(0x50, 0);
        Sub_08067374(scene->gs, 1, 14, 42, 60);
        Sub_0802140C(scene->gs, 0x44);
        scene->step = 21;
    }
    return SCENE_WAIT;
}

// 0x080AC988
s32 Sub_080AC988(struct CapsuleScene *scene)
{
    if (Sub_080213D4(scene->gs) == TRUE)
    {
        s32 anim = scene->facing != 2;

        Sub_0802140C(scene->gs, anim);
        scene->step = 22;
    }
    return SCENE_WAIT;
}

// 0x080AC9B8
s32 Sub_080AC9B8(struct CapsuleScene *scene)
{
    Sub_0806B810(scene->gs, 0);
    scene->step = 23;
    return SCENE_WAIT;
}

// 0x080AC9D0
s32 Sub_080AC9D0(struct CapsuleScene *scene)
{
    if (Sub_0806B864() == TRUE)
        return SCENE_WAIT;
    if (GameState_GetGearCount(scene->gs) <= 1)
    {
        Sub_0807640C(scene->gs, SONG_DEFAULT, 2);
    }
    else
    {
        struct GameState *gs = scene->gs;

        Sub_0807640C(gs, Sub_0807628C(gs), 2);
    }
    Sub_0800B380(scene->gs, 0);
    GameState_ClearLockFlags(scene->gs, 1);
    Sub_0806763C(scene->gs, 0, 0);
    return SCENE_END;
}

// ---------------------------------------------------------------- Capsule light

// 0x080ACA2C
bool32 Sub_080ACA2C(struct Entity *entity, void *data)
{
    struct CapsuleLight *light = data;

    light->sprite = Sub_0807E8E4(&gUnk_08414108, entity->x, entity->y, 0x83);
    if (light->sprite == NULL && Sub_0807E508() == TRUE)
        light->sprite = Sub_0807E8E4(&gUnk_08414108, entity->x, entity->y, 0x83);
    light->sprite->oam.bits.paletteNum = Sub_08012810(PALETTE_LIGHT);
    SpriteAnim_ApplyFrame(light->sprite, gUnk_084140F4);
    Sub_0807EADC(entity, light->sprite);
    return TRUE;
}

// 0x080ACA94
void Sub_080ACA94(struct Entity *entity, void *data)
{
    struct CapsuleLight *light = data;

    Sub_0807E98C(light->sprite);
    Sub_08012884(PALETTE_LIGHT);
}

// 0x080ACAA8
void Sub_080ACAA8(struct Entity *entity, void *data)
{
    struct CapsuleLight *light = data;

    light->hidden = light->sprite->hidden;
    SpriteAnim_SaveState(light->sprite, &light->savedAnim);
    Sub_0807E98C(light->sprite);
    Sub_08012884(PALETTE_LIGHT);
}

// 0x080ACACC
void Sub_080ACACC(struct Entity *entity, void *data)
{
    struct CapsuleLight *light = data;

    light->sprite = Sub_0807E8E4(&gUnk_08414108, entity->x, entity->y, 0x83);
    if (light->sprite == NULL && Sub_0807E508() == TRUE)
        light->sprite = Sub_0807E8E4(&gUnk_08414108, entity->x, entity->y, 0x83);
    light->sprite->hidden = light->hidden;
    light->sprite->oam.bits.paletteNum = Sub_08012810(PALETTE_LIGHT);
    SpriteAnim_RestoreState(light->sprite, &light->savedAnim);
    SpriteAnim_ApplyFrame(light->sprite, gUnk_084140F4);
}

// 0x080ACB38
void Sub_080ACB38(struct Entity *entity, void *data)
{
    struct CapsuleLight *light = data;

    if (light->blinkTime != 0)
    {
        if (++light->timer <= light->blinkTime)
        {
            light->sprite->hidden = TRUE;
        }
        else
        {
            light->timer = 0;
            light->sprite->hidden = FALSE;
        }
    }
    SpriteAnim_Update(light->sprite, gUnk_084140F4);
    Sub_0807EAF0(entity, light->sprite);
}

// 0x080ACB78
void Sub_080ACB78(struct Entity *entity, s32 blinkTime)
{
    struct CapsuleLight *light = Sub_0807E634(entity);

    light->blinkTime = blinkTime;
    light->timer = 0;
}

// 0x080ACB8C
// The light goes out. Returns TRUE when it is gone
bool32 Sub_080ACB8C(struct CapsuleScene *scene)
{
    if (scene->light == NULL)
        return TRUE;
    if (++scene->blinkTimer > scene->blinkTime)
    {
        scene->blinkTimer = 0;
        scene->blinkTime++;
        Sub_080ACB78(scene->light, scene->blinkTime);
        if (scene->blinkTime > 6)
        {
            Sub_0807E4B4(scene->light);
            scene->light = NULL;
            return TRUE;
        }
    }
    return FALSE;
}

// ---------------------------------------------------------------- Player looks around

// 0x080ACBD0
void Sub_080ACBD0(struct GameState *gs)
{
    struct LookAroundScene *scene;

    if (GameFlag_Get(gs, GAME_FLAG_LOOKED_AROUND) != TRUE)
    {
        GameFlag_Set(gs, GAME_FLAG_LOOKED_AROUND);
        scene = AllocZeroed(sizeof(struct LookAroundScene));
        scene->gs = gs;
        Sub_0800B380(gs, 1);
        Task_Create(Sub_080ACC10, scene, TASK_PRIORITY_SCENE);
    }
}

// 0x080ACC10
void Sub_080ACC10(struct Task *task, void *data)
{
    struct LookAroundScene *scene = data;
    s32 result;

    do
        result = gUnk_0841413C[scene->step](scene);
    while (result == SCENE_CONTINUE);
    if (result == SCENE_END)
    {
        Free(scene);
        Task_Destroy(task);
    }
}

// 0x080ACC44
s32 Sub_080ACC44(struct LookAroundScene *scene)
{
    if (Sub_080304C8(scene->gs) == 2)
        scene->anim = 0x80;
    else
        scene->anim = 0x81;
    Sub_0800B380(scene->gs, 1);
    Sub_080673E0(1);
    Sub_0802140C(scene->gs, scene->anim);
    Sub_0802FF64(scene->gs, 0x23);
    Sub_080B3B7C(scene->gs);
    Sub_08010E20(scene->gs);
    scene->step++;
    return SCENE_WAIT;
}

// 0x080ACC94
s32 Sub_080ACC94(struct LookAroundScene *scene)
{
    Sub_0802140C(scene->gs, scene->anim);
    if (!Sub_0800B234(scene->gs, 0x59))
        scene->step++;
    return SCENE_WAIT;
}

// 0x080ACCBC
s32 Sub_080ACCBC(struct LookAroundScene *scene)
{
    if (++scene->timer >= 90)
    {
        scene->timer = 0;
        scene->step++;
        Sub_0802FF64(scene->gs, 0x20);
    }
    return SCENE_WAIT;
}

// 0x080ACCE4
s32 Sub_080ACCE4(struct LookAroundScene *scene)
{
    if (Sub_080118A8(scene->gs) != 0x20)
    {
        scene->step++;
        return SCENE_CONTINUE;
    }
    return SCENE_WAIT;
}

// 0x080ACD08
s32 Sub_080ACD08(struct LookAroundScene *scene)
{
    if (++scene->timer >= 30)
    {
        Sub_0806B810(scene->gs, 3);
        scene->timer = 0;
        scene->step++;
    }
    return SCENE_WAIT;
}

// 0x080ACD30
s32 Sub_080ACD30(struct LookAroundScene *scene)
{
    if (Sub_0806B864() == TRUE)
        return SCENE_WAIT;
    Sub_08010E10(scene->gs);
    GameState_ClearLockFlags(scene->gs, 1);
    Sub_0800B380(scene->gs, 0);
    Sub_080673E0(0);
    Sub_0806763C(scene->gs, 0, 0);
    return SCENE_END;
}

// ---------------------------------------------------------------- Dark room

// 0x080ACD70
void Sub_080ACD70(struct GameState *gs)
{
    struct DarkRoomScene *scene;

    if (GameFlag_Get(gs, GAME_FLAG_BOSS_SEEN) != TRUE)
    {
        s32 index;
        s32 listPos;

        scene = AllocZeroed(sizeof(struct DarkRoomScene));
        scene->gs = gs;
        scene->darkness = NPC_DARK;
        scene->canSkip = Sub_0800B4D0(gs, SEEN_DARK_ROOM);
        if (GameState_HasClearKey(scene->gs) == TRUE)
            scene->canSkip = TRUE;
        if (scene->canSkip == TRUE)
            Sub_080EDB80(NULL, 13, 412);
        Sub_0800B4F0(scene->gs, SEEN_DARK_ROOM);
        index = 0;
        scene->npc = Sub_0801BC0C(&index, ENEMY_TYPE_NPC);
        if (scene->npc == NULL)
        {
            listPos = 0;
            index = Sub_0801243C(scene->gs->map, ENEMY_TYPE_NPC, &listPos, FALSE);
            if (index != OBJECT_NONE)
                scene->npc = Sub_0801BDC8(scene->gs, index);
        }
        if (scene->npc != NULL)
            Sub_080ABE90(scene->npc, scene->darkness);
        Sub_080673E0(1);
        Sub_080118BC(scene->gs, TRUE);
        Sub_08011A20(gs, 0);
        {
            struct MapOffset camera = {32, 16};

            Sub_0800E2A8(scene->gs, &camera);
            Task_Create(Sub_080ACE40, scene, TASK_PRIORITY_SCENE);
        }
    }
}

// 0x080ACE40
void Sub_080ACE40(struct Task *task, void *data)
{
    struct DarkRoomScene *scene = data;
    s32 result;

    if (scene->canSkip == TRUE && !scene->isSkipped && scene->isStarted == TRUE
     && (Input_GetKeyState()->pressed & KEY_START))
    {
        scene->isSkipped = TRUE;
        scene->timer = -1;
        scene->step = 15;
    }
    do
        result = gUnk_08414154[scene->step](scene);
    while (result == SCENE_CONTINUE);
    if (result == SCENE_END)
    {
        if (scene->canSkip == TRUE)
            Sub_080EDBA8();
        Sub_0800CCA4(scene->gs, 0x8D, 0xFF, NULL, NULL);
        GameFlag_Set(scene->gs, GAME_FLAG_BOSS_SEEN);
        Free(scene);
        Task_Destroy(task);
    }
}

// 0x080ACEC8
s32 Sub_080ACEC8(struct DarkRoomScene *scene)
{
    s32 index;
    s32 listPos;

    if (scene->npc == NULL)
    {
        index = 0;
        scene->npc = Sub_0801BC0C(&index, ENEMY_TYPE_NPC);
        if (scene->npc == NULL)
        {
            listPos = 0;
            index = Sub_0801243C(scene->gs->map, ENEMY_TYPE_NPC, &listPos, FALSE);
            if (index != OBJECT_NONE)
                scene->npc = Sub_0801BDC8(scene->gs, index);
            if (scene->npc == NULL)
                return SCENE_WAIT;
        }
        Sub_080ABE90(scene->npc, scene->darkness);
    }
    Sub_080ABF00(scene->npc, 10);
    scene->step = 1;
    return SCENE_CONTINUE;
}

// 0x080ACF2C
s32 Sub_080ACF2C(struct DarkRoomScene *scene)
{
    if (!Sub_0800B234(scene->gs, 0x59))
    {
        Sub_0800B380(scene->gs, 1);
        GameState_SetLockFlags(scene->gs, 1);
        scene->isStarted = TRUE;
        scene->step = 2;
    }
    return SCENE_WAIT;
}

// 0x080ACF5C
s32 Sub_080ACF5C(struct DarkRoomScene *scene)
{
    if (++scene->timer >= 16)
    {
        if (!(scene->timer & 1))
        {
            scene->darkness--;
            Sub_080ABE90(scene->npc, scene->darkness);
        }
        if (scene->darkness == 0)
        {
            scene->timer = 0;
            scene->step = 3;
        }
    }
    return SCENE_WAIT;
}

// 0x080ACF94
s32 Sub_080ACF94(struct DarkRoomScene *scene)
{
    if (++scene->timer >= 60)
    {
        scene->timer = 0;
        Sub_080ABF00(scene->npc, 11);
        Sub_08029E54(SOUND_WALK);
        scene->step = 4;
    }
    return SCENE_WAIT;
}

// 0x080ACFC0
s32 Sub_080ACFC0(struct DarkRoomScene *scene)
{
    if (++scene->timer >= 60)
    {
        scene->timer = 0;
        scene->step = 5;
        Sub_080ABF00(scene->npc, 1);
        Sub_08029E54(SOUND_WALK);
    }
    return SCENE_WAIT;
}

// 0x080ACFEC
s32 Sub_080ACFEC(struct DarkRoomScene *scene)
{
    if (Sub_080ABF18(scene->npc) == TRUE && ++scene->timer >= 15)
    {
        scene->timer = 0;
        scene->step = 6;
    }
    return SCENE_WAIT;
}

// 0x080AD014
s32 Sub_080AD014(struct DarkRoomScene *scene)
{
    if (++scene->timer >= 15)
    {
        scene->timer = 0;
        scene->step = 7;
        Sub_080ABF00(scene->npc, 8);
    }
    return SCENE_WAIT;
}

// 0x080AD038
s32 Sub_080AD038(struct DarkRoomScene *scene)
{
    if (++scene->timer >= 8)
    {
        scene->timer = 0;
        scene->step = 8;
        Sub_080ABF00(scene->npc, 6);
    }
    return SCENE_WAIT;
}

// 0x080AD05C
s32 Sub_080AD05C(struct DarkRoomScene *scene)
{
    if (scene->npcOffset < 28)
    {
        scene->npc->pos.x++;
        scene->npcOffset++;
    }
    if (scene->npcOffset >= 28)
    {
        if (scene->timer == 0)
            Sub_080ABF00(scene->npc, 8);
        scene->timer++;
    }
    if (scene->timer > 32)
    {
        scene->timer = 0;
        scene->step = 9;
        Sub_080ABF00(scene->npc, 7);
    }
    return SCENE_WAIT;
}

// 0x080AD0AC
s32 Sub_080AD0AC(struct DarkRoomScene *scene)
{
    if (++scene->timer >= 16)
    {
        scene->timer = 0;
        scene->step = 10;
        Sub_080ABF00(scene->npc, 3);
    }
    return SCENE_WAIT;
}

// 0x080AD0D0
s32 Sub_080AD0D0(struct DarkRoomScene *scene)
{
    scene->npc->pos.x -= 2;
    scene->npcOffset -= 2;
    if (scene->npcOffset <= -112)
    {
        scene->step = 11;
        Sub_080ABF00(scene->npc, 7);
    }
    return SCENE_WAIT;
}

// 0x080AD0FC
s32 Sub_080AD0FC(struct DarkRoomScene *scene)
{
    if (++scene->timer >= 30)
    {
        scene->timer = 0;
        scene->step = 12;
        Sub_080ABF00(scene->npc, 6);
    }
    return SCENE_WAIT;
}

// 0x080AD120
s32 Sub_080AD120(struct DarkRoomScene *scene)
{
    scene->npc->pos.x++;
    scene->npcOffset++;
    if (scene->npcOffset >= 0)
    {
        scene->step = 13;
        Sub_080ABF00(scene->npc, 8);
    }
    return SCENE_WAIT;
}

// 0x080AD148
s32 Sub_080AD148(struct DarkRoomScene *scene)
{
    if (++scene->timer == 16)
        Sub_080ABF00(scene->npc, 7);
    if (scene->timer >= 32)
    {
        scene->timer = 0;
        scene->step = 14;
        Sub_080ABF00(scene->npc, 0);
    }
    return SCENE_WAIT;
}

// 0x080AD17C
s32 Sub_080AD17C(struct DarkRoomScene *scene)
{
    if (++scene->timer >= 4)
    {
        scene->timer = 0;
        scene->step = 15;
    }
    return SCENE_WAIT;
}

// 0x080AD198
s32 Sub_080AD198(struct DarkRoomScene *scene)
{
    if (scene->timer == -1)
    {
        scene->step = 16;
        Sub_08019084(-1, -2, 0, 16, 0);
    }
    else
    {
        scene->timer++;
        if (!(scene->timer & 3) && scene->darkness < NPC_DARK)
        {
            scene->darkness++;
            Sub_080ABE64(scene->darkness);
        }
        if (scene->timer >= 40 && scene->darkness >= NPC_DARK)
        {
            scene->step = 16;
            Sub_08019084(-1, -2, 0, 16, 0);
        }
    }
    return SCENE_WAIT;
}

// 0x080AD204
s32 Sub_080AD204(struct DarkRoomScene *scene)
{
    if (!Sub_08019B88())
        return SCENE_END;
    return SCENE_WAIT;
}
