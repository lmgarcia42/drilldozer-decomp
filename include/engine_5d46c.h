#ifndef GUARD_ENGINE_5D46C_H
#define GUARD_ENGINE_5D46C_H

#include "engine_42000.h"
#include "engine_4804c.h"

// Little flashes that pop up around a point of the room or all over a menu,
// and the doors between rooms.

#define FLASH_TILE_NUM        0xCC      // reserved OBJ tiles of the room flashes
#define FLASH_TILE_COUNT      28
#define FLASH_GROUP_COUNT     10
#define FLASH_SPRITE_COUNT    4

#define MENU_FLASH_COUNT      14

// Up to four flashes that appear one after another and drift apart
struct FlashGroup
{
    /* 0x00 */ u8 kind;                         // 0: three flashes, else four
    /* 0x01 */ u8 count;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 timers[FLASH_SPRITE_COUNT];
    /* 0x08 */ struct SpriteObj *sprites[FLASH_SPRITE_COUNT];
    /* 0x18 */ struct Task *task;
    /* 0x1C */ struct GameState *gs;
    /* 0x20 */ s16 savedX[FLASH_SPRITE_COUNT];  // kept while a menu is open
    /* 0x28 */ s16 savedY[FLASH_SPRITE_COUNT];
    /* 0x30 */ u16 savedTileNums[FLASH_SPRITE_COUNT];
    /* 0x38 */ struct SpriteAnimState savedAnims[FLASH_SPRITE_COUNT];
};

struct FlashPool
{
    /* 0x000 */ u8 next;
    /* 0x004 */ struct FlashGroup groups[FLASH_GROUP_COUNT];
};

struct MenuFlashes
{
    /* 0x00 */ u16 tileNum;
    /* 0x02 */ u16 palSlot;
    /* 0x04 */ struct SpriteObj *sprites[MENU_FLASH_COUNT];
};

#define ENEMY_TYPE_DOOR       0x4C

// Enemy.param of a door
enum
{
    DOOR_KIND_NORMAL,
    DOOR_KIND_VAULT,
    DOOR_KIND_2,
    DOOR_KIND_3,
    DOOR_KIND_SHUTTER                           // opened by the scripts only
};

// Sub_0805DED8 actions
#define DOOR_ACTION_OPEN      0
#define DOOR_ACTION_CLOSE     1
#define DOOR_ACTION_RESET     2

// Work area of a door
struct RoomDoor
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ struct SpriteObj *locks[2];       // swing over the closed shutter
    /* 0xC */ struct SpriteObj *bolt;
};

extern struct FlashPool *gUnk_02036024;                     // 0x02036024
extern struct MenuFlashes *gUnk_02036028;                   // 0x02036028

extern const struct SpriteTemplate gUnk_0831FF38;           // 0x0831FF38
extern const u8 gUnk_0831FF3C[][FLASH_SPRITE_COUNT];        // 0x0831FF3C (delays)
extern const struct Vec2s gUnk_0831FF44[MENU_FLASH_COUNT];  // 0x0831FF44
extern const struct AnimCmd *const gUnk_0831FFD4[];         // 0x0831FFD4
extern const u8 gUnk_0831FBB8[];                            // 0x0831FBB8 (flash tiles)

// Door graphics
extern const struct SpriteFrameTiles gUnk_08323BD8[];       // 0x08323BD8
extern const struct SpriteFrameTiles gUnk_08323BF8[];       // 0x08323BF8
extern const struct SpriteFrameTiles gUnk_08323C18[];       // 0x08323C18
extern const struct SpriteFrameTiles *const gUnk_08323C38[]; // 0x08323C38 (by area)
extern const u16 gUnk_08323C5C[];                           // 0x08323C5C (palettes by area)
extern const struct SpriteFrameTiles gUnk_08323C70[];       // 0x08323C70
extern const struct SpriteFrameTiles gUnk_08323C90[];       // 0x08323C90
extern const struct SpriteFrameTiles gUnk_08323CB0[];       // 0x08323CB0
extern const struct SpriteFrameTiles gUnk_08323CE8[];       // 0x08323CE8
extern const struct SpriteFrameTiles *const gUnk_08323D20[]; // 0x08323D20 (by area)
extern const struct SpriteFrameTiles *const gUnk_08323D44[]; // 0x08323D44 (locks by area)
extern const struct SpriteFrameTiles *const gUnk_08323D68[]; // 0x08323D68 (bolts by area)
extern const u16 gUnk_08323D8C[];                           // 0x08323D8C (palettes by area)
extern const struct AnimCmd gUnk_08323DA0[];                // 0x08323DA0
extern const struct AnimCmd gUnk_08323DB4[];                // 0x08323DB4
extern const struct AnimCmd gUnk_08323DDC[];                // 0x08323DDC
extern const struct AffineAnimCmd gUnk_08323DE4[];          // 0x08323DE4
extern const struct AffineAnimCmd gUnk_08323DFC[];          // 0x08323DFC
extern const struct AffineAnimCmd gUnk_08323E1C[];          // 0x08323E1C
extern const struct AffineAnimCmd gUnk_08323E3C[];          // 0x08323E3C
extern const struct AffineAnimCmd gUnk_08323E54[];          // 0x08323E54
extern const struct AnimCmd gUnk_08235ED0[];                // 0x08235ED0

// Flashes in the room
void Sub_0805D46C(struct GameState *gs, s16 x, s16 y, u8 kind);
void Sub_0805D614(struct FlashGroup *group);
void Sub_0805D660(struct FlashGroup *group);
void Sub_0805D7F8(struct Task *task, struct FlashGroup *group);
void Sub_0805D820(void);
void Sub_0805D838(void);
void Sub_0805D874(void);
void Sub_0805D8A8(struct GameState *gs, s16 x, s16 y, u8 kind);
void Sub_0805D8C0(void);
void Sub_0805D95C(void);

// Flashes in a menu
void Sub_0805DA10(u8 palSlot);
void Sub_0805DA74(void);
void Sub_0805DB30(void);
void Sub_0805DB80(void);

// Doors
void Sub_0805DBD0(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0805DC04(struct Enemy *enemy);
void Sub_0805DC68(struct Enemy *enemy);
void Sub_0805DC74(struct Enemy *enemy);
void Sub_0805DC80(struct Enemy *enemy);
void Sub_0805DC90(struct Enemy *enemy);
void Sub_0805DCCC(struct Enemy *enemy, struct RoomDoor *door, s32 animate);
struct Enemy *Sub_0805DEA8(s32 typeId, const struct MapOffset *pos);
s32 Sub_0805DED8(struct Enemy *enemy, s32 action);
s32 Sub_0805DF60(s32 doorType);
bool32 Sub_0805DF68(struct Enemy *enemy, u8 *step);
bool32 Sub_0805DFF4(struct Enemy *enemy, struct RoomDoor *door);
void Sub_0805E1A0(struct Enemy *enemy, struct RoomDoor *door);
void Sub_0805E2C0(struct Enemy *enemy, struct RoomDoor *door);
s32 Sub_0805E300(struct Enemy *enemy);
s32 Sub_0805E378(struct Enemy *enemy);
s32 Sub_0805E3CC(struct Enemy *enemy);

#endif // GUARD_ENGINE_5D46C_H
