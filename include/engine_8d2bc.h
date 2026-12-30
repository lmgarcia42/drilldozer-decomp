#ifndef GUARD_ENGINE_8D2BC_H
#define GUARD_ENGINE_8D2BC_H

#include "engine_42000.h"

// Boss whose body is drawn on BG3. It owns a core (the part that takes the
// damage), two side parts, an arm sprite and a ring of orbs. What it does is
// given by lists of BgBossActionFunc, one list per mode.

#define BG_BOSS_BG          3
#define BG_BOSS_ORB_COUNT   10
#define BG_BOSS_MAP_TILES   0x400
#define BG_BOSS_MAP_SIZE    (BG_BOSS_MAP_TILES * 2)

struct BgBoss;

// ENEMY_STEP of the boss
enum
{
    BG_BOSS_MODE_START,
    BG_BOSS_MODE_1,
    BG_BOSS_MODE_WAIT,
    BG_BOSS_MODE_3,
    BG_BOSS_MODE_4,
    BG_BOSS_MODE_FIGHT,
    BG_BOSS_MODE_6,
    BG_BOSS_MODE_7,
    BG_BOSS_MODE_DEAD
};

// BgBoss.pose
enum
{
    BG_BOSS_POSE_0,
    BG_BOSS_POSE_1,
    BG_BOSS_POSE_2,
    BG_BOSS_POSE_3,
    BG_BOSS_POSE_4
};

// BgBossView.state
enum
{
    BG_VIEW_HIDDEN,
    BG_VIEW_1,
    BG_VIEW_2,
    BG_VIEW_3,
    BG_VIEW_4,
    BG_VIEW_WIPE_IN,
    BG_VIEW_FLAT,
    BG_VIEW_WIPE_OUT
};

// BgBossOrbs.state
enum
{
    ORBS_HIDDEN,
    ORBS_FRONT,
    ORBS_BACK_START,
    ORBS_BACK,
    ORBS_SPIN_START,
    ORBS_SPIN
};

struct BgBossArm
{
    /* 0x00 */ s32 anim;                        // 0: hidden
    /* 0x04 */ s32 prevAnim;
    /* 0x08 */ struct SpriteObj *sprite;
    /* 0x0C */ struct SpriteAnimState savedAnim;
    /* 0x14 */ void (*getPos)(struct Enemy *enemy, s16 *x, s16 *y);
};

struct BgBossOrbs
{
    /* 0x00 */ u8 state;
    /* 0x01 */ u8 prevState;
    /* 0x02 */ u16 shakeTimer;
    /* 0x04 */ u8 burst;
    /* 0x05 */ u8 angle;
    /* 0x08 */ struct SpriteObj *sprites[BG_BOSS_ORB_COUNT];
    /* 0x30 */ struct SpriteAnimState savedAnims[BG_BOSS_ORB_COUNT];
};

// OBJ tiles and palettes
struct BgBossGfx
{
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 glowTimer;
    /* 0x02 */ u8 palette3D;
    /* 0x03 */ u8 palette55;
    /* 0x04 */ u8 palette56;
    /* 0x05 */ u8 palette58;
    /* 0x06 */ u16 tile06;
    /* 0x08 */ u16 bodyTile;
    /* 0x0A */ u16 closedTileA;
    /* 0x0C */ u16 closedTileC;
    /* 0x0E */ u16 closedTileE;
    /* 0x10 */ u16 openTile;
    /* 0x12 */ u16 tile12;
};

// Body on BG3
struct BgBossView
{
    /* 0x0 */ s32 state;
    /* 0x4 */ s32 prevState;
    /* 0x8 */ s32 timer;                        // or tile frame
    /* 0xC */ u8 frameTimer;
    /* 0xD */ u8 paletteTimer;
    /* 0xE */ u8 step;
    /* 0xF */ u8 bobTimer;
};

