#ifndef GUARD_ENGINE_22050_H
#define GUARD_ENGINE_22050_H

#include "global.h"
#include "irq_dma.h"
#include "map_layer.h"
#include "game_state.h"

// Item-get / money effects, camera gates, item capsules and the moving
// platforms the player can stand on.

#define OBJECT_INDEX_NONE        0xFF
#define PATH_DIR_NONE            20

// ---------------------------------------------------------------- Enemies

struct Enemy;

// Copy of a placed room object
struct EnemySpawn
{
    /* 0x0 */ u16 param;
    /* 0x2 */ s16 x;
    /* 0x4 */ s16 y;
    /* 0x6 */ u16 type;
    /* 0x8 */ u8 index;
    /* 0xA */ u16 unkA;
};

// Argument of the object search filter 0
#ifndef GUARD_STRUCT_OBJECT_PARAM_MATCH
#define GUARD_STRUCT_OBJECT_PARAM_MATCH
struct ObjectParamMatch
{
    /* 0x0 */ u16 value;
    /* 0x2 */ u8 part;                          // 1: high byte of the parameter, 2: low byte
};
#endif

struct EnemyHit
{
    u32 damage:8;
    u32 unk8:8;
    u32 kind:3;
    u32 silent:1;
};

struct EnemyVec;

// Moves whatever stands on a platform. Returns 0 (left it), 1 or 2
typedef s32 (*PlatformFunc)(const struct MapRect *rect, const struct MapOffset *pos, const struct MapOffset *prevPos, struct EnemyVec *push, struct Enemy **platform);

struct PlatformInfo
{
    /* 0x0 */ PlatformFunc func;
    /* 0x4 */ u8 kind;
};

struct EnemyClass
{
    /* 0x00 */ u32 unk00[13];
    /* 0x34 */ const struct PlatformInfo *platform;
};

// 16.16 coordinate
union EnemyCoord
{
    s32 fixed;
    struct
    {
        u16 frac;
        s16 pixel;
    } part;
};

struct EnemyVec
{
    /* 0x0 */ union EnemyCoord x;
    /* 0x4 */ union EnemyCoord y;
};

struct Enemy
{
    /* 0x00 */ struct Task *task;
    /* 0x04 */ const struct EnemyClass *class;
    /* 0x08 */ const void *type;
    /* 0x0C */ struct GameState *gs;
    /* 0x10 */ struct Enemy *parent;
    /* 0x14 */ u8 index;                        // index of the room object
    /* 0x16 */ u16 typeId;
    /* 0x18 */ u16 param;
    /* 0x1A */ u16 flags;
    /* 0x1C */ u16 state;
    /* 0x20 */ struct MapOffset spawnPos;
    /* 0x24 */ struct MapOffset pos;
    /* 0x28 */ struct MapOffset prevPos;
    /* 0x2C */ struct MapRect hitRect;
    /* 0x34 */ struct MapRect drillRect;
    /* 0x3C */ struct MapRect body;
    /* 0x44 */ struct EnemyVec fixedPos;
    /* 0x4C */ struct EnemyVec speed;
    /* 0x54 */ s8 direction;
    /* 0x56 */ s16 hitPoints;
    /* 0x58 */ s16 maxHitPoints;
    /* 0x5A */ u8 unk5A[0x19];
    /* 0x73 */ u8 unk73;
    /* 0x74 */ u8 step;
    /* 0x75 */ u8 stepTimer;
    /* 0x76 */ u8 phase;
    /* 0x78 */ u32 unk78;
    /* 0x7C */ u32 work[32];                    // layout depends on the enemy type
};

#define ENEMY_WORK(enemy, name) ((struct name *)(enemy)->work)

// Points every rectangle of the enemy at its body
#define ENEMY_SYNC_RECTS(enemy) ((enemy)->hitRect = (enemy)->drillRect = (enemy)->body)

// ---------------------------------------------------------------- Item-get effects

