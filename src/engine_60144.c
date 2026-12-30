#include "engine_60144.h"

extern void Sub_0800E044(struct GameState *gs, struct MapOffset *out);
extern bool32 Sub_0800E18C(struct GameState *gs, s16 *x, s16 *y);
extern void Sub_0800FCCC(struct GameState *gs);
extern void Sub_0800FCD8(struct GameState *gs, struct MapRect *out);
extern void Sub_0800FE28(struct GameState *gs, const struct MapRect *rect);
extern void Sub_0800FE34(struct GameState *gs);
extern void Sub_08011728(struct GameState *gs, s16 *outX, s16 *outY);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_0801199C(struct GameState *gs, s32 direction);
extern s16 Sub_08012688(u16 type);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08020814(struct GameState *gs);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_08029DF4(u8 speed);
extern bool8 Sub_08029E18(void);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_08030190(struct GameState *gs, s16 x, s16 y);
extern void Sub_0804CEDC(struct GameState *gs, const struct MapOffset *pos, s32 kind, s32 delay);
extern bool32 Sub_080561FC(struct Enemy *enemy);
extern void Sub_0805A318(u32 value);
extern void Sub_080622AC(u32 value);
extern void Sub_0806763C(struct GameState *gs, u32 a1, u32 a2);
extern void Sub_0806B810(struct GameState *gs, u8 a1);
extern bool32 Sub_0806B850(void);
extern u32 Sub_0807628C(struct GameState *gs);
extern u8 Sub_0807DA10(struct GameState *gs, s16 maxHp, s16 x, s16 y);

// 0x08060144
void Sub_08060144(struct Enemy *enemy, struct BossWork60144 *work)
{
    s32 i;

    for (i = 0; i < 6; i++)
        Sprite_Destroy(work->sprites[i]);
}

// 0x0806015C
void Sub_0806015C(struct Enemy *enemy, struct BossWork60144 *work)
{
    s32 i;

    for (i = 0; i < 6; i++)
        work->sprites[i]->hidden = work->hidden;
    if (work->unk2A == 2)
        work->sprites[4]->hidden = TRUE;
    if (!work->hidden && Sub_0801B5E0(enemy) != TRUE)
    {
        for (i = 0; i < 6; i++)
            work->sprites[i]->hidden = TRUE;
    }
}

// 0x080601BC
void Sub_080601BC(struct Enemy *enemy, struct BossWork60144 *work)
{
    work->sprites[0]->priority = 0xA0;
    work->sprites[1]->priority = 0x9F;
    work->sprites[2]->priority = 0xA1;
    work->sprites[3]->priority = 0x9F;
    work->sprites[4]->priority = 0xA0;
    work->sprites[5]->priority = 0x9F;
}

// 0x080601E4
void Sub_080601E4(struct Enemy *enemy, struct BossWork60144 *work, s32 state)
{
    if (ENEMY_PHASE(enemy) != state)
        work->prevPhase = ENEMY_PHASE(enemy);
    ENEMY_PHASE(enemy) = state;
    ENEMY_STEP(enemy) = 0;
    ENEMY_COUNT2(enemy) = 0;
}

// 0x0806020C
s32 Sub_0806020C(struct Enemy *enemy)
{
    return ENEMY_WORK(enemy, BossWork60144)->status;
}

// 0x08060214
void Sub_08060214(struct Enemy *enemy, s32 cmd)
{
    ENEMY_WORK(enemy, BossWork60144)->command = cmd;
}

// 0x0806021C
void Sub_0806021C(struct Enemy *enemy, s32 state)
{
    Sub_080601E4(enemy, ENEMY_WORK(enemy, BossWork60144), state);
}

// 0x0806022C
void Sub_0806022C(struct Enemy *enemy, struct BossWork60144 *work)
{
    s32 offset;

    if (++work->dustTimer > 8)
    {
        offset = Mod(Random(), 32);
        if (offset & 1)
            offset = -offset;
        Sub_0801B358(&gUnk_082334A0, enemy->gs, 0x118, 0xFF00, enemy->pos.x + offset, enemy->body.bottom, 0);
        work->dustTimer = 0;
    }
}

