#include "engine_5a078.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern u8 Sub_0800F920(struct GameState *gs, s16 x, s16 y);
extern bool32 Sub_0800FA0C(struct GameState *gs, const struct MapOffset *pos);
extern void Sub_0800FCE4(struct GameState *gs, struct MapRect *out);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_080118BC(struct GameState *gs, u32 hide);
extern u32 Sub_08011A50(struct GameState *gs, u32 flags);
extern u16 Sub_08015ED0(struct GameState *gs);
extern bool8 Sub_08016608(u8 blockId);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern s32 Sub_080304C8(struct GameState *gs);
extern void Sub_08073284(struct GameState *gs);
extern void Sub_080AD21C(s32 x, s32 y, u32 paletteId);
extern void Sub_080B1850(s32 x, s32 y, s32 isLarge);
extern void Sub_080B1E40(s32 x, s32 y, s32 isLarge);

#define TILE_ROW_SIZE   0x400

// 0x0805A078
void Sub_0805A078(struct SwitchBlocks *blocks)
{
    u16 tile = Sub_08015ED0(blocks->gs);
    u8 *destA = (u8 *)(VRAM + (tile + 0x100) * 32);
    u8 *destB = (u8 *)(VRAM + (tile + 0x102) * 32);

    Dma_RequestCopy(blocks->tiles[0], destA, 0x40, 1);
    Dma_RequestCopy(blocks->tiles[1], destA + TILE_ROW_SIZE, 0x40, 1);
    Dma_RequestCopy(blocks->tiles[2], destB, 0x40, 1);
    Dma_RequestCopy(blocks->tiles[3], destB + TILE_ROW_SIZE, 0x40, 1);
}

// 0x0805A0F0
void Sub_0805A0F0(struct Task *task)
{
    void *blocks = Task_GetArg(task);

    Task_Destroy(task);
    Free(blocks);
}

// 0x0805A10C
bool32 Sub_0805A10C(u32 block)
{
    struct SwitchBlocks *blocks;

    if (gUnk_0203601C == NULL)
    {
    ret_true: /* FAKEMATCH: keep return TRUE block before Task_GetArg to prevent cross-jumping */
        return TRUE;
    }
    blocks = Task_GetArg(gUnk_0203601C);
    if (blocks->solidBlock != block)
    {
        if (blocks->changing)
            goto ret_false;
        goto ret_true;
    }
    if (blocks->changing && blocks->frame <= 5 && !blocks->blocked)
        goto ret_true;
ret_false:
    return FALSE;
}

// 0x0805A158
bool32 Sub_0805A158(struct GameState *gs, u8 kind, u8 *delay, u8 *frame, u32 skip)
{
    u16 tile;
    u8 frameA, frameB;
    u8 *destA, *destB;

    if (skip == 0)
    {
        if (*delay <= 1)
        {
            (*delay)++;
            return FALSE;
        }
        *delay = 0;
    }
    tile = Sub_08015ED0(gs);
    if (kind == 0)
    {
        frameA = gUnk_0830F678[*frame];
        frameB = gUnk_0830F67C[*frame];
    }
    else
    {
        frameA = gUnk_0830F67C[*frame];
        frameB = gUnk_0830F678[*frame];
    }
    destA = (u8 *)(VRAM + (tile + 0x100) * 32);
    destB = (u8 *)(VRAM + (tile + 0x102) * 32);
    Dma_RequestCopy(gUnk_0830F25C[frameA][0], destA, 0x40, 1);
    Dma_RequestCopy(gUnk_0830F25C[frameA][1], destA + TILE_ROW_SIZE, 0x40, 1);
    Dma_RequestCopy(gUnk_0830F25C[frameB + 4][0], destB, 0x40, 1);
    Dma_RequestCopy(gUnk_0830F25C[frameB + 4][1], destB + TILE_ROW_SIZE, 0x40, 1);
    if (skip == 0 && ++(*frame) > 2)
        return TRUE;
    return FALSE;
}

// 0x0805A260
void Sub_0805A260(struct GameState *gs, u8 kind)
{
    u16 tile = Sub_08015ED0(gs);
    u8 frameA, frameB;
    u8 *destA, *destB;

    if (kind == 0)
    {
        frameA = gUnk_0830F678[2];
        frameB = gUnk_0830F67C[2];
    }
    else
    {
        frameA = gUnk_0830F67C[2];
        frameB = gUnk_0830F678[2];
    }
    destA = (u8 *)(VRAM + (tile + 0x100) * 32);
    destB = (u8 *)(VRAM + (tile + 0x102) * 32);
    Dma_RequestCopy(gUnk_0830F25C[frameA][0], destA, 0x40, 1);
    Dma_RequestCopy(gUnk_0830F25C[frameA][1], destA + TILE_ROW_SIZE, 0x40, 1);
    Dma_RequestCopy(gUnk_0830F25C[frameB + 4][0], destB, 0x40, 1);
    Dma_RequestCopy(gUnk_0830F25C[frameB + 4][1], destB + TILE_ROW_SIZE, 0x40, 1);
}

// 0x0805A318
void Sub_0805A318(u32 value)
{
    gUnk_02036020 = value;
}

// 0x0805A324
u8 Sub_0805A324(void)
{
    return gUnk_02036020;
}

// 0x0805A330
void Sub_0805A330(struct GameState *gs)
{
    struct PlayerScene *scene;

    Sub_08017780(gs);
    Sub_08010E20(gs);
    Sub_0800B380(gs, TRUE);
    scene = AllocZeroed(sizeof(struct PlayerScene));
    scene->gs = gs;
    Task_Create((TaskFunc)Sub_0805A384, scene, 0x2002);
}

