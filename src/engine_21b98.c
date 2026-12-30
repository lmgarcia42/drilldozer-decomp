#include "engine_21b98.h"
#include "dma_heap.h"
#include "game_init.h"
#include "input.h"
#include "math_rng.h"
#include "sprite_core.h"

#define A_BUTTON 0x0001
#define B_BUTTON 0x0002
#define START_BUTTON 0x0008

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
void RumbleMgr_StartPattern(u16 flagMask, u16 duration);
void Sub_080086D4(u8 bg);                                                           // Attach tilemap buffer
void Sub_0800B254(struct GameState *gs, u16 mask);                                  // Set lock flags
u32 Sub_0800C1E8(struct GameState *gs);                                             // Room id
void Sub_08010CA4(struct GameState *gs);
void Sub_0801174C(struct GameState *gs, s16 *outX, s16 *outY);                      // Player position
struct SpriteObj *Sub_080117D4(struct GameState *gs);
struct SpriteObj *Sub_080117E8(struct GameState *gs);
u8 Sub_080118A8(struct GameState *gs);
void Sub_080118BC(struct GameState *gs, u32 hide);
void Sub_08018E94(const void *palette, u16 offset, u32 size);                       // Load palette
void Sub_08018EDC(s32 color, u16 offset, u32 size);                                 // Fill palette
void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);         // Start a palette fade
void Sub_08019B44(void);
void Sub_08019B54(s32 arg);
u8 Sub_08019B88(void);                                                              // Fade active?
void Sub_08020814(struct GameState *gs);
void Sub_0802140C(struct GameState *gs, s32 anim);
void Sub_08029E54(u16 song);                                                        // Play sound
void Sub_0802A180(void);
s32 Sub_080304C8(struct GameState *gs);
void Sub_08066374(struct GameState *gs, s32 arg1);
void Sub_080C32B4(struct GameState *gs, s32 arg1);

void Sub_08021B98(struct GameState *gs)
{
    struct ItemScene *scene;

    Sub_0800B254(gs, 0x1B);
    scene = AllocZeroed(sizeof(*scene));
    scene->gs = gs;
    scene->spriteA = Sub_080117D4(gs);
    scene->spriteB = Sub_080117E8(scene->gs);
    Task_Create((TaskFunc)Sub_08021C5C, scene, 0x1000);
    Task_Create((TaskFunc)Sub_08021C8C, scene, 0x100);
    if (GameState_GetUnk11(gs) == 1)
    {
        if (Sub_080304C8(gs) == 2)
            Sub_0802140C(gs, 86);
        else
            Sub_0802140C(gs, 87);
    }
    else if (Sub_080118A8(gs) == 4)
    {
        if (Sub_080304C8(gs) == 2)
            Sub_0802140C(gs, 32);
        else
            Sub_0802140C(gs, 34);
    }
    else
    {
        if (Sub_080304C8(gs) == 2)
            Sub_0802140C(gs, 0);
        else
            Sub_0802140C(gs, 1);
    }
    Sub_08020814(gs);
}

// Keeps sprites and rumble alive while the regular game tasks are locked
void Sub_08021C5C(struct Task *task, struct ItemScene *scene)
{
    Sprite_BuildOam();
    Sub_08019B44();
    Random();
    Sub_080C32B4(scene->gs, 1);
    if (scene->ending)
        Task_Destroy(task);
}

