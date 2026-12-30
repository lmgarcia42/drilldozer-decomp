#ifndef GUARD_GAME_INIT_H
#define GUARD_GAME_INIT_H

#include "global.h"
#include "irq_dma.h"
#include "dma_heap.h"
#include "map_layer.h"
#include "game_state.h"

// Map layer active/rect/table helpers (0x0800969C..0x0800976C)
void MapLayers_ClearActiveFlags(void);
void MapLayer_SetActive(u32 index, u32 active);
void MapLayer_SaveRects(const struct MapLayer *layer, struct MapRectState *out);
void MapLayer_RestoreRects(struct MapLayer *layer, const struct MapRectState *in);
void Map_SaveRects(const struct MapLayer *layer, struct MapRectState *mainOut, struct MapRectState *linkedOut);
void Map_RestoreRects(struct MapLayer *layer, const struct MapRectState *mainIn, const struct MapRectState *linkedIn);
bool32 Map_UsesHalfBlocks(u32 mapId);

// Heap-backed task helpers (0x0800976C..0x080097B8)
struct Task *Task_CreateWithData(TaskFunc func, u16 dataSize, u16 priority);
void Task_DestroyWithData(struct Task *task);

// Game startup / continue entry points (0x080097B8..0x08009878)
void Game_StartNew(void);
void Game_StartFirstMap(void);
void Game_Continue(void);

#endif // GUARD_GAME_INIT_H