// 0x0805A368
bool32 Sub_0805A368(void)
{
    if (Task_FindByFunc((TaskFunc)Sub_0805A384) != NULL)
        return TRUE;
    return FALSE;
}

// 0x0805A384
void Sub_0805A384(struct Task *task, struct PlayerScene *scene)
{
    if (GameState_AreTasksStopped(scene->gs) == TRUE)
    {
        Sub_0805A470(task);
        return;
    }
    if (Sub_0800B234(scene->gs, 1) == TRUE)
    {
        scene->blinkTimer++;
        if (scene->blinkTimer % 2 == 1)
            scene->hidePlayer ^= 1;
        Sub_080118BC(scene->gs, scene->hidePlayer);
    }
    gUnk_0830F680[scene->state](scene);
}

// 0x0805A3E4
void Sub_0805A3E4(struct PlayerScene *scene)
{
    s32 anim;

    if (++scene->timer == 1)
    {
        GameState_SetLockFlags(scene->gs, 1);
        anim = Sub_080304C8(scene->gs) == 2 ? 24 : 25;
        Sub_0802140C(scene->gs, anim);
        Sub_0802A0B0(0x5F);
        if (Sub_08011A50(scene->gs, 1) == 0)
            Sub_08029E54(0xF0);
        else
            Sub_08029E54(0xDF);
    }
    if (scene->timer == 15)
    {
        GameState_InitLockFlags(scene->gs, 0xFFFF);
        scene->timer = 0;
        scene->state = 1;
    }
}

// 0x0805A454
void Sub_0805A454(struct PlayerScene *scene)
{
    if (scene->step == 0)
    {
        Sub_08073284(scene->gs);
        scene->step++;
    }
}

// 0x0805A470
void Sub_0805A470(struct Task *task)
{
    void *scene = Task_GetArg(task);

    Task_Destroy(task);
    Free(scene);
}

// 0x0805A48C
bool32 Sub_0805A48C(struct Enemy *enemy, struct Walker *walker)
{
    ENEMY_PHASE(enemy) = WALKER_WALK;
    return TRUE;
}

// 0x0805A498
bool32 Sub_0805A498(struct Enemy *enemy, struct Walker *walker)
{
    if (!Sub_0801C030(enemy, 16, 16) && walker->kind == 0)
    {
        ENEMY_PHASE(enemy) = WALKER_REMOVE;
        return TRUE;
    }
    if (Sub_0805AEFC(enemy) == TRUE)
    {
        ENEMY_PHASE(enemy) = WALKER_ATTACK_START;
        return TRUE;
    }
    Sub_0805AE08(enemy, walker);
    if (Sub_0801C3F0(enemy))
    {
        u8 kind = walker->kind;

        if (kind == 0)
        {
            if (Sub_0801C72C(enemy, &walker->area) != TRUE || walker->range != WALKER_RANGE_SHORT)
                return TRUE;
            Sub_0805AEE8(enemy, walker);
        }
        else
        {
            switch (kind)
            {
            case 0: /* FAKEMATCH: forces cmp #0/blt before cmp #2/bgt */
                return TRUE;
            case 1:
            case 2:
                if (Sub_0801C72C(enemy, &walker->area) != TRUE)
                    return TRUE;
                Sub_0805AEE8(enemy, walker);
                break;
            default:
                return TRUE;
            }
        }
    }
    Sub_0801C17C(enemy);
    Sub_0805AD88(enemy, walker);
    return TRUE;
}

// 0x0805A530
bool32 Sub_0805A530(struct Enemy *enemy, struct Walker *walker)
{
    enemy->speed.x.fixed = 0;
    if (Sub_0801CE10(enemy) == TRUE)
    {
        ENEMY_PHASE(enemy) = WALKER_WALK;
        Sub_0805AD88(enemy, walker);
    }
    return TRUE;
}

// 0x0805A55C
bool32 Sub_0805A55C(struct Enemy *enemy, struct Walker *walker)
{
    Sub_0801B1C4(enemy);
    return FALSE;
}

// 0x0805A568
bool32 Sub_0805A568(struct Enemy *enemy, struct Walker *walker)
{
    walker->attacking = TRUE;
    enemy->speed.x.fixed = 0;
    enemy->speed.y.fixed = 0;
    ENEMY_TIMER(enemy) = walker->attackDelay;
    ENEMY_PHASE(enemy) = WALKER_ATTACK;
    return TRUE;
}

// 0x0805A584
bool32 Sub_0805A584(struct Enemy *enemy, struct Walker *walker)
{
    ENEMY_TIMER(enemy)--;
    if (walker->sprite->anim.event == ANIM_EVENT_END)
    {
        ENEMY_TIMER(enemy) = 6;
        ENEMY_PHASE(enemy) = WALKER_ATTACK_END;
        return TRUE;
    }
    if (walker->sprite->anim.index == 4)
    {
        if (enemy->typeId == ENEMY_TYPE_WALKER_A)
            Sub_08029E54(0x111);
        else if (enemy->typeId == ENEMY_TYPE_WALKER_D)
            Sub_08029E54(0x2B);
        else
            Sub_08029E54(0x112);
    }
    Sub_0805AE2C(enemy, walker);
    if (!Sub_0801C3F0(enemy))
    {
        Sub_0805AEE8(enemy, walker);
        Sub_0801C17C(enemy);
    }
    else
    {
        if (Sub_0801C72C(enemy, NULL) != TRUE || walker->range != WALKER_RANGE_SHORT)
            return TRUE;
        Sub_0805AEE8(enemy, walker);
    }
    Sub_0805AD88(enemy, walker);
    return TRUE;
}

