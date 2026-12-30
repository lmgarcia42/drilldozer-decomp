#ifndef GUARD_ENGINE_73554_H
#define GUARD_ENGINE_73554_H

#include "engine_42000.h"
#include "engine_44520.h"
#include "engine_4804c.h"
#include "map_table_tilemap.h"

// The burst that comes out of another enemy (type 155), the callbacks of the
// screen modules, animated map palettes, the button prompt shown at objects
// the player can use, and the shot fired when the player crosses its line
// (type 156).

// Work area of the burst (type 155)
struct EnemyBurst
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct SpriteAnimState savedAnim;
    /* 0x0C */ struct Enemy *owner;
};

// Work area of the enemy the burst comes from, only the part used here
struct EnemyBurstOwner
{
    /* 0x0 */ u8 unk0[0xE];
    /* 0xE */ u8 unkE_0:2;
              u8 burstHit:1;                    // the player was hit
};

// Functions a module runs along with the room
struct RoomModule
{
    /* 0x00 */ void (*funcs[6])(struct GameState *gs);
};

#define ROOM_MODULE_COUNT     22

// Colors of the map that fade or cycle
struct PaletteAnim
{
    /* 0x0 */ const u16 *colors;                // NULL ends the list
    /* 0x4 */ u8 offset;                        // first color changed
    /* 0x5 */ u8 count;
    /* 0x6 */ u16 duration:6;
              u16 frameCount:5;                 // 0: blend towards the colors
              u16 pingPong:1;
              u16 group:3;                      // 0: starts with the room
              u16 singleColor:1;
};

struct PaletteAnimSlot
{
    /* 0x0 */ const struct PaletteAnim *anim;   // NULL when free
    /* 0x4 */ u8 timer;
    /* 0x5 */ u8 frame;
    /* 0x6 */ u16 level;                        // 8.8, up to 16
    /* 0x8 */ u16 speed;
    /* 0xA */ u8 reverse:1;
};

#define PALETTE_ANIM_SLOT_COUNT  9

struct PaletteAnimState
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct Task *task;
    /* 0x08 */ struct PaletteAnimSlot slots[PALETTE_ANIM_SLOT_COUNT];
};

typedef void (*PromptFunc)(void *arg);

// Object in reach of the player, used with a button
struct UsePrompt
{
    /* 0x0 */ u16 pressed;
    /* 0x2 */ u16 keys;                         // buttons that use the object
    /* 0x4 */ u8 enabled:1;
              u8 shown:1;
    /* 0x8 */ PromptFunc callback;
    /* 0xC */ void *arg;
};

// EnemyShot.kind
enum
{
    SHOT_STILL,
    SHOT_UP,
    SHOT_DOWN,
    SHOT_LEFT,
    SHOT_RIGHT
};

// Work area of the shot (type 156)
struct EnemyShot
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ u8 kind;                         // SHOT_*
    /* 0x08 */ struct MapRect range;
    /* 0x10 */ struct SpriteAnimState savedAnim;
};

typedef bool32 (*EnemyShotFunc)(struct Enemy *enemy, struct EnemyShot *shot);

extern struct PaletteAnimState gUnk_02036080;
extern struct UsePrompt gUnk_020360F4;

extern const s32 gUnk_08361584[];                           // half width of the burst, by animation step
extern const struct AnimCmd *const gUnk_083615C0[2];        // facing left, right
extern const struct RoomModule *const gUnk_083627F8[ROOM_MODULE_COUNT];
extern const u8 gUnk_08362850[];
extern const u8 gUnk_08362BD0[];
extern const u16 gUnk_08362C70[];
extern const u16 gUnk_08362CB0[];
extern const EnemyShotFunc gUnk_08362FD4[];                 // by ENEMY_PHASE
extern const u8 gUnk_08362FE0[];                            // direction, by kind
extern const struct AnimCmd *const gUnk_08363078[];

// Burst
struct SpriteObj *Sub_08073554(struct Enemy *enemy, u8 shapeSize);
void Sub_080735C0(struct SpriteObj *sprite);
void Sub_080735D8(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0807363C(struct Enemy *enemy);
void Sub_08073740(struct Enemy *enemy);
u32 Sub_0807374C(struct Enemy *enemy, struct EnemyHit *hit);
void Sub_0807378C(struct Enemy *enemy);
void Sub_080737A4(struct Enemy *enemy);

// Room modules
bool32 Sub_080737F8(struct GameState *gs);
bool32 Sub_0807381C(struct GameState *gs);
bool32 Sub_08073840(struct GameState *gs);
bool32 Sub_08073864(struct GameState *gs);
bool32 Sub_08073888(struct GameState *gs);
bool32 Sub_080738AC(struct GameState *gs);
void Sub_080738D0(struct GameState *gs);
void Sub_080738D4(struct GameState *gs);
void Sub_080738D8(struct GameState *gs);
void Sub_080738DC(struct GameState *gs);
void Sub_080738E0(struct GameState *gs);
void Sub_080738E4(struct GameState *gs);
void Sub_080738E8(struct GameState *gs);
void Sub_0807394C(s8 index, s32 offset);

// Palette animations
void Sub_08073984(struct GameState *gs);
void Sub_080739EC(struct GameState *gs);
void Sub_08073A08(struct GameState *gs);
void Sub_08073A1C(struct GameState *gs);
void Sub_08073AFC(struct Task *task, struct PaletteAnimState *state);
bool32 Sub_08073CB8(struct GameState *gs, s32 group);
s32 Sub_08073D28(struct PaletteAnimState *state);
void Sub_08073D4C(struct PaletteAnimSlot *slot, const struct PaletteAnim *anim);
bool32 Sub_08073D78(struct GameState *gs, s32 group);
bool32 Sub_08073DAC(struct GameState *gs, s32 group);

// Button prompt
void Sub_08073DCC(struct GameState *gs);
void Sub_08073DF8(u32 pressed);
bool32 Sub_08073E20(struct GameState *gs, s32 keys, PromptFunc callback, void *arg);
bool32 Sub_08073E68(void);
void Sub_08073EB0(s32 enabled);
u32 Sub_08073ED8(void);
bool32 Sub_08073EE8(s32 kind);
void Sub_08073F14(void);
bool32 Sub_08073F30(struct GameState *gs, s32 keys, s32 kind, PromptFunc callback, void *arg);
bool32 Sub_08073F5C(struct GameState *gs, const struct MapOffset *pos);

// Shot
bool32 Sub_08073F80(struct Enemy *enemy, struct EnemyShot *shot);
bool32 Sub_08073FC4(struct Enemy *enemy, struct EnemyShot *shot);
bool32 Sub_08073FE0(struct Enemy *enemy, struct EnemyShot *shot);
bool32 Sub_08074064(struct Enemy *enemy, struct EnemyShot *shot);
void Sub_0807407C(struct Enemy *enemy, struct EnemyShot *shot);
void Sub_080740F8(struct Enemy *enemy, struct EnemyShot *shot);
void Sub_080741C0(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08074248(struct Enemy *enemy);
void Sub_08074290(struct Enemy *enemy);
u32 Sub_0807429C(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_080742B4(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_080742EC(struct Enemy *enemy);
void Sub_080742F0(struct Enemy *enemy);
void Sub_08074308(struct Enemy *enemy);

#endif // GUARD_ENGINE_73554_H
