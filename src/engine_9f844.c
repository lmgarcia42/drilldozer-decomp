#include "engine_9f844.h"
#include "input.h"

#define SOUND_BODY_BREAKS       0x4C
#define SOUND_HAND_STARTS       0x46
#define SOUND_FLASH             0x83
#define SOUND_ROAR              0x105
#define MUSIC_BOSS              0x17C

#define ENEMY_TYPE_CORE         0xBA
#define ENEMY_TYPE_HAND         0xBB
#define ENEMY_TYPE_BLOCK        0x133
#define ROOM_OBJECT_BOSS        0x94

#define PALETTE_BLOCK           0xB2
#define PALETTE_GLOW            0x9F
#define PALETTE_BODY            0x90
#define BODY_BG                 3
#define BODY_BLANK_TILE         0x1FF
#define BODY_SHADE              8

#define COLOR_WHITE             0x7FFF
#define COLOR_END               0x7203

#define KEY_START               (1 << 3)

#define ABS(x) ((x) < 0 ? -(x) : (x))

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern s32 GameState_AreTasksStopped(struct GameState *gs);
extern bool32 Sub_0800B234(struct GameState *gs, u32 mask);
extern void Sub_0800B380(struct GameState *gs, u32 value);
extern void Sub_0800DDB4(struct GameState *gs, s16 x, s16 y, s16 *outX, s16 *outY);
extern void Sub_0800E044(struct GameState *gs, struct MapOffset *out);      // Camera position
extern bool32 Sub_0800E18C(struct GameState *gs, s16 *x, s16 *y);           // Move the camera
extern void Sub_0800E278(struct GameState *gs, struct MapOffset *out);      // Camera offset
extern void Sub_0800FDC0(struct GameState *gs, const struct MapRect *rect); // Limit the camera
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);  // Shake the screen
extern bool32 Sub_08010BE0(void);                                           // Is the screen shaking
extern bool32 Sub_08012A80(struct GameState *gs, struct MapRect *out, u32 value);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);  // Start a palette fade
extern u8 Sub_08019B88(void);                                               // Is a fade running
extern void Sub_08019D9C(u16 offset, u8 count, u8 level, u16 color);        // Blend palette
extern void Sub_0802140C(struct GameState *gs, s32 anim);                   // Set the player animation
extern void Sub_08029DF4(u8 speed);                                         // Fade the music out
extern bool8 Sub_08029E18(void);                                            // Is the music faded out
extern u32 Sub_08031148(struct GameState *gs, u32 mask);
extern bool32 Sub_080486FC(void);                                           // Is a decompression running
extern void *Sub_08048714(u8 bg, const void *src, u32 size, u16 offset, u8 isTilemap);
extern bool32 Sub_08048968(struct GameState *gs);
extern void Sub_0804898C(struct GameState *gs);
extern void Sub_0806763C(struct GameState *gs, s32 mode, s32 arg2);
extern void Sub_0806AC1C(struct GameState *gs, s32 map);
extern void Sub_0806B820(struct GameState *gs, s32 id);
extern bool32 Sub_0806B864(void);
extern s32 Sub_0807CC74(void (*update)(void *ctx, void *data), void (*redraw)(void *ctx, void *data), void *data);
extern u8 Sub_0807DA84(struct GameState *gs, s32 maxHp);                    // Create a hit point bar
extern void Sub_080EDB80(struct GameState *gs, s32 arg1, s32 arg2);
extern void Sub_080EDBA8(void);

// 0x0809F844
void Sub_0809F844(struct Task *task, void *data)
{
    struct ChainBoss *boss = data;
    s32 result;

    if (GameState_AreTasksStopped(boss->gs) == TRUE)
    {
        Free(boss);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(boss->gs, 0x40) == TRUE && !Sub_0806B864())
        return;

    result = gUnk_083F3EFC[boss->phase](boss);
    if (result == BOSS_DELETE)
    {
        Free(boss);
        Task_Destroy(task);
        return;
    }
    if (result != BOSS_CONTINUE)
    {
        boss->phase = result;
        boss->timer = 0;
        boss->step = 0;
    }

    if (boss->glow == GLOW_FADE)
    {
        Sub_08019D9C(PALETTE_GLOW, 1, boss->glowLevel, 0x7F59);
        if (--boss->glowLevel < 0)
        {
            boss->glowLevel = 0;
            boss->glow = GLOW_OFF;
        }
    }
    else if (boss->glow == GLOW_PULSE)
    {
        Sub_08019D9C(PALETTE_GLOW, 1, boss->glowLevel, 0x1A);
        boss->glowLevel += boss->glowSpeed;
        if (boss->glowLevel > 16)
        {
            boss->glowLevel = 16;
            boss->glowSpeed *= -1;
        }
        else if (boss->glowLevel < 0)
        {
            boss->glowLevel = 0;
            boss->glowSpeed = 0;
            boss->glow = GLOW_OFF;
        }
    }
    Sub_080A0518(boss);
}

