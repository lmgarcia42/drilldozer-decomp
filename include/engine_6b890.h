#ifndef GUARD_ENGINE_6B890_H
#define GUARD_ENGINE_6B890_H

#include "engine_4e038.h"

// The drill-powered winch: the player cranks it with the drill to move a
// platform drawn on background 3. Its position is kept in game variable 0.

#define WINCH_POS_MAX        960
#define WINCH_POS_DARK       0x226              // the backdrop is darker above this position

#define WINCH_LIMIT_NONE     -1

// Work area of the winch
struct Winch
{
    /* 0x00 */ struct SpriteObj *drill;
    /* 0x04 */ struct SpriteObj *buttonL;
    /* 0x08 */ struct SpriteObj *buttonR;
    /* 0x0C */ u8 state;
    /* 0x10 */ s32 position;
    /* 0x14 */ u8 turnTimer;
    /* 0x15 */ u8 shaking;
    /* 0x16 */ u8 direction;
    /* 0x17 */ s8 limit;
    /* 0x18 */ u8 unk18[2];
    /* 0x1A */ s16 screenX;
    /* 0x1C */ s16 screenY;
    /* 0x1E */ u8 dark;
    /* 0x1F */ u8 unk1F[5];
    /* 0x24 */ u8 fadeTimer;
    /* 0x25 */ u8 fadeOut;
    /* 0x26 */ s16 fadeLevel;
    /* 0x28 */ u8 drillFreed:1;
               u8 drillLoose:1;
               u8 locked:1;
               u8 darkChanged:1;
    /* 0x29 */ u8 door;
    /* 0x2A */ u8 scrollTimer;
    /* 0x2C */ struct MapOffset platformPos;
};

// Work area of the enemy linked to the winch (type 147)
struct WinchLinked
{
    /* 0x00 */ u8 unk00[0x10];
    /* 0x10 */ struct Enemy *winch;
};

typedef s32 (*WinchStateFunc)(struct Enemy *enemy, struct Winch *winch);

extern const u16 gUnk_082348AC[];
extern const u16 gUnk_08339F7C[];
extern const u8 gUnk_0833A77C[];
extern const struct MapOffset gUnk_0833AF7C[2];
extern const struct AnimCmd gUnk_0833B044[];
extern const WinchStateFunc gUnk_0833B058[];

s32 Sub_0806B890(struct Enemy *enemy, struct Winch *winch);
s32 Sub_0806B8C8(struct Enemy *enemy, struct Winch *winch);
s32 Sub_0806B910(struct Enemy *enemy, struct Winch *winch);
s32 Sub_0806BC08(struct Enemy *enemy, struct Winch *winch);
s32 Sub_0806BC30(struct Enemy *enemy, struct Winch *winch);
void Sub_0806BC6C(struct Enemy *enemy, const struct MapOffset *pos);
void Sub_0806BCA0(struct Winch *winch);
struct SpriteObj *Sub_0806BCF0(struct MapOffset pos);
struct SpriteObj *Sub_0806BD74(struct MapOffset pos);
struct SpriteObj *Sub_0806BDCC(struct MapOffset pos);
void Sub_0806BE24(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0806BFEC(struct Enemy *enemy);

#endif // GUARD_ENGINE_6B890_H
