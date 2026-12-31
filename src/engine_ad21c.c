#include "engine_ad21c.h"

// 0x080AD21C
void Sub_080AD21C(s16 x, s16 y, u32 paletteId)
{
    Sub_0807E46C(Sub_080AD250(), x, y, paletteId, 0);
}

// 0x080AD250
const struct EntityTemplate *Sub_080AD250(void)
{
    return &gUnk_08414544;
}

// 0x080AD258
void Sub_080AD258(struct Entity *entity, u8 paletteId)
{
    struct Burst *burst = Sub_0807E634(entity);
    s32 i;

    burst->paletteId = paletteId;
    for (i = 0; i < BURST_PIECE_COUNT; i++)
    {
        struct SpriteObj *sprite = burst->pieces[i].sprite;

        sprite->oam.bits.paletteNum = Sub_08012810(burst->paletteId);
    }
}

// 0x080AD294
bool32 Sub_080AD294(struct Entity *entity, void *data)
{
    struct Burst *burst = data;
    s32 i;

    burst->matrixRight = Sub_0807E9AC();
    burst->matrixLeft = Sub_0807E9AC();
    burst->paletteId = entity->paletteNum;
    for (i = 0; i < BURST_PIECE_COUNT; i++)
    {
        struct BurstPiece *piece = &burst->pieces[i];
        struct SpriteObj *sprite;

        piece->sprite = Sub_0807E8E4(&gUnk_0841456C, entity->x, entity->y, 0);
        sprite = burst->pieces[i].sprite;
        if (sprite == NULL)
        {
            if (!Sub_0807E508())
            {
                Sub_0807E5AC(entity);
                return FALSE;
            }
            piece->sprite = Sub_0807E8E4(&gUnk_0841456C, piece->pos.x, piece->pos.y, 0);
            sprite = burst->pieces[i].sprite;
        }
        piece->index = i;
        if (!(i & 1))
        {
            piece->side = BURST_PIECE_RIGHT;
            sprite->oam.bits.matrixNum = burst->matrixRight;
        }
        else
        {
            piece->side = BURST_PIECE_LEFT;
            sprite->oam.bits.matrixNum = burst->matrixLeft;
        }
        sprite->x += gUnk_084144F8[i].x;
        sprite->y += gUnk_084144F8[i].y;
        sprite->priority = i - 0x60;
        sprite->useCamera = TRUE;
        sprite->oam.bits.paletteNum = Sub_08012810(burst->paletteId);
        SpriteAnim_Start(sprite, 0, 0);
        SpriteAnim_ApplyFrame(sprite, gUnk_08414588[0]);
        sprite->oam.bits.affineMode = 3;
        SpriteAffine_Start(sprite->oam.bits.matrixNum, 0, 0);
    }
    return TRUE;
}

// 0x080AD3D4
void Sub_080AD3D4(struct Entity *entity, void *data)
{
    struct Burst *burst = data;
    s32 i;

    for (i = 0; i < BURST_PIECE_COUNT; i++)
    {
        struct BurstPiece *piece = &burst->pieces[i];
        struct SpriteObj *sprite = piece->sprite;
        struct MapOffset speed = gUnk_08414508[burst->time];

        if (piece->side == BURST_PIECE_LEFT)
        {
            sprite->x -= speed.x;
            sprite->y += speed.y;
            SpriteAffine_Update(sprite->oam.bits.matrixNum, gUnk_084145AC[0]);
        }
        else
        {
            sprite->x += speed.x;
            sprite->y += speed.y;
            SpriteAffine_Update(sprite->oam.bits.matrixNum, gUnk_084145AC[1]);
        }
    }
    if (++burst->time >= BURST_LENGTH)
        Sub_0807E4B4(entity);
}

// 0x080AD468
void Sub_080AD468(struct Entity *entity, void *data)
{
    struct Burst *burst = data;
    s32 i;

    for (i = 0; i < BURST_PIECE_COUNT; i++)
    {
        struct BurstPiece *piece = &burst->pieces[i];

        piece->pos.x = piece->sprite->x;
        piece->pos.y = piece->sprite->y;
        SpriteAnim_SaveState(piece->sprite, &piece->savedAnim);
        Sub_0807E98C(piece->sprite);
    }
}

// 0x080AD49C
void Sub_080AD49C(struct Entity *entity, void *data)
{
    struct Burst *burst = data;
    s32 i;

    for (i = 0; i < BURST_PIECE_COUNT; i++)
    {
        struct BurstPiece *piece = &burst->pieces[i];
        struct SpriteObj *sprite;

        piece->sprite = Sub_0807E8E4(&gUnk_0841456C, piece->pos.x, piece->pos.y, 0);
        sprite = burst->pieces[i].sprite;
        if (sprite == NULL)
        {
            if (!Sub_0807E508())
            {
                Sub_0807E5AC(entity);
                return;
            }
            piece->sprite = Sub_0807E8E4(&gUnk_0841456C, piece->pos.x, piece->pos.y, 0);
            sprite = burst->pieces[i].sprite;
        }
        sprite->useCamera = TRUE;
        sprite->oam.bits.paletteNum = Sub_08012810(burst->paletteId);
        SpriteAnim_RestoreState(sprite, &piece->savedAnim);
        SpriteAnim_ApplyFrame(sprite, gUnk_08414588[0]);
        sprite->oam.bits.affineMode = 3;
        if (piece->side == BURST_PIECE_RIGHT)
        {
            sprite->oam.bits.matrixNum = burst->matrixRight;
            SpriteAffine_Start(sprite->oam.bits.matrixNum, 0, 0);
        }
        else
        {
            sprite->oam.bits.matrixNum = burst->matrixLeft;
            SpriteAffine_Start(sprite->oam.bits.matrixNum, 0, 0);
        }
    }
}

// 0x080AD5BC
void Sub_080AD5BC(struct Entity *entity, void *data)
{
    struct Burst *burst = data;
    s32 i;

    for (i = 0; i < BURST_PIECE_COUNT; i++)
    {
        if (burst->pieces[i].sprite != NULL)
            Sub_0807E98C(burst->pieces[i].sprite);
    }
    SpriteMatrix_Free(burst->matrixRight);
    SpriteMatrix_Free(burst->matrixLeft);
}
