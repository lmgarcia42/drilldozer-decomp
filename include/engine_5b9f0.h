#ifndef GUARD_ENGINE_5B9F0_H
#define GUARD_ENGINE_5B9F0_H

#include "engine_42000.h"
#include "engine_4804c.h"
#include "engine_4a710.h"
#include "window.h"
#include "text.h"
#include "menu.h"
#include "player_ctrl.h"

#ifndef A_BUTTON
#define A_BUTTON      0x0001
#define B_BUTTON      0x0002
#define SELECT_BUTTON 0x0004
#define R_BUTTON      0x0100
#define L_BUTTON      0x0200
#endif

// Alarm / shutter trigger enemy (0x0805B9F0..0x0805BC28)
struct AlarmTrigger
{
    /* 0x00 */ u16 timer;
    /* 0x02 */ u8 triggered;
    /* 0x04 */ u16 flag;
    /* 0x06 */ u8 group;
    /* 0x08 */ s16 flashTimer;
};

// Drill spin state on the status screen
struct DrillSpin
{
    /* 0x00 */ u32 curKey;
    /* 0x04 */ u32 lastKey;
    /* 0x08 */ u8 maxLevel;
    /* 0x09 */ s8 spinDir;
    /* 0x0A */ u8 holdCount;
    /* 0x0B */ u8 pressTimer;
    /* 0x0C */ u8 releaseTimer;
    /* 0x0D */ u8 shakeFrame;
};

struct DrillSpinParams
{
    /* 0x00 */ u8 maxPress;
    /* 0x01 */ u8 holdTarget;
    /* 0x02 */ u8 maxRelease;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ struct MapOffset shakeOffsets[4];
};

struct DrillGfxEntry
{
    /* 0x00 */ const void *tiles;
    /* 0x04 */ const void *palettes[3];
};

struct StatusSpriteSlot
{
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 tileNum;
    /* 0x04 */ struct SpriteObj *sprite;
};

// Work area for the status / gear screen (size 0x41F0)
struct StatusScreen
{
    /* 0x0000 */ struct GameState *gs;
    /* 0x0004 */ u8 mode;
    /* 0x0005 */ u8 state;
    /* 0x0006 */ u8 step;
    /* 0x0007 */ u8 energyTanks;
    /* 0x0008 */ u8 gearLevel;
    /* 0x0009 */ u8 unk09[2];
    /* 0x000B */ u8 unk0B;
    /* 0x000C */ u8 unk0C;
    /* 0x000D */ u8 isGearUp;
    /* 0x000E */ u8 gearUpId;
    /* 0x000F */ u8 buttonChoice;
    /* 0x0010 */ u8 closeTimer;
    /* 0x0014 */ s32 rotation;
    /* 0x0018 */ struct DrillSpin spin;
    /* 0x0028 */ u16 uiTileNum;
    /* 0x002A */ u16 tankTileNum;
    /* 0x002C */ u16 drillTileNum[2];
    /* 0x0030 */ u8 buttonIds[2];
    /* 0x0032 */ u8 windows[10];
    /* 0x003C */ s8 sparkleDelay[40];
    /* 0x0064 */ struct StatusSpriteSlot sparkleSprites[40];
    /* 0x01A4 */ struct StatusSpriteSlot gearTextSprites[2];
    /* 0x01B4 */ struct SpriteObj *uiSprites[7];
    /* 0x01D0 */ struct SpriteObj *drillSprites[2];
    /* 0x01D8 */ struct SpriteObj *tankSprites[6];
    /* 0x01F0 */ u8 bg1Tilemap[0x1000];
    /* 0x11F0 */ u8 bg0Tilemap[0x1000];
    /* 0x21F0 */ u8 bg2Tilemap[0x2000];
};

struct DrillIcon
{
    /* 0x00 */ u16 tileNum;
    /* 0x04 */ struct SpriteObj *sprite;
};