// 0x0806029C
void Sub_0806029C(struct Enemy *enemy, struct BossWork60144 *work, s32 limit)
{
    work->smokeTimer++;
    if (work->smokeTimer > limit)
    {
        if (enemy->direction == 2)
            Sub_0801B358(&gUnk_082332FC, enemy->gs, 0x111, (u16)enemy->direction, enemy->pos.x + 19, enemy->pos.y - 17, 0);
        else
            Sub_0801B358(&gUnk_082332FC, enemy->gs, 0x111, (u16)enemy->direction, enemy->pos.x - 19, enemy->pos.y - 17, 0);
        work->smokeTimer = 0;
    }
}

// 0x08060338
void Sub_08060338(u8 *timer)
{
    if (Mod(*timer, 6) == 0)
    {
        Sub_08029E54(0xB);
        *timer = 0;
    }
    (*timer)++;
}

// 0x08060360
void Sub_08060360(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct EnemyMissile *work = ENEMY_WORK(enemy, EnemyMissile);

    enemy->direction = spawn->param;
    Sub_0801AED0(enemy, 4);
    Sub_08012C08(&enemy->body, &enemy->pos, 14, 4);
    enemy->hitRect = enemy->body;
    enemy->drillRect = enemy->body;
    Sub_08060628(enemy, work);
    Sub_08060674(enemy, work, FALSE);
    Sub_080606C0(enemy, work);
}

// 0x080603B4
void Sub_080603B4(struct Enemy *enemy)
{
    struct EnemyMissile *work = ENEMY_WORK(enemy, EnemyMissile);
    s32 next;

    next = gUnk_083275C0[ENEMY_PHASE(enemy)](enemy, work);
    if (next == 7)
        return;
    if (next != 6)
        Sub_08060600(enemy, work, next);
    Sub_08060674(enemy, work, FALSE);
    Sub_080606C0(enemy, work);
}

// 0x08060400
void Sub_08060400(struct Enemy *enemy)
{
    Sub_08060668(enemy, ENEMY_WORK(enemy, EnemyMissile));
}

// 0x08060410
void Sub_08060410(struct Enemy *enemy)
{
    struct EnemyMissile *work = ENEMY_WORK(enemy, EnemyMissile);

    Sub_0801BF48(&work->savedAnim, work->sprite);
    Sub_08060668(enemy, work);
}

// 0x08060430
void Sub_08060430(struct Enemy *enemy)
{
    struct EnemyMissile *work = ENEMY_WORK(enemy, EnemyMissile);

    Sub_08060628(enemy, work);
    Sub_0801BF58(&work->savedAnim, work->sprite);
    Sub_080606C0(enemy, work);
    Sub_08060674(enemy, work, TRUE);
}

// 0x08060460
u32 Sub_08060460(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct EnemyMissile *work = ENEMY_WORK(enemy, EnemyMissile);

    if (work->exploded)
        return FALSE;
    Sub_0801C128(enemy, hit, enemy->hitByDrill);
    Sub_08060600(enemy, work, 3);
    return TRUE;
}

// 0x08060498
u32 Sub_08060498(struct Enemy *enemy, struct DrillHit *hit)
{
    return 0;
}

// 0x0806049C
s32 Sub_0806049C(struct Enemy *enemy, struct EnemyMissile *work)
{
    return 1;
}

// 0x080604A0
s32 Sub_080604A0(struct Enemy *enemy, struct EnemyMissile *work)
{
    Sub_0806072C(enemy, work);
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0801CECC(enemy);
        enemy->prevPos.y = enemy->pos.y;
        ENEMY_STEP(enemy)++;
    case 1:
        if (enemy->direction == 3)
            enemy->fixedPos.x.fixed += 0x48000;
        else
            enemy->fixedPos.x.fixed -= 0x48000;
        enemy->fixedPos.y.fixed += 0x20000;
        enemy->pos.x = enemy->fixedPos.x.part.pixel;
        enemy->pos.y = enemy->fixedPos.y.part.pixel;
        if (enemy->pos.y - enemy->prevPos.y > 6)
        {
            Sub_0801CECC(enemy);
            return 2;
        }
        break;
    }
    return 6;
}

