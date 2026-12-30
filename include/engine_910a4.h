#ifndef GUARD_ENGINE_910A4_H
#define GUARD_ENGINE_910A4_H

#include "engine_42000.h"
#include "engine_7df58.h"
#include "engine_90064.h"

struct BossSharedWorkEx
{
    /* 0x00 */ u8 unk00[2];
    /* 0x02 */ u8 paletteEffect;
    /* 0x03 */ u8 paletteA;
    /* 0x04 */ u8 paletteB;
    /* 0x05 */ u8 paletteMissile;
    /* 0x06 */ u16 smokeTile;
    /* 0x08 */ u16 unk08;
    /* 0x0A */ u16 shotTile;
    /* 0x0C */ u16 unk0C[2];
    /* 0x10 */ u16 missileTile;
    /* 0x12 */ u16 flashTile;
};

struct BossPartWork
{
    /* 0x00 */ u32 side;
    /* 0x04 */ u32 state;
    /* 0x08 */ u32 prevState;
    /* 0x0C */ struct SpriteObj *sprite;
    /* 0x10 */ struct SpriteAnimState animState;
    /* 0x18 */ const struct MapOffset *anchorOffset;
    /* 0x1C */ s16 relX;
    /* 0x1E */ s16 relY;
};

struct BossFlashData
{
    /* 0x00 */ struct SpriteObj *sprite;
};

struct BoulderWork
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ u32 unk04;
    /* 0x08 */ u32 fallDist;
    /* 0x0C */ struct SpriteAnimState animState;
    /* 0x14 */ struct SpriteAffineState affineState;
    /* 0x20 */ u8 isAffine;
    /* 0x21 */ u8 sfxTimer;
};

struct BoulderSpawnerWork
{
    /* 0x00 */ s16 minX;
    /* 0x02 */ s16 maxX;
    /* 0x04 */ u16 minDelay;
    /* 0x06 */ u16 delayRange;
    /* 0x08 */ u32 timer;
};

struct BoulderMarkerWork
{
    /* 0x00 */ u16 delay;
    /* 0x02 */ s16 x;
};

struct ShooterWork
{
    /* 0x00 */ u32 unk00;
    /* 0x04 */ s16 offsetX;
    /* 0x06 */ s16 offsetY;
    /* 0x08 */ u8 timer;
    /* 0x09 */ u8 unk09[2];
    /* 0x0B */ u8 cooldown;
};

typedef bool32 (*BoulderStateFunc)(struct Enemy *enemy);
typedef bool32 (*ShooterStateFunc)(struct Enemy *enemy, struct ShooterWork *work);

struct SpriteObj *Sub_080910A4(u32 kind, s16 x, s16 y);
void Sub_0809110C(struct SpriteObj *sprite);
void Sub_08091118(struct GameState *gs, struct SpriteObj *sprite, s16 x, s16 y, u32 kind);
void Sub_08091144(struct SpriteObj *sprite, u32 kind);

