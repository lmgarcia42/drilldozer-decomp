#ifndef GUARD_ENGINE_5A078_H
#define GUARD_ENGINE_5A078_H

// engine_1a004.h returns this as u8, but the callers here treat it as 32-bit
#define Sub_0801C030 Sub_0801C030U8
#include "engine_42000.h"
#undef Sub_0801C030
#include "engine_4804c.h"

// The end of the switch block animation, a short scene played by the player
// sprite, the walkers (enemy types 136-139) with the pieces they break into,
// and the block columns that crumble away from the drilled block (type 140).

#define SWITCH_BLOCK_A          0xC0
#define SWITCH_BLOCK_B          0xC1

#define ENEMY_TYPE_WALKER_A     136
#define ENEMY_TYPE_WALKER_B     137
#define ENEMY_TYPE_WALKER_C     138
#define ENEMY_TYPE_WALKER_D     139
#define ENEMY_TYPE_COLUMN       140
#define ENEMY_TYPE_WALKER_PIECE 0x120

// The switch blocks: one kind is solid while the other one is open
struct SwitchBlocks
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ const u8 *tiles[4];
    /* 0x14 */ u16 timer;
    /* 0x16 */ u8 solidBlock;                   // SWITCH_BLOCK_*
    /* 0x17 */ u8 state;
    /* 0x18 */ u8 delay;
    /* 0x19 */ u8 frame;
    /* 0x1A */ u8 changing:1;
               u8 blocked:1;                    // the player stands inside
};

// The scene started by Sub_0805A330
struct PlayerScene
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ u8 timer;
    /* 0x5 */ u8 state;
    /* 0x6 */ u8 step;
    /* 0x7 */ u8 hidePlayer;
    /* 0x8 */ u8 blinkTimer;
};

// ENEMY_PHASE of a walker (index into gUnk_0830F758)
enum
{
    WALKER_INIT,
    WALKER_WALK,
    WALKER_FALL,
    WALKER_REMOVE,
    WALKER_ATTACK_START,
    WALKER_ATTACK,
    WALKER_ATTACK_END,
    WALKER_HIT,
    WALKER_THROWN
};

// Walker.range: how far ahead the walker may go
#define WALKER_RANGE_SHORT      0xFE
#define WALKER_RANGE_LONG       0xFF

// Work area of a walker
struct Walker
{
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 range;                        // WALKER_RANGE_*
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 affine;
    /* 0x04 */ u8 beaten;
    /* 0x05 */ u8 damageSource;
    /* 0x06 */ u8 kind;                         // spawn parameter
    /* 0x07 */ u8 variant;
    /* 0x08 */ u8 matrixNum;
    /* 0x09 */ u8 attacking;
    /* 0x0A */ u8 attackDelay;
    /* 0x0C */ s32 speedX;
    /* 0x10 */ s32 speedY;
    /* 0x14 */ struct MapRect area;
    /* 0x1C */ struct SpriteObj *sprite;
    /* 0x20 */ u8 unk20[4];
    /* 0x24 */ struct SpriteAnimState savedAnim;
    /* 0x2C */ u8 unk2C[8];
    /* 0x34 */ struct SpriteAffineState savedAffine;
};

struct WalkerState
{
    /* 0x0 */ bool32 (*func)(struct Enemy *enemy, struct Walker *walker);
    /* 0x4 */ u8 animLeft;
    /* 0x5 */ u8 animRight;
    /* 0x8 */ s32 hurts;
};

struct WalkerStats
{
    /* 0x00 */ s32 speedX;
    /* 0x04 */ s32 speedY;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 attackDelay;
};

// Work area of a piece
struct WalkerPiece
{
    /* 0x0 */ u8 timer;
    /* 0x4 */ struct SpriteObj *sprite;
    /* 0x8 */ struct SpriteAnimState savedAnim;
};

// ColumnBlock.state
#define COLUMN_BLOCK_INTACT     0
#define COLUMN_BLOCK_CRUMBLED   1
#define COLUMN_BLOCK_DRILLED    2

// No block left in this direction
#define COLUMN_END              0x7F

struct ColumnBlock
{
    /* 0x0 */ u8 state;                         // COLUMN_BLOCK_*
    /* 0x1 */ u8 unk1[3];
};

// Breaks the blocks of a column one after another
struct ColumnCrumble
{
    /* 0x00 */ u8 active;
    /* 0x01 */ s8 dir;                          // 1: up, -1: down
    /* 0x02 */ u8 step;
    /* 0x03 */ u8 timer;
    /* 0x04 */ s8 delay;
    /* 0x05 */ u8 unk5[3];
    /* 0x08 */ s16 x;
    /* 0x0A */ s16 y;
    /* 0x0C */ s8 index;
    /* 0x10 */ struct Task *task;
    /* 0x14 */ struct Enemy *enemy;
};

// Work area of a block column
struct BlockColumn
{
    /* 0x00 */ u8 loaded:1;
    /* 0x01 */ s8 nextUp;                       // block above the drilled ones, or COLUMN_END
    /* 0x02 */ s8 nextDown;
    /* 0x04 */ u16 flag;                        // game flag set once drilled
    /* 0x06 */ u8 blockSize;                    // 16 or 32
    /* 0x07 */ u8 count;
    /* 0x08 */ u8 solid;                        // leaves solid blocks behind
    /* 0x0C */ struct ColumnBlock *blocks;
    /* 0x10 */ struct ColumnCrumble *up;
    /* 0x14 */ struct ColumnCrumble *down;
};

extern struct Task *gUnk_0203601C;                          // 0x0203601C (switch blocks)
extern u8 gUnk_02036020;                                    // 0x02036020
extern s32 gUnk_030056F8;                                   // 0x030056F8

