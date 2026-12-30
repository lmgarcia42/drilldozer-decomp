#ifndef GUARD_ENGINE_4BB78_H
#define GUARD_ENGINE_4BB78_H

#include "engine_42000.h"
#include "engine_4aff4.h"

// Countdown bombs. A bomb shows the seconds left and has a handle on a rail
// next to it; pulling the handle off with the drill defuses the bomb.

#define FRAMES_PER_SECOND 60

// CountdownBomb phases, also returned by the phase functions
enum
{
    BOMB_PHASE_REMOVED  = -2,
    BOMB_PHASE_CONTINUE = -1,
    BOMB_PHASE_LAND,
    BOMB_PHASE_TICK,
    BOMB_PHASE_HANDLE_FREE,
    BOMB_PHASE_EXPLODE,
    BOMB_PHASE_DEFUSED,
    BOMB_PHASE_REMOVE
};

// CountdownBomb.bodyAnim
enum
{
    BOMB_BODY_CLOSED,
    BOMB_BODY_ARMED,
    BOMB_BODY_DEFUSED
};

// Starting configuration of a bomb
struct BombSetup
{
    /* 0x0 */ s16 handlePos;
    /* 0x2 */ s16 time;                         // in frames
};

// Work area of a countdown bomb (types 117 and 118)
struct CountdownBomb
{
    /* 0x00 */ struct Enemy *launcher;
    /* 0x04 */ struct Enemy *handle;
    /* 0x08 */ struct SpriteObj *body;
    /* 0x0C */ struct SpriteObj *digit;
    /* 0x10 */ s16 time;                        // in frames
    /* 0x12 */ u8 kind;
    /* 0x13 */ u8 handleTorn:1;
               u8 digitHidden:1;
               u8 exploding:1;
               u8 shake:1;
               u8 handleActive:1;
               u8 defused:1;
    /* 0x14 */ u8 affineAnim;
    /* 0x15 */ u8 bodyAnim;
    /* 0x16 */ s8 offsetY;
    /* 0x17 */ s8 glowing;
    /* 0x18 */ s8 glowFading;
    /* 0x1A */ s16 glow;                        // 8.8
    /* 0x1C */ s16 digitFlash;                  // 8.8
    /* 0x20 */ struct SpriteAnimState savedBody;
    /* 0x28 */ struct SpriteAffineState savedBodyAffine;
    /* 0x34 */ struct SpriteAffineState savedDigitAffine;
};

// BombHandle phases
enum
{
    HANDLE_PHASE_INACTIVE,
    HANDLE_PHASE_WIGGLE,
    HANDLE_PHASE_READY,
    HANDLE_PHASE_TORN,
    HANDLE_PHASE_FALL,
    HANDLE_PHASE_GONE
};

// Work area of a bomb's handle (type 119)
struct BombHandle
{
    /* 0x00 */ struct Enemy *bomb;
    /* 0x04 */ struct RailMover mover;
    /* 0x18 */ u8 torn:1;
               u8 gone:1;
               u8 pulled:1;
               u8 pushed:1;
               u8 activated:1;
               u8 ready:1;
    /* 0x19 */ s8 offsetX;
    /* 0x1A */ s8 wiggleTimer;
    /* 0x1B */ u8 flash;
};

typedef s32 (*BombPhaseFunc)(struct Enemy *enemy, struct CountdownBomb *bomb);

extern const u8 gUnk_082EC0EC[];                            // 0x082EC0EC  Handle positions
extern const struct BombSetup gUnk_082EC0F0;                // 0x082EC0F0
extern const struct BombSetup gUnk_082EC0F4[4];             // 0x082EC0F4
extern const struct BombSetup gUnk_082EC104[5];             // 0x082EC104
extern const struct BombSetup gUnk_082EC118[5];             // 0x082EC118
extern const struct MapOffset gUnk_082EC134[];              // 0x082EC134  Explosion positions
extern const struct EnemyBounce gUnk_082EC148;              // 0x082EC148
extern const s16 gUnk_082EC164[];                           // 0x082EC164  Glow speed per second left
extern const struct SpriteFrameTiles gUnk_082EE63C[];       // 0x082EE63C
extern const struct SpriteFrameTiles gUnk_082EE66C[];       // 0x082EE66C
extern const struct SpriteFrameTiles gUnk_082EE69C[];       // 0x082EE69C
extern const struct SpriteFrameTiles gUnk_082EE6EC[];       // 0x082EE6EC
extern const struct AnimCmd gUnk_082EE75C[];                // 0x082EE75C
extern const struct AnimCmd gUnk_082EE770[];                // 0x082EE770
extern const struct AnimCmd gUnk_082EE778[];                // 0x082EE778
extern const struct AffineAnimCmd *const gUnk_082EE870[];   // 0x082EE870
extern const struct AffineAnimCmd *const gUnk_082EE87C[];   // 0x082EE87C  Mirrored
extern const BombPhaseFunc gUnk_082EE898[];                 // 0x082EE898

// Countdown bomb
void Sub_0804BB78(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0804BCBC(struct Enemy *enemy);
void Sub_0804BE5C(struct Enemy *enemy);
u32 Sub_0804BE98(struct Enemy *enemy);
void Sub_0804BEC4(struct Enemy *enemy);
void Sub_0804BF28(struct Enemy *enemy);
s32 Sub_0804BFD0(struct Enemy *enemy, struct CountdownBomb *bomb);
s32 Sub_0804C0E0(struct Enemy *enemy, struct CountdownBomb *bomb);
s32 Sub_0804C190(struct Enemy *enemy, struct CountdownBomb *bomb);
s32 Sub_0804C304(struct Enemy *enemy, struct CountdownBomb *bomb);
s32 Sub_0804C464(struct Enemy *enemy, struct CountdownBomb *bomb);
s32 Sub_0804C560(struct Enemy *enemy, struct CountdownBomb *bomb);
void Sub_0804C570(struct Enemy *enemy, struct CountdownBomb *bomb);
void Sub_0804C6A8(struct Enemy *enemy, struct CountdownBomb *bomb);
bool32 Sub_0804C7B8(struct Enemy *enemy, struct CountdownBomb *bomb);
void Sub_0804C7F4(struct CountdownBomb *bomb);
bool32 Sub_0804C834(struct Enemy *enemy, struct CountdownBomb *bomb);
void Sub_0804C874(struct Enemy *enemy, struct CountdownBomb *bomb, u32 anim);

// Handle
void Sub_0804C8A4(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0804C92C(struct Enemy *enemy);
void Sub_0804CA9C(struct Enemy *enemy);
u32 Sub_0804CAA8(struct Enemy *enemy, struct DrillHit *hit);
void Sub_0804CBBC(struct Enemy *enemy);
void Sub_0804CBC8(struct Enemy *enemy);
void Sub_0804CBEC(struct Enemy *enemy, struct BombHandle *handle);
void Sub_0804CC0C(struct Enemy *enemy, struct BombHandle *handle);
void Sub_0804CC84(struct Enemy *enemy);
void Sub_0804CCC8(struct Enemy *enemy);

#endif // GUARD_ENGINE_4BB78_H
