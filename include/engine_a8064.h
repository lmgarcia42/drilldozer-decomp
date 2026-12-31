#ifndef GUARD_ENGINE_A8064_H
#define GUARD_ENGINE_A8064_H

// Declared as bool8, but the callers here treat it as 32-bit
#define Sub_0801C030 Sub_0801C030U8
#include "engine_42000.h"
#undef Sub_0801C030
#include "engine_7df58.h"

// Flying boss made of eight sprites that lands at one of four spots, and the
// drillable gear it carries (a separate enemy whose parent is the boss).

#define GEAR_BOSS_SPRITE_COUNT  8
#define GEAR_BOSS_SPOT_COUNT    4

// Phases, indices into gUnk_084021B0
enum
{
    GEAR_BOSS_INTRO,
    GEAR_BOSS_FLY,
    GEAR_BOSS_DESCEND,
    GEAR_BOSS_HOP,
    GEAR_BOSS_LAND,
    GEAR_BOSS_SHOOT,
    GEAR_BOSS_EXPOSE_GEAR,
    GEAR_BOSS_BACK_OFF,
    GEAR_BOSS_BACK_OFF_END,
    GEAR_BOSS_STOMP,
    GEAR_BOSS_FALL,
    GEAR_BOSS_FALL_AWAY,
    GEAR_BOSS_GEAR_TURNING,
    GEAR_BOSS_DELETE
};

// GearBoss.stage
enum
{
    GEAR_BOSS_FIGHTING,
    GEAR_BOSS_GEAR_LOST,
    GEAR_BOSS_DEFEATED
};

// Phases of the gear
enum
{
    BOSS_GEAR_ATTACHED,
    BOSS_GEAR_FLIES_OFF,
    BOSS_GEAR_FALL,
    BOSS_GEAR_FALLING,
    BOSS_GEAR_ON_GROUND
};

struct GearBossSpot
{
    /* 0x0 */ u8 isTaken;
    /* 0x1 */ u8 side;                          // the boss faces 3 (right) if set
    /* 0x4 */ struct MapOffset pos;
};

struct GearBoss
{
    /* 0x00 */ u8 stage;
    /* 0x01 */ u8 step;                         // within the phase
    /* 0x02 */ u8 shotCount;
    /* 0x03 */ u8 spot;
    /* 0x04 */ float time;                      // of the flight, 0 until it starts
    /* 0x08 */ u8 isGearExposed:1;
               u8 unk08_1:1;
               u8 unk08_2:1;
    /* 0x0A */ u16 frontPalette;                // above the floor
    /* 0x0C */ u16 normalPalette;
    /* 0x0E */ u16 palette43;
    /* 0x10 */ u16 palette44;
    /* 0x12 */ s16 floorY;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 isInFront;                    // use GearBossPart.frontPriority
    /* 0x16 */ u8 isFrozen;                     // sprites are not updated
    /* 0x17 */ u8 isGearHidden;
    /* 0x18 */ u8 flash[0xC];
    /* 0x24 */ struct EnemyVec speed;
    /* 0x2C */ u8 savedDirection;
    /* 0x2D */ u8 paletteTimer;
    /* 0x2E */ u16 paletteOffset;
    /* 0x30 */ struct SongHandle *sound;
    /* 0x34 */ struct SpriteObj *sprites[GEAR_BOSS_SPRITE_COUNT];
    /* 0x54 */ u8 savedPriority[GEAR_BOSS_SPRITE_COUNT];
    /* 0x5C */ u8 savedHidden[GEAR_BOSS_SPRITE_COUNT];
    /* 0x64 */ u8 unk64[0x20];
    /* 0x84 */ struct SpriteAnimState savedAnim[GEAR_BOSS_SPRITE_COUNT];
    /* 0xC4 */ struct GearBossSpot spots[GEAR_BOSS_SPOT_COUNT];
};

struct GearBossWork
{
    /* 0x0 */ struct Enemy *gear;
    /* 0x4 */ struct GearBoss *boss;
};

struct BossGear
{
    /* 0x00 */ struct Enemy *boss;
    /* 0x04 */ struct RailMover mover;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 isDetached:1;
               u8 isGone:1;
               u8 isTurning:1;
    /* 0x1A */ u8 flash;
    /* 0x1B */ u8 step;
    /* 0x1C */ s16 savedX;
    /* 0x1E */ s16 savedY;
};

#define GEAR_BOSS(enemy) (ENEMY_WORK(enemy, GearBossWork)->boss)

struct GearBossPhase
{
    /* 0x0 */ bool32 (*func)(struct Enemy *enemy, struct GearBoss *boss);
    /* 0x4 */ u8 anim;
    /* 0x5 */ u8 isFlipped;
    /* 0x6 */ u8 vFlip;
    /* 0x8 */ u32 unk08;
};

