#include "engine_b27cc.h"

// 0x080B27CC
void Sub_080B27CC(struct Enemy *enemy)
{
    gUnk_0203919C = enemy;
}

// 0x080B27D8
struct Enemy *Sub_080B27D8(void)
{
    return gUnk_0203919C;
}

// 0x080B27E4
void Sub_080B27E4(void)
{
    gUnk_0203919C = NULL;
}

// 0x080B27F0
void Sub_080B27F0(struct Enemy *enemy, struct Partner *partner)
{
    s32 i;

    for (i = 0; i < PARTNER_SPRITE_COUNT; i++)
    {
        partner->sprites[i] = Sub_080B2BF8(enemy, gUnk_0841F7A0[i].tiles, gUnk_0841F7A0[i].shapeSize);
        partner->sprites[i]->priority = gUnk_0841F7A0[i].priority;
        partner->sprites[i]->oam.bits.paletteNum = Sub_08012810(gUnk_0841F7A0[i].paletteId);
    }
}

// 0x080B2850
void Sub_080B2850(struct Enemy *enemy, struct Partner *partner, bool32 restart)
{
    s32 i;
    u8 anim = ENEMY_ANIM(enemy);

    for (i = 0; i < PARTNER_SPRITE_COUNT; i++)
        partner->sprites[i]->anim.hFlip = anim & 1;
    if (restart == TRUE)
    {
        SpriteAnim_Start(partner->sprites[0], 0, 0);
        SpriteAnim_Start(partner->sprites[1], 0, 0);
    }
    switch (ENEMY_ANIM(enemy))
    {
    case 0:
    case 1:
    default:
        SpriteAnimOffset_Update(partner->sprites[0], gUnk_084AAE1C[0], OFFSET_MODE_RAW);
        SpriteAnimOffset_Update(partner->sprites[1], gUnk_084AAE1C[1], OFFSET_MODE_RAW);
        break;
    case 2:
    case 3:
        SpriteAnimOffset_Update(partner->sprites[0], gUnk_084AAE4C[0], OFFSET_MODE_RAW);
        SpriteAnimOffset_Update(partner->sprites[1], gUnk_084AAE4C[1], OFFSET_MODE_RAW);
        break;
    case 4:
    case 5:
        SpriteAnimOffset_Update(partner->sprites[0], gUnk_084AAE9C[0], OFFSET_MODE_RAW);
        SpriteAnimOffset_Update(partner->sprites[1], gUnk_084AAE9C[1], OFFSET_MODE_RAW);
        break;
    case 6:
    case 7:
        SpriteAnimOffset_Update(partner->sprites[0], gUnk_084AAECC[0], OFFSET_MODE_RAW);
        SpriteAnimOffset_Update(partner->sprites[1], gUnk_084AAECC[1], OFFSET_MODE_RAW);
        break;
    }
}

// 0x080B2928
bool32 Sub_080B2928(struct Enemy *enemy, struct Partner *partner)
{
    partner->isReady = TRUE;
    Sub_080B2AB8(PARTNER_STAND);
    return FALSE;
}

// 0x080B2938
bool32 Sub_080B2938(struct Enemy *enemy, struct Partner *partner)
{
    enemy->speed.x.fixed = 0;
    enemy->speed.y.fixed = 0;
    return TRUE;
}

// 0x080B2944
bool32 Sub_080B2944(struct Enemy *enemy, struct Partner *partner)
{
    Sub_0801C1C8(enemy);
    return TRUE;
}

// 0x080B2950
bool32 Sub_080B2950(struct Enemy *enemy, struct Partner *partner)
{
    Sub_0801B1C4(enemy);
    return FALSE;
}

// 0x080B295C
u8 Sub_080B295C(void)
{
    return ENEMY_WORK(Sub_080B27D8(), Partner)->isReady;
}

// 0x080B296C
void Sub_080B296C(s32 speedX, s32 speedY)
{
    struct Enemy *enemy = Sub_080B27D8();

    enemy->speed.x.part.pixel = speedX;
    enemy->speed.y.part.pixel = speedY;
}

