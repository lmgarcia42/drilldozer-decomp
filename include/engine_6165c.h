#ifndef GUARD_ENGINE_6165C_H
#define GUARD_ENGINE_6165C_H

#include "engine_4e038.h"

struct ParticleWork1
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct SpriteAnimState savedAnim;
};

struct DebrisWork61870
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct EnemyVec accum;
};

struct OrbitPairWork
{
    /* 0x00 */ struct SpriteObj *sprites[2];
    /* 0x08 */ struct SpriteAnimState savedAnims[2];
    /* 0x18 */ u16 radius;
    /* 0x1A */ u16 angle;
};

struct PieceWork61BCC
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct SpriteAnimState savedAnim;
    /* 0x0C */ struct SpriteAffineState savedAffine;
};

struct BounceDebrisWork
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ u8 bounces;
    /* 0x05 */ u8 savedHidden;
};

struct AreaEvent
{
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 flag;
    /* 0x04 */ bool32 (*check)(struct GameState *gs);
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 resetPlayer;
    /* 0x0A */ u8 unkA[2];
    /* 0x0C */ void (*func)(struct GameState *gs, const struct AreaEvent *ev, struct MapOffset *pos);
};

extern const struct AreaEvent *gUnk_0203602C;
extern struct MapOffset gUnk_02036030;
extern s32 gUnk_02036034;
extern u8 gUnk_02036038;

extern const struct AnimCmd gUnk_08235ED0[];
extern const struct AnimCmd gUnk_08327640[];
extern const struct SpriteTemplate gUnk_08327658;
extern const struct MapOffset gUnk_0832765C[];
extern const struct AnimCmd gUnk_08327668[];
extern const struct SpriteTemplate gUnk_0832767C;
extern const struct AffineAnimCmd gUnk_08327680[];
extern const s16 gUnk_08327690[][2];
extern const struct AnimCmd gUnk_083276C0[];
extern const struct AffineAnimCmd gUnk_083276C8[];
extern const struct EnemyBounce gUnk_083276D8[];
extern const struct AnimCmd gUnk_08327748[];
extern const struct SpriteTemplate gUnk_08327764;
extern const struct AreaEvent *const gUnk_08327A88[];

void Sub_0806165C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080616EC(struct Enemy *enemy);
void Sub_0806173C(struct Enemy *enemy);
void Sub_08061748(struct Enemy *enemy);
void Sub_08061760(struct Enemy *enemy);
struct SpriteObj *Sub_08061790(struct Enemy *enemy);
void Sub_080617C8(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08061814(struct Enemy *enemy);
void Sub_08061864(struct Enemy *enemy);
void Sub_08061870(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08061914(struct Enemy *enemy);
void Sub_08061A00(struct Enemy *enemy);
void Sub_08061A20(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08061A7C(struct Enemy *enemy);
void Sub_08061AC4(struct Enemy *enemy);
void Sub_08061AE0(struct Enemy *enemy);
void Sub_08061B08(struct Enemy *enemy);
void Sub_08061B5C(struct Enemy *enemy, struct OrbitPairWork *work);
void Sub_08061BCC(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08061C2C(struct Enemy *enemy);
void Sub_08061CC4(struct Enemy *enemy);
void Sub_08061CD4(struct Enemy *enemy);
void Sub_08061D04(struct Enemy *enemy);
void Sub_08061D3C(struct Enemy *enemy, struct PieceWork61BCC *work);
void Sub_08061DAC(struct Enemy *enemy, struct PieceWork61BCC *work);
void Sub_08061DCC(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08061E28(struct Enemy *enemy);
void Sub_08061EA8(struct Enemy *enemy);
void Sub_08061EB4(struct Enemy *enemy);
void Sub_08061ECC(struct Enemy *enemy);
struct SpriteObj *Sub_08061EE4(struct Enemy *enemy);
void Sub_08061F14(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_08061F5C(struct Enemy *enemy);
void Sub_08062010(struct Enemy *enemy);
void Sub_0806201C(struct Enemy *enemy);
void Sub_08062034(struct Enemy *enemy);
struct SpriteObj *Sub_0806205C(struct Enemy *enemy);
bool32 Sub_08062094(struct GameState *gs);
bool32 Sub_08062160(struct GameState *gs);
void Sub_08062264(void);
void Sub_08062284(struct GameState *gs, u16 index);
void Sub_080622AC(u8 enabled);
bool32 Sub_080622B8(struct GameState *gs);
bool32 Sub_080622D8(struct GameState *gs);

#endif // GUARD_ENGINE_6165C_H
