#include "sprite_core.h"
#include "dma_heap.h"

extern struct SpriteObj gSpriteObjs[SPRITE_COUNT];
extern u8 gSpriteOrder[SPRITE_COUNT];
extern u16 gSpriteSortKeys[SPRITE_COUNT];
extern u32 gSpriteTileBitmap[32];
extern struct SpriteTileCopy gSpriteTileCopies[SPRITE_COUNT];
extern struct SpriteAffineState gSpriteAffineStates[32];
extern u32 gSpriteTileCopyCount;
extern s16 gSpriteCameraX;
extern s16 gSpriteCameraY;
extern u32 gSpriteTileBase;
extern struct SpriteTileTag gSpriteTileTags[64];
extern u32 gSpriteMatrixMask;

extern const AnimCmdFunc gAnimCmdStartFuncs[3];
extern const AnimCmdFunc gAnimCmdEndFuncs[3];
extern const AnimOffsetCmdFunc gAnimOffsetCmdStartFuncs[3];
extern const AnimOffsetCmdFunc gAnimOffsetCmdEndFuncs[3];
extern const SpriteOffsetFunc gSpriteOffsetFuncs[3];
extern const AffineCmdFunc gAffineCmdFuncs[3];
extern const union SpriteCenter gSpriteCenters[12];
extern const u8 gSpriteShapeTileCounts[2][3][4];
extern const u8 gSpriteShapeTable[12];

void CpuSet(const void *src, void *dst, u32 control);

// 0x08005610
void Sprite_BuildOam(void)
{
    u32 i;
    u32 j;
    struct SpriteObj *sprite;
    u16 *key;
    u8 *order;
    struct SpriteTileCopy *copy;

    for (i = 0, key = gSpriteSortKeys, sprite = gSpriteObjs; i < SPRITE_COUNT; sprite++, i++)
    {
        sprite->oam.bits.y = sprite->y + sprite->offsetY + sprite->centerY;
        sprite->oam.bits.x = sprite->x + sprite->offsetX + sprite->centerX;
        if (sprite->useCamera)
        {
            sprite->oam.bits.y += gSpriteCameraY;
            sprite->oam.bits.x += gSpriteCameraX;
        }
        *key++ = (sprite->oam.bits.priority << 8) | sprite->priority;
    }
    Sprite_SortOrder();

    i = 0;
    j = 0;
    order = gSpriteOrder;
    do
    {
        sprite = &gSpriteObjs[*order++];
        // FAKEMATCH: tests inUse == 1 && hidden == 0 as one halfword; the two-field
        // form also merges into a halfword load but adds a redundant & 0xFFFF.
        if (*(u16 *)&sprite->inUse == 1)
        {
            if (!Oam_AddSprite(&sprite->oam.hw))
                break;
            sprite->oam.bits.affineParam = j++;
        }
        i++;
    } while (i < SPRITE_COUNT);
    Oam_Commit();

    if (gSpriteTileCopyCount != 0)
    {
        i = 0;
        copy = gSpriteTileCopies;
        do
        {
            if (Dma_RequestCopy(copy->src, copy->dst, copy->size, 0) == -1)
            {
                // DMA queue is full: keep the remaining copies for next frame.
                copy = gSpriteTileCopies;
                j = i;
                do
                {
                    *copy++ = gSpriteTileCopies[i];
                    i++;
                } while (i < gSpriteTileCopyCount);
                gSpriteTileCopyCount -= j;
                return;
            }
            copy++;
            i++;
        } while (i < gSpriteTileCopyCount);
        gSpriteTileCopyCount = 0;
    }
}

// 0x08005780
void Sprite_SortOrder(void)
{
    s32 i;

    for (i = 1; i < SPRITE_COUNT; i++)
    {
        u8 cur = gSpriteOrder[i];
        u16 key = gSpriteSortKeys[cur];
        s32 j = i - 1;

        while (j >= 0 && gSpriteSortKeys[gSpriteOrder[j]] > key)
        {
            gSpriteOrder[j + 1] = gSpriteOrder[j];
            j--;
        }
        gSpriteOrder[j + 1] = cur;
    }
}

// 0x080057F0
void SpriteAnim_Start(struct SpriteObj *sprite, u8 index, u8 delay)
{
    sprite->anim.index = index;
    sprite->anim.loopCount = 0;
    sprite->anim.timer = delay;
    sprite->anim.event = ANIM_EVENT_NONE;
    sprite->anim.flags = ANIM_FLAG_NEW_FRAME;
    if (delay == 0)
        sprite->anim.flags = ANIM_FLAG_NEW_FRAME | ANIM_FLAG_LOAD_TIMER;
}

