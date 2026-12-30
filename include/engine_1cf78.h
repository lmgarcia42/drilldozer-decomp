#ifndef GUARD_ENGINE_1CF78_H
#define GUARD_ENGINE_1CF78_H

#include "engine_42000.h"
#include "engine_73554.h"

// Straight-flying enemy shot, the talk/use trigger object and the default
// enemy class callbacks.

enum
{
    FLYER_STATE_START,
    FLYER_STATE_FLY,
    FLYER_STATE_REMOVE
};

#define FLYER_DIR_LEFT   2
#define FLYER_DIR_RIGHT  3

// Work area of the flying shot
struct Flyer
{
    /* 0x0 */ u8 state;                         // FLYER_STATE_*
    /* 0x1 */ s8 direction;                     // FLYER_DIR_*
    /* 0x4 */ struct SpriteObj *sprite;
};

extern const struct AnimCmd *const gFlyerAnims[2];          // 0x08235EC0 (left, right)

void Sub_0801CF78(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0801CFE8(struct Enemy *enemy);
void Sub_0801D0B8(struct Enemy *enemy);
u32 Sub_0801D0C8(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_0801D0E4(struct Enemy *enemy, struct DrillHit *hit);
void Sub_0801D0E8(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0801D0EC(struct Enemy *enemy);
void Sub_0801D11C(void *arg);
void Sub_0801D13C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0801D154(struct Enemy *enemy);
void Sub_0801D158(struct Enemy *enemy);
u32 Sub_0801D15C(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_0801D160(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_0801D164(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_0801D168(struct Enemy *enemy);
void Sub_0801D16C(struct Enemy *enemy);
void Sub_0801D170(struct Enemy *enemy);

#endif // GUARD_ENGINE_1CF78_H
