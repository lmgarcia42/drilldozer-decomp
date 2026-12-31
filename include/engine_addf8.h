#ifndef GUARD_ENGINE_ADDF8_H
#define GUARD_ENGINE_ADDF8_H

#include "engine_42000.h"
#include "engine_7df58.h"

// Flying sentry: patrols between walls behind a shield plate that turns ahead
// of it, sweeps four light beams and chases and shoots the player once spotted.
// Its spawning, drawing and view test are in the module before this one.

#define SENTRY_BEAM_COUNT       4
#define SENTRY_TRAIL_LENGTH     4
#define SENTRY_BEAM_LENGTH      90
#define SENTRY_PATROL_LIMIT     0x4F
#define SENTRY_SIZE             15      // half width of the body
#define SENTRY_HIT_SIZE         11
#define SENTRY_DIR_NONE         4       // Sub_080ADC00 found nobody

#define SENTRY_LIGHT_TYPE       0xD8
#define SENTRY_SHOT_TYPE        0xD1

// Phases
enum
{
    SENTRY_PATROL,
    SENTRY_CHASE,
    SENTRY_LOST,                // the player got away
    SENTRY_CHOOSE_DIR,
    SENTRY_WANDER,
    SENTRY_HURT,
    SENTRY_DAMAGED,
    SENTRY_KILLED,
    SENTRY_EXPLODE,
    SENTRY_GONE
};

// What a sentry facing one way does next
struct SentryTurn
{
    /* 0x0 */ u8 nextDir:4;
              u8 shieldDir:4;
    /* 0x1 */ u8 axis:4;                        // 0, 1: shakes vertically
              u8 idleAnim:4;
    /* 0x2 */ u8 chaseAnim:4;
              u8 lostAnim:4;
    /* 0x3 */ u8 sideDir;
};

// Plate that blocks the drill from one side
struct SentryShield
{
    /* 0x00 */ u8 unk00[4];
    /* 0x04 */ u8 active;
    /* 0x05 */ u8 dir;
    /* 0x06 */ u8 targetDir;
    /* 0x07 */ u8 nextDir;
    /* 0x08 */ u8 isTurning;
    /* 0x09 */ u8 matrixNum;
    /* 0x0A */ u8 turnAnim;
    /* 0x0B */ u8 prevPhase;                    // of the owner
    /* 0x0C */ u8 anim;
    /* 0x0D */ u8 alertPending;
    /* 0x10 */ struct SpriteObj *sprite;
    /* 0x14 */ struct Enemy *owner;
    /* 0x18 */ struct SpriteAnimState savedAnim;
    /* 0x20 */ struct SpriteAffineState savedAffine;
};

struct Sentry
{
    /* 0x00 */ struct SpriteObj *body;
    /* 0x04 */ struct SpriteObj *wings;
    /* 0x08 */ struct SpriteAnimState savedBody;
    /* 0x10 */ struct MapRect playerRect;
    /* 0x18 */ s16 offsetX;                     // from the spawn position, 8.8
    /* 0x1A */ s16 offsetY;
    /* 0x1C */ s16 followX;                     // where to stay relative to the player
    /* 0x1E */ s16 followY;
    /* 0x20 */ u8 axis:4;
               u8 forward:4;
    /* 0x21 */ u8 turnDelay;
    /* 0x22 */ u8 flash;
    /* 0x23 */ u8 timer;
    /* 0x24 */ struct SentryShield shield;
    /* 0x50 */ u8 isChasing:4;                  // holds gUnk_0203918C
               u8 isTurning:4;
    /* 0x51 */ u8 moveDir;
    /* 0x52 */ u8 wanderDir;
    /* 0x54 */ u16 priority;
    /* 0x56 */ u8 shotDelay;
    /* 0x57 */ u8 level;
    /* 0x58 */ struct Enemy *light;
    /* 0x5C */ s16 trailX[SENTRY_TRAIL_LENGTH]; // recent player positions
    /* 0x64 */ s16 trailY[SENTRY_TRAIL_LENGTH];
    /* 0x6C */ u32 trailIndex;
};

