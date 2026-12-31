#ifndef GUARD_ENGINE_8738C_H
#define GUARD_ENGINE_8738C_H

#include "engine_88390.h"

// Complete layout of struct BossWork, as used by the modules that run the fight
// itself (0x0808738C, 0x0808810C and 0x080894DC)
struct BossFight
{
    /* 0x00 */ struct BossSprites *sprites;
    /* 0x04 */ struct Enemy *wall;
    /* 0x08 */ struct Enemy *unk08;
    /* 0x0C */ struct Enemy *child;
    /* 0x10 */ struct BossJoints *joints;
    /* 0x14 */ u8 moves[BOSS_SIDE_COUNT];
    /* 0x16 */ u8 jointStep[BOSS_SIDE_COUNT];
    /* 0x18 */ u8 matrices[BOSS_SIDE_COUNT][2];
    /* 0x1C */ u8 pose;
    /* 0x1D */ u8 poseStep;
    /* 0x1E */ u8 unk1E[2];
    /* 0x20 */ s16 targetX[BOSS_SIDE_COUNT];
    /* 0x24 */ s16 targetY[BOSS_SIDE_COUNT];
    /* 0x28 */ u8 unk28[8];
    /* 0x30 */ s16 swing[BOSS_SIDE_COUNT];
    /* 0x34 */ u8 mode;
    /* 0x35 */ u8 patternIndex;
    /* 0x36 */ u8 modeStep;
    /* 0x37 */ u8 floatAngle;
    /* 0x38 */ u16 x;                           // as drawn
    /* 0x3A */ u16 y;
    /* 0x3C */ s16 tilt;                        // 8.8
    /* 0x3E */ u16 goal;                        // position to reach, or a frame count
    /* 0x40 */ s8 speedX;
    /* 0x41 */ s8 speedY;
    /* 0x42 */ s8 shakeX;
    /* 0x43 */ s8 shakeY;
    /* 0x44 */ u8 timer;
    /* 0x45 */ u8 face;
    /* 0x46 */ u8 shownFace;
    /* 0x47 */ u8 flags;
    /* 0x48 */ void *unk48;
    /* 0x4C */ u8 unk4C;
    /* 0x4D */ u8 unk4D;
    /* 0x4E */ u8 state;
    /* 0x4F */ u8 step;
    /* 0x50 */ s16 scale;
    /* 0x52 */ s16 armLength;
    /* 0x54 */ u8 anim;
    /* 0x55 */ u8 nextPose;
    /* 0x56 */ u8 unk56[4];
    /* 0x5A */ u8 unk5A;
    /* 0x5B */ u8 unk5B[2];
    /* 0x5D */ u8 unk5D;
};

#define BOSS_FIGHT(enemy) ((struct BossFight *)((u8 *)(enemy) + 0x7C))

// Position the camera follows during the scenes
#define BOSS_CAMERA(sprites) ((struct MapOffset *)(sprites)->unk28)

void Sub_0808738C(struct Enemy *enemy);
void Sub_0808810C(struct Enemy *enemy);
u8 Sub_080894DC(struct Enemy *enemy, struct BossFight *work);

#endif // GUARD_ENGINE_8738C_H
