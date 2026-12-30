#ifndef GUARD_ENGINE_963C4_H
#define GUARD_ENGINE_963C4_H

#include "engine_5b9f0.h"
#include "engine_7bad4.h"

// The shop: energy tanks, two drill gears and six treasure maps.

#define SHOP_ITEM_COUNT     10          // the last one leaves the shop
#define SHOP_MAP_COUNT      6
#define SHOP_FIRST_MAP      3
#define SHOP_LINE_COUNT     4           // lines shown at a time
#define SHOP_MAX_TANKS      6

#define SHOP_PRICE_UNKNOWN  -1

// Shop.state (index into gUnk_083CF568)
enum
{
    SHOP_STATE_INIT,
    SHOP_STATE_LOAD,
    SHOP_STATE_SHOW,
    SHOP_STATE_LEAVE,
    SHOP_STATE_LIST,
    SHOP_STATE_BUY,
    SHOP_STATE_CONFIRM,
    SHOP_STATE_GOODBYE,
    SHOP_STATE_WELCOME
};

// Index into gUnk_083CF540, besides the texts of the chosen item
enum
{
    SHOP_TEXT_WELCOME,
    SHOP_TEXT_GOODBYE = 2,
    SHOP_TEXT_SOLD_OUT,
    SHOP_TEXT_BOUGHT_4,
    SHOP_TEXT_LOCKED,
    SHOP_TEXT_NO_MONEY,
    SHOP_TEXT_CONFIRM,
    SHOP_TEXT_CLEARED,
    SHOP_TEXT_BOUGHT,
    SHOP_TEXT_DESCRIPTION = 0xFF
};

// ShopItem.status
enum
{
    SHOP_ITEM_AVAILABLE,
    SHOP_ITEM_BOUGHT,
    SHOP_ITEM_MAP_BOUGHT,
    SHOP_ITEM_LOCKED,
    SHOP_ITEM_CLEARED
};

struct ShopEntry
{
    /* 0x00 */ u8 id;
    /* 0x04 */ const u8 *name;
    /* 0x08 */ const u8 *description;
    /* 0x0C */ const u8 *boughtText;
    /* 0x10 */ s32 price;
};

struct ShopItem
{
    /* 0x00 */ u8 id;
    /* 0x04 */ const u8 *name;
    /* 0x08 */ const u8 *description;
    /* 0x0C */ const u8 *boughtText;
    /* 0x10 */ s32 price;
    /* 0x14 */ u32 status;
    /* 0x18 */ s32 count;
};

struct Shop
{
    /* 0x0000 */ u8 state;
    /* 0x0001 */ u8 step;
    /* 0x0002 */ u8 nextState;          // after the confirmation box is closed
    /* 0x0003 */ u8 boxFrame;
    /* 0x0004 */ u32 money;
    /* 0x0008 */ u8 buttonA;
    /* 0x0009 */ u8 buttonB;
    /* 0x000A */ u8 isReturn;           // back from the screen that shows a new gear
    /* 0x000B */ u8 showGear;           // leaves to that screen
    /* 0x000C */ u8 first;              // items on screen
    /* 0x000D */ u8 last;
    /* 0x000E */ u8 cursor;
    /* 0x000F */ u8 line;
    /* 0x0010 */ u8 prevCursor;
    /* 0x0011 */ u8 prevLine;
    /* 0x0012 */ u8 confirmCursor;      // 0: yes, 1: no
    /* 0x0014 */ struct GameState *gs;
    /* 0x0018 */ struct Task *task;
    /* 0x001C */ struct MenuIcon icon;
    /* 0x0024 */ struct DrillIcon drillIcon;
    /* 0x002C */ u16 unk2C;
    /* 0x002E */ u16 scrollTileNum;
    /* 0x0030 */ struct SpriteObj *scrollBar;
    /* 0x0034 */ u8 tilemap3[0x1000];
    /* 0x1034 */ u8 tilemap2[0x2000];
    /* 0x3034 */ u8 tilemap1[0x1000];
    /* 0x4034 */ u8 tilemap0[0x1000];
    /* 0x5034 */ struct ShopItem *items;
    /* 0x5038 */ struct MapRect area;
    /* 0x5040 */ s16 centerY[2];
    /* 0x5044 */ s16 centerX[2];
};

typedef s32 (*ShopFunc)(struct Task *task, struct Shop *shop);

extern const u8 gUnk_083CE580[];
extern const u8 gUnk_083CE584[];
extern const u8 gUnk_083CE8C8[];
extern const u8 gUnk_083CE8CC[];
extern const u8 gUnk_083CE9C4[];                            // description of a locked item
extern const u8 gUnk_083CE9D4[];                            // name of a locked item
extern const struct ShopEntry gUnk_083CE9DC[SHOP_ITEM_COUNT];
extern const u8 gUnk_083CEAA4[];
extern const u16 gUnk_083CEF64[];
extern const u8 gUnk_083CEFE4[];
extern const u8 gUnk_083CF2BC[];
extern const u8 gUnk_083CF47C[];
extern const u16 gUnk_083CF49C[];
extern const u8 *const gUnk_083CF4D0[6];                    // text colors
extern const struct WindowTemplate gUnk_083CF4E8[];
extern const struct BgTemplate gUnk_083CF520[4];
extern const u8 gUnk_083CF530[];                            // price of a locked item
extern const u8 *const gUnk_083CF540[];                     // texts of the shopkeeper
extern const ShopFunc gUnk_083CF568[];

void Sub_080963C4(struct Shop *shop, u32 palSlot);
void Sub_08096470(struct Shop *shop);
void Sub_080964D8(struct Shop *shop);
void Sub_080964F4(struct Task *task, struct Shop *shop);
s32 Sub_08096530(struct Task *task, struct Shop *shop);
s32 Sub_08096550(struct Task *task, struct Shop *shop);
s32 Sub_08096570(struct Task *task, struct Shop *shop);
s32 Sub_08096688(struct Task *task, struct Shop *shop);
s32 Sub_080967B8(struct Task *task, struct Shop *shop);
s32 Sub_0809688C(struct Task *task, struct Shop *shop);
s32 Sub_080969E4(struct Task *task, struct Shop *shop);
s32 Sub_08096AC8(struct Task *task, struct Shop *shop);
s32 Sub_08096B58(struct Task *task, struct Shop *shop);
void Sub_08096C94(struct Shop *shop);
void Sub_08096D78(struct Shop *shop);
bool32 Sub_08096D9C(struct Shop *shop);
void Sub_08096F20(struct Shop *shop, u32 state);
bool32 Sub_08096F28(struct Shop *shop);
bool32 Sub_08097088(struct Shop *shop);
void Sub_080971F4(struct Shop *shop, u8 mode);
void Sub_08097388(struct Shop *shop, u8 textId);
void Sub_0809744C(struct Shop *shop);
void Sub_08097498(struct Shop *shop);
void Sub_080974E8(struct Shop *shop);
bool32 Sub_08097538(struct Shop *shop);
bool32 Sub_080975D4(struct GameState *gs, struct ShopItem *item, const struct ShopEntry *entry);
bool32 Sub_08097804(struct Shop *shop);
void Sub_08097840(void);
void Sub_08097930(u8 cursor);

#endif // GUARD_ENGINE_963C4_H