extern const u8 *const gUnk_0821F214[];
extern const u16 gUnk_08237144[];
extern const u8 gUnk_08237784[];
extern const u8 gUnk_08316984[];
extern const u8 gUnk_08316ED4[];
extern const u8 gUnk_08317084[];
extern const u8 gUnk_08317800[];
extern const u8 gUnk_08318430[];
extern const u8 gUnk_08318E90[];
extern const u8 gUnk_083193D0[];
extern const u8 gUnk_083195E8[];
extern const u8 gUnk_08319764[];
extern const u8 gUnk_08319E64[];
extern const u16 gUnk_0831AA64[];
extern const u16 gUnk_0831BAE4[];
extern const u16 gUnk_0831BB04[];
extern const u16 gUnk_0831BBC4[];
extern const u16 gUnk_0831BC84[][16];
extern const u8 gUnk_0831F3FC[];
extern const u8 gUnk_0831F404[];
extern const u8 gUnk_0831F40C[];
extern const u8 *const gUnk_0831F474[];
extern const u8 *const gUnk_0831F480[];
extern const u8 *const gUnk_0831F490[];
extern const struct AnimCmd *const gUnk_0831F6A8[];
extern const struct AnimCmd *const gUnk_0831F6BC[];
extern const struct AnimCmd *const gUnk_0831F6C4[];
extern const struct AnimCmd gUnk_0831F6CC[];
extern const struct AnimCmd gUnk_0831F6D4[];
extern const struct WindowTemplate gUnk_0831F6DC[];
extern const struct WindowTemplate gUnk_0831F71C[];
extern const struct BgTemplate gUnk_0831F724[];
extern const struct DrillSpinParams gUnk_0831F730[];
extern const struct DrillGfxEntry gUnk_0831F7D0[][3];
extern void (*const gUnk_0831F890[])(struct Task *task, struct StatusScreen *screen);
extern const struct Vec2s gUnk_0831F8AC[];
extern const u8 gUnk_0831F8C8[];
extern const struct AnimCmd gUnk_0831FB70[];
extern const struct AnimCmd gUnk_0831FB88[];
extern const struct AnimCmd gUnk_0831FB90[];
extern const struct AnimCmd gUnk_0831FB98[];
extern const struct Vec2s gUnk_0831FBA0[];
extern const struct Vec2s gUnk_0831FBAC[];
extern const u16 gUnk_08362C90[];
extern const u8 gUnk_0847343C[];

// Alarm trigger enemy
void Sub_0805B9F0(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_0805BA74(struct Enemy *enemy);
void Sub_0805BBD8(struct Enemy *enemy);
u32 Sub_0805BBE8(struct Enemy *enemy);
void Sub_0805BBF4(struct Enemy *enemy);
void Sub_0805BC04(struct Enemy *enemy);

// Status / gear screen
const void *Sub_0805BC28(s32 a, s32 b, s32 c);
const void *Sub_0805BC3C(s32 a, s32 b, s32 c);
s32 Sub_0805BC58(s32 x);
s32 Sub_0805BC64(struct DrillSpin *spin);
struct MapOffset Sub_0805BDA8(s32 level, struct DrillSpin *spin);
void Sub_0805BDD8(u8 level);
void Sub_0805BDF8(struct Task *task, struct StatusScreen *screen);
void Sub_0805BE70(struct Task *task, struct StatusScreen *screen);
void Sub_0805BE88(struct Task *task, struct StatusScreen *screen);
void Sub_0805BEA4(struct Task *task, struct StatusScreen *screen);
void Sub_0805BF88(struct Task *task, struct StatusScreen *screen);
void Sub_0805C0C0(struct Task *task, struct StatusScreen *screen);
void Sub_0805C1CC(struct Task *task, struct StatusScreen *screen);
void Sub_0805C250(struct Task *task, struct StatusScreen *screen);
void Sub_0805C2C4(struct StatusScreen *screen);
void Sub_0805C2F4(struct StatusScreen *screen);
void Sub_0805C328(struct StatusScreen *screen);
void Sub_0805C418(struct StatusScreen *screen);
bool32 Sub_0805C434(struct StatusScreen *screen);
void Sub_0805C57C(struct StatusScreen *screen, u8 state);
void Sub_0805C584(struct StatusScreen *screen, u8 *buf);
void Sub_0805C5DC(struct StatusScreen *screen, u8 *buf);
void Sub_0805C5F8(struct StatusScreen *screen);
void Sub_0805C644(struct StatusScreen *screen);
void Sub_0805C694(struct StatusScreen *screen);
void Sub_0805C6E4(struct StatusScreen *screen);
void Sub_0805C76C(struct StatusScreen *screen);
void Sub_0805C7B8(struct StatusScreen *screen);
void Sub_0805C804(struct StatusScreen *screen);
void Sub_0805C86C(struct StatusScreen *screen);
void Sub_0805C8A0(struct StatusScreen *screen);
void Sub_0805CA14(struct StatusScreen *screen);
void Sub_0805CA5C(struct StatusScreen *screen);
void Sub_0805CCA4(struct StatusScreen *screen);
void Sub_0805CCD8(struct StatusScreen *screen);
void Sub_0805CD90(struct StatusScreen *screen);
void Sub_0805CDC4(struct StatusScreen *screen, u8 hidden);
void Sub_0805CE10(struct GameState *gs, u8 mode);
void Sub_0805CF00(struct GameState *gs, u8 mode, u8 gearUpId);
const u8 *Sub_0805CFCC(s32 map, u8 mode);
const u8 *Sub_0805CFF8(s32 map);
void Sub_0805D004(struct GameState *gs);
void Sub_0805D010(struct DrillIcon *icon, u8 index, s16 x, s16 y, u8 palSlot);
void Sub_0805D10C(struct DrillIcon *icon);
void Sub_0805D130(u8 bg);
void Sub_0805D15C(s32 bg);
void Sub_0805D190(struct StatusScreen *screen, u8 palSlot);
void Sub_0805D3D4(struct StatusScreen *screen);
void Sub_0805D424(struct StatusScreen *screen);

#endif // GUARD_ENGINE_5B9F0_H
