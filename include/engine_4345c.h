#ifndef GUARD_ENGINE_4345C_H
#define GUARD_ENGINE_4345C_H

#include "engine_42000.h"

// Drill-operated press, drill screw on a rail and the destructible blocks.

enum
{
    PRESS_LOWERED,
    PRESS_FOLLOW,
    PRESS_RAISED,
    PRESS_RELEASE,
    PRESS_FALL,
    PRESS_PAUSE
};

struct Press
{
    /* 0x0 */ struct SpriteObj *sprites[2];
    /* 0x8 */ u16 speed;                        // 8.8
    /* 0xA */ u8 state;
    /* 0xB */ s8 timer;
    /* 0xC */ u8 released;
    /* 0xD */ s8 pauseTimer;
};

struct Screw
{
    /* 0x0 */ u16 target;                       // index of the object it moves
    /* 0x2 */ u8 state;
    /* 0x3 */ u8 returning;
    /* 0x4 */ s16 returnStep;
    /* 0x8 */ struct RailMover mover;
};

// Argument of the object search filter 0
struct ObjectParamMatch
{
    /* 0x0 */ u16 value;
    /* 0x2 */ u8 part;
};

#define BLOCK_TYPE_COUNT  46
#define BLOCK_TYPE_SOLID  41                    // also changes the map's collision

#define BLOCK_FLIP_X      0x01
#define BLOCK_FLIP_Y      0x02

struct DrillBlockType
{
    /* 0x0 */ const u8 *tiles;
    /* 0x4 */ u16 paletteId;
    /* 0x6 */ s16 hitPoints;
    /* 0x8 */ u8 shape;
    /* 0x9 */ s8 left;
    /* 0xA */ s8 right;
    /* 0xB */ s8 top;
    /* 0xC */ s8 bottom;
    /* 0xD */ u8 unkD;
    /* 0xE */ u8 solid:1;
              u8 falls:1;
              u8 drillable:1;
              u8 hurts:1;
              u8 respawns:1;
              u8 despawns:1;
};

struct DrillBlock
{
    /* 0x00 */ struct SpriteObj *sprites[4];
    /* 0x10 */ u8 spriteCount;
    /* 0x11 */ u8 frame;
    /* 0x12 */ u8 type;
    /* 0x13 */ u8 hitResult;                    // 1: damaged, 2: destroyed
    /* 0x14 */ u8 flash;
    /* 0x16 */ u16 flag;
    /* 0x18 */ u8 despawns;
    /* 0x19 */ u8 flips;
};

extern const struct AnimCmd gUnk_082BD59C[];                // 0x082BD59C
extern const struct DrillBlockType gUnk_082C2CAC[BLOCK_TYPE_COUNT]; // 0x082C2CAC
extern const struct SpriteFrameTiles gUnk_082C2F8C[BLOCK_TYPE_COUNT]; // 0x082C2F8C
extern const struct MapOffset gUnk_082C30FC[4];             // 0x082C30FC (sprite positions)
extern const struct MapOffset gUnk_082C310C[4];             // 0x082C310C (flipped horizontally)
extern const struct MapOffset gUnk_082C311C[4];             // 0x082C311C (flipped vertically)
extern const struct MapOffset gUnk_082C312C[4];             // 0x082C312C (both)

void Sub_0804345C(struct Enemy *enemy);
void Sub_08043470(struct Enemy *enemy);
void Sub_08043690(struct Enemy *enemy);
void Sub_080436A8(struct Enemy *enemy);
void Sub_080436C0(struct Enemy *enemy);
void Sub_080436D4(struct Enemy *enemy);
void Sub_08043744(struct Enemy *enemy);
void Sub_080437F4(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08043878(struct Enemy *enemy);
void Sub_08043970(struct Enemy *enemy);
void Sub_0804397C(struct Enemy *enemy);
void Sub_08043988(struct Enemy *enemy);
u32 Sub_080439B0(struct Enemy *enemy, struct DrillHit *hit);
void Sub_08043A70(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08043BCC(struct Enemy *enemy);
void Sub_08043F50(struct Enemy *enemy);
void Sub_08043FAC(struct Enemy *enemy);
void Sub_08043FB8(struct Enemy *enemy);
u32 Sub_08043FE0(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_08044044(struct Enemy *enemy);
bool32 Sub_0804407C(struct Enemy *enemy);
void Sub_080440B0(struct Enemy *enemy, struct DrillBlock *block);
void Sub_08044198(struct Enemy *enemy, struct DrillBlock *block, u32 type);
void Sub_08044290(struct DrillBlock *block);
void Sub_080442B4(struct Enemy *enemy, struct DrillBlock *block);
bool32 Sub_08044410(struct Enemy *enemy, struct DrillBlock *block);
const struct DrillBlockType *Sub_080444A4(u32 type);
void Sub_080444BC(struct DrillBlock *block, s32 priority, s32 mode);
void Sub_080444FC(struct Enemy *enemy);

#endif // GUARD_ENGINE_4345C_H
