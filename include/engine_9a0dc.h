#ifndef GUARD_ENGINE_9A0DC_H
#define GUARD_ENGINE_9A0DC_H

// game_state.h types this as s16, but the caller here treats it as 32-bit
#define GameState_GetEnergy GameState_GetEnergyS16
#include "engine_622ec.h"
#include "engine_42000.h"
#undef GameState_GetEnergy

// Treasure chest: drops into view, is opened by the drill, and shows the
// message that names the treasure.

#define TREASURE_CHEST_MONEY    100     // holds money instead of a treasure
#define TREASURE_FIRST_SPECIAL  200     // named by Sub_080F47F4

// Phases, indices into gUnk_083E90A0, and the results of the functions there
enum
{
    CHEST_HIDDEN,
    CHEST_APPEAR,
    CHEST_SHOW,
    CHEST_CLOSED,
    CHEST_OPEN,
    CHEST_OPENED,
    CHEST_KEEP_PHASE,
    CHEST_DELETE
};

struct Chest
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ u8 treasure;
    /* 0x6 */ u16 flag;                         // set when the chest may appear
    /* 0x8 */ u8 isOpen:1;
};

// Task that runs while a chest is opened
struct TreasureScene
{
    /* 0x00 */ struct Enemy *enemy;
    /* 0x04 */ struct GameState *gs;
    /* 0x08 */ struct DialogWindow window;
    /* 0x44 */ u8 treasure;
    /* 0x45 */ u8 state;                        // index into gUnk_083E90B8
    /* 0x46 */ u8 step;
    /* 0x47 */ u8 timer;
};

// Task that explains the list of treasures once
struct TreasureHint
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ s16 timer;
    /* 0x6 */ u8 state;
    /* 0x7 */ u8 kind;
};

typedef u32 (*ChestFunc)(struct Enemy *enemy, struct Chest *work);
typedef s32 (*TreasureSceneFunc)(struct TreasureScene *scene);

extern const u8 gUnk_083457F8[];                            // message with the name of the treasure
extern const u8 gUnk_083457FC[];                            // "money"
extern const u8 gUnk_0834ABD4[];
extern const struct AnimOffsetCmd gUnk_083E9030[];
extern const struct AnimOffsetCmd gUnk_083E9040[];
extern const struct AnimOffsetCmd gUnk_083E9050[];
extern const ChestFunc gUnk_083E90A0[];
extern const TreasureSceneFunc gUnk_083E90B8[];
extern const struct SpriteFrameTiles gUnk_083E90C8[];
extern const struct AnimCmd gUnk_083E90E8[];

s32 GameState_GetEnergy(struct GameState *gs);

void Sub_0809A0DC(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0809A174(struct Enemy *enemy);
bool32 Sub_0809A1DC(struct Enemy *enemy, struct MapRect *rect);
void Sub_0809A204(struct Enemy *enemy);
void Sub_0809A214(struct Enemy *enemy);
void Sub_0809A224(struct Enemy *enemy);
u32 Sub_0809A248(struct Enemy *enemy, struct Chest *work);
u32 Sub_0809A280(struct Enemy *enemy, struct Chest *work);
u32 Sub_0809A284(struct Enemy *enemy, struct Chest *work);
u32 Sub_0809A2A4(struct Enemy *enemy, struct Chest *work);
u32 Sub_0809A2A8(struct Enemy *enemy, struct Chest *work);
u32 Sub_0809A318(struct Enemy *enemy, struct Chest *work);
void Sub_0809A31C(struct Enemy *enemy, struct Chest *work, u32 phase);
void Sub_0809A330(struct Enemy *enemy, struct Chest *work);
void Sub_0809A36C(struct Enemy *enemy, struct Chest *work);
void Sub_0809A37C(struct Enemy *enemy, struct Chest *work);
bool32 Sub_0809A38C(struct Enemy *enemy);
void Sub_0809A3B0(struct Enemy *enemy, u32 treasure);
void Sub_0809A410(struct Task *task, struct TreasureScene *scene);
s32 Sub_0809A494(struct TreasureScene *scene);
s32 Sub_0809A4D4(struct TreasureScene *scene);
s32 Sub_0809A5B0(struct TreasureScene *scene);
s32 Sub_0809A6C8(struct TreasureScene *scene);
struct SpriteObj *Sub_0809A78C(s16 x, s16 y, s32 priority);
void Sub_0809A7D0(struct SpriteObj *sprite, s32 applyOnly);
bool32 Sub_0809A7F4(struct GameState *gs, u32 kind);
void Sub_0809A868(struct Task *task, struct TreasureHint *hint);

#endif // GUARD_ENGINE_9A0DC_H
