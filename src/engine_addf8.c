#include "engine_addf8.h"

extern bool32 Sub_0800D20C(struct GameState *gs, const struct MapRect *rect);              // Is the area blocked
extern bool32 Sub_08010870(struct GameState *gs, const struct SentryBeam *line, struct MapRect *out); // First wall on a line
extern u32 Sub_08012CF8(u32 direction);                                                    // Opposite direction
extern s32 Sub_080175A8(struct GameState *gs);                                             // Get drill side
extern bool32 Sub_080484B8(struct GameState *gs);

// 0x080ADDF8
// Starts following the player from one side
void Sub_080ADDF8(struct Enemy *enemy, struct Sentry *work, u32 dir)
{
    s32 i;

    enemy->direction = dir;
    ENEMY_ANIM(enemy) = gUnk_084145BC[dir].chaseAnim;
    SpriteAnim_Start(work->body, 0, 0);
    switch (dir)
    {
    case 0:
        work->followX = 0;
        work->followY = -80;
        break;
    case 2:
        work->followX = 0;
        work->followY = 80;
        break;
    case 3:
        work->followX = 80;
        work->followY = 0;
        break;
    case 1:
        work->followX = -80;
        work->followY = 0;
        break;
    }
    Sub_0801174C(enemy->gs, &work->trailX[0], &work->trailY[0]);
    work->trailX[0] += work->followX;
    work->trailY[0] += work->followY;
    for (i = 1; i < SENTRY_TRAIL_LENGTH; i++)
    {
        work->trailX[i] = work->trailX[0];
        work->trailY[i] = work->trailY[0];
    }
}

// 0x080ADEA0
void Sub_080ADEA0(struct Enemy *enemy, struct Sentry *work)
{
    if (!Sub_080ADC5C(enemy, &work->playerRect, enemy->direction) && ENEMY_TIMER(enemy) >= 30)
    {
        Sub_080AE788(enemy, work, SENTRY_LOST);
        return;
    }
    if (ENEMY_TIMER(enemy) < 30)
        ENEMY_TIMER(enemy)++;
    if (++work->timer >= work->shotDelay)
    {
        Sub_08029E54(0x13A);
        Sub_0801B2C4(enemy, SENTRY_SHOT_TYPE, (u16)(work->level << 15 | enemy->direction), enemy->pos.x, enemy->pos.y);
        work->timer = 0;
        work->shotDelay = gUnk_084145B4[work->level];
    }
    Sub_080ADF5C(enemy, work);
}

// 0x080ADF5C
// Moves towards where the player was a few frames ago
void Sub_080ADF5C(struct Enemy *enemy, struct Sentry *work)
{
    s32 dx, dy;

    if (Sub_080484B8(enemy->gs))
        return;
    dx = work->trailX[work->trailIndex] - enemy->pos.x;
    dy = work->trailY[work->trailIndex] - enemy->pos.y;
    if (dx > 3)
        dx = 3;
    if (dx < -3)
        dx = -3;
    if (dy > 3)
        dy = 3;
    if (dy < -3)
        dy = -3;
    Sub_080AE368(enemy, work, dx, dy);
    Sub_0801174C(enemy->gs, &work->trailX[work->trailIndex], &work->trailY[work->trailIndex]);
    work->trailX[work->trailIndex] += work->followX;
    work->trailY[work->trailIndex] += work->followY;
    if (++work->trailIndex >= SENTRY_TRAIL_LENGTH)
        work->trailIndex = 0;
}

