#ifndef GUARD_ENGINE_93410_H
#define GUARD_ENGINE_93410_H

#include "engine_42000.h"
#include "engine_7cc54.h"
#include "engine_7df58.h"

struct SoftBlockWork
{
    /* 0x00 */ u32 state;
    /* 0x04 */ u32 broken;
    /* 0x08 */ u32 shaking;
    /* 0x0C */ u32 hasSprite;
    /* 0x10 */ s32 respawnTimer;
    /* 0x14 */ u32 anim;
    /* 0x18 */ u32 prevAnim;
    /* 0x1C */ struct MapOffset prevPlayerPos;
    /* 0x20 */ struct MapOffset playerPos;
    /* 0x24 */ struct SpriteObj *sprite;
    /* 0x28 */ struct SpriteAnimState animState;
    /* 0x30 */ struct Enemy *paletteHolder;
    /* 0x34 */ const struct AnimCmd *curAnim;
    /* 0x38 */ struct MapOffset tilePos[4];
    /* 0x48 */ u32 linkedBlocks[4];
    /* 0x58 */ u32 baseBlockIds[4];
};

struct BlockBubbleData
{
    /* 0x00 */ u32 angle;
    /* 0x04 */ u8 unk04[0xC];
    /* 0x10 */ union EnemyCoord baseX;
    /* 0x14 */ union EnemyCoord baseY;
    /* 0x18 */ union EnemyCoord offX;
    /* 0x1C */ union EnemyCoord offY;
    /* 0x20 */ u16 unk20;
    /* 0x22 */ s16 angleSpeed;
    /* 0x24 */ s32 velY;
    /* 0x28 */ struct SpriteObj *sprite;
    /* 0x2C */ struct SpriteAnimState animState;
};

struct HazardBgTask
{
    /* 0x000 */ struct GameState *gs;
    /* 0x004 */ s16 unk04;
    /* 0x006 */ s16 scrollY;
    /* 0x008 */ struct MapOffset triggerPos;
    /* 0x00C */ u8 state;
    /* 0x00D */ u8 timer;
    /* 0x00E */ u8 mode;
    /* 0x00F */ u8 breakCooldown;
    /* 0x010 */ s32 callbackSlot;
    /* 0x014 */ s32 bgX;
    /* 0x018 */ s32 bgXDelta;
    /* 0x01C */ struct SpriteObj *sprites[64];
    /* 0x11C */ u32 blinkHide;
};

typedef bool32 (*SoftBlockStateFunc)(struct Enemy *enemy, struct SoftBlockWork *work);
typedef void (*HazardBgStateFunc)(struct HazardBgTask *task);

void Sub_08093410(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0809344C(struct Enemy *enemy);
u32 Sub_08093468(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_08093498(struct Enemy *enemy, struct DrillHit *hit);
void Sub_080934C4(struct Enemy *enemy);
void Sub_080934EC(struct Enemy *enemy);
void Sub_08093528(struct Enemy *enemy);
bool32 Sub_08093550(struct Enemy *enemy, struct SoftBlockWork *work);
bool32 Sub_0809355C(struct Enemy *enemy, struct SoftBlockWork *work);
bool32 Sub_0809358C(struct Enemy *enemy, struct SoftBlockWork *work);
bool32 Sub_080935C4(struct Enemy *enemy, struct SoftBlockWork *work);
bool32 Sub_08093680(struct Enemy *enemy, struct SoftBlockWork *work);
bool32 Sub_080936B4(struct Enemy *enemy, struct SoftBlockWork *work);
bool32 Sub_080936F8(struct Enemy *enemy, struct SoftBlockWork *work);
bool32 Sub_08093720(struct Enemy *enemy, struct SoftBlockWork *work);
bool32 Sub_08093748(struct Enemy *enemy, struct SoftBlockWork *work);
void Sub_08093768(struct Enemy *enemy, struct SoftBlockWork *work);
void Sub_080937B0(struct Enemy *enemy);
void Sub_080937BC(struct Enemy *enemy);
void Sub_080937CC(struct Enemy *enemy, struct SoftBlockWork *work);
void Sub_0809385C(struct Enemy *enemy, struct SoftBlockWork *work);
void Sub_080938A8(struct Enemy *enemy, struct SoftBlockWork *work);
void Sub_080938D8(struct Enemy *enemy, struct SoftBlockWork *work);
void Sub_080938FC(struct Enemy *enemy, struct SoftBlockWork *work);
u32 Sub_0809392C(struct Enemy *enemy, struct SoftBlockWork *work);
void Sub_08093930(struct Enemy *enemy, struct SoftBlockWork *work);
void Sub_08093940(struct Enemy *enemy, struct SoftBlockWork *work);
void Sub_08093950(struct Enemy *enemy, struct SoftBlockWork *work);
void Sub_08093960(struct Enemy *enemy, struct SoftBlockWork *work);
void Sub_08093970(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0809397C(struct Enemy *enemy);
void Sub_08093988(struct Enemy *enemy);
void Sub_08093994(struct Enemy *enemy);
void Sub_08093998(struct SoftBlockWork *work);
struct Enemy *Sub_0809399C(struct Enemy *enemy);
void Sub_080939C8(struct Enemy *enemy, struct SoftBlockWork *work);
void Sub_08093A04(struct Enemy *enemy, struct SoftBlockWork *work);
void Sub_08093A1C(struct Enemy *enemy, struct SoftBlockWork *work);

bool32 Sub_08093A6C(struct Entity *entity, struct BlockBubbleData *data);
void Sub_08093AD8(struct Entity *entity, struct BlockBubbleData *data);
void Sub_08093AE4(struct Entity *entity, struct BlockBubbleData *data);
void Sub_08093AFC(struct Entity *entity, struct BlockBubbleData *data);
void Sub_08093B40(struct Entity *entity, struct BlockBubbleData *data);

#endif // GUARD_ENGINE_93410_H
