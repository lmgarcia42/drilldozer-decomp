#ifndef GUARD_ENGINE_7DF58_H
#define GUARD_ENGINE_7DF58_H

#include "global.h"
#include "irq_dma.h"
#include "dma_heap.h"
#include "math_rng.h"
#include "sprite_core.h"
#include "game_state.h"
#include "charge_fx.h"

// The sprite gauge that shows hit points (the slide-out and drawing half) and
// the pool of entities: small, short-lived objects with callbacks to suspend
// and resume them while a full-screen menu is open.

#define HP_GAUGE_COUNT          3
#define HP_GAUGE_SPRITE_COUNT   5
#define HP_GAUGE_BLOCK_COUNT    3

#define ENTITY_COUNT            64
#define ENTITY_FLAG_LOCK_ANY    0x00000001  // run while a lock flag of lockMask is set, instead of stopping
#define ENTITY_FLAG_SUSPENDED   0x20000000
#define ENTITY_FLAG_INIT        0x40000000
#define ENTITY_FLAG_IN_USE      0x80000000
#define ENTITY_FLAGS_INTERNAL   0xE0000000

// Entity fields that charge_fx.h leaves as plain words
#define ENTITY_GS(entity)       ((struct GameState *)(entity)->unk24)
#define ENTITY_TASK(entity)     ((struct Task *)(entity)->unk20)
#define ENTITY_MATRIX(sprite)   ((sprite)->oam.bits.matrixNum)

struct HpGauge
{
    /* 0x000 */ struct GameState *gs;
    /* 0x004 */ u8 unk004[8];
    /* 0x00C */ s16 maxHp;
    /* 0x00E */ s16 hp;
    /* 0x010 */ s16 pixels;                     // filled part being shown
    /* 0x012 */ s16 targetPixels;
    /* 0x014 */ s16 x;
    /* 0x016 */ s16 y;
    /* 0x018 */ s16 startX;
    /* 0x01A */ s16 startY;
    /* 0x01C */ u8 state;
    /* 0x01D */ u8 step;
    /* 0x01E */ u8 timer;
    /* 0x01F */ u8 offsetY;
    /* 0x020 */ u8 unk020[4];
    /* 0x024 */ struct SpriteObj *sprites[HP_GAUGE_SPRITE_COUNT];
    /* 0x038 */ u16 tileNums[HP_GAUGE_BLOCK_COUNT];
    /* 0x03E */ u8 blockCount;
    /* 0x03F */ u8 spriteCount;
    /* 0x040 */ u8 width;                       // in tiles, without both ends
    /* 0x041 */ u8 kind;
    /* 0x042 */ u8 unk042[0x236];
};

// The callbacks at the end of struct Entity and struct EntityTemplate
struct EntityFuncs
{
    /* 0x00 */ EntityInitFunc init;
    /* 0x04 */ EntityFunc update;
    /* 0x08 */ EntityFunc suspend;
    /* 0x0C */ EntityFunc resume;
    /* 0x10 */ EntityFunc destroy;
};

extern struct HpGauge *gUnk_030019B8[HP_GAUGE_COUNT];       // 0x030019B8
extern struct Entity gUnk_02036164[ENTITY_COUNT];           // 0x02036164
extern struct Entity *gUnk_02039064[ENTITY_COUNT];          // 0x02039064 (in update order, last first)
extern s32 gUnk_02039164;                                   // 0x02039164 (entities still to update)
extern s32 gUnk_02039168;                                   // 0x02039168 (order has to be rebuilt)

extern const u8 *const gUnk_08384598[];                     // 0x08384598 (tiles by kind)
extern const struct SpriteTemplate gUnk_083845A0;           // 0x083845A0

// Hit point gauge
s32 Sub_0807DF58(struct HpGauge *gauge);
s32 Sub_0807DFE4(struct HpGauge *gauge);
s32 Sub_0807DFE8(struct HpGauge *gauge);
void Sub_0807E004(struct Task *task, struct HpGauge *gauge);
void Sub_0807E010(struct Task *task, struct HpGauge *gauge);
s32 Sub_0807E048(struct GameState *gs, u32 width, s32 maxHp, s32 hp, u32 kind);
void Sub_0807E0C8(struct Task *task, struct HpGauge *gauge);
void Sub_0807E114(struct HpGauge *gauge);
void Sub_0807E224(struct HpGauge *gauge);
void Sub_0807E26C(struct HpGauge *gauge, s32 pixels);
void Sub_0807E3CC(struct HpGauge *gauge, s32 x, s32 y);
s32 Sub_0807E414(struct HpGauge *gauge, s32 hp);

