#ifndef GUARD_ENGINE_9CA2C_H
#define GUARD_ENGINE_9CA2C_H

#include "engine_42000.h"
#include "engine_7df58.h"

// Boss made of a core and a hand that hangs on a chain. This part has the
// core and the sprites the cores of several bosses are made of.

#define CHAIN_LINK_COUNT    13
#define CHAIN_POINT_COUNT   14
#define CHAIN_TILES_COUNT   4
#define CORE_PART_COUNT     2
#define SPARK_COUNT         10

// Results of the phase functions of the core
enum
{
    CORE_PHASE_INTRO,           // indices into gUnk_083F3D18
    CORE_PHASE_IDLE,
    CORE_PHASE_HIT,
    CORE_PHASE_KILLED,
    CORE_CONTINUE,
    CORE_DELETE
};

// ChainBoss.glow
enum
{
    GLOW_OFF,
    GLOW_FADE,
    GLOW_PULSE
};

struct ChainBoss
{
    /* 0x000 */ struct GameState *gs;
    /* 0x004 */ struct SpriteObj *links[CHAIN_LINK_COUNT];
    /* 0x038 */ s16 linkX[CHAIN_POINT_COUNT];   // first one: the hand
    /* 0x054 */ s16 linkY[CHAIN_POINT_COUNT];
    /* 0x070 */ u8 unk070[0x1E];
    /* 0x08E */ s16 unk08E[CHAIN_POINT_COUNT];
    /* 0x0AA */ s16 unk0AA[CHAIN_POINT_COUNT];
    /* 0x0C6 */ u8 unk0C6[0xA];
    /* 0x0D0 */ struct Enemy *core;
    /* 0x0D4 */ struct Enemy *hand;
    /* 0x0D8 */ struct MapOffset center;
    /* 0x0DC */ struct MapOffset unk0DC;
    /* 0x0E0 */ struct MapOffset corePos;
    /* 0x0E4 */ struct MapOffset handPos;
    /* 0x0E8 */ s16 floorY;
    /* 0x0EA */ s8 phase;                       // index into gUnk_083F3EFC
    /* 0x0EB */ s8 step;
    /* 0x0EC */ s16 timer;
    /* 0x0EE */ s8 glowLevel;
    /* 0x0EF */ s8 glowSpeed;
    /* 0x0F0 */ s8 glow;                        // GLOW_*
    /* 0x0F1 */ s8 startCore;                   // signals between the boss and its parts
    /* 0x0F2 */ s8 startHand;
    /* 0x0F3 */ s8 coreIsReady;
    /* 0x0F4 */ s8 handIsReady;
    /* 0x0F5 */ u8 unk0F5[0x801];
    /* 0x8F6 */ u16 chainTiles[CHAIN_TILES_COUNT];
    /* 0x8FE */ u8 unk8FE[2];
    /* 0x900 */ u8 handHitFloor;
    /* 0x901 */ s8 shade;
    /* 0x902 */ s8 shadeTimer;
    /* 0x903 */ u8 skipsIntro;
    /* 0x904 */ u8 introSkipped;
    /* 0x905 */ u8 canSkipIntro;
};

// Sprites of a core
struct CoreSpriteSet
{
    /* 0x00 */ struct SpriteObj *core;
    /* 0x04 */ struct SpriteObj *ring;          // expands when the core is hit
    /* 0x08 */ struct SpriteObj *parts[CORE_PART_COUNT];
    /* 0x10 */ struct MapOffset ringPos;
    /* 0x14 */ s8 direction;                    // of the parts, index into gUnk_083F3C98
    /* 0x15 */ u8 anim;                         // index into gUnk_083F3BF8
    /* 0x16 */ u8 showsRing;
    /* 0x17 */ u8 showsParts;
    /* 0x18 */ u8 hidden;
    /* 0x19 */ u8 isScaled;
    /* 0x1A */ s8 shake;
    /* 0x1B */ u8 shakeAxis;                    // 0: none, 1: x, 2: y
    /* 0x1C */ struct SpriteAffineState coreAffine;
    /* 0x28 */ struct SpriteAffineState ringAffine;
    /* 0x34 */ struct SpriteAnimState partAnim;
};

struct CorePartPlace
{
    /* 0x0 */ s8 x;
    /* 0x1 */ s8 y;
    /* 0x2 */ u8 hFlip;
    /* 0x3 */ u8 vFlip;
};

struct ChainBossCore
{
    /* 0x00 */ struct ChainBoss *boss;
    /* 0x04 */ struct CoreSpriteSet sprites;
    /* 0x40 */ struct MapOffset cameraOffset;
    /* 0x44 */ u8 holdsCamera;
    /* 0x45 */ u8 hpBar;
    /* 0x46 */ s16 invincible;                  // frames
    /* 0x48 */ u16 angleX;                      // 8.8
    /* 0x4A */ u16 angleY;
    /* 0x4C */ u16 angleSpeedX;
    /* 0x4E */ u16 angleSpeedY;
    /* 0x50 */ s16 grabHitPoints;               // when the player grabbed the core
    /* 0x52 */ u8 isGrabbed;
    /* 0x53 */ u8 side;
    /* 0x54 */ u8 flash;
    /* 0x55 */ u8 isDrilled:1;
               u8 hidden:1;
               u8 isUntouchable:1;
    /* 0x56 */ u8 savedPriority;
    /* 0x57 */ u8 introSkipped;
    /* 0x58 */ u8 movesCamera;
};

