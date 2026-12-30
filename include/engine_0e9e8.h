#ifndef GUARD_ENGINE_0E9E8_H
#define GUARD_ENGINE_0E9E8_H

#include "global.h"
#include "map_layer.h"
#include "engine_12000.h"
#include "game_state.h"
#include "engine_0e508.h"

// Room warp / entrance resolution and bonus-room spawn override handling.

s32 Sub_0800E9E8(struct Room *room, s32 entrance, struct MapOffset *outPos);
s32 Sub_0800EB70(u32 map, s32 entrance, struct MapOffset *out);

#endif // GUARD_ENGINE_0E9E8_H