// Cutscene shown when the player picks up a gear
struct ItemScene
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct SpriteObj *spriteA;
    /* 0x08 */ struct SpriteObj *spriteB;
    /* 0x0C */ u8 unk0C[0x3C];
    /* 0x48 */ u8 burstDone;
    /* 0x49 */ u8 state;
    /* 0x4A */ u8 timer;
    /* 0x4B */ u8 lettersDone;
    /* 0x4C */ u8 ending;
    /* 0x4D */ u8 choice;                       // answer given to the continue prompt, 0: continue
    /* 0x50 */ s32 promptDone;
};

struct SceneShake
{
    /* 0x0 */ struct ItemScene *scene;
    /* 0x4 */ s8 offset;
};

struct SceneBurst
{
    /* 0x0 */ struct ItemScene *scene;
    /* 0x4 */ u16 tileNum;
    /* 0x6 */ u8 spawned;
    /* 0x7 */ u8 finished;
    /* 0x8 */ u8 timer;
};

struct SceneExplosion
{
    /* 0x0 */ struct SceneBurst *burst;
    /* 0x4 */ struct SpriteObj *sprite;
};

struct SceneFlyAway
{
    /* 0x0 */ u32 unk0[2];
    /* 0x8 */ struct SpriteObj *sprite;
    /* 0xC */ struct ItemScene *scene;
};

struct SceneLetters
{
    /* 0x0 */ struct ItemScene *scene;
    /* 0x4 */ u16 tileNum;
    /* 0x6 */ u8 arrived;
    /* 0x7 */ u8 finished;
};

#define SCENE_LETTER_COUNT 8

struct SceneLetter
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ struct SceneLetters *group;
    /* 0x8 */ s16 targetX;
    /* 0xA */ u8 index;
    /* 0xB */ u8 state;
    /* 0xC */ u8 delay;
};

#define MONEY_DIGIT_COUNT 5

struct MoneyDisplay
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct SpriteObj *digits[MONEY_DIGIT_COUNT];
    /* 0x18 */ struct SpriteObj *icon;
};

struct SceneDebris
{
    /* 0x00 */ struct ItemScene *scene;
    /* 0x04 */ struct SpriteObj *sprite;
    /* 0x08 */ union EnemyCoord x;
    /* 0x0C */ union EnemyCoord y;
    /* 0x10 */ s32 speedX;
    /* 0x14 */ s32 speedY;
};

// ---------------------------------------------------------------- Enemy work areas

// What an item capsule does once it is collected
struct CapsuleItem
{
    /* 0x0 */ u16 typeId;           // 0xFFFF ends the table
    /* 0x4 */ void (*collect)(struct Enemy *enemy);
    /* 0x8 */ s32 result;
};

struct CapsuleWork
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct SpriteObj *shine;
    /* 0x08 */ const struct AnimCmd *anim;
    /* 0x0C */ u32 unk0C;
    /* 0x10 */ const struct CapsuleItem *item;
    /* 0x14 */ u8 state;
    /* 0x15 */ u8 collected;
    /* 0x16 */ u16 flag;
    /* 0x18 */ u8 collectable:1;
               u8 covered:1;        // was inside a block at first
               u8 wasAffine:1;
    /* 0x1C */ struct SpriteAnimState savedAnim;
    /* 0x24 */ struct SpriteAffineState savedAffine;
    /* 0x30 */ struct SpriteAnimState savedShineAnim;
    /* 0x38 */ struct SpriteAffineState savedShineAffine;
};

// Pixels of the block tile cleared by one step of a dissolve pattern
struct DissolveRect
{
    /* 0x0 */ u8 left;
    /* 0x1 */ u8 top;
    /* 0x2 */ u8 right;
    /* 0x3 */ u8 bottom;
};

struct DissolveWork
{
    /* 0x00 */ u32 done;
    /* 0x04 */ u8 state;
    /* 0x05 */ u8 step;
    /* 0x06 */ u8 timer;
    /* 0x07 */ u8 pattern;
    /* 0x08 */ u8 pixels[64];
};