// 0x0805A620
bool32 Sub_0805A620(struct Enemy *enemy, struct Walker *walker)
{
    if (--ENEMY_TIMER(enemy) == 0)
    {
        walker->sprite->centerY = -16;
        walker->range = WALKER_RANGE_SHORT;
        walker->attacking = FALSE;
        Sub_0801C17C(enemy);
        Sub_0805AD88(enemy, walker);
        ENEMY_PHASE(enemy) = WALKER_WALK;
    }
    return TRUE;
}

// 0x0805A668
bool32 Sub_0805A668(struct Enemy *enemy, struct Walker *walker)
{
    struct MapOffset player;

    if (--ENEMY_TIMER(enemy) == 0)
    {
        Sub_0805AFB0(enemy, walker);
        Sub_080117BC(enemy->gs, &player);
        if (!walker->beaten)
        {
            if (player.x < enemy->pos.x)
                enemy->speed.x.fixed = 0x100000;
            else
                enemy->speed.x.fixed = -0x100000;
        }
        else if (walker->damageSource == 2)
        {
            enemy->speed.x.fixed = -0x100000;
        }
        else if (walker->damageSource == 3)
        {
            enemy->speed.x.fixed = 0x100000;
        }
        else
        {
            if (player.x < enemy->pos.x)
                enemy->speed.x.fixed = 0x100000;
            else
                enemy->speed.x.fixed = -0x100000;
        }
        enemy->speed.y.fixed = enemy->fallSpeed = -0x30000;
        walker->affine = TRUE;
        walker->sprite->oam.bits.affineMode = 3;
        walker->sprite->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 26);
        walker->sprite->centerX = -32;
        walker->sprite->centerY = -32;
        SpriteAffine_Start(walker->sprite->oam.bits.matrixNum, 0, 0);
        ENEMY_PHASE(enemy) = WALKER_THROWN;
        ENEMY_TIMER(enemy) = 60;
    }
    else if (enemy->typeId == ENEMY_TYPE_WALKER_C)
    {
        walker->sprite->centerX = -16;
        walker->sprite->centerY = -24;
    }
    return TRUE;
}

// 0x0805A764
bool32 Sub_0805A764(struct Enemy *enemy, struct Walker *walker)
{
    struct MapOffset player;

    if (Sub_0801C030(enemy, 16, 16))
    {
        ENEMY_TIMER(enemy)--;
        if (enemy->fallSpeed != 0)
        {
            if (enemy->fallSpeed < 0)
                Sub_0805B068(enemy);
            else
                Sub_0805B09C(enemy);
        }
        else
        {
            Sub_0805B058(enemy);
        }
        if (enemy->speed.x.fixed > 0)
            enemy->speed.x.fixed = 0x40000;
        else
            enemy->speed.x.fixed = -0x40000;
        switch (ENEMY_TIMER(enemy))
        {
        case 57:
            Sub_080117BC(enemy->gs, &player);
            if (enemy->speed.x.fixed > 0)
                enemy->speed.x.fixed = 0x60000;
            else
                enemy->speed.x.fixed = -0x60000;
            enemy->speed.y.fixed = enemy->fallSpeed = -0x20000;
            break;
        case 54:
            if (enemy->speed.x.fixed > 0)
                enemy->speed.x.fixed = 0x40000;
            else
                enemy->speed.x.fixed = -0x40000;
            enemy->speed.y.fixed = enemy->fallSpeed = -0x10000;
            break;
        case 51:
            enemy->speed.y.fixed = enemy->fallSpeed = 0;
            break;
        case 48:
            enemy->speed.y.fixed = enemy->fallSpeed = 0x10000;
            break;
        case 45:
            enemy->speed.y.fixed = enemy->fallSpeed = 0x20000;
            break;
        case 42:
            enemy->speed.y.fixed = enemy->fallSpeed = 0x30000;
            break;
        }
        if (ENEMY_TIMER(enemy) != 0)
            return TRUE;
        Sub_0801B0B4(enemy->index);
    }
    ENEMY_PHASE(enemy) = WALKER_REMOVE;
    return FALSE;
}

// 0x0805A88C
void Sub_0805A88C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Walker *walker = ENEMY_WORK(enemy, Walker);
    struct MapOffset player;

    ENEMY_PHASE(enemy) = WALKER_INIT;
    ENEMY_ANIM(enemy) = 0xFF;
    Sub_0801AED0(enemy, 14);
    walker->sprite = Sub_0801AF20(enemy, 2);
    walker->range = WALKER_RANGE_LONG;
    walker->attacking = FALSE;
    walker->kind = spawn->param;
    switch (walker->kind)
    {
    case 0:
        walker->variant = 0;
        break;
    case 1:
        walker->variant = 1;
        break;
    case 2:
        walker->variant = 1;
        break;
    }
    walker->speedX = gUnk_0830F6B8[enemy->typeId - ENEMY_TYPE_WALKER_A][walker->variant].speedX;
    walker->speedY = gUnk_0830F6B8[enemy->typeId - ENEMY_TYPE_WALKER_A][walker->variant].speedY;
    walker->attackDelay = gUnk_0830F6B8[enemy->typeId - ENEMY_TYPE_WALKER_A][walker->variant].attackDelay;
    walker->sprite->oam.bits.paletteNum = Sub_08012810(gUnk_0830F688[enemy->typeId - ENEMY_TYPE_WALKER_A][walker->variant]);
    Sub_08012C08(&enemy->body, &enemy->pos, 5, 13);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 13, 13);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 13, 13);
    Sub_080117BC(enemy->gs, &player);
    if (player.x < enemy->pos.x)
        enemy->direction = 2;
    else
        enemy->direction = 3;
    Sub_0805AD88(enemy, walker);
}

