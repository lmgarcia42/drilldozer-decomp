#include "engine_95e60.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void Sub_0800F9A8(struct GameState *gs, const struct MapOffset *pos, struct MapOffset *out); // Corner of the block
extern u32 Sub_08095C64(struct GameState *gs, s16 x, s16 y);                // RAIL_* piece at a position
extern bool32 Sub_08095D5C(struct GameState *gs, s16 x, s16 y);
extern void Sub_08095D80(s32 dir, struct EnemyVec *out, s32 speed);         // Speed along a direction
extern s32 Sub_08095E54(s32 dir);                                           // Opposite direction

// 0x08095E60
s32 Sub_08095E60(struct GameState *gs, struct MapOffset *pos, s8 *dir)
{
    s32 turns = 0;
    u32 rail = Sub_08095C64(gs, pos->x, pos->y);
    struct MapOffset corner;
    s16 dx;
    s16 dy;

    Sub_0800F9A8(gs, pos, &corner);
    dx = pos->x - corner.x;
    dy = pos->y - corner.y;
    switch (rail)
    {
    case RAIL_END_TOP:
        if (*dir == RAIL_DIR_DOWN)
        {
            if (dy >= 8)
            {
                pos->y += 8 - dy;
                *dir = RAIL_DIR_UP;
                turns++;
            }
        }
        break;
    case RAIL_END_BOTTOM:
        if (*dir == RAIL_DIR_UP)
        {
            if (dy <= 8)
            {
                pos->y += 8 - dy;
                *dir = RAIL_DIR_DOWN;
                turns++;
            }
        }
        break;
    case RAIL_END_LEFT:
        if (*dir == RAIL_DIR_RIGHT)
        {
            if (dx >= 8)
            {
                pos->x += 8 - dx;
                *dir = RAIL_DIR_LEFT;
                turns++;
            }
        }
        break;
    case RAIL_END_RIGHT:
        if (*dir == RAIL_DIR_LEFT)
        {
            if (dx <= 8)
            {
                pos->x += 8 - dx;
                *dir = RAIL_DIR_RIGHT;
                turns++;
            }
        }
        break;
    case RAIL_TURN_DOWN_RIGHT:
        if (*dir == RAIL_DIR_UP)
        {
            if (dy <= 8)
            {
                pos->y += 8 - dy;
                *dir = RAIL_DIR_RIGHT;
                turns++;
            }
        }
        else if (*dir == RAIL_DIR_LEFT)
        {
            if (dx <= 8)
            {
                pos->x += 8 - dx;
                *dir = RAIL_DIR_DOWN;
                turns++;
            }
        }
        break;
    case RAIL_TURN_UP_RIGHT_A:
        if (*dir == RAIL_DIR_RIGHT)
        {
            if (dx >= 8)
            {
                pos->x += 8 - dx;
                *dir = RAIL_DIR_UP;
                turns++;
            }
        }
        else if (*dir == RAIL_DIR_DOWN)
        {
            if (dy >= 8)
            {
                pos->y += 8 - dy;
                *dir = RAIL_DIR_LEFT;
                turns++;
            }
        }
        break;
    case RAIL_TURN_UP_RIGHT_B:
        if (*dir == RAIL_DIR_RIGHT)
        {
            if (dx >= 8)
            {
                pos->x += 8 - dx;
                *dir = RAIL_DIR_DOWN;
                turns++;
            }
        }
        else if (*dir == RAIL_DIR_UP)
        {
            if (dy <= 8)
            {
                pos->y += 8 - dy;
                *dir = RAIL_DIR_LEFT;
                turns++;
            }
        }
        break;
    case RAIL_TURN_UP_LEFT:
        if (*dir == RAIL_DIR_DOWN)
        {
            if (dy >= 8)
            {
                pos->y += 8 - dy;
                *dir = RAIL_DIR_RIGHT;
                turns++;
            }
        }
        else if (*dir == RAIL_DIR_LEFT)
        {
            if (dx <= 8)
            {
                pos->x += 8 - dx;
                *dir = RAIL_DIR_UP;
                turns++;
            }
        }
        break;
    case RAIL_SLOPE_12:
        if (*dir == RAIL_DIR_DOWN_RIGHT)
        {
            if (dy >= 8)
            {
                pos->x += 8 - dx;
                pos->y += 8 - dy;
                *dir = RAIL_DIR_RIGHT;
                turns++;
            }
        }
        else if (*dir == RAIL_DIR_LEFT)
        {
            if (dx <= 8)
            {
                pos->x += 8 - dx;
                *dir = RAIL_DIR_UP_LEFT;
                turns++;
            }
        }
        break;
    case RAIL_SLOPE_13:
        if (*dir == RAIL_DIR_RIGHT)
        {
            if (dx >= 8)
            {
                pos->x += 8 - dx;
                *dir = RAIL_DIR_UP_RIGHT;
                turns++;
            }
        }
        else if (*dir == RAIL_DIR_DOWN_LEFT)
        {
            if (dy >= 8)
            {
                pos->x += 8 - dx;
                pos->y += 8 - dy;
                *dir = RAIL_DIR_LEFT;
                turns++;
            }
        }
        break;
    case RAIL_SLOPE_14:
        if (*dir == RAIL_DIR_UP_RIGHT)
        {
            if (dy <= 8)
            {
                pos->x += 8 - dx;
                pos->y += 8 - dy;
                *dir = RAIL_DIR_RIGHT;
                turns++;
            }
        }
        else if (*dir == RAIL_DIR_LEFT)
        {
            if (dx <= 8)
            {
                pos->x += 8 - dx;
                *dir = RAIL_DIR_DOWN_LEFT;
                turns++;
            }
        }
        break;
    case RAIL_SLOPE_15:
        if (*dir == RAIL_DIR_RIGHT)
        {
            if (dx >= 8)
            {
                pos->x += 8 - dx;
                *dir = RAIL_DIR_DOWN_RIGHT;
                turns++;
            }
        }
        else if (*dir == RAIL_DIR_UP_LEFT)
        {
            if (dy <= 8)
            {
                pos->x += 8 - dx;
                pos->y += 8 - dy;
                *dir = RAIL_DIR_LEFT;
                turns++;
            }
        }
        break;
    case RAIL_SLOPE_16:
        if (*dir == RAIL_DIR_DOWN_RIGHT)
        {
            if (dx >= 8)
            {
                pos->x += 8 - dx;
                pos->y += 8 - dy;
                *dir = RAIL_DIR_DOWN;
                turns++;
            }
        }
        else if (*dir == RAIL_DIR_UP)
        {
            if (dy <= 8)
            {
                pos->y += 8 - dy;
                *dir = RAIL_DIR_UP_LEFT;
                turns++;
            }
        }
        break;
    case RAIL_SLOPE_17:
        if (*dir == RAIL_DIR_UP_RIGHT)
        {
            if (dx >= 8)
            {
                pos->x += 8 - dx;
                pos->y += 8 - dy;
                *dir = RAIL_DIR_UP;
                turns++;
            }
        }
        else if (*dir == RAIL_DIR_DOWN)
        {
            if (dy >= 8)
            {
                pos->y += 8 - dy;
                *dir = RAIL_DIR_DOWN_LEFT;
                turns++;
            }
        }
        break;
    case RAIL_SLOPE_18:
        if (*dir == RAIL_DIR_UP)
        {
            if (dy <= 8)
            {
                pos->y += 8 - dy;
                *dir = RAIL_DIR_UP_RIGHT;
                turns++;
            }
        }
        else if (*dir == RAIL_DIR_DOWN_LEFT)
        {
            if (dx <= 8)
            {
                pos->x += 8 - dx;
                pos->y += 8 - dy;
                *dir = RAIL_DIR_DOWN;
                turns++;
            }
        }
        break;
    case RAIL_SLOPE_19:
        if (*dir == RAIL_DIR_DOWN)
        {
            if (dy >= 8)
            {
                pos->y += 8 - dy;
                *dir = RAIL_DIR_DOWN_RIGHT;
                turns++;
            }
        }
        else if (*dir == RAIL_DIR_UP_LEFT)
        {
            if (dx <= 8)
            {
                pos->x += 8 - dx;
                pos->y += 8 - dy;
                *dir = RAIL_DIR_UP;
                turns++;
            }
        }
        break;
    case RAIL_NONE:
        break;
    }
    return turns;
}

