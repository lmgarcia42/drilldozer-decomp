#include "engine_ab1cc.h"

#define ARM_LENGTH      32
#define KEY_START       0x0008
#define SCALE_MAX       0x200
#define VRAM_TILES      ((void *)0x06014000)

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_0800DDB4(struct GameState *gs, s16 x, s16 y, s16 *outX, s16 *outY);    // World to screen
extern void Sub_0800E278(struct GameState *gs, struct MapOffset *out);
extern void Sub_0800FCE4(struct GameState *gs, struct MapRect *out);                    // Camera area
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);                    // Load palette

// 0x080AB1CC
void Sub_080AB1CC(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct ArmBoss *work = ENEMY_WORK(enemy, ArmBoss);
    s32 i;

    work->pos.x.fixed = enemy->pos.x << 16;
    work->pos.y.fixed = enemy->pos.y << 16;
    work->scale = 0x100;
    work->bgAngle = 0;
    work->shakeX = 1;
    work->shakeY = -1;
    work->level = 0;
    work->sprites = AllocZeroed(sizeof(struct ArmBossSprites));

    work->sprites->sprites[0] = Sub_080ABA30(enemy, 3, 0x340);
    work->sprites->sprites[0]->priority = 0x9B;
    work->sprites->sprites[0]->oam.bits.priority = 3;
    for (i = 0; i < ARM_BOSS_EDGE_COUNT; i++)
    {
        work->sprites->sprites[i + 1] = Sub_080ABA30(enemy, 3, 0x200);
        work->sprites->sprites[i + 1]->priority = 0x9A;
    }
    work->armMatrix = SpriteMatrix_AllocFrom(6, 26);
    for (i = 0; i < 3; i++)
    {
        work->sprites->sprites[i + 5] = Sub_080ABA30(enemy, 3, 0x240);
        work->sprites->sprites[i + 5]->priority = 0x99;
        work->sprites->sprites[i + 5]->oam.bits.affineMode = 1;
        work->sprites->sprites[i + 5]->oam.bits.matrixNum = work->armMatrix;
    }
    work->sprites->sprites[8] = Sub_080ABA30(enemy, 2, 0x380);
    work->sprites->sprites[8]->priority = 0x98;
    work->sprites->sprites[8]->oam.bits.affineMode = 1;
    work->coreMatrix = SpriteMatrix_AllocFrom(6, 26);
    work->sprites->sprites[8]->oam.bits.matrixNum = work->coreMatrix;
    work->sprites->sprites[9] = Sub_080ABA30(enemy, 2, 0x390);
    work->sprites->sprites[9]->priority = 0x98;
}

// 0x080AB334
void Sub_080AB334(struct Enemy *enemy)
{
    struct ArmBoss *work = ENEMY_WORK(enemy, ArmBoss);
    s32 i;

    Sub_080AB430(enemy);
    Sub_080AB654(enemy);
    Sub_080AB7FC(enemy);
    Sub_080ABAFC(enemy, enemy->pos.x, enemy->pos.y, work->scale, work->scale, work->bgAngle);
    for (i = 0; i < ARM_BOSS_EDGE_COUNT; i++)
        SpriteAnim_Update(work->sprites->sprites[i + 1], gUnk_08412030[i]);
    for (i = 0; i < ARM_BOSS_SPRITE_COUNT; i++)
    {
        struct MapRect rect;
        struct MapOffset center;

        center.x = work->sprites->sprites[i]->x;
        center.y = work->sprites->sprites[i]->y;
        if (i < 8)
            Sub_08012C08(&rect, &center, 32, 32);
        else
            Sub_08012C08(&rect, &center, 16, 16);
        if (Sub_0800DDD4(enemy->gs, &rect) == TRUE)
            work->sprites->sprites[i]->hidden = FALSE;
        else
            work->sprites->sprites[i]->hidden = TRUE;
    }
}

// 0x080AB414
void Sub_080AB414(struct Enemy *enemy)
{
}

// 0x080AB418
void Sub_080AB418(struct Enemy *enemy)
{
    Sub_080AB414(enemy);
}

// 0x080AB424
void Sub_080AB424(struct Enemy *enemy)
{
}

// 0x080AB428
u32 Sub_080AB428(struct Enemy *enemy, struct EnemyHit *hit)
{
    return 0;
}

