#ifndef GUARD_OAM_H
#define GUARD_OAM_H

#include "global.h"

#define OAM_COUNT        128
#define OAM_MATRIX_COUNT 32

union OamData
{
    u32 words[2];
    struct {
        u16 attr0;
        u16 attr1;
        u16 attr2;
        u16 affineParam;
    } raw;
    struct {
        u16 attr0;
        u16 attr1;
        u16 tileNum:10;
        u16 priority:2;
        u16 paletteNum:4;
        u16 affineParam;
    } bits;
};

union OamMatrix
{
    u32 words[2];
    struct {
        u16 pa;
        u16 pb;
        u16 pc;
        u16 pd;
    } params;
};

struct ObjAffineSrcData
{
    s16 xScale;
    s16 yScale;
    u16 rotation;
};

extern union OamData gOamBuffer[OAM_COUNT];            // 0x02020DA4
extern union OamMatrix gOamAffineBuffer[OAM_MATRIX_COUNT]; // 0x020211A4
extern u8 gOamCount;                                   // 0x020212A4

void Oam_Reset(void);
void Oam_ResetAndTransfer(void);
void Oam_Commit(void);
bool32 Oam_AddSprite(const union OamData *oam);
bool32 Oam_SetAffineMatrix(u8 index, const union OamMatrix *matrix);
bool32 Oam_SetAffineMatrixRaw(u8 index, u16 pb, u16 pa, u16 pd, u16 pc);
bool32 Oam_CalcAffineMatrix(const struct ObjAffineSrcData *src, u8 index, s32 count, s32 offset);
u8 Oam_GetCount(void);

#endif // GUARD_OAM_H
