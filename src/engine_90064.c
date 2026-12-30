#include "engine_90064.h"

extern void Sub_0800E044(struct GameState *gs, struct MapOffset *out);
extern void Sub_08011728(struct GameState *gs, s16 *outX, s16 *outY);
extern u32 Sub_08048390(s32 x, s32 y);
extern void Sub_0804CEDC(struct GameState *gs, const struct MapOffset *pos, s32 kind, s32 delay);
extern void Sub_0808D354(struct Enemy *enemy, s32 state);
extern struct BossSharedWork *Sub_0808DA38(void);
extern bool32 Sub_0808F6D8(struct Enemy *enemy, const struct MapRect *rect);
extern void Sub_0808FFAC(struct Enemy *enemy, struct BossShotWork *work);
extern void Sub_0808FFD0(struct Enemy *enemy, struct BossShotWork *work);
extern struct SpriteObj *Sub_080910A4(u8 kind, s16 x, s16 y);
extern void Sub_0809110C(struct SpriteObj *sprite);
extern void Sub_08091118(struct GameState *gs, struct SpriteObj *sprite, s16 x, s16 y, u32 kind);
extern void Sub_080913F8(s16 x, s16 y);
extern void Sub_08091554(s16 x, s16 y);

extern const struct EnemyClass gUnk_08233770;
extern const struct EnemyClass gUnk_082337AC;
extern const struct AnimCmd gUnk_083C0ED0[];
extern const struct AnimCmd gUnk_083C0EE0[];
extern const struct EnemyVec gUnk_083C0EE8[8];
extern const BossShotStateFunc gUnk_083C0F28[];
extern const struct EnemyType gUnk_083C0F44;
extern const BossShotStateFunc gUnk_083C0F50[];
extern const struct EnemyType gUnk_083C0F68;
extern const struct EnemyClass gUnk_083C0F74;
extern const struct AnimCmd gUnk_083C0FB0[];
extern const struct AnimCmd *const gUnk_083C0FD8[];
extern const struct MapOffset gUnk_083C0FE0[];
extern const BossMissileStateFunc gUnk_083C0FEC[];
extern const struct EnemyType gUnk_083C1004;

// 0x08090064
bool32 Sub_08090064(struct GameState *gs, struct EnemyVec *pos, s32 vx, s32 vy)
{
    pos->x.fixed += vx;
    pos->y.fixed += vy;
    if (Sub_0800CFA0(gs, pos->x.part.pixel, pos->y.part.pixel) != 0)
        return TRUE;
    return FALSE;
}

// 0x08090090
void Sub_08090090(struct GameState *gs, const struct EnemyVec *pos, struct SpriteObj *sprite, const struct AnimCmd *anim)
{
    struct MapRect rect;

    sprite->x = pos->x.part.pixel;
    sprite->y = pos->y.part.pixel;
    Sub_08012B84(&rect, sprite->x, sprite->y, sprite->x, sprite->y);
    if (Sub_0800DDD4(gs, &rect))
        sprite->hidden = FALSE;
    else
        sprite->hidden = TRUE;
    SpriteAnim_Update(sprite, anim);
}

// 0x080900DC
bool32 Sub_080900DC(struct Enemy *enemy, struct BossShotWork *work)
{
    work->timer = 0;
    ENEMY_PHASE(enemy) = 1;
    return FALSE;
}

// 0x080900EC
bool32 Sub_080900EC(struct Enemy *enemy, struct BossShotWork *work)
{
    Sub_08090090(enemy->gs, work->positions, work->sprite, gUnk_083C0ED0);
    if (++work->timer > 2)
    {
        work->timer = 0;
        enemy->speed.x.fixed = -0x20000;
        enemy->speed.y.fixed = 0;
        ENEMY_PHASE(enemy) = 2;
    }
    return FALSE;
}

