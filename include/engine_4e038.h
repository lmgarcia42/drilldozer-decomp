#ifndef GUARD_ENGINE_4E038_H
#define GUARD_ENGINE_4E038_H

#include "engine_42000.h"
#include "engine_4804c.h"

// The vault: a wall with a turning wheel (enemy type 120), three combination
// dials (type 123) that are opened with the drill in a separate close-up room,
// the wall panels leading there (type 124) and the door that opens once all
// dials are solved.

#define VAULT_DIAL_COUNT      3
#define VAULT_PROMPT_COUNT    5

#define ENEMY_TYPE_VAULT_WHEEL  120
#define ENEMY_TYPE_VAULT_DIAL   123
#define ENEMY_TYPE_VAULT_PANEL  124

// Points every rectangle of the enemy at its body, in the order used here
#define VAULT_SYNC_RECTS(enemy) ((enemy)->drillRect = (enemy)->hitRect = (enemy)->body)

#define SCENE_NO_CHANGE       (-1)

// VaultScene.state (index into gUnk_082F4370)
enum
{
    VAULT_STATE_INIT,
    VAULT_STATE_SLIDE_IN,
    VAULT_STATE_TURN,
    VAULT_STATE_OPEN,
    VAULT_STATE_ALIGN,
    VAULT_STATE_SOLVED,
    VAULT_STATE_LEAVE
};

// VaultDial.turn
#define TURN_LEFT             0
#define TURN_RIGHT            1
#define TURN_NONE             2

// Ends a combination
#define DIAL_STEP_END         (-1)

// VaultDial.result
#define DIAL_SOLVED           1
#define DIAL_FINISHED         2

// Work area of the wheel (type 120), only the part used here
struct VaultWheel
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct SpriteObj *needle;
    /* 0x08 */ struct SpriteObj *shadow;
    /* 0x0C */ u8 unk0C[0x14];
    /* 0x20 */ struct MapOffset center;
    /* 0x24 */ s16 angle;                       // 8.8
    /* 0x26 */ u8 unk26[2];
    /* 0x28 */ u8 visible;
    /* 0x29 */ u8 unk29[4];
    /* 0x2D */ s8 offsetY;
};

// Work area of a wall panel (type 124)
struct VaultPanel
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ struct SpriteObj *lamp;
    /* 0x8 */ u8 solved;
    /* 0x9 */ u8 gone;
    /* 0xA */ u8 lampDone;
    /* 0xC */ struct SpriteAnimState savedAnim;
};

// Work area of a dial (type 123)
struct VaultDial
{
    /* 0x00 */ struct Enemy *wheel;
    /* 0x04 */ struct SpriteObj *knob;
    /* 0x08 */ struct SpriteObj *mark;
    /* 0x0C */ u16 baseAngle;
    /* 0x0E */ u16 radius;
    /* 0x10 */ u16 angle;
    /* 0x12 */ s16 delta;
    /* 0x14 */ s8 gear;
    /* 0x15 */ s8 turn;
    /* 0x16 */ s8 prevGear;
    /* 0x17 */ s8 prevTurn;
    /* 0x18 */ u8 unk18;
    /* 0x19 */ s8 state;
    /* 0x1A */ u8 step;                         // position in the combination
    /* 0x1B */ u8 lockTimer;
    /* 0x1C */ u8 forced:1;
               u8 result:2;
               u8 solved:1;
               u8 light:2;
               u8 prevLight:2;
    /* 0x1D */ u8 solvedLit:1;
};

// The close-up of a dial, shown over the room
struct VaultScene
{
    /* 0x0000 */ struct GameState *gs;
    /* 0x0004 */ struct SpriteObj *walls[2];
    /* 0x000C */ struct SpriteObj *drill;
    /* 0x0010 */ struct SpriteObj *prompts[VAULT_PROMPT_COUNT];
    /* 0x0024 */ struct SpriteObj *icons[2];
    /* 0x002C */ struct Enemy *dial;
    /* 0x0030 */ struct Enemy *wheel;
    /* 0x0034 */ struct EnemyVec pos;
    /* 0x003C */ u8 tiles[2][0x800];          // the wall around the panel, 64x64 pixels each
    /* 0x103C */ u8 state;
    /* 0x103D */ u8 unk103D;
    /* 0x103E */ u8 step;
    /* 0x103F */ u8 timer;
    /* 0x1040 */ s8 turn;
    /* 0x1041 */ u8 unk1041;
    /* 0x1042 */ u8 active:1;
};

// Which panel the player entered through
struct VaultEntry
{
    /* 0x0 */ struct MapOffset pos;
    /* 0x4 */ u8 index;
    /* 0x5 */ u8 map;
};

