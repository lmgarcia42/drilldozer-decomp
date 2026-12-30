#include "engine_8f364.h"
#include "engine_7eb3c.h"

#define SOUND_CORE_HIT      0x71
#define SOUND_CORE_DESTROY  0x8F

#define ENEMY_TYPE_SHOT     0x12E
#define ENEMY_TYPE_SIDE_A   0x12F
#define ENEMY_TYPE_SIDE_B   0x130
#define ENEMY_TYPE_CORE     0x131

#define CORE_FLAGS          0x4C                // ENEMY_CLASS_*, off while the core is disabled
#define CORE_INVINCIBLE     0xFFFF
#define CORE_WARP_TIME      40
#define CORE_MAX_DAMAGE     20                  // closes after that

#define KNOCKBACK_SPEED     0x30000
#define KNOCKBACK_TIME      60

#define SPRITE_PRIORITY     0x96

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_0801199C(struct GameState *gs, s32 direction);
extern void Sub_080119B4(struct GameState *gs, u32 val);
extern void Sub_08012BE4(struct MapRect *rect, s16 dx, s16 dy);
extern bool32 Sub_08012D04(const struct MapRect *rect, s16 x, s16 y);
extern s32 Sub_080175B8(struct GameState *gs);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_080323E8(struct GameState *gs, const struct EnemyVec *speed);
extern bool32 Sub_080561FC(struct Enemy *enemy);
extern s32 Sub_080562A8(struct Enemy *enemy);
extern void Sub_080750A0(struct GameState *gs, s32 dir);
extern u8 Sub_0807DA84(struct GameState *gs, s32 maxHp);
extern void Sub_0807DC90(u8 id, s32 oldHp, s32 newHp);
extern struct Enemy *Sub_0809115C(struct Enemy *boss, struct MapOffset *offset, u32 typeId, s32 x, s32 y);
extern void Sub_08091330(struct Enemy *side, s32 anim);
extern void Sub_0809D244(struct CoreSprites *sprites, const struct MapOffset *pos, u32 priority, u32 arg3);
extern void Sub_0809D400(struct CoreSprites *sprites);
extern void Sub_0809D43C(struct CoreSprites *sprites);
extern void Sub_0809D478(struct CoreSprites *sprites, const struct MapOffset *pos, u32 priority);
extern void Sub_0809D508(struct CoreSprites *sprites, struct GameState *gs, const struct MapOffset *pos);
extern void Sub_0809D65C(struct CoreSprites *sprites, u32 arg1);
extern void Sub_0809D750(struct CoreSprites *sprites, const struct MapOffset *pos);
extern void Sub_0809D788(struct CoreSprites *sprites, u32 direction);
extern void Sub_0809D7A4(struct CoreSprites *sprites, u32 anim);
extern void Sub_0809D808(struct CoreSprites *sprites, u32 arg1);
extern void Sub_0809D820(const struct MapOffset *pos);

// 0x0808F364
bool32 Sub_0808F364(struct Enemy *enemy, struct BgBoss *boss)
{
    const BgBossActionFunc *actions = gUnk_083C0DD4[ENEMY_STEP(enemy)];

    return actions[ENEMY_PHASE(enemy)](enemy, boss);
}

// 0x0808F38C
void Sub_0808F38C(struct Enemy *enemy)
{
    struct BgBoss *boss = ENEMY_WORK(enemy, BgBoss);
    s32 pose;

    Sub_0808D4A0(ENEMY_TYPE_SHOT);
    Sub_0807E4DC();
    boss->bodyPos.x = 0;
    boss->bodyPos.y = 0;
    boss->orbsPos.x = 0;
    boss->orbsPos.y = 0;
    /* FAKEMATCH: the original loads the pose before it clears orbsHurt */
    pose = BG_BOSS_POSE_1;
    boss->orbsHurt = FALSE;
    boss->pose = pose;
    Sub_0808D7E8(boss->view, BG_VIEW_1);
    Sub_0808E1DC(enemy, ORBS_HIDDEN);
    Sub_0808F924(boss->core, CORE_CMD_HIDE);
    Sub_0808F924(boss->core, CORE_CMD_DISABLE);
    Sub_0808DA48(enemy, boss);
    Sub_0808DD98(boss->arm, 0);
    Sub_08091330(boss->sides[0], 0);
    Sub_08091330(boss->sides[1], 0);
    Sub_0808D354(enemy, BG_BOSS_MODE_START);
}

