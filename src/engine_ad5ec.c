#include "engine_ad5ec.h"

#define SOUND_SPOTTED   0x48

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern bool32 Sub_0800D20C(struct GameState *gs, const struct MapRect *rect);                         // Is the area blocked
extern bool32 Sub_08010870(struct GameState *gs, const struct SentryBeam *line, struct MapRect *out); // First wall on a line
extern bool32 Sub_08012DBC(const struct MapRect *rect, const struct SentryBeam *line);                // Does the line cross the area
extern void Sub_080ADDF8(struct Enemy *enemy, struct Sentry *work, u32 dir);                          // Start following the player
extern void Sub_080AE788(struct Enemy *enemy, struct Sentry *work, u8 phase);                         // Set phase
extern void Sub_080AE8B8(struct Sentry *work);
extern void Sub_080AE8E8(struct Enemy *enemy);
extern bool32 Sub_080AECEC(struct Enemy *enemy, struct SentryShield *shield);                         // Create the shield
extern void Sub_080AEDDC(struct SentryShield *shield);                                                // Destroy
extern void Sub_080AEE04(struct SentryShield *shield);                                                // Hide
extern bool32 Sub_080AEE2C(struct Enemy *enemy, struct SentryShield *shield);                         // Show
extern void Sub_080AEE64(struct SentryShield *shield, u32 dir);                                       // Turn to a side
extern void Sub_080AEEC0(struct SentryShield *shield);                                                // Update
extern u32 Sub_080AEFBC(struct SentryShield *shield);                                                 // Still turning?

// 0x080AD5EC
void Sub_080AD5EC(void)
{
    gUnk_0203918C = FALSE;
    gUnk_02039190 = 0x99;
}

// 0x080AD604
void Sub_080AD604(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Sentry *work = ENEMY_WORK(enemy, Sentry);

    ENEMY_PHASE(enemy) = SENTRY_PATROL;
    enemy->direction = 0;
    work->axis = spawn->param >> 8;
    work->level = (work->axis == 2 || work->axis == 3);
    work->turnDelay = spawn->param;
    work->isChasing = FALSE;
    work->touchTime = 0;
    work->isTurning = FALSE;
    work->flash = 0;
    if (work->turnDelay == 0)
        work->turnDelay = 60;
    work->body = Sub_0801AF20(enemy, 2);
    work->wings = Sub_0801AF20(enemy, 1);
    work->priority = gUnk_02039190;
    gUnk_02039190 += 5;
    if (work->body != NULL && work->wings != NULL && Sub_080AECEC(enemy, &work->shield))
    {
        work->offsetX = 0;
        work->offsetY = 0;
        work->timer = 0;
        Sub_08012C08(&enemy->body, &enemy->pos, SENTRY_SIZE, SENTRY_SIZE);
        Sub_08012C08(&enemy->drillRect, &enemy->pos, SENTRY_HIT_SIZE, SENTRY_HIT_SIZE);
        Sub_08012C08(&enemy->hitRect, &enemy->pos, SENTRY_HIT_SIZE, SENTRY_HIT_SIZE);
        ENEMY_ANIM(enemy) = 0;
        work->body->priority = work->priority + 2;
        work->wings->priority = work->priority + 1;
        SpriteAnim_ApplyFrame(work->body, gUnk_08416AC4[ENEMY_ANIM(enemy)]);
        SpriteAnim_Start(work->body, 0, 0);
        SpriteAnim_ApplyFrame(work->wings, gUnk_08416AC4[SENTRY_WINGS_ANIM]);
        SpriteAnim_Start(work->wings, 0, 0);
        Sub_080AE788(enemy, work, SENTRY_PATROL);
        Sub_080AE8E8(enemy);
    }
    else
    {
        Sub_0801B1C4(enemy);
    }
}

// 0x080AD770
// Center of an area
void Sub_080AD770(s32 *x, s32 *y, const struct MapRect *rect)
{
    *x = rect->left + (rect->right - rect->left) / 2;
    *y = rect->top + (rect->bottom - rect->top) / 2;
}

