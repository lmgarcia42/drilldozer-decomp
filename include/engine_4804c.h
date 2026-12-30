#ifndef GUARD_ENGINE_4804C_H
#define GUARD_ENGINE_4804C_H

#include "global.h"
#include "irq_dma.h"
#include "map_layer.h"
#include "game_state.h"

// Gear icons, geometry and graphics loading helpers, the camera pan task,
// jointed-chain solving and the OBJ tile cache.

#define GEAR_ICON_COUNT       3
#define TEMP_GFX_BUFFER_COUNT 32
#define TILE_CACHE_SIZE       8
#define TILE_CACHE_NONE       (-1)
#define ANGLE_UNLIMITED       360

// The drill gear icons shown on the status bar
struct GearIcons
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct SpriteObj *sprites[GEAR_ICON_COUNT];
    /* 0x10 */ struct Task *task;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 timers[GEAR_ICON_COUNT];
    /* 0x1C */ u8 unk1C[GEAR_ICON_COUNT];
    /* 0x1F */ u8 shakeSteps[GEAR_ICON_COUNT];
    /* 0x22 */ u8 unk22_0:1;
               u8 unk22_1:7;
    /* 0x23 */ u8 shownMask;
    /* 0x24 */ u8 unk24[4];
    /* 0x28 */ struct SpriteAffineState affine;
    /* 0x34 */ u8 unk34[0x18];
    /* 0x4C */ struct MapOffset pos;
};

// A placed room object (engine_22050.h's struct EnemySpawn)
struct RoomObject
{
    /* 0x0 */ u16 param;
    /* 0x2 */ s16 x;
    /* 0x4 */ s16 y;
    /* 0x6 */ u16 type;
    /* 0x8 */ u8 index;
    /* 0xA */ u16 unkA;
};

// Graphics decompressed to the heap until their DMA has finished
struct GfxCopy
{
    /* 0x0 */ void *buffer;
    /* 0x4 */ void *dest;
    /* 0x8 */ u16 size;
    /* 0xA */ s16 request;          // -1 while it could not be queued
};

struct CameraPan
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct Task *task;
    /* 0x08 */ struct MapOffset *target;
    /* 0x0C */ struct MapOffset lastTarget;
    /* 0x10 */ u8 relative;         // follow the target's movement only
    /* 0x11 */ s8 speed;
};

struct TileCacheEntry
{
    /* 0x0 */ const void *tiles;    // NULL when free
    /* 0x4 */ u16 tileNum;
    /* 0x6 */ u16 size;
};

extern struct GearIcons *gUnk_02035A74;                     // 0x02035A74
extern struct CameraPan gUnk_02035A78;                      // 0x02035A78
extern struct TileCacheEntry gUnk_02035A8C[TILE_CACHE_SIZE]; // 0x02035A8C
extern u16 gUnk_02035ACC;                                   // 0x02035ACC
extern void *gUnk_02035AD0[TEMP_GFX_BUFFER_COUNT];          // 0x02035AD0

extern const struct MapOffset gUnk_082CA0AC[];              // 0x082CA0AC
extern const struct MapOffset gUnk_082CA11C[];              // 0x082CA11C
extern const s32 gUnk_082CA15C[];                           // 0x082CA15C
extern const struct AnimOffsetCmd gUnk_082CA99C[];          // 0x082CA99C
extern const s32 gUnk_082CAACC[5];                          // 0x082CAACC
extern const s8 gUnk_082CAAE0[];                            // 0x082CAAE0
extern const s16 gUnk_082CAAE8[180];                        // 0x082CAAE8

// Gear icons
void Sub_0804804C(struct GearIcons *icons, s32 index);
void Sub_080480C4(struct GearIcons *icons, s32 index);
void Sub_080480EC(void);
void Sub_08048134(struct GearIcons *icons, s32 index);
void Sub_080481F0(struct GameState *gs);
void Sub_08048248(struct GameState *gs);
void Sub_08048278(struct GameState *gs, struct MapOffset *out);
void Sub_08048294(s32 hidden);
void Sub_080482D0(s32 index, s32 hidden);
void Sub_080482F0(const struct MapOffset *pos);

