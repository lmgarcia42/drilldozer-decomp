#ifndef GUARD_ENGINE_1D460_H
#define GUARD_ENGINE_1D460_H

#include "global.h"
#include "irq_dma.h"
#include "game_state.h"
// engine_1a004.h types this one as u8, but the gauge treats it as 32-bit
#define Sub_0801C030 Sub_0801C030U8
#include "engine_1a004.h"
#undef Sub_0801C030
#include "sprite_core.h"

// Hit point gauge shown next to the enemy, object or block the player is
// drilling. There is one gauge; it drains to the new value, stays for a
// moment and disappears.

#define GAUGE_PART_COUNT   4
#define GAUGE_DRAIN_TIME   24
#define GAUGE_HOLD_TIME    18

enum
{
    GAUGE_STATE_INIT,
    GAUGE_STATE_DRAIN,
    GAUGE_STATE_HOLD,
    GAUGE_STATE_HIDDEN,
};

struct HitGauge
{
    /* 0x00 */ u8 state;                        // GAUGE_STATE_*
    /* 0x02 */ s16 timer;
    /* 0x04 */ u16 oldValue;
    /* 0x06 */ u16 value;
    /* 0x08 */ u16 maxValue;
    /* 0x0A */ s8 level;                        // 0-16
    /* 0x0B */ s8 prevLevel;
    /* 0x0C */ u8 savedHidden;                  // sprites were hidden when suspended
    /* 0x10 */ struct GameState *gs;
    /* 0x14 */ struct Enemy *enemy;             // followed by the gauge, or NULL
    /* 0x18 */ u16 blockPosition;
    /* 0x1C */ struct MapOffset offset;         // from the enemy
    /* 0x20 */ struct MapOffset pos;
    /* 0x24 */ struct SpriteObj *sprites[GAUGE_PART_COUNT];
    /* 0x34 */ u8 unk34[0x20];
};

// One of the four sprites making up the gauge
struct GaugePart
{
    /* 0x0 */ s8 x;
    /* 0x1 */ s8 y;
    /* 0x2 */ u8 index;                         // column of gGaugePartFrames
};

extern struct HitGauge *gHitGauge;                              // 0x02035878
extern const struct AnimCmd *const gGaugePartAnims[];           // 0x08236F6C
extern const u8 gGaugePartFrames[];                             // 0x08236F9C, [level][part]
extern const u8 gGaugeTiles[];                                  // 0x08236FE4

void Sub_0801D460(const void *tiles, u16 tile, u16 size);
void Sub_0801D47C(const void *palette, u8 slot);
u8 Sub_0801D494(u16 oldValue, u16 value, u16 maxValue, s16 timer);
void Sub_0801D4E8(struct HitGauge *gauge);
struct SpriteObj *Sub_0801D510(void);
void Sub_0801D550(struct SpriteObj *sprite, s16 x, s16 y, u8 frame);
void Sub_0801D574(struct HitGauge *gauge);
void Sub_0801D590(struct HitGauge *gauge, u8 level);
void Sub_0801D60C(struct HitGauge *gauge);
void Sub_0801D624(struct HitGauge *gauge);
void Sub_0801D640(struct Task *task);
void Sub_0801D66C(struct Task *task, struct HitGauge *gauge);
void Sub_0801D6D4(struct HitGauge *gauge);
void Sub_0801D724(struct HitGauge *gauge);
void Sub_0801D7AC(struct HitGauge *gauge);
void Sub_0801D7B8(struct GameState *gs);
void Sub_0801D804(struct Enemy *enemy, s16 x, s16 y, u16 oldHitPoints, u16 hitPoints, u16 maxHitPoints);
void Sub_0801D848(s16 x, s16 y, u16 oldHitPoints, u16 hitPoints, u16 maxHitPoints);
void Sub_0801D888(u16 position, s16 x, s16 y, u16 oldDurability, u16 newDurability, u16 maxDurability);
void Sub_0801D8D4(void);
void Sub_0801D8E8(void);
void Sub_0801D900(void);

#endif // GUARD_ENGINE_1D460_H
