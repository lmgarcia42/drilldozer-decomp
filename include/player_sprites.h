#ifndef GUARD_PLAYER_SPRITES_H
#define GUARD_PLAYER_SPRITES_H

#include "global.h"
#include "math_rng.h"
#include "sprite_core.h"
#include "map_layer.h"

// The three sprites the player is drawn with: positions, priorities, palettes,
// affine matrices, and animation lookup tables.

#define PLAYER_SPRITE_COUNT  3
#define PLAYER_TILE_COUNT    112

struct Room;
struct Player;

typedef void (*PlayerSpriteFunc)(struct Player *player);

// The offsets of one sprite are added up to get its position
struct PlayerSpriteOffset
{
    /* 0x0 */ struct MapOffset base;     // from the animation
    /* 0x4 */ struct MapOffset unk4;
    /* 0x8 */ struct MapOffset center;   // only for affine sprites
    /* 0xC */ struct MapOffset unkC;
};

// Sprite-related fields of engine_0f07c.h's struct Player (same object).
struct Player
{
    /* 0x000 */ u8 unk000[0x30];
    /* 0x030 */ struct Room *room;
    /* 0x034 */ u8 unk034[0x114];
    /* 0x148 */ struct MapOffset unk148;
    /* 0x14C */ u8 unk14C[0xA8];
    /* 0x1F4 */ u32 unk1F4;
    /* 0x1F8 */ u32 unk1F8;
    /* 0x1FC */ u32 unk1FC;
    /* 0x200 */ s32 anim;
    /* 0x204 */ s32 prevAnim;
    /* 0x208 */ u8 unk208[8];
    /* 0x210 */ u32 unk210;
    /* 0x214 */ u32 unk214;
    /* 0x218 */ u32 unk218;
    /* 0x21C */ u32 unk21C;
    /* 0x220 */ u8 unk220[0xC];
    /* 0x22C */ s32 paletteId;
    /* 0x230 */ s32 unk230;
    /* 0x234 */ s32 unk234;
    /* 0x238 */ u32 hideFlags;
    /* 0x23C */ u8 unk23C[0x20];
    /* 0x25C */ u8 spritePriorities[PLAYER_SPRITE_COUNT];
    /* 0x260 */ struct PlayerSpriteOffset spriteOffsets[PLAYER_SPRITE_COUNT];
    /* 0x290 */ u32 unk290;
    /* 0x294 */ u32 unk294[PLAYER_SPRITE_COUNT];
    /* 0x2A0 */ u32 unk2A0[PLAYER_SPRITE_COUNT];
    /* 0x2AC */ struct SpriteObj *sprites[PLAYER_SPRITE_COUNT];
    /* 0x2B8 */ struct SpriteObj savedSprites[PLAYER_SPRITE_COUNT];
    /* 0x348 */ struct SpriteAffineState savedAffine[PLAYER_SPRITE_COUNT];
    /* 0x36C */ u32 unk36C;
    /* 0x370 */ PlayerSpriteFunc spriteCallback;
    /* 0x374 */ u8 unk374[0x28];
    /* 0x39C */ u8 unk39C[0x24];
};

struct PlayerAnim
{
    /* 0x00 */ u8 unk00[0x18];
    /* 0x18 */ u32 flags;
    /* 0x1C */ u8 unk1C[0xC];
    /* 0x28 */ const struct MapOffset *spriteOffsets;
};

struct PlayerPalette
{
    /* 0x0 */ const void *common;
    /* 0x4 */ const void *const *variants;
    /* 0x8 */ u32 unk8;
};

// x, y, offsetX, offsetY, centerX and centerY of a SpriteObj
struct SpritePositions
{
    s16 values[6];
};

#define SPRITE_POSITIONS(sprite) ((struct SpritePositions *)&(sprite)->x)