#define LOAD_FRAME(sprite, cmd)                                                     \
{                                                                                   \
    if ((sprite)->vramAllocated == 0)                                               \
    {                                                                               \
        (sprite)->oam.bits.tileNum = (sprite)->tileNum + (cmd)->frame;              \
    }                                                                               \
    else                                                                            \
    {                                                                               \
        const struct SpriteFrameTiles *frame = &(sprite)->tiles[(cmd)->frame];      \
                                                                                    \
        Sprite_QueueTileCopy(frame->tiles,                                          \
                             (void *)(gSpriteTileBase + (sprite)->tileNum * 32),    \
                             frame->size);                                          \
    }                                                                               \
}

#define FRAME_FLIP(sprite, cmd) \
    ((((sprite)->anim.hFlip | ((sprite)->anim.vFlip << 1)) ^ (cmd)->flip) << 12)

// 0x08005814
void SpriteAnim_Update(struct SpriteObj *sprite, const struct AnimCmd *anim)
{
    const struct AnimCmd *cmd;

    sprite->anim.event = ANIM_EVENT_NONE;
    if (sprite->anim.flags & ANIM_FLAG_ADVANCE)
    {
        sprite->anim.flags &= ~ANIM_FLAG_ADVANCE;
        sprite->anim.event = ANIM_EVENT_NEXT;
        sprite->anim.index++;
    }
    cmd = &anim[sprite->anim.index];
    if (cmd->frame > ANIM_CMD_MAX)
    {
        gAnimCmdStartFuncs[cmd->frame - ANIM_CMD_LOOP](sprite, anim);
        cmd = &anim[sprite->anim.index];
    }
    if (sprite->anim.flags & ANIM_FLAG_LOAD_TIMER)
    {
        sprite->anim.flags &= ~ANIM_FLAG_LOAD_TIMER;
        sprite->anim.timer = cmd->duration;
    }
    if (cmd->frame <= ANIM_CMD_MAX)
    {
        if (sprite->anim.flags & ANIM_FLAG_NEW_FRAME)
        {
            sprite->anim.flags &= ~ANIM_FLAG_NEW_FRAME;
            LOAD_FRAME(sprite, cmd);
        }
        if (!(sprite->oam.bits.affineMode & 1))
        {
            sprite->oam.hw.raw.attr1 &= 0xCFFF;
            sprite->oam.hw.raw.attr1 |= FRAME_FLIP(sprite, cmd);
        }
    }
    if (!sprite->anim.paused && sprite->anim.timer != 0)
        sprite->anim.timer--;
    if (sprite->anim.timer == 0)
    {
        if (cmd->frame > ANIM_CMD_MAX || (cmd = &anim[++sprite->anim.index])->frame > ANIM_CMD_MAX)
        {
            gAnimCmdEndFuncs[cmd->frame - ANIM_CMD_LOOP](sprite, anim);
        }
        else
        {
            sprite->anim.index--;
            sprite->anim.timer = cmd->duration;
            sprite->anim.flags |= ANIM_FLAG_ADVANCE | ANIM_FLAG_NEW_FRAME;
        }
    }
}

// 0x08005974
void AnimCmd_EndNop(struct SpriteObj *sprite, const struct AnimCmd *anim)
{
}

// 0x08005978
void AnimCmd_End(struct SpriteObj *sprite, const struct AnimCmd *anim)
{
    sprite->anim.event = ANIM_EVENT_END;
}

// 0x08005980
void AnimCmd_Jump(struct SpriteObj *sprite, const struct AnimCmd *anim)
{
    sprite->anim.flags |= ANIM_FLAG_NEW_FRAME;
    sprite->anim.index = anim[sprite->anim.index].duration;
    sprite->anim.timer = anim[sprite->anim.index].duration;
}

// 0x080059A0
void AnimCmd_Stop(struct SpriteObj *sprite, const struct AnimCmd *anim)
{
    sprite->anim.event = ANIM_EVENT_STOP;
}

// 0x080059A8
void AnimCmd_Loop(struct SpriteObj *sprite, const struct AnimCmd *anim)
{
    const struct AnimCmd *cmd;

    if (sprite->anim.loopCount != 0)
    {
        if (--sprite->anim.loopCount != 0)
        {
            sprite->anim.index--;
            while (sprite->anim.index != 0 && anim[sprite->anim.index - 1].frame != ANIM_CMD_LOOP)
                sprite->anim.index--;
            sprite->anim.timer = anim[sprite->anim.index].duration;
            sprite->anim.event = ANIM_EVENT_LOOP;
            sprite->anim.flags |= ANIM_FLAG_NEW_FRAME;
        }
        else
        {
            cmd = &anim[++sprite->anim.index];
            if (cmd->frame > ANIM_CMD_MAX)
            {
                gAnimCmdStartFuncs[cmd->frame - ANIM_CMD_LOOP](sprite, anim);
            }
            else
            {
                sprite->anim.timer = cmd->duration;
                sprite->anim.event = ANIM_EVENT_NEXT;
                sprite->anim.flags |= ANIM_FLAG_NEW_FRAME;
            }
        }
    }
    else
    {
        sprite->anim.loopCount = anim[sprite->anim.index].duration;
        if (sprite->anim.loopCount != 0)
        {
            sprite->anim.index--;
            while (sprite->anim.index != 0 && anim[sprite->anim.index - 1].frame != ANIM_CMD_LOOP)
                sprite->anim.index--;
            sprite->anim.timer = anim[sprite->anim.index].duration;
            sprite->anim.event = ANIM_EVENT_LOOP;
            sprite->anim.flags |= ANIM_FLAG_NEW_FRAME;
        }
        else
        {
            cmd = &anim[++sprite->anim.index];
            if (cmd->frame > ANIM_CMD_MAX)
            {
                gAnimCmdStartFuncs[cmd->frame - ANIM_CMD_LOOP](sprite, anim);
            }
            else
            {
                sprite->anim.timer = cmd->duration;
                sprite->anim.event = ANIM_EVENT_NEXT;
                sprite->anim.flags |= ANIM_FLAG_NEW_FRAME;
            }
        }
    }
}