// Entity pool
struct Entity *Sub_0807E43C(void);
void Sub_0807E444(void);                                                    // Reset
struct Entity *Sub_0807E46C(const struct EntityTemplate *tpl, s32 x, s32 y, u32 arg, u32 arg2); // Create
void Sub_0807E4B4(struct Entity *entity);                                   // Destroy
void Sub_0807E4DC(void);                                                    // Destroy all
bool32 Sub_0807E508(void);                                                  // Destroy the least important one
void Sub_0807E530(void);                                                    // Suspend all
void Sub_0807E56C(void);                                                    // Resume all
void Sub_0807E5AC(struct Entity *entity);                                   // Free without calling destroy
void Sub_0807E5CC(struct Entity *entity, u32 flags);
void Sub_0807E5D4(struct Entity *entity, u32 flags);
void Sub_0807E5DC(struct Entity *entity, u32 flags);
u32 Sub_0807E5EC(struct Entity *entity, u32 flags);
u32 Sub_0807E5F4(struct Entity *entity);
void Sub_0807E5F8(struct Entity *entity, u32 lockMask);
void Sub_0807E600(struct Entity *entity, u32 lockMask);
void Sub_0807E608(struct Entity *entity, u32 lockMask);
u32 Sub_0807E60C(struct Entity *entity, u32 lockMask);
u32 Sub_0807E614(struct Entity *entity);
u32 Sub_0807E618(struct Entity *entity);                                    // Get state
void Sub_0807E61C(struct Entity *entity, u32 state);                        // Set state
u32 Sub_0807E620(struct Entity *entity);                                    // Get second argument
void Sub_0807E624(struct Entity *entity, u32 arg2);
u32 Sub_0807E628(struct Entity *entity);                                    // Read through the second argument
struct GameState *Sub_0807E630(struct Entity *entity);
void *Sub_0807E634(struct Entity *entity);                                  // Get data
void Sub_0807E638(struct Entity *entity, EntityFunc func);
void Sub_0807E640(struct Entity *entity, EntityFunc func);
void Sub_0807E648(struct Entity *entity, EntityFunc func);
void Sub_0807E650(struct Entity *entity, EntityFunc func);
void Sub_0807E658(struct Entity *entity);
void Sub_0807E674(struct Entity *entity);
void Sub_0807E688(struct Entity *entity, u32 order);
struct Entity *Sub_0807E694(EntityFunc update);                             // Find by update callback
void Sub_0807E6CC(struct Task *task, struct Entity *entity);
bool32 Sub_0807E734(struct Entity *entity, const struct EntityTemplate *tpl, s32 x, s32 y, u32 arg, u32 arg2);
struct Entity *Sub_0807E7BC(void);
void Sub_0807E7E8(void);
void Sub_0807E7F4(void);
struct Entity *Sub_0807E890(void);
void Sub_0807E8B8(void);
bool32 Sub_0807E8D4(struct Entity *entity, void *data);
void Sub_0807E8D8(struct Entity *entity, void *data);
void Sub_0807E8DC(struct Entity *entity, void *data);
void Sub_0807E8E0(struct Entity *entity, void *data);

// Sprites of an entity
struct SpriteObj *Sub_0807E8E4(const struct EntitySpriteTemplate *tpl, s32 x, s32 y, u32 priority); // Create with its own tiles
u16 Sub_0807E954(u16 *tileCount);
void Sub_0807E98C(struct SpriteObj *sprite);                                // Free the sprite and its tiles
u8 Sub_0807E9AC(void);
bool32 Sub_0807E9C0(struct SpriteObj *sprite, u8 affineMode);               // Give the sprite a matrix
void Sub_0807EA14(struct Entity *entity, struct SpriteObj *sprite);         // Copy the position
bool32 Sub_0807EA20(struct SpriteObj *sprite);                              // Is on screen
bool32 Sub_0807EAA0(struct SpriteObj *sprite);                              // Hide when off screen, else show
bool32 Sub_0807EAC0(struct SpriteObj *sprite);                              // Hide when off screen
bool32 Sub_0807EADC(struct Entity *entity, struct SpriteObj *sprite);
bool32 Sub_0807EAF0(struct Entity *entity, struct SpriteObj *sprite);
void Sub_0807EB04(struct SpriteObj *sprite, const struct SpriteAnimState *state, const struct AnimCmd *anim);
void Sub_0807EB1C(struct SpriteObj *sprite, const struct SpriteAnimState *state, const struct AnimOffsetCmd *anim, s32 mode);

#endif // GUARD_ENGINE_7DF58_H
