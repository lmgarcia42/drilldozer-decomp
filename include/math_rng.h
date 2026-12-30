#ifndef GUARD_MATH_RNG_H
#define GUARD_MATH_RNG_H

#include "global.h"

struct Dma0Config
{
    u32 src;
    u32 dst;
    u32 cnt;
};

union OamData
{
    u32 words[2];
    struct {
        u16 attr0;
        u16 attr1;
        u16 attr2;
        u16 affineParam;
    } raw;
    struct {
        u16 attr0;
        u16 attr1;
        u16 tileNum:10;
        u16 priority:2;
        u16 paletteNum:4;
        u16 affineParam;
    } bits;
};

struct SpriteTemplate
{
    u8 shapeSize;
    u8 priority;
    u8 paletteNum;
};

struct Sprite
{
    /* 0x00 */ u8 inUse;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 id;
    /* 0x03 */ u8 priority;
    /* 0x04 */ u8 vramAllocated;
    /* 0x05 */ u8 unk05[0xB];
    /* 0x10 */ u16 tileNum;
    /* 0x12 */ u16 tileCount;
    /* 0x14 */ s16 x;
    /* 0x16 */ s16 y;
    /* 0x18 */ u32 unk18;
    /* 0x1C */ u32 unk1C;
    /* 0x20 */ union OamData oam;
    /* 0x28 */ const void *tiles;
    /* 0x2C */ u32 unk2C;
};

s16 Sin(u16 angle, u16 scale);
s16 Cos(u16 angle, u16 scale);
s16 SinDeg(u16 angle);
s16 CosDeg(u16 angle);
u16 Rng_Next(u32 *seed);
void Rng_Seed(u32 seed);
u32 Rng_GetSeed(void);
u16 Random(void);
u16 CalcCrc16(const u8 *data, u16 size);

void Dma0_Init(const struct Dma0Config *cfg);
void Dma0_SetConfig(const struct Dma0Config *cfg);
void Dma0_SetParam(u8 field, u32 value);
void Dma0_ApplyVBlank(void);
void Dma0_Enable(void);
void Dma0_Disable(void);

void Sprite_ResetPool(void);
void Sprite_ResetOrder(void);
void Sprite_InitAffinePool(u8 mode);
void Sprite_InitSystem(u8 mode);
struct Sprite *Sprite_Alloc(s16 x, s16 y, u8 priority);
struct Sprite *Sprite_Create(const struct SpriteTemplate *tpl, s16 x, s16 y, u8 priority);
struct Sprite *Sprite_CreateWithAnim(const struct SpriteTemplate *tpl, s16 x, s16 y, u8 priority);
struct Sprite *Sprite_CreateDefault(u8 shapeSize);
void Sprite_Clear(struct Sprite *sprite);
void Sprite_SetTileNum(struct Sprite *sprite, u16 tileNum);
u16 Sprite_AllocTiles(struct Sprite *sprite, const void *tiles, u16 tileCount, u16 arg3, u16 arg4);

#endif // GUARD_MATH_RNG_H
