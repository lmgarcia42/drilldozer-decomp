#include "engine_8bbfc.h"

#define SOUND_PART_HIT      0x3D
#define SOUND_PART_DESTROY  0x122

#define PALETTE_BOSS_PART   0x45
#define PALETTE_LAUNCHER    0x2D
#define PALETTE_BEAM        0x72
#define PALETTE_EYES        0x79
#define PALETTE_BLINK       0x7B

#define ENEMY_TYPE_SMOKE    0x111
#define PALETTE_SMOKE       0x3B

#define TASK_PRIORITY       0x1801

struct MusicPlayerInfo;

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern struct MusicPlayerInfo gUnk_03006B50;                                // Drill sound
extern void m4aMPlayStop(struct MusicPlayerInfo *mplayInfo);
extern void Sub_0800CCA4(struct GameState *gs, u32 roomId, u32 warpId, void *pos, void *callback);
extern u32 Sub_0800D814(struct GameState *gs, s16 x, s16 y);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern s16 Sub_08012688(u16 type);                                          // Hit points of an enemy type
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_08019230(void);
extern void Sub_08019250(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_080199F0(u16 offset, u32 count, u8 level, u32 color);
extern void Sub_08019B54(s32 arg);
extern u8 Sub_08019B88(void);                                               // Is a fade running
extern void Sub_08019D9C(u16 offset, u8 count, u8 level, u16 color);
extern void Sub_08020E54(s32 paletteId);
extern void Sub_08029DF4(u8 speed);
extern bool32 Sub_0802F478(struct GameState *gs);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);
extern void Sub_0804CEDC(struct GameState *gs, const struct MapOffset *pos, s32 kind, s32 delay);
extern s32 Sub_080562A8(struct Enemy *enemy);
extern void Sub_0806B820(struct GameState *gs, s32 id);
extern s32 Sub_0806B850(void);
extern bool32 Sub_0806B864(void);
extern void Sub_08073EB0(s32 enabled);
extern u32 Sub_0807DA84(struct GameState *gs, s32 maxHp);
extern u32 Sub_0807DAEC(struct GameState *gs, s32 hp, s32 maxHp);
extern struct Entity *Sub_0807E46C(const struct EntityTemplate *tpl, s32 x, s32 y, u32 arg, u32 arg2);
extern void Sub_0807E4B4(struct Entity *entity);
extern void Sub_0807E4DC(void);
extern struct SpriteObj *Sub_080ABA30(struct Enemy *enemy, u8 shapeSize, u16 tile);
extern void Sub_080ABB88(struct GameState *gs, s32 arg1);
extern void Sub_080ABBA4(struct GameState *gs, s32 arg1);
extern void Sub_080B2EEC(s32 arg);
extern bool32 Sub_080B3400(struct GameState *gs, s32 arg1);

// 0x0808BBFC
void Sub_0808BBFC(struct Enemy *enemy)
{
    struct Boss *boss = ENEMY_WORK(enemy, Boss);
    s32 i;

if (++boss->smokeTimer % 2) return;
    for (i = 0; i < 4; i++)
    {
        Sub_0801B358(&gUnk_082332FC, enemy->gs, ENEMY_TYPE_SMOKE, 1,
                     boss->x + Sin(gUnk_083B230C[i][0] - (boss->tilt >> 8), gUnk_083B230C[i][1]),
                     boss->y - Cos(gUnk_083B230C[i][0] - (boss->tilt >> 8), gUnk_083B230C[i][1]),
                     PALETTE_SMOKE);
    }
}

// 0x0808BCB8
void Sub_0808BCB8(struct Enemy *enemy)
{
    struct BossPart *work;
    struct PalettePulse *pulse;
    s32 part = GameState_GetMap(enemy->gs) - BOSS_PART_MAP;
    u32 hitPoints;

    switch (part)
    {
    case 0:
        Sub_08012C08(&enemy->body, &enemy->pos, 24, 24);
        Sub_08012C08(&enemy->hitRect, &enemy->pos, 24, 24);
        Sub_08012B84(&enemy->drillRect, enemy->pos.x, enemy->pos.y - 12, enemy->pos.x + 24, enemy->pos.y + 24);
        break;
    case 1:
        Sub_08012C08(&enemy->body, &enemy->pos, 24, 24);
        Sub_08012C08(&enemy->hitRect, &enemy->pos, 24, 24);
        Sub_08012C08(&enemy->drillRect, &enemy->pos, 24, 24);
        break;
    case 2:
        Sub_08012C08(&enemy->body, &enemy->pos, 32, 32);
        Sub_08012C08(&enemy->hitRect, &enemy->pos, 32, 32);
        Sub_08012B84(&enemy->drillRect, enemy->pos.x - 32, enemy->pos.y - 32, enemy->pos.x + 32, enemy->pos.y);
        break;
    }
    work = ENEMY_WORK(enemy, BossPart);
    work->sprite = Sub_0801AF9C(enemy, 3);
    work->sprite->oam.bits.paletteNum = Sub_080128C8(PALETTE_BOSS_PART);
    work->sprite->oam.bits.priority = 2;
    pulse = AllocZeroed(sizeof(struct PalettePulse));
    Task_Create((TaskFunc)Sub_0808CECC, pulse, TASK_PRIORITY);
    pulse->gs = enemy->gs;
    pulse->falling = 0;
    pulse->offset = work->sprite->oam.bits.paletteNum * 16 + 0x10D;
    work->part = part;
    enemy->maxHitPoints += gUnk_083B2314[part];
    hitPoints = GameVar_Get(enemy->gs, part) & 0x7FFF;
    if (hitPoints != 0)
        enemy->hitPoints = hitPoints;
    else
        enemy->hitPoints += gUnk_083B2314[part];
}

