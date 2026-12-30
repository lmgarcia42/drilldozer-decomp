#ifndef GUARD_ENGINE_408A4_H
#define GUARD_ENGINE_408A4_H

#include "global.h"
#include "map_layer.h"
#include "game_state.h"
#include "engine_1a004.h"

// Boss that rises to send out carriers, the carriers flying in with an enemy
// each, and the cargo sprite hanging from a carrier.

// Behaviour state between struct Enemy's common fields and its work area
#define ENEMY_TIMER(enemy)  ((enemy)->unk72[1])     // 0x73
#define ENEMY_STEP(enemy)   ((enemy)->unk72[2])     // 0x74
#define ENEMY_COUNT2(enemy) ((enemy)->unk72[3])     // 0x75
#define ENEMY_PHASE(enemy)  ((enemy)->unk72[4])     // 0x76

// The work area (0x7C) depends on the enemy type
#define ENEMY_WORK(enemy, name) ((struct name *)((enemy)->unk72 + 10))

#define CARRIER_EMPTY       0xFFFF  // Carrier.typeId without an enemy
#define CARRIER_WAVE_SIZE   4

// Results of the boss phase functions; smaller values are the next phase
#define BOSS_PHASE_KEEP     8
#define BOSS_REMOVED        9

// CarrierBoss.signal
#define CARRIER_SIGNAL_EXPLODE  1
#define CARRIER_SIGNAL_LEAVE    2

struct CarrierBoss
{
    /* 0x00 */ struct SpriteObj *sprites[2];
    /* 0x08 */ struct MapOffset start;          // path of the carriers
    /* 0x0C */ struct MapOffset end;
    /* 0x10 */ u16 timer;
    /* 0x12 */ s16 spacing;
    /* 0x14 */ u8 firstLoaded;                  // carriers before this one are empty
    /* 0x15 */ u8 loadedCount;
    /* 0x16 */ u8 loadedMax;
    /* 0x17 */ u8 waveDone;
    /* 0x18 */ u8 signal;                       // CARRIER_SIGNAL_*, read by the carriers
    /* 0x19 */ u8 firstWaveSent;
    /* 0x1A */ u8 carrierCount;
    /* 0x1B */ u8 hpBarId;
    /* 0x1C */ u8 shake:1;
               u8 vulnerable:1;
               u8 raised:1;
    /* 0x20 */ struct SpriteAnimState savedAnims[2];
};

// Carrier.state
enum
{
    CARRIER_START,
    CARRIER_ARRIVE,
    CARRIER_DROP,
    CARRIER_CLOSE,
    CARRIER_DEPART,
    CARRIER_EXPLODE,
    CARRIER_IDLE
};

struct Carrier
{
    /* 0x00 */ struct SpriteObj *sprites[2];
    /* 0x08 */ struct Enemy *boss;
    /* 0x0C */ struct Enemy *cargo;
    /* 0x10 */ struct MapOffset start;
    /* 0x14 */ struct MapOffset end;
    /* 0x18 */ s16 targetX;
    /* 0x1A */ u16 speed;
    /* 0x1C */ u16 typeId;                      // enemy type of the cargo
    /* 0x1E */ u8 state;
    /* 0x1F */ u8 dropped;
    /* 0x20 */ u8 anim;
    /* 0x24 */ struct SpriteAnimState savedAnim;
};

struct Cargo
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ u16 typeId;
};

typedef u32 (*CarrierBossFunc)(struct Enemy *enemy, struct CarrierBoss *boss);

extern const u8 gUnk_082BB628[];                            // 0x082BB628 (BG tiles, lowered)
extern const u8 gUnk_082BB688[];                            // 0x082BB688 (BG tiles, raised)
extern const struct AnimCmd gUnk_082BB6E8[];                // 0x082BB6E8
extern const struct SpriteFrameTiles gUnk_082BB6F8[];       // 0x082BB6F8
extern const struct AnimCmd gUnk_082BB700[];                // 0x082BB700
extern const struct AnimCmd *const gUnk_082BB718[];         // 0x082BB718
extern const struct SpriteFrameTiles gUnk_082BB738[];       // 0x082BB738
extern const struct AnimCmd gUnk_082BB740[];                // 0x082BB740
extern const u16 gUnk_082BB748[];                           // 0x082BB748 (enemy types of the first wave)
extern const CarrierBossFunc gUnk_082BB750[];               // 0x082BB750
extern const s8 gUnk_082BB770[8][2];                        // 0x082BB770 (x and y of the explosions)

void Sub_080408A4(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080409C8(struct Enemy *enemy);
void Sub_08040A18(struct Enemy *enemy);
void Sub_08040A30(struct Enemy *enemy);
void Sub_08040A68(struct Enemy *enemy);
u32 Sub_08040AC4(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08040AC8(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_08040B40(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_08040B98(struct Enemy *enemy);
u32 Sub_08040BC4(struct Enemy *enemy, struct CarrierBoss *boss);
u32 Sub_08040C5C(struct Enemy *enemy, struct CarrierBoss *boss);
u32 Sub_08040D0C(struct Enemy *enemy, struct CarrierBoss *boss);
u32 Sub_08040D94(struct Enemy *enemy, struct CarrierBoss *boss);
u32 Sub_08040F1C(struct Enemy *enemy, struct CarrierBoss *boss);
u32 Sub_08040F64(struct Enemy *enemy, struct CarrierBoss *boss);
u32 Sub_08040FDC(struct Enemy *enemy, struct CarrierBoss *boss);
u32 Sub_08041030(struct Enemy *enemy, struct CarrierBoss *boss);
void Sub_080411BC(struct Enemy *enemy, struct CarrierBoss *boss, u32 phase);
void Sub_080411D0(struct Enemy *enemy, struct CarrierBoss *boss);
void Sub_08041248(struct Enemy *enemy, struct CarrierBoss *boss);
void Sub_080412C8(struct Enemy *enemy, struct CarrierBoss *boss);
void Sub_080412E0(struct Enemy *enemy, struct CarrierBoss *boss, u32 redraw);
void Sub_0804131C(struct Enemy *enemy, struct CarrierBoss *boss, u32 raised);
s32 Sub_080413B0(struct Enemy *enemy);
void Sub_08041420(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08041494(struct Enemy *enemy);
void Sub_0804176C(struct Enemy *enemy);
void Sub_08041784(struct Enemy *enemy);
void Sub_080417A8(struct Enemy *enemy);
void Sub_080417F8(struct Enemy *enemy);
void Sub_08041824(struct Enemy *enemy);
void Sub_080418A4(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080418DC(struct Enemy *enemy);
void Sub_080418FC(struct Enemy *enemy);
void Sub_08041908(struct Enemy *enemy);
void Sub_08041914(struct Enemy *enemy);
void Sub_08041930(struct Enemy *enemy, u32 typeId);

#endif // GUARD_ENGINE_408A4_H
