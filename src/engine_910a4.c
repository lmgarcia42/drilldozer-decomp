#include "engine_910a4.h"

extern bool8 Sub_0800DEA8(struct GameState *gs, const struct MapRect *rect);
extern void Sub_0800FCF0(struct GameState *gs, struct MapRect *out);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_0801199C(struct GameState *gs, s32 arg1);
extern void Sub_080119B4(struct GameState *gs, s32 arg1);
extern s32 Sub_08014D60(struct GameState *gs, s16 x, s16 y);
extern s32 Sub_080175A8(struct GameState *gs);
extern s32 Sub_08017604(struct GameState *gs, struct MapRect *out);
extern void Sub_080372A4(struct GameState *gs, const s32 *speedX, const s32 *speedY, s32 duration);
extern u32 Sub_08048390(s32 x, s32 y);
extern void Sub_080750A0(struct GameState *gs, s32 dir);
extern bool32 Sub_08076384(struct GameState *gs, const struct MapRect *rect, s32 song);
extern s32 Sub_0808D370(struct Enemy *enemy);
extern struct BossSharedWorkEx *Sub_0808DA38(void);

extern const struct AnimCmd *const gUnk_083C0FD8[];
extern const struct AnimCmd *const gUnk_083C4090[];
extern const struct AnimCmd *const gUnk_083C40A0[];
extern const struct EnemyClass gUnk_083C40B0;
extern const struct EnemyType gUnk_083C40EC;
extern const struct EntityTemplate gUnk_083C40F8;
extern const struct AnimCmd gUnk_083C4120[];
extern const struct EntityTemplate gUnk_083C4134;
extern const struct AnimCmd gUnk_083C415C[];
extern const BoulderStateFunc gUnk_083C416C[];
extern const s32 gUnk_083C418C;
extern const struct AnimOffsetCmd *const gUnk_083C7220[];
extern const struct AffineAnimCmd *const gUnk_083C7294[];
extern const EnemyFunc gUnk_083C72A8[];
extern const ShooterStateFunc gUnk_083C72B8[];

// 0x080910A4
struct SpriteObj *Sub_080910A4(u32 kind, s16 x, s16 y)
{
    struct SpriteTemplate tpl = {2, 1, 5};
    struct BossSharedWorkEx *shared = Sub_0808DA38();
    u8 priority = 150;
    struct SpriteObj *sprite;

    if (kind != 0)
        priority = 152;
    tpl.paletteNum = shared->paletteMissile;
    sprite = Sprite_CreateRetry(&tpl, x, y, priority);
    sprite->useCamera = TRUE;
    SET_TILE(sprite, shared->missileTile);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

// 0x0809110C
void Sub_0809110C(struct SpriteObj *sprite)
{
    CLEAR_SPRITE(sprite);
}

// 0x08091118
void Sub_08091118(struct GameState *gs, struct SpriteObj *sprite, s16 x, s16 y, u32 kind)
{
    Sub_08090A70(gs, sprite, x, y);
    SpriteAnim_Update(sprite, gUnk_083C0FD8[kind]);
}

// 0x08091144
void Sub_08091144(struct SpriteObj *sprite, u32 kind)
{
    SpriteAnim_Update(sprite, gUnk_083C0FD8[kind]);
}

// 0x0809115C
struct Enemy *Sub_0809115C(struct Enemy *parent, const struct MapOffset *anchorOffset, u16 typeId, s16 relX, s16 relY)
{
    struct Enemy *enemy = Sub_0801B400(&gUnk_083C40B0, parent->gs, typeId, 0, parent->pos.x + relX, parent->pos.y + relY, &gUnk_083C40EC);
    struct BossPartWork *work;

