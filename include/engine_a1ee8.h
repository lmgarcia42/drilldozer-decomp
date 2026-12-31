#ifndef GUARD_ENGINE_A1EE8_H
#define GUARD_ENGINE_A1EE8_H

#include "global.h"
#include "irq_dma.h"
#include "dma_heap.h"
#include "math_rng.h"
#include "window.h"
#include "game_state.h"

// End of the in-game menu module: the yes/no box that opens and closes in
// steps, and the function that starts the menu.

#define GAME_MENU_ENTRY_COUNT   5

struct GameMenu
{
    /* 0x0000 */ struct GameState *gs;
    /* 0x0004 */ struct Task *task;
    /* 0x0008 */ u8 unk08;
    /* 0x0009 */ u8 unk09;
    /* 0x000A */ u8 unk0A;
    /* 0x000B */ u8 boxStep;
    /* 0x000C */ u8 unk0C[3];
    /* 0x000F */ u8 entryCount;
    /* 0x0010 */ u8 unk10;
    /* 0x0011 */ u8 openedAs;                       // argument of Sub_080A2288
    /* 0x0012 */ u8 kind;
    /* 0x0013 */ u8 unk13;
    /* 0x0014 */ u8 entries[GAME_MENU_ENTRY_COUNT];
    /* 0x0019 */ u8 unk19[7];
    /* 0x0020 */ u8 boxWindowId;
    /* 0x0021 */ u8 unk21[0x400B];
};

extern u8 gUnk_02039184;                                    // 0x02039184
extern u16 gUnk_02039186;                                   // 0x02039186
extern u8 gUnk_02039188;                                    // 0x02039188 (the sound options below are kept)

bool32 Sub_080A1EE8(struct GameMenu *menu);                 // Open the box, TRUE when done
bool32 Sub_080A204C(struct GameMenu *menu);                 // Close the box, TRUE when done
void Sub_080A2288(struct GameState *gs, u8 kind);
void Sub_080A2340(struct GameState *gs);
void Sub_080A234C(void);
u8 Sub_080A2358(void);
void Sub_080A2364(void);

#endif // GUARD_ENGINE_A1EE8_H
