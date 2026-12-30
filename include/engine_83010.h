#ifndef GUARD_ENGINE_83010_H
#define GUARD_ENGINE_83010_H

#include "global.h"
#include "map_layer.h"
#include "sprite_core.h"

// Player states: carrying a block (0x19) and falling with it (0x1A), the
// geared drill jump (0x1B), the crouch-like pose 0x1F and its way back (0x20),
// and being thrown in a direction (0x21, 0x22).

struct GameState;
struct Enemy;

// 16.16 fixed point
union PlayerCoord
{
    s32 fixed;
    struct
    {
        u16 frac;
        s16 pixel;
    } part;
};

struct FixedVec
{
    /* 0x0 */ union PlayerCoord x;
    /* 0x4 */ union PlayerCoord y;
};

// Player.work of the carrying states
struct CarryWork
{
    /* 0x0 */ s32 unk0;                     // argument of Sub_0802FE5C
    /* 0x4 */ struct Enemy *block;
};

// Player.work of the geared jump
struct GearJumpWork
{
    /* 0x00 */ s32 facing;                  // at the start
    /* 0x04 */ s32 gear;
    /* 0x08 */ s32 framesLeft;
    /* 0x0C */ s32 effectFrames;            // left while the sparks are shown
    /* 0x10 */ s32 effectTimer;
    /* 0x14 */ s32 drillDelay;              // until the drill may turn
};

// Player.work of the thrown states
struct ThrowWork
{
    /* 0x00 */ u8 unk00[0xC];
    /* 0x0C */ s32 direction;               // PLAYER_DIR_*
    /* 0x10 */ struct FixedVec speed;
    /* 0x18 */ s32 distance;                // left, 16.16
    /* 0x1C */ s32 anim;
};

// Fields of engine_0f07c.h's struct Player used here (same object).
struct Player
{
    /* 0x000 */ u8 unk000[4];
    /* 0x004 */ s32 direction;
    /* 0x008 */ s32 dirX;                   // DIR_NONE when no direction is held
    /* 0x00C */ u8 unk00C[0x24];
    /* 0x030 */ struct GameState *gs;
    /* 0x034 */ u8 unk034[0x14];
    /* 0x048 */ s32 step;
    /* 0x04C */ u8 unk04C[0x20];
    /* 0x06C */ s32 airTurn;
    /* 0x070 */ u8 unk070[4];
    /* 0x074 */ s32 sliding;
    /* 0x078 */ u8 unk078[4];
    /* 0x07C */ s32 gear;
    /* 0x080 */ u8 unk080[0x74];
    /* 0x0F4 */ s32 stepSoundTimer;
    /* 0x0F8 */ u8 unk0F8[4];
    /* 0x0FC */ union
    {
        s32 timer;
        struct CarryWork carry;
        struct GearJumpWork jump;
        struct ThrowWork thrown;
    } work;
    /* 0x11C */ u8 unk11C[0x44];
    /* 0x160 */ struct FixedVec speed;
    /* 0x168 */ u8 unk168[0x144];
    /* 0x2AC */ struct SpriteObj *sprites[3];
};

struct PlayerAnim
{
    /* 0x00 */ u8 unk00[0x1C];
    /* 0x1C */ const struct AnimOffsetCmd *frames;
};

typedef s32 (*PlayerStepFunc)(struct Player *player);

extern s32 gUnk_030056FC;                                   // 0x030056FC (gravity of the geared jump)

extern const PlayerStepFunc gUnk_0839255C[];                // 0x0839255C
extern const PlayerStepFunc gUnk_0839256C[];                // 0x0839256C
extern const PlayerStepFunc gUnk_08392578[];                // 0x08392578
extern const PlayerStepFunc gUnk_08392588[];                // 0x08392588
extern const PlayerStepFunc gUnk_0839259C[];                // 0x0839259C
extern const PlayerStepFunc gUnk_083925A8[];                // 0x083925A8
extern const PlayerStepFunc gUnk_083925B4[];                // 0x083925B4
extern const struct FixedVec *const gUnk_083925EC[];        // 0x083925EC (start speed by facing and gear)
extern const s32 gUnk_083925FC[];                           // 0x083925FC (gravity by gear)
extern const s32 gUnk_08392608[];                           // 0x08392608 (duration by gear)
extern const s32 gUnk_08392614[];                           // 0x08392614 (effect duration by gear)

// Functions
u8 Sub_08083010(struct Player *player);
void Sub_08083024(struct Player *player, s32 *nextState);
s32 Sub_08083034(struct Player *player);
s32 Sub_08083070(struct Player *player);
s32 Sub_080830C8(struct Player *player);
s32 Sub_0808312C(struct Player *player);
u8 Sub_08083188(struct Player *player);
void Sub_0808319C(struct Player *player, s32 *nextState);
s32 Sub_080831AC(struct Player *player);
s32 Sub_080831D0(struct Player *player);
s32 Sub_08083204(struct Player *player);
void Sub_080832A8(struct GameState *gs, struct Enemy *block, u32 arg2);
struct Enemy *Sub_080832D0(struct GameState *gs);
s32 Sub_080832E4(struct Player *player);
s32 Sub_08083320(struct GameState *gs);
u8 Sub_08083364(struct Player *player);
s32 Sub_08083378(struct Player *player);
s32 Sub_080833F0(struct Player *player);
s32 Sub_080834DC(struct Player *player);
s32 Sub_080835E0(struct Player *player);
void Sub_08083648(struct Player *player, s32 facing, s32 gear);
void Sub_08083668(struct Player *player, s32 gear);
s32 Sub_0808368C(s32 gear);
s32 Sub_0808369C(s32 gear);
u8 Sub_080836AC(struct Player *player);
void Sub_080836C0(struct Player *player, s32 *nextState);
s32 Sub_080836E0(struct Player *player);
s32 Sub_08083714(struct Player *player);
s32 Sub_08083778(struct Player *player);
s32 Sub_080837C4(struct Player *player);
s32 Sub_08083804(struct Player *player);
bool32 Sub_08083858(struct Player *player);
u8 Sub_08083870(struct Player *player);
void Sub_08083884(struct Player *player, s32 *nextState);
s32 Sub_0808389C(struct Player *player);
s32 Sub_080838F4(struct Player *player);
s32 Sub_08083934(struct Player *player);
u8 Sub_08083978(struct Player *player);
void Sub_0808398C(struct Player *player, s32 *nextState);
s32 Sub_08083990(struct Player *player);
s32 Sub_080839D0(struct Player *player);
s32 Sub_080839F0(struct Player *player);
void Sub_08083A88(struct GameState *gs, const struct FixedVec *speed, s32 distance, s32 anim);
void Sub_08083AC8(struct GameState *gs, const struct FixedVec *speed, s32 distance, s32 anim);
u8 Sub_08083B08(struct Player *player);
s32 Sub_08083B1C(struct Player *player);
s32 Sub_08083B44(struct Player *player);

#endif // GUARD_ENGINE_83010_H
