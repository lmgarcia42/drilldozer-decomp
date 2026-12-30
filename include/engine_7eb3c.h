#ifndef GUARD_ENGINE_7EB3C_H
#define GUARD_ENGINE_7EB3C_H

#include "engine_7df58.h"

// Effects around the player: drill sparks by gear, dust, smoke, water
// particles and the emitters spawning them. All of them are entities, so each
// kind has an init, update, suspend, resume and destroy callback.

#define ENTITY_ARG(entity)      ((s32)(entity)->paletteNum)

union FxCoord
{
    s32 raw;                                    // 16.16
    struct
    {
        u16 frac;
        s16 whole;
    } parts;
};

struct FxVec
{
    /* 0x0 */ union FxCoord x;
    /* 0x4 */ union FxCoord y;
};

struct Player
{
    /* 0x00 */ u8 unk00[0x30];
    /* 0x30 */ struct GameState *gs;
    /* 0x34 */ u8 unk34[0xAC];
    /* 0xE0 */ s32 sprayDir;
    /* 0xE4 */ s32 sprayCount;
    /* 0xE8 */ u8 unkE8[4];
    /* 0xEC */ s32 sprayDelay;
};

// Entity data of the effects that follow the drill
struct DrillFx
{
    /* 0x00 */ s32 step;
    /* 0x04 */ s32 delay;
    /* 0x08 */ s32 dir;                         // 0: down, 1: up, 2: right, 3: left
    /* 0x0C */ s32 facing;
    /* 0x10 */ s32 lookDir;                     // 0xFF when there is none
    /* 0x14 */ u32 hidden;
    /* 0x18 */ struct SpriteObj *sprite;
    /* 0x1C */ struct SpriteAnimState anim;
    /* 0x24 */ u8 unk24[0xC];
    /* 0x30 */ const struct AnimOffsetCmd *script;
    /* 0x34 */ u8 unk34[4];
};

// Entity data of an effect that stays in place
struct PuffFx
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ struct SpriteAnimState anim;
};

struct DustFx
{
    /* 0x00 */ s32 kind;
    /* 0x04 */ s32 dir;
    /* 0x08 */ struct SpriteObj *sprite;
    /* 0x0C */ struct SpriteAnimState anim;
    /* 0x14 */ const struct AnimOffsetCmd *script;
};

// Entity data of a bubble rising in a wave
struct BubbleFx
{
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 timer;
    /* 0x08 */ s32 unk08;
    /* 0x0C */ s32 angle;
    /* 0x10 */ u8 unk10[0xC];
    /* 0x1C */ struct FxVec pos;
    /* 0x24 */ struct FxVec offset;
    /* 0x2C */ union FxCoord spin;
    /* 0x30 */ s32 speedY;
    /* 0x34 */ struct SpriteObj *sprite;
    /* 0x38 */ struct SpriteAnimState anim;
};

struct SprayMotion
{
    /* 0x00 */ s32 dir;
    /* 0x04 */ s32 amplitude;
    /* 0x08 */ s32 angle;
    /* 0x0C */ s32 spin;
    /* 0x10 */ struct FxVec speed;
};

// Entity data of a particle sprayed by the turning drill
struct SprayFx
{
    /* 0x00 */ s32 unk00;
    /* 0x04 */ s32 dir;
    /* 0x08 */ s32 amplitude;
    /* 0x0C */ s32 angle;
    /* 0x10 */ s32 spin;
    /* 0x14 */ struct FxVec pos;
    /* 0x1C */ struct FxVec offset;
    /* 0x24 */ struct FxVec speed;
    /* 0x2C */ struct SpriteObj *sprite;
    /* 0x30 */ struct SpriteAnimState anim;
};

// Entity data of an invisible source of spray particles
struct SprayEmitter
{
    /* 0x00 */ s32 dir;                         // -1 to stop
    /* 0x04 */ s32 prevDir;
    /* 0x08 */ s32 gear;
    /* 0x0C */ s32 count;
    /* 0x10 */ s32 delay;
};

