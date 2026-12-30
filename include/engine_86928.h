#ifndef GUARD_ENGINE_86928_H
#define GUARD_ENGINE_86928_H

#include "engine_85eec.h"

// ---------------------------------------------------------------- Lift room cutscene
// Scripted scene run once in the lift room: the player walks by itself (the held
// keys are written directly), the camera pans to the floor, which breaks open.

#define SCENE_CHUNK_COUNT   3

// Scene step results
enum
{
    SCENE_DONE = -1,
    SCENE_RUN,
    SCENE_NEXT
};

struct LiftScene
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ u8 phase;                        // index into gUnk_0839ED04
    /* 0x05 */ u8 step;
    /* 0x06 */ s16 timer;
    /* 0x08 */ s16 timer2;
    /* 0x0C */ struct MapOffset floorPos;
    /* 0x10 */ struct MapOffset target;
    /* 0x14 */ struct EnemyVec velocity;        // of the camera
    /* 0x1C */ s16 frames;
    /* 0x20 */ struct Entity *fx;
    /* 0x24 */ struct Enemy *chunks[SCENE_CHUNK_COUNT];
};

typedef s32 (*LiftSceneFunc)(struct LiftScene *scene);

extern const LiftSceneFunc gUnk_0839ED04[];

void Sub_08086928(struct GameState *gs);
void Sub_080869A0(struct Task *task, void *arg);
s32 Sub_08086A04(struct LiftScene *scene);
s32 Sub_08086A20(struct LiftScene *scene);
s32 Sub_08086A88(struct LiftScene *scene);
s32 Sub_08086B34(struct LiftScene *scene);
s32 Sub_08086C58(struct LiftScene *scene);
s32 Sub_08086CD0(struct LiftScene *scene);
s32 Sub_08086D58(struct LiftScene *scene);
s32 Sub_08086DEC(struct LiftScene *scene);
s32 Sub_08086F54(struct LiftScene *scene);
void Sub_0808701C(struct GameState *gs, u16 mask);
void Sub_08087030(struct LiftScene *scene);
void Sub_0808708C(struct LiftScene *scene);

#endif // GUARD_ENGINE_86928_H