// 0x08060528
s32 Sub_08060528(struct Enemy *enemy, struct EnemyMissile *work)
{
    struct MapOffset playerPos;

    Sub_0806072C(enemy, work);
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        if (enemy->direction == 2)
            enemy->speed.x.fixed = -0x30000;
        else
            enemy->speed.x.fixed = 0x30000;
        enemy->speed.y.fixed = 0;
        ENEMY_STEP(enemy)++;
    case 1:
        if (Sub_0801C2D8(enemy) == TRUE)
            return 3;
        break;
    }
    Sub_080117BC(enemy->gs, &playerPos);
    if ((enemy->direction == 2 && enemy->pos.x < playerPos.x)
     || (enemy->direction == 3 && enemy->pos.x > playerPos.x))
    {
        if (Sub_0801B5E0(enemy) != TRUE)
            return 4;
    }
    return 6;
}

// 0x080605C8
s32 Sub_080605C8(struct Enemy *enemy, struct EnemyMissile *work)
{
    work->exploded = TRUE;
    Sub_0804CEDC(enemy->gs, &enemy->pos, 0, 0);
    Sub_08029E54(0x46);
    return 4;
}

// 0x080605F0
s32 Sub_080605F0(struct Enemy *enemy, struct EnemyMissile *work)
{
    return 5;
}

// 0x080605F4
s32 Sub_080605F4(struct Enemy *enemy, struct EnemyMissile *work)
{
    Sub_0801B1C4(enemy);
    return 7;
}

// 0x08060600
void Sub_08060600(struct Enemy *enemy, struct EnemyMissile *work, s32 state)
{
    if (ENEMY_PHASE(enemy) != state)
        work->prevPhase = ENEMY_PHASE(enemy);
    ENEMY_PHASE(enemy) = state;
    ENEMY_STEP(enemy) = 0;
    ENEMY_COUNT2(enemy) = 0;
}

// 0x08060628
void Sub_08060628(struct Enemy *enemy, struct EnemyMissile *work)
{
    work->sprite = Sub_0801AF20(enemy, 6);
    SpriteAnim_Start(work->sprite, 0, 0);
    if (enemy->direction == 3)
        work->sprite->oam.bits.matrixNum |= 8;
}

// 0x08060668
void Sub_08060668(struct Enemy *enemy, struct EnemyMissile *work)
{
    Sub_0801B064(work->sprite);
}

// 0x08060674
void Sub_08060674(struct Enemy *enemy, struct EnemyMissile *work, s32 redraw)
{
    if (!redraw)
        SpriteAnim_Update(work->sprite, gUnk_083275B0);
    else
        SpriteAnim_ApplyFrame(work->sprite, gUnk_083275B0);
    if (enemy->direction == 3)
        work->sprite->oam.bits.matrixNum = 8;
}

// 0x080606C0
void Sub_080606C0(struct Enemy *enemy, struct EnemyMissile *work)
{
    Sub_0801AEF0(enemy, work->sprite);
    Sub_08012C08(&enemy->body, &enemy->pos, 14, 4);
    enemy->hitRect = enemy->body;
    if (enemy->direction == 2)
    {
        enemy->hitRect.left += 12;
        enemy->hitRect.right = enemy->hitRect.left + 4;
    }
    else
    {
        enemy->hitRect.right -= 12;
        enemy->hitRect.left = enemy->hitRect.right - 4;
    }
    enemy->drillRect = enemy->body;
    if (work->exploded)
        work->sprite->hidden = TRUE;
}

