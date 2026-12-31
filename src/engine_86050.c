#include "engine_85eec.h"

// Horizontal position of a column (16 pixels each) relative to the lift
static inline s32 ColumnX(struct Enemy *lift, s32 column, s32 offset)
{
    return lift->spawnPos.x + (column * 16 - offset);
}

static inline u8 Bomb_GetKind(struct Enemy *bomb)
{
    return bomb->param;
}

static inline u8 GetSlotKind(struct BombThrower *thrower, s32 slot)
{
    return Bomb_GetKind(thrower->bombs[slot]);
}

// 0x08086050
// Throw a bomb over the next column, alternating between the two kinds.
// Returns the next state, or THROWER_STATE_KEEP.
u32 Sub_08086050(struct BombThrower *thrower)
{
    u8 pattern = gUnk_0839EBCC[thrower->pattern];
    u8 nextPattern = gUnk_0839EBCC[thrower->nextPattern];
    s32 column;
    s32 idx;
    struct MapRect view;
    s32 x;
    s32 y;
    s32 spawned;
    s32 alive;
    s32 kind;
    s32 i;
    s32 j;

    if (thrower->shot <= 1)
    {
        if (thrower->shot == 0)
            column = 6;
        else
            column = 3;
        thrower->shot++;
    }
    else if (pattern == 0 && nextPattern == 1)
    {
        idx = Mod(Random(), 2);
        column = gUnk_0839EBE4[idx];
    }
    else if (pattern == 1 && nextPattern == 0)
    {
        idx = Mod(Random(), 4);
        column = gUnk_0839EBF0[idx];
    }
    else
    {
        idx = Mod(Random(), 2);

        switch (pattern)
        {
        case 1:
            column = gUnk_0839EBF4[idx];
            break;
        case 2:
            column = gUnk_0839EBF8[idx];
            break;
        case 3:
            column = gUnk_0839EBFC[idx];
            break;
        case 7:
            column = gUnk_0839EC00[idx];
            break;
        case 8:
            column = gUnk_0839EC04[idx];
            break;
        default:
            column = gUnk_0839EC08[idx];
            break;
        }
    }
    Sub_0800E014(thrower->gs, &view);
    x = ColumnX(thrower->lift, column, 0x50);
    y = view.top - 0x20;
    spawned = 0;
    kind = 0;
    alive = 0;
    // BUG: checks one slot too many, so thrower->gs is taken for a bomb
    for (j = 0; j < BOMB_SLOT_COUNT + 1; j++)
    {
        if (!Sub_080865BC(thrower->bombs[j]))
        {
            kind = GetSlotKind(thrower, j);
            alive++;
        }
    }
    if (alive <= 1)
    {
        if (kind == 0)
            kind = 1;
        else
            kind = 0;
        for (i = 0; i < 2; i++)
        {
            switch (column)
            {
            case 1:
            case 2:
            case 3:
                if (Sub_080865BC(thrower->bombs[0]) == TRUE)
                {
                    thrower->bombs[0] = Sub_0801B2C4(thrower->lift, ENEMY_TYPE_BOMB, (u16)kind, x, y);
                    spawned++;
                }
                break;
            case 4:
            case 5:
            case 6:
                if (Sub_080865BC(thrower->bombs[1]) == TRUE)
                {
                    thrower->bombs[1] = Sub_0801B2C4(thrower->lift, ENEMY_TYPE_BOMB, (u16)kind, x, y);
                    spawned++;
                }
                break;
            default:
                if (Sub_080865BC(thrower->bombs[2]) == TRUE)
                {
                    thrower->bombs[2] = Sub_0801B2C4(thrower->lift, ENEMY_TYPE_BOMB, (u16)kind, x, y);
                    spawned++;
                }
                break;
            }
            if (spawned > 0)
                break;
            if (column <= 3)
            {
                if (thrower->lastSlot == 1)
                    column = Mod(Random(), 3) + 7;
                else if (thrower->lastSlot == 2)
                    column = Mod(Random(), 3) + 4;
            }
            else if (column >= 4 && column <= 6)
            {
                if (thrower->lastSlot == 0)
                    column = Mod(Random(), 3) + 7;
                else if (thrower->lastSlot == 2)
                    column = Mod(Random(), 3) + 1;
            }
            else
            {
                if (thrower->lastSlot == 0)
                    column = Mod(Random(), 3) + 4;
                else if (thrower->lastSlot == 1)
                    column = Mod(Random(), 3) + 1;
            }
            x = ColumnX(thrower->lift, column, 0x50);
        }
    }
    if (spawned > 0)
    {
        thrower->pattern = thrower->nextPattern;
        if (++thrower->nextPattern > 5)
            thrower->nextPattern = 0;
        return 3;
    }
    return THROWER_STATE_KEEP;
}
