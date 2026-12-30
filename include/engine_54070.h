#ifndef GUARD_ENGINE_54070_H
#define GUARD_ENGINE_54070_H

#include "engine_42000.h"
#include "engine_4804c.h"
#include "input.h"

// The second half of the walking boss (enemy type 126): the states and
// graphics of its extending arms (type 127), the debris it kicks up
// (type 227) and the task dropping enemies into the arena.
// Also the collision overlay of the debug menu and the message scene.

#define ENEMY_TYPE_BOSS       126
#define ENEMY_TYPE_DEBRIS     227
#define ENEMY_TYPE_MINION_A   108

#define ARM_PART_COUNT        2
#define ARM_SEGMENT_COUNT     11
#define ARM_JOINT_COUNT       12

// Returned by the state functions in place of the next state
#define ARM_STAY              10
#define ARM_REMOVE            11
#define SPAWNER_STAY          6

// EnemyBoss.armState
#define BOSS_ARM_HIT          1
#define BOSS_ARM_LOST         2

// BossArm.phases
#define ARM_PART_MOVING       0
#define ARM_PART_TURNING      1

#define DIR_RIGHT             2
#define DIR_LEFT              3

struct BossArmState
{
    /* 0x0 */ s32 (*func)();
    /* 0x4 */ u8 kind;
    /* 0x5 */ u8 acceptsCommands;
    /* 0x6 */ u8 hidesSegments;
};

// Work area of the boss, only the part used here
struct EnemyBoss
{
    /* 0x00 */ struct SpriteAnimState *savedAnims;
    /* 0x04 */ struct SpriteObj *sprites[10];
    /* 0x2C */ u8 unk2C[0x2C];
    /* 0x58 */ s16 floorY;
    /* 0x5A */ u8 unk5A[3];
    /* 0x5D */ u8 unk5D_0:3;
               u8 armState:2;                   // BOSS_ARM_*
               u8 unk5D_5:1;
               u8 noGlow:1;
               u8 finished:1;
    /* 0x5E */ u8 unk5E;
    /* 0x5F */ s8 side;                         // DIR_*
    /* 0x60 */ u8 unk60[6];
    /* 0x66 */ u8 armDone;
    /* 0x67 */ u8 unk67[9];
    /* 0x70 */ u8 armPriorities[ARM_PART_COUNT];
    /* 0x72 */ u8 spawnerState;                 // requested by the boss
};

// The chain between the boss and a hand
struct ArmSegments
{
    /* 0x00 */ struct SpriteObj *sprites[ARM_SEGMENT_COUNT];
    /* 0x2C */ u8 visible[ARM_JOINT_COUNT];
    /* 0x38 */ u16 tileNum;
    /* 0x3A */ s16 xs[ARM_JOINT_COUNT];
    /* 0x52 */ s16 ys[ARM_JOINT_COUNT];
    /* 0x6A */ s16 angles[ARM_JOINT_COUNT];
    /* 0x82 */ u8 unk82[2];
    /* 0x84 */ s16 maxAngles[ARM_JOINT_COUNT];
    /* 0x9C */ s16 minAngles[ARM_JOINT_COUNT];
    /* 0xB4 */ u8 unkB4[8];
};

// Work area of an arm. Both of its parts (hand and joint) move on their own.
struct BossArm
{
    /* 0x00 */ struct Enemy *boss;
    /* 0x04 */ struct SpriteObj *sprites[ARM_PART_COUNT];
    /* 0x0C */ struct MapOffset pos[ARM_PART_COUNT];
    /* 0x14 */ struct EnemyVec fixedPos[ARM_PART_COUNT];
    /* 0x24 */ struct EnemyVec turnPos[ARM_PART_COUNT];
    /* 0x34 */ struct EnemyVec speed[ARM_PART_COUNT];
    /* 0x44 */ u8 unk44[2];
    /* 0x46 */ u8 command;
    /* 0x47 */ u8 state;
    /* 0x48 */ u8 ready:1;
               u8 shake:1;
               u8 holding:2;
               u8 recolor:1;
    /* 0x49 */ s8 fallSpeed;
    /* 0x4A */ u8 phases[ARM_PART_COUNT];       // ARM_PART_*
    /* 0x4C */ u8 timers[ARM_PART_COUNT];
    /* 0x4E */ u8 heights[ARM_PART_COUNT];
    /* 0x50 */ u16 angle;                       // 8.8
    /* 0x54 */ struct MapOffset origin;
    /* 0x58 */ s16 wallX[ARM_PART_COUNT];
    /* 0x5C */ s16 playerY;
    /* 0x5E */ s16 handY;
    /* 0x60 */ s16 turnX;
    /* 0x62 */ u8 turned;
    /* 0x64 */ struct ArmSegments *segments;
    /* 0x68 */ struct SpriteAnimState savedAnims[ARM_PART_COUNT];
};