struct Enemy *Sub_0809115C(struct Enemy *parent, const struct MapOffset *anchorOffset, u16 typeId, s16 relX, s16 relY);
void Sub_080911C8(struct Enemy *enemy, struct BossPartWork *work);
void Sub_080911F0(struct Enemy *enemy, struct BossPartWork *work);
const struct AnimCmd *Sub_0809124C(struct Enemy *enemy, struct BossPartWork *work);
void Sub_08091270(struct Enemy *enemy, struct BossPartWork *work);
void Sub_080912A0(struct Enemy *enemy, struct BossPartWork *work);
void Sub_080912B8(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08091330(struct Enemy *enemy, u32 state);
void Sub_0809133C(struct Enemy *enemy);
void Sub_0809135C(struct Enemy *enemy);
void Sub_0809136C(struct Enemy *enemy);
void Sub_08091388(struct Enemy *enemy);
u32 Sub_080913B8(struct Enemy *enemy, struct EnemyHit *hit);

void Sub_080913F8(s16 x, s16 y);
struct SpriteObj *Sub_08091420(struct Entity *entity, struct BossFlashData *data);
void Sub_08091494(struct Entity *entity, struct BossFlashData *data);
bool32 Sub_080914A0(struct Entity *entity, struct BossFlashData *data);
void Sub_080914B4(struct Entity *entity, struct BossFlashData *data);
void Sub_08091530(struct Entity *entity, struct BossFlashData *data);
void Sub_0809153C(struct Entity *entity, struct BossFlashData *data);
void Sub_08091548(struct Entity *entity, struct BossFlashData *data);

void Sub_08091554(s16 x, s16 y);
struct SpriteObj *Sub_0809157C(struct Entity *entity, struct BossFlashData *data);
void Sub_080915F0(struct Entity *entity, struct BossFlashData *data);
bool32 Sub_080915FC(struct Entity *entity, struct BossFlashData *data);
void Sub_08091610(struct Entity *entity, struct BossFlashData *data);
void Sub_0809168C(struct Entity *entity, struct BossFlashData *data);
void Sub_08091698(struct Entity *entity, struct BossFlashData *data);
void Sub_080916B4(struct Entity *entity, struct BossFlashData *data);

void Sub_080916C0(struct Enemy *enemy, s16 width, s16 height);
void Sub_0809171C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080917E4(struct Enemy *enemy);
bool32 Sub_08091850(struct Enemy *enemy);
bool32 Sub_080918C4(struct Enemy *enemy);
bool32 Sub_08091938(struct Enemy *enemy);
bool32 Sub_080919AC(struct Enemy *enemy);
bool32 Sub_080919D0(struct Enemy *enemy);
bool32 Sub_08091A08(struct Enemy *enemy);
bool32 Sub_08091A34(struct Enemy *enemy);
void Sub_08091A6C(struct Enemy *enemy);
bool32 Sub_08091A9C(struct Enemy *enemy);
void Sub_08091B64(struct Enemy *enemy);
bool32 Sub_08091B88(struct Enemy *enemy, const struct MapOffset *target, u32 radius);
bool32 Sub_08091BEC(struct Enemy *enemy);
bool32 Sub_08091C10(struct Enemy *enemy);
u32 Sub_08091C80(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08091CE8(struct Enemy *enemy, struct DrillHit *hit);
u32 Sub_08091D44(struct Enemy *enemy, struct DrillHit *hit);
void Sub_08091D48(struct Enemy *enemy);
void Sub_08091DA4(struct Enemy *enemy);
bool32 Sub_08091E30(struct Enemy *enemy);
bool32 Sub_08091E60(struct Enemy *enemy);
bool32 Sub_08091E84(struct Enemy *enemy);
void Sub_08091EB0(struct Enemy *enemy, struct SpriteObj *sprite, u32 anim);

void Sub_08091F34(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08091F4C(struct Enemy *enemy);
void Sub_08091F74(struct Enemy *enemy);
void Sub_08091F78(struct Enemy *enemy);
void Sub_08091FB0(struct Enemy *enemy);
void Sub_08092008(struct Enemy *enemy);
bool32 Sub_0809200C(struct Enemy *enemy);
void Sub_08092040(struct Enemy *enemy);
void Sub_08092044(struct Enemy *enemy);
void Sub_0809204C(struct Enemy *enemy, s16 x, u16 delay);
void Sub_080920B8(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080920C8(struct Enemy *enemy);
void Sub_08092100(struct Enemy *enemy, struct BoulderWork *work, s32 period);

void Sub_08092148(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080921F8(struct Enemy *enemy);
u32 Sub_08092218(struct Enemy *enemy, struct EnemyHit *hit);
void Sub_0809221C(struct Enemy *enemy);
void Sub_08092220(struct Enemy *enemy);
void Sub_08092224(struct Enemy *enemy);
bool32 Sub_08092228(struct Enemy *enemy, struct ShooterWork *work);
bool32 Sub_08092244(struct Enemy *enemy);
bool32 Sub_08092288(struct Enemy *enemy, struct ShooterWork *work);
bool32 Sub_080922EC(struct Enemy *enemy, struct ShooterWork *work);

#endif // GUARD_ENGINE_910A4_H