// 0x080962CC
s32 Sub_080962CC(struct Enemy *enemy, s8 *dir, s32 speed)
{
    s32 result = 0;
    s32 oldDir = *dir;
    struct EnemyVec saved;

    Sub_08095D80(oldDir, &enemy->speed, speed);

    // Less than one pixel per frame
    if (*dir == RAIL_DIR_UP || *dir == RAIL_DIR_DOWN)
    {
        if ((enemy->speed.y.fixed > 0 && enemy->speed.y.fixed < 0x10000)
            || (enemy->speed.y.fixed < 0 && enemy->speed.y.part.pixel >= 0))
            return 0;
    }
    else if (*dir == RAIL_DIR_LEFT || *dir == RAIL_DIR_RIGHT)
    {
        if ((enemy->speed.x.fixed > 0 && enemy->speed.x.fixed < 0x10000)
            || (enemy->speed.x.fixed < 0 && enemy->speed.x.part.pixel >= 0))
            return 0;
    }

    saved = enemy->speed;
    enemy->speed.x.part.frac = 0;
    enemy->speed.y.part.frac = 0;
    if (Sub_0801C2D8(enemy) == TRUE)
    {
        *dir = Sub_08095E54(*dir);
        result = 1;
    }
    enemy->speed = saved;

    if (Sub_08095E60(enemy->gs, &enemy->pos, dir) > 0)
    {
        Sub_0801CECC(enemy);
        if (result == 0 && Sub_08095D5C(enemy->gs, enemy->pos.x, enemy->pos.y) == TRUE)
            result = 2;
    }
    if (*dir != oldDir)
    {
        enemy->speed.x.part.frac = 0;
        enemy->speed.y.part.frac = 0;
    }
    return result;
}
