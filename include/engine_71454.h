#ifndef GUARD_ENGINE_71454_H
#define GUARD_ENGINE_71454_H

#include "engine_42000.h"
#include "input.h"

// A palette fade task, the scene that zooms and shakes full screen pictures,
// and the scene that follows the defeat of a boss.

struct PaletteFade
{
    /* 0x0 */ u8 state;
    /* 0x1 */ s8 level;
    /* 0x2 */ s8 target;
    /* 0x3 */ s8 step;
    /* 0x4 */ u16 color;
    /* 0x6 */ u8 delay;
    /* 0x7 */ u8 timer;
};

#define PICTURE_WIDTH     240
#define PICTURE_HEIGHT    160

struct PictureScene;

typedef void (*PictureSceneCallback)(struct GameState *gs);
typedef bool32 (*PictureSceneFunc)(struct PictureScene *scene); // TRUE: run the next step at once

// Pictures on the affine background 2, driven by a list of steps
struct PictureScene
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ PictureSceneCallback callback;
    /* 0x08 */ const PictureSceneFunc *funcs;
    /* 0x0C */ s32 finished;
    /* 0x10 */ s32 index;                       // index into funcs
    /* 0x14 */ s32 step;
    /* 0x18 */ s32 zoom;                        // 8.8
    /* 0x1C */ s32 centerX;
    /* 0x20 */ s32 centerY;
    /* 0x24 */ s16 shakeX;
    /* 0x26 */ s16 shakeY;
    /* 0x28 */ u8 canSkip;
    /* 0x2C */ s32 shaking;
    /* 0x30 */ s32 shakeTimer;
    /* 0x34 */ s32 timer;
    /* 0x38 */ u8 pixels[0x10000];
};

// Scene after the defeat of a boss
struct BossOutro
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ u16 typeId;
    /* 0x08 */ s32 slot;                        // index of the room object
    /* 0x0C */ struct Enemy *boss;
    /* 0x10 */ s32 state;                       // index into gUnk_08361514
    /* 0x14 */ s32 step;
    /* 0x18 */ s32 timer;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ struct Enemy *capsule;
    /* 0x24 */ struct EnemyVec capsulePos;
    /* 0x2C */ u8 playerState;                  // written by Sub_0801FBF4
    /* 0x2E */ s16 floorY;
};

typedef void (*BossOutroFunc)(struct BossOutro *outro);

// Work area of the bosses, only the part used here
struct OutroBoss
{
    /* 0x00 */ u8 unk00[0x58];
    /* 0x58 */ s16 floorY;
    /* 0x5A */ u8 unk5A[3];
    /* 0x5D */ u8 flags;
    /* 0x5E */ u8 unk5E;
    /* 0x5F */ u8 unk5F[6];
    /* 0x65 */ u8 hpBarId;
};

#define OUTRO_BOSS_GONE   0x80

extern const struct BgTemplate gUnk_08355ED4[];
extern const u16 gUnk_08355EDC[];
extern const u8 gUnk_083560DC[];
extern const u16 gUnk_0835BEF4[];
extern const u8 gUnk_0835C0F4[];
extern const PictureSceneFunc gUnk_08361338[];
extern const BossOutroFunc gUnk_08361514[];

// Palette fade
void Sub_08071454(struct Task *task, struct PaletteFade *fade);
void Sub_080714E4(s8 speed, u8 from, u8 to, u16 color);
bool32 Sub_08071568(void);
void Sub_08071584(void);

// Picture scene
void Sub_080715AC(struct PictureScene *scene);
void Sub_080715B8(struct PictureScene *scene);
void Sub_08071600(struct PictureScene *scene);
void Sub_08071610(struct PictureScene *scene);
void Sub_08071620(struct PictureScene *scene);
void Sub_0807166C(struct PictureScene *scene, const u8 *tiles, const u16 *palette);
void Sub_080716A4(struct PictureScene *scene);
bool32 Sub_080716DC(struct PictureScene *scene);
bool32 Sub_0807173C(struct PictureScene *scene);
bool32 Sub_0807176C(struct PictureScene *scene);
bool32 Sub_080717A0(struct PictureScene *scene);
bool32 Sub_080717D0(struct PictureScene *scene);
bool32 Sub_080717F8(struct PictureScene *scene);
bool32 Sub_08071820(struct PictureScene *scene);
bool32 Sub_08071848(struct PictureScene *scene);
bool32 Sub_08071870(struct PictureScene *scene);
bool32 Sub_08071898(struct PictureScene *scene);
bool32 Sub_080718C0(struct PictureScene *scene);
bool32 Sub_080718E0(struct PictureScene *scene);
bool32 Sub_080718FC(struct PictureScene *scene);
bool32 Sub_08071928(struct PictureScene *scene);
bool32 Sub_08071954(struct PictureScene *scene);
bool32 Sub_08071994(struct PictureScene *scene);
bool32 Sub_080719AC(struct PictureScene *scene);
bool32 Sub_080719C4(struct PictureScene *scene);
bool32 Sub_080719E0(struct PictureScene *scene);
bool32 Sub_080719FC(struct PictureScene *scene);
void Sub_08071A14(struct Task *task, void *arg);
struct PictureScene *Sub_08071A78(struct GameState *gs, PictureSceneCallback callback);
void Sub_08071AC0(struct GameState *gs, PictureSceneCallback callback);
void Sub_08071AD4(struct GameState *gs, PictureSceneCallback callback);
void Sub_08071AF0(struct GameState *gs);
void Sub_08071AFC(struct GameState *gs);

// Boss outro
void Sub_08071B0C(struct BossOutro *outro);
bool32 Sub_08071B1C(struct BossOutro *outro);
bool32 Sub_08071B48(struct BossOutro *outro);
void Sub_08071B78(void);
void Sub_08071C68(struct BossOutro *outro);
void Sub_08071D40(struct BossOutro *outro);
void Sub_08071E30(struct BossOutro *outro);
void Sub_08071F0C(struct BossOutro *outro);
void Sub_0807208C(struct BossOutro *outro);
void Sub_08072090(struct Task *task, void *arg);
void Sub_080720D4(struct GameState *gs, s32 typeId);

#endif // GUARD_ENGINE_71454_H
