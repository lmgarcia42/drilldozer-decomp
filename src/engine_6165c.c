#include "engine_6165c.h"

extern void Sub_08011BA8(struct GameState *gs, s32 *out);
extern u32 Sub_08012510(struct GameState *gs, u32 type, u32 *pos, const struct MapRect *rect);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_0802FF64(struct GameState *gs, s32 state);

// 0x0806165C
void Sub_0806165C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct ParticleWork1 *work = ENEMY_WORK(enemy, ParticleWork1);
    s32 vx;
    s32 vy;

    enemy->direction = spawn->param;
    Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
    enemy->hitRect = enemy->body;
    enemy->drillRect = enemy->body;
    vx = Mod(Random(), 0x200) + 0x200;
    vy = Mod(Random(), 0x180);
    if (vy > 0xC0)
        vy = 0xC0 - vy;
    if (enemy->direction == 3)
    {
        vx = -vx;
    }
    else if ((u8)enemy->direction <= 1)
    {
        s32 tmp = vx;
        vx = vy;
        vy = tmp;
        if (enemy->direction == 1)
            vy = -vy;
    }
    enemy->speed.x.fixed = vx << 8;
    enemy->speed.y.fixed = vy << 8;
    work->sprite = Sub_08061790(enemy);
}

// 0x080616EC
void Sub_080616EC(struct Enemy *enemy)
{
    struct ParticleWork1 *work = ENEMY_WORK(enemy, ParticleWork1);

    if (work->sprite->anim.event == ANIM_EVENT_END)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
    enemy->fixedPos.y.fixed += enemy->speed.y.fixed;
    enemy->pos.x = enemy->fixedPos.x.part.pixel;
    enemy->pos.y = enemy->fixedPos.y.part.pixel;
    SpriteAnim_Update(work->sprite, gUnk_08327640);
    Sub_0801AEF0(enemy, work->sprite);
}

// 0x0806173C
void Sub_0806173C(struct Enemy *enemy)
{
    CLEAR_SPRITE(ENEMY_WORK(enemy, ParticleWork1)->sprite);
}

// 0x08061748
void Sub_08061748(struct Enemy *enemy)
{
    struct ParticleWork1 *work = ENEMY_WORK(enemy, ParticleWork1);

    Sub_0801BF48(&work->savedAnim, work->sprite);
    CLEAR_SPRITE(work->sprite);
}

// 0x08061760
void Sub_08061760(struct Enemy *enemy)
{
    struct ParticleWork1 *work = ENEMY_WORK(enemy, ParticleWork1);

    work->sprite = Sub_08061790(enemy);
    Sub_0801BF58(&work->savedAnim, work->sprite);
    SpriteAnim_ApplyFrame(work->sprite, gUnk_08327640);
    Sub_0801AEF0(enemy, work->sprite);
}

// 0x08061790
struct SpriteObj *Sub_08061790(struct Enemy *enemy)
{
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_08327658, enemy->pos.x, enemy->pos.y, 0x32);

    sprite->useCamera = TRUE;
    SET_TILE(sprite, 0xE8);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

// 0x080617C8
void Sub_080617C8(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct ParticleWork1 *work = ENEMY_WORK(enemy, ParticleWork1);

    Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
    enemy->hitRect = enemy->body;
    enemy->drillRect = enemy->body;
    enemy->speed.x.fixed = gUnk_0832765C[(u8)spawn->param].x << 8;
    enemy->speed.y.fixed = gUnk_0832765C[(u8)spawn->param].y << 8;
    work->sprite = Sub_08061790(enemy);
}

// 0x08061814
void Sub_08061814(struct Enemy *enemy)
{
    struct ParticleWork1 *work = ENEMY_WORK(enemy, ParticleWork1);

    if (work->sprite->anim.event == ANIM_EVENT_END)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
    enemy->fixedPos.y.fixed += enemy->speed.y.fixed;
    enemy->pos.x = enemy->fixedPos.x.part.pixel;
    enemy->pos.y = enemy->fixedPos.y.part.pixel;
    SpriteAnim_Update(work->sprite, gUnk_08327668);
    Sub_0801AEF0(enemy, work->sprite);
}

// 0x08061864
void Sub_08061864(struct Enemy *enemy)
{
    CLEAR_SPRITE(ENEMY_WORK(enemy, ParticleWork1)->sprite);
}

