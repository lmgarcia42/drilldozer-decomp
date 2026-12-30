#include "engine_95118.h"

extern void Sub_08010E10(struct GameState *gs);
extern void Sub_08010E20(struct GameState *gs);
extern u32 Sub_08011A50(struct GameState *gs, u32 flags);
extern void Sub_08019084(u32 paletteMask, s32 speed, s32 from, s32 to, u32 color);
extern s32 Sub_08019928(void);
extern u8 Sub_08019B88(void);
extern u16 Sub_08048684(void);
extern void Sub_0804869C(u16 tileNum);
extern s32 Sub_08048AD8(s32 dir);
extern bool32 Sub_0805A158(struct GameState *gs, u32 kind, u8 *delay, u8 *frame, u32 skip);
extern void Sub_0805A318(u32 value);
extern void Sub_0806B810(struct GameState *gs, s32 id);
extern bool32 Sub_0806B864(void);
extern bool32 Sub_08073348(void);

#define OBJ_VRAM0 (VRAM + 0x10000)

extern const u8 gUnk_083CDD74[];
extern const u8 gUnk_083CDE34[];
extern const u8 *const gUnk_083CE544[];
extern const u8 *const gUnk_083CE550[];
extern const s8 gUnk_083CE56C[];

// 0x08095118
u32 Sub_08095118(struct Enemy *enemy, struct LaserBeamWork *work)
{
    work->noTrip = 1;
    if (work->alarmTimer <= 99)
        work->alarmTimer++;
    if (ENEMY_STEP(enemy) != 0 && work->animDone == 1)
        work->hiddenBeam = 1;
    if (work->alarmTimer > 10 && !work->shutterClosed)
    {
        work->shutterMode = 1;
        if (Sub_0805A158(enemy->gs, 0, &work->shutterDelay, &work->shutterFrame, 0) == TRUE)
        {
            work->shutterMode = 0;
            work->shutterClosed = 1;
            Sub_0805A318(0);
        }
    }
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08095A78(enemy, work, 1);
        work->shutterDelay = 0;
        work->shutterFrame = 0;
        work->shutterClosed = 0;
        work->shutterOpened = 0;
        Sub_08029E54(0x13D);
        ENEMY_STEP(enemy)++;
    case 1:
        if (Sub_08019928() > 0 && (work->alarmTimer > 99 || GameFlag_Get(enemy->gs, 0x67) == TRUE))
        {
            ENEMY_STEP(enemy) += 2;
            break;
        }
        if (Sub_08019B88() == 0 || Sub_08019928() == 1)
        {
            if (work->alarmTimer <= 94)
            {
                if (work->flashTimer <= 0)
                {
                    Sub_08019084(0xFFFF1FFF, 1, 0, 5, 0x2E5F);
                    work->flashTimer = 10;
                    ENEMY_STEP(enemy)++;
                }
                else
                {
                    work->flashTimer--;
                }
            }
            else if (work->alarmTimer > 99 || GameFlag_Get(enemy->gs, 0x67) == TRUE)
            {
                ENEMY_STEP(enemy) += 2;
            }
        }
        break;
    case 2:
        if (Sub_08019B88() == 0 || Sub_08019928() == 1)
        {
            if (work->flashTimer <= 0)
            {
                Sub_08019084(0xFFFF1FFF, 1, 5, 0, 0x2E5F);
                work->flashTimer = 10;
                if (work->alarmTimer > 99 || GameFlag_Get(enemy->gs, 0x67) == TRUE)
                    ENEMY_STEP(enemy)++;
                else
                    ENEMY_STEP(enemy)--;
            }
            else
            {
                work->flashTimer--;
            }
        }
        break;
    case 3:
        work->shutterDelay = 0;
        work->shutterFrame = 0;
        ENEMY_STEP(enemy)++;
    case 4:
        if (!work->shutterOpened)
        {
            work->shutterMode = 2;
            if (Sub_0805A158(enemy->gs, 1, &work->shutterDelay, &work->shutterFrame, 0) == TRUE)
            {
                work->shutterMode = 0;
                Sub_0805A318(1);
                work->shutterOpened = 1;
            }
        }
        if (work->shutterOpened && Sub_08019B88() == 0)
        {
            Sub_0802A0B0(0x13D);
            gUnk_02039174.alarmActive = 0;
            work->tripped = 0;
            work->alarmTimer = 0;
            if (GameFlag_Get(enemy->gs, 0x67) == TRUE)
            {
                work->disabled = 1;
                return 0;
            }
            return 2;
        }
        break;
    }
    return 4;
}

