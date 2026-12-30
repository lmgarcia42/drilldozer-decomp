#include "engine_4e038.h"
#include "input.h"
#include "rumble_mgr.h"

#define OBJ_TILES_FIRST    0x19C
#define OBJ_TILES_COUNT    0x264

#define KEY_B              0x0002
#define KEY_START          0x0008

#define CREATE_SPRITE(tpl, x, y, priority) ((struct SpriteObj *)Sprite_Create(tpl, x, y, priority))
#define CREATE_ANIM_SPRITE(tpl, x, y, priority) ((struct SpriteObj *)Sprite_CreateWithAnim(tpl, x, y, priority))
#define ALLOC_TILES(sprite, tiles, count) \
    Sprite_AllocTiles((struct Sprite *)(sprite), tiles, count, OBJ_TILES_FIRST, OBJ_TILES_COUNT)

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern s32 Sub_0800D79C(struct GameState *gs, u32 slot, u32 field);
extern void Sub_0800DDB4(struct GameState *gs, s16 x, s16 y, s16 *outX, s16 *outY);
extern void Sub_0800E044(struct GameState *gs, struct MapOffset *out);              // Camera position
extern void Sub_0800E278(struct GameState *gs, struct MapOffset *out);
extern void Sub_080118BC(struct GameState *gs, u32 hide);
extern void Sub_0801199C(struct GameState *gs, u32 direction);
extern void Sub_08016150(struct MapSize *map, const u8 *tiles, const struct MapOffset *pos, u8 *dest0, u8 *dest1, u8 *dest2, u8 *dest3);
extern s32 Sub_080175A8(struct GameState *gs);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_080191F0(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern u8 Sub_08019B88(void);                                                       // Is a fade active
extern void Sub_08019BF8(s32 srcOffset, s32 destOffset, s32 count, s32 mode);       // Copy palettes
extern u32 Sub_0802B668(struct GameState *gs, u32 debris, u8 *arg);
extern void Sub_0802B6B4(u8 *arg);
extern void Sub_0802B6C0(const struct MapRect *rect);
extern bool32 Sub_0802F478(struct GameState *gs);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern bool32 Sub_0806C470(struct GameState *gs, struct SpriteObj *sprite, u8 direction); // Walk next to a sprite
extern bool32 Sub_0806C4D4(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern bool32 Sub_0806C5CC(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern bool32 Sub_0806C61C(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern void Sub_08084868(struct GameState *gs, s32 arg);

// ---------------------------------------------------------------- Wheel

// 0x0804E038
void Sub_0804E038(struct Enemy *enemy, struct VaultWheel *wheel, u32 animate)
{
    struct SpriteTemplate tpl = {2, 2, 5};
    s32 x = wheel->center.x;
    s32 y = wheel->center.y;
    struct SpriteObj *sprite;

    tpl.paletteNum = Sub_08012810(150);
    sprite = CREATE_ANIM_SPRITE(&tpl, x, y, 150);
    sprite->priority = 201;
    sprite->useCamera = TRUE;
    ALLOC_TILES(sprite, gUnk_08323C70, 16);
    SpriteAnim_Start(sprite, 0, 0);
    if (animate)
        SpriteAnim_Update(sprite, gUnk_082F41C0);
    sprite->oam.bits.affineMode = 3;
    Sprite_UpdateCenter(sprite);
    sprite->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 26);
    wheel->needle = sprite;
}

// 0x0804E0F8
void Sub_0804E0F8(struct SpriteObj *sprite)
{
    SpriteAffine_SetParams(sprite->oam.bits.matrixNum, 0x100, 0x100, 0);
    SpriteMatrix_Free(sprite->oam.bits.matrixNum);
    Sub_080066B8(sprite->tileNum, sprite->tileCount);
    CLEAR_SPRITE(sprite);
}

// 0x0804E130
void Sub_0804E130(struct Enemy *enemy, const struct MapOffset *pos, u32 angle)
{
    s16 x, y;
    struct MapOffset camera;

    Sub_0800DDB4(enemy->gs, pos->x, pos->y, &x, &y);
    Sub_0800E278(enemy->gs, &camera);
    x -= camera.x;
    y -= camera.y;
    Bg_SetAffineParams(2, 0x4000, 0x4000, x, y, 0x100, 0x100, angle);
}

// 0x0804E19C
void Sub_0804E19C(struct Enemy *enemy, struct VaultWheel *wheel, u16 angle)
{
    s16 dx = Sin(angle >> 8, 48);
    s16 dy = Cos(angle >> 8, 48);
    u32 matrixNum;
    u16 rotation;

    if (angle < 0x7FFF)
        wheel->needle->x = wheel->center.x - dx - 1;
    else
        wheel->needle->x = wheel->center.x - dx + 1;
    wheel->needle->y = wheel->center.y - dy;
    rotation = angle + 0x8000;
    matrixNum = wheel->needle->oam.bits.matrixNum;
    SpriteAffine_SetParams(matrixNum, 0x100, 0x100, rotation);
    SpriteAffine_Apply(matrixNum);
}

// 0x0804E220
void Sub_0804E220(struct Enemy *enemy, struct VaultWheel *wheel)
{
    Sub_0801AEF0(enemy, wheel->sprite);
    wheel->sprite->y += wheel->offsetY;
    if (!wheel->sprite->hidden && !wheel->visible)
        wheel->sprite->hidden = TRUE;
    wheel->shadow->x = enemy->spawnPos.x;
    wheel->shadow->y = enemy->spawnPos.y;
    Sub_08048B48(enemy->gs, wheel->shadow, 32, 16);
}

// 0x0804E274 (start opening the wheel)
void Sub_0804E274(struct Enemy *enemy)
{
    ENEMY_PHASE(enemy) = 9;
    ENEMY_STEP(enemy) = 0;
    ENEMY_COUNT2(enemy) = 0;
}

// 0x0804E28C (has it finished)
bool32 Sub_0804E28C(struct Enemy *enemy)
{
    if (ENEMY_PHASE(enemy) != 9)
        return TRUE;
    return FALSE;
}

// 0x0804E2A0 (are all dials solved)
bool32 Sub_0804E2A0(struct GameState *gs)
{
    u32 i;

    for (i = 0; i < VAULT_DIAL_COUNT; i++)
    {
        if (!GameFlag_Get(gs, gUnk_082EE9E4[i]))
            return FALSE;
    }
    return TRUE;
}

// ---------------------------------------------------------------- Wall panels

// 0x0804E2D0
void Sub_0804E2D0(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct VaultPanel *panel = ENEMY_WORK(enemy, VaultPanel);

    Sub_08012C08(&enemy->body, &enemy->pos, 15, 8);
    VAULT_SYNC_RECTS(enemy);
    if (GameFlag_Get(enemy->gs, gUnk_082EE9E4[enemy->param]) == TRUE)
    {
        panel->solved = TRUE;
        panel->gone = TRUE;
    }
    Sub_0804E628(enemy, panel, TRUE, TRUE);
    Sub_0804E6C0(enemy, panel);
    Sub_0801AEF0(enemy, panel->sprite);
    Sub_08084868(enemy->gs, gUnk_082EE9FC[enemy->param]);
}

// 0x0804E344
void Sub_0804E344(struct Enemy *enemy)
{
    struct VaultPanel *panel = ENEMY_WORK(enemy, VaultPanel);

    switch (ENEMY_PHASE(enemy))
    {
    case 0:
        break;
    case 1:
        if (Sub_0806C4D4(panel->sprite, 3, FALSE) == TRUE && Sub_0806C470(enemy->gs, panel->sprite, 3) == TRUE)
            ENEMY_PHASE(enemy)++;
        break;
    case 2:
        GameState_SetLockFlags(enemy->gs, 3);
        Sub_080191F0(-1, -2, 0, 16, 0);
        ENEMY_PHASE(enemy)++;
        break;
    case 3:
        if (!Sub_08019B88())
        {
            gUnk_0203600C.map = GameState_GetMap(enemy->gs);
            gUnk_0203600C.pos = enemy->pos;
            gUnk_0203600C.index = enemy->param;
            gUnk_02036014 = AllocZeroed(sizeof(struct VaultScene));
            gUnk_02036014->gs = enemy->gs;
            Sub_0804EE74(gUnk_02036014);
            GameState_ClearLockFlags(enemy->gs, 3);
            Sub_080500B0(enemy->gs);
            ENEMY_PHASE(enemy)++;
        }
        break;
    case 50:
        Sub_08029E54(87);
        ENEMY_PHASE(enemy)++;
    case 51:
        enemy->pos.y++;
        if (enemy->pos.y >= enemy->spawnPos.y + 32)
        {
            Sub_0802A0B0(87);
            panel->gone = TRUE;
            ENEMY_WAIT(enemy) = 0;
            ENEMY_PHASE(enemy)++;
        }
        break;
    case 52:
        if (++ENEMY_WAIT(enemy) > 10)
        {
            Sub_08029E54(33);
            ENEMY_PHASE(enemy)++;
        }
        break;
    case 53:
        SpriteAnim_Update(panel->lamp, gUnk_082F41E0);
        if (panel->lamp->anim.event == ANIM_EVENT_END)
        {
            panel->lampDone = TRUE;
            ENEMY_PHASE(enemy)++;
        }
        break;
    }
    Sub_0804E6C0(enemy, panel);
}

// 0x0804E548
void Sub_0804E548(struct Enemy *enemy)
{
    struct VaultPanel *panel = ENEMY_WORK(enemy, VaultPanel);

    if (Sub_080118A8(enemy->gs) == 13)
        Sub_0802FF64(enemy->gs, 0);
    Sub_0804E774(enemy, panel);
}

// 0x0804E574
void Sub_0804E574(struct Enemy *enemy)
{
    struct VaultPanel *panel = ENEMY_WORK(enemy, VaultPanel);

    Sub_0801BF48(&panel->savedAnim, panel->sprite);
    Sub_0804E774(enemy, panel);
}

// 0x0804E594
void Sub_0804E594(struct Enemy *enemy)
{
    struct VaultPanel *panel = ENEMY_WORK(enemy, VaultPanel);

    Sub_0804E628(enemy, panel, FALSE, TRUE);
    Sub_0801BF58(&panel->savedAnim, panel->sprite);
    Sub_0806C4D4(panel->sprite, 3, TRUE);
    Sub_0804E6C0(enemy, panel);
}

// 0x0804E5C8 (drilling into the panel leads to the close-up)
u32 Sub_0804E5C8(struct Enemy *enemy, struct DrillHit *hit)
{
    u32 direction;

    if (Sub_0804E2A0(enemy->gs) != TRUE && Sub_0802F478(enemy->gs)
     && GameFlag_Get(enemy->gs, gUnk_082EE9E4[enemy->param]) != TRUE)
    {
        direction = hit->direction;
        if (ENEMY_PHASE(enemy) == 0 && direction == 3)
        {
            Sub_0802FF64(enemy->gs, 13);
            Sub_08010E20(enemy->gs);
            ENEMY_PHASE(enemy) = 1;
        }
    }
    return 0;
}

// 0x0804E628
void Sub_0804E628(struct Enemy *enemy, struct VaultPanel *panel, u32 animate, u32 showLamp)
{
    panel->sprite = Sub_0801AF20(enemy, 2);
    panel->sprite->priority = 126;
    if (animate)
    {
        SpriteAnim_Start(panel->sprite, 0, 0);
        Sub_0806C4D4(panel->sprite, 3, FALSE);
    }
    panel->lamp = Sub_0801AF9C(enemy, 7);
    panel->lamp->priority = 125;
    panel->lamp->tiles = gUnk_082F4168;
    panel->lamp->oam.bits.paletteNum = Sub_08012810(gUnk_082EE9FC[enemy->param]);
    if (showLamp)
    {
        if (panel->solved == TRUE)
            SpriteAnim_ApplyFrame(panel->lamp, gUnk_082F41F8);
        else
            SpriteAnim_ApplyFrame(panel->lamp, gUnk_082F41F0);
    }
}

// 0x0804E6C0
void Sub_0804E6C0(struct Enemy *enemy, struct VaultPanel *panel)
{
    struct MapRect rect;

    Sub_0801AEF0(enemy, panel->sprite);
    if (panel->gone == TRUE)
    {
        panel->sprite->hidden = TRUE;
        Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
        enemy->flags &= ~0xC;
    }
    else
    {
        Sub_08012C08(&enemy->body, &enemy->pos, 15, 8);
        enemy->flags |= 0xC;
    }
    VAULT_SYNC_RECTS(enemy);
    panel->lamp->x = enemy->spawnPos.x;
    panel->lamp->y = enemy->spawnPos.y + 32;
    Sub_08012B84(&rect, panel->lamp->x - 32, panel->lamp->y - 16, panel->lamp->x + 32, panel->lamp->y + 16);
    if (Sub_0800DDD4(enemy->gs, &rect) == TRUE)
        panel->lamp->hidden = FALSE;
    else
        panel->lamp->hidden = TRUE;
}

// 0x0804E774
void Sub_0804E774(struct Enemy *enemy, struct VaultPanel *panel)
{
    Sub_0801B064(panel->sprite);
    Sub_0801B064(panel->lamp);
}

// 0x0804E78C (its dial has just been solved)
void Sub_0804E78C(struct Enemy *enemy)
{
    struct VaultPanel *panel = ENEMY_WORK(enemy, VaultPanel);

    ENEMY_PHASE(enemy) = 50;
    panel->solved = TRUE;
    panel->gone = FALSE;
    SpriteAnim_Start(panel->lamp, 0, 0);
    SpriteAnim_Update(panel->lamp, gUnk_082F41F0);
    Sub_0804E6C0(enemy, panel);
}

// ---------------------------------------------------------------- Close-up scene

// 0x0804E7C8
void Sub_0804E7C8(struct Task *task, struct VaultScene *scene)
{
    struct KeyState *keys = GameState_GetKeys(scene->gs);
    struct MapOffset camera;
    struct MapRect rect;
    s32 next;

    if (GameState_AreTasksStopped(scene->gs) == TRUE)
    {
        Sub_0804F130(scene);
        Sub_0804F270(scene);
        Sub_08050058(scene->prompts);
        Sub_08011A20(scene->gs, 1);
        Sub_0802FF64(scene->gs, 0);
        Sub_0800B380(scene->gs, 0);
        Free(scene);
        Task_Destroy(task);
        return;
    }
    Sub_0800E044(scene->gs, &camera);
    Sub_08012B84(&rect, camera.x, camera.y + 94, camera.x + 88, camera.y + 134);
    Sub_0802B6C0(&rect);
    if (scene->active && scene->dial != NULL)
    {
        if (keys->pressed & KEY_B)
        {
            scene->state = VAULT_STATE_LEAVE;
            scene->step = 0;
            scene->timer = 0;
        }
        if ((keys->pressed & KEY_START) && Sub_080175A8(scene->gs) == TURN_NONE
         && ENEMY_WORK(scene->dial, VaultDial)->result == 0)
        {
            scene->state = VAULT_STATE_ALIGN;
            scene->step = 0;
            scene->timer = 0;
        }
    }
    next = gUnk_082F4370[scene->state](scene);
    if (next != SCENE_NO_CHANGE)
    {
        scene->step = 0;
        scene->timer = 0;
        scene->state = next;
    }
    Sub_0804F2A0(scene);
    if (scene->prompts[0] != NULL)
        Sub_0805007C(scene->prompts);
}

// 0x0804E920
s32 Sub_0804E920(struct VaultScene *scene)
{
    s32 pos = 0;
    struct Enemy *enemy;

    Sub_0802FF64(scene->gs, 13);
    Sub_0801199C(scene->gs, 3);
    Sub_080118BC(scene->gs, 0);
    Sub_0804ED80(scene);
    Sub_0804F15C(scene);
    Sub_0804FF84(scene->prompts, FALSE);
    scene->pos.x.fixed = -0x800000;
    scene->pos.y.fixed = 0x520000;
    do
    {
        enemy = Sub_0801BC0C(&pos, ENEMY_TYPE_VAULT_DIAL);
    } while (enemy->param != gUnk_0203600C.index);
    scene->dial = enemy;
    pos = 0;
    scene->wheel = Sub_0801BC0C(&pos, ENEMY_TYPE_VAULT_WHEEL);
    Sub_0802B6B4(&scene->unk1041);
    return VAULT_STATE_SLIDE_IN;
}

// 0x0804E9A4
s32 Sub_0804E9A4(struct VaultScene *scene)
{
    switch (scene->step)
    {
    case 0:
        if (!Sub_08019B88())
            scene->step++;
        break;
    case 1:
        scene->pos.x.fixed += 0x80000;
        if (scene->pos.x.part.pixel >= -8)
        {
            scene->pos.x.fixed = -0x80000;
            scene->step++;
        }
        break;
    default:
        Sub_08010E10(scene->gs);
        scene->active = TRUE;
        return VAULT_STATE_TURN;
    }
    return SCENE_NO_CHANGE;
}

// 0x0804EA0C
s32 Sub_0804EA0C(struct VaultScene *scene)
{
    s32 turn;
    s32 gear;

    if (Sub_0804E2A0(scene->gs) == TRUE)
    {
        Sub_08010E20(scene->gs);
        scene->active = FALSE;
        return VAULT_STATE_OPEN;
    }
    if (ENEMY_WORK(scene->dial, VaultDial)->result == DIAL_FINISHED)
    {
        Sub_08010E20(scene->gs);
        scene->active = FALSE;
        return VAULT_STATE_SOLVED;
    }
    turn = Sub_080175A8(scene->gs);
    gear = Player_GetDrillGear(scene->gs);
    Sub_0802B668(scene->gs, 0, &scene->unk1041);
    Sub_0804F9A0(gear, turn, scene->dial, FALSE);
    if (turn != TURN_NONE)
    {
        Sub_0806C61C(scene->drill, 3, FALSE);
        RumbleMgr_StartPattern(4, 4);
    }
    else
    {
        SpriteAnim_Start(scene->drill, 0, 0);
        Sub_0806C5CC(scene->drill, 3, FALSE);
    }
    return SCENE_NO_CHANGE;
}

// 0x0804EAC8
s32 Sub_0804EAC8(struct VaultScene *scene)
{
    scene->active = FALSE;
    switch (scene->step)
    {
    case 0:
        Sub_08017C24(scene->gs, 3);
        scene->step++;
        break;
    case 1:
        if (++scene->timer > 25)
        {
            scene->timer = 0;
            scene->step++;
        }
        break;
    case 2:
        scene->pos.x.fixed -= 0x80000;
        if (scene->pos.x.fixed < -0x800000)
            scene->step++;
        break;
    case 3:
        if (++scene->timer > 85)
        {
            scene->timer = 0;
            scene->step++;
        }
        break;
    case 4:
        Sub_0804E274(scene->wheel);
        scene->step++;
        break;
    case 5:
        if (Sub_0804E28C(scene->wheel) == TRUE)
        {
            Sub_08017C24(scene->gs, 0);
            return VAULT_STATE_LEAVE;
        }
        break;
    }
    return SCENE_NO_CHANGE;
}

// 0x0804EBA8 (turn the dial back to its mark)
s32 Sub_0804EBA8(struct VaultScene *scene)
{
    struct Enemy *enemy = scene->dial;
    struct VaultDial *dial = ENEMY_WORK(enemy, VaultDial);
    u16 target = gUnk_082F43A4[gUnk_0203600C.index];

    switch (scene->step)
    {
    case 0:
        scene->active = FALSE;
        GameState_SetLockFlags(scene->gs, 3);
        scene->step++;
        break;
    case 1:
        if (target != dial->angle)
        {
            if ((u32)((dial->angle - target) << 16) > 0x80000000)
                scene->turn = TURN_LEFT;
            else
                scene->turn = TURN_RIGHT;
        }
        else
        {
            dial->angle--;
            scene->turn = TURN_RIGHT;
        }
        Sub_0804F9A0(2, scene->turn, scene->dial, TRUE);
        scene->step++;
        break;
    case 2:
        if (target == dial->angle)
        {
            Sub_0804F98C(dial);
            Sub_08029E54(283);
            scene->step++;
        }
        else
        {
            Sub_0804F9A0(2, scene->turn, enemy, TRUE);
        }
        break;
    default:
        GameState_ClearLockFlags(scene->gs, 3);
        scene->active = TRUE;
        return VAULT_STATE_TURN;
    }
    return SCENE_NO_CHANGE;
}

// 0x0804ECB4
s32 Sub_0804ECB4(struct VaultScene *scene)
{
    switch (scene->step)
    {
    case 0:
        scene->active = FALSE;
        if (++scene->timer > 50)
            return VAULT_STATE_LEAVE;
        break;
    }
    return SCENE_NO_CHANGE;
}

// 0x0804ECFC
s32 Sub_0804ECFC(struct VaultScene *scene)
{
    scene->active = FALSE;
    switch (scene->step)
    {
    case 0:
        if (!Sub_08019B88())
        {
            Sub_08010E20(scene->gs);
            Sub_08019084(-1, -2, 0, 16, 0);
            Sub_08017780(scene->gs);
            GameState_SetLockFlags(scene->gs, 3);
            scene->step++;
        }
        break;
    case 1:
        if (!Sub_08019B88())
        {
            Sub_08050110(scene->gs);
            scene->step++;
        }
        break;
    }
    return SCENE_NO_CHANGE;
}

// 0x0804ED80
void Sub_0804ED80(struct VaultScene *scene)
{
    struct SpriteTemplate tpl = {3, 1, 5};
    struct SpriteObj *left;
    struct SpriteObj *right;
    u32 palette = Sub_08012810(151);
    u16 tileNum;

    Sub_08019BF8(gUnk_082F4200[gUnk_0203600C.index], palette * 16 + 0x100, 16, 2);
    tpl.paletteNum = palette;
    left = CREATE_SPRITE(&tpl, -8, 82, 150);
    right = CREATE_SPRITE(&tpl, 56, 82, 150);
    scene->walls[0] = left;
    scene->walls[1] = right;
    tileNum = Sub_080065D0(OBJ_TILES_FIRST, OBJ_TILES_COUNT, 0x80);
    left->oam.bits.tileNum = tileNum;
    right->oam.bits.tileNum = tileNum + 0x40;
    left->tileNum = left->oam.bits.tileNum;
    right->tileNum = right->oam.bits.tileNum;
    left->tileCount = 0x40;
    right->tileCount = 0x40;
    Dma_RequestCopy(scene->tiles, OBJ_TILE_ADDR(tileNum), 0x1000, DMA_REQUEST_32BIT);
}

// 0x0804EE74 (draw the wall around the panel into sprite tiles)
#ifdef NON_MATCHING
// Only the second drawing loop differs (register allocation of the tile offsets).
void Sub_0804EE74(struct VaultScene *scene)
{
    struct MapOffset origin = gUnk_0203600C.pos;
    struct MapOffset pos;
    const u8 *tiles;
    s32 width = 4;
    s32 half = 0x800; // the second 32x32 tile block
    s32 i, j;

    origin.x -= 64;
    origin.y -= 24;
    GameState_GetMap(scene->gs);
    tiles = (const u8 *)(VRAM + (Sub_0800D79C(scene->gs, 0, 0) << 14));
    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < 4; j++)
        {
            pos.x = origin.x + j * 16;
            pos.y = origin.y + i * 16;
            Sub_08016150(scene->gs->mapSize, tiles, &pos,
                         &scene->tiles[0][i * 2 * 0x100 + j * 0x40], &scene->tiles[0][i * 2 * 0x100 + j * 0x40 + 0x20],
                         &scene->tiles[0][(i * 2 + 1) * 0x100 + j * 0x40], &scene->tiles[0][(i * 2 + 1) * 0x100 + (j * 0x40 + 0x20)]);
        }
    }
    for (i = 0; i < 4; i++)
    {
        for (j = 0; j < width / 2; j++)
        {
            pos.x = origin.x + 64 + j * 16;
            pos.y = origin.y + i * 16;
            Sub_08016150(scene->gs->mapSize, tiles, &pos,
                         &scene->tiles[1][i * 2 * 0x100 + j * 0x40], &scene->tiles[1][i * 2 * 0x100 + j * 0x40 + 0x20],
                         &scene->tiles[0][(i * 2 + 1) * 0x100 + (j * 0x40 + half)],
                         &scene->tiles[0][(i * 2 + 1) * 0x100 + (j * 0x40 + 0x20 + half)]);
        }
    }
    for (j = 0; j < 8; j++)
    {
        CpuSet(gUnk_082F425C[1], &scene->tiles[0][j * 0x20], CPU_SET_32BIT | 8);
        CpuSet(gUnk_082F425C[4], &scene->tiles[0][0x700 + j * 0x20], CPU_SET_32BIT | 8);
    }
    for (j = 0; j < width; j++)
    {
        CpuSet(gUnk_082F425C[1], &scene->tiles[1][j * 0x20], CPU_SET_32BIT | 8);
        CpuSet(gUnk_082F425C[4], &scene->tiles[1][0x700 + j * 0x20], CPU_SET_32BIT | 8);
    }
    for (i = 0; i < 8; i++)
    {
        CpuSet(gUnk_082F425C[6], &scene->tiles[0][i * 0x100], CPU_SET_32BIT | 8);
        CpuSet(gUnk_082F425C[7], &scene->tiles[0][i * 0x100 + (half + width * 0x20)], CPU_SET_32BIT | 8);
    }
    CpuSet(gUnk_082F425C[0], &scene->tiles[0][0], CPU_SET_32BIT | 8);
    CpuSet(gUnk_082F425C[3], &scene->tiles[0][0x700], CPU_SET_32BIT | 8);
    CpuSet(gUnk_082F425C[2], &scene->tiles[1][width * 0x20], CPU_SET_32BIT | 8);
    CpuSet(gUnk_082F425C[5], &scene->tiles[1][0x700 + width * 0x20], CPU_SET_32BIT | 8);
}
#endif
