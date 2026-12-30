#include "engine_47a48.h"

void Sub_08047A48(void)
{
    gUnk_02035A74 = AllocZeroed(sizeof(struct GearIcons));
}

// Frees the sprites after saving their state
void Sub_08047A60(void)
{
    struct GearIcons *icons = gUnk_02035A74;
    s32 i;

    icons->savedHidden = 0;
    for (i = 0; i < GEAR_ICON_COUNT; i++)
    {
        icons->savedHidden |= icons->sprites[i]->hidden << i;
        SpriteAnim_SaveState(icons->sprites[i], &icons->savedAnims[i]);
        Sub_080066B8(icons->sprites[i]->tileNum, icons->sprites[i]->tileCount);
        CLEAR_SPRITE(icons->sprites[i]);
    }
    SpriteAffine_SaveState(GEAR_ICON_MATRIX, &icons->affine);
}

// Recreates the sprites
void Sub_08047AC8(void)
{
    struct GearIcons *icons = gUnk_02035A74;
    s32 i;
    s32 gear, last;

    Sub_08047C80(icons);
    for (i = 0; i < GEAR_ICON_COUNT; i++)
    {
        icons->sprites[i]->hidden = (icons->savedHidden >> i) & 1;
        SpriteAnim_RestoreState(icons->sprites[i], &icons->savedAnims[i]);
    }

    gear = Player_GetDrillGear(icons->gs);
    icons->idleMask = 0;
    if (gear != GEAR_OVERDRIVE)
        last = gear;
    else if (icons->overdriveTimer != 0 && icons->overdriveShown)
        last = GameState_GetGearCount(icons->gs);
    else
        last = -1;

    if (last != -1)
    {
        for (i = 0; i <= last; i++)
        {
            switch (i)
            {
            case 0:
                SpriteAnimOffset_ApplyFrame(icons->sprites[i], gUnk_082CA9AC, OFFSET_MODE_FLIP_XY);
                break;
            case 1:
                SpriteAnimOffset_ApplyFrame(icons->sprites[i], gUnk_082CA9CC, OFFSET_MODE_FLIP_XY);
                break;
            default:
                SpriteAnimOffset_ApplyFrame(icons->sprites[i], gUnk_082CA99C, OFFSET_MODE_FLIP_XY);
                icons->sprites[i]->oam.bits.affineMode = 1;
                icons->sprites[i]->oam.bits.matrixNum = GEAR_ICON_MATRIX;
                break;
            }
            icons->sprites[i]->priority = 22;
            Sub_0804804C(icons, i);
        }
        for (; i < GEAR_ICON_COUNT; i++)
            Sub_08048134(icons, i);
    }
    else if (icons->overdriveTimer != 0)
    {
        Sub_08047EDC(icons, GameState_GetGearCount(icons->gs), TRUE);
    }
    else
    {
        for (i = 0; i < GEAR_ICON_COUNT; i++)
            Sub_08048134(icons, i);
    }
    SpriteAffine_RestoreState(GEAR_ICON_MATRIX, &icons->affine);
}

void Sub_08047C30(struct GameState *gs)
{
    struct GearIcons *icons = gUnk_02035A74;
    s32 i;

    icons->gs = gs;
    Sub_08047C80(icons);
    for (i = 0; i < GEAR_ICON_COUNT; i++)
        icons->zoomStates[i] = 0;
    SpriteAffine_Start(GEAR_ICON_MATRIX, 0, 0);
    Sub_080481F0(gs);
    icons->task = Task_Create(Sub_08047D14, icons, 0x5805);
}

void Sub_08047C80(struct GearIcons *icons)
{
    s32 i;

    for (i = 0; i < GEAR_ICON_COUNT; i++)
    {
        icons->sprites[i] = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_082CA0B8, gUnk_082CA0AC[i].x, gUnk_082CA0AC[i].y, 23);
        Sprite_AllocTiles((struct Sprite *)icons->sprites[i], gUnk_082CA990[i], GEAR_ICON_TILE_COUNT, GEAR_ICON_TILE + i * GEAR_ICON_TILE_COUNT, GEAR_ICON_TILE_COUNT);
        SpriteAnim_Start(icons->sprites[i], 0, 0);
        icons->sprites[i]->hidden = TRUE;
        icons->sprites[i]->oam.bits.matrixNum = GEAR_ICON_MATRIX;
        icons->sprites[i]->oam.bits.affineMode = 0;
    }
    icons->sprites[0]->hidden = FALSE;
}

void Sub_08047D14(struct Task *task, void *arg)
{
    struct GearIcons *icons = arg;
    s32 gear, gearCount;
    s32 i;

    if (GameState_AreTasksStopped(icons->gs) == TRUE || Sub_0800B234(icons->gs, 4) == TRUE)
        return;

    gear = Player_GetDrillGear(icons->gs);
    if (gear == GEAR_OVERDRIVE)
    {
        if (icons->overdriveTimer != 0)
        {
            gearCount = GameState_GetGearCount(icons->gs);
            if (!icons->overdriveShown)
                Sub_08047EDC(icons, gearCount, FALSE);
            else
                Sub_08047DB0(icons, gearCount);
            if (++icons->overdriveTimer == 900)
                icons->overdriveTimer = 0;
        }
        else
        {
            for (i = 0; i < GEAR_ICON_COUNT; i++)
                Sub_08048134(icons, i);
            SpriteAffine_Start(GEAR_ICON_MATRIX, 0, 0);
        }
    }
    else
    {
        icons->overdriveTimer = 0;
        Sub_08047DB0(icons, gear);
    }
}