// 0x08005ADC
void AnimCmd_LoopNop(struct SpriteObj *sprite, const struct AnimCmd *anim)
{
}

// 0x08005AE0
bool32 SpriteAnim_UpdateTimed(struct SpriteObj *sprite, const struct AnimCmd *anim, u8 duration)
{
    u8 index = sprite->anim.index;

    SpriteAnim_Update(sprite, anim);
    if (index != sprite->anim.index && anim[sprite->anim.index].frame <= ANIM_CMD_MAX)
    {
        sprite->anim.timer = duration;
        return TRUE;
    }
    return FALSE;
}

// 0x08005B18
void SpriteAnim_ApplyFrame(struct SpriteObj *sprite, const struct AnimCmd *anim)
{
    u8 index = sprite->anim.index;
    const struct AnimCmd *cmd = &anim[index];

    while (cmd->frame > ANIM_CMD_MAX)
    {
        if (index == 0)
            return;
        index--;
        cmd--;
    }
    LOAD_FRAME(sprite, cmd);
    if (!(sprite->oam.bits.affineMode & 1))
        sprite->oam.hw.raw.attr1 = (sprite->oam.hw.raw.attr1 & 0xCFFF) | FRAME_FLIP(sprite, cmd);
}

// 0x08005BBC
void SpriteAnimOffset_Update(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim, u8 mode)
{
    const struct AnimOffsetCmd *cmd;

    sprite->anim.event = ANIM_EVENT_NONE;
    if (sprite->anim.flags & ANIM_FLAG_ADVANCE)
    {
        sprite->anim.flags &= ~ANIM_FLAG_ADVANCE;
        sprite->anim.event = ANIM_EVENT_NEXT;
        sprite->anim.index++;
    }
    cmd = &anim[sprite->anim.index];
    if (cmd->frame > ANIM_CMD_MAX)
    {
        gAnimOffsetCmdStartFuncs[cmd->frame - ANIM_CMD_LOOP](sprite, anim);
        cmd = &anim[sprite->anim.index];
    }
    if (sprite->anim.flags & ANIM_FLAG_LOAD_TIMER)
    {
        sprite->anim.flags &= ~ANIM_FLAG_LOAD_TIMER;
        sprite->anim.timer = cmd->duration;
    }
    if (cmd->frame <= ANIM_CMD_MAX)
    {
        if (sprite->anim.flags & ANIM_FLAG_NEW_FRAME)
        {
            sprite->anim.flags &= ~ANIM_FLAG_NEW_FRAME;
            LOAD_FRAME(sprite, cmd);
        }
        if (!(sprite->oam.bits.affineMode & 1))
        {
            sprite->oam.hw.raw.attr1 &= 0xCFFF;
            sprite->oam.hw.raw.attr1 |= FRAME_FLIP(sprite, cmd);
        }
        if (mode != OFFSET_MODE_NONE)
        {
            sprite->offsetX = cmd->x;
            sprite->offsetY = cmd->y;
            if (mode != OFFSET_MODE_RAW)
                gSpriteOffsetFuncs[mode](sprite);
        }
    }
    if (!sprite->anim.paused && sprite->anim.timer != 0)
        sprite->anim.timer--;
    if (sprite->anim.timer == 0)
    {
        if (cmd->frame > ANIM_CMD_MAX || (cmd = &anim[++sprite->anim.index])->frame > ANIM_CMD_MAX)
        {
            gAnimOffsetCmdEndFuncs[cmd->frame - ANIM_CMD_LOOP](sprite, anim);
        }
        else
        {
            sprite->anim.index--;
            sprite->anim.timer = cmd->duration;
            sprite->anim.flags |= ANIM_FLAG_ADVANCE | ANIM_FLAG_NEW_FRAME;
        }
    }
}

// 0x08005D4C
void AnimOffsetCmd_EndNop(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim)
{
}

// 0x08005D50
void AnimOffsetCmd_End(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim)
{
    sprite->anim.event = ANIM_EVENT_END;
}

