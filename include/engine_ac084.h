#ifndef GUARD_ENGINE_AC084_H
#define GUARD_ENGINE_AC084_H

#include "engine_abc2c.h"
#include "engine_7df58.h"
#include "engine_66104.h"

// Scenes around the character of engine_abc2c.c. Each one is a task that runs
// a table of steps, and is freed when a step returns SCENE_END.

enum
{
    SCENE_WAIT,             // continue on the next frame
    SCENE_CONTINUE,         // run the new step on the same frame
    SCENE_END
};

// The camera moves up to the character, who lights up for a moment
struct LookUpScene
{
    /* 0x00 */ s32 step;
    /* 0x04 */ s32 timer;
    /* 0x08 */ struct MapOffset pos;
    /* 0x0C */ struct MapOffset camera;
    /* 0x10 */ struct MapOffset moved;          // by the camera
    /* 0x14 */ struct GameState *gs;
    /* 0x18 */ struct Enemy *npc;
}; // size 0x1C

// The character takes the item out of a glowing capsule and leaves with it
struct CapsuleScene
{
    /* 0x00 */ s32 step;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 facing;                      // of the player
    /* 0x0C */ s32 blinkTime;
    /* 0x10 */ s32 blinkTimer;
    /* 0x14 */ u32 unk14;
    /* 0x18 */ u32 darkness;
    /* 0x1C */ struct MapOffset pos;
    /* 0x20 */ struct MapOffset target;
    /* 0x24 */ struct MapOffset move;
    /* 0x28 */ struct GameState *gs;
    /* 0x2C */ struct Enemy *npc;
    /* 0x30 */ struct Enemy *capsule;
    /* 0x34 */ struct Entity *light;
}; // size 0x38

// Entity data of the blinking light
struct CapsuleLight
{
    /* 0x00 */ s32 timer;
    /* 0x04 */ s32 blinkTime;                   // 0: always shown
    /* 0x08 */ s32 hidden;
    /* 0x0C */ struct SpriteObj *sprite;
    /* 0x10 */ struct SpriteAnimState savedAnim;
}; // size 0x18

// The player stops and looks around
struct LookAroundScene
{
    /* 0x00 */ s32 step;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 anim;
    /* 0x0C */ u32 unk0C;
    /* 0x10 */ struct GameState *gs;
}; // size 0x14

// The character alone in the dark, before the boss
struct DarkRoomScene
{
    /* 0x00 */ s32 step;
    /* 0x04 */ s32 timer;                       // -1: skipped
    /* 0x08 */ s32 npcOffset;
    /* 0x0C */ s32 canSkip;
    /* 0x10 */ s32 isStarted;
    /* 0x14 */ s32 isSkipped;
    /* 0x18 */ u32 darkness;
    /* 0x1C */ struct Enemy *npc;
    /* 0x20 */ struct GameState *gs;
}; // size 0x24

typedef s32 (*LookUpStep)(struct LookUpScene *scene);
typedef s32 (*CapsuleStep)(struct CapsuleScene *scene);
typedef s32 (*LookAroundStep)(struct LookAroundScene *scene);
typedef s32 (*DarkRoomStep)(struct DarkRoomScene *scene);

extern const LookUpStep gUnk_08414040[];
extern const CapsuleStep gUnk_08414074[];
extern const struct AnimCmd gUnk_084140F4[];                // capsule light
extern const struct EntitySpriteTemplate gUnk_08414108;     // capsule light
extern const struct EntityTemplate gUnk_08414114;           // capsule light
extern const LookAroundStep gUnk_0841413C[];
extern const DarkRoomStep gUnk_08414154[];