// 0x080AE004
// Picks a random free direction, turning back only as a last resort
void Sub_080AE004(struct Enemy *enemy, struct Sentry *work)
{
    u8 dirs[4];
    struct MapRect rect;
    struct MapOffset pos;
    s32 i;
    s32 dx, dy;

    switch (work->wanderDir)
    {
    case 0:
    default:
        dirs[0] = 3;
        dirs[1] = 2;
        dirs[2] = 1;
        break;
    case 1:
        dirs[0] = 3;
        dirs[1] = 2;
        dirs[2] = 0;
        break;
    case 3:
        dirs[0] = 0;
        dirs[1] = 1;
        dirs[2] = 2;
        break;
    case 2:
        dirs[0] = 0;
        dirs[1] = 1;
        dirs[2] = 3;
        break;
    }
    dirs[3] = work->wanderDir;
    if (Random() & 1)
    {
        u8 temp = dirs[0];

        dirs[0] = dirs[1];
        dirs[1] = temp;
    }
    for (i = 0; i < 4; i++)
    {
        dy = 0;
        dx = 0;
        switch (dirs[i])
        {
        case 1:
            dy = 32;
            break;
        case 0:
            dy = -32;
            break;
        case 3:
            dx = 32;
            break;
        case 2:
            dx = -32;
            break;
        }
        pos = enemy->pos;
        pos.x += dx;
        pos.y += dy;
        Sub_08012C08(&rect, &pos, SENTRY_SIZE, SENTRY_SIZE);
        if (!Sub_0800D20C(enemy->gs, &rect))
        {
            work->moveDir = dirs[i];
            break;
        }
    }
    if (i != 4)
    {
        Sub_080AE788(enemy, work, SENTRY_WANDER);
        Sub_080AE1B8(enemy, work);
    }
}

// 0x080AE148
// Resumes the patrol from here
void Sub_080AE148(struct Enemy *enemy, struct Sentry *work, u32 mapDir)
{
    enemy->spawnPos = enemy->pos;
    work->timer = 0;
    work->offsetX = 0;
    work->offsetY = 0;
    if (mapDir == 2 || mapDir == 3)
    {
        if (work->axis <= 1)
            work->axis = 1;
        else
            work->axis = 3;
    }
    else
    {
        if (work->axis <= 1)
            work->axis = 0;
        else
            work->axis = 2;
    }
    Sub_080AE788(enemy, work, SENTRY_PATROL);
}

// 0x080AE1B8
void Sub_080AE1B8(struct Enemy *enemy, struct Sentry *work)
{
    s16 x, y;
    s32 dy = 0;
    s32 dx = 0;
    u32 dir;

    switch (work->moveDir)
    {
    case 1:
        dy = 3;
        break;
    case 0:
        dy = -3;
        break;
    case 3:
        dx = 3;
        break;
    case 2:
        dx = -3;
        break;
    }
    x = enemy->pos.x;
    y = enemy->pos.y;
    Sub_080AE368(enemy, work, dx, dy);
    if ((dx != 0 && x == enemy->pos.x) || (dy != 0 && y == enemy->pos.y))
    {
        // Ran into a wall
        if (!Sub_08012D78(&enemy->body, &work->playerRect))
        {
            if (gUnk_0203918C == 0)
            {
                dir = Sub_08012CF8(work->moveDir);
                dir = gUnk_084145CC[dir];
                Sub_08029E54(0x48);
                Sub_080ADDF8(enemy, work, dir);
                Sub_080AEE64(&work->shield, dir);
                Sub_080AE788(enemy, work, SENTRY_CHASE);
            }
            else
            {
                Sub_080AE148(enemy, work, work->moveDir);
            }
        }
        else
        {
            work->wanderDir = Sub_08012CF8(work->wanderDir);
            Sub_080AE788(enemy, work, SENTRY_CHOOSE_DIR);
        }
    }
    Sub_0801174C(enemy->gs, &x, &y);
    if ((dx != 0 && abs(enemy->pos.x - x) > SENTRY_PATROL_LIMIT) || (dy != 0 && abs(enemy->pos.y - y) > SENTRY_PATROL_LIMIT))
    {
        if (gUnk_0203918C == 0)
        {
            dir = Sub_08012CF8(work->moveDir);
            dir = gUnk_084145CC[dir];
            Sub_08029E54(0x48);
            Sub_080ADDF8(enemy, work, dir);
            Sub_080AEE64(&work->shield, dir);
            Sub_080AE788(enemy, work, SENTRY_CHASE);
        }
        else
        {
            Sub_080AE148(enemy, work, work->moveDir);
        }
    }
}