// 0x0808BE50
void Sub_0808BE50(struct Enemy *enemy)
{
    struct BossPart *work = ENEMY_WORK(enemy, BossPart);

    if (work->frame % 2 == 0)
        Sub_0808C160(enemy);
    work->frame++;
    enemy->prevPos = enemy->pos;
    SpriteAnim_Update(work->sprite, gUnk_083B4B38[work->part]);
    if (Sub_0800DDD4(enemy->gs, &enemy->body) == TRUE)
        work->sprite->hidden = FALSE;
    else
        work->sprite->hidden = TRUE;
}

// 0x0808BEAC
void Sub_0808BEAC(struct Enemy *enemy)
{
    struct BossPart *work = ENEMY_WORK(enemy, BossPart);
    struct BossCountdown *countdown;
    struct PartExplosion *explosion;
    s32 part = GameState_GetMap(enemy->gs) - BOSS_PART_MAP;

    GameVar_Set(enemy->gs, part, enemy->hitPoints | BOSS_PART_DESTROYED);
    CLEAR_SPRITE(work->sprite);
    countdown = Task_GetArg(Task_FindByFunc((TaskFunc)Sub_0808CB3C));
    countdown->step = 2;
    countdown->exitTimer = 48;
    Sub_080561A4(enemy);
    explosion = AllocZeroed(sizeof(struct PartExplosion));
    Task_Create((TaskFunc)Sub_0808CC88, explosion, TASK_PRIORITY);
    explosion->gs = enemy->gs;
    explosion->part = part;
    Sub_08010A64(1, 0, 16, 1);
    if (part == 2)
    {
        Sub_08020E54(0);
        Sub_080ABB88(countdown->gs, 1);
    }
}

// 0x0808BF38
void Sub_0808BF38(struct Enemy *enemy)
{
    struct BossPart *work = ENEMY_WORK(enemy, BossPart);

    Sub_0801BF48(&work->anim, work->sprite);
    CLEAR_SPRITE(work->sprite);
}

// 0x0808BF50
void Sub_0808BF50(struct Enemy *enemy)
{
    struct BossPart *work;
    s32 part = GameState_GetMap(enemy->gs) - BOSS_PART_MAP;

    switch (part)
    {
    case 0:
        Sub_08012C08(&enemy->body, &enemy->pos, 24, 24);
        Sub_08012C08(&enemy->hitRect, &enemy->pos, 24, 24);
        Sub_08012B84(&enemy->drillRect, enemy->pos.x, enemy->pos.y - 12, enemy->pos.x + 24, enemy->pos.y + 24);
        break;
    case 1:
        Sub_08012C08(&enemy->body, &enemy->pos, 24, 24);
        Sub_08012C08(&enemy->hitRect, &enemy->pos, 24, 24);
        Sub_08012C08(&enemy->drillRect, &enemy->pos, 24, 24);
        break;
    case 2:
        Sub_08012C08(&enemy->body, &enemy->pos, 32, 32);
        Sub_08012C08(&enemy->hitRect, &enemy->pos, 32, 32);
        Sub_08012B84(&enemy->drillRect, enemy->pos.x - 32, enemy->pos.y - 32, enemy->pos.x + 32, enemy->pos.y);
        break;
    }
    work = ENEMY_WORK(enemy, BossPart);
    work->sprite = Sub_0801AF9C(enemy, 3);
    work->sprite->oam.bits.paletteNum = Sub_08012810(PALETTE_BOSS_PART);
    work->sprite->oam.bits.priority = 2;
    work->part = part;
    Sub_0801BF58(&work->anim, work->sprite);
    SpriteAnim_ApplyFrame(work->sprite, gUnk_083B4B38[work->part]);
    if (Sub_0800DDD4(enemy->gs, &enemy->body) == TRUE)
        work->sprite->hidden = FALSE;
    else
        work->sprite->hidden = TRUE;
}

