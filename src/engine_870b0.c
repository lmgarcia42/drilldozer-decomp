#include "engine_88390.h"

#define MAP_BOSS_ROOM       0x98

extern s32 GameVar_Get(struct GameState *gs, s32 index);
extern struct Task *Sub_08068678(struct GameState *gs, s32 palette, s32 x, s32 y);
extern void Sub_08018F3C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void Sub_080673E0(s32 arg0);
extern void Sub_0808CFFC(struct Enemy *enemy);
extern void *Sub_0808CE44(struct GameState *gs, s32 arg1);

extern const struct EnemyClass gUnk_08233608;
extern const struct EnemyClass gUnk_08233644;
extern const struct EnemyClass gUnk_08233680;
extern const struct EnemyClass gUnk_082336F8;

static inline void SetBoss(struct BossPartWork *part, struct BossWork *boss)
{
    part->boss = boss;
}

// 0x080870B0
void Sub_080870B0(struct Enemy *enemy)
{
    struct BossWork *work = BOSS_WORK(enemy);
    s32 i, j;

    work->joints = AllocZeroed(sizeof(struct BossJoints));
    for (i = 0; i < BOSS_SIDE_COUNT; i++)
    {
        for (j = 0; j < BOSS_JOINT_COUNT; j++)
            work->joints->angle[i][j] = 0x5A;
        work->joints->unk24[i][0] = 360;
        work->joints->unk30[i][0] = 360;
        work->joints->unk24[i][1] = 120;
        work->joints->unk30[i][1] = 0;
        work->joints->unk24[i][2] = 360;
        work->joints->unk30[i][2] = 360;
    }
    work->unk30 = 0;
    work->unk32 = 0x80;
    work->unk42 = 2;
    work->unk43 = 0;
    work->unk4C = 0xF;
    work->unk52 = 0x50;
    work->unk5D = 0x10;
    if (GameState_GetMap(enemy->gs) == MAP_BOSS_ROOM)
    {
        Sub_0808CFFC(enemy);
        if (GameVar_Get(enemy->gs, 4) != 0)
        {
            work->sprites = AllocZeroed(sizeof(struct BossSprites));
            work->state = 2;
        }
        else
        {
            Sub_08089178(enemy, work);
            work->unk04 = Sub_0801B358(&gUnk_08233608, enemy->gs, 0x124, 0, 0, 0, 0);
            Sub_08012B84(&work->unk04->body, 0x80, 0, 0x88, 0x140);
            work->unk08 = Sub_0801B358(&gUnk_08233644, enemy->gs, 0x125, 0, 0, 0, 0);
            SetBoss((struct BossPartWork *)BOSS_WORK(work->unk08), work);
            work->child = Sub_0801B358(&gUnk_082336F8, enemy->gs, 0x128, 0xF, 0, 0, 0);
            if (GameVar_Get(enemy->gs, 5) != 0)
            {
                Sub_08029E54(0x140);
                if (GameVar_Get(enemy->gs, 2) == 0x8000)
                {
                    Sub_080673E0(1);
                    work->mode = 0x13;
                }
                else
                {
                    work->mode = 0x10;
                }
                work->unk48 = Sub_0808CE44(enemy->gs, 1);
            }
            else
            {
                work->unk48 = Sub_0808CE44(enemy->gs, 0);
                work->mode = 1;
            }
            work->state = 1;
        }
    }
    else
    {
        Sub_08088DB0(enemy, work);
        work->unk08 = Sub_0801B358(&gUnk_08233644, enemy->gs, 0x125, 0, 0, 0, 0);
        SetBoss((struct BossPartWork *)BOSS_WORK(work->unk08), work);
        work->sprites->task = Sub_08068678(enemy->gs, 0xF, 0x160, 0x110);
        Sub_08018F3C(0, 0x1F0, 0x20, 0, 1, 1);
        work->unk04 = Sub_0801B358(&gUnk_08233608, enemy->gs, 0x124, 0, 0, 0, 0);
        Sub_08012B84(&work->unk04->body, 0x100, 0, 0x108, 0x140);
        SetBoss((struct BossPartWork *)BOSS_WORK(Sub_0801B358(&gUnk_08233680, enemy->gs, 0x126, 0,
                                                       enemy->pos.x, enemy->pos.y, 0x72)), work);
        work->joints->angle[0][0] = 0x5A;
        work->joints->angle[0][1] = 0x5A;
        work->joints->angle[0][2] = 0x5A;
        work->joints->angle[1][0] = 0x5A;
        work->joints->angle[1][1] = 0x10E;
        work->joints->angle[1][2] = 0x5A;
        work->joints->unk24[0][0] = 360;
        work->joints->unk30[0][0] = 360;
        work->joints->unk24[0][1] = 0x1E;
        work->joints->unk30[0][1] = 0x1E;
        work->joints->unk24[0][2] = 360;
        work->joints->unk30[0][2] = 360;
        work->joints->unk24[1][0] = 360;
        work->joints->unk30[1][0] = 360;
        work->joints->unk24[1][1] = 0x14A;
        work->joints->unk30[1][1] = 0x14A;
        work->joints->unk24[1][2] = 360;
        work->joints->unk30[1][2] = 360;
    }
}
