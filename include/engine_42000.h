#ifndef GUARD_ENGINE_42000_H
#define GUARD_ENGINE_42000_H

#include "global.h"
// sprite_core.h returns this as u8, but the callers here treat it as 32-bit
#define SpriteShape_GetTileCount SpriteShape_GetTileCountU8
#include "sprite_core.h"
#undef SpriteShape_GetTileCount
#include "irq_dma.h"
#include "dma_heap.h"
#include "math_rng.h"
#include "map_layer.h"
// game_state.h types these values as u16, but the callers here treat them as 32-bit
#define GameVar_Set GameVar_SetU16
#define GameVar_Get GameVar_GetU16
#include "game_state.h"
#undef GameVar_Set
#undef GameVar_Get
// Same for this one, declared as u8
#define Sub_0801C170 Sub_0801C170U8
#include "engine_1a004.h"
#undef Sub_0801C170

// Shared by the enemy / room object modules at 0x08042018..0x0804804C.

#define CPU_SET_SRC_FIXED (1 << 24)
#define CPU_SET_32BIT     (1 << 26)

#define CPU_FILL_16(value, dest, size)                                                  \
{                                                                                       \
    vu16 tmp = (value);                                                                 \
    CpuSet((void *)&tmp, dest, CPU_SET_SRC_FIXED | ((size) / 2 & 0x1FFFFF));            \
}

// Behaviour state kept between struct Enemy's common fields and its work area
#define ENEMY_TIMER(enemy)  ((enemy)->unk72[1])     // 0x73
#define ENEMY_STEP(enemy)   ((enemy)->unk72[2])     // 0x74
#define ENEMY_COUNT2(enemy) ((enemy)->unk72[3])     // 0x75
#define ENEMY_PHASE(enemy)  ((enemy)->unk72[4])     // 0x76
#define ENEMY_WAIT(enemy)   ((enemy)->unk72[5])     // 0x77
#define ENEMY_ANIM(enemy)   ((enemy)->unk72[6])     // 0x78
#define ENEMY_ANIM_STEP(enemy) ((enemy)->unk72[7]) // 0x79

// Layout of the work area (0x7C) depends on the enemy type
#define ENEMY_WORK(enemy, name) ((struct name *)((enemy)->unk72 + 10))

// Points every rectangle of the enemy at its body
#define ENEMY_SYNC_RECTS(enemy) ((enemy)->hitRect = (enemy)->drillRect = (enemy)->body)

#define CLEAR_SPRITE(sprite) Sprite_Clear((struct Sprite *)(sprite))
#define SET_TILE(sprite, tile) Sprite_SetTileNum((struct Sprite *)(sprite), tile)

#define OBJ_TILE_ADDR(tile) ((void *)(Sprite_GetTileBase() + (tile) * 32))

// Sprite sliding along a short rail, driven by the drill
struct RailMover
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ s16 pos;
    /* 0x06 */ s16 maxPos;
    /* 0x08 */ s8 animDir;                      // 3: forward, 2: backward
    /* 0x09 */ s8 side;
    /* 0x0A */ s8 dir;                          // 0: up, 1: down, 2: left, 3: right
    /* 0x0B */ s8 frameDelay;
    /* 0x0C */ s8 frameTimer;
    /* 0x0D */ s8 frame;
    /* 0x0E */ u8 frameCount;
    /* 0x0F */ s8 framesLeft;
    /* 0x10 */ u8 length;                       // in pixels
};

extern const struct AnimCmd gUnk_082C42F0[];                // 0x082C42F0
extern const struct SpriteFrameTiles gUnk_082C42F8[];       // 0x082C42F8
extern const s8 gUnk_082C4310[];                            // 0x082C4310 (animation delay per gear)