struct BgBoss
{
    /* 0x00 */ s32 step;                        // of the current action
    /* 0x04 */ s32 subStep;
    /* 0x08 */ s32 pose;
    /* 0x0C */ s32 timer;
    /* 0x10 */ u8 count;
    /* 0x11 */ u8 shotKind;
    /* 0x12 */ u8 sameShots;
    /* 0x13 */ u8 touched;
    /* 0x14 */ u8 moveDelay;
    /* 0x15 */ u8 shotCount;
    /* 0x16 */ u8 smokeTimer;
    /* 0x17 */ u8 glow;
    /* 0x18 */ s8 smokeSide;
    /* 0x1A */ s16 targetY;
    /* 0x1C */ u8 orbsHurt;
    /* 0x1D */ u8 rounds;
    /* 0x20 */ struct Enemy *shot;
    /* 0x24 */ struct MapOffset orbsPos;        // from the position of the boss
    /* 0x28 */ struct MapOffset bodyPos;
    /* 0x2C */ u16 *tilemap;
    /* 0x30 */ u16 *maps[4];
    /* 0x40 */ struct Enemy *core;
    /* 0x44 */ struct Enemy *sides[2];
    /* 0x4C */ struct BgBossArm *arm;
    /* 0x50 */ struct BgBossOrbs *orbs;
    /* 0x54 */ struct BgBossGfx *gfx;
    /* 0x58 */ struct BgBossView *view;
};

typedef bool32 (*BgBossActionFunc)(struct Enemy *enemy, struct BgBoss *boss);

extern struct Enemy *gUnk_0203916C;                         // 0x0203916C (the boss)
extern struct BgBoss *gUnk_02039170;                        // 0x02039170

extern const u8 gUnk_08234EAC[];                            // 0x08234EAC (palette)
extern const u8 gUnk_08234ECC[];                            // 0x08234ECC (palette)
extern const u8 gUnk_082351EC[];                            // 0x082351EC (palette)
extern const u8 gUnk_083B4C40[];                            // 0x083B4C40 (palettes)
extern const u8 gUnk_083B4D20[];                            // 0x083B4D20 (BG tiles)
extern const u8 gUnk_083BA520[];                            // 0x083BA520 (BG tiles)
extern const u8 gUnk_083BB120[];                            // 0x083BB120 (OBJ tiles)
extern const u8 gUnk_083BB720[];                            // 0x083BB720 (OBJ tiles)
extern const u8 gUnk_083BD520[];                            // 0x083BD520 (OBJ tiles)
extern const u8 gUnk_083BDB20[];                            // 0x083BDB20 (OBJ tiles)
extern const u8 gUnk_083BDBA0[];                            // 0x083BDBA0 (OBJ tiles)
extern const u8 gUnk_083BE3A0[];                            // 0x083BE3A0 (BG tiles)
extern const u8 gUnk_083BE440[];                            // 0x083BE440 (OBJ tiles)
extern const u8 gUnk_083BEA40[];                            // 0x083BEA40 (OBJ tiles)
extern const u16 gUnk_083BEC40[BG_BOSS_MAP_TILES];          // 0x083BEC40
extern const u16 gUnk_083BF440[BG_BOSS_MAP_TILES];          // 0x083BF440
extern const u16 gUnk_083BFC40[BG_BOSS_MAP_TILES];          // 0x083BFC40
extern const u16 gUnk_083C0440[BG_BOSS_MAP_TILES];          // 0x083C0440
extern const struct MapOffset gUnk_083C0CA0[BG_BOSS_ORB_COUNT]; // 0x083C0CA0
extern const struct MapOffset gUnk_083C0CC8[12];            // 0x083C0CC8 (shake)
extern const struct MapOffset gUnk_083C0CF8[4];             // 0x083C0CF8 (explosions)
extern const struct MapOffset gUnk_083C0D08[4];             // 0x083C0D08 (smoke)
extern const struct MapRect gUnk_083C0D18[3];               // 0x083C0D18 (body)
extern const s16 gUnk_083C0D30[12];                         // 0x083C0D30 (height of the shots)
extern const s8 gUnk_083C0D48[14];                          // 0x083C0D48 (bobbing)
extern const u8 gUnk_083C0D56[4];                           // 0x083C0D56 (palette numbers)
extern const u8 *const gUnk_083C0D5C[3];                    // 0x083C0D5C (palettes)
extern const BgBossActionFunc *const gUnk_083C0DD4[9];      // 0x083C0DD4
extern const struct AnimOffsetCmd *const gUnk_083C0E28[3];  // 0x083C0E28
extern const struct SpriteFrameTiles gUnk_083C0E34[];       // 0x083C0E34