// 0x080AE368
// Moves by a step, sliding along the walls
void Sub_080AE368(struct Enemy *enemy, struct Sentry *work, s32 dx, s32 dy)
{
    struct MapRect rect;
    struct MapOffset pos;
    s32 free = 0;

    pos = enemy->pos;
    pos.x += dx;
    Sub_08012C08(&rect, &pos, SENTRY_SIZE, SENTRY_SIZE);
    if (!Sub_0800D20C(enemy->gs, &rect))
        free = 1;
    rect.top += dy;
    rect.bottom += dy;
    if (!Sub_0800D20C(enemy->gs, &rect))
        free |= 4;
    rect.right -= dx;
    rect.left -= dx;
    if (!Sub_0800D20C(enemy->gs, &rect))
        free |= 2;
    if (free & 4)
    {
        enemy->pos.x += dx;
        enemy->pos.y += dy;
    }
    else if (free & 1)
    {
        if (enemy->direction == 2 || enemy->direction == 0 || !(free & 2))
            enemy->pos.x += dx;
    }
    else if (free & 2)
    {
        enemy->pos.y += dy;
    }
    else
    {
        return;
    }
    Sub_08012C08(&enemy->body, &enemy->pos, SENTRY_SIZE, SENTRY_SIZE);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, SENTRY_HIT_SIZE, SENTRY_HIT_SIZE);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, SENTRY_HIT_SIZE, SENTRY_HIT_SIZE);
}

// 0x080AE46C
void Sub_080AE46C(struct Enemy *enemy, struct Sentry *work)
{
    u32 dir;

    if (!work->isTurning)
    {
        if (++ENEMY_TIMER(enemy) >= 10)
        {
            ENEMY_TIMER(enemy) = 0;
            Sub_080AEE64(&work->shield, gUnk_084145BC[enemy->direction].shieldDir);
            work->isTurning = 1;
            return;
        }
    }
    else if (!Sub_080AEFBC(&work->shield))
    {
        enemy->direction = gUnk_084145BC[enemy->direction].nextDir;
        work->isTurning = 0;
    }
    Sub_080ADF5C(enemy, work);
    if (work->timer < 20)
        work->timer++;
    if (!work->isTurning)
    {
        if (work->timer >= 20)
        {
            enemy->spawnPos = enemy->pos;
            work->timer = 0;
            work->offsetX = 0;
            work->offsetY = 0;
            Sub_080AE788(enemy, work, SENTRY_PATROL);
        }
        if (gUnk_0203918C == 0)
        {
            dir = Sub_080ADC00(enemy, enemy->direction);
            if (dir != SENTRY_DIR_NONE)
            {
                Sub_08029E54(0x48);
                Sub_080AEE64(&work->shield, dir);
                Sub_080ADDF8(enemy, work, dir);
                Sub_080AE788(enemy, work, SENTRY_CHASE);
            }
        }
    }
}

// 0x080AE578
void Sub_080AE578(struct Enemy *enemy)
{
    Sub_08029E54(0x3D);
    Sub_080AE788(enemy, ENEMY_WORK(enemy, Sentry), SENTRY_DAMAGED);
}

// 0x080AE594
// Shakes until the drill lets go
void Sub_080AE594(struct Enemy *enemy, struct Sentry *work)
{
    s32 offset;

    work->timer++;
    offset = (work->timer & 1) ? 1 : -1;
    if (gUnk_084145BC[enemy->direction].axis <= 1)
        work->body->offsetY = offset;
    else
        work->body->offsetX = offset;
    if (work->timer >= 30 || Sub_080175A8(enemy->gs) == 2)
    {
        work->body->offsetX = 0;
        work->body->offsetY = 0;
        Sub_080AE788(enemy, work, SENTRY_LOST);
    }
}

// 0x080AE608
void Sub_080AE608(struct Enemy *enemy, struct Sentry *work)
{
    Sub_0801B0B4(enemy->index);
    Sub_080AE788(enemy, work, SENTRY_EXPLODE);
}

// 0x080AE624
void Sub_080AE624(struct Enemy *enemy, struct Sentry *work)
{
    Sub_0801BE28(enemy);
    Sub_0801B298(enemy->gs, 0xAE, 1, enemy->pos.x, enemy->pos.y);
    Sub_080AE788(enemy, work, SENTRY_GONE);
}

// 0x080AE658
u32 Sub_080AE658(struct Enemy *enemy, struct EnemyHit *hit)
{
    Sub_0801C128(enemy, hit, 0);
    return 1;
}