// 0x0806072C
s32 Sub_0806072C(struct Enemy *enemy, struct EnemyMissile *work)
{
    s32 x;
    s32 y;

    if (work->smokeTimer != 0)
    {
        work->smokeTimer--;
        return FALSE;
    }
    work->smokeTimer = 1;
    if (enemy->direction == 2)
        x = enemy->body.right;
    else
        x = enemy->body.left;
    y = enemy->pos.y;
    Sub_0801B358(&gUnk_082332FC, enemy->gs, 0x111, (u16)enemy->direction, x, y, 0);
    return TRUE;
}

// 0x08060790
void Sub_08060790(struct GameState *gs, const void *arg1, const struct MapOffset *pos)
{
    struct BossEvent60790 *work;
    struct EnemySpawn spawn;
    s32 i;
    s32 searchPos;
    u32 idx;

    GameFlag_Clear(gs, 0x6C);
    Sub_080622AC(0);
    work = AllocZeroed(sizeof(struct BossEvent60790));
    work->gs = gs;
    work->spawnPos = *pos;
    Sub_0802FF64(gs, 0);
    Sub_08017780(gs);
    Sub_08017C24(gs, 3);
    Sub_08017C24(gs, 0);
    Sub_0800B380(gs, 1);
    GameState_SetLockFlags(gs, 1);
    Sub_0801199C(gs, 3);
    Sub_08011A20(gs, 0);
    Sub_0806763C(gs, 1, 0);
    Sub_08029DF4(1);
    Sub_0805A318(0);
    for (i = 0; i < 2; i++)
    {
        searchPos = 0;
        idx = Sub_08012310(work->gs, 0x94, &searchPos, i, 0);
        Sub_08012710(work->gs, idx, &spawn);
        Sub_08012BAC(&work->wallPos[i], spawn.x, spawn.y);
    }
    Task_Create((TaskFunc)Sub_08060870, work, 0x3003);
}

// 0x08060870
void Sub_08060870(struct Task *task, struct BossEvent60790 *work)
{
    s32 res;

    if (GameState_AreTasksStopped(work->gs) == TRUE)
    {
        Sub_080608E8(task, work);
        return;
    }
    if (Sub_0800B234(work->gs, 0x20) == TRUE)
        return;
    res = gUnk_08327624[work->state](work);
    if (res == 1)
    {
        work->state++;
        work->step = 0;
        work->timer = 0;
    }
    if (GameState_AreTasksStopped(work->gs) == TRUE || res == 0xFFFF)
        Sub_080608E8(task, work);
}

// 0x080608E8
void Sub_080608E8(struct Task *task, struct BossEvent60790 *work)
{
    Free(work);
    Task_Destroy(task);
}

// 0x08060900
s32 Sub_08060900(struct BossEvent60790 *work)
{
    switch (work->step)
    {
    case 0:
        Sub_0802140C(work->gs, 1);
        work->step++;
        break;
    case 1:
        Sub_08020814(work->gs);
        if (++work->timer > 30)
        {
            work->timer = 0;
            work->step++;
        }
        break;
    case 2:
        Sub_08060338(&work->soundTimer);
        if (++work->timer > 40)
        {
            work->timer = 0;
            work->step++;
        }
        break;
    case 3:
        if (++work->timer > 20)
        {
            Sub_0802140C(work->gs, 3);
            work->timer = 0;
            work->step++;
        }
        break;
    case 4:
        Sub_08020814(work->gs);
        if (++work->timer > 15)
            return 1;
        break;
    }
    return 0;
}