void Sub_0808D2BC(struct GameState *gs);
bool32 Sub_0808D330(s32 map);
void Sub_0808D354(struct Enemy *enemy, u32 mode);
u32 Sub_0808D370(struct Enemy *enemy);
bool32 Sub_0808D378(struct Enemy *enemy);
s32 Sub_0808D3B4(struct Enemy *enemy, struct BgBoss *boss);
void Sub_0808D3F0(struct Enemy *enemy, struct MapOffset *out);
void Sub_0808D418(struct Enemy *enemy, s16 *x, s16 *y);
void Sub_0808D440(struct Enemy *enemy, struct MapOffset *out);
void Sub_0808D464(struct GameState *gs, u8 blockId);
void Sub_0808D4A0(u16 typeId);
u16 Sub_0808D4C8(u16 tileCount);
void Sub_0808D4E4(struct Enemy *enemy, struct BgBoss *boss);
bool32 Sub_0808D5F4(struct BgBossView *view);
bool32 Sub_0808D68C(struct BgBossView *view);
void Sub_0808D74C(struct BgBossView *view, s32 kind);
void Sub_0808D798(struct BgBossView *view);
void Sub_0808D7E8(struct BgBossView *view, s32 state);
void Sub_0808D820(struct Enemy *enemy, struct BgBoss *boss, s32 addExtra);
struct BgBossGfx *Sub_0808DA38(void);
void Sub_0808DA48(struct Enemy *enemy, struct BgBoss *boss);
void Sub_0808DAF4(struct Enemy *enemy, struct BgBoss *boss);
void Sub_0808DB7C(struct Enemy *enemy, struct BgBoss *boss);
void Sub_0808DBA0(struct Enemy *enemy, struct BgBoss *boss);
void Sub_0808DC4C(struct Enemy *enemy, struct BgBossArm *arm);
void Sub_0808DCA0(struct Enemy *enemy, struct BgBossArm *arm);
void Sub_0808DCD4(struct Enemy *enemy, struct BgBossArm *arm);
void Sub_0808DD14(struct Enemy *enemy, struct BgBossArm *arm);
void Sub_0808DD30(struct Enemy *enemy, struct BgBossArm *arm);
bool32 Sub_0808DD84(struct Enemy *enemy, struct BgBossArm *arm);
void Sub_0808DD98(struct BgBossArm *arm, s32 anim);
void Sub_0808DDB0(struct Enemy *enemy, struct BgBossArm *arm);
void Sub_0808DDBC(struct Enemy *enemy, struct BgBoss *boss);
void Sub_0808DE48(struct Enemy *enemy, struct BgBoss *boss, s16 x, s16 y);
void Sub_0808DF0C(struct Enemy *enemy, struct BgBoss *boss);
void Sub_0808E100(struct Enemy *enemy, struct BgBoss *boss);
void Sub_0808E134(struct Enemy *enemy, struct BgBoss *boss);
void Sub_0808E168(struct Enemy *enemy, struct BgBoss *boss);
void Sub_0808E1DC(struct Enemy *enemy, u32 state);
void Sub_0808E1EC(struct Enemy *enemy, struct BgBoss *boss);
void Sub_0808E24C(struct Enemy *enemy, s32 side);

#endif // GUARD_ENGINE_8D2BC_H
