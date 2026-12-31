#ifndef GUARD_ENGINE_B27CC_H
#define GUARD_ENGINE_B27CC_H

#include "engine_42000.h"

// The partner: a room object made of two sprites that scenes move around with
// the functions below. Only one exists at a time.

#define PARTNER_SPRITE_COUNT    2
#define PARTNER_PALETTE_A       0x68
#define PARTNER_PALETTE_B       0x69
#define PARTNER_SHAPE_COUNT     12
#define PARTNER_TILE_COUNT      0x19C

// Phases, index into gUnk_0841F780
enum
{
    PARTNER_WAIT,
    PARTNER_STAND,
    PARTNER_MOVE,
    PARTNER_REMOVE
};

struct Partner
{
    /* 0x00 */ u8 isReady;
    /* 0x01 */ u8 unk01[3];
    /* 0x04 */ u8 priorities[PARTNER_SPRITE_COUNT]; // while suspended
    /* 0x08 */ struct SpriteObj *sprites[PARTNER_SPRITE_COUNT];
    /* 0x10 */ struct SpriteAnimState saved[PARTNER_SPRITE_COUNT];
};

struct PartnerState
{
    /* 0x0 */ bool32 (*update)(struct Enemy *enemy, struct Partner *partner);
    /* 0x4 */ u8 animRight;
    /* 0x5 */ u8 animLeft;
};

struct PartnerSpriteInfo
{
    /* 0x0 */ u8 shapeSize;
    /* 0x1 */ u8 priority;
    /* 0x2 */ u8 paletteId;
    /* 0x4 */ const struct SpriteFrameTiles *tiles;
};

struct ShapeTileCount
{
    /* 0x0 */ u32 shapeSize;
    /* 0x4 */ s32 tileCount;
};

extern struct Enemy *gUnk_0203919C;                         // 0x0203919C

extern const struct PartnerState gUnk_0841F780[];           // by phase
extern const struct PartnerSpriteInfo gUnk_0841F7A0[PARTNER_SPRITE_COUNT];
extern const struct ShapeTileCount gUnk_0841F7C8[PARTNER_SHAPE_COUNT];
extern const struct AnimOffsetCmd gUnk_084AAE1C[PARTNER_SPRITE_COUNT][3];
extern const struct AnimOffsetCmd gUnk_084AAE4C[PARTNER_SPRITE_COUNT][5];
extern const struct AnimOffsetCmd gUnk_084AAE9C[PARTNER_SPRITE_COUNT][3];
extern const struct AnimOffsetCmd gUnk_084AAECC[PARTNER_SPRITE_COUNT][2];

void Sub_080B27CC(struct Enemy *enemy);
struct Enemy *Sub_080B27D8(void);
void Sub_080B27E4(void);
void Sub_080B27F0(struct Enemy *enemy, struct Partner *partner);
void Sub_080B2850(struct Enemy *enemy, struct Partner *partner, bool32 restart);
bool32 Sub_080B2928(struct Enemy *enemy, struct Partner *partner);
bool32 Sub_080B2938(struct Enemy *enemy, struct Partner *partner);
bool32 Sub_080B2944(struct Enemy *enemy, struct Partner *partner);
bool32 Sub_080B2950(struct Enemy *enemy, struct Partner *partner);
u8 Sub_080B295C(void);
void Sub_080B296C(s32 speedX, s32 speedY);
void Sub_080B2988(s32 dx, s32 dy);
void Sub_080B29AC(s32 speedX);
void Sub_080B29C0(s32 speedY);
struct MapOffset Sub_080B29D4(void);
void Sub_080B29E8(s32 x, s32 y);
void Sub_080B2A48(s32 direction);
s8 Sub_080B2A60(void);
void Sub_080B2A74(void);
void Sub_080B2AB8(s32 phase);
u8 Sub_080B2AD0(void);
void Sub_080B2AE0(s32 anim);
u8 Sub_080B2B0C(void);
void Sub_080B2B1C(void);
struct Enemy *Sub_080B2B88(void);
struct SpriteObj *Sub_080B2B94(s32 index);
struct SpriteOam *Sub_080B2BAC(s32 index);
void Sub_080B2BC4(u32 priority);
struct SpriteObj *Sub_080B2BF8(struct Enemy *enemy, const struct SpriteFrameTiles *tiles, u32 shapeSize);
void Sub_080B2C98(struct Enemy *enemy);
void Sub_080B2D24(struct Enemy *enemy);
void Sub_080B2D6C(struct Enemy *enemy);
void Sub_080B2D98(struct Enemy *enemy);
void Sub_080B2DD8(struct Enemy *enemy);

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
bool32 Sub_08012884(u32 paletteId);                         // Free palette

#endif // GUARD_ENGINE_B27CC_H
