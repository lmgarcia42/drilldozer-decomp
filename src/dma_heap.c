#include "global.h"
#include "irq_dma.h"
#include "dma_heap.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void CpuSet(const void *src, void *dst, u32 control);        // 0x080F86FC
extern void LZ77UnCompWram(const void *src, void *dst);             // 0x080F8710

#define CPU_SET_32BIT 0x04000000
#define CPU_SET_FILL  0x01000000

#define IWRAM_END 0x03008000

#define VCOUNT_VBLANK_LIMIT 224
#define DMA_MAX_PER_VBLANK  (40 * 1024)
#define DMA_BLOCK_SIZE      0x1000

#define DMA_ENABLE    0x8000
#define DMA_32BIT     0x0400
#define DMA_16BIT     0x0000
#define DMA_SRC_FIXED 0x0100

#define DMA3_SET(src, dest, control)              \
{                                                 \
    vu32 *dmaRegs = (vu32 *)(REG_BASE + 0xD4);    \
    dmaRegs[0] = (vu32)(src);                     \
    dmaRegs[1] = (vu32)(dest);                    \
    dmaRegs[2] = (vu32)(control);                 \
    dmaRegs[2];                                   \
}

#define DMA3_COPY(src, dest, size, bit) \
    DMA3_SET(src, dest, (DMA_ENABLE | DMA_##bit##BIT) << 16 | ((size) / (bit / 8)))

#define DMA3_FILL(value, dest, size, bit)                                                  \
{                                                                                          \
    vu##bit tmp = (vu##bit)(value);                                                        \
    DMA3_SET(&tmp, dest, (DMA_ENABLE | DMA_##bit##BIT | DMA_SRC_FIXED) << 16 | ((size) / (bit / 8))); \
}

// Transfer in 4 KiB blocks so that other interrupts and DMAs can get in between.
#define DMA3_COPY_LARGE(src, dest, size, bit)             \
{                                                         \
    const void *_src = src;                               \
    void *_dest = dest;                                   \
    u32 _size = size;                                     \
    while (1)                                             \
    {                                                     \
        if (_size <= DMA_BLOCK_SIZE)                      \
        {                                                 \
            DMA3_COPY(_src, _dest, _size, bit);           \
            break;                                        \
        }                                                 \
        DMA3_COPY(_src, _dest, DMA_BLOCK_SIZE, bit);      \
        _src += DMA_BLOCK_SIZE;                           \
        _dest += DMA_BLOCK_SIZE;                          \
        _size -= DMA_BLOCK_SIZE;                          \
    }                                                     \
}

#define DMA3_FILL_LARGE(value, dest, size, bit)           \
{                                                         \
    void *_dest = dest;                                   \
    u32 _size = size;                                     \
    while (1)                                             \
    {                                                     \
        if (_size <= DMA_BLOCK_SIZE)                      \
        {                                                 \
            DMA3_FILL(value, _dest, _size, bit);          \
            break;                                        \
        }                                                 \
        DMA3_FILL(value, _dest, DMA_BLOCK_SIZE, bit);     \
        _dest += DMA_BLOCK_SIZE;                          \
        _size -= DMA_BLOCK_SIZE;                          \
    }                                                     \
}

#define REG_OFFSET_BG0HOFS 0x10
#define REG_OFFSET_BG0VOFS 0x12
#define REG_OFFSET_BG1HOFS 0x14
#define REG_OFFSET_BG1VOFS 0x16
#define REG_OFFSET_BG2HOFS 0x18
#define REG_OFFSET_BG2VOFS 0x1A
#define REG_OFFSET_BG3HOFS 0x1C
#define REG_OFFSET_BG3VOFS 0x1E
#define REG_OFFSET_BG2X_L  0x28
#define REG_OFFSET_BG2X_H  0x2A
#define REG_OFFSET_BG2Y_L  0x2C
#define REG_OFFSET_BG2Y_H  0x2E
#define REG_OFFSET_BG3X_L  0x38
#define REG_OFFSET_BG3X_H  0x3A
#define REG_OFFSET_BG3Y_L  0x3C
#define REG_OFFSET_BG3Y_H  0x3E
#define REG_OFFSET_MOSAIC  0x4C

// attributeId values of Bg_GetAttribute
#define BG_ATTR_VISIBLE       1
#define BG_ATTR_CHAR_BASE     2
#define BG_ATTR_MAP_BASE      3
#define BG_ATTR_SCREEN_SIZE   4
#define BG_ATTR_PALETTE_MODE  5
#define BG_ATTR_PRIORITY      6
#define BG_ATTR_MOSAIC        7
#define BG_ATTR_WRAPAROUND    8

#define BG_ATTR_KEEP 0xFF

#define BG_LOAD_TILES   1
#define BG_LOAD_TILEMAP 2

#define BG_TYPE_TEXT   0
#define BG_TYPE_AFFINE 1
#define BG_TYPE_NONE   0xFFFF

#define BG_METRIC_SIZE   0
#define BG_METRIC_WIDTH  1
#define BG_METRIC_HEIGHT 2

// 0x080010F8
void Dma_ProcessRequests(void)
{
    u16 bytesTransferred;

    if (gDmaLocked)
        return;

    bytesTransferred = 0;
    while (gDmaRequests[gDmaCursor].size != 0)
    {
        bytesTransferred += gDmaRequests[gDmaCursor].size;
        if (bytesTransferred > DMA_MAX_PER_VBLANK)
            return;
        if (*(u8 *)&REG_VCOUNT > VCOUNT_VBLANK_LIMIT)
            return;

        switch (gDmaRequests[gDmaCursor].mode)
        {
        case DMA_REQUEST_COPY32:
            DMA3_COPY_LARGE(gDmaRequests[gDmaCursor].src, gDmaRequests[gDmaCursor].dest, gDmaRequests[gDmaCursor].size, 32);
            break;
        case DMA_REQUEST_FILL32:
            DMA3_FILL_LARGE(gDmaRequests[gDmaCursor].value, gDmaRequests[gDmaCursor].dest, gDmaRequests[gDmaCursor].size, 32);
            break;
        case DMA_REQUEST_COPY16:
            DMA3_COPY_LARGE(gDmaRequests[gDmaCursor].src, gDmaRequests[gDmaCursor].dest, gDmaRequests[gDmaCursor].size, 16);
            break;
        case DMA_REQUEST_FILL16:
            DMA3_FILL_LARGE(gDmaRequests[gDmaCursor].value, gDmaRequests[gDmaCursor].dest, gDmaRequests[gDmaCursor].size, 16);
            break;
        }

        gDmaRequests[gDmaCursor].src = NULL;
        gDmaRequests[gDmaCursor].dest = NULL;
        gDmaRequests[gDmaCursor].size = 0;
        gDmaRequests[gDmaCursor].mode = 0;
        gDmaRequests[gDmaCursor].value = 0;
        gDmaCursor++;
        if (gDmaCursor >= DMA_REQUEST_COUNT)
            gDmaCursor = 0;
    }
}

// 0x08001370
s16 Dma_RequestCopy(const void *src, void *dest, u16 size, u8 mode)
{
    s32 cursor;
    s32 i = 0;

    gDmaLocked = TRUE;
    cursor = gDmaCursor;
    while (i < DMA_REQUEST_COUNT)
    {
        if (gDmaRequests[cursor].size == 0)
        {
            gDmaRequests[cursor].src = src;
            gDmaRequests[cursor].dest = dest;
            gDmaRequests[cursor].size = size;
            if (mode == DMA_REQUEST_32BIT)
                gDmaRequests[cursor].mode = DMA_REQUEST_COPY32;
            else
                gDmaRequests[cursor].mode = DMA_REQUEST_COPY16;
            gDmaLocked = FALSE;
            return cursor;
        }
        if (++cursor >= DMA_REQUEST_COUNT)
            cursor = 0;
        i++;
    }
    gDmaLocked = FALSE;
    return -1;
}

// 0x08001408
s16 Dma_RequestFill(s32 value, void *dest, u16 size, u8 mode)
{
    s32 cursor;
    s32 i = 0;

    cursor = gDmaCursor;
    gDmaLocked = TRUE;
    while (i < DMA_REQUEST_COUNT)
    {
        if (gDmaRequests[cursor].size == 0)
        {
            gDmaRequests[cursor].dest = dest;
            gDmaRequests[cursor].size = size;
            gDmaRequests[cursor].mode = mode;
            gDmaRequests[cursor].value = value;
            if (mode == DMA_REQUEST_32BIT)
                gDmaRequests[cursor].mode = DMA_REQUEST_FILL32;
            else
                gDmaRequests[cursor].mode = DMA_REQUEST_FILL16;
            gDmaLocked = FALSE;
            return cursor;
        }
        if (++cursor >= DMA_REQUEST_COUNT)
            cursor = 0;
        i++;
    }
    gDmaLocked = FALSE;
    return -1;
}

// 0x080014AC - returns -1 while the request (or any request, for index -1) is pending
s16 Dma_CheckRequest(s16 index)
{
    s32 i = 0;

    if (index == -1)
    {
        for (; i < DMA_REQUEST_COUNT; i++)
        {
            if (gDmaRequests[i].size != 0)
                return -1;
        }
        return 0;
    }
    if (gDmaRequests[index].size != 0)
        return -1;
    return 0;
}

// 0x080014EC
void HeapBlock_Init(void *block, struct HeapBlock *prev, struct HeapBlock *next, u32 size)
{
    struct HeapBlock *header = block;

    header->used = FALSE;
    header->magic = HEAP_BLOCK_MAGIC;
    header->size = size;
    header->prev = prev;
    header->next = next;
}

// 0x08001508
void HeapBlock_InitFirst(void *block, u32 size)
{
    HeapBlock_Init(block, block, block, size - sizeof(struct HeapBlock));
}

// 0x0800151C
void *Heap_AllocInternal(void *heapStart, u32 size)
{
    u32 splitSize;

    gHeapHead = heapStart;
    gHeapPos = heapStart;

    if (size & 3)
        size = 4 * (size / 4 + 1);

    while (1)
    {
        if (!gHeapPos->used)
        {
            if (gHeapPos->size >= size)
            {
                if (gHeapPos->size - size < 2 * sizeof(struct HeapBlock))
                {
                    // Too small to split
                    gHeapPos->used = TRUE;
                    return gHeapPos->data;
                }
                else
                {
                    splitSize = gHeapPos->size;
                    splitSize -= sizeof(struct HeapBlock);
                    splitSize -= size;
                    gHeapSplitBlock = (struct HeapBlock *)(gHeapPos->data + size);
                    gHeapPos->used = TRUE;
                    gHeapPos->size = size;
                    HeapBlock_Init(gHeapSplitBlock, gHeapPos, gHeapPos->next, splitSize);
                    gHeapPos->next = gHeapSplitBlock;
                    if (gHeapSplitBlock->next != gHeapHead)
                        gHeapSplitBlock->next->prev = gHeapSplitBlock;
                    return gHeapPos->data;
                }
            }
        }
        if (gHeapPos->next == gHeapHead)
            return NULL;
        gHeapPos = gHeapPos->next;
    }
}

// 0x080015B4
void Heap_FreeInternal(void *heapStart, void *ptr)
{
    if (ptr != NULL)
    {
        struct HeapBlock *head = heapStart;
        struct HeapBlock *block = (struct HeapBlock *)((u8 *)ptr - sizeof(struct HeapBlock));

        block->used = FALSE;

        // Merge with the next block
        if (block->next != head && !block->next->used)
        {
            block->size += sizeof(struct HeapBlock) + block->next->size;
            block->next->magic = 0;
            block->next = block->next->next;
            if (block->next != head)
                block->next->prev = block;
        }

        // Merge with the previous block
        if (block != head && !block->prev->used)
        {
            block->prev->next = block->next;
            if (block->next != head)
                block->next->prev = block->prev;
            block->magic = 0;
            block->prev->size += sizeof(struct HeapBlock) + block->size;
        }
    }
}

// 0x08001618
void *Heap_AllocZeroedInternal(void *heapStart, u32 size)
{
    void *mem = Heap_AllocInternal(heapStart, size);

    if (mem != NULL)
    {
        vu32 zero;

        if (size & 3)
            size = 4 * (size / 4 + 1);
        zero = 0;
        CpuSet((const void *)&zero, mem, CPU_SET_32BIT | CPU_SET_FILL | (size / 4 & 0x1FFFFF));
    }
    return mem;
}

// 0x08001658
bool32 Heap_CheckBlockInternal(void *heapStart, void *ptr)
{
    struct HeapBlock *head = heapStart;
    struct HeapBlock *block = (struct HeapBlock *)((u8 *)ptr - sizeof(struct HeapBlock));

    if (block->magic != HEAP_BLOCK_MAGIC)
        return FALSE;
    if (block->next->magic != HEAP_BLOCK_MAGIC)
        return FALSE;
    if (block->next != head && block->next->prev != block)
        return FALSE;
    if (block->prev->magic != HEAP_BLOCK_MAGIC)
        return FALSE;
    if (block->prev != head && block->prev->next != block)
        return FALSE;
    if (block->next != head && block->next != (struct HeapBlock *)(block->data + block->size))
        return FALSE;
    return TRUE;
}

// 0x080016B0
void Heap_Init(void *start, u32 size)
{
    gHeapStart = start;
    gHeapSize = size;
    HeapBlock_InitFirst(start, size);
    gHeapAllocCount = 0;
    gHeapUsedBytes = 0;
    gHeapFreeBytes = gHeapSize;
}

// 0x080016E8
void *Alloc(u32 size)
{
    void *mem = Heap_AllocInternal(gHeapStart, size);
    struct HeapBlock *block = (struct HeapBlock *)((u8 *)mem - sizeof(struct HeapBlock));
    u32 total = block->size + sizeof(struct HeapBlock);

    gHeapUsedBytes += total;
    gHeapFreeBytes -= total;
    gHeapAllocCount++;
    return mem;
}

// 0x08001728
void *AllocZeroed(u32 size)
{
    void *mem = Heap_AllocZeroedInternal(gHeapStart, size);
    struct HeapBlock *block = (struct HeapBlock *)((u8 *)mem - sizeof(struct HeapBlock));
    u32 total = block->size + sizeof(struct HeapBlock);

    gHeapUsedBytes += total;
    gHeapFreeBytes -= total;
    gHeapAllocCount++;
    return mem;
}

// 0x08001768
void Free(void *ptr)
{
    struct HeapBlock *block = (struct HeapBlock *)((u8 *)ptr - sizeof(struct HeapBlock));
    u32 total = block->size + sizeof(struct HeapBlock);

    gHeapUsedBytes -= total;
    gHeapFreeBytes += total;
    gHeapAllocCount--;
    Heap_FreeInternal(gHeapStart, ptr);
}

// 0x080017A8
bool32 Heap_CheckBlock(void *ptr)
{
    return Heap_CheckBlockInternal(gHeapStart, ptr);
}

// 0x080017BC
bool32 Heap_CheckAll(void)
{
    struct HeapBlock *block = gHeapStart;

    do
    {
        if (!Heap_CheckBlockInternal(gHeapStart, block->data))
        {
            gHeapCorruptBlock = block;
            return FALSE;
        }
        block = block->next;
    } while (block != gHeapStart);
    return TRUE;
}

// 0x080017F4
u32 Heap_GetAllocCount(void)
{
    return gHeapAllocCount;
}

// 0x08001800
void Gfx_InitBgSystem(void)
{
    s32 i;

    Gfx_InitOam();
    for (i = 0; i < 4; i++)
        gBgDmaBusyBits[i] = 0;
}

// 0x08001820
void Bg_InitFromTemplates(u8 mode, const struct BgTemplate *templates, u8 count)
{
    s32 i;
    u8 bg;

    Bg_SetMode(mode);
    Bg_ResetConfigs();

    for (i = 0; i < count; i++)
    {
        bg = templates[i].bg;
        if (bg < 4)
        {
            Bg_SetAttributes(bg,
                             templates[i].charBaseIndex,
                             templates[i].mapBaseIndex,
                             templates[i].screenSize,
                             templates[i].paletteMode,
                             templates[i].priority,
                             0,
                             0);

            gBgStates[bg].baseTile = templates[i].baseTile;
            gBgStates[bg].basePalette = 0;
            gBgStates[bg].unk0_14 = 0;
            gBgStates[bg].tilemap = NULL;
            gBgStates[bg].x = 0;
            gBgStates[bg].y = 0;
        }
    }
}

// 0x080018E8
void Bg_InitFromTemplate(const struct BgTemplate *template)
{
    u8 bg = template->bg;

    if (bg < 4)
    {
        Bg_SetAttributes(bg,
                         template->charBaseIndex,
                         template->mapBaseIndex,
                         template->screenSize,
                         template->paletteMode,
                         template->priority,
                         0,
                         0);

        gBgStates[bg].baseTile = template->baseTile;
        gBgStates[bg].basePalette = 0;
        gBgStates[bg].unk0_14 = 0;
        gBgStates[bg].tilemap = NULL;
        gBgStates[bg].x = 0;
        gBgStates[bg].y = 0;
    }
}

// 0x0800196C
u16 Bg_LoadTiles(u8 bg, const void *src, u16 size, u16 destOffset)
{
    u16 offset;
    u8 cursor;

    if (Bg_GetAttribute(bg, BG_ATTR_PALETTE_MODE) == 0)
        offset = (gBgStates[bg].baseTile + destOffset) * 0x20;
    else
        offset = (gBgStates[bg].baseTile + destOffset) * 0x40;

    cursor = Bg_LoadVram(bg, src, size, offset, BG_LOAD_TILES);
    if (cursor == 0xFF)
        return -1;
    gBgDmaBusyBits[cursor / 32] |= 1 << (cursor % 32);
    return cursor;
}

// 0x08001A00
u16 Bg_LoadTilemap(u8 bg, const void *src, u16 size, u16 destOffset)
{
    u8 cursor = Bg_LoadVram(bg, src, size, destOffset * 0x20, BG_LOAD_TILEMAP);

    if (cursor == 0xFF)
        return -1;
    gBgDmaBusyBits[cursor / 32] |= 1 << (cursor % 32);
    return cursor;
}

// 0x08001A50
u16 Bg_LoadPalette(u8 bg, const void *src, u16 size, u16 destOffset)
{
    u16 offset;
    s8 cursor;

    if (!Bg_IsInvalid32(bg))
    {
        offset = gBgStates[bg].basePalette * 0x20 + destOffset * 2;
        cursor = Dma_RequestCopy(src, (void *)(PLTT + offset), size, 0);
        if (cursor == -1)
            return -1;
    }
    else
    {
        return -1;
    }
    gBgDmaBusyBits[cursor / 32] |= 1 << (cursor % 32);
    return (u8)cursor;
}

// 0x08001AD8
bool8 Bg_IsDmaBusy(void)
{
    s32 i;

    for (i = 0; i < DMA_REQUEST_COUNT; i++)
    {
        u8 word = i / 32;
        u8 bit = i % 32;

        if (gBgDmaBusyBits[word] & (1 << bit))
        {
            s8 status = Dma_CheckRequest(i);

            if (status == -1)
                return TRUE;
            gBgDmaBusyBits[word] &= ~(1 << bit);
        }
    }
    return FALSE;
}

// 0x08001B34
void Bg_ShowAndSync(u8 bg)
{
    Bg_Show(bg);
    Bg_SyncVisibilityAndMode();
}

// 0x08001B48
void Bg_HideAndSync(u8 bg)
{
    Bg_Hide(bg);
    Bg_SyncVisibilityAndMode();
}

// 0x08001B5C
void Bg_SetAttribute(u8 bg, u8 attributeId, u8 value)
{
    switch (attributeId)
    {
    case 1:
        Bg_SetAttributes(bg, value, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP);
        break;
    case 2:
        Bg_SetAttributes(bg, BG_ATTR_KEEP, value, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP);
        break;
    case 3:
        Bg_SetAttributes(bg, BG_ATTR_KEEP, BG_ATTR_KEEP, value, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP);
        break;
    case 4:
        Bg_SetAttributes(bg, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, value, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP);
        break;
    case 7:
        Bg_SetAttributes(bg, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, value, BG_ATTR_KEEP, BG_ATTR_KEEP);
        break;
    case 5:
        Bg_SetAttributes(bg, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, value, BG_ATTR_KEEP);
        break;
    case 6:
        Bg_SetAttributes(bg, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, BG_ATTR_KEEP, value);
        break;
    }
}

// 0x08001C20 - unknown ids fall off the end without a return value, as in the original
u16 Bg_GetInfo(u8 bg, u8 infoId)
{
    switch (infoId)
    {
    case 1:
        return Bg_GetAttribute(bg, BG_ATTR_CHAR_BASE);
    case 2:
        return Bg_GetAttribute(bg, BG_ATTR_MAP_BASE);
    case 3:
        return Bg_GetAttribute(bg, BG_ATTR_SCREEN_SIZE);
    case 4:
        return Bg_GetAttribute(bg, BG_ATTR_PALETTE_MODE);
    case 7:
        return Bg_GetAttribute(bg, BG_ATTR_PRIORITY);
    case 5:
        return Bg_GetAttribute(bg, BG_ATTR_MOSAIC);
    case 6:
        return Bg_GetAttribute(bg, BG_ATTR_WRAPAROUND);
    case 8:
        switch (Bg_GetType(bg))
        {
        case BG_TYPE_TEXT:
            return Bg_GetTextMetric(bg, BG_METRIC_SIZE) * 0x800;
        case BG_TYPE_AFFINE:
            return Bg_GetAffineMetric(bg, BG_METRIC_SIZE) * 0x100;
        default:
            return 0;
        }
    case 9:
        return Bg_GetType(bg);
    case 10:
        return gBgStates[bg].baseTile;
    }
}

// 0x08001D1C
s32 Bg_ChangeX(u8 bg, s32 value, u8 op)
{
    u8 mode;
    u16 high, low;

    if (Bg_IsInvalid32(bg) || !Bg_GetAttribute(bg, BG_ATTR_VISIBLE))
        return -1;

    switch (op)
    {
    case 0:
    default:
        gBgStates[bg].x = value;
        break;
    case 1:
        gBgStates[bg].x += value;
        break;
    case 2:
        gBgStates[bg].x -= value;
        break;
    }

    mode = Bg_GetMode();

    switch (bg)
    {
    case 0:
        high = gBgStates[0].x >> 8;
        Gfx_SetDispReg(REG_OFFSET_BG0HOFS, high);
        break;
    case 1:
        high = gBgStates[1].x >> 8;
        Gfx_SetDispReg(REG_OFFSET_BG1HOFS, high);
        break;
    case 2:
        if (mode == 0)
        {
            high = gBgStates[2].x >> 8;
            Gfx_SetDispReg(REG_OFFSET_BG2HOFS, high);
        }
        else
        {
            high = gBgStates[2].x >> 16;
            low = gBgStates[2].x;
            Gfx_SetDispReg(REG_OFFSET_BG2X_H, high);
            Gfx_SetDispReg(REG_OFFSET_BG2X_L, low);
        }
        break;
    case 3:
        if (mode == 0)
        {
            high = gBgStates[3].x >> 8;
            Gfx_SetDispReg(REG_OFFSET_BG3HOFS, high);
        }
        else if (mode == 2)
        {
            high = gBgStates[3].x >> 16;
            low = gBgStates[3].x;
            Gfx_SetDispReg(REG_OFFSET_BG3X_H, high);
            Gfx_SetDispReg(REG_OFFSET_BG3X_L, low);
        }
        break;
    }

    return gBgStates[bg].x;
}

// 0x08001E58
s32 Bg_GetX(u8 bg)
{
    if (Bg_IsInvalid32(bg))
        return -1;
    else if (!Bg_GetAttribute(bg, BG_ATTR_VISIBLE))
        return -1;
    else
        return gBgStates[bg].x;
}

// 0x08001E94
s32 Bg_ChangeY(u8 bg, s32 value, u8 op)
{
    u8 mode;
    u16 high, low;

    if (Bg_IsInvalid32(bg) || !Bg_GetAttribute(bg, BG_ATTR_VISIBLE))
        return -1;

    switch (op)
    {
    case 0:
    default:
        gBgStates[bg].y = value;
        break;
    case 1:
        gBgStates[bg].y += value;
        break;
    case 2:
        gBgStates[bg].y -= value;
        break;
    }

    mode = Bg_GetMode();

    switch (bg)
    {
    case 0:
        high = gBgStates[0].y >> 8;
        Gfx_SetDispReg(REG_OFFSET_BG0VOFS, high);
        break;
    case 1:
        high = gBgStates[1].y >> 8;
        Gfx_SetDispReg(REG_OFFSET_BG1VOFS, high);
        break;
    case 2:
        if (mode == 0)
        {
            high = gBgStates[2].y >> 8;
            Gfx_SetDispReg(REG_OFFSET_BG2VOFS, high);
        }
        else
        {
            high = gBgStates[2].y >> 16;
            low = gBgStates[2].y;
            Gfx_SetDispReg(REG_OFFSET_BG2Y_H, high);
            Gfx_SetDispReg(REG_OFFSET_BG2Y_L, low);
        }
        break;
    case 3:
        if (mode == 0)
        {
            high = gBgStates[3].y >> 8;
            Gfx_SetDispReg(REG_OFFSET_BG3VOFS, high);
        }
        else if (mode == 2)
        {
            high = gBgStates[3].y >> 16;
            low = gBgStates[3].y;
            Gfx_SetDispReg(REG_OFFSET_BG3Y_H, high);
            Gfx_SetDispReg(REG_OFFSET_BG3Y_L, low);
        }
        break;
    }

    return gBgStates[bg].y;
}

// 0x08001FD0
s32 Bg_GetY(u8 bg)
{
    if (Bg_IsInvalid32(bg))
        return -1;
    else if (!Bg_GetAttribute(bg, BG_ATTR_VISIBLE))
        return -1;
    else
        return gBgStates[bg].y;
}

// 0x0800200C
void Bg_SetAffineParams(u8 bg, s32 srcCenterX, s32 srcCenterY, s16 dispCenterX, s16 dispCenterY, s16 scaleX, s16 scaleY, u16 rotationAngle)
{
    Bg_SetAffine(bg, srcCenterX, srcCenterY, dispCenterX, dispCenterY, scaleX, scaleY, rotationAngle);
}

// 0x0800204C
u8 Bg_AdjustMosaic(u8 value, u8 op)
{
    u16 mosaic = Gfx_GetDispReg(REG_OFFSET_MOSAIC);
    s16 h = mosaic & 0xF;
    s16 v = (mosaic >> 4) & 0xF;

    mosaic &= 0xFF00;

    switch (op)
    {
    case 0:
    default:
        h = value & 0xF;
        v = value >> 4;
        break;
    case 1:
        h = value & 0xF;
        break;
    case 2:
        if (h + value > 0xF)
            h = 0xF;
        else
            h += value;
        break;
    case 3:
        if (h - value < 0)
            h = 0;
        else
            h -= value;
        break;
    case 4:
        v = value & 0xF;
        break;
    case 5:
        if (v + value > 0xF)
            v = 0xF;
        else
            v += value;
        break;
    case 6:
        if (v - value < 0)
            v = 0;
        else
            v -= value;
        break;
    }

    mosaic |= (v << 4) & 0xF0;
    mosaic |= h & 0xF;
    Gfx_SetDispReg(REG_OFFSET_MOSAIC, mosaic);
    return mosaic;
}

// 0x0800212C
void Bg_SetTilemapBuffer(u8 bg, void *tilemap)
{
    if (!Bg_IsInvalid32(bg) && Bg_GetAttribute(bg, BG_ATTR_VISIBLE))
        gBgStates[bg].tilemap = tilemap;
}

// 0x08002160
void Bg_UnsetTilemapBuffer(u8 bg)
{
    if (!Bg_IsInvalid32(bg) && Bg_GetAttribute(bg, BG_ATTR_VISIBLE))
        gBgStates[bg].tilemap = NULL;
}

// 0x08002194
void *Bg_GetTilemapBuffer(u8 bg)
{
    if (Bg_IsInvalid32(bg))
        return NULL;
    else if (!Bg_GetAttribute(bg, BG_ATTR_VISIBLE))
        return NULL;
    else
        return gBgStates[bg].tilemap;
}

// 0x080021CC - a size of 0 means that src is LZ77-compressed
void Bg_CopyToTilemapBuffer(u8 bg, const void *src, u16 size, u16 destOffset)
{
    if (!Bg_IsInvalid32(bg) && !Bg_IsTilemapUnset(bg))
    {
        if (size != 0)
            CpuSet(src, gBgStates[bg].tilemap + destOffset * 0x20, size / 2 & 0x1FFFFF);
        else
            LZ77UnCompWram(src, gBgStates[bg].tilemap + destOffset * 0x20);
    }
}

// 0x08002248
void Bg_CopyTilemapBufferToVram(u8 bg)
{
    u16 size;

    if (!Bg_IsInvalid32(bg) && !Bg_IsTilemapUnset(bg))
    {
        switch (Bg_GetType(bg))
        {
        case BG_TYPE_TEXT:
            size = Bg_GetTextMetric(bg, BG_METRIC_SIZE) * 0x800;
            break;
        case BG_TYPE_AFFINE:
            size = Bg_GetAffineMetric(bg, BG_METRIC_SIZE) * 0x100;
            break;
        default:
            size = 0;
            break;
        }
        Bg_LoadVram(bg, gBgStates[bg].tilemap, size, 0, BG_LOAD_TILEMAP);
    }
}

// 0x080022B0
void Bg_CopyToTilemapRect(u8 bg, const void *src, u8 destX, u8 destY, u8 width, u8 height)
{
    u16 x, y;
    u16 pitch;

    if (!Bg_IsInvalid32(bg) && !Bg_IsTilemapUnset(bg))
    {
        switch (Bg_GetType(bg))
        {
        case BG_TYPE_TEXT:
        {
            const u16 *entry = src;

            for (y = destY; y < destY + height; y++)
            {
                for (x = destX; x < destX + width; x++)
                    ((u16 *)gBgStates[bg].tilemap)[y * 0x20 + x] = *entry++;
            }
            break;
        }
        case BG_TYPE_AFFINE:
        {
            const u8 *entry = src;

            pitch = Bg_GetAffineMetric(bg, BG_METRIC_WIDTH);
            for (y = destY; y < destY + height; y++)
            {
                for (x = destX; x < destX + width; x++)
                    ((u8 *)gBgStates[bg].tilemap)[y * pitch + x] = *entry++;
            }
            break;
        }
        }
    }
}

// 0x080023B4
void Bg_CopyToTilemapRectWithPalette(u8 bg, const void *src, u8 destX, u8 destY, u8 width, u8 height, u8 palette)
{
    Bg_CopyRectToTilemapRect(bg, src, 0, 0, width, height, destX, destY, width, height, palette, 0, 0);
}

// 0x080023F8
void Bg_CopyRectToTilemapRect(u8 bg, const void *src, u8 srcX, u8 srcY, u8 srcWidth, u8 srcHeight, u8 destX, u8 destY, u8 rectWidth, u8 rectHeight, u8 palette, s16 tileOffset, s16 paletteOffset)
{
    u16 screenWidth, screenHeight, screenSize;
    u16 pitch;
    const void *entry;
    u16 y, x;

    if (!Bg_IsInvalid32(bg) && !Bg_IsTilemapUnset(bg))
    {
        screenSize = Bg_GetAttribute(bg, BG_ATTR_SCREEN_SIZE);
        screenWidth = Bg_GetTextMetric(bg, BG_METRIC_WIDTH) * 0x20;
        screenHeight = Bg_GetTextMetric(bg, BG_METRIC_HEIGHT) * 0x20;

        switch (Bg_GetType(bg))
        {
        case BG_TYPE_TEXT:
            entry = src + (srcY * srcWidth + srcX) * 2;
            for (y = destY; y < destY + rectHeight; y++)
            {
                for (x = destX; x < destX + rectWidth; x++)
                {
                    u16 index = Bg_GetTilemapIndex(x, y, screenSize, screenWidth, screenHeight);

                    Bg_CopyTilemapEntry(entry, gBgStates[bg].tilemap + index * 2, palette, tileOffset, paletteOffset);
                    entry += 2;
                }
                entry += (srcWidth - rectWidth) * 2;
            }
            break;
        case BG_TYPE_AFFINE:
            entry = src + (srcY * srcWidth + srcX);
            pitch = Bg_GetAffineMetric(bg, BG_METRIC_WIDTH);
            for (y = destY; y < destY + rectHeight; y++)
            {
                for (x = destX; x < destX + rectWidth; x++)
                {
                    *(u8 *)(gBgStates[bg].tilemap + (pitch * y + x)) = *(const u8 *)entry + tileOffset;
                    entry++;
                }
                entry += srcWidth - rectWidth;
            }
            break;
        }
    }
}

// 0x080025E0
void Bg_FillTilemapRectRaw(u8 bg, u16 tile, u8 x, u8 y, u8 width, u8 height)
{
    u16 curX, curY;
    u16 pitch;

    if (!Bg_IsInvalid32(bg) && !Bg_IsTilemapUnset(bg))
    {
        switch (Bg_GetType(bg))
        {
        case BG_TYPE_TEXT:
            for (curY = y; curY < y + height; curY++)
            {
                for (curX = x; curX < x + width; curX++)
                    ((u16 *)gBgStates[bg].tilemap)[curY * 0x20 + curX] = tile;
            }
            break;
        case BG_TYPE_AFFINE:
            pitch = Bg_GetAffineMetric(bg, BG_METRIC_WIDTH);
            for (curY = y; curY < y + height; curY++)
            {
                for (curX = x; curX < x + width; curX++)
                    ((u8 *)gBgStates[bg].tilemap)[curY * pitch + curX] = tile;
            }
            break;
        }
    }
}

// 0x080026E0
void Bg_FillTilemapRect(u8 bg, u16 tile, u8 x, u8 y, u8 width, u8 height, u8 palette)
{
    Bg_WriteTilemapSequence(bg, tile, x, y, width, height, palette, 0);
}

// 0x0800271C
void Bg_WriteTilemapSequence(u8 bg, u16 firstTile, u8 x, u8 y, u8 width, u8 height, u8 palette, s16 tileDelta)
{
    u16 screenWidth, screenHeight, screenSize;
    u16 pitch;
    u16 curX, curY;

    if (!Bg_IsInvalid32(bg) && !Bg_IsTilemapUnset(bg))
    {
        screenSize = Bg_GetAttribute(bg, BG_ATTR_SCREEN_SIZE);
        screenWidth = Bg_GetTextMetric(bg, BG_METRIC_WIDTH) * 0x20;
        screenHeight = Bg_GetTextMetric(bg, BG_METRIC_HEIGHT) * 0x20;

        switch (Bg_GetType(bg))
        {
        case BG_TYPE_TEXT:
            for (curY = y; curY < y + height; curY++)
            {
                for (curX = x; curX < x + width; curX++)
                {
                    Bg_CopyTilemapEntry(&firstTile, &((u16 *)gBgStates[bg].tilemap)[(u16)Bg_GetTilemapIndex(curX, curY, screenSize, screenWidth, screenHeight)], palette, 0, 0);
                    firstTile = (firstTile & 0xC00) + ((firstTile + tileDelta) & 0x3FF);
                }
            }
            break;
        case BG_TYPE_AFFINE:
            pitch = Bg_GetAffineMetric(bg, BG_METRIC_WIDTH);
            for (curY = y; curY < y + height; curY++)
            {
                for (curX = x; curX < x + width; curX++)
                {
                    ((u8 *)gBgStates[bg].tilemap)[curY * pitch + curX] = firstTile;
                    firstTile = (firstTile & 0xC00) + ((firstTile + tileDelta) & 0x3FF);
                }
            }
            break;
        }
    }
}

// 0x080028C8 - size in screenblocks, or width/height in units of 32 tiles
u16 Bg_GetTextMetric(u8 bg, u8 metric)
{
    u8 screenSize = Bg_GetAttribute(bg, BG_ATTR_SCREEN_SIZE);

    switch (metric)
    {
    case BG_METRIC_SIZE:
        switch (screenSize)
        {
        case 0:
            return 1;
        case 1:
        case 2:
            return 2;
        case 3:
            return 4;
        }
        break;
    case BG_METRIC_WIDTH:
        switch (screenSize)
        {
        case 0:
            return 1;
        case 1:
            return 2;
        case 2:
            return 1;
        case 3:
            return 2;
        }
        break;
    case BG_METRIC_HEIGHT:
        switch (screenSize)
        {
        case 0:
        case 1:
            return 1;
        case 2:
        case 3:
            return 2;
        }
        break;
    }
    return 0;
}

// 0x08002938 - size in units of 0x100 bytes, or width/height in tiles
u32 Bg_GetAffineMetric(u8 bg, u8 metric)
{
    u8 screenSize = Bg_GetAttribute(bg, BG_ATTR_SCREEN_SIZE);

    switch (metric)
    {
    case BG_METRIC_SIZE:
        switch (screenSize)
        {
        case 0:
            return 1;
        case 1:
            return 4;
        case 2:
            return 16;
        case 3:
            return 64;
        }
        break;
    case BG_METRIC_WIDTH:
    case BG_METRIC_HEIGHT:
        return 16 << screenSize;
    }
    return 0;
}

// 0x08002990
u32 Bg_GetTilemapIndex(s32 x, s32 y, s32 screenSize, u32 screenWidth, u32 screenHeight)
{
    x = x & (screenWidth - 1);
    y = y & (screenHeight - 1);

    switch (screenSize)
    {
    case 0:
    case 2:
        break;
    case 3:
        if (y >= 0x20)
            y += 0x20;
        // fallthrough
    case 1:
        if (x >= 0x20)
        {
            x -= 0x20;
            y += 0x20;
        }
        break;
    }
    return y * 0x20 + x;
}

// 0x080029C8
void Bg_CopyTilemapEntry(const u16 *src, u16 *dest, s32 palette, s32 tileOffset, s32 paletteOffset)
{
    u16 entry;

    switch (palette)
    {
    case 0 ... 15:
        entry = ((*src + tileOffset) & 0xFFF) + ((palette + paletteOffset) << 12);
        break;
    case 16: // keep the palette of the entry being replaced
        entry = *dest;
        entry &= 0xFC00;
        entry += paletteOffset << 12;
        entry |= (*src + tileOffset) & 0x3FF;
        break;
    default:
    case 17: // keep the palette of the source
        entry = *src + tileOffset + (paletteOffset << 12);
        break;
    }
    *dest = entry;
}

// 0x08002A24
u32 Bg_GetType(u8 bg)
{
    u8 mode = Bg_GetMode();

    switch (bg)
    {
    case 0:
    case 1:
        switch (mode)
        {
        case 0:
        case 1:
            return BG_TYPE_TEXT;
        }
        break;
    case 2:
        switch (mode)
        {
        case 0:
            return BG_TYPE_TEXT;
        case 1:
        case 2:
            return BG_TYPE_AFFINE;
        }
        break;
    case 3:
        switch (mode)
        {
        case 0:
            return BG_TYPE_TEXT;
        case 2:
            return BG_TYPE_AFFINE;
        }
        break;
    }
    return BG_TYPE_NONE;
}

// 0x08002A78
bool32 Bg_IsInvalid32(u8 bg)
{
    if (bg >= 4)
        return TRUE;
    else
        return FALSE;
}

// 0x08002A8C
bool32 Bg_IsTilemapUnset(u8 bg)
{
    if (gBgStates[bg].tilemap > (void *)IWRAM_END)
        return TRUE;
    else if (gBgStates[bg].tilemap == NULL)
        return TRUE;
    else
        return FALSE;
}
