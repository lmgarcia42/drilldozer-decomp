#ifndef GUARD_ENGINE_95E60_H
#define GUARD_ENGINE_95E60_H

#include "engine_42000.h"

// Movement along the rails drawn on the map. Every rail block is 16x16 and
// turns an object around once it passes the middle of the block.

// Direction of travel
enum
{
    RAIL_DIR_UP,
    RAIL_DIR_DOWN,
    RAIL_DIR_LEFT,
    RAIL_DIR_RIGHT,
    RAIL_DIR_UP_LEFT,
    RAIL_DIR_UP_RIGHT,
    RAIL_DIR_DOWN_LEFT,
    RAIL_DIR_DOWN_RIGHT
};

// Sub_08095C64: the rail piece of a block
enum
{
    RAIL_END_TOP,
    RAIL_END_BOTTOM,
    RAIL_END_LEFT,
    RAIL_END_RIGHT,
    RAIL_TURN_DOWN_RIGHT,
    RAIL_TURN_UP_RIGHT_A,
    RAIL_TURN_UP_RIGHT_B,
    RAIL_TURN_UP_LEFT,
    RAIL_SLOPE_12 = 12,
    RAIL_SLOPE_13,
    RAIL_SLOPE_14,
    RAIL_SLOPE_15,
    RAIL_SLOPE_16,
    RAIL_SLOPE_17,
    RAIL_SLOPE_18,
    RAIL_SLOPE_19,
    RAIL_NONE
};

s32 Sub_08095E60(struct GameState *gs, struct MapOffset *pos, s8 *dir);
s32 Sub_080962CC(struct Enemy *enemy, s8 *dir, s32 speed);

#endif // GUARD_ENGINE_95E60_H
