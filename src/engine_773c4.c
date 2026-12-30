#include "engine_773c4.h"

extern s32 Mod(s32 a, s32 b);

// 0x080773C4
u32 Sub_080773C4(struct Enemy *enemy)
{
    if (Sub_0801BFC0(enemy, (u32)&enemy->lastHitId, 0) == 1)
        Sub_08029E54(0x4B);
    return 0;
}

// 0x080773E0
void Sub_080773E0(struct Enemy *enemy)
{
    Sub_08077448(enemy, ENEMY_WORK(enemy, EnemyRoller));
}

// 0x080773F0
void Sub_080773F0(struct Enemy *enemy)
{
    Sub_08077448(enemy, ENEMY_WORK(enemy, EnemyRoller));
}

// 0x08077400
void Sub_08077400(struct Enemy *enemy)
{
    struct EnemyRoller *roller = ENEMY_WORK(enemy, EnemyRoller);

    if (roller->children[0] != NULL)
    {
        Sub_08077430(enemy, roller);
        Sub_0807746C(enemy, roller, FALSE);
        Sub_08077460(enemy, roller);
    }
}

// 0x08077430
void Sub_08077430(struct Enemy *enemy, struct EnemyRoller *roller)
{
    roller->sprite = Sub_0801AF20(enemy, 2);
    roller->sprite->priority = 150;
}

// 0x08077448
void Sub_08077448(struct Enemy *enemy, struct EnemyRoller *roller)
{
    if (roller->sprite != NULL)
    {
        Sub_0801B064(roller->sprite);
        roller->sprite = NULL;
    }
}

// 0x08077460
void Sub_08077460(struct Enemy *enemy, struct EnemyRoller *roller)
{
    Sub_0801AEF0(enemy, roller->sprite);
}

// Turns the roller and loads the graphics of its new angle
// 0x0807746C
void Sub_0807746C(struct Enemy *enemy, struct EnemyRoller *roller, s32 changedOnly)
{
    s32 frame;

    if ((s16)roller->angle >= 0x300)
        roller->angle -= 0x300;
    else if ((s16)roller->angle < 0)
        roller->angle += 0x300;

    frame = (s16)roller->angle >> 8;
    if (roller->sprite != NULL)
    {
        if (!changedOnly || enemy->unk72[6] != frame)
        {
            Dma_RequestCopy(gUnk_083646F4 + (frame << 9),
                            (void *)(Sprite_GetTileBase() + roller->sprite->oam.bits.tileNum * 32),
                            0x200, 1);
        }
    }
    enemy->unk72[6] = frame;
}

// 0x080774E0
void Sub_080774E0(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct EnemySlider *slider = ENEMY_WORK(enemy, EnemySlider);
    u16 param = enemy->parent->param;
    u8 row = enemy->parent->param;
    s32 pos;
    s32 maxPos;

    slider->room = (param >> 8) + 1;
    slider->side = spawn->param;
    enemy->direction = gUnk_08364D94[row][slider->side];
    switch (enemy->direction)
    {
    case 0:
        enemy->spawnPos.y -= 24;
        break;
    case 1:
        enemy->spawnPos.y += 24;
        break;
    case 2:
        enemy->spawnPos.x -= 24;
        break;
    case 3:
        enemy->spawnPos.x += 24;
        break;
    }
    slider->count = slider->room >> 1;
    if (Mod(slider->room, 2) != 0 || slider->count == 0)
        slider->count++;
    maxPos = slider->room * 50;
    pos = slider->side != 0 ? 0 : maxPos;
    Sub_0804503C(enemy, &slider->mover, 0, enemy->direction, pos, maxPos, slider->room * 16);
    Sub_08044E8C(enemy, &slider->mover);
    Sub_08077A3C(enemy, slider);
    Sub_08077F6C(enemy, slider, 0);
    Sub_08077FB8(enemy, slider);
}