// Animates the icons up to the given gear
void Sub_08047DB0(struct GearIcons *icons, s32 gear)
{
    s32 i;

    for (i = 0; i <= gear; i++)
        Sub_08047DE4(icons, i, FALSE);
    for (; i < GEAR_ICON_COUNT; i++)
        Sub_08048134(icons, i);
}

void Sub_08047DE4(struct GearIcons *icons, s32 index, s32 resetOthers)
{
    s32 i;

    icons->idleMask &= ~(1 << index);
    icons->sprites[index]->priority = 22;
    if (index == 2)
    {
        icons->sprites[2]->oam.bits.affineMode = 1;
        icons->sprites[2]->oam.bits.matrixNum = GEAR_ICON_MATRIX;
        if (icons->zoomStates[2] == 0)
        {
            SpriteAffine_Start(GEAR_ICON_MATRIX, 0, 0);
            icons->zoomStates[2] = 1;
        }
        if (icons->zoomStates[2] == 1)
        {
            if (Sub_080175A8(icons->gs) == 1)
                SpriteAffine_Update(GEAR_ICON_MATRIX, gUnk_082CAAAC);
            else
                SpriteAffine_Update(GEAR_ICON_MATRIX, gUnk_082CAABC);
            if (SpriteAffine_IsEnded(GEAR_ICON_MATRIX))
                icons->zoomStates[index] = 2;
        }
    }

    switch (index)
    {
    case 0:
        SpriteAnimOffset_Update(icons->sprites[0], gUnk_082CA9AC, OFFSET_MODE_FLIP_XY);
        break;
    case 1:
        SpriteAnimOffset_Update(icons->sprites[1], gUnk_082CA9CC, OFFSET_MODE_FLIP_XY);
        break;
    default:
        SpriteAnimOffset_Update(icons->sprites[index], gUnk_082CA99C, OFFSET_MODE_FLIP_XY);
        break;
    }
    if (resetOthers == TRUE)
    {
        for (i = 0; i < GEAR_ICON_COUNT; i++)
        {
            if (i != index)
                Sub_08048134(icons, i);
        }
    }
    Sub_080480C4(icons, index);
}

// Overdrive animation; restore shows the current frame without advancing it
void Sub_08047EDC(struct GearIcons *icons, s32 index, s32 restore)
{
    s32 i;

    icons->idleMask &= ~(1 << index);
    icons->sprites[index]->priority = 22;
    switch (icons->overdriveStep)
    {
    case 0:
        SpriteAnim_Start(icons->sprites[index], 0, 0);
        if (!restore)
            icons->overdriveStep++;
        // fallthrough
    case 1:
        icons->sprites[index]->oam.bits.affineMode = 0;
        if (!restore)
        {
            SpriteAnimOffset_Update(icons->sprites[index], gUnk_082CA9EC, OFFSET_MODE_FLIP_XY);
            if (icons->sprites[index]->anim.event == ANIM_EVENT_END)
            {
                icons->overdriveStep++;
                SpriteAnim_Start(icons->sprites[index], 0, 0);
                SpriteAffine_Start(GEAR_ICON_MATRIX, 0, 0);
            }
        }
        else
        {
            SpriteAnimOffset_ApplyFrame(icons->sprites[index], gUnk_082CA9EC, OFFSET_MODE_FLIP_XY);
        }
        break;
    default:
        icons->sprites[index]->oam.bits.affineMode = 1;
        icons->sprites[index]->oam.bits.matrixNum = GEAR_ICON_MATRIX;
        if (!restore)
        {
            SpriteAffine_Update(GEAR_ICON_MATRIX, gUnk_082CAAAC);
            SpriteAnimOffset_Update(icons->sprites[index], gUnk_082CAA7C, OFFSET_MODE_FLIP_XY);
            if (icons->sprites[index]->anim.event == ANIM_EVENT_END)
            {
                SpriteAnim_Start(icons->sprites[index], 0, 0);
                SpriteAffine_Start(GEAR_ICON_MATRIX, 0, 0);
                icons->overdriveShown = TRUE;
            }
        }
        else
        {
            SpriteAffine_RestoreAndApplyInverse(GEAR_ICON_MATRIX, &icons->affine);
            SpriteAnimOffset_ApplyFrame(icons->sprites[index], gUnk_082CAA7C, OFFSET_MODE_FLIP_XY);
        }
        break;
    }
    for (i = 0; i < GEAR_ICON_COUNT; i++)
    {
        if (i != index)
            Sub_08048134(icons, i);
    }
}