// 0x080AE668
// Does the shield block a hit from this direction
bool32 Sub_080AE668(struct Enemy *enemy, u32 hitDir)
{
    struct Sentry *work = ENEMY_WORK(enemy, Sentry);
    u32 dir;

    if (Sub_080AEFBC(&work->shield))
        dir = work->shield.targetDir;
    else
        dir = work->shield.dir;
    if (((dir == 2 || dir == 0) && hitDir <= 1) || ((dir == 3 || dir == 1) && (hitDir == 2 || hitDir == 3)))
        return TRUE;
    return FALSE;
}

// 0x080AE6AC
u32 Sub_080AE6AC(struct Enemy *enemy, struct DrillHit *hit)
{
    struct Sentry *work = ENEMY_WORK(enemy, Sentry);
    u32 result;

    if (Sub_080AE668(enemy, hit->direction))
    {
        Sub_080117FC(enemy->gs, 0x80);
        Sub_0801BFE4(enemy, (u32)&work->flash, 0);
        return 0;
    }
    result = Sub_0801B4B4(enemy, hit, ENEMY_HIT_ALL & ~ENEMY_HIT_EFFECTS);
    if (result == 2)
        Sub_080AE788(enemy, work, SENTRY_KILLED);
    else if (result == 1)
        Sub_080AE788(enemy, work, SENTRY_HURT);
    return result;
}

// 0x080AE714
u32 Sub_080AE714(struct Enemy *enemy, struct DrillHit *hit)
{
    if (!Sub_080AE668(enemy, hit->direction) && Sub_08056294(enemy, &enemy->body))
        return 1;
    return 0;
}

// 0x080AE740
u32 Sub_080AE740(struct Enemy *enemy)
{
    u32 result;

    if (enemy->state & ENEMY_STATE_DEAD)
        return 0;
    result = Sub_0801B670(enemy);
    if (result == 2)
    {
        if (ENEMY_PHASE(enemy) == SENTRY_KILLED)
            return 0;
        ENEMY_PHASE(enemy) = SENTRY_KILLED;
    }
    else if (result == 1)
    {
        if (ENEMY_PHASE(enemy) == SENTRY_HURT)
            return 0;
        ENEMY_PHASE(enemy) = SENTRY_HURT;
    }
    return result;
}

// 0x080AE788
void Sub_080AE788(struct Enemy *enemy, struct Sentry *work, u8 phase)
{
    work->timer = 0;
    if (phase == SENTRY_CHASE)
    {
        if (gUnk_0203918C == 0)
        {
            work->isChasing = 1;
            gUnk_0203918C = 1;
            work->timer = 0;
            work->shotDelay = gUnk_084145B8[work->level];
            ENEMY_ANIM(enemy) = gUnk_084145BC[enemy->direction].chaseAnim;
            Sub_080AE8B8(work);
        }
    }
    else if (phase <= SENTRY_WANDER)
    {
        if (phase == SENTRY_LOST)
            ENEMY_ANIM(enemy) = gUnk_084145BC[enemy->direction].lostAnim;
        else
            ENEMY_ANIM(enemy) = gUnk_084145BC[enemy->direction].idleAnim;
        SpriteAnim_Start(work->body, 0, 0);
    }
    if (ENEMY_PHASE(enemy) == SENTRY_CHASE && phase != SENTRY_CHASE)
    {
        if (phase == SENTRY_LOST || phase == SENTRY_PATROL)
        {
            u32 dir = gUnk_084145BC[gUnk_084145BC[enemy->direction].nextDir].nextDir;

            Sub_080AEE64(&work->shield, dir);
        }
        Sub_080AE8CC(work);
        work->isChasing = 0;
        gUnk_0203918C = 0;
    }
    ENEMY_PHASE(enemy) = phase;
    ENEMY_TIMER(enemy) = 0;
}

// 0x080AE8B8
void Sub_080AE8B8(struct Sentry *work)
{
    work->body->priority = 0x96;
    work->wings->priority = 0x95;
    work->shield.sprite->priority = 0x94;
}

// 0x080AE8CC
void Sub_080AE8CC(struct Sentry *work)
{
    work->body->priority = work->priority + 2;
    work->wings->priority = work->priority + 1;
    work->shield.sprite->priority = work->priority;
}

// 0x080AE8E8
void Sub_080AE8E8(struct Enemy *enemy)
{
    struct Sentry *work = ENEMY_WORK(enemy, Sentry);

    work->light = Sub_0801B2C4(enemy, SENTRY_LIGHT_TYPE, 0, enemy->pos.x, enemy->pos.y);
}