// 0x0808C0C4
u32 Sub_0808C0C4(struct Enemy *enemy, struct DrillHit *hit)
{
    u32 result;

    switch (GameState_GetMap(enemy->gs) - BOSS_PART_MAP)
    {
    case 0:
    case 1:
        break;
    case 2:
        if (hit->gear != 2)
        {
            Sub_080117FC(enemy->gs, 8);
            return 1;
        }
        break;
    }
    Sub_08029E54(SOUND_PART_HIT);
    result = Sub_0801B4B4(enemy, hit, 0xFFFD);
    if (result == 2)
    {
        Sub_08029E54(SOUND_PART_DESTROY);
        Sub_0801B1C4(enemy);
    }
    return result;
}

// 0x0808C124
u32 Sub_0808C124(struct Enemy *enemy, struct DrillHit *hit)
{
    if (hit->direction != 2 && hit->direction != 3)
    {
        if (Sub_080562A8(enemy) == 1)
            Sub_0801BFE4(enemy, (u32)&ENEMY_WORK(enemy, BossPart)->lastHitId, 0);
        return 0;
    }
    Sub_08056294(enemy, &enemy->body);
    return 1;
}

// 0x0808C160
void Sub_0808C160(struct Enemy *enemy)
{
    if (GameState_GetMap(enemy->gs) != BOSS_PART_MAP + 2)
    {
        Sub_0801B358(&gUnk_082332FC, enemy->gs, ENEMY_TYPE_SMOKE, 1, enemy->pos.x - 20, enemy->pos.y - 16, PALETTE_SMOKE);
        Sub_0801B358(&gUnk_082332FC, enemy->gs, ENEMY_TYPE_SMOKE, 1, enemy->pos.x + 20, enemy->pos.y - 18, PALETTE_SMOKE);
    }
    else
    {
        Sub_0801B358(&gUnk_082332FC, enemy->gs, ENEMY_TYPE_SMOKE, 1, enemy->pos.x - 59, enemy->pos.y + 64, PALETTE_SMOKE);
        Sub_0801B358(&gUnk_082332FC, enemy->gs, ENEMY_TYPE_SMOKE, 1, enemy->pos.x + 1, enemy->pos.y - 21, PALETTE_SMOKE);
        Sub_0801B358(&gUnk_082332FC, enemy->gs, ENEMY_TYPE_SMOKE, 1, enemy->pos.x + 52, enemy->pos.y + 28, PALETTE_SMOKE);
    }
}

// 0x0808C240
void Sub_0808C240(struct Enemy *enemy)
{
    Sub_08012B84(&enemy->body, enemy->pos.x - 8, enemy->pos.y - 8, enemy->pos.x + 24, enemy->pos.y + 24);
    Sub_08012B84(&enemy->hitRect, enemy->pos.x - 8, enemy->pos.y - 8, enemy->pos.x + 24, enemy->pos.y + 24);
    Sub_08012B84(&enemy->drillRect, enemy->pos.x - 8, enemy->pos.y - 8, enemy->pos.x + 24, enemy->pos.y + 24);
    enemy->hitPoints = 1;
}

// 0x0808C2D4
void Sub_0808C2D4(struct Enemy *enemy)
{
}

// 0x0808C2D8
u32 Sub_0808C2D8(struct Enemy *enemy, struct DrillHit *hit)
{
    u16 blocks[2][2] = {{210, 211}, {218, 219}};
    struct BossCountdown *countdown = Task_GetArg(Task_FindByFunc((TaskFunc)Sub_0808CB3C));
    u32 result = Sub_0801B4B4(enemy, hit, 0xFFFD);

    if (result == 2 && countdown->timer != 0)
    {
        struct BossTalk *talk = AllocZeroed(sizeof(struct BossTalk));
        s32 x;
        s32 y;

        Task_Create((TaskFunc)Sub_0808CF3C, talk, TASK_PRIORITY);
        talk->gs = enemy->gs;
        talk->scene = 10;
        for (y = 0; y < 2; y++)
        {
            for (x = 0; x < 2; x++)
            {
                struct MapOffset pos = {enemy->pos.x + x * 16, enemy->pos.y + y * 16};

                Sub_0800F9D4(enemy->gs, &pos, blocks[y][x], 1);
            }
        }
        countdown->timer += 150;
        Sub_080B2EEC(1);
        Sub_0801B1C4(enemy);
    }
    return result;
}

// 0x0808C3AC
void Sub_0808C3AC(struct Enemy *enemy)
{
}