struct DialColor
{
    /* 0x0 */ u8 index;
    /* 0x2 */ u16 color;
};

// Plays the scene after coming back with another dial solved
struct VaultReturn
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ struct Enemy *panel;
    /* 0x8 */ s8 solvedCount;
    /* 0x9 */ u8 step;
    /* 0xA */ s16 timer;
};

// Work area of the vault door
struct VaultDoor
{
    /* 0x00 */ struct SpriteObj *front;
    /* 0x04 */ struct SpriteObj *back;
    /* 0x08 */ u8 kind;
    /* 0x0C */ struct SpriteAnimState savedAnims[2];
};

typedef s32 (*VaultStateFunc)(struct VaultScene *scene);

extern struct VaultEntry gUnk_0203600C;                     // 0x0203600C
extern struct VaultScene *gUnk_02036014;                    // 0x02036014

extern const struct SpriteFrameTiles gUnk_082C3CA4[];       // 0x082C3CA4
extern const struct AnimCmd gUnk_082C3CC4[];                // 0x082C3CC4
extern const u8 gUnk_082EE9E4[VAULT_DIAL_COUNT];            // 0x082EE9E4 (game flags of the solved dials)
extern const u8 gUnk_082EE9F8[VAULT_DIAL_COUNT];            // 0x082EE9F8 (scene played after each dial)
extern const s16 gUnk_082EE9FC[VAULT_DIAL_COUNT];           // 0x082EE9FC (palettes)
extern const u8 gUnk_082F3CC0[];                            // 0x082F3CC0
extern const struct SpriteFrameTiles gUnk_082F40C0[];       // 0x082F40C0
extern const struct SpriteFrameTiles *const gUnk_082F4108[]; // 0x082F4108 (knobs)
extern const struct SpriteFrameTiles *const gUnk_082F412C[]; // 0x082F412C (marks)
extern const struct SpriteFrameTiles gUnk_082F4138[];       // 0x082F4138
extern const struct SpriteFrameTiles gUnk_082F4168[];       // 0x082F4168
extern const struct AnimCmd gUnk_082F41C0[];                // 0x082F41C0
extern const struct AnimCmd gUnk_082F41C8[];                // 0x082F41C8
extern const struct AnimCmd gUnk_082F41E0[];                // 0x082F41E0
extern const struct AnimCmd gUnk_082F41F0[];                // 0x082F41F0
extern const struct AnimCmd gUnk_082F41F8[];                // 0x082F41F8
extern const u8 gUnk_082F4200[];                            // 0x082F4200 (palette offsets)
extern const u8 gUnk_082F425C[8][32];                       // 0x082F425C (frame tiles)
extern const struct MapOffset gUnk_082F435C[VAULT_PROMPT_COUNT]; // 0x082F435C
extern const VaultStateFunc gUnk_082F4370[];                // 0x082F4370
extern const u16 gUnk_082F438C[];                           // 0x082F438C (angle between two notches)
extern const u16 gUnk_082F4394[];                           // 0x082F4394 (turning speeds)
extern const u16 gUnk_082F439C[];                           // 0x082F439C (start angles)
extern const u16 gUnk_082F43A4[];                           // 0x082F43A4 (angles of the mark)
extern const u16 gUnk_082F43AC[];                           // 0x082F43AC (distances of the mark)
extern const s8 *const gUnk_082F43B4[];                     // 0x082F43B4 (combinations)
extern const u16 gUnk_082F43C0[];                           // 0x082F43C0
extern const struct DialColor gUnk_082F43C8[];              // 0x082F43C8
extern const struct DialColor gUnk_082F43D4[][2];           // 0x082F43D4
extern const struct MapOffset gUnk_082F43EC[];              // 0x082F43EC (positions on the wheel)
extern const struct AnimCmd *const gUnk_082F4468[];         // 0x082F4468 (by ENEMY_ANIM)
extern const struct AnimCmd *const gUnk_082F4474[];         // 0x082F4474
extern const u8 gUnk_082F4480[];                            // 0x082F4480 (dialogue scenes)
extern const struct SpriteFrameTiles gUnk_08323C70[];       // 0x08323C70

// Wheel
void Sub_0804E038(struct Enemy *enemy, struct VaultWheel *wheel, u32 animate);
void Sub_0804E0F8(struct SpriteObj *sprite);
void Sub_0804E130(struct Enemy *enemy, const struct MapOffset *pos, u32 angle);
void Sub_0804E19C(struct Enemy *enemy, struct VaultWheel *wheel, u16 angle);
void Sub_0804E220(struct Enemy *enemy, struct VaultWheel *wheel);
void Sub_0804E274(struct Enemy *enemy);
bool32 Sub_0804E28C(struct Enemy *enemy);
bool32 Sub_0804E2A0(struct GameState *gs);

