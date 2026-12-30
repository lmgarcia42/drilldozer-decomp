#include "engine_94304.h"

extern void Sub_0800E278(struct GameState *gs, struct MapOffset *out);
extern void Sub_0800FCE4(struct GameState *gs, struct MapRect *out);
extern void Sub_0800FCF0(struct GameState *gs, struct MapRect *out);
extern u32 Sub_08011A50(struct GameState *gs, u32 flags);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_08019D9C(u16 index, u32 count, u32 coeff, u16 color);
extern void Sub_0802FBC8(struct GameState *gs, struct EnemyVec *out);
extern bool32 Sub_0805A158(struct GameState *gs, u8 kind, u8 *delay, u8 *frame, u32 skip);
extern void Sub_0805A260(struct GameState *gs, u8 kind);
extern s32 Sub_0805A324(void);
extern void Sub_080953B4(struct Enemy *enemy, struct LaserBeamWork *work);
extern void Sub_080954D8(struct Enemy *enemy, struct LaserBeamWork *work);
extern void Sub_080956E0(struct Enemy *enemy, struct LaserBeamWork *work);
extern bool32 Sub_080958B8(struct Enemy *enemy, struct LaserBeamWork *work, u32 force);
extern void Sub_08095A78(struct Enemy *enemy, struct LaserBeamWork *work, u32 anim);
extern void Sub_08095A90(struct Enemy *enemy, u32 phase);
extern void Sub_08095AA4(struct GameState *gs);
extern s8 Sub_08095D44(struct GameState *gs, s16 x, s16 y);
extern bool32 Sub_08095D5C(struct GameState *gs, s16 x, s16 y);
extern s8 Sub_08095E54(s32 dir);
extern s32 Sub_080962CC(struct Enemy *enemy, s8 *railDir, s32 speed);

extern s16 gUnk_03005704;
extern const struct EnemyClass gUnk_08233554;
extern const struct LaserPaletteEntry gUnk_083CDD68[];
extern const struct AnimCmd *const gUnk_083CE384[][4];
extern const struct LaserPatternStep *const gUnk_083CE4E4[];
extern const LaserEmitterStateFunc gUnk_083CE50C[];
extern const LaserBeamStateFunc gUnk_083CE55C[];

// 0x08094304
s16 Sub_08094304(struct HazardBgTask *data)
{
    struct MapRect bounds;
    struct MapRect view;
    struct MapOffset shake;
    s16 y;

    Sub_0800FCE4(data->gs, &bounds);
    Sub_0800E014(data->gs, &view);
    if (data->mode == 0)
        y = (data->scrollY >> 4) + view.top;
    else
        y = (data->scrollY >> 4) - (bounds.bottom - view.bottom);
    Sub_0800E278(data->gs, &shake);
    if (data->state == 8)
    {
        Bg_ChangeX(3, shake.x << 8, 1);
        data->bgXDelta += shake.x;
    }
    y += shake.y;
    gUnk_03005704 = y << 4;
    return y << 4;
}

// 0x0809438C
bool32 Sub_0809438C(struct HazardBgTask *data)
{
    struct MapRect playerRect;
    struct EnemyVec vel;
    struct MapRect view;
    struct MapRect hazardRect;
    s16 y;

    Sub_0802E57C(data->gs, &playerRect);
    Sub_0802FBC8(data->gs, &vel);
    playerRect.top -= vel.y.part.pixel;
    playerRect.bottom -= vel.y.part.pixel;
    y = Sub_08094304(data) >> 4;
    Sub_0800E014(data->gs, &view);
    if (data->mode == 0)
        Sub_08012B84(&hazardRect, 0, 0, 240, -y + view.top + 68);
    else
        Sub_08012B84(&hazardRect, 0, view.bottom - y - 46, 240, view.bottom);
    return Sub_08012D78(&playerRect, &hazardRect);
}

// 0x08094428
bool32 Sub_08094428(struct HazardBgTask *data, u32 unused)
{
    s32 pos = 0;

    if (Sub_08012310(data->gs, 0x55, &pos, 1, 1) != 0xFF)
    {
        GameFlag_Set(data->gs, 1);
        return TRUE;
    }
    return FALSE;
}

