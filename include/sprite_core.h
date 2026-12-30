#ifndef GUARD_SPRITE_CORE_H
#define GUARD_SPRITE_CORE_H

#include "global.h"
#include "oam.h"

#define SPRITE_COUNT          128
#define SPRITE_TILES_NONE     0x400   // Returned when no OBJ tiles are free
#define SPRITE_MATRIX_NONE    32      // Returned when no affine matrix is free
#define SPRITE_TILE_TAG_FREE  0xFFFF

// Script entries whose frame (or xScale) is above *_CMD_MAX are commands.
#define ANIM_CMD_MAX          0xFFFC
#define ANIM_CMD_LOOP         0xFFFD
#define AFFINE_CMD_MAX        0x7FFC
#define AFFINE_CMD_LOOP       0x7FFD

// SpriteAnimState.flags
#define ANIM_FLAG_NEW_FRAME   (1 << 0)
#define ANIM_FLAG_LOAD_TIMER  (1 << 1)
#define ANIM_FLAG_ADVANCE     (1 << 2)

// SpriteAnimState.event
#define ANIM_EVENT_NONE       0
#define ANIM_EVENT_END        1
#define ANIM_EVENT_STOP       2
#define ANIM_EVENT_NEXT       3
#define ANIM_EVENT_LOOP       4

// SpriteAffineState.flags
#define AFFINE_FLAG_PAUSED    (1 << 0)
#define AFFINE_FLAG_ENDED     (1 << 1)
#define AFFINE_FLAG_START     (1 << 2)

// How a frame's x/y offset is applied to the sprite
#define OFFSET_MODE_FLIP_XY   0
#define OFFSET_MODE_FLIP_Y    1
#define OFFSET_MODE_FLIP_X    2
#define OFFSET_MODE_RAW       3
#define OFFSET_MODE_NONE      4

struct SpriteOam
{
    /* 0x00 */ u32 y:8;
               u32 affineMode:2;
               u32 objMode:2;
               u32 mosaic:1;
               u32 bpp:1;
               u32 shape:2;
    /* 0x02 */ u32 x:9;
               u32 matrixNum:5; // bit 3: hflip, bit 4: vflip when not affine
               u32 size:2;
    /* 0x04 */ u16 tileNum:10;
               u16 priority:2;
               u16 paletteNum:4;
    /* 0x06 */ u16 affineParam;
};

struct SpriteAnimState
{
    /* 0x0 */ u8 index;
    /* 0x1 */ u8 loopCount;
    /* 0x2 */ u8 timer;
    /* 0x3 */ u8 hFlip;
    /* 0x4 */ u8 vFlip;
    /* 0x5 */ u8 paused;
    /* 0x6 */ u8 event;
    /* 0x7 */ u8 flags;
};

struct SpriteFrameTiles
{
    u32 size;
    const void *tiles;
};

// Fully typed layout of math_rng.h's struct Sprite (same 0x30-byte object).
struct SpriteObj
{
    /* 0x00 */ u8 inUse;
    /* 0x01 */ u8 hidden;
    /* 0x02 */ u8 id;
    /* 0x03 */ u8 priority;
    /* 0x04 */ u8 vramAllocated;
    /* 0x05 */ u8 useCamera;
    /* 0x06 */ u8 unk06[2];
    /* 0x08 */ struct SpriteAnimState anim;
    /* 0x10 */ u16 tileNum;
    /* 0x12 */ u16 tileCount;
    /* 0x14 */ s16 x;
    /* 0x16 */ s16 y;
    /* 0x18 */ s16 offsetX;
    /* 0x1A */ s16 offsetY;
    /* 0x1C */ s16 centerX;
    /* 0x1E */ s16 centerY;
    /* 0x20 */ union {
        struct SpriteOam bits;
        union OamData hw;
    } oam;
    /* 0x28 */ const struct SpriteFrameTiles *tiles;
    /* 0x2C */ u32 unk2C;
};

