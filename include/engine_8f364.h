#ifndef GUARD_ENGINE_8F364_H
#define GUARD_ENGINE_8F364_H

#include "engine_8d2bc.h"

// Callbacks of the BG3 boss, its core and the sprites of one of its shots.

#define ORB_SHOT_PART_COUNT 8

// Sub_0808F924
enum
{
    CORE_CMD_HIDE,
    CORE_CMD_SHOW,
    CORE_CMD_DESTROY,
    CORE_CMD_ADD_HP_BAR,
    CORE_CMD_FLASH,
    CORE_CMD_ADD_MARKER,
    CORE_CMD_REMOVE_MARKER,
    CORE_CMD_DISABLE,
    CORE_CMD_ENABLE,
    CORE_CMD_WARP
};

// BgBossCore.state
enum
{
    CORE_IDLE,
    CORE_OPEN,
    CORE_CLOSED,
    CORE_WARP_START,
    CORE_WARP,
    CORE_DEAD
};

// Sprites of the core, handled by 0x0809D244 and up
struct CoreSprites
{
    /* 0x00 */ u8 unk00[0x3C];
};

struct BgBossCore
{
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 hpBar;
    /* 0x06 */ u16 damageTaken;                 // since it was opened
    /* 0x08 */ u16 invincible;                  // frames, 0xFFFF: until further notice
    /* 0x0A */ u16 openTime;
    /* 0x0C */ u16 timer;
    /* 0x0E */ u8 hidden;
    /* 0x10 */ struct CoreSprites sprites;
    /* 0x4C */ struct Entity *marker;
};

struct OrbShot
{
    /* 0x00 */ u8 unk00[8];
    /* 0x08 */ struct SpriteObj *sprite;
    /* 0x0C */ struct SpriteObj *parts[ORB_SHOT_PART_COUNT];
};

extern struct Enemy *gUnk_030019C4;                         // 0x030019C4
extern const u16 gUnk_083C0E64[4];                          // 0x083C0E64 (open time)
extern const u8 gUnk_083C0E6C[4];                           // 0x083C0E6C (size of the core)
extern const struct MapOffset gUnk_083C0E70[5];             // 0x083C0E70 (where the core can appear)
extern const u8 gUnk_083C0E84[4];                           // 0x083C0E84 (animation of the core)
extern const struct EnemyClass gUnk_083C0E88;               // 0x083C0E88 (core)
extern const struct EnemyType gUnk_083C0EC4;                // 0x083C0EC4 (core)
extern const struct AnimCmd gUnk_083C0ED0[];                // 0x083C0ED0
extern const struct AnimCmd gUnk_083C0EE0[];                // 0x083C0EE0

bool32 Sub_0808F364(struct Enemy *enemy, struct BgBoss *boss);
void Sub_0808F38C(struct Enemy *enemy);
void Sub_0808F400(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0808F588(struct Enemy *enemy);
void Sub_0808F5D4(struct Enemy *enemy);
u32 Sub_0808F65C(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_0808F6D4(struct Enemy *enemy);
bool32 Sub_0808F6D8(struct Enemy *enemy, struct MapRect *rect);
u32 Sub_0808F7EC(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_0808F7F0(struct Enemy *enemy, struct DrillHit *hit);
void Sub_0808F7F4(struct Enemy *enemy);
void Sub_0808F818(struct Enemy *enemy);
s32 Sub_0808F850(struct Enemy *core);
s32 Sub_0808F87C(struct Enemy *core);
s32 Sub_0808F8C0(struct Enemy *core);
void Sub_0808F924(struct Enemy *core, u32 command);
void Sub_0808FA18(struct Enemy *core, s16 dx, s16 dy);
void Sub_0808FA50(struct Enemy *core, s16 x, s16 y);
void Sub_0808FA7C(struct Enemy *core, s16 x, s16 y);
bool32 Sub_0808FA98(struct Enemy *core);
void Sub_0808FAB0(struct Enemy *core, struct BgBossCore *work);
void Sub_0808FAF8(struct Enemy *core, struct BgBossCore *work, struct MapOffset *out);
bool32 Sub_0808FB6C(struct Enemy *core, struct BgBossCore *work);
void Sub_0808FC78(struct Enemy *core, const struct EnemySpawn *spawn);
void Sub_0808FCC4(struct Enemy *core);
void Sub_0808FD48(struct Enemy *core);
u32 Sub_0808FD60(struct Enemy *core, struct DrillHit *hit);
u32 Sub_0808FE54(struct Enemy *core, struct DrillHit *hit);
void Sub_0808FED0(struct Enemy *core);
void Sub_0808FEDC(struct Enemy *core);
bool32 Sub_0808FEF0(struct Enemy *core, struct MapRect *rect);
struct Enemy *Sub_0808FF14(struct GameState *gs, struct Enemy *boss, s16 x, s16 y);
struct SpriteObj *Sub_0808FF50(u16 tileNum, u8 paletteNum, s16 x, s16 y);
void Sub_0808FFAC(struct Enemy *enemy, struct OrbShot *shot);
void Sub_0808FFD0(struct Enemy *enemy, struct OrbShot *shot);

#endif // GUARD_ENGINE_8F364_H