void Sub_08044D24(struct Enemy *enemy, s32 side, s32 dir, struct RailMover *mover);
void Sub_08044D98(struct Enemy *enemy, s32 side, s32 dir, struct RailMover *mover);
s32 Sub_08044E08(struct Enemy *enemy, struct RailMover *mover);
s32 Sub_08044E30(struct RailMover *mover);
void Sub_08044E64(struct RailMover *mover);
void Sub_08044E70(struct RailMover *mover, s32 framesLeft, s32 frameDelay, s32 frameCount, s32 animDir);
s32 Sub_08044E8C(struct Enemy *enemy, struct RailMover *mover);
void Sub_08044EE4(struct Enemy *enemy, struct RailMover *mover);
s32 Sub_08044F58(struct RailMover *mover, s32 delta);
s32 Sub_08044F98(struct RailMover *mover, s32 delta, s32 side);
s32 Sub_08044FBC(struct RailMover *mover);
s32 Sub_08044FD4(s32 gear);
s32 Sub_08044FD8(struct Enemy *enemy, struct RailMover *mover, s32 gear, s32 side, s32 push);
s32 Sub_08045014(struct RailMover *mover, s32 side);
void Sub_0804503C(struct Enemy *enemy, struct RailMover *mover, s32 side, s32 dir, s32 pos, s32 maxPos, s32 length);
bool32 Sub_0804505C(struct Enemy *enemy, struct RailMover *mover);
s32 Sub_080450C0(struct Enemy *enemy, struct RailMover *mover, s32 reverse);
bool32 Sub_08045104(struct Enemy *enemy, struct RailMover *mover, s32 side);
void Sub_08045124(s32 index, s8 *side, s8 *dir);
s32 Sub_08045144(struct Enemy *enemy, struct RailMover *mover, s32 delta, struct MapOffset *out);

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
void CpuSet(const void *src, void *dst, u32 control);
s32 Div(s32 num, s32 denom);
s32 Mod(s32 num, s32 denom);
void GameVar_Set(struct GameState *gs, s32 index, s32 value);
s32 GameVar_Get(struct GameState *gs, s32 index);
u32 SpriteShape_GetTileCount(u32 shape, u32 size, u32 bpp);
s32 Player_GetDrillGear(struct GameState *gs);
u32 Sub_0800CFA0(struct GameState *gs, s16 x, s16 y);
bool32 Sub_0800CFC4(struct GameState *gs, const struct MapOffset *pos);
bool32 Sub_0800D838(struct GameState *gs, s16 x, s16 y);
bool8 Sub_0800DDD4(struct GameState *gs, const struct MapRect *rect);
bool8 Sub_0800DE38(struct GameState *gs, const struct MapRect *rect);
void Sub_0800E014(struct GameState *gs, struct MapRect *out);
void Sub_0800EC90(struct GameState *gs, s16 x, s16 y);
bool32 Sub_0800F470(struct GameState *gs, const struct MapRect *rect, u32 damage, u32 breakSpecial);
s32 Sub_0800F870(struct GameState *gs, s16 x, s16 y);
u8 Sub_0800F908(struct GameState *gs, s16 x, s16 y);
void Sub_0800F96C(struct GameState *gs, struct MapRect *out);
void Sub_0800F9D4(struct GameState *gs, const struct MapOffset *pos, u32 block, u32 isLinked);
void Sub_0800FA88(struct GameState *gs, const struct MapOffset *pos, u32 blockId);
void Sub_0800FAA8(struct GameState *gs, const struct MapRect *rect, u32 blockId);
s32 Sub_0800FC5C(struct GameState *gs, s32 slot);
s32 Sub_08010A44(void);
void Sub_08010E10(struct GameState *gs);
void Sub_08010E20(struct GameState *gs);
void Sub_0801174C(struct GameState *gs, s16 *outX, s16 *outY);
void Sub_080117FC(struct GameState *gs, u32 events);
u8 Sub_080118A8(struct GameState *gs);
void Sub_08011A20(struct GameState *gs, u32 cameraMode);
void Sub_08011F10(u8 index);
u8 Sub_080121D0(u16 roomId, u16 type, const void *arg, u32 filter);
u32 Sub_08012310(struct GameState *gs, u32 type, s32 *pos, u32 value, u32 part);
u32 Sub_0801243C(u32 roomId, u32 type, s32 *pos, u32 extra);
void Sub_08012568(u8 index, s16 hitPoints);
s16 Sub_08012588(u8 index);
void Sub_08012710(struct GameState *gs, u8 index, struct EnemySpawn *out);
u32 Sub_08012810(u32 paletteId);
u32 Sub_080128C8(u32 paletteId);
u32 Sub_080129BC(struct GameState *gs, u32 index);
void Sub_08012B84(struct MapRect *rect, s16 left, s16 top, s16 right, s16 bottom);
void Sub_08012BAC(struct MapOffset *point, s16 x, s16 y);
void Sub_08012C08(struct MapRect *out, const struct MapOffset *center, s32 width, s32 height);
bool32 Sub_08012D40(const struct MapRect *rect, const struct MapOffset *point);
bool32 Sub_08012D78(const struct MapRect *a, const struct MapRect *b);
u32 Sub_08014DC0(struct GameState *gs, s16 x, s16 y);
s32 Sub_08015F70(s16 y);
void Sub_080215FC(struct GameState *gs, s32 priority);
void Sub_08029E54(u16 song);
void Sub_0802A0B0(u16 song);
void Sub_0802E57C(struct GameState *gs, struct MapRect *out);
void Sub_0802F8E4(struct GameState *gs, struct MapRect *out);
s32 Sub_0801C170(void);
s32 Sub_080561A4(struct Enemy *enemy);
s32 Sub_08056294(struct Enemy *enemy, struct MapRect *rect);
void Sub_080673E0(s32 arg);
void Sub_080762F8(struct GameState *gs, u32 music);

#endif // GUARD_ENGINE_42000_H
