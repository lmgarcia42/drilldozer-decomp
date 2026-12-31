#ifndef GUARD_ENGINE_AEFC0_H
#define GUARD_ENGINE_AEFC0_H

// Declared as bool8, but the callers here treat it as 32-bit
#define Sub_0801C030 Sub_0801C030U8
#include "engine_42000.h"
#undef Sub_0801C030
#include "engine_7df58.h"

// Small room objects: the shot of the sentry (engine_addf8), a falling
// splash, a coin thrown out of a block, the walkway that takes over the
// player's controls and the bottomless pit.

// ---------------------------------------------------------------- Shot

#define SHOT_SPEED              0x80000
#define SHOT_SLOW_SPEED         0x34000
#define SHOT_SLOW_LIFETIME      45

#define SHOT_IS_SLOW(enemy)     ENEMY_WAIT(enemy)

struct Shot
{
    /* 0x00 */ struct SpriteObj *sprite;
};

// ---------------------------------------------------------------- Splash

struct SplashFx
{
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 paletteNum;
    /* 0x02 */ u8 unk02[2];
    /* 0x04 */ s16 x;
    /* 0x06 */ s16 y;
    /* 0x08 */ struct SpriteObj *sprite;
    /* 0x0C */ struct SpriteAnimState anim;
    /* 0x14 */ u8 unk14[8];
    /* 0x1C */ struct SpriteAffineState affine;
}; // size 0x28

// ---------------------------------------------------------------- Coin

#define COIN_ARC_LENGTH         17
#define COIN_FALL_SPEED         0x10000

// Phases
enum
{
    COIN_THROWN,
    COIN_DROP,
    COIN_FALL,
    COIN_REST,
    COIN_TAKEN
};

struct Coin
{
    /* 0x00 */ u8 step;
    /* 0x01 */ u8 kind;
    /* 0x04 */ struct SpriteObj *sprite;
    /* 0x08 */ struct SpriteAnimState saved;
};

// ---------------------------------------------------------------- Walkway

// Phases
enum
{
    WALKWAY_WAIT,
    WALKWAY_ENTER,
    WALKWAY_STOP,
    WALKWAY_SCENE,
    WALKWAY_LEAVE
};

struct Walkway
{
    /* 0x00 */ u8 timer;
    /* 0x01 */ u8 isDone;
    /* 0x02 */ u8 blockKeys;
    /* 0x03 */ u8 height;
    /* 0x04 */ union SpriteCenter camera;
};

// ---------------------------------------------------------------- Pit

// Phases
enum
{
    PIT_WAIT,
    PIT_HURT,
    PIT_RESTART,
    PIT_DONE
};

struct Pit
{
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
    /* 0x04 */ s32 damage;                      // negative
};

extern const struct AnimCmd *const gUnk_08416FBC[];         // by ENEMY_ANIM
extern const struct EntityTemplate gUnk_08417FCC;
extern const struct EntitySpriteTemplate gUnk_08417FF4;
extern const struct AnimCmd *const gUnk_08418034[];
extern const s16 gUnk_08418038[];                           // horizontal speed of the coin by step
extern const s16 gUnk_0841805A[];                           // vertical speed
extern const struct AnimOffsetCmd *const gUnk_084183FC[];   // left, right

void Sub_080AEFC0(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080AF120(struct Enemy *enemy);
void Sub_080AF170(struct Enemy *enemy);
void Sub_080AF17C(struct Enemy *enemy);
void Sub_080AF1DC(struct Enemy *enemy);
u32 Sub_080AF1EC(struct Enemy *enemy, struct EnemyHit *hit);
bool32 Sub_080AF1FC(struct Enemy *enemy);
void Sub_080AF220(s16 x, s16 y, u32 paletteNum);
const struct EntityTemplate *Sub_080AF254(void);
bool32 Sub_080AF25C(struct Entity *entity, struct SplashFx *fx);
void Sub_080AF30C(struct Entity *entity, struct SplashFx *fx);
void Sub_080AF388(struct Entity *entity, struct SplashFx *fx);
void Sub_080AF3C8(struct Entity *entity, struct SplashFx *fx);
void Sub_080AF478(struct Entity *entity, struct SplashFx *fx);
void Sub_080AF49C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080AF574(struct Enemy *enemy);
void Sub_080AF6DC(struct Enemy *enemy);
u32 Sub_080AF6EC(struct Enemy *enemy);
u32 Sub_080AF730(struct Enemy *enemy);
void Sub_080AF734(struct Enemy *enemy);
void Sub_080AF750(struct Enemy *enemy);
void Sub_080AF7D4(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080AF81C(struct Enemy *enemy);
void Sub_080AFA0C(struct Enemy *enemy);
void Sub_080AFA10(struct GameState *gs, u16 mask);
void Sub_080AFA24(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080AFA44(struct Enemy *enemy);
void Sub_080AFAE0(struct Enemy *enemy);

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
bool32 Sub_0801C030(struct Enemy *enemy, u8 halfWidth, u8 halfHeight); // Is on screen

#endif // GUARD_ENGINE_AEFC0_H