// 0x080953B4
void Sub_080953B4(struct Enemy *enemy, struct LaserBeamWork *work)
{
    struct SpriteTemplate tpl = {5, 1, 5};
    u32 tipShape = 8;
    u32 hFlip;
    u32 vFlip;
    s32 i;

    if ((u8)enemy->direction <= 1)
    {
        tpl.shapeSize = 9;
        tipShape = 4;
    }
    hFlip = 0;
    vFlip = 0;
    if ((s8)enemy->direction == 2)
        hFlip = 1;
    else if ((s8)enemy->direction == 0)
        vFlip = 1;
    work->tileNum = Sub_08048684();
    tpl.paletteNum = Sub_08012810(0xA8);
    for (i = 0; i < 8; i++)
    {
        work->segments[i] = (struct SpriteObj *)Sprite_CreateRetry(&tpl, enemy->pos.x, enemy->pos.y, (u8)(enemy->direction + 0x76));
        work->segments[i]->useCamera = 1;
        work->segments[i]->oam.bits.matrixNum = (hFlip << 3) | (vFlip << 4);
        SET_TILE(work->segments[i], work->tileNum);
    }
    tpl.shapeSize = tipShape;
    work->tipSprite = (struct SpriteObj *)Sprite_CreateRetry(&tpl, enemy->pos.x, enemy->pos.y, (u8)(enemy->direction + 0x76));
    work->tipSprite->useCamera = 1;
    work->tipSprite->oam.bits.matrixNum = (hFlip << 3) | (vFlip << 4);
    SET_TILE(work->tipSprite, work->tileNum + 8);
}

// 0x080954D8
void Sub_080954D8(struct Enemy *enemy, struct LaserBeamWork *work)
{
    s32 i;

    for (i = 0; i < 8; i++)
        CLEAR_SPRITE(work->segments[i]);
    CLEAR_SPRITE(work->tipSprite);
    Sub_0804869C(work->tileNum);
}

// 0x08095500
void Sub_08095500(struct Enemy *enemy, struct LaserBeamWork *work)
{
    struct MapOffset probe = enemy->spawnPos;
    s32 dx = 0;
    s32 dy = 0;
    s32 fullSteps;
    s32 hitWall;
    s32 dist;

    switch ((s8)enemy->direction)
    {
    case 0:
        dy = -16;
        break;
    case 1:
        dy = 16;
        break;
    case 2:
        dx = -16;
        break;
    case 3:
        dx = 16;
        break;
    }
    fullSteps = 0;
    hitWall = 0;
    for (dist = 0; dist < 240; dist += 16)
    {
        probe.x += dx;
        probe.y += dy;
        if (Sub_0800CFC4(enemy->gs, &probe) == TRUE)
        {
            probe.x -= dx;
            probe.y -= dy;
            hitWall++;
            break;
        }
        fullSteps++;
    }
    work->beamLength = fullSteps * 2 + hitWall;
    switch ((s8)enemy->direction)
    {
    case 0:
        Sub_08012B84(&enemy->body, enemy->spawnPos.x - 1, enemy->spawnPos.y - work->beamLength * 8, enemy->spawnPos.x + 1, enemy->spawnPos.y);
        work->tipSprite->x = enemy->spawnPos.x;
        work->tipSprite->y = enemy->spawnPos.y - 7;
        break;
    case 1:
        Sub_08012B84(&enemy->body, enemy->spawnPos.x - 1, enemy->spawnPos.y, enemy->spawnPos.x + 1, enemy->spawnPos.y + work->beamLength * 8);
        work->tipSprite->x = enemy->spawnPos.x;
        work->tipSprite->y = enemy->spawnPos.y + 7;
        break;
    case 2:
        Sub_08012B84(&enemy->body, enemy->spawnPos.x - work->beamLength * 8, enemy->spawnPos.y - 1, enemy->spawnPos.x, enemy->spawnPos.y + 1);
        work->tipSprite->x = enemy->spawnPos.x - 7;
        work->tipSprite->y = enemy->spawnPos.y;
        break;
    case 3:
        Sub_08012B84(&enemy->body, enemy->spawnPos.x, enemy->spawnPos.y - 1, enemy->spawnPos.x + work->beamLength * 8, enemy->spawnPos.y + 1);
        work->tipSprite->x = enemy->spawnPos.x + 7;
        work->tipSprite->y = enemy->spawnPos.y;
        break;
    }
    enemy->hitRect = enemy->body;
    enemy->drillRect = enemy->body;
}