// Entity data of a chip flying off
struct ChipFx
{
    /* 0x00 */ s32 dir;
    /* 0x04 */ struct FxVec pos;
    /* 0x0C */ struct FxVec speed;
    /* 0x14 */ struct FxVec accel;
    /* 0x1C */ struct SpriteObj *sprite;
    /* 0x20 */ struct SpriteAnimState anim;
};

// Entity data of the glow drawn over the player
struct GlowFx
{
    /* 0x00 */ u32 hidden;
    /* 0x04 */ s32 delay;
    /* 0x08 */ s32 active;
    /* 0x0C */ struct SpriteObj *sprite;
    /* 0x10 */ struct SpriteAnimState anim;
    /* 0x18 */ struct SpriteAffineState affine;
};

struct ImpactFx
{
    /* 0x00 */ s32 dir;
    /* 0x04 */ s32 gear;
    /* 0x08 */ struct SpriteObj *sprite;
    /* 0x0C */ const struct AnimOffsetCmd *script;
    /* 0x10 */ const struct AffineAnimCmd *affineScript;
    /* 0x14 */ struct SpriteAnimState anim;
    /* 0x1C */ struct SpriteAffineState affine;
};

struct BurstFx
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ const struct AffineAnimCmd *affineScript;
    /* 0x08 */ struct SpriteAnimState anim;
    /* 0x10 */ struct SpriteAffineState affine;
};

typedef void (*MarkerFunc)(struct Entity *entity, struct SpriteObj *sprite, void *data);

// Entity data of a marker placed relative to a point
struct MarkerFx
{
    /* 0x00 */ struct Vec2i origin;
    /* 0x08 */ struct Vec2i offset;
    /* 0x10 */ struct SpriteObj *sprite;
    /* 0x14 */ struct SpriteAnimState anim;
    /* 0x1C */ const struct AnimOffsetCmd *script;
    /* 0x20 */ MarkerFunc callback;
    /* 0x24 */ u8 callbackData[4];
};

struct SmokeFx
{
    /* 0x0 */ struct SpriteObj *sprite;
    /* 0x4 */ struct SpriteAnimState anim;
    /* 0xC */ const struct AnimCmd *script;
};

struct SmokeEmitter
{
    /* 0x0 */ s32 step;
    /* 0x4 */ s32 timer;
};

