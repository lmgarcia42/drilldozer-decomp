#include "engine_8738c.h"
#include "engine_4804c.h"

#define MUSIC_BOSS_INTRO        0x163
#define MUSIC_BOSS_TRANSFORM    0x181
#define MUSIC_BOSS_FIGHT        0x17D
#define GAME_FLAG_BOSS_DEFEATED 0x64

extern s32 Sub_0800B6CC(struct GameState *gs, s32 id, s32 op);
extern void Sub_0800E014(struct GameState *gs, struct MapRect *out);
extern bool32 Sub_0800E18C(struct GameState *gs, s16 *x, s16 *y);
extern void Sub_0800FCF0(struct GameState *gs, struct MapRect *out);
extern void Sub_0800FCFC(struct GameState *gs, struct MapRect *out);
extern void Sub_0800FD14(struct GameState *gs, const struct MapRect *rect);
extern void Sub_0800FD20(struct GameState *gs, const struct MapRect *rect);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);      // Player position
extern void Sub_0801199C(struct GameState *gs, u32 direction);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern bool32 Sub_08012884(u32 paletteId);
extern u8 Sub_08019B88(void);                                               // Is a fade running
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern bool32 Sub_0802F478(struct GameState *gs);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_08048B70(struct GameState *gs, struct MapOffset *target, s32 relative, s32 speed);
extern void Sub_0806763C(struct GameState *gs, s32 mode, s32 arg2);
extern void Sub_08068554(struct Task *task, u32 cmd);
extern struct SpriteObj *Sub_080685BC(struct Task *task);
extern void Sub_0806B820(struct GameState *gs, s32 id);
extern bool32 Sub_0806B864(void);
extern void Sub_080762F8(struct GameState *gs, u32 music);                  // Play music
extern bool32 Sub_080880B0(struct Enemy *enemy);
extern void Sub_0808A790(struct BossFight *work);
extern void Sub_0808AD3C(struct Enemy *enemy);
extern void Sub_0808ADE8(struct GameState *gs, u8 parts);
extern void *Sub_0808CE44(struct GameState *gs, s32 arg1);
extern void Sub_0808CFFC(struct Enemy *enemy);
extern void Sub_080ABAFC(struct Enemy *enemy, s32 x, s32 y, s32 width, s32 height, s32 angle);
extern void Sub_080ABB88(struct GameState *gs, s32 arg1);
extern void Sub_080ABBA4(struct GameState *gs, s32 arg1);
extern struct Enemy *Sub_080C1BD0(struct GameState *gs, u32 typeId, u32 param, s16 x, s16 y);
extern void Sub_080C1C14(struct Enemy *capsule);
extern void Sub_080C1EE0(struct Enemy *capsule, s32 arg1);
extern void Sub_080C1EE8(struct Enemy *capsule, s32 arg1);
extern void Sub_080EDB80(struct GameState *gs, s32 arg1, s32 arg2);
extern void Sub_080EDBA8(void);

extern u16 gUnk_02035034[];
extern u16 gUnk_02035844[];
extern const struct EnemyClass gUnk_082336BC;
extern const struct EnemyClass gUnk_082336F8;
extern const struct EnemyClass gUnk_08233734;
extern const u8 gUnk_083A9988[];
extern const u8 gUnk_083ACF88[];
extern const void *const gUnk_083B2248[];

// work areas of the two effects started here
struct BossBeamWork
{
    /* 0x00 */ u8 unk00[8];
    /* 0x08 */ struct BossFight *boss;
};

struct BossSmokeWork
{
    /* 0x00 */ u8 unk00[0x18];
    /* 0x18 */ struct BossFight *boss;
};

