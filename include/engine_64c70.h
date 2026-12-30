#ifndef GUARD_ENGINE_64C70_H
#define GUARD_ENGINE_64C70_H

#include "engine_6412c.h"

// Scripted event task. engine_66104.c allocates it as struct Unk66104.
struct StoryEvent
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ s32 scene;
    /* 0x08 */ s32 state;
    /* 0x0C */ s32 nextState;
    /* 0x10 */ s32 timer;
    /* 0x14 */ s32 finished;
    /* 0x18 */ s32 dialogActive;
    /* 0x1C */ s32 dialogResult;
    /* 0x20 */ s32 tryCount;
    /* 0x24 */ struct MapOffset goalPos;
    /* 0x28 */ struct MapRect goalRect;
    /* 0x30 */ u32 objectIndex;
    /* 0x34 */ u16 fadeLevel;
    /* 0x36 */ u8 savedPriority;
    /* 0x37 */ u8 skippable;
    /* 0x38 */ struct Task *promptTask;
    /* 0x3C */ struct MapOffset breakPos;
    /* 0x40 */ struct MapOffset resumePos;
    /* 0x44 */ s32 waitFlag;
};

struct StoryScene
{
    /* 0x0 */ u32 id;
    /* 0x4 */ void (*func)(struct StoryEvent *event);
};

extern const struct DialogCmd gUnk_0832FBCC[];
extern const struct DialogCmd gUnk_0832FC14[];
extern const struct DialogCmd gUnk_0832FE60[];
extern const struct DialogCmd gUnk_0832FF14[];
extern const struct DialogCmd gUnk_0832FF44[];
extern const struct DialogCmd gUnk_0832FF98[];
extern const struct DialogCmd gUnk_08330154[];
extern const struct DialogCmd gUnk_08330190[];
extern const struct DialogCmd gUnk_083301CC[];
extern const struct DialogCmd gUnk_0833022C[];
extern const struct DialogCmd gUnk_083302C8[];
extern const struct DialogCmd gUnk_08330334[];
extern const u8 gUnk_0832F3A0[];
extern const u8 gUnk_0832F9EC[];
extern const struct StoryScene gUnk_0833057C[];
extern const u16 gUnk_083305DC[];
extern const u8 gUnk_083305FC[];

s32 Sub_08064C70(struct GameState *gs, s16 x, s16 y);
void Sub_08064CA0(struct StoryEvent *event);
bool32 Sub_08064D1C(s32 typeId);
bool32 Sub_08064D54(struct StoryEvent *event);
bool32 Sub_08064DA4(struct StoryEvent *event);
bool32 Sub_08064DC4(struct StoryEvent *event, s32 *success);
u32 Sub_08064E48(struct StoryEvent *event);
void Sub_08064F10(struct StoryEvent *event, s32 state);
void Sub_08064F18(struct StoryEvent *event, s32 scene);
bool32 Sub_08064F24(struct StoryEvent *event, u32 duration);
void Sub_08064F40(struct StoryEvent *event, const struct DialogCmd *cmds, s32 nextState);
bool32 Sub_08064F68(struct StoryEvent *event);
void Sub_08064F98(struct StoryEvent *event);
bool32 Sub_08064FB4(struct StoryEvent *event);
void Sub_08064FDC(struct StoryEvent *event);
void Sub_08064FF0(struct StoryEvent *event, s32 arg1);
void Sub_08065004(struct StoryEvent *event);
bool32 Sub_0806501C(struct StoryEvent *event);
bool32 Sub_0806505C(struct GameState *gs);
s32 Sub_08065080(struct StoryEvent *event);
void Sub_080650E4(struct GameState *gs);
void Sub_0806512C(struct GameState *gs);
void Sub_080651C0(struct StoryEvent *event);
void Sub_08065434(struct GameState *gs, u8 *savedPriority);
void Sub_08065494(struct GameState *gs, u8 *savedPriority);
void Sub_080654A4(struct StoryEvent *event);
void Sub_08065680(struct StoryEvent *event);
void Sub_080656D4(struct StoryEvent *event);
void Sub_08065920(struct StoryEvent *event);
void Sub_08065C3C(struct StoryEvent *event);
void Sub_08065C9C(struct StoryEvent *event);
void Sub_08065DD0(struct StoryEvent *event);
void Sub_08065E40(struct StoryEvent *event);
void Sub_08065F08(struct StoryEvent *event);
void Sub_08065F38(struct StoryEvent *event);
void Sub_08065F78(struct StoryEvent *event);
void Sub_08065FD8(struct StoryEvent *event);
void Sub_08066078(struct StoryEvent *event);
void Sub_08066080(struct Task *task, void *arg);
bool32 Sub_080660D8(void);

#endif // GUARD_ENGINE_64C70_H
