#ifndef GUARD_ENGINE_94304_H
#define GUARD_ENGINE_94304_H

#include "engine_93cf0.h"

struct SecurityFlags
{
    u8 alarmActive:1;
    u8 fadeOwner:1;
    u8 unk0_2:6;
    u8 pad[3];
};

struct LaserPatternStep
{
    /* 0x0 */ u8 dist;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u16 speed;
    /* 0x4 */ u8 mode;
    /* 0x5 */ u8 unk5[3];
};

struct LaserPaletteEntry
{
    /* 0x0 */ u16 offset;
    /* 0x2 */ u16 color;
};

struct LaserEmitterWork
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct MapRect detectRect;
    /* 0x0C */ s8 railDir;
    /* 0x0D */ u8 unk0D[3];
    /* 0x10 */ union EnemyCoord travelDist;
    /* 0x14 */ s8 patternId;
    /* 0x15 */ s8 stepIndex;
    /* 0x16 */ u8 alerted;
    /* 0x17 */ u8 unk17;
    /* 0x18 */ u8 isFadeOwner;
    /* 0x19 */ s8 fadeCoeff;
    /* 0x1A */ s8 fadeDir;
    /* 0x1B */ s8 fadeDelay;
    /* 0x1C */ u16 palSlot;
    /* 0x1E */ u8 savedHidden;
    /* 0x20 */ struct SpriteAnimState animState;
};

struct LaserBeamWork
{
    /* 0x00 */ struct SpriteObj *segments[8];
    /* 0x20 */ struct SpriteObj *tipSprite;
    /* 0x24 */ u16 tileNum;
    /* 0x26 */ s16 alarmTimer;
    /* 0x28 */ u8 beamLength;
    /* 0x29 */ u8 animDone;
    /* 0x2A */ u8 tipAnimStep;
    /* 0x2B */ u8 blinkTimer;
    /* 0x2C */ u8 shutterDelay;
    /* 0x2D */ u8 shutterFrame;
    /* 0x2E */ u8 shutterClosed:1;
               u8 shutterOpened:1;
               u8 tripped:1;
               u8 standby:1;
               u8 hiddenBeam:1;
               u8 noTrip:1;
               u8 blinkOff:1;
               u8 disabled:1;
    /* 0x2F */ s8 shutterMode;
    /* 0x30 */ s16 flashTimer;
};

typedef u32 (*LaserEmitterStateFunc)(struct Enemy *enemy, struct LaserEmitterWork *work);
typedef u32 (*LaserBeamStateFunc)(struct Enemy *enemy, struct LaserBeamWork *work);

extern struct SecurityFlags gUnk_02039174;

s16 Sub_08094304(struct HazardBgTask *data);
bool32 Sub_0809438C(struct HazardBgTask *data);
bool32 Sub_08094428(struct HazardBgTask *data, u32 unused);
bool32 Sub_0809445C(struct HazardBgTask *data);
void Sub_080944B8(struct SpriteObj **spritePtr);

void Sub_080944DC(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080945AC(struct Enemy *enemy);
void Sub_08094664(struct Enemy *enemy);
void Sub_0809467C(struct Enemy *enemy);
void Sub_080946A8(struct Enemy *enemy);
u32 Sub_080946F0(struct Enemy *enemy, struct LaserEmitterWork *work);
u32 Sub_080947DC(struct Enemy *enemy, struct LaserEmitterWork *work);
u32 Sub_08094834(struct Enemy *enemy, struct LaserEmitterWork *work);
u32 Sub_0809488C(struct Enemy *enemy, struct LaserEmitterWork *work);
void Sub_080948A4(struct Enemy *enemy, struct LaserEmitterWork *work);
void Sub_080948C0(struct Enemy *enemy, struct LaserEmitterWork *work);
void Sub_080948CC(struct Enemy *enemy, struct LaserEmitterWork *work);
void Sub_08094904(struct Enemy *enemy, struct LaserEmitterWork *work, u32 applyFrame);
void Sub_0809496C(struct Enemy *enemy, struct LaserEmitterWork *work, u32 anim);
void Sub_08094990(struct Enemy *enemy, u32 phase);
void Sub_080949A4(struct Enemy *enemy, struct LaserEmitterWork *work);
void Sub_08094B70(struct Enemy *enemy, struct LaserEmitterWork *work, const struct LaserPatternStep *steps, s32 reason, s32 prevDir);
s32 Sub_08094C10(struct Enemy *enemy, struct LaserEmitterWork *work);
bool32 Sub_08094C88(struct Enemy *enemy, struct LaserEmitterWork *work);
void Sub_08094CC0(struct Enemy *enemy, struct LaserEmitterWork *work, u32 refreshOnly);

void Sub_08094D80(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08094DD8(struct Enemy *enemy);
u32 Sub_08094EFC(struct Enemy *enemy, struct EnemyHit *hit);
void Sub_08094F58(struct Enemy *enemy);
void Sub_08094F70(struct Enemy *enemy);
void Sub_08094F80(struct Enemy *enemy);
u32 Sub_0809501C(struct Enemy *enemy, struct LaserBeamWork *work);
u32 Sub_08095020(struct Enemy *enemy, struct LaserBeamWork *work);
u32 Sub_080950B4(struct Enemy *enemy, struct LaserBeamWork *work);

#endif // GUARD_ENGINE_94304_H