// 0x0805A9C4
void Sub_0805A9C4(struct Enemy *enemy)
{
    struct Walker *walker = ENEMY_WORK(enemy, Walker);
    struct MapOffset player;
    struct ObjAffineSrcData *src;
    u8 prevAnim;

    if (Sub_0805AF7C(enemy) == TRUE)
    {
        Sub_0801CE04(enemy);
        ENEMY_PHASE(enemy) = WALKER_FALL;
    }
    if (!gUnk_0830F758[ENEMY_PHASE(enemy)].func(enemy, walker))
        return;
    Sub_0801AEF0(enemy, walker->sprite);
    prevAnim = ENEMY_ANIM(enemy);
    if (enemy->direction == 2)
        ENEMY_ANIM(enemy) = gUnk_0830F758[ENEMY_PHASE(enemy)].animLeft;
    else
        ENEMY_ANIM(enemy) = gUnk_0830F758[ENEMY_PHASE(enemy)].animRight;
    if (ENEMY_ANIM(enemy) != prevAnim)
        SpriteAnim_Start(walker->sprite, 0, 0);
    if (ENEMY_PHASE(enemy) == WALKER_THROWN)
    {
        src = SpriteAffine_GetSrcPtr(walker->sprite->oam.bits.matrixNum);
        Sub_080117BC(enemy->gs, &player);
        if (player.x < enemy->pos.x)
        {
            SpriteAffine_Update(walker->sprite->oam.bits.matrixNum, gUnk_083168EC[1]);
        }
        else
        {
            src->xScale = -0x100;
            SpriteAffine_Update(walker->sprite->oam.bits.matrixNum, gUnk_083168EC[0]);
        }
        SpriteAffine_SetSrc(walker->sprite->oam.bits.matrixNum, src);
    }
    SpriteAnimOffset_Update(walker->sprite, gUnk_083168A4[ENEMY_ANIM(enemy)], OFFSET_MODE_FLIP_XY);
}

// 0x0805AAF4
void Sub_0805AAF4(struct Enemy *enemy)
{
    struct Walker *walker = ENEMY_WORK(enemy, Walker);
    struct SpriteObj *sprite = ENEMY_WORK(enemy, Walker)->sprite;

    if (walker->affine == TRUE || sprite->oam.bits.affineMode != 0)
        SpriteMatrix_Free(sprite->oam.bits.matrixNum);
    Sub_0801B064(sprite);
}

// 0x0805AB2C
void Sub_0805AB2C(struct Enemy *enemy)
{
    struct Walker *walker = ENEMY_WORK(enemy, Walker);

    Sub_0801BF48(&walker->savedAnim, walker->sprite);
    if (walker->affine == TRUE)
    {
        walker->matrixNum = walker->sprite->oam.bits.matrixNum;
        Sub_0801BF68(&walker->savedAffine, walker->sprite->oam.bits.matrixNum);
    }
    Sub_0801B064(walker->sprite);
}

// 0x0805AB68
void Sub_0805AB68(struct Enemy *enemy)
{
    struct Walker *walker = ENEMY_WORK(enemy, Walker);

    walker->sprite = Sub_0801AF20(enemy, 2);
    Sub_0801BF58(&walker->savedAnim, walker->sprite);
    Sub_0801BF7C(&walker->savedAffine, walker->sprite->oam.bits.matrixNum);
    walker->sprite->oam.bits.paletteNum = Sub_08012810(gUnk_0830F688[enemy->typeId - ENEMY_TYPE_WALKER_A][walker->variant]);
    SpriteAnimOffset_ApplyFrame(walker->sprite, gUnk_083168A4[ENEMY_ANIM(enemy)], OFFSET_MODE_FLIP_XY);
    if (walker->affine == TRUE)
    {
        walker->sprite->oam.bits.affineMode = 3;
        walker->sprite->centerX = -32;
        walker->sprite->centerY = -32;
        walker->sprite->oam.bits.matrixNum = walker->matrixNum;
        SpriteAffine_Start(walker->sprite->oam.bits.matrixNum, 0, 0);
    }
    Sub_0801AEF0(enemy, walker->sprite);
}

// 0x0805AC30
u32 Sub_0805AC30(struct Enemy *enemy, struct EnemyHit *hit)
{
    if (!gUnk_0830F758[ENEMY_PHASE(enemy)].hurts)
        return FALSE;
    Sub_0801C128(enemy, hit, 0);
    return TRUE;
}

// 0x0805AC68
u32 Sub_0805AC68(struct Enemy *enemy, struct DrillHit *hit)
{
    struct Walker *walker = ENEMY_WORK(enemy, Walker);
    u32 result;

    if (walker->beaten == TRUE || enemy->hitPoints <= 0)
        return 0;
    result = Sub_0801B5D0(enemy, hit);
    if (result == 2)
    {
        ENEMY_TIMER(enemy) = 6;
        ENEMY_PHASE(enemy) = WALKER_HIT;
    }
    else if (result == 1)
    {
        ENEMY_TIMER(enemy) = 6;
        ENEMY_PHASE(enemy) = WALKER_HIT;
    }
    if (enemy->typeId == ENEMY_TYPE_WALKER_C)
        Sub_080AD21C(enemy->pos.x, enemy->pos.y, gUnk_0830F688[enemy->typeId - ENEMY_TYPE_WALKER_A][walker->variant]);
    Sub_08029E54(gUnk_0830F6A8[enemy->typeId - ENEMY_TYPE_WALKER_A]);
    return result;
}

