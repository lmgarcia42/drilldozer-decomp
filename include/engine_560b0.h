#ifndef GUARD_ENGINE_560B0_H
#define GUARD_ENGINE_560B0_H

#include "global.h"
#include "map_layer.h"
#include "sprite_core.h"

// Player drill-attachment helper (struct PlatformRider) and three player
// drilling states: wall-drilling (0x080562D8), spring-launch drilling
// (0x080569EC), and mechanism/valve drilling (0x08056EF4).

struct Room;
struct Player;
struct Enemy;
struct PlatformRider;

// 16.16 fixed point
union PlayerCoord
{
    s32 fixed;
    struct
    {
        u16 frac;
        s16 pixel;
    } part;
};

struct FixedVec
{
    /* 0x0 */ union PlayerCoord x;
    /* 0x4 */ union PlayerCoord y;
};

struct ProbeLine
{
    /* 0x0 */ s16 x0;
    /* 0x2 */ s16 y0;
    /* 0x4 */ s16 x1;
    /* 0x6 */ s16 y1;
};

struct EnemyAttachInfo
{
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ u8 mode;
};

struct EnemyClass
{
    /* 0x00 */ u8 unk00[0x34];
    /* 0x34 */ const struct EnemyAttachInfo *attachInfo;
};

struct Enemy
{
    /* 0x00 */ u8 unk00[4];
    /* 0x04 */ const struct EnemyClass *class;
    /* 0x08 */ u8 unk08[4];
    /* 0x0C */ struct Room *room;
};

struct PlatformRider
{
    /* 0x00 */ s32 mode;
    /* 0x04 */ struct Room *room;
    /* 0x08 */ void *owner;
    /* 0x0C */ struct Enemy *enemy;
    /* 0x10 */ const struct MapRect *rect;
    /* 0x14 */ s32 (*unk14)(struct PlatformRider *);
    /* 0x18 */ s32 (*canAttach)(struct PlatformRider *, struct Enemy *);
    /* 0x1C */ void (*unk1C)(struct PlatformRider *);
    /* 0x20 */ void (*onSet)(struct PlatformRider *, struct Enemy *, s32, const struct MapRect *);
    /* 0x24 */ s32 (*getTurnState)(struct PlatformRider *);
};

struct Player
{
    /* 0x000 */ u8 unk000[8];
    /* 0x008 */ s32 dirX;                   // -1: none
    /* 0x00C */ s32 dirY;
    /* 0x010 */ u8 unk010[0x20];
    /* 0x030 */ struct Room *room;
    /* 0x034 */ u8 unk034[0x14];
    /* 0x048 */ s32 step;
    /* 0x04C */ u8 unk04C[8];
    /* 0x054 */ s32 unk054;
    /* 0x058 */ u8 unk058[0x1C];
    /* 0x074 */ s32 unk074;
    /* 0x078 */ u8 unk078[4];
    /* 0x07C */ s32 gear;
    /* 0x080 */ u8 unk080[0x7C];
    /* 0x0FC */ s32 timer;
    /* 0x100 */ s32 unk100;
    /* 0x104 */ s32 springGear;
    /* 0x108 */ u8 unk108[4];
    /* 0x10C */ s32 chargeGear;
    /* 0x110 */ u8 unk110[4];
    /* 0x114 */ s32 turnDir;
    /* 0x118 */ s32 turnState;
    /* 0x11C */ u8 unk11C[0x44];
    /* 0x160 */ struct FixedVec speed;
    /* 0x168 */ u8 unk168[0x40];
    /* 0x1A8 */ struct MapRect blockRect;
    /* 0x1B0 */ struct MapRect innerRect;
    /* 0x1B8 */ struct MapRect springRect;
    /* 0x1C0 */ u8 unk1C0[0xEC];
    /* 0x2AC */ struct SpriteObj *sprites[3];
};

typedef s32 (*PlayerStepFunc)(struct Player *player);

extern const PlayerStepFunc gUnk_08304A68[];            // 0x08304A68
extern const s32 gUnk_08304A74[3][8];                   // 0x08304A74
extern const s32 gUnk_08304AD4[3][8];                   // 0x08304AD4
extern const PlayerStepFunc gUnk_08304B48[];            // 0x08304B48
extern const s32 gUnk_08304B60[];                       // 0x08304B60
extern const PlayerStepFunc gUnk_08304B6C[];            // 0x08304B6C
extern const struct MapOffset gUnk_08304B88[];          // 0x08304B88
extern const s32 gUnk_08304B98[];                       // 0x08304B98 (hop speeds by frame)
extern const PlayerStepFunc gUnk_08304BB4[];            // 0x08304BB4
extern const PlayerStepFunc gUnk_08304BDC[];            // 0x08304BDC

