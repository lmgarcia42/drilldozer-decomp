#ifndef GUARD_ENGINE_995DC_H
#define GUARD_ENGINE_995DC_H

#include "engine_42000.h"

// Turret on a wall that turns towards the player and fires.

#define TURRET_AIM_COUNT    5

// Phases, indices into gUnk_083E7924
enum
{
    TURRET_IDLE,
    TURRET_TURN,
    TURRET_AIM,
    TURRET_FIRE,
    TURRET_COOL_DOWN,
    TURRET_RECOVER,
    TURRET_RELOAD,
    TURRET_DRILLED,
    TURRET_SHAKE,
    TURRET_KILLED,
    TURRET_EXPLODE,
    TURRET_GONE
};

// Directions of the shots
enum
{
    SHOT_DIR_0,
    SHOT_DIR_1,
    SHOT_DIR_2,
    SHOT_DIR_3,
    SHOT_DIR_UP_LEFT,
    SHOT_DIR_UP_RIGHT,
    SHOT_DIR_DOWN_LEFT,
    SHOT_DIR_DOWN_RIGHT
};

struct Turret
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct SpriteAnimState savedAnim;
    /* 0x0C */ s16 muzzleX;
    /* 0x0E */ s16 muzzleY;
    /* 0x10 */ u16 shotParam;
    /* 0x12 */ u16 firesBursts;
    /* 0x14 */ u16 shotCount;
    /* 0x16 */ u16 reloadTime;
};

// One for each wall the turret can be mounted on
struct TurretMount
{
    /* 0x0 */ s8 x;
    /* 0x1 */ s8 y;
    /* 0x2 */ s8 muzzleX;
    /* 0x3 */ s8 muzzleY;
    /* 0x4 */ u8 width;
    /* 0x5 */ u8 height;
    /* 0x6 */ u8 affineMode;
    /* 0x7 */ u8 affineAnim;                    // index into gUnk_083E8600
    /* 0x8 */ u16 angle;
};

typedef void (*TurretFunc)(struct Enemy *enemy, struct Turret *work);

extern const struct TurretMount gUnk_083E78E0[4];
extern const u8 gUnk_083E7910[4][TURRET_AIM_COUNT];         // SHOT_DIR_*
extern const TurretFunc gUnk_083E7924[];
extern const struct AnimCmd *const gUnk_083E85B8[];
extern const struct AffineAnimCmd *const gUnk_083E8600[4];

void Sub_080995DC(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08099798(struct Enemy *enemy);
void Sub_080997EC(struct Enemy *enemy);
u32 Sub_08099808(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_0809980C(struct Enemy *enemy, struct DrillHit *hit);
bool32 Sub_08099838(struct Enemy *enemy, struct MapRect *rect);
void Sub_08099860(struct Enemy *enemy);
void Sub_08099878(struct Enemy *enemy);
void Sub_0809996C(struct Enemy *enemy, struct Turret *work);
void Sub_080999E0(struct Enemy *enemy, struct Turret *work);
void Sub_08099A60(struct Enemy *enemy, struct Turret *work);
void Sub_08099AA4(struct Enemy *enemy, struct Turret *work);
void Sub_08099B90(struct Enemy *enemy, struct Turret *work);
void Sub_08099BB4(struct Enemy *enemy, struct Turret *work);
void Sub_08099BD8(struct Enemy *enemy, struct Turret *work);
void Sub_08099C14(struct Enemy *enemy, struct Turret *work);
void Sub_08099C2C(struct Enemy *enemy, struct Turret *work);
void Sub_08099C8C(struct Enemy *enemy, struct Turret *work);
void Sub_08099CA4(struct Enemy *enemy, struct Turret *work);
void Sub_08099CBC(struct Enemy *enemy, u32 phase);
bool32 Sub_08099CCC(struct Enemy *enemy, struct Turret *work);
s8 Sub_08099D7C(struct Enemy *enemy, struct Turret *work);
bool32 Sub_08099E34(struct Enemy *enemy, struct Turret *work);
bool32 Sub_08099F54(s16 x, s16 y, s16 dirX, s16 dirY, const struct MapRect *rect);

#endif // GUARD_ENGINE_995DC_H
