#include "engine_1d174.h"
#include "player_ctrl.h"

extern void *memset(void *dst, int value, unsigned long size);
extern u16 Sub_08015EDC(struct MapLayer *layer, s16 x, s16 y);      // Pixel to block position
extern u16 Sub_08015F84(struct MapLayer *layer);                    // Blocks per row
extern const struct BlockProperty gBlockProps[];                    // 0x0810182C

#define DRILL_SIDE_NONE  2

#define IS_PART_OF(info, pos)                                       \
    ((pos) == (info)->positions[0] || (pos) == (info)->positions[1] \
  || (pos) == (info)->positions[2] || (pos) == (info)->positions[3])

// 0x0801D174
void Sub_0801D174(void)
{
    s32 i;

    for (i = 0; i < DRILLED_BLOCK_COUNT; i++)
        Sub_0801D194(&gDrilledBlocks[i]);
}

// 0x0801D194
void Sub_0801D194(struct DrilledBlock *block)
{
    block->position = DRILLED_BLOCK_NONE;
}

// 0x0801D1A0 (list a block, FALSE when it was already hit with this power)
bool32 Sub_0801D1A0(struct GameState *gs, struct BlockBreakInfo *info, u8 a2, u8 a3)
{
    s32 index = Sub_0801D2E0(gs, info);

    if (index == DRILLED_BLOCK_NONE)
    {
        index = Sub_0801D424(gs, info->positions[0], a2, a3);
        if (index != DRILLED_BLOCK_NONE)
            return TRUE;
    }
    return FALSE;
}

// 0x0801D1E4 (unlist a block)
bool32 Sub_0801D1E4(struct BlockBreakInfo *info)
{
    s32 i;

    if (!info->isLarge)
    {
        for (i = 0; i < DRILLED_BLOCK_COUNT; i++)
        {
            if (gDrilledBlocks[i].position == info->positions[0])
            {
                Sub_0801D194(&gDrilledBlocks[i]);
                return TRUE;
            }
        }
    }
    else
    {
        for (i = 0; i < DRILLED_BLOCK_COUNT; i++)
        {
            if (IS_PART_OF(info, gDrilledBlocks[i].position))
            {
                Sub_0801D194(&gDrilledBlocks[i]);
                return TRUE;
            }
        }
    }
    return FALSE;
}

// 0x0801D24C (forget every block once the drill stops)
void Sub_0801D24C(struct GameState *gs)
{
    s32 i;

    if (Sub_080175A8(gs) == DRILL_SIDE_NONE)
    {
        for (i = 0; i < DRILLED_BLOCK_COUNT; i++)
            Sub_0801D194(&gDrilledBlocks[i]);
    }
}

// 0x0801D274 (can the drill break this block in this gear and direction)
bool32 Sub_0801D274(s32 blockId, s32 gear, s32 dir)
{
    s32 blockDir;

    if (Sub_080165BC(blockId) == TRUE)
        return FALSE;

    blockDir = Sub_080165D0(blockId);
    if (blockDir != -1)
    {
        if (dir == blockDir)
            return TRUE;
        return FALSE;
    }
    if (gear == 2)
        return TRUE;
    if (blockId >= 57 && blockId <= 68)
        return TRUE;
    if (gear == 1)
    {
        if (blockId > 37)
            return FALSE;
        return TRUE;
    }
    if (blockId > 22)
        return FALSE;
    return TRUE;
}

// 0x0801D2C0
bool32 Sub_0801D2C0(struct BlockBreakInfo *info, s32 gear, s32 dir)
{
    return Sub_0801D274(MapBlock_GetId(info->positions[0]), gear, dir);
}

// 0x0801D2E0 (index of a block listed with the current power; drops outdated entries)
s32 Sub_0801D2E0(struct GameState *gs, struct BlockBreakInfo *info)
{
    s32 power = Sub_080176D8(gs);
    s32 i;

    if (!info->isLarge)
    {
        for (i = 0; i < DRILLED_BLOCK_COUNT; i++)
        {
            if (gDrilledBlocks[i].position == info->positions[0])
            {
                if (power != gDrilledBlocks[i].power)
                {
                    Sub_0801D194(&gDrilledBlocks[i]);
                    return DRILLED_BLOCK_NONE;
                }
                return i;
            }
        }
    }
    else
    {
        for (i = 0; i < DRILLED_BLOCK_COUNT; i++)
        {
            if (IS_PART_OF(info, gDrilledBlocks[i].position))
            {
                if (power != gDrilledBlocks[i].power)
                {
                    Sub_0801D194(&gDrilledBlocks[i]);
                    return DRILLED_BLOCK_NONE;
                }
                return i;
            }
        }
    }
    return DRILLED_BLOCK_NONE;
}

// 0x0801D364 (find the breakable block at a pixel)
bool32 Sub_0801D364(struct MapLayer *layer, s16 x, s16 y, struct BlockBreakInfo *info)
{
    u16 position = Sub_08015EDC(layer, x, y);
    u8 blockId = MapBlock_GetId(position);
    u16 width = Sub_08015F84(layer);
    s32 type = gBlockProps[blockId].type;

    if (type == 0)
    {
        memset(info, 0, sizeof(*info));
        return FALSE;
    }

    if (type == 1)
    {
        info->positions[0] = position;
        info->isLarge = FALSE;
    }
    else if (type == 2)     // top left part
    {
        info->positions[0] = position;
        info->positions[1] = position + 1;
        info->positions[2] = position + width;
        info->positions[3] = position + width + 1;
        info->isLarge = TRUE;
    }
    else if (type == 3)     // top right part
    {
        info->positions[0] = position - 1;
        info->positions[1] = position;
        info->positions[2] = position + width - 1;
        info->positions[3] = position + width;
        info->isLarge = TRUE;
    }
    else if (type == 4)     // bottom left part
    {
        info->positions[0] = position - width;
        info->positions[1] = position - width + 1;
        info->positions[2] = position;
        info->positions[3] = position + 1;
        info->isLarge = TRUE;
    }
    else                    // bottom right part
    {
        register s32 above asm("r0") = position - width;    // FAKEMATCH

        info->positions[0] = above - 1;
        info->positions[1] = above;
        info->positions[2] = position - 1;
        info->positions[3] = position;
        info->isLarge = TRUE;
    }
    return TRUE;
}

// 0x0801D424 (list a block in the first free slot)
s32 Sub_0801D424(struct GameState *gs, u16 position, u8 a2, u8 a3)
{
    s32 power = Sub_080176D8(gs);
    s32 i;

    for (i = 0; i < DRILLED_BLOCK_COUNT; i++)
    {
        if (gDrilledBlocks[i].position == DRILLED_BLOCK_NONE)
        {
            gDrilledBlocks[i].position = position;
            gDrilledBlocks[i].power = power;
            return i;
        }
    }
    return DRILLED_BLOCK_NONE;
}
