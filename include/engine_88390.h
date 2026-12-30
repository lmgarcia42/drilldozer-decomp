#ifndef GUARD_ENGINE_88390_H
#define GUARD_ENGINE_88390_H

#include "engine_42000.h"

// Boss made of ten sprites hung from two jointed limbs

#define BOSS_SPRITE_COUNT   10
#define BOSS_SIDE_COUNT     2
#define BOSS_JOINT_COUNT    3

struct BossSprites
{
    /* 0x00 */ struct Sprite *sprites[BOSS_SPRITE_COUNT];
    /* 0x28 */ u8 unk28[4];
    /* 0x2C */ struct Task *task;
    /* 0x30 */ void *unk30;
    /* 0x34 */ u16 offsetX[BOSS_SIDE_COUNT];
    /* 0x38 */ u16 offsetY[BOSS_SIDE_COUNT];
};

struct BossJoints
{
    /* 0x00 */ s16 x[BOSS_SIDE_COUNT][BOSS_JOINT_COUNT];
    /* 0x0C */ s16 y[BOSS_SIDE_COUNT][BOSS_JOINT_COUNT];
    /* 0x18 */ s16 angle[BOSS_SIDE_COUNT][BOSS_JOINT_COUNT];
    /* 0x24 */ s16 unk24[BOSS_SIDE_COUNT][BOSS_JOINT_COUNT];
    /* 0x30 */ s16 unk30[BOSS_SIDE_COUNT][BOSS_JOINT_COUNT];
};

// lives in the free space of struct Enemy
struct BossWork
{
    /* 0x00 */ struct BossSprites *sprites;
    /* 0x04 */ struct Enemy *unk04;
    /* 0x08 */ struct Enemy *unk08;
    /* 0x0C */ struct Enemy *child;
    /* 0x10 */ struct BossJoints *joints;
    /* 0x14 */ u8 moves[BOSS_SIDE_COUNT];
    /* 0x16 */ u8 jointStep[BOSS_SIDE_COUNT];
    /* 0x18 */ u8 matrices[4];
    /* 0x1C */ u8 pose;
    /* 0x1D */ u8 poseStep;
    /* 0x1E */ u8 unk1E[2];
    /* 0x20 */ s16 targetX[BOSS_SIDE_COUNT];
    /* 0x24 */ s16 targetY[BOSS_SIDE_COUNT];
    /* 0x28 */ u8 unk28[8];
    /* 0x30 */ u16 unk30;
    /* 0x32 */ u16 unk32;
    /* 0x34 */ u8 mode;
    /* 0x35 */ u8 unk35[3];
    /* 0x38 */ u16 x;
    /* 0x3A */ u16 y;
    /* 0x3C */ s16 unk3C;
    /* 0x3E */ u8 unk3E[4];
    /* 0x42 */ u8 unk42;
    /* 0x43 */ u8 unk43;
    /* 0x44 */ u8 timer;
    /* 0x45 */ u8 unk45;
    /* 0x46 */ u8 unk46;
    /* 0x47 */ u8 flags;
    /* 0x48 */ void *unk48;
    /* 0x4C */ u8 unk4C;
    /* 0x4D */ u8 unk4D;
    /* 0x4E */ u8 state;
    /* 0x4F */ u8 step;
    /* 0x50 */ u8 unk50[2];
    /* 0x52 */ s16 unk52;
    /* 0x54 */ u8 anim;
    /* 0x55 */ u8 unk55[5];
    /* 0x5A */ u8 unk5A;
    /* 0x5B */ u8 unk5B[2];
    /* 0x5D */ u8 unk5D;
};

// work area of the parts that belong to the boss
struct BossPartWork
{
    /* 0x00 */ u8 unk00[0xC];
    /* 0x0C */ struct BossWork *boss;
};

#define BOSS_WORK(enemy) ((struct BossWork *)((u8 *)(enemy) + 0x7C))

void Sub_08088390(struct Enemy *enemy);
void Sub_08088530(struct Enemy *enemy);
void Sub_08088574(struct Enemy *enemy);
void Sub_08088590(struct Enemy *enemy);
void Sub_08088620(struct Enemy *enemy);
void Sub_08088650(struct Enemy *enemy);
void Sub_080886E0(struct Enemy *enemy);
void Sub_080886F8(struct Enemy *enemy);
void Sub_08088728(struct Enemy *enemy);
bool32 Sub_0808882C(struct Enemy *enemy, u8 *out);
bool32 Sub_080888B8(struct Enemy *enemy);
void Sub_08088DB0(struct Enemy *enemy, struct BossWork *work);
void Sub_08089178(struct Enemy *enemy, struct BossWork *work);
void Sub_080889B4(struct Enemy *enemy, struct BossWork *work);
void Sub_08088A7C(struct Enemy *enemy, struct BossWork *work);
void Sub_08088B40(struct Enemy *enemy, struct Sprite *sprite, u8 part, u8 joint, u8 side);
void Sub_08088C68(struct Enemy *enemy, struct Sprite *sprite, u8 part, u8 joint, u8 side);

#endif
