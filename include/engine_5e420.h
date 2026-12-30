#ifndef GUARD_ENGINE_5E420_H
#define GUARD_ENGINE_5E420_H

#include "engine_42000.h"
#include "engine_4804c.h"

// The walking gun robots fought as a pair (enemy type 142): behaviour, sprites
// and animation. The helpers that follow, their missiles and the scenes that
// control them are in engine_60144.c.

#define ENEMY_TYPE_BOSS_MISSILE   0x8F

#define BOSS_SPRITE_COUNT         6
#define BOSS_SPRITE_GUN           5     // animated on its own

// The "part" argument of the animation functions
#define BOSS_PART_BODY            0
#define BOSS_PART_GUN             1

#define BOSS_ANIM_NONE            8

// ENEMY_PHASE of the boss (index into gUnk_0832757C)
enum
{
    BOSS_STATE_INIT,
    BOSS_STATE_PAUSE,
    BOSS_STATE_FALL,
    BOSS_STATE_WALK,
    BOSS_STATE_SHOOT,
    BOSS_STATE_DRILLED,
    BOSS_STATE_BEATEN,
    BOSS_STATE_REMOVE,
    BOSS_STATE_JUMP_IN,
    BOSS_STATE_LAND,
    BOSS_STATE_WALK_IN_RIGHT,
    BOSS_STATE_POWER_UP,
    BOSS_STATE_WALK_IN_LEFT,
    BOSS_STATE_NO_CHANGE,                       // only returned
    BOSS_STATE_REMOVED                          // only returned
};

// BossWork60144.status, read by the scenes
#define BOSS_STATUS_LANDED        1
#define BOSS_STATUS_ARRIVED       2
#define BOSS_STATUS_READY         3
#define BOSS_STATUS_POWERED_UP    4

// BossWork60144.command, written by the scenes
#define BOSS_COMMAND_START        1
#define BOSS_COMMAND_OPEN         2
#define BOSS_COMMAND_FIGHT        3

// Work area of the boss. engine_60144.h has a reduced view of it.
struct BossWork60144
{
    /* 0x00 */ struct SpriteObj *sprites[BOSS_SPRITE_COUNT];
    /* 0x18 */ struct MapRect gunRect;
    /* 0x20 */ struct MapOffset home;
    /* 0x24 */ s16 drilledHitPoints;            // when the drill got hold of it
    /* 0x26 */ s16 startX;
    /* 0x28 */ u8 prevPhase;
    /* 0x29 */ u8 prevAnim;
    /* 0x2A */ s8 gunAnim;
    /* 0x2B */ u8 prevGunAnim;
    /* 0x2C */ u8 shakeStep;
    /* 0x2D */ u8 armorTimer;
    /* 0x2E */ u8 animDone:1;
               u8 armored:1;
               u8 away:1;                       // on the far side of its home
               u8 shaking:1;
               u8 hidden:1;
               u8 kind:2;                       // index into gUnk_08323E98
               u8 defeated:1;
    /* 0x2F */ u8 stepTimer;
    /* 0x30 */ u8 dustTimer;
    /* 0x31 */ u8 smokeTimer;
    /* 0x32 */ u8 volley;
    /* 0x33 */ u8 unk33;
    /* 0x34 */ s16 glow;                        // 8.8
    /* 0x36 */ u8 gaugeId;                      // 0xFF: none
    /* 0x37 */ u8 flash;
    /* 0x38 */ u8 open:1;                       // the drill can get in
               u8 aiming:1;
               u8 jammed:1;                     // drilled while aiming
               u8 shots:4;
               u8 scripted:1;
    /* 0x39 */ u8 unk39;
    /* 0x3A */ s8 shakeX;
    /* 0x3B */ s8 shakeY;
    /* 0x3C */ u8 unk3C[4];
    /* 0x40 */ u8 status;                       // BOSS_STATUS_*
    /* 0x41 */ u8 command;                      // BOSS_COMMAND_*
    /* 0x44 */ struct SpriteAnimState savedAnims[BOSS_SPRITE_COUNT];
};

struct BossShotStats
{
    /* 0x0 */ u8 shots;
    /* 0x1 */ u8 aimTime;
    /* 0x2 */ u8 openTime;
    /* 0x3 */ u8 armorTime;
};

typedef s32 (*BossStateFunc)(struct Enemy *enemy, struct BossWork60144 *work);

