#include "engine_71454.h"

#define VRAM_BASE              ((void *)0x06000000)

#define KEY_START              0x0008

#define ENEMY_TYPE_ITEM_CAPSULE  226

#define SOUND_PICTURE_ZOOM     0x1A
#define SOUND_PICTURE_END      0x53
#define SONG_BOSS_OUTRO        0x17B
#define SONG_AREA_CLEAR        0x14E

#define TASK_PRIORITY_FADE     0x1800
#define TASK_PRIORITY_OUTRO    0x1801

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void LZ77UnCompWram(const void *src, void *dst);
extern void Task_DestroyWithData(struct Task *task);
extern void RumbleMgr_StartPattern(u16 flagMask, u16 duration);
extern void Sub_0800E2A8(struct GameState *gs, const struct MapOffset *pos);
extern void Sub_0800FCD8(struct GameState *gs, struct MapRect *out);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_0801199C(struct GameState *gs, u32 direction);
extern bool8 Sub_08011EB0(u8 index);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08019078(void);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_08019250(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_08019950(u32 mask, u8 level, u32 color);
extern void Sub_08019B54(s32 arg);
extern u8 Sub_08019B88(void);
extern void Sub_0801FBF4(struct GameState *gs, u8 *outState);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_08029B20(u16 song);
extern void Sub_08029DF4(u8 speed);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_08030190(struct GameState *gs, s16 x, s16 y);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);
extern void Sub_0806763C(struct GameState *gs, s32 mode, s32 arg2);
extern void Sub_0806AC1C(struct GameState *gs, s32 map);
extern void Sub_0806B820(struct GameState *gs, s32 id);
extern bool32 Sub_0806B864(void);
extern u8 Sub_0807DA84(struct GameState *gs, s32 maxHp);
extern struct Enemy *Sub_080C1BD0(struct GameState *gs, u32 typeId, u32 param, s16 x, s16 y);
extern void Sub_080C1C14(struct Enemy *capsule);
extern void Sub_080C1C1C(struct Enemy *capsule, const struct MapOffset *pos);
extern void Sub_080C1C84(struct Enemy *capsule, s32 arg1);
extern s32 Sub_080C1E10(struct Enemy *capsule);
extern void Sub_080C1F34(void);
extern void Sub_080DC4A4(s32 x, s32 y, s32 arg2);

// ---------------------------------------------------------------- Palette fade

// 0x08071454
void Sub_08071454(struct Task *task, struct PaletteFade *fade)
{
    switch (fade->state)
    {
    case 0:
        if (++fade->timer > fade->delay)
        {
            fade->timer = 0;
            Sub_08019950(0xFFFF, fade->level, fade->color);
            if (fade->level != fade->target)
            {
                fade->level += fade->step;
                if ((fade->step < 0 && fade->level <= fade->target) || (fade->step > 0 && fade->level >= fade->target))
                    fade->level = fade->target;
            }
            else
            {
                fade->state++;
            }
        }
        break;
    case 1:
        if (++fade->timer > 3)
        {
            Free(fade);
            Task_Destroy(task);
        }
        break;
    }
}

// 0x080714E4
void Sub_080714E4(s8 speed, u8 from, u8 to, u16 color)
{
    struct PaletteFade *fade = Alloc(sizeof(struct PaletteFade));

    if (fade != NULL)
    {
        if (Task_Create((TaskFunc)Sub_08071454, fade, TASK_PRIORITY_FADE) == NULL)
            Free(fade);
        fade->state = 0;
        fade->level = from;
        fade->target = to;
        fade->color = color;
        fade->step = 2;
        if (speed < 0)
        {
            fade->step -= speed;
            fade->delay = 0;
        }
        else
        {
            fade->delay = speed;
        }
        if (from > to)
            fade->step *= -1;
        fade->timer = 0;
    }
}

// 0x08071568
bool32 Sub_08071568(void)
{
    return Task_FindByFunc((TaskFunc)Sub_08071454) == NULL;
}