    enemy->parent = parent;
    work = ENEMY_WORK(enemy, BossPartWork);
    work->relX = relX;
    work->relY = relY;
    work->anchorOffset = anchorOffset;
    return enemy;
}

// 0x080911C8
void Sub_080911C8(struct Enemy *enemy, struct BossPartWork *work)
{
    work->sprite = Sub_0801AF9C(enemy, 3);
    work->sprite->oam.bits.paletteNum = Sub_080128C8(0x35);
}

// 0x080911F0
void Sub_080911F0(struct Enemy *enemy, struct BossPartWork *work)
{
    struct Enemy *parent = enemy->parent;
    const struct MapOffset *anchor = work->anchorOffset;
    s16 targetX = parent->pos.x + anchor->x + work->relX;
    s16 targetY = parent->pos.y + anchor->y + work->relY;

    Sub_0801C258(enemy, targetX - enemy->pos.x, targetY - enemy->pos.y);
    Sub_0801AEF0(enemy, work->sprite);
    if (work->state == 0)
        work->sprite->hidden = TRUE;
    else
        work->sprite->hidden = FALSE;
}

// 0x0809124C
const struct AnimCmd *Sub_0809124C(struct Enemy *enemy, struct BossPartWork *work)
{
    if (work->side == 0)
        return gUnk_083C4090[work->state];
    return gUnk_083C40A0[work->state];
}

// 0x08091270
void Sub_08091270(struct Enemy *enemy, struct BossPartWork *work)
{
    if (work->state != work->prevState)
        SpriteAnim_Start(work->sprite, 0, 0);
    SpriteAnim_Update(work->sprite, Sub_0809124C(enemy, work));
}

// 0x080912A0
void Sub_080912A0(struct Enemy *enemy, struct BossPartWork *work)
{
    SpriteAnim_ApplyFrame(work->sprite, Sub_0809124C(enemy, work));
}

// 0x080912B8
void Sub_080912B8(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BossPartWork *work = ENEMY_WORK(enemy, BossPartWork);

    ENEMY_PHASE(enemy) = 0;
    ENEMY_ANIM(enemy) = 0xFF;
    if (spawn->type == 0x12F)
        work->side = 0;
    else
        work->side = 1;
    work->state = 0;
    work->prevState = 0;
    Sub_080911C8(enemy, work);
    Sub_080911F0(enemy, work);
    Sub_080912A0(enemy, work);
    Sub_08012C08(&enemy->body, &enemy->pos, 32, 32);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 32, 32);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 32, 32);
}

// 0x08091330
void Sub_08091330(struct Enemy *enemy, u32 state)
{
    struct BossPartWork *work = ENEMY_WORK(enemy, BossPartWork);

    work->prevState = work->state;
    work->state = state;
}

// 0x0809133C
void Sub_0809133C(struct Enemy *enemy)
{
    struct BossPartWork *work = ENEMY_WORK(enemy, BossPartWork);

    Sub_080911F0(enemy, work);
    Sub_08091270(enemy, work);
    work->prevState = work->state;
}

// 0x0809135C
void Sub_0809135C(struct Enemy *enemy)
{
    struct BossPartWork *work = ENEMY_WORK(enemy, BossPartWork);

    Sub_0801B064(work->sprite);
}

// 0x0809136C
void Sub_0809136C(struct Enemy *enemy)
{
    struct BossPartWork *work = ENEMY_WORK(enemy, BossPartWork);

    Sub_0801BF48(&work->animState, work->sprite);
    Sub_0801B064(work->sprite);
}

// 0x08091388
void Sub_08091388(struct Enemy *enemy)
{
    struct BossPartWork *work = ENEMY_WORK(enemy, BossPartWork);

    Sub_080911C8(enemy, work);
    Sub_0801BF58(&work->animState, work->sprite);
    Sub_080911F0(enemy, work);
    Sub_080912A0(enemy, work);
}

// 0x080913B8
u32 Sub_080913B8(struct Enemy *enemy, struct EnemyHit *hit)
{
    if (Sub_0808D370(enemy->parent) != 6)
        return 0;
    Sub_0801C128(enemy, hit, 0);
    Sub_0801199C(enemy->gs, 3);
    Sub_080119B4(enemy->gs, -1);
    Sub_080750A0(enemy->gs, 3);
    return 1;
}

// 0x080913F8
void Sub_080913F8(s16 x, s16 y)
{
    Sub_0807E46C(&gUnk_083C40F8, x, y, 0, 0);
}

// 0x08091420
struct SpriteObj *Sub_08091420(struct Entity *entity, struct BossFlashData *data)
{
    struct SpriteTemplate tpl = {2, 1, 5};
    struct BossSharedWorkEx *shared = Sub_0808DA38();
    struct SpriteObj *sprite;

    tpl.paletteNum = shared->paletteEffect;
    sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&tpl, entity->x, entity->y, 50);
    if (sprite == NULL)
        return NULL;
    data->sprite = sprite;
    sprite->useCamera = TRUE;
    SET_TILE(sprite, shared->smokeTile);
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnim_ApplyFrame(sprite, gUnk_083C4120);
    return sprite;
}

