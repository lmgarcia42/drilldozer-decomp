#ifndef GUARD_ENGINE_8A790_H
#define GUARD_ENGINE_8A790_H

#include "engine_42000.h"

// Second half of the boss of map 0x4D (poses of its two hands, the palette
// pulse, the scenes around the fight), its punch and its missiles.

#define HAND_COUNT        2
#define ARM_JOINT_COUNT   3

#define PUNCH_BLOCK_COUNT 12

// Joints of both arms. The first one is the hand.
struct BossArms
{
    /* 0x00 */ u16 unk00[2];
    /* 0x04 */ s16 x[HAND_COUNT][ARM_JOINT_COUNT];
    /* 0x10 */ s16 y[HAND_COUNT][ARM_JOINT_COUNT];
    /* 0x1C */ s16 unk1C[3];
    /* 0x22 */ s16 swing;
    /* 0x24 */ s16 angle[HAND_COUNT][ARM_JOINT_COUNT];
    /* 0x30 */ s16 targetAngle[HAND_COUNT][ARM_JOINT_COUNT];
};

struct BossSprites
{
    /* 0x00 */ struct SpriteObj *unk00[4];
    /* 0x10 */ struct SpriteObj *arm;
};

// Boss.pose
enum
{
    HAND_POSE_IDLE,
    HAND_POSE_1,
    HAND_POSE_2,
    HAND_POSE_3,
    HAND_POSE_4,
    HAND_POSE_5,
    HAND_POSE_6,
    HAND_POSE_7,
    HAND_POSE_8,
    HAND_POSE_9,
    HAND_POSE_RESET,
    HAND_POSE_WAIT,
    HAND_POSE_HOLD
};

struct Boss
{
    /* 0x00 */ struct BossSprites *sprites;
    /* 0x04 */ u8 unk04[0xC];
    /* 0x10 */ struct BossArms *arms;
    /* 0x14 */ u8 handMoving[HAND_COUNT];
    /* 0x16 */ u8 handSpeed[HAND_COUNT];
    /* 0x18 */ u8 unk18[4];
    /* 0x1C */ u8 pose;
    /* 0x1D */ u8 poseStep;
    /* 0x1E */ u8 radius;
    /* 0x20 */ s16 handX[HAND_COUNT];
    /* 0x24 */ s16 handY[HAND_COUNT];
    /* 0x28 */ s16 offsetX[HAND_COUNT];
    /* 0x2C */ s16 offsetY[HAND_COUNT];
    /* 0x30 */ s16 handAngle[HAND_COUNT];
    /* 0x34 */ u8 phase;
    /* 0x35 */ u8 unk35[3];
    /* 0x38 */ s16 x;                           // as drawn
    /* 0x3A */ s16 y;
    /* 0x3C */ s16 tilt;                        // 8.8
    /* 0x3E */ u8 unk3E[4];
    /* 0x42 */ s8 shakeX;
    /* 0x43 */ s8 shakeY;
    /* 0x44 */ u8 unk44;
    /* 0x45 */ u8 face;
    /* 0x46 */ u8 shownFace;
    /* 0x47 */ u8 unk47[6];
    /* 0x4D */ u8 smokeTimer;
    /* 0x4E */ u8 ready;
    /* 0x4F */ u8 deathStep;
    /* 0x50 */ u8 unk50[4];
    /* 0x54 */ u8 armState;
    /* 0x55 */ u8 unk55;
    /* 0x56 */ u8 poseTimer;
    /* 0x57 */ u8 pulseDown;
    /* 0x58 */ u8 pulseIndex;
    /* 0x59 */ u8 pulseTimer;
    /* 0x5A */ u8 blink;
    /* 0x5B */ s8 blinkTimer;
    /* 0x5C */ s8 blinkLevel;
    /* 0x5D */ s8 blinkStep;
};

// Task that plays one of the scenes of gUnk_083B22A0
struct BossScene
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ s32 scene;
    /* 0x8 */ s32 step;
    /* 0xC */ u16 timer;
};

// Punch that extends block by block
struct BossPunch
{
    /* 0x00 */ struct SpriteObj *fist;
    /* 0x04 */ struct SpriteObj *blocks[PUNCH_BLOCK_COUNT];
    /* 0x34 */ struct Enemy *boss;
    /* 0x38 */ u8 blockTimers[PUNCH_BLOCK_COUNT];
    /* 0x44 */ u8 step;
    /* 0x45 */ u8 timer;
    /* 0x46 */ u8 blockCount;
    /* 0x47 */ u8 fistHidden;
};

struct BossMissile
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ u16 rotation;
    /* 0x6 */ u8 index;
    /* 0x7 */ u8 step;
    /* 0x8 */ u8 timer;
    /* 0x9 */ u8 unk9[2];
    /* 0xB */ u8 angle;
};

extern const struct EnemyClass gUnk_08233590;               // 0x08233590 (punch)
extern const struct EnemyClass gUnk_082335CC;               // 0x082335CC (missile)
extern const u8 gUnk_0839ED28[];                            // 0x0839ED28
extern const u8 gUnk_083A1528[][0x800];                     // 0x083A1528 (faces)
extern const u16 gUnk_083A5528[];                           // 0x083A5528
extern const u8 gUnk_083A5588[];                            // 0x083A5588
extern const u8 gUnk_083A5988[];                            // 0x083A5988
extern const u8 gUnk_083A9988[];                            // 0x083A9988
extern const u8 gUnk_083A9D88[];                            // 0x083A9D88
extern const u16 gUnk_083AD994[];                           // 0x083AD994 (pulsing color)
extern const u8 gUnk_083ADA08[5];                           // 0x083ADA08 (frames per color)
extern s32 (*const gUnk_083B22A0[])(struct BossScene *scene); // 0x083B22A0
extern const struct AnimCmd *const gUnk_083B22E8[5];        // 0x083B22E8 (punch)
extern const struct AnimCmd *const gUnk_083B2308[1];        // 0x083B2308 (missile)

void Sub_0808A790(struct Boss *boss);
void Sub_0808AC64(struct Enemy *enemy, s16 x, s16 y);
void Sub_0808ACB0(struct Enemy *enemy, s16 x, s16 y, u8 clockwise, u8 index);
void Sub_0808AD10(struct Enemy *enemy);
void Sub_0808AD3C(struct Enemy *enemy);
void Sub_0808ADE8(struct GameState *gs, u8 parts);
s32 Sub_0808AEFC(struct BossScene *scene);
s32 Sub_0808AF74(struct BossScene *scene);
void Sub_0808B034(struct Task *task, struct BossScene *scene);
void Sub_0808B064(void);
void Sub_0808B068(struct Enemy *enemy);
void Sub_0808B3F0(struct Enemy *enemy);
void Sub_0808B3FC(struct Enemy *enemy);
void Sub_0808B440(struct Enemy *enemy);
void Sub_0808B45C(struct Enemy *enemy);
u32 Sub_0808B678(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_0808B680(struct Enemy *enemy);
void Sub_0808B698(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0808B770(struct Enemy *enemy);
void Sub_0808BAF0(struct Enemy *enemy);
void Sub_0808BB10(struct Enemy *enemy);
void Sub_0808BB1C(struct Enemy *enemy);
u32 Sub_0808BBA4(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_0808BBB4(struct Enemy *enemy);
void Sub_0808BBD8(struct Enemy *enemy, struct SpriteObj *sprite);

#endif // GUARD_ENGINE_8A790_H
