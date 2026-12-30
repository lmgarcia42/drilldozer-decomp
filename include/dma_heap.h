#ifndef GUARD_DMA_HEAP_H
#define GUARD_DMA_HEAP_H

#include "global.h"
#include "irq_dma.h"

// Values of DmaRequest.mode. The request functions take DMA_REQUEST_32BIT to
// pick the 32-bit variant; anything else selects the 16-bit one.
#define DMA_REQUEST_COPY32 1
#define DMA_REQUEST_FILL32 2
#define DMA_REQUEST_COPY16 3
#define DMA_REQUEST_FILL16 4

#define DMA_REQUEST_32BIT  1

#define HEAP_BLOCK_MAGIC 0xA3A3

// Header in front of every heap allocation (circular doubly linked list).
struct HeapBlock
{
    /* 0x00 */ u16 used;
    /* 0x02 */ u16 magic;
    /* 0x04 */ u32 size;            // payload size, header excluded
    /* 0x08 */ struct HeapBlock *prev;
    /* 0x0C */ struct HeapBlock *next;
    /* 0x10 */ u8 data[0];
};

struct BgTemplate
{
    u32 bg:2;
    u32 charBaseIndex:2;
    u32 mapBaseIndex:5;
    u32 screenSize:2;
    u32 paletteMode:1;
    u32 priority:2;
    u32 baseTile:10;
};

struct BgState
{
    /* 0x00 */ u32 baseTile:10;
               u32 basePalette:4;
               u32 unk0_14:18;
    /* 0x04 */ void *tilemap;
    /* 0x08 */ s32 x;               // 24.8 fixed point
    /* 0x0C */ s32 y;
};

extern u32 gHeapAllocCount;                         // 0x02020D8C
extern u32 gHeapUsedBytes;                          // 0x02020D90
extern u32 gHeapFreeBytes;                          // 0x02020D94
extern struct HeapBlock *gHeapHead;                 // 0x02020D98
extern struct HeapBlock *gHeapPos;                  // 0x02020D9C
extern struct HeapBlock *gHeapSplitBlock;           // 0x02020DA0
extern void *gHeapStart;                            // 0x030008F4
extern u32 gHeapSize;                               // 0x030008F8
extern struct HeapBlock *gHeapCorruptBlock;         // 0x030008FC
extern struct BgState gBgStates[4];                 // 0x03000900
extern u32 gBgDmaBusyBits[4];                       // 0x03000940

// Queued DMA3 transfers, flushed during VBlank
void Dma_ProcessRequests(void);
s16 Dma_RequestCopy(const void *src, void *dest, u16 size, u8 mode);
s16 Dma_RequestFill(s32 value, void *dest, u16 size, u8 mode);
s16 Dma_CheckRequest(s16 index);

// Heap
void HeapBlock_Init(void *block, struct HeapBlock *prev, struct HeapBlock *next, u32 size);
void HeapBlock_InitFirst(void *block, u32 size);
void *Heap_AllocInternal(void *heapStart, u32 size);
void Heap_FreeInternal(void *heapStart, void *ptr);
void *Heap_AllocZeroedInternal(void *heapStart, u32 size);
bool32 Heap_CheckBlockInternal(void *heapStart, void *ptr);
void Heap_Init(void *start, u32 size);
void *Alloc(u32 size);
void *AllocZeroed(u32 size);
void Free(void *ptr);
bool32 Heap_CheckBlock(void *ptr);
bool32 Heap_CheckAll(void);
u32 Heap_GetAllocCount(void);

// Backgrounds
void Gfx_InitBgSystem(void);
void Bg_InitFromTemplates(u8 mode, const struct BgTemplate *templates, u8 count);
void Bg_InitFromTemplate(const struct BgTemplate *template);
u16 Bg_LoadTiles(u8 bg, const void *src, u16 size, u16 destOffset);
u16 Bg_LoadTilemap(u8 bg, const void *src, u16 size, u16 destOffset);
u16 Bg_LoadPalette(u8 bg, const void *src, u16 size, u16 destOffset);
bool8 Bg_IsDmaBusy(void);
void Bg_ShowAndSync(u8 bg);
void Bg_HideAndSync(u8 bg);
void Bg_SetAttribute(u8 bg, u8 attributeId, u8 value);
u16 Bg_GetInfo(u8 bg, u8 infoId);
s32 Bg_ChangeX(u8 bg, s32 value, u8 op);
s32 Bg_GetX(u8 bg);
s32 Bg_ChangeY(u8 bg, s32 value, u8 op);
s32 Bg_GetY(u8 bg);
void Bg_SetAffineParams(u8 bg, s32 srcCenterX, s32 srcCenterY, s16 dispCenterX, s16 dispCenterY, s16 scaleX, s16 scaleY, u16 rotationAngle);
u8 Bg_AdjustMosaic(u8 value, u8 op);
void Bg_SetTilemapBuffer(u8 bg, void *tilemap);
void Bg_UnsetTilemapBuffer(u8 bg);
void *Bg_GetTilemapBuffer(u8 bg);
void Bg_CopyToTilemapBuffer(u8 bg, const void *src, u16 size, u16 destOffset);
void Bg_CopyTilemapBufferToVram(u8 bg);
void Bg_CopyToTilemapRect(u8 bg, const void *src, u8 destX, u8 destY, u8 width, u8 height);
void Bg_CopyToTilemapRectWithPalette(u8 bg, const void *src, u8 destX, u8 destY, u8 width, u8 height, u8 palette);
void Bg_CopyRectToTilemapRect(u8 bg, const void *src, u8 srcX, u8 srcY, u8 srcWidth, u8 srcHeight, u8 destX, u8 destY, u8 rectWidth, u8 rectHeight, u8 palette, s16 tileOffset, s16 paletteOffset);
void Bg_FillTilemapRectRaw(u8 bg, u16 tile, u8 x, u8 y, u8 width, u8 height);
void Bg_FillTilemapRect(u8 bg, u16 tile, u8 x, u8 y, u8 width, u8 height, u8 palette);
void Bg_WriteTilemapSequence(u8 bg, u16 firstTile, u8 x, u8 y, u8 width, u8 height, u8 palette, s16 tileDelta);
u16 Bg_GetTextMetric(u8 bg, u8 metric);
u32 Bg_GetAffineMetric(u8 bg, u8 metric);
u32 Bg_GetTilemapIndex(s32 x, s32 y, s32 screenSize, u32 screenWidth, u32 screenHeight);
void Bg_CopyTilemapEntry(const u16 *src, u16 *dest, s32 palette, s32 tileOffset, s32 paletteOffset);
u32 Bg_GetType(u8 bg);
bool32 Bg_IsInvalid32(u8 bg);
bool32 Bg_IsTilemapUnset(u8 bg);

#endif // GUARD_DMA_HEAP_H
