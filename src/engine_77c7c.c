#include "engine_773c4.h"

// Hides the rail sprites that are past the parent or off the screen
// 0x08077C7C
void Sub_08077C7C(struct Enemy *enemy, struct EnemySlider *slider)
{
    struct MapOffset pos;
    struct MapRect view;
    struct MapRect rect;
    s32 i;

    Sub_08012BAC(&pos, enemy->parent->pos.x, enemy->parent->pos.y);
    for (i = 0; i < slider->count; i++)
        slider->sprites[i]->hidden = FALSE;
    slider->mover.sprite->hidden = FALSE;

    switch (enemy->direction)
    {
    case 0:
        for (i = 0; i < slider->count; i++)
        {
            if (slider->sprites[i]->y >= pos.y)
                slider->sprites[i]->hidden = TRUE;
        }
        break;
    case 1:
        for (i = 0; i < slider->count; i++)
        {
            if (slider->sprites[i]->y <= pos.y)
                slider->sprites[i]->hidden = TRUE;
        }
        break;
    case 2:
        for (i = 0; i < slider->count; i++)
        {
            if (slider->sprites[i]->x >= pos.x)
                slider->sprites[i]->hidden = TRUE;
        }
        break;
    case 3:
        for (i = 0; i < slider->count; i++)
        {
            if (slider->sprites[i]->x <= pos.x)
                slider->sprites[i]->hidden = TRUE;
        }
        break;
    }

    Sub_0800E014(enemy->gs, &view);
    for (i = 0; i < slider->count; i++)
    {
        Sub_08012B84(&rect, slider->sprites[i]->x - 16, slider->sprites[i]->y - 16,
                     slider->sprites[i]->x + 16, slider->sprites[i]->y + 16);
        if (!Sub_08012D78(&rect, &view))
            slider->sprites[i]->hidden = TRUE;
    }

    Sub_08012B84(&rect, slider->mover.sprite->x - 16, slider->mover.sprite->y - 16,
                 slider->mover.sprite->x + 16, slider->mover.sprite->y + 16);
    if (!Sub_08012D78(&rect, &view))
        slider->mover.sprite->hidden = TRUE;
}
