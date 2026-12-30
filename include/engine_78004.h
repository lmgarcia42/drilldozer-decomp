#ifndef GUARD_ENGINE_78004_H
#define GUARD_ENGINE_78004_H

#include "global.h"
#include "irq_dma.h"
#include "dma_heap.h"
#include "input.h"
#include "window.h"
#include "text.h"
#include "math_rng.h"
#include "sprite_core.h"
#include "map_layer.h"
#include "game_state.h"

// The main menu shown after the title screen, with four entry icons and the
// game's logo flying in.

#define MODE_MENU_ICON_COUNT     4
#define MODE_MENU_LOGO_COUNT     2
#define MODE_MENU_ITEM_COUNT     10
#define MODE_MENU_SONG           0x14D

#define ITEM_LIST_END            0xFF

// ModeMenu.state (index into gUnk_08374444)
enum
{
    MODE_MENU_STATE_INIT,
    MODE_MENU_STATE_LOAD,
    MODE_MENU_STATE_SHOW,
    MODE_MENU_STATE_INPUT,
    MODE_MENU_STATE_LOGO,
    MODE_MENU_STATE_SLIDE_OUT,
    MODE_MENU_STATE_SLIDE_IN,
    MODE_MENU_STATE_WAIT,
    MODE_MENU_STATE_LEAVE,
    MODE_MENU_STATE_START_GAME
};

// How the menu was entered
enum
{
    MODE_MENU_ENTER_TITLE,
    MODE_MENU_ENTER_BACK,       // coming back from one of the entries
    MODE_MENU_ENTER_START       // straight into the logo
};

// ModeMenu.cursor
enum
{
    MODE_MENU_ENTRY_0,          // only there once game flag 2 is set
    MODE_MENU_ENTRY_PLAY,
    MODE_MENU_ENTRY_2,
    MODE_MENU_ENTRY_3,
    MODE_MENU_ENTRY_4
};

struct MenuSprite
{
    /* 0x0 */ u16 tileNum;
    /* 0x4 */ struct SpriteObj *sprite;
};

struct ModeMenu
{
    /* 0x0000 */ u8 state;
    /* 0x0001 */ u8 nextState;
    /* 0x0002 */ u8 cursor;
    /* 0x0003 */ u8 minCursor;
    /* 0x0004 */ u8 mode;
    /* 0x0008 */ struct Task *task;
    /* 0x000C */ u8 step;
    /* 0x000D */ u8 timer;
    /* 0x000E */ u8 button;
    /* 0x0010 */ s16 scaleX;            // of the logo background
    /* 0x0012 */ s16 scaleY;
    /* 0x0014 */ s16 offsetY;
    /* 0x0016 */ u8 frame;
    /* 0x0017 */ u8 logoSwapped;
    /* 0x0018 */ u8 swapTimer;
    /* 0x0019 */ u8 unk19;
    /* 0x001A */ u8 zoomTimer;
    /* 0x001B */ u8 logoStep;
    /* 0x001C */ s16 bgSpeed;
    /* 0x0020 */ struct MenuSprite icons[MODE_MENU_ICON_COUNT];
    /* 0x0040 */ struct MenuSprite logos[4];
    /* 0x0060 */ struct MenuSprite logoGlows[4];
    /* 0x0080 */ struct MenuSprite label;
    /* 0x0088 */ u8 tilemap1[0x1000];
    /* 0x1088 */ u8 tilemap0[0x1000];
    /* 0x2088 */ u8 tilemap2[0x2000];
    /* 0x4088 */ u32 unk4088;
};

struct ModeMenuIconGfx
{
    const u16 *palette;
    const void *tiles;
    const struct AnimCmd *anim;
};

struct ItemBgGfx
{
    const u16 *palette;
    const void *tilemap;
};

// Index into gUnk_083744F4[icon]
#define ICON_X_OPEN     0
#define ICON_X_CLOSED   1

typedef void (*ModeMenuFunc)(struct Task *task, struct ModeMenu *menu);

extern s32 gUnk_02036104;                                   // last cursor position

