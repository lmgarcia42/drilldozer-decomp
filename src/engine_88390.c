#include "engine_88390.h"

#define GAME_FLAG_BOSS_DEFEATED     0x64
#define BOSS_TILE_START             0x2C0
#define BOSS_TILE_COUNT             0x140

extern bool32 GameFlag_Get(struct GameState *gs, s32 flag);
extern void GameFlag_Set(struct GameState *gs, s32 flag);
extern s32 GameVar_Get(struct GameState *gs, s32 index);
extern void GameVar_Set(struct GameState *gs, s32 index, s32 value);
extern u8 Sub_08019B88(void);
extern s32 Sub_0800B6CC(struct GameState *gs, s32 id, s32 op);
extern void Sub_0806405C(void);
extern void Sub_0800CCA4(struct GameState *gs, u32 roomId, u32 warpId, void *pos, void *callback);
extern void Sub_0801B1C4(struct Enemy *enemy);
extern void Sprite_Clear(struct Sprite *sprite);
extern void Free(void *ptr);
extern void Sub_08068554(struct Task *task, s32 mode);
extern struct Task *Sub_08068678(struct GameState *gs, s32 palette, s32 x, s32 y);
extern void Sub_0808ADE8(struct GameState *gs, s32 arg1);
extern void Sub_0808AD10(struct Enemy *enemy);
extern void Sub_0808D0A0(struct Enemy *enemy, struct BossWork *work, s32 arg2);
extern void Sub_080ABAFC(struct Enemy *enemy, s32 x, s32 y, s32 width, s32 height, s32 angle);
extern void Sub_08018F3C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern struct Player *Sub_08011720(struct GameState *gs);
extern s32 Sub_08011934(struct Player *player);
extern s32 Sub_080118FC(struct Player *player);
extern bool32 Sub_08048A30(struct GameState *gs, const struct MapRect *rect);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_080ABB88(struct GameState *gs, s32 arg1);
extern void Sub_0801199C(struct GameState *gs, u32 val);
extern void Sub_08048B70(struct GameState *gs, void *target, s32 relative, s32 speed);
extern void Sub_08012C08(struct MapRect *out, const struct MapOffset *center, s32 width, s32 height);
extern bool8 Sub_0800DDD4(struct GameState *gs, const struct MapRect *rect);
extern void Sub_080673E0(s32 arg0);
extern void Sub_0800E014(struct GameState *gs, struct MapRect *out);
extern void Sub_0800FD20(struct GameState *gs, const struct MapRect *rect);
extern void *Sub_080C1BD0(struct GameState *gs, s32 id, s32 arg2, s32 x, s32 y);
extern void Sub_080C1C4C(void *object, s32 *speed);
extern u32 Sub_080C1E10(void *object);
extern void Sub_080ABBC0(void);
extern void Sub_08019084(u32 mask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_0807343C(struct GameState *gs, void *object, s32 arg2);

extern void (*const gUnk_083AD9C8[])(struct Enemy *enemy);
extern void *memcpy(void *dst, const void *src, u32 size);
extern const u16 gUnk_083AD9D8[];
extern const struct EnemyClass gUnk_082336F8;
extern const void *const gUnk_083B2248[];

struct BossFlash
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ u8 unk04;
    /* 0x5 */ u8 unk05;
    /* 0x6 */ u8 unk06;
    /* 0x7 */ u8 done;
};

