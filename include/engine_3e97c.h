#ifndef GUARD_ENGINE_3E97C_H
#define GUARD_ENGINE_3E97C_H

#include "engine_3c004.h"

struct BossChildFloorOffsets
{
    s32 y[2];
};

struct BossArmStep
{
    /* 0x00 */ s32 targetAngle;
    /* 0x04 */ s32 angleSpeed;
    /* 0x08 */ s32 targetRadius;
    /* 0x0C */ s32 radiusSpeed;
    /* 0x10 */ s32 mode;
};

struct BossArmCollision
{
    /* 0x00 */ u8 damage;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 unk02_0:3;
               u8 unk02_3:5;
};

struct BossArmHitInfo
{
    /* 0x00 */ u32 unk0:8;
               u32 hitId:8;
               u32 unk2:8;
               u32 power:4;
               u32 unk3_4:4;
};

struct BossArmData
{
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 idx;
    /* 0x08 */ s32 dead;
    /* 0x0C */ s32 animId;
    /* 0x10 */ s32 scriptIdx;
    /* 0x14 */ s32 angle;
    /* 0x18 */ s32 radius;
    /* 0x1C */ s32 savedHidden;
    /* 0x20 */ s32 savedPriority;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 sfxTimer;
    /* 0x2C */ s32 timer;
    /* 0x30 */ s32 bounceMax;
    /* 0x34 */ s32 velX;
    /* 0x38 */ s32 bounced;
    /* 0x3C */ u8 unk3C[0x10];
    /* 0x4C */ struct MapOffset pos;
    /* 0x50 */ struct SpriteAnimState savedAnim;
    /* 0x58 */ struct Room *room;
    /* 0x5C */ struct SpriteObj *sprite;
    /* 0x60 */ struct BossEnemy *self;
    /* 0x64 */ struct BossEnemy *owner;
    /* 0x68 */ struct Boss3C004 *bossData;
    /* 0x6C */ struct BossArmData *next;
    /* 0x70 */ struct BossArmData *prev;
};

struct BossProjData
{
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ u8 unk0C[0x8];
    /* 0x14 */ s32 unk14;
};

typedef s32 (*BossChildStateFunc)(struct BossChildData *data);
typedef s32 (*BossArmStateFunc)(struct BossArmData *arm, struct SpriteObj *sprite);

extern const struct BossChildFloorOffsets gUnk_082B9500;
extern const BossChildStateFunc gUnk_082B9508[];
extern const s32 gUnk_082B9528[];
extern const s32 gUnk_082B9550[];
extern const s32 gUnk_082B9578[];
extern const BossArmStateFunc gUnk_082B95A0[];
extern const struct SpriteTemplate gUnk_082B9750;
extern const struct SpriteFrameTiles gUnk_082B9754[];
extern const struct AnimCmd gUnk_082B975C[];
extern const struct SpriteFrameTiles gUnk_082B9764[];
extern const struct SpriteFrameTiles gUnk_082B976C[];
extern const struct AnimCmd *const gUnk_082B97AC[];
extern const struct SpriteTemplate gUnk_082B98C0;
extern const struct SpriteFrameTiles *const gUnk_082B98E4[];
extern const struct AnimOffsetCmd *const *const gUnk_082B9974[];
extern const s32 gUnk_082B997C[];
extern const s32 gUnk_082B99A4[];
extern const struct BossArmStep *const *const gUnk_082BAB38[];
extern const void *const gUnk_082BAB6C;

void Sub_0803E97C(struct BossEnemy *enemy);
void Sub_0803E99C(struct BossEnemy *enemy);
void Sub_0803E9B8(struct BossEnemy *enemy);
void Sub_0803E9D0(struct BossEnemy *enemy);
void Sub_0803E9F4(struct BossEnemy *enemy);
s32 Sub_0803EA1C(struct BossChildData *data);
s32 Sub_0803EA90(struct BossChildData *data);
s32 Sub_0803EABC(struct BossChildData *data);
s32 Sub_0803EAF0(struct BossChildData *data);
s32 Sub_0803EBA8(struct BossChildData *data);
s32 Sub_0803EC1C(struct BossChildData *data);
void Sub_0803EC58(struct BossEnemy *enemy);
struct BossChildData *Sub_0803EC74(struct BossEnemy *enemy);
void Sub_0803EC78(struct BossEnemy *enemy);
struct SpriteObj *Sub_0803EC84(s32 id);
void Sub_0803ECE8(struct SpriteObj *sprite);
void Sub_0803ED00(struct BossChildData *data);
void Sub_0803ED20(struct BossChildData *data);
void Sub_0803ED68(struct BossChildData *data);
void Sub_0803EDB4(struct BossChildData *data);
void Sub_0803EDD8(struct BossEnemy *enemy);
void Sub_0803EDE8(struct BossEnemy *owner, struct Boss3C004 *bossData);
void Sub_0803EE98(struct Boss3C004 *bossData);
void Sub_0803EED8(struct BossEnemy *enemy);
void Sub_0803EF1C(struct BossEnemy *enemy);
s32 Sub_0803EF34(struct BossEnemy *enemy, struct BossArmCollision *col);
s32 Sub_0803EF7C(struct BossEnemy *enemy, struct BossArmHitInfo *hit);
void Sub_0803F0A0(struct BossEnemy *enemy);
void Sub_0803F0D0(struct BossEnemy *enemy);
void Sub_0803F244(struct BossEnemy *enemy);
s32 Sub_0803F270(struct BossArmData *arm, struct SpriteObj *sprite);
s32 Sub_0803F4B8(struct BossArmData *arm, struct SpriteObj *sprite);
s32 Sub_0803F4D8(struct BossArmData *arm, struct SpriteObj *sprite);
s32 Sub_0803F564(struct BossArmData *arm, struct SpriteObj *sprite);
s32 Sub_0803F5E8(struct BossArmData *arm, struct SpriteObj *sprite);
s32 Sub_0803F62C(struct BossArmData *arm, struct SpriteObj *sprite);
s32 Sub_0803F65C(struct BossArmData *arm, struct SpriteObj *sprite);
void Sub_0803F674(s32 *angle, s32 target, s32 step);
void Sub_0803F6D8(struct BossArmData *arm);
void Sub_0803F790(struct BossEnemy *enemy);
void Sub_0803F7CC(struct BossEnemy *enemy);
struct BossArmData *Sub_0803F7D8(struct BossEnemy *enemy);
void Sub_0803F7DC(struct BossEnemy *enemy, struct BossEnemy *owner);
void Sub_0803F7F8(struct BossArmData *arm, struct BossArmData *next, struct BossArmData *prev);
struct SpriteObj *Sub_0803F800(u8 paletteNum);
void Sub_0803F834(struct BossArmData *arm);
void Sub_0803F860(struct SpriteObj *sprite, s32 idx);
s32 Sub_0803F90C(struct Boss3C004 *bossData);
void Sub_0803F92C(struct Boss3C004 *bossData, s32 pattern);
void Sub_0803F968(struct Boss3C004 *bossData, s32 pattern);
void Sub_0803F9B0(struct BossEnemy *owner, struct Boss3C004 *bossData, s32 arg2, s32 arg3, s32 arg4);

#endif // GUARD_ENGINE_3E97C_H