// 0x0805ACE8
u32 Sub_0805ACE8(struct Enemy *enemy)
{
    struct Walker *walker = ENEMY_WORK(enemy, Walker);
    u32 result;

    if (walker->beaten == TRUE || enemy->hitPoints <= 0)
        return 0;
    result = Sub_0801B61C(enemy, 0xFFFE);
    if (result == 2)
    {
        ENEMY_TIMER(enemy) = 6;
        ENEMY_PHASE(enemy) = WALKER_HIT;
        walker->damageSource = enemy->damageSource;
        walker->beaten = TRUE;
    }
    else if (result == 1)
    {
        ENEMY_TIMER(enemy) = 6;
        ENEMY_PHASE(enemy) = WALKER_HIT;
        walker->damageSource = enemy->damageSource;
        walker->beaten = TRUE;
    }
    if (enemy->typeId == ENEMY_TYPE_WALKER_C)
        Sub_080AD21C(enemy->pos.x, enemy->pos.y, walker->sprite->oam.bits.paletteNum);
    Sub_08029E54(gUnk_0830F6A8[enemy->typeId - ENEMY_TYPE_WALKER_A]);
    return result;
}

// 0x0805AD88
void Sub_0805AD88(struct Enemy *enemy, struct Walker *walker)
{
    s16 left, right;

    if (enemy->direction == 2)
    {
        if (walker->range == WALKER_RANGE_LONG)
            left = enemy->pos.x - 0x400;
        else
            left = enemy->pos.x - 0x60;
        right = enemy->pos.x + 0x20;
    }
    else
    {
        if (walker->range == WALKER_RANGE_LONG)
            right = enemy->pos.x + 0x400;
        else
            right = enemy->pos.x + 0x60;
        left = enemy->pos.x - 0x20;
    }
    Sub_08012B84(&walker->area, left, 0, right, 0x200);
}

// 0x0805AE08
void Sub_0805AE08(struct Enemy *enemy, struct Walker *walker)
{
    if (enemy->direction == 2)
        enemy->speed.x.fixed = -walker->speedX;
    else
        enemy->speed.x.fixed = walker->speedX;
    enemy->speed.y.fixed = walker->speedY;
}

// 0x0805AE2C
void Sub_0805AE2C(struct Enemy *enemy, struct Walker *walker)
{
    s32 extra = 0;

    switch (enemy->typeId)
    {
    case ENEMY_TYPE_WALKER_A:
    case ENEMY_TYPE_WALKER_B:
        if (walker->kind != 0)
        {
            if (walker->sprite->anim.index >= 2 && walker->sprite->anim.index <= 4)
                extra = 2;
        }
        break;
    case ENEMY_TYPE_WALKER_C:
        if (walker->kind != 0)
        {
            if (walker->sprite->anim.index >= 2 && walker->sprite->anim.index <= 3)
                extra = 3;
        }
        if (walker->sprite->anim.index >= 4 && walker->sprite->anim.index <= 6)
            walker->sprite->centerY = -14;
        else
            walker->sprite->centerY = -16;
        break;
    }
    if (walker->sprite->anim.timer == 1)
    {
        if (enemy->direction == 2)
            enemy->speed.x.fixed = -((gUnk_0830F7C4[walker->sprite->anim.index] + extra) << 16);
        else
            enemy->speed.x.fixed = (gUnk_0830F7C4[walker->sprite->anim.index] + extra) << 16;
    }
    else
    {
        enemy->speed.x.fixed = 0;
    }
    enemy->speed.y.fixed = walker->speedY;
}

// 0x0805AEE8
void Sub_0805AEE8(struct Enemy *enemy, struct Walker *walker)
{
    if (walker->range == WALKER_RANGE_SHORT)
        walker->range = WALKER_RANGE_LONG;
    else
        walker->range = WALKER_RANGE_SHORT;
}

// 0x0805AEFC
bool32 Sub_0805AEFC(struct Enemy *enemy)
{
    struct MapRect front;
    struct MapRect player;

    if (enemy->direction == 2)
        Sub_08012B84(&front, enemy->pos.x - 32, enemy->pos.y - 10, enemy->pos.x, enemy->pos.y + 10);
    else
        Sub_08012B84(&front, enemy->pos.x, enemy->pos.y - 10, enemy->pos.x + 32, enemy->pos.y + 10);
    Sub_0802E57C(enemy->gs, &player);
    if (Sub_08012D78(&player, &front) == TRUE)
        return TRUE;
    return FALSE;
}

// 0x0805AF7C
bool32 Sub_0805AF7C(struct Enemy *enemy)
{
    if (ENEMY_PHASE(enemy) != WALKER_FALL && ENEMY_PHASE(enemy) != WALKER_HIT && ENEMY_PHASE(enemy) != WALKER_THROWN
     && enemy->hitPoints > 0 && !Sub_0801C49C(enemy))
        return TRUE;
    return FALSE;
}

// 0x0805AFB0
bool32 Sub_0805AFB0(struct Enemy *enemy, struct Walker *walker)
{
    if (enemy->typeId != ENEMY_TYPE_WALKER_C || walker->kind != 1)
        return FALSE;
    Sub_08029E54(0x1E);
    Sub_0801B400(&gUnk_08233518, enemy->gs, ENEMY_TYPE_WALKER_PIECE, 2, enemy->pos.x, enemy->pos.y, Sub_0805B0D0());
    Sub_0801B400(&gUnk_08233518, enemy->gs, ENEMY_TYPE_WALKER_PIECE, 3, enemy->pos.x, enemy->pos.y, Sub_0805B0D0());
    Sub_0801B400(&gUnk_08233518, enemy->gs, ENEMY_TYPE_WALKER_PIECE, 0, enemy->pos.x, enemy->pos.y, Sub_0805B0D0());
    Sub_0801B400(&gUnk_08233518, enemy->gs, ENEMY_TYPE_WALKER_PIECE, 1, enemy->pos.x, enemy->pos.y, Sub_0805B0D0());
    return TRUE;
}

// 0x0805B058
s32 Sub_0805B058(struct Enemy *enemy)
{
    Sub_0801C228(enemy, enemy->speed.x.fixed);
    return 0;
}