// 0x08071584
void Sub_08071584(void)
{
    struct Task *task = Task_FindByFunc((TaskFunc)Sub_08071454);

    if (task != NULL)
        Task_DestroyWithData(task);
    Sub_08019950(-1, 16, 0xFFFF);
}

// ---------------------------------------------------------------- Picture scene

// 0x080715AC
void Sub_080715AC(struct PictureScene *scene)
{
    scene->index++;
    scene->step = 0;
}

// 0x080715B8
void Sub_080715B8(struct PictureScene *scene)
{
    Bg_SetAffineParams(2, scene->centerX << 8, scene->centerY << 8, scene->shakeX + PICTURE_WIDTH / 2, scene->shakeY + PICTURE_HEIGHT / 2,
        0x10000 / scene->zoom, 0x10000 / scene->zoom, 0);
}

// 0x08071600
void Sub_08071600(struct PictureScene *scene)
{
    scene->centerX = PICTURE_WIDTH / 2;
    scene->centerY = PICTURE_HEIGHT / 2;
    scene->zoom = 0x130;
}

// 0x08071610
void Sub_08071610(struct PictureScene *scene)
{
    scene->shaking = TRUE;
    scene->shakeX = 0;
    scene->shakeY = 0;
    scene->shakeTimer = 0;
}

// 0x08071620
void Sub_08071620(struct PictureScene *scene)
{
    s32 rangeX;
    s32 rangeY;

    if (!scene->shaking)
        return;
    if (scene->shakeTimer > 8)
    {
        rangeX = 3;
        rangeY = 2;
    }
    else
    {
        rangeX = 12;
        rangeY = 4;
    }
    if (scene->shakeTimer & 2)
        scene->shakeX = -rangeX;
    else
        scene->shakeX = rangeX;
    if (scene->shakeTimer & 1)
        scene->shakeY = -rangeY;
    else
        scene->shakeY = rangeY;
    scene->shakeTimer++;
    Sub_080715B8(scene);
}

// 0x0807166C
void Sub_0807166C(struct PictureScene *scene, const u8 *tiles, const u16 *palette)
{
    LZ77UnCompWram(tiles, scene->pixels);
    CpuSet(scene->pixels, VRAM_BASE, PICTURE_WIDTH * PICTURE_HEIGHT / 2);
    Sub_08018E94(palette, 0, 0x200);
    Bg_ShowAndSync(2);
}

// 0x080716A4 (mirrors the picture)
void Sub_080716A4(struct PictureScene *scene)
{
    s32 x, x2, y;

    for (y = 0; y < PICTURE_HEIGHT; y++)
    {
        u8 *row = &scene->pixels[y * PICTURE_WIDTH];

        for (x = 0, x2 = PICTURE_WIDTH - 1; x < PICTURE_WIDTH / 2; x++, x2--)
        {
            u8 pixel = row[x];

            row[x] = row[x2];
            row[x2] = pixel;
        }
    }
}

// 0x080716DC
bool32 Sub_080716DC(struct PictureScene *scene)
{
    Sub_08019078();
    Gfx_InitBgSystem();
    Bg_InitFromTemplates(4, gUnk_08355ED4, 1);
    Bg_ChangeX(2, 0, 0);
    Bg_ChangeY(2, 0, 0);
    Gfx_SetDispReg(0x50, 0);
    Gfx_SetDispReg(0x52, 0);
    Gfx_SetDispReg(0x54, 0);
    Sub_08019B54(1);
    Sub_08071600(scene);
    Sub_080715AC(scene);
    return FALSE;
}

// 0x0807173C
bool32 Sub_0807173C(struct PictureScene *scene)
{
    Sub_0807166C(scene, gUnk_0835C0F4, gUnk_0835BEF4);
    Sub_08071600(scene);
    Sub_08071610(scene);
    Sub_080715AC(scene);
    return TRUE;
}

// 0x0807176C
bool32 Sub_0807176C(struct PictureScene *scene)
{
    Sub_080716A4(scene);
    CpuSet(scene->pixels, VRAM_BASE, PICTURE_WIDTH * PICTURE_HEIGHT / 2);
    Sub_08071600(scene);
    Sub_08071610(scene);
    Sub_080715AC(scene);
    return TRUE;
}

