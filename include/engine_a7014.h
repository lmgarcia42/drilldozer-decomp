#ifndef GUARD_ENGINE_A7014_H
#define GUARD_ENGINE_A7014_H

#include "engine_42000.h"
#include "engine_7df58.h"

// Drill sockets: a plug that is screwed in or out with the right gear, and
// blocks that turn while drilled. Both share a slowly blinking palette.

#define ENEMY_TYPE_SOCKET_PALETTE 201

#define SOCKET_BLOCK_COUNT      4       // a drill block covers 2 x 2 map blocks
#define SOCKET_ANY_GEAR         3       // gear is 0, 1 or 2; 3 for all of them

// Results of drilling a plug
enum
{
    PLUG_RIGHT_GEAR,
    PLUG_WRONG_GEAR,
    PLUG_NOT_DRILLED
};

// States of a plug, indices into gUnk_08400E90
enum
{
    PLUG_IDLE,
    PLUG_START,
    PLUG_DRILLED,
    PLUG_MOVING,
    PLUG_DONE,
    PLUG_RELEASE
};

// States of the sprites of a plug, indices into gUnk_08400EF8
enum
{
    PLUG_FX_IDLE,
    PLUG_FX_START,
    PLUG_FX_PUSH,
    PLUG_FX_PUSHED,
    PLUG_FX_STOP,
    PLUG_FX_SHAKE
};

// Results of drilling a drill block, indices into gUnk_08401100
enum
{
    DRILL_BLOCK_NONE,
    DRILL_BLOCK_GEAR_TOO_LOW,
    DRILL_BLOCK_GEAR_TOO_HIGH,
    DRILL_BLOCK_RIGHT_GEAR
};

enum
{
    DRILL_BLOCK_IDLE,
    DRILL_BLOCK_START,
    DRILL_BLOCK_TURNED,
    DRILL_BLOCK_RESET
};

struct Player
{
    /* 0x000 */ u8 unk000[0x9C];
    /* 0x09C */ s32 unk09C;
    /* 0x0A0 */ u8 unk0A0[0xA8];
    /* 0x148 */ s16 offsetX;
    /* 0x14A */ s16 offsetY;
};

struct Plug
{
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 isVertical;
    /* 0x08 */ s32 id;
    /* 0x0C */ s32 gear;
    /* 0x10 */ s32 isActive;
    /* 0x14 */ s32 isTouched;
    /* 0x18 */ s32 isDrilled;
    /* 0x1C */ s32 result;
    /* 0x20 */ s32 drillDirection;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 timer;
    /* 0x2C */ s32 isConfirmed;
    /* 0x30 */ s32 isReady;
    /* 0x34 */ s32 isReleased;
    /* 0x38 */ struct Enemy *palette;
    /* 0x3C */ struct Entity *fx;
};

struct SocketPalette
{
    /* 0x00 */ s32 isActive;
    /* 0x04 */ s32 matrixNum;
    /* 0x08 */ s32 index;
    /* 0x0C */ s32 timer;
    /* 0x10 */ u16 colors[16];
    /* 0x30 */ struct SpriteAffineState savedMatrix;
};

struct DrillBlock
{
    /* 0x00 */ s32 kind;
    /* 0x04 */ s32 directionA;
    /* 0x08 */ s32 directionB;
    /* 0x0C */ s32 gearA;
    /* 0x10 */ s32 gearB;
    /* 0x14 */ s32 rectIndex;
    /* 0x18 */ s32 direction;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 state;
    /* 0x24 */ s32 result;
    /* 0x28 */ s32 isBusy;
    /* 0x2C */ s32 timer;
    /* 0x30 */ struct Enemy *palette;
    /* 0x34 */ struct MapOffset blockPos[SOCKET_BLOCK_COUNT];
    /* 0x44 */ u32 savedBlocks[SOCKET_BLOCK_COUNT];
};

