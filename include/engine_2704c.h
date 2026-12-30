#ifndef GUARD_ENGINE_2704C_H
#define GUARD_ENGINE_2704C_H

#include "global.h"

// Room object behaviours: drillable blocks and walking enemies.

#define OBJ_DIR_LEFT 2

struct ObjVec
{
    /* 0x00 */ s16 x;
    /* 0x02 */ s16 y;
};

struct ObjRect
{
    /* 0x00 */ s16 top;
    /* 0x02 */ s16 bottom;
    /* 0x04 */ s16 left;
    /* 0x06 */ s16 right;
};

struct SpriteSpan
{
    /* 0x00 */ s16 bottom;
    /* 0x02 */ s16 top;
    /* 0x04 */ s16 right;
    /* 0x06 */ s16 left;
};

struct ObjSprite
{
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 hidden;
    /* 0x02 */ u8 unk02;
    /* 0x03 */ u8 drawOrder;
    /* 0x04 */ u8 unk04;
    /* 0x05 */ u8 unk05;
    /* 0x06 */ u8 unk06[2];
    /* 0x08 */ u8 frame;
    /* 0x09 */ u8 unk09;
    /* 0x0A */ u8 frameTimer;
    /* 0x0B */ u8 flip;
    /* 0x0C */ u8 unk0C[2];
    /* 0x0E */ u8 finished;
    /* 0x0F */ u8 unk0F;
    /* 0x10 */ u16 baseTile;
    /* 0x12 */ u16 tileCount;
    /* 0x14 */ s16 originX;
    /* 0x16 */ s16 originY;
    /* 0x18 */ s16 x;
    /* 0x1A */ s16 y;
    /* 0x1C */ u16 width;
    /* 0x1E */ u16 height;
    /* 0x20 */ u16 attr0;
    /* 0x22 */ u16 attrX:9;
    /* 0x23 */ u16 matrixNum:5;           // 8 flips horizontally, 16 vertically
    /* 0x23 */ u16 size:2;
    /* 0x24 */ u16 tileNum:10;
    /* 0x25 */ u16 priority:2;
    /* 0x25 */ u16 palette:4;
    /* 0x26 */ u8 unk26[2];
    /* 0x28 */ const void *gfx;
};

struct ObjSpriteSave
{
    /* 0x00 */ u32 unk00[2];
};

// Packed description of one hit
struct HitInfo
{
    /* 0x00 */ u32 unk0:20;
    /* 0x02 */ u32 power:4;
    /* 0x03 */ u32 dir:4;
    /* 0x03 */ u32 unk28:4;
};

struct RoomInfo
{
    /* 0x00 */ u8 unk00[0x34];
    /* 0x34 */ void *layer;
};

struct RoomObj
{
    /* 0x00 */ u8 unk00[0xC];
    /* 0x0C */ struct RoomInfo *room;
    /* 0x10 */ u8 unk10[4];
    /* 0x14 */ u8 id;
    /* 0x15 */ u8 unk15[0xB];
    /* 0x20 */ struct ObjVec home;
    /* 0x24 */ struct ObjVec pos;
    /* 0x28 */ struct ObjVec prevPos;
    /* 0x2C */ struct ObjRect bodyRect;
    /* 0x34 */ struct ObjRect attackRect;
    /* 0x3C */ struct ObjRect hitRect;
    /* 0x44 */ u16 fracX;
    /* 0x46 */ s16 fixedX;
    /* 0x48 */ u16 fracY;
    /* 0x4A */ s16 fixedY;
    /* 0x4C */ s32 velX;
    /* 0x50 */ s32 velY;
    /* 0x54 */ s8 dir;
    /* 0x55 */ u8 unk55;
    /* 0x56 */ s16 hp;
    /* 0x58 */ s16 maxHp;
    /* 0x5A */ u8 unk5A[2];
    /* 0x5C */ s32 fallSpeed;
    /* 0x60 */ s16 unk60;
    /* 0x62 */ u8 unk62[6];
    /* 0x68 */ u8 unk68;
    /* 0x69 */ u8 unk69[7];
    /* 0x70 */ u8 flags;
    /* 0x71 */ u8 unk71[2];
    /* 0x73 */ u8 timer;
    /* 0x74 */ u8 step;
    /* 0x75 */ u8 unk75;
    /* 0x76 */ u8 state;
    /* 0x77 */ u8 unk77;
    /* 0x78 */ u8 anim;
    /* 0x79 */ u8 unk79[3];
    /* 0x7C */ u32 data[1];             // behaviour specific, variable size
};

