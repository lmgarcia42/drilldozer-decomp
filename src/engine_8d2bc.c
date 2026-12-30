#include "engine_8d2bc.h"

#define MAP_BOSS_FIRST      0x97
#define MAP_BOSS_LAST       0x98

#define SOUND_ORBS_SPIN     0x30

#define REG_OFFSET_DISPCNT  0x00
#define REG_OFFSET_WIN0H    0x40
#define REG_OFFSET_WIN0V    0x44
#define REG_OFFSET_WININ    0x48
#define REG_OFFSET_WINOUT   0x4A
#define DISPCNT_WIN0_ON     0x2000

#define WIPE_SPEED          8
#define WIPE_END            0xEF

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void CpuFastSet(const void *src, void *dst, u32 control);
extern void Sub_0800CAC4(struct GameState *gs, u8 bg, u8 priority, const void *tiles, u16 size, u8 screenSize, u8 charBase, u8 mapBase);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern u8 Sub_08019B88(void);                                               // Is a fade running
extern void Sub_08067984(struct GameState *gs, struct MapOffset *pos, struct MapOffset *out, s32 addExtra);
extern void Sub_080679DC(struct MapOffset *pos, u16 *dst, u16 *src, u16 srcWidth, u16 srcHeight);
extern struct SpriteObj *Sub_080910A4(s32 arg0, s16 x, s16 y);
extern void Sub_0809110C(struct SpriteObj *sprite);
extern void Sub_08091118(struct GameState *gs, struct SpriteObj *sprite, s16 x, s16 y, s32 arg4);
extern void Sub_08091144(struct SpriteObj *sprite, s32 arg1);
extern void Sub_080913F8(s16 x, s16 y);

// 0x0808D2BC
void Sub_0808D2BC(struct GameState *gs)
{
    s32 map = GameState_GetMap(gs);

    if (map == MAP_BOSS_FIRST || map == MAP_BOSS_LAST
     || map == 0x4C || map == 0x4D || map == 0x4E || map == 0x4F || map == 0x50)
    {
        GameState_SetMap(gs, MAP_BOSS_FIRST);
        GameState_SetEntrance(gs, 0);
        GameFlag_Clear(gs, 100);
        GameVar_Set(gs, 0, 0);
        GameVar_Set(gs, 1, 0);
        GameVar_Set(gs, 2, 0);
        GameVar_Set(gs, 5, 0);
        GameVar_Set(gs, 6, 0);
    }
}

// 0x0808D330
bool32 Sub_0808D330(s32 map)
{
    if (map == MAP_BOSS_LAST
     || map == 0x4C || map == 0x4D || map == 0x4E || map == 0x4F || map == 0x50)
        return TRUE;
    return FALSE;
}

// 0x0808D354
void Sub_0808D354(struct Enemy *enemy, u32 mode)
{
    struct BgBoss *boss = ENEMY_WORK(enemy, BgBoss);

    ENEMY_STEP(enemy) = mode;
    ENEMY_PHASE(enemy) = 0;
    boss->step = 0;
    boss->subStep = 0;
}

// 0x0808D370
u32 Sub_0808D370(struct Enemy *enemy)
{
    return ENEMY_STEP(enemy);
}

// 0x0808D378
bool32 Sub_0808D378(struct Enemy *enemy)
{
    struct BgBoss *boss;

    if (enemy == NULL)
        return TRUE;

    boss = ENEMY_WORK(enemy, BgBoss);
    switch (boss->pose)
    {
    case BG_BOSS_POSE_1:
    case BG_BOSS_POSE_2:
    case BG_BOSS_POSE_4:
        return TRUE;
    case BG_BOSS_POSE_0:
    case BG_BOSS_POSE_3:
        break;
    }
    return FALSE;
}

// 0x0808D3B4
s32 Sub_0808D3B4(struct Enemy *enemy, struct BgBoss *boss)
{
    s32 percent = boss->core->hitPoints * 100 / boss->core->maxHitPoints;

    if (percent >= 75)
        return 1;
    if (percent >= 50)
        return 2;
    if (percent >= 25)
        return 3;
    return 4;
}