// 0x08090130
bool32 Sub_08090130(struct Enemy *enemy, struct BossShotWork *work)
{
    s16 px;
    s16 py;
    s32 dx;
    s32 dy;
    s32 dist;

    Sub_0801C1C8(enemy);
    Sub_0801AEF0(enemy, work->sprite);
    SpriteAnim_Update(work->sprite, gUnk_083C0ED0);
    if (++work->timer > 10)
    {
        Sub_08011728(enemy->gs, &px, &py);
        dx = px - enemy->pos.x;
        if (dx < 0)
            dx = -dx;
        dy = py - enemy->pos.y;
        if (dy < 0)
            dy = -dy;
        dist = Sub_08048390(dx, dy);
        enemy->speed.x.fixed = ((px - enemy->pos.x) << 17) / dist;
        enemy->speed.y.fixed = ((py - enemy->pos.y) << 17) / dist;
        work->timer = 0;
        ENEMY_PHASE(enemy) = 3;
    }
    return FALSE;
}

// 0x080901DC
bool32 Sub_080901DC(struct Enemy *enemy, struct BossShotWork *work)
{
    Sub_0801C1C8(enemy);
    Sub_0801AEF0(enemy, work->sprite);
    SpriteAnim_Update(work->sprite, gUnk_083C0ED0);
    enemy->pos.x = enemy->fixedPos.x.part.pixel;
    enemy->pos.y = enemy->fixedPos.y.part.pixel;
    if (++work->timer > 63)
    {
        ENEMY_TIMER(enemy) = 0;
        ENEMY_PHASE(enemy) = 4;
        Sub_08029E54(0x2F);
    }
    return FALSE;
}

// 0x08090238
bool32 Sub_08090238(struct Enemy *enemy, struct BossShotWork *work)
{
    s32 i;

    work->positions[0].x.fixed = enemy->pos.x << 16;
    work->positions[0].y.fixed = enemy->pos.y << 16;
    for (i = 0; i < 8; i++)
    {
        work->active[i] = TRUE;
        work->positions[i + 1] = work->positions[0];
        SpriteAnim_Start(work->shards[i], 0, 0);
        SpriteAnim_ApplyFrame(work->shards[i], gUnk_083C0EE0);
        Sub_08090090(enemy->gs, &work->positions[i + 1], work->shards[i], gUnk_083C0EE0);
    }
    work->sprite->hidden = TRUE;
    work->timer = 0;
    ENEMY_PHASE(enemy) = 5;
    return FALSE;
}

// 0x080902DC
bool32 Sub_080902DC(struct Enemy *enemy, struct BossShotWork *work)
{
    bool32 anyActive = FALSE;
    s32 i;

    Sub_0808DA38();
    for (i = 0; i < 8; i++)
    {
        if (!work->active[i])
        {
            work->shards[i]->hidden = TRUE;
        }
        else
        {
            anyActive = TRUE;
            Sub_08090090(enemy->gs, &work->positions[i + 1], work->shards[i], gUnk_083C0EE0);
            if (Sub_08090064(enemy->gs, &work->positions[i + 1], gUnk_083C0EE8[i].x.fixed, gUnk_083C0EE8[i].y.fixed))
                work->active[i] = FALSE;
        }
    }
    work->timer++;
    if (!anyActive || work->timer > 30)
        return TRUE;
    return FALSE;
}

// 0x08090394
bool32 Sub_08090394(struct Enemy *enemy, struct BossShotWork *work)
{
    Sub_0804CEDC(enemy->gs, &enemy->pos, 0, 0);
    return TRUE;
}

// 0x080903AC
struct Enemy *Sub_080903AC(struct Enemy *parent, s16 x, s16 y)
{
    struct Enemy *enemy = Sub_0801B400(&gUnk_08233770, parent->gs, 300, 0, x, y, &gUnk_083C0F44);

    enemy->parent = parent;
    return enemy;
}

// 0x080903E8
void Sub_080903E8(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BossShotWork *work = ENEMY_WORK(enemy, BossShotWork);

    Sub_08029E54(0x28);
    ENEMY_PHASE(enemy) = 0;
    ENEMY_ANIM(enemy) = 0xFF;
    Sub_0808FFD0(enemy, work);
    work->positions = AllocZeroed(9 * sizeof(struct EnemyVec));
    work->positions[0].x.fixed = enemy->pos.x << 16;
    work->positions[0].y.fixed = enemy->pos.y << 16;
    Sub_08012C08(&enemy->body, &enemy->pos, 13, 13);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 13, 13);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 13, 13);
}

