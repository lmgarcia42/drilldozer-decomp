#ifndef GUARD_ENGINE_47A48_H
#define GUARD_ENGINE_47A48_H

#include "engine_42000.h"

// The drill gear icons on the status bar (continued at 0x0804804C).

#define GEAR_ICON_COUNT      3
#define GEAR_ICON_MATRIX     3
#define GEAR_ICON_TILE       325
#define GEAR_ICON_TILE_COUNT 4
#define GEAR_OVERDRIVE       3          // Player_GetDrillGear beyond the last gear

struct GearIcons
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct SpriteObj *sprites[GEAR_ICON_COUNT];
    /* 0x10 */ struct Task *task;
    /* 0x14 */ u16 overdriveTimer;
    /* 0x16 */ u16 timers[GEAR_ICON_COUNT];
    /* 0x1C */ u8 zoomStates[GEAR_ICON_COUNT]; // 0: not started, 1: running, 2: done
    /* 0x1F */ u8 shakeSteps[GEAR_ICON_COUNT];
    /* 0x22 */ u8 overdriveShown:1;     // the animation has finished
               u8 overdriveStep:7;
    /* 0x23 */ u8 idleMask;             // icons already reset by Sub_08048134
    /* 0x24 */ u8 savedHidden;          // bit per icon
    /* 0x28 */ struct SpriteAffineState affine;
    /* 0x34 */ struct SpriteAnimState savedAnims[GEAR_ICON_COUNT];
    /* 0x4C */ struct MapOffset pos;
};

extern struct GearIcons *gUnk_02035A74;                     // 0x02035A74

extern const struct MapOffset gUnk_082CA0AC[GEAR_ICON_COUNT]; // 0x082CA0AC
extern const struct SpriteTemplate gUnk_082CA0B8;           // 0x082CA0B8
extern const void *const gUnk_082CA990[GEAR_ICON_COUNT];    // 0x082CA990 (tiles)
extern const struct AnimOffsetCmd gUnk_082CA99C[];          // 0x082CA99C (third gear)
extern const struct AnimOffsetCmd gUnk_082CA9AC[];          // 0x082CA9AC (first gear)
extern const struct AnimOffsetCmd gUnk_082CA9CC[];          // 0x082CA9CC (second gear)
extern const struct AnimOffsetCmd gUnk_082CA9EC[];          // 0x082CA9EC (overdrive, starting)
extern const struct AnimOffsetCmd gUnk_082CAA7C[];          // 0x082CAA7C (overdrive)
extern const struct AffineAnimCmd gUnk_082CAAAC[];          // 0x082CAAAC
extern const struct AffineAnimCmd gUnk_082CAABC[];          // 0x082CAABC

void Sub_08047A48(void);
void Sub_08047A60(void);
void Sub_08047AC8(void);
void Sub_08047C30(struct GameState *gs);
void Sub_08047C80(struct GearIcons *icons);
void Sub_08047D14(struct Task *task, void *arg);
void Sub_08047DB0(struct GearIcons *icons, s32 gear);
void Sub_08047DE4(struct GearIcons *icons, s32 index, s32 resetOthers);
void Sub_08047EDC(struct GearIcons *icons, s32 index, s32 restore);

s32 GameState_AreTasksStopped(struct GameState *gs);
bool32 Sub_0800B234(struct GameState *gs, u32 mask);
s32 Sub_080175A8(struct GameState *gs);
void Sub_0804804C(struct GearIcons *icons, s32 index);
void Sub_080480C4(struct GearIcons *icons, s32 index);
void Sub_08048134(struct GearIcons *icons, s32 index);
void Sub_080481F0(struct GameState *gs);

#endif // GUARD_ENGINE_47A48_H
