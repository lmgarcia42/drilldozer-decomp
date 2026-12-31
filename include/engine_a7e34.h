#ifndef GUARD_ENGINE_A7E34_H
#define GUARD_ENGINE_A7E34_H

#include "engine_7df58.h"

// Entity: debris that flies off diagonally, spinning or not.

// Entity data
struct DebrisFx
{
    /* 0x00 */ s32 dir;                         // index into gUnk_08400EE8, 0 and 1 rotate
    /* 0x04 */ s32 kind;                        // index into gUnk_08400F7C
    /* 0x08 */ struct SpriteObj *sprite;
    /* 0x0C */ const struct AnimCmd *script;
    /* 0x10 */ const struct AffineAnimCmd *affineScript;
    /* 0x14 */ struct SpriteAnimState anim;
    /* 0x1C */ struct SpriteAffineState affine;
};

struct DebrisSpeeds
{
    struct Vec2s speeds[4];
};

extern const struct DebrisSpeeds gUnk_08400EE8;
extern const struct AnimCmd *const gUnk_08400F7C[];
extern const struct AffineAnimCmd *const gUnk_08400FA4[];
extern const struct EntitySpriteTemplate gUnk_08400FAC;

bool32 Sub_080A7E34(struct Entity *entity, struct DebrisFx *fx);
void Sub_080A7EE8(struct Entity *entity, void *data);
void Sub_080A7F0C(struct Entity *entity, void *data);
void Sub_080A7F4C(struct Entity *entity, struct DebrisFx *fx);
void Sub_080A7FF4(struct Entity *entity, struct DebrisFx *fx);

#endif // GUARD_ENGINE_A7E34_H
