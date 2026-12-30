#ifndef GUARD_ENGINE_3A6D8_H
#define GUARD_ENGINE_3A6D8_H

#include "global.h"
#include "engine_3c004.h"

// Set-up, callbacks and the first state handlers (0..52) of the boss whose
// remaining states and helpers live in engine_3c004.c.

struct BossTouchHit
{
    /* 0x0 */ u8 damage;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2_0:3;
    /* 0x2 */ u8 unk2_3:5;
};

// View of struct Boss3C004 for the field that engine_3c004.h calls unk140.
struct Boss3C004Home
{
    /* 0x000 */ u8 unk000[0x140];
    /* 0x140 */ struct MapOffset homePos;
};

typedef s32 (*BossStateFunc)(struct BossEnemy *enemy, struct Boss3C004 *data);

// Fields that engine_3c004.h still carries as raw words or padding.
#define BOSS_SPAWN_POS(enemy) ((struct MapOffset *)&(enemy)->unk1A[6])   // +0x20
#define BOSS_HOME(data)       (((struct Boss3C004Home *)(data))->homePos) // +0x140
#define BOSS_LAST_ARM(data)   ((struct BossEnemy *)(data)->unk164[9])    // +0x188

// FAKEMATCH: the ROM passes x and y unextended here, i.e. the caller saw
// Sub_0803DD64 with s32 parameters; engine_3c004.h declares them s16.
#define BOSS_SET_BASE_POS(data, x, y) \
    (((void (*)(struct Boss3C004 *, s32, s32))Sub_0803DD64)((data), (x), (y)))

extern const s32 gUnk_082B9278[];
extern const s32 gUnk_082B9284[];
extern const s32 *const gUnk_082B92A8[];
extern const BossStateFunc gUnk_082B936C[];
extern const void *const gUnk_082B96E8;
extern const void *const gUnk_082BAE00;

void Sub_0803A6D8(struct BossEnemy *enemy);
void Sub_0803A788(struct BossEnemy *enemy);
s32 Sub_0803A7F0(struct BossEnemy *enemy, struct BossTouchHit *hit);
s32 Sub_0803A830(struct BossEnemy *enemy);
void Sub_0803A84C(struct BossEnemy *enemy);
void Sub_0803A868(struct BossEnemy *enemy);
void Sub_0803A898(struct BossEnemy *enemy);
s32 Sub_0803A8E0(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803A930(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803A97C(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803A9EC(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803AA68(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803AAC8(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803AB34(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803ABB0(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803AC28(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803ACD4(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803ADDC(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803AE1C(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803AE8C(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803AF44(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803AFFC(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B078(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B0F4(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B12C(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B1E8(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B2C8(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B304(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B324(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B398(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B414(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B4B0(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B504(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B574(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B5F8(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B6DC(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B770(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B7DC(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B894(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B8B8(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B9C0(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803B9FC(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BA60(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BAE8(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BB28(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BBAC(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BC34(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BC6C(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BC84(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BCE8(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BD1C(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BD4C(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BD80(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BDB4(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BDE4(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BE48(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BEE4(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BF70(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803BFB8(struct BossEnemy *enemy, struct Boss3C004 *data);

#endif // GUARD_ENGINE_3A6D8_H