// 0x08091494
void Sub_08091494(struct Entity *entity, struct BossFlashData *data)
{
    CLEAR_SPRITE(data->sprite);
}

// 0x080914A0
bool32 Sub_080914A0(struct Entity *entity, struct BossFlashData *data)
{
    if (Sub_08091420(entity, data) == NULL)
        return FALSE;
    return TRUE;
}

// 0x080914B4
void Sub_080914B4(struct Entity *entity, struct BossFlashData *data)
{
    struct MapRect rect;

    data->sprite->hidden = FALSE;
    Sub_08012B84(&rect, entity->x - 16, entity->y - 16, entity->x + 16, entity->y + 16);
    if (!Sub_0800DDD4(ENTITY_GS(entity), &rect))
    {
        Sub_0807E4B4(entity);
    }
    else
    {
        data->sprite->x = entity->x;
        data->sprite->y = entity->y;
        SpriteAnim_Update(data->sprite, gUnk_083C4120);
        if (data->sprite->anim.event == ANIM_EVENT_END)
            Sub_0807E4B4(entity);
    }
}

// 0x08091530
void Sub_08091530(struct Entity *entity, struct BossFlashData *data)
{
    Sub_08091494(entity, data);
}

// 0x0809153C
void Sub_0809153C(struct Entity *entity, struct BossFlashData *data)
{
    Sub_08091420(entity, data);
}

// 0x08091548
void Sub_08091548(struct Entity *entity, struct BossFlashData *data)
{
    Sub_08091494(entity, data);
}

// 0x08091554
void Sub_08091554(s16 x, s16 y)
{
    Sub_0807E46C(&gUnk_083C4134, x, y, 0, 0);
}

// 0x0809157C
struct SpriteObj *Sub_0809157C(struct Entity *entity, struct BossFlashData *data)
{
    struct SpriteTemplate tpl = {2, 1, 5};
    struct BossSharedWorkEx *shared = Sub_0808DA38();
    struct SpriteObj *sprite;

    tpl.paletteNum = shared->paletteEffect;
    sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&tpl, entity->x, entity->y, 50);
    if (sprite == NULL)
        return NULL;
    data->sprite = sprite;
    sprite->useCamera = TRUE;
    SET_TILE(sprite, shared->flashTile);
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnim_ApplyFrame(sprite, gUnk_083C415C);
    return sprite;
}

// 0x080915F0
void Sub_080915F0(struct Entity *entity, struct BossFlashData *data)
{
    CLEAR_SPRITE(data->sprite);
}

// 0x080915FC
bool32 Sub_080915FC(struct Entity *entity, struct BossFlashData *data)
{
    if (Sub_0809157C(entity, data) == NULL)
        return FALSE;
    return TRUE;
}

// 0x08091610
void Sub_08091610(struct Entity *entity, struct BossFlashData *data)
{
    struct MapRect rect;

    data->sprite->hidden = FALSE;
    Sub_08012B84(&rect, entity->x - 16, entity->y - 16, entity->x + 16, entity->y + 16);
    if (!Sub_0800DDD4(ENTITY_GS(entity), &rect))
    {
        Sub_0807E4B4(entity);
    }
    else
    {
        data->sprite->x = entity->x;
        data->sprite->y = entity->y;
        SpriteAnim_Update(data->sprite, gUnk_083C415C);
        if (data->sprite->anim.event == ANIM_EVENT_END)
            Sub_0807E4B4(entity);
    }
}

// 0x0809168C
void Sub_0809168C(struct Entity *entity, struct BossFlashData *data)
{
    Sub_080915F0(entity, data);
}

// 0x08091698
void Sub_08091698(struct Entity *entity, struct BossFlashData *data)
{
    Sub_0809157C(entity, data);
    data->sprite->x = entity->x;
    data->sprite->y = entity->y;
}

// 0x080916B4
void Sub_080916B4(struct Entity *entity, struct BossFlashData *data)
{
    Sub_080915F0(entity, data);
}

