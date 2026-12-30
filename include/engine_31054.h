#ifndef GUARD_ENGINE_31054_H
#define GUARD_ENGINE_31054_H

#include "global.h"
#include "map_layer.h"

// Player animation bookkeeping and the basic player states: standing (0),
// walking (1), falling (2) and jumping (3).

#define PLAYER_ANIM_NONE    189     // no override
#define PLAYER_ANIM_UNSET   342

// Values of Player.dirX, Player.dirY and the facing direction
#define DIR_NONE   -1
#define DIR_UP     0
#define DIR_DOWN   1
#define DIR_LEFT   2
#define DIR_RIGHT  3

// PlayerState step results
#define STATE_WAIT     0            // run the same step again next frame
#define STATE_NEXT     1            // Player.step was changed, run it right away
#define STATE_CHANGED  2            // the player entered another state

#define KEY_DPAD_UP    0x40
#define KEY_DPAD_DOWN  0x80
#define KEY_DPAD_ANY   0xF0

#define PLAYER_MAX_WALK_SPEED  0x30000

struct Room;

// 16.16 coordinate
union PlayerCoord
{
    s32 fixed;
    struct
    {
        u16 frac;
        s16 pixel;
    } part;
};

struct PlayerVec
{
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
};

struct PlayerAnim
{
    /* 0x00 */ u8 unk00[0x18];
    /* 0x18 */ u32 flags;
    /* 0x1C */ u8 unk1C[0x10];
    /* 0x2C */ const void *unk2C;
};

// Movement fields of engine_0f07c.h's struct Player (same object).
struct Player
{
    /* 0x000 */ u16 keysPressed;
    /* 0x002 */ u16 keysHeld;
    /* 0x004 */ s32 direction;
    /* 0x008 */ s32 dirX;           // DIR_LEFT, DIR_RIGHT or DIR_NONE
    /* 0x00C */ s32 dirY;           // DIR_UP, DIR_DOWN or DIR_NONE
    /* 0x010 */ u8 unk010[0x20];
    /* 0x030 */ struct Room *room;
    /* 0x034 */ u8 unk034[0x10];
    /* 0x044 */ s32 state;
    /* 0x048 */ s32 step;
    /* 0x04C */ u8 unk04C[8];
    /* 0x054 */ s32 unk054;
    /* 0x058 */ u8 unk058[4];
    /* 0x05C */ s32 unk05C;
    /* 0x060 */ s32 crouching;
    /* 0x064 */ u8 unk064[8];
    /* 0x06C */ s32 airTurn;
    /* 0x070 */ s32 jumpKind;       // index into the jump curves
    /* 0x074 */ s32 sliding;
    /* 0x078 */ u8 unk078[0x10];
    /* 0x088 */ s32 tunnelDir;      // way the player drills through a wall (engine_33e78)
    /* 0x08C */ u8 unk08C[0x10];
    /* 0x09C */ s32 tunnelBackwards;
    /* 0x0A0 */ s32 unk0A0;
    /* 0x0A4 */ u8 unk0A4[0x20];
    /* 0x0C4 */ s32 unk0C4;
    /* 0x0C8 */ u8 unk0C8[0x2C];
    /* 0x0F4 */ s32 stepSoundTimer;
    /* 0x0F8 */ u8 unk0F8[4];
    /* 0x0FC */ s32 timer;
    /* 0x100 */ u8 unk100[0x60];
    /* 0x160 */ union PlayerCoord speedX;
    /* 0x164 */ union PlayerCoord speedY;
    /* 0x168 */ u8 unk168[0x20];
    /* 0x188 */ struct MapRect tunnelEntry;
    /* 0x190 */ u8 unk190[0x18];
    /* 0x1A8 */ struct MapRect tunnelExit;
    /* 0x1B0 */ u8 unk1B0[0x48];
    /* 0x1F8 */ s32 unk1F8;
    /* 0x1FC */ s32 unk1FC;
    /* 0x200 */ s32 anim;
    /* 0x204 */ s32 prevAnim;
    /* 0x208 */ s32 unk208;
    /* 0x20C */ s32 unk20C;
    /* 0x210 */ s32 unk210;
};

