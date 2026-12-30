#include "global.h"
#include "oam.h"

extern s16 Dma_RequestCopy(const void *src, void *dest, u16 size, u8 mode); // 0x08001370
extern void ObjAffineSet(const struct ObjAffineSrcData *src, void *dest, s32 count, s32 offset); // 0x080F8714

static const union OamData sDefaultOam = {
    { 0x00000200, 0x00000000 }
};

static const union OamMatrix sDefaultOamMatrix = {
    { 0x00000100, 0x01000000 }
};

// 0x08002AB8
void Oam_Reset(void)
{
    s32 i;

    gOamCount = 0;
    for (i = 0; i < OAM_COUNT; i++)
        gOamBuffer[i] = sDefaultOam;
    for (i = 0; i < OAM_MATRIX_COUNT; i++)
        gOamAffineBuffer[i] = sDefaultOamMatrix;
}

// 0x08002B08
void Oam_ResetAndTransfer(void)
{
    Oam_Reset();
    Dma_RequestCopy(gOamBuffer, (void *)OAM, sizeof(gOamBuffer), 1);
}

// 0x08002B28
void Oam_Commit(void)
{
    s32 i = gOamCount;
    s32 j = OAM_COUNT;
    union OamData *oam;
    union OamMatrix *matrix;
    s32 count;
    s32 zero;

    while (i < j)
    {
        gOamBuffer[i++] = sDefaultOam;
        gOamBuffer[--j] = sDefaultOam;
    }

    matrix = gOamAffineBuffer;
    oam = gOamBuffer;
    for (count = 0; count < OAM_MATRIX_COUNT; count++)
    {
        oam->raw.affineParam = matrix->params.pa;
        oam++;
        oam->raw.affineParam = matrix->params.pb;
        oam++;
        oam->raw.affineParam = matrix->params.pc;
        oam++;
        oam->raw.affineParam = matrix->params.pd;
        oam++;
        matrix++;
    }

    zero = 0;
    Dma_RequestCopy(gOamBuffer, (void *)OAM, sizeof(gOamBuffer), 1);
    gOamCount = zero;
}

// 0x08002BAC
bool32 Oam_AddSprite(const union OamData *oam)
{
    if (gOamCount < OAM_COUNT)
    {
        gOamBuffer[gOamCount] = *oam;
        gOamCount++;
        return TRUE;
    }
    return FALSE;
}

// 0x08002BE4
bool32 Oam_SetAffineMatrix(u8 index, const union OamMatrix *matrix)
{
    if (index < OAM_MATRIX_COUNT)
    {
        gOamAffineBuffer[index] = *matrix;
        return TRUE;
    }
    return FALSE;
}

// 0x08002C0C
bool32 Oam_SetAffineMatrixRaw(u8 index, u16 pb, u16 pa, u16 pd, u16 pc)
{
    if (index < OAM_MATRIX_COUNT)
    {
        union OamMatrix *matrix = &gOamAffineBuffer[index];

        matrix->words[0] = (pb << 16) | pa;
        matrix->words[1] = (pd << 16) | pc;
        return TRUE;
    }
    return FALSE;
}

// 0x08002C4C
bool32 Oam_CalcAffineMatrix(const struct ObjAffineSrcData *src, u8 index, s32 count, s32 offset)
{
    if (index >= OAM_MATRIX_COUNT)
        return FALSE;
    ObjAffineSet(src, &gOamAffineBuffer[index], count, offset);
    return TRUE;
}

// 0x08002C74
u8 Oam_GetCount(void)
{
    return gOamCount;
}
