#include "engine_a0ab8.h"

#define ENEMY_TYPE_MATRIX_POOL  0x12B

// 0x080A0AB8
u8 Sub_080A0AB8(u16 ownerType, u8 index, s32 *isNew)
{
    s32 pos = 0;
    struct Enemy *owner;
    struct Enemy *pool;
    struct MatrixPool *work;
    s32 i;
    u8 matrix;

    owner = Sub_0801BC0C(&pos, ownerType);
    if (owner == NULL)
        return MATRIX_NONE;

    pool = Sub_080A0BC4(ownerType);
    if (pool == NULL)
    {
        pool = Sub_0801B358(&gUnk_082321E0, owner->gs, ENEMY_TYPE_MATRIX_POOL, 0, 0, 0, 0);
        if (pool == NULL)
            return MATRIX_NONE;
        work = ENEMY_WORK(pool, MatrixPool);
        work->ownerType = ownerType;
        for (i = 0; i < MATRIX_POOL_SIZE; i++)
            work->matrices[i] |= MATRIX_NONE;
        matrix = Sub_0807E9AC();
        if (matrix == 32)
            return MATRIX_NONE;
        work->matrices[index] = matrix;
        *isNew = TRUE;
        return matrix;
    }

    work = ENEMY_WORK(pool, MatrixPool);
    if (work->matrices[index] != MATRIX_NONE)
    {
        *isNew = FALSE;
        return work->matrices[index];
    }
    *isNew = TRUE;
    matrix = Sub_0807E9AC();
    if (matrix == 32)
        return MATRIX_NONE;
    work->matrices[index] = matrix;
    return matrix;
}

// 0x080A0B78
void Sub_080A0B78(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
}

// 0x080A0B7C
void Sub_080A0B7C(struct Enemy *enemy)
{
    struct MatrixPool *work = ENEMY_WORK(enemy, MatrixPool);
    s32 i;

    for (i = 0; i < MATRIX_POOL_SIZE; i++)
    {
        if (work->matrices[i] != MATRIX_NONE)
            SpriteMatrix_Free(work->matrices[i]);
    }
}

// 0x080A0BA0
void Sub_080A0BA0(struct Enemy *enemy)
{
    struct MatrixPool *work = ENEMY_WORK(enemy, MatrixPool);
    s32 i;

    for (i = 0; i < MATRIX_POOL_SIZE; i++)
    {
        SpriteMatrix_Free(work->matrices[i]);
        work->matrices[i] |= MATRIX_NONE;
    }
}

// 0x080A0BC4
// Finds the pool of an enemy type
struct Enemy *Sub_080A0BC4(u16 ownerType)
{
    s32 pos;
    struct Enemy *pool;

    for (pos = 0; ; pos++)
    {
        pool = Sub_0801BC0C(&pos, ENEMY_TYPE_MATRIX_POOL);
        if (pool == NULL || ENEMY_WORK(pool, MatrixPool)->ownerType == ownerType)
            break;
    }
    return pool;
}
