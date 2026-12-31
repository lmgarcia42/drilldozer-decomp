#include "engine_9ca2c.h"

#define SOUND_RING              0x18
#define SOUND_CORE_HIT          0x71
#define SOUND_CORE_FLIES        0x85
#define SOUND_CORE_LANDS        0x9F
#define SOUND_CORE_FIRST_HIT    0xF6
#define SOUND_CORE_KILLED       0x101

#define ENEMY_TYPE_CORE         0xBA
#define CORE_PRIORITY           0xA7
#define CORE_INVINCIBLE_TIME    60
#define CORE_HIT_FLAGS          (ENEMY_HIT_ALL & ~(ENEMY_HIT_SHOW_GAUGE | ENEMY_HIT_EFFECTS))
#define MAX_GRAB_DAMAGE         20
#define MAX_CAMERA_OFFSET       64

#define PALETTE_CORE            0x39
#define SPARK_TILES_SIZE        0x200

#define ANIM_HIDE               4
#define ANIM_SHOW               5

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_08006BF4(struct SpriteObj *sprite, u32 affineMode);
extern bool32 Sub_0800E18C(struct GameState *gs, s16 *x, s16 *y);           // Move the camera
extern void Sub_0800FCD8(struct GameState *gs, struct MapRect *out);        // Room area
extern u8 Sub_080126B4(u16 type);                                           // Palette of an enemy type
extern bool32 Sub_0802F478(struct GameState *gs);                           // Is the player on the ground
extern void Sub_080323AC(struct GameState *gs, s32 speedX, s32 speedY);     // Throw the player off
extern u16 Sub_08048684(void);                                              // Allocate tiles
extern void Sub_0804869C(u16 tileNum);
extern void Sub_08048B70(struct GameState *gs, struct MapOffset *target, s32 relative, s32 speed);
extern void Sub_08048BE4(void);
extern void *Sub_080561FC(struct Enemy *enemy);                             // Player that holds the enemy
extern s32 Sub_080562A8(struct Enemy *enemy);
extern void Sub_0806763C(struct GameState *gs, s32 mode, s32 arg2);
extern bool32 Sub_0807DC90(s32 id, s32 oldHp, s32 newHp);                   // Update the hit point bar
extern s32 Sub_0809F7B8(struct ChainBoss *boss);
extern void Sub_0809F7C8(struct ChainBoss *boss, s32 isReady);
extern void Sub_0809F7E8(struct ChainBoss *boss, s32 glow);

// ---------------------------------------------------------------- Core

// 0x0809CA2C
void Sub_0809CA2C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct ChainBossCore *work = ENEMY_WORK(enemy, ChainBossCore);

    Sub_08012C08(&enemy->body, &enemy->pos, 12, 12);
    enemy->drillRect = enemy->hitRect = enemy->body;
    Sub_0809D244(&work->sprites, &enemy->pos, CORE_PRIORITY, FALSE);
}

// 0x0809CA60
void Sub_0809CA60(struct Enemy *enemy)
{
    struct ChainBossCore *work = ENEMY_WORK(enemy, ChainBossCore);
    s16 dx;
    s16 dy;
    u32 result;

    enemy->prevPos = enemy->pos;
    if (Sub_080561FC(enemy) != NULL)
    {
        if (!work->holdsCamera)
        {
            Sub_08011A20(enemy->gs, 0);
            work->holdsCamera = TRUE;
        }
        if (work->cameraOffset.y < MAX_CAMERA_OFFSET)
        {
            work->cameraOffset.y += 2;
            dx = 0;
            dy = 2;
            Sub_0800E18C(enemy->gs, &dx, &dy);
        }
    }
    else
    {
        if (work->holdsCamera == TRUE)
        {
            Sub_08011A20(enemy->gs, 1);
            Sub_08012BAC(&work->cameraOffset, 0, 0);
            work->holdsCamera = FALSE;
        }
        Sub_0809D808(&work->sprites, 0);
    }

    result = gUnk_083F3D18[ENEMY_PHASE(enemy)](enemy, work);
    if (result == CORE_DELETE)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    if (result != CORE_CONTINUE)
        Sub_0809D230(enemy, work, result);
    if (work->invincible > 0 && enemy->hitPoints > 0)
        work->invincible--;
    Sub_0809D65C(&work->sprites, FALSE);
    Sub_0809D508(&work->sprites, enemy->gs, &enemy->pos);
    if (work->hidden)
        work->sprites.core->hidden = TRUE;
    Sub_08012C08(&enemy->body, &enemy->pos, 12, 12);
    enemy->drillRect = enemy->hitRect = enemy->body;
    Sub_0801C010(enemy, (u32)&work->flash);
    if (Sub_0802F478(enemy->gs) == TRUE)
        work->isGrabbed = FALSE;
}

