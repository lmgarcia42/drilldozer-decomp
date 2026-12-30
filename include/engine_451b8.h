#ifndef GUARD_ENGINE_451B8_H
#define GUARD_ENGINE_451B8_H

#include "engine_42000.h"

// Beam emitters with their shared timer, and the flame jets.

// Enemy type ids of the emitters
#define TYPE_BEAM_UP     102
#define TYPE_BEAM_DOWN   103
#define TYPE_BEAM_LEFT   104
#define TYPE_BEAM_RIGHT  105
#define TYPE_BEAM_TIMER  106

#define BEAM_SEGMENTS    4
#define BEAM_LENGTH      64
#define BEAM_SPEED       0xC00                  // 8.8

enum
{
    BEAM_WAIT,
    BEAM_FIRE,
    BEAM_DONE
};

struct Beam
{
    /* 0x00 */ struct SpriteObj *sprites[BEAM_SEGMENTS];
    /* 0x10 */ struct SpriteObj *flash;         // at the emitter
    /* 0x14 */ struct Enemy *timerObj;
    /* 0x18 */ struct MapOffset start;
    /* 0x1C */ struct MapOffset end;
    /* 0x20 */ struct MapRect area;
    /* 0x28 */ u16 frames;
    /* 0x2A */ u16 duration;                    // frames needed to reach the end
    /* 0x2C */ u16 step;                        // 8.8
    /* 0x2E */ s16 travelled;
    /* 0x30 */ u8 delay;
    /* 0x31 */ u8 state;
    /* 0x32 */ u8 active:1;
               u8 hasSprites:1;
               u8 blocked:1;                    // end moved in front of another object
               u8 flashing:1;
    /* 0x33 */ u8 savedHidden;                  // bit per segment
    /* 0x34 */ u8 savedFlashHidden;
    /* 0x38 */ struct SpriteAnimState anim;
    /* 0x40 */ struct SpriteAnimState flashAnim;
};

// Keeps the emitters with the same group number in step
struct BeamTimer
{
    /* 0x0 */ u32 timer;
    /* 0x4 */ u16 beamCount;
    /* 0x6 */ u16 offScreenCount;
    /* 0x8 */ u8 finished;
    /* 0x9 */ u8 state;
    /* 0xA */ u8 group;
    /* 0xC */ s16 period;
};

struct BeamDelays
{
    s32 longest;
    s32 second;
};

enum
{
    FLAME_OFF,
    FLAME_GROW,
    FLAME_ON,
    FLAME_SHRINK
};

struct Flame
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ u8 anim;                          // FLAME_*
    /* 0x5 */ u8 state;                         // FLAME_*
    /* 0x6 */ s8 dir;                           // 0: up, 1: down, 2: left, 3: right
    /* 0x8 */ struct SpriteAnimState savedAnim;
};

extern const struct AnimCmd gUnk_082C4A94[];                // 0x082C4A94
extern const struct SpriteFrameTiles gUnk_082C4AAC[];       // 0x082C4AAC (horizontal)
extern const struct SpriteFrameTiles gUnk_082C4AD4[];       // 0x082C4AD4 (vertical)
extern const struct AnimCmd gUnk_082C4AFC[];                // 0x082C4AFC
extern const struct SpriteFrameTiles gUnk_082C4B14[];       // 0x082C4B14
extern const struct SpriteTemplate gUnk_082C4B3C;           // 0x082C4B3C
extern const u16 gUnk_082C4B40[4];                          // 0x082C4B40 (emitter types)
extern const struct AnimCmd *const gUnk_082C6C10[4];        // 0x082C6C10
extern const struct SpriteFrameTiles gUnk_082C6C20[];       // 0x082C6C20 (horizontal)
extern const struct SpriteFrameTiles gUnk_082C6CA0[];       // 0x082C6CA0 (vertical)

void Sub_080451B8(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08045254(struct Enemy *enemy);
void Sub_0804558C(struct Enemy *enemy);
void Sub_080455AC(struct Enemy *enemy);
void Sub_08045640(struct Enemy *enemy);
u32 Sub_080456E4(struct Enemy *enemy, struct EnemyHit *hit);
void Sub_0804570C(struct Enemy *enemy);
void Sub_08045830(struct Enemy *enemy, s32 restore);
void Sub_080459C0(struct Enemy *enemy, struct Beam *beam);
void Sub_08045A00(struct Enemy *enemy);
void Sub_08045AEC(struct Enemy *enemy, struct SpriteObj *sprite, struct MapRect *out);
void Sub_08045B40(struct Enemy *enemy);
void Sub_08045C90(struct Beam *beam, s32 hidden);
void Sub_08045CB4(struct Enemy *enemy);
void Sub_08045DA0(struct Enemy *enemy);
void Sub_08045EF4(struct Enemy *enemy);
void Sub_08045F68(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08046060(struct Enemy *enemy);
void Sub_080460A4(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080461B8(struct Enemy *enemy);
void Sub_08046284(struct Enemy *enemy);
void Sub_08046290(struct Enemy *enemy);
void Sub_080462A8(struct Enemy *enemy);
u32 Sub_08046314(struct Enemy *enemy, struct EnemyHit *hit);
void Sub_08046334(struct Enemy *enemy, u32 dir);
void Sub_08046368(struct Enemy *enemy, struct Flame *flame);

u32 Game_GetPlayTime(void);
bool32 GameState_IsPlaying(struct GameState *gs);
bool32 Sub_08048B48(struct GameState *gs, struct SpriteObj *sprite, u8 halfWidth, u8 halfHeight);
void Sub_08076360(struct GameState *gs, const struct MapRect *rect, s32 sound);
void Sub_080763D4(struct GameState *gs, s16 x, s16 y, s32 sound);

#endif // GUARD_ENGINE_451B8_H
