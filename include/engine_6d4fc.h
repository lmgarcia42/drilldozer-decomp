#ifndef GUARD_ENGINE_6D4FC_H
#define GUARD_ENGINE_6D4FC_H

#include "engine_6c144.h"
#include "charge_fx.h"

// Actions the game makes the player do: showing an item, being pushed along
// the floor, riding a small vehicle made of three sprites. Each one is a start
// function plus a list of step functions. Also the bar lifted by the winch.

#define PLAYER_SPRITE_COUNT     3

// PlayerAction.status
#define PLAYER_ACTION_IDLE      0
#define PLAYER_ACTION_RUNNING   1
#define PLAYER_ACTION_DONE      2

// Returned by the step functions
#define ACTION_STEP_WAIT        0
#define ACTION_STEP_AGAIN       1       // run the next step in the same frame
#define ACTION_STEP_DONE        2

// 16.16 position or speed (same as player_move.h's struct FixedVec)
struct FixedVec
{
    /* 0x0 */ union EnemyCoord x;
    /* 0x4 */ union EnemyCoord y;
};

struct ActionShowArgs
{
    /* 0x0 */ s32 type;
    /* 0x4 */ s32 x;
    /* 0x8 */ s32 y;
};

struct ActionSlideArgs
{
    /* 0x0 */ s32 direction;                    // 2: left
    /* 0x4 */ s32 distance;
    /* 0x8 */ s32 speed;
    /* 0xC */ s32 anim;
};

// The item held up by the player
struct ActionShow
{
    /* 0x00 */ s32 type;
    /* 0x04 */ s32 side;
    /* 0x08 */ s32 held;
    /* 0x0C */ s32 timer;
    /* 0x10 */ struct FixedVec offset;
    /* 0x18 */ struct FixedVec speed;
    /* 0x20 */ struct SpriteObj *sprite;
};

struct ActionSlide
{
    /* 0x00 */ s32 direction;
    /* 0x04 */ s32 distance;
    /* 0x08 */ s32 maxDistance;
    /* 0x0C */ s32 speed;
    /* 0x10 */ s32 anim;
    /* 0x14 */ struct FixedVec delta;
    /* 0x1C */ s32 accel;
    /* 0x20 */ s32 maxSpeed;
};

#define VEHICLE_PART_COUNT      3

struct Vehicle
{
    /* 0x0 */ s32 state;
    /* 0x4 */ struct Entity *parts[VEHICLE_PART_COUNT];
};

// Entity data of one part of the vehicle
struct VehiclePart
{
    /* 0x00 */ s32 state;
    /* 0x04 */ struct SpriteObj *sprite;
    /* 0x08 */ struct SpriteAnimState savedAnim;
    /* 0x10 */ const struct AnimOffsetCmd *anim;
};

struct PlayerAction
{
    /* 0x00 */ s32 id;
    /* 0x04 */ s32 step;
    /* 0x08 */ s32 status;
    /* 0x0C */ s32 unk0C;
    /* 0x10 */ void *work;
    /* 0x14 */ struct Vehicle *vehicle;
    /* 0x18 */ union
    {
        struct ActionShowArgs show;
        struct ActionSlideArgs slide;
        s32 palette;
    } args;
};

// Fields of engine_0f07c.h's struct Player (same object) used by the actions
struct Player
{
    /* 0x000 */ u8 unk000[0x2AC];
    /* 0x2AC */ struct SpriteObj *sprites[PLAYER_SPRITE_COUNT];
    /* 0x2B8 */ u8 unk2B8[0xBC];
    /* 0x374 */ struct PlayerAction action;
};

typedef s32 (*PlayerActionStep)(struct Player *player);

struct PlayerActionDef
{
    /* 0x0 */ void (*start)(struct Player *player, const void *args);
    /* 0x4 */ const PlayerActionStep *steps;
};

#define LIFT_BAR_PART_COUNT     4

// Work area of the bar lifted by the winch (type 147)
struct LiftBar
{
    /* 0x00 */ struct SpriteObj *sprites[LIFT_BAR_PART_COUNT];
    /* 0x10 */ struct Enemy *winch;
    /* 0x14 */ u8 unk14[2];
    /* 0x16 */ s16 y;
    /* 0x18 */ struct SpriteAnimState savedAnims[LIFT_BAR_PART_COUNT];
};