// 0x080609CC
s32 Sub_080609CC(struct BossEvent60790 *work)
{
    s16 dx;
    s16 dy;
    struct MapOffset camPos;
    struct MapRect roomRect;
    struct MapOffset playerPos;
    struct MapOffset target;
    struct MapOffset diff;
    s32 steps;
    s32 ax;
    s32 ay;

    switch (work->step)
    {
    case 0:
        work->timer = 0;
        Sub_0800E044(work->gs, &camPos);
        Sub_0800FCD8(work->gs, &roomRect);
        target.x = roomRect.right - 256;
        target.y = work->wallPos[0].y - (160 - (work->wallPos[1].y - work->wallPos[0].y)) / 2;
        diff.x = target.x - camPos.x;
        diff.y = target.y - camPos.y;
        ax = diff.x < 0 ? -diff.x : diff.x;
        ay = diff.y < 0 ? -diff.y : diff.y;
        steps = (s32)(Sub_08048390(ax, ay) << 8) / 0xA00;
        work->vel.x = (diff.x << 8) / steps;
        work->vel.y = (diff.y << 8) / steps;
        Sub_08012BAC(&work->accum, 0, 0);
        work->target = target;
        work->step++;
        break;
    case 1:
        Sub_0800E044(work->gs, &camPos);
        if (camPos.x >= work->target.x || camPos.y <= work->target.y)
        {
            work->step++;
            break;
        }
        work->accum.x += work->vel.x < 0 ? -work->vel.x : work->vel.x;
        work->accum.y += work->vel.y < 0 ? -work->vel.y : work->vel.y;
        dx = work->accum.x >> 8;
        dy = work->accum.y >> 8;
        work->accum.x &= 0xFF;
        work->accum.y &= 0xFF;
        if (work->vel.x < 0)
            dx = -dx;
        if (work->vel.y < 0)
            dy = -dy;
        if (Sub_0800E18C(work->gs, &dx, &dy) == TRUE)
            work->step++;
        break;
    case 2:
        if (++work->timer > 30)
        {
            Sub_080117BC(work->gs, &playerPos);
            Sub_08030190(work->gs, work->spawnPos.x, playerPos.y);
            Sub_0802140C(work->gs, 1);
            Sub_08020814(work->gs);
            return 1;
        }
        break;
    }
    return 0;
}

// 0x08060BDC
s32 Sub_08060BDC(struct BossEvent60790 *work)
{
    s16 dx;
    s16 dy;
    struct MapOffset camPos;
    struct MapOffset smokePos;
    struct MapRect roomRect;
    struct MapOffset playerPos;
    s32 i;

    Sub_0800E044(work->gs, &camPos);
    switch (work->step)
    {
    case 0:
        work->bosses[0] = Sub_0801B298(work->gs, 0x8E, 0x100, work->target.x + 0x130, work->wallPos[1].y);
        work->prevPos = work->bosses[0]->pos;
        work->step++;
        work->vramTile = Sub_080065D0(0x19C, 0x264, 16);
        Dma_RequestCopy(gUnk_083263B4, OBJ_TILE_ADDR(work->vramTile), 0x180, 0);
        for (i = 0; i < 14U; i++)
        {
            work->debris[i] = Sub_0801B358(&gUnk_08233338, work->gs, 0x113,
                (u16)(work->vramTile + (i % 3) * 4),
                work->target.x + 0xF0, work->target.y + gUnk_083275EC[i].yOff, 0);
            ENEMY_WAIT(work->debris[i]) = gUnk_083275EC[i].wait;
            ENEMY_TIMER(work->debris[i]) = gUnk_083275EC[i].timer;
        }
        for (i = 0; i < 5U; i++)
        {
            smokePos.x = work->target.x + 0xE0 + gUnk_083275D8[i].xOff;
            smokePos.y = work->target.y + gUnk_083275D8[i].yOff;
            Sub_0804CEDC(work->gs, &smokePos, 0, gUnk_083275D8[i].kind);
        }
        for (i = work->wallPos[0].y; i <= work->wallPos[1].y; i += 16)
        {
            Sub_0800EC90(work->gs, work->wallPos[0].x, i);
            Sub_0800EC90(work->gs, work->wallPos[0].x + 16, i);
        }
        Sub_08029E54(0x46);
        break;
    case 1:
        Sub_0800FCD8(work->gs, &roomRect);
        dx = 0;
        dy = 0;
        if (work->bosses[0]->pos.x <= camPos.x + 0x8C)
            dx = work->bosses[0]->pos.x - work->prevPos.x;
        dy = work->bosses[0]->pos.y - work->prevPos.y;
        if (dy > work->maxDeltaY)
            work->maxDeltaY = dy;
        work->prevPos = work->bosses[0]->pos;
        dy = work->maxDeltaY;
        if (Sub_0800E18C(work->gs, &dx, &dy) == TRUE)
            work->step++;
        break;
    case 2:
        dx = 0;
        dy = 0;
        if (work->bosses[0]->pos.x <= camPos.x + 0x96)
            dx = work->bosses[0]->pos.x - work->prevPos.x;
        work->prevPos = work->bosses[0]->pos;
        Sub_0800E18C(work->gs, &dx, &dy);
        if (Sub_0806020C(work->bosses[0]) == 2)
        {
            work->vel.x = dx;
            work->vel.y = dy;
            work->step++;
        }
        break;
    case 3:
        Sub_080117BC(work->gs, &playerPos);
        if (camPos.x + 0x78 <= playerPos.x)
        {
            work->timer = 0;
            work->step++;
        }
        else
        {
            dx = work->vel.x;
            dy = work->vel.y;
            Sub_0800E18C(work->gs, &dx, &dy);
        }
        break;
    case 4:
        if (++work->timer > 15)
        {
            Sub_080066B8(work->vramTile, 4);
            return 1;
        }
        break;
    }
    return 0;
}

