#ifndef GUARD_PLAYER_MOVE_H
#define GUARD_PLAYER_MOVE_H

#include "global.h"
#include "math_rng.h"
#include "sprite_core.h"
#include "map_layer.h"

// The player's state machine, hitboxes and movement against blocks, solid
// enemies and the camera.

#define PLAYER_SPRITE_COUNT    3

// Player.moveFlags
#define MOVE_FLAG_GHOST        0x01     // plain block collision, no slopes
#define MOVE_FLAG_KEEP_RIDE    0x04
#define MOVE_FLAG_NO_PUSH      0x08
#define MOVE_FLAG_NO_ENEMIES   0x10

// Results of the movement functions: axis that was stopped
#define MOVE_HIT_X             1
#define MOVE_HIT_Y             2

#define PLAYER_DIR_NONE        (-1)

// PlayerState.flags
#define PLAYER_STATE_FLAG_0    0x1
#define PLAYER_STATE_FLAG_1    0x2
#define PLAYER_STATE_FLAG_2    0x4

// 16.16 fixed point
union Fixed
{
    s32 raw;
    struct
    {
        u16 frac;
        s16 pixel;
    } h;
};

struct FixedVec
{
    /* 0x0 */ union Fixed x;
    /* 0x4 */ union Fixed y;
};

struct ProbeLine
{
    /* 0x0 */ s16 x0;
    /* 0x2 */ s16 y0;
    /* 0x4 */ s16 x1;
    /* 0x6 */ s16 y1;
};

// Links the player to the solid enemy it stands on
struct PlatformRider;

// Position, body and flags of engine_22050.h's struct Enemy (same object).
struct Enemy
{
    /* 0x00 */ u8 unk00[0xC];
    /* 0x0C */ struct Room *room;       // NULL when the slot is free
    /* 0x10 */ u8 unk10[0xA];
    /* 0x1A */ u16 flags;
    /* 0x1C */ u8 unk1C[0x20];
    /* 0x3C */ struct MapRect body;
    /* 0x44 */ u8 unk44[0xB8];
};

#define ENEMY_FLAG_SOLID       0x8

// Room fields of game_state.h's struct GameState (same object).
struct Room
{
    /* 0x00 */ u8 unk00[0x44];
    /* 0x44 */ struct Player *player;
    /* 0x48 */ u8 unk48[0xAB];
    /* 0xF3 */ u8 unkF3;
};

struct PlayerSpriteOffset
{
    /* 0x0 */ struct MapOffset base;
    /* 0x4 */ struct MapOffset unk4;
    /* 0x8 */ struct MapOffset center;
    /* 0xC */ struct MapOffset unkC;
};

// Movement fields of engine_0f07c.h's struct Player (same object).
struct Player
{
    /* 0x000 */ u8 unk000[0x30];
    /* 0x030 */ struct Room *room;
    /* 0x034 */ u8 unk034[8];
    /* 0x03C */ u32 flags;                  // cleared from here on by Sub_0802E3AC
    /* 0x040 */ s32 state;                  // index into gPlayerStates
    /* 0x044 */ s32 prevState;
    /* 0x048 */ s32 step;
    /* 0x04C */ s32 facing;
    /* 0x050 */ u8 unk050[0x24];
    /* 0x074 */ u32 unk074;
    /* 0x078 */ u32 moveFlags;
    /* 0x07C */ u8 unk07C[0x80];
    /* 0x0FC */ u8 unk0FC[0x20];
    /* 0x11C */ u8 unk11C[0x24];
    /* 0x140 */ struct MapOffset pos;
    /* 0x144 */ struct MapOffset prevPos;
    /* 0x148 */ struct MapOffset unk148;
    /* 0x14C */ u8 unk14C[4];
    /* 0x150 */ u32 unk150;
    /* 0x154 */ u8 unk154[4];
    /* 0x158 */ struct FixedVec fixedPos;
    /* 0x160 */ struct FixedVec speed;
    /* 0x168 */ struct FixedVec extraSpeed;
    /* 0x170 */ struct FixedVec push;
    /* 0x178 */ struct FixedVec delta;      // movement of this frame, after collision
    /* 0x180 */ struct FixedVec wantedDelta; // and before
    /* 0x188 */ u8 unk188[0x38];
    /* 0x1C0 */ struct FixedVec unk1C0;
    /* 0x1C8 */ u8 rider[0x98];             // struct PlatformRider
    /* 0x260 */ struct PlayerSpriteOffset spriteOffsets[PLAYER_SPRITE_COUNT];
    /* 0x290 */ u8 unk290[0x1C];
    /* 0x2AC */ struct SpriteObj *sprites[PLAYER_SPRITE_COUNT];
};