// 0x0808F400
void Sub_0808F400(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BgBoss *boss = ENEMY_WORK(enemy, BgBoss);
    struct MapOffset pos;

    gUnk_0203916C = enemy;
    gUnk_02039170 = boss;
    ENEMY_PHASE(enemy) = 0;
    ENEMY_STEP(enemy) = BG_BOSS_MODE_START;
    enemy->spawnPos.x -= 48;
    enemy->pos.x -= 48;
    enemy->prevPos.x -= 48;

    boss->tilemap = AllocZeroed(BG_BOSS_MAP_SIZE);
    boss->maps[0] = AllocZeroed(BG_BOSS_MAP_SIZE);
    boss->maps[1] = AllocZeroed(BG_BOSS_MAP_SIZE);
    boss->maps[2] = AllocZeroed(BG_BOSS_MAP_SIZE);
    boss->maps[3] = AllocZeroed(BG_BOSS_MAP_SIZE);
    boss->arm = AllocZeroed(sizeof(struct BgBossArm));
    boss->orbs = AllocZeroed(sizeof(struct BgBossOrbs));
    boss->gfx = AllocZeroed(sizeof(struct BgBossGfx));
    boss->view = AllocZeroed(sizeof(struct BgBossView));

    boss->pose = BG_BOSS_POSE_0;
    boss->orbsPos.x = 192;
    boss->orbsPos.y = 0;
    boss->bodyPos.x = 192;
    boss->bodyPos.y = 0;
    boss->step = 0;
    boss->subStep = 0;
    boss->orbsHurt = FALSE;
    Sub_0808D4E4(enemy, boss);
    boss->view->state = BG_VIEW_HIDDEN;
    boss->view->prevState = BG_VIEW_HIDDEN;
    Sub_0808DAF4(enemy, boss);
    Sub_0808DDBC(enemy, boss);
    Sub_0808DCA0(enemy, boss->arm);

    pos = enemy->pos;
    boss->core = Sub_0808FF14(enemy->gs, enemy, pos.x + 120, pos.y);
    boss->sides[0] = Sub_0809115C(enemy, &boss->bodyPos, ENEMY_TYPE_SIDE_A, 30, -56);
    boss->sides[1] = Sub_0809115C(enemy, &boss->bodyPos, ENEMY_TYPE_SIDE_B, 24, 72);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 48, 72);
    Sub_08012C08(&enemy->drillRect, &pos, 48, 72);
    Sub_08012C08(&enemy->body, &pos, 48, 72);

    Sub_0808E1DC(enemy, ORBS_HIDDEN);
    Sub_0808F924(boss->core, CORE_CMD_HIDE);
    Sub_0808D7E8(boss->view, BG_VIEW_HIDDEN);
    Sub_0808DD98(boss->arm, 0);
    Sub_08091330(boss->sides[0], 0);
    Sub_08091330(boss->sides[1], 0);
}

// 0x0808F588
void Sub_0808F588(struct Enemy *enemy)
{
    struct BgBoss *boss = ENEMY_WORK(enemy, BgBoss);

    if (Sub_0808F364(enemy, boss))
    {
        Sub_0801B1C4(enemy);
    }
    else
    {
        Sub_0808D820(enemy, boss, 1);
        Sub_0808DF0C(enemy, boss);
        Sub_0808DCD4(enemy, boss->arm);
        Sub_0808E1EC(enemy, boss);
        Sub_0808DBA0(enemy, boss);
    }
}

// 0x0808F5D4
void Sub_0808F5D4(struct Enemy *enemy)
{
    struct BgBoss *boss = ENEMY_WORK(enemy, BgBoss);

    Sub_0801B1C4(boss->sides[0]);
    Sub_0801B1C4(boss->sides[1]);
    Sub_0808DB7C(enemy, boss);
    Sub_0808E100(enemy, boss);
    Sub_0801B1C4(boss->core);
    Sub_0808DDB0(enemy, boss->arm);
    Bg_HideAndSync(BG_BOSS_BG);
    Free(boss->maps[0]);
    Free(boss->maps[1]);
    Free(boss->maps[2]);
    Free(boss->maps[3]);
    Free(boss->tilemap);
    Free(boss->arm);
    Free(boss->orbs);
    Free(boss->gfx);
    Free(boss->view);
    gUnk_0203916C = NULL;
    gUnk_02039170 = NULL;
}

