#ifndef GUARD_ENGINE_9F844_H
#define GUARD_ENGINE_9F844_H

#include "engine_9dcf4.h"

// The chain boss itself (see engine_9ca2c.h): intro, fight and end, its body
// on BG 3 and the blocks on the floor that jump when the hand hits it.

// Results of the phase functions of the boss
enum
{
    BOSS_PHASE_CREATE,          // indices into gUnk_083F3EFC
    BOSS_PHASE_INTRO,
    BOSS_PHASE_FIGHT,
    BOSS_PHASE_COLLAPSE,
    BOSS_PHASE_LEAVE,
    BOSS_CONTINUE,
    BOSS_DELETE
};

// Edges Sub_080A0284 draws a column or row more at
#define BODY_EDGE_BOTTOM    (1 << 1)
#define BODY_EDGE_RIGHT     (1 << 3)

// Fields of struct ChainBoss that engine_9ca2c.h leaves as plain bytes
#define BOSS_TILEMAP(boss)      ((u16 *)&(boss)->unk0F5[1])     // 0x0F6
#define BOSS_BLOCK_TILES(boss)  (((struct BossBlockTiles *)(boss)->unk8FE)->tileNum)    // 0x8FE

struct BossBlockTiles
{
    u16 tileNum;                                // 0: not allocated
};

struct BossBlock
{
    /* 0x0 */ struct ChainBoss *boss;
    /* 0x4 */ struct SpriteObj *sprite;
    /* 0x8 */ u8 kind;                          // index into gUnk_083F3EB0
};

struct BossBlockKind
{
    /* 0x0 */ u16 tile;
    /* 0x2 */ u16 jumpSpeed;                    // 8.8
    /* 0x4 */ u8 shape;
    /* 0x5 */ u8 halfHeight;
};

struct BossBlockPlace
{
    /* 0x0 */ s16 x;                            // from the core
    /* 0x2 */ u8 kind;
};

struct BossIntroSkip
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ struct ChainBoss *boss;
    /* 0x8 */ u8 step;
};

typedef s32 (*BossPhaseFunc)(struct ChainBoss *boss);

extern struct ChainBoss *gUnk_02035864;                     // 0x02035864
extern const u16 gUnk_083F0830[];                           // tiles of the blocks
extern const u16 gUnk_083F0910[];                           // tiles of the body
extern const u16 gUnk_083F2B48[];                           // palettes of the body
extern const u16 gUnk_083F2B88[];                           // tilemap of the body
extern const struct BossBlockKind gUnk_083F3EB0[];
extern const struct BossBlockPlace gUnk_083F3ED8[9];
extern const BossPhaseFunc gUnk_083F3EFC[];
extern const struct MapOffset gUnk_083F3F10[];              // BG sizes in pixels
extern const struct EnemyClass gUnk_082337E8;

void Sub_0809F844(struct Task *task, void *data);
s32 Sub_0809F934(struct ChainBoss *boss);
s32 Sub_0809FB04(struct ChainBoss *boss);
s32 Sub_0809FE34(struct ChainBoss *boss);
s32 Sub_0809FEE8(struct ChainBoss *boss);
s32 Sub_080A0074(struct ChainBoss *boss);

// Body
void Sub_080A00C4(void *ctx, void *data);
void Sub_080A00E8(struct Task *task, void *data);
void Sub_080A0100(struct ChainBoss *boss);
bool32 Sub_080A0198(struct GameState *gs, u32 bg, const struct MapOffset *pos, struct MapOffset *out);
bool32 Sub_080A0284(struct GameState *gs, const struct MapOffset *pos, u16 *dest, const u16 *src, s32 width, s32 height,
                    u16 blank, u32 edges);
void Sub_080A0518(struct ChainBoss *boss);

// Blocks
void Sub_080A05E8(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A064C(struct Enemy *enemy);
void Sub_080A06F4(struct Enemy *enemy);
void Sub_080A0704(struct Enemy *enemy);
void Sub_080A0714(struct Enemy *enemy);
void Sub_080A0730(struct Enemy *enemy, struct BossBlock *work);
void Sub_080A07E4(struct Enemy *enemy, struct BossBlock *work);

// Body without the fight, and the skipped intro
void Sub_080A0814(struct GameState *gs);
void Sub_080A08BC(struct Task *task, void *data);
void Sub_080A08F4(struct ChainBoss *boss);
void Sub_080A0928(struct Task *task, void *data);

#endif // GUARD_ENGINE_9F844_H
