#include "engine_88390.h"

struct BossOam
{
    u16 y:8;
    u16 affineMode:2;
    u16 objMode:2;
    u16 mosaic:1;
    u16 bpp:1;
    u16 shape:2;
    u16 x:9;
    u16 matrixNum:5;
    u16 size:2;
    u16 tileNum:10;
    u16 priority:2;
    u16 paletteNum:4;
};

#define BOSS_OAM(sprite) ((struct BossOam *)&(sprite)->oam)

static inline void SetMatrixNum(struct Sprite *sprite, const u8 *matrixNum)
{
    u8 n = *matrixNum;

    BOSS_OAM(sprite)->matrixNum = n;
}

extern s32 GameVar_Get(struct GameState *gs, s32 index);
extern struct Sprite *Sub_080ABA30(struct Enemy *enemy, s32 shapeSize, s32 tileNum);
extern struct SpriteObj *Sub_0801AF9C(struct Enemy *enemy, u8 shapeSize);
extern u32 Sub_08012810(u32 paletteId);
extern u8 SpriteMatrix_AllocFrom(u8 start, u8 count);

// 0x08088DB0
void Sub_08088DB0(struct Enemy *enemy, struct BossWork *work)
{
    work->sprites = AllocZeroed(sizeof(struct BossSprites));
    work->sprites->sprites[0] = Sub_080ABA30(enemy, 2, 0x2D0);
    work->sprites->sprites[4] = Sub_080ABA30(enemy, 2, 0x2C0);
    work->sprites->sprites[1] = Sub_080ABA30(enemy, 2, 0x2E0);
    work->sprites->sprites[5] = Sub_080ABA30(enemy, 2, 0x2E0);
    work->sprites->sprites[8] = Sub_080ABA30(enemy, 2, 0x2E0);
    work->sprites->sprites[9] = Sub_080ABA30(enemy, 2, 0x2E0);
    work->sprites->sprites[2] = Sub_080ABA30(enemy, 2, 0x2F0);
    work->sprites->sprites[6] = Sub_080ABA30(enemy, 2, 0x2F0);
    work->sprites->sprites[3] = Sub_080ABA30(enemy, 2, 0x2F0);
    work->sprites->sprites[7] = Sub_080ABA30(enemy, 2, 0x2F0);
    work->sprites->sprites[0]->priority = -1;
    work->sprites->sprites[4]->priority = -1;
    work->sprites->sprites[1]->priority = -1;
    work->sprites->sprites[5]->priority = -1;
    work->sprites->sprites[8]->priority = -1;
    work->sprites->sprites[9]->priority = -1;
    work->sprites->sprites[2]->priority = -1;
    work->sprites->sprites[6]->priority = -1;
    work->sprites->sprites[3]->priority = -1;
    work->sprites->sprites[7]->priority = -1;
    BOSS_OAM(work->sprites->sprites[0])->priority = 3;
    BOSS_OAM(work->sprites->sprites[4])->priority = 3;
    BOSS_OAM(work->sprites->sprites[1])->priority = 3;
    BOSS_OAM(work->sprites->sprites[5])->priority = 3;
    BOSS_OAM(work->sprites->sprites[8])->priority = 3;
    BOSS_OAM(work->sprites->sprites[9])->priority = 3;
    BOSS_OAM(work->sprites->sprites[2])->priority = 3;
    BOSS_OAM(work->sprites->sprites[6])->priority = 3;
    BOSS_OAM(work->sprites->sprites[3])->priority = 3;
    BOSS_OAM(work->sprites->sprites[7])->priority = 3;
    BOSS_OAM(work->sprites->sprites[0])->affineMode = 1;
    BOSS_OAM(work->sprites->sprites[4])->affineMode = 1;
    BOSS_OAM(work->sprites->sprites[2])->affineMode = 1;
    BOSS_OAM(work->sprites->sprites[6])->affineMode = 1;
    BOSS_OAM(work->sprites->sprites[3])->affineMode = 1;
    BOSS_OAM(work->sprites->sprites[7])->affineMode = 1;
    BOSS_OAM(work->sprites->sprites[2])->paletteNum = Sub_08012810(0x77);
    BOSS_OAM(work->sprites->sprites[3])->paletteNum = Sub_08012810(0x77);
    BOSS_OAM(work->sprites->sprites[0])->paletteNum = Sub_08012810(0x77);
    BOSS_OAM(work->sprites->sprites[4])->paletteNum = Sub_08012810(0x77);
    BOSS_OAM(work->sprites->sprites[8])->paletteNum = Sub_08012810(0x77);
    BOSS_OAM(work->sprites->sprites[9])->paletteNum = Sub_08012810(0x77);
    BOSS_OAM(work->sprites->sprites[1])->paletteNum = Sub_08012810(0x77);
    BOSS_OAM(work->sprites->sprites[5])->paletteNum = Sub_08012810(0x77);
    BOSS_OAM(work->sprites->sprites[6])->paletteNum = Sub_08012810(0x77);
    BOSS_OAM(work->sprites->sprites[7])->paletteNum = Sub_08012810(0x77);
    work->matrices[0] = SpriteMatrix_AllocFrom(6, 0x1A);
    SetMatrixNum(work->sprites->sprites[2], &work->matrices[0]);
    SetMatrixNum(work->sprites->sprites[0], &work->matrices[0]);
    work->matrices[1] = SpriteMatrix_AllocFrom(6, 0x1A);
    SetMatrixNum(work->sprites->sprites[3], &work->matrices[1]);
    work->matrices[2] = SpriteMatrix_AllocFrom(6, 0x1A);
    SetMatrixNum(work->sprites->sprites[6], &work->matrices[2]);
    SetMatrixNum(work->sprites->sprites[4], &work->matrices[2]);
    work->matrices[3] = SpriteMatrix_AllocFrom(6, 0x1A);
    SetMatrixNum(work->sprites->sprites[7], &work->matrices[3]);
    work->sprites->sprites[0]->unk01 = 1;
    work->sprites->sprites[4]->unk01 = 1;
    work->sprites->sprites[1]->unk01 = 1;
    work->sprites->sprites[5]->unk01 = 1;
    work->sprites->sprites[8]->unk01 = 1;
    work->sprites->sprites[9]->unk01 = 1;
    work->sprites->sprites[2]->unk01 = 1;
    work->sprites->sprites[6]->unk01 = 1;
    work->sprites->sprites[3]->unk01 = 1;
    work->sprites->sprites[7]->unk01 = 1;
}