// 0x08060F08
s32 Sub_08060F08(struct BossEvent60790 *work)
{
    struct MapOffset camPos;
    struct MapOffset spawnPos;

    Sub_0800E044(work->gs, &camPos);
    switch (work->step)
    {
    case 0:
        spawnPos.x = camPos.x - 0x40;
        spawnPos.y = work->bosses[0]->body.bottom - 7;
        work->bosses[1] = Sub_0801B298(work->gs, 0x8E, 0x200, spawnPos.x, spawnPos.y);
        work->step++;
        break;
    case 1:
        if (Sub_0806020C(work->bosses[1]) == 2)
        {
            work->timer = 0;
            work->step++;
        }
        break;
    case 2:
        if (++work->timer > 30)
            return 1;
        break;
    }
    return 0;
}

// 0x08060F98
s32 Sub_08060F98(struct BossEvent60790 *work)
{
    struct EnemySpawn spawn;
    s32 searchPos;
    struct MapRect rect;
    u32 idx;

    Sub_0800B380(work->gs, 0);
    GameState_ClearLockFlags(work->gs, 1);
    Sub_08011A20(work->gs, 1);
    Sub_08060214(work->bosses[0], 1);
    Sub_08060214(work->bosses[1], 1);

    searchPos = 0;
    idx = Sub_08012310(work->gs, 0x53, &searchPos, 0, 0);
    Sub_08012710(work->gs, idx, &spawn);
    rect.left = spawn.x - 8;
    rect.top = spawn.y - 8;

    searchPos = 0;
    idx = Sub_08012310(work->gs, 0x54, &searchPos, 0, 0);
    Sub_08012710(work->gs, idx, &spawn);
    rect.right = spawn.x + 8;
    rect.bottom = spawn.y + 8;

    Sub_0800FE28(work->gs, &rect);
    ENEMY_WORK(work->bosses[0], BossWork60144)->gaugeId = Sub_0807DA10(work->gs, Sub_08012688(0x8E), 0xB4, 0x8C);
    ENEMY_WORK(work->bosses[1], BossWork60144)->gaugeId = Sub_0807DA10(work->gs, Sub_08012688(0x8E), 0x3C, 0x8C);
    Sub_0806763C(work->gs, 0, 0);
    GameFlag_Clear(work->gs, 0x68);
    Sub_080762F8(work->gs, 0x154);
    return 1;
}