// 0x08090458
void Sub_08090458(struct Enemy *enemy)
{
    struct BossShotWork *work = ENEMY_WORK(enemy, BossShotWork);

    if (gUnk_083C0F28[ENEMY_PHASE(enemy)](enemy, work))
        Sub_0801B1C4(enemy);
}

// 0x08090488
void Sub_08090488(struct Enemy *enemy)
{
    struct BossShotWork *work = ENEMY_WORK(enemy, BossShotWork);

    Sub_0808FFAC(enemy, work);
    Free(work->positions);
}

// 0x080904A0
void Sub_080904A0(struct Enemy *enemy)
{
    struct BossShotWork *work = ENEMY_WORK(enemy, BossShotWork);

    Sub_0801BF48(&work->animState, work->sprite);
    Sub_0808FFAC(enemy, work);
}

// 0x080904C0
void Sub_080904C0(struct Enemy *enemy)
{
    struct BossShotWork *work = ENEMY_WORK(enemy, BossShotWork);
    s32 i;

    Sub_0808FFD0(enemy, work);
    if (ENEMY_PHASE(enemy) > 3)
    {
        work->sprite->hidden = TRUE;
    }
    else
    {
        Sub_0801BF58(&work->animState, work->sprite);
        SpriteAnim_ApplyFrame(work->sprite, gUnk_083C0ED0);
        Sub_0801AEF0(enemy, work->sprite);
    }
    for (i = 0; i < 8; i++)
    {
        if (work->active[i])
            Sub_08090090(enemy->gs, &work->positions[i + 1], work->shards[i], gUnk_083C0EE0);
        else
            work->shards[i]->hidden = TRUE;
    }
}

// 0x0809054C
u32 Sub_0809054C(struct Enemy *enemy, struct EnemyHit *hit)
{
    if (ENEMY_PHASE(enemy) != 5)
    {
        ENEMY_PHASE(enemy) = 6;
        Sub_0801C128(enemy, hit, 1);
        return 1;
    }
    Sub_0801C128(enemy, hit, 0);
    return 1;
}