// 0x08005D58
void AnimOffsetCmd_Jump(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim)
{
    sprite->anim.flags |= ANIM_FLAG_NEW_FRAME;
    sprite->anim.index = anim[sprite->anim.index].duration;
    sprite->anim.timer = anim[sprite->anim.index].duration;
}

// 0x08005D78
void AnimOffsetCmd_Stop(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim)
{
    sprite->anim.event = ANIM_EVENT_STOP;
}

// 0x08005D80
void AnimOffsetCmd_Loop(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim)
{
    const struct AnimOffsetCmd *cmd;

    if (sprite->anim.loopCount != 0)
    {
        if (--sprite->anim.loopCount != 0)
        {
            sprite->anim.index--;
            while (sprite->anim.index != 0 && anim[sprite->anim.index - 1].frame != ANIM_CMD_LOOP)
                sprite->anim.index--;
            sprite->anim.timer = anim[sprite->anim.index].duration;
            sprite->anim.event = ANIM_EVENT_LOOP;
            sprite->anim.flags |= ANIM_FLAG_NEW_FRAME;
        }
        else
        {
            cmd = &anim[++sprite->anim.index];
            if (cmd->frame > ANIM_CMD_MAX)
            {
                gAnimOffsetCmdStartFuncs[cmd->frame - ANIM_CMD_LOOP](sprite, anim);
            }
            else
            {
                sprite->anim.timer = cmd->duration;
                sprite->anim.event = ANIM_EVENT_NEXT;
                sprite->anim.flags |= ANIM_FLAG_NEW_FRAME;
            }
        }
    }
    else
    {
        sprite->anim.loopCount = anim[sprite->anim.index].duration;
        if (sprite->anim.loopCount != 0)
        {
            sprite->anim.index--;
            while (sprite->anim.index != 0 && anim[sprite->anim.index - 1].frame != ANIM_CMD_LOOP)
                sprite->anim.index--;
            sprite->anim.timer = anim[sprite->anim.index].duration;
            sprite->anim.event = ANIM_EVENT_NEXT;
            sprite->anim.flags |= ANIM_FLAG_NEW_FRAME;
        }
        else
        {
            cmd = &anim[++sprite->anim.index];
            if (cmd->frame > ANIM_CMD_MAX)
            {
                gAnimOffsetCmdStartFuncs[cmd->frame - ANIM_CMD_LOOP](sprite, anim);
            }
            else
            {
                sprite->anim.timer = cmd->duration;
                sprite->anim.event = ANIM_EVENT_NEXT;
                sprite->anim.flags |= ANIM_FLAG_NEW_FRAME;
            }
        }
    }
}

// 0x08005EB4
void AnimOffsetCmd_LoopNop(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim)
{
}

// 0x08005EB8
void SpriteOffset_FlipXY(struct SpriteObj *sprite)
{
    u8 flip = sprite->oam.bits.matrixNum;

    if (flip & 8)
        sprite->offsetX = -sprite->offsetX;
    if (flip & 0x10)
        sprite->offsetY = -sprite->offsetY;
}

// 0x08005EE8
void SpriteOffset_FlipY(struct SpriteObj *sprite)
{
    u32 flip = sprite->oam.bits.matrixNum;

    if (flip & 0x10)
        sprite->offsetY = -sprite->offsetY;
}

// 0x08005F08
void SpriteOffset_FlipX(struct SpriteObj *sprite)
{
    u32 flip = sprite->oam.bits.matrixNum;

    if (flip & 8)
        sprite->offsetX = -sprite->offsetX;
}

// 0x08005F28
bool32 SpriteAnimOffset_UpdateTimed(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim, u8 mode, u8 duration)
{
    u8 index = sprite->anim.index;

    SpriteAnimOffset_Update(sprite, anim, mode);
    if (index != sprite->anim.index && anim[sprite->anim.index].frame <= ANIM_CMD_MAX)
    {
        sprite->anim.timer = duration;
        return TRUE;
    }
    return FALSE;
}

// 0x08005F64
void SpriteAnimOffset_ApplyFrame(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim, u8 mode)
{
    u8 index = sprite->anim.index;
    const struct AnimOffsetCmd *cmd = &anim[index];

    while (cmd->frame > ANIM_CMD_MAX)
    {
        if (index == 0)
            return;
        index--;
        cmd--;
    }
    LOAD_FRAME(sprite, cmd);
    if (!(sprite->oam.bits.affineMode & 1))
        sprite->oam.hw.raw.attr1 = (sprite->oam.hw.raw.attr1 & 0xCFFF) | FRAME_FLIP(sprite, cmd);
    if (mode != OFFSET_MODE_NONE)
    {
        sprite->offsetX = cmd->x;
        sprite->offsetY = cmd->y;
        if (mode != OFFSET_MODE_RAW)
            gSpriteOffsetFuncs[mode](sprite);
    }
}