// ---------------------------------------------------------------- Phases

// 0x0809F934
s32 Sub_0809F934(struct ChainBoss *boss)
{
    struct EnemySpawn spawn;
    s32 pos;
    u32 index;
    struct MapRect area;
    struct MapRect view;
    s32 i;

    switch (boss->step)
    {
    case 0:
        pos = 0;
        index = Sub_08012310(boss->gs, ROOM_OBJECT_BOSS, &pos, 0, 0);
        Sub_08012710(boss->gs, index, &spawn);
        Sub_08012BAC(&boss->center, spawn.x, spawn.y);
        Sub_08012BAC(&boss->unk0DC, spawn.x - 104, spawn.y - 76);
        Sub_08012BAC(&boss->corePos, spawn.x + 12, spawn.y + 42);
        Sub_08012BAC(&boss->handPos, spawn.x + 80, spawn.y + 96);
        boss->core = Sub_0801B298(boss->gs, ENEMY_TYPE_CORE, 0, boss->corePos.x, boss->corePos.y);
        boss->hand = Sub_0801B298(boss->gs, ENEMY_TYPE_HAND, 0, boss->handPos.x, boss->handPos.y);
        ENEMY_WORK(boss->core, ChainBossCore)->boss = boss;
        ENEMY_WORK(boss->hand, ChainBossHand)->boss = boss;
        gUnk_02035864 = boss;
        for (i = 0; i < ARRAY_COUNT(gUnk_083F3ED8); i++)
        {
            Sub_0801B358(&gUnk_082337E8, boss->gs, ENEMY_TYPE_BLOCK, gUnk_083F3ED8[i].kind, boss->corePos.x + gUnk_083F3ED8[i].x,
                         boss->floorY, PALETTE_BLOCK);
        }
        boss->shade = BODY_SHADE;
        Sub_080A0100(boss);
        Sub_0807CC74(NULL, Sub_080A00C4, boss);
        boss->step++;
        break;
    case 1:
        if (!Sub_080486FC())
            boss->step++;
        break;
    case 2:
        Sub_08012A80(boss->gs, &area, 0);
        Sub_0800E014(boss->gs, &view);
        if (view.left >= area.left)
        {
            Sub_0800FDC0(boss->gs, &area);
            boss->step++;
        }
        break;
    default:
        return BOSS_PHASE_INTRO;
    }
    return BOSS_CONTINUE;
}

