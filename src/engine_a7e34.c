#include "engine_a7e34.h"

#define DEBRIS_PRIORITY         0x7F
#define DEBRIS_PALETTE          0xAF

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern u32 Sub_08012810(u32 paletteId);

// 0x080A7E34
bool32 Sub_080A7E34(struct Entity *entity, struct DebrisFx *fx)
{
    s32 arg = entity->paletteNum;

    fx->dir = arg & 0xFFFF;
    fx->kind = (arg >> 16) & 0xFFFF;
    fx->sprite = Sub_0807E8E4(&gUnk_08400FAC, entity->x, entity->y, DEBRIS_PRIORITY);
    if (fx->sprite == NULL)
        return FALSE;
    if (fx->dir <= 1)
    {
        if (!Sub_0807E9C0(fx->sprite, 3))
        {
            Sub_0807E98C(fx->sprite);
            return FALSE;
        }
        fx->affineScript = gUnk_08400FA4[fx->dir];
        SpriteAffine_Start(ENTITY_MATRIX(fx->sprite), 0, 0);
    }
    else if (fx->dir == 3)
    {
        fx->sprite->anim.hFlip = TRUE;
    }
    fx->sprite->oam.bits.paletteNum = Sub_08012810(DEBRIS_PALETTE);
    fx->script = gUnk_08400F7C[fx->kind];
    SpriteAnim_ApplyFrame(fx->sprite, fx->script);
    return TRUE;
}

// 0x080A7EE8
void Sub_080A7EE8(struct Entity *entity, void *data)
{
    struct DebrisFx *fx = data;

    if (fx->affineScript != NULL)
        SpriteMatrix_Free(ENTITY_MATRIX(fx->sprite));
    Sub_0807E98C(fx->sprite);
}

// 0x080A7F0C
void Sub_080A7F0C(struct Entity *entity, void *data)
{
    struct DebrisFx *fx = data;

    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    if (fx->affineScript != NULL)
    {
        SpriteAffine_SaveState(ENTITY_MATRIX(fx->sprite), &fx->affine);
        SpriteMatrix_Free(ENTITY_MATRIX(fx->sprite));
    }
    Sub_0807E98C(fx->sprite);
}

// 0x080A7F4C
void Sub_080A7F4C(struct Entity *entity, struct DebrisFx *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_08400FAC, entity->x, entity->y, DEBRIS_PRIORITY);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    if (fx->dir <= 1)
    {
        if (!Sub_0807E9C0(fx->sprite, 3))
        {
            Sub_0807E98C(fx->sprite);
            Sub_0807E5AC(entity);
            return;
        }
        SpriteAffine_RestoreState(ENTITY_MATRIX(fx->sprite), &fx->affine);
        SpriteAffine_ApplyInverse(ENTITY_MATRIX(fx->sprite));
        SpriteAffine_Start(ENTITY_MATRIX(fx->sprite), 0, 0);
    }
    fx->sprite->oam.bits.paletteNum = Sub_08012810(DEBRIS_PALETTE);
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnim_ApplyFrame(fx->sprite, fx->script);
    Sub_0807EADC(entity, fx->sprite);
}

// 0x080A7FF4
void Sub_080A7FF4(struct Entity *entity, struct DebrisFx *fx)
{
    struct DebrisSpeeds table = gUnk_08400EE8;

    entity->x += table.speeds[fx->dir].x;
    entity->y += table.speeds[fx->dir].y;
    Sub_0807EADC(entity, fx->sprite);
    SpriteAnim_Update(fx->sprite, fx->script);
    if (fx->affineScript != NULL)
        SpriteAffine_Update(ENTITY_MATRIX(fx->sprite), fx->affineScript);
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E4B4(entity);
}