// 0x0808C3B0
void Sub_0808C3B0(struct Enemy *enemy)
{
    struct Launchers *work = ENEMY_WORK(enemy, Launchers);
    s32 i;

    for (i = 0; i < LAUNCHER_COUNT; i++)
    {
        work->sprites[i] = Sub_080ABA30(enemy, 1, 0x2C0);
        work->sprites[i]->oam.bits.paletteNum = Sub_080128C8(PALETTE_LAUNCHER);
        work->sprites[i]->priority = 0x98;
        if (GameState_GetMap(enemy->gs) == MAP_BOSS_FIGHT)
            work->sprites[i]->x = i * 48 + 24;
        else
            work->sprites[i]->x = i * 48 + 264;
        work->sprites[i]->y = 248;
        work->sprites[i]->hidden = TRUE;
    }
}

// 0x0808C428
void Sub_0808C428(struct Enemy *enemy)
{
    struct Launchers *work = ENEMY_WORK(enemy, Launchers);
    struct MapOffset pos;
    s32 i;

    if (GameVar_Get(enemy->gs, 1) == BOSS_PART_DESTROYED && GameVar_Get(enemy->gs, 0) == BOSS_PART_DESTROYED)
        return;
    switch (work->state)
    {
    case 0:
        if (work->boss->ready && work->boss->phase == 1)
        {
            for (i = 0; i < LAUNCHER_COUNT; i++)
                work->sprites[i]->hidden = FALSE;
            work->state++;
        }
        break;
    case 1:
        for (i = 0; i < LAUNCHER_COUNT; i++)
        {
            SpriteAnim_Start(work->sprites[i], 0, 0);
            work->anim[i] = 1;
            pos.x = work->sprites[i]->x;
            pos.y = work->sprites[i]->y;
            Sub_0800FA88(enemy->gs, &pos, 0xB1);
        }
        work->state++;
        break;
    case 2:
        for (i = 0; i < LAUNCHER_COUNT; i++)
        {
            if (work->timers[i] == 0)
            {
                if (!Sub_0800D814(enemy->gs, work->sprites[i]->x, work->sprites[i]->y))
                {
                    work->timers[i] = 40;
                    SpriteAnim_Start(work->sprites[i], 0, 0);
                    work->anim[i] = 2;
                }
            }
            else if (--work->timers[i] == 0)
            {
                SpriteAnim_Start(work->sprites[i], 0, 0);
                work->anim[i] = 1;
                pos.x = work->sprites[i]->x;
                pos.y = work->sprites[i]->y;
                Sub_0800FA88(enemy->gs, &pos, 0xB1);
            }
        }
        break;
    case 3:
        for (i = 0; i < LAUNCHER_COUNT; i++)
        {
            pos.x = work->sprites[i]->x;
            pos.y = work->sprites[i]->y;
            Sub_0800FA88(enemy->gs, &pos, 0);
            SpriteAnim_Start(work->sprites[i], 0, 0);
            work->anim[i] = 2;
            work->timers[i] = 0;
        }
        work->state = 0;
        break;
    }
    for (i = 0; i < LAUNCHER_COUNT; i++)
        SpriteAnim_Update(work->sprites[i], gUnk_083B4BAC[work->anim[i]]);
}

// 0x0808C610
void Sub_0808C610(struct Enemy *enemy)
{
    struct Launchers *work = ENEMY_WORK(enemy, Launchers);
    s32 i;

    for (i = 0; i < LAUNCHER_COUNT; i++)
        CLEAR_SPRITE(work->sprites[i]);
}

// 0x0808C62C
void Sub_0808C62C(struct Enemy *enemy)
{
    struct Launchers *work = ENEMY_WORK(enemy, Launchers);
    s32 i;

    for (i = 0; i < LAUNCHER_COUNT; i++)
        Sub_0801BF48(&work->anims[i], work->sprites[i]);
    Sub_0808C610(enemy);
}

// 0x0808C658
void Sub_0808C658(struct Enemy *enemy)
{
    struct Launchers *work = ENEMY_WORK(enemy, Launchers);
    s32 i;

    for (i = 0; i < LAUNCHER_COUNT; i++)
    {
        work->sprites[i] = Sub_080ABA30(enemy, 1, 0x2C0);
        work->sprites[i]->oam.bits.paletteNum = Sub_08012810(PALETTE_LAUNCHER);
        work->sprites[i]->priority = 0x98;
        if (GameState_GetMap(enemy->gs) == MAP_BOSS_FIGHT)
            work->sprites[i]->x = i * 48 + 24;
        else
            work->sprites[i]->x = i * 48 + 264;
        work->sprites[i]->y = 248;
        Sub_0801BF58(&work->anims[i], work->sprites[i]);
        SpriteAnim_ApplyFrame(work->sprites[i], gUnk_083B4BAC[work->anim[i]]);
        if (work->state == 0)
            work->sprites[i]->hidden = TRUE;
    }
}