// 0x080956E0
void Sub_080956E0(struct Enemy *enemy, struct LaserBeamWork *work)
{
    s32 i;
    s32 n;
    s32 x;
    s32 y;
    s32 dx;
    s32 dy;

    Sub_08095500(enemy, work);
    for (i = 0; i < 8; i++)
        work->segments[i]->hidden = FALSE;
    work->tipSprite->hidden = FALSE;
    n = 1;
    for (i = 0; i < 8; i++)
    {
        if (n * 4 < work->beamLength)
        {
            work->segments[i]->oam.bits.tileNum = work->tileNum;
            n++;
        }
        else
        {
            work->segments[i]->oam.bits.tileNum = work->tileNum + 4;
            break;
        }
    }
    for (i++; i < 8; i++)
        work->segments[i]->hidden = TRUE;
    dx = 0;
    dy = 0;
    switch ((s8)enemy->direction)
    {
    case 0:
    default:
        x = enemy->spawnPos.x;
        y = enemy->spawnPos.y - 16;
        dy = -32;
        break;
    case 1:
        x = enemy->spawnPos.x;
        y = enemy->spawnPos.y + 16;
        dy = 32;
        break;
    case 2:
        x = enemy->spawnPos.x - 16;
        y = enemy->spawnPos.y;
        dx = -32;
        break;
    case 3:
        x = enemy->spawnPos.x + 16;
        y = enemy->spawnPos.y;
        dx = 32;
        break;
    }
    for (i = 0; i < 8; i++)
    {
        work->segments[i]->x = x + dx * i;
        work->segments[i]->y = y + dy * i;
    }
    if (work->hiddenBeam)
    {
        for (i = 0; i < 8; i++)
            work->segments[i]->hidden = TRUE;
    }
    else if (work->blinkOff)
    {
        for (i = 0; i < 8; i++)
            work->segments[i]->hidden = TRUE;
    }
    else
    {
        for (i = 0; i < 8; i++)
        {
            struct MapRect rect;

            Sub_08012B84(&rect, work->segments[i]->x - 16, work->segments[i]->y - 16, work->segments[i]->x + 16, work->segments[i]->y + 16);
            if (!Sub_0800DDD4(enemy->gs, &rect))
                work->segments[i]->hidden = TRUE;
        }
    }
    if (work->segments[0]->hidden == TRUE || ENEMY_ANIM(enemy) != 0)
        work->tipSprite->hidden = TRUE;
}