// 0x0808D3F0
void Sub_0808D3F0(struct Enemy *enemy, struct MapOffset *out)
{
    struct BgBoss *boss = ENEMY_WORK(gUnk_0203916C, BgBoss);

    out->x = enemy->pos.x + boss->bodyPos.x - 48;
    out->y = enemy->pos.y + boss->bodyPos.y - 88;
}

// 0x0808D418
void Sub_0808D418(struct Enemy *enemy, s16 *x, s16 *y)
{
    struct BgBoss *boss = ENEMY_WORK(gUnk_0203916C, BgBoss);

    *x = enemy->pos.x + boss->bodyPos.x - 40;
    *y = enemy->pos.y + boss->bodyPos.y + 24;
}

// 0x0808D440
void Sub_0808D440(struct Enemy *enemy, struct MapOffset *out)
{
    struct BgBoss *boss = ENEMY_WORK(gUnk_0203916C, BgBoss);

    out->x = enemy->pos.x + boss->bodyPos.x;
    out->y = enemy->pos.y + boss->bodyPos.y;
}

// 0x0808D464
void Sub_0808D464(struct GameState *gs, u8 blockId)
{
    struct MapRect rect;

    Sub_0800E014(gs, &rect);
    rect.left -= 64;
    rect.right += 64;
    rect.top = 128;
    rect.bottom = 304;
    Sub_0800FAA8(gs, &rect, blockId);
}

// 0x0808D4A0
void Sub_0808D4A0(u16 typeId)
{
    s32 pos = 0;
    struct Enemy *enemy;

    while (TRUE)
    {
        enemy = Sub_0801BC0C(&pos, typeId);
        if (enemy != NULL)
            Sub_0801B1C4(enemy);
        else
            break;
    }
}

// 0x0808D4C8
u16 Sub_0808D4C8(u16 tileCount)
{
    return Sub_080065D0(412, 612, tileCount);
}

// 0x0808D4E4
void Sub_0808D4E4(struct Enemy *enemy, struct BgBoss *boss)
{
    s32 i;
    s32 palette;

    Sub_0800CAC4(enemy->gs, BG_BOSS_BG, 1, gUnk_083B4D20, 0x5800, 0, 1, 29);
    Bg_LoadTiles(BG_BOSS_BG, gUnk_083BA520, 0xC00, 0x2C0);
    Bg_LoadTiles(BG_BOSS_BG, gUnk_083BE3A0, 0xA0, 0x320);
    Sub_08018E94(gUnk_083B4C40, 0x70, 0x80);

    for (i = 0; i < BG_BOSS_MAP_TILES; i++)
    {
        palette = 7 << 12;
        boss->maps[0][i] = (gUnk_083BEC40[i] & 0x3FF) | ((gUnk_083BEC40[i] & 0xF000) + palette);
        boss->maps[1][i] = ((gUnk_083BF440[i] & 0x3FF) + 0x2C0) | ((gUnk_083BF440[i] & 0xF000) + palette);
        boss->maps[2][i] = (gUnk_083BFC40[i] & 0x3FF) | ((gUnk_083BFC40[i] & 0xF000) + palette);
        boss->maps[3][i] = ((gUnk_083C0440[i] & 0x3FF) + 0x320) | ((gUnk_083C0440[i] & 0xF000) + palette);
    }
}