// The light beams, a child enemy
struct SentryLight
{
    /* 0x00 */ struct SpriteObj *sprites[SENTRY_BEAM_COUNT];
    /* 0x10 */ struct SpriteAnimState saved[SENTRY_BEAM_COUNT];
    /* 0x30 */ u8 anims[SENTRY_BEAM_COUNT];
    /* 0x34 */ u16 sweep;
    /* 0x36 */ u16 isChasing;
};

struct SentryBeam
{
    struct MapOffset from;
    struct MapOffset to;
};

extern u32 gUnk_0203918C;                                   // a sentry is chasing the player
extern const u8 gUnk_084145B4[];                            // delay between shots by level
extern const u8 gUnk_084145B8[];                            // delay of the first shot by level
extern const struct SentryTurn gUnk_084145BC[];             // by direction
extern const u8 gUnk_084145CC[];                            // sentry direction by map direction
extern const u8 gUnk_08414644[];                            // opposite shield direction
extern const struct AnimCmd *const gUnk_08416AC4[];
extern const struct AnimCmd *const gUnk_08416B00[];
extern const struct AffineAnimCmd *const gUnk_08416B60[];

u32 Sub_080ADAE4(struct Enemy *enemy);
u32 Sub_080ADC00(struct Enemy *enemy, s32 dir);
bool32 Sub_080ADC5C(struct Enemy *enemy, struct MapRect *rect, s32 dir);
void Sub_080ADDF8(struct Enemy *enemy, struct Sentry *work, u32 dir);
void Sub_080ADEA0(struct Enemy *enemy, struct Sentry *work);
void Sub_080ADF5C(struct Enemy *enemy, struct Sentry *work);
void Sub_080AE004(struct Enemy *enemy, struct Sentry *work);
void Sub_080AE148(struct Enemy *enemy, struct Sentry *work, u32 mapDir);
void Sub_080AE1B8(struct Enemy *enemy, struct Sentry *work);
void Sub_080AE368(struct Enemy *enemy, struct Sentry *work, s32 dx, s32 dy);
void Sub_080AE46C(struct Enemy *enemy, struct Sentry *work);
void Sub_080AE578(struct Enemy *enemy);
void Sub_080AE594(struct Enemy *enemy, struct Sentry *work);
void Sub_080AE608(struct Enemy *enemy, struct Sentry *work);
void Sub_080AE624(struct Enemy *enemy, struct Sentry *work);
u32 Sub_080AE658(struct Enemy *enemy, struct EnemyHit *hit);
bool32 Sub_080AE668(struct Enemy *enemy, u32 hitDir);
u32 Sub_080AE6AC(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_080AE714(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_080AE740(struct Enemy *enemy);
void Sub_080AE788(struct Enemy *enemy, struct Sentry *work, u8 phase);
void Sub_080AE8B8(struct Sentry *work);
void Sub_080AE8CC(struct Sentry *work);
void Sub_080AE8E8(struct Enemy *enemy);
void Sub_080AE90C(struct Enemy *enemy);
void Sub_080AE960(struct Enemy *enemy);
void Sub_080AE980(struct Enemy *enemy);
void Sub_080AE9B4(struct Enemy *enemy);
void Sub_080AE9F0(struct Enemy *enemy);
void Sub_080AEA44(struct SentryLight *light, struct Enemy *owner);
void Sub_080AEA88(struct SentryLight *light, struct Enemy *owner);
u32 Sub_080AEB44(struct SpriteObj *sprite, struct Enemy *owner, u32 dir, u32 length);
void Sub_080AEC9C(struct SpriteObj *sprite, u8 anim, u8 *current);
bool32 Sub_080AECEC(struct Enemy *enemy, struct SentryShield *shield);
bool32 Sub_080AED38(struct Enemy *enemy, struct SentryShield *shield);
void Sub_080AEDDC(struct SentryShield *shield);
void Sub_080AEE04(struct SentryShield *shield);
bool32 Sub_080AEE2C(struct Enemy *enemy, struct SentryShield *shield);
void Sub_080AEE64(struct SentryShield *shield, u32 dir);
void Sub_080AEEC0(struct SentryShield *shield);
u32 Sub_080AEFBC(struct SentryShield *shield);

#endif // GUARD_ENGINE_ADDF8_H
