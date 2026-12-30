#ifndef GUARD_ENGINE_3C004_H
#define GUARD_ENGINE_3C004_H

#include "global.h"
#include "dma_heap.h"
#include "math_rng.h"
#include "sprite_core.h"
#include "map_layer.h"
#include "player_move.h"

struct BossArmData;

struct BossEnemy
{
    /* 0x00 */ u8 unk00[0xC];
    /* 0x0C */ struct Room *room;
    /* 0x10 */ u8 unk10[0x6];
    /* 0x16 */ u16 unk16;
    /* 0x18 */ u16 param;
    /* 0x1A */ u8 unk1A[0xA];
    /* 0x24 */ struct MapOffset pos;
    /* 0x28 */ struct MapOffset prevPos;
    /* 0x2C */ struct MapRect hurtbox;
    /* 0x34 */ struct MapRect hitbox;
    /* 0x3C */ struct MapRect body;
    /* 0x44 */ u8 unk44[0x12];
    /* 0x56 */ s16 hp;
    /* 0x58 */ s16 maxHp;
    /* 0x5A */ u8 unk5A[0xE];
    /* 0x68 */ u8 hitId;
    /* 0x69 */ u8 unk69[0xE];
    /* 0x77 */ u8 hpBarId;
    /* 0x78 */ u8 unk78[0x4];
    /* 0x7C */ struct Boss3C004 *data;
};

struct BossChildData
{
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 id;
    /* 0x08 */ s32 animId;
    /* 0x0C */ u32 unk0C;
    /* 0x10 */ s32 savedHidden;
    /* 0x14 */ s32 maxVelY;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 endTimer;
    /* 0x20 */ u8 unk20[0x14];
    /* 0x34 */ union Fixed velX;
    /* 0x38 */ union Fixed velY;
    /* 0x3C */ struct SpriteAnimState savedAnim;
    /* 0x44 */ struct SpriteObj *sprite;
    /* 0x48 */ struct BossEnemy *self;
    /* 0x4C */ struct BossEnemy *owner;
    /* 0x50 */ struct Boss3C004 *bossData;
    /* 0x54 */ struct Room *room;
};

struct BossTracker
{
    /* 0x00 */ u8 unk00[0x10];
    /* 0x10 */ s32 x;
    /* 0x14 */ s32 y;
};

struct BossPartPhys
{
    /* 0x00 */ s32 state;
    /* 0x04 */ union Fixed velX;
    /* 0x08 */ union Fixed velY;
    /* 0x0C */ u8 unk0C[0x8];
    /* 0x14 */ union Fixed maxVelX;
    /* 0x18 */ union Fixed maxVelY;
    /* 0x1C */ u8 unk1C[0x8];
    /* 0x24 */ union Fixed posX;
    /* 0x28 */ union Fixed posY;
};