// 0x080916C0
void Sub_080916C0(struct Enemy *enemy, s16 width, s16 height)
{
    s32 offset;

    Sub_08012C08(&enemy->body, &enemy->pos, width, height);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 32, 32);
    offset = (Div(0x2000, 3) * 2) >> 8;
    if (enemy->direction == 2)
        enemy->hitRect.right = enemy->pos.x + offset;
    else
        enemy->hitRect.left = enemy->pos.x - offset;
}

// 0x0809171C
void Sub_0809171C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    if (spawn->param == 0)
        enemy->direction = 2;
    else
        enemy->direction = 3;
    Sub_0801AED0(enemy, 32);
    ENEMY_WORK(enemy, BoulderWork)->sprite = Sub_0801AF9C(enemy, 3);
    Sub_080916C0(enemy, 31, 31);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 32, 32);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 31, 31);
    ENEMY_WORK(enemy, BoulderWork)->sprite->oam.bits.matrixNum = Sub_0807E9AC();
    if (Sub_08091E60(enemy) == TRUE)
    {
        Sub_08091A6C(enemy);
    }
    else if (Sub_08091E30(enemy))
    {
        ENEMY_PHASE(enemy) = 2;
        ENEMY_ANIM(enemy) = 2;
    }
    else
    {
        ENEMY_PHASE(enemy) = 0;
        if (enemy->direction == 2)
            ENEMY_ANIM(enemy) = 0;
        else
            ENEMY_ANIM(enemy) = 1;
    }
}

// 0x080917E4
void Sub_080917E4(struct Enemy *enemy)
{
    struct BoulderWork *work = ENEMY_WORK(enemy, BoulderWork);

    if (ENEMY_PHASE(enemy) <= 7)
    {
        if (gUnk_083C416C[ENEMY_PHASE(enemy)](enemy))
        {
            const struct AffineAnimCmd *affine;

            SpriteAnimOffset_Update(work->sprite, gUnk_083C7220[ENEMY_ANIM(enemy)], OFFSET_MODE_RAW);
            affine = gUnk_083C7294[ENEMY_ANIM(enemy)];
            if (affine != NULL)
                SpriteAffine_Update(work->sprite->oam.bits.matrixNum, affine);
        }
    }
    else
    {
        Sub_0801B1C4(enemy);
    }
}

// 0x08091850
bool32 Sub_08091850(struct Enemy *enemy)
{
    struct BoulderWork *work = ENEMY_WORK(enemy, BoulderWork);

    if (enemy->direction == 2)
        enemy->speed.x.fixed = -0x1C000;
    else
        enemy->speed.x.fixed = 0x1C000;
    Sub_0801C72C(enemy, NULL);
    Sub_0801AEF0(enemy, work->sprite);
    Sub_08092100(enemy, work, 12);
    if (Sub_08091E30(enemy) == TRUE)
    {
        Sub_08091EB0(enemy, work->sprite, 2);
        ENEMY_PHASE(enemy) = 2;
    }
    else if (Sub_08091E60(enemy) == TRUE)
    {
        Sub_08091A6C(enemy);
    }
    return TRUE;
}

// 0x080918C4
bool32 Sub_080918C4(struct Enemy *enemy)
{
    struct BoulderWork *work = ENEMY_WORK(enemy, BoulderWork);

    if (enemy->direction == 2)
        enemy->speed.x.fixed = -0x1C000;
    else
        enemy->speed.x.fixed = 0x1C000;
    Sub_0801C72C(enemy, NULL);
    Sub_0801AEF0(enemy, work->sprite);
    Sub_08092100(enemy, work, 12);
    if (Sub_08091E30(enemy) == TRUE)
    {
        Sub_08091EB0(enemy, work->sprite, 2);
        ENEMY_PHASE(enemy) = 2;
    }
    else if (Sub_08091E60(enemy) == TRUE)
    {
        Sub_08091A6C(enemy);
    }
    return TRUE;
}

// 0x08091938
bool32 Sub_08091938(struct Enemy *enemy)
{
    struct BoulderWork *work = ENEMY_WORK(enemy, BoulderWork);

    if (enemy->direction == 2)
        enemy->speed.x.fixed = -0x20000;
    else
        enemy->speed.x.fixed = 0x20000;
    Sub_0801C72C(enemy, NULL);
    Sub_0801AEF0(enemy, work->sprite);
    Sub_08092100(enemy, work, 8);
    if (!Sub_08091E30(enemy))
    {
        Sub_08091EB0(enemy, work->sprite, 0);
        ENEMY_PHASE(enemy) = 0;
    }
    else if (Sub_08091E60(enemy) == TRUE)
    {
        Sub_08091A6C(enemy);
    }
    return TRUE;
}