// 0x0808D5F4
bool32 Sub_0808D5F4(struct BgBossView *view)
{
    u8 x;

    switch (view->step)
    {
    case 0:
        Bg_ChangeX(BG_BOSS_BG, 0, 0);
        Gfx_SetDispReg(REG_OFFSET_WININ, 0x3F);
        Gfx_SetDispReg(REG_OFFSET_WINOUT, 0x37);
        Gfx_SetDispRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
        Gfx_SetDispReg(REG_OFFSET_WIN0H, 0);
        Gfx_SetDispReg(REG_OFFSET_WIN0V, 0x9F);
        view->timer = 0;
        view->step++;
        break;
    case 1:
        view->timer++;
        if (view->timer < 0)
            x = 0;
        else
            x = view->timer * WIPE_SPEED;
        Gfx_SetDispReg(REG_OFFSET_WIN0H, x);
        if (x >= WIPE_END)
        {
            Gfx_SetDispReg(REG_OFFSET_WININ, 0x3F);
            Gfx_SetDispReg(REG_OFFSET_WINOUT, 0x3F);
            Gfx_ClearDispRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
            view->timer = 0;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// 0x0808D68C
bool32 Sub_0808D68C(struct BgBossView *view)
{
    u8 x;

    switch (view->step)
    {
    case 0:
        if (Bg_GetX(BG_BOSS_BG) & 0xF)
            break;
        view->timer = 0;
        view->step++;
    case 1:
        if (++view->timer > 10)
        {
            Gfx_SetDispReg(REG_OFFSET_WININ, 0x3F);
            Gfx_SetDispReg(REG_OFFSET_WINOUT, 0x37);
            Gfx_SetDispRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
            Gfx_SetDispReg(REG_OFFSET_WIN0H, WIPE_END);
            Gfx_SetDispReg(REG_OFFSET_WIN0V, 0x9F);
            view->timer = -5;
            view->step++;
        }
        break;
    case 2:
        view->timer++;
        if (view->timer < 0)
            x = 0;
        else
            x = view->timer * WIPE_SPEED;
        Gfx_SetDispReg(REG_OFFSET_WIN0H, (x << 8) | WIPE_END);
        if (x >= WIPE_END)
        {
            Gfx_SetDispReg(REG_OFFSET_WININ, 0x3F);
            Gfx_SetDispReg(REG_OFFSET_WINOUT, 0x3F);
            Gfx_ClearDispRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
            view->timer = 0;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// 0x0808D74C
void Sub_0808D74C(struct BgBossView *view, s32 kind)
{
    s32 offset = 0;

    if (kind == 3)
        offset = 0x600;

    if (++view->frameTimer > 2)
    {
        view->frameTimer = 0;
        if (++view->timer > 2)
            view->timer = 0;
        Bg_LoadTiles(BG_BOSS_BG, gUnk_083BA520 + (offset + view->timer * 0x200), 0x200, 0x2C0);
    }
}

// 0x0808D798
void Sub_0808D798(struct BgBossView *view)
{
    u8 frame;

    if (!Sub_08019B88())
    {
        if (++view->paletteTimer >= 20)
            view->paletteTimer = 0;
        frame = view->paletteTimer / 5;
        Sub_08018E94(gUnk_083B4C40 + gUnk_083C0D56[frame] * 0x20, 0x80, 0x20);
    }
}

// 0x0808D7E8
void Sub_0808D7E8(struct BgBossView *view, s32 state)
{
    view->prevState = view->state;
    view->state = state;
    view->step = 0;
    view->timer = 0;
    view->frameTimer = 0;

    if (view->prevState == BG_VIEW_WIPE_IN || view->prevState == BG_VIEW_WIPE_OUT)
    {
        Gfx_SetDispReg(REG_OFFSET_WININ, 0x3F);
        Gfx_SetDispReg(REG_OFFSET_WINOUT, 0x3F);
        Gfx_ClearDispRegBits(REG_OFFSET_DISPCNT, DISPCNT_WIN0_ON);
    }
}

// 0x0808D820
void Sub_0808D820(struct Enemy *enemy, struct BgBoss *boss, s32 addExtra)
{
    struct MapOffset pos;
    struct MapOffset scroll;

    boss->view->bobTimer++;
    if (boss->view->bobTimer / 4 >= 14)
        boss->view->bobTimer = 0;
    if (boss->view->bobTimer % 4 == 0)
        boss->bodyPos.y += gUnk_083C0D48[boss->view->bobTimer / 4];

    Sub_0808D3F0(enemy, &pos);
    Sub_08067984(enemy->gs, &pos, &scroll, addExtra);

    switch (boss->view->state)
    {
    case BG_VIEW_HIDDEN:
        CPU_FILL_16(0, boss->tilemap, BG_BOSS_MAP_SIZE);
        break;
    case BG_VIEW_1:
        Sub_080679DC(&scroll, boss->tilemap, boss->maps[0], 32, 32);
        Bg_ChangeX(BG_BOSS_BG, scroll.x << 8, 0);
        Bg_ChangeY(BG_BOSS_BG, scroll.y << 8, 0);
        break;
    case BG_VIEW_2:
        Sub_0808D798(boss->view);
        Sub_080679DC(&scroll, boss->tilemap, boss->maps[2], 32, 32);
        Bg_ChangeX(BG_BOSS_BG, scroll.x << 8, 0);
        Bg_ChangeY(BG_BOSS_BG, scroll.y << 8, 0);
        break;
    case BG_VIEW_3:
        Sub_080679DC(&scroll, boss->tilemap, boss->maps[1], 32, 32);
        Bg_ChangeX(BG_BOSS_BG, scroll.x << 8, 0);
        Bg_ChangeY(BG_BOSS_BG, scroll.y << 8, 0);
        Sub_0808D74C(boss->view, 2);
        break;
    case BG_VIEW_4:
        Sub_080679DC(&scroll, boss->tilemap, boss->maps[1], 32, 32);
        Bg_ChangeX(BG_BOSS_BG, scroll.x << 8, 0);
        Bg_ChangeY(BG_BOSS_BG, scroll.y << 8, 0);
        Sub_0808D74C(boss->view, 3);
        break;
    case BG_VIEW_WIPE_IN:
        CpuSet(boss->maps[3], boss->tilemap, BG_BOSS_MAP_SIZE / 2);
        if (Sub_0808D5F4(boss->view))
            Sub_0808D7E8(boss->view, BG_VIEW_FLAT);
    case BG_VIEW_FLAT:
        Bg_ChangeX(BG_BOSS_BG, 0x800, 2);
        Bg_ChangeY(BG_BOSS_BG, 0, 0);
        break;
    case BG_VIEW_WIPE_OUT:
        CpuFastSet(boss->maps[3], boss->tilemap, BG_BOSS_MAP_SIZE / 4);
        if (Sub_0808D68C(boss->view))
        {
            CPU_FILL_16(0, boss->tilemap, BG_BOSS_MAP_SIZE);
            Sub_0808D7E8(boss->view, BG_VIEW_HIDDEN);
        }
        Bg_ChangeX(BG_BOSS_BG, 0x800, 2);
        Bg_ChangeY(BG_BOSS_BG, 0, 0);
        break;
    }

    Bg_CopyToTilemapRect(BG_BOSS_BG, boss->tilemap, 0, 0, 32, 32);
    Bg_CopyTilemapBufferToVram(BG_BOSS_BG);
    Bg_ShowAndSync(BG_BOSS_BG);
}

// 0x0808DA38
struct BgBossGfx *Sub_0808DA38(void)
{
    struct BgBoss *boss = ENEMY_WORK(gUnk_0203916C, BgBoss);

    return boss->gfx;
}

// 0x0808DA48
void Sub_0808DA48(struct Enemy *enemy, struct BgBoss *boss)
{
    struct BgBossGfx *gfx = boss->gfx;
    u8 *vram = (u8 *)Sprite_GetTileBase();

    if (Sub_0808D378(enemy))
    {
        Sprite_QueueTileCopy(gUnk_083BD520, vram + gfx->closedTileC * 32, 0x600);
        Sprite_QueueTileCopy(gUnk_083BDB20, vram + gfx->closedTileE * 32, 0x80);
        Sprite_QueueTileCopy(gUnk_083BEA40, vram + gfx->closedTileA * 32, 0x200);
        Sprite_QueueTileCopy(gUnk_083BE440, vram + gfx->tile12 * 32, 0x600);
    }
    else
    {
        Sprite_QueueTileCopy(gUnk_083BB120, vram + gfx->openTile * 32, 0x600);
        Sprite_QueueTileCopy(gUnk_083BB720, vram + gfx->openTile * 32 + 0x600, 0x600);
        Sprite_QueueTileCopy(gUnk_083BE440, vram + gfx->tile12 * 32, 0x600);
    }
}

// 0x0808DAF4
void Sub_0808DAF4(struct Enemy *enemy, struct BgBoss *boss)
{
    struct BgBossGfx *gfx = boss->gfx;
    u8 *vram = (u8 *)Sprite_GetTileBase();

    gfx->glowTimer = 0;
    gfx->tile06 = Sub_0808D4C8(0x40);
    Sprite_QueueTileCopy(gUnk_083BDBA0, vram + gfx->tile06 * 32, 0x800);
    gfx->bodyTile = Sub_0808D4C8(0x60);
    gfx->closedTileC = gfx->bodyTile;
    gfx->closedTileE = gfx->closedTileC + 0x30;
    gfx->closedTileA = gfx->closedTileC + 0x40;
    gfx->tile12 = Sub_0808D4C8(0x30);
    gfx->openTile = gfx->bodyTile;
    Sub_0808DA48(enemy, boss);
    gfx->palette3D = Sub_08012810(0x3D);
    gfx->palette55 = Sub_08012810(0x55);
    gfx->palette56 = Sub_08012810(0x56);
    gfx->palette58 = Sub_08012810(0x58);
}

// 0x0808DB7C
void Sub_0808DB7C(struct Enemy *enemy, struct BgBoss *boss)
{
    struct BgBossGfx *gfx = boss->gfx;

    Sub_080066B8(gfx->tile06, 0x40);
    Sub_080066B8(gfx->bodyTile, 0x60);
    Sub_080066B8(gfx->tile12, 0x30);
}

// 0x0808DBA0
void Sub_0808DBA0(struct Enemy *enemy, struct BgBoss *boss)
{
    struct BgBossGfx *gfx = boss->gfx;

    if (++gfx->glowTimer > 5)
        gfx->glowTimer = 0;

    if (gfx->glowTimer & 2)
        Sub_08018E94(gUnk_08234EAC, gfx->palette3D * 16 + 0x100, 0x20);
    else
        Sub_08018E94(gUnk_08234ECC, gfx->palette3D * 16 + 0x100, 0x20);

    switch (boss->glow)
    {
    case 0:
        break;
    case 1:
        Sub_08018E94(gUnk_083C0D5C[gfx->glowTimer / 2], gfx->palette58 * 16 + 0x100, 0x20);
        break;
    case 2:
        Sub_08018E94(gUnk_082351EC, gfx->palette58 * 16 + 0x100, 0x20);
        boss->glow = 0;
        break;
    }
}

// 0x0808DC4C
void Sub_0808DC4C(struct Enemy *enemy, struct BgBossArm *arm)
{
    arm->sprite = Sub_0801AF9C(enemy, 3);
    arm->sprite->oam.bits.paletteNum = Sub_080128C8(0x35);
    Sprite_AllocTiles((struct Sprite *)arm->sprite, gUnk_083C0E34, 0x40, 412, 612);
    SpriteAnim_Start(arm->sprite, 0, 0);
    arm->sprite->hidden = TRUE;
}

// 0x0808DCA0
void Sub_0808DCA0(struct Enemy *enemy, struct BgBossArm *arm)
{
    arm->anim = 0;
    Sub_0808DC4C(enemy, arm);
    arm->getPos = Sub_0808D418;
    SpriteAnimOffset_ApplyFrame(arm->sprite, gUnk_083C0E28[arm->anim], 0);
}

// 0x0808DCD4
void Sub_0808DCD4(struct Enemy *enemy, struct BgBossArm *arm)
{
    arm->getPos(enemy, &arm->sprite->x, &arm->sprite->y);
    if (arm->anim != 0)
        arm->sprite->hidden = FALSE;
    else
        arm->sprite->hidden = TRUE;
    SpriteAnimOffset_Update(arm->sprite, gUnk_083C0E28[arm->anim], 0);
}

// 0x0808DD14
void Sub_0808DD14(struct Enemy *enemy, struct BgBossArm *arm)
{
    Sub_0801BF48(&arm->savedAnim, arm->sprite);
    Sub_0801B064(arm->sprite);
}

// 0x0808DD30
void Sub_0808DD30(struct Enemy *enemy, struct BgBossArm *arm)
{
    Sub_0808DC4C(enemy, arm);
    Sub_0801BF58(&arm->savedAnim, arm->sprite);
    SpriteAnimOffset_ApplyFrame(arm->sprite, gUnk_083C0E28[arm->anim], 0);
    arm->getPos(enemy, &arm->sprite->x, &arm->sprite->y);
    if (arm->anim != 0)
        arm->sprite->hidden = FALSE;
    else
        arm->sprite->hidden = TRUE;
}

// 0x0808DD84
bool32 Sub_0808DD84(struct Enemy *enemy, struct BgBossArm *arm)
{
    if (arm->sprite->anim.event == ANIM_EVENT_END)
        return TRUE;
    return FALSE;
}

// 0x0808DD98
void Sub_0808DD98(struct BgBossArm *arm, s32 anim)
{
    arm->prevAnim = arm->anim;
    arm->anim = anim;
    SpriteAnim_Start(arm->sprite, 0, 0);
}

// 0x0808DDB0
void Sub_0808DDB0(struct Enemy *enemy, struct BgBossArm *arm)
{
    Sub_0801B064(arm->sprite);
}

// 0x0808DDBC
void Sub_0808DDBC(struct Enemy *enemy, struct BgBoss *boss)
{
    s32 i;

    boss->orbs->shakeTimer = 0;
    boss->orbs->state = ORBS_FRONT;
    boss->orbs->prevState = ORBS_HIDDEN;
    boss->glow = 0;

    for (i = 0; i < BG_BOSS_ORB_COUNT; i++)
    {
        boss->orbs->sprites[i] = Sub_080910A4(0, enemy->pos.x, enemy->pos.y);
        boss->orbs->sprites[i]->x = enemy->pos.x + gUnk_083C0CA0[i].x;
        boss->orbs->sprites[i]->y = enemy->pos.y + gUnk_083C0CA0[i].y;
        SpriteAnim_Start(boss->orbs->sprites[i], 0, 0);
        Sub_08091144(boss->orbs->sprites[i], 0);
        boss->orbs->sprites[i]->hidden = TRUE;
    }
}

// 0x0808DE48
void Sub_0808DE48(struct Enemy *enemy, struct BgBoss *boss, s16 x, s16 y)
{
    s32 i;
    s16 orbX;
    s16 orbY;

    for (i = 0; i < BG_BOSS_ORB_COUNT; i++)
    {
        boss->orbs->sprites[i]->hidden = FALSE;
        boss->orbs->sprites[i]->anim.hFlip = FALSE;
        orbX = x + Sin(boss->orbs->angle + i * 25, 40);
        boss->orbs->sprites[i]->x = orbX;
        orbY = y + Cos(boss->orbs->angle + i * 25, 64);
        boss->orbs->sprites[i]->y = orbY;
        Sub_08091118(enemy->gs, boss->orbs->sprites[i], orbX, orbY, 0);
    }
}

// 0x0808DF0C
void Sub_0808DF0C(struct Enemy *enemy, struct BgBoss *boss)
{
    s32 i;
    s16 x;
    s16 y;
    s16 orbX;
    s16 orbY;

    boss->orbs->shakeTimer++;
    if (boss->orbs->shakeTimer >= 48)
        boss->orbs->shakeTimer = 0;

    x = enemy->pos.x + (gUnk_083C0CC8[boss->orbs->shakeTimer / 4].x + boss->orbsPos.x);
    y = enemy->pos.y + (gUnk_083C0CC8[boss->orbs->shakeTimer / 4].y + boss->orbsPos.y);

    switch (boss->orbs->state)
    {
    case ORBS_HIDDEN:
        for (i = 0; i < BG_BOSS_ORB_COUNT; i++)
            boss->orbs->sprites[i]->hidden = TRUE;
        break;
    case ORBS_FRONT:
        for (i = 0; i < BG_BOSS_ORB_COUNT; i++)
        {
            boss->orbs->sprites[i]->hidden = FALSE;
            boss->orbs->sprites[i]->anim.hFlip = FALSE;
            orbX = boss->orbs->sprites[i]->x = x + gUnk_083C0CA0[i].x;
            orbY = boss->orbs->sprites[i]->y = y + gUnk_083C0CA0[i].y;
            Sub_08091118(enemy->gs, boss->orbs->sprites[i], orbX, orbY, 0);
        }
        break;
    case ORBS_BACK_START:
        boss->orbs->burst = TRUE;
        boss->orbs->state = ORBS_BACK;
    case ORBS_BACK:
        for (i = 0; i < BG_BOSS_ORB_COUNT; i++)
        {
            boss->orbs->sprites[i]->hidden = FALSE;
            boss->orbs->sprites[i]->anim.hFlip = TRUE;
            orbX = boss->orbs->sprites[i]->x = x + gUnk_083C0CA0[i].x;
            orbY = boss->orbs->sprites[i]->y = y + gUnk_083C0CA0[i].y;
            Sub_08091118(enemy->gs, boss->orbs->sprites[i], orbX, orbY, 0);
            if (boss->orbs->burst)
                Sub_080913F8(orbX, orbY);
        }
        break;
    case ORBS_SPIN_START:
        Sub_08029E54(SOUND_ORBS_SPIN);
        boss->orbs->angle = 0;
        Sub_0808DE48(enemy, boss, x, y);
        boss->orbs->state = ORBS_SPIN;
        break;
    case ORBS_SPIN:
        boss->orbs->angle += 2;
        Sub_0808DE48(enemy, boss, x, y);
        break;
    }

    boss->orbs->burst = FALSE;
}

// 0x0808E100
void Sub_0808E100(struct Enemy *enemy, struct BgBoss *boss)
{
    s32 i;

    for (i = 0; i < BG_BOSS_ORB_COUNT; i++)
    {
        Sub_0801BF48(&boss->orbs->savedAnims[i], boss->orbs->sprites[i]);
        Sub_0809110C(boss->orbs->sprites[i]);
    }
}

// 0x0808E134
void Sub_0808E134(struct Enemy *enemy, struct BgBoss *boss)
{
    s32 i;

    for (i = 0; i < BG_BOSS_ORB_COUNT; i++)
    {
        Sub_0801BF48(&boss->orbs->savedAnims[i], boss->orbs->sprites[i]);
        Sub_0809110C(boss->orbs->sprites[i]);
    }
}

// 0x0808E168
void Sub_0808E168(struct Enemy *enemy, struct BgBoss *boss)
{
    s32 i;

    for (i = 0; i < BG_BOSS_ORB_COUNT; i++)
    {
        boss->orbs->sprites[i] = Sub_080910A4(0, enemy->pos.x, enemy->pos.y);
        boss->orbs->sprites[i]->x = enemy->pos.x + gUnk_083C0CA0[i].x;
        boss->orbs->sprites[i]->y = enemy->pos.y + gUnk_083C0CA0[i].y;
        Sub_0801BF58(&boss->orbs->savedAnims[i], boss->orbs->sprites[i]);
    }
    Sub_0808DF0C(enemy, boss);
}

// 0x0808E1DC
void Sub_0808E1DC(struct Enemy *enemy, u32 state)
{
    struct BgBoss *boss = ENEMY_WORK(enemy, BgBoss);

    boss->orbs->prevState = boss->orbs->state;
    boss->orbs->state = state;
}

// 0x0808E1EC
void Sub_0808E1EC(struct Enemy *enemy, struct BgBoss *boss)
{
    struct MapOffset pos;

    if (boss->smokeTimer != 0)
    {
        boss->smokeTimer--;
        if (boss->smokeTimer & 1)
        {
            Sub_0808D440(enemy, &pos);
            Sub_080913F8(gUnk_083C0D08[boss->smokeTimer / 2].x * boss->smokeSide + pos.x,
                         pos.y + gUnk_083C0D08[boss->smokeTimer / 2].y + 16);
        }
    }
}

// 0x0808E24C
void Sub_0808E24C(struct Enemy *enemy, s32 side)
{
    struct BgBoss *boss = ENEMY_WORK(enemy, BgBoss);

    boss->smokeTimer = 8;
    if (side == 2)
        boss->smokeSide = -1;
    else
        boss->smokeSide = 1;
}