// 0x0809445C
bool32 Sub_0809445C(struct HazardBgTask *data)
{
    struct EnemySpawn spawn;
    s32 pos = 0;
    struct MapOffset playerPos;
    u32 idx;

    idx = Sub_08012310(data->gs, 0x94, &pos, 0xFF, 0);
    if (idx != 0xFF)
    {
        Sub_08012710(data->gs, idx, &spawn);
        Sub_080117BC(data->gs, &playerPos);
        if (spawn.y < playerPos.y)
        {
            data->scrollY = 0x80;
            data->state = 5;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x080944B8
void Sub_080944B8(struct SpriteObj **spritePtr)
{
    if (*spritePtr != NULL)
    {
        Sub_080066B8((*spritePtr)->tileNum, (*spritePtr)->tileCount);
        CLEAR_SPRITE(*spritePtr);
        *spritePtr = NULL;
    }
}

// 0x080944DC
void Sub_080944DC(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct LaserEmitterWork *work = ENEMY_WORK(enemy, LaserEmitterWork);
    u32 zero = 0;
    struct Enemy *beam;

    CpuSet(&zero, &gUnk_02039174, CPU_SET_SRC_FIXED | CPU_SET_32BIT | (sizeof(gUnk_02039174) / 4));
    enemy->direction = spawn->param >> 8;
    work->patternId = spawn->param;
    work->railDir = Sub_08095D44(enemy->gs, enemy->pos.x, enemy->pos.y);
    work->unk17 = Sub_0801C0E4(enemy);
    Sub_080949A4(enemy, work);
    Sub_08094B70(enemy, work, gUnk_083CE4E4[work->patternId], 1, work->railDir);
    beam = Sub_0801B358(&gUnk_08233554, enemy->gs, 0x121, (u16)enemy->direction, enemy->spawnPos.x, enemy->spawnPos.y, 0xA8);
    beam->parent = enemy;
    Sub_080948A4(enemy, work);
    ENEMY_WORK(enemy, LaserEmitterWork)->sprite->hidden = TRUE;
    if (GameFlag_Get(enemy->gs, 0x67) == TRUE)
    {
        Sub_0809496C(enemy, work, 3);
        Sub_08094990(enemy, 3);
    }
}

// 0x080945AC
void Sub_080945AC(struct Enemy *enemy)
{
    struct LaserEmitterWork *work = ENEMY_WORK(enemy, LaserEmitterWork);
    u32 nextPhase;

    enemy->prevPos = enemy->pos;
    if (ENEMY_PHASE(enemy) != 3 && GameFlag_Get(enemy->gs, 0x67) == TRUE)
    {
        Sub_0809496C(enemy, work, 1);
        Sub_08094990(enemy, 3);
        Sub_08029E54(0x33);
    }
    nextPhase = gUnk_083CE50C[ENEMY_PHASE(enemy)](enemy, work);
    if (nextPhase == 5)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    if (nextPhase != 4)
        Sub_08094990(enemy, nextPhase);
    if (Sub_0801B5E0(enemy) == 1)
    {
        if (work->sprite == NULL)
            Sub_080948A4(enemy, work);
        work->sprite->hidden = FALSE;
    }
    else if (work->sprite != NULL)
    {
        work->sprite->hidden = TRUE;
    }
    Sub_08094CC0(enemy, work, 0);
    Sub_080948CC(enemy, work);
    Sub_08094904(enemy, work, 0);
}

// 0x08094664
void Sub_08094664(struct Enemy *enemy)
{
    struct LaserEmitterWork *work = ENEMY_WORK(enemy, LaserEmitterWork);

    if (ENEMY_WORK(enemy, LaserEmitterWork)->sprite != NULL)
        Sub_080948C0(enemy, work);
}

// 0x0809467C
void Sub_0809467C(struct Enemy *enemy)
{
    struct LaserEmitterWork *work = ENEMY_WORK(enemy, LaserEmitterWork);

    if (ENEMY_WORK(enemy, LaserEmitterWork)->sprite != NULL)
    {
        work->savedHidden = ENEMY_WORK(enemy, LaserEmitterWork)->sprite->hidden;
        Sub_0801BF48(&ENEMY_WORK(enemy, LaserEmitterWork)->animState, ENEMY_WORK(enemy, LaserEmitterWork)->sprite);
        Sub_080948C0(enemy, work);
    }
}

// 0x080946A8
void Sub_080946A8(struct Enemy *enemy)
{
    struct LaserEmitterWork *work = ENEMY_WORK(enemy, LaserEmitterWork);

    if (ENEMY_WORK(enemy, LaserEmitterWork)->sprite != NULL)
    {
        Sub_080948A4(enemy, work);
        Sub_0801BF58(&ENEMY_WORK(enemy, LaserEmitterWork)->animState, ENEMY_WORK(enemy, LaserEmitterWork)->sprite);
        Sub_08094904(enemy, work, 1);
        Sub_080948CC(enemy, work);
        ENEMY_WORK(enemy, LaserEmitterWork)->sprite->hidden = work->savedHidden;
    }
    Sub_08094CC0(enemy, work, 1);
}

// 0x080946F0
u32 Sub_080946F0(struct Enemy *enemy, struct LaserEmitterWork *work)
{
    const struct LaserPatternStep *steps = gUnk_083CE4E4[work->patternId];
    u32 reason = 0;
    s32 prevDir;
    s32 speed;

    if (gUnk_02039174.alarmActive)
        return 1;
    prevDir = work->railDir;
    speed = steps[work->stepIndex].speed << 8;
    work->travelDist.fixed += speed;
    switch (Sub_080962CC(enemy, &work->railDir, speed))
    {
    case 1:
    case 2:
        reason = 3;
        break;
    default:
        if (work->travelDist.part.pixel >= steps[work->stepIndex].dist && steps[work->stepIndex].dist != 0)
        {
            Sub_0801CECC(enemy);
            reason = 2;
        }
        break;
    }
    if (reason != 0)
    {
        work->stepIndex++;
        if (steps[work->stepIndex].dist == 0xFF)
            work->stepIndex = 0;
        Sub_08094B70(enemy, work, steps, reason, prevDir);
    }
    else if (steps[work->stepIndex].mode == 1 && work->alerted == 0)
    {
        s32 targetDir = Sub_08094C10(enemy, work);

        if (targetDir != -1)
        {
            work->alerted++;
            work->railDir = targetDir;
            work->travelDist.fixed = 0;
        }
    }
    return 4;
}

// 0x080947DC
u32 Sub_080947DC(struct Enemy *enemy, struct LaserEmitterWork *work)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0809496C(enemy, work, 1);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (work->sprite->anim.event == ANIM_EVENT_END)
        {
            if (GameFlag_Get(enemy->gs, 0x67) == TRUE)
            {
                Sub_0809496C(enemy, work, 1);
                return 3;
            }
            return 2;
        }
        break;
    }
    return 4;
}

// 0x08094834
u32 Sub_08094834(struct Enemy *enemy, struct LaserEmitterWork *work)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        if (!gUnk_02039174.alarmActive)
        {
            Sub_0809496C(enemy, work, 2);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 1:
        if (work->sprite->anim.event == ANIM_EVENT_END)
        {
            Sub_0809496C(enemy, work, 0);
            return 0;
        }
        break;
    }
    return 4;
}

