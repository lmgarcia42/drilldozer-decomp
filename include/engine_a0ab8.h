#ifndef GUARD_ENGINE_A0AB8_H
#define GUARD_ENGINE_A0AB8_H

#include "engine_42000.h"
#include "engine_7df58.h"

// An invisible enemy that keeps the sprite matrices all enemies of a type share.

#define MATRIX_POOL_SIZE        32
#define MATRIX_NONE             0xFF

struct MatrixPool
{
    /* 0x00 */ u32 ownerType;                   // enemy type that uses the matrices
    /* 0x04 */ u8 matrices[MATRIX_POOL_SIZE];   // MATRIX_NONE: not allocated
};

extern const struct EnemyClass gUnk_082321E0;

u8 Sub_080A0AB8(u16 ownerType, u8 index, s32 *isNew);       // Get or allocate a matrix
void Sub_080A0B78(struct Enemy *enemy, const struct EnemySpawn *spawn);
void Sub_080A0B7C(struct Enemy *enemy);
void Sub_080A0BA0(struct Enemy *enemy);
struct Enemy *Sub_080A0BC4(u16 ownerType);

#endif // GUARD_ENGINE_A0AB8_H
