#ifndef GUARD_PLAYER_ANIM_H
#define GUARD_PLAYER_ANIM_H

#include "global.h"
#include "math_rng.h"
#include "sprite_core.h"

// Playback of the player's animations: each one drives the three sprites of
// the player (body, legs, drill) and up to three affine animations.

#define PLAYER_SPRITE_COUNT    3

#define PLAYER_ANIM_NONE       189      // no script
#define PLAYER_ANIM_STAY       342      // PlayerAnim.next: keep the animation
#define PLAYER_ANIM_PREVIOUS   343      // PlayerAnim.next: return to the previous one

#define PLAYER_ANIM_SET_MASK   0x3C0    // PlayerAnim.flags: row of gUnk_0827C7F8

// 1 only moves the sprite, 2 only changes its frame, 3 does both
#define ANIM_OFFSET_BOTH       3

struct Room;
struct Player;
struct PlayerAnim;

struct PlayerAnimAffine
{
    /* 0x0 */ u32 keepIndex;            // 1: SpriteAffine_Restart, 0: SpriteAffine_Start
    /* 0x4 */ const struct AffineAnimCmd *anims[PLAYER_SPRITE_COUNT];
};

// What a sprite plays; which one depends on the sprite's handler
union PlayerAnimData
{
    const void *ptr;
    const struct AnimCmd *anim;
    const struct AnimOffsetCmd *offsetAnim;
    const struct AnimOffsetCmd *const *offsetAnims;             // by drill gear or speed
    const struct AnimOffsetCmd *const *const *drillAnims;       // by drill kind, then by gear
};

struct PlayerAnim
{
    /* 0x00 */ s32 next;                // animation to play when this one has ended
    /* 0x04 */ s32 endCheck;            // index into gPlayerAnimEndChecks
    /* 0x08 */ u32 unk08;
    /* 0x0C */ s32 handlers[PLAYER_SPRITE_COUNT];
    /* 0x18 */ u32 flags;
    /* 0x1C */ union PlayerAnimData data[PLAYER_SPRITE_COUNT];
    /* 0x28 */ const void *spriteOffsets;
    /* 0x2C */ const struct PlayerAnimAffine *affine;
};

// Animation fields of engine_0f07c.h's struct Player (same object).
struct Player
{
    /* 0x000 */ u8 unk000[0x30];
    /* 0x030 */ struct Room *room;
    /* 0x034 */ u8 unk034[0x144];
    /* 0x178 */ s32 deltaX;             // 16.16
    /* 0x17C */ s32 deltaY;
    /* 0x180 */ u8 unk180[0x78];
    /* 0x1F8 */ s32 script;             // index into gPlayerAnimScripts
    /* 0x1FC */ s32 prevScript;
    /* 0x200 */ s32 nextScript;
    /* 0x204 */ s32 anim;               // index into gPlayerAnims
    /* 0x208 */ s32 prevAnim;
    /* 0x20C */ s32 scriptStep;
    /* 0x210 */ u32 animEnded;
    /* 0x214 */ u32 unk214;
    /* 0x218 */ u32 hideFlags;
    /* 0x21C */ s32 unk21C;
    /* 0x220 */ u8 unk220[0x80];
    /* 0x2A0 */ const void *currentAnims[PLAYER_SPRITE_COUNT];
    /* 0x2AC */ struct SpriteObj *sprites[PLAYER_SPRITE_COUNT];
    /* 0x2B8 */ u8 unk2B8[0x184];
    /* 0x43C */ u32 drillGearChanged;
};

typedef void (*PlayerAnimHandler)(struct Player *player, const struct PlayerAnim *anim);
typedef u8 (*PlayerAnimEndCheck)(struct Player *player);
typedef void (*PlayerFrameFunc)(struct SpriteObj *sprite, const void *anim);
typedef s32 (*PlayerScriptStep)(struct Player *player, const void *arg);

struct PlayerAnimScript
{
    /* 0x0 */ const PlayerScriptStep *steps;
    /* 0x4 */ const void *arg;
};

extern const PlayerFrameFunc gPlayerFrameFuncs[];               // 0x0827C784
extern const PlayerAnimHandler gPlayerAnimHandlers0[];          // 0x0827C794
extern const PlayerAnimHandler gPlayerAnimHandlers1[];          // 0x0827C7B4
extern const PlayerAnimHandler gPlayerAnimHandlers2[];          // 0x0827C7D0
extern const PlayerAnimEndCheck gPlayerAnimEndChecks[];         // 0x0827C7E8
extern const s32 gUnk_0827C7F8[][4];                            // 0x0827C7F8
extern const s32 gUnk_0827C838[][4];                            // 0x0827C838
extern const struct PlayerAnimScript gPlayerAnimScripts[];      // 0x084862DC

void Sub_08030684(struct Player *player);
void Sub_080306A0(struct Player *player);
void Sub_080306F0(struct Player *player);
void Sub_08030708(struct Player *player);
void Sub_08030768(struct Player *player);

// Sprite 0
void Sub_080307DC(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030840(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030850(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030878(struct Player *player, const struct PlayerAnim *anim);
void Sub_0803089C(struct Player *player, const struct PlayerAnim *anim);
void Sub_080308F4(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030910(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030938(struct Player *player, const struct PlayerAnim *anim);
void Sub_080309C4(struct Player *player, const struct PlayerAnim *anim);

// Sprite 1
void Sub_08030A4C(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030AB0(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030AC0(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030AE8(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030B0C(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030B6C(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030B88(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030BB0(struct Player *player, const struct PlayerAnim *anim);

// Sprite 2
void Sub_08030C34(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030C9C(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030CAC(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030CD4(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030D44(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030D94(struct Player *player, const struct PlayerAnim *anim);
void Sub_08030DB0(struct Player *player, const struct PlayerAnim *anim);

// End of the animation
void Sub_08030E1C(struct Player *player, const struct PlayerAnim *anim);
u8 Sub_08030E5C(struct Player *player, s32 endCheck);
u8 Sub_08030E78(struct Player *player);
u8 Sub_08030E7C(struct Player *player);
u8 Sub_08030E98(struct Player *player);
u8 Sub_08030EB4(struct Player *player);
u32 Sub_08030ED0(struct Player *player, u32 arg1);

void Sub_08030EE0(struct SpriteObj *sprite, s32 index, const void *anim);
void Sub_08030EF8(struct SpriteObj *sprite, const void *anim);
void Sub_08030EFC(struct SpriteObj *sprite, const void *anim);
void Sub_08030F08(struct SpriteObj *sprite, const void *anim);
void Sub_08030F14(struct SpriteObj *sprite, const void *anim);

void Sub_08030F20(struct Player *player, s32 anim, s32 restart);
void Sub_08030FBC(struct Player *player, s32 anim, s32 restart, s32 restartAffine);

#endif // GUARD_PLAYER_ANIM_H
