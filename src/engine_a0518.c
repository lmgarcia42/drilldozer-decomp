#include "engine_9f844.h"
#include "input.h"

#define ROOM_OBJECT_BOSS        0x94

#define PALETTE_BLOCK           0xB2
#define PALETTE_BODY            0x90
#define BODY_BG                 3
#define BODY_WIDTH              32
#define BODY_HEIGHT             64
#define BODY_BLANK_TILE         0x1FF
#define BODY_SHADE              8
#define BLOCK_PRIORITY          0x96
#define BLOCK_TILES_SIZE        0xE0

#define FLOOR_Y                 304

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern s32 GameState_AreTasksStopped(struct GameState *gs);
extern bool32 Sub_0800B234(struct GameState *gs, u32 mask);
extern void Sub_0800B380(struct GameState *gs, u32 value);
extern void Sub_0800E278(struct GameState *gs, struct MapOffset *out);      // Camera offset
extern void Sub_0800E2A8(struct GameState *gs, const struct MapOffset *pos);    // Set the camera
extern void Sub_0800FCD8(struct GameState *gs, struct MapRect *out);        // Room area
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);  // Shake the screen
extern bool32 Sub_08010B00(struct MapOffset *out);                          // Shake offset
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);      // Center of the player
extern void Sub_08018F3C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);  // Start a palette fade
extern void Sub_08019B54(s32 arg);
extern u8 Sub_08019B88(void);                                               // Is a fade running
extern void Sub_08019D9C(u16 offset, u8 count, u8 level, u16 color);        // Blend palette
extern void Sub_0801A004(void);
extern void Sub_0802A180(void);
extern u16 Sub_08048684(void);                                              // Allocate tiles
extern void Sub_0804869C(u16 tileNum);                                      // Free tiles
extern void Sub_08048BE4(void);
extern void Sub_0806405C(void);
extern s32 Sub_0807CC74(void (*update)(void *ctx, void *data), void (*redraw)(void *ctx, void *data), void *data);
extern void Sub_080EDBA8(void);

// 0x080A0518
void Sub_080A0518(struct ChainBoss *boss)
{
    struct MapOffset camera;
    struct MapOffset shake;
    struct MapOffset scroll;
    u32 edges = 0;

    Sub_0800E278(boss->gs, &camera);
    if (camera.x > 0)
        edges |= BODY_EDGE_RIGHT;
    else
        edges |= 1 << 2;
    if (camera.y > 0)
        edges |= BODY_EDGE_BOTTOM;
    else
        edges |= 1 << 0;
    Sub_08010B00(&shake);
    Sub_080A0198(boss->gs, BODY_BG, &boss->unk0DC, &scroll);
    Bg_ChangeX(BODY_BG, (scroll.x + shake.x) << 8, 0);
    Bg_ChangeY(BODY_BG, (scroll.y + shake.y) << 8, 0);
    Sub_080A0284(boss->gs, &boss->unk0DC, BOSS_TILEMAP(boss), gUnk_083F2B88, BODY_WIDTH, BODY_HEIGHT, BODY_BLANK_TILE, edges);
    Bg_CopyToTilemapRect(BODY_BG, BOSS_TILEMAP(boss), 0, 0, 32, 32);
    Bg_CopyTilemapBufferToVram(BODY_BG);
}

// ---------------------------------------------------------------- Blocks

// 0x080A05E8
void Sub_080A05E8(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BossBlock *work = ENEMY_WORK(enemy, BossBlock);

    work->boss = gUnk_02035864;
    work->kind = spawn->param;
    enemy->pos.y -= gUnk_083F3EB0[work->kind].halfHeight;
    Sub_08012C08(&enemy->body, &enemy->pos, 3, gUnk_083F3EB0[work->kind].halfHeight);
    enemy->drillRect = enemy->hitRect = enemy->body;
    Sub_080A0730(enemy, work);
    Sub_0801AEF0(enemy, work->sprite);
}

// 0x080A064C
void Sub_080A064C(struct Enemy *enemy)
{
    struct BossBlock *work = ENEMY_WORK(enemy, BossBlock);

    switch (ENEMY_PHASE(enemy))
    {
    case 0:
        if (work->boss->handHitFloor == TRUE)
        {
            Sub_0801CEB8(enemy, -((gUnk_083F3EB0[work->kind].jumpSpeed << 8) + Mod(Random(), 0x180)));
            ENEMY_PHASE(enemy)++;
        }
        break;
    case 1:
        if (Sub_0801CE78(enemy, 0x60000, 0x10000) == TRUE)
            ENEMY_PHASE(enemy)--;
        break;
    }
    Sub_08012C08(&enemy->body, &enemy->pos, 3, gUnk_083F3EB0[work->kind].halfHeight);
    enemy->drillRect = enemy->hitRect = enemy->body;
    Sub_0801AEF0(enemy, work->sprite);
}

// 0x080A06F4
void Sub_080A06F4(struct Enemy *enemy)
{
    Sub_080A07E4(enemy, ENEMY_WORK(enemy, BossBlock));
}

// 0x080A0704
void Sub_080A0704(struct Enemy *enemy)
{
    Sub_080A07E4(enemy, ENEMY_WORK(enemy, BossBlock));
}

// 0x080A0714
void Sub_080A0714(struct Enemy *enemy)
{
    struct BossBlock *work = ENEMY_WORK(enemy, BossBlock);

    Sub_080A0730(enemy, work);
    Sub_0801AEF0(enemy, work->sprite);
}

