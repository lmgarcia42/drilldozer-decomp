#ifndef GUARD_ENGINE_85EEC_H
#define GUARD_ENGINE_85EEC_H

#include "engine_85090.h"
#include "engine_7df58.h"

// ---------------------------------------------------------------- Bomb thrower
// Task of the lift room: drops bombs on the lift until enough have hit.

#define BOMB_SLOT_COUNT     3
#define ENEMY_TYPE_BOMB     0xA7

enum
{
    THROWER_STATE_KEEP = 6,
    THROWER_STATE_REMOVE = 7
};

struct BombThrower
{
    /* 0x00 */ struct Enemy *lift;
    /* 0x04 */ struct Enemy *bombs[BOMB_SLOT_COUNT];
    /* 0x10 */ struct GameState *gs;
    /* 0x14 */ u8 phase;
    /* 0x16 */ s16 timer;
    /* 0x18 */ s16 step;
    /* 0x1A */ u8 hits;
    /* 0x1B */ u8 nextPattern;
    /* 0x1C */ u8 pattern;
    /* 0x1D */ u8 shot;
    /* 0x1E */ u8 finished;
    /* 0x1F */ u8 ending;
    /* 0x20 */ s8 lastSlot;
    /* 0x22 */ s16 delay;
    /* 0x24 */ u8 soundTimer;
};

typedef u32 (*BombThrowerFunc)(struct BombThrower *thrower);

extern const u8 gUnk_0839EBCC[];                        // pattern ids
extern const u8 gUnk_0839EBE4[];                        // columns by pattern
extern const u8 gUnk_0839EBF0[];
extern const u8 gUnk_0839EBF4[];
extern const u8 gUnk_0839EBF8[];
extern const u8 gUnk_0839EBFC[];
extern const u8 gUnk_0839EC00[];
extern const u8 gUnk_0839EC04[];
extern const u8 gUnk_0839EC08[];
extern const BombThrowerFunc gUnk_0839EC0C[];

// ---------------------------------------------------------------- Smoke puff and debris

struct SmokeFx
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct MapOffset origin;
    /* 0x08 */ u32 flags;
    /* 0x0C */ s16 delay;
    /* 0x0E */ u8 angle;
    /* 0x0F */ u8 hidden;
    /* 0x10 */ struct SpriteAnimState anim;
};

struct DebrisFx
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct MapOffset origin;
    /* 0x08 */ struct EnemyVec speed;
    /* 0x10 */ struct EnemyVec pos;
    /* 0x18 */ struct SpriteAnimState anim;
};

extern const struct AnimCmd gUnk_0839DE08[];
extern const struct AnimCmd gUnk_0839EC4C[];
extern const struct SpriteTemplate gUnk_0839EC68;
extern const struct SpriteTemplate gUnk_0839EC94;
extern const struct EnemyVec *const gUnk_0839ECF8[];   // speeds by kind

void Sub_08085EEC(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08085F2C(struct GameState *gs);
void Sub_08085F74(struct Task *task, void *arg);
u32 Sub_08086030(struct BombThrower *thrower);
u32 Sub_08086050(struct BombThrower *thrower);    // not decompiled
u32 Sub_080862E0(struct BombThrower *thrower);
u32 Sub_08086424(struct BombThrower *thrower);
u32 Sub_0808647C(struct BombThrower *thrower);
u32 Sub_08086510(struct BombThrower *thrower);
void Sub_08086584(struct Task *task, struct BombThrower *thrower);
bool32 Sub_0808659C(struct Enemy *enemy);
bool32 Sub_080865BC(struct Enemy *enemy);
s32 Sub_080865E0(struct BombThrower *thrower);
void Sub_0808663C(struct BombThrower *thrower, u32 phase);
bool32 Sub_08086648(struct Entity *entity, void *data);
void Sub_08086680(struct Entity *entity, void *data);
void Sub_08086708(struct Entity *entity, void *data);
void Sub_08086728(struct Entity *entity, void *data);
void Sub_08086754(struct Entity *entity, void *data);
struct SpriteObj *Sub_08086760(struct Entity *entity);
bool32 Sub_080867A4(struct Entity *entity, void *data);
void Sub_08086808(struct Entity *entity, void *data);
void Sub_0808686C(struct Entity *entity, void *data);
void Sub_08086884(struct Entity *entity, void *data);
void Sub_080868BC(struct Entity *entity, void *data);
struct SpriteObj *Sub_080868C8(struct Entity *entity);

#endif // GUARD_ENGINE_85EEC_H