// 0x080AE90C
void Sub_080AE90C(struct Enemy *enemy)
{
    struct SentryLight *light = ENEMY_WORK(enemy, SentryLight);
    s32 i;

    for (i = 0; i < SENTRY_BEAM_COUNT; i++)
    {
        light->sprites[i] = NULL;
        light->anims[i] = 4;
    }
    light->sweep = 0;
    light->isChasing = 0;
    for (i = 0; i < SENTRY_BEAM_COUNT; i++)
    {
        light->sprites[i] = Sub_0801AF20(enemy, 2);
        if (light->sprites[i] == NULL)
        {
            Sub_0801B1C4(enemy);
            return;
        }
        light->sprites[i]->hidden = FALSE;
    }
}

// 0x080AE960
void Sub_080AE960(struct Enemy *enemy)
{
    struct SentryLight *light = ENEMY_WORK(enemy, SentryLight);
    s32 i;

    for (i = 0; i < SENTRY_BEAM_COUNT; i++)
    {
        if (light->sprites[i] != NULL)
            Sub_0801B064(light->sprites[i]);
    }
}

// 0x080AE980
void Sub_080AE980(struct Enemy *enemy)
{
    struct SentryLight *light = ENEMY_WORK(enemy, SentryLight);
    s32 i;

    for (i = 0; i < SENTRY_BEAM_COUNT; i++)
    {
        if (light->sprites[i] != NULL)
        {
            Sub_0801BF48(&light->saved[i], light->sprites[i]);
            Sub_0801B064(light->sprites[i]);
            light->sprites[i] = NULL;
        }
    }
}

// 0x080AE9B4
void Sub_080AE9B4(struct Enemy *enemy)
{
    struct SentryLight *light = ENEMY_WORK(enemy, SentryLight);
    s32 i;

    for (i = 0; i < SENTRY_BEAM_COUNT; i++)
    {
        light->sprites[i] = Sub_0801AF20(enemy, 2);
        if (light->sprites[i] == NULL)
        {
            Sub_0801B1C4(enemy);
            return;
        }
        light->sprites[i]->hidden = FALSE;
    }
    Sub_080AE9F0(enemy);
}

// 0x080AE9F0
void Sub_080AE9F0(struct Enemy *enemy)
{
    struct SentryLight *light = ENEMY_WORK(enemy, SentryLight);

    if (ENEMY_ANIM(enemy->parent) >= 4 && ENEMY_ANIM(enemy->parent) <= 7)
    {
        light->isChasing = 1;
        Sub_080AEA44(light, enemy->parent);
    }
    else
    {
        if (light->isChasing)
        {
            light->sweep = 0;
        }
        else
        {
            light->sweep += 6;
            if (light->sweep > SENTRY_BEAM_LENGTH)
                light->sweep = 0;
        }
        light->isChasing = 0;
        Sub_080AEA88(light, enemy->parent);
    }
}

// 0x080AEA44
// A single long beam ahead
void Sub_080AEA44(struct SentryLight *light, struct Enemy *owner)
{
    s32 i;

    Sub_080AEB44(light->sprites[0], owner, owner->direction, SENTRY_BEAM_LENGTH);
    Sub_080AEC9C(light->sprites[0], 3, &light->anims[0]);
    for (i = 1; i < SENTRY_BEAM_COUNT; i++)
        Sub_080AEC9C(light->sprites[i], 4, &light->anims[i]);
}

// 0x080AEA88
// Two pairs of beams, one of each sweeping outwards
void Sub_080AEA88(struct SentryLight *light, struct Enemy *owner)
{
    u8 dirs[SENTRY_BEAM_COUNT];
    u16 lengths[SENTRY_BEAM_COUNT];
    s32 i;
    u32 length;
    s32 anim;

    if (Sub_080ADAE4(owner))
    {
        for (i = 0; i < SENTRY_BEAM_COUNT; i++)
            Sub_080AEC9C(light->sprites[i], 4, &light->anims[i]);
    }
    dirs[0] = dirs[1] = owner->direction;
    dirs[2] = dirs[3] = gUnk_084145BC[owner->direction].sideDir;
    lengths[0] = lengths[2] = SENTRY_BEAM_LENGTH;
    lengths[1] = lengths[3] = light->sweep;
    for (i = 0; i < SENTRY_BEAM_COUNT; i++)
    {
        length = Sub_080AEB44(light->sprites[i], owner, dirs[i], lengths[i]);
        if (length > 60)
            anim = 2;
        else if (length > 30)
            anim = 1;
        else if (length != 0)
            anim = 0;
        else
            anim = 4;
        Sub_080AEC9C(light->sprites[i], anim, &light->anims[i]);
    }
}

