#ifndef GUARD_ENGINE_773C4_H
#define GUARD_ENGINE_773C4_H

#include "engine_42000.h"

// Work area of the class whose callbacks are at 0x08231A24
struct EnemyRoller
{
    /* 0x00 */ struct Enemy *children[2];
    /* 0x08 */ struct SpriteObj *sprite;
    /* 0x0C */ u8 unk0C[8];
    /* 0x14 */ u8 action;
    /* 0x15 */ u8 pushed;                 // 1 or 2
    /* 0x16 */ u8 hitKind;
    /* 0x17 */ u8 hitDir;
    /* 0x18 */ u8 gear;
    /* 0x19 */ u8 hitSide;
    /* 0x1A */ u16 angle;
    /* 0x1C */ u16 timer;
};

// Work area of the class whose callbacks are at 0x08231A60
struct EnemySlider
{
    /* 0x00 */ struct SpriteObj *sprites[3];     // the rail, one per 32 pixels
    /* 0x0C */ struct RailMover mover;
    /* 0x20 */ u8 room;
    /* 0x21 */ u8 count;                  // of rail sprites
    /* 0x22 */ u8 flash;
    /* 0x23 */ u8 side;
    /* 0x24 */ u8 waiting:1;
               u8 touched:1;
};

extern const u8 gUnk_083646F4[];    // 0x083646F4 (roller frames, 0x200 bytes each)
extern const struct SpriteFrameTiles gUnk_08364D0C[]; // 0x08364D0C (mover, vertical rail)
extern const struct SpriteFrameTiles gUnk_08364D24[]; // 0x08364D24 (mover, horizontal rail)
extern const struct SpriteFrameTiles gUnk_08364D3C[]; // 0x08364D3C (rail, vertical)
extern const struct SpriteFrameTiles gUnk_08364D54[]; // 0x08364D54 (rail, horizontal)
extern const s8 gUnk_08364D94[][2]; // 0x08364D94 (direction by room and side)

extern const u16 gUnk_08364DAC[];   // 0x08364DAC (turn speed by gear)

void Sub_08077430(struct Enemy *enemy, struct EnemyRoller *roller);
void Sub_08077448(struct Enemy *enemy, struct EnemyRoller *roller);
void Sub_08077460(struct Enemy *enemy, struct EnemyRoller *roller);
void Sub_0807746C(struct Enemy *enemy, struct EnemyRoller *roller, s32 changedOnly);
void Sub_08077A3C(struct Enemy *enemy, struct EnemySlider *slider);
void Sub_08077B50(struct Enemy *enemy, struct EnemySlider *slider);
void Sub_08077B88(struct Enemy *enemy, struct EnemySlider *slider);
void Sub_08077C7C(struct Enemy *enemy, struct EnemySlider *slider);
void Sub_08077E94(struct Enemy *enemy, struct EnemySlider *slider);
void Sub_08077FD8(struct Enemy *enemy, struct EnemySlider *slider, u32 kind, u32 dir, u32 gear, s32 pushed);
void Sub_08077F6C(struct Enemy *enemy, struct EnemySlider *slider, s32 arg);
void Sub_08077FB8(struct Enemy *enemy, struct EnemySlider *slider);

#endif // GUARD_ENGINE_773C4_H
