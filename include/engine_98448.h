#ifndef GUARD_ENGINE_98448_H
#define GUARD_ENGINE_98448_H

#include "engine_5b9f0.h"
#include "engine_7bad4.h"

// The list of the 31 treasures.

#define TREASURE_COUNT          31
#define TREASURE_LINE_BACK      TREASURE_COUNT      // the last line leaves the list
#define TREASURE_LINE_COUNT     (TREASURE_COUNT + 1)
#define TREASURE_LINES_SHOWN    5

// TreasureScreen.state (index into gUnk_083E78B4)
enum
{
    TREASURE_STATE_INIT,
    TREASURE_STATE_LOAD,
    TREASURE_STATE_SHOW,
    TREASURE_STATE_LEAVE,
    TREASURE_STATE_LIST
};

struct TreasureEntry
{
    /* 0x00 */ u8 number;
    /* 0x04 */ const u8 *name;
    /* 0x08 */ const u8 *description;
    /* 0x0C */ const void *tiles;
    /* 0x10 */ const void *palette;
};

struct TreasureItem
{
    /* 0x00 */ u8 number;
    /* 0x04 */ const u8 *name;
    /* 0x08 */ const u8 *description;
    /* 0x0C */ const void *tiles;
    /* 0x10 */ const void *palette;
    /* 0x14 */ s32 found;
};

struct TreasureSprite
{
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 tileNum;
    /* 0x4 */ struct SpriteObj *sprite;
};

struct TreasureList
{
    /* 0x0 */ s8 first;                 // lines on screen
    /* 0x1 */ s8 last;
    /* 0x2 */ s8 cursor;
    /* 0x3 */ s8 line;
    /* 0x4 */ u8 prevCursor;
    /* 0x5 */ s8 prevLine;
};

struct TreasureScreen
{
    /* 0x0000 */ struct GameState *gs;
    /* 0x0004 */ struct Task *task;
    /* 0x0008 */ u8 treasureChosen;
    /* 0x0009 */ u8 canChoose;          // the first treasure was found
    /* 0x000A */ u8 state;
    /* 0x000B */ u8 step;
    /* 0x000C */ u8 unk0C;
    /* 0x000D */ u8 isNew[TREASURE_LINE_COUNT];
    /* 0x002E */ u16 tilemap0[0x800];
    /* 0x102E */ u16 tilemap3[0x800];
    /* 0x202E */ u16 tilemap1[0x800];
    /* 0x302E */ u16 tilemap2[0x1000];
    /* 0x502E */ u16 pictureTileNum;
    /* 0x5030 */ struct SpriteObj *picture;
    /* 0x5034 */ u8 unk5034[8];
    /* 0x503C */ u8 buttonA;
    /* 0x503D */ u8 buttonB;
    /* 0x5040 */ struct MenuIcon icon;
    /* 0x5048 */ struct TreasureSprite scrollBar;
    /* 0x5050 */ struct TreasureList list;
    /* 0x5058 */ struct TreasureItem *items;
    /* 0x505C */ struct TreasureSprite numbers[TREASURE_LINES_SHOWN];
};

typedef s32 (*TreasureFunc)(struct Task *task, struct TreasureScreen *screen);

extern const u8 gUnk_083D2D80[];
extern const u8 gUnk_083D2E00[];
extern const u8 gUnk_083D3424[];
extern const u8 gUnk_083D35E4[];
extern const u8 gUnk_083E4B60[];
extern const u8 gUnk_083E4BE0[];
extern const u8 gUnk_083E4C00[];
extern const u8 gUnk_083E6C00[];
extern const u8 gUnk_083E6C20[];                            // "????????": name of a missing treasure
extern const u8 gUnk_083E6C2C[];
extern const u8 gUnk_083E6C34[];                            // description shown at first
extern const u8 gUnk_083E6C50[];                            // description of a missing treasure
extern const u8 gUnk_083E6C78[];
extern const struct TreasureEntry gUnk_083E75CC[TREASURE_LINE_COUNT];
extern const u8 *const gUnk_083E7860[5];                    // text colors
extern const struct WindowTemplate gUnk_083E7874[];
extern const struct BgTemplate gUnk_083E78A4[4];
extern const TreasureFunc gUnk_083E78B4[];

void Sub_08098448(struct Task *task, struct TreasureScreen *screen);
s32 Sub_08098490(struct Task *task, struct TreasureScreen *screen);
s32 Sub_08098590(struct Task *task, struct TreasureScreen *screen);
s32 Sub_080985B0(struct Task *task, struct TreasureScreen *screen);
s32 Sub_080986AC(struct Task *task, struct TreasureScreen *screen);
s32 Sub_080987D4(struct Task *task, struct TreasureScreen *screen);
void Sub_08098A84(struct TreasureScreen *screen, u8 first, u8 last, u8 palSlot);
void Sub_08098B80(struct TreasureScreen *screen);
void Sub_08098BB8(struct TreasureScreen *screen, u32 state);
bool32 Sub_08098BC0(struct TreasureScreen *screen);
void Sub_08098D1C(struct GameState *gs, struct TreasureItem *item, const struct TreasureEntry *entry);
void Sub_08098DB4(struct TreasureScreen *screen, s16 x, s16 y, u8 palSlot);
void Sub_08098EE0(struct TreasureScreen *screen);
void Sub_08098F0C(s32 id, struct TreasureSprite *picture, s16 x, s16 y, u8 palSlot);
void Sub_08098FFC(struct TreasureSprite *picture);
void Sub_08099018(struct TreasureScreen *screen, u32 palSlot);
void Sub_080990E4(struct TreasureScreen *screen);
void Sub_080991D8(struct TreasureScreen *screen);
void Sub_08099204(struct TreasureScreen *screen);
void Sub_08099238(struct TreasureScreen *screen, s8 delta);
void Sub_080993AC(struct TreasureScreen *screen);
void Sub_08099400(struct TreasureScreen *screen);
void Sub_0809947C(struct TreasureScreen *screen);
void Sub_0809951C(void);
const u8 *Sub_080995C4(u16 id);

#endif // GUARD_ENGINE_98448_H