extern const u8 *const gUnk_08364E34[];
extern const u16 gUnk_08364E48[];
extern const u8 gUnk_08364F08[];
extern const u8 gUnk_08365560[];
extern const u8 gUnk_08365BA0[];
extern const u8 gUnk_08366998[];
extern const u8 gUnk_083677D0[];
extern const u8 gUnk_08369A80[];
extern const u16 gUnk_0836B280[];
extern const u8 gUnk_0836B2A0[];
extern const struct AnimCmd gUnk_0836B3A0[];
extern const struct AnimCmd gUnk_0836B3B0[];
extern const struct AffineAnimCmd gUnk_0836B3B8[];
extern const struct AnimCmd gUnk_0836B3D8[];
extern const struct AffineAnimCmd gUnk_0836B3E8[];
extern const u8 gUnk_083743B4[];                            // text colors
extern const s16 gUnk_083743BA[MODE_MENU_LOGO_COUNT];       // logo x positions
extern const u8 gUnk_083743BE[MODE_MENU_LOGO_COUNT];        // logo priorities
extern const struct ModeMenuIconGfx gUnk_083743C0[MODE_MENU_ICON_COUNT];
extern const struct WindowTemplate gUnk_083743F0[];
extern const struct BgTemplate gUnk_08374400[];
extern const struct Vec2s gUnk_0837440C[];                  // cursor positions, menu closed
extern const struct Vec2s gUnk_08374420[];                  // cursor positions, menu open
extern const struct Vec2s gUnk_08374434[MODE_MENU_ICON_COUNT];
extern const ModeMenuFunc gUnk_08374444[];
extern const struct ItemBgGfx gUnk_08374498[];
extern const u8 gUnk_083744F0[MODE_MENU_ICON_COUNT];
extern const s16 gUnk_083744F4[MODE_MENU_ICON_COUNT][2];    // icon x positions

const u16 *Sub_08078004(void);
bool32 Sub_08078020(s8 direction);
void Sub_0807811C(struct Task *task, struct ModeMenu *menu);
void Sub_0807813C(struct Task *task, struct ModeMenu *menu);
void Sub_0807815C(struct Task *task, struct ModeMenu *menu);
void Sub_08078178(struct Task *task, struct ModeMenu *menu);
void Sub_080782A0(struct Task *task, struct ModeMenu *menu);
void Sub_08078414(struct Task *task, struct ModeMenu *menu);
void Sub_0807842C(struct Task *task, struct ModeMenu *menu);
void Sub_08078538(struct ModeMenu *menu);
void Sub_0807868C(struct Task *task, struct ModeMenu *menu);
void Sub_08078870(struct Task *task, struct ModeMenu *menu);
void Sub_080788D0(struct Task *task, struct ModeMenu *menu);
void Sub_080788F4(struct Task *task, struct ModeMenu *menu);
void Sub_08078A0C(struct Task *task, struct ModeMenu *menu);
void Sub_08078AA0(void);
void Sub_08078AAC(void);
void Sub_08078AB8(void);
void Sub_08078AC8(void);
void Sub_08078AD4(void);
void Sub_08078AE4(struct ModeMenu *menu);
void Sub_08078C08(struct ModeMenu *menu);
const void *Sub_08078C38(u8 index);
const u16 *Sub_08078C50(u8 index);
const struct AnimCmd *Sub_08078C68(u8 index);
void Sub_08078C80(struct ModeMenu *menu);
void Sub_08078C9C(struct ModeMenu *menu);
void Sub_08078EC8(struct ModeMenu *menu);
void Sub_08078F38(struct ModeMenu *menu);
void Sub_08079034(struct ModeMenu *menu);
void Sub_08079074(struct ModeMenu *menu);
void Sub_08079120(struct ModeMenu *menu);
void Sub_08079144(struct ModeMenu *menu);
void Sub_08079228(struct ModeMenu *menu);
bool32 Sub_08079254(struct ModeMenu *menu);
void Sub_080793C8(struct ModeMenu *menu, u32 state);
void Sub_080793D0(struct ModeMenu *menu);
void Sub_08079418(struct ModeMenu *menu);
void Sub_0807945C(struct ModeMenu *menu);
s32 Sub_080794A8(struct ModeMenu *menu);
s32 Sub_0807956C(struct ModeMenu *menu);
void Sub_08079648(struct ModeMenu *menu);
void Sub_080796F0(void);
void Sub_08079704(void);
void Sub_08079718(u8 mode);

#endif // GUARD_ENGINE_78004_H
