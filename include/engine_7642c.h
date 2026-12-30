#ifndef GUARD_ENGINE_7642C_H
#define GUARD_ENGINE_7642C_H

#include "engine_42000.h"

// Flying enemy that chases the player once they are close, and is knocked
// back by the drill (type 157).

#define DIR_UP                 0
#define DIR_DOWN               1
#define DIR_LEFT               2
#define DIR_RIGHT              3

// Index of gUnk_083634B0, in ENEMY_PHASE
enum ChaserPhase
{
    CHASER_START,
    CHASER_WATCH,
    CHASER_CHASE,
    CHASER_HIT_START,
    CHASER_KNOCKED_BACK,
    CHASER_STUNNED,
    CHASER_RECOIL_START,        // after touching the player
    CHASER_RECOIL,
    CHASER_RECOIL_WAIT,
    CHASER_DYING,
    CHASER_DEAD
};

// Work area of the chaser (type 157)
struct EnemyChaser
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ u8 drilled:1;            // in this frame
    /* 0x05 */ s8 hitDir;
    /* 0x06 */ u16 savedMatrixNum;
    /* 0x08 */ u16 angle;               // to the player
    /* 0x0A */ u8 unk0A[2];
    /* 0x0C */ s16 xScale;
    /* 0x0E */ s16 yScale;
    /* 0x10 */ u16 rotation;
    /* 0x12 */ u8 unk12[0xA];
    /* 0x1C */ struct EnemyVec speed;
    /* 0x24 */ struct SpriteAnimState savedAnim;
    /* 0x2C */ struct SpriteAffineState savedAffine;
};

struct ChaserPhaseInfo
{
    /* 0x0 */ bool32 (*update)(struct Enemy *enemy, struct EnemyChaser *chaser);   // FALSE when the enemy is gone
    /* 0x4 */ u8 anims[2];              // player to the left, to the right
    /* 0x8 */ s32 unk8;
};

extern const u8 gUnk_083634A4[];                            // 0x083634A4 (knockback speed by time left)
extern const struct ChaserPhaseInfo gUnk_083634B0[];        // 0x083634B0
extern const struct AnimCmd *const gUnk_08363DB4[];         // 0x08363DB4
extern const struct AffineAnimCmd *const gUnk_08363DEC[];   // 0x08363DEC

bool32 Sub_0807642C(struct Enemy *enemy, struct EnemyChaser *chaser);
bool32 Sub_08076438(struct Enemy *enemy, struct EnemyChaser *chaser);
bool32 Sub_0807649C(struct Enemy *enemy, struct EnemyChaser *chaser);
bool32 Sub_08076520(struct Enemy *enemy, struct EnemyChaser *chaser);
bool32 Sub_08076598(struct Enemy *enemy, struct EnemyChaser *chaser);
bool32 Sub_0807667C(struct Enemy *enemy, struct EnemyChaser *chaser);
bool32 Sub_080766D0(struct Enemy *enemy, struct EnemyChaser *chaser);
bool32 Sub_08076754(struct Enemy *enemy, struct EnemyChaser *chaser);
bool32 Sub_0807681C(struct Enemy *enemy, struct EnemyChaser *chaser);
bool32 Sub_08076870(struct Enemy *enemy, struct EnemyChaser *chaser);
bool32 Sub_0807687C(struct Enemy *enemy, struct EnemyChaser *chaser);
bool32 Sub_08076894(struct MapOffset from, struct MapOffset to, struct EnemyVec *velocity, float speed, s16 range);
s32 Sub_0807697C(struct MapOffset from, struct MapOffset to);
s32 Sub_080769A8(struct MapOffset from, struct MapOffset to);
bool32 Sub_08076A58(struct Enemy *enemy);
void Sub_08076A88(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08076BAC(struct Enemy *enemy);
void Sub_08076D88(struct Enemy *enemy);
u32 Sub_08076DA8(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08076DD0(struct Enemy *enemy, struct DrillHit *hit);
void Sub_08076F34(struct Enemy *enemy);
void Sub_08076F70(struct Enemy *enemy);

#endif // GUARD_ENGINE_7642C_H