// 0x080610CC
s32 Sub_080610CC(struct BossEvent60790 *work)
{
    s16 playerX;
    s16 playerY;
    s16 dx;
    s16 dy;
    struct MapOffset camPos;
    bool32 hitEdge;
    bool32 reached;
    struct Enemy *active;

    dy = 0;
    hitEdge = FALSE;
    reached = FALSE;
    switch (work->step)
    {
    case 0:
    {
        struct BossWork60144 *w[2];
        w[0] = ENEMY_WORK(work->bosses[0], BossWork60144);
        w[1] = ENEMY_WORK(work->bosses[1], BossWork60144);
        if ((work->bosses[0]->gs == NULL || work->bosses[0]->typeId != 0x8E || w[0]->defeated)
         && (work->bosses[1]->gs == NULL || work->bosses[1]->typeId != 0x8E || w[1]->defeated))
            return 1;
        if (work->bosses[0]->gs == NULL || work->bosses[0]->typeId != 0x8E)
        {
            if (!Sub_080561FC(work->bosses[1]))
            {
                work->activeBoss = 1;
                Sub_0806021C(work->bosses[1], 0xB);
                work->step++;
            }
        }
        else if (work->bosses[1]->gs == NULL || work->bosses[1]->typeId != 0x8E)
        {
            if (!Sub_080561FC(work->bosses[0]))
            {
                work->activeBoss = 0;
                Sub_0806021C(work->bosses[0], 0xB);
                work->step++;
            }
        }
        break;
    }
    case 1:
        if (Sub_0806020C(work->bosses[work->activeBoss]) == 3)
        {
            Sub_08017C24(work->gs, 2);
            GameState_SetLockFlags(work->gs, 0xC3);
            Sub_08011A20(work->gs, 0);
            Sub_0800E044(work->gs, &camPos);
            active = work->bosses[work->activeBoss];
            Sub_08011728(work->gs, &playerX, &playerY);
            if (active->pos.x > playerX)
                work->vel.x = 0xA00;
            else
                work->vel.x = -0xA00;
            work->vel.y = 0;
            work->prevPos = camPos;
            work->step++;
        }
        break;
    case 2:
        active = work->bosses[work->activeBoss];
        dx = work->vel.x >> 8;
        hitEdge = Sub_0800E18C(work->gs, &dx, &dy);
        Sub_0800E044(work->gs, &camPos);
        if (hitEdge == TRUE
         || (work->vel.x > 0 && active->pos.x <= camPos.x + 0xB4)
         || (work->vel.x < 0 && active->pos.x >= camPos.x + 0x3C))
        {
            Sub_08060214(active, 2);
            work->step++;
        }
        break;
    case 3:
        if (Sub_0806020C(work->bosses[work->activeBoss]) == 4)
            work->step++;
        break;
    case 4:
        Sub_0800E044(work->gs, &camPos);
        if (work->vel.x > 0)
        {
            if (camPos.x <= work->prevPos.x)
                reached = TRUE;
            else
            {
                dx = -work->vel.x >> 8;
                if (!reached)
                    hitEdge = Sub_0800E18C(work->gs, &dx, &dy);
            }
        }
        else
        {
            if (camPos.x >= work->prevPos.x)
                reached = TRUE;
            else
            {
                dx = -work->vel.x >> 8;
                if (!reached)
                    hitEdge = Sub_0800E18C(work->gs, &dx, &dy);
            }
        }
        if (reached == TRUE || hitEdge == TRUE)
        {
            Sub_08060214(work->bosses[work->activeBoss], 3);
            work->step++;
            break;
        }
        break;
    default:
        Sub_08017C24(work->gs, 0);
        GameState_ClearLockFlags(work->gs, 0xC3);
        Sub_08011A20(work->gs, 1);
        return 1;
    }
    return 0;
}

// 0x08061358
s32 Sub_08061358(struct BossEvent60790 *work)
{
    switch (work->step)
    {
    case 0:
        if ((work->bosses[0]->gs == NULL || work->bosses[0]->typeId != 0x8E)
         && (work->bosses[1]->gs == NULL || work->bosses[1]->typeId != 0x8E))
        {
            Sub_08029DF4(2);
            work->step++;
        }
        break;
    case 1:
        if (Sub_08029E18() == TRUE)
            work->step++;
        break;
    case 2:
    {
        u32 bgm = Sub_0807628C(work->gs);
        Sub_080762F8(work->gs, bgm);
        Sub_0805A318(1);
        GameFlag_Set(work->gs, 0x6C);
        GameFlag_Set(work->gs, 0x68);
        Sub_080622AC(1);
        Sub_0800FCCC(work->gs);
        Sub_0800FE34(work->gs);
        return 0xFFFF;
    }
    }
    return 0;
}

