#ifndef GUARD_ENGINE_B342C_H
#define GUARD_ENGINE_B342C_H

#include "global.h"
#include "game_state.h"

// Color effects of the player: one of nine tints driven by the player state,
// and the glow while the drill is charged. Both work on the player palette.

#define TINT_NONE               9           // Player.tint.next: keep the current one
#define TINT_FORM_CHANGE_A      7
#define TINT_FORM_CHANGE_B      8

#define TINT_MASK_COMMON        0x10000     // both palettes of the player
#define TINT_MASK_HURT          0x20000
#define TINT_MASK_BLEND         0x100
#define TINT_LEVEL_MAX          16

#define GLOW_PALETTE_COLOR      0x10E
#define GLOW_DRILL_READY        3           // Sub_08017800
#define GLOW_COLOR_RED          0x1D
#define GLOW_COLOR_WHITE        0xFFFF

struct TintFade
{
    /* 0x0 */ s32 level;
    /* 0x4 */ s32 timer;
};

union TintWork
{
    struct TintFade fade;
    struct
    {
        /* 0x0 */ s32 level;
        /* 0x4 */ s32 timer;
        /* 0x8 */ s32 speed;
        /* 0xC */ s32 pulses;
    } pulse;
    struct
    {
        /* 0x0 */ s32 level;
        /* 0x4 */ s32 speed;
    } wave;
    struct
    {
        /* 0x0 */ union
        {
            s32 fixed;
            struct
            {
                u16 frac;
                s16 whole;
            } part;
        } level;
        /* 0x4 */ s32 speed;
    } smooth;
};

struct PlayerTint
{
    /* 0x00 */ u32 unk00;
    /* 0x04 */ s32 id;                      // index into gUnk_084206E8
    /* 0x08 */ s32 step;
    /* 0x0C */ s32 next;                    // TINT_NONE if there is none
    /* 0x10 */ u32 unk10;
    /* 0x14 */ union TintWork work;
}; // size 0x24

struct PlayerGlow
{
    /* 0x00 */ s32 step;                    // index into gUnk_084206E0
    /* 0x04 */ s32 isActive;
    /* 0x08 */ s32 color;
    /* 0x0C */ s32 level;
    /* 0x10 */ s32 speed;
    /* 0x14 */ u32 unk14;
}; // size 0x18

struct Player
{
    /* 0x000 */ u8 unk000[0x30];
    /* 0x030 */ struct GameState *gs;
    /* 0x034 */ u8 unk034[0x368];
    /* 0x39C */ struct PlayerTint tint;
    /* 0x3C0 */ struct PlayerGlow glow;
};

struct TintFuncs
{
    /* 0x0 */ bool32 (*update)(struct Player *player, union TintWork *work);
    /* 0x4 */ void (*end)(struct Player *player, union TintWork *work);
    /* 0x8 */ void (*suspend)(struct Player *player, union TintWork *work);
    /* 0xC */ void (*redraw)(struct Player *player, union TintWork *work);
};

typedef bool32 (*GlowFunc)(struct Player *player);

extern const s32 gUnk_08420680[4];                          // speed of each pulse
extern const GlowFunc gUnk_084206E0[];
extern const struct TintFuncs *const gUnk_084206E8[];

void Sub_080B342C(struct Player *player);                   // Update
void Sub_080B34A0(struct Player *player, s32 id);           // Request a tint
void Sub_080B34AC(struct Player *player);
void Sub_080B34E0(struct Player *player);                   // Apply again
void Sub_080B351C(struct Player *player, s32 id, s32 step);
bool32 Sub_080B3548(struct Player *player, union TintWork *work);
void Sub_080B354C(struct Player *player, union TintWork *work);
bool32 Sub_080B3560(struct Player *player, union TintWork *work);
void Sub_080B35A8(struct Player *player, union TintWork *work);
void Sub_080B35D4(struct Player *player, union TintWork *work);
bool32 Sub_080B35E8(struct Player *player, union TintWork *work);
void Sub_080B3630(struct Player *player, union TintWork *work);
void Sub_080B3658(struct Player *player, union TintWork *work);
bool32 Sub_080B366C(struct Player *player, union TintWork *work);
void Sub_080B3684(struct Player *player, union TintWork *work);
void Sub_080B36AC(struct Player *player, union TintWork *work);
bool32 Sub_080B36C0(struct Player *player, union TintWork *work);
void Sub_080B3734(struct Player *player, union TintWork *work);
void Sub_080B3748(struct Player *player, union TintWork *work);
bool32 Sub_080B3770(struct Player *player, union TintWork *work);
void Sub_080B37B8(struct Player *player, union TintWork *work);
void Sub_080B37E0(struct Player *player, union TintWork *work);
bool32 Sub_080B37F8(struct Player *player, union TintWork *work);
void Sub_080B3884(struct Player *player, union TintWork *work);
void Sub_080B3898(struct Player *player, union TintWork *work);
bool32 Sub_080B38C0(struct Player *player, union TintWork *work);
bool32 Sub_080B3950(struct Player *player, union TintWork *work);
void Sub_080B3988(struct Player *player, union TintWork *work);
void Sub_080B39B0(struct Player *player, union TintWork *work);
void Sub_080B39D0(struct Player *player);
void Sub_080B39F8(struct Player *player);
void Sub_080B3A38(struct Player *player);
bool32 Sub_080B3A4C(struct Player *player);
bool32 Sub_080B3A80(struct Player *player);

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
s32 Sub_080177BC(struct Player *player);                    // Get gear
s32 Sub_08017800(struct Player *player);                    // Get drill state
void Sub_08019DC8(u32 mask, u8 level, u32 color);           // Fade palettes
void Sub_08019E48(u32 offset, s32 count, u8 level, const void *colors); // Blend palette
const void *Sub_08020E9C(s32 paletteId, s32 isCommon);
void Sub_08020F44(struct Player *player);                   // Load the player palette
u32 Sub_08021430(struct Player *player, u32 mask);
void *memset(void *dst, int value, unsigned long size);

#endif // GUARD_ENGINE_B342C_H
