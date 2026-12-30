#include "engine_86928.h"

#define GAME_FLAG_LIFT_SCENE    0x69
#define SOUND_SCENE_RUMBLE      0x11D
#define SOUND_SCENE_CRASH       0xE3
#define MUSIC_SCENE_ALARM       0x154
#define MUSIC_SCENE_ESCAPE      0x162
#define SCENE_CAMERA_SPEED      0xA00

extern bool32 GameFlag_Get(struct GameState *gs, s32 flag);
extern void GameFlag_Set(struct GameState *gs, s32 flag);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern u8 Sub_0802A03C(void);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern bool32 Sub_080484E4(struct GameState *gs, u32 value, u32 part, struct MapOffset *out);
extern s16 Sub_080483B0(const struct MapOffset *from, const struct MapOffset *to, u16 speed, struct EnemyVec *velocity, u16 *angle);
extern void Sub_0800E044(struct GameState *gs, struct MapOffset *out);
extern bool32 Sub_0800E18C(struct GameState *gs, s16 *x, s16 *y);
extern void Sub_0806763C(struct GameState *gs, s32 mode, s32 arg2);
extern void Sub_0806B820(struct GameState *gs, s32 id);
extern bool32 Sub_0806B864(void);
extern s32 Sub_0807628C(struct GameState *gs);
extern struct Entity *Sub_080DC4A4(s32 x, s32 y, s32 arg2);
extern void Sub_080DC4D8(struct Entity *entity, s32 arg1);
extern struct Enemy *Sub_080E76AC(struct GameState *gs, s32 x, s32 y);
extern void Sub_080E76E0(struct Enemy *enemy, s32 arg1, s32 arg2);
extern void Sub_080E7718(struct Enemy *enemy, s32 arg1);

// 0x08086928
void Sub_08086928(struct GameState *gs)
{
    Sub_08010E10(gs);
    if (GameFlag_Get(gs, GAME_FLAG_LIFT_SCENE) != 1)
    {
        struct LiftScene *scene = AllocZeroed(sizeof(struct LiftScene));

        scene->gs = gs;
        Sub_0802FF64(gs, 0);
        Sub_08017780(gs);
        Sub_08017C24(gs, 3);
        Sub_08017C24(gs, 0);
        Sub_0800B380(gs, 1);
        Sub_080484E4(gs, 0, 0, &scene->floorPos);
        Sub_080484E4(gs, 1, 0, &scene->target);
        Task_Create(Sub_080869A0, scene, 0x1801);
    }
}
