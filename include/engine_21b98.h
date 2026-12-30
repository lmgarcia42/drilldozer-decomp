#ifndef GUARD_ENGINE_21B98_H
#define GUARD_ENGINE_21B98_H

#include "engine_22050.h"

// Player defeat cutscene: the machine breaks apart, the "game over" letters
// drop in and the player picks between continuing and going back to the title.

#define ROOM_NO_DEBRIS 0xB1

enum DefeatSceneState
{
    SCENE_FADE_OUT,
    SCENE_SETUP_GFX,
    SCENE_WAIT,
    SCENE_START_BURST,
    SCENE_WAIT_BURST,
    SCENE_BREAK_APART,
    SCENE_WAIT_FLASH,
    SCENE_OPEN_PROMPT,
    SCENE_WAIT_PROMPT,
    SCENE_SKIP_LETTERS,
    SCENE_UNUSED,
    SCENE_START_LETTERS,
    SCENE_START_LETTERS_2,
    SCENE_WAIT_LETTERS,
    SCENE_START_FADE,
    SCENE_WAIT_FADE,
    SCENE_FINISH
};

extern u8 gUnk_02035884;                                    // 0x02035884, prompt answer

extern const u8 gUnk_08237144[];                            // 0x08237144
extern const u8 gUnk_0823ECA4[];                            // 0x0823ECA4
extern const struct BgTemplate gUnk_0823ED00[4];            // 0x0823ED00
extern const u8 gUnk_08362C70[];                            // 0x08362C70

void Sub_08021B98(struct GameState *gs);
void Sub_08021C5C(struct Task *task, struct ItemScene *scene);
void Sub_08021C8C(struct Task *task, struct ItemScene *scene);

#endif // GUARD_ENGINE_21B98_H
