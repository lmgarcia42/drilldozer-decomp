#ifndef GUARD_ENGINE_50794_H
#define GUARD_ENGINE_50794_H

#include "engine_4e038.h"

// The boss walking on two legs (enemy type 126) and its two extending arms
// (type 127). After losing its shell (form 1) it fights on without the arms.

#define ENEMY_TYPE_BOSS       126
#define ENEMY_TYPE_BOSS_ARM   127

#define BOSS_SPRITE_COUNT     10
#define BOSS_ARM_COUNT        2

// Returned by the state functions in place of the next state
#define BOSS_STAY             21
#define BOSS_REMOVE           22
#define ARM_STAY              10
#define ARM_REMOVE            11

#define BOSS_FORM_SHELL       0
#define BOSS_FORM_BARE        1

// EnemyBoss.armState
#define BOSS_ARM_LOST         2

struct BossState
{
    /* 0x0 */ s32 (*func)();
    /* 0x4 */ u8 kind;
    /* 0x5 */ u8 flag;                          // boss: stays vulnerable, arm: accepts commands
};

// What the arms do after an attack
struct BossAttack
{
    /* 0x0 */ u8 command;
    /* 0x2 */ u16 delay;
};

// Work area of the boss (type 126)
struct EnemyBoss
{
    /* 0x00 */ struct SpriteAnimState *savedAnims; // [12]
    /* 0x04 */ struct SpriteObj *sprites[BOSS_SPRITE_COUNT];
    /* 0x2C */ struct SpriteObj *effect;
    /* 0x30 */ struct SpriteObj *shellEffect;
    /* 0x34 */ struct Enemy *arms[BOSS_ARM_COUNT];
    /* 0x3C */ u8 unk3C[4];
    /* 0x40 */ struct MapRect headRect;
    /* 0x48 */ struct MapOffset posRight;
    /* 0x4C */ struct MapOffset posLeft;
    /* 0x50 */ struct MapOffset target;
    /* 0x54 */ s32 speedY;
    /* 0x58 */ s16 floorY;
    /* 0x5A */ u8 unk5A;
    /* 0x5B */ u8 form;                         // BOSS_FORM_*
    /* 0x5C */ u8 stateKind;
    /* 0x5D */ u8 animDone:1;
               u8 vulnerable:1;
               u8 walkRight:1;
               u8 armState:2;
               u8 beaten:1;
               u8 noGlow:1;
               u8 finished:1;
    /* 0x5E */ u8 waiting;
    /* 0x5F */ s8 side;                         // 2: right, 3: left
    /* 0x60 */ u8 skipIntro;
    /* 0x61 */ u8 armHit;
    /* 0x62 */ s8 shake;
    /* 0x63 */ u8 landing;
    /* 0x64 */ u8 bounces;
    /* 0x65 */ u8 gaugeId;
    /* 0x66 */ u8 unk66[2];
    /* 0x68 */ s16 startHitPoints;
    /* 0x6A */ u8 flash;
    /* 0x6C */ u16 angle;                       // 8.8
    /* 0x6E */ s16 distance;
    /* 0x70 */ u8 armPriorities[2];
    /* 0x72 */ u8 unk72;
    /* 0x73 */ u8 stepTimer;
    /* 0x74 */ u8 leaveTimer;
    /* 0x75 */ s8 glowStep;
    /* 0x76 */ s8 glowLevel;
    /* 0x77 */ s8 glowTimer;
    /* 0x78 */ u8 effectActive;
    /* 0x79 */ u8 effectAnim;
    /* 0x7A */ u8 effectHidden;
    /* 0x7B */ u8 shellEffectHidden;
};

// Work area of an arm (type 127)
struct BossArm
{
    /* 0x00 */ struct Enemy *boss;
    /* 0x04 */ struct SpriteObj *sprites[2];
    /* 0x0C */ struct MapOffset pos;
    /* 0x10 */ u8 unk10[4];
    /* 0x14 */ struct EnemyVec fixedPos;
    /* 0x1C */ u8 unk1C[0x18];
    /* 0x34 */ s32 speedX;
    /* 0x38 */ s32 speedY;
    /* 0x3C */ u8 unk3C[0xA];
    /* 0x46 */ u8 command;
    /* 0x47 */ u8 state;
    /* 0x48 */ u8 ready:1;
               u8 unk48_1:1;
               u8 holding:2;
               u8 recolor:1;
               u8 unk48_5:3;
    /* 0x49 */ u8 unk49[7];
    /* 0x50 */ u16 angle;                       // 8.8
    /* 0x52 */ u8 unk52[2];
    /* 0x54 */ struct MapOffset origin;
    /* 0x58 */ s16 unk58;
    /* 0x5A */ s16 unk5A;
    /* 0x5C */ u8 unk5C[8];
    /* 0x64 */ void *segments;                  // 0xBC bytes
    /* 0x68 */ struct SpriteAnimState savedAnims[2];
};

