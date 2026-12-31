#ifndef GUARD_ENGINE_1D940_H
#define GUARD_ENGINE_1D940_H

#include "global.h"
#include "irq_dma.h"
#include "map_layer.h"
#include "sprite_core.h"

struct GameState;

// Energy display of the HUD: a two part bar for the current energy tank and a
// row of icons for the full and empty tanks. It counts to a new value over a
// few frames.

#define ENERGY_PER_TANK        100
#define ENERGY_TANKS_MAX       6           // besides the one shown by the bar
#define ENERGY_MAX             700
#define ENERGY_LOW             30
#define ENERGY_COUNT_TIME      24

#define ENERGY_HUD_SPRITE_COUNT 6

enum
{
    ENERGY_HUD_INIT,
    ENERGY_HUD_COUNT,                      // counting to the new value
    ENERGY_HUD_IDLE,
    ENERGY_HUD_DEMO,                       // keeps draining from full to empty
};

struct EnergyHud
{
    /* 0x00 */ u8 state;                   // ENERGY_HUD_*
    /* 0x02 */ s16 timer;
    /* 0x04 */ u16 oldValue;
    /* 0x06 */ u16 value;
    /* 0x08 */ u16 maxValue;
    /* 0x0A */ u16 level;                  // energy being shown
    /* 0x0C */ s8 prevLevel;
    /* 0x10 */ struct GameState *gs;
    /* 0x14 */ struct MapOffset pos;
    /* 0x18 */ struct MapOffset offset;    // screen shake
    /* 0x1C */ struct SpriteObj *sprites[ENERGY_HUD_SPRITE_COUNT];
}; // size 0x34

extern struct EnergyHud *gEnergyHud;                  // 0x0203587C
extern const u8 gEnergyHudPalette[];                  // 0x08237144
extern const u8 gEnergyHudFrameTiles[];               // 0x08237184
extern const u8 gEnergyHudBarTiles[];                 // 0x08237384, 2 tiles per level
extern const u8 gEnergyHudLabelTiles[];               // 0x08237504
extern const u8 gEnergyHudFullTankTiles[];            // 0x08237784
extern const u8 gEnergyHudEmptyTankTiles[];           // 0x082377A4
extern const u8 gUnk_082EBDA0[];                      // 0x082EBDA0

void Sub_0801D940(const void *tiles, u16 tile, u16 size);
u32 Sub_0801D95C(u32 value, u32 maxValue);
u32 Sub_0801D96C(u32 oldValue, u32 value, u32 maxValue, s16 timer);
void Sub_0801D9B8(struct EnergyHud *hud);
void Sub_0801DA84(struct EnergyHud *hud, u16 energy);
void Sub_0801DC5C(struct EnergyHud *hud);
void Sub_0801DC78(struct Task *task);
void Sub_0801DCA4(struct Task *task, struct EnergyHud *hud);
void Sub_0801DD1C(struct EnergyHud *hud);
void Sub_0801DD60(struct EnergyHud *hud);
void Sub_0801DD84(struct GameState *gs);
void Sub_0801DE14(u16 oldEnergy, u16 energy);
bool32 Sub_0801DE88(s16 amount);
s32 Sub_0801DF44(s32 count);
void Sub_0801DF80(void);
void Sub_0801DF94(void);
void Sub_0801DFE4(u32 hidden);

#endif // GUARD_ENGINE_1D940_H
