#ifndef GUARD_ENGINE_42018_H
#define GUARD_ENGINE_42018_H

#include "engine_42000.h"

// Three-sprite enemy, straight-flying shots and the scanline effects
// (background wave, circular window, scroll split) driven by HBlank DMA.

struct TripleStep
{
    /* 0x0 */ u8 cmd;
    /* 0x1 */ u8 autoNext;
    /* 0x2 */ u8 unk2[2];
};

struct TripleEnemy
{
    /* 0x00 */ struct SpriteObj *sprites[3];
    /* 0x0C */ u8 script;
    /* 0x0D */ u8 unk0D;
    /* 0x0E */ u8 unk0E[2];
    /* 0x10 */ u8 prevStep;
    /* 0x11 */ u8 nextPhase;
    /* 0x12 */ u8 nextWait;
    /* 0x13 */ u8 nextStep;
    /* 0x14 */ u8 unk14[3];
    /* 0x17 */ u8 stun;
    /* 0x18 */ u8 unk18[2];
    /* 0x1A */ u8 shake:1;
               u8 unk1A_1:1;
};

// Enemy.work state of a shot
enum
{
    SHOT_START,
    SHOT_FLY,
    SHOT_REMOVE,
    SHOT_DEFLECT,
    SHOT_DEFLECTED
};

struct Shot
{
    /* 0x0 */ u8 state;
    /* 0x1 */ u8 direction;
    /* 0x2 */ u8 deflectable:1;
    /* 0x3 */ u8 deflectTimer;
    /* 0x4 */ u8 unk4[4];
    /* 0x8 */ struct SpriteObj *sprite;
    /* 0xC */ s32 speed;
};

struct ShotType
{
    u32 speed:16;
    u32 width:7;
    u32 height:7;
    u8 deflectable:1;
};

#define SCANLINES 160

// Background wave: a sine added to a scroll register on every line
struct ScanlineWave
{
    /* 0x0 */ u8 pos;
    /* 0x1 */ u8 period;
    /* 0x2 */ u8 top;
    /* 0x3 */ u8 height;
    /* 0x4 */ u8 reg;
    /* 0x5 */ u8 addScroll:1;
              u8 buffer:1;
    /* 0x6 */ u8 timer;
    /* 0x7 */ u8 delay;
};

extern s16 gUnk_030015A8[512];                              // 0x030015A8 (wave offsets)
extern struct ScanlineWave gUnk_030019A8;                   // 0x030019A8
extern u16 gUnk_03005450[2][SCANLINES];                     // 0x03005450 (HBlank DMA source)

extern const struct AnimOffsetCmd gUnk_082BCFC0[3][5];      // 0x082BCFC0
extern const struct AnimOffsetCmd gUnk_082BD038[3][3];      // 0x082BD038
extern const struct AnimOffsetCmd gUnk_082BD080[3][3];      // 0x082BD080
extern const struct AnimOffsetCmd gUnk_082BD0C8[3][4];      // 0x082BD0C8
extern const struct AnimOffsetCmd gUnk_082BD128[3][3];      // 0x082BD128
extern const struct AnimOffsetCmd gUnk_082BD170[3][2];      // 0x082BD170
extern const struct SpriteFrameTiles gUnk_082BD1A0[];       // 0x082BD1A0
extern const struct SpriteFrameTiles gUnk_082BD1D4[];       // 0x082BD1D4
extern const struct TripleStep *const gUnk_082BD24C[];      // 0x082BD24C
extern const struct AnimCmd *const gUnk_082BD310[];         // 0x082BD310
extern const struct SpriteFrameTiles gUnk_082BD338[];       // 0x082BD338
extern const struct ShotType gUnk_082BD340[];               // 0x082BD340
extern const u32 gUnk_082BD348[2];                          // 0x082BD348

u32 Sub_08042018(struct Enemy *enemy);
u32 Sub_08042084(struct Enemy *enemy);
u32 Sub_080420A4(struct Enemy *enemy);
u32 Sub_080420BC(struct Enemy *enemy);
void Sub_080420E0(struct Enemy *enemy);
void Sub_08042134(struct Enemy *enemy, u32 redraw);
void Sub_080422A8(struct Enemy *enemy);
void Sub_080422D8(struct Enemy *enemy, u32 anim);
void Sub_08042304(struct Enemy *enemy);
void Sub_0804230C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0804236C(struct Enemy *enemy, struct Shot *shot);
void Sub_08042448(struct Enemy *enemy);
void Sub_0804258C(struct Enemy *enemy);
void Sub_0804259C(struct Enemy *enemy);
void Sub_080425A8(struct Enemy *enemy);
u32 Sub_080425B4(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_080425E8(struct Enemy *enemy);
void Sub_08042620(struct Enemy *enemy);
void Sub_0804267C(u8 top, u8 bottom, u8 frequency, u8 amplitude, u8 delay, u8 reg, u8 addScroll);
void Sub_080427E4(u8 frequency, u8 amplitude);
void Sub_08042828(void);
s16 Sub_0804293C(u8 reg, u8 addScroll);
void Sub_08042984(u8 x, u8 y, u8 radius);
void Sub_080429FC(u8 x, u8 y, u8 radius);
void Sub_08042B14(u32 value);
void Sub_08042B50(s32 y, s32 bottom, s32 top, u32 value, u32 buffer);
bool32 Sub_08042C04(u32 value);
void Sub_08042C2C(void);
void Sub_08042C30(void);

#endif // GUARD_ENGINE_42018_H