// 0x0808C718
void Sub_0808C718(struct Enemy *enemy, u32 state)
{
    ENEMY_WORK(enemy, Launchers)->state = state;
}

// 0x0808C720
void Sub_0808C720(struct Enemy *enemy)
{
    struct BossBeam *work = ENEMY_WORK(enemy, BossBeam);

    work->sprites[0] = Sub_080ABA30(enemy, 7, 0x300);
    work->sprites[0]->oam.bits.paletteNum = Sub_080128C8(PALETTE_BEAM);
    work->sprites[0]->priority = 0xFE;
    work->sprites[0]->x = enemy->pos.x - 120;
    work->sprites[0]->y = enemy->pos.y + 40;
    work->sprites[1] = Sub_080ABA30(enemy, 7, 0x320);
    work->sprites[1]->oam.bits.paletteNum = Sub_080128C8(PALETTE_BEAM);
    work->sprites[1]->priority = 0xFE;
    work->sprites[1]->x = enemy->pos.x - 56;
    work->sprites[1]->y = enemy->pos.y + 40;
    work->sprites[2] = Sub_080ABA30(enemy, 7, 0x340);
    work->sprites[2]->oam.bits.paletteNum = Sub_080128C8(PALETTE_BEAM);
    work->sprites[2]->priority = 0xFE;
    work->sprites[2]->x = enemy->pos.x + 8;
    work->sprites[2]->y = enemy->pos.y + 40;
    work->sprites[0]->hidden = TRUE;
    work->sprites[1]->hidden = TRUE;
    work->sprites[2]->hidden = TRUE;
}

// 0x0808C7F4
void Sub_0808C7F4(struct Enemy *enemy)
{
    struct BossBeam *work = ENEMY_WORK(enemy, BossBeam);

    if (work->boss->deathStep >= 10)
        Sub_0801B1C4(enemy);
    if (work->boss->deathStep != 0)
    {
        work->sprites[0]->hidden = FALSE;
        work->sprites[1]->hidden = FALSE;
        work->sprites[2]->hidden = FALSE;
    }
}

// 0x0808C82C
void Sub_0808C82C(struct Enemy *enemy)
{
    struct BossBeam *work = ENEMY_WORK(enemy, BossBeam);

    CLEAR_SPRITE(work->sprites[0]);
    CLEAR_SPRITE(work->sprites[1]);
    CLEAR_SPRITE(work->sprites[2]);
}

// 0x0808C84C
void Sub_0808C84C(struct Enemy *enemy)
{
    Sub_0808C82C(enemy);
}

// 0x0808C858
void Sub_0808C858(struct Enemy *enemy)
{
    struct BossBeam *work = ENEMY_WORK(enemy, BossBeam);

    work->sprites[0] = Sub_080ABA30(enemy, 7, 0x300);
    work->sprites[0]->oam.bits.paletteNum = Sub_08012810(PALETTE_BEAM);
    work->sprites[0]->priority = 0xFE;
    work->sprites[0]->x = enemy->pos.x - 120;
    work->sprites[0]->y = enemy->pos.y + 40;
    work->sprites[1] = Sub_080ABA30(enemy, 7, 0x320);
    work->sprites[1]->oam.bits.paletteNum = Sub_08012810(PALETTE_BEAM);
    work->sprites[1]->priority = 0xFE;
    work->sprites[1]->x = enemy->pos.x - 56;
    work->sprites[1]->y = enemy->pos.y + 40;
    work->sprites[2] = Sub_080ABA30(enemy, 7, 0x340);
    work->sprites[2]->oam.bits.paletteNum = Sub_08012810(PALETTE_BEAM);
    work->sprites[2]->priority = 0xFE;
    work->sprites[2]->x = enemy->pos.x + 8;
    work->sprites[2]->y = enemy->pos.y + 40;
    work->sprites[0]->hidden = TRUE;
    work->sprites[1]->hidden = TRUE;
    work->sprites[2]->hidden = TRUE;
}

// 0x0808C92C
void Sub_0808C92C(struct Enemy *enemy)
{
    struct BossShell *work = ENEMY_WORK(enemy, BossShell);
    s32 i;

    for (i = 0; i < 6; i++)
    {
        work->sprites[i] = Sub_080ABA30(enemy, gUnk_083B4BB8[i][2], gUnk_083B4BB8[i][3]);
        work->sprites[i]->x += gUnk_083B4BB8[i][0];
        work->sprites[i]->y += gUnk_083B4BB8[i][1];
        work->sprites[i]->oam.bits.paletteNum = Sub_08012810(PALETTE_LAUNCHER);
        work->sprites[i]->priority = 100;
    }
}

