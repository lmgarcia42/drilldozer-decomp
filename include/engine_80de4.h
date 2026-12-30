#ifndef GUARD_ENGINE_80DE4_H
#define GUARD_ENGINE_80DE4_H

#include "engine_42000.h"

extern void *memcpy(void *dst, const void *src, unsigned long size);

// Charging enemy that leaves a trail of two after-images (enemy type 160).

#define CHARGER_TRAIL_COUNT 2

// Enemy phases, indices into gUnk_0838E610
enum
{
    CHARGER_START_WALK,
    CHARGER_WALK,
    CHARGER_FALL,
    CHARGER_HOP,
    CHARGER_AIM,
    CHARGER_DASH_WINDUP,
    CHARGER_DASH,
    CHARGER_RECOVER,
    CHARGER_LEAP,
    CHARGER_HURT,
    CHARGER_HURT_2,
    CHARGER_HELD,
    CHARGER_STUNNED,
    CHARGER_DIE,
    CHARGER_DEAD,
    CHARGER_IDLE,
    CHARGER_LEAP_OVER,
    CHARGER_LEAP_WINDUP,
    CHARGER_PREVIOUS = 0xF1                     // back to the phase before the fall
};

struct ChargerWork
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ u8 step;
    /* 0x05 */ u8 prevPhase;
    /* 0x06 */ u8 lastPhase;
    /* 0x07 */ s8 hitDirection;                 // of the drill
    /* 0x08 */ u8 unk08;
    /* 0x09 */ s8 facing;
    /* 0x0A */ u8 trailTimer;
    /* 0x0B */ u8 trailAnimTimer;
    /* 0x0C */ u8 angry:1;                      // below half of the hit points
               u8 leaps:1;                      // next attack
               u8 attackCount:2;                // attacks of the same kind so far
               u8 trailVisible:1;
               u8 trailRestart:1;
               u8 soundPlayed:1;
    /* 0x0D */ u8 oamPriority;
    /* 0x0E */ u8 waitTime;
    /* 0x0F */ u8 playerDrilling;
    /* 0x10 */ u8 blockedTimer;
    /* 0x11 */ u8 blocked;                      // the drill stopped the dash
    /* 0x12 */ u8 range;                        // index into the dash distances
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 hopCount;
    /* 0x18 */ struct MapOffset playerPos;      // at the start of the leap
    /* 0x1C */ struct MapRect area;             // horizontal limits
    /* 0x24 */ struct SpriteAnimState anim;
    /* 0x2C */ struct SpriteObj *trail[CHARGER_TRAIL_COUNT];
    /* 0x34 */ struct SpriteAnimState trailAnims[CHARGER_TRAIL_COUNT];
    /* 0x44 */ struct MapOffset trailPos[CHARGER_TRAIL_COUNT];
};

struct ChargerPhase
{
    /* 0x0 */ bool32 (*update)(struct Enemy *enemy, struct ChargerWork *work);
    /* 0x4 */ u8 animLeft;
    /* 0x5 */ u8 animRight;
    /* 0x8 */ bool32 drillable;
    /* 0xC */ bool32 hurtsPlayer;
};

extern const struct ChargerPhase gUnk_0838E610[];           // 0x0838E610
extern const s16 gUnk_0838E730[3];                         // 0x0838E730 (dash distances)
extern const struct MapOffset gUnk_0838E738[];              // 0x0838E738 (hop speeds by frame)
extern const u8 gUnk_0838E754[];                            // 0x0838E754 (waiting times)
extern const s16 gUnk_0838E758[];                           // 0x0838E758 (leap: up)
extern const s16 gUnk_0838E78A[];                           // 0x0838E78A (leap: down)
extern const s16 gUnk_0838E7A0[];                           // 0x0838E7A0 (leap over: up)
extern const s16 gUnk_0838E7C8[];                           // 0x0838E7C8 (leap over: down)
extern const struct SpriteFrameTiles gUnk_08392060[];       // 0x08392060 (angry)
extern const struct AnimOffsetCmd *const gUnk_083924C0[];   // 0x083924C0

// Functions
void Sub_08080DE4(struct Enemy *enemy, struct ChargerWork *work);
void Sub_08080EAC(struct Enemy *enemy, struct ChargerWork *work);
void Sub_08080F10(struct Enemy *enemy, struct ChargerWork *work);
void Sub_08080F74(struct Enemy *enemy, struct ChargerWork *work, u32 phase, u32 prevPhase);
u32 Sub_08080F7C(struct Enemy *enemy, struct ChargerWork *work, u8 phase);
bool32 Sub_08080FBC(struct Enemy *enemy);
bool32 Sub_08081008(struct Enemy *enemy);
bool32 Sub_08081080(struct Enemy *enemy);
bool32 Sub_0808110C(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_0808115C(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_08081180(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_080811A8(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_08081210(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_0808123C(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_0808131C(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_08081480(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_08081584(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_08081610(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_0808178C(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_080817D0(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_080817E8(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_08081800(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_08081850(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_08081894(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_080818B8(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_080818D0(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_080818D4(struct Enemy *enemy, struct ChargerWork *work);
bool32 Sub_080819EC(struct Enemy *enemy, struct ChargerWork *work);
void Sub_08081A30(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08081BB8(struct Enemy *enemy);
void Sub_08081D88(struct Enemy *enemy);
u32 Sub_08081DA8(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08081DEC(struct Enemy *enemy, struct DrillHit *hit);
void Sub_08081FF0(struct Enemy *enemy);
void Sub_0808203C(struct Enemy *enemy);
void Sub_08082170(struct Enemy *enemy, u32 priority);

#endif // GUARD_ENGINE_80DE4_H