// Halves of a 16.16 fixed point value
#define FIXED_INT(value)  (((s16 *)&(value))[1])
#define FIXED_FRAC(value) (((s16 *)&(value))[0])

#define OBJ_DATA(type, obj) ((struct type *)(obj)->data)

struct AnimFrame
{
    /* 0x00 */ u8 unk00[3];
    /* 0x03 */ u8 flags;
};

struct BlockAData
{
    /* 0x00 */ struct ObjSprite *sprite;
    /* 0x04 */ u8 hit;
    /* 0x05 */ u8 unk05[3];
    /* 0x08 */ struct HitInfo hitInfo;
    /* 0x0C */ u8 unk0C[4];
    /* 0x10 */ struct ObjSpriteSave save;
    /* 0x18 */ s16 spriteX;
    /* 0x1A */ s16 spriteY;
};

struct ShutterData
{
    /* 0x00 */ struct ObjSprite *sprite;
    /* 0x04 */ struct ObjSprite *sprite2;
    /* 0x08 */ struct RoomObj *child;
    /* 0x0C */ s16 spriteX;
    /* 0x0E */ s16 spriteY;
    /* 0x10 */ s16 sprite2X;
    /* 0x12 */ s16 sprite2Y;
    /* 0x14 */ u8 hit;
    /* 0x15 */ u8 flip;
    /* 0x16 */ s16 targetY;
    /* 0x18 */ struct HitInfo hitInfo;
    /* 0x1C */ struct ObjSpriteSave save;
    /* 0x24 */ u16 kind;
    /* 0x26 */ u8 hasSprite2;
    /* 0x27 */ u8 unk27;
    /* 0x28 */ s16 maxHp;
};

struct ShutterChildData
{
    /* 0x00 */ struct ObjSprite *sprite;
    /* 0x04 */ struct ObjSprite *sprite2;
    /* 0x08 */ struct RoomObj *parent;
};

struct WalkerData
{
    /* 0x00 */ u32 unk00;
    /* 0x04 */ struct ObjSprite *sprite;
    /* 0x08 */ struct ObjRect range;
    /* 0x10 */ u8 hitState[4];
    /* 0x14 */ struct ObjSpriteSave save;
};

struct WalkerState
{
    /* 0x00 */ bool32 (*update)(struct RoomObj *obj, struct WalkerData *data);
    /* 0x04 */ u8 animLeft;
    /* 0x05 */ u8 animRight;
    /* 0x06 */ u8 paletteAnim;
};

// Five sprite enemy that carries a shield object in front of it
struct ShielderData
{
    /* 0x00 */ struct ObjSprite *sprites[5];
    /* 0x14 */ struct ObjSprite *marker;
    /* 0x18 */ struct RoomObj *shield;
    /* 0x1C */ s8 shieldOffsetY;
    /* 0x1D */ u8 cooldown;
    /* 0x1E */ u8 oddStep:1;
    /* 0x1E */ u8 turning:1;
    /* 0x1E */ u8 pushX:1;
    /* 0x1E */ u8 pushed:1;
    /* 0x1E */ u8 staggered:1;
    /* 0x1F */ u8 flash;
    /* 0x20 */ struct ObjSpriteSave saves[5];
};