// 0x08088390
void Sub_08088390(struct Enemy *enemy)
{
    struct BossWork *work = BOSS_WORK(enemy);
    union
    {
        struct MapOffset pos;
        s32 speed;
    } temp;
    struct BossFlash *flash;

    switch (work->step)
    {
    case 0:
    {
        struct MapRect area;
        Sub_080673E0(1);
        Bg_HideAndSync(2);
        Sub_0800E014(enemy->gs, &area);
        Sub_0800FD20(enemy->gs, &area);
        temp.pos.x = area.left + 0x78;
        temp.pos.y = area.top - 0x30;
        BOSS_WORK(enemy)->sprites->unk30 = Sub_080C1BD0(enemy->gs, 0xE2, 4, temp.pos.x, temp.pos.y);
        Sub_08017C24(enemy->gs, 3);
        Sub_0800B380(enemy->gs, 1);
        flash = AllocZeroed(sizeof(struct BossFlash));
        BOSS_WORK(enemy)->sprites->task = Task_Create((TaskFunc)Sub_080ABBC0, flash, 0x1801);
        flash->gs = enemy->gs;
        work->step++;
        BOSS_WORK(enemy)->timer = 0x38;
    }
        // fall through
    case 1:
    {
        temp.speed = 0x20000;
        Sub_080C1C4C(work->sprites->unk30, &temp.speed);
        if (--work->timer == 0)
        {
            u32 mask = 0x10000 << Sub_080C1E10(work->sprites->unk30);

            mask ^= 0xFFFEFFFF;
            mask ^= 0x20000;
            Sub_08019084(mask, 0, 0, 0x10, 0);
            work->step++;
        }
        break;
    }
    case 2:
        if (!Sub_08019B88())
        {
            flash = Task_GetArg(BOSS_WORK(enemy)->sprites->task);
            flash->unk05 = 0x26;
            flash->unk06 = 0x10;
            BOSS_WORK(enemy)->timer = 0x34;
            work->step++;
        }
        break;
    case 3:
        if (--BOSS_WORK(enemy)->timer == 0)
        {
            flash = Task_GetArg(BOSS_WORK(enemy)->sprites->task);
            flash->done = 1;
            Sub_0800B814(enemy->gs, 3, 0);
            GameState_SetLockFlags(enemy->gs, 1);
            Sub_0807343C(enemy->gs, BOSS_WORK(enemy)->sprites->unk30, 9);
            GameVar_Set(enemy->gs, 4, 2);
            Sub_080886E0(enemy);
        }
        break;
    }
}

// 0x08088530
void Sub_08088530(struct Enemy *enemy)
{
    if (!Sub_08019B88())
    {
        GameFlag_Set(enemy->gs, GAME_FLAG_BOSS_DEFEATED);
        Sub_0800B6CC(enemy->gs, 0x11, 0);
        Sub_0806405C();
        Sub_0800CCA4(enemy->gs, 0x98, 0xFF, 0, 0);
        Sub_0801B1C4(enemy);
    }
}

// 0x08088574
void Sub_08088574(struct Enemy *enemy)
{
    gUnk_083AD9C8[BOSS_WORK(enemy)->state](enemy);
}

// 0x08088590
void Sub_08088590(struct Enemy *enemy)
{
    struct BossWork *work = BOSS_WORK(enemy);

    *(u8 *)BOSS_WORK(work->child) = 1;
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[0]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[4]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[1]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[5]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[8]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[9]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[2]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[6]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[3]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[7]);
    Free(BOSS_WORK(enemy)->sprites);
    SpriteMatrix_Free(work->matrices[0]);
    SpriteMatrix_Free(work->matrices[1]);
    SpriteMatrix_Free(work->matrices[2]);
    SpriteMatrix_Free(work->matrices[3]);
    Sub_080066B8(BOSS_TILE_START, BOSS_TILE_COUNT);
}

// 0x08088620
void Sub_08088620(struct Enemy *enemy)
{
    struct BossWork *work = BOSS_WORK(enemy);

    if (GameVar_Get(enemy->gs, 4) != 2)
    {
        Sub_08088590(enemy);
        Free(work->joints);
        Sub_0802A0B0(0x140);
    }
}

// 0x08088650
void Sub_08088650(struct Enemy *enemy)
{
    struct BossWork *work = BOSS_WORK(enemy);

    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[0]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[4]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[1]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[5]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[8]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[9]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[2]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[6]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[3]);
    Sprite_Clear(BOSS_WORK(enemy)->sprites->sprites[7]);
    Free(BOSS_WORK(enemy)->sprites);
    SpriteMatrix_Free(work->matrices[0]);
    SpriteMatrix_Free(work->matrices[1]);
    SpriteMatrix_Free(work->matrices[2]);
    SpriteMatrix_Free(work->matrices[3]);
    Sub_080066B8(BOSS_TILE_START, BOSS_TILE_COUNT);
    Sub_0802A0B0(0x140);
}

// 0x080886E0
void Sub_080886E0(struct Enemy *enemy)
{
    struct BossWork *work = BOSS_WORK(enemy);

    Free(BOSS_WORK(enemy)->sprites);
    Free(work->joints);
}

// 0x080886F8
void Sub_080886F8(struct Enemy *enemy)
{
    if (GameFlag_Get(enemy->gs, GAME_FLAG_BOSS_DEFEATED) == 1)
    {
        Sub_08088590(enemy);
    }
    else
    {
        Sub_08068554(BOSS_WORK(enemy)->sprites->task, 0);
        Sub_08088650(enemy);
    }
}