// 0x080958B8
u32 Sub_080958B8(struct Enemy *enemy, struct LaserBeamWork *work, u32 forceRefresh)
{
    u32 finished = 0;

    if (ENEMY_TIMER(enemy) == 0 || forceRefresh == 1)
    {
        u32 tileA = gUnk_083CE544[ENEMY_ANIM(enemy)][ENEMY_ANIM_STEP(enemy)];
        u32 tileB = gUnk_083CE550[ENEMY_ANIM(enemy)][work->tipAnimStep];
        const u8 *gfx;
        const u8 *tipGfx;
        s32 i;
        s32 rem;

        if (forceRefresh == 0)
            ENEMY_TIMER(enemy) = 2;
        if ((u8)enemy->direction <= 1)
        {
            gfx = gUnk_083CDE34;
            tipGfx = gfx + 0x100;
        }
        else
        {
            gfx = gUnk_083CDD74;
            tipGfx = gfx + 0x180;
        }
        for (i = 0; i < 4; i++)
            Dma_RequestCopy(gfx + tileA * 32, (void *)(OBJ_VRAM0 + (work->tileNum + i) * 32), 0x20, 1);
        rem = Mod(work->beamLength, 4);
        Dma_RequestFill(0, (void *)(OBJ_VRAM0 + (work->tileNum + 4) * 32), 0x80, 1);
        for (i = 0; i < rem - 1; i++)
        {
            s32 tile = i + 4;

            Dma_RequestCopy(gfx + tileA * 32, (void *)(OBJ_VRAM0 + (tile + work->tileNum) * 32), 0x20, 1);
        }
        if (rem > 0)
        {
            s32 tile = rem + 3;

            Dma_RequestCopy(gfx + tileB * 32, (void *)(OBJ_VRAM0 + (tile + work->tileNum) * 32), 0x20, 1);
        }
        else
            Dma_RequestCopy(gfx + tileB * 32, (void *)(OBJ_VRAM0 + (work->tileNum + 7) * 32), 0x20, 1);
        Dma_RequestCopy(tipGfx, (void *)(OBJ_VRAM0 + (work->tileNum + 8) * 32), 0x40, 1);
    }
    else if (forceRefresh == 0)
    {
        if (--ENEMY_TIMER(enemy) == 0)
        {
            ENEMY_ANIM_STEP(enemy)++;
            work->tipAnimStep++;
            if (gUnk_083CE544[ENEMY_ANIM(enemy)][ENEMY_ANIM_STEP(enemy)] == 0xFF)
            {
                ENEMY_ANIM_STEP(enemy) = 0;
                finished = 1;
            }
            if (gUnk_083CE550[ENEMY_ANIM(enemy)][work->tipAnimStep] == 0xFF)
                work->tipAnimStep = 0;
        }
    }
    return finished;
}

// 0x08095A78
void Sub_08095A78(struct Enemy *enemy, struct LaserBeamWork *work, u32 anim)
{
    ENEMY_TIMER(enemy) = 0;
    ENEMY_ANIM(enemy) = anim;
    ENEMY_ANIM_STEP(enemy) = 0;
    work->tipAnimStep = 0;
}

// 0x08095A90
void Sub_08095A90(struct Enemy *enemy, u32 phase)
{
    ENEMY_PHASE(enemy) = phase;
    ENEMY_STEP(enemy) = 0;
    ENEMY_COUNT2(enemy) = 0;
}

// 0x08095AA4
void Sub_08095AA4(struct GameState *gs)
{
    if (GameState_GetMap(gs) == 0x8F && Sub_0800B6CC(gs, 0x13, 2) == 0 && Sub_08011A50(gs, 1) != 0)
        gUnk_02039178 = 1;
}

// 0x08095ADC
void Sub_08095ADC(struct GameState *gs)
{
    struct AlarmCutsceneTask *task;

    if (Sub_0800B6CC(gs, 0x13, 2) != 0 || Sub_08011A50(gs, 1) == 0)
    {
        gUnk_02039178 = 0;
        return;
    }
    if (gUnk_02039178 == 1)
        gUnk_02039178 = 0;
    task = AllocZeroed(sizeof(struct AlarmCutsceneTask));
    task->gs = gs;
    if (gUnk_02039178 == 0)
    {
        Task_Create(Sub_08095B5C, task, 0x1801);
    }
    else
    {
        Sub_08010E20(gs);
        Task_Create(Sub_08095BC8, task, 0x1801);
    }
}

// 0x08095B5C
void Sub_08095B5C(struct Task *task, void *arg)
{
    struct AlarmCutsceneTask *data = arg;

    if (GameState_AreTasksStopped(data->gs) == TRUE)
    {
        gUnk_02039178 = 0;
        Free(data);
        Task_Destroy(task);
        return;
    }
    if (GameState_IsPlaying(data->gs) && gUnk_02039178 == 1 && Sub_08019B88() == 1 && Sub_08073348() == TRUE)
    {
        gUnk_02039178 = 2;
        Free(data);
        Task_Destroy(task);
    }
}