// 0x0809488C
u32 Sub_0809488C(struct Enemy *enemy, struct LaserEmitterWork *work)
{
    if (ENEMY_STEP(enemy) == 0)
        ENEMY_STEP(enemy) = 1;
    return 4;
}

// 0x080948A4
void Sub_080948A4(struct Enemy *enemy, struct LaserEmitterWork *work)
{
    work->sprite = Sub_0801AF20(enemy, 1);
    work->sprite->priority = enemy->direction + 0x75;
}

// 0x080948C0
void Sub_080948C0(struct Enemy *enemy, struct LaserEmitterWork *work)
{
    Sub_0801B064(work->sprite);
}

// 0x080948CC
void Sub_080948CC(struct Enemy *enemy, struct LaserEmitterWork *work)
{
    if (work->sprite != NULL)
    {
        work->sprite->x = enemy->pos.x;
        work->sprite->y = enemy->pos.y;
    }
    Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
    ENEMY_SYNC_RECTS(enemy);
}

// 0x08094904
void Sub_08094904(struct Enemy *enemy, struct LaserEmitterWork *work, u32 applyFrame)
{
    if (work->sprite != NULL)
    {
        if (applyFrame == 0)
        {
            if (work->sprite->anim.event != ANIM_EVENT_END)
                SpriteAnim_Update(work->sprite, gUnk_083CE384[enemy->direction][ENEMY_ANIM(enemy)]);
        }
        else
        {
            SpriteAnim_ApplyFrame(work->sprite, gUnk_083CE384[enemy->direction][ENEMY_ANIM(enemy)]);
        }
    }
}

