#ifndef GUARD_ENGINE_9BF10_H
#define GUARD_ENGINE_9BF10_H

#include "engine_9b6c4.h"

// Second half of the enemy that breaks into four pieces.

#define PIECE_CELL_COLUMNS      7
#define PIECE_CHOICE_COUNT      9

// More phases, indices into gUnk_083EC30C
enum
{
    SPLITTER_BROKEN = 0,        // SPLITTER_IDLE while isBroken is set
    SPLITTER_NOTHING = 3,
    SPLITTER_SPIN = 6,
    SPLITTER_SPREAD
};

// struct Splitter from its field angle, with the parts only used here
struct SplitterMotion
{
    /* 0x60 */ u8 angle[SPLITTER_PIECE_COUNT];
    /* 0x64 */ u8 pieceAnim[SPLITTER_PIECE_COUNT];
    /* 0x68 */ u16 radius;                      // of the spinning pieces, 8.8
    /* 0x6A */ u16 random;                      // chooses the cells
    /* 0x6C */ u16 timer;
    /* 0x6E */ u8 anim;
    /* 0x6F */ u8 flags:4;
               u8 slowTime:4;                   // after turning
    /* 0x70 */ u8 deleteTimer;
    /* 0x71 */ u8 turnTimer;
    /* 0x72 */ u8 soundTimer;
    /* 0x73 */ u8 spinTime;                     // index into gUnk_083E9F63
};

#define SPLITTER_MOTION(work) ((struct SplitterMotion *)&(work)->angle)

extern const u8 gUnk_083E9F00[SPLITTER_PIECE_COUNT][PIECE_CHOICE_COUNT];    // cells a piece may spread to
extern const u8 gUnk_083E9F63[];                            // rise per frame while spinning
extern const struct SpriteFrameTiles gUnk_083EC1B0[];
extern const struct SpriteFrameTiles gUnk_083EC1F0[];

bool32 Sub_0809BF10(struct Enemy *enemy, struct Splitter *work);
bool32 Sub_0809BFFC(struct Enemy *enemy, struct Splitter *work);
bool32 Sub_0809C040(struct Enemy *enemy, struct Splitter *work);
bool32 Sub_0809C0F0(struct Enemy *enemy, struct Splitter *work);
void Sub_0809C1E4(struct Enemy *enemy, struct Splitter *work);
bool32 Sub_0809C224(struct Enemy *enemy, struct Splitter *work);
void Sub_0809C2D4(struct Splitter *work);
bool32 Sub_0809C448(struct Enemy *enemy, struct Splitter *work);
bool32 Sub_0809C46C(struct Enemy *enemy, struct Splitter *work);
bool32 Sub_0809C498(struct Enemy *enemy, struct Splitter *work);
void Sub_0809C49C(struct Enemy *enemy);
void Sub_0809C4EC(struct Enemy *enemy, s32 effect);
bool32 Sub_0809C52C(u32 anim, struct Splitter *work);
void Sub_0809C554(struct Enemy *enemy, s32 piece);
bool32 Sub_0809C5C4(struct SpriteObj *sprite);
s32 Sub_0809C644(struct Enemy *enemy, struct Splitter *work);
bool32 Sub_0809C6DC(struct Enemy *enemy, struct Splitter *work);
void Sub_0809C6FC(struct Enemy *enemy);
void Sub_0809C778(struct Enemy *enemy, struct Splitter *work);
bool32 Sub_0809C878(struct Enemy *enemy, struct Splitter *work);
void Sub_0809C8B4(struct Enemy *enemy);
void Sub_0809C964(struct Enemy *enemy, struct Splitter *work, u8 piece);

#endif // GUARD_ENGINE_9BF10_H
