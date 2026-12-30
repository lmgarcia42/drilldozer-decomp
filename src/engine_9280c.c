#include "engine_9280c.h"

extern void Sub_0802B8CC(struct GameState *gs, s16 x, s16 y, s32 arg3, u8 value);
extern u32 Sub_0802BAEC(void);
extern u32 Sub_0802BB38(void);
extern u32 Sub_0802BBD0(u32 frame);
extern u32 Sub_0802BBD8(u32 frame);
extern u32 Sub_0802BBE8(u32 frame);
extern void Sub_08048618(struct MapRect *out, const struct MapOffset *pos, const struct MapRect *rect);
extern void Sub_08092C88(struct Enemy *enemy, struct GemWork *work);

extern const struct MapRect gUnk_083C8C54[];
extern const struct MapRect gUnk_083C8C6C[];
extern const u8 gUnk_083C8C84[];
extern const struct SpriteTemplate gUnk_083C8C88[];
extern const GemStateFunc gUnk_083C8C94[];

// 0x0809280C
void Sub_0809280C(struct Enemy *enemy)
{
    struct GemWork *work = ENEMY_WORK(enemy, GemWork);
    u32 nextPhase;

    if (Sub_0800B234(enemy->gs, 0x80) == TRUE)
        return;
    nextPhase = gUnk_083C8C94[ENEMY_PHASE(enemy)](enemy, work);
    if (nextPhase == 5)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    if (nextPhase != 4)
        Sub_08092BDC(enemy, work, nextPhase);
    Sub_08092C34(enemy, work, 0);
}

// 0x08092864
u32 Sub_08092864(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct GemWork *work = ENEMY_WORK(enemy, GemWork);

    if (work->unk05 == 0 && ENEMY_WORK(enemy, GemWork)->sprite != NULL)
        Sub_08092BDC(enemy, work, 3);
    return 0;
}

// 0x08092888
void Sub_08092888(struct Enemy *enemy)
{
    if (ENEMY_WORK(enemy, GemWork)->sprite != NULL)
        CLEAR_SPRITE(ENEMY_WORK(enemy, GemWork)->sprite);
}

// 0x08092898
void Sub_08092898(struct Enemy *enemy)
{
    if (ENEMY_WORK(enemy, GemWork)->sprite != NULL)
        CLEAR_SPRITE(ENEMY_WORK(enemy, GemWork)->sprite);
}

// 0x080928A8
void Sub_080928A8(struct Enemy *enemy)
{
    struct GemWork *work = ENEMY_WORK(enemy, GemWork);

    if (ENEMY_WORK(enemy, GemWork)->sprite != NULL)
    {
        Sub_08092AAC(enemy, work);
        Sub_08092C34(enemy, work, 1);
        if (work->unk05 == 1)
            ENEMY_WORK(enemy, GemWork)->sprite->useCamera = FALSE;
    }
}

// 0x080928DC
u32 Sub_080928DC(struct Enemy *enemy, struct GemWork *work)
{
    if (!Sub_0800CFC4(enemy->gs, &enemy->spawnPos))
        return 1;
    return 4;
}

// 0x080928F8
u32 Sub_080928F8(struct Enemy *enemy, struct GemWork *work)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        if (ENEMY_TIMER(enemy) != 0)
        {
            ENEMY_TIMER(enemy)--;
            break;
        }
        ENEMY_STEP(enemy) = 1;
    case 1:
        Sub_08092AAC(enemy, work);
        Sub_08092C88(enemy, work);
        Sub_08092B34(enemy, work, 0);
        ENEMY_STEP(enemy)++;
    case 2:
        if (Sub_0801CE78(enemy, 0x60000, 0x10000))
        {
            enemy->speed.x.fixed = (work->bounceVx / 3) * 2;
            Sub_0801CEB8(enemy, (work->bounceVy / 3) * 2);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        if (Sub_0801CE78(enemy, 0x60000, 0x10000))
            return 2;
        break;
    }
    return 4;
}

// 0x080929B0
u32 Sub_080929B0(struct Enemy *enemy, struct GemWork *work)
{
    work->lifetime++;
    if (work->lifetime >= 150)
        return 5;
    if (work->lifetime >= 120)
        work->blinkHidden ^= 1;
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08092B34(enemy, work, 1);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (!Sub_0801C49C(enemy))
        {
            Sub_0801CE04(enemy);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        if (Sub_0801CE44(enemy) == TRUE)
        {
            Sub_0801CE04(enemy);
            ENEMY_STEP(enemy)--;
        }
        break;
    }
    return 4;
}

