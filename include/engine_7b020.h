#ifndef GUARD_ENGINE_7B020_H
#define GUARD_ENGINE_7B020_H

#include "global.h"
#include "irq_dma.h"
#include "dma_heap.h"
#include "math_rng.h"
#include "sprite_core.h"
#include "game_state.h"

// The level cards of the area select screen, up to three per area.

#define LEVEL_CARD_COUNT   3
#define CARD_SWAP_STEP     3    // pixels per frame while two cards trade places
#define CARD_SLIDE_STEP    9
#define CARD_SLIDE_X       0x60 // how far the cards slide in
#define CARD_MARK_X        0x20 // the "new" mark, relative to its card
#define CARD_MARK_Y        0x2E

// LevelCards.state
enum
{
    LEVEL_CARDS_SLIDE_IN,
    LEVEL_CARDS_IN,
    LEVEL_CARDS_SLIDE_OUT,
    LEVEL_CARDS_OUT,
    LEVEL_CARDS_SWAP,
    LEVEL_CARDS_SWAPPED,
    LEVEL_CARDS_NONE = 0xFF
};

struct LevelCards
{
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 area;
    /* 0x05 */ u8 palSlot;
    /* 0x06 */ u8 count;
    /* 0x07 */ u8 selected;
    /* 0x08 */ u8 previous;
    /* 0x09 */ u8 isOpen[LEVEL_CARD_COUNT];
    /* 0x0C */ u16 lockedTileNum;
    /* 0x0E */ u16 tileNums[LEVEL_CARD_COUNT];
    /* 0x14 */ u16 frameTileNum;
    /* 0x16 */ u16 markTileNum;
    /* 0x18 */ struct SpriteObj *cards[LEVEL_CARD_COUNT];
    /* 0x24 */ struct SpriteObj *frames[LEVEL_CARD_COUNT];
    /* 0x30 */ struct SpriteObj *marks[LEVEL_CARD_COUNT];
    /* 0x3C */ struct Vec2s outPos[LEVEL_CARD_COUNT];
    /* 0x48 */ struct Vec2s inPos[LEVEL_CARD_COUNT];
    /* 0x54 */ u8 unk54;
    /* 0x55 */ u8 timer;
};

struct LevelCardGfx
{
    /* 0x0 */ const u16 *palette;
    /* 0x4 */ const u8 *tiles;
};

extern s32 gUnk_02036108;                                   // the chosen map
extern struct LevelCards *gUnk_0203610C;

extern const u8 gUnk_083796E4[];
extern const u8 gUnk_0837A3E4[];
extern const u16 gUnk_0837BBE4[];
extern const u8 gUnk_08381D84[];
extern const u16 gUnk_08382584[];
extern const struct LevelCardGfx gUnk_083825A4[][LEVEL_CARD_COUNT]; // per area
extern const struct AnimCmd gUnk_08382664[];
extern const struct AnimCmd *const gUnk_0838267C[];         // locked, open
extern const struct Vec2s gUnk_08382684[][LEVEL_CARD_COUNT]; // per card count

void Sub_0807B020(s32 map);
s32 Sub_0807B02C(void);
void Sub_0807B038(u8 selected, u8 previous);
void Sub_0807B078(void);
void Sub_0807B09C(void);
s32 Sub_0807B0C0(void);
void Sub_0807B0DC(void);
void Sub_0807B0F8(void);
void Sub_0807B110(u8 selected, u8 area, u8 count, u8 last, u8 palSlot);
void Sub_0807B550(void);
void Sub_0807B610(void);
void Sub_0807B68C(u8 selected);
void Sub_0807B7D0(u8 index, u8 hidden);
void Sub_0807B7F4(struct Task *task, void *data);

#endif // GUARD_ENGINE_7B020_H