// 0x0809CBA0
u32 Sub_0809CBA0(struct Enemy *enemy, struct EnemyHit *hit)
{
    return 0;
}

// 0x0809CBA4
u32 Sub_0809CBA4(struct Enemy *enemy, struct DrillHit *hit)
{
    struct ChainBossCore *work = ENEMY_WORK(enemy, ChainBossCore);
    s32 oldHitPoints;
    u32 result;

    if (Sub_080561FC(enemy) != NULL)
    {
        oldHitPoints = enemy->hitPoints;
        result = Sub_0801B4B4(enemy, hit, CORE_HIT_FLAGS);
        Sub_0807DC90(work->hpBar, oldHitPoints, enemy->hitPoints);
        if (result == 2)
        {
            Sub_0809D230(enemy, work, CORE_PHASE_KILLED);
            Sub_08029E54(SOUND_CORE_KILLED);
        }
        else if (result == 1)
        {
            Sub_08029E54(SOUND_CORE_HIT);
            Sub_0809D230(enemy, work, CORE_PHASE_HIT);
            if (oldHitPoints == work->grabHitPoints)
                Sub_08029E54(SOUND_CORE_FIRST_HIT);
        }
    }
    return 0;
}

// 0x0809CC34
u32 Sub_0809CC34(struct Enemy *enemy, struct DrillHit *hit)
{
    struct ChainBossCore *work = ENEMY_WORK(enemy, ChainBossCore);
    s32 result;

    if (work->invincible > 0 || work->isUntouchable)
        return 0;

    if (hit->direction != 1)
    {
        if (Sub_080562A8(enemy) == 1)
            Sub_0801BFE4(enemy, (u32)&work->flash, 0);
        return 0;
    }

    work->side = hit->direction;
    result = Sub_08056294(enemy, &enemy->body);
    if (result == 1)
    {
        Sub_0809D808(&work->sprites, 1);
        if (!work->isGrabbed)
        {
            work->grabHitPoints = enemy->hitPoints;
            work->isGrabbed = TRUE;
        }
    }
    else if (result == 0)
    {
        return 0;
    }
    return 1;
}

// 0x0809CCBC
void Sub_0809CCBC(struct Enemy *enemy)
{
    struct ChainBossCore *work = ENEMY_WORK(enemy, ChainBossCore);

    Sub_0809D400(&work->sprites);
}

// 0x0809CCC8
void Sub_0809CCC8(struct Enemy *enemy)
{
    struct ChainBossCore *work = ENEMY_WORK(enemy, ChainBossCore);

    work->savedPriority = work->sprites.core->oam.bits.priority;
    Sub_0809D43C(&work->sprites);
}

// 0x0809CCEC
void Sub_0809CCEC(struct Enemy *enemy)
{
    struct ChainBossCore *work = ENEMY_WORK(enemy, ChainBossCore);

    Sub_0809D478(&work->sprites, &enemy->pos, CORE_PRIORITY);
    Sub_0809D508(&work->sprites, enemy->gs, &enemy->pos);
    if (work->hidden)
        work->sprites.core->hidden = TRUE;
    work->sprites.core->oam.bits.priority = work->savedPriority;
}