// Scrolls the camera to a point and holds it there
struct CameraPanWork
{
    /* 0x0 */ struct MapOffset target;
    /* 0x4 */ u8 state;
    /* 0x5 */ u8 done;
};

// Confines the camera until a condition is met
struct CameraGateWork
{
    /* 0x00 */ struct MapRect screen;       // area grown to at least one screen
    /* 0x08 */ struct MapRect area;
    /* 0x10 */ u8 condition;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u16 flag;
};

struct PlatformWork
{
    /* 0x00 */ struct SpriteObj *left;
    /* 0x04 */ struct SpriteObj *right;
    /* 0x08 */ s8 dir;
    /* 0x09 */ u8 speed;
    /* 0x0A */ u8 state;
    /* 0x0B */ u8 timer;
    /* 0x0C */ u8 flag;
    /* 0x0D */ u8 touching:1;
    /* 0x0E */ u8 unk0E;
    /* 0x0F */ u8 reversed;
};

// The player as seen by platforms
struct PlatformRider
{
    /* 0x0 */ s32 state;
};

typedef bool32 (*GateConditionFunc)(struct Enemy *enemy, const struct MapRect *area);

extern struct Enemy *gUnk_02035888;                         // 0x02035888

extern const u8 gUnk_08235F04[];                            // 0x08235F04
extern const u8 gUnk_0823E384[];                            // 0x0823E384
extern const u8 gUnk_0823EA04[];                            // 0x0823EA04
extern const struct SpriteTemplate gUnk_0823ECC4;           // 0x0823ECC4
extern const struct SpriteTemplate gUnk_0823ECC8;           // 0x0823ECC8
extern const u8 gUnk_0823ECCC[];                            // 0x0823ECCC
extern const struct AnimCmd gUnk_0823ECEC[];                // 0x0823ECEC
extern const struct AnimCmd gUnk_0823ED10[];                // 0x0823ED10
extern const u8 gUnk_0823ED30[];                            // 0x0823ED30
extern const struct AnimCmd gUnk_0823ED80[][2];             // 0x0823ED80
extern const struct AnimCmd gUnk_0823EDD0[];                // 0x0823EDD0
extern const struct CapsuleItem gCapsuleItems[10];          // 0x08240464
extern const struct AffineAnimCmd gUnk_082404DC[];          // 0x082404DC
extern const struct AffineAnimCmd gUnk_082404F4[];          // 0x082404F4
extern const struct AnimCmd gUnk_0824052C[];                // 0x0824052C
extern const struct AnimCmd *const gUnk_0824058C[];         // 0x0824058C
extern const struct AnimCmd *const gUnk_08240654[];         // 0x08240654
extern const struct SpriteFrameTiles gUnk_082406A0[];       // 0x082406A0
extern const struct DissolveRect *const gDissolvePatterns[4]; // 0x08240738
extern const GateConditionFunc gGateConditions[];           // 0x0824074C
extern const u8 gUnk_0824C240[];                            // 0x0824C240

// Item-get effects
void Sub_08022050(struct ItemScene *scene);
void Sub_08022078(struct Task *task, struct SceneShake *shake);
void Sub_080220D8(struct ItemScene *scene);
void Sub_08022128(struct Task *task, struct SceneBurst *burst);
void Sub_08022284(struct Task *task, struct SceneBurst *burst);
void Sub_080222B4(struct Task *task, struct SceneExplosion *explosion);
void Sub_080222F0(struct ItemScene *scene);
void Sub_080223A4(struct Task *task, struct SceneFlyAway *fly);
void Sub_080223F8(struct ItemScene *scene);
void Sub_080224B0(struct Task *task, struct SceneLetter *letter);
const u8 *Sub_080225B8(void);
const u8 *Sub_080225C0(void);
void Sub_080225C8(struct GameState *gs);
void Sub_0802268C(struct GameState *gs);
void Sub_080226F0(struct GameState *gs);
void Sub_08022730(struct Task *task, void *arg);
bool32 Sub_08022734(struct ItemScene *scene, s32 x, s32 y, s32 kind);
void Sub_08022854(struct Task *task, struct SceneDebris *debris);

