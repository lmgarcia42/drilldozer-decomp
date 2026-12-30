#ifndef GUARD_ENGINE_60144_H
#define GUARD_ENGINE_60144_H

#include "engine_4e038.h"

struct BossWork60144
{
    /* 0x00 */ struct SpriteObj *sprites[6];
    /* 0x18 */ u8 unk18[0x10];
    /* 0x28 */ u8 prevPhase;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ s8 unk2A;
    /* 0x2B */ u8 unk2B[3];
    /* 0x2E */ u8 unk2E_0:4;
               u8 hidden:1;
               u8 unk2E_5:2;
               u8 defeated:1;
    /* 0x2F */ u8 unk2F;
    /* 0x30 */ u8 dustTimer;
    /* 0x31 */ u8 smokeTimer;
    /* 0x32 */ u8 unk32[4];
    /* 0x36 */ u8 gaugeId;
    /* 0x37 */ u8 unk37[9];
    /* 0x40 */ u8 status;
    /* 0x41 */ u8 command;
};

struct EnemyMissile
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ u8 prevPhase;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 exploded:1;
    /* 0x07 */ u8 smokeTimer;
    /* 0x08 */ struct SpriteAnimState savedAnim;
};

struct BossEvent60790
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct Enemy *bosses[2];
    /* 0x0C */ struct Enemy *debris[14];
    /* 0x44 */ struct MapOffset spawnPos;
    /* 0x48 */ s16 maxDeltaY;
    /* 0x4A */ u16 vramTile;
    /* 0x4C */ u8 timer;
    /* 0x4D */ u8 state;
    /* 0x4E */ u8 step;
    /* 0x4F */ u8 soundTimer;
    /* 0x50 */ u8 activeBoss;
    /* 0x51 */ u8 unk51[3];
    /* 0x54 */ struct MapOffset vel;
    /* 0x58 */ struct MapOffset target;
    /* 0x5C */ u8 unk5C[4];
    /* 0x60 */ struct MapOffset accum;
    /* 0x64 */ struct MapOffset prevPos;
    /* 0x68 */ struct MapOffset wallPos[2];
};

struct BossEvent613F4Data
{
    /* 0x0 */ u8 unk0[8];
    /* 0x8 */ u8 unk8;
};

struct BossEvent613F4
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct MapOffset spawnPos;
    /* 0x08 */ struct MapOffset prevCam;
    /* 0x0C */ struct Enemy *boss;
    /* 0x10 */ const struct BossEvent613F4Data *data;
    /* 0x14 */ u8 state;
};

struct BossSmokeSpawn
{
    /* 0x0 */ u8 kind;
    /* 0x1 */ s8 xOff;
    /* 0x2 */ u8 yOff;
    /* 0x3 */ u8 unk3;
};

struct BossDebrisSpawn
{
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 yOff;
    /* 0x2 */ u8 wait;
    /* 0x3 */ u8 timer;
};

extern const struct EnemyClass gUnk_082332FC;
extern const struct EnemyClass gUnk_08233338;
extern const struct EnemyClass gUnk_082334A0;
extern const u8 gUnk_083263B4[];
extern const struct AnimCmd gUnk_083275B0[];
extern s32 (*const gUnk_083275C0[])(struct Enemy *, struct EnemyMissile *);
extern const struct BossSmokeSpawn gUnk_083275D8[];
extern const struct BossDebrisSpawn gUnk_083275EC[];
extern s32 (*const gUnk_08327624[])(struct BossEvent60790 *);

void Sub_08060144(struct Enemy *enemy, struct BossWork60144 *work);
void Sub_0806015C(struct Enemy *enemy, struct BossWork60144 *work);
void Sub_080601BC(struct Enemy *enemy, struct BossWork60144 *work);
void Sub_080601E4(struct Enemy *enemy, struct BossWork60144 *work, s32 state);
s32 Sub_0806020C(struct Enemy *enemy);
void Sub_08060214(struct Enemy *enemy, s32 cmd);
void Sub_0806021C(struct Enemy *enemy, s32 state);
void Sub_0806022C(struct Enemy *enemy, struct BossWork60144 *work);
void Sub_0806029C(struct Enemy *enemy, struct BossWork60144 *work, s32 limit);
void Sub_08060338(u8 *timer);
void Sub_08060360(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080603B4(struct Enemy *enemy);
void Sub_08060400(struct Enemy *enemy);
void Sub_08060410(struct Enemy *enemy);
void Sub_08060430(struct Enemy *enemy);
u32 Sub_08060460(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_08060498(struct Enemy *enemy, struct DrillHit *hit);
s32 Sub_0806049C(struct Enemy *enemy, struct EnemyMissile *work);
s32 Sub_080604A0(struct Enemy *enemy, struct EnemyMissile *work);
s32 Sub_08060528(struct Enemy *enemy, struct EnemyMissile *work);
s32 Sub_080605C8(struct Enemy *enemy, struct EnemyMissile *work);
s32 Sub_080605F0(struct Enemy *enemy, struct EnemyMissile *work);
s32 Sub_080605F4(struct Enemy *enemy, struct EnemyMissile *work);
void Sub_08060600(struct Enemy *enemy, struct EnemyMissile *work, s32 state);
void Sub_08060628(struct Enemy *enemy, struct EnemyMissile *work);
void Sub_08060668(struct Enemy *enemy, struct EnemyMissile *work);
void Sub_08060674(struct Enemy *enemy, struct EnemyMissile *work, s32 redraw);
void Sub_080606C0(struct Enemy *enemy, struct EnemyMissile *work);
s32 Sub_0806072C(struct Enemy *enemy, struct EnemyMissile *work);
void Sub_08060790(struct GameState *gs, const void *arg1, const struct MapOffset *pos);
void Sub_08060870(struct Task *task, struct BossEvent60790 *work);
void Sub_080608E8(struct Task *task, struct BossEvent60790 *work);
s32 Sub_08060900(struct BossEvent60790 *work);
s32 Sub_080609CC(struct BossEvent60790 *work);
s32 Sub_08060BDC(struct BossEvent60790 *work);
s32 Sub_08060F08(struct BossEvent60790 *work);
s32 Sub_08060F98(struct BossEvent60790 *work);
s32 Sub_080610CC(struct BossEvent60790 *work);
s32 Sub_08061358(struct BossEvent60790 *work);
void Sub_080613F4(struct GameState *gs, const struct BossEvent613F4Data *data, const struct MapOffset *pos);
void Sub_08061470(struct Task *task, void *arg);

#endif // GUARD_ENGINE_60144_H