typedef u8 (*PlayerStateFunc)(struct Player *player);
typedef void (*PlayerExitFunc)(struct Player *player, s32 *nextState);

struct PlayerState
{
    /* 0x0 */ PlayerStateFunc update;
    /* 0x4 */ PlayerExitFunc exit;
    /* 0x8 */ u32 flags;
};

// Argument of Sub_0806D550
struct Unk0806D550
{
    /* 0x0 */ s32 unk0;
    /* 0x4 */ s32 unk4;
    /* 0x8 */ s32 unk8;
};

extern const struct MapRect *const gPlayerSolidRects[];     // 0x0824CC80 (by facing)
extern const struct PlayerState gPlayerStates[];            // 0x0824CCA4
extern const u32 gUnk_0824CEB4[];                           // 0x0824CEB4
extern const s32 gUnk_0824CED8[];                           // 0x0824CED8
extern const s32 gUnk_0824CEF8[];                           // 0x0824CEF8
extern const struct MapRect *const gPlayerBodyRects[];      // 0x0824CF38 (by facing)
extern const struct MapRect gUnk_0824CF5C[];                // 0x0824CF5C
extern const struct ProbeLine gUnk_0824CF8C[];              // 0x0824CF8C
extern const struct MapRect gUnk_0824CFEC[];                // 0x0824CFEC
extern const struct MapRect gUnk_0824D01C[];                // 0x0824D01C
extern const struct MapRect gUnk_0824D04C[];                // 0x0824D04C
extern const struct MapRect gUnk_0824D074[];                // 0x0824D074
extern const struct MapRect gUnk_0824D0A4[];                // 0x0824D0A4
extern const struct MapRect gUnk_0824D0D4;                  // 0x0824D0D4
extern const struct MapRect gUnk_0824D0DC[];                // 0x0824D0DC
extern const struct MapRect gUnk_0824D10C[];                // 0x0824D10C

