#ifndef GUARD_ENGINE_4CEDC_H
#define GUARD_ENGINE_4CEDC_H

#include "engine_42000.h"
#include "charge_fx.h"

// Explosion effects and the pair of sparks that spirals out of a point.

// Low byte of an explosion's parameter: frames to wait. High byte: its kind.
#define EXPLOSION_PARAM(kind, delay) (((kind) << 8) | (delay))

// Entity data of an explosion
struct Explosion
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ u8 kind;
    /* 0x5 */ u8 oamPriority;
    /* 0x6 */ s16 delay;
    /* 0x8 */ struct SpriteAnimState savedAnim;
};

#define SPARK_COUNT 2

// Work area of the sparks (type 278)
struct SparkPair
{
    /* 0x00 */ struct SpriteObj *sprites[SPARK_COUNT];
    /* 0x08 */ struct SpriteAnimState savedAnims[SPARK_COUNT];
    /* 0x18 */ u16 radius;                      // 8.8
    /* 0x1A */ u16 angle;                       // 8.8
};

extern const struct EnemyClass gUnk_08233428;               // 0x08233428
extern const struct SpriteFrameTiles gUnk_082EE8B0[];       // 0x082EE8B0
extern const struct AnimCmd *const gUnk_082EE960[];         // 0x082EE960  By kind
extern const struct SpriteTemplate gUnk_082EE970[];         // 0x082EE970  By kind
extern const u16 gUnk_082EE980[];                           // 0x082EE980  Fixed tiles by kind, or TILES_ALLOCATED
extern const struct EntityTemplate gUnk_082EE988;           // 0x082EE988
extern const struct AnimCmd gUnk_082EE9B0[];                // 0x082EE9B0
extern const struct SpriteTemplate gUnk_082EE9D0;           // 0x082EE9D0

// Explosions
struct Entity *Sub_0804CEDC(struct GameState *gs, const struct MapOffset *pos, s32 kind, s32 delay);
void Sub_0804CF08(struct Entity *entity, s32 oamPriority);
bool32 Sub_0804CF30(void);
bool32 Sub_0804CF4C(struct Entity *entity, struct Explosion *explosion);
void Sub_0804CF84(struct Entity *entity, struct Explosion *explosion);
void Sub_0804CFC0(struct Entity *entity, struct Explosion *explosion);
void Sub_0804CFDC(struct Entity *entity, void *data);
void Sub_0804D014(struct Entity *entity, struct Explosion *explosion);
bool32 Sub_0804D020(struct Entity *entity, struct Explosion *explosion, s32 start);
void Sub_0804D114(struct Entity *entity, struct Explosion *explosion);
void Sub_0804D130(struct Entity *entity, struct Explosion *explosion);
void Sub_0804D194(struct Entity *entity, struct Explosion *explosion, s32 applyOnly);
void Sub_0804D1C8(struct GameState *gs, const struct MapOffset *pos);

// Sparks
void Sub_0804D238(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0804D2A4(struct Enemy *enemy);
void Sub_0804D300(struct Enemy *enemy);
void Sub_0804D31C(struct Enemy *enemy);
void Sub_0804D344(struct Enemy *enemy);
void Sub_0804D3A8(struct Enemy *enemy, struct SparkPair *sparks);
struct SpriteObj *Sub_0804D418(struct Enemy *enemy);

#endif // GUARD_ENGINE_4CEDC_H