// 0x080919AC
bool32 Sub_080919AC(struct Enemy *enemy)
{
    struct BoulderWork *work = ENEMY_WORK(enemy, BoulderWork);

    ENEMY_TIMER(enemy) = 30;
    ENEMY_PHASE(enemy) = 4;
    Sub_08091EB0(enemy, work->sprite, 3);
    Sub_08029E54(0x58);
    return TRUE;
}

// 0x080919D0
bool32 Sub_080919D0(struct Enemy *enemy)
{
    struct BoulderWork *work = ENEMY_WORK(enemy, BoulderWork);

    if (--ENEMY_TIMER(enemy) == 0 || Sub_080175A8(enemy->gs) == 2)
    {
        ENEMY_PHASE(enemy) = 1;
        Sub_08091EB0(enemy, work->sprite, 2);
    }
    return TRUE;
}

// 0x08091A08
bool32 Sub_08091A08(struct Enemy *enemy)
{
    struct BoulderWork *work = ENEMY_WORK(enemy, BoulderWork);

    Sub_0801B0B4(enemy->index);
    ENEMY_PHASE(enemy) = 6;
    Sub_08091EB0(enemy, work->sprite, 4);
    ENEMY_TIMER(enemy)++;
    return TRUE;
}

// 0x08091A34
bool32 Sub_08091A34(struct Enemy *enemy)
{
    struct BoulderWork *work = ENEMY_WORK(enemy, BoulderWork);

    if (SpriteAffine_IsEnded(work->sprite->oam.bits.matrixNum))
    {
        Sub_08029E54(0x1A);
        Sub_0801BECC(enemy, 1);
        Sub_0801B1C4(enemy);
        return FALSE;
    }
    return TRUE;
}

// 0x08091A6C
void Sub_08091A6C(struct Enemy *enemy)
{
    Sub_0801CE04(enemy);
    Sub_080916C0(enemy, 1, 31);
    ENEMY_PHASE(enemy) = 7;
    ENEMY_ANIM(enemy) = 2;
    ENEMY_WORK(enemy, BoulderWork)->fallDist = 0x10000;
}

// 0x08091A9C
bool32 Sub_08091A9C(struct Enemy *enemy)
{
    struct BoulderWork *work = ENEMY_WORK(enemy, BoulderWork);

    if (enemy->direction == 2)
        enemy->speed.x.fixed = -0x20000;
    else
        enemy->speed.x.fixed = 0x20000;
    Sub_08092100(enemy, work, 6);
    work->fallDist += 0x20000;
    if ((work->fallDist >> 16) > 31)
    {
        work->fallDist = 0x1F0000;
        Sub_080916C0(enemy, 31, 31);
    }
    if (Sub_0801CE44(enemy) == TRUE)
    {
        if (Sub_08091E84(enemy))
        {
            Sub_08029E54(0x105);
            Sub_0801B1C4(enemy);
            return FALSE;
        }
        if (!Sub_08091E60(enemy))
        {
            if (Sub_08091E30(enemy) == TRUE)
            {
                Sub_08091EB0(enemy, work->sprite, 2);
                ENEMY_PHASE(enemy) = 2;
            }
            else
            {
                Sub_08091EB0(enemy, work->sprite, 0);
                ENEMY_PHASE(enemy) = 0;
            }
            Sub_080916C0(enemy, 31, 31);
        }
    }
    Sub_0801AEF0(enemy, work->sprite);
    return TRUE;
}

// 0x08091B64
void Sub_08091B64(struct Enemy *enemy)
{
    struct BoulderWork *work = ENEMY_WORK(enemy, BoulderWork);

    SpriteMatrix_Free(work->sprite->oam.bits.matrixNum);
    Sub_0801B064(work->sprite);
    Sub_08092044(enemy->parent);
}

// 0x08091B88
bool32 Sub_08091B88(struct Enemy *enemy, const struct MapOffset *target, u32 radius)
{
    struct MapOffset diff;
    s32 val;

    diff.x = enemy->pos.x - target->x;
    diff.y = enemy->pos.y - target->y;
    val = diff.x;
    if (val < 0)
        diff.x = -val;
    val = diff.y;
    if (val < 0)
        diff.y = -val;
    if (Sub_08048390(diff.x, diff.y) < radius + 32)
        return TRUE;
    return FALSE;
}