// 0x08095BC8
void Sub_08095BC8(struct Task *task, void *arg)
{
    struct AlarmCutsceneTask *data = arg;

    if (GameState_AreTasksStopped(data->gs) == TRUE)
    {
        gUnk_02039178 = 0;
        Free(data);
        Task_Destroy(task);
        return;
    }
    if (!GameState_IsPlaying(data->gs))
        return;
    switch (data->state)
    {
    case 0:
        GameState_SetLockFlags(data->gs, 0xFFFF);
        Sub_0806B810(data->gs, 0xD);
        data->state++;
        break;
    case 1:
        if (!Sub_0806B864())
        {
            GameState_ClearLockFlags(data->gs, 0xFFFF);
            Sub_0800B6CC(data->gs, 0x13, 0);
            gUnk_02039178 = 0;
            Sub_08010E10(data->gs);
            Free(data);
            Task_Destroy(task);
        }
        break;
    }
}

// 0x08095C64
s32 Sub_08095C64(struct GameState *gs, s32 x, s32 y)
{
    switch (Sub_0800F908(gs, x, y))
    {
    case 0x93:
        return 0;
    case 0x94:
        return 1;
    case 0x95:
        return 3;
    case 0x96:
        return 2;
    case 0x97:
        return 4;
    case 0x98:
        return 5;
    case 0x99:
        return 6;
    case 0x9A:
        return 7;
    case 0x9B:
        return 8;
    case 0x9C:
        return 9;
    case 0x9D:
        return 10;
    case 0x9E:
        return 11;
    case 0x9F:
        return 12;
    case 0xA0:
        return 13;
    case 0xA1:
        return 14;
    case 0xA2:
        return 15;
    case 0xA3:
        return 16;
    case 0xA4:
        return 17;
    case 0xA5:
        return 18;
    case 0xA6:
        return 19;
    default:
        return 20;
    }
}

// 0x08095D34
s32 Sub_08095D34(s32 railType)
{
    return gUnk_083CE56C[railType];
}

// 0x08095D44
s32 Sub_08095D44(struct GameState *gs, s32 x, s32 y)
{
    s32 railType = Sub_08095C64(gs, x, y);

    if (railType == 20)
        return -1;
    return Sub_08095D34(railType);
}

// 0x08095D5C
bool32 Sub_08095D5C(struct GameState *gs, s16 x, s16 y)
{
    switch (Sub_0800F908(gs, x, y))
    {
    case 0x93:
    case 0x94:
    case 0x95:
    case 0x96:
        return TRUE;
    default:
        return FALSE;
    }
}

// 0x08095D80
void Sub_08095D80(u32 dir, struct EnemyVec *vec, s32 speed)
{
    vec->x.part.pixel = 0;
    vec->y.part.pixel = 0;
    switch (dir)
    {
    case 0:
    case 1:
        vec->x.fixed = 0;
        vec->y.fixed += speed;
        if (vec->y.part.pixel > 0 && dir == 0)
            vec->y.part.pixel *= -1;
        break;
    case 2:
    case 3:
        vec->x.fixed += speed;
        vec->y.fixed = 0;
        if (vec->x.part.pixel > 0 && dir == 2)
            vec->x.part.pixel *= -1;
        break;
    case 4:
        vec->x.fixed += speed;
        vec->y.fixed += speed;
        if (vec->x.part.pixel > 0)
            vec->x.part.pixel *= -1;
        if (vec->y.part.pixel > 0)
            vec->y.part.pixel *= -1;
        break;
    case 5:
        vec->x.fixed += speed;
        vec->y.fixed += speed;
        if (vec->y.part.pixel > 0)
            vec->y.part.pixel *= -1;
        break;
    case 6:
        vec->x.fixed += speed;
        vec->y.fixed += speed;
        if (vec->x.part.pixel > 0)
            vec->x.part.pixel *= -1;
        break;
    case 7:
        vec->x.fixed += speed;
        vec->y.fixed += speed;
        break;
    default:
        vec->x.fixed = 0;
        vec->y.fixed = 0;
        break;
    }
}

// 0x08095E54
s32 Sub_08095E54(s32 dir)
{
    return Sub_08048AD8(dir);
}
