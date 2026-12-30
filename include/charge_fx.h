#ifndef GUARD_CHARGE_FX_H
#define GUARD_CHARGE_FX_H

#include "global.h"
#include "math_rng.h"
#include "sprite_core.h"

// Short-lived sprite effects attached to another sprite: a shrinking ring, a
// fireball, a spark and a spinning projectile. The boot-time Game Boy Player
// logo screen follows them in ROM.

struct Entity;

typedef bool32 (*EntityInitFunc)(struct Entity *entity, void *data);
typedef void (*EntityFunc)(struct Entity *entity, void *data);

struct EntityTemplate
{
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 id;
    /* 0x08 */ u32 dataSize;
    /* 0x0C */ u32 unk0C;
    /* 0x10 */ u32 unk10;
    /* 0x14 */ EntityInitFunc init;
    /* 0x18 */ EntityFunc update;
    /* 0x1C */ EntityFunc suspend; // saves the sprite state and frees the sprite
    /* 0x20 */ EntityFunc resume;  // recreates the sprite from the saved state
    /* 0x24 */ EntityFunc destroy;
}; // size 0x28

struct Entity
{
    /* 0x00 */ u32 flags;
    /* 0x04 */ u32 id;
    /* 0x08 */ u32 unk08;
    /* 0x0C */ u32 state; // ENTITY_STATE_*
    /* 0x10 */ s32 x;
    /* 0x14 */ s32 y;
    /* 0x18 */ u32 paletteNum;
    /* 0x1C */ u32 unk1C;
    /* 0x20 */ u32 unk20;
    /* 0x24 */ u32 unk24;
    /* 0x28 */ u8 data[0x80];
    /* 0xA8 */ EntityInitFunc init;
    /* 0xAC */ EntityFunc update;
    /* 0xB0 */ EntityFunc suspend;
    /* 0xB4 */ EntityFunc resume;
    /* 0xB8 */ EntityFunc destroy;
};

#define ENTITY_STATE_FINISHED 1

struct EntitySpriteTemplate
{
    /* 0x0 */ u16 tileCount;
    /* 0x4 */ const struct SpriteFrameTiles *tiles;
    /* 0x8 */ struct SpriteTemplate sprite;
};

// Entity data of the ring and the fireball
struct ChargeFx
{
    /* 0x00 */ u8 paletteNum;
    /* 0x04 */ struct SpriteObj *owner;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ struct SpriteObj *sprite;
    /* 0x10 */ struct SpriteAnimState anim;
}; // size 0x18

struct SparkFx
{
    /* 0x00 */ u8 side; // 1: right of the owner
    /* 0x01 */ u8 paletteNum;
    /* 0x04 */ struct SpriteObj *owner;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ struct SpriteObj *sprite;
    /* 0x10 */ struct SpriteAnimState anim;
}; // size 0x18

struct SpinFx
{
    /* 0x00 */ struct SpriteObj *owner;
    /* 0x04 */ s8 direction; // 2: moves right
    /* 0x05 */ u8 paletteNum;
    /* 0x06 */ u8 timer;
    /* 0x07 */ u8 matrixNum;
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ struct SpriteObj *sprite;
    /* 0x10 */ struct SpriteAnimState anim;
    /* 0x18 */ struct SpriteAffineState affine;
    /* 0x24 */ const struct SpriteFrameTiles *tiles;
}; // size 0x28

struct ChargeFxTiles
{
    u16 ring;
    u16 fireball;
};

struct SparkFxTiles
{
    u16 spark;
};

extern struct ChargeFxTiles *gChargeFxTiles; // 0x020391BC
extern struct SparkFxTiles *gSparkFxTiles;   // 0x020391C0

extern const u8 gSparkFxGfx[];               // 0x0844C030
extern const u8 gFireballFxGfx[];            // 0x0844C330
extern const u8 gRingFxGfx[];                // 0x0844CB30
extern const u16 gGbpLogoPalette[];          // 0x0844D4B8
extern const u8 gGbpLogoTiles[];             // 0x0844D6B8
extern const u16 gGbpLogoTilemap[];          // 0x084516B8

bool32 ChargeFx_AllocTiles(void);
void ChargeFx_ReloadTiles(void);
bool32 ChargeFx_FreeTiles(void);
u16 ChargeFx_GetFireballTile(void);
u16 ChargeFx_GetRingTile(void);

void RingFx_Create(u16 x, u16 y, struct SpriteObj *owner, u8 paletteNum);
bool32 RingFx_Init(struct Entity *entity, void *data);
void RingFx_Update(struct Entity *entity, void *data);
void RingFx_Suspend(struct Entity *entity, void *data);
void RingFx_Resume(struct Entity *entity, void *data);
void RingFx_Destroy(struct Entity *entity, void *data);
const struct EntityTemplate *RingFx_GetTemplate(void);

void FireballFx_Create(u16 x, u16 y, struct SpriteObj *owner, u8 paletteNum);
bool32 FireballFx_Init(struct Entity *entity, void *data);
void FireballFx_Update(struct Entity *entity, void *data);
void FireballFx_Suspend(struct Entity *entity, void *data);
void FireballFx_Resume(struct Entity *entity, void *data);
void FireballFx_Destroy(struct Entity *entity, void *data);
const struct EntityTemplate *FireballFx_GetTemplate(void);

bool32 SparkFx_AllocTiles(void);
bool32 SparkFx_FreeTiles(void);
u16 SparkFx_GetTile(void);
void SparkFx_ReloadTiles(void);
struct Entity *SparkFx_Create(u16 x, u16 y, struct SpriteObj *owner, u8 paletteNum, u8 side);
bool32 SparkFx_Init(struct Entity *entity, void *data);
void SparkFx_Update(struct Entity *entity, void *data);
void SparkFx_Suspend(struct Entity *entity, void *data);
void SparkFx_Resume(struct Entity *entity, void *data);
void SparkFx_Destroy(struct Entity *entity, void *data);
const struct EntityTemplate *SparkFx_GetTemplate(void);

struct Entity *SpinFx_Create(u16 x, u16 y, struct SpriteObj *owner, u8 paletteNum, u8 direction, const struct SpriteFrameTiles *tiles);
bool32 SpinFx_Init(struct Entity *entity, void *data);
void SpinFx_Update(struct Entity *entity, void *data);
void SpinFx_Suspend(struct Entity *entity, void *data);
void SpinFx_Resume(struct Entity *entity, void *data);
void SpinFx_Destroy(struct Entity *entity, void *data);
const struct EntityTemplate *SpinFx_GetTemplate(void);

u32 Sub_080C2B94(void); // Game Boy Player logo screen; TRUE if a GBP was detected

#endif // GUARD_CHARGE_FX_H
