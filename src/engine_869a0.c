#include "engine_86928.h"

extern void Free(void *ptr);

// 0x080869A0
void Sub_080869A0(struct Task *task, void *arg)
{
    struct LiftScene *scene = arg;
    register struct LiftScene *next asm("r5") = arg;     // FAKEMATCH: the original keeps a second copy of the scene
    bool32 stopped = GameState_AreTasksStopped(scene->gs);
    s32 result;

    if (!stopped && Sub_0800B234(scene->gs, 0x20) == 1)
        return;
    if (stopped || (result = gUnk_0839ED04[scene->phase](scene)) == SCENE_DONE)
    {
        Free(arg);
        Task_Destroy(task);
    }
    else if (result == SCENE_NEXT)
    {
        next->phase++;
        next->step = 0;
        next->timer2 = 0;
        next->timer = 0;
    }
}