// 0x0809FB04
s32 Sub_0809FB04(struct ChainBoss *boss)
{
    struct Enemy *core;
    s16 moveX;
    s16 moveY;
    s16 targetX;
    s16 targetY;
    struct MapOffset camera;

    if (boss->introSkipped == TRUE)
    {
        boss->introSkipped = FALSE;
        boss->skipsIntro = FALSE;
        boss->canSkipIntro = FALSE;
        boss->timer = 0;
        boss->step = 8;
    }
    else if (boss->canSkipIntro == TRUE && !boss->skipsIntro && (GameState_GetKeys(boss->gs)->pressed & KEY_START))
    {
        boss->skipsIntro = TRUE;
        Sub_080A08F4(boss);
    }
    if (boss->skipsIntro == TRUE && !boss->introSkipped)
        return BOSS_CONTINUE;

    core = boss->core;
    switch (boss->step)
    {
    case 0:
        if (Sub_08048968(boss->gs) == TRUE)
        {
            Sub_0804898C(boss->gs);
            GameState_SetLockFlags(boss->gs, 1);
            Sub_0800B380(boss->gs, TRUE);
            Sub_0806763C(boss->gs, 1, 0);
            Sub_08029DF4(1);
            if (Sub_0800B6CC(boss->gs, 13, 2) || GameState_HasClearKey(boss->gs) == TRUE)
            {
                Sub_080EDB80(boss->gs, 12, 0x3F0);
                boss->canSkipIntro = TRUE;
            }
            boss->step++;
        }
        break;
    case 1:
        moveX = 0;
        moveY = 1;
        if (Sub_08029E18() == TRUE && Sub_0800E18C(boss->gs, &moveX, &moveY) == TRUE)
            boss->step++;
        break;
    case 2:
        if (boss->shadeTimer <= 0)
        {
            boss->shade--;
            Sub_08019D9C(PALETTE_BODY, 32, boss->shade, 0);
            if (boss->shade == 0)
                boss->step++;
            else
                boss->shadeTimer = 1;
        }
        else
        {
            boss->shadeTimer--;
        }
        break;
    case 3:
        boss->startCore = TRUE;
        boss->step++;
        break;
    case 4:
        if (boss->coreIsReady == TRUE)
        {
            boss->coreIsReady = FALSE;
            boss->step++;
        }
        break;
    case 5:
        Sub_0800B45C(boss->gs, &targetX, &targetY);
        Sub_0800E044(boss->gs, &camera);
        if (camera.x == targetX && camera.y == targetY)
        {
            GameState_InitStickyLockFlags(boss->gs, 1);
            Sub_0806B820(boss->gs, 0);
            boss->step++;
        }
        break;
    case 6:
        if (!Sub_0806B864())
        {
            GameState_ResetStickyLockFlags(boss->gs);
            boss->step++;
        }
        break;
    case 7:
        if (++boss->timer > 30)
        {
            Sub_08029E54(SOUND_FLASH);
            Sub_08019084(-1, 0, 14, 0, COLOR_WHITE);
            if (boss->canSkipIntro == TRUE)
            {
                Sub_080EDBA8();
                boss->canSkipIntro = FALSE;
            }
            Sub_0800B6CC(boss->gs, 13, 0);
            boss->timer = 0;
            boss->step++;
        }
        break;
    case 8:
        if (!Sub_08019B88())
        {
            Sub_08029E54(SOUND_ROAR);
            Sub_08010A64(3, 1, 45, 0);
            boss->step++;
        }
        break;
    case 9:
        if (++boss->timer > 30)
        {
            Sub_08029E54(SOUND_HAND_STARTS);
            boss->startHand = TRUE;
            boss->timer = 0;
            boss->step++;
        }
        break;
    case 10:
        if (boss->handIsReady == TRUE)
            boss->step++;
        break;
    default:
        Sub_0806763C(boss->gs, 0, 0);
        Sub_080762F8(boss->gs, MUSIC_BOSS);
        ENEMY_WORK(core, ChainBossCore)->hpBar = Sub_0807DA84(boss->gs, boss->core->maxHitPoints);
        GameState_ClearLockFlags(boss->gs, 1);
        Sub_0800B380(boss->gs, FALSE);
        return BOSS_PHASE_FIGHT;
    }
    return BOSS_CONTINUE;
}

// 0x0809FE34
// Waits until the core and the hand are gone
s32 Sub_0809FE34(struct ChainBoss *boss)
{
    switch (boss->step)
    {
    case 0:
        if ((boss->core->gs == NULL || boss->core->typeId != ENEMY_TYPE_CORE)
         && (boss->hand->gs == NULL || boss->hand->typeId != ENEMY_TYPE_HAND))
        {
            Sub_08029DF4(2);
            boss->step++;
        }
        break;
    case 1:
        if (Sub_08029E18() == TRUE)
            boss->step++;
        break;
    case 2:
        if (boss->shadeTimer <= 0)
        {
            boss->shade++;
            Sub_08019D9C(PALETTE_BODY, 32, boss->shade, 0);
            if (boss->shade == BODY_SHADE)
                boss->step++;
            else
                boss->shadeTimer = 1;
        }
        else
        {
            boss->shadeTimer--;
        }
        break;
    case 3:
        return BOSS_PHASE_LEAVE;
    }
    return BOSS_CONTINUE;
}