// Drill attachment helpers
void Sub_080560B0(struct PlatformRider *attach, struct Room *room, void *owner);
struct Room *Sub_080560CC(struct PlatformRider *attach);
void *Sub_080560D0(struct PlatformRider *attach);
s32 Sub_080560D4(struct PlatformRider *attach);
struct Enemy *Sub_080560D8(struct PlatformRider *attach);
const struct MapRect *Sub_080560DC(struct PlatformRider *attach);
void Sub_080560E0(struct PlatformRider *attach, struct MapRect *out);
void Sub_080560EC(struct PlatformRider *attach, struct Enemy *enemy, s32 mode);
void Sub_080560F4(struct PlatformRider *attach, s32 (*func)(struct PlatformRider *));
s32 Sub_080560F8(struct PlatformRider *attach, s32 arg1);
void Sub_0805610C(struct PlatformRider *attach, s32 (*func)(struct PlatformRider *, struct Enemy *));
s32 Sub_08056110(struct PlatformRider *attach, struct Enemy *enemy);
void Sub_08056130(struct PlatformRider *attach, void (*func)(struct PlatformRider *));
s32 Sub_08056134(struct PlatformRider *attach, s32 arg1, s32 arg2, s32 arg3);
void Sub_0805614C(struct PlatformRider *attach, void (*func)(struct PlatformRider *, struct Enemy *, s32, const struct MapRect *));
void Sub_08056150(struct PlatformRider *attach, struct Enemy *enemy, s32 mode, const struct MapRect *rect);
void Sub_0805618C(struct PlatformRider *attach, s32 (*func)(struct PlatformRider *));
s32 Sub_08056190(struct PlatformRider *attach);
bool32 Sub_080561A4(struct Enemy *enemy);
bool32 Sub_080561D0(struct Room *room);
struct PlatformRider *Sub_080561FC(struct Enemy *enemy);
s32 Sub_0805621C(struct Enemy *enemy, s32 mode);
s32 Sub_0805624C(struct Enemy *enemy, s32 mode, const struct MapRect *rect);
s32 Sub_08056294(struct Enemy *enemy, const struct MapRect *rect);
s32 Sub_080562A8(struct Enemy *enemy);

// Wall-drilling state
u8 Sub_080562D8(struct Player *player);
void Sub_080562EC(struct Player *player);
s32 Sub_08056320(struct Player *player);
s32 Sub_08056380(struct Player *player);
s32 Sub_08056468(struct Player *player);
bool32 Sub_080564E8(struct Player *player, const struct ProbeLine *line, struct MapRect *out);
s32 Sub_08056520(struct Player *player);
bool32 Sub_08056564(struct Player *player);
void Sub_08056594(struct Player *player);
void Sub_080565F0(struct Player *player, s32 dir, const struct ProbeLine *line);
s32 Sub_080566A4(s32 dist);
s32 Sub_080566C0(struct Player *player, s32 dir, const struct ProbeLine *line);
void Sub_0805672C(struct Player *player, s32 dir, s32 dist);
s32 Sub_080567CC(struct Player *player);
void Sub_0805689C(struct Room *room, struct MapRect *out);
void Sub_080568D4(struct Player *player, s32 dir, s32 *step);
void Sub_080569B4(struct Player *player);

// Spring-launch drilling state
u8 Sub_080569EC(struct Player *player);
void Sub_08056A00(struct Player *player);
s32 Sub_08056A0C(struct Player *player);
s32 Sub_08056A5C(struct Player *player);
s32 Sub_08056AE4(struct Player *player);
s32 Sub_08056C00(struct Player *player);
s32 Sub_08056C4C(struct Player *player);
s32 Sub_08056CD8(struct Player *player);
bool32 Sub_08056D50(struct Player *player);
void Sub_08056DF4(struct Player *player);
bool32 Sub_08056E44(struct Player *player);
s32 Sub_08056E58(struct Player *player);
void Sub_08056E88(struct Player *player);
void Sub_08056EC0(struct Player *player);

// Mechanism-drilling state
u8 Sub_08056EF4(struct Player *player);
void Sub_08056F08(struct Player *player);
s32 Sub_08056F4C(struct Player *player);
s32 Sub_08056FAC(struct Player *player);
s32 Sub_0805708C(struct Player *player);
s32 Sub_08057158(struct Player *player);
s32 Sub_080571CC(struct Player *player);
s32 Sub_08057228(struct Player *player);
s32 Sub_080572B4(struct Player *player);
s32 Sub_0805735C(struct PlatformRider *attach);
u8 Sub_08057374(struct Player *player);
bool32 Sub_080573C0(struct Player *player, s32 dir);
void Sub_080574C4(s32 dir, struct MapRect *rect);
s32 Sub_08057534(s32 dir, const struct ProbeLine *line, const struct MapRect *rect);
void Sub_08057580(struct Player *player, s32 dir, const struct ProbeLine *line, const struct MapRect *rect);
void Sub_0805762C(struct Player *player, s32 dir, s32 dist, const struct MapRect *rect);
void Sub_080576FC(struct Player *player, s32 turnState);
void Sub_08057794(struct Player *player, s32 turnState, s32 dir);

// Upward hop state (engine_577fc.c)
u8 Sub_080577FC(struct Player *player);
void Sub_08057810(struct Player *player);
s32 Sub_0805783C(struct Player *player);
s32 Sub_080578C8(struct Player *player);
s32 Sub_080578FC(struct Player *player);
bool32 Sub_08057A38(struct Player *player);
bool32 Sub_08057A6C(struct Player *player, const s32 *height);

// Sideways dash state (engine_577fc.c)
u8 Sub_08057AA0(struct Player *player);
void Sub_08057AB4(struct Player *player);
s32 Sub_08057AC0(struct Player *player);
s32 Sub_08057B70(struct Player *player);
s32 Sub_08057C2C(struct Player *player);

#endif // GUARD_ENGINE_560B0_H
