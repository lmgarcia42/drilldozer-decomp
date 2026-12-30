#ifndef GUARD_ENGINE_0E508_H
#define GUARD_ENGINE_0E508_H

#include "global.h"
#include "map_layer.h"
#include "engine_12000.h"
#include "game_state.h"

extern struct MapOffset gLastDoorPos; // 0x02034770
extern u16 gLastDoorId;               // 0x02034774

s32 Sub_0800E508(struct GameState *gs);
s32 Sub_0800E81C(struct GameState *gs);
void Sub_0800E9AC(struct GameState *gs, struct MapRect *out);

#endif // GUARD_ENGINE_0E508_H