// Wall panels
void Sub_0804E2D0(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0804E344(struct Enemy *enemy);
void Sub_0804E548(struct Enemy *enemy);
void Sub_0804E574(struct Enemy *enemy);
void Sub_0804E594(struct Enemy *enemy);
u32 Sub_0804E5C8(struct Enemy *enemy, struct DrillHit *hit);
void Sub_0804E628(struct Enemy *enemy, struct VaultPanel *panel, u32 animate, u32 showLamp);
void Sub_0804E6C0(struct Enemy *enemy, struct VaultPanel *panel);
void Sub_0804E774(struct Enemy *enemy, struct VaultPanel *panel);
void Sub_0804E78C(struct Enemy *enemy);

// Close-up scene
void Sub_0804E7C8(struct Task *task, struct VaultScene *scene);
s32 Sub_0804E920(struct VaultScene *scene);
s32 Sub_0804E9A4(struct VaultScene *scene);
s32 Sub_0804EA0C(struct VaultScene *scene);
s32 Sub_0804EAC8(struct VaultScene *scene);
s32 Sub_0804EBA8(struct VaultScene *scene);
s32 Sub_0804ECB4(struct VaultScene *scene);
s32 Sub_0804ECFC(struct VaultScene *scene);
void Sub_0804ED80(struct VaultScene *scene);
void Sub_0804EE74(struct VaultScene *scene);
void Sub_0804F130(struct VaultScene *scene);
void Sub_0804F15C(struct VaultScene *scene);
void Sub_0804F270(struct VaultScene *scene);
void Sub_0804F2A0(struct VaultScene *scene);

// Dials
void Sub_0804F32C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0804F41C(struct Enemy *enemy);
void Sub_0804F4C4(struct Enemy *enemy);
void Sub_0804F4E0(struct Enemy *enemy);
void Sub_0804F4FC(struct Enemy *enemy);
void Sub_0804F538(struct Enemy *enemy, struct VaultDial *dial, u32 animate);
void Sub_0804F60C(struct Enemy *enemy, struct VaultDial *dial);
void Sub_0804F64C(struct Enemy *enemy, struct VaultDial *dial, u32 animate);
void Sub_0804F718(struct Enemy *enemy, struct VaultDial *dial);
void Sub_0804F758(struct Enemy *enemy, struct VaultDial *dial);
void Sub_0804F804(struct Enemy *enemy, struct VaultDial *dial);
void Sub_0804F894(struct Enemy *enemy, struct VaultDial *dial, u32 force);
void Sub_0804F98C(struct VaultDial *dial);
bool32 Sub_0804F9A0(s32 gear, s32 turn, struct Enemy *enemy, u32 forced);
u16 Sub_0804FACC(s32 index, s32 gear);
s32 Sub_0804FB1C(struct Enemy *enemy, struct VaultDial *dial);
bool32 Sub_0804FBA4(struct Enemy *enemy, struct VaultDial *dial);
s32 Sub_0804FCA0(struct Enemy *enemy, struct VaultDial *dial, s32 event);
bool32 Sub_0804FF28(struct Enemy *enemy, struct VaultDial *dial, u16 angle);

// Button prompts of the close-up
void Sub_0804FF84(struct SpriteObj **sprites, u32 hidden);
void Sub_08050058(struct SpriteObj **sprites);
void Sub_0805007C(struct SpriteObj **sprites);
void Sub_0805009C(struct SpriteObj **sprites, u32 hidden);

// Moving between the vault and the close-up
void Sub_080500B0(struct GameState *gs);
void Sub_08050110(struct GameState *gs);
bool32 Sub_08050120(struct GameState *gs);
bool32 Sub_08050198(struct GameState *gs);
void Sub_0805020C(struct Task *task, struct VaultReturn *work);

// Vault door
void Sub_080502FC(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08050364(struct Enemy *enemy);
void Sub_0805040C(struct Enemy *enemy);
void Sub_0805041C(struct Enemy *enemy);
void Sub_08050444(struct Enemy *enemy);
void Sub_08050480(struct Enemy *enemy, struct VaultDoor *door);
void Sub_080504E4(struct Enemy *enemy, struct VaultDoor *door);
void Sub_080504FC(struct Enemy *enemy, struct VaultDoor *door, u32 redraw);
void Sub_0805059C(struct Enemy *enemy, struct VaultDoor *door);

// Dialogue trigger in front of the vault (type 125)
void Sub_080505B4(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080505F4(struct Enemy *enemy);

#endif // GUARD_ENGINE_4E038_H