typedef s32 (*PlayerStepFunc)(struct Player *player);

extern const struct PlayerAnim *const gPlayerAnims[];       // 0x0827BD28
extern const PlayerStepFunc gPlayerStandSteps[];            // 0x0827C878
extern const PlayerStepFunc gPlayerWalkSteps[];             // 0x0827C880
extern const PlayerStepFunc gPlayerFallSteps[];             // 0x0827C894
extern const PlayerStepFunc gPlayerJumpSteps[];             // 0x0827C8A4
extern const s16 *const gJumpCurves[];                      // 0x0827C924
extern const s32 gJumpLengths[];                            // 0x0827C930
extern const s32 gUnk_0827C93C[];                           // 0x0827C93C
extern const s32 gUnk_0827C94C[];                           // 0x0827C94C
extern const s32 gUnk_0827C95C[];                           // 0x0827C95C
extern const s32 gUnk_0827C96C[];                           // 0x0827C96C
extern const s32 gUnk_0827C97C[];                           // 0x0827C97C
extern const s32 gUnk_0827C98C[];                           // 0x0827C98C
extern const s32 gUnk_0827C99C[];                           // 0x0827C99C

// Animation requests
void Sub_08031054(struct Player *player, s32 anim);
bool32 Sub_08031078(struct Player *player);
void Sub_080310A0(struct Player *player);
void Sub_080310E8(struct Player *player, s32 arg);
s32 Sub_08031100(struct Player *player);
s32 Sub_08031120(struct Player *player);
s32 Sub_0803112C(struct Player *player);
const struct PlayerAnim *Sub_08031138(s32 anim);
u32 Sub_08031148(struct Room *room, u32 mask);

// Standing
u8 Sub_08031168(struct Player *player);
s32 Sub_0803117C(struct Player *player);
s32 Sub_080311C0(struct Player *player);

// Walking
u8 Sub_08031510(struct Player *player);
s32 Sub_08031524(struct Player *player);
s32 Sub_08031568(struct Player *player);
s32 Sub_08031750(struct Player *player);
s32 Sub_08031840(struct Player *player);
s32 Sub_08031890(struct Player *player);

// Falling
u8 Sub_08031968(struct Player *player);
s32 Sub_0803197C(struct Player *player);
s32 Sub_080319A0(struct Player *player);
s32 Sub_080319CC(struct Player *player);
s32 Sub_08031AB0(struct Player *player);
void Sub_08031C68(struct Player *player);

// Jumping
u8 Sub_08031C78(struct Player *player);
void Sub_08031C8C(struct Player *player);
s32 Sub_08031C98(struct Player *player);
s32 Sub_08031CE4(struct Player *player);
s32 Sub_08031D08(struct Player *player);
s32 Sub_08031DAC(struct Player *player);
s32 Sub_08031E8C(struct Player *player);
s32 Sub_08031F98(struct Player *player);
void Sub_080320EC(struct Player *player);
void Sub_080320FC(struct Player *player);

// Horizontal movement
void Sub_0803210C(struct Player *player);
void Sub_08032134(struct Player *player, s32 state, s32 step);
void Sub_0803215C(struct Player *player, s32 dir, s32 maxSpeed);
void Sub_080321EC(struct Player *player, s32 dir, s32 maxSpeed);
void Sub_08032238(struct Player *player, s32 dir);
void Sub_08032248(struct Player *player, s32 dir);
void Sub_080322B0(struct Player *player, s32 dir);

// Jump curves
s32 Sub_08032318(s32 kind, s32 frame);
s32 Sub_08032330(s32 kind, s32 frame);
u8 Sub_0803235C(s32 kind, s32 frame);
s32 Sub_0803238C(s32 kind, s32 frame);
void Sub_080323AC(struct Room *room, s32 speedX, s32 speedY);
void Sub_080323E8(struct Room *room, const struct PlayerVec *speed);
void Sub_08032410(struct Player *player);
u8 Sub_0803243C(s32 kind, s32 frame, s32 facing);
void Sub_08032474(s32 *value);

#endif // GUARD_ENGINE_31054_H