// 0x080AB42C
u32 Sub_080AB42C(struct Enemy *enemy, struct DrillHit *hit)
{
    return 0;
}

// 0x080AB430
void Sub_080AB430(struct Enemy *enemy)
{
    struct ArmBoss *work = ENEMY_WORK(enemy, ArmBoss);
    struct MapRect camera;
    u8 index;

    Sub_0800FCE4(enemy->gs, &camera);
    switch (work->state)
    {
    case ARM_BOSS_START:
        work->timer = 9;
        work->state++;
        break;
    case ARM_BOSS_GROW:
        if (work->scale < SCALE_MAX)
        {
            work->scale += 4;
            work->bgAngle += 0x200;
            work->coreAngle += 0x200;
        }
        else
        {
            work->state = ARM_BOSS_CHARGE;
        }
        work->timer--;
        if (work->timer == 0)
        {
            work->timer = 16;
            work->state = ARM_BOSS_SHRINK;
        }
        break;
    case ARM_BOSS_SHRINK:
        if (work->timer > 14)
        {
            work->scale -= 2;
            work->bgAngle -= 0x100;
            work->coreAngle -= 0x100;
        }
        work->timer--;
        if (work->timer == 0)
        {
            work->timer = 9;
            work->state = ARM_BOSS_GROW;
        }
        break;
    case ARM_BOSS_CHARGE:
        work->speedIndex.fixed = gUnk_08412000[work->level];
        work->state = ARM_BOSS_LAUNCH;
        work->timer = 32;
        // fall through
    case ARM_BOSS_LAUNCH:
        work->timer--;
        if (work->timer != 0)
            break;
        if (camera.right / 2 > enemy->pos.x)
            work->speed.x.fixed = gUnk_08411FB4[work->speedIndex.part.pixel];
        else
            work->speed.x.fixed = -gUnk_08411FB4[work->speedIndex.part.pixel];
        if (camera.bottom / 2 > enemy->pos.y)
            work->speed.y.fixed = gUnk_08411FB4[work->speedIndex.part.pixel];
        else
            work->speed.y.fixed = -gUnk_08411FB4[work->speedIndex.part.pixel];
        work->state = ARM_BOSS_FLY;
        // fall through
    case ARM_BOSS_FLY:
        if (work->scale > gUnk_08411FAC[work->level])
        {
            work->scale--;
            work->bgAngle -= 0x80;
            work->coreAngle -= 0x80;
            work->speedIndex.fixed -= gUnk_08412000[work->level] / (SCALE_MAX - gUnk_08411FAC[work->level]);
            index = work->speedIndex.part.pixel;
            if (work->speed.x.fixed > 0)
                work->speed.x.fixed = gUnk_08411FB4[index];
            else
                work->speed.x.fixed = -gUnk_08411FB4[index];
            if (work->speed.y.fixed > 0)
                work->speed.y.fixed = gUnk_08411FB4[index];
            else
                work->speed.y.fixed = -gUnk_08411FB4[index];
        }
        else
        {
            work->speedIndex.fixed = 0;
            work->timer = 32;
            work->state = ARM_BOSS_SLOW_DOWN;
        }
        break;
    case ARM_BOSS_SLOW_DOWN:
        work->timer--;
        if (work->timer == 0)
        {
            work->speed.x.fixed = 0;
            work->speed.y.fixed = 0;
            work->timer = 32;
            work->state = ARM_BOSS_WAIT;
        }
        break;
    case ARM_BOSS_WAIT:
        work->timer--;
        if (work->timer == 0)
            work->state = ARM_BOSS_START;
        break;
    }
}

