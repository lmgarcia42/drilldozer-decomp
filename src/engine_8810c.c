#include "engine_8738c.h"
#include "engine_4804c.h"

extern s32 GameVar_Get(struct GameState *gs, s32 index);
extern void Sub_0808A790(struct BossFight *work);
extern void Sub_080ABAFC(struct Enemy *enemy, s32 x, s32 y, s32 width, s32 height, s32 angle);
extern void Sub_0808BBFC(struct Enemy *enemy);
extern void Sub_0808AD3C(struct Enemy *enemy);
extern void Sub_0808D0A0(struct Enemy *enemy, struct BossFight *work, s32 arg2);
extern void Sub_08012C08(struct MapRect *out, const struct MapOffset *center, s32 width, s32 height);
extern const void *const gUnk_083B2248[];

// 0x0808810C
void Sub_0808810C(struct Enemy *enemy)
{
    struct BossFight *work = BOSS_FIGHT(enemy);
    struct MapOffset center;
    s32 i;

    if (Sub_080894DC(enemy, work) != 0)
        return;
    Sub_0808A790(work);
    if (GameVar_Get(enemy->gs, 1) == 0x8000)
    {
        work->targetX[1] = 0;
        work->targetY[1] = 0xC8;
    }
    if (!(BOSS_FIGHT(enemy)->flags & 8))
    {
        for (i = 0; i < BOSS_SIDE_COUNT; i++)
        {
            Sub_08048CE4(3,
                         work->joints->x[i],
                         work->joints->y[i],
                         work->joints->angle[i],
                         BOSS_FIGHT(enemy)->jointStep[i],
                         work->joints->unk24[i],
                         work->joints->unk30[i],
                         BOSS_FIGHT(enemy)->armLength,
                         BOSS_FIGHT(enemy)->targetX[i],
                         BOSS_FIGHT(enemy)->targetY[i],
                         &work->moves[i]);
        }
        Sub_08088A7C(enemy, (struct BossWork *)work);
    }
    for (i = 0; i < BOSS_SIDE_COUNT; i++)
    {
        s16 sum = work->joints->angle[i][1] + work->joints->angle[i][2];
        s16 angle2;

        if (sum < 0)
            sum = -sum;
        SpriteAffine_SetAndApply(BOSS_FIGHT(enemy)->matrices[i][0], 0x100, 0x100, -((sum * 256 / 360) << 8));
        angle2 = work->joints->angle[i][2];
        SpriteAffine_SetAndApply(BOSS_FIGHT(enemy)->matrices[i][1], 0x100, 0x100, -((angle2 * 256 / 360) << 8));
    }
    Sub_080ABAFC(enemy, work->x, work->y, 0x80, 0x80, work->tilt);
    if (GameVar_Get(enemy->gs, 0) == 0x8000)
    {
        work->shownFace = 2;
        work->face = 2;
        Sub_0808BBFC(enemy);
    }
    Sub_0808AD3C(enemy);
    Sub_0808D0A0(enemy, work, 0);
    center.x = work->joints->x[1][0] + work->x + 0x38;
    center.y = work->joints->y[1][0] + work->y;
    Sub_08012C08(&work->child->hitRect, &center, 0x40, 0xC);
    Sub_08012C08(&work->child->drillRect, &center, 0x40, 0xC);
    center.x = work->joints->x[0][0] + work->x + 0x38;
    center.y = work->joints->y[0][0] + work->y;
    Sub_08012C08(&enemy->hitRect, &center, 0x40, 0xC);
    Sub_08012C08(&enemy->drillRect, &center, 0x40, 0xC);
    SpriteAnim_Update((struct SpriteObj *)work->sprites->sprites[4], gUnk_083B2248[BOSS_FIGHT(enemy)->anim]);
}