// 0x080AEB44
// Puts a sprite at the end of a beam, returns the length up to the first wall
// or 0 if it is off screen
u32 Sub_080AEB44(struct SpriteObj *sprite, struct Enemy *owner, u32 dir, u32 length)
{
    struct SentryBeam beam;
    struct MapRect rect;

    beam.from.x = beam.to.x = owner->pos.x;
    beam.from.y = beam.to.y = owner->pos.y;
    switch (dir)
    {
    case 0:
        beam.to.y += length;
        break;
    case 2:
        beam.to.y -= length;
        break;
    case 1:
        beam.to.x += length;
        break;
    case 3:
        beam.to.x -= length;
        break;
    default:
        return 0;
    }
    if (Sub_08010870(owner->gs, &beam, &rect) == TRUE)
    {
        switch (dir)
        {
        case 0:
            beam.to.y = rect.top;
            break;
        case 2:
            beam.to.y = rect.bottom;
            break;
        case 1:
            beam.to.x = rect.left;
            break;
        case 3:
            beam.to.x = rect.right;
            break;
        }
    }
    sprite->x = beam.to.x;
    sprite->y = beam.to.y;
    if (sprite->oam.bits.shape == 1)
        Sub_08012B84(&rect, beam.to.x - 32, beam.to.y - 16, beam.to.x + 32, beam.to.y + 16);
    else
        Sub_08012B84(&rect, beam.to.x - 16, beam.to.y - 32, beam.to.x + 16, beam.to.y + 32);
    if (!Sub_0800DDD4(owner->gs, &rect))
        return 0;
    if (dir == 0 || dir == 2)
        return abs(beam.to.y - beam.from.y);
    else
        return abs(beam.to.x - beam.from.x);
}

// 0x080AEC9C
void Sub_080AEC9C(struct SpriteObj *sprite, u8 anim, u8 *current)
{
    if (anim == 4)
    {
        sprite->hidden = TRUE;
    }
    else
    {
        sprite->hidden = FALSE;
        if (*current != anim)
        {
            SpriteAnim_ApplyFrame(sprite, gUnk_08416B00[anim]);
            SpriteAnim_Start(sprite, 0, 0);
        }
        SpriteAnim_Update(sprite, gUnk_08416B00[anim]);
    }
    *current = anim;
}

// 0x080AECEC
bool32 Sub_080AECEC(struct Enemy *enemy, struct SentryShield *shield)
{
    bool32 result;

    shield->active = FALSE;
    shield->owner = enemy;
    shield->dir = shield->targetDir = shield->nextDir = 2;
    shield->isTurning = FALSE;
    shield->prevPhase = ENEMY_PHASE(enemy);
    shield->alertPending = FALSE;
    if (!Sub_080AED38(enemy, shield))
    {
        result = FALSE;
    }
    else
    {
        SpriteAffine_Start(shield->matrixNum, 0, 0);
        SpriteAffine_Update(shield->matrixNum, gUnk_08416B60[0]);
        result = TRUE;
    }
    return result;
}

// 0x080AED38
bool32 Sub_080AED38(struct Enemy *enemy, struct SentryShield *shield)
{
    struct Sentry *work;

    shield->sprite = Sub_0801AF9C(enemy, 11);
    shield->matrixNum = Sub_0807E9AC();
    if (shield->sprite != NULL && shield->matrixNum != SPRITE_MATRIX_NONE)
    {
        work = ENEMY_WORK(enemy, Sentry);
        SpriteAnim_Start(shield->sprite, 0, 0);
        if (ENEMY_PHASE(enemy) != SENTRY_CHASE)
            shield->anim = 13;
        else
            shield->anim = 14;
        SpriteAnim_ApplyFrame(shield->sprite, gUnk_08416AC4[shield->anim]);
        shield->sprite->oam.bits.matrixNum = shield->matrixNum;
        shield->sprite->oam.bits.affineMode = 3;
        Sprite_UpdateCenter(shield->sprite);
        shield->sprite->priority = work->priority;
        shield->sprite->x = enemy->pos.x;
        shield->sprite->y = enemy->pos.y;
        shield->active = TRUE;
    }
    return shield->active;
}

