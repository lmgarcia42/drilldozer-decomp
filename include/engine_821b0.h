#ifndef GUARD_ENGINE_821B0_H
#define GUARD_ENGINE_821B0_H

#include "engine_4345c.h"

// Blocks the player can carry on the drill dozer (enemy type 161), the
// sockets they are put into (enemy type 162) and the map block that dissolves
// once every socket is filled.

#define ENEMY_TYPE_CARRIED_BLOCK 161
#define ENEMY_TYPE_BLOCK_SOCKET  162

struct CarriedBlock
{
    /* 0x00 */ struct DrillBlock block;
    /* 0x1C */ struct Enemy *socket;            // the block was taken out of
    /* 0x20 */ u8 step;
    /* 0x21 */ u8 carried;
    /* 0x22 */ s8 dropDirection;                // -1: none
    /* 0x23 */ u8 bounces;
    /* 0x24 */ u8 dropped;
};

struct BlockSocket
{
    /* 0x0 */ u8 step;
    /* 0x1 */ u8 filled:1;
};

struct SocketDoor
{
    /* 0x00 */ u8 dissolving;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 step;
    /* 0x03 */ u8 paletteNum;
    /* 0x04 */ u8 fade;
    /* 0x05 */ u8 timer;
    /* 0x06 */ u8 pattern;
    /* 0x07 */ u8 frame;
    /* 0x08 */ u8 pixels[64];
};

struct DissolveRect
{
    /* 0x0 */ u8 left;
    /* 0x1 */ u8 top;
    /* 0x2 */ u8 right;
    /* 0x3 */ u8 bottom;
};

extern const struct DissolveRect *const gDissolvePatterns[4]; // 0x08240738
extern const s32 gUnk_08240748;                             // 0x08240748 (frames of a pattern)
extern const struct MapRect gUnk_08392518;                  // 0x08392518
extern const struct MapRect gUnk_08392520;                  // 0x08392520
extern const struct EnemyBounce gUnk_08392528;              // 0x08392528
extern const s8 gUnk_08392544[];                            // 0x08392544 (vertical movement when picked up)
extern const s8 gUnk_08392550[];                            // 0x08392550 (vertical movement when put down)

// Functions
void Sub_080821B0(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08082264(struct Enemy *enemy);
void Sub_08082354(struct Enemy *enemy);
void Sub_08082360(struct Enemy *enemy);
void Sub_0808236C(struct Enemy *enemy);
void Sub_080823A4(struct Enemy *enemy);
void Sub_080823D0(struct Task *task, struct Enemy *enemy);
s32 Sub_080824BC(struct Enemy *enemy);
void Sub_080824D0(struct Enemy *enemy, struct DrillBlock *block);
bool32 Sub_08082538(struct Enemy *enemy);
bool32 Sub_080826C8(struct Enemy *enemy, const struct MapOffset *target);
bool32 Sub_08082824(struct Enemy *enemy, s32 direction);
void Sub_080828EC(struct Enemy *enemy, s32 x, s32 y, struct MapOffset *out);
struct Enemy *Sub_08082910(struct Enemy *enemy, struct CarriedBlock *work);
void Sub_08082940(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08082998(struct Enemy *enemy);
void Sub_080829E8(struct Enemy *enemy);
void Sub_080829EC(struct Enemy *enemy);
void Sub_080829F0(struct Enemy *enemy);
void Sub_080829F4(struct Enemy *enemy);
void Sub_08082A18(struct Task *task, struct Enemy *enemy);
bool32 Sub_08082AE4(struct Enemy *enemy);
struct Enemy *Sub_08082B1C(struct GameState *gs);
bool32 Sub_08082B5C(struct GameState *gs, struct Enemy *enemy, s8 *dropDirection);
void Sub_08082B80(struct GameState *gs);
bool32 Sub_08082B8C(struct GameState *gs, s32 direction);
bool32 Sub_08082BC4(struct GameState *gs);
void Sub_08082BFC(struct Task *task, void *data);
bool32 Sub_08082C40(struct GameState *gs);
void Sub_08082C88(struct Enemy *enemy);
void Sub_08082CAC(struct Enemy *enemy);
void Sub_08082D0C(struct Enemy *enemy);
void Sub_08082D34(struct Enemy *enemy, s32 mode);
void Sub_08082D74(struct Task *task, void *data);

#endif // GUARD_ENGINE_821B0_H