// 0x0808C9A0
void Sub_0808C9A0(struct Enemy *enemy)
{
    struct BossShell *work = ENEMY_WORK(enemy, BossShell);
    s32 i;

    for (i = 0; i < 6; i++)
    {
        work->sprites[i]->x = work->boss->x + gUnk_083B4BB8[i][0];
        work->sprites[i]->y = work->boss->y + gUnk_083B4BB8[i][1];
        work->sprites[i]->hidden ^= 1;
    }
    if (work->boss->deathStep == 13)
        Sub_0801B1C4(enemy);
}

// 0x0808C9F8
void Sub_0808C9F8(struct Enemy *enemy)
{
    struct BossShell *work = ENEMY_WORK(enemy, BossShell);
    s32 i;

    for (i = 0; i < 6; i++)
        CLEAR_SPRITE(work->sprites[i]);
}

// 0x0808CA14
void Sub_0808CA14(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BossHitArea *work = ENEMY_WORK(enemy, BossHitArea);

    work->damage = spawn->param;
}

// 0x0808CA1C
void Sub_0808CA1C(struct Enemy *enemy)
{
    if (ENEMY_WORK(enemy, BossHitArea)->done)
        Sub_0801B1C4(enemy);
}

// 0x0808CA34
u32 Sub_0808CA34(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct BossHitArea *work = ENEMY_WORK(enemy, BossHitArea);

    hit->damage = work->damage;
    return 1;
}

// 0x0808CA40
void Sub_0808CA40(struct Enemy *enemy)
{
    struct BossEyes *work = ENEMY_WORK(enemy, BossEyes);
    s32 i;

    for (i = 0; i < 2; i++)
    {
        work->sprites[i] = Sub_080ABA30(enemy, 2, 0x360);
        work->sprites[i]->x += gUnk_083B4BE8[i][0];
        work->sprites[i]->y += gUnk_083B4BE8[i][1];
        work->sprites[i]->oam.bits.paletteNum = Sub_08012810(PALETTE_EYES);
        work->sprites[i]->priority = 0xFF;
        work->sprites[i]->oam.bits.priority = 3;
    }
}

// 0x0808CAAC
void Sub_0808CAAC(struct Enemy *enemy)
{
    struct BossEyes *work = ENEMY_WORK(enemy, BossEyes);
    s32 i;

    for (i = 0; i < 2; i++)
    {
        work->sprites[i]->x = gUnk_083B4BE8[i][0] + work->boss->x;
        work->sprites[i]->y = gUnk_083B4BE8[i][1] + work->boss->y;
        SpriteAnim_Update(work->sprites[i], gUnk_083B4BFC[0]);
        work->sprites[i]->hidden ^= 1;
    }
    if (work->boss->deathStep == 10)
        Sub_0801B1C4(enemy);
}

// 0x0808CB20
void Sub_0808CB20(struct Enemy *enemy)
{
    struct BossEyes *work = ENEMY_WORK(enemy, BossEyes);
    s32 i;

    for (i = 0; i < 2; i++)
        CLEAR_SPRITE(work->sprites[i]);
}

// 0x0808CB3C
void Sub_0808CB3C(struct Task *task, void *data)
{
    struct BossCountdown *countdown = data;
    s32 part;
    u16 timeLeft;
    s32 flags;

    if (GameState_AreTasksStopped(countdown->gs) == TRUE)
    {
        Free(data);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(countdown->gs, 0x40) == TRUE
        || Sub_0806B850() == TRUE
        || Sub_0806B864() == TRUE
        || Sub_080B3400(countdown->gs, 2) == TRUE)
        return;
    part = GameState_GetMap(countdown->gs) - BOSS_PART_MAP;
    GameVar_Set(countdown->gs, 3, countdown->timer);
    switch (countdown->step)
    {
    case 0:
    default:
        countdown->timer--;
        // fallthrough
    case 1:
        timeLeft = countdown->timer;
        break;
    case 2:
        countdown->exitTimer--;
        timeLeft = countdown->exitTimer;
        break;
    }
    switch (countdown->step)
    {
    case 0:
    case 2:
        if (timeLeft == 0)
        {
            if (GameState_GetMap(countdown->gs) == MAP_BOSS_LOBBY
                || GameVar_Get(countdown->gs, part) != BOSS_PART_DESTROYED)
                m4aMPlayStop(&gUnk_03006B50);
            Sub_08073EB0(0);
            GameState_SetLockFlags(countdown->gs, 1);
            Sub_08029DF4(4);
            Sub_08019250(-1, -1, 0, 16, 0);
            Sub_08019230();
            countdown->step = 1;
        }
        break;
    case 1:
        if (!Sub_08019B88())
        {
            Sub_08073EB0(1);
            flags = GameVar_Get(countdown->gs, 6) & 0xFFFD;
            GameVar_Set(countdown->gs, 6, flags);
            GameFlag_Set(countdown->gs, 100);
            Sub_0800C0BC(countdown->gs);
            Sub_0800CCA4(countdown->gs, MAP_BOSS_FIGHT, ENTRANCE_NONE, NULL, NULL);
            Free(data);
            Task_Destroy(task);
        }
        break;
    }
}

