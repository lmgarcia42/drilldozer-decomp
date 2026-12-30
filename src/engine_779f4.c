#include "engine_773c4.h"

// 0x080779F4
void Sub_080779F4(struct Enemy *enemy)
{
    Sub_08077B50(enemy, ENEMY_WORK(enemy, EnemySlider));
}

// 0x08077A04
void Sub_08077A04(struct Enemy *enemy)
{
    Sub_08077B50(enemy, ENEMY_WORK(enemy, EnemySlider));
}

// 0x08077A14
void Sub_08077A14(struct Enemy *enemy)
{
    struct EnemySlider *slider = ENEMY_WORK(enemy, EnemySlider);

    Sub_08077A3C(enemy, slider);
    Sub_08077F6C(enemy, slider, 0);
    Sub_08077FB8(enemy, slider);
}

// 0x08077A3C
void Sub_08077A3C(struct Enemy *enemy, struct EnemySlider *slider)
{
    struct SpriteTemplate tpl = {6, 1, 5};
    const struct SpriteFrameTiles *moverTiles;
    const struct SpriteFrameTiles *railTiles;
    s32 shape;
    s32 i;

    if ((u8)(enemy->direction - 2) <= 1)
    {
        shape = 6;
        moverTiles = gUnk_08364D24;
        railTiles = gUnk_08364D54;
    }
    else
    {
        shape = 10;
        tpl.shapeSize = shape;
        moverTiles = gUnk_08364D0C;
        railTiles = gUnk_08364D3C;
    }

    slider->mover.sprite = Sub_0801AF20(enemy, 1);
    slider->mover.sprite->priority = 151;
    slider->mover.sprite->tiles = moverTiles;
    if (enemy->direction == 3)
        slider->mover.sprite->oam.bits.matrixNum = 8;
    else if (enemy->direction == 1)
        slider->mover.sprite->oam.bits.matrixNum = 16;

    slider->sprites[0] = Sub_0801AF20(enemy, shape);
    slider->sprites[0]->tiles = railTiles;
    slider->sprites[0]->priority = 151;
    tpl.paletteNum = slider->sprites[0]->oam.bits.paletteNum;

    for (i = 1; i < slider->count; i++)
    {
        slider->sprites[i] = (struct SpriteObj *)Sprite_CreateWithAnim(&tpl, enemy->pos.x, enemy->pos.y, 151);
        SET_TILE(slider->sprites[i], slider->sprites[0]->oam.bits.tileNum);
        slider->sprites[i]->useCamera = TRUE;
        slider->sprites[i]->tiles = railTiles;
    }
}

// 0x08077B50
void Sub_08077B50(struct Enemy *enemy, struct EnemySlider *slider)
{
    s32 i;

    Sub_08044E64(&slider->mover);
    Sub_0801B064(slider->sprites[0]);
    for (i = 1; i < slider->count; i++)
        CLEAR_SPRITE(slider->sprites[i]);
}

// Lays the rail sprites behind the mover
// 0x08077B88
void Sub_08077B88(struct Enemy *enemy, struct EnemySlider *slider)
{
    struct MapOffset pos;
    s32 i;

    Sub_08012BAC(&pos, slider->mover.sprite->x, slider->mover.sprite->y);
    switch (enemy->direction)
    {
    case 0:
        for (i = 0; i < slider->count; i++)
        {
            slider->sprites[i]->x = pos.x;
            slider->sprites[i]->y = pos.y + 24 + i * 32;
        }
        break;
    case 1:
        for (i = 0; i < slider->count; i++)
        {
            slider->sprites[i]->x = pos.x;
            slider->sprites[i]->y = pos.y - 24 - i * 32;
        }
        break;
    case 2:
        for (i = 0; i < slider->count; i++)
        {
            slider->sprites[i]->x = pos.x + 24 + i * 32;
            slider->sprites[i]->y = pos.y;
        }
        break;
    case 3:
        for (i = 0; i < slider->count; i++)
        {
            slider->sprites[i]->x = pos.x - 24 - i * 32;
            slider->sprites[i]->y = pos.y;
        }
        break;
    }
}