// 0x0809FEE8
s32 Sub_0809FEE8(struct ChainBoss *boss)
{
    switch (boss->step)
    {
    case 0:
        if (++boss->timer > 60)
            boss->step++;
        break;
    case 1:
        if (Sub_08048968(boss->gs) == TRUE)
        {
            Sub_08029DF4(1);
            GameState_InitLockFlags(boss->gs, 0x2D);
            Sub_0804898C(boss->gs);
            boss->timer = 0;
            boss->step++;
        }
        break;
    case 2:
        if (++boss->timer > 30)
        {
            Sub_08010A64(1, 1, 30, 0);
            boss->timer = 0;
            boss->step++;
        }
        break;
    case 3:
        if (!Sub_08010BE0())
        {
            Sub_08029E54(SOUND_ROAR);
            Sub_08010A64(4, 1, 600, 0);
            boss->step++;
        }
        break;
    case 4:
        boss->timer++;
        switch (boss->timer)
        {
        case 10:
        case 30:
            if (Sub_08031148(boss->gs, 0x10))
                Sub_0802140C(boss->gs, 1);
            else
                Sub_0802140C(boss->gs, 0);
            break;
        case 50:
        case 70:
            if (Sub_08031148(boss->gs, 0x10))
                Sub_0802140C(boss->gs, 3);
            else
                Sub_0802140C(boss->gs, 2);
            break;
        case 100:
            Sub_08029E54(SOUND_BODY_BREAKS);
            Sub_08019084(-1, 2, 0, 16, COLOR_END);
            boss->step++;
            break;
        }
        break;
    case 5:
        if (!Sub_08019B88())
        {
            struct GameState *gs;

            Sub_08010A64(0, 1, 0, 0);
            gs = boss->gs;
            Game_ExitToMap(gs, GameState_GetMapType(gs), 0x5D);
            boss->step++;
        }
        break;
    }
    return BOSS_CONTINUE;
}

// 0x080A0074
s32 Sub_080A0074(struct ChainBoss *boss)
{
    struct GameState *gs;

    switch (boss->step)
    {
    case 0:
        if (++boss->timer > 120)
            boss->step++;
        break;
    case 1:
        boss->step++;
        break;
    case 2:
        gs = boss->gs;
        Sub_0806AC1C(gs, GameState_GetMapType(gs));
        boss->step++;
        break;
    }
    return BOSS_CONTINUE;
}

// ---------------------------------------------------------------- Body

// 0x080A00C4
void Sub_080A00C4(void *ctx, void *data)
{
    struct ChainBoss *boss = data;

    Sub_080A0100(boss);
    Task_Create(Sub_080A00E8, boss->gs, 0x1801);
}

// 0x080A00E8
void Sub_080A00E8(struct Task *task, void *data)
{
    if (!Sub_080486FC())
        Task_Destroy(task);
}

// 0x080A0100
void Sub_080A0100(struct ChainBoss *boss)
{
    u16 screenBase = Bg_GetInfo(BODY_BG, 2);

    Dma_RequestFill(BODY_BLANK_TILE, (void *)(0x06000000 + screenBase * 0x800), 0x800, 0);
    Sub_08048714(BODY_BG, gUnk_083F0910, 0, 0, 0);
    Sub_08018E94(gUnk_083F2B48, PALETTE_BODY, 0x40);
    Bg_ChangeX(BODY_BG, boss->unk0DC.x << 8, 0);
    Bg_ChangeY(BODY_BG, boss->unk0DC.y << 8, 0);
    Bg_ShowAndSync(BODY_BG);
    Sub_08019D9C(PALETTE_BODY, 32, boss->shade, 0);
    Sub_080A0518(boss);
}

// 0x080A0198
// Scroll offset that puts the top left corner of the BG at a position of the room
bool32 Sub_080A0198(struct GameState *gs, u32 bg, const struct MapOffset *pos, struct MapOffset *out)
{
    s16 x;
    s16 y;
    struct MapOffset camera;
    s16 scrollX;
    s16 scrollY;
    u16 size;

    size = Bg_GetInfo(bg, 3);
    if (size == 0xFFFF)
    {
        Sub_08012BAC(out, 0, 0);
        return FALSE;
    }

    Sub_0800DDB4(gs, pos->x, pos->y, &x, &y);
    Sub_0800E278(gs, &camera);
    x -= camera.x;
    y -= camera.y;
    scrollX = Mod(ABS(x), gUnk_083F3F10[size].x);
    scrollY = Mod(ABS(y), gUnk_083F3F10[size].y);
    if (x > 0)
        scrollX = gUnk_083F3F10[size].x - scrollX;
    if (y > 0)
        scrollY = gUnk_083F3F10[size].y - scrollY;
    Sub_08012BAC(out, scrollX, scrollY);
    return TRUE;
}
