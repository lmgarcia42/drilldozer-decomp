#include "engine_7642c.h"



// External subroutines (mapped via .thumb_set in config/ext_funcs.s)

// 0x08076F34
void Sub_08076F34(struct Enemy *enemy)
{
    struct EnemyChaser *chaser = ENEMY_WORK(enemy, EnemyChaser);

    chaser->savedMatrixNum = chaser->sprite->oam.bits.matrixNum;
    Sub_0801BF48(&chaser->savedAnim, chaser->sprite);
    Sub_0801BF68(&chaser->savedAffine, chaser->sprite->oam.bits.matrixNum);
    Sub_0801B064(chaser->sprite);
}

// 0x08076F70
void Sub_08076F70(struct Enemy *enemy)
{
    struct EnemyChaser *chaser = ENEMY_WORK(enemy, EnemyChaser);

    chaser->sprite = Sub_0801AF20(enemy, 2);
    chaser->sprite->oam.bits.affineMode = 3;
    chaser->sprite->oam.bits.matrixNum = chaser->savedMatrixNum;
    chaser->sprite->centerX = -32;
    chaser->sprite->centerY = -32;
    SpriteAffine_Start(chaser->sprite->oam.bits.matrixNum, 0, 0);
    Sub_0801BF58(&chaser->savedAnim, chaser->sprite);
    Sub_0801BF68(&chaser->savedAffine, chaser->sprite->oam.bits.matrixNum);    // BUG: saves it again
    SpriteAnim_ApplyFrame(chaser->sprite, gUnk_08363DB4[ENEMY_ANIM(enemy)]);
    Sub_0801AEF0(enemy, chaser->sprite);
}
