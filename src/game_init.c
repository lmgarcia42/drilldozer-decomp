#include "game_init.h"

extern void Sub_0802C04C(void);
extern void Sub_0802C16C(void);
extern void Sub_08076330(struct GameState *gs);
extern void Sub_0808D2BC(struct GameState *gs);

// 0x0800969C
void MapLayers_ClearActiveFlags(void)
{
    s32 i;

    for (i = 0; i < MAP_LAYER_COUNT; i++)
        gMapLayers[i].active = 0;
}

// 0x080096C4
void MapLayer_SetActive(u32 index, u32 active)
{
    gMapLayers[index].active = active;
}

// 0x080096E8
void MapLayer_SaveRects(const struct MapLayer *layer, struct MapRectState *out)
{
    out->bounds = layer->bounds;
    out->limits = layer->limits;
}

// 0x080096FC
void MapLayer_RestoreRects(struct MapLayer *layer, const struct MapRectState *in)
{
    layer->bounds = in->bounds;
    layer->limits = in->limits;
}

// 0x08009710
void Map_SaveRects(const struct MapLayer *layer, struct MapRectState *mainOut, struct MapRectState *linkedOut)
{
    MapLayer_SaveRects(layer, mainOut);
    if (layer->linked != NULL)
        MapLayer_SaveRects(layer->linked, linkedOut);
}

// 0x0800972C
void Map_RestoreRects(struct MapLayer *layer, const struct MapRectState *mainIn, const struct MapRectState *linkedIn)
{
    MapLayer_RestoreRects(layer, mainIn);
    if (layer->linked != NULL)
        MapLayer_RestoreRects(layer->linked, linkedIn);
}

// 0x08009748
bool32 Map_UsesHalfBlocks(u32 mapId)
{
    if (gMapTable[mapId].unk20 == 1)
        return TRUE;
    return FALSE;
}

// 0x0800976C
struct Task *Task_CreateWithData(TaskFunc func, u16 dataSize, u16 priority)
{
    void *data = AllocZeroed(dataSize);
    struct Task *task;

    if (data == NULL)
        return NULL;
    task = Task_Create(func, data, priority);
    if (task == NULL)
    {
        Free(data);
        return NULL;
    }
    return task;
}

// 0x080097A0
void Task_DestroyWithData(struct Task *task)
{
    Free(Task_GetArg(task));
    Task_Destroy(task);
}

// 0x080097B8
void Game_StartNew(void)
{
    Sub_0802C04C();
    Sub_0808D2BC(&gGameState);
    Game_Start();
}

// 0x080097D0
void Game_StartFirstMap(void)
{
    gGameState.map = 1;
    gGameState.entrance = ENTRANCE_NONE;
    Game_Start();
}

// 0x080097E8
void Game_Continue(void)
{
    u16 savedUnkA8;
    u8 savedUnk75[32];
    s32 i;

    savedUnkA8 = gGameState.unkA8;
    for (i = 0; i < 32; i++)
        savedUnk75[i] = gGameState.unk75[i];

    Sub_0802C16C();

    if (!GameState_HasClearKey(&gGameState))
        gGameState.energy = (gGameState.energyTanks + 1) * 100;
    else
        gGameState.energy = 1;

    gGameState.unkA8 = savedUnkA8;
    for (i = 0; i < 32; i++)
        gGameState.unk75[i] = savedUnk75[i];

    Sub_0808D2BC(&gGameState);
    Sub_08076330(&gGameState);
    Game_Start();
}