// 0x08061870
void Sub_08061870(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct DebrisWork61870 *work = ENEMY_WORK(enemy, DebrisWork61870);

    enemy->direction = spawn->param;
    Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
    enemy->hitRect = enemy->body;
    enemy->drillRect = enemy->body;
    work->sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_0832767C, enemy->pos.x, enemy->pos.y, 0x96);
    work->sprite->useCamera = TRUE;
    work->sprite->hidden = TRUE;
    SET_TILE(work->sprite, spawn->param);
    SpriteAnim_Start(work->sprite, 0, 0);
    work->sprite->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 0x1A);
    work->sprite->oam.bits.affineMode = 1;
    SpriteAffine_Start(work->sprite->oam.bits.matrixNum, 0, 0);
}

// 0x08061914
void Sub_08061914(struct Enemy *enemy)
{
    struct DebrisWork61870 *work = ENEMY_WORK(enemy, DebrisWork61870);

    if (ENEMY_TIMER(enemy) != 0)
    {
        ENEMY_TIMER(enemy)--;
        work->sprite->hidden = TRUE;
        return;
    }
    switch (ENEMY_PHASE(enemy))
    {
    case 0:
        if (ENEMY_WAIT(enemy) > 9)
            ENEMY_WAIT(enemy) = 0;
        enemy->speed.x.fixed = -(gUnk_08327690[ENEMY_WAIT(enemy)][0] << 8);
        enemy->speed.y.fixed = -(gUnk_08327690[ENEMY_WAIT(enemy)][1] << 8);
        ENEMY_PHASE(enemy)++;
        break;
    case 1:
        work->accum.x.fixed += enemy->speed.x.fixed;
        work->accum.y.fixed += enemy->speed.y.fixed;
        enemy->pos.x += work->accum.x.part.pixel;
        enemy->pos.y += work->accum.y.part.pixel;
        work->accum.x.part.pixel = 0;
        work->accum.y.part.pixel = 0;
        enemy->speed.y.fixed += 0x9000;
        break;
    }
    SpriteAffine_Update(work->sprite->oam.bits.matrixNum, gUnk_08327680);
    Sub_0801AEF0(enemy, work->sprite);
    Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
    ENEMY_COUNT2(enemy)++;
    if (Sub_0801B5E0(enemy) != TRUE)
        Sub_0801B1C4(enemy);
}

// 0x08061A00
void Sub_08061A00(struct Enemy *enemy)
{
    struct DebrisWork61870 *work = ENEMY_WORK(enemy, DebrisWork61870);

    SpriteMatrix_Free(work->sprite->oam.bits.matrixNum);
    CLEAR_SPRITE(work->sprite);
}

// 0x08061A20
void Sub_08061A20(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct OrbitPairWork *work = ENEMY_WORK(enemy, OrbitPairWork);
    s32 i;

    Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
    enemy->hitRect = enemy->body;
    enemy->drillRect = enemy->body;
    for (i = 0; i < 2; i++)
        work->sprites[i] = Sub_08061790(enemy);
    work->angle = (u8)spawn->param * 0x2AAA;
    Sub_08061B5C(enemy, work);
}

// 0x08061A7C
void Sub_08061A7C(struct Enemy *enemy)
{
    struct OrbitPairWork *work = ENEMY_WORK(enemy, OrbitPairWork);
    s32 i;

    if (work->sprites[0]->anim.event == ANIM_EVENT_END)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    work->radius += 0x180;
    Sub_08061B5C(enemy, work);
    for (i = 0; i < 2; i++)
        SpriteAnim_Update(work->sprites[i], gUnk_08327640);
}

// 0x08061AC4
void Sub_08061AC4(struct Enemy *enemy)
{
    struct OrbitPairWork *work = ENEMY_WORK(enemy, OrbitPairWork);
    s32 i;

    for (i = 0; i < 2; i++)
        CLEAR_SPRITE(work->sprites[i]);
}

// 0x08061AE0
void Sub_08061AE0(struct Enemy *enemy)
{
    struct OrbitPairWork *work = ENEMY_WORK(enemy, OrbitPairWork);
    s32 i;

    for (i = 0; i < 2; i++)
    {
        Sub_0801BF48(&work->savedAnims[i], work->sprites[i]);
        CLEAR_SPRITE(work->sprites[i]);
    }
}

