#ifndef GUARD_ENGINE_419B0_H
#define GUARD_ENGINE_419B0_H

#include "global.h"
#include "map_layer.h"
#include "game_state.h"
#include "engine_1a004.h"

// Three-sprite enemy that charges at the player and fires shots. Its script
// steps continue in the module at 0x08042018.

// Behaviour state between struct Enemy's common fields and its work area
#define ENEMY_PHASE(enemy)  ((enemy)->unk72[4])     // 0x76
#define ENEMY_WAIT(enemy)   ((enemy)->unk72[5])     // 0x77
#define ENEMY_ANIM(enemy)   ((enemy)->unk72[6])     // 0x78

// The work area (0x7C) depends on the enemy type
#define ENEMY_WORK(enemy, name) ((struct name *)((enemy)->unk72 + 10))

#define CHARGER_NO_REACTION  0xFF

struct ChargerStep
{
    /* 0x0 */ u8 cmd;           // index into gUnk_082BD1E4
    /* 0x1 */ u8 autoNext;
    /* 0x2 */ u8 falls;
    /* 0x3 */ u8 drillable;
};

struct Charger
{
    /* 0x00 */ struct SpriteObj *sprites[3];
    /* 0x0C */ u8 script;
    /* 0x0D */ u8 reaction;     // script played after a hit, replaces the normal one
    /* 0x0E */ s16 startX;
    /* 0x10 */ u8 prevPhase;
    /* 0x11 */ u8 savedPhase;   // normal script position, restored after the reaction
    /* 0x12 */ u8 savedWait;
    /* 0x13 */ u8 savedPrevPhase;
    /* 0x14 */ u8 invincible;
    /* 0x15 */ u8 shotTimer;
    /* 0x16 */ u8 shotCount;
    /* 0x17 */ u8 shotMax;
    /* 0x18 */ u8 volleyCount;
    /* 0x19 */ u8 stunTimer;
    /* 0x1A */ u8 shake:1;
               u8 interrupted:1;
               u8 playerHurt:1;
               u8 thrown:1;
               u8 drillable:1;
    /* 0x1B */ u8 bounces;
    /* 0x1C */ struct SpriteAnimState savedAnims[3];
};

typedef u32 (*ChargerFunc)(struct Enemy *enemy);

extern const ChargerFunc gUnk_082BD1E4[];                   // 0x082BD1E4
extern const struct ChargerStep *const gUnk_082BD24C[];     // 0x082BD24C (normal scripts)
extern const struct ChargerStep *const gUnk_082BD268[];     // 0x082BD268 (reaction scripts)

void Sub_080419B0(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08041A1C(struct Enemy *enemy);
void Sub_08041AD4(struct Enemy *enemy);
void Sub_08041AF0(struct Enemy *enemy);
void Sub_08041B18(struct Enemy *enemy);
u32 Sub_08041B50(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08041B60(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_08041C20(struct Enemy *enemy);
u32 Sub_08041CCC(struct Enemy *enemy);
u32 Sub_08041D14(struct Enemy *enemy);
u32 Sub_08041DE8(struct Enemy *enemy);
u32 Sub_08041F38(struct Enemy *enemy);
u32 Sub_08041FCC(struct Enemy *enemy);

#endif // GUARD_ENGINE_419B0_H
