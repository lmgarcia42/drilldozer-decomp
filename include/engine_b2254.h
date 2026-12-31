#ifndef GUARD_ENGINE_B2254_H
#define GUARD_ENGINE_B2254_H

#include "engine_42000.h"
#include "engine_7df58.h"
#include "engine_4804c.h"
#include "engine_60144.h"

// A plug that stays gone once it is broken. Breaking it hurts the enemies tied
// to it and throws out pieces of rubble and sparks.

#define PLUG_FLAG               0x68
#define PLUG_VICTIM_TYPE        0xD9
#define PLUG_VICTIM_DAMAGE      100
#define PLUG_CHUNK_COUNT        9
#define PLUG_CHUNK_SPACING      3

// Phases
enum
{
    PLUG_IDLE,
    PLUG_DRILLED,
    PLUG_BROKEN
};

struct Plug
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ u8 kind;
    /* 0x05 */ u8 group;
};

struct PlugChunkInfo
{
    /* 0x0 */ s32 speedX;
    /* 0x4 */ u16 speedY;
    /* 0x6 */ u8 frame;                         // of 4 tiles
};

struct PlugChunk
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ u8 kind;
    /* 0x08 */ s32 x;                           // 24.8
    /* 0x0C */ s32 y;
    /* 0x10 */ s32 speedX;
    /* 0x14 */ s32 speedY;
    /* 0x18 */ s16 timer;
    /* 0x1A */ u8 blink;
    /* 0x1B */ u8 savedHidden;
    /* 0x1C */ struct SpriteAnimState anim;
};

#define CHUNK_SPRITE_PRIORITY   0x32
#define CHUNK_TILES_SIZE        0x180
#define SPARK_TILES_SIZE        0x20
#define SPARK_LIFETIME          60

extern const u8 gUnk_0841F680[];                            // tiles of the spark
extern const struct AnimCmd *const gUnk_0841F6C0[];         // by Plug.kind
extern const struct AnimCmd gUnk_0841F6C8[];
extern const struct AnimCmd gUnk_0841F6DC[];
extern const struct PlugChunkInfo gUnk_0841F6E8[];          // by PlugChunk.kind
extern const struct EntityTemplate gUnk_0841F730;           // chunk
extern const struct EntityTemplate gUnk_0841F758;           // spark

void Sub_080B2254(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080B22C0(struct Enemy *enemy);
void Sub_080B2384(struct Enemy *enemy);
void Sub_080B23A0(struct Enemy *enemy);
void Sub_080B23AC(struct Enemy *enemy);
u32 Sub_080B23DC(struct Enemy *enemy, const struct DrillHit *hit);
u32 Sub_080B2408(struct Enemy *enemy);
bool32 Sub_080B242C(struct Enemy *enemy);
bool32 Sub_080B2444(struct Entity *entity, void *data);
void Sub_080B24CC(struct Entity *entity, struct PlugChunk *chunk);
void Sub_080B251C(struct Entity *entity, struct PlugChunk *chunk);
void Sub_080B2538(struct Entity *entity, struct PlugChunk *chunk);
void Sub_080B255C(struct Entity *entity, struct PlugChunk *chunk);
struct SpriteObj *Sub_080B257C(struct Entity *entity, struct PlugChunk *chunk);
void Sub_080B25EC(struct Entity *entity, struct PlugChunk *chunk);
bool32 Sub_080B25F8(struct Entity *entity, void *data);
void Sub_080B2684(struct Entity *entity, struct PlugChunk *spark);
void Sub_080B26F4(struct Entity *entity, struct PlugChunk *spark);
void Sub_080B2718(struct Entity *entity, struct PlugChunk *spark);
void Sub_080B2744(struct Entity *entity, struct PlugChunk *spark);
struct SpriteObj *Sub_080B2764(struct Entity *entity, struct PlugChunk *spark);
void Sub_080B27C0(struct Entity *entity, struct PlugChunk *spark);

#endif // GUARD_ENGINE_B2254_H
