#ifndef GUARD_ENGINE_38678_H
#define GUARD_ENGINE_38678_H

#include "global.h"
#include "engine_1a004.h"
#include "sprite_core.h"

// Shutter enemy, animated background tiles and the scripts that walk the
// player in and out of a room.

#define ENEMY_WORK(enemy, name) ((struct name *)((enemy)->unk72 + 10))

// ---------------------------------------------------------------- Shutter

#define SHUTTER_BLOCK_SIZE  32

struct ShutterWork
{
    /* 0x00 */ struct SpriteObj *sprites[5];
    /* 0x14 */ struct MapOffset top;
    /* 0x18 */ s16 height;
    /* 0x1A */ s16 moved;
    /* 0x1C */ u8 last;
    /* 0x1D */ u8 state;
    /* 0x1E */ u8 count:4;
               u8 lastIndex:4;
    /* 0x1F */ u8 length;                       // in blocks
    /* 0x20 */ u8 closed:1;
               u8 kind:6;
               u8 useFlag:1;                    // follows a game flag, not the room
    /* 0x22 */ u16 savedY;
};

// ---------------------------------------------------------------- Animated tiles

#define BG_ANIM_COUNT  16

struct BgAnimDef
{
    /* 0x0 */ const u8 *tiles;                  // NULL ends the list
    /* 0x4 */ u32 width:4;
              u32 height:4;
              u32 frameCount:4;
              u32 duration:5;
              u32 tileNum:10;
              u32 group:5;                      // 0: always running
};

struct BgAnim
{
    /* 0x0 */ const struct BgAnimDef *def;
    /* 0x4 */ u8 timer;
    /* 0x5 */ u8 frame;
};

struct BgAnimData
{
    /* 0x00 */ struct BgAnim anims[BG_ANIM_COUNT];
    /* 0x80 */ struct Task *task;
    /* 0x84 */ struct GameState *gs;
    /* 0x88 */ u8 enabled;
};

// ---------------------------------------------------------------- Room entry / exit

#define DOOR_MODE_LEAVE  0
#define DOOR_MODE_ENTER  1

struct DoorState
{
    /* 0x0 */ u32 unk0;
    /* 0x4 */ struct Enemy *door;
    /* 0x8 */ void *effect;
    /* 0xC */ u8 step;
    /* 0xD */ u8 timer;
    /* 0xE */ u8 fade;
};

struct DoorScript
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct DoorState state;
    /* 0x14 */ u32 unk14;
    /* 0x18 */ struct MapOffset pos;
    /* 0x1C */ u16 doorType;
    /* 0x1E */ u8 mode;
};

extern struct BgAnimData gUnk_020359E0;
extern struct DoorScript *gUnk_02035A6C;
extern struct MapOffset gUnk_0300159C;                      // speed towards the screen center
extern struct MapOffset gUnk_030015A0;                      // remainder of the same division

extern const struct AnimCmd gUnk_082AE70C[];
extern const struct AnimCmd gUnk_082AE714[];
extern const struct AnimCmd gUnk_082AE72C[];
extern const struct AnimCmd gUnk_082AE734[];
extern const struct SpriteFrameTiles gUnk_082AE73C[];
extern const TaskFunc gUnk_082B3E9C[4];
extern const s16 gUnk_082B3EAC[];

void Sub_08038678(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0803874C(struct Enemy *enemy);
void Sub_08038940(struct ShutterWork *work);
void Sub_0803898C(struct Enemy *enemy);
struct SpriteObj *Sub_08038A24(struct Enemy *enemy);
struct SpriteObj *Sub_08038A6C(struct Enemy *enemy, s32 index);
void Sub_08038B84(struct ShutterWork *work);
void Sub_08038BC8(struct Enemy *enemy);
void Sub_08038BF8(struct Enemy *enemy);
void Sub_08038C38(struct Enemy *enemy);
void Sub_08038C50(struct Enemy *enemy);
void Sub_08038C9C(struct GameState *gs);
void Sub_08038D08(struct Task *task, struct BgAnimData *data);
bool32 Sub_08038E28(struct GameState *gs, u32 group);
s32 Sub_08038E8C(struct BgAnimData *data);
bool32 Sub_08038EAC(struct GameState *gs, u32 group);
bool32 Sub_08038ED8(struct GameState *gs, u32 group);
void Sub_08038EF8(u32 enabled);
void Sub_08038F04(void);
void Sub_08038F1C(void);
struct Task *Sub_08038F38(struct GameState *gs, s32 doorType, const struct MapOffset *pos, u32 mode);
void Sub_08038FEC(struct Task *task, struct DoorScript *script);
s32 Sub_08039044(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType);
s32 Sub_08039190(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType);
struct Task *Sub_08039348(struct GameState *gs, s32 doorType, const struct MapOffset *pos, u32 mode);
void Sub_080393B4(struct GameState *gs);
void Sub_080393E4(struct Task *task, struct DoorScript *script);
s32 Sub_0803943C(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType);
s32 Sub_08039594(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType);
struct Task *Sub_08039724(struct GameState *gs, s32 doorType, const struct MapOffset *pos, u32 mode);
void Sub_08039790(struct Task *task, struct DoorScript *script);
s32 Sub_080397E8(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType);
s32 Sub_08039968(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType);
struct Task *Sub_08039B40(struct GameState *gs, s32 doorType, const struct MapOffset *pos, u32 mode);
void Sub_08039BAC(struct Task *task, struct DoorScript *script);
s32 Sub_08039C04(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType);
s32 Sub_08039CA4(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType);
struct Task *Sub_08039D30(struct GameState *gs, s32 doorType, const struct MapOffset *pos, u32 mode);
s32 Sub_08039DA4(struct DoorScript *script);
void Sub_0803A0A4(struct Task *task, struct DoorScript *script);
s32 Sub_0803A0C8(struct DoorScript *script);
void Sub_0803A1E4(struct Task *task, struct DoorScript *script);
struct Task *Sub_0803A208(struct GameState *gs, s32 doorType, const struct MapOffset *pos, u32 mode);
void Sub_0803A260(struct Task *task, struct DoorScript *script);
s32 Sub_0803A2B8(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType);
s32 Sub_0803A428(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType);
s32 Sub_0803A62C(s32 facing, s32 exitSide);
void Sub_0803A670(s32 vehicle);
void Sub_0803A6B4(s32 vehicle);

#endif // GUARD_ENGINE_38678_H