// 0x080717A0
bool32 Sub_080717A0(struct PictureScene *scene)
{
    Sub_0807166C(scene, gUnk_083560DC, gUnk_08355EDC);
    Sub_08071600(scene);
    Sub_08071610(scene);
    Sub_080715AC(scene);
    return TRUE;
}

// 0x080717D0
bool32 Sub_080717D0(struct PictureScene *scene)
{
    scene->centerX = 155;
    scene->centerY = 100;
    scene->zoom = 0x1C0;
    Sub_08071610(scene);
    Sub_080715AC(scene);
    return TRUE;
}

// 0x080717F8
bool32 Sub_080717F8(struct PictureScene *scene)
{
    scene->centerX = 155;
    scene->centerY = 60;
    scene->zoom = 0x1C0;
    Sub_08071610(scene);
    Sub_080715AC(scene);
    return TRUE;
}

// 0x08071820
bool32 Sub_08071820(struct PictureScene *scene)
{
    scene->centerX = 90;
    scene->centerY = 60;
    scene->zoom = 0x1C0;
    Sub_08071610(scene);
    Sub_080715AC(scene);
    return TRUE;
}

// 0x08071848
bool32 Sub_08071848(struct PictureScene *scene)
{
    scene->centerX = 90;
    scene->centerY = 100;
    scene->zoom = 0x1C0;
    Sub_08071610(scene);
    Sub_080715AC(scene);
    return TRUE;
}

// 0x08071870
bool32 Sub_08071870(struct PictureScene *scene)
{
    scene->zoom += 0x20;
    if (scene->zoom > 0x300)
        Sub_080715AC(scene);
    Sub_080715B8(scene);
    return FALSE;
}

// 0x08071898
bool32 Sub_08071898(struct PictureScene *scene)
{
    scene->zoom += 8;
    if (scene->zoom > 0x400)
        Sub_080715AC(scene);
    Sub_080715B8(scene);
    return FALSE;
}

// 0x080718C0
bool32 Sub_080718C0(struct PictureScene *scene)
{
    if (++scene->timer > 15)
    {
        scene->timer = 0;
        Sub_080715AC(scene);
    }
    return FALSE;
}

// 0x080718E0
bool32 Sub_080718E0(struct PictureScene *scene)
{
    if (Sub_08071568())
        Sub_080715AC(scene);
    return FALSE;
}

// 0x080718FC
bool32 Sub_080718FC(struct PictureScene *scene)
{
    Sub_080714E4(-18, 16, 0, 0xFFFF);
    Sub_08019B54(0);
    Sub_080715AC(scene);
    return FALSE;
}

// 0x08071928
bool32 Sub_08071928(struct PictureScene *scene)
{
    Sub_080714E4(-8, 0, 16, 0xFFFF);
    Sub_08019B54(0);
    Sub_080715AC(scene);
    return FALSE;
}

// 0x08071954
bool32 Sub_08071954(struct PictureScene *scene)
{
    switch (scene->step)
    {
    case 0:
        scene->timer = 22;
        scene->step = 1;
        break;
    case 1:
        if (--scene->timer == 11)
            Sub_08029E54(SOUND_PICTURE_ZOOM);
        if (scene->timer == 0)
            Sub_080715AC(scene);
        break;
    }
    return FALSE;
}

// 0x08071994
bool32 Sub_08071994(struct PictureScene *scene)
{
    Sub_08029E54(SOUND_PICTURE_ZOOM);
    Sub_080715AC(scene);
    return TRUE;
}

// 0x080719AC
bool32 Sub_080719AC(struct PictureScene *scene)
{
    Sub_08029E54(SOUND_PICTURE_END);
    Sub_080715AC(scene);
    return TRUE;
}

// 0x080719C4
bool32 Sub_080719C4(struct PictureScene *scene)
{
    RumbleMgr_StartPattern(4, 9);
    Sub_080715AC(scene);
    return TRUE;
}

