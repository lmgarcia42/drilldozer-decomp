#ifndef GUARD_ENGINE_3FA38_H
#define GUARD_ENGINE_3FA38_H

#include "engine_3e97c.h"

struct BossProjStep
{
    /* 0x00 */ s32 cmd;
    /* 0x04 */ s32 limit;
};

struct BossProjDataFull
{
    /* 0x00 */ s32 state;
    /* 0x04 */ s32 unk04;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 scriptIdx;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 dir;
    /* 0x1C */ s32 dead;
    /* 0x20 */ s32 destroyFlag;
    /* 0x24 */ s32 savedHidden;
    /* 0x28 */ s32 savedPriority;
    /* 0x2C */ s32 sfxTimer;
    /* 0x30 */ s32 timer0;
    /* 0x34 */ s32 timer1;
    /* 0x38 */ s32 timer2;
    /* 0x3C */ u8 unk3C[0x18];
    /* 0x54 */ union Fixed velX;
    /* 0x58 */ union Fixed velY;
    /* 0x5C */ struct Room *room;
    /* 0x60 */ struct BossEnemy *self;
    /* 0x64 */ struct BossEnemy *owner;
    /* 0x68 */ struct Boss3C004 *bossData;
    /* 0x6C */ struct SpriteObj *sprite;
    /* 0x70 */ struct SpriteAnimState savedAnim;
    /* 0x78 */ const struct AnimOffsetCmd *anim;
    /* 0x7C */ const struct BossProjStep *script;
};

struct BossPalFadeData
{
    /* 0x00 */ s32 level;
    /* 0x04 */ s32 step;
    /* 0x08 */ s32 timer;
};

struct BossRiderData
{
    /* 0x00 */ s32 active;
    /* 0x04 */ s32 attached;
    /* 0x08 */ struct Room *room;
    /* 0x0C */ struct BossEnemy *self;
    /* 0x10 */ struct BossEnemy *owner;
    /* 0x14 */ struct Boss3C004 *bossData;
};

struct BossFxObj
{
    /* 0x00 */ u8 unk00[0x10];
    /* 0x10 */ s32 x;
    /* 0x14 */ s32 y;
};

struct BossFxData
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct SpriteAnimState savedAnim;
    /* 0x0C */ const struct AnimCmd *anim;
};

struct BossPartLaunchEntry
{
    /* 0x00 */ s32 kind;
    /* 0x04 */ s32 idx;
};

typedef s32 (*BossProjStateFunc)(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);

extern const struct BossPartLaunchEntry gUnk_082B92F4[];
extern const struct MapOffset gUnk_082B9324[];
extern const struct MapOffset gUnk_082B933C[];
extern const s32 gUnk_082B95BC[];
extern const struct BossProjStep *const gUnk_082B9688[];
extern const s32 gUnk_082B9694[];
extern const BossProjStateFunc gUnk_082B96A8[];
extern const struct SpriteTemplate gUnk_082B9710;
extern const struct AnimCmd gUnk_082B9714[];
extern const struct MapOffset gUnk_082B9730[];
extern const struct SpriteTemplate gUnk_082BABA8;
extern const struct SpriteFrameTiles gUnk_082BABAC[];
extern const struct AnimOffsetCmd gUnk_082BABCC[];
extern const struct AnimOffsetCmd gUnk_082BABF4[];
extern const struct AnimOffsetCmd gUnk_082BAC3C[];
extern const struct AnimOffsetCmd gUnk_082BAC64[];
extern const struct AnimOffsetCmd gUnk_082BAC74[];
extern const void *const gUnk_082BAD6C;
extern const struct AnimCmd gUnk_082BADEC[];
extern const void *const gUnk_082BADF4;

void Sub_0803FA38(struct BossEnemy *enemy);
void Sub_0803FA88(struct BossEnemy *enemy);
s32 Sub_0803FAAC(struct BossEnemy *enemy, struct BossArmCollision *col);
s32 Sub_0803FB14(struct BossEnemy *enemy);
void Sub_0803FB94(struct BossEnemy *enemy);
void Sub_0803FBC4(struct BossEnemy *enemy);
void Sub_0803FC0C(struct BossEnemy *enemy);
s32 Sub_0803FC64(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_0803FC88(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_0803FCC4(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_0803FCD8(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_0803FD38(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_0803FDC4(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_0803FDF0(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_0803FE30(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_0803FF04(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_0803FF5C(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_0803FFA0(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_0803FFC4(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_0803FFE4(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_08040044(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_08040074(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
s32 Sub_080400F4(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite);
void Sub_08040158(struct BossEnemy *enemy);
struct BossProjDataFull *Sub_08040168(struct BossEnemy *enemy);
void Sub_0804016C(struct BossEnemy *enemy);
void Sub_08040170(struct BossEnemy *proj, struct BossEnemy *owner);
void Sub_0804018C(struct BossProjDataFull *data, u8 paletteNum);
void Sub_08040218(struct BossEnemy *enemy);
void Sub_08040250(struct BossProjDataFull *data, const struct AnimOffsetCmd *anim);
void Sub_08040260(struct BossProjDataFull *data, s32 val);
void Sub_08040270(s32 level);
s32 Sub_080402C0(void *arg0, struct BossPalFadeData *fade);
void Sub_080402CC(void *arg0, struct BossPalFadeData *fade);
void Sub_080402D8(void *arg0, struct BossPalFadeData *fade);
void Sub_08040308(struct BossEnemy *enemy, struct BossProjDataFull *data);
void Sub_08040314(struct BossEnemy *owner, struct Boss3C004 *bossData);
void Sub_08040350(struct BossEnemy *enemy);
void Sub_0804035C(struct BossEnemy *enemy);
void Sub_08040368(struct BossEnemy *enemy);
s32 Sub_080403E0(struct BossEnemy *enemy, struct BossHitFlags *flags);
void Sub_08040420(struct BossEnemy *enemy);
void Sub_08040438(struct BossEnemy *enemy);
struct BossRiderData *Sub_08040444(struct BossEnemy *enemy);
void Sub_08040448(struct BossEnemy *enemy, s32 active);
s32 Sub_08040478(struct BossEnemy *enemy);
struct SpriteObj *Sub_08040484(s16 x, s16 y, s32 unused);
void Sub_080404C0(struct BossEnemy *enemy);
void Sub_080404E8(struct BossEnemy *enemy);
void Sub_08040504(struct BossEnemy *enemy);
void Sub_08040528(struct BossEnemy *enemy);
void Sub_08040570(struct BossEnemy *enemy);
s32 Sub_080405DC(struct BossFxObj *obj, struct BossFxData *data);
void Sub_08040628(struct BossFxObj *obj, struct BossFxData *data);
void Sub_08040634(struct BossFxObj *obj, struct BossFxData *data);
void Sub_0804064C(struct BossFxObj *obj, struct BossFxData *data);
void Sub_080406A4(struct BossFxObj *obj, struct BossFxData *data);
void Sub_080406C0(struct Room *room, struct SpriteObj *sprite, s32 w, s32 h);
void Sub_08040744(struct Room *room, s32 x, s32 y, s32 unused);
void Sub_08040764(void);
void Sub_08040780(struct Room *room, struct MapOffset *pos, s32 *timer, s32 count);
void Sub_080407F4(struct Room *room, struct MapOffset *pos, s32 *timer1, s32 *timer2);
void Sub_0804086C(struct Boss3C004 *data);

#endif // GUARD_ENGINE_3FA38_H