void Sub_0802E3AC(struct Player *player, s16 x, s16 y, s8 facing);
void Sub_0802E478(struct Player *player);
void Sub_0802E494(struct Player *player);
void Sub_0802E498(struct Player *player);
bool32 Sub_0802E4B8(struct Player *player, const PlayerStateFunc *steps);
void Sub_0802E4E4(struct Player *player, const struct MapOffset *pos, struct MapRect *out, s32 facing, s32 index);
void Sub_0802E520(struct Player *player, const struct MapOffset *pos, struct MapRect *out);
void Sub_0802E55C(struct Player *player, struct MapRect *out);
void Sub_0802E57C(struct Room *room, struct MapRect *out);
void Sub_0802E590(struct Room *room, struct MapRect *out, s32 index);
void Sub_0802E5D0(const struct MapOffset *pos, const struct MapRect *rect, struct MapRect *out);
void Sub_0802E5F4(s32 index, const struct MapOffset *pos, struct MapRect *out);
void Sub_0802E610(struct Player *player, s32 index, struct MapRect *out);
void Sub_0802E630(s32 index, const struct MapOffset *pos, struct ProbeLine *out);
void Sub_0802E664(struct Player *player, struct ProbeLine *out);
void Sub_0802E688(s32 index, const struct MapOffset *pos, struct MapRect *out);
void Sub_0802E6A4(s32 index, const struct MapOffset *pos, struct MapRect *out);
void Sub_0802E6C0(struct Player *player, s32 index, u32 kind, struct MapRect *out);
void Sub_0802E738(s32 index, const struct MapOffset *pos, struct MapRect *out);
void Sub_0802E754(struct Player *player, struct MapRect *out);
void Sub_0802E77C(struct Player *player, struct MapRect *out);
void Sub_0802E7A4(struct Player *player, s32 index, struct MapRect *out);
void Sub_0802E7C4(struct Room *room, struct MapOffset *out);
void Sub_0802E8D0(const struct MapOffset *pos, struct MapRect *out);
void Sub_0802E8E4(struct Player *player, struct MapRect *out);
void Sub_0802E900(s32 index, const struct MapOffset *pos, struct MapRect *out);
void Sub_0802E91C(s32 index, const struct MapOffset *pos, struct MapRect *out);
u32 Sub_0802E938(struct Player *player, struct FixedVec *delta, const struct FixedVec *pos, const struct MapRect *body);
u32 Sub_0802E9C8(struct Player *player, struct FixedVec *delta, const struct FixedVec *pos, const struct MapRect *body);
u32 Sub_0802EA58(struct Player *player, struct FixedVec *delta, const struct FixedVec *pos, const struct MapRect *body);
u32 Sub_0802EB14(struct Player *player, struct FixedVec *delta, const struct FixedVec *pos, const struct MapRect *body);
bool32 Sub_0802EBAC(struct Player *player, const struct MapRect *body, const struct MapOffset *pos, const struct MapOffset *prevPos, struct FixedVec *delta);
bool32 Sub_0802EC24(struct Player *player, const struct MapRect *body, const struct MapOffset *pos, const struct MapOffset *prevPos, struct FixedVec *out);
bool32 Sub_0802EC54(struct Player *player, struct FixedVec *out);
bool32 Sub_0802ECC0(struct Player *player, const struct MapRect *body, s32 *kind);
bool32 Sub_0802ED74(struct Player *player, const struct MapRect *body, struct FixedVec *delta);
u32 Sub_0802EDAC(struct Player *player, struct FixedVec *delta, const struct MapRect *body);
u32 Sub_0802F0B0(struct Player *player, struct FixedVec *delta, const struct MapRect *body);
bool32 Sub_0802F114(struct Player *player, const struct MapRect *ignored, const struct MapRect *rect);
bool32 Sub_0802F178(struct Player *player, const struct MapRect *rect);
bool32 Sub_0802F1C0(struct Player *player, const struct MapRect *ignored, const struct MapRect *rect, struct MapRect *out);
bool32 Sub_0802F234(struct Player *player, const struct MapRect *rect);
u32 Sub_0802F274(struct Player *player, struct FixedVec *delta, const struct MapRect *body);
bool32 Sub_0802F398(struct Player *player);
bool32 Sub_0802F478(struct Room *room);
bool32 Sub_0802F488(struct Player *player);
bool32 Sub_0802F4E8(struct Player *player, const struct MapRect *rect);
bool32 Sub_0802F5D0(struct Player *player, const struct MapRect *rect);
u32 Sub_0802F6B0(struct Player *player, const struct MapRect *rect);
bool32 Sub_0802F7BC(struct Room *room);
u32 Sub_0802F804(struct Player *player);
void Sub_0802F830(struct Player *player, const struct FixedVec *pos, struct MapRect *out, s32 facing, s32 index);
void Sub_0802F86C(struct Player *player, const struct FixedVec *pos, struct MapRect *out);
void Sub_0802F8A8(struct Player *player, const struct FixedVec *pos, struct MapRect *out);
void Sub_0802F8C4(struct Player *player, struct MapRect *out);
void Sub_0802F8E4(struct Room *room, struct MapRect *out);
void Sub_0802F8F8(struct Room *room, struct MapRect *out, s32 index);
u32 Sub_0802F938(struct Player *player, struct FixedVec *delta);
u32 Sub_0802F9E4(struct Player *player, struct FixedVec *delta, const struct FixedVec *pos);
void Sub_0802FA58(const struct FixedVec *delta, const struct FixedVec *pos, struct FixedVec *out);
u32 Sub_0802FAB4(struct Player *player);
u32 Sub_0802FB14(struct Player *player, const struct FixedVec *delta);
u32 Sub_0802FB6C(struct Room *room, s32 x, s32 y);
void Sub_0802FBA0(struct Player *player, const struct FixedVec *speed);
void Sub_0802FBB4(struct Room *room, const struct FixedVec *speed);
void Sub_0802FBC8(struct Room *room, struct FixedVec *out);
s32 Sub_0802FBE4(const struct FixedVec *vec);
u32 Sub_0802FC10(struct PlatformRider *rider, struct FixedVec *delta);
bool32 Sub_0802FC5C(struct PlatformRider *rider);
void Sub_0802FC7C(struct PlatformRider *rider, struct MapRect *body, struct MapOffset *pos, struct MapOffset *prevPos);
void Sub_0802FCBC(struct PlatformRider *rider, struct Enemy *enemy, u32 kind);
void Sub_0802FCEC(struct Player *player);
void Sub_0802FD34(struct Room *room);
const struct PlayerState *Sub_0802FD44(struct Player *player);
const struct PlayerState *Sub_0802FD58(s32 state);
void Sub_0802FD6C(struct Player *player);
void Sub_0802FD7C(struct Player *player);
void *Sub_0802FD90(struct Player *player);
bool32 Sub_0802FD98(struct Player *player);
void Sub_0802FDB4(struct Player *player);
void Sub_0802FE08(struct Player *player);
void Sub_0802FE5C(struct Player *player);
s32 Sub_0802FE7C(struct Player *player);
s32 Sub_0802FE9C(struct Player *player);
s32 Sub_0802FEB0(struct Player *player);
s32 Sub_0802FED0(struct Player *player);
void Sub_0802FEE4(struct Player *player, s32 speed, s32 direction);
bool32 Sub_0802FF0C(struct Player *player);
void Sub_0802FF2C(struct Player *player, s32 state, s32 step);
void Sub_0802FF64(struct Room *room, s32 state);
s32 Sub_0802FF7C(struct Player *player);
s32 Sub_0802FFA0(struct Player *player);
s32 Sub_0802FFC4(struct Player *player);
s32 Sub_0802FFF4(struct Room *room);
s32 Sub_08030004(struct Player *player);
s32 Sub_08030028(struct Player *player);
s32 Sub_0803004C(struct Player *player);
s32 Sub_0803007C(struct Room *room);
s32 Sub_0803008C(struct Player *player);
s32 Sub_080300B0(struct Player *player);
s32 Sub_080300D4(struct Player *player);
s32 Sub_08030104(struct Room *room);
void Sub_08030114(struct Player *player, const struct MapOffset *pos);
void Sub_08030154(struct Player *player);
void Sub_0803016C(struct Player *player);
void Sub_08030190(struct Room *room, s16 x, s16 y);
void Sub_080301B8(struct Player *player, const struct FixedVec *pos);
void Sub_080301F4(struct Player *player);
void Sub_08030220(struct Player *player);
void Sub_08030274(struct Player *player, const struct FixedVec *delta);
void Sub_080302C0(struct Player *player, const struct MapOffset *delta);
void Sub_0803031C(struct Player *player);
void Sub_08030370(struct Player *player);
bool32 Sub_08030388(struct Player *player);
bool32 Sub_080303A4(struct Player *player);
u32 Sub_080303CC(struct Player *player, u32 mask);
u32 Sub_080303E0(struct Room *room, u32 mask);
bool32 Sub_080303F4(struct Player *player);
u32 Sub_08030410(s32 index);
void Sub_08030420(struct Room *room, s32 x, s32 y);
void Sub_0803044C(struct Room *room, s32 x, s32 y);
void Sub_0803047C(struct Room *room, s32 x, s32 y);
void Sub_0803049C(struct Room *room, s32 x, s32 y);
s32 Sub_080304C8(struct Room *room);
bool32 Sub_080304D8(struct Player *player);
s32 Sub_08030500(struct Player *player);
bool32 Sub_08030504(struct Player *player);
bool32 Sub_0803052C(struct Player *player);
s32 Sub_0803056C(struct Player *player);
s32 Sub_08030570(s32 x, s32 y);
s32 Sub_08030594(s32 x, s32 y);
struct PlatformRider *Sub_080305B8(struct Player *player);
struct PlatformRider *Sub_080305C0(struct Room *room);
s32 Sub_080305D0(struct Room *room);
struct MapOffset *Sub_080305F0(struct Player *player);
void Sub_080305F8(struct Player *player, s32 x);
void Sub_08030604(struct Player *player, s32 y);
void Sub_08030610(struct Player *player, s32 x, s32 y);
void Sub_0803062C(struct Room *room, s32 arg1, s32 arg2, s32 arg3);
bool32 Sub_08030650(struct Room *room);
void Sub_08030668(struct Room *room, struct FixedVec *out);

#endif // GUARD_PLAYER_MOVE_H