// 0x0809496C
void Sub_0809496C(struct Enemy *enemy, struct LaserEmitterWork *work, u32 anim)
{
    if (ENEMY_ANIM(enemy) != anim)
    {
        if (work->sprite != NULL)
            SpriteAnim_Start(work->sprite, 0, 0);
        ENEMY_ANIM(enemy) = anim;
    }
}

// 0x08094990
void Sub_08094990(struct Enemy *enemy, u32 phase)
{
    ENEMY_PHASE(enemy) = phase;
    ENEMY_STEP(enemy) = 0;
    ENEMY_COUNT2(enemy) = 0;
}

// 0x080949A4
void Sub_080949A4(struct Enemy *enemy, struct LaserEmitterWork *work)
{
    struct MapOffset scanPos = enemy->pos;
    struct MapRect roomRect;

    Sub_0800FCF0(enemy->gs, &roomRect);
    switch (work->railDir)
    {
    case 0:
        for (scanPos.y -= 16; scanPos.y >= 0; scanPos.y -= 16)
        {
            if (Sub_08095D5C(enemy->gs, scanPos.x, scanPos.y) == TRUE)
                break;
        }
        work->detectRect.top = scanPos.y;
        work->detectRect.bottom = enemy->pos.y;
        break;
    case 1:
        for (scanPos.y += 16; scanPos.y <= roomRect.bottom; scanPos.y += 16)
        {
            if (Sub_08095D5C(enemy->gs, scanPos.x, scanPos.y) == TRUE)
                break;
        }
        work->detectRect.top = enemy->pos.y;
        work->detectRect.bottom = scanPos.y;
        break;
    case 2:
        for (scanPos.x -= 16; scanPos.x >= 0; scanPos.x -= 16)
        {
            if (Sub_08095D5C(enemy->gs, scanPos.x, scanPos.y) == TRUE)
                break;
        }
        work->detectRect.left = scanPos.x;
        work->detectRect.right = enemy->pos.x;
        break;
    case 3:
        for (scanPos.x += 16; scanPos.x <= roomRect.right; scanPos.x += 16)
        {
            if (Sub_08095D5C(enemy->gs, scanPos.x, scanPos.y) == TRUE)
                break;
        }
        work->detectRect.left = enemy->pos.x;
        work->detectRect.right = scanPos.x;
        break;
    }
    switch (enemy->direction)
    {
    case 2:
        work->detectRect.left = enemy->pos.x - 240;
        work->detectRect.right = enemy->pos.x;
        break;
    case 3:
        work->detectRect.right = enemy->pos.x + 240;
        work->detectRect.left = enemy->pos.x;
        break;
    case 0:
        work->detectRect.top = enemy->pos.y - 240;
        work->detectRect.bottom = enemy->pos.y;
        break;
    case 1:
        work->detectRect.bottom = enemy->pos.y + 240;
        work->detectRect.top = enemy->pos.y;
        break;
    }
}