// 0x0808CC88
void Sub_0808CC88(struct Task *task, void *data)
{
    struct PartExplosion *explosion = data;
    struct MapRect view;
    struct MapOffset pos;

    Sub_0800E014(explosion->gs, &view);
    if (GameState_AreTasksStopped(explosion->gs) == TRUE)
    {
        Free(data);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(explosion->gs, 0x40) == TRUE)
        return;
    if (explosion->part == 2)
        Sub_0803044C(explosion->gs, 8, 0);
    if (explosion->timer == 0)
    {
        explosion->timer = 4;
        pos.x = view.left + (Random() & 0x70) + (Random() & 0xF) + 32;
        pos.y = view.top + (Random() & 0x70) + (Random() & 0xF) + 16;
        Sub_0804CEDC(explosion->gs, &pos, 0, 0);
        Sub_08029E54(SOUND_PART_DESTROY);
    }
    else
    {
        explosion->timer--;
    }
}

// 0x0808CD54
void Sub_0808CD54(struct GameState *gs)
{
    struct BossScene *scene;

    Sub_080673E0(1);
    Sub_08019250(-1, -1, 16, 0, 0xFFFF);
    Sub_08019B54(0);
    GameState_ResetLockFlags(gs);
    GameState_InitLockFlags(gs, 1);
    GameState_InitStickyLockFlags(gs, 1);
    scene = AllocZeroed(sizeof(struct BossScene));
    Task_Create((TaskFunc)Sub_0808CDBC, scene, TASK_PRIORITY);
    scene->gs = gs;
    scene->step = 0;
}

// 0x0808CDBC
void Sub_0808CDBC(struct Task *task, struct BossScene *scene)
{
    switch (scene->step)
    {
    case 0:
        Sub_0801B680();
        Sub_0807E4DC();
        scene->step++;
        break;
    case 1:
        if (!Sub_08019B88())
        {
            Sub_08029DF4(4);
            Sub_08019084(-1, -1, 0, 16, 0);
            Sub_08019230();
            scene->step = 2;
        }
        break;
    case 2:
        if (!Sub_08019B88())
        {
            Sub_0800CCA4(scene->gs, MAP_BOSS_FIGHT, ENTRANCE_NONE, NULL, NULL);
            Free(scene);
            Task_Destroy(task);
        }
        break;
    }
}

// 0x0808CE44
u32 Sub_0808CE44(struct GameState *gs, u8 showHp)
{
    s32 hp = 0;
    s32 maxHp = 0;
    s32 i;

    for (i = 0; i < BOSS_PART_COUNT; i++)
    {
        s32 partHp;

        maxHp += Sub_08012688(0xAA) + gUnk_083B2314[i];
        partHp = GameVar_Get(gs, i);
        if (partHp != BOSS_PART_DESTROYED)
        {
            partHp &= 0x7FFF;
            if (partHp != 0)
                hp += partHp;
            else
                hp += Sub_08012688(0xAA) + gUnk_083B2314[i];
        }
    }
    return showHp ? Sub_0807DAEC(gs, hp, maxHp) : Sub_0807DA84(gs, maxHp);
}

// 0x0808CECC
void Sub_0808CECC(struct Task *task, struct PalettePulse *pulse)
{
    if (GameState_AreTasksStopped(pulse->gs) == TRUE)
    {
        Free(pulse);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(pulse->gs, 0x40) == TRUE)
        return;
    switch (pulse->falling)
    {
    case 0:
        if (++pulse->level == 16)
            pulse->falling = 1;
        break;
    case 1:
        if (--pulse->level == 0)
            pulse->falling = 0;
        break;
    }
    Sub_080199F0(pulse->offset, 3, pulse->level, 0x14A6);
}

// 0x0808CF3C
void Sub_0808CF3C(struct Task *task, void *data)
{
    struct BossTalk *talk = data;
    s32 seen;
    s32 mask;

    switch (talk->step)
    {
    case 0:
        Sub_08073EB0(0);
        seen = GameVar_Get(talk->gs, 5);
        mask = talk->scene - 8;
        if (seen & mask)
        {
            talk->step = 3;
            break;
        }
        mask |= seen;
        GameVar_Set(talk->gs, 5, mask);
        talk->step++;
        // fallthrough
    case 1:
        if (Sub_0802F478(talk->gs) == TRUE)
        {
            Sub_08017C24(talk->gs, 3);
            Sub_080ABB88(talk->gs, 1);
            Sub_0806B820(talk->gs, talk->scene);
            talk->step++;
        }
        break;
    case 2:
        if (!Sub_0806B864())
        {
            if (!talk->keepLocked)
            {
                Sub_08017C24(talk->gs, 5);
                Sub_080ABBA4(talk->gs, 1);
            }
            talk->step++;
        }
        break;
    case 3:
        Sub_08073EB0(1);
        Free(data);
        Task_Destroy(task);
        break;
    }
}

