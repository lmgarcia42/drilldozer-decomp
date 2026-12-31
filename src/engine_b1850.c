#include "engine_b1850.h"

#define CREATE_SPRITE(tpl, x, y, priority) \
    ((struct SpriteObj *)Sprite_CreateWithAnim(tpl, x, y, priority))

// ---------------------------------------------------------------- Burst

// 0x080B1850
void Sub_080B1850(s16 x, s16 y, s32 kind)
{
    switch (kind)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        Sub_0807E46C(Sub_080B18A4(), x, y, kind, 0);
        break;
    case BURST_KIND_PUFF:
        Sub_0807E46C(Sub_080B18AC(), x, y, BURST_KIND_PUFF, 0);
        break;
    }
}

// 0x080B18A4
const struct EntityTemplate *Sub_080B18A4(void)
{
    return &gUnk_0841EB3C;
}

// 0x080B18AC
const struct EntityTemplate *Sub_080B18AC(void)
{
    return &gUnk_0841EB64;
}

// 0x080B18B4
bool32 Sub_080B18B4(struct Entity *entity, struct BurstFx *fx)
{
    s32 i;
    struct SpriteObj *sprite;

    fx->gs = Sub_0807E630(entity);
    fx->kind = entity->paletteNum;
    fx->created = 0;
    fx->count = gUnk_0841E99C[fx->kind].count;
    for (i = 0; i < fx->count; i++)
    {
        fx->parts[i].sprite = CREATE_SPRITE(&gUnk_0841EB94,
            entity->x + gUnk_0841E99C[fx->kind].parts[i].x,
            entity->y + gUnk_0841E99C[fx->kind].parts[i].y, FX_SPRITE_PRIORITY);
        if (fx->parts[i].sprite == NULL)
        {
            fx->parts[i].isActive = FALSE;
        }
        else
        {
            fx->parts[i].sprite->useCamera = TRUE;
            fx->parts[i].sprite->hidden = TRUE;
            SET_TILE(fx->parts[i].sprite, FX_TILE_NUM);
            fx->created++;
            fx->parts[i].isActive = TRUE;
            fx->parts[i].delay = gUnk_0841E99C[fx->kind].parts[i].delay;
            if (gUnk_0841E99C[fx->kind].randomDelay == TRUE)
                fx->parts[i].delay += Mod(Random(), 2);
            sprite = fx->parts[i].sprite;
            sprite->useCamera = TRUE;
            sprite->hidden = TRUE;
            SpriteAnim_Start(sprite, 0, 0);
            SpriteAnim_ApplyFrame(sprite, gUnk_0841EBE4[0]);
        }
    }
    if (fx->created == 0)
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
    return TRUE;
}

// 0x080B19E0
void Sub_080B19E0(struct Entity *entity, void *data)
{
    s32 ended = 0;
    struct BurstFx *fx = data;
    s32 i;

    if (Sub_0807E618(entity) == ENTITY_STATE_FINISHED)
    {
        Sub_0807E4B4(entity);
        return;
    }
    for (i = 0; i < fx->count; i++)
    {
        if (fx->parts[i].isActive && fx->parts[i].sprite->anim.event == ANIM_EVENT_END)
            ended++;
    }
    if (ended >= fx->created)
    {
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
        return;
    }
    for (i = 0; i < fx->count; i++)
    {
        if (!fx->parts[i].isActive)
            continue;
        if (fx->parts[i].sprite->anim.event == ANIM_EVENT_END)
        {
            fx->parts[i].sprite->hidden = TRUE;
            continue;
        }
        if (gUnk_0841E99C[fx->kind].blink == TRUE)
        {
            if (fx->parts[i].blinkTimer != 0)
            {
                fx->parts[i].blinkTimer++;
                continue;
            }
            fx->parts[i].blinkTimer = 0;
        }
        if (fx->parts[i].timer >= fx->parts[i].delay)
            SpriteAnim_Update(fx->parts[i].sprite, gUnk_0841EBE4[0]);
        else
            fx->parts[i].timer++;
        if (Sub_08048AE8(fx->gs, fx->parts[i].sprite, 8, 8))
        {
            if (gUnk_0841E99C[fx->kind].blink == TRUE)
                fx->parts[i].sprite->hidden ^= 1;
            else
                fx->parts[i].sprite->hidden = FALSE;
        }
        else
        {
            fx->parts[i].sprite->hidden = TRUE;
        }
        if (fx->parts[i].timer % gUnk_0841E99C[fx->kind].moveInterval == 0
         && fx->parts[i].timer >= fx->parts[i].delay)
        {
            fx->parts[i].sprite->x += gUnk_0841E99C[fx->kind].parts[i].speedX;
            fx->parts[i].sprite->y += gUnk_0841E99C[fx->kind].parts[i].speedY;
        }
    }
}