// 0x0809CD48
// Flies into the room and lands on its place
u32 Sub_0809CD48(struct Enemy *enemy, struct ChainBossCore *work)
{
    struct MapRect area;
    struct MapRect view;
    s32 oldAngle;

    if (work->introSkipped == TRUE)
    {
        work->introSkipped = FALSE;
        work->hidden = FALSE;
        work->movesCamera = FALSE;
        enemy->pos = enemy->spawnPos;
        work->sprites.core->oam.bits.priority = 3;
        work->boss->glowLevel = 0;
        work->boss->glowSpeed = 0;
        work->boss->glow = GLOW_OFF;
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = 0;
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_STEP(enemy) = 100;
    }

    work->isUntouchable = TRUE;
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        work->hidden = TRUE;
        if (Sub_0809F7B8(work->boss) == TRUE)
            ENEMY_STEP(enemy)++;
        break;
    case 1:
        ENEMY_COUNT2(enemy)++;
        if (ENEMY_COUNT2(enemy) <= 30)
            break;
        Sub_0800FCD8(enemy->gs, &area);
        enemy->pos.x -= 16;
        enemy->pos.y -= 16;
        enemy->speed.x.fixed = 0;
        enemy->speed.x.part.pixel = area.right - enemy->pos.x + 32;
        work->angleSpeedX = 0x400;
        work->angleSpeedY = work->angleSpeedX + 0xCC;
        Sub_0801CECC(enemy);
        work->hidden = FALSE;
        Sub_08029E54(SOUND_CORE_FLIES);
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 2:
        enemy->pos.x = Cos(work->angleX >> 8, enemy->speed.x.part.pixel) + enemy->fixedPos.x.part.pixel;
        enemy->pos.y = Sin(work->angleY >> 8, 56) + enemy->fixedPos.y.part.pixel;
        oldAngle = work->angleX >> 8;
        work->angleX += work->angleSpeedX;
        work->angleY += work->angleSpeedY;
        Sub_0800E014(enemy->gs, &view);
        if (ENEMY_COUNT2(enemy) == 0 && enemy->pos.x < view.left + 120)
        {
            ENEMY_COUNT2(enemy)++;
            Sub_08048B70(enemy->gs, &enemy->pos, TRUE, 8);
            work->movesCamera = TRUE;
        }
        if (oldAngle < 0x40 && work->angleX >> 8 >= 0x40)
        {
            enemy->speed.x.part.pixel /= 2;
        }
        else if (oldAngle < 0x80 && work->angleX >> 8 >= 0x80)
        {
            work->sprites.core->oam.bits.priority = 3;
        }
        else if (oldAngle < 0xA0 && work->angleX >> 8 >= 0xA0)
        {
            Sub_0801CECC(enemy);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        enemy->fixedPos.x.fixed += 0x88000;
        enemy->pos.x = enemy->fixedPos.x.part.pixel;
        if (enemy->pos.x >= enemy->spawnPos.x)
        {
            enemy->pos.x = enemy->spawnPos.x;
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 4:
        if (++ENEMY_COUNT2(enemy) > 20)
        {
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 5:
        enemy->fixedPos.y.fixed += 0xA0000;
        enemy->pos.y = enemy->fixedPos.y.part.pixel;
        if (enemy->pos.y > enemy->spawnPos.y + 16)
        {
            enemy->pos.y = enemy->spawnPos.y + 16;
            Sub_0801CECC(enemy);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 6:
        ENEMY_COUNT2(enemy)++;
        switch (ENEMY_COUNT2(enemy))
        {
        case 1:
            Sub_08029E54(SOUND_CORE_LANDS);
            Sub_0809F7E8(work->boss, GLOW_PULSE);
            break;
        case 40:
            Sub_0809F7E8(work->boss, GLOW_PULSE);
            break;
        case 70:
            Sub_08048BE4();
            work->movesCamera = FALSE;
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
            break;
        }
        break;
    case 7:
        enemy->fixedPos.y.fixed -= 0x10000;
        enemy->pos.y = enemy->fixedPos.y.part.pixel;
        if (enemy->pos.y <= enemy->spawnPos.y)
        {
            enemy->pos.y = enemy->spawnPos.y;
            ENEMY_STEP(enemy)++;
        }
        break;
    default:
        work->isUntouchable = FALSE;
        Sub_0801CECC(enemy);
        Sub_0809F7C8(work->boss, TRUE);
        break;
    }
    work->cameraOffset.x += enemy->pos.x - enemy->prevPos.x;
    work->cameraOffset.y += enemy->pos.y - enemy->prevPos.y;
    return CORE_CONTINUE;
}

// 0x0809D0AC
u32 Sub_0809D0AC(struct Enemy *enemy, struct ChainBossCore *work)
{
    return CORE_CONTINUE;
}

// 0x0809D0B0
// The player drills into the core until it has taken enough damage
u32 Sub_0809D0B0(struct Enemy *enemy, struct ChainBossCore *work)
{
    work->isDrilled = TRUE;
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0809D788(&work->sprites, (s8)work->side);
        Sub_0809F7E8(work->boss, GLOW_FADE);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (Sub_080561FC(enemy) == NULL)
        {
            work->isDrilled = FALSE;
            return CORE_PHASE_IDLE;
        }
        if (work->grabHitPoints - enemy->hitPoints >= MAX_GRAB_DAMAGE)
        {
            work->isDrilled = FALSE;
            work->invincible = CORE_INVINCIBLE_TIME;
            Sub_080561A4(enemy);
            Sub_0809D750(&work->sprites, &enemy->pos);
            Sub_080323AC(enemy->gs, 0, -8);
            return CORE_PHASE_IDLE;
        }
        break;
    }
    return CORE_CONTINUE;
}

// 0x0809D15C
// Flies out of the room
u32 Sub_0809D15C(struct Enemy *enemy, struct ChainBossCore *work)
{
    struct MapRect area;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        work->invincible = CORE_INVINCIBLE_TIME;
        Sub_0809D750(&work->sprites, &enemy->pos);
        if (Sub_080561A4(enemy) == TRUE)
            Sub_080323AC(enemy->gs, 0, -8);
        Sub_0806763C(enemy->gs, 1, 0);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (++ENEMY_COUNT2(enemy) > 20)
        {
            Sub_0801CECC(enemy);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        Sub_0800FCD8(enemy->gs, &area);
        if (Sub_08012D78(&area, &enemy->body) == TRUE)
        {
            enemy->fixedPos.x.fixed += 0x18000;
            enemy->pos.x = enemy->fixedPos.x.part.pixel;
            enemy->pos.y = Sin(ENEMY_COUNT2(enemy), 10) + enemy->fixedPos.y.part.pixel;
            ENEMY_COUNT2(enemy) += 10;
        }
        else
        {
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        return CORE_DELETE;
    }
    return CORE_CONTINUE;
}

// 0x0809D230
void Sub_0809D230(struct Enemy *enemy, struct ChainBossCore *work, u32 phase)
{
    ENEMY_PHASE(enemy) = phase;
    ENEMY_STEP(enemy) = 0;
    ENEMY_COUNT2(enemy) = 0;
}

// ---------------------------------------------------------------- Sprites of a core

// 0x0809D244
void Sub_0809D244(struct CoreSpriteSet *set, const struct MapOffset *pos, u32 priority, u32 isScaled)
{
    struct SpriteTemplate template = {2, 1, 5};
    s32 i;

    set->isScaled = isScaled;
    set->core = Sprite_CreateRetryWithTiles(&template, pos->x, pos->y, priority, gUnk_083F3B88);
    set->core->oam.bits.paletteNum = Sub_08012810(PALETTE_CORE);
    set->core->useCamera = TRUE;
    SpriteAnim_Start(set->core, 0, 0);
    SpriteAnim_Update(set->core, gUnk_083F3BD0);
    Sub_08006BF4(set->core, 3);
    if (isScaled == TRUE)
    {
        SpriteAffine_Update(set->core->oam.bits.matrixNum, gUnk_083F3C30[set->anim]);
        SpriteAffine_Restart(set->core->oam.bits.matrixNum, 0, 0);
    }

    template.shapeSize = 3;
    set->ring = Sprite_CreateRetryWithTiles(&template, pos->x, pos->y, priority - 1, gUnk_083F3BA8);
    set->ring->oam.bits.paletteNum = set->core->oam.bits.paletteNum;
    set->ring->useCamera = TRUE;
    SpriteAnim_Start(set->ring, 0, 0);
    SpriteAnim_Update(set->ring, gUnk_083F3C78);
    Sub_08006BF4(set->ring, 3);

    template.shapeSize = 1;
    set->parts[0] = Sprite_CreateRetryWithTiles(&template, pos->x, pos->y, priority - 2, gUnk_083F3BB0);
    set->parts[0]->oam.bits.paletteNum = set->core->oam.bits.paletteNum;
    set->parts[0]->useCamera = TRUE;
    SpriteAnim_Start(set->parts[0], 0, 0);
    for (i = 1; i < CORE_PART_COUNT; i++)
    {
        set->parts[i] = Sprite_CreateRetry(&template, pos->x, pos->y, priority - 2);
        set->parts[i]->oam.bits.paletteNum = set->core->oam.bits.paletteNum;
        set->parts[i]->useCamera = TRUE;
        SpriteAnim_Start(set->parts[i], 0, 0);
        SET_TILE(set->parts[i], set->parts[0]->tileNum);
    }
}

// 0x0809D400
void Sub_0809D400(struct CoreSpriteSet *set)
{
    s32 i;

    Sprite_DisableAffine(set->core);
    Sprite_Destroy(set->core);
    Sprite_DisableAffine(set->ring);
    Sprite_Destroy(set->ring);
    Sprite_Destroy(set->parts[0]);
    for (i = 1; i < CORE_PART_COUNT; i++)
        CLEAR_SPRITE(set->parts[i]);
}

// 0x0809D43C
// Frees the sprites, but keeps their animations
void Sub_0809D43C(struct CoreSpriteSet *set)
{
    Sub_0801BF68(&set->coreAffine, set->core->oam.bits.matrixNum);
    Sub_0801BF68(&set->ringAffine, set->ring->oam.bits.matrixNum);
    Sub_0801BF48(&set->partAnim, set->parts[0]);
    Sub_0809D400(set);
}

// 0x0809D478
void Sub_0809D478(struct CoreSpriteSet *set, const struct MapOffset *pos, u32 priority)
{
    s32 i;

    Sub_0809D244(set, pos, priority, set->isScaled);
    Sub_0801BF7C(&set->coreAffine, set->core->oam.bits.matrixNum);
    Sub_0801BF7C(&set->ringAffine, set->ring->oam.bits.matrixNum);
    Sub_0801BF58(&set->partAnim, set->parts[0]);
    Sub_0809D65C(set, TRUE);
    if (set->shakeAxis == 1)
        set->core->offsetX = set->shake;
    else if (set->shakeAxis == 2)
        set->core->offsetY = set->shake;
    if (set->hidden == TRUE)
        set->core->hidden = TRUE;
    if (!set->showsRing)
        set->ring->hidden = TRUE;
    if (!set->showsParts)
    {
        for (i = 0; i < CORE_PART_COUNT; i++)
            set->parts[i]->hidden = TRUE;
    }
}

// 0x0809D508
void Sub_0809D508(struct CoreSpriteSet *set, struct GameState *gs, const struct MapOffset *pos)
{
    struct MapRect view;
    struct MapRect rect;
    bool32 hidden;
    s32 i;

    Sub_0800E014(gs, &view);
    if (set->shakeAxis != 0)
        set->shake *= -1;
    set->core->x = pos->x;
    set->core->y = pos->y;
    set->core->offsetX = 0;
    set->core->offsetY = 0;
    if (set->shakeAxis == 1)
        set->core->offsetX = set->shake;
    else if (set->shakeAxis == 2)
        set->core->offsetY = set->shake;

    if (!set->hidden)
    {
        Sub_08012C08(&rect, pos, 17, 16);
        if (Sub_08012D78(&view, &rect) == TRUE)
            set->core->hidden = FALSE;
        else
            set->core->hidden = TRUE;
    }
    else
    {
        set->core->hidden = TRUE;
    }

    if (set->showsRing == TRUE)
    {
        set->ring->x = set->ringPos.x;
        set->ring->y = set->ringPos.y;
        Sub_08012C08(&rect, &set->ringPos, 32, 32);
        if (Sub_08012D78(&rect, &view) == TRUE)
            set->ring->hidden = FALSE;
        else
            set->ring->hidden = TRUE;
    }
    else
    {
        set->ring->hidden = TRUE;
    }

    if (set->showsParts == TRUE)
    {
        Sub_08012C08(&rect, pos, 32, 32);
        if (Sub_08012D78(&rect, &view) == TRUE)
            hidden = FALSE;
        else
            hidden = TRUE;
        for (i = 0; i < CORE_PART_COUNT; i++)
        {
            set->parts[i]->x = pos->x + gUnk_083F3C98[set->direction][i].x;
            set->parts[i]->y = pos->y + gUnk_083F3C98[set->direction][i].y;
            set->parts[i]->hidden = hidden;
        }
    }
    else
    {
        for (i = 0; i < CORE_PART_COUNT; i++)
            set->parts[i]->hidden = TRUE;
    }
}

// 0x0809D65C
void Sub_0809D65C(struct CoreSpriteSet *set, u32 isPaused)
{
    s32 i;

    if (!isPaused)
    {
        SpriteAffine_Update(set->core->oam.bits.matrixNum, gUnk_083F3C08);
        SpriteAnim_Update(set->core, gUnk_083F3BF8[set->anim]);
    }
    else
    {
        SpriteAnim_ApplyFrame(set->core, gUnk_083F3BF8[set->anim]);
    }

    if (set->showsRing == TRUE && !isPaused)
    {
        SpriteAffine_Update(set->ring->oam.bits.matrixNum, gUnk_083F3C80);
        if (SpriteAffine_IsEnded(set->ring->oam.bits.matrixNum))
            set->showsRing = FALSE;
    }

    if (set->showsParts == TRUE)
    {
        if (!isPaused)
        {
            SpriteAnim_Update(set->parts[0], gUnk_083F3CB8);
            if (set->parts[0]->anim.event == 1)
                set->showsParts = FALSE;
        }
        else
        {
            SpriteAnim_ApplyFrame(set->parts[0], gUnk_083F3CB8);
        }
        for (i = 0; i < CORE_PART_COUNT; i++)
        {
            set->parts[i]->oam.bits.matrixNum = gUnk_083F3C98[set->direction][i].hFlip << 3
                                              | gUnk_083F3C98[set->direction][i].vFlip << 4;
        }
    }
}

// 0x0809D750
void Sub_0809D750(struct CoreSpriteSet *set, const struct MapOffset *pos)
{
    Sub_08029E54(SOUND_RING);
    SpriteAnim_Start(set->ring, 0, 0);
    SpriteAffine_Start(set->ring->oam.bits.matrixNum, 0, 0);
    set->ringPos = *pos;
    set->showsRing = TRUE;
}

// 0x0809D788
void Sub_0809D788(struct CoreSpriteSet *set, s32 direction)
{
    SpriteAnim_Start(set->parts[0], 0, 0);
    set->direction = direction;
    set->showsParts = TRUE;
}

// 0x0809D7A4
void Sub_0809D7A4(struct CoreSpriteSet *set, u32 anim)
{
    if (anim == ANIM_HIDE)
    {
        set->hidden = TRUE;
    }
    else if (anim == ANIM_SHOW)
    {
        set->hidden = FALSE;
    }
    else if (set->anim != anim)
    {
        set->anim = anim;
        SpriteAnim_Start(set->core, 0, 0);
        if (set->isScaled == TRUE)
        {
            SpriteAffine_Update(set->core->oam.bits.matrixNum, gUnk_083F3C30[anim]);
            SpriteAffine_Restart(set->core->oam.bits.matrixNum, 0, 0);
        }
    }
}

// 0x0809D808
void Sub_0809D808(struct CoreSpriteSet *set, u32 shakeAxis)
{
    if (shakeAxis == 0)
    {
        set->shakeAxis = 0;
        set->shake = 0;
    }
    else
    {
        set->shakeAxis = shakeAxis;
        set->shake = 2;
    }
}

// ---------------------------------------------------------------- Sparks

// 0x0809D820
// Two rings of sparks
void Sub_0809D820(const struct MapOffset *pos)
{
    struct CoreSparkParams params;
    s32 count = SPARK_COUNT;
    s32 i;

    params.speed = 0x700;
    params.delay = 0;
    for (i = 0; i < count; i++)
    {
        params.speed = Mod(Random(), 0x200) + 0x700;
        params.angle = (0x10000 / count * i) >> 8;
        if (params.angle < 0x10)
            params.kind = 0;
        else if (params.angle < 0x30)
            params.kind = 1;
        else if (params.angle < 0x50)
            params.kind = 2;
        else if (params.angle < 0x70)
            params.kind = 3;
        else if (params.angle < 0x90)
            params.kind = 4;
        else if (params.angle < 0xB0)
            params.kind = 5;
        else if (params.angle < 0xD0)
            params.kind = 6;
        else if (params.angle < 0xF0)
            params.kind = 7;
        else
            params.kind = 0;
        if (Sub_0807E46C(&gUnk_083F3CF0, pos->x, pos->y, 0, (u32)&params) == NULL)
            return;
    }

    params.delay = 4;
    for (i = 0; i < count; i++)
    {
        if (Random() & 1)
            params.kind = 8;
        else
            params.kind = 9;
        params.speed = Mod(Random(), 0x200) + 0x700;
        params.angle = ((0x10000 / count * i) >> 8) + 0x18;
        if (Sub_0807E46C(&gUnk_083F3CF0, pos->x, pos->y, 0, (u32)&params) == NULL)
            return;
    }
}

// 0x0809D9B0
bool32 Sub_0809D9B0(struct Entity *entity, struct CoreSparkFx *fx)
{
    fx->params = *(struct CoreSparkParams *)Sub_0807E620(entity);
    Sub_08012BAC(&fx->start, entity->x, entity->y);
    if (Sub_0809DAE0(entity, fx) == NULL)
        return FALSE;
    return TRUE;
}

// 0x0809D9EC
void Sub_0809D9EC(struct Entity *entity, struct CoreSparkFx *fx)
{
    struct MapRect rect;

    if (fx->timer < fx->params.delay)
    {
        fx->timer++;
        return;
    }

    fx->sprite->hidden = FALSE;
    Sub_08012B84(&rect, entity->x - 16, entity->y - 16, entity->x + 16, entity->y + 16);
    if (!Sub_0800DDD4((struct GameState *)entity->unk24, &rect))
    {
        Sub_0807E4B4(entity);
        return;
    }
    entity->x = fx->start.x + Sin(fx->params.angle, fx->distance >> 8);
    entity->y = fx->start.y + Cos(fx->params.angle, fx->distance >> 8);
    fx->distance += fx->params.speed;
    if (fx->params.kind == 8 || fx->params.kind == 9)
    {
        fx->drag += 0x20;
        if (fx->drag > fx->params.speed - 0x100)
            fx->drag = fx->params.speed - 0x100;
    }
    fx->distance -= fx->drag;
    fx->sprite->x = entity->x;
    fx->sprite->y = entity->y;
}

// 0x0809DABC
void Sub_0809DABC(struct Entity *entity, struct CoreSparkFx *fx)
{
    Sub_0809DCB0(entity, fx);
}

// 0x0809DAC8
void Sub_0809DAC8(struct Entity *entity, struct CoreSparkFx *fx)
{
    Sub_0809DAE0(entity, fx);
}

// 0x0809DAD4
void Sub_0809DAD4(struct Entity *entity, struct CoreSparkFx *fx)
{
    Sub_0809DCB0(entity, fx);
}

// 0x0809DAE0
struct SpriteObj *Sub_0809DAE0(struct Entity *entity, struct CoreSparkFx *fx)
{
    struct SpriteTemplate template = {1, 1, 3};
    struct SpriteObj *sprite;
    u32 size = SPARK_TILES_SIZE / 2;
    u32 hFlip;
    u32 vFlip;
    u32 tileNum;

    template.paletteNum = Sub_08012810(Sub_080126B4(ENEMY_TYPE_CORE));
    sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&template, entity->x, entity->y, 50);
    if (sprite == NULL)
        return NULL;

    if (gUnk_0203917C.tileNums[0] == 0 && gUnk_0203917C.tileNums[1] == 0)
    {
        gUnk_0203917C.tileNums[0] = Sub_08048684();
        gUnk_0203917C.tileNums[1] = Sub_08048684();
        Dma_RequestCopy(gUnk_083F0530, (void *)(0x06010000 + gUnk_0203917C.tileNums[0] * 32), SPARK_TILES_SIZE, 1);
        Dma_RequestCopy(gUnk_083F0530 + SPARK_TILES_SIZE, (void *)(0x06010000 + gUnk_0203917C.tileNums[1] * 32), size, 1);
    }

    hFlip = FALSE;
    vFlip = FALSE;
    switch (fx->params.kind)
    {
    case 0:
        tileNum = gUnk_0203917C.tileNums[0] + 12;
        break;
    case 1:
        tileNum = gUnk_0203917C.tileNums[0] + 4;
        vFlip = TRUE;
        break;
    case 2:
        tileNum = gUnk_0203917C.tileNums[0] + 8;
        hFlip = TRUE;
        break;
    case 3:
        tileNum = gUnk_0203917C.tileNums[0];
        hFlip = TRUE;
        break;
    case 4:
        tileNum = gUnk_0203917C.tileNums[0] + 12;
        vFlip = TRUE;
        break;
    case 5:
        tileNum = gUnk_0203917C.tileNums[0] + 4;
        hFlip = TRUE;
        break;
    case 6:
        tileNum = gUnk_0203917C.tileNums[0] + 8;
        break;
    case 7:
        tileNum = gUnk_0203917C.tileNums[0];
        vFlip = TRUE;
        break;
    case 8:
        tileNum = gUnk_0203917C.tileNums[1];
        break;
    default:
        tileNum = gUnk_0203917C.tileNums[1] + 4;
        break;
    }
    gUnk_0203917C.userCount++;
    sprite->useCamera = TRUE;
    sprite->hidden = TRUE;
    sprite->oam.bits.matrixNum |= hFlip << 3 | vFlip << 4;
    SET_TILE(sprite, tileNum);
    SpriteAnim_Start(sprite, 0, 0);
    fx->sprite = sprite;
    return sprite;
}

// 0x0809DCB0
void Sub_0809DCB0(struct Entity *entity, struct CoreSparkFx *fx)
{
    u32 zero;

    CLEAR_SPRITE(fx->sprite);
    if (--gUnk_0203917C.userCount == 0)
    {
        Sub_0804869C(gUnk_0203917C.tileNums[0]);
        Sub_0804869C(gUnk_0203917C.tileNums[1]);
        zero = 0;
        CpuSet(&zero, &gUnk_0203917C, CPU_SET_SRC_FIXED | CPU_SET_32BIT | sizeof(gUnk_0203917C) / 4);
    }
}