struct Shield
{
    /* 0x00 */ struct ObjSprite *sprite;
    /* 0x04 */ s16 hp;
    /* 0x06 */ s16 maxHp;
    /* 0x08 */ u8 unk08[0xC];
};

struct ShieldData
{
    /* 0x00 */ struct RoomObj *owner;
    /* 0x04 */ struct Shield shield;
    /* 0x18 */ u8 broken:1;
    /* 0x18 */ u8 gone:1;
    /* 0x18 */ u8 struck:1;
    /* 0x19 */ u8 flash;
};

struct SpriteSpec
{
    /* 0x00 */ u8 unk00;
    /* 0x01 */ u8 unk01;
    /* 0x02 */ u8 palette;
    /* 0x03 */ u8 unk03;
};

// Hovering enemy that drops on the player
struct DropperData
{
    /* 0x00 */ struct ObjSprite *sprite;
    /* 0x04 */ u8 mode;
    /* 0x06 */ s16 x;
    /* 0x08 */ s16 y;
    /* 0x0A */ u8 unk0A[2];
    /* 0x0C */ s16 floorY;
    /* 0x0E */ u8 anim;
    /* 0x0F */ u8 dir;
    /* 0x10 */ u8 timer;
    /* 0x14 */ struct ObjRect range;
    /* 0x1C */ u8 kind;
    /* 0x20 */ struct ObjSpriteSave save;
};

struct HopperData
{
    /* 0x00 */ struct ObjSprite *sprite;
    /* 0x04 */ u8 hops;
    /* 0x05 */ u8 hitState;
    /* 0x06 */ u8 loops;
    /* 0x08 */ struct ObjSpriteSave save;
};

struct HopperState
{
    /* 0x00 */ u32 unk00;
    /* 0x04 */ s32 (*update)(struct RoomObj *obj, struct HopperData *data);
    /* 0x08 */ u8 canFall;
    /* 0x09 */ u8 flash;
    /* 0x0A */ u8 anim;
};

struct FanfareEntry
{
    /* 0x00 */ u16 song;
    /* 0x02 */ u16 delay;
};

struct SongPlayer
{
    /* 0x00 */ void *songHeader;
    /* 0x04 */ u32 status;
};

#define SONG_STATUS_PAUSED 0x80000000
#define SONG_STATUS_TRACKS 0x0000FFFF

struct Song
{
    /* 0x00 */ void *header;
    /* 0x04 */ u16 player;
    /* 0x06 */ u16 unk06;
};

struct EffectTask
{
    /* 0x00 */ u8 unk00[0x10];
    /* 0x10 */ s32 x;
    /* 0x14 */ s32 y;
    /* 0x18 */ s32 arg;
};

struct DebrisPool
{
    /* 0x00 */ struct EffectTask *tasks[24];
    /* 0x60 */ u8 next;
    /* 0x61 */ u8 priority;
};

typedef void (*ShielderFunc)(struct RoomObj *obj, struct ShielderData *data);