extern const struct BossAttack gUnk_082F4484[];             // 0x082F4484
extern const u8 gUnk_082F44A4[];                            // 0x082F44A4 (number of attacks per health level)
extern const struct MapRect gUnk_082F44A8;                  // 0x082F44A8 (body, first form)
extern const struct MapRect gUnk_082F44B0;                  // 0x082F44B0 (head)
extern const struct MapRect gUnk_082F44B8;                  // 0x082F44B8 (body, second form)
extern const struct MapRect gUnk_082F44C0;                  // 0x082F44C0
extern const struct MapRect gUnk_082F44C8;                  // 0x082F44C8
extern const struct EnemyBounce gUnk_082F44D0;              // 0x082F44D0
extern const struct EnemyBounce gUnk_082F44EC;              // 0x082F44EC
extern const struct EnemyBounce gUnk_082F4508;              // 0x082F4508
extern const u8 gUnk_082F4524[BOSS_SPRITE_COUNT];           // 0x082F4524 (sprite priorities)
extern const u16 gUnk_082F4530[BOSS_SPRITE_COUNT];          // 0x082F4530 (sprite palettes)
extern const u8 gUnk_082F4544[BOSS_SPRITE_COUNT];           // 0x082F4544 (sprite sizes)
extern const u8 gUnk_083009D0[];                            // 0x083009D0
extern const struct SpriteFrameTiles gUnk_08301F90[];       // 0x08301F90
extern const struct SpriteFrameTiles gUnk_08302010[];       // 0x08302010
extern const struct SpriteFrameTiles *const gUnk_08302020[BOSS_SPRITE_COUNT]; // 0x08302020
extern const struct AnimOffsetCmd gUnk_08302048[BOSS_SPRITE_COUNT][2]; // 0x08302048
extern const struct AnimOffsetCmd gUnk_083020F8[BOSS_SPRITE_COUNT][3]; // 0x083020F8
extern const struct AnimOffsetCmd gUnk_08302200[BOSS_SPRITE_COUNT][7]; // 0x08302200
extern const struct AnimOffsetCmd gUnk_08302468[BOSS_SPRITE_COUNT][7]; // 0x08302468
extern const struct AnimOffsetCmd gUnk_083026D0[BOSS_SPRITE_COUNT][4]; // 0x083026D0
extern const struct AnimOffsetCmd gUnk_08302830[BOSS_SPRITE_COUNT][8]; // 0x08302830
extern const struct AnimOffsetCmd gUnk_08302AF0[BOSS_SPRITE_COUNT][9]; // 0x08302AF0
extern const struct AnimOffsetCmd gUnk_08302E08[BOSS_SPRITE_COUNT][7]; // 0x08302E08
extern const struct AnimOffsetCmd gUnk_08303070[BOSS_SPRITE_COUNT][6]; // 0x08303070
extern const struct AnimOffsetCmd gUnk_08303280[BOSS_SPRITE_COUNT][7]; // 0x08303280
extern const struct AnimOffsetCmd gUnk_083034E8[BOSS_SPRITE_COUNT][3]; // 0x083034E8
extern const struct AnimOffsetCmd gUnk_083035F0[BOSS_SPRITE_COUNT][4]; // 0x083035F0
extern const struct AnimOffsetCmd gUnk_08303750[BOSS_SPRITE_COUNT][2]; // 0x08303750
extern const struct AnimOffsetCmd gUnk_08303800[BOSS_SPRITE_COUNT][3]; // 0x08303800
extern const struct AnimOffsetCmd gUnk_08303908[BOSS_SPRITE_COUNT][3]; // 0x08303908
extern const struct AnimOffsetCmd gUnk_08303A10[BOSS_SPRITE_COUNT][3]; // 0x08303A10
extern const struct AnimOffsetCmd gUnk_08303B18[BOSS_SPRITE_COUNT][5]; // 0x08303B18
extern const struct AnimOffsetCmd gUnk_08303CD0[BOSS_SPRITE_COUNT][5]; // 0x08303CD0
extern const struct AnimOffsetCmd gUnk_08303E60[BOSS_SPRITE_COUNT][5]; // 0x08303E60
extern const struct AnimOffsetCmd gUnk_08303FF0[BOSS_SPRITE_COUNT][5]; // 0x08303FF0
extern const struct AnimOffsetCmd gUnk_08304180[BOSS_SPRITE_COUNT][7]; // 0x08304180
extern const struct AnimOffsetCmd gUnk_083043B0[BOSS_SPRITE_COUNT][4]; // 0x083043B0
extern const struct AnimOffsetCmd gUnk_0830458C[];          // 0x0830458C
extern const struct AnimOffsetCmd *const gUnk_0830460C[];   // 0x0830460C (effect animations)
extern const struct BossState gUnk_08304620[];              // 0x08304620
extern const struct MapOffset gUnk_083046C8[];              // 0x083046C8 (explosions)
extern const s8 gUnk_083046E4[];                            // 0x083046E4
extern const struct BossState gUnk_08304710[];              // 0x08304710

