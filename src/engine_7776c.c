#include "engine_773c4.h"
#include "engine_4804c.h"

extern s32 Sub_08017604(struct GameState *gs, struct MapRect *out);

extern s32 Sub_080323AC(struct GameState *gs, s32 speedX, s32 speedY);
extern bool32 Sub_0802F478(struct GameState *gs);
extern struct PlatformRider *Sub_080305C0(struct GameState *gs);
extern struct PlatformRider *Sub_080561FC(struct Enemy *enemy);
extern s32 Sub_080560F8(struct PlatformRider *rider, struct EnemyVec *move);
extern s32 Sub_0805624C(struct Enemy *enemy, s32 mode, const struct MapRect *rect);

extern const s8 gUnk_08364DB4[][2]; // 0x08364DB4 (player knockback by direction)

// 0x0807776C
u32 Sub_0807776C(struct Enemy *enemy, struct DrillHit *hit)
{
    struct EnemySlider *slider = ENEMY_WORK(enemy, EnemySlider);
    struct MapRect rect;
    struct MapRect drillRect;
    u32 direction;
    u32 side;
    s32 gear;
    s32 speed;
    s32 carried;
    s32 atEnd;
    s32 pos;

    slider->waiting = FALSE;
    if (slider->touched)
    {
        Sub_0801BFE4(enemy, (u32)&slider->flash, 0);
        return FALSE;
    }

    side = hit->side;
    direction = hit->direction;
    speed = Sub_08048A5C(side);

    if ((u8)(enemy->direction - 2) <= 1)
        Sub_08012C08(&rect, &enemy->prevPos, 8, 5);
    else
        Sub_08012C08(&rect, &enemy->prevPos, 5, 8);
    Sub_08017604(enemy->gs, &drillRect);

    if ((enemy->direction == 0 && direction != 1)
     || (enemy->direction == 1 && direction != 0)
     || (enemy->direction == 2 && direction != 3)
     || (enemy->direction == 3 && direction != 2)
     || !Sub_08012D78(&rect, &drillRect))
    {
        if (Sub_0801BFC0(enemy, (u32)&slider->flash, 0) == 1)
            Sub_08029E54(0x4B);
        return FALSE;
    }

    slider->waiting = TRUE;
    gear = Player_GetDrillGear(enemy->gs);
    pos = Sub_08045014(&slider->mover, 0);
    atEnd = FALSE;
    if (pos == speed)
        atEnd = TRUE;
    pos = Sub_08044FBC(&slider->mover);

    if ((pos == 100 && atEnd == 1) || (pos == 0 && !atEnd))
    {
        if (Sub_080561FC(enemy) == NULL)
        {
            slider->waiting = FALSE;
            Sub_0801BFE4(enemy, (u32)&slider->flash, 0);
            if (!Sub_0802F478(enemy->gs))
                Sub_080323AC(enemy->gs, 0, 0);
        }
        else
        {
            Sub_080323AC(enemy->gs, gUnk_08364DB4[enemy->direction][0], gUnk_08364DB4[enemy->direction][1]);
            Sub_08029E54(0x17);
        }
        slider->touched = TRUE;
        Sub_0801BFC0(enemy, (u32)&slider->flash, 0);
        return FALSE;
    }

    carried = Sub_0805624C(enemy, 2, &enemy->body);
    if (carried == 0)
        return FALSE;

    if (atEnd == 1)
    {
        struct PlatformRider *rider = Sub_080305C0(enemy->gs);
        struct MapOffset next;
        struct EnemyVec move;

        Sub_08045144(enemy, &slider->mover, Sub_08044FD4(gear), &next);
        move.x.fixed = 0;
        move.y.fixed = 0;
        move.x.part.pixel = next.x - enemy->pos.x;
        move.y.part.pixel = next.y - enemy->pos.y;
        if (Sub_080560F8(rider, &move))
        {
            if (carried == 1)
            {
                slider->waiting = FALSE;
                Sub_080561A4(enemy);
                Sub_0801BFE4(enemy, (u32)&slider->flash, 0);
                if (!Sub_0802F478(enemy->gs))
                    Sub_080323AC(enemy->gs, 0, 0);
            }
            slider->touched = TRUE;
            return FALSE;
        }
    }

    Sub_08077FD8(enemy, slider, side, direction, gear, atEnd);
    Sub_0801BFC0(enemy, (u32)&slider->flash, 1);
    return TRUE;
}
