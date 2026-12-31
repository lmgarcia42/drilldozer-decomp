#ifndef GUARD_ENGINE_B1850_H
#define GUARD_ENGINE_B1850_H

#include "engine_42000.h"
#include "engine_7df58.h"
#include "engine_4804c.h"

// Three small effects made of particles: a burst that flies apart, a single
// puff, and one or two pieces of falling debris.

#define BURST_PART_COUNT        4
#define BURST_KIND_PUFF         8

#define DEBRIS_PART_COUNT       2

#define FX_SPRITE_PRIORITY      0x1D
#define FX_TILE_NUM             0xCC
#define DEBRIS_SPRITE_PRIORITY  0x1E
#define DEBRIS_TILES_SIZE       0x600
#define DEBRIS_PALETTE          0x21

struct BurstPartInfo
{
    /* 0x0 */ u8 delay;
    /* 0x2 */ s16 x;
    /* 0x4 */ s16 y;
    /* 0x6 */ s16 speedX;
    /* 0x8 */ s16 speedY;
    /* 0xA */ s16 unkA;
};

struct BurstInfo
{
    /* 0x00 */ u8 count;
    /* 0x01 */ u8 moveInterval;
    /* 0x02 */ u8 blink;
    /* 0x03 */ u8 randomDelay;
    /* 0x04 */ struct BurstPartInfo parts[BURST_PART_COUNT];
}; // size 0x34

struct BurstPart
{
    /* 0x00 */ u8 timer;
    /* 0x01 */ u8 delay;
    /* 0x02 */ u8 blinkTimer;
    /* 0x03 */ u8 isActive;
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ struct SpriteObj *sprite;
    /* 0x0C */ struct SpriteAnimState anim;
}; // size 0x14

struct BurstFx
{
    /* 0x00 */ u16 kind;
    /* 0x02 */ u8 count;
    /* 0x03 */ u8 created;
    /* 0x04 */ struct GameState *gs;
    /* 0x08 */ struct BurstPart parts[BURST_PART_COUNT];
};

struct DebrisPart
{
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 isActive;
    /* 0x02 */ u8 unk02[2];
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ struct SpriteObj *sprite;
    /* 0x0C */ struct SpriteAnimState anim;
}; // size 0x14

struct DebrisFx
{
    /* 0x00 */ u8 paletteNum;
    /* 0x02 */ u16 kind;
    /* 0x04 */ u8 count;
    /* 0x05 */ u8 created;
    /* 0x08 */ struct GameState *gs;
    /* 0x0C */ struct DebrisPart parts[DEBRIS_PART_COUNT];
};

extern const struct BurstInfo gUnk_0841E99C[];                      // by kind
extern const struct EntityTemplate gUnk_0841EB3C;
extern const struct EntityTemplate gUnk_0841EB64;
extern const struct SpriteTemplate gUnk_0841EB94;
extern const struct AnimCmd *const gUnk_0841EBE4[];
extern const u8 gUnk_0841EBE8[];                                    // tiles of the debris
extern const struct EntityTemplate gUnk_0841F1E8;
extern const struct SpriteTemplate gUnk_0841F218;
extern const struct MapOffset gUnk_0841F21C[][DEBRIS_PART_COUNT];   // by kind
extern const struct AnimCmd *const gUnk_0841F278[];

void Sub_080B1850(s16 x, s16 y, s32 kind);
const struct EntityTemplate *Sub_080B18A4(void);
const struct EntityTemplate *Sub_080B18AC(void);
bool32 Sub_080B18B4(struct Entity *entity, struct BurstFx *fx);
void Sub_080B19E0(struct Entity *entity, void *data);
void Sub_080B1B80(struct Entity *entity, struct BurstFx *fx);
void Sub_080B1BE4(struct Entity *entity, struct BurstFx *fx);
void Sub_080B1CCC(struct Entity *entity, struct BurstFx *fx);
bool32 Sub_080B1D04(struct Entity *entity, struct BurstPart *puff);
void Sub_080B1D60(struct Entity *entity, void *data);
void Sub_080B1D9C(struct Entity *entity, struct BurstPart *puff);
void Sub_080B1DC0(struct Entity *entity, struct BurstPart *puff);
void Sub_080B1E28(struct Entity *entity, struct BurstPart *puff);
void Sub_080B1E40(s16 x, s16 y, u32 kind);
const struct EntityTemplate *Sub_080B1E74(void);
bool32 Sub_080B1E7C(struct Entity *entity, struct DebrisFx *fx);
void Sub_080B1FC8(struct Entity *entity, void *data);
void Sub_080B2090(struct Entity *entity, struct DebrisFx *fx);
void Sub_080B20F4(struct Entity *entity, struct DebrisFx *fx);
void Sub_080B221C(struct Entity *entity, struct DebrisFx *fx);

#endif // GUARD_ENGINE_B1850_H
