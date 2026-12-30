#include "engine_773c4.h"

// Stretches the rectangles from the slider to its parent
// 0x08077E94
void Sub_08077E94(struct Enemy *enemy, struct EnemySlider *slider)
{
    struct MapOffset end;

    Sub_08012BAC(&end, enemy->parent->pos.x, enemy->parent->pos.y);
    switch (enemy->direction)
    {
    case 0:
        Sub_08012B84(&enemy->body, enemy->pos.x - 5, enemy->pos.y - 8, enemy->pos.x + 5, end.y);
        break;
    case 1:
        Sub_08012B84(&enemy->body, enemy->pos.x - 5, end.y, enemy->pos.x + 5, enemy->pos.y + 8);
        break;
    case 2:
        Sub_08012B84(&enemy->body, enemy->pos.x - 8, enemy->pos.y - 5, end.x, enemy->pos.y + 5);
        break;
    case 3:
        Sub_08012B84(&enemy->body, end.x, enemy->pos.y - 5, enemy->pos.x + 8, enemy->pos.y + 5);
        break;
    }
    enemy->drillRect = enemy->hitRect = enemy->body;
}

// 0x08077F6C
void Sub_08077F6C(struct Enemy *enemy, struct EnemySlider *slider, s32 animate)
{
    s32 frame;

    if (animate == 1)
        frame = Sub_08044E08(enemy, &slider->mover);
    else
        frame = Sub_08044E30(&slider->mover);

    if (frame != -1)
    {
        Sprite_QueueTileCopy(slider->sprites[0]->tiles[frame].tiles,
                             (void *)(Sprite_GetTileBase() + slider->sprites[0]->oam.bits.tileNum * 32),
                             slider->sprites[0]->tileCount * 32);
    }
}

// 0x08077FB8
void Sub_08077FB8(struct Enemy *enemy, struct EnemySlider *slider)
{
    Sub_08077B88(enemy, slider);
    Sub_08077C7C(enemy, slider);
    Sub_08077E94(enemy, slider);
}

// Tells the parent about a drill hit on the slider
// 0x08077FD8
void Sub_08077FD8(struct Enemy *enemy, struct EnemySlider *slider, u32 kind, u32 dir, u32 gear, s32 pushed)
{
    struct EnemyRoller *roller = ENEMY_WORK(enemy->parent, EnemyRoller);

    roller->hitKind = kind;
    roller->hitDir = dir;
    roller->gear = gear;
    roller->hitSide = slider->side;
    if (pushed == 1)
        roller->pushed = 2;
    else
        roller->pushed = 1;
}