// Boss (type 126)
void Sub_08050794(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08050810(struct Enemy *enemy);
void Sub_080508C0(struct Enemy *enemy);
void Sub_080508FC(struct Enemy *enemy);
void Sub_08050950(struct Enemy *enemy);
u32 Sub_080509C8(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08050A1C(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_08050B50(struct Enemy *enemy, struct DrillHit *hit);
s32 Sub_08050C40(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_08050D50(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_08050EE8(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_08051058(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_08051194(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_080514A0(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_08051680(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_0805178C(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_08051874(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_080518F4(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_08051A28(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_08051BDC(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_08051E8C(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_08051EE4(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_08052074(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_080520B4(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_08052208(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_080522D0(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_08052470(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_080524B4(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_08052784(struct Enemy *enemy, struct EnemyBoss *boss);
void Sub_08052788(struct Enemy *enemy, struct EnemyBoss *boss, u32 start);
void Sub_08052930(struct Enemy *enemy, struct EnemyBoss *boss);
void Sub_08052980(struct Enemy *enemy, struct EnemyBoss *boss);
void Sub_080529A4(struct Enemy *enemy, struct EnemyBoss *boss, s32 anim);
void Sub_080529E4(struct Enemy *enemy, struct EnemyBoss *boss, s32 anim);
u8 Sub_08052A20(struct Enemy *enemy, struct EnemyBoss *boss, s32 redraw);
void Sub_08053180(struct Enemy *enemy, struct EnemyBoss *boss);
void Sub_08053290(struct Enemy *enemy, struct EnemyBoss *boss, s32 redraw);
void Sub_08053398(struct Enemy *enemy, struct EnemyBoss *boss);
void Sub_080533DC(struct Enemy *enemy, struct EnemyBoss *boss);
bool32 Sub_08053524(struct Enemy *enemy, struct EnemyBoss *boss);
s32 Sub_0805353C(struct Enemy *enemy, struct EnemyBoss *boss, s32 backwards);
bool32 Sub_080535AC(struct Enemy *enemy, struct EnemyBoss *boss, s32 command);
s32 Sub_080536E8(struct Enemy *enemy, struct EnemyBoss *boss);
const struct BossAttack *Sub_08053758(s32 index);
void Sub_08053764(struct Enemy *enemy, struct EnemyBoss *boss);
void Sub_08053798(struct Enemy *enemy, struct EnemyBoss *boss, s32 state);

// Arms (type 127)
void Sub_080537B0(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08053800(struct Enemy *enemy);
void Sub_080538D0(struct Enemy *enemy);
void Sub_08053928(struct Enemy *enemy);
void Sub_0805396C(struct Enemy *enemy);
u32 Sub_080539DC(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08053A74(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_08053AD0(struct Enemy *enemy);
s32 Sub_08053B34(struct Enemy *enemy, struct BossArm *arm);
s32 Sub_08053B6C(struct Enemy *enemy, struct BossArm *arm);
s32 Sub_08053B7C(struct Enemy *enemy, struct BossArm *arm);
s32 Sub_08053C98(struct Enemy *enemy, struct BossArm *arm);
s32 Sub_08053E4C(struct Enemy *enemy, struct BossArm *arm);

#endif // GUARD_ENGINE_50794_H
