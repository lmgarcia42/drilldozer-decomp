#include "math_rng.h"

#define REG_ADDR_DMA0 (REG_BASE + 0xB0)

#define DMA_REPEAT     (1 << 9)
#define DMA_DREQ_ON    (1 << 11)
#define DMA_START_MASK (3 << 12)
#define DMA_ENABLE     (1 << 15)

#define DmaStop0()                                                  \
{                                                                   \
    vu16 *dmaRegs = (vu16 *)REG_ADDR_DMA0;                          \
    dmaRegs[5] &= ~(DMA_START_MASK | DMA_DREQ_ON | DMA_REPEAT);     \
    dmaRegs[5] &= ~DMA_ENABLE;                                      \
    dmaRegs[5];                                                     \
}

#define DmaSet0(src, dest, control)                                 \
{                                                                   \
    vu32 *dmaRegs = (vu32 *)REG_ADDR_DMA0;                          \
    dmaRegs[0] = (vu32)(src);                                       \
    dmaRegs[1] = (vu32)(dest);                                      \
    dmaRegs[2] = (vu32)(control);                                   \
    dmaRegs[2];                                                     \
}

extern u32 gRngValue;
extern struct Dma0Config gDma0Config;
extern u8 gDma0State;

extern struct Sprite gSprites[128];
extern u8 gSpriteOrder[128];
extern s32 gSpriteAffineSlots[32];
extern u32 gSpriteUnk_020239C8;
extern u32 gSpriteAffineTablePtr;

extern const s16 gSinTable[128];
extern const u16 gSinDegTable[180];
extern const u32 gSpriteAffineTableA[];
extern const u8 gSpriteAffineReservedCount[];
extern const struct Sprite gDefaultSprite;
extern const union OamData gSpriteOamTemplates[];
extern const u32 gSpriteAnimFuncs[];

void Sub_08002AB8(void);
u16 Sub_080065D0(u16 arg0, u16 arg1, u16 arg2);
void Sub_080066B8(u16 tileNum, u16 tileCount);
void Sub_08006724(u32 arg0, u32 arg1);
void Sub_0800686C(void);

s16 Sin(u16 angle, u16 scale)
{
    u16 idx = angle & 0x7F;
    u32 neg = (angle >> 7) & 1;
    s32 val = gSinTable[idx];

    val *= scale;
    val >>= 8;
    if (neg)
        return -val;
    else
        return val;
}

s16 Cos(u16 angle, u16 scale)
{
    return Sin(angle + 64, scale);
}

s16 SinDeg(u16 angle)
{
    u16 idx = angle % 180u;
    u32 neg = (angle / 180u) & 1;
    s16 val = gSinDegTable[idx];

    if (neg)
        return -val;
    else
        return val;
}

s16 CosDeg(u16 angle)
{
    return SinDeg(angle + 90);
}

u16 Rng_Next(u32 *seed)
{
    *seed = *seed * 1103515245 + 12345;
    return *seed >> 16;
}

void Rng_Seed(u32 seed)
{
    gRngValue = seed;
}

u32 Rng_GetSeed(void)
{
    return gRngValue;
}

u16 Random(void)
{
    return Rng_Next(&gRngValue);
}

u16 CalcCrc16(const u8 *data, u16 size)
{
    u16 i, j;
    u16 crc = 0x1121;

    for (i = 0; i < size; i++)
    {
        crc ^= data[i];
        for (j = 0; j < 8; j++)
        {
            if (crc & 1)
                crc = (crc >> 1) ^ 0x8408;
            else
                crc >>= 1;
        }
    }
    return ~crc;
}

void Dma0_Init(const struct Dma0Config *cfg)
{
    DmaStop0();
    gDma0State = 0;
    Dma0_SetConfig(cfg);
}

void Dma0_SetConfig(const struct Dma0Config *cfg)
{
    gDma0Config.src = cfg->src;
    gDma0Config.dst = cfg->dst;
    gDma0Config.cnt = cfg->cnt;
}

void Dma0_SetParam(u8 field, u32 value)
{
    switch (field)
    {
    case 0:
        gDma0Config.src = value;
        break;
    case 1:
        gDma0Config.dst = value;
        break;
    case 2:
        gDma0Config.cnt = value;
        break;
    }
}