// 0x0800602C
void SpriteAnimOffset_ApplyOffset(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim, u8 mode)
{
    u8 index = sprite->anim.index;
    const struct AnimOffsetCmd *cmd = &anim[index];

    while (cmd->frame > ANIM_CMD_MAX)
    {
        if (index == 0)
            return;
        index--;
        cmd--;
    }
    if (mode != OFFSET_MODE_NONE)
    {
        sprite->offsetX = cmd->x;
        sprite->offsetY = cmd->y;
        if (mode != OFFSET_MODE_RAW)
            gSpriteOffsetFuncs[mode](sprite);
    }
}

// 0x08006080
void SpriteAnimOffset_GetOffset(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim, u8 mode, s16 *outX, s16 *outY)
{
    u8 index = sprite->anim.index;
    const struct AnimOffsetCmd *cmd = &anim[index];

    while (cmd->frame > ANIM_CMD_MAX)
    {
        if (index == 0)
            return;
        index--;
        cmd--;
    }
    if (mode != OFFSET_MODE_NONE)
    {
        *outX = cmd->x;
        *outY = cmd->y;
        switch (mode)
        {
        case OFFSET_MODE_FLIP_XY:
        {
            u32 flip = sprite->oam.bits.matrixNum;

            if (flip & 8)
                *outX = -*outX;
            if (flip & 0x10)
                *outY = -*outY;
            break;
        }
        case OFFSET_MODE_FLIP_Y:
            if (sprite->oam.bits.matrixNum & 0x10)
                *outY = -*outY;
            break;
        case OFFSET_MODE_FLIP_X:
            if (sprite->oam.bits.matrixNum & 8)
                *outX = -*outX;
            break;
        }
    }
}

// 0x08006130
void SpriteAffine_Start(u8 matrixNum, u8 index, u8 delay)
{
    struct SpriteAffineState *state = &gSpriteAffineStates[matrixNum];

    state->index = index;
    state->timer = delay;
    state->loopCount = 0;
    state->flags = 0;
    if (delay == 0)
        state->flags = AFFINE_FLAG_START;
    state->src.xScale = 0x100;
    state->src.yScale = 0x100;
    state->src.rotation = 0;
}

// 0x0800616C
void SpriteAffine_Restart(u8 matrixNum, u8 index, u8 delay)
{
    struct SpriteAffineState *state = &gSpriteAffineStates[matrixNum];

    state->index = index;
    state->timer = delay;
    state->loopCount = 0;
    state->flags = 0;
    if (delay == 0)
        state->flags = AFFINE_FLAG_START;
}

// 0x0800619C
void SpriteAffine_SetParams(u8 matrixNum, s16 xScale, s16 yScale, u16 rotation)
{
    struct SpriteAffineState *state = &gSpriteAffineStates[matrixNum];

    state->src.xScale = xScale;
    state->src.yScale = yScale;
    state->src.rotation = rotation;
}

// 0x080061BC
struct ObjAffineSrcData *SpriteAffine_GetSrcPtr(u8 matrixNum)
{
    return &gSpriteAffineStates[matrixNum].src;
}

// 0x080061D4
void SpriteAffine_SetSrc(u8 matrixNum, const struct ObjAffineSrcData *src)
{
    gSpriteAffineStates[matrixNum].src = *src;
}

// 0x080061F0
void SpriteAffine_Apply(u8 matrixNum)
{
    struct SpriteAffineState *state = &gSpriteAffineStates[matrixNum];

    Oam_CalcAffineMatrix(&state->src, matrixNum, 1, 2);
}

// 0x08006214
void SpriteAffine_ApplyInverse(u8 matrixNum)
{
    struct SpriteAffineState *state = &gSpriteAffineStates[matrixNum];
    struct ObjAffineSrcData src = state->src;

    src.xScale = InvertScale(src.xScale);
    src.yScale = InvertScale(src.yScale);
    Oam_CalcAffineMatrix(&src, matrixNum, 1, 2);
}

// 0x0800627C
void SpriteAffine_SetPaused(u8 matrixNum, u8 paused)
{
    struct SpriteAffineState *state = &gSpriteAffineStates[matrixNum];

    state->flags = (state->flags & ~AFFINE_FLAG_PAUSED) | paused;
}

// 0x080062A0
u8 SpriteAffine_IsPaused(u8 matrixNum)
{
    return gSpriteAffineStates[matrixNum].flags & AFFINE_FLAG_PAUSED;
}

// 0x080062BC
u8 SpriteAffine_IsEnded(u8 matrixNum)
{
    return gSpriteAffineStates[matrixNum].flags & AFFINE_FLAG_ENDED;
}

// 0x080062DC
u8 SpriteAffine_GetIndex(u8 matrixNum)
{
    return gSpriteAffineStates[matrixNum].index;
}