extern struct DebrisPool *gUnk_02035894;
extern u8 gSoundMainDisabled;
extern const struct Song gSongTable[];
extern const u8 gUnk_0824A480[];
extern const u8 gUnk_0824B700[];
extern const u8 gUnk_0824BB00[];
extern const u8 gUnk_0824BD80[];
extern u16 gUnk_030012A8;
extern u8 gUnk_03005440;
extern struct SongPlayer gUnk_03006AD0;
extern struct SongPlayer gUnk_03006B10;
extern struct SongPlayer gUnk_03006B50;
extern struct SongPlayer gUnk_03006B90;
extern struct SongPlayer gUnk_03006BE0;
extern const s32 gUnk_082487FC[];
extern const struct ObjRect gUnk_08248808;
extern const ShielderFunc gUnk_08248810[];
extern const struct AnimFrame gUnk_0824892C[];
extern const struct AnimFrame gUnk_082489B4[];
extern const u8 gUnk_08248964[];
extern const u8 gUnk_082489C4[];
extern const struct AnimFrame gUnk_08248A04[][6];
extern const struct AnimFrame gUnk_08248A7C[][6];
extern const struct AnimFrame gUnk_08248AF4[][6];
extern const struct AnimFrame gUnk_08248B6C[][6];
extern const struct AnimFrame gUnk_08248BE4[][20];
extern const struct AnimFrame gUnk_08248D74[][6];
extern const struct AnimFrame gUnk_08248DEC[][4];
extern const u8 gUnk_08248E3C[];
extern const struct AnimFrame gUnk_08248E44[];
extern const u8 gUnk_08248E4C[];
extern const struct AnimFrame *const gUnk_08248EA4[][2];
extern const struct HopperState gUnk_082498E4[];
extern const void *const gUnk_08249A08[];
extern const struct FanfareEntry gUnk_0824A444[4];
extern const struct AnimFrame gUnk_082C42F0[];
extern const s8 gUnk_082C4310[];
extern const void *const gUnk_08245A40[];
extern const u8 gUnk_08246EAC[];
extern const u8 gUnk_08246ED4[];
extern const struct AnimFrame *const gUnk_08246F44[];
extern const struct WalkerState gUnk_08246F64[];
extern const void *const gUnk_082487B4[];

