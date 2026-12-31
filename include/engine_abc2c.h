#ifndef GUARD_ENGINE_ABC2C_H
#define GUARD_ENGINE_ABC2C_H

#include "engine_42000.h"

// Character standing in a room, who can be shown in the dark (type 0xD2), and
// the invisible object next to it that starts its scene.

struct SceneNpc
{
    /* 0x00 */ u32 unk00;
    /* 0x04 */ s32 anim;                        // index into gUnk_08414440
    /* 0x08 */ u32 unk08;
    /* 0x0C */ s32 isGone;
    /* 0x10 */ s32 darkness;                    // of the palette
    /* 0x14 */ struct SpriteObj *sprite;
    /* 0x18 */ struct SpriteAnimState savedAnim;
    /* 0x20 */ const struct AnimOffsetCmd *script;
    /* 0x24 */ s32 isHidden;
};

struct SceneTrigger
{
    /* 0x0 */ s32 isDone;
    /* 0x4 */ s32 timer;                        // since the drill touched it
    /* 0x8 */ s32 npcAnim;
    /* 0xC */ struct Enemy *npc;
};

extern const u8 gUnk_0827B0F8[];
extern const struct MapOffset gUnk_0833DE00[];              // jump arc by frame
extern const struct AnimOffsetCmd *const gUnk_08414440[];

void Sub_080ABC2C(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080ABCA4(struct Enemy *enemy);
void Sub_080ABCBC(struct Enemy *enemy);
void Sub_080ABCD8(struct Enemy *enemy);
void Sub_080ABD10(struct Enemy *enemy, s32 isHidden);
void Sub_080ABD1C(struct Enemy *enemy);
void Sub_080ABDC0(struct Enemy *enemy, struct SceneNpc *npc);
void Sub_080ABDF0(struct Enemy *enemy, struct SceneNpc *npc);
s32 Sub_080ABE54(struct Enemy *enemy);
void Sub_080ABE5C(struct Enemy *enemy, s32 darkness);
void Sub_080ABE64(s32 darkness);
void Sub_080ABE90(struct Enemy *enemy, s32 darkness);
void Sub_080ABEA4(struct SceneNpc *npc);
void Sub_080ABEC4(struct SceneNpc *npc, s32 anim);
void Sub_080ABF00(struct Enemy *enemy, s32 anim);
void Sub_080ABF0C(struct Enemy *enemy, s32 anim);
bool32 Sub_080ABF18(struct Enemy *enemy);
u32 Sub_080ABF30(struct Enemy *enemy);
struct SpriteObj *Sub_080ABF38(struct Enemy *enemy);
void Sub_080ABF40(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080ABFB8(struct Enemy *enemy);
void Sub_080ABFBC(struct Enemy *enemy);
void Sub_080ABFC0(struct Enemy *enemy);
u32 Sub_080ABFC4(struct Enemy *enemy, struct EnemyHit *hit);
u32 Sub_080ABFE0(struct Enemy *enemy, struct DrillHit *hit);
void Sub_080ABFEC(struct Enemy *enemy);

#endif // GUARD_ENGINE_ABC2C_H