struct AnimCmd
{
    u16 frame;
    u8 duration; // loop count or jump target for commands
    u8 flip;
};

struct AnimOffsetCmd
{
    u16 frame;
    u8 duration;
    u8 flip;
    s16 x;
    s16 y;
};

struct AffineAnimCmd
{
    s16 xScale;
    s16 yScale; // jump target for commands
    u8 rotation;
    u8 duration; // loop count for commands
};

struct SpriteAffineState
{
    /* 0x0 */ u8 index;
    /* 0x1 */ u8 timer;
    /* 0x2 */ u8 loopCount;
    /* 0x3 */ u8 flags;
    /* 0x4 */ struct ObjAffineSrcData src;
};

struct SpriteTileCopy
{
    const void *src;
    void *dst;
    u32 size;
};

struct SpriteTileTag
{
    u32 tag;
    u32 tileNum;
    u32 tileCount;
};

union SpriteCenter
{
    s32 packed;
    struct {
        s16 x;
        s16 y;
    } pos;
};

typedef void (*AnimCmdFunc)(struct SpriteObj *sprite, const struct AnimCmd *anim);
typedef void (*AnimOffsetCmdFunc)(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim);
typedef void (*AffineCmdFunc)(struct SpriteAffineState *state, const struct AffineAnimCmd *anim);
typedef void (*SpriteOffsetFunc)(struct SpriteObj *sprite);

void Sprite_BuildOam(void);
void Sprite_SortOrder(void);

void SpriteAnim_Start(struct SpriteObj *sprite, u8 index, u8 delay);
void SpriteAnim_Update(struct SpriteObj *sprite, const struct AnimCmd *anim);
void AnimCmd_EndNop(struct SpriteObj *sprite, const struct AnimCmd *anim);
void AnimCmd_End(struct SpriteObj *sprite, const struct AnimCmd *anim);
void AnimCmd_Jump(struct SpriteObj *sprite, const struct AnimCmd *anim);
void AnimCmd_Stop(struct SpriteObj *sprite, const struct AnimCmd *anim);
void AnimCmd_Loop(struct SpriteObj *sprite, const struct AnimCmd *anim);
void AnimCmd_LoopNop(struct SpriteObj *sprite, const struct AnimCmd *anim);
bool32 SpriteAnim_UpdateTimed(struct SpriteObj *sprite, const struct AnimCmd *anim, u8 duration);
void SpriteAnim_ApplyFrame(struct SpriteObj *sprite, const struct AnimCmd *anim);

void SpriteAnimOffset_Update(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim, u8 mode);
void AnimOffsetCmd_EndNop(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim);
void AnimOffsetCmd_End(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim);
void AnimOffsetCmd_Jump(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim);
void AnimOffsetCmd_Stop(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim);
void AnimOffsetCmd_Loop(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim);
void AnimOffsetCmd_LoopNop(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim);
void SpriteOffset_FlipXY(struct SpriteObj *sprite);
void SpriteOffset_FlipY(struct SpriteObj *sprite);
void SpriteOffset_FlipX(struct SpriteObj *sprite);
bool32 SpriteAnimOffset_UpdateTimed(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim, u8 mode, u8 duration);
void SpriteAnimOffset_ApplyFrame(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim, u8 mode);
void SpriteAnimOffset_ApplyOffset(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim, u8 mode);
void SpriteAnimOffset_GetOffset(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim, u8 mode, s16 *outX, s16 *outY);