extern const s32 gUnk_0823E1F0[];                           // 0x0823E1F0 (palette by player form)
extern const u8 gUnk_0823E1FC[];                            // 0x0823E1FC
extern const u8 gUnk_0823E200[];                            // 0x0823E200
extern const u8 gUnk_0823E204[];                            // 0x0823E204
extern const u8 gUnk_0823E208[];                            // 0x0823E208
extern const u8 gUnk_0823E210[];                            // 0x0823E210
extern const u8 gUnk_0823E218[];                            // 0x0823E218
extern const u8 gUnk_0823E220[][2];                         // 0x0823E220 ({facing, anim} by direction - 2)
extern const u32 gUnk_0823E230[][4];                        // 0x0823E230
extern const u8 gUnk_0823E290[];                            // 0x0823E290
extern const u8 gUnk_0823E294[];                            // 0x0823E294
extern const u8 gUnk_0823E298[][2];                         // 0x0823E298 ({facing, anim} by direction - 2)
extern const u32 gUnk_0823E2A4[][4];                        // 0x0823E2A4
extern const u8 gUnk_0823E2E4[];                            // 0x0823E2E4
extern const u8 gUnk_0823E2E8[];                            // 0x0823E2E8
extern const u8 gUnk_0823E2EC[];                            // 0x0823E2EC
extern const u32 gUnk_0823E320[];                           // 0x0823E320
extern const u32 gUnk_0823E340[];                           // 0x0823E340
extern const s32 gUnk_0823E360[][3];                        // 0x0823E360 (sprite priorities by player form)
extern const struct SpriteTemplate gUnk_0827B0F4;           // 0x0827B0F4
extern const u8 gUnk_0827B0F8[];                            // 0x0827B0F8
extern const struct SpriteTemplate gUnk_0827B680;           // 0x0827B680
extern const u8 gUnk_0827B684[];                            // 0x0827B684
extern const struct SpriteTemplate gUnk_0827BA9C;           // 0x0827BA9C
extern const u8 gUnk_0827BAA0[];                            // 0x0827BAA0
extern const struct PlayerPalette gPlayerPalettes[];        // 0x0827BCEC
extern const struct ObjAffineSrcData gUnk_08398160[];       // 0x08398160