extern const u8 gUnk_0830F25C[8][2][64];                    // 0x0830F25C (switch block tiles)
extern const u8 gUnk_0830F678[];                            // 0x0830F678
extern const u8 gUnk_0830F67C[];                            // 0x0830F67C
extern void (*const gUnk_0830F680[])(struct PlayerScene *scene); // 0x0830F680
extern const u32 gUnk_0830F688[4][2];                       // 0x0830F688 (walker palettes)
extern const u32 gUnk_0830F6A8[4];                          // 0x0830F6A8 (hit sounds)
extern const struct WalkerStats gUnk_0830F6B8[4][2];        // 0x0830F6B8
extern const struct WalkerState gUnk_0830F758[];            // 0x0830F758
extern const s16 gUnk_0830F7C4[];                           // 0x0830F7C4 (steps of the attack)
extern const struct AnimOffsetCmd *const gUnk_083168A4[];   // 0x083168A4
extern const struct AffineAnimCmd *const gUnk_083168EC[];   // 0x083168EC
extern const struct EnemyType gUnk_083168F4;                // 0x083168F4
extern const struct AnimCmd *const gUnk_0831697C[];         // 0x0831697C
extern const struct EnemyClass gUnk_08233518;               // 0x08233518 (walker pieces)

bool32 Sub_0801C030(struct Enemy *enemy, u8 halfWidth, u8 halfHeight);

// Switch blocks
void Sub_0805A078(struct SwitchBlocks *blocks);
void Sub_0805A0F0(struct Task *task);
bool32 Sub_0805A10C(u32 block);
bool32 Sub_0805A158(struct GameState *gs, u8 kind, u8 *delay, u8 *frame, u32 skip);
void Sub_0805A260(struct GameState *gs, u8 kind);
void Sub_0805A318(u32 value);
u8 Sub_0805A324(void);

// Player scene
void Sub_0805A330(struct GameState *gs);
bool32 Sub_0805A368(void);
void Sub_0805A384(struct Task *task, struct PlayerScene *scene);
void Sub_0805A3E4(struct PlayerScene *scene);
void Sub_0805A454(struct PlayerScene *scene);
void Sub_0805A470(struct Task *task);

// Walkers
bool32 Sub_0805A48C(struct Enemy *enemy, struct Walker *walker);
bool32 Sub_0805A498(struct Enemy *enemy, struct Walker *walker);
bool32 Sub_0805A530(struct Enemy *enemy, struct Walker *walker);
bool32 Sub_0805A55C(struct Enemy *enemy, struct Walker *walker);
bool32 Sub_0805A568(struct Enemy *enemy, struct Walker *walker);
bool32 Sub_0805A584(struct Enemy *enemy, struct Walker *walker);
bool32 Sub_0805A620(struct Enemy *enemy, struct Walker *walker);
bool32 Sub_0805A668(struct Enemy *enemy, struct Walker *walker);
bool32 Sub_0805A764(struct Enemy *enemy, struct Walker *walker);
void Sub_0805A88C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0805A9C4(struct Enemy *enemy);
void Sub_0805AAF4(struct Enemy *enemy);
void Sub_0805AB2C(struct Enemy *enemy);
void Sub_0805AB68(struct Enemy *enemy);
u32 Sub_0805AC30(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_0805AC68(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_0805ACE8(struct Enemy *enemy);
void Sub_0805AD88(struct Enemy *enemy, struct Walker *walker);
void Sub_0805AE08(struct Enemy *enemy, struct Walker *walker);
void Sub_0805AE2C(struct Enemy *enemy, struct Walker *walker);
void Sub_0805AEE8(struct Enemy *enemy, struct Walker *walker);
bool32 Sub_0805AEFC(struct Enemy *enemy);
bool32 Sub_0805AF7C(struct Enemy *enemy);
bool32 Sub_0805AFB0(struct Enemy *enemy, struct Walker *walker);
s32 Sub_0805B058(struct Enemy *enemy);
s32 Sub_0805B068(struct Enemy *enemy);
s32 Sub_0805B09C(struct Enemy *enemy);

// Pieces of a walker
const struct EnemyType *Sub_0805B0D0(void);
void Sub_0805B0D8(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0805B150(struct Enemy *enemy);
void Sub_0805B258(struct Enemy *enemy);
void Sub_0805B268(struct Enemy *enemy);
void Sub_0805B284(struct Enemy *enemy);
u32 Sub_0805B2E0(struct Enemy *enemy, struct EnemyHit *hit);

// Block columns
s32 Sub_0805B2F0(struct Enemy *enemy, struct BlockColumn *column);
s32 Sub_0805B334(struct Enemy *enemy, struct BlockColumn *column);
void Sub_0805B3A0(struct Enemy *enemy, struct BlockColumn *column);
bool32 Sub_0805B410(struct Enemy *enemy, struct BlockColumn *column);
bool32 Sub_0805B438(struct Enemy *enemy, struct BlockColumn *column);
void Sub_0805B454(struct ColumnCrumble *crumble);
void Sub_0805B4A4(struct ColumnCrumble *crumble);
void Sub_0805B4F8(struct ColumnCrumble *crumble);
void Sub_0805B55C(struct ColumnCrumble *crumble);
void Sub_0805B5D0(struct Task *task, struct ColumnCrumble *crumble);
void Sub_0805B6F0(struct Enemy *enemy, struct BlockColumn *column);
void Sub_0805B7EC(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0805B8FC(struct Enemy *enemy);
void Sub_0805B90C(struct Enemy *enemy);
bool32 Sub_0805B9AC(void);

#endif // GUARD_ENGINE_5A078_H