// Work area of a piece of debris (type 227)
struct BossDebris
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ u8 kind;                          // 2: starts right away
    /* 0x5 */ u8 index;
    /* 0x6 */ u8 active;
    /* 0x7 */ u8 offScreen;
    /* 0x8 */ u8 ownsTiles;                     // animates the tiles shared by all pieces
    /* 0x9 */ u8 priorityOffset;
};

#define SPAWNER_ENEMY_COUNT   6

// Runs along the ground to both sides
struct BossShockwave
{
    /* 0x0 */ struct MapOffset pos;
    /* 0x4 */ union EnemyCoord left;
    /* 0x8 */ union EnemyCoord right;
    /* 0xC */ u8 step;
    /* 0xE */ s16 timer;
};

// Drops enemies into the arena
struct BossSpawner
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct Enemy *boss;
    /* 0x08 */ struct Enemy *enemies[SPAWNER_ENEMY_COUNT];
    /* 0x20 */ struct MapOffset leftPos;
    /* 0x24 */ struct MapOffset rightPos;
    /* 0x28 */ u8 count;
    /* 0x29 */ u8 minionCount;
    /* 0x2A */ u8 state;
    /* 0x2B */ u8 step;
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ s16 timer;
    /* 0x30 */ s8 side;                         // DIR_*, -1: not chosen
    /* 0x34 */ struct Task *waveTask;
    /* 0x38 */ struct BossShockwave wave;
};

// Shows the collision type of every block on BG1
struct CollisionOverlay
{
    /* 0x000 */ struct GameState *gs;
    /* 0x004 */ s32 state;
    /* 0x008 */ s32 step;
    /* 0x00C */ u16 tilemap[0x400];
};

struct SceneMessage
{
    /* 0x0 */ u8 id;
    /* 0x1 */ u8 unk1[3];
    /* 0x4 */ u8 keepOpen;
    /* 0x8 */ u32 unk8;
    /* 0xC */ const u8 *text;
};

struct MessageScene
{
    /* 0x000 */ struct GameState *gs;
    /* 0x004 */ u8 state;
    /* 0x005 */ u8 step;
    /* 0x006 */ u8 timer;
    /* 0x007 */ u8 delay;
    /* 0x008 */ u8 hasMore:1;
    /* 0x00C */ u32 textPos;
    /* 0x010 */ const struct SceneMessage *message;
    /* 0x014 */ u8 text[0x100];
    /* 0x114 */ u8 window[0x14];
    /* 0x128 */ struct MapRect screenRect;
    /* 0x130 */ u8 unk130[0x20];
};

typedef s32 (*BossSpawnerFunc)(struct BossSpawner *spawner);
typedef void (*MessageSceneFunc)(struct Task *task, struct MessageScene *scene);

extern struct MessageScene *gUnk_02036018;                  // 0x02036018

extern const u8 gUnk_082F4524[];                            // 0x082F4524 (sprite priorities)
extern const u8 gUnk_083009D0[];                            // 0x083009D0
extern const u8 gUnk_08300A10[][0x200];                     // 0x08300A10
extern const struct AnimOffsetCmd *const gUnk_083044F0[];   // 0x083044F0 (joint positions by ENEMY_ANIM of the boss)
extern const struct AnimCmd gUnk_083046E8[];                // 0x083046E8
extern const struct AnimCmd gUnk_083046F0[];                // 0x083046F0
extern const struct AnimCmd gUnk_083046F8[];                // 0x083046F8
extern const struct AnimCmd gUnk_08304700[];                // 0x08304700
extern const struct AnimCmd gUnk_08304708[];                // 0x08304708
extern const struct BossArmState gUnk_08304710[];           // 0x08304710
extern const struct MapOffset gUnk_08304770[];              // 0x08304770 (debris speeds)
extern const struct AnimCmd gUnk_08304788[];                // 0x08304788
extern const u16 gUnk_08304790[2];                          // 0x08304790 (types dropped by the spawner)
extern const BossSpawnerFunc gUnk_08304794[];               // 0x08304794
extern const u8 gUnk_083047AC[];                            // 0x083047AC (overlay tiles)
extern const u16 gUnk_08304A0C[];                           // 0x08304A0C (overlay palettes)
extern const MessageSceneFunc gUnk_08304A4C[];              // 0x08304A4C