// 0x0808CFFC
void Sub_0808CFFC(struct Enemy *enemy)
{
    struct TileAnim *anim = AllocZeroed(sizeof(struct TileAnim));

    Task_Create((TaskFunc)Sub_0808D024, anim, TASK_PRIORITY);
    anim->gs = enemy->gs;
}

// 0x0808D024
void Sub_0808D024(struct Task *task, struct TileAnim *anim)
{
    if (GameState_AreTasksStopped(anim->gs) == TRUE)
    {
        Free(anim);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(anim->gs, 0x40) == TRUE)
        return;
    switch (anim->step)
    {
    case 0:
        anim->timer = 2;
        anim->step = 1;
        // fallthrough
    case 1:
        if (--anim->timer == 0)
        {
            Dma_RequestCopy(gUnk_083AB788[anim->frame], (void *)0x06016000, 0x800, 1);
            if (++anim->frame > 2)
                anim->frame = 0;
            anim->step = 0;
        }
        break;
    }
}

// 0x0808D0A0
void Sub_0808D0A0(struct Enemy *enemy, struct Boss *boss, u32 paused)
{
    if (!boss->blink)
        boss->blinkLevel = 0;
    if (!paused && boss->blink == TRUE && ++boss->blinkTimer > 2)
    {
        boss->blinkLevel += boss->blinkStep;
        if (boss->blinkLevel <= 0)
        {
            boss->blinkLevel = 0;
            boss->blinkStep *= -1;
        }
        else if (boss->blinkLevel >= 12)
        {
            boss->blinkLevel = 12;
            boss->blinkStep *= -1;
        }
        boss->blinkTimer = 0;
    }
    Sub_08019D9C(Sub_080128C8(PALETTE_BLINK) * 16 + 0x10A, 5, boss->blinkLevel, 0x77FF);
}

// 0x0808D128
bool32 Sub_0808D128(struct GameState *gs, s16 x, s16 y)
{
    s32 i;

    for (i = 0; i < BOSS_CHIP_COUNT; i++)
    {
        if (Sub_0807E46C(&gUnk_083B4C00, x + gUnk_083B4C28[i].x, y + gUnk_083B4C28[i].y, 0, 0) == NULL)
            return FALSE;
    }
    return TRUE;
}

// 0x0808D174
bool32 Sub_0808D174(struct Entity *entity, struct BossChip *chip)
{
    chip->delay = (Random() & 7) + 1;
    if (!Sub_0808D268(chip, entity->x, entity->y))
        return FALSE;
    chip->sprite->hidden = TRUE;
    return TRUE;
}

// 0x0808D1A8
void Sub_0808D1A8(struct Entity *entity, struct BossChip *chip)
{
    if (chip->delay == 0)
    {
        chip->sprite->hidden = FALSE;
    }
    else
    {
        chip->delay--;
        return;
    }
    chip->sprite->y += 2;
    chip->sprite->oam.bits.tileNum = chip->sprite->tileNum + chip->frame * 4;
    if (chip->timer == 0)
    {
        chip->timer = 2;
        chip->frame++;
    }
    else
    {
        chip->timer--;
    }
    if (chip->frame > 7)
        Sub_0807E4B4(entity);
}

// 0x0808D214
void Sub_0808D214(struct Entity *entity, struct BossChip *chip)
{
    chip->tileNum = chip->sprite->oam.bits.tileNum;
    CLEAR_SPRITE(chip->sprite);
}

// 0x0808D228
void Sub_0808D228(struct Entity *entity, struct BossChip *chip)
{
    Sub_0808D268(chip, entity->x, entity->y);
    chip->sprite->oam.bits.tileNum = chip->tileNum;
}

// 0x0808D25C
void Sub_0808D25C(struct Entity *entity, struct BossChip *chip)
{
    CLEAR_SPRITE(chip->sprite);
}

// 0x0808D268
bool32 Sub_0808D268(struct BossChip *chip, s16 x, s16 y)
{
    chip->sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_083B4C3C, x, y, 50);
    if (chip->sprite == NULL)
        return FALSE;
    chip->sprite->oam.bits.priority = 1;
    chip->sprite->useCamera = TRUE;
    SET_TILE(chip->sprite, 0x74);
    SpriteAnim_Start(chip->sprite, 0, 0);
    return TRUE;
}