// 0x08091BEC
bool32 Sub_08091BEC(struct Enemy *enemy)
{
    struct MapOffset pos;

    Sub_0801174C(enemy->gs, &pos.x, &pos.y);
    return Sub_08091B88(enemy, &pos, 16);
}

// 0x08091C10
bool32 Sub_08091C10(struct Enemy *enemy)
{
    struct MapRect rect;
    struct MapOffset center;

    if (Sub_08017604(enemy->gs, &rect) == 2)
        return FALSE;
    center.x = rect.left + ((rect.right - rect.left) >> 1);
    center.y = rect.top + ((rect.bottom - rect.top) >> 1);
    return Sub_08091B88(enemy, &center, 8);
}

// 0x08091C80
u32 Sub_08091C80(struct Enemy *enemy, struct EnemyHit *hit)
{
    s32 speedX;

    if (ENEMY_PHASE(enemy) == 5 || ENEMY_PHASE(enemy) == 6)
        return 0;
    if (!Sub_08091BEC(enemy))
        return 0;
    if (enemy->direction == 2)
        speedX = -0x78000;
    else
        speedX = 0x78000;
    Sub_0801C128(enemy, hit, 0);
    Sub_080372A4(enemy->gs, &speedX, &gUnk_083C418C, 14);
    return 1;
}

// 0x08091CE8
u32 Sub_08091CE8(struct Enemy *enemy, struct DrillHit *hit)
{
    u32 result;

    if (ENEMY_PHASE(enemy) == 0 || ENEMY_PHASE(enemy) == 3 || ENEMY_PHASE(enemy) == 4)
    {
        if (!Sub_08091C10(enemy))
        {
            result = 0;
        }
        else
        {
            result = Sub_0801B5D0(enemy, hit);
            if (result == 1)
                ENEMY_PHASE(enemy) = 3;
            else if (result == 2)
                ENEMY_PHASE(enemy) = 5;
        }
        return result;
    }
    Sub_080117FC(enemy->gs, 0x80);
    return 0;
}

// 0x08091D44
u32 Sub_08091D44(struct Enemy *enemy, struct DrillHit *hit)
{
    return 0;
}

// 0x08091D48
void Sub_08091D48(struct Enemy *enemy)
{
    struct BoulderWork *work = ENEMY_WORK(enemy, BoulderWork);

    Sub_0801BF48(&work->animState, work->sprite);
    if (work->sprite->oam.bits.affineMode == 0)
    {
        work->isAffine = FALSE;
    }
    else
    {
        work->isAffine = TRUE;
        Sub_0801BF68(&work->affineState, work->sprite->oam.bits.matrixNum);
        SpriteMatrix_Free(work->sprite->oam.bits.matrixNum);
    }
    Sub_0801B064(work->sprite);
}

// 0x08091DA4
void Sub_08091DA4(struct Enemy *enemy)
{
    struct BoulderWork *work = ENEMY_WORK(enemy, BoulderWork);

    work->sprite = Sub_0801AF9C(enemy, 3);
    Sub_0801BF58(&work->animState, work->sprite);
    SpriteAnimOffset_ApplyFrame(work->sprite, gUnk_083C7220[ENEMY_ANIM(enemy)], OFFSET_MODE_RAW);
    if (work->isAffine)
    {
        work->sprite->oam.bits.affineMode = 3;
        work->sprite->oam.bits.matrixNum = Sub_0807E9AC();
        Sub_0801BF7C(&work->affineState, work->sprite->oam.bits.matrixNum);
        Sprite_UpdateCenter(work->sprite);
    }
    Sub_0801AEF0(enemy, work->sprite);
}

// 0x08091E30
bool32 Sub_08091E30(struct Enemy *enemy)
{
    s32 slope = Sub_08014D60(enemy->gs, enemy->pos.x, enemy->pos.y + 32);

    if (slope == 1 || slope == 2 || slope == 4 || slope == 5)
        return TRUE;
    return FALSE;
}

// 0x08091E60
bool32 Sub_08091E60(struct Enemy *enemy)
{
    if (Sub_08014DC0(enemy->gs, enemy->pos.x, enemy->body.bottom + 1) != 0)
        return FALSE;
    return TRUE;
}