struct Boss3C004
{
    /* 0x000 */ s32 state;
    /* 0x004 */ s32 unk04;
    /* 0x008 */ s32 unk08;
    /* 0x00C */ u32 unk0C;
    /* 0x010 */ s32 unk10;
    /* 0x014 */ u32 unk14;
    /* 0x018 */ s32 unk18;
    /* 0x01C */ s32 unk1C;
    /* 0x020 */ s32 unk20;
    /* 0x024 */ s32 unk24;
    /* 0x028 */ s32 animId;
    /* 0x02C */ s32 partAnimId;
    /* 0x030 */ s32 unk30;
    /* 0x034 */ s32 unk34;
    /* 0x038 */ s32 armPattern;
    /* 0x03C */ s32 armLockAngle;
    /* 0x040 */ s32 armLockRadius;
    /* 0x044 */ u32 armTile0;
    /* 0x048 */ u32 armTile1;
    /* 0x04C */ u32 armTile2;
    /* 0x050 */ s32 armHitFlag;
    /* 0x054 */ s32 armDamagedFlag;
    /* 0x058 */ s32 unk58;
    /* 0x05C */ s32 armDefeated;
    /* 0x060 */ s32 armCharge;
    /* 0x064 */ s32 unk64;
    /* 0x068 */ s32 unk68;
    /* 0x06C */ s32 matrix0;
    /* 0x070 */ s32 matrix1;
    /* 0x074 */ s32 unk74;
    /* 0x078 */ s32 unk78;
    /* 0x07C */ u32 unk7C;
    /* 0x080 */ s32 unk80;
    /* 0x084 */ s32 unk84;
    /* 0x088 */ u32 unk88;
    /* 0x08C */ s32 unk8C;
    /* 0x090 */ s32 unk90;
    /* 0x094 */ u32 unk94;
    /* 0x098 */ s32 unk98;
    /* 0x09C */ s32 unk9C;
    /* 0x0A0 */ s32 unkA0;
    /* 0x0A4 */ s32 armDone[10];
    /* 0x0CC */ s32 unkCC[15];
    /* 0x108 */ s32 partLaunchedA[3];
    /* 0x114 */ s32 partLaunchedB[3];
    /* 0x120 */ s32 timer0;
    /* 0x124 */ s32 timer1;
    /* 0x128 */ s32 timer2;
    /* 0x12C */ s32 timer3;
    /* 0x130 */ s32 timer4;
    /* 0x134 */ s32 timer5;
    /* 0x138 */ s32 timer6;
    /* 0x13C */ s32 timer7;
    /* 0x140 */ u32 unk140;
    /* 0x144 */ struct MapOffset basePos;
    /* 0x148 */ s16 offX;
    /* 0x14A */ s16 offY;
    /* 0x14C */ s16 shakeX;
    /* 0x14E */ s16 shakeY;
    /* 0x150 */ union Fixed velX;
    /* 0x154 */ union Fixed velY;
    /* 0x158 */ struct Room *room;
    /* 0x15C */ struct BossEnemy *self;
    /* 0x160 */ void *unk160;
    /* 0x164 */ void *unk164[10];
    /* 0x18C */ u8 unk18C[0x3C];
    /* 0x1C8 */ void *unk1C8[2];
    /* 0x1D0 */ struct MapOffset unk1D0;
    /* 0x1D4 */ void *unk1D4;
    /* 0x1D8 */ u32 unk1D8;
    /* 0x1DC */ struct BossTracker *unk1DC;
    /* 0x1E0 */ struct BossArmData *armData[10];
    /* 0x208 */ struct SpriteObj *bodySprite0;
    /* 0x20C */ struct SpriteObj *bodySprite1;
    /* 0x210 */ struct SpriteObj *partSpritesA[3];
    /* 0x21C */ struct SpriteObj *partSpritesB[3];
    /* 0x228 */ struct SpriteAnimState bodyAnim0;
    /* 0x230 */ struct SpriteAnimState bodyAnim1;
    /* 0x238 */ struct SpriteAnimState partAnimsA[3];
    /* 0x250 */ struct SpriteAnimState partAnimsB[3];
    /* 0x268 */ struct BossPartPhys partPhysA[3];
    /* 0x2EC */ struct BossPartPhys partPhysB[3];
};

struct BossHitFlags
{
    u32 unk0_0:24;
    u32 unk0_24:4;
    u32 unk0_28:4;
};

struct BossPartOffsets
{
    struct MapOffset off[3];
};

extern const u8 gUnk_082B3ED8[];
extern const u16 gUnk_082B48F8[];
extern const struct MapOffset gUnk_082B92B4[];
extern const s32 gUnk_082B92C4[];
extern const s32 gUnk_082B9354[];
extern const struct MapOffset gUnk_082B9520[];
extern const struct SpriteTemplate gUnk_082B97B4;
extern const struct SpriteTemplate gUnk_082B97B8;
extern const struct SpriteFrameTiles gUnk_082B97BC[];
extern const struct AnimOffsetCmd *const gUnk_082B9814[];
extern const struct BossPartOffsets gUnk_082B981C[];
extern const struct BossPartOffsets gUnk_082B9840[];
extern const struct AffineAnimCmd gUnk_082B9864[];
extern const struct AffineAnimCmd gUnk_082B9874[];
extern const void *const gUnk_082B9884;
extern const struct SpriteTemplate gUnk_082BAC84;
extern const struct SpriteTemplate gUnk_082BAC88;
extern const struct SpriteFrameTiles gUnk_082BAC8C[];
extern const struct SpriteFrameTiles gUnk_082BACAC[];
extern const struct AnimOffsetCmd *const gUnk_082BAD5C[];
extern const struct AnimOffsetCmd *const gUnk_082BAD64[];
extern const void *const gUnk_084479B0;
extern const void *const gUnk_084479D8;