// 0x0808738C
void Sub_0808738C(struct Enemy *enemy)
{
    struct BossFight *work = BOSS_FIGHT(enemy);
    s16 stepX;
    s16 stepY;
    struct MapRect view;
    struct MapOffset player;
    struct MapRect area;
    struct SpriteObj *sprite;
    struct Task *task;
    s32 i;

    Sub_0800E014(enemy->gs, &view);
    Sub_080117BC(enemy->gs, &player);
    if (BOSS_FIGHT(enemy)->step >= 7 && BOSS_FIGHT(enemy)->step <= 9)
    {
        // i also holds the random number: the original shares its register
        i = Random();
        BOSS_FIGHT(enemy)->shakeX = i & 3;
        if (i & 0x8000000)
            BOSS_FIGHT(enemy)->shakeX *= -1;
        i = Random();
        BOSS_FIGHT(enemy)->shakeY = i & 3;
        if (i & 0x8000000)
            BOSS_FIGHT(enemy)->shakeY *= -1;
    }
    if (work->step != 0 && Sub_080880B0(enemy) == TRUE)
        return;

    switch (work->step)
    {
    case 0:
        if (player.x < 0xF8)
            break;
        if (Sub_0802F478(enemy->gs) != TRUE)
            break;
        Sub_080762F8(enemy->gs, MUSIC_BOSS_INTRO);
        Sub_0806763C(enemy->gs, 1, 0);
        Sub_0802FF64(enemy->gs, 0);
        Sub_08017C24(enemy->gs, 3);
        Sub_080ABB88(enemy->gs, 1);
        Sub_0802140C(enemy->gs, 1);
        Sub_0801199C(enemy->gs, 3);
        work->step++;
        sprite = Sub_080685BC(work->sprites->task);
        sprite->oam.bits.affineMode = 1;
        sprite->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 0x1A);
        if (Sub_0800B6CC(enemy->gs, 0x11, 2) || GameState_HasClearKey(enemy->gs) == TRUE)
            Sub_080EDB80(enemy->gs, 0xC, 0);
        break;
    case 1:
        stepX = 0;
        stepY = 1;
        if (Sub_0800E18C(enemy->gs, &stepX, &stepY) == TRUE)
        {
            BOSS_CAMERA(work->sprites)->x = player.x;
            BOSS_CAMERA(work->sprites)->y = player.y;
            Sub_08048B70(enemy->gs, BOSS_CAMERA(work->sprites), 0, 0x10);
            work->step++;
        }
        break;
    case 2:
        BOSS_CAMERA(work->sprites)->x += 2;
        if (BOSS_CAMERA(work->sprites)->x >= enemy->pos.x)
        {
            BOSS_CAMERA(work->sprites)->x = enemy->pos.x;
            work->step++;
            work->timer = 4;
            CpuSet(gUnk_02035034, gUnk_02035844, CPU_SET_32BIT | 8);
            Sub_08019084(0x80000000, 2, 0xF, 0, 0);
        }
        break;
    case 3:
        if (!Sub_08019B88() && --work->timer == 0)
        {
            Sub_08029E54(0xF7);
            Sub_0806B820(enemy->gs, 6);
            work->step++;
        }
        break;
    case 4:
        if (!Sub_0806B864())
        {
            Sub_08029E54(0xF7);
            Sub_08068554(work->sprites->task, 2);
            work->sprites->unk30 = Sub_080C1BD0(enemy->gs, 0xE2, 4, enemy->pos.x + 1, enemy->pos.y);
            work->timer = 0x38;
            work->step++;
        }
        break;
    case 5:
        if (--work->timer == 0)
        {
            Sub_08019084(-1, 2, 0, 0xC, 0x3E0);
            work->step++;
        }
        break;
    case 6:
        work->timer ^= 1;
        Sub_080C1EE0(work->sprites->unk30, work->timer);
        Sub_080C1EE8(work->sprites->unk30, work->timer);
        if (!Sub_08019B88())
        {
            Sub_080762F8(enemy->gs, MUSIC_BOSS_TRANSFORM);
            Bg_LoadTilemap(2, gUnk_083A9988, 0x400, 0);
            Sub_08029E54(0x105);
            Sub_080C1C14(work->sprites->unk30);
            Sub_08019084(-1, 0, 0xC, 0, 0x3E0);
            work->timer = 0x18;
            work->step++;
        }
        break;
    case 7:
        if (!Sub_08019B88())
        {
            work->sprites->offsetX[0]++;
            work->sprites->offsetX[1]--;
            if (--work->timer == 0)
            {
                work->swing[0] = 0x80;
                work->swing[1] = 0x80;
                work->jointStep[0] = 8;
                work->jointStep[1] = 8;
                Gfx_SetDispRegBits(0, 0x4000);
                Gfx_SetDispReg(0x42, 0xF0);
                Gfx_SetDispReg(0x46, 0x809F);
                Gfx_SetDispReg(0x48, 0xF00);
                Gfx_SetDispReg(0x4A, 0x1F);
                work->step++;
            }
        }
        break;
    case 8:
        work->targetX[0] = work->joints->x[0][2] + Sin(work->swing[0], 0x80);
        work->targetY[0] = work->joints->y[0][2] - Cos(work->swing[0], 0x80);
        work->targetX[1] = work->joints->x[1][2] + Sin(work->swing[1], 0x80);
        work->targetY[1] = work->joints->y[1][2] - Cos(work->swing[1], 0x80);
        work->swing[0] -= 8;
        work->swing[1] += 8;
        if (work->swing[0] == 0x38)
        {
            struct BossBeamWork *beam;

            Sub_0802A0B0(0x105);
            Sub_08029E54(0x47);
            beam = ENEMY_WORK(Sub_0801B358(&gUnk_08233734, enemy->gs, 0x129, 0,
                                           enemy->pos.x, enemy->pos.y, 0x79), BossBeamWork);
            beam->boss = work;
            work->timer = 0x18;
            work->step++;
        }
        break;
    case 9:
        if (work->timer == 0)
        {
            enemy->pos.y -= 4;
            if (view.top - 0x78 > enemy->pos.y)
            {
                task = work->sprites->task;
                Gfx_ClearDispRegBits(0, 0x4000);
                Sub_08088650(enemy);
                Sub_08012884(0x79);
                Sub_08089178(enemy, (struct BossWork *)work);
                for (i = 0; i < BOSS_SIDE_COUNT; i++)
                {
                    work->joints->angle[i][0] = 0x5A;
                    work->joints->angle[i][1] = 0x5A;
                    work->joints->angle[i][2] = 0x5A;
                    work->joints->unk24[i][0] = 360;
                    work->joints->unk30[i][0] = 360;
                    work->joints->unk24[i][1] = 120;
                    work->joints->unk30[i][1] = 0;
                    work->joints->unk24[i][2] = 360;
                    work->joints->unk30[i][2] = 360;
                }
                work->swing[0] = 0;
                work->swing[1] = 0x80;
                GameFlag_Set(enemy->gs, GAME_FLAG_BOSS_DEFEATED);
                Sub_0808ADE8(enemy->gs, 3);
                BOSS_CAMERA(work->sprites)->x = enemy->pos.x;
                BOSS_CAMERA(work->sprites)->y = player.y;
                work->sprites->task = task;
                SpriteAnim_Update((struct SpriteObj *)work->sprites->sprites[4], gUnk_083B2248[work->anim]);
                Sub_0808CFFC(enemy);
                work->flags |= 1;
                work->timer = 0x18;
                work->step++;
            }
        }
        else
        {
            work->timer--;
        }
        break;
    case 10:
        if (work->timer == 0)
        {
            BOSS_CAMERA(work->sprites)->x += 2;
            if (BOSS_CAMERA(work->sprites)->x > 0x167)
            {
                BOSS_CAMERA(work->sprites)->x = 0x168;
                enemy->pos.x = 0x1C8;
                Sub_08029E54(0x140);
                work->timer = 0x18;
                work->step++;
            }
        }
        else if (--work->timer == 0)
        {
            Sub_08068554(work->sprites->task, 1);
        }
        break;
    case 11:
        if (work->timer == 0)
        {
            enemy->pos.y += 4;
            if (view.top + 0x30 < enemy->pos.y)
            {
                enemy->spawnPos.x = enemy->pos.x;
                enemy->spawnPos.y = enemy->pos.y;
                work->step++;
                work->scale = 0x100;
                work->timer = 0x18;
            }
        }
        else
        {
            work->timer--;
        }
        break;
    case 12:
        if (work->timer == 0)
        {
            sprite = Sub_080685BC(work->sprites->task);
            sprite->x++;
            sprite->y = 0x110 - ((sprite->x - 0x160) * 0x160 >> 8);
            SpriteAffine_SetAndApply(sprite->oam.bits.matrixNum, work->scale, work->scale, 0);
            work->scale += 8;
            if (sprite->x > 0x1A8)
            {
                SpriteMatrix_Free(sprite->oam.bits.matrixNum);
                Sub_08068554(work->sprites->task, 0);
                work->timer = 0x18;
                work->step++;
            }
        }
        else if (--work->timer == 0)
        {
            struct BossSmokeWork *smoke;

            Sub_08029E54(0x7B);
            smoke = ENEMY_WORK(Sub_0801B358(&gUnk_082336BC, enemy->gs, 0x127, 0,
                                            enemy->pos.x, enemy->pos.y, 0x2D), BossSmokeWork);
            smoke->boss = work;
            Dma_RequestCopy(gUnk_083ACF88, (void *)0x06014E00, 0xA00, 1);
        }
        break;
    case 13:
        if (--work->timer == 0)
        {
            Sub_0806763C(enemy->gs, 0, 0);
            Sub_0800FCFC(enemy->gs, &area);
            view.top = area.top;
            view.right = area.right;
            view.bottom = area.bottom;
            Sub_0800FD20(enemy->gs, &view);
            Sub_0800FCF0(enemy->gs, &area);
            view.top = area.top;
            view.right = area.right;
            view.bottom = area.bottom;
            Sub_0800FD14(enemy->gs, &view);
            Sub_08048BE4();
            Sub_08017C24(enemy->gs, 5);
            Sub_080ABBA4(enemy->gs, 1);
            Sub_08012B84(&work->wall->body, 0x170, 0, 0x178, 0x140);
            work->child = Sub_0801B358(&gUnk_082336F8, enemy->gs, 0x128, 0xF, 0, 0, 0);
            work->unk48 = Sub_0808CE44(enemy->gs, 0);
            work->state = 1;
            work->mode = 1;
            work->flags &= ~1;
            Sub_080762F8(enemy->gs, MUSIC_BOSS_FIGHT);
            if (Sub_0800B6CC(enemy->gs, 0x11, 2) || GameState_HasClearKey(enemy->gs) == TRUE)
                Sub_080EDBA8();
            Sub_0800B6CC(enemy->gs, 0x11, 0);
        }
        break;
    }

    work->x = enemy->pos.x + work->shakeX;
    work->y = enemy->pos.y + work->shakeY;
    if (work->step > 9)
    {
        Sub_080894DC(enemy, work);
        Sub_0808A790(work);
        Sub_080ABAFC(enemy, work->x, work->y, 0x80, 0x80, work->tilt);
        for (i = 0; i < BOSS_SIDE_COUNT; i++)
        {
            Sub_08048CE4(3, work->joints->x[i], work->joints->y[i], work->joints->angle[i],
                         work->jointStep[i], work->joints->unk24[i], work->joints->unk30[i],
                         0x50, work->targetX[i], work->targetY[i], &work->moves[i]);
        }
        Sub_08088A7C(enemy, (struct BossWork *)work);
        Sub_0808AD3C(enemy);
    }
    else
    {
        Sub_080ABAFC(enemy, work->x, work->y, 0x100, 0x100, work->tilt);
        for (i = 0; i < BOSS_SIDE_COUNT; i++)
        {
            Sub_08048CE4(3, work->joints->x[i], work->joints->y[i], work->joints->angle[i],
                         work->jointStep[i], work->joints->unk24[i], work->joints->unk30[i],
                         0x28, work->targetX[i], work->targetY[i], &work->moves[i]);
        }
        Sub_080889B4(enemy, (struct BossWork *)work);
    }
    for (i = 0; i < BOSS_SIDE_COUNT; i++)
    {
        s16 sum = work->joints->angle[i][1] + work->joints->angle[i][2];
        s16 angle;

        if (sum < 0)
            sum = -sum;
        SpriteAffine_SetAndApply(work->matrices[i][0], 0x100, 0x100, -((sum * 256 / 360) << 8));
        angle = work->joints->angle[i][2];
        SpriteAffine_SetAndApply(work->matrices[i][1], 0x100, 0x100, -((angle * 256 / 360) << 8));
    }
}
