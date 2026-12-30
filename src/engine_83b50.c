#include "engine_83b50.h"

// Result of Sub_08083E44
#define RISE_ACTIVE    0
#define RISE_WRAPPED   1
#define RISE_PAUSED    2                        // the pause at the end is over

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);      // Player position
extern bool32 Sub_08012884(u32 paletteId);
extern u32 Sub_08012904(u16 type);                                          // Palette of an enemy type
extern void Sub_08028A9C(struct Enemy *enemy, u32 priority);
extern void Sub_08047458(struct Enemy *enemy, u32 priority);
extern void Sub_08082170(struct Enemy *enemy, u32 priority);
extern void Sub_080B5228(struct Enemy *enemy, u32 priority);

// Drops the enemies of the current stage in
// 0x08083B50
void Sub_08083B50(struct Enemy *enemy, struct Arena *arena)
{
    s32 i;
    s32 j = 0;

    for (i = 0; i < ARENA_WAVE_SIZE; i++)
    {
        if (gUnk_08394730[arena->stage][i].typeId == ENEMY_TYPE_NONE)
            continue;
        if (gUnk_08394730[arena->stage][i].typeId == 220)
        {
            Sub_08012884(Sub_08012904(160));
            Sub_08012884(Sub_08012904(107));
            Sub_08012884(Sub_08012904(109));
            Sub_08012884(83);
            Sub_08012884(84);
            Sub_08012884(20);
            Sub_08012884(21);
        }
        for (j = 0; j < ARENA_ENEMY_COUNT; j++)
        {
            if (arena->enemies[j] == NULL)
            {
                if (gUnk_08394730[arena->stage][i].x == 0)
                    Sub_08083C44(enemy, arena, i);
                else
                    arena->enemyPos.x = arena->area.left + gUnk_08394730[arena->stage][i].x;
                arena->enemies[j] = Sub_0801B2C4(enemy, gUnk_08394730[arena->stage][i].typeId, gUnk_08394730[arena->stage][i].param, arena->enemyPos.x, arena->enemyPos.y);
                arena->enemies[j]->state |= 4;
                Sub_08083DB4(arena->enemies[j], arena, 2);
                break;
            }
        }
    }
}

// Chooses the column of the enemy with the given number in its wave
// 0x08083C44
void Sub_08083C44(struct Enemy *enemy, struct Arena *arena, s32 index)
{
    s16 offset = 2;
    s16 x;
    s8 playerColumn;

    Sub_080117BC(enemy->gs, &arena->player);
    x = arena->player.x - arena->area.left;
    x -= x % 8;
    if (x > 15)
        playerColumn = x / 16;
    else
        playerColumn = 0;
    if (Mod(Random(), 2) == 0)
        offset = -offset;
    if (index == 0)
    {
        if (playerColumn < 2 || playerColumn > 13)
            arena->column = playerColumn;
        else
            arena->column = playerColumn + offset;
    }
    else if (arena->column == playerColumn)
    {
        switch (playerColumn)
        {
        case 0:
        case 1:
        default:
            arena->column = Mod(Random(), 11 - playerColumn) + playerColumn + 2;
            break;
        case 13:
        case 14:
            arena->column = Mod(Random(), playerColumn - 3);
            break;
        }
    }
    else
    {
        if (arena->column < playerColumn)
        {
            if (playerColumn + 4 > 13)
            {
                arena->firstColumn = playerColumn;
                arena->columnCount = playerColumn - 4;
            }
            else
            {
                arena->firstColumn = playerColumn;
                arena->columnCount = 14 - playerColumn;
            }
        }
        else
        {
            if (playerColumn - 4 < 4)
            {
                arena->firstColumn = 1;
                arena->columnCount = 3;
            }
            else
            {
                arena->firstColumn = 1;
                arena->columnCount = playerColumn - 4;
            }
        }
        if (arena->columnCount != 0)
            arena->column = Mod(Random(), arena->columnCount) + arena->firstColumn;
        else
            arena->column = arena->firstColumn;
    }
    if (arena->column < 0)
        arena->column = 1;
    else if (arena->column > ARENA_COLUMN_LAST)
        arena->column = ARENA_COLUMN_LAST - 1;
    if (arena->column == 0)
        arena->enemyPos.x = arena->area.left + 8;
    else if (arena->column == ARENA_COLUMN_LAST)
        arena->enemyPos.x = arena->area.left + 216;
    else
        arena->enemyPos.x = arena->column * 16 + arena->area.left;
}

// 0x08083DB4
void Sub_08083DB4(struct Enemy *enemy, struct Arena *arena, s32 priority)
{
    switch (enemy->typeId)
    {
    case 107:
    case 108:
    case 109:
        Sub_08047458(enemy, priority);
        break;
    case 160:
        Sub_08082170(enemy, priority);
        break;
    case 58:
        Sub_08028A9C(enemy, priority);
        break;
    case 220:
        Sub_080B5228(enemy, priority);
        break;
    }
}

// 0x08083DEC
void Sub_08083DEC(struct Enemy *enemy, struct Arena *arena, s32 priority)
{
    s32 i;

    for (i = 0; i < ARENA_ENEMY_COUNT; i++)
    {
        if (arena->enemies[i] != NULL)
            Sub_08083DB4(arena->enemies[i], arena, priority);
    }
}

// 0x08083E18
void Sub_08083E18(struct Enemy *enemy, struct Arena *arena)
{
    s32 i;

    for (i = 0; i < ARENA_ENEMY_COUNT; i++)
    {
        if (arena->enemies[i] != NULL)
            arena->enemies[i]->state &= ~4;
    }
}

// 0x08083E44
s32 Sub_08083E44(struct Enemy *enemy, struct Arena *arena)
{
    Bg_ChangeY(0, arena->scroll << 8, 0);
    if (arena->pause == 0)
    {
        arena->scroll += Random() % 1 + 1;      // always 1
    }
    if (arena->scroll > 149 - arena->baseScroll)
    {
        arena->scroll = arena->baseScroll;
        return RISE_WRAPPED;
    }
    if (arena->scroll == 24 - arena->baseScroll)
    {
        if (arena->pause >= 30)
        {
            arena->pause = 0;
            return RISE_PAUSED;
        }
        arena->pause++;
    }
    return RISE_ACTIVE;
}
