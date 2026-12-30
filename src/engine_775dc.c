#include "engine_773c4.h"
#include "engine_4804c.h"

extern bool32 Sub_080240F8(struct Enemy *enemy);
extern bool32 Sub_08024240(struct Enemy *enemy);
extern s32 Sub_0805621C(struct Enemy *enemy, s32 mode);

// 0x080775DC
void Sub_080775DC(struct Enemy *enemy)
{
    struct EnemySlider *slider = ENEMY_WORK(enemy, EnemySlider);
    struct EnemyRoller *roller = ENEMY_WORK(enemy->parent, EnemyRoller);
    struct MapRect body;
    s32 speed;

    enemy->prevPos = enemy->pos;
    Sub_08024240(enemy);
    if (!enemy->drillTouching)
        slider->touched = FALSE;

    switch (roller->action)
    {
    case 0:
        break;
    case 1:
    case 2:
        if (slider->side == (s8)roller->hitSide)
        {
            speed = (s8)roller->hitKind;
            Sub_08048A5C(speed);
        }
        else
        {
            speed = Sub_08048A78((s8)roller->hitKind);
            Sub_08048AD8(Sub_08048A5C(speed));
        }
        Sub_08044E70(&slider->mover, 3, gUnk_082C4310[(s8)roller->gear], 3, 2);
        Sub_08044FD8(enemy, &slider->mover, (s8)roller->gear, speed, 0);
        break;
    case 3:
        slider->touched = FALSE;
        if (slider->side == 0)
        {
            Sub_08044E70(&slider->mover, 3, 0, 3, 3);
            Sub_08044F58(&slider->mover, 4);
        }
        else
        {
            Sub_08044E70(&slider->mover, 3, 0, 3, 3);
            Sub_08044F58(&slider->mover, -4);
        }
        Sub_08044E8C(enemy, &slider->mover);
        break;
    }

    if (!slider->waiting && roller->action == 0)
        Sub_0805621C(enemy, 2);

    body = enemy->body;
    Sub_08077F6C(enemy, slider, 1);
    Sub_08077FB8(enemy, slider);
    Sub_0801C010(enemy, (u32)&slider->flash);
    if (enemy->direction == 0 && roller->action == 3 && slider->side == 1)
    {
        if (enemy->drillRect.top != body.top)
            enemy->drillRect = body;
    }
    Sub_080240F8(enemy);
}