// 0x0808F65C
u32 Sub_0808F65C(struct Enemy *enemy, struct EnemyHit *hit)
{
    switch (Sub_0808D370(enemy))
    {
    case BG_BOSS_MODE_START:
    case BG_BOSS_MODE_1:
    case BG_BOSS_MODE_WAIT:
    case BG_BOSS_MODE_3:
    case BG_BOSS_MODE_DEAD:
        return 0;
    case BG_BOSS_MODE_4:
    case BG_BOSS_MODE_FIGHT:
    case BG_BOSS_MODE_6:
    case BG_BOSS_MODE_7:
        break;
    }

    Sub_0801C128(enemy, hit, 0);
    Sub_080561A4(enemy);
    Sub_0801199C(enemy->gs, 3);
    Sub_080119B4(enemy->gs, -1);
    Sub_080750A0(enemy->gs, 3);
    return 1;
}

// 0x0808F6D4
u32 Sub_0808F6D4(struct Enemy *enemy)
{
    return 0;
}

// 0x0808F6D8
bool32 Sub_0808F6D8(struct Enemy *enemy, struct MapRect *rect)
{
    struct BgBoss *boss = ENEMY_WORK(enemy, BgBoss);
    struct MapRect area;
    struct MapOffset pos;
    s32 i;

    switch (Sub_0808D370(enemy))
    {
    case BG_BOSS_MODE_START:
    case BG_BOSS_MODE_1:
    case BG_BOSS_MODE_WAIT:
    case BG_BOSS_MODE_3:
    case BG_BOSS_MODE_DEAD:
        return FALSE;
    case BG_BOSS_MODE_4:
    case BG_BOSS_MODE_FIGHT:
    case BG_BOSS_MODE_6:
    case BG_BOSS_MODE_7:
        break;
    }

    if (boss->orbsHurt == TRUE)
    {
        for (i = 0; i < BG_BOSS_ORB_COUNT; i++)
        {
            pos.x = boss->orbs->sprites[i]->x;
            pos.y = boss->orbs->sprites[i]->y;
            Sub_08012C08(&area, &pos, 10, 10);
            if (Sub_08012D78(&area, rect))
            {
                boss->touched = TRUE;
                enemy->hitByDrill = FALSE;
                return TRUE;
            }
        }
    }
    else
    {
        Sub_0808D3F0(enemy, &pos);
        for (i = 0; i < ARRAY_COUNT(gUnk_083C0D18); i++)
        {
            area = gUnk_083C0D18[i];
            Sub_08012BE4(&area, pos.x, pos.y);
            if (Sub_08012D78(&area, rect) == TRUE)
            {
                boss->touched = TRUE;
                enemy->hitByDrill = FALSE;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x0808F7EC
u32 Sub_0808F7EC(struct Enemy *enemy, struct DrillHit *hit)
{
    return 0;
}

// 0x0808F7F0
u32 Sub_0808F7F0(struct Enemy *enemy, struct DrillHit *hit)
{
    return 0;
}

// 0x0808F7F4
void Sub_0808F7F4(struct Enemy *enemy)
{
    struct BgBoss *boss = ENEMY_WORK(enemy, BgBoss);

    Sub_0808DB7C(enemy, boss);
    Sub_0808E134(enemy, boss);
    Sub_0808DD14(enemy, boss->arm);
}

// 0x0808F818
void Sub_0808F818(struct Enemy *enemy)
{
    struct BgBoss *boss = ENEMY_WORK(enemy, BgBoss);

    Sub_0808DAF4(enemy, boss);
    Sub_0808D4E4(enemy, boss);
    Sub_0808D820(enemy, boss, 0);
    Sub_0808E168(enemy, boss);
    Sub_0808DD30(enemy, boss->arm);
}

// 0x0808F850
s32 Sub_0808F850(struct Enemy *core)
{
    if (core->hitPoints == core->maxHitPoints)
        return 100;
    return core->hitPoints * 100 / core->maxHitPoints;
}

// 0x0808F87C
s32 Sub_0808F87C(struct Enemy *core)
{
    s32 percent;

    if (core->hitPoints == core->maxHitPoints)
        return 0;

    percent = core->hitPoints * 100 / core->maxHitPoints;
    if (percent >= 80)
        return 1;
    if (percent >= 45)
        return 2;
    return 3;
}

// 0x0808F8C0
s32 Sub_0808F8C0(struct Enemy *core)
{
    struct EnemyVec speed;

    switch (Sub_080175B8(core->gs))
    {
    case 2:
        speed.x.fixed = KNOCKBACK_SPEED;
        speed.y.fixed = 0;
        break;
    case 0:
        speed.x.fixed = 0;
        speed.y.fixed = KNOCKBACK_SPEED;
        break;
    case 1:
        speed.x.fixed = 0;
        speed.y.fixed = -KNOCKBACK_SPEED;
        break;
    default:
        speed.x.fixed = -KNOCKBACK_SPEED;
        speed.y.fixed = 0;
        break;
    }
    Sub_080561A4(core);
    Sub_08017780(core->gs);
    Sub_080323E8(core->gs, &speed);
    return KNOCKBACK_TIME;
}

// 0x0808F924
void Sub_0808F924(struct Enemy *core, u32 command)
{
    struct BgBossCore *work = ENEMY_WORK(core, BgBossCore);

    switch (command)
    {
    case CORE_CMD_HIDE:
        Sub_0809D7A4(&work->sprites, 4);
        work->hidden = TRUE;
        break;
    case CORE_CMD_SHOW:
        Sub_0809D7A4(&work->sprites, 5);
        work->hidden = FALSE;
        break;
    case CORE_CMD_DESTROY:
        Sub_08029E54(SOUND_CORE_DESTROY);
        Sub_0809D820(&core->pos);
        Sub_0809D7A4(&work->sprites, 4);
        work->hidden = TRUE;
        break;
    case CORE_CMD_ADD_HP_BAR:
        work->hpBar = Sub_0807DA84(core->gs, core->hitPoints);
        break;
    case CORE_CMD_FLASH:
        Sub_0809D750(&work->sprites, &core->pos);
        break;
    case CORE_CMD_ADD_MARKER:
        work->marker = Sub_0807FEF8(core->pos.x, core->pos.y, -1, 2);
        break;
    case CORE_CMD_REMOVE_MARKER:
        Sub_0807E4B4(work->marker);
        work->marker = NULL;
        break;
    case CORE_CMD_DISABLE:
        work->invincible = CORE_INVINCIBLE;
        core->flags &= ~CORE_FLAGS;
        break;
    case CORE_CMD_ENABLE:
        work->invincible = 0;
        core->flags |= CORE_FLAGS;
        break;
    case CORE_CMD_WARP:
        work->invincible = CORE_INVINCIBLE;
        work->state = CORE_WARP_START;
        work->hidden = FALSE;
        break;
    }
}

// 0x0808FA18
void Sub_0808FA18(struct Enemy *core, s16 dx, s16 dy)
{
    struct BgBossCore *work = ENEMY_WORK(core, BgBossCore);

    Sub_0801C258(core, dx, dy);
    core->prevPos = core->pos;
    if (work->marker != NULL)
    {
        work->marker->x = core->pos.x;
        work->marker->y = core->pos.y;
    }
    Sub_0807FF30(work->marker, 2);
}

// 0x0808FA50
void Sub_0808FA50(struct Enemy *core, s16 x, s16 y)
{
    s16 dx = x - core->pos.x;
    s16 dy = y - core->pos.y;

    Sub_0801C258(core, dx, dy);
    core->prevPos = core->pos;
}

// 0x0808FA7C
void Sub_0808FA7C(struct Enemy *core, s16 x, s16 y)
{
    Sub_0808FA50(core, x - 4, y);
}

// 0x0808FA98
bool32 Sub_0808FA98(struct Enemy *core)
{
    if (core->flags & CORE_FLAGS)
        return TRUE;
    return FALSE;
}

// 0x0808FAB0
void Sub_0808FAB0(struct Enemy *core, struct BgBossCore *work)
{
    s16 size = gUnk_083C0E6C[Sub_0808F87C(core)];

    Sub_08012C08(&core->hitRect, &core->pos, size, size);
    Sub_08012C08(&core->drillRect, &core->pos, size, size);
    Sub_08012C08(&core->body, &core->pos, size, size);
}

// 0x0808FAF8
void Sub_0808FAF8(struct Enemy *core, struct BgBossCore *work, struct MapOffset *out)
{
    struct MapOffset playerPos;
    struct MapRect rect;
    u32 i = (u16)((Random() >> 8) % 3);

    Sub_080117BC(core->gs, &playerPos);
    if (playerPos.y > 216)
        i += 2;

    // Not where the player is
    Sub_08012C08(&rect, &gUnk_083C0E70[i], 32, 32);
    if (Sub_08012D04(&rect, playerPos.x, playerPos.y))
    {
        if (++i >= ARRAY_COUNT(gUnk_083C0E70))
            i = 0;
    }
    *out = gUnk_083C0E70[i];
}

// 0x0808FB6C
bool32 Sub_0808FB6C(struct Enemy *core, struct BgBossCore *work)
{
    struct MapOffset pos;

    switch (work->state)
    {
    case CORE_OPEN:
        if (++work->timer > work->openTime)
        {
            Sub_0808F924(core, CORE_CMD_HIDE);
            Sub_0808F924(core, CORE_CMD_DISABLE);
            Sub_0808F924(core, CORE_CMD_FLASH);
            if (Sub_080562A8(core))
                Sub_0808F8C0(core);
            work->state = CORE_CLOSED;
        }
        break;
    case CORE_WARP_START:
        work->timer = 0;
        work->damageTaken = 0;
        work->state++;
        Sub_0808FAF8(core, work, &pos);
        Sub_0808FA50(core, pos.x, pos.y);
        Sub_0809D750(&work->sprites, &core->pos);
    case CORE_WARP:
        work->timer++;
        if (work->timer & 1)
            Sub_0809D7A4(&work->sprites, 5);
        else
            Sub_0809D7A4(&work->sprites, 4);
        if (work->timer >= CORE_WARP_TIME)
        {
            Sub_0809D7A4(&work->sprites, 5);
            Sub_0808F924(core, CORE_CMD_ENABLE);
            work->openTime = gUnk_083C0E64[Sub_0808F87C(core)];
            work->state = CORE_OPEN;
            work->timer = 0;
        }
        break;
    case CORE_CLOSED:
    case CORE_DEAD:
        break;
    }
    return FALSE;
}

// 0x0808FC78
void Sub_0808FC78(struct Enemy *core, const struct EnemySpawn *spawn)
{
    struct BgBossCore *work = ENEMY_WORK(core, BgBossCore);

    if (gUnk_030019C4 == NULL)
        gUnk_030019C4 = core;
    ENEMY_PHASE(core) = 0;
    work->damageTaken = 0;
    work->invincible = 0;
    work->hidden = TRUE;
    Sub_0809D244(&work->sprites, &core->pos, SPRITE_PRIORITY + 1, 1);
    Sub_0809D7A4(&work->sprites, 4);
    Sub_0808FAB0(core, work);
}

// 0x0808FCC4
void Sub_0808FCC4(struct Enemy *core)
{
    struct BgBossCore *work = ENEMY_WORK(core, BgBossCore);

    if (work->invincible != 0 && work->invincible != CORE_INVINCIBLE)
        work->invincible--;

    if (Sub_0808FB6C(core, work))
    {
        Sub_0801B1C4(core);
    }
    else
    {
        if (!Sub_080561FC(core))
            Sub_0809D808(&work->sprites, 0);
        Sub_0808FAB0(core, work);
        Sub_0809D7A4(&work->sprites, gUnk_083C0E84[Sub_0808F87C(core)]);
        Sub_0809D508(&work->sprites, core->gs, &core->pos);
        Sub_0809D65C(&work->sprites, 0);
    }
}

// 0x0808FD48
void Sub_0808FD48(struct Enemy *core)
{
    struct BgBossCore *work = ENEMY_WORK(core, BgBossCore);

    Sub_0809D400(&work->sprites);
    gUnk_030019C4 = NULL;
}

// 0x0808FD60
u32 Sub_0808FD60(struct Enemy *core, struct DrillHit *hit)
{
    struct BgBossCore *work = ENEMY_WORK(core, BgBossCore);
    s32 oldHp;
    u32 result;

    if (Sub_0808D378(core->parent))
        return 0;

    if (work->state != CORE_OPEN)
    {
        if (Sub_080562A8(core))
            Sub_0808F8C0(core);
        return 0;
    }
    if (work->invincible == CORE_INVINCIBLE)
        return 0;

    oldHp = core->hitPoints;
    result = Sub_0801B4B4(core, hit, 0xFFFC);
    Sub_0807DC90(work->hpBar, oldHp, core->hitPoints);
    work->damageTaken += oldHp - core->hitPoints;
    if (result == 2)
    {
        work->invincible = Sub_0808F8C0(core);
        Sub_0808D354(core->parent, BG_BOSS_MODE_DEAD);
        work->state = CORE_DEAD;
    }
    else if (result == 1)
    {
        if (work->damageTaken <= CORE_MAX_DAMAGE)
        {
            Sub_08029E54(SOUND_CORE_HIT);
            Sub_0809D788(&work->sprites, hit->direction);
        }
        else
        {
            work->damageTaken = 0;
            work->invincible = Sub_0808F8C0(core);
            Sub_0809D750(&work->sprites, &core->pos);
            Sub_0808F924(core, CORE_CMD_HIDE);
            Sub_0808F924(core, CORE_CMD_DISABLE);
            work->state = CORE_CLOSED;
        }
    }
    return result;
}

// 0x0808FE54
u32 Sub_0808FE54(struct Enemy *core, struct DrillHit *hit)
{
    struct BgBossCore *work = ENEMY_WORK(core, BgBossCore);

    if (work->invincible != 0 || Sub_0808D378(core->parent))
    {
        if (Sub_080562A8(core) == 2)
            Sub_0808F8C0(core);
    }
    else if (!Sub_0808D378(core->parent))
    {
        switch (Sub_08056294(core, &core->body))
        {
        case 0:
            break;
        case 1:
            if (hit->direction == 2 || hit->direction == 3)
                Sub_0809D808(&work->sprites, 2);
            else
                Sub_0809D808(&work->sprites, 1);
            return 1;
        case 2:
            return 1;
        }
    }
    return 0;
}

// 0x0808FED0
void Sub_0808FED0(struct Enemy *core)
{
    struct BgBossCore *work = ENEMY_WORK(core, BgBossCore);

    Sub_0809D43C(&work->sprites);
}

// 0x0808FEDC
void Sub_0808FEDC(struct Enemy *core)
{
    struct BgBossCore *work = ENEMY_WORK(core, BgBossCore);

    Sub_0809D478(&work->sprites, &core->pos, SPRITE_PRIORITY + 1);
}

// 0x0808FEF0
bool32 Sub_0808FEF0(struct Enemy *core, struct MapRect *rect)
{
    if (Sub_08012D78(&core->hitRect, rect) == TRUE)
    {
        core->hitByDrill = FALSE;
        return TRUE;
    }
    return FALSE;
}

// 0x0808FF14
struct Enemy *Sub_0808FF14(struct GameState *gs, struct Enemy *boss, s16 x, s16 y)
{
    struct Enemy *core = Sub_0801B400(&gUnk_083C0E88, gs, ENEMY_TYPE_CORE, 0, x, y, &gUnk_083C0EC4);

    core->parent = boss;
    return core;
}

// 0x0808FF50
struct SpriteObj *Sub_0808FF50(u16 tileNum, u8 paletteNum, s16 x, s16 y)
{
    struct SpriteTemplate tpl = {1, 1, paletteNum};
    struct SpriteObj *sprite = Sprite_CreateRetry(&tpl, x, y, SPRITE_PRIORITY);

    sprite->useCamera = TRUE;
    sprite->hidden = TRUE;
    SET_TILE(sprite, tileNum);
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnim_ApplyFrame(sprite, gUnk_083C0EE0);
    return sprite;
}

// 0x0808FFAC
void Sub_0808FFAC(struct Enemy *enemy, struct OrbShot *shot)
{
    s32 i;

    for (i = 0; i < ORB_SHOT_PART_COUNT; i++)
        CLEAR_SPRITE(shot->parts[i]);
    CLEAR_SPRITE(shot->sprite);
}

// 0x0808FFD0
void Sub_0808FFD0(struct Enemy *enemy, struct OrbShot *shot)
{
    struct SpriteTemplate tpl = {2, 1, 5};
    struct BgBossGfx *gfx = Sub_0808DA38();
    struct SpriteObj *sprite;
    s32 i;

    tpl.paletteNum = gfx->palette3D;
    sprite = Sprite_CreateRetry(&tpl, enemy->pos.x, enemy->pos.y, SPRITE_PRIORITY);
    sprite->useCamera = TRUE;
    sprite->hidden = TRUE;
    shot->sprite = sprite;
    SET_TILE(sprite, gfx->closedTileC);
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnim_ApplyFrame(sprite, gUnk_083C0ED0);

    for (i = 0; i < ORB_SHOT_PART_COUNT; i++)
        shot->parts[i] = Sub_0808FF50(gfx->closedTileE, gfx->palette3D, enemy->pos.x, enemy->pos.y);
}