// 0x080062F4
void SpriteAffine_GetSrc(u8 matrixNum, struct ObjAffineSrcData *out)
{
    *out = gSpriteAffineStates[matrixNum].src;
}

// 0x08006310
void SpriteAffine_Update(u8 matrixNum, const struct AffineAnimCmd *anim)
{
    struct SpriteAffineState *state = &gSpriteAffineStates[matrixNum];
    const struct AffineAnimCmd *cmd = &anim[state->index];
    struct ObjAffineSrcData src;

    if (state->flags & AFFINE_FLAG_START)
    {
        state->flags &= ~AFFINE_FLAG_START;
        state->timer = cmd->duration;
    }
    if (!(state->flags & AFFINE_FLAG_PAUSED) && state->timer != 0)
        state->timer--;
    if (cmd->xScale <= AFFINE_CMD_MAX && !(state->flags & AFFINE_FLAG_PAUSED))
    {
        if (cmd->duration == 0)
        {
            state->src.xScale = cmd->xScale;
            state->src.yScale = cmd->yScale;
            state->src.rotation = cmd->rotation << 8;
        }
        else
        {
            state->src.xScale += cmd->xScale;
            state->src.yScale += cmd->yScale;
            state->src.rotation = (state->src.rotation + (cmd->rotation << 8)) & 0xFF00;
        }
    }
    if (state->timer == 0)
    {
        if (cmd->xScale > AFFINE_CMD_MAX || (cmd = &anim[++state->index])->xScale > AFFINE_CMD_MAX)
            gAffineCmdFuncs[cmd->xScale - AFFINE_CMD_LOOP](state, anim);
        else
            state->timer = cmd->duration;
    }
    src = state->src;
    src.xScale = InvertScale(src.xScale);
    src.yScale = InvertScale(src.yScale);
    Oam_CalcAffineMatrix(&src, matrixNum, 1, 2);
}

// 0x08006444
void AffineCmd_End(struct SpriteAffineState *state, const struct AffineAnimCmd *anim)
{
    state->flags |= AFFINE_FLAG_ENDED;
}

// 0x08006450
void AffineCmd_Jump(struct SpriteAffineState *state, const struct AffineAnimCmd *anim)
{
    state->index = anim[state->index].yScale;
    state->timer = anim[state->index].duration;
}

// 0x08006468
void AffineCmd_Loop(struct SpriteAffineState *state, const struct AffineAnimCmd *anim)
{
    const struct AffineAnimCmd *cmd;

    if (state->loopCount != 0)
    {
        if (--state->loopCount != 0)
        {
            state->index--;
            while (state->index != 0 && anim[state->index - 1].xScale != AFFINE_CMD_LOOP)
                state->index--;
            state->timer = anim[state->index].duration;
        }
        else
        {
            cmd = &anim[++state->index];
            if (cmd->xScale > AFFINE_CMD_MAX)
                gAffineCmdFuncs[cmd->xScale - AFFINE_CMD_LOOP](state, anim);
            else
                state->timer = cmd->duration;
        }
    }
    else
    {
        state->loopCount = anim[state->index].duration;
        if (state->loopCount != 0)
        {
            state->index--;
            while (state->index != 0 && anim[state->index - 1].xScale != AFFINE_CMD_LOOP)
                state->index--;
            state->timer = anim[state->index].duration;
        }
        else
        {
            cmd = &anim[++state->index];
            if (cmd->xScale > AFFINE_CMD_MAX)
                gAffineCmdFuncs[cmd->xScale - AFFINE_CMD_LOOP](state, anim);
            else
                state->timer = cmd->duration;
        }
    }
}

// 0x08006580
s16 InvertScale(s16 scale)
{
    s32 one = 0x10000;

    return one / scale;
}

// 0x08006598
bool32 Sprite_QueueTileCopy(const void *src, void *dst, u32 size)
{
    struct SpriteTileCopy *copy;

    if (gSpriteTileCopyCount < SPRITE_COUNT)
    {
        copy = &gSpriteTileCopies[gSpriteTileCopyCount++];
        copy->src = src;
        copy->dst = dst;
        copy->size = size;
        return FALSE;
    }
    return TRUE;
}

// 0x080065D0
u16 Sub_080065D0(u16 start, u16 length, u16 count)
{
    u32 i = start;
    u32 end = i + length;
    u32 first;
    u32 n;

    if (end > 0x400)
        end = 0x400;
    for (;;)
    {
        while (gSpriteTileBitmap[i / 32] & (1 << (i % 32)))
        {
            i++;
            if (i >= end)
                return SPRITE_TILES_NONE;
        }
        if (i + count > end)
            return SPRITE_TILES_NONE;
        first = i;
        n = 0;
        do
        {
            n++;
            if (n == count)
                goto found;
            i++;
        } while (!(gSpriteTileBitmap[i / 32] & (1 << (i % 32))));
    }

found:
    count += first;
    i = first;
    do
    {
        gSpriteTileBitmap[i / 32] |= 1 << (i % 32);
        i++;
    } while (i < count);
    return first;
}