// 0x080B1B80
void Sub_080B1B80(struct Entity *entity, struct BurstFx *fx)
{
    s32 i;

    for (i = 0; i < fx->created; i++)
    {
        if (fx->parts[i].isActive)
        {
            fx->parts[i].x = fx->parts[i].sprite->x;
            fx->parts[i].y = fx->parts[i].sprite->y;
            SpriteAnim_SaveState(fx->parts[i].sprite, &fx->parts[i].anim);
            Sub_0807E98C(fx->parts[i].sprite);
        }
    }
}

// 0x080B1BE4
void Sub_080B1BE4(struct Entity *entity, struct BurstFx *fx)
{
    s32 i;
    struct SpriteObj *sprite;

    for (i = 0; i < fx->count; i++)
    {
        if (fx->parts[i].isActive)
        {
            sprite = CREATE_SPRITE(&gUnk_0841EB94,
                entity->x + gUnk_0841E99C[fx->kind].parts[i].x,
                entity->y + gUnk_0841E99C[fx->kind].parts[i].y, FX_SPRITE_PRIORITY);
            fx->parts[i].sprite = sprite;
            if (sprite == NULL)
            {
                Sub_0807E5AC(entity);
                break;
            }
            fx->parts[i].sprite->useCamera = TRUE;
            fx->parts[i].sprite->hidden = TRUE;
            SET_TILE(fx->parts[i].sprite, FX_TILE_NUM);
            sprite->useCamera = TRUE;
            sprite->hidden = TRUE;
            SpriteAnim_RestoreState(sprite, &fx->parts[i].anim);
            SpriteAnim_ApplyFrame(sprite, gUnk_0841EBE4[0]);
            Sub_0807EA14(entity, sprite);
        }
    }
}

// 0x080B1CCC
void Sub_080B1CCC(struct Entity *entity, struct BurstFx *fx)
{
    s32 i;

    for (i = 0; i < fx->count; i++)
    {
        if (fx->parts[i].isActive && fx->parts[i].sprite != NULL)
            Sub_0807E98C(fx->parts[i].sprite);
    }
}

// ---------------------------------------------------------------- Puff

// 0x080B1D04
// BUG: the check is inverted, the effect ends at once when it got its sprite
bool32 Sub_080B1D04(struct Entity *entity, struct BurstPart *puff)
{
    puff->sprite = CREATE_SPRITE(&gUnk_0841EB94, entity->x, entity->y, FX_SPRITE_PRIORITY);
    if (puff->sprite != NULL)
    {
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
        return FALSE;
    }
    puff->sprite->useCamera = TRUE;
    puff->sprite->hidden = TRUE;
    SET_TILE(puff->sprite, FX_TILE_NUM);
    SpriteAnim_Start(puff->sprite, 0, 0);
    SpriteAnim_ApplyFrame(puff->sprite, gUnk_0841EBE4[0]);
    return TRUE;
}