// 0x08092A34
u32 Sub_08092A34(struct Enemy *enemy, struct GemWork *work)
{
    if (ENEMY_STEP(enemy) == 0)
        ENEMY_STEP(enemy) = 1;
    Sub_0802B8CC(enemy->gs, enemy->pos.x, enemy->pos.y, 0, gUnk_083C8C84[work->kind]);
    if (work->flagId != 0)
        GameFlag_Set(enemy->gs, work->flagId);
    if (work->kind == 0)
        Sub_08029E54(0x12A);
    else if (work->kind == 1)
        Sub_08029E54(0x12B);
    else
        Sub_08029E54(0x135);
    return 5;
}

// 0x08092AAC
struct SpriteObj *Sub_08092AAC(struct Enemy *enemy, struct GemWork *work)
{
    u32 tileNum;

    work->sprite = Sprite_CreateRetry(&gUnk_083C8C88[work->kind], enemy->pos.x, enemy->pos.y, 35);
    if (work->sprite == NULL)
        return NULL;
    work->sprite->oam.bits.priority = Sub_0801C170();
    if (work->kind == 1)
        tileNum = Sub_0802BAEC();
    else if (work->kind == 2)
        tileNum = Sub_0802BB38();
    else
        tileNum = Sub_0802BBD0(0);
    work->sprite->useCamera = TRUE;
    SET_TILE(work->sprite, tileNum);
    SpriteAnim_Start(work->sprite, 0, 0);
    return work->sprite;
}

// 0x08092B34
void Sub_08092B34(struct Enemy *enemy, struct GemWork *work, u32 anim)
{
    ENEMY_ANIM(enemy) = anim;
    ENEMY_ANIM_STEP(enemy) = 0;
    work->animTimer = 0;
}

// 0x08092B4C
void Sub_08092B4C(struct Enemy *enemy, struct GemWork *work, u32 freeze)
{
    u32 tileNum;

    if (work->sprite == NULL)
        return;
    switch (work->kind)
    {
    case 0:
    default:
        tileNum = Sub_0802BBD0(ENEMY_ANIM_STEP(enemy));
        break;
    case 1:
        tileNum = Sub_0802BBD8(ENEMY_ANIM_STEP(enemy));
        break;
    case 2:
        tileNum = Sub_0802BBE8(ENEMY_ANIM_STEP(enemy));
        break;
    }
    work->sprite->oam.bits.tileNum = tileNum;
    if (ENEMY_ANIM(enemy) == 0 && freeze == 0)
    {
        work->animTimer++;
        if (work->animTimer >= 2)
        {
            work->animTimer = 0;
            ENEMY_ANIM_STEP(enemy)++;
            if (ENEMY_ANIM_STEP(enemy) >= 4)
                ENEMY_ANIM_STEP(enemy) = 0;
        }
    }
}

// 0x08092BDC
void Sub_08092BDC(struct Enemy *enemy, struct GemWork *work, u32 phase)
{
    ENEMY_PHASE(enemy) = phase;
    ENEMY_COUNT2(enemy) = 0;
    ENEMY_STEP(enemy) = 0;
}

// 0x08092BF0
void Sub_08092BF0(struct Enemy *enemy, struct GemWork *work)
{
    Sub_08048618(&enemy->body, &enemy->pos, &gUnk_083C8C54[work->kind]);
    Sub_08048618(&enemy->hitRect, &enemy->pos, &gUnk_083C8C6C[work->kind]);
    enemy->drillRect = enemy->body;
}

// 0x08092C34
void Sub_08092C34(struct Enemy *enemy, struct GemWork *work, u32 freeze)
{
    enemy->pos.x = enemy->fixedPos.x.part.pixel;
    enemy->pos.y = enemy->fixedPos.y.part.pixel;
    Sub_08092BF0(enemy, work);
    if (work->sprite != NULL)
    {
        Sub_08092B4C(enemy, work, freeze);
        work->sprite->x = enemy->pos.x;
        work->sprite->y = enemy->pos.y;
        work->sprite->hidden = work->blinkHidden;
        if (Sub_0801B5E0(enemy) != 1)
            work->sprite->hidden = TRUE;
    }
}
