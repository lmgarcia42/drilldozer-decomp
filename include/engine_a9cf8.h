#ifndef GUARD_ENGINE_A9CF8_H
#define GUARD_ENGINE_A9CF8_H

#include "engine_42000.h"
#include "engine_7df58.h"

// Enemy that walks behind a shield with hit points of its own and thrusts it
// at the player.

#define SHIELD_ENEMY_MAX_HP     30
#define SHIELD_ENEMY_FX_COUNT   2

// Phases, indices into gUnk_0840A760
enum
{
    SHIELD_ENEMY_WALK,
    SHIELD_ENEMY_AIM,
    SHIELD_ENEMY_THRUST,
    SHIELD_ENEMY_HOLD,
    SHIELD_ENEMY_PULL_BACK,
    SHIELD_ENEMY_KNOCKED,
    SHIELD_ENEMY_FALL,
    SHIELD_ENEMY_HIT,
    SHIELD_ENEMY_SHIELD_LOST,
    SHIELD_ENEMY_DEAD,
    SHIELD_ENEMY_IDLE
};

struct ShieldEnemy
{
    /* 0x00 */ struct SpriteObj *body;
    /* 0x04 */ struct SpriteObj *arms;
    /* 0x08 */ struct SpriteObj *fx[SHIELD_ENEMY_FX_COUNT];
    /* 0x10 */ struct SpriteObj *shield;
    /* 0x14 */ struct MapRect shieldRect;
    /* 0x1C */ s16 shieldHp;                    // kept in the high byte of the saved hit points
    /* 0x1E */ s16 maxShieldHp;
    /* 0x20 */ u8 bodyAnim;
    /* 0x21 */ u8 armsAnim;
    /* 0x22 */ u8 shieldAnim;
    /* 0x23 */ u8 turnTimer;
    /* 0x24 */ u8 bounces;
    /* 0x25 */ u8 contact;                      // 1: player next to it, 2: thrusting
    /* 0x26 */ u8 flash;
    /* 0x27 */ u8 shake;
    /* 0x28 */ s32 timer;
    /* 0x2C */ u8 step;
    /* 0x2D */ u8 unk2D;
    /* 0x2E */ u8 unk2E;
    /* 0x2F */ s8 reach;                        // how far the shield is thrust out
    /* 0x30 */ u8 unk30_0:1;
               u8 unk30_1:7;
    /* 0x31 */ u8 shieldGone:1;
               u8 isThrusting:1;
               u8 shieldHit:1;                  // by the last hit
               u8 unk31_3:1;
               u8 hideFx:1;
               u8 unk31_5:1;
               u8 facing:1;                     // 1: right
               u8 prevFacing:1;
    /* 0x32 */ u8 thrustCount;
    /* 0x33 */ u8 isHidden;                     // sprites are freed
    /* 0x34 */ s16 savedX;
    /* 0x36 */ s16 savedY;
    /* 0x38 */ struct SpriteAnimState savedBody;
    /* 0x40 */ struct SpriteAnimState savedShield;
};

typedef bool32 (*ShieldEnemyFunc)(struct Enemy *enemy, struct ShieldEnemy *work);

extern const u16 gUnk_08407CBC[];                           // height of the arms by body frame
extern const u8 gUnk_08407CCE[];                            // thrust speeds
extern const struct SpriteFrameTiles gUnk_0840A1D8[];
extern const struct SpriteFrameTiles gUnk_0840A228[];
extern const struct SpriteFrameTiles gUnk_0840A250[];
extern const struct SpriteFrameTiles gUnk_0840A260[];
extern const struct AnimOffsetCmd *const gUnk_0840A6D8[][2]; // by animation and facing
extern const struct AnimOffsetCmd *const gUnk_0840A710[][2];
extern const struct AnimOffsetCmd *const gUnk_0840A730[][2];
extern const struct AnimOffsetCmd *const gUnk_0840A740[][2];
extern const ShieldEnemyFunc gUnk_0840A760[];

void Sub_080A9CF8(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A9E20(struct Enemy *enemy);
void Sub_080A9EB4(struct Enemy *enemy);
void Sub_080AA108(struct Enemy *enemy);
void Sub_080AA158(struct Enemy *enemy);
bool32 Sub_080AA19C(struct Enemy *enemy, struct MapRect *rect);
u32 Sub_080AA234(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_080AA2E8(struct Enemy *enemy, struct DrillHit *hit);
void Sub_080AA5A0(struct Enemy *enemy);
void Sub_080AA5DC(struct Enemy *enemy);
void Sub_080AA608(struct Enemy *enemy);
void Sub_080AA63C(struct Enemy *enemy);
u32 Sub_080AA690(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_080AA730(struct Enemy *enemy);
bool32 Sub_080AA734(struct Enemy *enemy, struct ShieldEnemy *work);
bool32 Sub_080AA7B0(struct Enemy *enemy, struct ShieldEnemy *work);
bool32 Sub_080AA858(struct Enemy *enemy, struct ShieldEnemy *work);
bool32 Sub_080AA918(struct Enemy *enemy, struct ShieldEnemy *work);
bool32 Sub_080AA964(struct Enemy *enemy, struct ShieldEnemy *work);
bool32 Sub_080AAA48(struct Enemy *enemy, struct ShieldEnemy *work);
bool32 Sub_080AAA84(struct Enemy *enemy, struct ShieldEnemy *work);
bool32 Sub_080AAB1C(struct Enemy *enemy, struct ShieldEnemy *work);
bool32 Sub_080AAC28(struct Enemy *enemy, struct ShieldEnemy *work);
bool32 Sub_080AAC68(struct Enemy *enemy, struct ShieldEnemy *work);
bool32 Sub_080AAC88(struct Enemy *enemy, struct ShieldEnemy *work);
s32 Sub_080AAC8C(struct Enemy *enemy);
bool32 Sub_080AAE78(s32 anim, u8 *current, struct SpriteObj *sprite);
void Sub_080AAE9C(struct Enemy *enemy, struct ShieldEnemy *work, u8 phase);
void Sub_080AAEC4(struct Enemy *enemy);
void Sub_080AAF10(struct Enemy *enemy);
void Sub_080AAF5C(struct Enemy *enemy, struct ShieldEnemy *work);
void Sub_080AAF7C(struct Enemy *enemy, struct ShieldEnemy *work);
void Sub_080AAFF4(struct Enemy *enemy, struct ShieldEnemy *work);
void Sub_080AB028(struct Enemy *enemy, struct ShieldEnemy *work);
void Sub_080AB09C(struct Enemy *enemy);

#endif // GUARD_ENGINE_A9CF8_H
