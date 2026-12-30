#include "map_break_tiles.h"

#define CPU_SET_16BIT     0x00000000
#define CPU_SET_SRC_FIXED 0x01000000

extern void CpuSet(const void *src, void *dest, u32 control);
extern s32 Mod(s32 num, s32 denom);
extern s32 Sub_08015D54(struct MapLayer *layer, u32 position);

// 0x08008DFC
u32 MapBlock_GetBreakTiles(struct MapLayer *layer, u16 position, u16 *out)
{
    u16 fillVal;
    u8 blockId;
    s32 durability;
    s32 maxDurability;
    s32 stage;
    u32 linkedBlock;
    s32 i;

    blockId = MapBlock_GetId(position);
    durability = MapBlock_GetDurability(position);
    maxDurability = gBlockDurability[layer->map->attributes[position]];
    linkedBlock = Sub_08015D54(layer->linked, position);

    if (durability == 0)
    {
        fillVal = 0;
        CpuSet(&fillVal, out, CPU_SET_16BIT | CPU_SET_SRC_FIXED | 4);
        return 0;
    }

    if ((linkedBlock & MAP_ALT_BLOCK) == 0)
    {
        s32 base;

        stage = (durability != maxDurability);
        if (gBlockProps[blockId].type == 1)
        {
            if (linkedBlock & 1)
                base = linkedBlock - 1;
            else
                base = linkedBlock;
        }
        else
        {
            if (Mod(linkedBlock, 4) == 0)
                base = linkedBlock;
            else
                base = linkedBlock - 2;
        }

        if (gBlockProps[blockId].type == 1)
        {
            if (stage == 0)
                out[0] = base;
            else
                out[0] = base + 1;
        }
        else
        {
            if (stage == 1)
                base += 2;
            out[0] = base;
            out[1] = base + 1;
            out[2] = base + 8;
            out[3] = base + 9;
        }
    }
    else
    {
        if (durability == maxDurability)
            stage = 0;
        else if (durability <= maxDurability / 4)
            stage = 2;
        else
            stage = 1;

        fillVal = MAP_ALT_BLOCK;
        CpuSet(&fillVal, out, CPU_SET_16BIT | CPU_SET_SRC_FIXED | 4);

        if ((linkedBlock ^ MAP_ALT_BLOCK) == gUnk_082211CC[0])
        {
            for (i = 0; i < 4; i++)
                out[i] += gUnk_082211CC[i];
        }
        else if ((linkedBlock ^ MAP_ALT_BLOCK) == gUnk_082211E4[0])
        {
            for (i = 0; i < 4; i++)
                out[i] += gUnk_082211E4[i];
        }
        else
        {
            switch (blockId)
            {
            case 8:
            case 9:
            case 10:
                out[0] += gUnk_08221154[stage];
                break;
            case 23:
            case 24:
            case 25:
                out[0] += gUnk_0822115C[stage];
                break;
            case 38:
            case 39:
            case 40:
                out[0] += gUnk_08221164[stage];
                break;
            case 11:
            case 15:
            case 57:
            case 61:
            case 65:
                for (i = 0; i < 4; i++)
                    out[i] += gUnk_0822116C[stage][i];
                break;
            case 19:
                for (i = 0; i < 4; i++)
                    out[i] += gUnk_08221184[stage][i];
                break;
            case 26:
            case 30:
            case 34:
                for (i = 0; i < 4; i++)
                    out[i] += gUnk_0822119C[stage][i];
                break;
            default:
                for (i = 0; i < 4; i++)
                    out[i] += gUnk_082211B4[stage][i];
                break;
            }
        }
    }

    return durability;
}