// 0x080719E0
bool32 Sub_080719E0(struct PictureScene *scene)
{
    RumbleMgr_StartPattern(4, 45);
    Sub_080715AC(scene);
    return TRUE;
}

// 0x080719FC
bool32 Sub_080719FC(struct PictureScene *scene)
{
    if (Sub_08071568())
        scene->finished = TRUE;
    return FALSE;
}

// 0x08071A14
void Sub_08071A14(struct Task *task, void *arg)
{
    struct PictureScene *scene = arg;

    while (scene->funcs[scene->index](scene))
        ;
    Sub_08071620(scene);
    if (scene->canSkip && (Input_GetKeyState()->pressed & KEY_START))
    {
        Sub_08071584();
        scene->finished = TRUE;
    }
    if (scene->finished)
    {
        struct GameState *gs = scene->gs;
        PictureSceneCallback callback = scene->callback;

        Free(arg);
        Task_Destroy(task);
        callback(gs);
    }
}

// 0x08071A78
struct PictureScene *Sub_08071A78(struct GameState *gs, PictureSceneCallback callback)
{
    struct PictureScene *scene = AllocZeroed(sizeof(struct PictureScene));

    Task_Create(Sub_08071A14, scene, TASK_PRIORITY_FADE);
    scene->gs = gs;
    scene->callback = callback;
    scene->funcs = gUnk_08361338;
    scene->finished = FALSE;
    scene->index = 0;
    scene->shakeX = 0;
    scene->shakeY = 0;
    scene->timer = 0;
    scene->shaking = TRUE;
    return scene;
}

// 0x08071AC0
void Sub_08071AC0(struct GameState *gs, PictureSceneCallback callback)
{
    Sub_08071A78(gs, callback)->funcs = gUnk_08361338;
}

// 0x08071AD4
void Sub_08071AD4(struct GameState *gs, PictureSceneCallback callback)
{
    struct PictureScene *scene = Sub_08071A78(gs, callback);

    scene->canSkip = Sub_0800B490(gs, 11);
}

// 0x08071AF0
void Sub_08071AF0(struct GameState *gs)
{
    GameState_SetState(gs, 7);
}

// 0x08071AFC
void Sub_08071AFC(struct GameState *gs)
{
    Sub_08071AC0(gs, Sub_08071AF0);
}

// ---------------------------------------------------------------- Boss outro

// 0x08071B0C
void Sub_08071B0C(struct BossOutro *outro)
{
    outro->state++;
    outro->step = 0;
    outro->timer = 0;
    outro->unk1C = 0;
}

// 0x08071B1C
bool32 Sub_08071B1C(struct BossOutro *outro)
{
    s32 pos = 0;

    outro->slot = Sub_0801243C(outro->gs->map, outro->typeId, &pos, 0);
    if (outro->slot != ENEMY_INDEX_NONE)
        return TRUE;
    return FALSE;
}

// 0x08071B48
bool32 Sub_08071B48(struct BossOutro *outro)
{
    s32 pos;

    if (Sub_08011EB0(outro->slot))
    {
        pos = 0;
        outro->boss = Sub_0801BC0C(&pos, outro->typeId);
        return TRUE;
    }
    return FALSE;
}

// 0x08071B78 (menu callback, sets up the room again)
void Sub_08071B78(void)
{
    struct BossOutro *outro;
    struct MapRect bounds;
    struct MapOffset camera;
    s32 x;
    s32 width;
    s32 left;

    Sub_08019250(-1, -1, 16, 0, 0xFFFF);
    Sub_08019B54(0);
    outro = Task_GetArg(Task_FindByFunc(Sub_08072090));
    Sub_08071B0C(outro);
    GameState_ResetLockFlags(outro->gs);
    GameState_InitLockFlags(outro->gs, 1);
    GameState_InitStickyLockFlags(outro->gs, 1);
    Sub_0800FCD8(outro->gs, &bounds);
    width = bounds.right - bounds.left;
    x = bounds.left + width / 2;
    left = x - 120;
    if (left < 0)
    {
        left = 0;
        x = 120;
    }
    Sub_08012BAC(&camera, left, bounds.bottom - 160);
    Sub_0800E2A8(outro->gs, &camera);
    Sub_08030190(outro->gs, left + 32, outro->floorY);
    Sub_08011A20(outro->gs, 0);
    Sub_0801199C(outro->gs, 3);
    Sub_0802140C(outro->gs, 1);
    Sub_080DC4A4(left + 208, outro->floorY - 14, 2);
    outro->capsulePos.x.part.pixel = x;
    outro->capsulePos.y.part.pixel = bounds.bottom - 192;
    Sub_080673E0(1);
}