extern const struct AnimOffsetCmd gUnk_0838D5FC[];
extern const struct EntitySpriteTemplate gUnk_0838D624;
extern const struct EntityTemplate gUnk_0838D630;
extern const struct AnimOffsetCmd gUnk_0838D688[];
extern const struct EntitySpriteTemplate gUnk_0838D6C0;
extern const struct EntityTemplate gUnk_0838D6CC;
extern const struct AnimOffsetCmd gUnk_0838D724[];
extern const struct EntitySpriteTemplate gUnk_0838D75C;
extern const struct EntityTemplate gUnk_0838D768;
extern const struct AnimOffsetCmd gUnk_0838D7C0[];
extern const struct EntitySpriteTemplate gUnk_0838D7F8;
extern const struct EntityTemplate gUnk_0838D804;
extern const struct AnimOffsetCmd gUnk_0838D82C[];
extern const struct EntityTemplate gUnk_0838D864;
extern const struct AnimOffsetCmd gUnk_0838D8B4[];
extern const struct EntitySpriteTemplate gUnk_0838D8E4;
extern const struct EntityTemplate gUnk_0838D8F0;
extern const struct AnimOffsetCmd gUnk_0838D938[];
extern const struct AnimOffsetCmd gUnk_0838D960[];
extern const struct EntitySpriteTemplate gUnk_0838D988;
extern const struct EntityTemplate gUnk_0838D994;
extern const struct AnimOffsetCmd gUnk_0838DA1C[];
extern const struct AnimOffsetCmd gUnk_0838DA5C[];
extern const struct AnimOffsetCmd gUnk_0838DA9C[];
extern const struct AnimOffsetCmd gUnk_0838DADC[];
extern const struct EntitySpriteTemplate gUnk_0838DB1C;
extern const struct EntityTemplate gUnk_0838DB28;
extern const struct Vec2s gUnk_0838DB50[][2];               // 0x0838DB50 (drill tip, by direction and facing)
extern const struct AnimOffsetCmd gUnk_0838DB80[];
extern const struct EntitySpriteTemplate gUnk_0838DB90;
extern const struct EntityTemplate gUnk_0838DB9C;
extern const struct AnimOffsetCmd gUnk_0838DBE4[];
extern const struct EntitySpriteTemplate gUnk_0838DC0C;
extern const struct Vec2s gUnk_0838DC18[][2];               // 0x0838DC18 (drill tip, by direction and facing)
extern const struct SprayMotion *const *const gUnk_0838E0F0[]; // 0x0838E0F0 (by direction and gear)
extern const struct EntityTemplate gUnk_0838E100;
extern const struct EntityTemplate gUnk_0838E128;
extern const struct AnimOffsetCmd gUnk_0838E150[];
extern const struct EntitySpriteTemplate gUnk_0838E178;
extern const struct FxVec gUnk_0838E184[];                  // 0x0838E184 (start speeds)
extern const struct FxVec gUnk_0838E1A4[];                  // 0x0838E1A4 (accelerations)
extern const struct EntityTemplate gUnk_0838E1C4;
extern const struct AnimOffsetCmd gUnk_0838E20C[];
extern const struct EntitySpriteTemplate gUnk_0838E234;
extern const struct EntityTemplate gUnk_0838E240;
extern const struct AnimOffsetCmd gUnk_0838E288[];
extern const struct AnimOffsetCmd gUnk_0838E2B0[];
extern const struct EntitySpriteTemplate gUnk_0838E2F8;
extern const struct EntityTemplate gUnk_0838E304;
extern const struct AnimOffsetCmd gUnk_0838E354[];
extern const struct AffineAnimCmd *const gUnk_0838E3C4[];   // 0x0838E3C4 (by direction)
extern const struct EntitySpriteTemplate gUnk_0838E3D4;
extern const struct EntityTemplate gUnk_0838E3E0;
extern const struct AnimOffsetCmd gUnk_0838E408[];
extern const struct EntityTemplate gUnk_0838E428;
extern const struct EntityTemplate gUnk_0838E450;
extern const struct EntitySpriteTemplate gUnk_0838E478;
extern const struct EntityTemplate gUnk_0838E484;
extern const struct AnimOffsetCmd *const gUnk_0838E4CC[];
extern const struct AnimOffsetCmd gUnk_0838E4DC[];
extern const struct EntityTemplate gUnk_0838E514;
extern const struct AnimCmd gUnk_0838E56C[];
extern const struct EntitySpriteTemplate gUnk_0838E588;
extern const struct EntityTemplate gUnk_0838E594;
extern const s32 gUnk_0838E5BC[];                           // 0x0838E5BC (delays, -1 ends)
extern const struct Vec2s gUnk_0838E5D4[];                  // 0x0838E5D4