// Item capsules
void Sub_080228CC(struct Enemy *enemy);
bool32 Sub_08022AC4(struct Enemy *enemy);
s32 Sub_08022AC8(struct Enemy *enemy, struct EnemyHit *hit);
void Sub_08022B0C(struct Enemy *enemy);
void Sub_08022B74(struct Enemy *enemy);
void Sub_08022C24(struct Enemy *enemy);
const struct CapsuleItem *Sub_08022CE8(s32 typeId);
void Sub_08022D14(struct Enemy *enemy);
void Sub_08022D30(struct Enemy *enemy);
struct SpriteObj *Sub_08022D48(struct Enemy *enemy);
void Sub_08022D88(struct Enemy *enemy);
void Sub_08022E14(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08022E80(struct Enemy *enemy);
void Sub_08022EE0(struct Enemy *enemy);
void Sub_08022F3C(struct Enemy *enemy);

// Dissolving block
void Sub_08022F7C(struct Enemy *enemy);
void Sub_08022FB0(struct Enemy *enemy);
void Sub_08023000(struct Enemy *enemy);
void Sub_08023018(struct Task *task, struct Enemy *enemy);

// Camera pans
void Sub_08023204(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08023274(struct Enemy *enemy);
u32 Sub_08023354(struct Enemy *enemy);
void Sub_0802337C(struct Enemy *enemy);
void Sub_0802339C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0802340C(struct Enemy *enemy);
u32 Sub_08023514(struct Enemy *enemy);
void Sub_0802353C(struct Enemy *enemy);

// Camera gates
void Sub_0802355C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08023690(struct Enemy *enemy);
void Sub_08023844(struct GameState *gs, const struct MapRect *area, struct MapRect *out);
bool32 Sub_08023914(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_08023924(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_08023934(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_08023960(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_080239C4(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_080239E8(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_08023A0C(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_08023A1C(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_08023A2C(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_08023A3C(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_08023A4C(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_08023A5C(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_08023A6C(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_08023A7C(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_08023A8C(struct Enemy *enemy, const struct MapRect *area);
bool32 Sub_08023A9C(struct Enemy *enemy, s32 typeId, const struct MapRect *area);
void Sub_08023AEC(struct Enemy *enemy);
void Sub_08023D5C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08023DCC(struct Enemy *enemy);

// Path-following platform
void Sub_08023F24(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08023F94(struct Enemy *enemy);
void Sub_0802408C(struct Enemy *enemy);
void Sub_080240A8(struct Enemy *enemy);
void Sub_080240C0(struct Enemy *enemy);
u32 Sub_080240F0(void);
u32 Sub_080240F4(void);
bool32 Sub_080240F8(struct Enemy *enemy);
bool32 Sub_08024240(struct Enemy *enemy);
void Sub_080242C4(struct Enemy *enemy, u8 dir);
void Sub_080242E0(struct Enemy *enemy, s32 force);
void Sub_080243E0(struct Enemy *enemy, u8 dir);
void Sub_0802443C(struct Enemy *enemy, struct SpriteObj *left, struct SpriteObj *right);
void Sub_08024494(struct Enemy *enemy, const struct MapOffset *pos, struct MapRect *out);
void Sub_080244BC(struct Enemy *enemy, struct SpriteObj **left, struct SpriteObj **right);
void Sub_08024570(struct SpriteObj *left, struct SpriteObj *right);
void Sub_08024584(struct SpriteObj *sprite, s32 timer, s32 reversed, s32 applyOnly);
struct Enemy *Sub_0802479C(const struct MapRect *rect, const struct MapOffset *pos, const struct MapOffset *prevPos, s32 *kind);

#endif // GUARD_ENGINE_22050_H