// 0x080AB654
// Moves the body, bouncing off the edges of the camera area
void Sub_080AB654(struct Enemy *enemy)
{
    struct ArmBoss *work = ENEMY_WORK(enemy, ArmBoss);
    struct MapRect camera;
    u16 radius = 0x4300 / work->scale;
    s32 margin;
    s32 limitX, limitY;

    Sub_0800FCE4(enemy->gs, &camera);
    camera.left += 16;
    camera.right -= 16;
    camera.top += 16;
    camera.bottom -= 16;
    work->pos.x.fixed += work->speed.x.fixed;
    work->pos.y.fixed += work->speed.y.fixed;
    margin = 0x30;
    if (work->speed.x.fixed < 0)
    {
        limitX = (camera.left + (radius + margin)) << 16;
        if (work->pos.x.fixed < limitX)
        {
            work->pos.x.fixed = limitX;
            work->speed.x.fixed = -work->speed.x.fixed;
        }
    }
    else
    {
        limitX = (camera.right - (radius + margin)) << 16;
        if (work->pos.x.fixed > limitX)
        {
            work->pos.x.fixed = limitX;
            work->speed.x.fixed = -work->speed.x.fixed;
        }
    }
    margin = 0x38;
    if (work->speed.y.fixed < 0)
    {
        limitY = (camera.top + (radius + margin)) << 16;
        if (work->pos.y.fixed < limitY)
        {
            work->pos.y.fixed = limitY;
            work->speed.y.fixed = -work->speed.y.fixed;
        }
    }
    else
    {
        limitY = (camera.bottom - (radius + margin)) << 16;
        if (work->pos.y.fixed > limitY)
        {
            work->pos.y.fixed = limitY;
            work->speed.y.fixed = -work->speed.y.fixed;
        }
    }
    if (work->speedIndex.fixed != 0)
    {
        work->shakeX *= -1;
        work->shakeY *= -1;
    }
    enemy->pos.x = work->pos.x.part.pixel + work->shakeX;
    enemy->pos.y = work->pos.y.part.pixel + work->shakeY;

    work->sprites->sprites[1]->x = enemy->pos.x - Sin(0x20, radius);
    work->sprites->sprites[1]->y = enemy->pos.y - Cos(0x20, radius);
    work->sprites->sprites[2]->x = enemy->pos.x + Sin(0x20, radius);
    work->sprites->sprites[2]->y = enemy->pos.y - Cos(0x20, radius);
    work->sprites->sprites[3]->x = enemy->pos.x - Sin(0x20, radius);
    work->sprites->sprites[3]->y = enemy->pos.y + Cos(0x20, radius);
    work->sprites->sprites[4]->x = enemy->pos.x + Sin(0x20, radius);
    work->sprites->sprites[4]->y = enemy->pos.y + Cos(0x20, radius);
    work->sprites->sprites[0]->x = enemy->pos.x;
    work->sprites->sprites[0]->y = enemy->pos.y;
    work->sprites->sprites[8]->x = enemy->pos.x;
    work->sprites->sprites[8]->y = enemy->pos.y;
    SpriteAffine_SetAndApply(work->coreMatrix, 0x100, 0x100, work->coreAngle);
}

// 0x080AB7FC
// Turns the arm away from the middle of the screen
void Sub_080AB7FC(struct Enemy *enemy)
{
    struct ArmBoss *work = ENEMY_WORK(enemy, ArmBoss);
    u16 radius = 0x4300 / work->scale;

    switch (work->armTurn)
    {
    case 0:
        if (enemy->pos.x > 240 && enemy->pos.y > 160)
            work->armTarget = 0xE0;
        if (enemy->pos.x > 240 && enemy->pos.y < 160)
            work->armTarget = 0xA0;
        if (enemy->pos.x < 240 && enemy->pos.y > 160)
            work->armTarget = 0x20;
        if (enemy->pos.x < 240 && enemy->pos.y < 160)
            work->armTarget = 0x60;
        if (work->armTarget != work->armAngle)
        {
            if (work->armTarget > work->armAngle)
            {
                if (work->armTarget - work->armAngle > 0x80)
                    work->armTurn = 2;
                else
                    work->armTurn = 1;
            }
            else
            {
                if (work->armAngle - work->armTarget > 0x80)
                    work->armTurn = 1;
                else
                    work->armTurn = 2;
            }
        }
        break;
    case 1:
        if (work->armTarget != work->armAngle)
            work->armAngle += gUnk_0841200C[work->level];
        else
            work->armTurn = 0;
        break;
    case 2:
        if (work->armTarget != work->armAngle)
            work->armAngle -= gUnk_0841200C[work->level];
        else
            work->armTurn = 0;
        break;
    }
    work->armAngle &= 0xFF;

    work->sprites->sprites[9]->x = enemy->pos.x + Sin(work->armAngle, radius) + Sin(work->armAngle, ARM_LENGTH);
    work->sprites->sprites[9]->y = enemy->pos.y - Cos(work->armAngle, radius) - Cos(work->armAngle, ARM_LENGTH);
    work->sprites->sprites[5]->x = enemy->pos.x + Sin(work->armAngle, ARM_LENGTH);
    work->sprites->sprites[5]->y = enemy->pos.y - Cos(work->armAngle, ARM_LENGTH);
    work->sprites->sprites[6]->x = work->sprites->sprites[9]->x - Sin(work->armAngle, ARM_LENGTH);
    work->sprites->sprites[6]->y = work->sprites->sprites[9]->y + Cos(work->armAngle, ARM_LENGTH);
    work->sprites->sprites[7]->x = enemy->pos.x + (work->sprites->sprites[9]->x - enemy->pos.x) / 2;
    work->sprites->sprites[7]->y = enemy->pos.y + (work->sprites->sprites[9]->y - enemy->pos.y) / 2;
    SpriteAffine_SetAndApply(work->armMatrix, 0x100, 0x100, -(work->armAngle << 8));
}