struct DrillBlockKind
{
    /* 0x00 */ s32 directionA;
    /* 0x04 */ s32 directionB;
    /* 0x08 */ s32 gearA;
    /* 0x0C */ s32 rectIndices[2];
}; // size 0x14

// Entity data of a plug
struct PlugFx
{
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 isVertical;
    /* 0x08 */ s32 gear;
    /* 0x0C */ s32 offsetX;
    /* 0x10 */ s32 offsetY;
    /* 0x14 */ s32 timer;
    /* 0x18 */ s32 direction;
    /* 0x1C */ s32 arrowAnim;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ struct Enemy *enemy;
    /* 0x28 */ struct SpriteObj *body;
    /* 0x2C */ struct SpriteObj *arrowA;
    /* 0x30 */ struct SpriteObj *arrowB;
    /* 0x34 */ struct SpriteAnimState savedBody;
    /* 0x3C */ struct SpriteAnimState savedArrowA;
    /* 0x44 */ struct SpriteAnimState savedArrowB;
    /* 0x4C */ const struct AnimCmd *bodyScript;
    /* 0x50 */ const struct AnimCmd *arrowAScript;
    /* 0x54 */ const struct AnimCmd *arrowBScript;
}; // size 0x58

struct DirectionOffsets
{
    struct Vec2s dirs[4];
};

struct BlinkColors
{
    s32 pairs[2][2];
};

typedef bool32 (*PlugFunc)(struct Enemy *enemy, struct Plug *plug);
typedef bool32 (*PlugFxFunc)(struct Entity *entity, struct PlugFx *fx);

extern u16 gUnk_02034C54[];                                 // 0x02034C54, palette buffer
extern const struct DrillBlockKind gUnk_08400DF0[];
extern const PlugFunc gUnk_08400E90[];
extern const struct BlinkColors gUnk_08400EA8;
extern const struct EntitySpriteTemplate gUnk_08400EB8;     // horizontal body
extern const struct EntitySpriteTemplate gUnk_08400EC4;     // vertical body
extern const struct EntitySpriteTemplate gUnk_08400ED0;     // horizontal arrow
extern const struct EntitySpriteTemplate gUnk_08400EDC;     // vertical arrow
extern const struct DirectionOffsets gUnk_08400EE8;         // push speeds
extern const PlugFxFunc gUnk_08400EF8[];
extern const struct EntityTemplate gUnk_08400F10;           // sprites of a plug
extern const struct DirectionOffsets gUnk_08400FB8;         // debris positions
extern const struct EntityTemplate gUnk_08400FC8;           // debris
extern const struct AnimCmd *const gUnk_08401078[];
extern const struct AnimCmd *const gUnk_084010B4[];
extern const u32 *const gUnk_08401100[];                    // map blocks by result
extern const struct MapOffset gUnk_08401110[SOCKET_BLOCK_COUNT];
extern const s16 gUnk_08401120[][4];                        // top, bottom, left, right