// 0x08090574
bool32 Sub_08090574(struct Enemy *enemy, struct MapRect *rect)
{
    struct BossShotWork *work = ENEMY_WORK(enemy, BossShotWork);
    struct MapRect shardRect;
    s32 i;

    if (ENEMY_PHASE(enemy) != 5)
        return Sub_0801B464(enemy, rect);

    for (i = 0; i < 8; i++)
    {
        if (work->active[i])
        {
            Sub_08012B84(&shardRect,
                work->positions[i + 1].x.part.pixel - 4,
                work->positions[i + 1].y.part.pixel - 4,
                work->positions[i + 1].x.part.pixel + 4,
                work->positions[i + 1].y.part.pixel + 4);
            if (Sub_08012D78(&shardRect, rect) == TRUE)
            {
                work->active[i] = FALSE;
                enemy->hitByDrill = 0;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x0809060C
void Sub_0809060C(struct Enemy *enemy, struct BossShotWork *work)
{
    struct SpriteTemplate tpl = {2, 1, 5};
    struct BossSharedWork *shared = Sub_0808DA38();
    struct SpriteObj *sprite;

    tpl.paletteNum = shared->paletteA;
    sprite = Sprite_CreateRetry(&tpl, enemy->pos.x, enemy->pos.y, 150);
    sprite->useCamera = TRUE;
    work->sprite = sprite;
    SET_TILE(sprite, shared->tileNum);
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnim_ApplyFrame(sprite, gUnk_083C0FB0);
}

// 0x0809067C
bool32 Sub_0809067C(struct Enemy *enemy, struct BossShotWork *work)
{
    work->timer = 0;
    ENEMY_PHASE(enemy) = 1;
    return FALSE;
}

// 0x0809068C
bool32 Sub_0809068C(struct Enemy *enemy, struct BossShotWork *work)
{
    Sub_0801AEF0(enemy, work->sprite);
    SpriteAnim_Update(work->sprite, gUnk_083C0FB0);
    if (++work->timer > 2)
    {
        work->timer = 0;
        enemy->speed.x.fixed = -0x20000;
        enemy->speed.y.fixed = 0;
        ENEMY_PHASE(enemy) = 2;
    }
    return FALSE;
}

// 0x080906D4
bool32 Sub_080906D4(struct Enemy *enemy, struct BossShotWork *work)
{
    s16 px;
    s16 py;
    s32 dx;
    s32 dy;
    s32 dist;

    Sub_0801C1C8(enemy);
    Sub_0801AEF0(enemy, work->sprite);
    SpriteAnim_Update(work->sprite, gUnk_083C0FB0);
    if (++work->timer > 10)
    {
        Sub_08011728(enemy->gs, &px, &py);
        dx = px - enemy->pos.x;
        if (dx < 0)
            dx = -dx;
        dy = py - enemy->pos.y;
        if (dy < 0)
            dy = -dy;
        dist = Sub_08048390(dx, dy);
        enemy->speed.x.fixed = ((px - enemy->pos.x) << 17) / dist;
        enemy->speed.y.fixed = ((py - enemy->pos.y) << 17) / dist;
        work->timer = 0;
        ENEMY_PHASE(enemy) = 3;
    }
    return FALSE;
}

// 0x08090780
bool32 Sub_08090780(struct Enemy *enemy, struct BossShotWork *work)
{
    Sub_0801C1C8(enemy);
    Sub_0801AEF0(enemy, work->sprite);
    SpriteAnim_Update(work->sprite, gUnk_083C0FB0);
    enemy->pos.x = enemy->fixedPos.x.part.pixel;
    enemy->pos.y = enemy->fixedPos.y.part.pixel;
    return FALSE;
}

// 0x080907B8
bool32 Sub_080907B8(struct Enemy *enemy, struct BossShotWork *work)
{
    struct BossSharedWork *shared = Sub_0808DA38();

    Sub_0801C1C8(enemy);
    Sub_0801AEF0(enemy, work->sprite);
    work->flashTimer++;
    if (work->flashTimer & 2)
        work->sprite->oam.bits.paletteNum = shared->paletteA;
    else
        work->sprite->oam.bits.paletteNum = shared->paletteB;
    SpriteAnim_Update(work->sprite, gUnk_083C0FB0);
    enemy->pos.x = enemy->fixedPos.x.part.pixel;
    enemy->pos.y = enemy->fixedPos.y.part.pixel;
    if (Sub_0808F6D8(enemy->parent, &enemy->hitRect))
    {
        Sub_08029E54(0x32);
        Sub_08029E54(0x117);
        Sub_0804CEDC(enemy->gs, &enemy->pos, 0, 0);
        Sub_0808D354(enemy->parent, 7);
        return TRUE;
    }
    return FALSE;
}

// 0x0809085C
bool32 Sub_0809085C(struct Enemy *enemy, struct BossShotWork *work)
{
    Sub_0804CEDC(enemy->gs, &enemy->pos, 0, 0);
    return TRUE;
}

// 0x08090874
void Sub_08090874(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BossShotWork *work = ENEMY_WORK(enemy, BossShotWork);

    Sub_08029E54(0x28);
    ENEMY_PHASE(enemy) = 0;
    ENEMY_ANIM(enemy) = 0xFF;
    Sub_0809060C(enemy, work);
    Sub_08012C08(&enemy->body, &enemy->pos, 13, 13);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 13, 13);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 13, 13);
}

// 0x080908CC
void Sub_080908CC(struct Enemy *enemy)
{
    struct BossShotWork *work = ENEMY_WORK(enemy, BossShotWork);

    if (gUnk_083C0F50[ENEMY_PHASE(enemy)](enemy, work) || !Sub_0800DE38(enemy->gs, &enemy->body))
        Sub_0801B1C4(enemy);
}

// 0x0809090C
void Sub_0809090C(struct Enemy *enemy)
{
    struct BossShotWork *work = ENEMY_WORK(enemy, BossShotWork);

    CLEAR_SPRITE(work->sprite);
}

// 0x0809091C
void Sub_0809091C(struct Enemy *enemy)
{
    struct BossShotWork *work = ENEMY_WORK(enemy, BossShotWork);

    Sub_0801BF48(&work->animState, work->sprite);
    CLEAR_SPRITE(work->sprite);
}

// 0x08090938
void Sub_08090938(struct Enemy *enemy)
{
    struct BossShotWork *work = ENEMY_WORK(enemy, BossShotWork);

    Sub_0809060C(enemy, work);
    Sub_0801BF58(&work->animState, work->sprite);
}

// 0x08090954
u32 Sub_08090954(struct Enemy *enemy, struct EnemyHit *hit)
{
    Sub_0801C128(enemy, hit, 0);
    ENEMY_PHASE(enemy) = 5;
    enemy->flags ^= ENEMY_CLASS_HURTS_A | ENEMY_CLASS_DRILLABLE;
    return 1;
}

// 0x08090978
u32 Sub_08090978(struct Enemy *enemy, struct DrillHit *hit)
{
    struct BossShotWork *work = ENEMY_WORK(enemy, BossShotWork);
    struct BossSharedWork *shared = Sub_0808DA38();

    if (ENEMY_PHASE(enemy) != 4)
    {
        work->sprite->oam.bits.paletteNum = shared->paletteB;
        Sub_08029E54(0x11F);
        enemy->speed.x.fixed = -(enemy->speed.x.fixed * 2);
        enemy->speed.y.fixed = -(enemy->speed.y.fixed * 2);
        ENEMY_PHASE(enemy) = 4;
        enemy->flags ^= ENEMY_CLASS_HURTS_A | ENEMY_CLASS_DRILLABLE;
    }
    return 0;
}

// 0x080909D0
struct Enemy *Sub_080909D0(struct Enemy *parent, s16 x, s16 y)
{
    struct Enemy *enemy = Sub_0801B400(&gUnk_083C0F74, parent->gs, 301, 0, x, y, &gUnk_083C0F68);

    enemy->parent = parent;
    return enemy;
}

// 0x08090A0C
bool32 Sub_08090A0C(const struct BossMissileWork *work)
{
    if (work->mode == 4 || work->mode == 5)
        return TRUE;
    return FALSE;
}

// 0x08090A20
u32 Sub_08090A20(const struct BossMissileWork *work)
{
    if (Sub_08090A0C(work))
        return 1;
    return 0;
}

// 0x08090A34
void Sub_08090A34(struct Enemy *enemy, struct BossMissileWork *work, s32 index)
{
    work->sprites[index] = Sub_080910A4(Sub_08090A20(work), enemy->pos.x, enemy->pos.y);
    work->sprites[index]->offsetX = gUnk_083C0FE0[index].x;
    work->sprites[index]->offsetY = gUnk_083C0FE0[index].y;
}

// 0x08090A70
void Sub_08090A70(struct GameState *gs, struct SpriteObj *sprite, s16 x, s16 y)
{
    struct MapRect rect;

    sprite->x = x;
    sprite->y = y;
    Sub_08012B84(&rect, x - 32, y - 32, x + 32, y + 32);
    if (Sub_0800DDD4(gs, &rect))
        sprite->hidden = FALSE;
    else
        sprite->hidden = TRUE;
}

// 0x08090ACC
void Sub_08090ACC(struct Enemy *enemy, struct BossMissileWork *work)
{
    if (work->smokePeriod != 0)
    {
        if (++work->smokeTimer == work->smokePeriod)
        {
            work->smokeTimer = 0;
            Sub_080913F8(enemy->pos.x + 20, enemy->pos.y);
        }
    }
}

// 0x08090B04
bool32 Sub_08090B04(struct Enemy *enemy, struct BossMissileWork *work)
{
    s16 px;
    s16 py;
    struct MapOffset cam;

    switch (ENEMY_PHASE(enemy))
    {
    case 0:
        ENEMY_WAIT(enemy) = 0;
        ENEMY_PHASE(enemy)++;
    case 1:
        Sub_08011728(enemy->gs, &px, &py);
        enemy->speed.x.fixed = -0x20000;
        if (py < enemy->pos.y)
            enemy->speed.y.fixed = -0x5555;
        else if (py > enemy->pos.y)
            enemy->speed.y.fixed = 0x5555;
        Sub_0801C1C8(enemy);
        Sub_0800E044(enemy->gs, &cam);
        if (enemy->pos.x <= cam.x + 208)
        {
            Sub_08029E54(0x117);
            Sub_08091554(enemy->pos.x - 10, enemy->pos.y);
            ENEMY_PHASE(enemy)++;
        }
        break;
    case 2:
        Sub_08011728(enemy->gs, &px, &py);
        enemy->speed.x.fixed = 0x20000;
        if (py < enemy->pos.y)
            enemy->speed.y.fixed = -0x5555;
        else if (py > enemy->pos.y)
            enemy->speed.y.fixed = 0x5555;
        Sub_0801C1C8(enemy);
        if (enemy->pos.x >= enemy->prevPos.x)
            return TRUE;
        break;
    }
    return FALSE;
}

// 0x08090C04
bool32 Sub_08090C04(struct Enemy *enemy, struct BossMissileWork *work)
{
    s16 px;
    s16 py;
    struct MapOffset cam;

    Sub_08011728(enemy->gs, &px, &py);
    enemy->speed.x.fixed = -0x40000;
    if (py < enemy->pos.y)
        enemy->speed.y.fixed = -0x5555;
    else if (py > enemy->pos.y)
        enemy->speed.y.fixed = 0x5555;
    Sub_0801C1C8(enemy);
    Sub_0800E044(enemy->gs, &cam);
    if (cam.x > enemy->pos.x)
        return TRUE;
    return FALSE;
}

// 0x08090C6C
bool32 Sub_08090C6C(struct Enemy *enemy, struct BossMissileWork *work)
{
    s16 px;
    s16 py;
    struct MapOffset cam;

    switch (ENEMY_PHASE(enemy))
    {
    case 0:
        ENEMY_WAIT(enemy) = 0;
        ENEMY_PHASE(enemy)++;
    case 1:
        Sub_08011728(enemy->gs, &px, &py);
        enemy->speed.x.fixed = -0x20000;
        if (py < enemy->pos.y)
            enemy->speed.y.fixed = -0x8000;
        else if (py > enemy->pos.y)
            enemy->speed.y.fixed = 0x8000;
        Sub_0801C1C8(enemy);
        Sub_0800E044(enemy->gs, &cam);
        if (enemy->pos.x <= cam.x + 208)
        {
            Sub_08029E54(0x117);
            Sub_08091554(enemy->pos.x - 10, enemy->pos.y);
            ENEMY_PHASE(enemy)++;
        }
        break;
    case 2:
        Sub_08011728(enemy->gs, &px, &py);
        enemy->speed.x.fixed = 0x20000;
        if (py < enemy->pos.y)
            enemy->speed.y.fixed = -0x8000;
        else if (py > enemy->pos.y)
            enemy->speed.y.fixed = 0x8000;
        Sub_0801C1C8(enemy);
        if (enemy->pos.x >= enemy->prevPos.x)
            return TRUE;
        break;
    }
    return FALSE;
}

// 0x08090D68
bool32 Sub_08090D68(struct Enemy *enemy, struct BossMissileWork *work)
{
    s16 px;
    s16 py;
    struct MapOffset cam;

    Sub_08011728(enemy->gs, &px, &py);
    enemy->speed.x.fixed = -0x60000;
    if (py < enemy->pos.y)
        enemy->speed.y.fixed = -0x8000;
    else if (py > enemy->pos.y)
        enemy->speed.y.fixed = 0x8000;
    Sub_0801C1C8(enemy);
    Sub_0800E044(enemy->gs, &cam);
    if (cam.x > enemy->pos.x)
        return TRUE;
    return FALSE;
}

// 0x08090DCC
bool32 Sub_08090DCC(struct Enemy *enemy, struct BossMissileWork *work)
{
    s32 i;
    struct MapOffset cam;

    enemy->speed.x.fixed = 0x60000;
    enemy->speed.y.fixed = 0;
    Sub_0801C1C8(enemy);
    for (i = 0; i < 3; i++)
        work->sprites[i]->anim.hFlip = 1;
    Sub_0800E044(enemy->gs, &cam);
    if (cam.x + 240 < enemy->pos.x)
        return TRUE;
    return FALSE;
}

// 0x08090E18
bool32 Sub_08090E18(struct Enemy *enemy, struct BossMissileWork *work)
{
    s32 i;
    struct MapOffset cam;

    enemy->speed.x.fixed = 0xC0000;
    enemy->speed.y.fixed = 0;
    Sub_0801C1C8(enemy);
    for (i = 0; i < 3; i++)
        work->sprites[i]->anim.hFlip = 1;
    Sub_0800E044(enemy->gs, &cam);
    if (cam.x + 240 < enemy->pos.x)
        return TRUE;
    return FALSE;
}

// 0x08090E64
struct Enemy *Sub_08090E64(struct Enemy *parent, u32 mode, s16 x, s16 y, u8 smokePeriod)
{
    struct Enemy *enemy = Sub_0801B400(&gUnk_082337AC, parent->gs, 302, (u16)mode, x, y, &gUnk_083C1004);
    struct BossMissileWork *work;

    enemy->parent = parent;
    work = ENEMY_WORK(enemy, BossMissileWork);
    work->smokePeriod = smokePeriod;
    work->smokeTimer = 0;
    return enemy;
}

// 0x08090EC0
void Sub_08090EC0(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BossMissileWork *work = ENEMY_WORK(enemy, BossMissileWork);
    s32 i;

    ENEMY_PHASE(enemy) = 0;
    ENEMY_ANIM(enemy) = 0xFF;
    work->mode = spawn->param;
    for (i = 0; i < 3; i++)
    {
        Sub_08090A34(enemy, work, i);
        SpriteAnim_ApplyFrame(work->sprites[i], gUnk_083C0FD8[Sub_08090A20(work)]);
    }
    Sub_08012C08(&enemy->body, &enemy->pos, 64, 14);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 18, 14);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 18, 14);
}