// 0x08091E84
bool32 Sub_08091E84(struct Enemy *enemy)
{
    struct MapRect rect;

    Sub_0800FCF0(enemy->gs, &rect);
    if (enemy->pos.y + 47 >= rect.bottom)
        return TRUE;
    return FALSE;
}

// 0x08091EB0
void Sub_08091EB0(struct Enemy *enemy, struct SpriteObj *sprite, u32 anim)
{
    struct BoulderWork *work = ENEMY_WORK(enemy, BoulderWork);

    if (anim == 0 && enemy->direction == 3)
        anim = 1;
    if (anim <= 4 && anim != ENEMY_ANIM(enemy))
    {
        SpriteAnim_Start(sprite, 0, 0);
        ENEMY_ANIM(enemy) = anim;
        if (gUnk_083C7294[anim] != NULL)
        {
            sprite->oam.bits.affineMode = 3;
            SpriteAffine_Restart(work->sprite->oam.bits.matrixNum, 0, 0);
        }
        else
        {
            sprite->oam.bits.affineMode = 0;
        }
        Sprite_UpdateCenter(sprite);
    }
}

// 0x08091F34
void Sub_08091F34(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    ENEMY_PHASE(enemy) = 0;
    ENEMY_WAIT(enemy) = 0;
    ENEMY_STEP(enemy) = spawn->param;
}

// 0x08091F4C
void Sub_08091F4C(struct Enemy *enemy)
{
    if (ENEMY_PHASE(enemy) <= 3)
        gUnk_083C72A8[ENEMY_PHASE(enemy)](enemy);
}

// 0x08091F74
void Sub_08091F74(struct Enemy *enemy)
{
}

// 0x08091F78
void Sub_08091F78(struct Enemy *enemy)
{
    struct BoulderSpawnerWork *work = ENEMY_WORK(enemy, BoulderSpawnerWork);

    if (Sub_0809200C(enemy))
    {
        work->timer = work->minDelay + (u16)(Random() % work->delayRange);
        ENEMY_PHASE(enemy) = 2;
    }
}

// 0x08091FB0
void Sub_08091FB0(struct Enemy *enemy)
{
    struct BoulderSpawnerWork *work = ENEMY_WORK(enemy, BoulderSpawnerWork);

    if (work->timer == 0)
    {
        if (Sub_0809200C(enemy))
        {
            Sub_0801B2C4(enemy, 0xAB, ENEMY_STEP(enemy), enemy->pos.x, enemy->pos.y - 4);
            ENEMY_PHASE(enemy) = 3;
        }
        else
        {
            ENEMY_PHASE(enemy) = 1;
        }
    }
    else
    {
        work->timer--;
    }
}

// 0x08092008
void Sub_08092008(struct Enemy *enemy)
{
}

// 0x0809200C
bool32 Sub_0809200C(struct Enemy *enemy)
{
    struct BoulderSpawnerWork *work = ENEMY_WORK(enemy, BoulderSpawnerWork);
    struct MapOffset playerPos;

    Sub_080117BC(enemy->gs, &playerPos);
    if (work->minX <= playerPos.x && work->maxX >= playerPos.x)
        return TRUE;
    return FALSE;
}

// 0x08092040
void Sub_08092040(struct Enemy *enemy)
{
}

// 0x08092044
void Sub_08092044(struct Enemy *enemy)
{
    ENEMY_PHASE(enemy) = 1;
}

// 0x0809204C
void Sub_0809204C(struct Enemy *enemy, s16 x, u16 delay)
{
    struct BoulderSpawnerWork *work = ENEMY_WORK(enemy, BoulderSpawnerWork);

    if (ENEMY_WAIT(enemy) == 0)
    {
        work->minDelay = delay;
        work->minX = x;
        ENEMY_WAIT(enemy) = 1;
    }
    else
    {
        if (work->minDelay > delay)
        {
            u16 tmp = delay;
            delay = work->minDelay;
            work->minDelay = tmp;
        }
        work->delayRange = delay - work->minDelay;
        if (work->delayRange == 0)
            work->delayRange = 1;
        work->maxX = x;
        if (work->maxX < work->minX)
        {
            s32 tmp = work->maxX;
            work->maxX = work->minX;
            work->minX = tmp;
        }
        ENEMY_PHASE(enemy) = 1;
    }
}

