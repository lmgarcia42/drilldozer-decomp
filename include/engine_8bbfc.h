#ifndef GUARD_ENGINE_8BBFC_H
#define GUARD_ENGINE_8BBFC_H

#include "engine_8a790.h"
#include "charge_fx.h"

// The three parts of the boss that are drilled one map at a time (maps 0x4E to
// 0x50), the floor launchers and extra sprites of the fight, and the tasks
// that carry the fight from one map to the next.

#define BOSS_PART_COUNT     3
#define BOSS_PART_MAP       0x4E                // map of the first part
#define BOSS_PART_DESTROYED 0x8000              // GameVar 0..2, else its hit points

#define MAP_BOSS_LOBBY      0x4D
#define MAP_BOSS_FIGHT      0x98

#define LAUNCHER_COUNT      3
#define BOSS_CHIP_COUNT     5

struct BossPart
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ struct SpriteAnimState anim;
    /* 0xC */ u8 part;
    /* 0xD */ u8 lastHitId;
    /* 0xE */ u8 frame;
};

// Floor launchers next to the boss
struct Launchers
{
    /* 0x00 */ struct SpriteObj *sprites[LAUNCHER_COUNT];
    /* 0x0C */ struct Boss *boss;
    /* 0x10 */ struct SpriteAnimState anims[LAUNCHER_COUNT];
    /* 0x28 */ u8 timers[LAUNCHER_COUNT];
    /* 0x2B */ u8 anim[LAUNCHER_COUNT];
    /* 0x2E */ u8 state;
};

// Extra sprites that follow the boss
struct BossBeam
{
    /* 0x0 */ struct SpriteObj *sprites[3];
    /* 0xC */ struct Boss *boss;
};

struct BossShell
{
    /* 0x00 */ struct SpriteObj *sprites[6];
    /* 0x18 */ struct Boss *boss;
};

struct BossEyes
{
    /* 0x0 */ struct SpriteObj *sprites[2];
    /* 0x8 */ struct Boss *boss;
};

struct BossHitArea
{
    /* 0x0 */ u8 done;
    /* 0x1 */ u8 damage;
};

// Time limit of the boss part maps
struct BossCountdown
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ u32 unk4;
    /* 0x8 */ s32 step;
    /* 0xC */ u16 timer;
    /* 0xE */ u16 exitTimer;
};

struct PartExplosion
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ u8 part;
    /* 0x5 */ u8 timer;
};

struct PalettePulse
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ s32 falling;
    /* 0x8 */ u16 offset;
    /* 0xA */ u8 level;
};

struct BossTalk
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ u8 scene;
    /* 0x5 */ u8 step;
    /* 0x6 */ u8 keepLocked;
};

struct TileAnim
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ s32 frame;
    /* 0x8 */ s32 step;
    /* 0xC */ u16 unkC;
    /* 0xE */ u16 timer;
};

struct BossChip
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ u16 tileNum;
    /* 0x6 */ u8 delay;
    /* 0x7 */ u8 frame;
    /* 0x8 */ u8 timer;
};

extern const struct EnemyClass gUnk_082332FC;               // 0x082332FC (smoke)
extern const u8 gUnk_083AB788[3][0x800];                    // 0x083AB788
extern const s8 gUnk_083B230C[4][2];                        // 0x083B230C (angle, radius)
extern const u8 gUnk_083B2314[BOSS_PART_COUNT];             // 0x083B2314 (extra hit points)
extern const struct AnimCmd *const gUnk_083B4B38[BOSS_PART_COUNT]; // 0x083B4B38
extern const struct AnimCmd *const gUnk_083B4BAC[3];        // 0x083B4BAC (launchers)
extern const u16 gUnk_083B4BB8[6][4];                       // 0x083B4BB8 (x, y, shape and size, tile)
extern const s8 gUnk_083B4BE8[2][2];                        // 0x083B4BE8
extern const struct AnimCmd *const gUnk_083B4BFC[1];        // 0x083B4BFC
extern const struct EntityTemplate gUnk_083B4C00;           // 0x083B4C00
extern const struct MapOffset gUnk_083B4C28[BOSS_CHIP_COUNT]; // 0x083B4C28
extern const struct SpriteTemplate gUnk_083B4C3C;           // 0x083B4C3C

void Sub_0808BBFC(struct Enemy *enemy);
void Sub_0808BCB8(struct Enemy *enemy);
void Sub_0808BE50(struct Enemy *enemy);
void Sub_0808BEAC(struct Enemy *enemy);
void Sub_0808BF38(struct Enemy *enemy);
void Sub_0808BF50(struct Enemy *enemy);
u32 Sub_0808C0C4(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_0808C124(struct Enemy *enemy, struct DrillHit *hit);
void Sub_0808C160(struct Enemy *enemy);
void Sub_0808C240(struct Enemy *enemy);
void Sub_0808C2D4(struct Enemy *enemy);
u32 Sub_0808C2D8(struct Enemy *enemy, struct DrillHit *hit);
void Sub_0808C3AC(struct Enemy *enemy);
void Sub_0808C3B0(struct Enemy *enemy);
void Sub_0808C428(struct Enemy *enemy);
void Sub_0808C610(struct Enemy *enemy);
void Sub_0808C62C(struct Enemy *enemy);
void Sub_0808C658(struct Enemy *enemy);
void Sub_0808C718(struct Enemy *enemy, u32 state);
void Sub_0808C720(struct Enemy *enemy);
void Sub_0808C7F4(struct Enemy *enemy);
void Sub_0808C82C(struct Enemy *enemy);
void Sub_0808C84C(struct Enemy *enemy);
void Sub_0808C858(struct Enemy *enemy);
void Sub_0808C92C(struct Enemy *enemy);
void Sub_0808C9A0(struct Enemy *enemy);
void Sub_0808C9F8(struct Enemy *enemy);
void Sub_0808CA14(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0808CA1C(struct Enemy *enemy);
u32 Sub_0808CA34(struct Enemy *enemy, struct EnemyHit *hit);
void Sub_0808CA40(struct Enemy *enemy);
void Sub_0808CAAC(struct Enemy *enemy);
void Sub_0808CB20(struct Enemy *enemy);
void Sub_0808CB3C(struct Task *task, void *data);
void Sub_0808CC88(struct Task *task, void *data);
void Sub_0808CD54(struct GameState *gs);
void Sub_0808CDBC(struct Task *task, struct BossScene *scene);
u32 Sub_0808CE44(struct GameState *gs, u8 showHp);
void Sub_0808CECC(struct Task *task, struct PalettePulse *pulse);
void Sub_0808CF3C(struct Task *task, void *data);
void Sub_0808CFFC(struct Enemy *enemy);
void Sub_0808D024(struct Task *task, struct TileAnim *anim);
void Sub_0808D0A0(struct Enemy *enemy, struct Boss *boss, u32 paused);
bool32 Sub_0808D128(struct GameState *gs, s16 x, s16 y);
bool32 Sub_0808D174(struct Entity *entity, struct BossChip *chip);
void Sub_0808D1A8(struct Entity *entity, struct BossChip *chip);
void Sub_0808D214(struct Entity *entity, struct BossChip *chip);
void Sub_0808D228(struct Entity *entity, struct BossChip *chip);
void Sub_0808D25C(struct Entity *entity, struct BossChip *chip);
bool32 Sub_0808D268(struct BossChip *chip, s16 x, s16 y);

#endif // GUARD_ENGINE_8BBFC_H