// 0x0805B068
s32 Sub_0805B068(struct Enemy *enemy)
{
    struct EnemyVec speed;
    struct EnemyVec pos;
    s16 dx, dy;

    speed.x.fixed = enemy->speed.x.fixed;
    speed.y.fixed = enemy->speed.y.fixed;
    pos.x.fixed = enemy->fixedPos.x.fixed;
    pos.y.fixed = enemy->body.bottom << 16;
    dx = ((pos.x.fixed + speed.x.fixed) >> 16) - (pos.x.fixed >> 16);
    dy = ((pos.y.fixed + speed.y.fixed) >> 16) - (pos.y.fixed >> 16);
    Sub_0801C258(enemy, dx, dy);
    return 1;
}

// 0x0805B09C
s32 Sub_0805B09C(struct Enemy *enemy)
{
    struct EnemyVec speed;
    struct EnemyVec pos;
    s16 dx, dy;

    speed.x.fixed = enemy->speed.x.fixed;
    speed.y.fixed = enemy->speed.y.fixed;
    pos.x.fixed = enemy->fixedPos.x.fixed;
    pos.y.fixed = enemy->body.bottom << 16;
    dx = ((pos.x.fixed + speed.x.fixed) >> 16) - (pos.x.fixed >> 16);
    dy = ((pos.y.fixed + speed.y.fixed) >> 16) - (pos.y.fixed >> 16);
    Sub_0801C258(enemy, dx, dy);
    return 1;
}

// 0x0805B0D0
const struct EnemyType *Sub_0805B0D0(void)
{
    return &gUnk_083168F4;
}

// 0x0805B0D8
void Sub_0805B0D8(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct WalkerPiece *piece = ENEMY_WORK(enemy, WalkerPiece);

    enemy->direction = spawn->param;
    Sub_08012C08(&enemy->body, &enemy->pos, 8, 8);
    enemy->drillRect = enemy->hitRect = enemy->body;
    piece->sprite = Sub_0801AF20(enemy, 2);
    piece->sprite->oam.bits.paletteNum = Sub_08012810(gUnk_0830F688[2][1]);
    SpriteAnim_Start(piece->sprite, 0, 0);
    SpriteAnim_ApplyFrame(piece->sprite, gUnk_0831697C[ENEMY_ANIM(enemy)]);
}

// 0x0805B150
void Sub_0805B150(struct Enemy *enemy)
{
    struct WalkerPiece *piece = ENEMY_WORK(enemy, WalkerPiece);
    u8 prevAnim = ENEMY_ANIM(enemy);

    switch (ENEMY_PHASE(enemy))
    {
    case 0:
        if (ENEMY_TIMER(enemy)++ >= 15)
        {
            piece->timer = 0;
            ENEMY_PHASE(enemy)++;
        }
        break;
    case 1:
        switch (enemy->direction)
        {
        case 2:
            enemy->speed.x.fixed = -0x8000;
            break;
        case 3:
            enemy->speed.x.fixed = 0x8000;
            break;
        case 0:
            enemy->speed.y.fixed = -0x8000;
            break;
        case 1:
            enemy->speed.y.fixed = 0x8000;
            break;
        }
        if (piece->timer >= 64)
        {
            ENEMY_PHASE(enemy)++;
        }
        else
        {
            if (piece->timer == 32)
                ENEMY_ANIM(enemy)++;
            piece->timer++;
            Sub_0801C1C8(enemy);
        }
        gUnk_030056F8 = 32;
        break;
    case 2:
        if (piece->sprite->anim.event == ANIM_EVENT_END)
        {
            Sub_0801B1C4(enemy);
            return;
        }
        break;
    }
    Sub_0801AEF0(enemy, piece->sprite);
    if (prevAnim != ENEMY_ANIM(enemy))
        SpriteAnim_Start(piece->sprite, 0, 0);
    SpriteAnim_Update(piece->sprite, gUnk_0831697C[ENEMY_ANIM(enemy)]);
}

// 0x0805B258
void Sub_0805B258(struct Enemy *enemy)
{
    struct WalkerPiece *piece = ENEMY_WORK(enemy, WalkerPiece);

    Sub_0801B064(piece->sprite);
}

// 0x0805B268
void Sub_0805B268(struct Enemy *enemy)
{
    struct WalkerPiece *piece = ENEMY_WORK(enemy, WalkerPiece);

    Sub_0801BF48(&piece->savedAnim, piece->sprite);
    Sub_0801B064(piece->sprite);
}

// 0x0805B284
void Sub_0805B284(struct Enemy *enemy)
{
    struct WalkerPiece *piece = ENEMY_WORK(enemy, WalkerPiece);

    piece->sprite = Sub_0801AF20(enemy, 2);
    Sub_0801BF58(&piece->savedAnim, piece->sprite);
    piece->sprite->oam.bits.paletteNum = Sub_08012810(gUnk_0830F688[2][1]);
    SpriteAnim_ApplyFrame(piece->sprite, gUnk_0831697C[ENEMY_ANIM(enemy)]);
    Sub_0801AEF0(enemy, piece->sprite);
}

// 0x0805B2E0
u32 Sub_0805B2E0(struct Enemy *enemy, struct EnemyHit *hit)
{
    Sub_0801C128(enemy, hit, 0);
    return TRUE;
}

// 0x0805B2F0
s32 Sub_0805B2F0(struct Enemy *enemy, struct BlockColumn *column)
{
    s8 count = 0;
    bool8 isBreakable;

    do
    {
        isBreakable = Sub_08016608(Sub_0800F920(enemy->gs, enemy->pos.x, enemy->pos.y - count * column->blockSize));
        count++;
    } while (isBreakable);
    return count - 1;
}

