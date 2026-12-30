#ifndef GUARD_ENGINE_33E78_H
#define GUARD_ENGINE_33E78_H

#include "engine_31054.h"

// Player state 4: drilling through the inside of a wall.

#define TUNNEL_SPEED        2
#define TUNNEL_CENTER       15      // from the corner of a 32x32 tunnel mouth

struct PlatformRider;

struct TunnelAnim
{
    /* 0x0 */ const void *unk0;
    /* 0x4 */ u16 size;
};

extern s32 gUnk_03005448;                                   // 0x03005448

extern const s32 gUnk_082ADAA8[];                           // 0x082ADAA8
extern const PlayerStepFunc gPlayerTunnelSteps[];           // 0x082ADB0C
extern const s32 gUnk_082ADBDC[];                           // 0x082ADBDC
extern const struct TunnelAnim gUnk_08398160[];             // 0x08398160

u8 Sub_08033E78(struct Player *player);
void Sub_08033E8C(struct Player *player);
s32 Sub_08033EC8(struct Player *player);
s32 Sub_08033F88(struct Player *player);
s32 Sub_08034084(struct Player *player);
s32 Sub_0803417C(struct Player *player);
s32 Sub_0803426C(struct Player *player);
s32 Sub_08034364(struct Player *player);
s32 Sub_08034454(struct Player *player);

#endif // GUARD_ENGINE_33E78_H
