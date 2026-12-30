#ifndef GUARD_ENGINE_97A28_H
#define GUARD_ENGINE_97A28_H

#include "engine_42000.h"

// Hovering enemy that sucks the player in along a beam. It opens up for a
// while after pulling for long enough, and can only be drilled then.

#define SUCKER_CORNER_COUNT 4
#define SUCKER_BEAM_COUNT   4

// Phases, indices into gUnk_083D2D60
enum
{
    SUCKER_HOVER,
    SUCKER_DIE,
    SUCKER_PULL,
    SUCKER_OPEN,
    SUCKER_CLOSE,
    SUCKER_RECOVER,
    SUCKER_BUMPED,
    SUCKER_CAUGHT_PLAYER
};

struct Sucker
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct SpriteObj *corners[SUCKER_CORNER_COUNT];
    /* 0x14 */ struct SpriteObj *beam[SUCKER_BEAM_COUNT];
    /* 0x24 */ struct SpriteAnimState savedAnim;
    /* 0x2C */ u8 anim;                         // index into gUnk_083D2D10
    /* 0x2D */ u8 cornerAnim;                   // index into gUnk_083D2D28
    /* 0x2E */ u8 movingDown;
    /* 0x2F */ u8 isOpen:1;
               u8 isPulling:1;
               u8 cornersHidden:1;
               u8 beamHidden:1;
    /* 0x30 */ u8 pullIndex;                    // index into gUnk_083D2D4C
    /* 0x31 */ u8 pullTimer;
    /* 0x32 */ u8 bumpTimer;
    /* 0x33 */ u8 openTimer;
    /* 0x34 */ u32 distance;                    // since it last turned around, 16.16
    /* 0x38 */ s32 unk38;
    /* 0x3C */ s32 bumped;
};

typedef bool32 (*SuckerFunc)(struct Enemy *enemy, struct Sucker *work);

extern const struct SpriteFrameTiles gUnk_083D2AEC[];
extern const struct SpriteFrameTiles gUnk_083D2B6C[];
extern const struct AnimCmd *const gUnk_083D2D10[6];
extern const struct AnimCmd *const gUnk_083D2D28[2][SUCKER_CORNER_COUNT];
extern const struct AnimCmd *const gUnk_083D2D48[1];
extern const u16 gUnk_083D2D4C[2];                          // frames of pulling until it opens
extern const union EnemyCoord gUnk_083D2D50[4];             // pull speed by distance
extern const SuckerFunc gUnk_083D2D60[];

void Sub_08097A28(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08097AE4(struct Enemy *enemy);
void Sub_08097B04(struct Enemy *enemy);
void Sub_08097B8C(struct Enemy *enemy);
void Sub_08097BC4(struct Enemy *enemy);
void Sub_08097CE8(struct Enemy *enemy);
bool32 Sub_08097D34(struct Enemy *enemy, struct MapRect *rect);
void Sub_08097EB4(struct Enemy *enemy);
u32 Sub_08097EF0(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08097F4C(struct Enemy *enemy, struct DrillHit *hit);
void Sub_08097FE4(struct Enemy *enemy);
void Sub_08098034(struct Enemy *enemy);
void Sub_0809806C(struct Enemy *enemy);
void Sub_08098098(struct Enemy *enemy);
u32 Sub_08098154(struct Enemy *enemy);
u32 Sub_08098158(struct Enemy *enemy);
bool32 Sub_0809815C(struct Enemy *enemy, struct Sucker *work);
bool32 Sub_080981BC(struct Enemy *enemy, struct Sucker *work);
bool32 Sub_080981E8(struct Enemy *enemy, struct Sucker *work);
bool32 Sub_08098280(struct Enemy *enemy, struct Sucker *work);
bool32 Sub_080982C0(struct Enemy *enemy, struct Sucker *work);
bool32 Sub_08098348(struct Enemy *enemy, struct Sucker *work);
bool32 Sub_080983A8(struct Enemy *enemy, struct Sucker *work);
bool32 Sub_080983DC(struct Enemy *enemy, struct Sucker *work);
bool32 Sub_080983E0(u32 anim, struct Sucker *work);
void Sub_08098408(struct Enemy *enemy);
void Sub_08098428(struct Enemy *enemy);

#endif // GUARD_ENGINE_97A28_H
