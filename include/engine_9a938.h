#ifndef GUARD_ENGINE_9A938_H
#define GUARD_ENGINE_9A938_H

#include "engine_7df58.h"
#include "map_layer.h"

// Two player states and their effects: a dash along the ground that leaves
// afterimages, and winding up the drill on the spot.

#define FACING_RIGHT        2

#define ENTITY_ARG(entity)  ((entity)->paletteNum)

// Work area of the dash
struct DashWork
{
    /* 0x00 */ s32 distance;                    // 16.16
    /* 0x04 */ s32 facing;
    /* 0x08 */ u32 stopped;                     // read by the entity that follows the player
    /* 0x0C */ s32 stopTimer;
    /* 0x10 */ s32 canJump;
    /* 0x14 */ s32 imageCount;
    /* 0x18 */ s32 imageDistance;               // until the next afterimage, 16.16
    /* 0x1C */ u32 frames;                      // read by the afterimages, which flicker
};

// Work area of the wind-up
struct WindUpWork
{
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 soundTimer;
    /* 0x08 */ s32 soundIndex;                  // into gUnk_083E9E40
    /* 0x0C */ u8 unk0C[0x10];
    /* 0x1C */ s32 releaseTimer;
};

// Fields of engine_0f07c.h's struct Player used here (same object)
struct Player
{
    /* 0x000 */ u8 unk000[0x48];
    /* 0x048 */ s32 step;
    /* 0x04C */ u8 unk04C[0x28];
    /* 0x074 */ s32 unk074;
    /* 0x078 */ u8 unk078[0x84];
    /* 0x0FC */ union
    {
        struct DashWork dash;
        struct WindUpWork windUp;
    } work;
    /* 0x11C */ u8 unk11C[0x44];
    /* 0x160 */ s32 speedX;                     // 16.16
    /* 0x164 */ s32 speedY;
    /* 0x168 */ u8 unk168[0x144];
    /* 0x2AC */ struct SpriteObj *sprites[3];
};

struct DashVec
{
    /* 0x0 */ s32 x;
    /* 0x4 */ s32 y;
};

// SpriteObj.x to centerY
struct SpritePosition
{
    s16 x;
    s16 y;
    s16 offsetX;
    s16 offsetY;
    s16 centerX;
    s16 centerY;
};

#define SPRITE_POSITION(sprite) (*(struct SpritePosition *)&(sprite)->x)

struct AfterimageFx
{
    /* 0x00 */ s32 isPlaced;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ u32 timer;
    /* 0x0C */ s32 hidden;
    /* 0x10 */ struct SpriteObj *sprite;
    /* 0x14 */ struct SpritePosition position;
    /* 0x20 */ union OamData oam;
};

struct DashStartFx
{
    /* 0x00 */ s32 step;
    /* 0x04 */ s32 delay;
    /* 0x08 */ u8 unk08[0xC];
    /* 0x14 */ s32 hidden;
    /* 0x18 */ struct SpriteObj *sprite;
    /* 0x1C */ struct SpriteAnimState anim;
};

struct DashFx
{
    /* 0x00 */ s32 step;
    /* 0x04 */ struct SpriteObj *sprite;
    /* 0x08 */ struct SpriteAnimState anim;
};

typedef s32 (*DashStepFunc)(struct Player *player);

extern const struct EntitySpriteTemplate gUnk_0838D988;
extern const s32 gUnk_08398034;                             // frame in which the drill is released
extern const s32 gUnk_08398038;                             // reach of the release
extern const DashStepFunc gUnk_083E9CFC[];
extern const struct EntityTemplate gUnk_083E9D10;           // afterimage
extern const struct AnimOffsetCmd gUnk_083E9D38[];
extern const struct EntitySpriteTemplate gUnk_083E9D70;
extern const struct EntityTemplate gUnk_083E9D7C;           // start of the dash
extern const struct AnimOffsetCmd gUnk_083E9DA4[];
extern const struct EntitySpriteTemplate gUnk_083E9DBC;
extern const struct EntityTemplate gUnk_083E9DC8;           // in front of the player
extern const struct AnimOffsetCmd gUnk_083E9DF0[];
extern const struct EntityTemplate gUnk_083E9E18;           // dust
extern const s32 gUnk_083E9E40[6];                          // frames between the wind-up sounds
extern const DashStepFunc gUnk_083E9E58[];
extern const struct DashVec gUnk_083E9E68[2];               // top speed by facing
extern const struct DashVec gUnk_083E9E78[2];               // acceleration by facing
extern const s32 gUnk_083E9E88[];                           // distance between afterimages