// One sprite of the boss
struct GearBossPart
{
    /* 0x00 */ u32 shapeSize;
    /* 0x04 */ const struct SpriteFrameTiles *tiles;
    /* 0x08 */ const struct AnimOffsetCmd *const *anims;
    /* 0x0C */ u32 priority;
    /* 0x10 */ u32 frontPriority;
};

// Entity data of the puff left behind when backing off
struct GearBossPuff
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ struct SpriteAnimState anim;
};

extern const u16 gUnk_08234FAC[];                           // palette
extern const u16 gUnk_08402190[];                           // flashing palette
extern const struct GearBossPhase gUnk_084021B0[];
extern const struct GearBossPart gUnk_08402258[GEAR_BOSS_SPRITE_COUNT];
extern const u8 gUnk_084022F8[12];                          // speeds by frame
extern const u8 gUnk_08402304[12];
extern const u8 gUnk_08402310[16];
extern const u8 gUnk_08402320[16];
extern const u8 gUnk_08402350[25];
extern const u8 gUnk_08402369[25];
extern const s16 gUnk_08407C24[];                           // speeds of the gear flying off
extern const s16 gUnk_08407C2C[];
extern const struct SpriteFrameTiles gUnk_08407C34[];
extern const struct AnimOffsetCmd gUnk_08407C4C[];
extern const struct AnimOffsetCmd gUnk_08407C64[];
extern const struct EntityTemplate gUnk_08407C94;
extern const struct EntitySpriteTemplate gUnk_0838D8E4;

bool32 Sub_0801C030(struct Enemy *enemy, u8 halfWidth, u8 halfHeight);
bool32 Sub_080A8064(struct GameState *gs, const struct SpriteObj *sprite, u8 halfWidth, u8 halfHeight);
void Sub_080A80CC(struct Enemy *enemy, struct GearBoss *boss);
void Sub_080A810C(struct Enemy *enemy, struct GearBoss *boss);
void Sub_080A81CC(struct Enemy *enemy, struct GearBoss *boss);
void Sub_080A8524(struct Enemy *enemy, struct GearBoss *boss);
void Sub_080A8870(struct Enemy *enemy, struct GearBoss *boss);
void Sub_080A8890(struct Enemy *enemy, struct GearBoss *boss, u32 phase);
void Sub_080A88AC(struct Enemy *enemy);
bool32 Sub_080A88FC(struct Enemy *enemy, struct GearBoss *boss);
bool32 Sub_080A8A48(struct Enemy *enemy, struct GearBoss *boss);
bool32 Sub_080A8B54(struct Enemy *enemy, struct GearBoss *boss);
bool32 Sub_080A8C28(struct Enemy *enemy, struct GearBoss *boss);
bool32 Sub_080A8CB0(struct Enemy *enemy, struct GearBoss *boss);
bool32 Sub_080A8D78(struct Enemy *enemy, struct GearBoss *boss);
bool32 Sub_080A8E88(struct Enemy *enemy, struct GearBoss *boss);
bool32 Sub_080A8FE4(struct Enemy *enemy, struct GearBoss *boss);
bool32 Sub_080A903C(struct Enemy *enemy, struct GearBoss *boss);
bool32 Sub_080A9048(struct Enemy *enemy, struct GearBoss *boss);
bool32 Sub_080A9108(struct Enemy *enemy, struct GearBoss *boss);
bool32 Sub_080A9124(struct Enemy *enemy, struct GearBoss *boss);
bool32 Sub_080A915C(struct Enemy *enemy, struct GearBoss *boss);
bool32 Sub_080A91BC(struct Enemy *enemy, struct GearBoss *boss);
void Sub_080A9238(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A93BC(struct Enemy *enemy);
void Sub_080A9488(struct Enemy *enemy);
u32 Sub_080A94A8(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_080A94B8(struct Enemy *enemy, struct DrillHit *hit);
void Sub_080A94F4(struct Enemy *enemy);
void Sub_080A954C(struct Enemy *enemy);
void Sub_080A960C(struct Enemy *enemy, struct BossGear *gear);
void Sub_080A9658(struct Enemy *enemy);
void Sub_080A9700(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A978C(struct Enemy *enemy);
void Sub_080A9968(struct Enemy *enemy);
bool32 Sub_080A998C(struct Enemy *enemy, struct MapRect *rect);
u32 Sub_080A9990(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_080A9994(struct Enemy *enemy, struct DrillHit *hit);
void Sub_080A9B78(struct Enemy *enemy);
void Sub_080A9B94(struct Enemy *enemy);
void Sub_080A9BF4(s32 x, s32 y);
bool32 Sub_080A9C1C(struct Entity *entity, struct GearBossPuff *fx);
void Sub_080A9C5C(struct Entity *entity, struct GearBossPuff *fx);
void Sub_080A9C68(struct Entity *entity, struct GearBossPuff *fx);
void Sub_080A9C80(struct Entity *entity, struct GearBossPuff *fx);
void Sub_080A9CC8(struct Entity *entity, struct GearBossPuff *fx);

#endif // GUARD_ENGINE_A8064_H
