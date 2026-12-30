#ifndef GUARD_ENGINE_85090_H
#define GUARD_ENGINE_85090_H

#include "engine_83ea0.h"
#include "input.h"

// ---------------------------------------------------------------- LiftSocket
// Socket the drill is put in to move the lift (type 0xA5) with the same id.

#define LIFT_SOCKET_SPRITE_COUNT  5
#define ENEMY_TYPE_LIFT           0xA5

// ENEMY_PHASE of the socket (index into gUnk_0839DE28)
enum
{
    SOCKET_STATE_IDLE,
    SOCKET_STATE_ENTER,
    SOCKET_STATE_DRILL,
    SOCKET_STATE_EXIT,
    SOCKET_STATE_KEEP,
    SOCKET_STATE_REMOVE
};

struct LiftSocket
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct SpriteObj *sprites[LIFT_SOCKET_SPRITE_COUNT];
    /* 0x18 */ struct Enemy *lift;
    /* 0x1C */ u8 locked;                       // the drill cannot leave
    /* 0x1D */ u8 unlockRequest;
    /* 0x1E */ u8 occupied;
    /* 0x1F */ u8 shown;                        // sprites to recreate
    /* 0x20 */ u8 turning;
    /* 0x24 */ struct SpriteAnimState anim;
};

typedef u32 (*LiftSocketFunc)(struct Enemy *enemy, struct LiftSocket *socket);

extern const LiftSocketFunc gUnk_0839DE28[];

// ---------------------------------------------------------------- Bomb

// ENEMY_PHASE of the bomb (index into gUnk_0839EBB4)
enum
{
    BOMB_STATE_REMOVE = 7,
    BOMB_STATE_KEEP = 6
};

struct Bomb
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct SpriteObj *body;
    /* 0x08 */ struct EnemyVec pos2;            // the part that bounces off
    /* 0x10 */ struct EnemyVec speed2;
    /* 0x18 */ s32 scale;
    /* 0x1C */ u8 shrinkTimer;
    /* 0x1D */ u8 animId;
    /* 0x1E */ u8 held;
    /* 0x1F */ u8 blinking;
    /* 0x20 */ u8 hidden;
    /* 0x21 */ u8 exploded;
    /* 0x22 */ u8 broken;
    /* 0x23 */ u8 hit;
    /* 0x24 */ u16 timer;
    /* 0x26 */ u8 flashTimer;
    /* 0x27 */ u8 flashFrame;
    /* 0x28 */ u8 bounces:4;
    /*      */ u8 bounces2:4;
    /* 0x3C */ u8 pad29[0x13];
    /* 0x3C */ struct SpriteAffineState affine;
};

typedef u32 (*BombFunc)(struct Enemy *enemy, struct Bomb *bomb);

extern const struct MapOffset gUnk_0839EBA0[5];         // explosion positions
extern const BombFunc gUnk_0839EBB4[];
extern const u8 gUnk_0839E338[][0x200];
extern const u8 gUnk_0839E938[];
extern const u8 gUnk_0839EB60[4];
extern const struct AnimCmd gUnk_0839EB64[];
extern const struct AnimCmd gUnk_0839EB74[];
extern const struct AnimCmd gUnk_0839EB7C[];
extern const u16 gUnk_0839EB84[][3];
extern const u8 gUnk_0839EB98[];                        // flash delay by remaining time
extern const struct EntityTemplate gUnk_0839EC24;

void Sub_08085090(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08085120(struct Enemy *enemy);
u32 Sub_08085194(struct Enemy *enemy, struct DrillHit *hit);
void Sub_080851DC(struct Enemy *enemy);
void Sub_08085200(struct Enemy *enemy);
void Sub_08085234(struct Enemy *enemy);
u32 Sub_080852E8(struct Enemy *enemy, struct LiftSocket *socket);
u32 Sub_080852EC(struct Enemy *enemy, struct LiftSocket *socket);
u32 Sub_08085378(struct Enemy *enemy, struct LiftSocket *socket);
u32 Sub_08085434(struct Enemy *enemy, struct LiftSocket *socket);
void Sub_080854B0(struct Enemy *enemy, struct LiftSocket *socket, u32 state);
void Sub_080854C4(struct Enemy *enemy, struct LiftSocket *socket);
void Sub_080854D4(struct Enemy *enemy, struct LiftSocket *socket);
void Sub_080854F4(struct Enemy *enemy, struct LiftSocket *socket);
void Sub_08085508(struct Enemy *enemy);
void Sub_08085538(struct Enemy *enemy);
void Sub_080855A4(struct Enemy *enemy);
void Sub_080855B4(struct Enemy *enemy);
void Sub_080855DC(struct Enemy *enemy);
u32 Sub_08085614(struct Enemy *enemy);
u32 Sub_08085664(struct Enemy *enemy, struct Bomb *bomb);
u32 Sub_08085710(struct Enemy *enemy, struct Bomb *bomb);
u32 Sub_08085854(struct Enemy *enemy, struct Bomb *bomb);
u32 Sub_08085938(struct Enemy *enemy, struct Bomb *bomb);
u32 Sub_08085958(struct Enemy *enemy, struct Bomb *bomb);
void Sub_08085B30(struct Enemy *enemy, struct Bomb *bomb);
void Sub_08085BA0(struct Enemy *enemy, struct Bomb *bomb);
void Sub_08085BBC(struct Enemy *enemy, struct Bomb *bomb, u32 anim);
void Sub_08085BE8(struct Enemy *enemy, struct Bomb *bomb, u32 redraw);
void Sub_08085E20(struct Enemy *enemy, struct Bomb *bomb);
void Sub_08085ED8(struct Enemy *enemy, u32 state);

#endif // GUARD_ENGINE_85090_H