// Geometry, damage and room object helpers
u32 Sub_08048390(s32 x, s32 y);
s32 Sub_080483B0(const struct MapOffset *from, const struct MapOffset *to, u16 speed, struct Vec2i *velocity, u16 *angle);
bool32 Sub_08048450(struct GameState *gs, s32 amount, const struct MapRect *rect, s32 arg3);
bool32 Sub_08048490(struct GameState *gs, s32 amount, const struct MapRect *rect, s32 arg3);
bool32 Sub_080484B8(struct GameState *gs);
bool32 Sub_080484E4(struct GameState *gs, u32 value, u32 part, struct MapOffset *out);
bool32 Sub_08048530(struct GameState *gs, u32 value, u32 part, struct MapOffset *outA, struct MapOffset *outB, s32 grow);
u16 Sub_080485E8(s16 x, s16 y);
u16 Sub_08048600(s16 x, s16 y);
void Sub_08048618(struct MapRect *out, const struct MapOffset *pos, const struct MapRect *rect);
s32 Sub_0804863C(s32 center, s32 height, u8 matrixNum);
u16 Sub_08048684(void);
void Sub_0804869C(u16 tileNum);
s32 Sub_080486AC(struct GameState *gs, s16 x);

// Loading compressed graphics
void Sub_080486D8(void);
bool32 Sub_080486FC(void);
void *Sub_08048714(u8 bg, const void *src, u32 size, u16 offset, u8 isTilemap);
void *Sub_080487A4(const void *src, u32 *size);
u16 Sub_080487D4(u8 bg, const void *src, u16 size, u16 offset, u8 isTilemap);
void Sub_0804880C(struct Task *task, void *arg);
void Sub_08048858(struct Task *task, struct GfxCopy *copy);
bool32 Sub_080488A0(void *dest, const void *src);
bool32 Sub_0804891C(void);

// Player and screen queries
bool32 Sub_08048938(struct GameState *gs);
bool32 Sub_08048968(struct GameState *gs);
void Sub_0804898C(struct GameState *gs);
bool32 Sub_080489D0(struct GameState *gs, const struct MapRect *rect);
bool32 Sub_08048A30(struct GameState *gs, const struct MapRect *rect);
s32 Sub_08048A5C(s32 value);
s32 Sub_08048A78(s32 value);
void Sub_08048A94(const u8 *src, s32 bg, s32 offset, s32 width, s32 height);
s8 Sub_08048AD8(s32 index);
bool32 Sub_08048AE8(struct GameState *gs, const struct SpriteObj *sprite, u8 halfWidth, u8 halfHeight);
bool32 Sub_08048B48(struct GameState *gs, struct SpriteObj *sprite, u8 halfWidth, u8 halfHeight);

// Camera pan
void Sub_08048B70(struct GameState *gs, struct MapOffset *target, s32 relative, s32 speed);
void Sub_08048BE4(void);
bool32 Sub_08048C08(void);
void Sub_08048C24(struct Task *task, struct CameraPan *pan);

// Jointed chains
void Sub_08048CE4(s32 count, s16 *xs, s16 *ys, s16 *angles, u8 step, const s16 *maxAngles, const s16 *minAngles, s16 length, s16 targetX, s16 targetY, u8 *moves);
void Sub_08049114(s16 *xs, s16 *ys, s32 count, s16 targetX, s16 targetY, s16 speed, s16 maxLength, s32 iterations);
void Sub_0804934C(s32 count, struct SpriteObj **sprites, const s16 *xs, const s16 *ys, const s16 *angles);
s16 Sub_0804947C(s16 degrees);
s16 Sub_08049500(s16 degrees);

// OBJ tile cache
void Sub_0804955C(void);
void Sub_0804957C(void);
void Sub_080495A4(void);
s32 Sub_080495F0(const void *tiles, s32 tileNum, s32 size);
s32 Sub_08049624(const void *tiles);
bool32 Sub_0804964C(const void *tiles);
s32 Sub_08049680(const void *tiles, s32 size, s32 allocSize);
bool32 Sub_080496DC(const void *tiles);
s32 Sub_08049700(const void *tiles, s32 size);

#endif // GUARD_ENGINE_4804C_H
