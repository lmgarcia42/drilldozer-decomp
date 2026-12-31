#ifndef GUARD_ENGINE_AD21C_H
#define GUARD_ENGINE_AD21C_H

#include "engine_42000.h"
#include "engine_7df58.h"

// Burst of four pieces that fly apart while they spin, one pair each way.

#define BURST_PIECE_COUNT   4
#define BURST_LENGTH        16

enum
{
    BURST_PIECE_LEFT = 2,
    BURST_PIECE_RIGHT
};

struct BurstPiece
{
    /* 0x00 */ s8 side;                         // BURST_PIECE_*
    /* 0x01 */ u8 index;
    /* 0x04 */ struct MapOffset pos;            // while suspended
    /* 0x08 */ struct SpriteObj *sprite;
    /* 0x0C */ struct SpriteAnimState savedAnim;
    /* 0x14 */ u8 unk14[0xC];
}; // size 0x20

// Entity data
struct Burst
{
    /* 0x00 */ u8 time;
    /* 0x01 */ u8 paletteId;
    /* 0x02 */ u16 matrixRight;
    /* 0x04 */ u16 matrixLeft;
    /* 0x08 */ struct BurstPiece pieces[BURST_PIECE_COUNT];
}; // size 0x88

extern const struct MapOffset gUnk_084144F8[];              // start by piece
extern const struct MapOffset gUnk_08414508[];              // speed by time
extern const struct EntityTemplate gUnk_08414544;
extern const struct EntitySpriteTemplate gUnk_0841456C;
extern const struct AnimCmd *const gUnk_08414588[];
extern const struct AffineAnimCmd *const gUnk_084145AC[];   // left, right

void Sub_080AD21C(s16 x, s16 y, u32 paletteId);
const struct EntityTemplate *Sub_080AD250(void);
void Sub_080AD258(struct Entity *entity, u8 paletteId);
bool32 Sub_080AD294(struct Entity *entity, void *data);
void Sub_080AD3D4(struct Entity *entity, void *data);
void Sub_080AD468(struct Entity *entity, void *data);
void Sub_080AD49C(struct Entity *entity, void *data);
void Sub_080AD5BC(struct Entity *entity, void *data);

#endif // GUARD_ENGINE_AD21C_H
