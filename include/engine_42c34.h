#ifndef GUARD_ENGINE_42C34_H
#define GUARD_ENGINE_42C34_H

#include "engine_42000.h"

// Per-map start functions and the small tasks they create.

// Waits for a condition, then plays a scene
struct SceneWait
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ s32 step;
    /* 0x08 */ u32 unk08;
    /* 0x0C */ u32 scene;
    /* 0x10 */ s32 (*condition)(struct GameState *gs);
};

struct IntroTask
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ u8 step;
};

struct TimerDisplay
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ u8 unk4[8];
    /* 0xC */ u16 value;
};

extern const u16 gUnk_082BD358[3][4][2];                    // 0x082BD358 (linked block, block)
extern const u8 gUnk_082BD388[4][2];                        // 0x082BD388 (x, y in blocks)
extern const u8 gUnk_082BD390[3][2];                        // 0x082BD390

void Sub_08042C34(struct GameState *gs);
void Sub_08042C5C(struct GameState *gs);
void Sub_08042C84(struct GameState *gs);
void Sub_08042CBC(struct GameState *gs);
void Sub_08042CEC(struct GameState *gs);
void Sub_08042CF8(struct GameState *gs);
void Sub_08042D04(struct GameState *gs);
void Sub_08042D10(struct GameState *gs);
void Sub_08042D44(struct GameState *gs);
void Sub_08042D50(struct Task *task, struct SceneWait *wait);
s32 Sub_08042DA8(struct GameState *gs);
void Sub_08042DBC(struct GameState *gs);
void Sub_08042E04(struct GameState *gs);
void Sub_08042EB0(void);
void Sub_08042EB4(struct GameState *gs);
void Sub_08042EC0(struct GameState *gs);
void Sub_08042ECC(struct GameState *gs);
void Sub_08042ED8(struct GameState *gs);
void Sub_08042EE4(struct GameState *gs);
void Sub_08042EF0(struct GameState *gs);
void Sub_08042EFC(struct GameState *gs);
void Sub_08042F08(struct GameState *gs);
void Sub_08042F14(struct GameState *gs);
void Sub_080430AC(struct GameState *gs);
void Sub_080430B8(struct GameState *gs);
void Sub_080430D0(struct GameState *gs);
void Sub_080430DC(struct GameState *gs);
void Sub_080430E8(struct Task *task, struct IntroTask *intro);
void Sub_08043154(struct GameState *gs);
void Sub_08043184(struct GameState *gs);
void Sub_08043190(struct GameState *gs);
void Sub_0804319C(void);
void Sub_080431A0(struct GameState *gs);
void Sub_080431AC(struct GameState *gs);
void Sub_080431B8(struct GameState *gs);
void Sub_080431C4(void);
void Sub_080431C8(struct GameState *gs);
void Sub_08043214(struct GameState *gs);
void Sub_0804322C(struct GameState *gs);
void Sub_08043238(struct GameState *gs);
void Sub_08043244(struct GameState *gs);
void Sub_08043250(struct GameState *gs);
void Sub_080432B0(struct Task *task, struct GameState *gs);
void Sub_080432EC(struct GameState *gs);
void Sub_080432F8(struct GameState *gs);
void Sub_08043304(struct GameState *gs);
void Sub_08043318(struct GameState *gs);
void Sub_08043340(struct GameState *gs);
void Sub_0804335C(struct GameState *gs);
void Sub_08043388(struct GameState *gs);
void Sub_080433A0(struct GameState *gs);
void Sub_080433AC(struct GameState *gs);
void Sub_080433B8(struct GameState *gs);
void Sub_080433C4(struct GameState *gs);
void Sub_080433DC(struct GameState *gs);
void Sub_080433F4(struct GameState *gs);
void Sub_0804340C(struct GameState *gs);
void Sub_08043424(struct GameState *gs);
void Sub_0804343C(struct GameState *gs);

#endif // GUARD_ENGINE_42C34_H
