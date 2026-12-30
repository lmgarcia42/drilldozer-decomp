#ifndef GUARD_ENGINE_46374_H
#define GUARD_ENGINE_46374_H

#include "engine_42000.h"

// Lancer enemies: they walk towards the player and charge with a drill
// lance. The later variants also carry a shield.

#define TYPE_LANCER              107
#define TYPE_LANCER_SHIELD       108
#define TYPE_LANCER_HEAVY        109

#define PLAYER_EVENT_DRILL_HIT   0x08
#define PLAYER_EVENT_DRILL_KILL  0x10

#define LANCER_PART_COUNT        4
#define LANCER_ATTACK_DELAY      90
#define LANCER_STUN_TIME         30
#define LANCER_CHARGE_SOUND      269
#define LANCER_SHIELD_MAX_HP     30

// ENEMY_PHASE
enum
{
    LANCER_IDLE,
    LANCER_WAIT,
    LANCER_TURN,
    LANCER_WALK,
    LANCER_FALL,
    LANCER_HIT_PLAYER,
    LANCER_RECOIL,
    LANCER_STUNNED,
    LANCER_KILLED,
    LANCER_SHIELD_BROKEN,
    LANCER_BOUNCE,
    LANCER_READY,
    LANCER_CHARGE,
    LANCER_LUNGE,
    LANCER_STAB,
    LANCER_LANDED
};

// ENEMY_ANIM; the heavy variant uses the second set
enum
{
    LANCER_ANIM_IDLE,
    LANCER_ANIM_WALK,
    LANCER_ANIM_HURT,
    LANCER_ANIM_SHIELD_HIT,
    LANCER_ANIM_LUNGE,
    LANCER_ANIM_STAB,
    LANCER_ANIM_RECOIL,
    LANCER_ANIM_TURN,
    LANCER_ANIM_CHARGE,
    LANCER_ANIM_LANDED,
    LANCER_ANIM_HEAVY
};

// LancerStep.frame
#define LANCER_STEP_HOLD         0xFE
#define LANCER_STEP_LOOP         0xFF

struct Lancer
{
    /* 0x00 */ struct SpriteObj *sprites[LANCER_PART_COUNT]; // body, lance, arm and shield (may be NULL)
    /* 0x10 */ u8 unk10[6];
    /* 0x16 */ u8 frameTimer;
    /* 0x17 */ u8 animDone:1;
               u8 shake:1;
               u8 unk17_2:2;
               u8 shieldHit:1;                  // the last hit was blocked
               u8 lanceHit:1;                   // the lance touched the player
               u8 guarded:1;                    // hit from the front
    /* 0x18 */ u8 attackDelay;
    /* 0x19 */ u8 bounces;
    /* 0x1A */ s8 stunTimer;
    /* 0x1B */ u8 timer;
    /* 0x1C */ s16 shieldHitPoints;
    /* 0x1E */ u8 savedPriorities[LANCER_PART_COUNT];
    /* 0x22 */ u8 unk22;
    /* 0x23 */ u8 soundPlayed;
};

struct LancerPhase
{
    /* 0x0 */ u32 (*func)(struct Enemy *enemy, struct Lancer *lancer);
    /* 0x4 */ s8 afterFall;                     // next phase after falling, -1: doesn't fall
    /* 0x5 */ u8 hittable:1;
};

struct LancerStep
{
    /* 0x0 */ u8 frame;
    /* 0x1 */ u8 duration;
};

struct LancerPart
{
    /* 0x0 */ u8 tiles;
    /* 0x1 */ s8 x;
    /* 0x2 */ s8 y;
    /* 0x3 */ u8 hFlip:1;
              u8 vFlip:1;
              u8 priority:6;
};

struct LancerFrame
{
    struct LancerPart parts[LANCER_PART_COUNT];
};

