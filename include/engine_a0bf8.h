#ifndef GUARD_ENGINE_A0BF8_H
#define GUARD_ENGINE_A0BF8_H

#include "engine_a1ee8.h"
#include "sprite_core.h"
#include "engine_7bad4.h"

// The in-game menu (see engine_a1ee8.h): its entries, what they ask before
// they do something, and saving the game.

// MENU_PHASE, index into gUnk_083F4CF0
enum
{
    MENU_PHASE_INIT,
    MENU_PHASE_LOAD,
    MENU_PHASE_DRAW,
    MENU_PHASE_CLOSE,
    MENU_PHASE_SELECT,
    MENU_PHASE_SAVE,
    MENU_PHASE_CONNECT,
    MENU_PHASE_LEAVE,
    MENU_PHASE_OPTIONS
};

// GameMenuEntry.action
enum
{
    MENU_ACTION_SAVE,
    MENU_ACTION_CONNECT,
    MENU_ACTION_LEAVE,
    MENU_ACTION_OPTIONS,
    MENU_ACTION_BACK
};

// MENU_EXIT
enum
{
    MENU_EXIT_BACK,
    MENU_EXIT_LEAVE,
    MENU_EXIT_RESET
};

// Meaning of the fields engine_a1ee8.h leaves without a name
#define MENU_PHASE(menu)        ((menu)->unk08)                         // MENU_PHASE_*
#define MENU_STEP(menu)         ((menu)->unk09)
#define MENU_NEXT_PHASE(menu)   ((menu)->unk0A)                         // after the box is closed
#define MENU_TIMER(menu)        ((menu)->boxStep)                       // while the box is open
#define MENU_BOX_CHOICE(menu)   ((menu)->unk0C[0])                      // when the box was closed
#define MENU_FADES_BLACK(menu)  ((menu)->unk0C[1])
#define MENU_CURSOR(menu)       ((menu)->unk0C[2])
#define MENU_BOX_CURSOR(menu)   ((menu)->unk10)
#define MENU_EXIT(menu)         ((menu)->unk13)                         // MENU_EXIT_*
#define MENU_SAVE_RESULT(menu)  (*(s32 *)&(menu)->unk19[3])             // 0x1C
#define MENU_BUTTON_A(menu)     ((menu)->unk21[0])                      // 0x21, ids of the button sprites
#define MENU_BUTTON_B(menu)     ((menu)->unk21[1])                      // 0x22
#define MENU_ICON(menu)         ((struct MenuIcon *)&(menu)->unk21[3])  // 0x24
#define MENU_TILEMAP(menu, i)   (&(menu)->unk21[0xB + (i) * 0x1000])    // 0x2C

struct GameMenuEntry
{
    /* 0x0 */ u32 action;                       // MENU_ACTION_*
    /* 0x4 */ const u8 *label;
    /* 0x8 */ const u8 *description;
};

typedef bool32 (*GameMenuFunc)(struct Task *task, struct GameMenu *menu);

extern const struct GameMenuEntry gUnk_083F4C1C[GAME_MENU_ENTRY_COUNT];
extern const u8 *const gUnk_083F4BF8[];                     // messages
extern const u8 *const gUnk_083F4C6C[];                     // text colors
extern const u8 gUnk_083F4A54[];                            // texts
extern const u8 gUnk_083F4A58[];
extern const u8 gUnk_083F4A8C[];
extern const u8 gUnk_083F4A9C[];
extern const u8 gUnk_083F4AAC[];
extern const u8 gUnk_083F4AB0[];
extern const u16 gUnk_083F3F20[];                           // tilemaps
extern const u16 gUnk_083F40E0[];
extern const u16 gUnk_083F424C[];
extern const u16 gUnk_083F43B8[];
extern const u16 gUnk_083F4524[];                           // tiles
extern const u16 gUnk_083F49D4[];                           // palettes
extern const struct WindowTemplate gUnk_083F4C80[];         // by the number of entries
extern const struct WindowTemplate gUnk_083F4CA0[];
extern const struct WindowTemplate gUnk_083F4CC0[];
extern const struct BgTemplate gUnk_083F4CE0[4];
extern const GameMenuFunc gUnk_083F4CF0[];

void Sub_080A0BF8(struct Task *task, void *arg);
bool32 Sub_080A0C3C(struct Task *task, struct GameMenu *menu);
bool32 Sub_080A0D70(struct Task *task, struct GameMenu *menu);
bool32 Sub_080A0D94(struct Task *task, struct GameMenu *menu);
bool32 Sub_080A0EFC(struct Task *task, struct GameMenu *menu);
bool32 Sub_080A1108(struct Task *task, struct GameMenu *menu);
bool32 Sub_080A12C4(struct Task *task, struct GameMenu *menu);
bool32 Sub_080A1558(struct Task *task, struct GameMenu *menu);
bool32 Sub_080A1654(struct Task *task, struct GameMenu *menu);
bool32 Sub_080A173C(struct Task *task, struct GameMenu *menu);
s32 Sub_080A184C(struct GameMenu *menu);                    // Number of entries
void Sub_080A1878(struct GameMenu *menu, u32 phase);        // Start a phase
bool32 Sub_080A1880(struct GameMenu *menu);                 // Load the graphics, TRUE when done
void Sub_080A1990(struct GameMenu *menu);                   // Draw the entries
void Sub_080A1A04(struct GameMenu *menu);                   // Draw the description
void Sub_080A1A50(struct GameMenu *menu);                   // Draw the title
void Sub_080A1AA0(struct GameMenu *menu);                   // Window of the narrow box
void Sub_080A1B54(struct GameMenu *menu);                   // Window of the wide box
bool32 Sub_080A1C08(struct GameMenu *menu);                 // Open the narrow box, TRUE when done
bool32 Sub_080A1D6C(struct GameMenu *menu);                 // Close the narrow box, TRUE when done

#endif // GUARD_ENGINE_A0BF8_H