// 0x080AEDDC
void Sub_080AEDDC(struct SentryShield *shield)
{
    if (shield->matrixNum != SPRITE_MATRIX_NONE)
    {
        SpriteMatrix_Free(shield->matrixNum);
        shield->matrixNum = SPRITE_MATRIX_NONE;
    }
    if (shield->sprite != NULL)
    {
        Sub_0801B064(shield->sprite);
        shield->sprite = NULL;
    }
}

// 0x080AEE04
void Sub_080AEE04(struct SentryShield *shield)
{
    if (shield->sprite != NULL)
    {
        Sub_0801BF48(&shield->savedAnim, shield->sprite);
        Sub_0801BF68(&shield->savedAffine, shield->matrixNum);
        Sub_080AEDDC(shield);
    }
}

// 0x080AEE2C
bool32 Sub_080AEE2C(struct Enemy *enemy, struct SentryShield *shield)
{
    bool32 result;

    if (!Sub_080AED38(enemy, shield))
    {
        result = FALSE;
    }
    else
    {
        Sub_0801BF58(&shield->savedAnim, shield->sprite);
        SpriteAffine_Restart(shield->matrixNum, 0, 0);
        Sub_0801BF7C(&shield->savedAffine, shield->matrixNum);
        result = TRUE;
    }
    return result;
}

// 0x080AEE64
void Sub_080AEE64(struct SentryShield *shield, u32 dir)
{
    shield->nextDir = dir;
    if (shield->isTurning)
    {
        if (shield->targetDir != shield->nextDir)
            shield->nextDir = shield->targetDir;
    }
    else if (gUnk_08414644[shield->dir] == dir || shield->dir == dir)
    {
        shield->dir = dir;
    }
    else
    {
        if (shield->dir == 0 || shield->dir == 2)
            shield->turnAnim = 1;
        else
            shield->turnAnim = 2;
        SpriteAffine_Restart(shield->matrixNum, 0, 0);
        shield->targetDir = dir;
        shield->isTurning = TRUE;
    }
}

// 0x080AEEC0
void Sub_080AEEC0(struct SentryShield *shield)
{
    s32 offsetY = 0;

    if (!shield->active)
        return;
    if (shield->isTurning)
    {
        SpriteAffine_Update(shield->matrixNum, gUnk_08416B60[shield->turnAnim]);
        if (SpriteAffine_IsEnded(shield->matrixNum))
        {
            shield->isTurning = FALSE;
            shield->dir = shield->targetDir;
            if (shield->nextDir != shield->dir)
                Sub_080AEE64(shield, shield->nextDir);
        }
    }
    if (shield->dir == 3 || shield->dir == 1)
        offsetY = -1;
    shield->sprite->x = shield->owner->pos.x;
    shield->sprite->y = shield->owner->pos.y + offsetY;
    if (ENEMY_PHASE(shield->owner) == SENTRY_CHASE)
    {
        if (shield->prevPhase != SENTRY_CHASE)
            shield->alertPending = TRUE;
    }
    else
    {
        if (shield->prevPhase == SENTRY_CHASE)
        {
            SpriteAnim_Start(shield->sprite, 0, 0);
            shield->anim = 13;
        }
        shield->alertPending = FALSE;
    }
    shield->prevPhase = ENEMY_PHASE(shield->owner);
    if (shield->alertPending && shield->dir == shield->owner->direction)
    {
        SpriteAnim_Start(shield->sprite, 0, 0);
        shield->anim = 14;
        shield->alertPending = FALSE;
    }
    SpriteAnim_Update(shield->sprite, gUnk_08416AC4[shield->anim]);
    if (Sub_0800DDD4(shield->owner->gs, &shield->owner->body))
        shield->sprite->hidden = FALSE;
    else
        shield->sprite->hidden = TRUE;
}

// 0x080AEFBC
u32 Sub_080AEFBC(struct SentryShield *shield)
{
    return shield->isTurning;
}