// 0x08090F54
void Sub_08090F54(struct Enemy *enemy)
{
    struct BossMissileWork *work = ENEMY_WORK(enemy, BossMissileWork);

    Sub_08090ACC(enemy, work);
    if (gUnk_083C0FEC[work->mode](enemy, work))
    {
        Sub_0801B1C4(enemy);
    }
    else
    {
        u32 kind = Sub_08090A20(work);
        s32 i;

        for (i = 0; i < 3; i++)
            Sub_08091118(enemy->gs, work->sprites[i], enemy->pos.x, enemy->pos.y, kind);
    }
}

// 0x08090FC4
void Sub_08090FC4(struct Enemy *enemy)
{
    struct BossMissileWork *work = ENEMY_WORK(enemy, BossMissileWork);
    s32 i;

    for (i = 0; i < 3; i++)
        Sub_0809110C(work->sprites[i]);
}

// 0x08090FE0
void Sub_08090FE0(struct Enemy *enemy)
{
    struct BossMissileWork *work = ENEMY_WORK(enemy, BossMissileWork);
    s32 i;

    for (i = 0; i < 3; i++)
    {
        Sub_0801BF48(&work->animStates[i], work->sprites[i]);
        Sub_0809110C(work->sprites[i]);
    }
}

// 0x08091008
void Sub_08091008(struct Enemy *enemy)
{
    struct BossMissileWork *work = ENEMY_WORK(enemy, BossMissileWork);
    s32 i;

    for (i = 0; i < 3; i++)
    {
        Sub_08090A34(enemy, work, i);
        Sub_0801BF58(&work->animStates[i], work->sprites[i]);
        Sub_08090A70(enemy->gs, work->sprites[i], enemy->pos.x, enemy->pos.y);
        SpriteAnim_ApplyFrame(work->sprites[i], gUnk_083C0FD8[Sub_08090A20(work)]);
    }
}

// 0x0809107C
u32 Sub_0809107C(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct BossMissileWork *work = ENEMY_WORK(enemy, BossMissileWork);

    if (Sub_08090A0C(work))
        return 0;
    Sub_0801C128(enemy, hit, 0);
    return 1;
}