// 0x080B2988
void Sub_080B2988(s32 dx, s32 dy)
{
    struct Enemy *enemy = Sub_080B27D8();

    enemy->speed.x.part.pixel += dx;
    enemy->speed.y.part.pixel += dy;
}

// 0x080B29AC
void Sub_080B29AC(s32 speedX)
{
    Sub_080B27D8()->speed.x.part.pixel = speedX;
}

// 0x080B29C0
void Sub_080B29C0(s32 speedY)
{
    Sub_080B27D8()->speed.y.part.pixel = speedY;
}

// 0x080B29D4
struct MapOffset Sub_080B29D4(void)
{
    return Sub_080B27D8()->pos;
}

// 0x080B29E8
void Sub_080B29E8(s32 x, s32 y)
{
    struct Enemy *enemy = Sub_080B27D8();

    enemy->prevPos = enemy->pos;
    enemy->pos.x = x;
    enemy->pos.y = y;
    enemy->fixedPos.x.part.pixel = enemy->pos.x;
    enemy->fixedPos.y.part.pixel = enemy->pos.y;
    enemy->fixedPos.x.part.frac = 0;
    enemy->fixedPos.y.part.frac = 0;
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 16, 16);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 16, 16);
}

// 0x080B2A48
void Sub_080B2A48(s32 direction)
{
    Sub_080B27D8()->direction = direction;
    Sub_080B2B1C();
}

// 0x080B2A60
s8 Sub_080B2A60(void)
{
    return Sub_080B27D8()->direction;
}

// 0x080B2A74
// Turn around
void Sub_080B2A74(void)
{
    struct Enemy *enemy = Sub_080B27D8();

    switch (enemy->direction)
    {
    case 0:
        enemy->direction = 1;
        break;
    case 1:
        enemy->direction = 0;
        break;
    case 2:
        enemy->direction = 3;
        break;
    case 3:
    default:
        enemy->direction = 2;
        break;
    }
    Sub_080B2B1C();
}

// 0x080B2AB8
void Sub_080B2AB8(s32 phase)
{
    ENEMY_PHASE(Sub_080B27D8()) = phase;
    Sub_080B2B1C();
}

// 0x080B2AD0
u8 Sub_080B2AD0(void)
{
    return ENEMY_PHASE(Sub_080B27D8());
}

// 0x080B2AE0
void Sub_080B2AE0(s32 anim)
{
    struct Enemy *enemy = Sub_080B27D8();
    s32 i;

    for (i = 0; i < PARTNER_SPRITE_COUNT; i++)
        SpriteAnim_Start(ENEMY_WORK(enemy, Partner)->sprites[i], 0, 0);
    ENEMY_ANIM(enemy) = anim;
}

// 0x080B2B0C
u8 Sub_080B2B0C(void)
{
    return ENEMY_ANIM(Sub_080B27D8());
}

// 0x080B2B1C
void Sub_080B2B1C(void)
{
    struct Enemy *enemy = Sub_080B27D8();
    struct Partner *partner = ENEMY_WORK(enemy, Partner);
    u8 oldAnim = ENEMY_ANIM(enemy);
    s32 i;

    if (enemy->direction == 2)
        ENEMY_ANIM(enemy) = gUnk_0841F780[ENEMY_PHASE(enemy)].animRight;
    else
        ENEMY_ANIM(enemy) = gUnk_0841F780[ENEMY_PHASE(enemy)].animLeft;
    if (oldAnim != ENEMY_ANIM(enemy))
    {
        for (i = 0; i < PARTNER_SPRITE_COUNT; i++)
            SpriteAnim_Start(partner->sprites[i], 0, 0);
    }
}

// 0x080B2B88
struct Enemy *Sub_080B2B88(void)
{
    return Sub_080B27D8();
}

// 0x080B2B94
struct SpriteObj *Sub_080B2B94(s32 index)
{
    return ENEMY_WORK(Sub_080B27D8(), Partner)->sprites[index];
}

// 0x080B2BAC
struct SpriteOam *Sub_080B2BAC(s32 index)
{
    return &ENEMY_WORK(Sub_080B27D8(), Partner)->sprites[index]->oam.bits;
}