extern const struct EnemyClass gUnk_08233374;               // 0x08233374
extern const struct EnemyClass gUnk_082333B0;               // 0x082333B0
extern const struct EnemyClass gUnk_082333EC;               // 0x082333EC
extern const struct EnemyClass gUnk_08233464;               // 0x08233464
extern const struct EnemyClass gUnk_082334A0;               // 0x082334A0 (dust)
extern const struct MapRect gUnk_08323E6C;                  // 0x08323E6C (body)
extern const struct MapRect gUnk_08323E74;                  // 0x08323E74
extern const struct MapRect gUnk_08323E7C;                  // 0x08323E7C (body in the air)
extern const struct MapRect gUnk_08323E84;                  // 0x08323E84
extern const struct MapOffset gUnk_08323E8C[];              // 0x08323E8C (shaking)
extern const struct BossShotStats gUnk_08323E98[];          // 0x08323E98
extern const s8 gUnk_08323EA4[];                            // 0x08323EA4 (landing dust)
extern const u8 gUnk_08323EAC[];                            // 0x08323EAC
extern const struct SpriteFrameTiles gUnk_08326DB4[];       // 0x08326DB4
extern const struct SpriteFrameTiles gUnk_08326DBC[];       // 0x08326DBC
extern const struct SpriteFrameTiles gUnk_08326DD4[];       // 0x08326DD4
extern const struct SpriteFrameTiles gUnk_08326E1C[];       // 0x08326E1C
extern const struct SpriteFrameTiles gUnk_08326E74[];       // 0x08326E74
extern const struct AnimCmd gUnk_08326E7C[];                // 0x08326E7C (gun)
extern const struct AnimCmd gUnk_08326E90[];                // 0x08326E90
extern const struct AnimCmd gUnk_08326EA4[];                // 0x08326EA4
extern const struct AnimCmd gUnk_08326EAC[];                // 0x08326EAC
extern const struct AnimOffsetCmd gUnk_08326EBC[][4];       // 0x08326EBC (one script per sprite)
extern const struct AnimOffsetCmd gUnk_08326F7C[][4];       // 0x08326F7C
extern const struct AnimOffsetCmd gUnk_0832703C[][9];       // 0x0832703C
extern const struct AnimOffsetCmd gUnk_083271EC[][2];       // 0x083271EC
extern const struct AnimOffsetCmd gUnk_0832724C[][5];       // 0x0832724C
extern const struct AnimOffsetCmd gUnk_0832733C[][4];       // 0x0832733C
extern const struct AnimOffsetCmd gUnk_083273FC[][2];       // 0x083273FC
extern const struct AnimOffsetCmd gUnk_0832745C[][6];       // 0x0832745C
extern const BossStateFunc gUnk_0832757C[];                 // 0x0832757C

void Sub_0805E420(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0805E53C(struct Enemy *enemy);
void Sub_0805E668(struct Enemy *enemy);
u32 Sub_0805E678(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_0805E6DC(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_0805E85C(struct Enemy *enemy, struct DrillHit *hit);
void Sub_0805E8A4(struct Enemy *enemy);
void Sub_0805E8DC(struct Enemy *enemy);

// States
s32 Sub_0805E92C(struct Enemy *enemy, struct BossWork60144 *work);
s32 Sub_0805E950(struct Enemy *enemy, struct BossWork60144 *work);
s32 Sub_0805E9B0(struct Enemy *enemy, struct BossWork60144 *work);
s32 Sub_0805E9E8(struct Enemy *enemy, struct BossWork60144 *work);
s32 Sub_0805EB50(struct Enemy *enemy, struct BossWork60144 *work);
s32 Sub_0805EE78(struct Enemy *enemy, struct BossWork60144 *work);
s32 Sub_0805F11C(struct Enemy *enemy, struct BossWork60144 *work);
s32 Sub_0805F274(struct Enemy *enemy, struct BossWork60144 *work);
s32 Sub_0805F28C(struct Enemy *enemy, struct BossWork60144 *work);
s32 Sub_0805F388(struct Enemy *enemy, struct BossWork60144 *work);
s32 Sub_0805F528(struct Enemy *enemy, struct BossWork60144 *work);
s32 Sub_0805F61C(struct Enemy *enemy, struct BossWork60144 *work);
s32 Sub_0805F97C(struct Enemy *enemy, struct BossWork60144 *work);

// Sprites and animation
void Sub_0805FA5C(struct Enemy *enemy, struct BossWork60144 *work);
void Sub_0805FBA4(struct Enemy *enemy, struct BossWork60144 *work, s32 anim, s32 part);
void Sub_0805FC54(struct Enemy *enemy, struct BossWork60144 *work, s32 anim, s32 part);
void Sub_0805FC7C(struct Enemy *enemy, struct BossWork60144 *work, s32 paused, s32 part);
bool32 Sub_0805FCA0(struct Enemy *enemy, struct BossWork60144 *work, s32 redraw);
void Sub_08060004(struct Enemy *enemy, struct BossWork60144 *work);

// engine_60144.c
void Sub_08060144(struct Enemy *enemy, struct BossWork60144 *work);
void Sub_0806015C(struct Enemy *enemy, struct BossWork60144 *work);
void Sub_080601BC(struct Enemy *enemy, struct BossWork60144 *work);
void Sub_080601E4(struct Enemy *enemy, struct BossWork60144 *work, s32 state);
void Sub_0806022C(struct Enemy *enemy, struct BossWork60144 *work);
void Sub_0806029C(struct Enemy *enemy, struct BossWork60144 *work, s32 limit);
void Sub_08060338(u8 *timer);

#endif // GUARD_ENGINE_5E420_H