extern const struct MapOffset gUnk_0833DD98[];              // held item, by animation frame
extern const s32 gUnk_0833DDD0[];                           // acceleration
extern const s32 gUnk_0833DDDC[];                           // maximum speed
extern const struct MapOffset gUnk_0833DE00[];              // player on the vehicle, by animation frame
extern const struct PlayerActionDef gUnk_0833DE70[];
extern const struct EntitySpriteTemplate *const gUnk_0833DF00[];
extern const struct EntityTemplate gUnk_0833DF0C;
extern const struct AnimCmd *const gUnk_0833E774[LIFT_BAR_PART_COUNT];
extern const struct AnimOffsetCmd gUnk_0827C468[];
extern const struct AnimOffsetCmd gUnk_0827C478[];
extern const struct AnimOffsetCmd gUnk_0827C488[];
extern const struct AnimOffsetCmd gUnk_0827C4F8[];
extern const struct AnimOffsetCmd gUnk_0827C5E8[];
extern const struct AnimOffsetCmd gUnk_0827C640[];
extern const struct AnimOffsetCmd gUnk_0827C650[];
extern const struct AnimOffsetCmd gUnk_0827C6A8[];
extern const struct AnimOffsetCmd gUnk_0827C6B8[];
extern const struct AnimOffsetCmd gUnk_0827C6F8[];

// Running the actions
void Sub_0806D4FC(struct Player *player);
void Sub_0806D510(struct Player *player);
bool32 Sub_0806D550(struct Player *player, s32 id, const void *args);
bool32 Sub_0806D59C(struct GameState *gs, s32 id, const void *args);
bool32 Sub_0806D5B4(struct Player *player);
bool32 Sub_0806D5CC(struct Player *player);
bool32 Sub_0806D5F8(struct GameState *gs);
void Sub_0806D608(struct Player *player);
bool32 Sub_0806D620(struct Player *player);

// The actions
s32 Sub_0806D670(struct Player *player);
void Sub_0806D674(struct Player *player, const struct ActionShowArgs *args);
s32 Sub_0806D688(struct Player *player);
s32 Sub_0806D70C(struct Player *player);
s32 Sub_0806D7A4(struct Player *player);
s32 Sub_0806D7F0(struct Player *player);
s32 Sub_0806D848(struct Player *player);
void Sub_0806D878(struct Player *player);
void Sub_0806D898(struct Player *player, const void *args);
void Sub_0806D8DC(struct GameState *gs);
void Sub_0806D90C(struct Player *player, const struct Vec2i *pos);
void Sub_0806D980(struct Player *player);
void Sub_0806D9B4(struct Player *player);
void Sub_0806D9CC(struct Player *player, const struct ActionSlideArgs *args);
s32 Sub_0806D9E4(struct Player *player);
s32 Sub_0806DA4C(struct Player *player);
s32 Sub_0806DAF4(struct Player *player);
s32 Sub_0806DB14(struct Player *player);
s32 Sub_0806DB3C(struct Player *player);
s32 Sub_0806DB5C(struct Player *player);
s32 Sub_0806DB98(struct Player *player);
s32 Sub_0806DBC8(struct Player *player);
s32 Sub_0806DC58(struct Player *player);
s32 Sub_0806DD0C(struct Player *player);
s32 Sub_0806DDC4(struct Player *player);
void Sub_0806DDDC(struct Player *player, const s32 *palette);
s32 Sub_0806DDFC(struct Player *player);
s32 Sub_0806DE1C(struct Player *player);
void Sub_0806DE3C(struct Player *player);

// Helpers
void Sub_0806DE50(struct SpriteObj *sprite, const struct SpriteFrameTiles *tiles, u16 tileCount);
void Sub_0806DE68(struct SpriteObj *sprite);
void *Sub_0806DE80(struct Player *player, u32 size);
void Sub_0806DE98(struct Player *player);
void *Sub_0806DEAC(struct Player *player);
void Sub_0806DEB8(struct Player *player);

// Parts of the vehicle
bool32 Sub_0806DEC4(struct Entity *entity, void *data);
void Sub_0806DF0C(struct Entity *entity, void *data);
void Sub_0806DF18(struct Entity *entity, void *data);
void Sub_0806DF30(struct Entity *entity, void *data);
void Sub_0806DF7C(struct Entity *entity, void *data);
struct SpriteObj *Sub_0806E11C(struct Entity *entity);
struct SpriteObj *Sub_0806E128(const struct EntitySpriteTemplate *tpl, s32 x, s32 y, s32 priority);

// Bar lifted by the winch
void Sub_0806E178(struct Enemy *enemy, struct LiftBar *bar);
void Sub_0806E18C(struct Enemy *enemy, struct LiftBar *bar);
void Sub_0806E1C0(struct Enemy *enemy);
void Sub_0806E234(struct Enemy *enemy);
void Sub_0806E270(struct Enemy *enemy);
void Sub_0806E28C(struct Enemy *enemy);
void Sub_0806E2B4(struct Enemy *enemy);
u32 Sub_0806E338(struct Enemy *enemy, struct DrillHit *hit);

#endif // GUARD_ENGINE_6D4FC_H
