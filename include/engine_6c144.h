#ifndef GUARD_ENGINE_6C144_H
#define GUARD_ENGINE_6C144_H

#include "engine_6b890.h"

// Second half of the drill-powered winch, and a variant of it that also opens
// a gate the first time it is used.

// Winch.unk1F: background scroll kept while the winch is hidden
#define WINCH_BG_X(winch) (*(s32 *)&(winch)->unk1F[1])

// Animations kept while the sprites are gone, right behind struct Winch
#define WINCH_SAVED_ANIMS(winch) ((struct SpriteAnimState *)((winch) + 1))

#define GAME_FLAG_WINCH_GATE  0x6D

// Work area of the winch with a gate. Same as struct Winch otherwise.
struct GateWinch
{
    /* 0x00 */ struct SpriteObj *drill;
    /* 0x04 */ struct SpriteObj *gate;
    /* 0x08 */ struct SpriteObj *buttonL;
    /* 0x0C */ struct SpriteObj *buttonR;
    /* 0x10 */ u8 state;
    /* 0x14 */ s32 position;
    /* 0x18 */ u8 turnTimer;
    /* 0x19 */ u8 shaking;
    /* 0x1A */ u8 direction;
    /* 0x1B */ s8 limit;
    /* 0x1C */ u8 unk1C[2];
    /* 0x1E */ s16 screenX;
    /* 0x20 */ s16 screenY;
    /* 0x22 */ u8 dark;
    /* 0x24 */ s32 savedBgX;
    /* 0x28 */ u8 fadeTimer;
    /* 0x29 */ u8 fadeOut;
    /* 0x2A */ s16 fadeLevel;
    /* 0x2C */ u8 drillFreed:1;
               u8 drillLoose:1;
               u8 locked:1;
               u8 darkChanged:1;
               u8 gateOpening:1;
    /* 0x2D */ u8 gateStep;
    /* 0x2E */ s16 savedGateY;
    /* 0x30 */ u8 door;
    /* 0x31 */ u8 scrollTimer;
    /* 0x34 */ struct MapOffset platformPos;
    /* 0x38 */ struct SpriteAnimState savedAnims[4];
};

typedef s32 (*GateWinchStateFunc)(struct Enemy *enemy, struct GateWinch *winch);

extern struct Enemy *gUnk_02036068;                         // the winch with a gate

extern const struct AnimCmd gUnk_0833AFA4[];
extern const struct AnimCmd gUnk_0833AFB8[];
extern const struct AnimCmd gUnk_0833AFCC[];
extern const struct AnimCmd gUnk_0833AFE0[];
extern const struct AnimCmd gUnk_0833AFF4[];
extern const struct AnimCmd gUnk_0833B008[];
extern const struct AnimCmd gUnk_0833B01C[];
extern const struct AnimCmd gUnk_0833B030[];
extern const u16 gUnk_0833B06C[];
extern const u8 gUnk_0833B86C[];
extern const struct MapOffset gUnk_0833DC6C[2];
extern const struct AnimCmd gUnk_0833DD34[];
extern const struct SpriteFrameTiles gUnk_0833DD48[];
extern const struct AnimCmd gUnk_0833DD60[];
extern const struct AnimCmd gUnk_0833DD70[];
extern const GateWinchStateFunc gUnk_0833DD80[];

// Winch
void Sub_0806C144(struct Enemy *enemy);
void Sub_0806C170(struct Enemy *enemy);
void Sub_0806C1C0(struct Enemy *enemy);
u32 Sub_0806C350(struct Enemy *enemy, struct DrillHit *hit);
void Sub_0806C454(struct Enemy *enemy);

// Shared by both winches
bool32 Sub_0806C470(struct GameState *gs, struct SpriteObj *sprite, u8 direction);
bool32 Sub_0806C4D4(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
bool32 Sub_0806C550(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
bool32 Sub_0806C5CC(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
bool32 Sub_0806C61C(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
bool32 Sub_0806C66C(struct SpriteObj *sprite, u8 direction);

// Winch with a gate
s32 Sub_0806C6CC(struct Enemy *enemy, struct GateWinch *winch);
s32 Sub_0806C704(struct Enemy *enemy, struct GateWinch *winch);
s32 Sub_0806C74C(struct Enemy *enemy, struct GateWinch *winch);
s32 Sub_0806CA48(struct Enemy *enemy, struct GateWinch *winch);
s32 Sub_0806CA70(struct Enemy *enemy, struct GateWinch *winch);
void Sub_0806CAAC(struct Enemy *enemy, const struct MapOffset *pos);
void Sub_0806CAE0(struct GateWinch *winch);
struct SpriteObj *Sub_0806CB30(struct MapOffset pos);
struct SpriteObj *Sub_0806CBB4(struct MapOffset pos);
struct SpriteObj *Sub_0806CC0C(struct MapOffset pos);
void Sub_0806CC64(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0806CEB4(struct Enemy *enemy);
void Sub_0806D048(struct Enemy *enemy);
void Sub_0806D06C(struct Enemy *enemy);
void Sub_0806D0D0(struct Enemy *enemy);
u32 Sub_0806D2D4(struct Enemy *enemy, struct DrillHit *hit);
void Sub_0806D3DC(struct Enemy *enemy);
void Sub_0806D3F8(void);
u32 Sub_0806D40C(void);
void Sub_0806D420(struct Enemy *enemy, struct GateWinch *winch);

#endif // GUARD_ENGINE_6C144_H