// 0x080B1D60
void Sub_080B1D60(struct Entity *entity, void *data)
{
    struct BurstPart *puff = data;

    if (Sub_0807E618(entity) == ENTITY_STATE_FINISHED)
    {
        Sub_0807E4B4(entity);
        return;
    }
    if (puff->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
    SpriteAnim_Update(puff->sprite, gUnk_0841EBE4[0]);
}

// 0x080B1D9C
void Sub_080B1D9C(struct Entity *entity, struct BurstPart *puff)
{
    puff->x = puff->sprite->x;
    puff->y = puff->sprite->y;
    SpriteAnim_SaveState(puff->sprite, &puff->anim);
    Sub_0807E98C(puff->sprite);
}

// 0x080B1DC0
// BUG: inverted check, as above
void Sub_080B1DC0(struct Entity *entity, struct BurstPart *puff)
{
    puff->sprite = CREATE_SPRITE(&gUnk_0841EB94, entity->x, entity->y, FX_SPRITE_PRIORITY);
    if (puff->sprite != NULL)
    {
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
        return;
    }
    puff->sprite->useCamera = TRUE;
    puff->sprite->hidden = TRUE;
    SET_TILE(puff->sprite, FX_TILE_NUM);
    puff->sprite->x = puff->x;
    puff->sprite->y = puff->y;
    SpriteAnim_RestoreState(puff->sprite, &puff->anim);
    SpriteAnim_ApplyFrame(puff->sprite, gUnk_0841EBE4[0]);
}

// 0x080B1E28
void Sub_080B1E28(struct Entity *entity, struct BurstPart *puff)
{
    if (puff->sprite != NULL)
    {
        Sub_0807E98C(puff->sprite);
        puff->sprite = NULL;
    }
}

// ---------------------------------------------------------------- Debris

// 0x080B1E40
void Sub_080B1E40(s16 x, s16 y, u32 kind)
{
    Sub_0807E46C(Sub_080B1E74(), x, y, kind, 0);
}

// 0x080B1E74
const struct EntityTemplate *Sub_080B1E74(void)
{
    return &gUnk_0841F1E8;
}

// 0x080B1E7C
bool32 Sub_080B1E7C(struct Entity *entity, struct DebrisFx *fx)
{
    s32 i;
    s32 tile;
    struct SpriteObj *sprite;

    fx->gs = Sub_0807E630(entity);
    switch (entity->paletteNum)
    {
    case 0:
    default:
        fx->count = 1;
        break;
    case 1:
        fx->count = 2;
        break;
    }
    fx->kind = entity->paletteNum;
    fx->created = 0;
    fx->paletteNum = Sub_08012810(DEBRIS_PALETTE);
    for (i = 0; i < fx->count; i++)
    {
        tile = Sub_08049680(gUnk_0841EBE8, DEBRIS_TILES_SIZE, DEBRIS_TILES_SIZE);
        fx->parts[i].sprite = CREATE_SPRITE(&gUnk_0841F218,
            entity->x + gUnk_0841F21C[fx->kind][i].x,
            entity->y + gUnk_0841F21C[fx->kind][i].y - Random() % 16, DEBRIS_SPRITE_PRIORITY);
        fx->parts[i].sprite->useCamera = TRUE;
        SET_TILE(fx->parts[i].sprite, tile);
        if (fx->parts[i].sprite == NULL)
        {
            fx->parts[i].isActive = FALSE;
        }
        else
        {
            fx->created++;
            fx->parts[i].isActive = TRUE;
            sprite = fx->parts[i].sprite;
            sprite->oam.bits.paletteNum = fx->paletteNum;
            sprite->priority = DEBRIS_SPRITE_PRIORITY;
            sprite->useCamera = TRUE;
            sprite->hidden = TRUE;
            SpriteAnim_Start(sprite, 0, 0);
            SpriteAnim_ApplyFrame(sprite, gUnk_0841F278[0]);
        }
    }
    if (fx->created == 0)
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
    return TRUE;
}

// 0x080B1FC8
void Sub_080B1FC8(struct Entity *entity, void *data)
{
    s32 ended = 0;
    struct DebrisFx *fx = data;
    s32 i;

    if (Sub_0807E618(entity) == ENTITY_STATE_FINISHED)
    {
        Sub_0807E4B4(entity);
        return;
    }
    for (i = 0; i < fx->count; i++)
    {
        if (fx->parts[i].isActive && fx->parts[i].sprite->anim.event == ANIM_EVENT_END)
            ended++;
    }
    if (ended >= fx->created)
    {
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
        return;
    }
    for (i = 0; i < fx->count; i++)
    {
        if (fx->parts[i].isActive && fx->parts[i].sprite->anim.event != ANIM_EVENT_END)
        {
            fx->parts[i].sprite->y += 2;
            SpriteAnim_Update(fx->parts[i].sprite, gUnk_0841F278[0]);
            if (Sub_08048AE8(fx->gs, fx->parts[i].sprite, 8, 8))
                fx->parts[i].sprite->hidden = FALSE;
            else
                fx->parts[i].sprite->hidden = TRUE;
        }
    }
}

// 0x080B2090
void Sub_080B2090(struct Entity *entity, struct DebrisFx *fx)
{
    s32 i;

    for (i = 0; i < fx->created; i++)
    {
        if (fx->parts[i].isActive)
        {
            fx->parts[i].x = fx->parts[i].sprite->x;
            fx->parts[i].y = fx->parts[i].sprite->y;
            SpriteAnim_SaveState(fx->parts[i].sprite, &fx->parts[i].anim);
            Sub_0807E98C(fx->parts[i].sprite);
        }
    }
}

// 0x080B20F4
void Sub_080B20F4(struct Entity *entity, struct DebrisFx *fx)
{
    s32 i;
    s32 tile;
    struct SpriteObj *sprite;

    for (i = 0; i < fx->count; i++)
    {
        if (fx->parts[i].isActive)
        {
            tile = Sub_08049680(gUnk_0841EBE8, DEBRIS_TILES_SIZE, DEBRIS_TILES_SIZE);
            fx->parts[i].sprite = CREATE_SPRITE(&gUnk_0841F218,
                entity->x + gUnk_0841F21C[fx->kind][i].x,
                entity->y + gUnk_0841F21C[fx->kind][i].y - Random() % 16, DEBRIS_SPRITE_PRIORITY);
            fx->parts[i].sprite->useCamera = TRUE;
            SET_TILE(fx->parts[i].sprite, tile);
            sprite = fx->parts[i].sprite;
            if (sprite == NULL)
            {
                Sub_0807E5AC(entity);
                break;
            }
            fx->paletteNum = Sub_08012810(DEBRIS_PALETTE);
            sprite->oam.bits.paletteNum = fx->paletteNum;
            sprite->useCamera = TRUE;
            sprite->hidden = TRUE;
            SpriteAnim_RestoreState(sprite, &fx->parts[i].anim);
            SpriteAnim_ApplyFrame(sprite, gUnk_0841F278[0]);
            Sub_0807EA14(entity, sprite);
        }
    }
}

// 0x080B221C
void Sub_080B221C(struct Entity *entity, struct DebrisFx *fx)
{
    s32 i;

    for (i = 0; i < fx->count; i++)
    {
        if (fx->parts[i].isActive && fx->parts[i].sprite != NULL)
            Sub_0807E98C(fx->parts[i].sprite);
    }
}