// 0x0805B334
s32 Sub_0805B334(struct Enemy *enemy, struct BlockColumn *column)
{
    u8 first = 0xFF;
    s32 i;

    for (i = 0; i < column->count; i++)
    {
        if (!Sub_08016608(Sub_0800F920(enemy->gs, enemy->pos.x, enemy->pos.y - i * column->blockSize)))
        {
            if (column->blocks[i].state == COLUMN_BLOCK_INTACT)
                column->blocks[i].state = COLUMN_BLOCK_DRILLED;
            if (first == 0xFF || first < i)
                first = i;
        }
        else if (first != 0xFF)
        {
            break;
        }
    }
    return first == 0xFF ? column->count : first;
}

// 0x0805B3A0
void Sub_0805B3A0(struct Enemy *enemy, struct BlockColumn *column)
{
    s32 lowest = column->count;
    s32 highest = 0;
    s32 i;

    for (i = 0; i < column->count; i++)
    {
        if (column->blocks[i].state == COLUMN_BLOCK_DRILLED && highest < i)
            highest = i;
    }
    for (i = column->count - 1; i >= 0; i--)
    {
        if (column->blocks[i].state == COLUMN_BLOCK_DRILLED && lowest > i)
            lowest = i;
    }
    column->nextDown = lowest - 1;
    if (column->nextDown < 0)
        column->nextDown = COLUMN_END;
    column->nextUp = highest + 1;
    if (column->nextUp >= column->count)
        column->nextUp = COLUMN_END;
}

// 0x0805B410
bool32 Sub_0805B410(struct Enemy *enemy, struct BlockColumn *column)
{
    s32 i;

    for (i = 0; i < column->count; i++)
    {
        if (column->blocks[i].state == COLUMN_BLOCK_INTACT)
            return FALSE;
    }
    return TRUE;
}

// 0x0805B438
bool32 Sub_0805B438(struct Enemy *enemy, struct BlockColumn *column)
{
    if (column->down->active == TRUE || column->up->active == TRUE)
        return FALSE;
    return TRUE;
}

// 0x0805B454
void Sub_0805B454(struct ColumnCrumble *crumble)
{
    struct BlockColumn *column = ENEMY_WORK(crumble->enemy, BlockColumn);
    struct MapOffset pos;
    s32 isLarge;

    if (column->blockSize == 16)
    {
        isLarge = FALSE;
        pos.x = crumble->x;
        pos.y = crumble->y - crumble->index * column->blockSize;
    }
    else
    {
        isLarge = TRUE;
        pos.x = crumble->x + 8;
        pos.y = crumble->y - crumble->index * column->blockSize - 16;
    }
    Sub_080B1850(pos.x, pos.y, isLarge);
}

// 0x0805B4A4
void Sub_0805B4A4(struct ColumnCrumble *crumble)
{
    struct BlockColumn *column = ENEMY_WORK(crumble->enemy, BlockColumn);
    struct MapOffset pos;
    s32 isLarge;

    if (column->blockSize == 16)
    {
        isLarge = FALSE;
        pos.x = crumble->x - 4;
        pos.y = crumble->y - crumble->index * column->blockSize;
    }
    else
    {
        isLarge = TRUE;
        pos.x = crumble->x + 8;
        pos.y = crumble->y - crumble->index * column->blockSize - 16;
    }
    Sub_080B1E40(pos.x, pos.y, isLarge);
}

// 0x0805B4F8
void Sub_0805B4F8(struct ColumnCrumble *crumble)
{
    struct BlockColumn *column = ENEMY_WORK(crumble->enemy, BlockColumn);
    struct MapOffset pos;

    pos.x = crumble->x;
    pos.y = crumble->y - crumble->index * column->blockSize;
    if (Sub_08016608(Sub_0800F920(crumble->enemy->gs, pos.x, pos.y)))
        Sub_0800FA0C(crumble->enemy->gs, &pos);
}

// 0x0805B55C
void Sub_0805B55C(struct ColumnCrumble *crumble)
{
    struct BlockColumn *column = ENEMY_WORK(crumble->enemy, BlockColumn);
    struct MapOffset pos[4];
    s32 offset = crumble->index * column->blockSize;
    s32 i;

    pos[0].x = crumble->x;
    pos[0].y = crumble->y - offset;
    pos[1].x = crumble->x;
    pos[1].y = crumble->y - offset - 16;
    pos[2].x = crumble->x + 16;
    pos[2].y = crumble->y - offset;
    pos[3].x = crumble->x + 16;
    pos[3].y = crumble->y - offset - 16;
    if (Sub_08016608(Sub_0800F920(crumble->enemy->gs, pos[0].x, pos[0].y)))
    {
        for (i = 0; i < 4; i++)
            Sub_0800FA0C(crumble->enemy->gs, &pos[i]);
    }
}

// 0x0805B5D0
void Sub_0805B5D0(struct Task *task, struct ColumnCrumble *crumble)
{
    struct BlockColumn *column = ENEMY_WORK(crumble->enemy, BlockColumn);

    if (GameState_AreTasksStopped(crumble->enemy->gs) == TRUE)
        crumble->step = 0xFF;
    else if (Sub_0800B234(crumble->enemy->gs, 8))
        return;
    switch (crumble->step)
    {
    case 0:
        crumble->active = TRUE;
        Sub_0805B454(crumble);
        Sub_0802A0B0(0x1A);
        Sub_08029E54(0x11E);
        Sub_08010A64(1, 2, 2, 0);
        column->blocks[crumble->index].state = COLUMN_BLOCK_CRUMBLED;
        crumble->step++;
        break;
    case 1:
        if (++crumble->timer > 3)
        {
            crumble->timer = 0;
            crumble->step++;
        }
        break;
    case 2:
        Sub_0805B4A4(crumble);
        if (column->blockSize == 16)
            Sub_0805B4F8(crumble);
        else
            Sub_0805B55C(crumble);
        crumble->delay = Mod(Random(), 2) + 2;
        crumble->step++;
        break;
    case 3:
        if (--crumble->delay < 0)
        {
            if (crumble->dir == 1)
            {
                if (crumble->index < column->count - 1)
                {
                    crumble->step = 0;
                    crumble->index++;
                    break;
                }
            }
            else if (crumble->index > 0)
            {
                crumble->step = 0;
                crumble->index--;
                break;
            }
            crumble->step++;
        }
        break;
    case 4:
    default:
        Task_Destroy(task);
        crumble->active = FALSE;
        break;
    }
}