// 0x08071C68
void Sub_08071C68(struct BossOutro *outro)
{
    s32 pos;
    struct Enemy *boss;

    switch (outro->step)
    {
    case 0:
        pos = 0;
        boss = Sub_0801BC0C(&pos, outro->typeId);
        outro->boss = boss;
        ENEMY_WORK(boss, OutroBoss)->hpBarId = Sub_0807DA84(outro->gs, Sub_0801C114(boss));
        ENEMY_WORK(boss, OutroBoss)->unk5E = 0;
        Sub_080762F8(outro->gs, SONG_BOSS_OUTRO);
        Sub_0806763C(outro->gs, 0, 0);
        Sub_080673E0(0);
        outro->step += 2;
        break;
    case 2:
        if (outro->boss->hitPoints == 0)
        {
            outro->timer = 120;
            outro->step++;
        }
        break;
    case 3:
        if (outro->boss->hitPoints != 0)
            outro->step++;
        break;
    case 4:
        if (outro->boss->hitPoints == 0)
        {
            Sub_0800B380(outro->gs, 1);
            outro->timer = 30;
            outro->step++;
        }
        break;
    case 5:
        if (--outro->timer == 0)
            Sub_08071B0C(outro);
        break;
    }
}

// 0x08071D40
void Sub_08071D40(struct BossOutro *outro)
{
    outro->gs->keys.held = 0;
    outro->gs->keys.pressed = 0;
    switch (outro->step)
    {
    case 0:
        if (ENEMY_WORK(outro->boss, OutroBoss)->flags & OUTRO_BOSS_GONE)
            outro->step++;
        break;
    case 1:
        Sub_08017780(outro->gs);
        Sub_08017C24(outro->gs, 3);
        Sub_08017C24(outro->gs, 0);
        Sub_0802FF64(outro->gs, 0);
        Sub_0800B380(outro->gs, 1);
        GameState_SetInvincibleForever(outro->gs);
        Sub_08029DF4(4);
        Sub_08019250(-1, -1, 0, 16, 0xFFFF);
        outro->step++;
        break;
    case 2:
        if (Sub_08019B88() == 0)
        {
            outro->floorY = ENEMY_WORK(outro->boss, OutroBoss)->floorY;
            Sub_0801B1C4(outro->boss);
            GameState_SetLockFlags(outro->gs, 0x5F);
            outro->timer = 30;
            outro->step++;
        }
        break;
    case 3:
        if (--outro->timer == 0)
        {
            GameState_InitStickyLockFlags(outro->gs, 7);
            Game_OpenMenu(outro->gs, 4);
            Game_SetMenuCallback(outro->gs, 3, Sub_08071B78);
            outro->step++;
        }
        break;
    case 4:
        break;
    }
}