void SpriteAffine_Start(u8 matrixNum, u8 index, u8 delay);
void SpriteAffine_Restart(u8 matrixNum, u8 index, u8 delay);
void SpriteAffine_SetParams(u8 matrixNum, s16 xScale, s16 yScale, u16 rotation);
struct ObjAffineSrcData *SpriteAffine_GetSrcPtr(u8 matrixNum);
void SpriteAffine_SetSrc(u8 matrixNum, const struct ObjAffineSrcData *src);
void SpriteAffine_Apply(u8 matrixNum);
void SpriteAffine_ApplyInverse(u8 matrixNum);
void SpriteAffine_SetPaused(u8 matrixNum, u8 paused);
u8 SpriteAffine_IsPaused(u8 matrixNum);
u8 SpriteAffine_IsEnded(u8 matrixNum);
u8 SpriteAffine_GetIndex(u8 matrixNum);
void SpriteAffine_GetSrc(u8 matrixNum, struct ObjAffineSrcData *out);
void SpriteAffine_Update(u8 matrixNum, const struct AffineAnimCmd *anim);
void AffineCmd_End(struct SpriteAffineState *state, const struct AffineAnimCmd *anim);
void AffineCmd_Jump(struct SpriteAffineState *state, const struct AffineAnimCmd *anim);
void AffineCmd_Loop(struct SpriteAffineState *state, const struct AffineAnimCmd *anim);
s16 InvertScale(s16 scale);

bool32 Sprite_QueueTileCopy(const void *src, void *dst, u32 size);
u16 Sub_080065D0(u16 start, u16 length, u16 count); // Sprite tile allocator
void Sub_080066B8(u16 tileNum, u16 tileCount);      // Sprite tile free
u32 Sprite_GetTileBase(void);

void Sprite_SetCameraX(s16 x);
void Sprite_SetCameraY(s16 y);
void Sub_08006724(s16 x, s16 y);                    // Set camera X and Y
s16 Sprite_GetCameraX(void);
s16 Sprite_GetCameraY(void);
void Sprite_GetScreenPos(const struct SpriteObj *sprite, s16 *outX, s16 *outY);
s32 SpriteCenter_GetPacked(u8 shapeSize);
s16 SpriteCenter_GetX(u8 shapeSize);
s16 SpriteCenter_GetY(u8 shapeSize);

void SpriteAnim_SaveState(const struct SpriteObj *sprite, struct SpriteAnimState *out);
void SpriteAnim_RestoreState(struct SpriteObj *sprite, const struct SpriteAnimState *in);
void SpriteAffine_SaveState(u8 matrixNum, struct SpriteAffineState *out);
void SpriteAffine_RestoreState(u8 matrixNum, const struct SpriteAffineState *in);
void SpriteAffine_RestoreAndApply(u8 matrixNum, const struct SpriteAffineState *in);
void SpriteAffine_RestoreAndApplyInverse(u8 matrixNum, const struct SpriteAffineState *in);

void Sub_0800686C(void);                            // Reset tile tags and matrix mask
u16 SpriteTiles_AllocTag(u16 tag, u16 tileCount);
u16 SpriteTiles_LoadTag(u16 tag, u16 tileCount, const void *src, u16 copyTiles);
u16 SpriteTiles_QueueTag(u16 tag, u16 tileCount, const void *src, u16 copyTiles);
void SpriteTiles_FreeTag(u16 tag);
u16 SpriteTiles_GetTag(u16 tag);
struct SpriteTileTag *SpriteTiles_FindTag(u16 tag);

u8 SpriteMatrix_Alloc(void);
u8 SpriteMatrix_AllocRange(u8 start, u8 count);
u8 SpriteMatrix_AllocFrom(u8 start, u8 count);
void SpriteMatrix_Reserve(u8 matrixNum);
void SpriteMatrix_Free(u8 matrixNum);

s16 SpriteCenter_CalcX(u8 shape, u8 size, u8 affineMode);
s16 SpriteCenter_CalcY(u8 shape, u8 size, u8 affineMode);
void Sprite_UpdateCenter(struct SpriteObj *sprite);
void Sprite_AddCamera(s16 *x, s16 *y);
void SpriteAnimOffset_UpdateAndApply(struct SpriteObj *sprite, const struct AnimOffsetCmd *anim, u8 mode);
u8 SpriteShape_GetTileCount(u32 shape, u32 size, u32 bpp);
u8 SpriteShape_Lookup(u32 index);

#endif // GUARD_SPRITE_CORE_H