// 0x08061B08
void Sub_08061B08(struct Enemy *enemy)
{
    struct OrbitPairWork *work = ENEMY_WORK(enemy, OrbitPairWork);
    s32 i;

    for (i = 0; i < 2; i++)
    {
        work->sprites[i] = Sub_08061790(enemy);
        Sub_0801BF58(&work->savedAnims[i], work->sprites[i]);
        SpriteAnim_ApplyFrame(work->sprites[i], gUnk_08327640);
        Sub_08061B5C(enemy, work);
    }
}

// 0x08061B5C
void Sub_08061B5C(struct Enemy *enemy, struct OrbitPairWork *work)
{
    s32 i;

    for (i = 0; i < 2; i++)
    {
        s16 dx = Sin((u16)((work->angle >> 8) + i * 128), work->radius >> 8);
        s16 dy = Cos((u16)((work->angle >> 8) + i * 128), work->radius >> 8);

        work->sprites[i]->x = enemy->spawnPos.x + dx;
        work->sprites[i]->y = enemy->spawnPos.y + dy;
    }
}

// 0x08061BCC
void Sub_08061BCC(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct PieceWork61BCC *work = ENEMY_WORK(enemy, PieceWork61BCC);

    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    enemy->hitRect = enemy->body;
    enemy->drillRect = enemy->body;
    enemy->direction = spawn->param;
    if (enemy->direction == 2)
        enemy->speed.x.fixed += 0x68000;
    else
        enemy->speed.x.fixed -= 0x68000;
    enemy->speed.y.fixed = -0x90000;
    Sub_08061D3C(enemy, work);
}

// 0x08061C2C
void Sub_08061C2C(struct Enemy *enemy)
{
    struct PieceWork61BCC *work = ENEMY_WORK(enemy, PieceWork61BCC);

    enemy->speed.y.fixed += 0x8000;
    enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
    enemy->fixedPos.y.fixed += enemy->speed.y.fixed;
    enemy->pos.x = enemy->fixedPos.x.part.pixel;
    enemy->pos.y = enemy->fixedPos.y.part.pixel;
    SpriteAffine_Update(work->sprite->oam.bits.matrixNum, gUnk_083276C8);
    Sub_0801AEF0(enemy, work->sprite);
    if (++ENEMY_TIMER(enemy) == 4 && ENEMY_COUNT2(enemy) == 0)
    {
        ENEMY_COUNT2(enemy)++;
        Sub_08029E54(0xE6);
    }
    if (Sub_0801B5E0(enemy) != TRUE)
    {
        work->sprite->hidden = TRUE;
        if (ENEMY_COUNT2(enemy) != 0)
            Sub_0801B1C4(enemy);
    }
}

// 0x08061CC4
void Sub_08061CC4(struct Enemy *enemy)
{
    Sub_08061DAC(enemy, ENEMY_WORK(enemy, PieceWork61BCC));
}

// 0x08061CD4
void Sub_08061CD4(struct Enemy *enemy)
{
    struct PieceWork61BCC *work = ENEMY_WORK(enemy, PieceWork61BCC);

    Sub_0801BF48(&work->savedAnim, work->sprite);
    Sub_0801BF68(&work->savedAffine, work->sprite->oam.bits.matrixNum);
    Sub_08061DAC(enemy, work);
}

// 0x08061D04
void Sub_08061D04(struct Enemy *enemy)
{
    struct PieceWork61BCC *work = ENEMY_WORK(enemy, PieceWork61BCC);

    Sub_08061D3C(enemy, work);
    Sub_0801BF58(&work->savedAnim, work->sprite);
    Sub_0801BF7C(&work->savedAffine, work->sprite->oam.bits.matrixNum);
    Sub_0801AEF0(enemy, work->sprite);
}

// 0x08061D3C
void Sub_08061D3C(struct Enemy *enemy, struct PieceWork61BCC *work)
{
    work->sprite = Sub_0801B3A8(enemy, 2, 0x1F);
    SpriteAnim_Start(work->sprite, 0, 0);
    SpriteAnim_Update(work->sprite, gUnk_083276C0);
    work->sprite->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 0x1A);
    work->sprite->oam.bits.affineMode = 1;
    SpriteAffine_Start(work->sprite->oam.bits.matrixNum, 0, 0);
}

// 0x08061DAC
void Sub_08061DAC(struct Enemy *enemy, struct PieceWork61BCC *work)
{
    SpriteMatrix_Free(work->sprite->oam.bits.matrixNum);
    Sub_0801B064(work->sprite);
}

