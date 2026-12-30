#ifndef GUARD_ENGINE_58EC4_H
#define GUARD_ENGINE_58EC4_H

// Includes engine_42000.h with the 32-bit Sub_0801C030, so it has to come first
#include "engine_5a078.h"
#include "engine_57cfc.h"

// The shot and the shock wave of the guard (enemy types 132 and 133), a block
// that comes and goes, a 32x32 block that cracks open under the drill, and the
// task driving the switch blocks.

// GuardShot.state and GuardWave.state
enum
{
    GUARD_SHOT_START,
    GUARD_SHOT_FLY,
    GUARD_SHOT_REMOVE
};

// Work area of a guard shot
struct GuardShot
{
    /* 0x0 */ u8 state;
    /* 0x1 */ s8 direction;
    /* 0x4 */ struct SpriteObj *sprite;
    /* 0x8 */ struct SpriteAnimState savedAnim;
};

// ENEMY_PHASE of a timed block (index into gUnk_0830AE40)
enum
{
    TIMED_BLOCK_INIT,
    TIMED_BLOCK_WARN,
    TIMED_BLOCK_APPEAR,
    TIMED_BLOCK_SOLIDIFY,
    TIMED_BLOCK_DONE
};

// Work area of a timed block: warns for a while, then turns into a real one as
// soon as nobody stands in its place
struct TimedBlock
{
    /* 0x00 */ u8 unk0[2];
    /* 0x02 */ s8 timer;
    /* 0x04 */ s32 isFree;
    /* 0x08 */ struct SpriteObj *sprite;
    /* 0x0C */ struct SpriteAnimState savedAnim;
    /* 0x14 */ u16 tilesArgB;                   // arguments of Sub_0800EF80
    /* 0x16 */ u16 tilesArgA;
};

struct TimedBlockState
{
    /* 0x0 */ bool32 (*func)(struct Enemy *enemy, struct TimedBlock *block);
    /* 0x4 */ u8 anim;
    /* 0x8 */ s32 unk8;
};

// ENEMY_PHASE of a crack block
enum
{
    CRACK_BLOCK_WAIT,
    CRACK_BLOCK_START,
    CRACK_BLOCK_DRILLED,
    CRACK_BLOCK_RELEASED,
    CRACK_BLOCK_BROKEN,
    CRACK_BLOCK_END,
    CRACK_BLOCK_REMOVE
};

#define CRACK_BLOCK_PIECES 4

// Work area of a crack block, shown as four 16x16 pieces
struct CrackBlock
{
    /* 0x00 */ struct SpriteObj *sprites[CRACK_BLOCK_PIECES];
    /* 0x10 */ u8 isCracked;
    /* 0x11 */ u8 move;                         // index into gUnk_0830F24C, 0: none
    /* 0x12 */ u8 moveStep;
    /* 0x13 */ u8 moveDone;
    /* 0x14 */ s8 direction;                    // direction of the drill
    /* 0x15 */ u8 shakeSide;
    /* 0x16 */ u8 shakeCount;
    /* 0x17 */ u8 isHidden;
    /* 0x18 */ struct SpriteAnimState savedAnims[CRACK_BLOCK_PIECES];
};

// End of a list of offsets
#define CRACK_BLOCK_MOVE_END 0xFF

extern const struct AnimCmd *const gUnk_083099A0[];         // 0x083099A0 (guard shot)
extern const struct AnimOffsetCmd *const gUnk_0830AE10[];   // 0x0830AE10 (guard wave)
extern const struct SpriteFrameTiles gUnk_0830AE18[];       // 0x0830AE18
extern const struct TimedBlockState gUnk_0830AE40[];        // 0x0830AE40
extern const struct AnimCmd *const gUnk_0830B8CC[];         // 0x0830B8CC
extern const struct SpriteFrameTiles gUnk_0830F0D4[CRACK_BLOCK_PIECES][7]; // 0x0830F0D4
extern const struct AnimCmd *const gUnk_0830F1F8[];         // 0x0830F1F8
extern const struct MapOffset *const gUnk_0830F24C[];       // 0x0830F24C
extern const u8 gUnk_0830F65C[];                            // 0x0830F65C (frames of the solid blocks)
extern const u8 gUnk_0830F664[];                            // 0x0830F664 (frames of the open blocks)
extern bool32 (*const gUnk_0830F66C[])(struct SwitchBlocks *blocks); // 0x0830F66C

// Guard shot
void Sub_08058EC4(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08058F58(struct Enemy *enemy);
void Sub_08059028(struct Enemy *enemy);
u32 Sub_08059038(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08059054(struct Enemy *enemy, struct DrillHit *hit);
void Sub_08059058(struct Enemy *enemy);
void Sub_08059074(struct Enemy *enemy);

// Guard wave
void Sub_080590CC(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0805916C(struct Enemy *enemy);
void Sub_08059200(struct Enemy *enemy);
u32 Sub_08059210(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_0805922C(struct Enemy *enemy, struct DrillHit *hit);
void Sub_08059230(struct Enemy *enemy);
void Sub_0805924C(struct Enemy *enemy);
void Sub_080592A0(struct GuardWave *wave);

// Timed block
bool32 Sub_080592B4(struct Enemy *enemy);
bool32 Sub_080592E4(struct Enemy *enemy, struct TimedBlock *block);
bool32 Sub_080592F0(struct Enemy *enemy, struct TimedBlock *block);
bool32 Sub_08059378(struct Enemy *enemy, struct TimedBlock *block);
bool32 Sub_0805945C(struct Enemy *enemy, struct TimedBlock *block);
bool32 Sub_08059478(struct Enemy *enemy, struct TimedBlock *block);
void Sub_08059548(struct Enemy *enemy);
void Sub_080595F0(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0805965C(struct Enemy *enemy);
void Sub_080596E8(struct Enemy *enemy);
u32 Sub_080596F8(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08059704(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_08059708(struct Enemy *enemy, struct DrillHit *hit);
void Sub_0805970C(struct Enemy *enemy);
void Sub_08059728(struct Enemy *enemy);

// Crack block
void Sub_08059790(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080597E8(struct Enemy *enemy);
void Sub_08059A4C(struct Enemy *enemy);
void Sub_08059B18(struct Enemy *enemy);
void Sub_08059B60(struct Enemy *enemy);
u32 Sub_08059BD4(struct Enemy *enemy, struct EnemyHit *hit);
void Sub_08059BD8(struct Enemy *enemy, struct CrackBlock *block, s32 update);
void Sub_08059C64(struct Enemy *enemy, struct CrackBlock *block);
void Sub_08059C88(struct Enemy *enemy, struct CrackBlock *block);
void Sub_08059CF8(struct Enemy *enemy, struct CrackBlock *block, u32 move);
void Sub_08059D04(struct Enemy *enemy, struct CrackBlock *block);
void Sub_08059D90(struct Enemy *enemy, struct CrackBlock *block);

// Switch blocks
void Sub_08059DF8(struct GameState *gs);
void Sub_08059E28(struct GameState *gs);
void Sub_08059E84(struct Task *task, struct SwitchBlocks *blocks);
void Sub_08059EC4(u32 unused, struct SwitchBlocks *blocks);
bool32 Sub_08059ED0(struct SwitchBlocks *blocks);
bool32 Sub_08059EE8(struct SwitchBlocks *blocks);
bool32 Sub_08059F44(struct SwitchBlocks *blocks);

#endif // GUARD_ENGINE_58EC4_H
