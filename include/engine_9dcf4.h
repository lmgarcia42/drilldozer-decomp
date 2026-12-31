#ifndef GUARD_ENGINE_9DCF4_H
#define GUARD_ENGINE_9DCF4_H

#include "engine_9ca2c.h"

// The hand of the chain boss (see engine_9ca2c.h) and its chain.

// Results of the phase functions of the hand
enum
{
    HAND_PHASE_INTRO,           // indices into gUnk_083F3DC0
    HAND_PHASE_STUNNED,
    HAND_PHASE_KILLED,
    HAND_PHASE_RISE,
    HAND_PHASE_TREMBLE,
    HAND_PHASE_SLAM,
    HAND_PHASE_OPEN,
    HAND_PHASE_WAIT,
    HAND_PHASE_SWING,
    HAND_PHASE_LEAVE,
    HAND_PHASE_SWEEP,
    HAND_PHASE_CHANGE_HEIGHT,
    HAND_PHASE_CARRY,
    HAND_PHASE_THROW,
    HAND_PHASE_RELEASE,
    HAND_CONTINUE,
    HAND_DELETE
};

struct ChainBossHand
{
    /* 0x00 */ struct ChainBoss *boss;
    /* 0x04 */ struct SpriteObj *sprite;
    /* 0x08 */ u8 isOpen;                       // the player can grab it
    /* 0x09 */ u8 flash;
    /* 0x0A */ u8 pattern;                      // index into gUnk_083F3E44
    /* 0x0B */ u8 patternStep;
    /* 0x0C */ s8 isLow;
    /* 0x0D */ s8 shakeX;
    /* 0x0E */ u8 swingCount;
    /* 0x0F */ u8 hidden:1;
               u8 isHarmless:1;
    /* 0x10 */ struct MapOffset from;           // current movement
    /* 0x14 */ struct MapOffset to;
    /* 0x18 */ s32 gravity;
    /* 0x1C */ s32 maxSpeed;
    /* 0x20 */ s32 amplitude;                   // x distance
    /* 0x24 */ u8 angleRange;
    /* 0x25 */ u8 isReversed;                   // x moves along the cosine
    /* 0x26 */ u8 fadeLevel;
    /* 0x27 */ u8 isDead:1;
    /* 0x28 */ u8 bounces;
    /* 0x29 */ u8 dissolveRow;
    /* 0x2A */ u16 angle;                       // 8.8
    /* 0x2C */ u8 isFirstSwing;
    /* 0x2D */ u8 blendLevel;
    /* 0x2E */ u8 blendTimer;
    /* 0x2F */ u8 isSlow;
    /* 0x30 */ u8 unk30[4];
    /* 0x34 */ struct SpriteAnimState savedAnim;
};

struct HandPattern
{
    /* 0x0 */ const u8 *phases;                 // HAND_PHASE_*
    /* 0x4 */ u8 count;
};

struct HandMovement
{
    /* 0x0 */ s32 startSpeed;
    /* 0x4 */ s32 gravity;
    /* 0x8 */ s32 maxSpeed;
};

typedef u32 (*HandPhaseFunc)(struct Enemy *enemy, struct ChainBossHand *work);

extern const u16 gUnk_08234DAC[];                           // palettes
extern const u8 gUnk_083EF330[];                            // tiles of the chain
extern const u32 gUnk_083F3CD0[8];                          // masks of a row of pixels that dissolves
extern const struct AnimCmd *const gUnk_083F3DA4[];
extern const HandPhaseFunc gUnk_083F3DC0[];
extern const struct HandPattern gUnk_083F3E44[5];
extern const struct HandMovement gUnk_083F3E6C[3];
extern const u16 gUnk_083F3E90[3];                          // speed while carrying the player

void Sub_0809DCF4(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0809DD38(struct Enemy *enemy);
u32 Sub_0809DE18(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_0809DE50(struct Enemy *enemy, struct DrillHit *hit);
void Sub_0809DEBC(struct Enemy *enemy);
void Sub_0809DED4(struct Enemy *enemy);
void Sub_0809DF08(struct Enemy *enemy);
u32 Sub_0809DF50(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809E06C(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809E0D8(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809E4D8(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809E5BC(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809E648(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809E704(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809E7B8(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809E800(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809E9BC(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809EAD0(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809EC48(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809ED08(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809EF18(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809F024(struct Enemy *enemy, struct ChainBossHand *work);
void Sub_0809F130(struct Enemy *enemy, struct ChainBossHand *work);
void Sub_0809F148(struct Enemy *enemy, struct ChainBossHand *work);
void Sub_0809F154(struct Enemy *enemy, struct ChainBossHand *work);
void Sub_0809F1AC(struct Enemy *enemy, struct ChainBossHand *work, u32 isPaused);
void Sub_0809F1F4(struct Enemy *enemy, struct ChainBossHand *work, u32 anim);
void Sub_0809F21C(struct Enemy *enemy, struct ChainBossHand *work, u32 isOpen);
void Sub_0809F22C(struct Enemy *enemy, struct ChainBossHand *work, u32 phase);
void Sub_0809F260(struct Enemy *enemy, struct ChainBossHand *work, const struct MapOffset *from, const struct MapOffset *to,
                  s32 startSpeed, s32 gravity, s32 maxSpeed, u32 isReversed);
bool32 Sub_0809F318(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809F40C(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809F448(struct Enemy *enemy, struct ChainBossHand *work);
u32 Sub_0809F4A0(struct Enemy *enemy, struct ChainBossHand *work);

// Chain
void Sub_0809F500(struct ChainBoss *boss);
void Sub_0809F5C4(struct ChainBoss *boss);
void Sub_0809F5E4(struct ChainBoss *boss, s32 x, s32 y);
u32 Sub_0809F624(struct ChainBoss *boss, const struct MapOffset *pos);
void Sub_0809F658(struct ChainBoss *boss, s8 shakeX, u32 hidden);

// Boss
void Sub_0809F768(struct ChainBoss *boss, struct MapOffset *out);
s32 Sub_0809F774(struct ChainBoss *boss);
bool32 Sub_0809F780(struct ChainBoss *boss);
bool32 Sub_0809F79C(struct ChainBoss *boss);
s32 Sub_0809F7B8(struct ChainBoss *boss);
void Sub_0809F7C8(struct ChainBoss *boss, s32 isReady);
s32 Sub_0809F7D0(struct ChainBoss *boss);
void Sub_0809F7E0(struct ChainBoss *boss, s32 isReady);
void Sub_0809F7E8(struct ChainBoss *boss, s32 glow);
void Sub_0809F810(struct GameState *gs);

#endif // GUARD_ENGINE_9DCF4_H