// 0x080066B8
void Sub_080066B8(u16 tileNum, u16 tileCount)
{
    tileCount += tileNum;
    if (tileCount > 0x400)
        tileCount = 0x400;
    do
    {
        gSpriteTileBitmap[tileNum / 32] &= ~(1 << (tileNum % 32));
        tileNum++;
    } while (tileNum < tileCount);
}

// 0x08006700
u32 Sprite_GetTileBase(void)
{
    return gSpriteTileBase;
}

// 0x0800670C
void Sprite_SetCameraX(s16 x)
{
    gSpriteCameraX = x;
}

// 0x08006718
void Sprite_SetCameraY(s16 y)
{
    gSpriteCameraY = y;
}

// 0x08006724
void Sub_08006724(s16 x, s16 y)
{
    gSpriteCameraX = x;
    gSpriteCameraY = y;
}

// 0x08006738
s16 Sprite_GetCameraX(void)
{
    return gSpriteCameraX;
}

// 0x08006744
s16 Sprite_GetCameraY(void)
{
    return gSpriteCameraY;
}

// 0x08006750
void Sprite_GetScreenPos(const struct SpriteObj *sprite, s16 *outX, s16 *outY)
{
    *outX = sprite->x + sprite->offsetX + sprite->centerX;
    *outY = sprite->y + sprite->offsetY + sprite->centerY;
    if (sprite->useCamera == 1)
    {
        *outY += gSpriteCameraY;
        *outX += gSpriteCameraX;
    }
}

// 0x08006794
s32 SpriteCenter_GetPacked(u8 shapeSize)
{
    return gSpriteCenters[shapeSize].packed;
}

// 0x080067A4
s16 SpriteCenter_GetX(u8 shapeSize)
{
    return gSpriteCenters[shapeSize].pos.x;
}

// 0x080067B8
s16 SpriteCenter_GetY(u8 shapeSize)
{
    return gSpriteCenters[shapeSize].pos.y;
}

// 0x080067CC
void SpriteAnim_SaveState(const struct SpriteObj *sprite, struct SpriteAnimState *out)
{
    *out = sprite->anim;
}

// 0x080067D8
void SpriteAnim_RestoreState(struct SpriteObj *sprite, const struct SpriteAnimState *in)
{
    sprite->anim = *in;
}

// 0x080067E4
void SpriteAffine_SaveState(u8 matrixNum, struct SpriteAffineState *out)
{
    *out = gSpriteAffineStates[matrixNum];
}

// 0x08006804
void SpriteAffine_RestoreState(u8 matrixNum, const struct SpriteAffineState *in)
{
    gSpriteAffineStates[matrixNum] = *in;
}

// 0x08006824
void SpriteAffine_RestoreAndApply(u8 matrixNum, const struct SpriteAffineState *in)
{
    gSpriteAffineStates[matrixNum] = *in;
    SpriteAffine_Apply(matrixNum);
}

// 0x08006848
void SpriteAffine_RestoreAndApplyInverse(u8 matrixNum, const struct SpriteAffineState *in)
{
    gSpriteAffineStates[matrixNum] = *in;
    SpriteAffine_ApplyInverse(matrixNum);
}

// 0x0800686C
void Sub_0800686C(void)
{
    u8 i;
    struct SpriteTileTag *entry;

    gSpriteMatrixMask = 0;
    for (i = 0, entry = gSpriteTileTags; i < ARRAY_COUNT(gSpriteTileTags); entry++, i++)
        entry->tag = SPRITE_TILE_TAG_FREE;
}

// 0x08006898
u16 SpriteTiles_AllocTag(u16 tag, u16 tileCount)
{
    struct SpriteTileTag *entry;
    u16 tileNum;

    entry = SpriteTiles_FindTag(tag);
    if (entry != NULL)
        Sub_080066B8(entry->tileNum, entry->tileCount);
    entry = SpriteTiles_FindTag(SPRITE_TILE_TAG_FREE);
    if (entry == NULL)
        return SPRITE_TILES_NONE;
    tileNum = Sub_080065D0(0, 0x400, tileCount);
    if (tileNum != SPRITE_TILES_NONE)
    {
        entry->tag = tag;
        entry->tileNum = tileNum;
        entry->tileCount = tileCount;
    }
    return tileNum;
}

// 0x080068F0
u16 SpriteTiles_LoadTag(u16 tag, u16 tileCount, const void *src, u16 copyTiles)
{
    u16 tileNum = SpriteTiles_AllocTag(tag, tileCount);

    if (tileNum != SPRITE_TILES_NONE)
        CpuSet(src, (void *)(Sprite_GetTileBase() + tileNum * 32), (copyTiles * 32 / 2) & 0x1FFFFF);
    return tileNum;
}