// Functions
void Sub_08020700(struct Player *player);
void Sub_08020720(struct Player *player);
void Sub_08020784(struct Player *player);
void Sub_08020814(struct Room *room);
void Sub_08020818(struct Player *player);
void Sub_08020824(struct Player *player);
void Sub_08020840(struct Player *player, PlayerSpriteFunc callback);
void Sub_0802084C(struct Player *player);
void Sub_08020920(struct Player *player);
void Sub_08020A08(struct Player *player);
void Sub_08020B48(struct Player *player);
void Sub_08020BBC(struct Player *player);
void Sub_08020BF4(struct Player *player);
void Sub_08020C58(struct Player *player, u8 affineMode);
void Sub_08020C78(struct Player *player, u8 affineMode);
void Sub_08020C98(struct Player *player, u8 affineMode);
void Sub_08020CB8(struct Player *player, u8 affineMode);
void Sub_08020D08(struct Player *player);
void Sub_08020D2C(struct Player *player);
void Sub_08020D54(struct Player *player);
s32 Sub_08020D7C(struct Player *player);
s32 Sub_08020D88(struct Player *player);
s32 Sub_08020D94(struct Player *player);
s32 Sub_08020DA0(struct Room *room);
s32 Sub_08020DB0(struct Room *room);
void Sub_08020DC0(struct Room *room, struct SpriteObj *sprite);
s32 Sub_08020DE8(struct Room *room);
void Sub_08020DF8(struct Room *room, u32 priority0, u32 priority1, u32 priority2);
void Sub_08020E2C(struct Player *player, s32 paletteId);
s32 Sub_08020E38(struct Player *player);
s32 Sub_08020E44(struct Room *room);
void Sub_08020E54(s32 paletteId);
const void *Sub_08020E9C(s32 paletteId, s32 isCommon);
void Sub_08020ECC(void);
void Sub_08020EE4(struct Player *player);
void Sub_08020F08(struct Player *player);
void Sub_08020F30(struct Player *player, s32 paletteId);
void Sub_08020F44(struct Player *player);
u8 Sub_08020F5C(s8 index);
u8 Sub_08020F6C(s8 index);
u8 Sub_08020F7C(s8 index);
u8 Sub_08020F8C(s8 index);
u8 Sub_08020F9C(s8 index);
u8 Sub_08020FAC(s8 index);
u32 Sub_08020FBC(s32 row, s32 column);
u8 Sub_08020FD0(s8 direction, s8 facing, u8 *outFacing);
u8 Sub_08021030(s8 index);
u8 Sub_08021040(s8 index);
u8 Sub_08021050(struct Room *room, s8 index);
u8 Sub_0802107C(s8 direction, s8 facing, u8 *outFacing);
u32 Sub_080210DC(s32 row, s32 column);
u8 Sub_08021108(s8 index);
u8 Sub_08021118(s8 index);
u8 Sub_08021128(s8 index);
u8 Sub_08021138(u8 arg0, s16 arg1, s8 index);
u8 Sub_08021180(s16 index);
u8 Sub_080211AC(s16 index);
u8 Sub_080211D8(s16 index);
u8 Sub_08021204(s16 index);
u8 Sub_08021230(s16 index);
u8 Sub_0802125C(s16 index);
u8 Sub_08021288(s16 index);
u8 Sub_080212B4(s16 index);
u8 Sub_080212E0(s16 index);
u8 Sub_0802130C(s16 index);
s32 Sub_08021338(s32 facing, s32 direction);
s32 Sub_08021370(s32 index);
s32 Sub_0802138C(s32 index);
u32 Sub_080213A8(s32 index);
u32 Sub_080213B8(s32 index);
u8 Sub_080213C8(struct Player *player);
u8 Sub_080213D4(struct Room *room);
u8 Sub_080213E8(struct Player *player);
void Sub_080213F4(struct Player *player, s32 anim);
void Sub_0802140C(struct Room *room, s32 anim);
s32 Sub_08021420(struct Room *room);
u32 Sub_08021430(struct Player *player, u32 mask);
void Sub_0802144C(struct Player *player, u32 value);
void Sub_08021458(struct Room *room, u32 value);
void Sub_0802146C(struct Player *player, s32 arg1, s32 arg2);
void Sub_08021488(struct Room *room, s32 arg1, s32 arg2);
s32 Sub_080214A0(struct Player *player);
s32 Sub_080214BC(struct Player *player);
struct SpriteObj *Sub_080214D8(struct Player *player);
struct SpriteObj *Sub_080214E4(struct Player *player);
struct SpriteObj *Sub_080214F0(struct Player *player);
void Sub_080214FC(struct Player *player, u32 index, u32 delay);
void Sub_08021518(struct Player *player, s32 x, s32 y);
void Sub_0802152C(struct Player *player, u32 hidden);
void Sub_0802153C(struct Player *player, u32 affineMode);
void Sub_0802155C(struct Player *player);
void Sub_08021580(void);
void Sub_0802158C(void);
void Sub_08021598(struct Player *player, u32 flags);
void Sub_080215A4(struct Player *player, u32 flags);
void Sub_080215B4(struct Player *player, u32 flags);
void Sub_080215C4(struct Player *player, u32 flags);
u32 Sub_080215D4(struct Player *player, u32 flags);
void Sub_080215E0(struct Player *player, s32 priority);
void Sub_080215FC(struct Room *room, s32 priority);
void Sub_08021610(struct Player *player);
void Sub_08021638(struct Player *player);
void Sub_0802165C(struct Player *player);
void Sub_08021680(struct Player *player);
void Sub_080216A0(struct Player *player);
void Sub_080216E0(struct Player *player);
void Sub_080216FC(struct Player *player);
void Sub_08021728(struct Player *player);
void Sub_08021758(struct Player *player);
void Sub_08021798(struct Player *player);
void Sub_080217B4(struct Player *player);
void Sub_080217E0(struct Player *player);
void Sub_08021810(struct Player *player);
void Sub_08021850(struct Player *player);
void Sub_08021874(struct Player *player);
void Sub_080218A0(struct Player *player);
void Sub_080218D0(struct SpriteObj *sprite, const struct SpriteObj *saved, u32 arg2, u32 arg3);
void Sub_0802193C(struct Player *player);
void Sub_08021954(void);
void Sub_0802196C(s32 index);
void Sub_08021990(s32 angle);
void Sub_080219B8(void);
void Sub_080219D0(u8 angle);
void Sub_080219E4(struct Player *player);
void Sub_08021A24(struct Player *player);
void Sub_08021A78(struct Player *player);
void Sub_08021AB4(void);
void Sub_08021AC4(struct Player *player, u32 arg1, u32 arg2);
void Sub_08021AE0(struct Player *player, u32 arg1, u32 arg2);
void Sub_08021AFC(struct Player *player, u32 arg1, u32 arg2);
void Sub_08021B18(struct Player *player, s32 index);
void Sub_08021B5C(struct Player *player);
void Sub_08021B74(struct Room *room);
void Sub_08021B84(struct Room *room, s32 index);

#endif // GUARD_PLAYER_SPRITES_H