// Plug
void Sub_080A7014(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A7020(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A702C(struct Enemy *enemy, const struct EnemySpawn *spawn, s32 isVertical);
void Sub_080A7080(struct Enemy *enemy);
u32 Sub_080A7090(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_080A70C8(struct Enemy *enemy, struct DrillHit *hit);
void Sub_080A7100(struct Enemy *enemy);
void Sub_080A7104(struct Enemy *enemy);
bool32 Sub_080A7114(struct Enemy *enemy, struct Plug *plug);
bool32 Sub_080A7160(struct Enemy *enemy, struct Plug *plug);
bool32 Sub_080A7180(struct Enemy *enemy, struct Plug *plug);
bool32 Sub_080A71C4(struct Enemy *enemy, struct Plug *plug);
bool32 Sub_080A71E0(struct Enemy *enemy, struct Plug *plug);
bool32 Sub_080A7208(struct Enemy *enemy, struct Plug *plug);
void Sub_080A7250(struct Enemy *enemy);
void Sub_080A7288(struct Enemy *enemy, struct Plug *plug);
s32 Sub_080A72C0(struct Enemy *enemy, struct Plug *plug);
struct MapRect *Sub_080A7318(struct Enemy *enemy);                      // Get body
void Sub_080A731C(struct Enemy *enemy);                                 // Confirm
s32 Sub_080A7324(struct Enemy *enemy);                                  // Take the result
s32 Sub_080A733C(struct Enemy *enemy, struct Plug *plug);               // Push direction

// Blinking palette
void Sub_080A7370(struct Enemy *enemy);
void Sub_080A73C8(struct Enemy *enemy);
void Sub_080A73E4(struct Enemy *enemy);
void Sub_080A740C(struct Enemy *enemy);
void Sub_080A7448(struct Enemy *enemy);
struct Enemy *Sub_080A7458(struct Enemy *enemy);                        // Find or create
void Sub_080A7484(struct Enemy *enemy, struct Plug *plug);
void Sub_080A7494(struct Enemy *enemy);
void Sub_080A74A8(struct Enemy *enemy, struct SocketPalette *palette);

// Drill block
void Sub_080A7518(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A7524(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A7530(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A753C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A7548(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A7554(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A7560(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A756C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A7578(struct Enemy *enemy, const struct EnemySpawn *spawn, s32 kind);
void Sub_080A75E0(struct Enemy *enemy);
u32 Sub_080A75F0(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_080A7610(struct Enemy *enemy, struct DrillHit *hit);
void Sub_080A7630(struct Enemy *enemy);
void Sub_080A7634(struct Enemy *enemy);
void Sub_080A7638(struct Enemy *enemy);
void Sub_080A76DC(struct Enemy *enemy, struct DrillBlock *block);       // Save the map blocks
void Sub_080A774C(struct Enemy *enemy, struct DrillBlock *block);       // Restore them
void Sub_080A777C(struct Enemy *enemy, struct DrillBlock *block, const u32 *mapBlocks);
void Sub_080A77A4(struct Enemy *enemy, struct DrillBlock *block);
void Sub_080A7800(struct Enemy *enemy);
void Sub_080A780C(struct Enemy *enemy);
void Sub_080A781C(struct Enemy *enemy);
s32 Sub_080A7848(struct Enemy *enemy, struct DrillBlock *block);

// Sprites of a plug
bool32 Sub_080A78B4(struct Entity *entity, struct PlugFx *fx);
void Sub_080A7938(struct Entity *entity, struct PlugFx *fx);
void Sub_080A7954(struct Entity *entity, struct PlugFx *fx);
void Sub_080A798C(struct Entity *entity, struct PlugFx *fx);
bool32 Sub_080A79C8(struct Entity *entity, struct PlugFx *fx);
bool32 Sub_080A79CC(struct Entity *entity, struct PlugFx *fx);
bool32 Sub_080A79E8(struct Entity *entity, struct PlugFx *fx);
bool32 Sub_080A7A74(struct Entity *entity, struct PlugFx *fx);
bool32 Sub_080A7A78(struct Entity *entity, struct PlugFx *fx);
bool32 Sub_080A7ACC(struct Entity *entity, struct PlugFx *fx);
void Sub_080A7B20(struct Entity *entity, struct PlugFx *fx);
void Sub_080A7B88(struct Entity *entity, struct PlugFx *fx);
void Sub_080A7CFC(struct Entity *entity, struct PlugFx *fx);
void Sub_080A7D88(struct Entity *entity, s32 arrowAnim);
void Sub_080A7DB0(struct Entity *entity, s32 state);
void Sub_080A7DCC(struct Entity *entity, s32 direction);
void Sub_080A7DDC(s32 x, s32 y, s32 direction, s32 kind);

#endif // GUARD_ENGINE_A7014_H