// Boss arms
s32 Sub_08054070(struct Enemy *enemy, struct BossArm *arm);
s32 Sub_08054588(struct Enemy *enemy, struct BossArm *arm);
s32 Sub_080545D4(struct Enemy *enemy, struct BossArm *arm);
s32 Sub_08054764(struct Enemy *enemy, struct BossArm *arm);
s32 Sub_08054788(struct Enemy *enemy, struct BossArm *arm);
void Sub_0805478C(struct Enemy *enemy, struct BossArm *arm);
void Sub_08054870(struct Enemy *enemy, struct BossArm *arm, u32 start);
void Sub_08054924(struct Enemy *enemy, struct BossArm *arm);
void Sub_0805493C(struct Enemy *enemy, struct BossArm *arm, s32 anim);
void Sub_08054964(struct Enemy *enemy, struct BossArm *arm, s32 redraw);
bool32 Sub_08054AF0(struct Enemy *enemy, struct BossArm *arm);
u8 Sub_08054B84(struct Enemy *enemy, struct EnemyBoss *boss);
void Sub_08054B90(struct Enemy *enemy, struct BossArm *arm, s32 done);
void Sub_08054B98(struct Enemy *enemy, struct BossArm *arm);
void Sub_08054C3C(struct Enemy *enemy, struct BossArm *arm, s32 redraw);
void Sub_08054D34(struct Enemy *enemy, struct BossArm *arm);
void Sub_08054DC4(struct Enemy *enemy, s32 direction, s16 *out);
s32 Sub_08054E74(struct Enemy *enemy, struct BossArm *arm);
void Sub_08054EA4(struct Enemy *enemy, s32 state);
void Sub_08054EB8(struct Enemy *enemy, struct BossArm *arm);
void Sub_08054F54(struct Enemy *enemy, struct BossArm *arm);
void Sub_08054F6C(struct Enemy *enemy, struct BossArm *arm);
void Sub_08055000(struct Enemy *enemy, struct BossArm *arm, s32 visible);
void Sub_08055018(struct Enemy *enemy, struct BossArm *arm, s32 x, s32 y);
u8 Sub_08055050(struct Enemy *enemy, struct BossArm *arm, s32 x, s32 y);
void Sub_080550B4(struct Enemy *enemy, struct BossArm *arm, const struct MapOffset *from, const struct MapOffset *to);

// Debris (type 227)
void Sub_080551B4(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08055208(struct Enemy *enemy);
void Sub_08055328(struct Enemy *enemy);
void Sub_0805533C(struct Enemy *enemy);
void Sub_08055350(struct Enemy *enemy);
void Sub_08055370(struct Enemy *enemy, s32 restore);
void Sub_08055400(struct Enemy *enemy, s32 offScreen, s32 hide);
void Sub_08055478(struct Enemy *enemy, s32 redraw);
void Sub_080554DC(struct Enemy *enemy, s32 index);
void Sub_080554E8(void);

// Static sprite
void Sub_08055514(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08055554(struct Enemy *enemy);
void Sub_08055560(struct Enemy *enemy);

// Enemy spawner
struct Task *Sub_0805556C(struct Enemy *boss);
void Sub_080555B8(struct Task *task, struct BossSpawner *spawner);
s32 Sub_080556F0(struct BossSpawner *spawner);
s32 Sub_080556F4(struct BossSpawner *spawner);
s32 Sub_080557CC(struct BossSpawner *spawner);
s32 Sub_08055874(struct BossSpawner *spawner);
s32 Sub_080558B8(struct BossSpawner *spawner);
void Sub_0805591C(struct Task *task, void *data);
void Sub_08055AA4(struct Enemy *boss, s32 mode);

// Collision overlay
void Sub_08055AF8(u16 *dest, u8 attribute);
void Sub_08055B3C(struct GameState *gs, u16 *tilemap);
bool32 Sub_08055BC0(struct CollisionOverlay *overlay);
bool32 Sub_08055C10(struct CollisionOverlay *overlay);
bool32 Sub_08055C60(struct CollisionOverlay *overlay);
void Sub_08055D30(struct Task *task, struct CollisionOverlay *overlay);
void Sub_08055DC4(struct GameState *gs);

// Message scene
void Sub_08055DF4(struct Task *task, struct MessageScene *scene);
void Sub_08055E10(struct Task *task, struct MessageScene *scene);
void Sub_08055E38(struct Task *task, struct MessageScene *scene);
void Sub_08055E58(struct Task *task, struct MessageScene *scene);
void Sub_08055F30(struct Task *task, struct MessageScene *scene);
void Sub_08055F50(struct Task *task, struct MessageScene *scene);
void Sub_08055F88(struct Task *task, struct MessageScene *scene);
void Sub_08055FB4(struct Task *task, struct MessageScene *scene);
void Sub_08055FB8(struct GameState *gs, const struct EnemySpawn *spawn);
bool32 Sub_08056084(void);
void Sub_08056098(struct Task *task, struct MessageScene *scene, u32 state);
void Sub_080560A4(struct MessageScene *scene);
u32 Sub_080560A8(struct MessageScene *scene);

#endif // GUARD_ENGINE_54070_H
