#ifndef GUARD_ENGINE_AD5EC_H
#define GUARD_ENGINE_AD5EC_H

#include "engine_42000.h"
#include "engine_7df58.h"

// Flying sentry: patrols between walls behind a shield plate that turns ahead
// of it, and chases the player once spotted. This module spawns and draws it,
// runs the patrol and tests its view; the rest is in the module after it.

#define SENTRY_TRAIL_LENGTH     4
#define SENTRY_SIZE             15      // half width of the body
#define SENTRY_HIT_SIZE         11
#define SENTRY_VIEW_LINES       5
#define SENTRY_DIR_NONE         4       // Sub_080ADC00 found nobody
#define SENTRY_WINGS_ANIM       12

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
    /* 0x53 */ u8 touchTime;                    // of the player, before moving away
    /* 0x54 */ u16 priority;
    /* 0x56 */ u8 shotDelay;
    /* 0x57 */ u8 level;
    /* 0x58 */ struct Enemy *light;
    /* 0x5C */ s16 trailX[SENTRY_TRAIL_LENGTH]; // recent player positions
    /* 0x64 */ s16 trailY[SENTRY_TRAIL_LENGTH];
    /* 0x6C */ u32 trailIndex;
};

struct SentryBeam
{
    struct MapOffset from;
    struct MapOffset to;
};

// Offsets of a line of sight from the sentry
struct SentryViewLine
{
    s8 x0;
    s8 y0;
    s8 x1;
    s8 y1;
};

typedef void (*SentryPhaseFunc)(struct Enemy *enemy, struct Sentry *work);

extern u32 gUnk_0203918C;                                   // a sentry is chasing the player
extern u32 gUnk_02039190;                                   // sprite priority of the next sentry
extern const struct SentryTurn gUnk_084145BC[];             // by direction
extern const SentryPhaseFunc gUnk_084145D0[];
extern const struct SentryViewLine gUnk_084145F4[][SENTRY_VIEW_LINES]; // by direction, the middle one first
extern const struct AnimCmd *const gUnk_08416AC4[];

void Sub_080AD5EC(void);
void Sub_080AD604(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080AD770(s32 *x, s32 *y, const struct MapRect *rect);
void Sub_080AD7A0(struct Enemy *enemy);
void Sub_080AD8B8(struct Enemy *enemy);
void Sub_080AD90C(struct Enemy *enemy);
void Sub_080AD938(struct Enemy *enemy);
void Sub_080AD9FC(struct Enemy *enemy, struct Sentry *work);
u32 Sub_080ADAE4(struct Enemy *enemy);
void Sub_080ADAEC(struct Enemy *enemy, struct Sentry *work);
u32 Sub_080ADC00(struct Enemy *enemy, s32 dir);
bool32 Sub_080ADC5C(struct Enemy *enemy, struct MapRect *rect, u32 dir);

#endif // GUARD_ENGINE_AD5EC_H