// 0x080AD7A0
void Sub_080AD7A0(struct Enemy *enemy)
{
    struct Sentry *work;
    s32 x, y;
    s32 dx, dy;
    s32 absX, absY;

    enemy->prevPos = enemy->pos;
    if (ENEMY_PHASE(enemy) < SENTRY_GONE)
    {
        work = ENEMY_WORK(enemy, Sentry);
        Sub_0802E57C(enemy->gs, &work->playerRect);
        if (ENEMY_PHASE(enemy) != SENTRY_WANDER)
        {
            if (Sub_08012D78(&enemy->body, &work->playerRect))
            {
                if (++work->touchTime >= 16)
                {
                    Sub_080AD770(&x, &y, &work->playerRect);
                    dx = enemy->pos.x - x;
                    dy = enemy->pos.y - y;
                    absX = abs(dx);
                    absY = abs(dy);
                    if (absY > absX)
                        work->wanderDir = dy < 0;
                    else
                        work->wanderDir = dx >= 0 ? 2 : 3;
                    Sub_080AE788(enemy, ENEMY_WORK(enemy, Sentry), SENTRY_CHOOSE_DIR);
                    work->touchTime = 0;
                }
            }
            else
            {
                work->touchTime = 0;
            }
        }
        gUnk_084145D0[ENEMY_PHASE(enemy)](enemy, work);
        SpriteAnim_Update(work->body, gUnk_08416AC4[ENEMY_ANIM(enemy)]);
        SpriteAnim_Update(work->wings, gUnk_08416AC4[SENTRY_WINGS_ANIM]);
        Sub_0801AEF0(enemy, work->body);
        Sub_0801AEF0(enemy, work->wings);
        Sub_080AEEC0(&work->shield);
        Sub_0801C010(enemy, (u32)&work->flash);
    }
    else
    {
        Sub_0801B1C4(enemy);
    }
}

// 0x080AD8B8
void Sub_080AD8B8(struct Enemy *enemy)
{
    struct Sentry *work = ENEMY_WORK(enemy, Sentry);

    if (work->body != NULL)
        Sub_0801B064(work->body);
    if (work->wings != NULL)
        Sub_0801B064(work->wings);
    Sub_080AEDDC(&work->shield);
    if (work->light != NULL)
        Sub_0801B1C4(work->light);
    if (work->isChasing == TRUE)
        gUnk_0203918C = FALSE;
    Sub_080561A4(enemy);
}

// 0x080AD90C
void Sub_080AD90C(struct Enemy *enemy)
{
    struct Sentry *work = ENEMY_WORK(enemy, Sentry);

    Sub_0801BF48(&work->savedBody, work->body);
    Sub_0801B064(work->body);
    Sub_0801B064(work->wings);
    Sub_080AEE04(&work->shield);
}

// 0x080AD938
void Sub_080AD938(struct Enemy *enemy)
{
    struct Sentry *work = ENEMY_WORK(enemy, Sentry);

    work->body = Sub_0801AF20(enemy, 2);
    work->wings = Sub_0801AF20(enemy, 1);
    if (work->body != NULL && work->wings != NULL && Sub_080AEE2C(enemy, &work->shield))
    {
        if (work->isChasing)
        {
            Sub_080AE8B8(work);
        }
        else
        {
            work->body->priority = work->priority + 2;
            work->wings->priority = work->priority + 1;
        }
        Sub_0801BF58(&work->savedBody, work->body);
        SpriteAnim_ApplyFrame(work->body, gUnk_08416AC4[ENEMY_ANIM(enemy)]);
        SpriteAnim_Start(work->body, 0, 0);
        SpriteAnim_ApplyFrame(work->wings, gUnk_08416AC4[SENTRY_WINGS_ANIM]);
        SpriteAnim_Start(work->wings, 0, 0);
        Sub_0801AEF0(enemy, work->body);
        Sub_0801AEF0(enemy, work->wings);
        Sub_080AEEC0(&work->shield);
    }
    else
    {
        Sub_0801B1C4(enemy);
    }
}

// 0x080AD9FC
void Sub_080AD9FC(struct Enemy *enemy, struct Sentry *work)
{
    u32 dir;

    if (!work->isTurning)
    {
        if (++ENEMY_TIMER(enemy) >= work->turnDelay)
        {
            ENEMY_TIMER(enemy) = 0;
            Sub_080AEE64(&work->shield, gUnk_084145BC[enemy->direction].shieldDir);
            work->isTurning = TRUE;
        }
    }
    else if (!Sub_080AEFBC(&work->shield))
    {
        enemy->direction = gUnk_084145BC[enemy->direction].nextDir;
        work->isTurning = FALSE;
    }
    Sub_080ADAEC(enemy, work);
    if (!work->isTurning && !gUnk_0203918C)
    {
        dir = Sub_080ADC00(enemy, enemy->direction);
        if (dir != SENTRY_DIR_NONE)
        {
            Sub_08029E54(SOUND_SPOTTED);
            Sub_080ADDF8(enemy, work, dir);
            Sub_080AEE64(&work->shield, dir);
            Sub_080AE788(enemy, work, SENTRY_CHASE);
        }
    }
}

// 0x080ADAE4
u32 Sub_080ADAE4(struct Enemy *enemy)
{
    struct Sentry *work = ENEMY_WORK(enemy, Sentry);

    return work->isTurning;
}