// 0x08094B70
void Sub_08094B70(struct Enemy *enemy, struct LaserEmitterWork *work, const struct LaserPatternStep *steps, s32 reason, s32 prevDir)
{
    s32 dir;

    enemy->speed.x.fixed = 0;
    enemy->speed.y.fixed = 0;
    Sub_0801CECC(enemy);
    work->travelDist.fixed = 0;
    work->alerted = 0;
    switch (steps[work->stepIndex].mode)
    {
    case 0:
    default:
        if (reason == 2)
            work->railDir = Sub_08095E54(prevDir);
        break;
    case 1:
        switch (reason)
        {
        case 2:
            dir = Sub_08094C10(enemy, work);
            if (dir != -1)
                work->railDir = dir;
            else
                work->railDir = Sub_08095E54(prevDir);
            break;
        case 1:
        case 3:
            dir = Sub_08094C10(enemy, work);
            if (dir != -1)
                work->alerted++;
            break;
        }
        break;
    case 2:
        if (reason == 2 && (Random() & 1))
            work->railDir = Sub_08095E54(prevDir);
        break;
    }
}

// 0x08094C10
s32 Sub_08094C10(struct Enemy *enemy, struct LaserEmitterWork *work)
{
    struct MapOffset playerPos;

    if (Sub_08011A50(enemy->gs, 2))
        return -1;
    Sub_0801174C(enemy->gs, &playerPos.x, &playerPos.y);
    if (!Sub_08012D40(&work->detectRect, &playerPos))
        return -1;
    switch ((s8)enemy->direction)
    {
    case 0:
    case 1:
        if (enemy->pos.x < playerPos.x)
            return 3;
        return 2;
    default:
        if (enemy->pos.y < playerPos.y)
            return 1;
        return 0;
    }
}

// 0x08094C88
bool32 Sub_08094C88(struct Enemy *enemy, struct LaserEmitterWork *work)
{
    if (gUnk_02039174.fadeOwner)
        return FALSE;
    gUnk_02039174.fadeOwner = 1;
    work->isFadeOwner = 1;
    work->fadeDir = 1;
    work->palSlot = Sub_0801C0E4(enemy);
    return TRUE;
}

// 0x08094CC0
void Sub_08094CC0(struct Enemy *enemy, struct LaserEmitterWork *work, u32 refreshOnly)
{
    u32 i;

    if (work->isFadeOwner == 0)
    {
        if (refreshOnly == 1)
            return;
        if (refreshOnly == 0 && !Sub_08094C88(enemy, work))
            return;
    }
    if (refreshOnly == 0)
    {
        if (work->fadeDir == 0)
        {
            if (gUnk_02039174.alarmActive)
                return;
            work->fadeDir = 1;
        }
        if (work->fadeDelay > 0)
        {
            work->fadeDelay--;
            return;
        }
        work->fadeDelay = 0;
        work->fadeCoeff += work->fadeDir;
        if (work->fadeCoeff > 15)
        {
            work->fadeCoeff = 16;
            work->fadeDir = -1;
        }
        else if (work->fadeCoeff <= 0)
        {
            work->fadeCoeff = 0;
            if (!gUnk_02039174.alarmActive)
                work->fadeDir = 1;
            else
                work->fadeDir = 0;
        }
    }
    for (i = 0; i < 3; i++)
        Sub_08019D9C((work->palSlot << 4) + 0x100 + gUnk_083CDD68[i].offset, 1, (u8)work->fadeCoeff, gUnk_083CDD68[i].color);
}

// 0x08094D80
void Sub_08094D80(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct LaserBeamWork *work = ENEMY_WORK(enemy, LaserBeamWork);

    if (GameFlag_Get(enemy->gs, 0x67) == TRUE)
    {
        ENEMY_WORK(enemy, LaserBeamWork)->disabled = 1;
        ENEMY_WORK(enemy, LaserBeamWork)->hiddenBeam = 1;
        Sub_08095A90(enemy, 0);
    }
    enemy->direction = spawn->param;
    Sub_080953B4(enemy, work);
    Sub_080956E0(enemy, work);
    Sub_080958B8(enemy, work, 0);
}