void SpriteAnim_Start(struct ObjSprite *sprite, s32 a1, s32 a2);
void SpriteAnim_Update(struct ObjSprite *sprite, const void *anim);
void SpriteAnim_ApplyFrame(struct ObjSprite *sprite, const void *anim);
void SpriteAnimOffset_Update(struct ObjSprite *sprite, const void *anim, s32 a2);
void Sprite_GetScreenPos(struct ObjSprite *sprite, s16 *x, s16 *y);
void Dma_RequestCopy(const void *src, void *dest, u32 size, u32 a3);
void *AllocZeroed(u32 size);
void Free(void *ptr);
u16 Sub_080065D0(s32 tile, s32 count, s32 a2);
void Sub_080066B8(s32 tile, s32 count);
u8 *Sprite_GetTileBase(void);
s32 GameState_IsMenuOpen(void);
void Sub_0800F7AC(struct ObjVec *out, s16 x, s16 y);
void Sub_0807E4B4(struct EffectTask *task);
s32 Sub_080A2358(void);
void m4aSongNumStart(u16 song);
void m4aSongNumStop(u16 song);
void m4aMPlayTempoControl(struct SongPlayer *player, u16 tempo);
void m4aMPlayPanpotControl(struct SongPlayer *player, u16 tracks, s8 pan);
void CpuSet(const void *src, void *dest, u32 control);
s16 SinDeg(u16 angle);
u16 Random(void);
struct ObjSprite *Sprite_CreateWithAnim(const struct SpriteSpec *spec, s16 x, s16 y, s32 a3);
void Sprite_AllocTiles(struct ObjSprite *sprite, const void *anim, s32 a2, s32 a3, s32 a4);
void SpriteAnimOffset_ApplyFrame(struct ObjSprite *sprite, const void *anim, s32 a2);
void SpriteAnimOffset_UpdateAndApply(struct ObjSprite *sprite, const void *anim, s32 a2);
void Sprite_Destroy(struct ObjSprite *sprite);
void GameState_Get(void);
u8 Sub_0800DDD4(struct RoomInfo *room, struct ObjRect *rect);
void Sub_08012568(u8 id, s16 value);
s16 Sub_08012688(s32 a0);
s32 Sub_08012810(s32 a0);
void Sub_08012BAC(struct ObjVec *pos, s16 x, s16 y);
s16 Sub_08015EB8(void *layer, s32 a1);
s32 Player_GetDrillGear(struct RoomInfo *room);
s32 Sub_0801B5D0(struct RoomObj *obj, struct HitInfo *hitInfo);
s32 Sub_0801B670(struct RoomObj *obj);
void Sub_0801BE08(struct RoomObj *obj);
void Sub_0801BF10(struct RoomInfo *room, struct ObjVec *pos);
s32 Sub_0801BFC0(struct RoomObj *obj, u8 *flash, s32 a2);
void Sub_0801C010(struct RoomObj *obj, u8 *flash);
u8 Sub_0801C0E4(struct RoomObj *obj);
void Sub_0801C128(struct RoomObj *obj, s32 a1, s32 a2);
s32 Sub_0801C56C(struct RoomObj *obj, struct ObjRect *range);
s32 Sub_0801C654(struct RoomObj *obj);
s32 Sub_0801C88C(struct RoomObj *obj);
s32 Sub_0801C9B4(struct RoomObj *obj);
u8 Sub_0802A03C(void);
s32 Sub_080304C8(struct RoomInfo *room);
void Sub_080323AC(struct RoomInfo *room, s32 a1, s32 a2);
void Sub_08044E08(struct RoomObj *obj, struct Shield *shield);
void Sub_08044E30(struct Shield *shield);
void Sub_08044E64(struct Shield *shield);
void Sub_08044E70(struct Shield *shield, s32 a1, s32 a2, s32 a3, s32 a4);
void Sub_08044E8C(struct RoomObj *obj, struct Shield *shield);
s32 Sub_08044FBC(struct Shield *shield);
void Sub_08044FD8(struct RoomObj *obj, struct Shield *shield, s32 gear, s32 power, s32 a4);
s32 Sub_08045014(struct Shield *shield, s32 a1);
void Sub_0804503C(struct RoomObj *obj, struct Shield *shield, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6);
void Sub_080450C0(struct RoomObj *obj, struct Shield *shield, s32 a2);
s32 Sub_080562A8(struct RoomObj *obj);
void Sub_08076330(void);
void Sub_0807E508(void);
void m4aMPlayContinue(struct SongPlayer *player);
void m4aMPlayFadeOut(struct SongPlayer *player, u16 speed);
void m4aMPlayFadeOutTemporarily(struct SongPlayer *player, u16 speed);
void m4aMPlayFadeIn(struct SongPlayer *player, u16 speed);
void m4aMPlayImmInit(struct SongPlayer *player);
void m4aMPlayStop(struct SongPlayer *player);
void m4aMPlayVolumeControl(struct SongPlayer *player, u16 tracks, u16 volume);
s32 Mod(s32 a, s32 b);
void Sub_0800FA88(struct RoomInfo *room, struct ObjVec *pos, s32 solid);
void Sub_08010A64(s32 a0, s32 a1, s32 a2, s32 a3);
void Sub_080117BC(struct RoomInfo *room, struct ObjVec *pos);
void Sub_08012B84(struct ObjRect *rect, s16 left, s16 top, s16 right, s16 bottom);
void Sub_08012C08(struct ObjRect *rect, struct ObjVec *pos, s32 halfWidth, s32 halfHeight);
s32 Sub_08012D78(struct ObjRect *a, struct ObjRect *b);
u32 Sub_080175B8(struct RoomInfo *room);
void Sub_0801AED0(struct RoomObj *obj, s32 a1);
void Sub_0801AEF0(struct RoomObj *obj, struct ObjSprite *sprite);
struct ObjSprite *Sub_0801AF20(struct RoomObj *obj, s32 a1);
void Sub_0801B064(struct ObjSprite *sprite);
void Sub_0801B09C(struct ObjSprite *sprite, u8 flash);
void Sub_0801B0B4(u8 id);
void Sub_0801B1C4(struct RoomObj *obj);
struct RoomObj *Sub_0801B2C4(struct RoomObj *obj, s32 type, u16 arg, s16 x, s16 y);
s32 Sub_0801B4B4(struct RoomObj *obj, struct HitInfo *hitInfo, u16 a2);
s32 Sub_0801BBE4(struct RoomObj *obj);
void Sub_0801BE28(struct RoomObj *obj);
void Sub_0801BEE4(struct RoomObj *obj, struct HitInfo *hitInfo, s16 *a2, s16 *a3);
void Sub_0801BF48(struct ObjSpriteSave *save, struct ObjSprite *sprite);
void Sub_0801BF58(struct ObjSpriteSave *save, struct ObjSprite *sprite);
void Sub_0801C17C(struct RoomObj *obj);
void Sub_0801C194(struct RoomObj *obj);
s32 Sub_0801C340(struct RoomObj *obj);
s32 Sub_0801C49C(struct RoomObj *obj);
s32 Sub_0801C72C(struct RoomObj *obj, struct ObjRect *range);
s32 Sub_0801C7E4(struct RoomObj *obj, s32 a1);
s32 Sub_0801CA54(struct RoomObj *obj, s32 a1);
s32 Sub_0801CAFC(struct RoomObj *obj, u8 *a1);
void Sub_0801CC44(struct RoomObj *obj, u8 *a1);
void Sub_0801CE04(struct RoomObj *obj);
s32 Sub_0801CE10(struct RoomObj *obj);
void Sub_0802E57C(struct RoomInfo *room, struct ObjRect *rect);
s32 Sub_080561A4(struct RoomObj *obj);
s32 Sub_08056294(struct RoomObj *obj, struct ObjRect *rect);
void Sub_0807DBF0(struct RoomInfo *room, s16 from, s16 to, s16 max);
bool32 Sub_0802A568(void *arg, s16 x, s16 y, s8 dir, s8 strength, u8 small, u8 delay);