struct CoreSparkParams
{
    /* 0x0 */ u8 kind;
    /* 0x1 */ u8 delay;
    /* 0x2 */ u8 angle;
    /* 0x4 */ u16 speed;                        // 8.8
};

struct CoreSparkFx
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct CoreSparkParams params;
    /* 0x0C */ struct MapOffset start;
    /* 0x10 */ u32 distance;                    // 24.8
    /* 0x14 */ u32 drag;
    /* 0x18 */ u16 timer;
};

struct CoreSparkTiles
{
    /* 0x0 */ u16 tileNums[2];
    /* 0x4 */ u8 userCount;
};

typedef u32 (*CorePhaseFunc)(struct Enemy *enemy, struct ChainBossCore *work);

extern struct CoreSparkTiles gUnk_0203917C;                     // 0x0203917C
extern const struct SpriteFrameTiles gUnk_083F3B88[];       // core
extern const struct SpriteFrameTiles gUnk_083F3BA8[];       // ring
extern const struct SpriteFrameTiles gUnk_083F3BB0[];       // parts
extern const struct AnimCmd gUnk_083F3BD0[];
extern const struct AnimCmd *const gUnk_083F3BF8[4];
extern const struct AffineAnimCmd gUnk_083F3C08[];
extern const struct AffineAnimCmd gUnk_083F3C30[][2];       // by CoreSpriteSet.anim
extern const struct AnimCmd gUnk_083F3C78[];
extern const struct AffineAnimCmd gUnk_083F3C80[];
extern const struct CorePartPlace gUnk_083F3C98[][CORE_PART_COUNT];
extern const struct AnimCmd gUnk_083F3CB8[];
extern const struct EntityTemplate gUnk_083F3CF0;           // spark
extern const CorePhaseFunc gUnk_083F3D18[];
extern const u8 gUnk_083F0530[];                            // tiles of the sparks

// Core
void Sub_0809CA2C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0809CA60(struct Enemy *enemy);
u32 Sub_0809CBA0(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_0809CBA4(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_0809CC34(struct Enemy *enemy, struct DrillHit *hit);
void Sub_0809CCBC(struct Enemy *enemy);
void Sub_0809CCC8(struct Enemy *enemy);
void Sub_0809CCEC(struct Enemy *enemy);
u32 Sub_0809CD48(struct Enemy *enemy, struct ChainBossCore *work);
u32 Sub_0809D0AC(struct Enemy *enemy, struct ChainBossCore *work);
u32 Sub_0809D0B0(struct Enemy *enemy, struct ChainBossCore *work);
u32 Sub_0809D15C(struct Enemy *enemy, struct ChainBossCore *work);
void Sub_0809D230(struct Enemy *enemy, struct ChainBossCore *work, u32 phase);

// Sprites of a core
void Sub_0809D244(struct CoreSpriteSet *set, const struct MapOffset *pos, u32 priority, u32 isScaled);
void Sub_0809D400(struct CoreSpriteSet *set);
void Sub_0809D43C(struct CoreSpriteSet *set);
void Sub_0809D478(struct CoreSpriteSet *set, const struct MapOffset *pos, u32 priority);
void Sub_0809D508(struct CoreSpriteSet *set, struct GameState *gs, const struct MapOffset *pos);
void Sub_0809D65C(struct CoreSpriteSet *set, u32 isPaused);
void Sub_0809D750(struct CoreSpriteSet *set, const struct MapOffset *pos);
void Sub_0809D788(struct CoreSpriteSet *set, s32 direction);
void Sub_0809D7A4(struct CoreSpriteSet *set, u32 anim);
void Sub_0809D808(struct CoreSpriteSet *set, u32 shakeAxis);

// Sparks
void Sub_0809D820(const struct MapOffset *pos);
bool32 Sub_0809D9B0(struct Entity *entity, struct CoreSparkFx *fx);
void Sub_0809D9EC(struct Entity *entity, struct CoreSparkFx *fx);
void Sub_0809DABC(struct Entity *entity, struct CoreSparkFx *fx);
void Sub_0809DAC8(struct Entity *entity, struct CoreSparkFx *fx);
void Sub_0809DAD4(struct Entity *entity, struct CoreSparkFx *fx);
struct SpriteObj *Sub_0809DAE0(struct Entity *entity, struct CoreSparkFx *fx);
void Sub_0809DCB0(struct Entity *entity, struct CoreSparkFx *fx);

#endif // GUARD_ENGINE_9CA2C_H