void Sub_080AC084(struct GameState *gs, u32 arg1, const struct MapOffset *pos);
void Sub_080AC0DC(struct Task *task, void *data);
s32 Sub_080AC110(struct LookUpScene *scene);
s32 Sub_080AC144(struct LookUpScene *scene);
s32 Sub_080AC160(struct LookUpScene *scene);
s32 Sub_080AC17C(struct LookUpScene *scene);
s32 Sub_080AC1D0(struct LookUpScene *scene);
s32 Sub_080AC1EC(struct LookUpScene *scene);
s32 Sub_080AC22C(struct LookUpScene *scene);
s32 Sub_080AC250(struct LookUpScene *scene);
s32 Sub_080AC274(struct LookUpScene *scene);
s32 Sub_080AC290(struct LookUpScene *scene);
s32 Sub_080AC2D0(struct LookUpScene *scene);
s32 Sub_080AC2EC(struct LookUpScene *scene);
s32 Sub_080AC33C(struct LookUpScene *scene);
void Sub_080AC378(struct GameState *gs, u32 arg1, const struct MapOffset *pos);
void Sub_080AC3E8(struct Task *task, void *data);
s32 Sub_080AC41C(struct CapsuleScene *scene);
s32 Sub_080AC458(struct CapsuleScene *scene);
s32 Sub_080AC514(struct CapsuleScene *scene);
s32 Sub_080AC538(struct CapsuleScene *scene);
s32 Sub_080AC570(struct CapsuleScene *scene);
s32 Sub_080AC58C(struct CapsuleScene *scene);
s32 Sub_080AC5D0(struct CapsuleScene *scene);
s32 Sub_080AC60C(struct CapsuleScene *scene);
s32 Sub_080AC668(struct CapsuleScene *scene);
s32 Sub_080AC69C(struct CapsuleScene *scene);
s32 Sub_080AC6CC(struct CapsuleScene *scene);
s32 Sub_080AC710(struct CapsuleScene *scene);
s32 Sub_080AC790(struct CapsuleScene *scene);
s32 Sub_080AC7B4(struct CapsuleScene *scene);
s32 Sub_080AC84C(struct CapsuleScene *scene);
s32 Sub_080AC874(struct CapsuleScene *scene);
s32 Sub_080AC8AC(struct CapsuleScene *scene);
s32 Sub_080AC8C8(struct CapsuleScene *scene);
s32 Sub_080AC8E0(struct CapsuleScene *scene);
s32 Sub_080AC908(struct CapsuleScene *scene);
s32 Sub_080AC92C(struct CapsuleScene *scene);
s32 Sub_080AC988(struct CapsuleScene *scene);
s32 Sub_080AC9B8(struct CapsuleScene *scene);
s32 Sub_080AC9D0(struct CapsuleScene *scene);
bool32 Sub_080ACA2C(struct Entity *entity, void *data);
void Sub_080ACA94(struct Entity *entity, void *data);
void Sub_080ACAA8(struct Entity *entity, void *data);
void Sub_080ACACC(struct Entity *entity, void *data);
void Sub_080ACB38(struct Entity *entity, void *data);
void Sub_080ACB78(struct Entity *entity, s32 blinkTime);
bool32 Sub_080ACB8C(struct CapsuleScene *scene);
void Sub_080ACBD0(struct GameState *gs);
void Sub_080ACC10(struct Task *task, void *data);
s32 Sub_080ACC44(struct LookAroundScene *scene);
s32 Sub_080ACC94(struct LookAroundScene *scene);
s32 Sub_080ACCBC(struct LookAroundScene *scene);
s32 Sub_080ACCE4(struct LookAroundScene *scene);
s32 Sub_080ACD08(struct LookAroundScene *scene);
s32 Sub_080ACD30(struct LookAroundScene *scene);
void Sub_080ACD70(struct GameState *gs);
void Sub_080ACE40(struct Task *task, void *data);
s32 Sub_080ACEC8(struct DarkRoomScene *scene);
s32 Sub_080ACF2C(struct DarkRoomScene *scene);
s32 Sub_080ACF5C(struct DarkRoomScene *scene);
s32 Sub_080ACF94(struct DarkRoomScene *scene);
s32 Sub_080ACFC0(struct DarkRoomScene *scene);
s32 Sub_080ACFEC(struct DarkRoomScene *scene);
s32 Sub_080AD014(struct DarkRoomScene *scene);
s32 Sub_080AD038(struct DarkRoomScene *scene);
s32 Sub_080AD05C(struct DarkRoomScene *scene);
s32 Sub_080AD0AC(struct DarkRoomScene *scene);
s32 Sub_080AD0D0(struct DarkRoomScene *scene);
s32 Sub_080AD0FC(struct DarkRoomScene *scene);
s32 Sub_080AD120(struct DarkRoomScene *scene);
s32 Sub_080AD148(struct DarkRoomScene *scene);
s32 Sub_080AD17C(struct DarkRoomScene *scene);
s32 Sub_080AD198(struct DarkRoomScene *scene);
s32 Sub_080AD204(struct DarkRoomScene *scene);

#endif // GUARD_ENGINE_AC084_H
