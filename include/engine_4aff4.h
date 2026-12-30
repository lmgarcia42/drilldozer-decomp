#ifndef GUARD_ENGINE_4AFF4_H
#define GUARD_ENGINE_4AFF4_H

#include "engine_42000.h"

// An icon that bounces on the status bar, the enemy spawner and the launcher
// of the countdown bombs.

#define STATUS_ICON_TILE       0x151
#define STATUS_ICON_TILE_COUNT 16
#define STATUS_ICON_MATRIX     5

struct StatusIcon
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct SpriteObj *sprite;
    /* 0x08 */ struct Task *task;
    /* 0x0C */ struct MapOffset offset;
    /* 0x10 */ u8 bouncing;
    /* 0x11 */ u8 step;
    /* 0x12 */ u8 timer;
};

#define SPAWNER_TYPE_COUNT 3
#define SPAWNER_TYPE_NONE  0xFFFF

struct SpawnerDef
{
    /* 0x0 */ u8 maxAlive;
    /* 0x1 */ u8 waveCount;
    /* 0x2 */ u16 delay:15;
              u16 besideRoom:1;                 // enters from the left or right of the room
    /* 0x4 */ u16 types[SPAWNER_TYPE_COUNT];
    /* 0xA */ u16 params[SPAWNER_TYPE_COUNT];
};

enum
{
    SPAWNER_WAIT_START,
    SPAWNER_DELAY,
    SPAWNER_WAIT_KILL,
    SPAWNER_WAIT_KILL_ALL,
    SPAWNER_DONE
};

struct Spawner
{
    /* 0x0 */ u8 unk0[2];
    /* 0x2 */ u8 kind;
    /* 0x3 */ u8 slot;
    /* 0x4 */ u8 wave;
};

#define ENEMY_TYPE_SPAWNER_INSTANT  111
#define ENEMY_TYPE_BOMB_LAUNCHER    115
#define ENEMY_TYPE_BOMB_LAUNCHER_2  116         // only marks the position of the second hatch
#define ENEMY_TYPE_BOMB_LEFT        117
#define ENEMY_TYPE_BOMB_RIGHT       118
#define ENEMY_TYPE_BOMB_HANDLE      119

#define ROOM_BOMB_LAUNCHER_FIGHT    157
#define LAUNCHER_BOMB_COUNT         16

// Results of the launcher's phase functions
enum
{
    LAUNCHER_CONTINUE,
    LAUNCHER_NEXT_PHASE,
    LAUNCHER_REMOVE,
    LAUNCHER_RESTART_PHASE
};

// Hatches of the launcher
#define HATCH_RIGHT 2
#define HATCH_LEFT  3

// Work area of the bomb launcher
struct BombLauncher
{
    /* 0x00 */ struct MapOffset leftPos;
    /* 0x04 */ u8 bombCount;
    /* 0x05 */ u8 level;
    /* 0x06 */ u8 unk06[2];
    /* 0x08 */ s16 timer;
    /* 0x0A */ s8 bobPos;
    /* 0x0B */ s8 bobSpeed;
    /* 0x0C */ u8 exploding:1;
               u8 isFight:1;
    /* 0x0D */ u8 rightAnim;
    /* 0x0E */ u8 leftAnim;
    /* 0x10 */ struct SpriteObj *rightSprite;
    /* 0x14 */ struct SpriteObj *rightSprite2;
    /* 0x18 */ struct SpriteObj *leftSprite;
    /* 0x1C */ struct SpriteObj *leftSprite2;
    /* 0x20 */ struct SpriteAnimState savedRight;
    /* 0x28 */ struct SpriteAnimState savedLeft;
};

// Starts the fight against the launcher
struct LauncherIntro
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ s16 timer;
    /* 0x6 */ u8 step;
};

typedef s32 (*LauncherFunc)(struct Enemy *enemy, struct BombLauncher *launcher);

extern struct StatusIcon *gUnk_02036008;                    // 0x02036008

extern const struct SpriteTemplate gUnk_082EBFA0;           // 0x082EBFA0
extern const struct AffineAnimCmd gUnk_082EBFA4[];          // 0x082EBFA4
extern const struct AffineAnimCmd gUnk_082EBFB4[];          // 0x082EBFB4
extern const struct SpawnerDef gUnk_082EBFEC[];             // 0x082EBFEC
extern const s16 gUnk_082EC12C[];                           // 0x082EC12C  Launch delays
extern const struct SpriteFrameTiles gUnk_082EE5FC[];       // 0x082EE5FC
extern const struct AnimCmd *const gUnk_082EE7A4[];         // 0x082EE7A4
extern const LauncherFunc gUnk_082EE888[];                  // 0x082EE888

// Status bar icon
void Sub_0804AFF4(void);
void Sub_0804B00C(void);
void Sub_0804B044(void);
void Sub_0804B070(struct GameState *gs);
void Sub_0804B094(void);
void Sub_0804B0A8(struct GameState *gs);
void Sub_0804B114(struct GameState *gs);
void Sub_0804B118(void);
void Sub_0804B12C(struct Task *task, struct StatusIcon *icon);
void Sub_0804B25C(u32 hidden);
void Sub_0804B26C(const struct MapOffset *offset);

// Spawner
void Sub_0804B290(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0804B2D4(struct Enemy *enemy);
s32 Sub_0804B41C(struct Enemy *enemy, const struct SpawnerDef *def);
struct Enemy *Sub_0804B46C(struct Enemy *enemy);

// Bomb launcher
void Sub_0804B520(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0804B5C4(struct Enemy *enemy);
void Sub_0804B664(struct Enemy *enemy);
void Sub_0804B674(struct Enemy *enemy);
void Sub_0804B69C(struct Enemy *enemy);
s32 Sub_0804B6D0(struct Enemy *enemy, struct BombLauncher *launcher);
s32 Sub_0804B744(struct Enemy *enemy, struct BombLauncher *launcher);
s32 Sub_0804B7F4(struct Enemy *enemy, struct BombLauncher *launcher);
s32 Sub_0804B870(struct Enemy *enemy, struct BombLauncher *launcher);
s32 Sub_0804B8F0(struct Enemy *enemy, struct BombLauncher *launcher);
void Sub_0804B96C(struct BombLauncher *launcher);
void Sub_0804B994(struct Enemy *enemy, struct BombLauncher *launcher);
void Sub_0804BA4C(struct Enemy *enemy, struct BombLauncher *launcher, u32 redraw);
void Sub_0804BB28(struct Enemy *enemy, struct BombLauncher *launcher, s32 hatch, u32 anim);
void Sub_0804BB54(struct Enemy *enemy, struct BombLauncher *launcher);

// In engine_4bb78.c
void Sub_0804CD34(struct Task *task, struct LauncherIntro *intro);
void Sub_0804CE48(void);
void Sub_0804CE8C(void);

#endif // GUARD_ENGINE_4AFF4_H
