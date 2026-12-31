#ifndef GUARD_ENGINE_A6820_H
#define GUARD_ENGINE_A6820_H

#include "engine_42000.h"

// Projectile that sticks to the player: on contact it flies onto the player,
// then turns into a second enemy that follows the player until its timer runs
// out. Mashing buttons shakes it off sooner.

#define ENEMY_TYPE_CLINGER 306

// Phases of both enemies
enum
{
    CLING_PHASE_FLY,
    CLING_PHASE_ATTACH,
    CLING_PHASE_STUCK,
    CLING_PHASE_GONE
};

// Animations, indices into gUnk_083FFBDC
enum
{
    CLING_ANIM_FLY,
    CLING_ANIM_ATTACH,
    CLING_ANIM_STUCK,
    CLING_ANIM_LOOSE,
    CLING_ANIM_LOOSER
};

struct ClingShot
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct SpriteAnimState savedAnim;
    /* 0x0C */ s32 x;                       // 26.6; relative to the player while attaching
    /* 0x10 */ s32 y;
    /* 0x14 */ s32 speedX;
    /* 0x18 */ s32 speedY;
    /* 0x1C */ u8 savedPriority;
};

struct Clinger
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct SpriteAnimState savedAnim;
    /* 0x0C */ s16 timer;
    /* 0x0E */ u16 lastKeys;
    /* 0x10 */ s16 x;                       // last position of the player
    /* 0x12 */ s16 y;
};

typedef void (*ClingShotFunc)(struct Enemy *enemy, struct ClingShot *shot);

extern const struct EnemyClass gUnk_0823203C;               // 0x0823203C, clinger
extern const ClingShotFunc gUnk_083FEB08[];
extern const struct AnimCmd *const gUnk_083FFBDC[];

void Sub_080A6820(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A6964(struct Enemy *enemy);
void Sub_080A69BC(struct Enemy *enemy);
void Sub_080A6A00(struct Enemy *enemy);
u32 Sub_080A6A10(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_080A6A38(struct Enemy *enemy, struct DrillHit *hit);
void Sub_080A6A58(struct Enemy *enemy);
void Sub_080A6A84(struct Enemy *enemy);
void Sub_080A6AF0(struct Enemy *enemy);
void Sub_080A6B14(struct Enemy *enemy);
void Sub_080A6B2C(struct Enemy *enemy);
void Sub_080A6B38(struct Enemy *enemy, struct ClingShot *shot);
void Sub_080A6BC4(struct Enemy *enemy, struct ClingShot *shot);
void Sub_080A6C30(struct Enemy *enemy, struct Clinger *clinger);
void Sub_080A6CE8(struct Enemy *enemy, struct Clinger *clinger);
void Sub_080A6D88(struct Enemy *enemy, struct ClingShot *shot);
void Sub_080A6E54(struct Enemy *enemy);
void Sub_080A6EAC(struct Enemy *enemy);
void Sub_080A6F4C(struct Enemy *enemy, struct SpriteObj *sprite);
void Sub_080A6F58(struct Task *task, struct Enemy *enemy);
void Sub_080A6F8C(struct GameState *gs);
struct Enemy *Sub_080A6FBC(s32 paletteNum);
void Sub_080A6FF0(void);

#endif // GUARD_ENGINE_A6820_H