// 0x08071E30
void Sub_08071E30(struct BossOutro *outro)
{
    struct MapOffset player;
    struct MapOffset pos;

    switch (outro->step)
    {
    case 0:
        if (Sub_08019B88() == 0)
            outro->step++;
        break;
    case 1:
        if (++outro->timer > 30)
        {
            outro->capsule = Sub_080C1BD0(outro->gs, ENEMY_TYPE_ITEM_CAPSULE, 0, outro->capsulePos.x.part.pixel, outro->capsulePos.y.part.pixel);
            outro->step++;
        }
        break;
    case 2:
        Sub_080117BC(outro->gs, &player);
        outro->capsulePos.y.fixed += 0x10000;
        Sub_08012BAC(&pos, outro->capsulePos.x.part.pixel, outro->capsulePos.y.part.pixel);
        Sub_080C1C1C(outro->capsule, &pos);
        if (outro->capsulePos.y.part.pixel >= player.y - 48)
            outro->step++;
        break;
    case 3:
        GameState_InitStickyLockFlags(outro->gs, 1);
        Sub_0806B820(outro->gs, 5);
        outro->step++;
        break;
    case 4:
        if (!Sub_0806B864())
        {
            GameState_ResetStickyLockFlags(outro->gs);
            GameState_SetLockFlags(outro->gs, 1);
            outro->step++;
        }
        break;
    case 5:
        Sub_08071B0C(outro);
        break;
    }
}

// 0x08071F0C
void Sub_08071F0C(struct BossOutro *outro)
{
    struct MapOffset player;
    s32 palettes;

    switch (outro->step)
    {
    case 0:
        // everything but the palettes of the player and the capsule
        palettes = 0x10000 << Sub_080C1E10(outro->capsule);
        palettes ^= ~0x10000;
        palettes ^= 0x20000;
        Sub_08019084(palettes, 0, 0, 16, 0);
        outro->step++;
        break;
    case 1:
        if (Sub_08019B88() == 0)
            outro->step++;
        break;
    case 2:
        if (++outro->timer > 10)
        {
            Sub_0802140C(outro->gs, 7);
            outro->timer = 0;
            outro->step++;
        }
        break;
    case 3:
        Sub_0803044C(outro->gs, 2, 0);
        Sub_080117BC(outro->gs, &player);
        if (player.x >= outro->capsulePos.x.part.pixel - 2)
        {
            Sub_0802140C(outro->gs, 1);
            outro->step++;
        }
        break;
    case 4:
        if (++outro->timer > 20)
        {
            outro->timer = 0;
            outro->step++;
        }
        break;
    case 5:
        GameFlag_Set(outro->gs, 0x70);
        Sub_0800B814(outro->gs, 1, 0);
        Sub_0801FBF4(outro->gs, &outro->playerState);
        Sub_080C1C84(outro->capsule, 0);
        Sub_080C1F34();
        Sub_08029B20(SONG_AREA_CLEAR);
        outro->step++;
        break;
    case 6:
        if (outro->playerState == 1)
        {
            Sub_080C1C14(outro->capsule);
            outro->step++;
        }
        break;
    case 7:
        if (outro->playerState == 2)
            outro->step++;
        break;
    case 8:
        if (++outro->timer > 20)
        {
            Sub_0802140C(outro->gs, 1);
            outro->timer = 0;
            outro->step++;
        }
        break;
    case 9:
        if (++outro->timer > 10)
        {
            GameState_InitStickyLockFlags(outro->gs, 1);
            Sub_0806B820(outro->gs, 15);
            outro->step++;
        }
        break;
    case 10:
        if (!Sub_0806B864())
            outro->step++;
        break;
    case 11:
        Sub_0806AC1C(outro->gs, 4);
        Sub_08071B0C(outro);
        break;
    }
}

// 0x0807208C
void Sub_0807208C(struct BossOutro *outro)
{
}

// 0x08072090
void Sub_08072090(struct Task *task, void *arg)
{
    struct BossOutro *outro = arg;

    if (GameState_AreTasksStopped(outro->gs))
    {
        Free(arg);
        Task_Destroy(task);
    }
    if (Sub_0800B234(outro->gs, 0x20) != TRUE)
        gUnk_08361514[outro->state](outro);
}

// 0x080720D4
void Sub_080720D4(struct GameState *gs, s32 typeId)
{
    struct BossOutro *outro = AllocZeroed(sizeof(struct BossOutro));

    Task_Create(Sub_08072090, outro, TASK_PRIORITY_OUTRO);
    outro->gs = gs;
    outro->typeId = typeId;
}