// 0x08061DCC
void Sub_08061DCC(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BounceDebrisWork *work = ENEMY_WORK(enemy, BounceDebrisWork);

    ENEMY_STEP(enemy) = spawn->param;
    Sub_08012C08(&enemy->body, &enemy->pos, 7, 7);
    enemy->hitRect = enemy->body;
    enemy->drillRect = enemy->body;
    work->sprite = Sub_08061EE4(enemy);
    Sub_0801CD90(enemy, &gUnk_083276D8[ENEMY_STEP(enemy)], &work->bounces, 0);
    Sub_0801AEF0(enemy, work->sprite);
}

// 0x08061E28
void Sub_08061E28(struct Enemy *enemy)
{
    struct BounceDebrisWork *work = ENEMY_WORK(enemy, BounceDebrisWork);
    s32 savedSpeedX;

    if (ENEMY_PHASE(enemy) == 0)
    {
        savedSpeedX = enemy->speed.x.fixed;
        if (Sub_0801CCF0(enemy, &gUnk_083276D8[ENEMY_STEP(enemy)], &work->bounces, 6) == TRUE)
        {
            ENEMY_PHASE(enemy)++;
            enemy->speed.x.fixed = savedSpeedX;
            Sub_0801CECC(enemy);
        }
    }
    work->sprite->x = enemy->pos.x;
    work->sprite->y = enemy->pos.y;
    if (++ENEMY_TIMER(enemy) > 40)
        work->sprite->hidden ^= 1;
    if (ENEMY_TIMER(enemy) == 55)
        Sub_0801B1C4(enemy);
}

// 0x08061EA8
void Sub_08061EA8(struct Enemy *enemy)
{
    Sub_0801B064(ENEMY_WORK(enemy, BounceDebrisWork)->sprite);
}

// 0x08061EB4
void Sub_08061EB4(struct Enemy *enemy)
{
    struct BounceDebrisWork *work = ENEMY_WORK(enemy, BounceDebrisWork);

    work->savedHidden = work->sprite->hidden;
    Sub_0801B064(work->sprite);
}

// 0x08061ECC
void Sub_08061ECC(struct Enemy *enemy)
{
    struct BounceDebrisWork *work = ENEMY_WORK(enemy, BounceDebrisWork);

    work->sprite = Sub_08061EE4(enemy);
    work->sprite->hidden = work->savedHidden;
}

// 0x08061EE4
struct SpriteObj *Sub_08061EE4(struct Enemy *enemy)
{
    struct SpriteObj *sprite = Sub_0801B3A8(enemy, 1, 0x21);

    sprite->priority++;
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnim_Update(sprite, gUnk_08235ED0);
    return sprite;
}

// 0x08061F14
void Sub_08061F14(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct ParticleWork1 *work = ENEMY_WORK(enemy, ParticleWork1);

    ENEMY_TIMER(enemy) = spawn->param;
    ENEMY_PHASE(enemy) = spawn->param >> 8;
    Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
    enemy->hitRect = enemy->body;
    enemy->drillRect = enemy->body;
    work->sprite = Sub_0806205C(enemy);
    Sub_0801AEF0(enemy, work->sprite);
    work->sprite->hidden = TRUE;
}

// 0x08061F5C
void Sub_08061F5C(struct Enemy *enemy)
{
    struct ParticleWork1 *work = ENEMY_WORK(enemy, ParticleWork1);

    if (ENEMY_TIMER(enemy) != 0)
    {
        ENEMY_TIMER(enemy)--;
        return;
    }
    work->sprite->hidden = FALSE;
    work->sprite->oam.bits.affineMode ^= 2;
    if (work->sprite->anim.event == ANIM_EVENT_END)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    if (enemy->param & 1)
        enemy->pos.x = enemy->spawnPos.x + Sin(ENEMY_WAIT(enemy), 4);
    else
        enemy->pos.x = enemy->spawnPos.x - Sin(ENEMY_WAIT(enemy), 4);
    ENEMY_WAIT(enemy) += 10;
    if (ENEMY_PHASE(enemy) == 0)
        enemy->fixedPos.y.fixed -= 0xC000;
    enemy->pos.y = enemy->fixedPos.y.part.pixel;
    Sub_0801AEF0(enemy, work->sprite);
    SpriteAnim_Update(work->sprite, gUnk_08327748);
}

// 0x08062010
void Sub_08062010(struct Enemy *enemy)
{
    CLEAR_SPRITE(ENEMY_WORK(enemy, ParticleWork1)->sprite);
}

