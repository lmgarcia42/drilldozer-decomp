#ifndef GUARD_ENGINE_A52E4_H
#define GUARD_ENGINE_A52E4_H

#include "engine_42000.h"

// Enemy that carries its armor plate by a handle. Drilling the handle out
// takes the plate away, after which the enemy can be hurt. The handle is an
// enemy of its own.

#define ENEMY_TYPE_GUARD_HANDLE 190

#define GUARD_HAND_COUNT        2

// Phases of the guard, indices into gUnk_083FEAD4
enum
{
    GUARD_WALK,
    GUARD_CHASE,
    GUARD_HURT,
    GUARD_THROWN,
    GUARD_FALL,
    GUARD_DEAD,
    GUARD_HELD,
    GUARD_LOSE_PLATE,
    GUARD_PANIC,
    GUARD_FLEE,
    GUARD_REST,
    GUARD_RECOIL,
    GUARD_WAIT
};

// Phases of the handle
enum
{
    HANDLE_ATTACHED,
    HANDLE_RISE,
    HANDLE_DROP,
    HANDLE_FALL,
    HANDLE_LANDED,
    HANDLE_GONE
};

struct Guard
{
    /* 0x00 */ struct SpriteObj *body;
    /* 0x04 */ struct SpriteObj *legs;
    /* 0x08 */ struct SpriteObj *hands[GUARD_HAND_COUNT];
    /* 0x10 */ struct SpriteAnimState savedHandAnims[GUARD_HAND_COUNT];
    /* 0x20 */ struct SpriteAnimState savedAnim;
    /* 0x28 */ struct Enemy *handle;
    /* 0x2C */ u32 timer;                               // distance walked in GUARD_WALK, 16.16
    /* 0x30 */ u8 handAnims[GUARD_HAND_COUNT];          // index into gUnk_083FEAB4
    /* 0x32 */ u8 legsAnim;                             // index into gUnk_083FEA9C
    /* 0x33 */ u8 bodyAnim;                             // index into gUnk_083FEA54
    /* 0x34 */ u8 bounces;
    /* 0x35 */ s8 handleOffsetY;
    /* 0x36 */ u8 isLocked;                             // the handle cannot be drilled
    /* 0x37 */ u8 isShaking:1;
               u8 handsGone:1;
               u8 unk37_2:6;
    /* 0x38 */ u8 hasLostPlate:1;
               u8 isHeld:1;                             // the drill touches the handle
               u8 unk38_2:2;
               u8 isFlipped:1;
               u8 wasFlipped:1;
               u8 isDrilled:1;
               u8 handsHidden:1;
    /* 0x3C */ u32 handTimer;
    /* 0x40 */ s32 hitIndex;
    /* 0x44 */ struct MapOffset savedHandPos[GUARD_HAND_COUNT];
    /* 0x4C */ u8 recoilSpeed;
};

struct GuardHandle
{
    /* 0x00 */ struct Enemy *guard;
    /* 0x04 */ struct RailMover mover;
    /* 0x18 */ u8 isDetached:1;
               u8 isGone:1;
               u8 isTurning:1;
    /* 0x19 */ u8 flash;
    /* 0x1A */ u8 step;
};

typedef bool32 (*GuardFunc)(struct Enemy *enemy, struct Guard *guard);

extern const s16 gUnk_083FE4D0[4];                          // speed of the rising handle
extern const s16 gUnk_083FE4D8[];                           // legs and hands, by body frame
extern const s16 gUnk_083FE4F0[];                           // handle, by body frame
extern const struct SpriteFrameTiles gUnk_083FE55C[];
extern const struct SpriteFrameTiles gUnk_083FE574[];
extern const struct SpriteFrameTiles gUnk_083FE5A4[];
extern const struct AnimOffsetCmd *const gUnk_083FEA54[][2];
extern const struct AnimOffsetCmd *const gUnk_083FEA9C[][2];
extern const struct AnimOffsetCmd *const gUnk_083FEAB4[][2];
extern const GuardFunc gUnk_083FEAD4[];

void Sub_080A52E4(struct Enemy *enemy);
void Sub_080A53DC(struct Enemy *enemy);
void Sub_080A544C(struct Enemy *enemy);
void Sub_080A5778(struct Enemy *enemy);
void Sub_080A5850(struct Enemy *enemy);
void Sub_080A5874(struct Enemy *enemy);
u32 Sub_080A5928(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_080A5984(struct Enemy *enemy, struct DrillHit *hit);
void Sub_080A5A70(struct Enemy *enemy);
void Sub_080A5AA4(struct Enemy *enemy);
void Sub_080A5B14(struct Enemy *enemy);
u32 Sub_080A5B74(struct Enemy *enemy);
u32 Sub_080A5B78(struct Enemy *enemy);
bool32 Sub_080A5B7C(struct Enemy *enemy, struct MapRect *rect);
bool32 Sub_080A5C00(struct Enemy *enemy, struct Guard *guard);
bool32 Sub_080A5CEC(struct Enemy *enemy, struct Guard *guard);
bool32 Sub_080A5D88(struct Enemy *enemy, struct Guard *guard);
bool32 Sub_080A5E30(struct Enemy *enemy, struct Guard *guard);
bool32 Sub_080A5EA0(struct Enemy *enemy, struct Guard *guard);
bool32 Sub_080A5F0C(struct Enemy *enemy, struct Guard *guard);
bool32 Sub_080A5F2C(struct Enemy *enemy, struct Guard *guard);
bool32 Sub_080A5F84(struct Enemy *enemy, struct Guard *guard);
void Sub_080A5FA4(struct Enemy *enemy, struct Guard *guard);
bool32 Sub_080A6030(struct Enemy *enemy, struct Guard *guard);
bool32 Sub_080A604C(struct Enemy *enemy, struct Guard *guard);
bool32 Sub_080A60AC(struct Enemy *enemy, struct Guard *guard);
bool32 Sub_080A60D4(struct Enemy *enemy, struct Guard *guard);
bool32 Sub_080A618C(struct Enemy *enemy, struct Guard *guard);
bool32 Sub_080A6190(struct Enemy *enemy, struct Guard *guard);          // Player in front?
bool32 Sub_080A620C(u32 anim, u8 *current, struct SpriteObj *sprite);   // TRUE if the animation changed
void Sub_080A6230(struct Enemy *enemy);
void Sub_080A62A8(struct Enemy *enemy);
u32 Sub_080A63FC(struct Enemy *enemy);
u32 Sub_080A6400(struct Enemy *enemy);
void Sub_080A6404(struct Enemy *enemy);
void Sub_080A6410(struct Enemy *enemy);
void Sub_080A641C(struct Enemy *enemy);
u32 Sub_080A643C(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_080A65B0(struct Enemy *enemy);
void Sub_080A65B4(struct Enemy *enemy, struct GuardHandle *handle);
void Sub_080A65DC(struct Enemy *enemy);
void Sub_080A6624(struct Enemy *enemy, struct GuardHandle *handle);
void Sub_080A6644(struct Enemy *enemy);
void Sub_080A6664(struct Enemy *enemy);
void Sub_080A67F8(struct Enemy *enemy);

#endif // GUARD_ENGINE_A52E4_H
