#include "engine_8738c.h"

#define STORY_DONE              0x8000
#define MAP_BOSS_ROOM           0x98

// Task that plays one of the scenes around the fight (Sub_0808B034)
struct BossSceneTask
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ s32 scene;
    /* 0x8 */ s32 step;
    /* 0xC */ u16 timer;
};

// Task that flashes the screen (Sub_0808CF3C)
struct BossFlashTask
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ u8 unk04;
    /* 0x5 */ u8 unk05;
    /* 0x6 */ u8 unk06;
    /* 0x7 */ u8 done;
};

extern s32 GameVar_Get(struct GameState *gs, s32 index);
extern void GameVar_Set(struct GameState *gs, s32 index, s32 value);
extern void Game_OpenMenu(struct GameState *gs, s32 menuId);
extern void Game_SetMenuCallback(struct GameState *gs, u32 index, void *callback);
extern void Sub_0800E2A8(struct GameState *gs, const struct MapOffset *pos);
extern void Sub_0800FCFC(struct GameState *gs, struct MapRect *out);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);  // Shake the screen
extern struct Player *Sub_08011720(struct GameState *gs);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);      // Player position
extern void Sub_08011858(struct GameState *gs, const struct MapOffset *pos);
extern void Sub_0801199C(struct GameState *gs, u32 direction);
extern void Sub_08011A20(struct GameState *gs, u32 cameraMode);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08019250(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern u8 Sub_08019B88(void);                                               // Is a fade running
extern void Sub_0801B1C4(struct Enemy *enemy);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_08029DF4(u8 speed);                                         // Fade the music out
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_08030190(struct GameState *gs, s16 x, s16 y);
extern void Sub_0804CEDC(struct GameState *gs, const struct MapOffset *pos, s32 kind, s32 delay);
extern bool32 Sub_080561D0(struct GameState *gs);
extern void Sub_0807DBD0(void *arg0);
extern void Sub_080804A8(s32 dir, const struct MapOffset *pos);
extern void Sub_0808AC64(struct Enemy *enemy, s16 x, s16 y);
extern void Sub_0808ACB0(struct Enemy *enemy, s16 x, s16 y, u8 clockwise, u8 index);
extern void Sub_0808AD10(struct Enemy *enemy);
extern void Sub_0808B034(struct Task *task, void *arg);
extern void Sub_0808C718(struct Enemy *enemy, u32 state);
extern void Sub_0808CD54(struct GameState *gs);
extern void Sub_0808CF3C(struct Task *task, void *data);
extern bool32 Sub_0808D128(struct GameState *gs, s16 x, s16 y);
extern void Sub_080ABBA4(struct GameState *gs, s32 arg1);

// These tables are arrays of byte tuples: agbcc would pad structs of 2 or 3 bytes to 4
extern const u8 gUnk_083AD9DC[][2];     // Attack pattern: mode (0xFF ends the list), delay
extern const s8 gUnk_083AD9E4[][3];     // Missile muzzles: x, y, clockwise
extern const s8 gUnk_083AD9F0[][2];     // Smoke offsets: x, y
extern const u8 gUnk_083ADA00[][2];     // Punch kinds: pose, mode

#define PLAYER_FALL_SPEED(player) (*(s32 *)((u8 *)(player) + 0x160))

// 0x080894DC
u8 Sub_080894DC(struct Enemy *enemy, struct BossFight *work)
{
    struct MapOffset pos;
    struct MapRect rect;
    struct MapOffset effectPos;
    struct Player *player;
    struct BossSceneTask *scene;
    struct BossFlashTask *flash;
    u32 rnd;

    Sub_080117BC(enemy->gs, &pos);
    player = Sub_08011720(enemy->gs);
    switch (work->mode)
    {
    case 1:
        work->unk5A = 0;
        work->timer++;
        // fall through
    case 0:
        if (gUnk_083AD9DC[work->patternIndex][1] > work->timer)
            break;
        do
        {
            work->mode = gUnk_083AD9DC[work->patternIndex][0];
            work->patternIndex++;
            if (gUnk_083AD9DC[work->patternIndex][0] == 0xFF)
                work->patternIndex = 0;
            if (work->mode == 0xA
                || (work->mode == 2 && GameVar_Get(enemy->gs, 1) != STORY_DONE)
                || (work->mode == 6 && GameVar_Get(enemy->gs, 0) != STORY_DONE))
                work->timer = 0;
        } while (work->timer != 0);
        break;
    case 2:
        work->pose = 1;
        work->mode++;
        break;
    case 3:
        if (work->tilt < 0x1800)
        {
            work->tilt += 0x100;
        }
        else
        {
            work->mode++;
            work->modeStep = 0;
        }
        break;
    case 4:
        switch (work->modeStep)
        {
        case 0:
            if (work->floatAngle == 0 || work->floatAngle == 0x80)
            {
                work->flags |= 1;
                work->speedX = 8;
                work->modeStep++;
                work->timer = 0x13;
            }
            break;
        case 1:
            if (--work->timer == 0)
            {
                work->speedX = 0;
                work->timer = 3;
                work->modeStep++;
            }
            break;
        case 2:
            work->goal = pos.y - 0x10;
            work->modeStep++;
            // fall through
        case 3:
            work->speedY = (work->goal - enemy->pos.y) / 3;
            if (work->speedY == 0 && work->goal != enemy->pos.y)
            {
                if (work->goal > enemy->pos.y)
                    work->speedY = 1;
                else
                    work->speedY |= -1;
            }
            if (work->goal == enemy->pos.y)
            {
                if (work->timer != 0)
                {
                    Sub_0808AC64(enemy, enemy->pos.x - 0xC0, enemy->pos.y);
                    work->modeStep++;
                    work->goal = 0x28;
                }
                else
                {
                    SpriteAnim_Start((struct SpriteObj *)work->sprites->sprites[4], 0, 0);
                    work->anim = 0;
                    work->mode++;
                    work->speedX = -8;
                }
            }
            break;
        case 4:
            if (GameVar_Get(enemy->gs, 0) == STORY_DONE)
            {
                if (pos.y - 0x10 != enemy->pos.y)
                {
                    if (pos.y - 0x10 > enemy->pos.y)
                        work->speedY = 2;
                    else
                        work->speedY = -2;
                }
                else
                {
                    work->speedY = 0;
                }
            }
            if (--work->goal == 0)
            {
                work->modeStep = 2;
                if (--work->timer == 0)
                {
                    SpriteAnim_Start((struct SpriteObj *)work->sprites->sprites[4], 0, 0);
                    work->anim = 3;
                    work->pose = 0xA;
                    work->goal = enemy->spawnPos.y;
                    work->modeStep = 3;
                }
            }
            break;
        }
        break;
    case 5:
        if (work->tilt > 0)
            work->tilt -= 0x100;
        if (enemy->pos.x == enemy->spawnPos.x)
            work->speedX = 0;
        if (work->tilt == 0 && work->speedX == 0)
        {
            work->flags &= ~1;
            work->mode = 1;
        }
        break;
    case 6:
        if (work->floatAngle == 0 || work->floatAngle == 0x80)
        {
            work->flags |= 1;
            work->speedY = 2;
            work->mode++;
            work->modeStep = 0;
            work->timer = 0x10;
        }
        break;
    case 7:
        switch (work->modeStep)
        {
        case 0:
            if (--work->timer != 0)
                break;
            work->modeStep++;
            work->speedY = 0;
            work->face = 1;
            // fall through
        case 1:
            if (work->timer == 0)
            {
                Sub_0808AD10(enemy);
                work->timer = 4;
                if (work->face == 3)
                {
                    work->modeStep = 0;
                    work->mode++;
                }
                else
                {
                    work->face++;
                }
            }
            else
            {
                work->timer--;
            }
            break;
        }
        break;
    case 8:
        if (work->timer == 0)
        {
            Sub_0808ACB0(enemy, work->x + gUnk_083AD9E4[work->modeStep & 3][0],
                         work->y + gUnk_083AD9E4[work->modeStep & 3][1],
                         gUnk_083AD9E4[work->modeStep & 3][2], work->modeStep);
            work->timer = 8;
            if (++work->modeStep == 8)
            {
                work->modeStep = 0;
                work->mode++;
                work->timer = 0x50;
            }
        }
        else
        {
            work->timer--;
        }
        break;
    case 9:
        switch (work->modeStep)
        {
        case 0:
            if (--work->timer != 0)
                break;
            work->modeStep++;
            work->face--;
            // fall through
        case 1:
            if (work->timer == 0)
            {
                Sub_0808AD10(enemy);
                work->timer = 4;
                if (work->face == 0)
                {
                    work->modeStep++;
                    work->speedY = -2;
                    work->timer = 0x10;
                }
                else
                {
                    work->face--;
                }
            }
            else
            {
                work->timer--;
            }
            break;
        case 2:
            if (--work->timer == 0)
            {
                work->speedY = 0;
                work->modeStep = 0;
                work->mode = 1;
                work->flags &= ~1;
            }
            break;
        }
        break;
    case 0xA:
        if (work->floatAngle == 0 || work->floatAngle == 0x80)
        {
            work->unk5A = 1;
            work->flags |= 1;
            work->pose = 3;
            work->modeStep = 0;
            work->speedX = 2;
            Sub_0808C718(work->unk08, 3);
            if (GameVar_Get(enemy->gs, 0) != STORY_DONE || GameVar_Get(enemy->gs, 1) != STORY_DONE)
            {
                work->nextPose = gUnk_083ADA00[2][0];
                work->mode = gUnk_083ADA00[2][1];
            }
            else if (GameVar_Get(enemy->gs, 6) & 1)
            {
                u16 kind = Random() % 3u;

                work->nextPose = gUnk_083ADA00[kind][0];
                work->mode = gUnk_083ADA00[kind][1];
            }
            else
            {
                rnd = Random() & 1;
                work->nextPose = gUnk_083ADA00[rnd][0];
                work->mode = gUnk_083ADA00[rnd][1];
                rnd = GameVar_Get(enemy->gs, 6);
                rnd |= 1;
                GameVar_Set(enemy->gs, 6, rnd);
            }
        }
        break;
    case 0xB:
        switch (work->modeStep)
        {
        case 0:
            if (work->pose == 0xC)
            {
                work->speedX = 0;
                work->speedY = -2;
                work->modeStep++;
            }
            break;
        case 1:
            if (work->tilt > -0x800)
                work->tilt -= 0x100;
            if (work->moves[0] == 0)
            {
                work->speedY = 0;
                work->modeStep++;
                work->goal = pos.x + 0x6C;
            }
            break;
        case 2:
            work->speedX = (work->goal - enemy->pos.x) / 4;
            if (work->speedX == 0 && work->goal != enemy->pos.x)
            {
                if (work->goal > enemy->pos.x)
                    work->speedX = 1;
                else
                    work->speedX |= -1;
            }
            if (work->goal == enemy->pos.x)
            {
                work->pose = work->nextPose;
                work->speedY = 2;
                work->modeStep++;
                work->unk4C = 0xF;
            }
            break;
        case 3:
            if (work->tilt < 0x800)
                work->tilt += 0x400;
            if (work->moves[0] == 0)
            {
                work->unk5A = 0;
                work->speedY = 0;
                work->modeStep++;
                work->timer = 8;
            }
            break;
        case 4:
            if (--work->timer == 0)
            {
                work->modeStep++;
                work->goal = enemy->spawnPos.x;
                work->pose = 0xA;
            }
            break;
        case 5:
            if (work->tilt > 0)
                work->tilt -= 0x100;
            work->speedX = (work->goal - enemy->pos.x) / 4;
            if (work->speedX == 0 && work->goal != enemy->pos.x)
            {
                if (work->goal > enemy->pos.x)
                    work->speedX = 1;
                else
                    work->speedX |= -1;
            }
            if (enemy->pos.y != enemy->spawnPos.y)
            {
                if (enemy->pos.y > enemy->spawnPos.y)
                    work->speedY = -1;
                else
                    work->speedY = 1;
            }
            else
            {
                work->speedY = 0;
            }
            if (work->goal == enemy->pos.x && enemy->pos.y == enemy->spawnPos.y)
            {
                work->flags &= ~1;
                work->mode = 1;
                work->modeStep = 0;
                work->unk4C = 0xF;
            }
            break;
        }
        break;
    case 0xC:
    case 0xD:
        switch (work->modeStep)
        {
        case 0:
            if (work->pose == 0xC)
            {
                work->speedY = -2;
                work->modeStep++;
            }
            break;
        case 1:
            if (work->tilt > -0x800)
                work->tilt -= 0x100;
            if (work->moves[0] == 0)
            {
                work->speedY = 0;
                work->modeStep++;
                work->goal = pos.x + 0x6C;
            }
            break;
        case 2:
            work->speedX = (work->goal - enemy->pos.x) / 4;
            if (work->speedX == 0 && work->goal != enemy->pos.x)
            {
                if (work->goal > enemy->pos.x)
                    work->speedX = 1;
                else
                    work->speedX |= -1;
            }
            if (work->goal == enemy->pos.x)
            {
                work->pose = work->nextPose;
                work->speedY = 2;
                work->modeStep++;
                work->unk4C = 0xF;
            }
            break;
        case 3:
            if (work->tilt < 0x800)
                work->tilt += 0x400;
            if (enemy->pos.y > enemy->spawnPos.y - 4)
            {
                enemy->pos.y = enemy->spawnPos.y - 4;
                work->speedY = 0;
            }
            if (work->pose == 0xC)
            {
                work->modeStep++;
                work->timer = 8;
            }
            break;
        case 4:
            if (--work->timer != 0)
            {
                work->modeStep++;
                work->goal = enemy->spawnPos.x;
                work->pose = 0xA;
            }
            break;
        case 5:
            if (work->tilt > 0)
                work->tilt -= 0x100;
            work->speedX = (work->goal - enemy->pos.x) / 4;
            if (work->speedX == 0 && work->goal != enemy->pos.x)
            {
                if (work->goal > enemy->pos.x)
                    work->speedX = 1;
                else
                    work->speedX |= -1;
            }
            if (enemy->pos.y != enemy->spawnPos.y)
            {
                if (enemy->pos.y > enemy->spawnPos.y)
                    work->speedY = -1;
                else
                    work->speedY = 1;
            }
            else
            {
                work->speedY = 0;
            }
            if (work->goal == enemy->pos.x && enemy->pos.y == enemy->spawnPos.y)
            {
                work->flags &= ~3;
                work->mode = 1;
                work->modeStep = 0;
                work->unk4C = 0xF;
            }
            break;
        }
        break;
    case 0xE:
        if (work->tilt < 0x800)
            work->tilt += 0x100;
        if (work->moves[0] == 0 && work->moves[1] == 0)
        {
            Sub_08029E54(0xB8);
            work->speedY = 0;
            work->mode++;
            work->modeStep = 0;
            work->timer = 8;
            work->goal = 0x10;
            Sub_0808D128(enemy->gs, work->joints->x[0][0] + work->x, work->joints->y[0][0] + work->y);
        }
        break;
    case 0xF:
        switch (work->modeStep)
        {
        case 0:
            if (work->timer == 0)
            {
                work->timer = 4;
                work->goal -= 2;
                if (work->goal == 0)
                {
                    Sub_08029E54(0x3B);
                    work->timer = 8;
                    work->modeStep++;
                    Sub_0802FF64(enemy->gs, 0);
                    Sub_0802140C(enemy->gs, 1);
                    Sub_0800FCFC(enemy->gs, &rect);
                    if (GameState_GetMap(enemy->gs) == MAP_BOSS_ROOM)
                        Sub_08030190(enemy->gs, 0x10, 0x120);
                    else
                        Sub_08030190(enemy->gs, 0x100, 0x120);
                    Sub_080117BC(enemy->gs, &pos);
                    Sub_08011858(enemy->gs, &pos);
                }
            }
            if (work->timer & 1)
                work->speedY = -work->goal;
            else
                work->speedY = work->goal;
            work->timer--;
            break;
        case 1:
            if (--work->timer == 0)
            {
                if (enemy->spawnPos.x - 0x30 > enemy->pos.x)
                    work->speedX = 1;
                if (enemy->spawnPos.x - 0x30 < enemy->pos.x)
                    work->speedX |= -1;
                if (enemy->spawnPos.y > enemy->pos.y)
                    work->speedY = 1;
                if (enemy->spawnPos.y < enemy->pos.y)
                    work->speedY |= -1;
                work->modeStep++;
            }
            break;
        case 2:
            if (enemy->spawnPos.x - 0x30 == enemy->pos.x)
                work->speedX = 0;
            if (enemy->spawnPos.y == enemy->pos.y)
                work->speedY = 0;
            if (work->speedX == 0 && work->speedY == 0)
            {
                work->pose = 8;
                work->modeStep++;
            }
            break;
        case 3:
            if (work->armLength > 0x34)
                work->armLength -= 2;
            if (!(work->flags & 4))
            {
                if (work->speedY < 8)
                    work->speedY++;
                if (enemy->pos.y + work->speedY > 0x10F)
                {
                    Sub_08010A64(2, 1, 0xA, 0);
                    Sub_0802A0B0(0x3B);
                    Sub_08029E54(0x50);
                    enemy->pos.y = 0x110;
                    work->flags |= 4;
                    work->speedY = 0;
                }
            }
            if (work->speedY == 0 && work->moves[0] == 0 && work->moves[1] == 0)
            {
                work->goal = 1;
                work->modeStep++;
            }
            break;
        case 4:
            work->flags |= 8;
            work->sprites->sprites[8]->unk01 = 1;
            work->sprites->sprites[9]->unk01 = 1;
            work->sprites->sprites[1]->unk01 = 1;
            work->sprites->sprites[5]->unk01 = 1;
            work->modeStep++;
            // fall through
        case 5:
            work->joints->x[0][0]--;
            work->joints->y[0][0] += work->goal;
            work->goal++;
            Sub_08088C68(enemy, work->sprites->sprites[0], 0, 0, 0);
            if (work->sprites->sprites[0]->unk01 == 1)
            {
                flash = AllocZeroed(sizeof(struct BossFlashTask));
                Task_Create(Sub_0808CF3C, flash, 0x1801);
                flash->gs = enemy->gs;
                flash->unk04 = 9;
                flash->unk06 = 1;
                work->modeStep++;
            }
            break;
        case 6:
            if (Task_FindByFunc(Sub_0808CF3C) == NULL)
            {
                Sub_080561D0(enemy->gs);
                Sub_080ABBA4(enemy->gs, 1);
                Sub_0800B380(enemy->gs, 1);
                scene = AllocZeroed(sizeof(struct BossSceneTask));
                Task_Create(Sub_0808B034, scene, 0x1801);
                scene->gs = enemy->gs;
                scene->step = 0;
                scene->scene = 0;
                scene->timer = 0x14;
                work->modeStep++;
            }
            break;
        }
        break;
    case 0x10:
        Sub_0800B380(enemy->gs, 1);
        GameState_SetLockFlags(enemy->gs, 1);
        Sub_08017C24(enemy->gs, 3);
        Sub_08030190(enemy->gs, -0x30, 0x140);
        Sub_0801199C(enemy->gs, 3);
        work->flags |= 0x11;
        work->sprites->sprites[0]->unk01 = 1;
        work->mode++;
        work->pose = 9;
        work->timer = 0x27;
        break;
    case 0x11:
        if (work->modeStep <= 2)
            GameState_SetLockFlags(enemy->gs, 1);
        switch (work->modeStep)
        {
        case 0:
            if (work->poseStep > 2)
            {
                work->speedY = -2;
                work->modeStep++;
            }
            break;
        case 1:
            if (work->tilt > -0x800)
                work->tilt -= 0x100;
            if (work->moves[0] == 0)
            {
                work->speedY = 2;
                work->modeStep++;
            }
            break;
        case 2:
            if (work->tilt < 0x800)
                work->tilt += 0x400;
            if (work->moves[0] == 0)
            {
                work->speedY = 0;
                work->modeStep++;
                GameState_ClearLockFlags(enemy->gs, 1);
                Sub_08030190(enemy->gs, work->sprites->sprites[0]->x, work->sprites->sprites[0]->y);
                effectPos.x = work->sprites->sprites[0]->x;
                effectPos.y = work->sprites->sprites[0]->y;
                Sub_080804A8(3, &effectPos);
                PLAYER_FALL_SPEED(player) = -0x80000;
                Sub_08029E54(0x4F);
            }
            break;
        case 3:
            if (work->moves[0] == 0)
            {
                Sub_08017C24(enemy->gs, 5);
                work->flags &= ~0x10;
                work->modeStep++;
                work->timer = 0x14;
            }
            break;
        case 4:
            if (--work->timer == 0)
            {
                work->pose = 0xA;
                work->modeStep++;
            }
            break;
        case 5:
            if (work->tilt > 0)
                work->tilt -= 0x100;
            if (enemy->pos.y != enemy->spawnPos.y)
            {
                if (enemy->pos.y > enemy->spawnPos.y)
                    work->speedY = -1;
                else
                    work->speedY = 1;
            }
            else
            {
                work->speedY = 0;
            }
            if (enemy->pos.y == enemy->spawnPos.y)
            {
                Sub_0800B380(enemy->gs, 0);
                work->flags &= ~1;
                work->mode = 1;
                work->modeStep = 0;
            }
            break;
        }
        break;
    case 0x12:
        break;
    case 0x13:
        if (work->modeStep <= 3)
        {
            if (work->timer == 0)
            {
                work->timer = 8;
                rnd = Random() & 7;
                effectPos.x = enemy->pos.x + gUnk_083AD9F0[rnd][0] - ((Random() & 0xF) - 8);
                effectPos.y = enemy->pos.y + gUnk_083AD9F0[rnd][1] - ((Random() & 0xF) - 8);
                Sub_0804CEDC(enemy->gs, &effectPos, 0, 0);
            }
            else
            {
                work->timer--;
            }
        }
        switch (work->modeStep)
        {
        case 0:
            scene = AllocZeroed(sizeof(struct BossSceneTask));
            Task_Create(Sub_0808B034, scene, 0x1801);
            scene->gs = enemy->gs;
            scene->step = 0;
            scene->scene = 1;
            Sub_08030190(enemy->gs, enemy->pos.x - 0x10, enemy->pos.y + 0x20);
            pos.x = enemy->pos.x - 0x78;
            pos.y = enemy->pos.y - 0x50;
            Sub_08011A20(enemy->gs, 0);
            Sub_0800E2A8(enemy->gs, &pos);
            Sub_0800B380(enemy->gs, 1);
            work->flags |= 0x11;
            work->sprites->sprites[0]->unk01 = 1;
            work->modeStep++;
            // fall through
        case 1:
            work->goal = 0x80;
            work->modeStep++;
            break;
        case 2:
            if (--work->goal == 0)
            {
                Sub_08019250(-1, -1, 0, 0x10, 0xFFFF);
                work->modeStep++;
            }
            if (work->goal == 0x40)
            {
                Sub_08029DF4(8);
                Sub_0807DBD0(work->unk48);
            }
            break;
        case 3:
            if (!Sub_08019B88())
            {
                GameState_InitStickyLockFlags(enemy->gs, 7);
                GameVar_Set(enemy->gs, 4, 1);
                Game_OpenMenu(enemy->gs, 4);
                Game_SetMenuCallback(enemy->gs, 3, Sub_0808CD54);
                Sub_0801B1C4(enemy);
                return TRUE;
            }
            break;
        case 4:
            break;
        }
        break;
    }

    enemy->pos.x += work->speedX;
    enemy->pos.y += work->speedY;
    if (!(work->flags & 1))
    {
        work->floatAngle += 4;
        work->x = enemy->pos.x;
        work->y = enemy->pos.y + Sin(work->floatAngle, 8);
    }
    else
    {
        work->x = enemy->pos.x;
        work->y = enemy->pos.y;
    }
    work->shakeX ^= 1;
    work->shakeY ^= 1;
    if (!(work->flags & 4))
    {
        work->x += work->shakeX;
        work->y += work->shakeY;
    }
    return FALSE;
}