// 0x0800692C
u16 SpriteTiles_QueueTag(u16 tag, u16 tileCount, const void *src, u16 copyTiles)
{
    u16 tileNum = SpriteTiles_AllocTag(tag, tileCount);

    if (tileNum != SPRITE_TILES_NONE)
        Sprite_QueueTileCopy(src, (void *)(Sprite_GetTileBase() + tileNum * 32), copyTiles * 32);
    return tileNum;
}

// 0x08006968
void SpriteTiles_FreeTag(u16 tag)
{
    struct SpriteTileTag *entry = SpriteTiles_FindTag(tag);

    if (entry != NULL)
    {
        entry->tag = SPRITE_TILE_TAG_FREE;
        Sub_080066B8(entry->tileNum, entry->tileCount);
    }
}

// 0x0800698C
u16 SpriteTiles_GetTag(u16 tag)
{
    struct SpriteTileTag *entry = SpriteTiles_FindTag(tag);

    if (entry != NULL)
        return entry->tileNum;
    return SPRITE_TILES_NONE;
}

// 0x080069A8
struct SpriteTileTag *SpriteTiles_FindTag(u16 tag)
{
    u8 i;
    u8 j;

    for (i = 0, j = ARRAY_COUNT(gSpriteTileTags) - 1; i < j; i++, j--)
    {
        if (gSpriteTileTags[i].tag == tag)
            return &gSpriteTileTags[i];
        if (gSpriteTileTags[j].tag == tag)
            return &gSpriteTileTags[j];
    }
    return NULL;
}

// 0x080069F4
u8 SpriteMatrix_Alloc(void)
{
    u32 i = 0;
    u32 mask = 1;

    do
    {
        if (!(gSpriteMatrixMask & mask))
        {
            gSpriteMatrixMask |= mask;
            return i;
        }
        mask <<= 1;
        i++;
    } while (i < 32);
    return SPRITE_MATRIX_NONE;
}

// 0x08006A28
u8 SpriteMatrix_AllocRange(u8 start, u8 count)
{
    u32 i = start;
    u32 mask = 1;

    while (i != 0)
    {
        i--;
        mask <<= 1;
    }
    do
    {
        if (!(gSpriteMatrixMask & mask))
        {
            gSpriteMatrixMask |= mask;
            return start;
        }
        mask <<= 1;
        start++;
        count--;
    } while (count != 0);
    return SPRITE_MATRIX_NONE;
}

// 0x08006A7C
u8 SpriteMatrix_AllocFrom(u8 start, u8 count)
{
    return SpriteMatrix_AllocRange(start, count);
}

// 0x08006A94
void SpriteMatrix_Reserve(u8 matrixNum)
{
    u32 mask = 1;

    while (matrixNum != 0)
    {
        matrixNum--;
        mask <<= 1;
    }
    gSpriteMatrixMask |= mask;
}

// 0x08006ABC
void SpriteMatrix_Free(u8 matrixNum)
{
    u32 mask = 1;

    while (matrixNum != 0)
    {
        matrixNum--;
        mask <<= 1;
    }
    gSpriteMatrixMask &= ~mask;
}

// 0x08006AE4
s16 SpriteCenter_CalcX(u8 shape, u8 size, u8 affineMode)
{
    u8 shapeSize = size + shape * 4;
    s16 x = SpriteCenter_GetX(shapeSize);

    if (affineMode == 3)
        x *= 2;
    return x;
}

// 0x08006B18
s16 SpriteCenter_CalcY(u8 shape, u8 size, u8 affineMode)
{
    u8 shapeSize = size + shape * 4;
    s16 y = SpriteCenter_GetY(shapeSize);

    if (affineMode == 3)
        y *= 2;
    return y;
}

// 0x08006B4C
void Sprite_UpdateCenter(struct SpriteObj *sprite)
{
    s32 center = SpriteCenter_GetPacked((sprite->oam.bits.shape << 2) | sprite->oam.bits.size);

    sprite->centerX = center;
    sprite->centerY = center >> 16;
    if (sprite->oam.bits.affineMode == 3)
    {
        sprite->centerX = center * 2;
        sprite->centerY = (center >> 16) * 2;
    }
}

// 0x08006B88
void Sprite_AddCamera(s16 *x, s16 *y)
{
    *x += Sprite_GetCameraX();
    *y += Sprite_GetCameraY();
}

// 0x08006BA8
void SpriteAnimOffset_UpdateAndApply(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim, u8 mode)
{
    SpriteAnimOffset_Update(sprite, anim, mode);
    if (sprite->anim.event != ANIM_EVENT_NEXT)
        SpriteAnimOffset_ApplyOffset(sprite, anim, mode);
}

// 0x08006BD0
u8 SpriteShape_GetTileCount(u32 shape, u32 size, u32 bpp)
{
    return gSpriteShapeTileCounts[bpp][shape][size];
}

// 0x08006BE8
u8 SpriteShape_Lookup(u32 index)
{
    return gSpriteShapeTable[index];
}