// 0x08094DD8
void Sub_08094DD8(struct Enemy *enemy)
{
    struct LaserBeamWork *work = ENEMY_WORK(enemy, LaserBeamWork);
    u32 nextPhase;

    if (!ENEMY_WORK(enemy, LaserBeamWork)->disabled && ENEMY_PHASE(enemy) != 3 && GameFlag_Get(enemy->gs, 0x67) == TRUE)
    {
        ENEMY_WORK(enemy, LaserBeamWork)->disabled = 1;
        Sub_08095A90(enemy, 1);
    }
    else if (gUnk_02039174.alarmActive && !work->tripped && !work->standby)
    {
        Sub_08095A90(enemy, 1);
    }
    nextPhase = gUnk_083CE55C[ENEMY_PHASE(enemy)](enemy, work);
    if (nextPhase == 5)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    if (nextPhase != 4)
        Sub_08095A90(enemy, nextPhase);
    if ((u8)enemy->direction <= 1)
        enemy->spawnPos.x = enemy->parent->pos.x;
    else
        enemy->spawnPos.y = enemy->parent->pos.y;
    if (work->blinkOff)
    {
        work->blinkOff ^= 1;
    }
    else if (++work->blinkTimer > 1)
    {
        work->blinkOff ^= 1;
        work->blinkTimer = 0;
    }
    Sub_080956E0(enemy, work);
    work->animDone = Sub_080958B8(enemy, work, 0);
}

// 0x08094EFC
u32 Sub_08094EFC(struct Enemy *enemy, struct EnemyHit *hit)
{
    if (!ENEMY_WORK(enemy, LaserBeamWork)->disabled
     && !gUnk_02039174.alarmActive
     && !ENEMY_WORK(enemy, LaserBeamWork)->noTrip
     && !Sub_08011A50(enemy->gs, 2))
    {
        ENEMY_WORK(enemy, LaserBeamWork)->tripped = 1;
        Sub_08095A90(enemy, 3);
        gUnk_02039174.alarmActive = 1;
        Sub_08095AA4(enemy->gs);
    }
    return 0;
}

// 0x08094F58
void Sub_08094F58(struct Enemy *enemy)
{
    Sub_080954D8(enemy, ENEMY_WORK(enemy, LaserBeamWork));
    Sub_0802A0B0(0x13D);
}

// 0x08094F70
void Sub_08094F70(struct Enemy *enemy)
{
    Sub_080954D8(enemy, ENEMY_WORK(enemy, LaserBeamWork));
}

// 0x08094F80
void Sub_08094F80(struct Enemy *enemy)
{
    struct LaserBeamWork *work = ENEMY_WORK(enemy, LaserBeamWork);

    Sub_080953B4(enemy, work);
    Sub_080956E0(enemy, work);
    Sub_080958B8(enemy, work, 1);
    if (ENEMY_WORK(enemy, LaserBeamWork)->shutterMode == 1)
    {
        Sub_0805A158(enemy->gs, 0, &ENEMY_WORK(enemy, LaserBeamWork)->shutterDelay, &ENEMY_WORK(enemy, LaserBeamWork)->shutterFrame, 1);
    }
    else if (ENEMY_WORK(enemy, LaserBeamWork)->shutterMode == 2)
    {
        Sub_0805A158(enemy->gs, 1, &ENEMY_WORK(enemy, LaserBeamWork)->shutterDelay, &ENEMY_WORK(enemy, LaserBeamWork)->shutterFrame, 1);
    }
    else if (!Sub_0805A324())
    {
        Sub_0805A260(enemy->gs, 0);
    }
    if (work->tripped && gUnk_02039174.alarmActive)
        Sub_08029E54(0x13D);
}

// 0x0809501C
u32 Sub_0809501C(struct Enemy *enemy, struct LaserBeamWork *work)
{
    return 4;
}

// 0x08095020
u32 Sub_08095020(struct Enemy *enemy, struct LaserBeamWork *work)
{
    work->standby = 1;
    work->noTrip = 1;
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08095A78(enemy, work, 1);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (work->animDone == 1)
        {
            work->hiddenBeam = 1;
            if (GameFlag_Get(enemy->gs, 0x67) == TRUE)
                return 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        if (!gUnk_02039174.alarmActive)
        {
            work->standby = 0;
            return 2;
        }
        break;
    }
    return 4;
}

// 0x080950B4
u32 Sub_080950B4(struct Enemy *enemy, struct LaserBeamWork *work)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        work->hiddenBeam = 0;
        Sub_08095A78(enemy, work, 2);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (work->animDone == 1)
        {
            work->noTrip = 0;
            Sub_08095A78(enemy, work, 0);
            return 0;
        }
        break;
    }
    return 4;
}