// 0x08088728
void Sub_08088728(struct Enemy *enemy)
{
    struct BossWork *work = BOSS_WORK(enemy);

    if (GameFlag_Get(enemy->gs, GAME_FLAG_BOSS_DEFEATED) == 1)
    {
        Sub_08089178(enemy, work);
        Sub_08088A7C(enemy, work);
        Sub_0808ADE8(enemy->gs, 3);
        if (GameVar_Get(enemy->gs, 0) != 0x8000)
            Sub_0808AD10(enemy);
        Sub_08029E54(0x140);
        work->child = Sub_0801B358(&gUnk_082336F8, enemy->gs, 0x128, 0xF, 0, 0, 0);
        Sub_080ABAFC(enemy, work->x, work->y, 0x80, 0x80, work->unk3C);
    }
    else
    {
        Sub_08088DB0(enemy, work);
        Sub_080889B4(enemy, work);
        BOSS_WORK(enemy)->sprites->task = Sub_08068678(enemy->gs, 0xF, 0x160, 0x110);
        Sub_08018F3C(0, 0x1F0, 0x20, 0, 1, 1);
        Sub_0808ADE8(enemy->gs, 3);
        Sub_080ABAFC(enemy, work->x, work->y, 0x100, 0x100, work->unk3C);
    }
    Sub_0808D0A0(enemy, work, 1);
    SpriteAnim_Update(work->sprites->sprites[4], gUnk_083B2248[work->anim]);
}

// 0x0808882C
bool32 Sub_0808882C(struct Enemy *enemy, u8 *out)
{
    s32 action = Sub_08011934(Sub_08011720(enemy->gs));
    struct BossWork *work = BOSS_WORK(enemy);

    if ((BOSS_WORK(enemy)->flags & 2)
        || (BOSS_WORK(enemy)->mode == 0xB && work->pose == 0xC && action == 0)
        || (work->mode == 0xC && action == 3 && (work->pose == 5 || work->pose == 0xC))
        || (work->mode == 0xD && work->poseStep > 2 && action == 3 && (work->pose == 6 || work->pose == 0xC)))
    {
        if (Sub_08048A30(enemy->gs, &enemy->drillRect) == TRUE)
            return FALSE;
    }
    *out = work->unk4C;
    return TRUE;
}

// 0x080888B8
bool32 Sub_080888B8(struct Enemy *enemy)
{
    struct BossWork *work = BOSS_WORK(enemy);
    s32 action = Sub_080118FC(Sub_08011720(enemy->gs));

    if (!(BOSS_WORK(enemy)->flags & 2))
    {
        if (BOSS_WORK(enemy)->mode == 0xB && work->pose == 0xC && action == 0)
        {
            BOSS_WORK(enemy)->unk5A = action;
            BOSS_WORK(enemy)->mode = 0xE;
            work->pose = 7;
            BOSS_WORK(enemy)->flags |= 2;
            Sub_08017C24(enemy->gs, 3);
            Sub_080ABB88(enemy->gs, 1);
            Sub_0801199C(enemy->gs, 3);
            Sub_08048B70(enemy->gs, &BOSS_WORK(enemy)->sprites->sprites[0]->x, 0, 0x10);
            Sub_0802A0B0(0x4A);
            Sub_0802A0B0(0xB9);
            Sub_08029E54(0x11F);
        }
        if (work->mode == 0xC && work->pose == 5 && action == 3)
        {
            work->flags |= 2;
            work->pose = 0xC;
            Sub_0802A0B0(0x4A);
            Sub_0802A0B0(0xAF);
        }
        if (work->mode == 0xD && work->pose == 6 && work->poseStep > 2 && action == 3)
        {
            work->flags |= 2;
            work->pose = 0xC;
            Sub_0802A0B0(0x4A);
            Sub_0802A0B0(0xAF);
        }
        Sub_080117FC(enemy->gs, 0x80);
    }
    return FALSE;
}

// 0x080889B4
void Sub_080889B4(struct Enemy *enemy, struct BossWork *work)
{
    Sub_08088B40(enemy, work->sprites->sprites[0], 0, 0, 0);
    Sub_08088B40(enemy, work->sprites->sprites[4], 1, 0, 1);
    Sub_08088B40(enemy, work->sprites->sprites[1], 2, 1, 0);
    Sub_08088B40(enemy, work->sprites->sprites[5], 2, 1, 1);
    Sub_08088B40(enemy, work->sprites->sprites[8], 2, 2, 0);
    Sub_08088B40(enemy, work->sprites->sprites[9], 2, 2, 1);
    Sub_08088B40(enemy, work->sprites->sprites[2], 3, 0, 0);
    Sub_08088B40(enemy, work->sprites->sprites[6], 4, 0, 1);
    Sub_08088B40(enemy, work->sprites->sprites[3], 5, 1, 0);
    Sub_08088B40(enemy, work->sprites->sprites[7], 6, 1, 1);
}