void Dma0_ApplyVBlank(void)
{
    if (gDma0State == 1)
    {
        DmaStop0();
        DmaSet0(gDma0Config.src, gDma0Config.dst, gDma0Config.cnt);
    }
    else if (gDma0State == 2)
    {
        DmaStop0();
        gDma0State = 0;
    }
}

void Dma0_Enable(void)
{
    gDma0State = 1;
}

void Dma0_Disable(void)
{
    gDma0State = 2;
}

void Sprite_ResetPool(void)
{
    u32 i;
    struct Sprite *ptr;

    for (i = 0, ptr = gSprites; i < 128; i++)
        *ptr++ = gDefaultSprite;
}

void Sprite_ResetOrder(void)
{
    u32 i;
    u8 *ptr;

    for (i = 0, ptr = gSpriteOrder; i < 128; i++)
        *ptr++ = i;
}

void Sprite_InitAffinePool(u8 mode)
{
    u32 i = 0;
    s32 *ptr = gSpriteAffineSlots;

    gSpriteAffineTablePtr = gSpriteAffineTableA[mode];
    mode = gSpriteAffineReservedCount[mode];
    while (i < mode)
    {
        i++;
        *ptr++ = -1;
    }
    do
    {
        *ptr++ = 0;
        i++;
    } while (i < 32);
}

void Sprite_InitSystem(u8 mode)
{
    gSpriteUnk_020239C8 = 0;
    Sub_08002AB8();
    Sprite_ResetPool();
    Sprite_ResetOrder();
    Sprite_InitAffinePool(mode);
    Sub_08006724(0, 0);
    Sub_0800686C();
}

struct Sprite *Sprite_Alloc(s16 x, s16 y, u8 priority)
{
    u32 i = 0;
    u32 j = 127;
    struct Sprite *front = &gSprites[0];
    struct Sprite *back = &gSprites[127];

    do
    {
        if (front->inUse == 0)
        {
            front->inUse++;
            front->id = i;
            front->priority = priority;
            front->x = x;
            front->y = y;
            return front;
        }
        if (back->inUse == 0)
        {
            back->inUse++;
            back->id = j;
            back->priority = priority;
            back->x = x;
            back->y = y;
            return back;
        }
        front++;
        back--;
        i++;
        j--;
    } while (i < j);
    return NULL;
}

struct Sprite *Sprite_Create(const struct SpriteTemplate *tpl, s16 x, s16 y, u8 priority)
{
    struct Sprite *sprite = Sprite_Alloc(x, y, priority);

    if (sprite != NULL)
    {
        sprite->oam = gSpriteOamTemplates[tpl->shapeSize];
        sprite->oam.raw.attr2 = (tpl->priority << 10) | (tpl->paletteNum << 12);
    }
    return sprite;
}

struct Sprite *Sprite_CreateWithAnim(const struct SpriteTemplate *tpl, s16 x, s16 y, u8 priority)
{
    struct Sprite *sprite = Sprite_Alloc(x, y, priority);

    if (sprite != NULL)
    {
        sprite->oam = gSpriteOamTemplates[tpl->shapeSize];
        sprite->oam.raw.attr2 = (tpl->priority << 10) | (tpl->paletteNum << 12);
        sprite->unk1C = gSpriteAnimFuncs[tpl->shapeSize];
    }
    return sprite;
}

struct Sprite *Sprite_CreateDefault(u8 shapeSize)
{
    struct Sprite *sprite = Sprite_Alloc(0, 0, 0);

    if (sprite != NULL)
        sprite->oam = gSpriteOamTemplates[shapeSize];
    return sprite;
}

void Sprite_Clear(struct Sprite *sprite)
{
    *sprite = gDefaultSprite;
}

void Sprite_SetTileNum(struct Sprite *sprite, u16 tileNum)
{
    sprite->oam.bits.tileNum = tileNum;
    sprite->tileNum = tileNum;
}

u16 Sprite_AllocTiles(struct Sprite *sprite, const void *tiles, u16 tileCount, u16 arg3, u16 arg4)
{
    u16 tileNum;

    if (sprite->vramAllocated == 1)
        Sub_080066B8(sprite->tileNum, sprite->tileCount);
    tileNum = Sub_080065D0(arg3, arg4, tileCount);
    if (tileNum != 0x400)
    {
        sprite->oam.bits.tileNum = tileNum;
        sprite->tileNum = tileNum;
        sprite->tileCount = tileCount;
        sprite->vramAllocated = 1;
        sprite->tiles = tiles;
    }
    return tileNum;
}
