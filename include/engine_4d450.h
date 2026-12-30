#ifndef GUARD_ENGINE_4D450_H
#define GUARD_ENGINE_4D450_H

#include "engine_42000.h"
#include "engine_4804c.h"

// The vault wheel (enemy type 120): the player steps up to it and turns it
// with the drill. Its background, needle and dials are in the module after
// this one.

#define VAULT_WHEEL_PROMPT_COUNT 5
#define VAULT_WHEEL_DIAL_COUNT   3
#define VAULT_WHEEL_LAMP_COUNT   4

// ENEMY_PHASE of the wheel, also returned by the phase functions
enum
{
    WHEEL_PHASE_ENTER,
    WHEEL_PHASE_LEAVE,
    WHEEL_PHASE_IDLE,
    WHEEL_PHASE_TURN_GEAR1,
    WHEEL_PHASE_TURN_GEAR2,
    WHEEL_PHASE_TURN_GEAR3,
    WHEEL_PHASE_STOP,
    WHEEL_PHASE_RETURN,
    WHEEL_PHASE_FIND_DOOR,
    WHEEL_PHASE_OPEN,
    WHEEL_PHASE_CLOSE,
    WHEEL_PHASE_DONE,
    WHEEL_PHASE_NO_CHANGE,
    WHEEL_PHASE_REMOVE
};

// VaultWheelWork.control
enum
{
    WHEEL_CONTROL_NONE,
    WHEEL_CONTROL_ENTERING,
    WHEEL_CONTROL_PLAYER,
    WHEEL_CONTROL_RELEASED
};

// VaultWheelWork.hatch
enum
{
    WHEEL_HATCH_CLOSED,
    WHEEL_HATCH_OPEN,
    WHEEL_HATCH_LOCKED
};

// Work area of the wheel. The module after this one only uses a part of it.
struct VaultWheelWork
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct SpriteObj *needle;
    /* 0x08 */ struct SpriteObj *shadow;
    /* 0x0C */ struct SpriteObj *prompts[VAULT_WHEEL_PROMPT_COUNT];
    /* 0x20 */ struct MapOffset center;
    /* 0x24 */ u16 angle;                       // 8.8
    /* 0x26 */ s8 gear;                         // drill state when it hit the wheel
    /* 0x27 */ s8 turn;
    /* 0x28 */ u8 visible;
    /* 0x29 */ u8 hatch;
    /* 0x2A */ u8 control;
    /* 0x2B */ u8 opened;
    /* 0x2C */ u8 door;
    /* 0x2D */ s8 offsetY;
    /* 0x30 */ struct SpriteAnimState savedSprite;
    /* 0x38 */ struct SpriteAnimState savedShadow;
};

typedef s32 (*VaultWheelFunc)(struct Enemy *enemy, struct VaultWheelWork *wheel);

extern struct VaultEntry gUnk_0203600C;                     // 0x0203600C

extern const struct EnemyClass gUnk_08233824;               // 0x08233824
extern const struct MapOffset gUnk_082EE9E8[VAULT_WHEEL_LAMP_COUNT]; // 0x082EE9E8
extern const u8 gUnk_082EEA04[];                            // 0x082EEA04  Background tiles
extern const u8 gUnk_082EF740[];                            // 0x082EF740  Background tilemap
extern const struct SpriteFrameTiles gUnk_082F4150[];       // 0x082F4150
extern const struct AnimCmd gUnk_082F41D0[];                // 0x082F41D0  Hatch opens
extern const struct AnimCmd gUnk_082F41E0[];                // 0x082F41E0  Hatch closes
extern const struct AnimCmd gUnk_082F41F0[];                // 0x082F41F0  Hatch is open
extern const VaultWheelFunc gUnk_082F422C[];                // 0x082F422C  By WHEEL_PHASE
extern const struct AnimCmd gUnk_08323DB4[];                // 0x08323DB4
extern const struct AnimCmd gUnk_08323DC8[];                // 0x08323DC8

void Sub_0804D450(void);
void Sub_0804D470(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0804D5DC(struct Enemy *enemy);
void Sub_0804D6B0(struct Enemy *enemy);
void Sub_0804D6D0(struct Enemy *enemy);
void Sub_0804D704(struct Enemy *enemy);
u32 Sub_0804D7CC(struct Enemy *enemy);
void Sub_0804D844(u32 unused, struct Enemy *enemy);
s32 Sub_0804D870(struct Enemy *enemy, struct VaultWheelWork *wheel);
s32 Sub_0804D914(struct Enemy *enemy, struct VaultWheelWork *wheel);
s32 Sub_0804D9D4(struct Enemy *enemy, struct VaultWheelWork *wheel);
s32 Sub_0804DA68(struct Enemy *enemy, struct VaultWheelWork *wheel);
s32 Sub_0804DABC(struct Enemy *enemy, struct VaultWheelWork *wheel);
s32 Sub_0804DB04(struct Enemy *enemy, struct VaultWheelWork *wheel);
s32 Sub_0804DBB4(struct Enemy *enemy, struct VaultWheelWork *wheel);
s32 Sub_0804DBD8(struct Enemy *enemy, struct VaultWheelWork *wheel);
s32 Sub_0804DC54(struct Enemy *enemy, struct VaultWheelWork *wheel);
s32 Sub_0804DC94(struct Enemy *enemy, struct VaultWheelWork *wheel);
s32 Sub_0804DDCC(struct Enemy *enemy, struct VaultWheelWork *wheel);
s32 Sub_0804DF1C(struct Enemy *enemy, struct VaultWheelWork *wheel);
void Sub_0804DF20(struct Enemy *enemy);
void Sub_0804DF48(struct Enemy *enemy);
void Sub_0804DF9C(struct Enemy *enemy, struct VaultWheelWork *wheel, u32 stand);
void Sub_0804DFCC(struct Enemy *enemy, struct VaultWheelWork *wheel, u32 showHatch);

#endif // GUARD_ENGINE_4D450_H