// Dash
u8 Sub_0809A938(struct Player *player);
void Sub_0809A94C(struct Player *player);
s32 Sub_0809A97C(struct Player *player);
s32 Sub_0809AA00(struct Player *player);
s32 Sub_0809AA78(struct Player *player);
s32 Sub_0809AAE8(struct Player *player);
s32 Sub_0809AB54(struct Player *player);
bool32 Sub_0809AC14(struct Player *player);
bool32 Sub_0809ACA8(struct Player *player);
bool32 Sub_0809ACF8(struct Player *player);
bool32 Sub_0809AD40(struct Player *player);
bool32 Sub_0809AD7C(struct Player *player);
void Sub_0809ADB4(struct Player *player);
void Sub_0809AE34(struct Player *player, s32 state);

// Effects
bool32 Sub_0809AE64(struct Entity *entity, struct AfterimageFx *fx);
void Sub_0809AE80(struct Entity *entity, struct AfterimageFx *fx);
void Sub_0809AE8C(struct Entity *entity, struct AfterimageFx *fx);
void Sub_0809AEA4(struct Entity *entity, struct AfterimageFx *fx);
void Sub_0809AED0(struct Entity *entity, struct AfterimageFx *fx);
bool32 Sub_0809AF48(struct Entity *entity, struct AfterimageFx *fx);
void Sub_0809AF74(struct Entity *entity, struct AfterimageFx *fx);
bool32 Sub_0809AFA8(struct Entity *entity, struct DashStartFx *fx);
void Sub_0809AFE4(struct Entity *entity, struct DashStartFx *fx);
void Sub_0809AFF0(struct Entity *entity, struct DashStartFx *fx);
void Sub_0809B010(struct Entity *entity, struct DashStartFx *fx);
void Sub_0809B070(struct Entity *entity, struct DashStartFx *fx);
void Sub_0809B0E4(struct Player *player, s32 facing);
bool32 Sub_0809B134(struct Entity *entity, struct DashFx *fx);
void Sub_0809B170(struct Entity *entity, struct DashFx *fx);
void Sub_0809B17C(struct Entity *entity, struct DashFx *fx);
void Sub_0809B194(struct Entity *entity, struct DashFx *fx);
void Sub_0809B1F0(struct Entity *entity, struct DashFx *fx);
void Sub_0809B288(struct Player *player, s32 facing);
bool32 Sub_0809B2AC(struct Entity *entity, struct DashFx *fx);
void Sub_0809B2E8(struct Entity *entity, struct DashFx *fx);
void Sub_0809B2F4(struct Entity *entity, struct DashFx *fx);
void Sub_0809B30C(struct Entity *entity, struct DashFx *fx);
void Sub_0809B368(struct Entity *entity, struct DashFx *fx);
void Sub_0809B3BC(struct Player *player, s32 facing);

// Wind-up
u8 Sub_0809B3EC(struct Player *player);
void Sub_0809B400(struct Player *player);
s32 Sub_0809B40C(struct Player *player);
s32 Sub_0809B43C(struct Player *player);
s32 Sub_0809B4D8(struct Player *player);
s32 Sub_0809B578(struct Player *player);
s32 Sub_0809B5B8(struct Player *player, s32 needsButton, s32 canJump);
bool32 Sub_0809B648(struct Player *player);
s32 Sub_0809B660(struct GameState *gs, s32 distance);

#endif // GUARD_ENGINE_9A938_H