// 0x08088A7C
void Sub_08088A7C(struct Enemy *enemy, struct BossWork *work)
{
    Sub_08088C68(enemy, work->sprites->sprites[0], 0, 0, 0);
    Sub_08088C68(enemy, work->sprites->sprites[4], 1, 0, 1);
    Sub_08088C68(enemy, work->sprites->sprites[1], 2, 1, 0);
    Sub_08088C68(enemy, work->sprites->sprites[5], 2, 1, 1);
    Sub_08088C68(enemy, work->sprites->sprites[8], 2, 2, 0);
    Sub_08088C68(enemy, work->sprites->sprites[9], 2, 2, 0);
    Sub_08088C68(enemy, work->sprites->sprites[2], 3, 0, 0);
    Sub_08088C68(enemy, work->sprites->sprites[6], 4, 0, 1);
    Sub_08088C68(enemy, work->sprites->sprites[3], 5, 1, 0);
    Sub_08088C68(enemy, work->sprites->sprites[7], 6, 1, 1);
}

// 0x08088B40
void Sub_08088B40(struct Enemy *enemy, struct Sprite *sprite, u8 part, u8 joint, u8 side)
{
    struct BossWork *work = BOSS_WORK(enemy);
    struct BossJoints *joints = work->joints;
    s16 x0 = joints->x[side][joint];
    s16 x1 = joints->x[side][joint + 1];
    s16 y0 = joints->y[side][joint];
    s16 y1 = joints->y[side][joint + 1];

    switch (part)
    {
    case 0:
    case 1:
    case 2:
        sprite->x = joints->x[side][joint];
        sprite->y = joints->y[side][joint];
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        if (x0 > x1)
            sprite->x = x1 + (x0 - x1) / 2;
        else
            sprite->x = x0 + (x1 - x0) / 2;
        if (y0 > y1)
            sprite->y = y1 + (y0 - y1) / 2;
        else
            sprite->y = y0 + (y1 - y0) / 2;
        break;
    }
    sprite->x += work->x + work->sprites->offsetX[side];
    sprite->y += work->y + work->sprites->offsetY[side];
    if (work->step != 0)
    {
        struct MapRect rect;
        struct MapOffset pos;

        pos.x = sprite->x;
        pos.y = sprite->y;
        Sub_08012C08(&rect, &pos, 0xC, 0xC);
        if (Sub_0800DDD4(enemy->gs, &rect) == TRUE)
            sprite->unk01 = FALSE;
        else
            sprite->unk01 = TRUE;
    }
}

// 0x08088C68
void Sub_08088C68(struct Enemy *enemy, struct Sprite *sprite, u8 part, u8 joint, u8 side)
{
    u16 offsets[BOSS_SIDE_COUNT];
    struct BossWork *work;
    struct BossJoints *joints;
    s16 x0, x1, y0, y1;

    memcpy(offsets, gUnk_083AD9D8, sizeof(offsets));
    work = BOSS_WORK(enemy);
    joints = work->joints;
    x0 = joints->x[side][joint];
    x1 = joints->x[side][joint + 1];
    y0 = joints->y[side][joint];
    y1 = joints->y[side][joint + 1];

    switch (part)
    {
    case 0:
    case 1:
    case 2:
        sprite->x = joints->x[side][joint];
        sprite->y = joints->y[side][joint];
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        if (x0 > x1)
            sprite->x = x1 + (x0 - x1) / 2;
        else
            sprite->x = x0 + (x1 - x0) / 2;
        if (y0 > y1)
            sprite->y = y1 + (y0 - y1) / 2;
        else
            sprite->y = y0 + (y1 - y0) / 2;
        break;
    }
    sprite->x += work->x + offsets[side];
    sprite->y += work->y;
    if ((!(work->flags & 0x10) || part != 0)
        && (GameVar_Get(enemy->gs, 1) != 0x8000 || (part != 1 && part != 4)))
    {
        struct MapRect rect;
        struct MapOffset pos;

        pos.x = sprite->x;
        pos.y = sprite->y;
        Sub_08012C08(&rect, &pos, 0x18, 0x18);
        if (Sub_0800DDD4(enemy->gs, &rect) == TRUE)
            sprite->unk01 = FALSE;
        else
            sprite->unk01 = TRUE;
    }
}
