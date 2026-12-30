#ifndef GUARD_ENGINE_75DA4_H
#define GUARD_ENGINE_75DA4_H

// This module uses GameVar_Get without truncating the result.
#define GameVar_Get GameVar_GetU16
#include "game_state.h"
#undef GameVar_Get
#include "map_layer.h"
#include "map_table_tilemap.h"

// Choice of the map music, and sound effects that are only played on screen.

s32 GameVar_Get(struct GameState *gs, s32 index);

s32 Sub_08075DA4(struct GameState *gs, s32 map);
s32 Sub_08076264(struct GameState *gs, s32 map);
s32 Sub_0807628C(struct GameState *gs);
bool32 Sub_080762A4(struct GameState *gs, s32 song);
bool32 Sub_080762F8(struct GameState *gs, s32 song);
bool8 Sub_08076310(struct GameState *gs);
void Sub_08076330(struct GameState *gs);
bool32 Sub_08076338(s32 song, s32 interval, u8 *timer);
bool32 Sub_08076360(struct GameState *gs, const struct MapRect *rect, s32 song);
bool32 Sub_08076384(struct GameState *gs, const struct MapRect *rect, s32 song);
bool32 Sub_080763A8(struct GameState *gs, s16 x, s16 y, s32 song);
bool32 Sub_080763D4(struct GameState *gs, s16 x, s16 y, s32 song);
void Sub_08076400(void);
void Sub_0807640C(struct GameState *gs, s32 song, u8 speed);

#endif // GUARD_ENGINE_75DA4_H