s32 Sub_0803C004(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C038(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C070(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C0A0(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C0D4(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C16C(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C1D0(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C244(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C280(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C300(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C3AC(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C3F4(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C48C(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C564(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C594(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C604(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C654(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C6C8(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C724(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C7C4(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C834(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C8A4(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C8D4(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C99C(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803C9CC(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CA18(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CAC4(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CB00(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CBE8(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CC24(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CCAC(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CCE0(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CDB8(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CDBC(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CE00(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CE78(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CEA0(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CED4(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CEFC(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CF30(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CF50(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CF90(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803CFF8(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803D0B8(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803D180(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803D1E0(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803D268(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803D390(struct BossEnemy *enemy, struct Boss3C004 *data);
s32 Sub_0803D4EC(struct BossEnemy *enemy, struct Boss3C004 *data);
void Sub_0803D540(struct BossEnemy *enemy);
void Sub_0803D56C(struct BossEnemy *enemy);
struct Boss3C004 *Sub_0803D578(struct BossEnemy *enemy);
void Sub_0803D57C(void);
void Sub_0803D594(void);
void Sub_0803D5AC(struct Boss3C004 *data, struct MapOffset *out);
void Sub_0803D5C8(struct BossEnemy *enemy, struct Boss3C004 *data);
void Sub_0803D61C(struct Boss3C004 *data);
void Sub_0803D674(struct Boss3C004 *data, s32 arg1, s32 arg2);
void Sub_0803D770(struct Boss3C004 *data);
void Sub_0803D79C(struct Boss3C004 *data);
void Sub_0803D7B8(struct Boss3C004 *data);
void Sub_0803D7D4(struct Boss3C004 *data, s32 val);
void Sub_0803D7D8(struct Boss3C004 *data, s32 val);
void Sub_0803D7DC(struct Boss3C004 *data, s32 val);
s32 Sub_0803D7E0(struct Boss3C004 *data);
s32 Sub_0803D7E4(s32 vel);
s32 Sub_0803D7FC(s32 vel);
s32 Sub_0803D80C(struct BossEnemy *enemy, struct Boss3C004 *data);
void Sub_0803D8DC(struct Boss3C004 *data, s32 force);
void Sub_0803D968(struct Boss3C004 *data);
void Sub_0803D9C4(struct Boss3C004 *data, s32 *timer, s32 val, s32 flip, s32 limit);
void Sub_0803DA00(struct Boss3C004 *data, s32 *timer, s32 val, s32 limit, s32 flip, s32 force);
void Sub_0803DA24(struct Boss3C004 *data);
void Sub_0803DA44(struct Boss3C004 *data, s32 *timer, s32 val, s32 limit);
void Sub_0803DA70(struct Boss3C004 *data, s32 *timer, s32 val, s32 limit);
s32 Sub_0803DAA4(struct Boss3C004 *data, s32 idx);
s32 Sub_0803DAB0(struct Boss3C004 *data, s32 count);
s32 Sub_0803DAD4(struct Boss3C004 *data, s32 count);
void Sub_0803DAFC(struct BossEnemy *enemy, s32 val);
s32 Sub_0803DB0C(struct BossEnemy *enemy);
s32 Sub_0803DB24(struct Boss3C004 *data);
void Sub_0803DB38(struct Boss3C004 *data);
void Sub_0803DC90(struct Boss3C004 *data);
void Sub_0803DCC4(struct Boss3C004 *data);
void Sub_0803DCE0(void);
void Sub_0803DCFC(struct MapOffset *pos);
void Sub_0803DD24(void);
void Sub_0803DD30(const void *src, s32 x, s32 y, s32 width, s32 height);
void Sub_0803DD64(struct Boss3C004 *data, s16 x, s16 y);
void Sub_0803DD80(struct Boss3C004 *data, struct MapOffset *out);
void Sub_0803DDC4(struct Boss3C004 *data, struct MapOffset *out);
void Sub_0803DE10(struct Boss3C004 *data, struct MapOffset *pos, struct MapRect *out);
void Sub_0803DE40(struct Boss3C004 *data, struct MapRect *out);
void Sub_0803DE84(struct MapOffset *pos, struct MapRect *rect);
s32 Sub_0803DE98(struct MapRect *a, struct MapRect *b);
void Sub_0803DEE4(struct MapRect *a, struct MapRect *b);
void Sub_0803DF28(s32 level);
void Sub_0803DF70(struct Boss3C004 *data);
void Sub_0803E018(struct Boss3C004 *data);
void Sub_0803E044(struct Boss3C004 *data);
void Sub_0803E074(struct Boss3C004 *data);
void Sub_0803E0EC(struct Boss3C004 *data, s32 animId);
void Sub_0803E1B4(struct Boss3C004 *data);
const struct MapOffset *Sub_0803E1FC(struct Boss3C004 *data);
const struct MapOffset *Sub_0803E234(struct Boss3C004 *data);
void Sub_0803E26C(struct Boss3C004 *data);
struct SpriteObj *Sub_0803E2A8(s32 kind, s32 idx);
void Sub_0803E344(struct Boss3C004 *data);
void Sub_0803E388(struct Boss3C004 *data);
void Sub_0803E3DC(struct Boss3C004 *data);
void Sub_0803E47C(struct Boss3C004 *data, s32 animId);
void Sub_0803E5B0(struct Boss3C004 *data);
void Sub_0803E670(struct Boss3C004 *data);
void Sub_0803E6BC(struct Boss3C004 *data, s32 kind, s32 idx);
void Sub_0803E7D4(struct Boss3C004 *data, s32 kind, s32 idx, struct MapOffset *vel, struct MapOffset *maxVel);
void Sub_0803E8CC(struct BossEnemy *enemy, struct Boss3C004 *data);

#endif // GUARD_ENGINE_3C004_H