// 0x080920B8
void Sub_080920B8(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BoulderMarkerWork *work = ENEMY_WORK(enemy, BoulderMarkerWork);

    work->delay = spawn->param;
    work->x = enemy->pos.x;
}

// 0x080920C8
void Sub_080920C8(struct Enemy *enemy)
{
    s32 pos = 0;
    struct Enemy *spawner = Sub_0801BC0C(&pos, 0xB1);

    if (spawner != NULL)
    {
        struct BoulderMarkerWork *work = ENEMY_WORK(enemy, BoulderMarkerWork);

        Sub_0809204C(spawner, work->x, work->delay);
        Sub_0801B1C4(enemy);
    }
}

// 0x08092100
void Sub_08092100(struct Enemy *enemy, struct BoulderWork *work, s32 period)
{
    work->sfxTimer++;
    if (work->sfxTimer % period == 0)
    {
        if (Sub_0800DEA8(enemy->gs, &enemy->body) && !Sub_08076384(enemy->gs, &enemy->body, 0x11E))
            Sub_08029E54(0xDC);
    }
}

// 0x08092148
void Sub_08092148(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct ShooterWork *work = ENEMY_WORK(enemy, ShooterWork);

    Sub_0801AED0(enemy, 8);
    Sub_08012C08(&enemy->body, &enemy->pos, 8, 8);
    enemy->hitRect = enemy->body;
    enemy->drillRect = enemy->body;
    switch (spawn->param & 0xFF)
    {
    case 0:
        enemy->direction = 2;
        work->offsetX = -10;
        work->offsetY = 0;
        break;
    case 1:
        enemy->direction = 3;
        work->offsetX = 10;
        work->offsetY = 0;
        break;
    case 2:
        enemy->direction = 0;
        work->offsetX = 0;
        work->offsetY = -10;
        break;
    case 3:
        enemy->direction = 1;
        work->offsetX = 0;
        work->offsetY = 10;
        break;
    default:
        enemy->direction = 2;
        work->offsetX = -10;
        work->offsetY = 0;
        break;
    }
    ENEMY_PHASE(enemy) = 0;
    work->cooldown = spawn->param >> 8;
}

// 0x080921F8
void Sub_080921F8(struct Enemy *enemy)
{
    struct ShooterWork *work = ENEMY_WORK(enemy, ShooterWork);

    gUnk_083C72B8[ENEMY_PHASE(enemy)](enemy, work);
}

// 0x08092218
u32 Sub_08092218(struct Enemy *enemy, struct EnemyHit *hit)
{
    return 0;
}

// 0x0809221C
void Sub_0809221C(struct Enemy *enemy)
{
}

// 0x08092220
void Sub_08092220(struct Enemy *enemy)
{
}

// 0x08092224
void Sub_08092224(struct Enemy *enemy)
{
}

// 0x08092228
bool32 Sub_08092228(struct Enemy *enemy, struct ShooterWork *work)
{
    if (Sub_08092244(enemy) == TRUE)
        ENEMY_PHASE(enemy) = 1;
    return TRUE;
}

// 0x08092244
bool32 Sub_08092244(struct Enemy *enemy)
{
    struct MapRect range;
    struct MapRect playerRect;
    s32 width;
    s32 height;

    if (enemy->direction == 2 || enemy->direction == 3)
    {
        width = 120;
        height = 50;
    }
    else
    {
        width = 50;
        height = 100;
    }
    Sub_08012C08(&range, &enemy->pos, width, height);
    Sub_0802E57C(enemy->gs, &playerRect);
    return Sub_08012D78(&playerRect, &range);
}

// 0x08092288
bool32 Sub_08092288(struct Enemy *enemy, struct ShooterWork *work)
{
    s32 x = enemy->pos.x + work->offsetX;
    s32 y = enemy->pos.y + work->offsetY;

    Sub_08029E54(0x118);
    Sub_0801B2C4(enemy, 0xAD, (u16)enemy->direction, x, y);
    ENEMY_PHASE(enemy) = 2;
    work->timer = work->cooldown;
    return TRUE;
}

// 0x080922EC
bool32 Sub_080922EC(struct Enemy *enemy, struct ShooterWork *work)
{
    if (--work->timer == 0)
        ENEMY_PHASE(enemy) = 0;
    return TRUE;
}