// 0x080613F4
void Sub_080613F4(struct GameState *gs, const struct BossEvent613F4Data *data, const struct MapOffset *pos)
{
    struct BossEvent613F4 *work;

    GameFlag_Clear(gs, 0x6B);
    Sub_080622AC(0);
    work = AllocZeroed(sizeof(struct BossEvent613F4));
    work->gs = gs;
    work->spawnPos = *pos;
    work->data = data;
    Sub_0802FF64(gs, 0);
    Sub_08017780(gs);
    Sub_08017C24(gs, 3);
    Sub_08017C24(gs, 0);
    Sub_0800B380(gs, 1);
    Sub_08010E20(gs);
    Sub_0806763C(gs, 1, 0);
    Task_Create((TaskFunc)Sub_08061470, work, 0x3003);
}

// 0x08061470
void Sub_08061470(struct Task *task, void *arg)
{
    struct BossEvent613F4 *work = arg;
    s16 dx;
    s16 dy;
    struct MapOffset camPos;
    struct MapRect viewRect;
    struct MapOffset playerPos;

    if (GameState_AreTasksStopped(work->gs))
    {
        Free(work);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(work->gs, 0x20) == TRUE)
        return;
    switch (work->state)
    {
    case 0:
        Sub_0800E044(work->gs, &work->prevCam);
        work->state++;
        break;
    case 1:
        Sub_0800E044(work->gs, &camPos);
        if (work->prevCam.x == camPos.x && work->prevCam.y == camPos.y)
        {
            Sub_08010E10(work->gs);
            GameState_SetLockFlags(work->gs, 1);
            GameState_InitStickyLockFlags(work->gs, 1);
            Sub_0806B810(work->gs, work->data->unk8);
            work->state++;
        }
        else
        {
            work->prevCam = camPos;
        }
        break;
    case 2:
        if (!Sub_0806B850())
        {
            GameState_ResetStickyLockFlags(work->gs);
            GameState_SetLockFlags(work->gs, 1);
            work->state++;
        }
        break;
    case 3:
        Sub_0800E014(work->gs, &viewRect);
        Sub_080117BC(work->gs, &playerPos);
        work->boss = Sub_0801B298(work->gs, 0x8E, 0x301, viewRect.right + 0x20, playerPos.y - 7);
        work->state++;
        break;
    case 4:
        Sub_0800E014(work->gs, &viewRect);
        Sub_080117BC(work->gs, &playerPos);
        if (playerPos.x - viewRect.left <= 0x30)
        {
            work->state++;
        }
        else
        {
            dx = 1;
            dy = 0;
            Sub_0800E18C(work->gs, &dx, &dy);
        }
        break;
    case 5:
        if (Sub_0806020C(work->boss) == 2)
            work->state++;
        break;
    case 6:
        Sub_08060214(work->boss, 1);
        ENEMY_WORK(work->boss, BossWork60144)->gaugeId = Sub_0807DA10(work->gs, Sub_08012688(0x8E), 0x78, 0x8C);
        Sub_0800E014(work->gs, &viewRect);
        Sub_0800FE28(work->gs, &viewRect);
        GameState_ClearLockFlags(work->gs, 1);
        Sub_0800B380(work->gs, 0);
        Sub_0806763C(work->gs, 0, 0);
        Sub_080762F8(work->gs, 0x154);
        work->state++;
        break;
    case 7:
        if (work->boss->gs == NULL || work->boss->typeId != 0x8E)
        {
            Sub_0800FE34(work->gs);
            GameFlag_Set(work->gs, 0x6B);
            Sub_080622AC(1);
            Sub_080762F8(work->gs, Sub_0807628C(work->gs));
            work->state++;
        }
        break;
    default:
        Free(work);
        Task_Destroy(task);
        break;
    }
}