void Sub_08021C8C(struct Task *task, struct ItemScene *scene)
{
    s32 i;
    u8 choice;
    struct MapOffset pos;

    switch (scene->state)
    {
    case SCENE_FADE_OUT:
        Sub_08019B54(0);
        scene->spriteA->oam.bits.priority = 2;
        scene->spriteB->oam.bits.priority = 2;
        Gfx_SetDispReg(0, 0x1040);
        scene->state++;
        break;
    case SCENE_SETUP_GFX:
        if (!Sub_08019B88())
        {
            Sub_0802A180();
            for (i = 0; i < 16; i++)
            {
                // Object palettes 0 and 1 belong to the player
                if (i != 0 && i != 1)
                    Sub_08018EDC(0, i * 16 + 0x100, 0x20);
            }
            Sub_08018EDC(0, 0, 0x200);
            Sub_08018E94(gUnk_08362C70, 0x130, 0x40);
            Sub_08018E94(gUnk_0823EA04, 0x150, 0x20);
            Sub_08018E94(gUnk_08237144, 0x120, 0x20);
            Sub_08018E94(gUnk_0823ECA4, 0x160, 0x20);
            Dma_RequestFill(0, (void *)0x06000000, 0x8000, 1);
            Dma_RequestFill(0, (void *)0x06008000, 0x8000, 1);
            Gfx_InitBgSystem();
            Bg_InitFromTemplates(0, gUnk_0823ED00, 4);
            for (i = 0; i < 4; i++)
                Sub_080086D4(i);
            scene->state++;
        }
        break;
    case SCENE_WAIT:
        if (++scene->timer == 10)
        {
            scene->timer = 0;
            scene->state++;
        }
        break;
    case SCENE_START_BURST:
        Sub_080220D8(scene);
        Sub_08022050(scene);
        scene->state++;
        break;
    case SCENE_WAIT_BURST:
        if (scene->burstDone)
            scene->state++;
        break;
    case SCENE_BREAK_APART:
        Sub_0800B254(scene->gs, 2);
        GameState_InitStickyLockFlags(scene->gs, 3);
        Sub_0801174C(scene->gs, &pos.x, &pos.y);
        Sprite_AddCamera(&pos.x, &pos.y);
        for (i = 0; i < 22; i++)
            Sub_08022734(scene, pos.x, pos.y, 0);
        if (Sub_0800C1E8(scene->gs) != ROOM_NO_DEBRIS)
            Sub_08022734(scene, pos.x, pos.y, 1);
        if (GameState_GetGearCount(scene->gs) > 1)
            Sub_08022734(scene, pos.x, pos.y, 3);
        else if (GameState_GetGearCount(scene->gs) > 0)
            Sub_08022734(scene, pos.x, pos.y, 2);
        Sub_08019084(-1, 1, 16, 0, 0x7FFF);
        Sub_080118BC(scene->gs, 1);
        Sub_080222F0(scene);
        Sub_08029E54(0x123);
        RumbleMgr_StartPattern(4, 30);
        scene->state++;
        break;
    case SCENE_WAIT_FLASH:
        if (!Sub_08019B88())
        {
            scene->timer = 8;
            scene->state++;
        }
        break;
    case SCENE_OPEN_PROMPT:
        if (++scene->timer >= 90)
        {
            scene->timer = 0;
            gUnk_02035884 = 0;
            Sub_08066374(scene->gs, (s32)&scene->promptDone);
            scene->state++;
        }
        break;
    case SCENE_WAIT_PROMPT:
        if (scene->promptDone)
        {
            scene->choice = gUnk_02035884;
            scene->state = SCENE_SKIP_LETTERS;
            switch (gUnk_02035884)
            {
            case 1:
            case 2:
                scene->state = SCENE_START_LETTERS;
                break;
            }
        }
        break;
    case SCENE_SKIP_LETTERS:
        scene->state = SCENE_START_FADE;
        break;
    case SCENE_START_LETTERS:
    case SCENE_START_LETTERS_2:
        Sub_080226F0(scene->gs);
        Sub_080223F8(scene);
        scene->state = SCENE_WAIT_LETTERS;
        break;
    case SCENE_WAIT_LETTERS:
        if (scene->lettersDone)
        {
            if (scene->timer > 30)
            {
                if (Input_GetKeyState()->pressed & (A_BUTTON | B_BUTTON | START_BUTTON))
                {
                    scene->timer = 0;
                    scene->state = SCENE_START_FADE;
                }
            }
            else
            {
                scene->timer++;
            }
        }
        break;
    case SCENE_START_FADE:
        if (scene->choice == 0)
            Sub_08019084(-1, 0, 0, 16, 0);
        else
            Sub_08019084(-1, 0, 0, 16, 0xFFFF);
        scene->state++;
        break;
    case SCENE_WAIT_FADE:
        if (!Sub_08019B88())
        {
            scene->ending = TRUE;
            scene->state++;
        }
        break;
    case SCENE_FINISH:
        choice = scene->choice;
        Sub_080226F0(scene->gs);
        Sub_08010CA4(scene->gs);
        Free(scene);
        Task_Destroy(task);
        if (choice == 0)
            Game_Continue();
        else
            Main_SoftReset();
        break;
    }
}