// 0x080B2BC4
void Sub_080B2BC4(u32 priority)
{
    struct Enemy *enemy = Sub_080B27D8();
    s32 i;

    for (i = 0; i < PARTNER_SPRITE_COUNT; i++)
        ENEMY_WORK(enemy, Partner)->sprites[i]->oam.bits.priority = priority;
}

// 0x080B2BF8
struct SpriteObj *Sub_080B2BF8(struct Enemy *enemy, const struct SpriteFrameTiles *tiles, u32 shapeSize)
{
    s32 tileCount = 0;
    struct SpriteTemplate template = {2, 1, 5};
    struct SpriteObj *sprite;
    u32 i;

    template.shapeSize = shapeSize;
    template.paletteNum = Sub_0801C0E4(enemy);
    sprite = Sprite_CreateRetry(&template, enemy->pos.x, enemy->pos.y, 0x96);
    sprite->useCamera = TRUE;
    for (i = 0; i < PARTNER_SHAPE_COUNT; i++)
    {
        if (shapeSize == gUnk_0841F7C8[i].shapeSize)
        {
            tileCount = gUnk_0841F7C8[i].tileCount;
            break;
        }
    }
    Sprite_AllocTiles((struct Sprite *)sprite, tiles, tileCount, PARTNER_TILE_COUNT, 0x264);
    return sprite;
}

// 0x080B2C98
void Sub_080B2C98(struct Enemy *enemy)
{
    struct Partner *partner = ENEMY_WORK(enemy, Partner);
    s32 i;

    Sub_080B27CC(enemy);
    ENEMY_TIMER(enemy) = 0;
    ENEMY_PHASE(enemy) = PARTNER_WAIT;
    ENEMY_ANIM(enemy) = 0;
    enemy->direction = 2;
    Sub_0801AED0(enemy, 16);
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 16, 16);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 16, 16);
    partner->isReady = FALSE;
    Sub_080B27F0(enemy, partner);
    for (i = 0; i < PARTNER_SPRITE_COUNT; i++)
        SpriteAnim_Start(ENEMY_WORK(enemy, Partner)->sprites[i], 0, 0);
    Sub_080B2850(enemy, partner, TRUE);
}

// 0x080B2D24
void Sub_080B2D24(struct Enemy *enemy)
{
    struct Partner *partner = ENEMY_WORK(enemy, Partner);
    s32 i;

    if (gUnk_0841F780[ENEMY_PHASE(enemy)].update(enemy, partner))
    {
        for (i = 0; i < PARTNER_SPRITE_COUNT; i++)
            Sub_0801AEF0(enemy, ENEMY_WORK(enemy, Partner)->sprites[i]);
        Sub_080B2850(enemy, partner, FALSE);
    }
}

// 0x080B2D6C
void Sub_080B2D6C(struct Enemy *enemy)
{
    s32 i;

    for (i = 0; i < PARTNER_SPRITE_COUNT; i++)
        Sub_0801B064(ENEMY_WORK(enemy, Partner)->sprites[i]);
    Sub_08012884(PARTNER_PALETTE_A);
    Sub_08012884(PARTNER_PALETTE_B);
    Sub_080B27E4();
}

// 0x080B2D98
void Sub_080B2D98(struct Enemy *enemy)
{
    struct Partner *partner = ENEMY_WORK(enemy, Partner);
    s32 i;

    for (i = 0; i < PARTNER_SPRITE_COUNT; i++)
    {
        partner->priorities[i] = partner->sprites[i]->oam.bits.priority;
        Sub_0801BF48(&partner->saved[i], partner->sprites[i]);
        Sub_0801B064(partner->sprites[i]);
    }
}

// 0x080B2DD8
void Sub_080B2DD8(struct Enemy *enemy)
{
    struct Partner *partner = ENEMY_WORK(enemy, Partner);
    s32 i;

    Sub_080B27F0(enemy, partner);
    for (i = 0; i < PARTNER_SPRITE_COUNT; i++)
    {
        partner->sprites[i]->oam.bits.priority = partner->priorities[i];
        Sub_0801BF58(&partner->saved[i], partner->sprites[i]);
        Sub_0801AEF0(enemy, partner->sprites[i]);
    }
    Sub_080B2850(enemy, partner, TRUE);
}