// 0x080ADAEC
// Moves back and forth along the axis, up to 120 pixels from the spawn position
void Sub_080ADAEC(struct Enemy *enemy, struct Sentry *work)
{
    struct MapRect rect;
    bool32 turnBack = FALSE;
    s32 x, y;

    if (work->axis == 0 || work->axis == 2)
    {
        if (work->forward)
            work->offsetX += 0x200;
        else
            work->offsetX -= 0x200;
        x = work->offsetX >> 8;
        y = work->offsetY >> 8;
        if (x >= 120)
        {
            x = 120;
            turnBack = TRUE;
        }
        if (x <= -120)
        {
            x = -120;
            turnBack = TRUE;
        }
    }
    else
    {
        if (work->forward)
            work->offsetY += 0x200;
        else
            work->offsetY -= 0x200;
        x = work->offsetX >> 8;
        y = work->offsetY >> 8;
        if (y >= 120)
        {
            y = 120;
            turnBack = TRUE;
        }
        if (y <= -120)
        {
            y = -120;
            turnBack = TRUE;
        }
    }
    {
        struct MapOffset pos = {enemy->spawnPos.x + x, enemy->spawnPos.y + y};

        Sub_08012C08(&rect, &pos, SENTRY_SIZE, SENTRY_SIZE);
        if (!Sub_0800D20C(enemy->gs, &rect))
        {
            enemy->pos = pos;
            Sub_08012C08(&enemy->body, &pos, SENTRY_SIZE, SENTRY_SIZE);
            Sub_08012C08(&enemy->drillRect, &pos, SENTRY_HIT_SIZE, SENTRY_HIT_SIZE);
            Sub_08012C08(&enemy->hitRect, &pos, SENTRY_HIT_SIZE, SENTRY_HIT_SIZE);
        }
        else
        {
            turnBack = TRUE;
        }
    }
    if (turnBack)
        work->forward ^= 1;
}

// 0x080ADC00
// Looks for the player ahead and to one side. Returns the direction
u32 Sub_080ADC00(struct Enemy *enemy, s32 dir)
{
    struct Sentry *work = ENEMY_WORK(enemy, Sentry);
    u32 found = SENTRY_DIR_NONE;

    do /* FAKEMATCH: register allocation */
    {
        if (Sub_080ADC5C(enemy, &work->playerRect, dir))
        {
            found = dir;
            break;
        }
        if (Sub_080ADC5C(enemy, &work->playerRect, gUnk_084145BC[dir].sideDir))
            found = gUnk_084145BC[enemy->direction].sideDir;
    } while (0);
    return found;
}

// 0x080ADC5C
// Is the area in view? Walls cut the lines of sight
bool32 Sub_080ADC5C(struct Enemy *enemy, struct MapRect *rect, u32 dir)
{
    struct SentryBeam line;
    struct MapRect wall;
    s16 *end = NULL;
    s16 limit = 0;
    s32 i;

    line.from.x = enemy->pos.x + gUnk_084145F4[dir][0].x0;
    line.from.y = enemy->pos.y + gUnk_084145F4[dir][0].y0;
    line.to.x = enemy->pos.x + gUnk_084145F4[dir][0].x1;
    line.to.y = enemy->pos.y + gUnk_084145F4[dir][0].y1;
    if (Sub_08010870(enemy->gs, &line, &wall) == TRUE)
    {
        switch (dir)
        {
        case 0:
            end = &line.to.y;
            limit = wall.top;
            break;
        case 2:
            end = &line.to.y;
            limit = wall.bottom;
            break;
        case 1:
            end = &line.to.x;
            limit = wall.left;
            break;
        case 3:
            end = &line.to.x;
            limit = wall.right;
            break;
        }
        *end = limit;
    }
    if (Sub_08012DBC(rect, &line) == TRUE)
        return TRUE;
    for (i = 1; i < SENTRY_VIEW_LINES; i++)
    {
        line.from.x = enemy->pos.x + gUnk_084145F4[dir][i].x0;
        line.from.y = enemy->pos.y + gUnk_084145F4[dir][i].y0;
        line.to.x = enemy->pos.x + gUnk_084145F4[dir][i].x1;
        line.to.y = enemy->pos.y + gUnk_084145F4[dir][i].y1;
        if (end != NULL)
            *end = limit;
        if (Sub_08010870(enemy->gs, &line, &wall) == TRUE)
        {
            switch (dir)
            {
            case 0:
                line.to.y = wall.top;
                break;
            case 2:
                line.to.y = wall.bottom;
                break;
            case 1:
                line.to.x = wall.left;
                break;
            case 3:
                line.to.x = wall.right;
                break;
            }
        }
        if (Sub_08012DBC(rect, &line) == TRUE)
            return TRUE;
    }
    return FALSE;
}