// 0x0805B6F0
void Sub_0805B6F0(struct Enemy *enemy, struct BlockColumn *column)
{
    struct MapRect screen;

    Sub_0800FCE4(enemy->gs, &screen);
    if (enemy->pos.x < screen.left || enemy->pos.x > screen.right
     || enemy->pos.y < screen.top || enemy->pos.y > screen.bottom)
        return;
    if (Sub_0805B410(enemy, column) && Sub_0805B438(enemy, column))
    {
        Sub_0801B1C4(enemy);
        return;
    }
    if ((u8)Sub_0805B334(enemy, column) >= column->count)
        return;
    GameFlag_Set(enemy->gs, column->flag);
    Sub_0805B3A0(enemy, column);
    if (column->nextUp != COLUMN_END && !column->up->active && column->blocks[column->nextUp].state == COLUMN_BLOCK_INTACT)
    {
        column->blocks[column->nextUp].state = COLUMN_BLOCK_CRUMBLED;
        column->up->index = column->nextUp;
        column->up->task = Task_Create((TaskFunc)Sub_0805B5D0, column->up, 50);
    }
    if (column->nextDown != COLUMN_END && !column->down->active && column->blocks[column->nextDown].state == COLUMN_BLOCK_INTACT)
    {
        column->blocks[column->nextDown].state = COLUMN_BLOCK_CRUMBLED;
        column->down->index = column->nextDown;
        column->down->task = Task_Create((TaskFunc)Sub_0805B5D0, column->down, 50);
    }
}

// 0x0805B7EC
void Sub_0805B7EC(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BlockColumn *column = ENEMY_WORK(enemy, BlockColumn);
    s32 i;

    column->up = AllocZeroed(sizeof(struct ColumnCrumble));
    if (column->up == NULL)
        return;
    column->down = AllocZeroed(sizeof(struct ColumnCrumble));
    if (column->down == NULL)
    {
        Free(column->up);
        column->up = NULL;
        return;
    }
    column->up->active = FALSE;
    column->up->dir = 1;
    column->up->enemy = enemy;
    column->up->x = enemy->spawnPos.x;
    column->up->y = enemy->spawnPos.y;
    column->up->index = 0;
    column->down->active = FALSE;
    column->down->dir = -1;
    column->down->enemy = enemy;
    column->down->x = enemy->spawnPos.x;
    column->down->y = enemy->spawnPos.y;
    column->up->index = 0;                      // probably meant for the other one
    column->loaded = FALSE;
    if ((u8)spawn->param == 0)
        column->blockSize = 16;
    else
        column->blockSize = 32;
    column->solid = spawn->param >> 8;
    column->flag = Sub_080129BC(enemy->gs, enemy->index);
    column->count = Sub_0805B2F0(enemy, column);
    if (GameFlag_Get(enemy->gs, column->flag) == TRUE)
    {
        for (i = 0; i < column->count; i++)
        {
            if (column->blockSize == 16)
                Sub_0805B4F8(column->up);
            else
                Sub_0805B55C(column->up);
            column->up->index++;
        }
        Sub_0801B1C4(enemy);
        return;
    }
    column->blocks = Alloc(column->count * sizeof(struct ColumnBlock));
    if (column->blocks == NULL)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    for (i = 0; i < column->count; i++)
        column->blocks[i].state = COLUMN_BLOCK_INTACT;
    column->loaded = TRUE;
}

// 0x0805B8FC
void Sub_0805B8FC(struct Enemy *enemy)
{
    Sub_0805B6F0(enemy, ENEMY_WORK(enemy, BlockColumn));
}

// 0x0805B90C
void Sub_0805B90C(struct Enemy *enemy)
{
    struct BlockColumn *column = ENEMY_WORK(enemy, BlockColumn);
    struct MapOffset pos[2];
    s32 i;

    column->up->index = 0;
    for (i = 0; i < column->count; i++)
    {
        if (column->blockSize == 16)
        {
            Sub_0805B4F8(column->up);
        }
        else
        {
            Sub_0805B55C(column->up);
            if (column->solid)
            {
                pos[0] = enemy->pos;
                pos[1] = pos[0];
                pos[1].x += 16;
                Sub_0800FA88(enemy->gs, &pos[0], 1);
                Sub_0800FA88(enemy->gs, &pos[1], 1);
            }
        }
        column->up->index++;
    }
    if (column->loaded)
    {
        Free(column->blocks);
        column->blocks = NULL;
    }
    Free(column->up);
    column->up = NULL;
    Free(column->down);
    column->down = NULL;
}

// 0x0805B9AC
bool32 Sub_0805B9AC(void)
{
    s32 pos = 0;
    struct Enemy *enemy;
    struct BlockColumn *column;

    for (;;)
    {
        enemy = Sub_0801BC0C(&pos, ENEMY_TYPE_COLUMN);
        if (enemy == NULL)
            return TRUE;
        column = ENEMY_WORK(enemy, BlockColumn);
        if (column == NULL)
            continue;
        if (column->up->task != NULL)
            Task_Destroy(column->up->task);
        if (column->down->task != NULL)
            Task_Destroy(column->down->task);
    }
}