// 0x080AB9DC
// Loads the graphics
void Sub_080AB9DC(struct GameState *gs)
{
    Bg_LoadTiles(2, gUnk_0840DB8C, 0x4000, 0);
    Bg_LoadTilemap(2, gUnk_08411B8C, 0x400, 0);
    Sub_08018E94(gUnk_08411F8C, 0xA0, 0x20);
    Bg_ShowAndSync(2);
    Dma_RequestCopy(gUnk_0840A78C, VRAM_TILES, 0x3400, 1);
}

// 0x080ABA30
// Creates a sprite that uses tiles already in VRAM
struct SpriteObj *Sub_080ABA30(struct Enemy *enemy, u8 shapeSize, u16 tile)
{
    struct SpriteTemplate template = {2, 1, 5};
    struct SpriteObj *sprite;
    u16 tileCount;

    template.paletteNum = Sub_0801C0E4(enemy);
    template.shapeSize = shapeSize;
    sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&template, enemy->pos.x, enemy->pos.y, 0x96);
    if (sprite == NULL)
    {
        Sub_0807E508();
        sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&template, enemy->pos.x, enemy->pos.y, 0x96);
    }
    sprite->useCamera = TRUE;
    switch (shapeSize)
    {
    case 7:
        tileCount = 32;
        break;
    case 3:
        tileCount = 64;
        break;
    case 1:
        tileCount = 4;
        break;
    case 2:
    default:
        tileCount = 16;
        break;
    }
    sprite->oam.bits.tileNum = tile;
    sprite->tileNum = tile;
    sprite->tileCount = tileCount;
    sprite->vramAllocated = FALSE;
    sprite->tiles = NULL;
    return sprite;
}

// 0x080ABAFC
// Places the affine background at a position in the room
void Sub_080ABAFC(struct Enemy *enemy, u16 x, u16 y, u16 scaleX, u16 scaleY, s32 angle)
{
    s16 screenX, screenY;
    struct MapOffset shake;

    Sub_0800DDB4(enemy->gs, x, y, &screenX, &screenY);
    Sub_0800E278(enemy->gs, &shake);
    screenX -= shake.x;
    screenY -= shake.y;
    Bg_SetAffineParams(2, 0x8000, 0x8000, screenX, screenY, scaleX, scaleY, angle);
}

// 0x080ABB88
void Sub_080ABB88(struct GameState *gs, u16 lockFlags)
{
    GameState_SetLockFlags(gs, lockFlags);
    GameState_InitStickyLockFlags(gs, lockFlags);
}

// 0x080ABBA4
void Sub_080ABBA4(struct GameState *gs, u16 lockFlags)
{
    GameState_ResetStickyLockFlags(gs);
    GameState_ClearLockFlags(gs, lockFlags);
}

// 0x080ABBC0
void Sub_080ABBC0(struct Task *task, struct ScriptedKeys *script)
{
    if (script->done)
    {
        Free(script);
        Task_Destroy(task);
    }
    switch (script->state)
    {
    case 0:
        script->gs->keys.held &= KEY_START;
        script->gs->keys.pressed &= KEY_START;
        if (script->timer != 0)
            script->state++;
        break;
    case 1:
        script->gs->keys.held = script->keys;
        script->gs->keys.pressed &= KEY_START;
        script->timer--;
        if (script->timer == 0)
            script->state = 0;
        break;
    }
}