// Functions
void Sub_0807EB3C(struct Player *player);
bool32 Sub_0807EC08(struct Entity *entity, struct DrillFx *fx);
void Sub_0807EC44(struct Entity *entity, struct DrillFx *fx);
void Sub_0807EC50(struct Entity *entity, struct DrillFx *fx);
void Sub_0807EC68(struct Entity *entity, struct DrillFx *fx);
void Sub_0807ECBC(struct Entity *entity, struct DrillFx *fx);
void Sub_0807ED2C(struct Entity *entity);
bool32 Sub_0807ED5C(struct Entity *entity, struct DrillFx *fx);
void Sub_0807ED98(struct Entity *entity, struct DrillFx *fx);
void Sub_0807EDB4(struct Entity *entity, struct DrillFx *fx);
void Sub_0807EDCC(struct Entity *entity, struct DrillFx *fx);
void Sub_0807EE28(struct Entity *entity, struct DrillFx *fx);
void Sub_0807EEAC(struct Entity *entity);
bool32 Sub_0807EEF4(struct Entity *entity, struct DrillFx *fx);
void Sub_0807EF30(struct Entity *entity, struct DrillFx *fx);
void Sub_0807EF4C(struct Entity *entity, struct DrillFx *fx);
void Sub_0807EF6C(struct Entity *entity, struct DrillFx *fx);
void Sub_0807EFCC(struct Entity *entity, void *data);
void Sub_0807F074(struct Entity *entity);
void Sub_0807F0BC(struct Entity *entity);
void Sub_0807F194(struct GameState *gs, s32 dir);
bool32 Sub_0807F1B0(struct Entity *entity, struct DrillFx *fx);
void Sub_0807F1EC(struct Entity *entity, struct DrillFx *fx);
void Sub_0807F1F8(struct Entity *entity, struct DrillFx *fx);
void Sub_0807F210(struct Entity *entity, struct DrillFx *fx);
void Sub_0807F26C(struct Entity *entity, struct DrillFx *fx);
void Sub_0807F2DC(struct Entity *entity);
void Sub_0807F324(s32 x, s32 y);
bool32 Sub_0807F344(struct Entity *entity, void *data);
void Sub_0807F3BC(struct Entity *entity, struct DrillFx *fx);
void Sub_0807F3DC(struct Entity *entity, struct DrillFx *fx);
void Sub_0807F40C(struct GameState *gs, s32 distance, s32 height);
void Sub_0807F458(struct GameState *gs);
bool32 Sub_0807F468(struct Entity *entity, struct PuffFx *fx);
void Sub_0807F4A4(struct Entity *entity, struct PuffFx *fx);
void Sub_0807F4B0(struct Entity *entity, struct PuffFx *fx);
void Sub_0807F4C8(struct Entity *entity, struct PuffFx *fx);
void Sub_0807F51C(struct Entity *entity, struct PuffFx *fx);
void Sub_0807F54C(struct GameState *gs, s32 x, s32 y);
void Sub_0807F588(struct GameState *gs, s32 kind);
bool32 Sub_0807F5F8(struct Entity *entity, struct DustFx *fx);
void Sub_0807F674(struct Entity *entity, struct DustFx *fx);
void Sub_0807F680(struct Entity *entity, struct DustFx *fx);
void Sub_0807F698(struct Entity *entity, struct DustFx *fx);
void Sub_0807F6F0(struct Entity *entity, struct DustFx *fx);
void Sub_0807F71C(struct Player *player);
void Sub_0807F75C(struct Player *player);
void Sub_0807F794(struct GameState *gs);
bool32 Sub_0807F7B8(struct Entity *entity, struct DrillFx *fx);
void Sub_0807F854(struct Entity *entity, struct DrillFx *fx);
void Sub_0807F860(struct Entity *entity, struct DrillFx *fx);
void Sub_0807F878(struct Entity *entity, struct DrillFx *fx);
void Sub_0807F8C8(struct Entity *entity, struct DrillFx *fx);
void Sub_0807F930(struct Entity *entity, struct DrillFx *fx);
void Sub_0807F9AC(struct Player *player, s32 arg);
bool32 Sub_0807FA28(struct Entity *entity, void *data);
void Sub_0807FA84(struct Entity *entity, struct BubbleFx *fx);
void Sub_0807FA90(struct Entity *entity, struct BubbleFx *fx);
void Sub_0807FAA8(struct Entity *entity, struct BubbleFx *fx);
void Sub_0807FAEC(struct Entity *entity, struct BubbleFx *fx);
void Sub_0807FB64(struct Player *player);
bool32 Sub_0807FC88(struct Entity *entity, struct SprayFx *fx);
void Sub_0807FCD0(struct Entity *entity, struct SprayFx *fx);
void Sub_0807FCDC(struct Entity *entity, struct SprayFx *fx);
void Sub_0807FCF4(struct Entity *entity, struct SprayFx *fx);
void Sub_0807FD3C(struct Entity *entity, struct SprayFx *fx);
void Sub_0807FE50(struct Entity *entity, struct SprayFx *fx, const struct SprayMotion *motion);
bool32 Sub_0807FE6C(struct Entity *entity, struct SprayEmitter *emitter);
void Sub_0807FE74(struct Entity *entity, void *data);
struct Entity *Sub_0807FEF8(s32 x, s32 y, s32 dir, s32 gear);
void Sub_0807FF30(struct Entity *entity, s32 dir);
void Sub_0807FF40(struct Entity *entity, s32 gear);
bool32 Sub_0807FF50(struct Entity *entity, void *data);
void Sub_0807FFBC(struct Entity *entity, struct ChipFx *fx);
void Sub_0807FFC8(struct Entity *entity, struct ChipFx *fx);
void Sub_0807FFE0(struct Entity *entity, struct ChipFx *fx);
void Sub_0808003C(struct Entity *entity, struct ChipFx *fx);
void Sub_08080094(struct Player *player, s32 dir);
struct Entity *Sub_080800E4(s32 *blink);
bool32 Sub_08080104(struct Entity *entity, void *data);
void Sub_08080154(struct Entity *entity, struct GlowFx *fx);
void Sub_08080174(struct Entity *entity, struct GlowFx *fx);
void Sub_080801B4(struct Entity *entity, void *data);
void Sub_08080238(struct Entity *entity, struct GlowFx *fx);
void Sub_080802D8(struct Player *player);
bool32 Sub_08080320(struct Entity *entity, struct ImpactFx *fx);
void Sub_080803B0(struct Entity *entity, struct ImpactFx *fx);
void Sub_080803D0(struct Entity *entity, struct ImpactFx *fx);
void Sub_08080408(struct Entity *entity, struct ImpactFx *fx);
void Sub_0808046C(struct Entity *entity, struct ImpactFx *fx);
void Sub_080804A8(s32 dir, const struct Vec2s *pos);
bool32 Sub_080804DC(struct Entity *entity, void *data);
void Sub_08080564(struct Entity *entity, struct BurstFx *fx);
void Sub_08080584(struct Entity *entity, struct BurstFx *fx);
void Sub_080805BC(struct Entity *entity, void *data);
void Sub_08080634(struct Entity *entity, struct BurstFx *fx);
void Sub_08080674(s32 dir, const struct Vec2s *pos);
void Sub_080806A4(struct Entity *entity, void *data);
void Sub_0808071C(struct Entity *entity, struct BurstFx *fx);
void Sub_0808075C(struct Player *player, s32 count);
void Sub_080807D0(struct Entity *entity, struct BubbleFx *fx);
bool32 Sub_0808085C(struct Entity *entity, void *data);
void Sub_080808B0(struct Entity *entity, struct MarkerFx *fx);
void Sub_080808BC(struct Entity *entity, struct MarkerFx *fx);
void Sub_080808D4(struct Entity *entity, void *data);
void Sub_08080944(struct Entity *entity, void *data);
void Sub_080809C4(struct Entity *entity, MarkerFunc callback);
struct Entity *Sub_080809D4(s32 x, s32 y, s32 facing, s32 anim);
void Sub_08080A0C(struct Entity *entity, s32 anim);
void Sub_08080A40(struct Entity *entity, s32 x, s32 y);
void Sub_08080A54(struct Entity *entity, s32 x, s32 y);
struct SpriteObj *Sub_08080A68(struct Entity *entity);
void Sub_08080A74(struct Player *player);
bool32 Sub_08080AB0(struct Entity *entity, void *data);
void Sub_08080B2C(struct Entity *entity, struct DrillFx *fx);
void Sub_08080B4C(struct Entity *entity, struct DrillFx *fx);
void Sub_08080B74(struct Entity *entity, void *data);
void Sub_08080BFC(struct Entity *entity, struct DrillFx *fx);
bool32 Sub_08080C28(struct Entity *entity, struct SmokeFx *fx);
void Sub_08080C84(struct Entity *entity, struct SmokeFx *fx);
void Sub_08080C90(struct Entity *entity, struct SmokeFx *fx);
void Sub_08080CA8(struct Entity *entity, struct SmokeFx *fx);
void Sub_08080D04(struct Entity *entity, struct SmokeFx *fx);
bool32 Sub_08080D2C(struct Entity *entity, struct SmokeEmitter *emitter);
void Sub_08080D34(struct Entity *entity, void *data);

#endif // GUARD_ENGINE_7EB3C_H