// 0x08089178
void Sub_08089178(struct Enemy *enemy, struct BossWork *work)
{
    work->sprites = AllocZeroed(sizeof(struct BossSprites));
    work->sprites->sprites[0] = Sub_080ABA30(enemy, 3, 0x2C0);
    work->sprites->sprites[4] = (struct Sprite *)Sub_0801AF9C(enemy, 3);
    work->sprites->sprites[1] = Sub_080ABA30(enemy, 3, 0x300);
    work->sprites->sprites[5] = Sub_080ABA30(enemy, 3, 0x300);
    work->sprites->sprites[8] = Sub_080ABA30(enemy, 3, 0x300);
    work->sprites->sprites[9] = Sub_080ABA30(enemy, 3, 0x300);
    work->sprites->sprites[2] = Sub_080ABA30(enemy, 3, 0x340);
    work->sprites->sprites[6] = Sub_080ABA30(enemy, 3, 0x340);
    work->sprites->sprites[3] = Sub_080ABA30(enemy, 3, 0x340);
    work->sprites->sprites[7] = Sub_080ABA30(enemy, 3, 0x340);
    work->sprites->sprites[2]->priority = 0x97;
    work->sprites->sprites[3]->priority = 0x99;
    work->sprites->sprites[0]->priority = 0x96;
    work->sprites->sprites[4]->priority = 0x9B;
    work->sprites->sprites[8]->priority = 0x9A;
    work->sprites->sprites[9]->priority = 0x9A;
    work->sprites->sprites[1]->priority = 0x98;
    work->sprites->sprites[5]->priority = 0x9D;
    work->sprites->sprites[6]->priority = 0x9C;
    work->sprites->sprites[7]->priority = 0x9E;
    BOSS_OAM(work->sprites->sprites[4])->priority = 3;
    BOSS_OAM(work->sprites->sprites[5])->priority = 3;
    BOSS_OAM(work->sprites->sprites[6])->priority = 3;
    BOSS_OAM(work->sprites->sprites[7])->priority = 3;
    BOSS_OAM(work->sprites->sprites[0])->affineMode = 1;
    BOSS_OAM(work->sprites->sprites[4])->affineMode = 1;
    BOSS_OAM(work->sprites->sprites[2])->affineMode = 1;
    BOSS_OAM(work->sprites->sprites[6])->affineMode = 1;
    BOSS_OAM(work->sprites->sprites[3])->affineMode = 1;
    BOSS_OAM(work->sprites->sprites[7])->affineMode = 1;
    BOSS_OAM(work->sprites->sprites[2])->paletteNum = Sub_08012810(0x74);
    BOSS_OAM(work->sprites->sprites[3])->paletteNum = Sub_08012810(0x74);
    BOSS_OAM(work->sprites->sprites[0])->paletteNum = Sub_08012810(0x7B);
    BOSS_OAM(work->sprites->sprites[4])->paletteNum = Sub_08012810(0x2D);
    BOSS_OAM(work->sprites->sprites[8])->paletteNum = Sub_08012810(0x3B);
    BOSS_OAM(work->sprites->sprites[9])->paletteNum = Sub_08012810(0x3B);
    BOSS_OAM(work->sprites->sprites[1])->paletteNum = Sub_08012810(0x3B);
    BOSS_OAM(work->sprites->sprites[5])->paletteNum = Sub_08012810(0x3B);
    BOSS_OAM(work->sprites->sprites[6])->paletteNum = Sub_08012810(0x74);
    BOSS_OAM(work->sprites->sprites[7])->paletteNum = Sub_08012810(0x74);
    work->matrices[0] = SpriteMatrix_AllocFrom(6, 0x1A);
    SetMatrixNum(work->sprites->sprites[2], &work->matrices[0]);
    SetMatrixNum(work->sprites->sprites[0], &work->matrices[0]);
    work->matrices[1] = SpriteMatrix_AllocFrom(6, 0x1A);
    SetMatrixNum(work->sprites->sprites[3], &work->matrices[1]);
    work->matrices[2] = SpriteMatrix_AllocFrom(6, 0x1A);
    SetMatrixNum(work->sprites->sprites[6], &work->matrices[2]);
    SetMatrixNum(work->sprites->sprites[4], &work->matrices[2]);
    work->matrices[3] = SpriteMatrix_AllocFrom(6, 0x1A);
    SetMatrixNum(work->sprites->sprites[7], &work->matrices[3]);
    if (GameVar_Get(enemy->gs, 1) == 0x8000)
    {
        work->joints->angle[1][0] = 0;
        work->joints->angle[1][1] = 0;
        work->joints->angle[1][2] = 0x5A;
        work->sprites->sprites[4]->unk01 = 1;
        work->sprites->sprites[6]->unk01 = 1;
    }
}