// 0x080A0730
void Sub_080A0730(struct Enemy *enemy, struct BossBlock *work)
{
    struct SpriteTemplate template = {0, 1, 5};

    if (BOSS_BLOCK_TILES(work->boss) == 0)
    {
        BOSS_BLOCK_TILES(work->boss) = Sub_08048684();
        Dma_RequestCopy(gUnk_083F0830, (void *)(0x06010000 + BOSS_BLOCK_TILES(work->boss) * 32), BLOCK_TILES_SIZE, 1);
    }
    template.paletteNum = Sub_08012810(PALETTE_BLOCK);
    template.shapeSize = gUnk_083F3EB0[work->kind].shape;
    work->sprite = Sprite_CreateRetry(&template, enemy->pos.x, enemy->pos.y, BLOCK_PRIORITY);
    work->sprite->useCamera = TRUE;
    SET_TILE(work->sprite, BOSS_BLOCK_TILES(work->boss) + gUnk_083F3EB0[work->kind].tile);
}

// 0x080A07E4
void Sub_080A07E4(struct Enemy *enemy, struct BossBlock *work)
{
    CLEAR_SPRITE(work->sprite);
    if (BOSS_BLOCK_TILES(work->boss) != 0)
    {
        Sub_0804869C(BOSS_BLOCK_TILES(work->boss));
        BOSS_BLOCK_TILES(work->boss) = 0;
    }
}

// ---------------------------------------------------------------- Body without the fight

// 0x080A0814
void Sub_080A0814(struct GameState *gs)
{
    struct EnemySpawn spawn;
    s32 pos;
    u32 index;
    struct ChainBoss *boss = AllocZeroed(sizeof(struct ChainBoss));

    boss->gs = gs;
    boss->floorY = FLOOR_Y;
    Task_Create(Sub_080A08BC, boss, 0x3003);
    pos = 0;
    index = Sub_08012310(boss->gs, ROOM_OBJECT_BOSS, &pos, 0, 0);
    Sub_08012710(boss->gs, index, &spawn);
    Sub_08012BAC(&boss->center, spawn.x, spawn.y);
    Sub_08012BAC(&boss->unk0DC, spawn.x - 104, spawn.y - 76);
    boss->shade = BODY_SHADE;
    Sub_080A0100(boss);
    Sub_0807CC74(NULL, Sub_080A00C4, boss);
}

// 0x080A08BC
void Sub_080A08BC(struct Task *task, void *data)
{
    struct ChainBoss *boss = data;

    if (GameState_AreTasksStopped(boss->gs) == TRUE)
    {
        Free(data);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(boss->gs, 0x40) != TRUE)
        Sub_080A0518(boss);
}

// ---------------------------------------------------------------- Skipped intro

// 0x080A08F4
void Sub_080A08F4(struct ChainBoss *boss)
{
    struct BossIntroSkip *skip = AllocZeroed(sizeof(struct BossIntroSkip));

    skip->gs = boss->gs;
    skip->boss = boss;
    GameState_SetLockFlags(boss->gs, 0xFFFF);
    Task_Create(Sub_080A0928, skip, 0x6000);
}

// 0x080A0928
void Sub_080A0928(struct Task *task, void *data)
{
    struct BossIntroSkip *skip = data;
    struct MapRect area;
    struct MapOffset pos;

    if (GameState_AreTasksStopped(skip->gs))
    {
        Free(skip);
        Task_Destroy(task);
        return;
    }

    switch (skip->step)
    {
    case 0:
        Sub_0801A004();
        Sub_08018F3C(0, 0, 0x400, 0, 1, 0);
        skip->step++;
        break;
    case 1:
        Sub_08019B54(1);
        Sub_0802A180();
        Sub_080EDBA8();
        skip->step++;
        break;
    case 2:
        if (ENEMY_WORK(skip->boss->core, ChainBossCore)->movesCamera == TRUE)
            Sub_08048BE4();
        Sub_08010A64(0, 3, 0, 0);
        Sub_0806405C();
        Sub_0800FCD8(skip->gs, &area);
        Sub_080117BC(skip->gs, &pos);
        if (pos.x + 120 > area.right)
            pos.x = area.right - 240;
        else if (pos.x - 120 < area.left)
            pos.x = area.left;
        else
            pos.x -= 120;
        pos.y = area.bottom - 160;
        Sub_0800E2A8(skip->gs, &pos);
        ENEMY_WORK(skip->boss->core, ChainBossCore)->introSkipped = TRUE;
        skip->boss->shadeTimer = 0;
        skip->boss->shade = 0;
        Sub_08019D9C(PALETTE_BODY, 32, 0, 0);
        skip->boss->startCore = FALSE;
        skip->step++;
        break;
    case 3:
        Sub_08019B54(0);
        Sub_08019084(-1, -4, 16, 0, 0);
        GameState_ResetStickyLockFlags(skip->gs);
        GameState_ClearLockFlags(skip->gs, 0xFFFF);
        Sub_08010E20(skip->gs);
        Sub_0800B380(skip->gs, TRUE);
        skip->step++;
        break;
    default:
        if (!Sub_08019B88())
        {
            skip->boss->introSkipped = TRUE;
            Sub_08010E10(skip->gs);
            Sub_0800B380(skip->gs, FALSE);
            Free(skip);
            Task_Destroy(task);
        }
        break;
    }
}