extern const struct SpriteFrameTiles gUnk_082C9BA0[];       // 0x082C9BA0 (body)
extern const struct SpriteFrameTiles gUnk_082C9BF0[];       // 0x082C9BF0 (lance)
extern const struct SpriteFrameTiles gUnk_082C9C10[];       // 0x082C9C10 (shield)
extern const struct SpriteFrameTiles gUnk_082C9C50[];       // 0x082C9C50 (arm)
extern const struct LancerFrame gUnk_082C9C78[];            // 0x082C9C78
extern const struct LancerStep *const gUnk_082C9FC8[];      // 0x082C9FC8 (LANCER_ANIM_*)
extern const struct LancerPhase gUnk_082CA02C[];            // 0x082CA02C (LANCER_*)

void Sub_08046374(struct Enemy *enemy);
void Sub_08046388(struct Enemy *enemy);
void Sub_08046434(struct Enemy *enemy);
void Sub_08046440(struct Enemy *enemy);
void Sub_0804648C(struct Enemy *enemy);
u32 Sub_08046524(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_0804653C(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_08046594(struct Enemy *enemy);
u32 Sub_080465DC(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_08046608(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_0804664C(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_08046678(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_080466F0(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_08046714(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_08046748(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_08046784(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_08046814(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_08046834(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_08046870(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_080468A8(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_080468EC(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_080469B8(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_08046A14(struct Enemy *enemy, struct Lancer *lancer);
u32 Sub_08046A90(struct Enemy *enemy, struct Lancer *lancer);
void Sub_08046AF0(struct Enemy *enemy);
void Sub_08046B1C(struct Enemy *enemy);
void Sub_08046BD0(struct Enemy *enemy);
u32 Sub_08046C24(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08046C6C(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_08046E78(struct Enemy *enemy);
bool32 Sub_08046ED4(struct Enemy *enemy, struct MapRect *rect);
void Sub_08046F1C(struct Enemy *enemy);
void Sub_08046F68(struct Enemy *enemy);
void Sub_0804702C(struct Enemy *enemy);
void Sub_08047058(struct Enemy *enemy);
void Sub_08047164(struct Enemy *enemy);
void Sub_080471F4(struct Enemy *enemy, s32 anim);
void Sub_08047220(struct Lancer *lancer, s32 frameId);
void Sub_080472CC(struct Enemy *enemy, s32 frameId);
void Sub_080473C4(struct Enemy *enemy, s32 frameId);
void Sub_08047408(struct Enemy *enemy);
void Sub_08047458(struct Enemy *enemy, u32 priority);
void Sub_080474B0(struct Enemy *enemy);
bool32 Sub_0804754C(struct Enemy *enemy, struct Lancer *lancer, struct MapOffset *playerPos);
bool32 Sub_080475C4(struct Enemy *enemy);
void Sub_080475D8(struct Enemy *enemy);
void Sub_0804760C(struct Enemy *enemy);
void Sub_080476DC(struct Enemy *enemy);
bool32 Sub_08047730(struct Enemy *enemy, struct MapRect *rect);
u32 Sub_08047778(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_080477C0(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_080479C4(struct Enemy *enemy);
void Sub_08047A20(struct Enemy *enemy);
void Sub_08047A44(void);

void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
void Sub_0801D804(struct Enemy *enemy, s16 x, s16 y, u16 oldHitPoints, u16 hitPoints, u16 maxHitPoints);
void Sub_0801D848(s16 x, s16 y, u16 oldHitPoints, u16 hitPoints, u16 maxHitPoints);
void Sub_0802A920(struct GameState *gs, const struct MapOffset *pos, u8 gear);
void Sub_0802AF60(struct GameState *gs);
void Sub_0802AF8C(struct GameState *gs);
void Sub_0802B5F8(struct GameState *gs, s32 count);
void Sub_0802B8F0(struct GameState *gs);
void Sub_0802E7C4(struct GameState *gs, struct MapOffset *out);

#endif // GUARD_ENGINE_46374_H
