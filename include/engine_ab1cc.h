#ifndef GUARD_ENGINE_AB1CC_H
#define GUARD_ENGINE_AB1CC_H

#include "engine_42000.h"
#include "engine_7df58.h"

// Flying boss drawn on background 2 with an arm that turns towards the
// player. It bounces inside the camera area while its scale changes.

#define ARM_BOSS_SPRITE_COUNT   10
#define ARM_BOSS_EDGE_COUNT     4

// ArmBoss.state
enum
{
    ARM_BOSS_START,
    ARM_BOSS_GROW,
    ARM_BOSS_SHRINK,
    ARM_BOSS_CHARGE,
    ARM_BOSS_LAUNCH,
    ARM_BOSS_FLY,
    ARM_BOSS_SLOW_DOWN,
    ARM_BOSS_WAIT
};

struct ArmBossSprites
{
    /* 0x00 */ struct SpriteObj *sprites[ARM_BOSS_SPRITE_COUNT];
};

struct ArmBoss
{
    /* 0x00 */ struct ArmBossSprites *sprites;
    /* 0x04 */ u8 armMatrix;
    /* 0x05 */ u8 coreMatrix;
    /* 0x06 */ u16 scale;                       // of the background, 0x100: full size
    /* 0x08 */ u16 bgAngle;
    /* 0x0A */ u16 coreAngle;
    /* 0x0C */ u8 level;
    /* 0x0D */ u8 state;
    /* 0x0E */ u8 timer;
    /* 0x10 */ struct EnemyVec pos;
    /* 0x18 */ struct EnemyVec speed;
    /* 0x20 */ union EnemyCoord speedIndex;     // into gUnk_08411FB4
    /* 0x24 */ s8 shakeX;
    /* 0x25 */ s8 shakeY;
    /* 0x26 */ u8 armTurn;                      // 1: clockwise, 2: counterclockwise
    /* 0x28 */ u16 armAngle;
    /* 0x2A */ u16 armTarget;
};

// Presses keys for the player during a scene; only START still works
struct ScriptedKeys
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ u8 state;
    /* 0x5 */ u8 timer;                        // frames to hold the keys
    /* 0x6 */ u8 keys;
    /* 0x7 */ u8 done;
};

extern const u8 gUnk_0840A78C[];                            // sprite tiles
extern const u8 gUnk_0840DB8C[];                            // background tiles
extern const u8 gUnk_08411B8C[];                            // background tilemap
extern const u16 gUnk_08411F8C[];                           // palette
extern const u16 gUnk_08411FAC[];                           // smallest scale by level
extern const s32 gUnk_08411FB4[];                           // speeds
extern const u32 gUnk_08412000[];                           // starting speed index by level
extern const u8 gUnk_0841200C[];                            // turning speed of the arm by level
extern const struct AnimCmd *const gUnk_08412030[ARM_BOSS_EDGE_COUNT];

void Sub_080AB1CC(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080AB334(struct Enemy *enemy);
void Sub_080AB414(struct Enemy *enemy);
void Sub_080AB418(struct Enemy *enemy);
void Sub_080AB424(struct Enemy *enemy);
u32 Sub_080AB428(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_080AB42C(struct Enemy *enemy, struct DrillHit *hit);
void Sub_080AB430(struct Enemy *enemy);
void Sub_080AB654(struct Enemy *enemy);
void Sub_080AB7FC(struct Enemy *enemy);
void Sub_080AB9DC(struct GameState *gs);
struct SpriteObj *Sub_080ABA30(struct Enemy *enemy, u8 shapeSize, u16 tile);
void Sub_080ABAFC(struct Enemy *enemy, u16 x, u16 y, u16 scaleX, u16 scaleY, s32 angle);
void Sub_080ABB88(struct GameState *gs, u16 lockFlags);
void Sub_080ABBA4(struct GameState *gs, u16 lockFlags);
void Sub_080ABBC0(struct Task *task, struct ScriptedKeys *script);

#endif // GUARD_ENGINE_AB1CC_H