// 0x0806201C
void Sub_0806201C(struct Enemy *enemy)
{
    struct ParticleWork1 *work = ENEMY_WORK(enemy, ParticleWork1);

    Sub_0801BF48(&work->savedAnim, work->sprite);
    CLEAR_SPRITE(work->sprite);
}

// 0x08062034
void Sub_08062034(struct Enemy *enemy)
{
    struct ParticleWork1 *work = ENEMY_WORK(enemy, ParticleWork1);

    work->sprite = Sub_0806205C(enemy);
    Sub_0801BF58(&work->savedAnim, work->sprite);
    SpriteAnim_ApplyFrame(work->sprite, gUnk_08327748);
}

// 0x0806205C
struct SpriteObj *Sub_0806205C(struct Enemy *enemy)
{
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_08327764, enemy->pos.x, enemy->pos.y, 0x96);

    sprite->useCamera = TRUE;
    SET_TILE(sprite, 0xCC);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

// 0x08062094
bool32 Sub_08062094(struct GameState *gs)
{
    const struct AreaEvent *ev;

    if (!gUnk_02036038)
        return FALSE;
    if (!Sub_08062160(gs))
        return FALSE;
    if (GameState_GetUnk11(gs) == 0)
    {
        if (gUnk_02036034 == 0xFF)
            Sub_08011BA8(gs, &gUnk_02036034);
        if (gUnk_02036034 == 0)
            return FALSE;
    }
    gUnk_02036034 = 0xFF;
    GameState_ClearLockFlags(gs, 1);
    ev = gUnk_0203602C;
    if (ev->unk0 != 0xFFFF)
        Sub_0800B6CC(gs, ev->unk0, 0);
    else
        GameFlag_Set(gs, ev->flag);
    if (ev->resetPlayer == 1)
    {
        if (GameState_GetUnk11(gs) == 0)
            Sub_0802FF64(gs, 0);
        Sub_08017780(gs);
        Sub_08017C24(gs, 3);
        Sub_08017C24(gs, 0);
    }
    gUnk_0203602C = NULL;
    ev->func(gs, ev, &gUnk_02036030);
    return TRUE;
}

// 0x08062160
bool32 Sub_08062160(struct GameState *gs)
{
    struct EnemySpawn spawn;
    s16 px;
    s16 py;
    struct MapRect rect;
    u32 searchPos;
    u32 idx;
    const struct AreaEvent *ev;
    bool32 skip;

    if (gUnk_0203602C != NULL)
        return TRUE;
    searchPos = 0;
    Sub_0801174C(gs, &px, &py);
    rect.top = py - 0x50;
    rect.bottom = py + 0x50;
    rect.left = px - 0x10;
    rect.right = px + 0x10;
    idx = Sub_08012510(gs, 0x90, &searchPos, &rect);
    if (idx != 0xFF)
    {
        Sub_08012710(gs, idx, &spawn);
        ev = &gUnk_08327A88[GameState_GetMapArea(gs)][spawn.param];
        if (ev->unk0 != 0xFFFF)
            skip = Sub_0800B6CC(gs, ev->unk0, 2);
        else
            skip = GameFlag_Get(gs, ev->flag);
        if (!skip)
        {
            if (ev->check != NULL && ev->check(gs) == TRUE)
                skip = TRUE;
            if (!skip)
            {
                Sub_08012BAC(&gUnk_02036030, spawn.x, spawn.y);
                gUnk_0203602C = ev;
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x08062264
void Sub_08062264(void)
{
    gUnk_0203602C = NULL;
    gUnk_02036034 = 0xFF;
    gUnk_02036038 = TRUE;
}

// 0x08062284
void Sub_08062284(struct GameState *gs, u16 index)
{
    s32 area = GameState_GetMapArea(gs);

    gUnk_0203602C = &gUnk_08327A88[area][index];
}

// 0x080622AC
void Sub_080622AC(u8 enabled)
{
    gUnk_02036038 = enabled;
}

// 0x080622B8
bool32 Sub_080622B8(struct GameState *gs)
{
    if (Sub_0800B490(gs, GameState_GetMapType(gs)) == TRUE)
        return TRUE;
    return FALSE;
}

// 0x080622D8
bool32 Sub_080622D8(struct GameState *gs)
{
    if (Sub_0800B468(gs) > 0)
        return TRUE;
    return FALSE;
}
