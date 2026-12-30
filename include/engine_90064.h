#ifndef GUARD_ENGINE_90064_H
#define GUARD_ENGINE_90064_H

#include "engine_42000.h"

struct BossSharedWork
{
    /* 0x00 */ u8 unk00[3];
    /* 0x03 */ u8 paletteA;
    /* 0x04 */ u8 paletteB;
    /* 0x05 */ u8 unk05[5];
    /* 0x0A */ u16 tileNum;
};

struct BossShotWork
{
    /* 0x00 */ struct SpriteAnimState animState;
    /* 0x08 */ struct SpriteObj *sprite;
    /* 0x0C */ struct SpriteObj *shards[8];
    /* 0x2C */ struct EnemyVec *positions;
    /* 0x30 */ u8 unk30[8];
    /* 0x38 */ u8 active[8];
    /* 0x40 */ u16 timer;
    /* 0x42 */ u8 unk42[7];
    /* 0x49 */ u8 flashTimer;
};

struct BossMissileWork
{
    /* 0x00 */ struct SpriteObj *sprites[3];
    /* 0x0C */ struct SpriteAnimState animStates[3];
    /* 0x24 */ u8 smokePeriod;
    /* 0x25 */ u8 smokeTimer;
    /* 0x28 */ u32 mode;
};

typedef bool32 (*BossShotStateFunc)(struct Enemy *enemy, struct BossShotWork *work);
typedef bool32 (*BossMissileStateFunc)(struct Enemy *enemy, struct BossMissileWork *work);

bool32 Sub_08090064(struct GameState *gs, struct EnemyVec *pos, s32 vx, s32 vy);
void Sub_08090090(struct GameState *gs, const struct EnemyVec *pos, struct SpriteObj *sprite, const struct AnimCmd *anim);
bool32 Sub_080900DC(struct Enemy *enemy, struct BossShotWork *work);
bool32 Sub_080900EC(struct Enemy *enemy, struct BossShotWork *work);
bool32 Sub_08090130(struct Enemy *enemy, struct BossShotWork *work);
bool32 Sub_080901DC(struct Enemy *enemy, struct BossShotWork *work);
bool32 Sub_08090238(struct Enemy *enemy, struct BossShotWork *work);
bool32 Sub_080902DC(struct Enemy *enemy, struct BossShotWork *work);
bool32 Sub_08090394(struct Enemy *enemy, struct BossShotWork *work);
struct Enemy *Sub_080903AC(struct Enemy *parent, s16 x, s16 y);
void Sub_080903E8(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08090458(struct Enemy *enemy);
void Sub_08090488(struct Enemy *enemy);
void Sub_080904A0(struct Enemy *enemy);
void Sub_080904C0(struct Enemy *enemy);
u32 Sub_0809054C(struct Enemy *enemy, struct EnemyHit *hit);
bool32 Sub_08090574(struct Enemy *enemy, struct MapRect *rect);

void Sub_0809060C(struct Enemy *enemy, struct BossShotWork *work);
bool32 Sub_0809067C(struct Enemy *enemy, struct BossShotWork *work);
bool32 Sub_0809068C(struct Enemy *enemy, struct BossShotWork *work);
bool32 Sub_080906D4(struct Enemy *enemy, struct BossShotWork *work);
bool32 Sub_08090780(struct Enemy *enemy, struct BossShotWork *work);
bool32 Sub_080907B8(struct Enemy *enemy, struct BossShotWork *work);
bool32 Sub_0809085C(struct Enemy *enemy, struct BossShotWork *work);
void Sub_08090874(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080908CC(struct Enemy *enemy);
void Sub_0809090C(struct Enemy *enemy);
void Sub_0809091C(struct Enemy *enemy);
void Sub_08090938(struct Enemy *enemy);
u32 Sub_08090954(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08090978(struct Enemy *enemy, struct DrillHit *hit);
struct Enemy *Sub_080909D0(struct Enemy *parent, s16 x, s16 y);

bool32 Sub_08090A0C(const struct BossMissileWork *work);
u32 Sub_08090A20(const struct BossMissileWork *work);
void Sub_08090A34(struct Enemy *enemy, struct BossMissileWork *work, s32 index);
void Sub_08090A70(struct GameState *gs, struct SpriteObj *sprite, s16 x, s16 y);
void Sub_08090ACC(struct Enemy *enemy, struct BossMissileWork *work);
bool32 Sub_08090B04(struct Enemy *enemy, struct BossMissileWork *work);
bool32 Sub_08090C04(struct Enemy *enemy, struct BossMissileWork *work);
bool32 Sub_08090C6C(struct Enemy *enemy, struct BossMissileWork *work);
bool32 Sub_08090D68(struct Enemy *enemy, struct BossMissileWork *work);
bool32 Sub_08090DCC(struct Enemy *enemy, struct BossMissileWork *work);
bool32 Sub_08090E18(struct Enemy *enemy, struct BossMissileWork *work);
struct Enemy *Sub_08090E64(struct Enemy *parent, u32 mode, s16 x, s16 y, u8 smokePeriod);
void Sub_08090EC0(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08090F54(struct Enemy *enemy);
void Sub_08090FC4(struct Enemy *enemy);
void Sub_08090FE0(struct Enemy *enemy);
void Sub_08091008(struct Enemy *enemy);
u32 Sub_0809107C(struct Enemy *enemy, struct EnemyHit *hit);

#endif // GUARD_ENGINE_90064_H