// Defined in engine_2704c.c
void Sub_0802704C(struct RoomObj *obj);
void Sub_08027088(struct RoomObj *obj);
void Sub_080270B4(struct RoomObj *obj);
s32 Sub_08027104(void);
s32 Sub_08027108(struct RoomObj *obj, struct HitInfo *hitInfo);
bool32 Sub_08027178(struct RoomObj *obj);
void Sub_080271A0(struct RoomObj *obj, u8 *kind);
void Sub_080272A4(struct RoomObj *obj);
void Sub_08027484(struct RoomObj *obj);
void Sub_080274D4(struct RoomObj *obj);
void Sub_08027540(struct RoomObj *obj);
void Sub_08027580(struct RoomObj *obj);
s32 Sub_08027650(struct RoomObj *obj, struct HitInfo *hitInfo);
bool32 Sub_080276E8(struct RoomObj *obj);
bool32 Sub_08027710(struct RoomObj *obj, struct ShutterData *data);
bool32 Sub_08027730(struct RoomObj *obj, struct ShutterData *data);
void Sub_08027784(struct RoomObj *obj, struct ShutterData *data);
void Sub_08027890(struct RoomObj *obj, u8 *kind);
void Sub_08027978(struct RoomObj *obj);
void Sub_08027A44(struct RoomObj *obj);
void Sub_08027A84(struct RoomObj *obj);
bool32 Sub_08027A90(struct ObjSprite *sprite);
void Sub_08027B10(struct RoomObj *obj);
void Sub_08027B54(struct RoomObj *obj);
void Sub_08027BB4(struct RoomObj *obj, struct WalkerData *data);
void Sub_08027BDC(struct RoomObj *obj, struct WalkerData *data);
void Sub_08027C30(struct RoomObj *obj);
void Sub_08027CC8(struct RoomObj *obj);
bool32 Sub_08027DC0(struct RoomObj *obj, struct WalkerData *data);
bool32 Sub_08027E08(struct RoomObj *obj, struct WalkerData *data);
bool32 Sub_08027ED8(struct RoomObj *obj);
bool32 Sub_08027EF0(struct RoomObj *obj, struct WalkerData *data);
bool32 Sub_08027F74(struct RoomObj *obj);
bool32 Sub_08027F94(struct RoomObj *obj);
bool32 Sub_08027FB4(struct RoomObj *obj);
bool32 Sub_08027FE0(struct RoomObj *obj);
bool32 Sub_08027FFC(struct RoomObj *obj);
bool32 Sub_0802801C(struct RoomObj *obj, struct WalkerData *data);
void Sub_08028048(s32 *speed, s16 *accel);
bool32 Sub_08028064(struct RoomObj *obj, struct WalkerData *data);
bool32 Sub_080280D4(struct RoomObj *obj, struct WalkerData *data);
void Sub_080280F4(struct RoomObj *obj);
void Sub_08028104(struct RoomObj *obj);
void Sub_08028120(struct RoomObj *obj);
bool32 Sub_08028164(struct RoomObj *obj, s32 a1);
s32 Sub_08028198(struct RoomObj *obj, struct HitInfo *hitInfo);
s32 Sub_080281C4(struct RoomObj *obj);
void Sub_080281F0(struct RoomObj *obj, u16 *arg);
void Sub_080282E4(struct RoomObj *obj);
void Sub_080283D0(struct RoomObj *obj);
bool32 Sub_080283FC(struct RoomObj *obj, s32 a1);
s32 Sub_0802840C(struct RoomObj *obj, struct HitInfo *hitInfo);
s32 Sub_08028458(struct RoomObj *obj, struct ObjRect *rect);
void Sub_08028530(struct RoomObj *obj);
void Sub_08028568(struct RoomObj *obj);
bool32 Sub_080285C0(struct RoomObj *obj, struct ShielderData *data);
bool32 Sub_08028648(struct RoomObj *obj, struct ShielderData *data);
bool32 Sub_080286CC(struct RoomObj *obj);
bool32 Sub_080286E8(struct RoomObj *obj, struct ShielderData *data);
bool32 Sub_0802874C(struct RoomObj *obj, struct ShielderData *data);
bool32 Sub_08028790(struct RoomObj *obj, struct ShielderData *data);
bool32 Sub_08028804(struct RoomObj *obj, struct ShielderData *data);
void Sub_08028858(struct RoomObj *obj, u32 state);
struct ObjSprite *Sub_08028878(struct RoomObj *obj, const void *anim);
void Sub_080288F8(struct RoomObj *obj, struct ShielderData *data);
void Sub_080289A0(struct RoomObj *obj, struct ShielderData *data);
void Sub_080289D0(struct RoomObj *obj, struct ShielderData *data);
void Sub_08028A74(struct RoomObj *obj, struct ShielderData *data);
void Sub_08028A9C(struct RoomObj *obj, u32 priority);
void Sub_08028B0C(struct RoomObj *obj, struct ShielderData *data, u32 anim);
void Sub_08028B2C(struct RoomObj *obj);
void Sub_08028B84(struct RoomObj *obj, struct ShielderData *data, bool32 reset);
void Sub_08028D50(struct RoomObj *obj, u16 *arg);
void Sub_08028DC0(struct RoomObj *obj);
void Sub_08028E90(struct RoomObj *obj);
s32 Sub_08028E9C(void);
s32 Sub_08028EA0(struct RoomObj *obj, struct HitInfo *hitInfo);
void Sub_08029010(struct RoomObj *obj);
void Sub_0802901C(struct RoomObj *obj);
void Sub_08029038(struct RoomObj *obj, struct ShieldData *data);
void Sub_08029060(struct RoomObj *obj);
s32 Sub_080290A4(struct RoomObj *obj);
void Sub_080290D0(struct RoomObj *obj, struct ShieldData *data);
void Sub_080290F0(struct RoomObj *obj, u32 priority);
s16 Sub_0802910C(struct RoomObj *obj, struct DropperData *data);
s32 Sub_08029140(struct RoomObj *obj);
s32 Sub_08029158(struct RoomObj *obj, struct DropperData *data);
bool32 Sub_080291AC(struct RoomObj *obj, struct DropperData *data);
void Sub_080291CC(struct RoomObj *obj);
s32 Sub_08029230(struct RoomObj *obj, struct ObjRect *range);
void Sub_08029260(struct RoomObj *obj);
void Sub_08029538(struct RoomObj *obj);
void Sub_0802954C(struct RoomObj *obj);
void Sub_0802956C(struct RoomObj *obj);
bool32 Sub_080295C8(struct RoomObj *obj, s32 a1);
s32 Sub_08029610(struct RoomObj *obj, struct HitInfo *hitInfo);
s32 Sub_08029634(struct RoomObj *obj);
void Sub_08029658(struct RoomObj *obj, struct HopperData *data);
void Sub_08029668(s32 *speed, s16 *accel);
void Sub_08029684(struct RoomObj *obj, struct HopperData *data);
void Sub_080296A4(struct RoomObj *obj);
void Sub_08029714(struct RoomObj *obj);
void Sub_0802980C(struct RoomObj *obj);
void Sub_08029818(struct RoomObj *obj);
void Sub_08029830(struct RoomObj *obj);
bool32 Sub_08029870(struct RoomObj *obj, s32 a1);
s32 Sub_08029890(struct RoomObj *obj, struct HitInfo *hitInfo);
s32 Sub_080298BC(struct RoomObj *obj);
s32 Sub_080298E8(struct RoomObj *obj);
s32 Sub_08029904(struct RoomObj *obj, struct HopperData *data);
s32 Sub_08029944(struct RoomObj *obj, struct HopperData *data);
s32 Sub_08029970(struct RoomObj *obj, struct HopperData *data);
s32 Sub_08029A18(struct RoomObj *obj);
s32 Sub_08029A38(struct RoomObj *obj);
s32 Sub_08029A60(struct RoomObj *obj);
s32 Sub_08029A7C(struct RoomObj *obj);
s32 Sub_08029AA8(struct RoomObj *obj, struct HopperData *data);
s32 Sub_08029AD0(struct RoomObj *obj, struct HopperData *data);
void Sub_08029AF0(u8 muted);
u8 Sub_08029AFC(void);
void Sub_08029B08(void);
void Sub_08029B14(void);
void Sub_08029B20(u16 song);
bool32 Sub_08029B70(u8 resume);
void Sub_08029BA8(void);
void Sub_08029BB4(u16 song);
void Sub_08029BC4(void);
void Sub_08029BE4(u16 song, u8 speed);
void Sub_08029C2C(u8 speed);
void Sub_08029C44(u8 speed);
void Sub_08029C5C(u8 speed);
void Sub_08029CA8(u8 speed);
bool32 Sub_08029CE8(void);
bool32 Sub_08029D10(void);
void Sub_08029D38(u8 speed);
void Sub_08029D50(u8 speed);
void Sub_08029D68(u8 speed);
void Sub_08029DB4(u8 speed);
void Sub_08029DF4(u8 speed);
bool32 Sub_08029E18(void);
void Sub_08029E34(u16 song);
void Sub_08029E54(u16 song);
void Sub_08029E7C(u16 song, s8 pan);
void Sub_08029ED0(u16 song, s8 pan);
void Sub_08029F04(u16 song, s8 pan);
void Sub_08029F38(s8 pan);
void Sub_0802A090(void);
void Sub_0802A0A0(void);
void Sub_0802A0B0(u16 song);
void Sub_0802A144(u16 tempo);
void Sub_0802A15C(void);
void Sub_0802A180(void);
void Sub_0802A1A0(u8 player, u16 volume);
void Sub_0802A210(u16 song);
void Sub_0802A230(u16 song);
void Sub_0802A250(void);
void Sub_0802A2D0(void);
void Sub_0802A304(void *arg, struct ObjVec *pos, s8 dir, s8 strength, u8 small);
void Sub_0802A4D4(void);
void Sub_0802A4F0(void);
void Sub_0802A54C(void);
void Sub_0802A564(void);

#endif // GUARD_ENGINE_2704C_H
