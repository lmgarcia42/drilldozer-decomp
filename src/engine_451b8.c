#include "engine_451b8.h"

// ---------------------------------------------------------------- Beam emitters

void Sub_080451B8(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BeamTimer *timer;
    struct Enemy *timerObj;
    s32 pos = 0;
    struct Beam *beam = ENEMY_WORK(enemy, Beam);

    do
    {
        timerObj = Sub_0801BC0C(&pos, TYPE_BEAM_TIMER);
        timer = ENEMY_WORK(timerObj, BeamTimer);
        if (timerObj == NULL)
            break;
    } while (timer->group != spawn->param >> 8);

    if (timerObj == NULL)
    {
        timerObj = Sub_0801B2C4(enemy, TYPE_BEAM_TIMER, spawn->param >> 8, spawn->x, spawn->y);
        timer = ENEMY_WORK(timerObj, BeamTimer);
    }

    beam->timerObj = timerObj;
    timer->beamCount++;
    beam->delay = spawn->param;
    if (beam->delay < 2)
        beam->delay = 2;
    Sub_08012C08(&beam->area, &enemy->pos, 32, 32);
    Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
    ENEMY_SYNC_RECTS(enemy);
}

void Sub_08045254(struct Enemy *enemy)
{
    struct Beam *beam = ENEMY_WORK(enemy, Beam);
    struct Enemy *timerObj = beam->timerObj;
    struct BeamTimer *timer = ENEMY_WORK(timerObj, BeamTimer);
    struct MapRect rect, camera;
    s32 reached;
    s32 i;

    if (timer->finished)
    {
        Sub_08011F10(enemy->index);
        Sub_0801B1C4(enemy);
        return;
    }

    Sub_08045C90(beam, FALSE);
    switch (beam->state)
    {
    case BEAM_WAIT:
        Sub_08045C90(beam, TRUE);
        if (GameState_IsPlaying(enemy->gs) && timer->timer >= beam->delay)
        {
            Sub_0804570C(enemy);
            beam->flashing = TRUE;
            Sub_080763D4(enemy->gs, enemy->spawnPos.x, enemy->spawnPos.y, 314);
            beam->state++;
        }
        break;
    case BEAM_FIRE:
        beam->active = TRUE;
        beam->step += BEAM_SPEED;
        beam->frames++;
        reached = FALSE;
        if (!beam->blocked)
            Sub_08045DA0(enemy);
        switch (enemy->typeId)
        {
        case TYPE_BEAM_UP:
            enemy->pos.y -= beam->step >> 8;
            if (enemy->pos.y < beam->end.y - BEAM_LENGTH)
                reached = TRUE;
            break;
        case TYPE_BEAM_DOWN:
            enemy->pos.y += beam->step >> 8;
            if (enemy->pos.y > beam->end.y + BEAM_LENGTH)
                reached = TRUE;
            break;
        case TYPE_BEAM_LEFT:
            enemy->pos.x -= beam->step >> 8;
            if (enemy->pos.x < beam->end.x - BEAM_LENGTH)
                reached = TRUE;
            break;
        default:
            enemy->pos.x += beam->step >> 8;
            if (enemy->pos.x > beam->end.x + BEAM_LENGTH)
                reached++;
            break;
        }
        Sub_08045B40(enemy);
        if (!reached)
            Sub_08045EF4(enemy);
        beam->travelled += beam->step >> 8;
        beam->step &= 0xFF;
        if (beam->hasSprites)
            SpriteAnim_Update(beam->sprites[0], gUnk_082C4A94);
        if (reached)
        {
            beam->state++;
            Sub_08045C90(beam, TRUE);
            if (beam->hasSprites)
                SpriteAnim_Start(beam->sprites[0], 0, 0);
        }
        else
        {
            Sub_08045CB4(enemy);
        }
        break;
    case BEAM_DONE:
    default:
        Sub_08045C90(beam, TRUE);
        beam->active = FALSE;
        beam->frames++;
        if (timer->timer == beam->delay)
        {
            beam->frames = 0;
            beam->travelled = 0;
            enemy->pos = beam->start;
            if (beam->blocked)
            {
                Sub_08045DA0(enemy);
                beam->blocked = FALSE;
            }
            beam->flashing = TRUE;
            Sub_080763D4(enemy->gs, enemy->spawnPos.x, enemy->spawnPos.y, 314);
            beam->state = BEAM_FIRE;
        }
        break;
    }

    if (beam->hasSprites)
    {
        Sub_08045A00(enemy);
        for (i = 0; i < BEAM_SEGMENTS; i++)
        {
            if (!beam->sprites[i]->hidden)
            {
                Sub_08045AEC(enemy, beam->sprites[i], &rect);
                if (!Sub_0800DDD4(enemy->gs, &rect))
                    beam->sprites[i]->hidden = TRUE;
            }
        }
    }

    Sub_0800F96C(enemy->gs, &camera);
    if (!Sub_08012D78(&beam->area, &camera))
    {
        timer->offScreenCount++;
        if (beam->hasSprites)
            Sub_080459C0(enemy, beam);
    }
    else if (!beam->hasSprites)
    {
        Sub_08045830(enemy, FALSE);
    }

    if (beam->hasSprites)
    {
        if (beam->flashing)
        {
            beam->flash->hidden = FALSE;
            Sub_08048B48(enemy->gs, beam->flash, 16, 16);
            SpriteAnim_Update(beam->flash, gUnk_082C4AFC);
            if (beam->flash->anim.event == ANIM_EVENT_END)
            {
                SpriteAnim_Start(beam->flash, 0, 0);
                beam->flashing = FALSE;
            }
        }
        else
        {
            beam->flash->hidden = TRUE;
        }
    }
}

void Sub_0804558C(struct Enemy *enemy)
{
    struct Beam *beam = ENEMY_WORK(enemy, Beam);

    if (beam->hasSprites)
        Sub_080459C0(enemy, beam);
}

void Sub_080455AC(struct Enemy *enemy)
{
    struct Beam *beam = ENEMY_WORK(enemy, Beam);
    s32 i;

    beam->savedHidden = 0;
    if (beam->hasSprites)
    {
        beam->savedHidden = beam->sprites[0]->hidden;
        for (i = 1; i < BEAM_SEGMENTS; i++)
            beam->savedHidden |= beam->sprites[i]->hidden << i;
        Sub_0801BF48(&beam->anim, beam->sprites[0]);
        beam->savedFlashHidden = beam->flash->hidden;
        Sub_0801BF48(&beam->flashAnim, beam->flash);
        Sub_080459C0(enemy, beam);
        beam->hasSprites = TRUE;
    }
}

void Sub_08045640(struct Enemy *enemy)
{
    struct Beam *beam = ENEMY_WORK(enemy, Beam);
    s32 i;

    if (beam->hasSprites)
    {
        Sub_08045830(enemy, TRUE);
        Sub_08045A00(enemy);
        for (i = 0; i < BEAM_SEGMENTS; i++)
            beam->sprites[i]->hidden = (beam->savedHidden >> i) & 1;
        Sub_0801BF58(&beam->anim, beam->sprites[0]);
        SpriteAnim_ApplyFrame(beam->sprites[0], gUnk_082C4A94);
        if (!beam->flashing)
        {
            SpriteAnim_ApplyFrame(beam->flash, gUnk_082C4AFC);
        }
        else
        {
            Sub_0801BF58(&beam->flashAnim, beam->flash);
            SpriteAnim_ApplyFrame(beam->flash, gUnk_082C4AFC);
            beam->flash->hidden = beam->savedFlashHidden;
        }
    }
}

u32 Sub_080456E4(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct Beam *beam = ENEMY_WORK(enemy, Beam);
    u32 result;

    if (beam->active)
    {
        Sub_0801C128(enemy, hit, 0);
        result = TRUE;
    }
    else
    {
        result = FALSE;
    }
    return result;
}

// Computes the path of the beam
void Sub_0804570C(struct Enemy *enemy)
{
    struct Beam *beam = ENEMY_WORK(enemy, Beam);

    switch (enemy->typeId)
    {
    case TYPE_BEAM_UP:
        Sub_08012BAC(&beam->start, enemy->spawnPos.x, enemy->spawnPos.y - 8);
        Sub_08045DA0(enemy);
        Sub_08012B84(&beam->area, beam->start.x - 2, beam->end.y, beam->start.x + 2, beam->start.y);
        break;
    case TYPE_BEAM_DOWN:
        Sub_08012BAC(&beam->start, enemy->spawnPos.x, enemy->spawnPos.y + 8);
        Sub_08045DA0(enemy);
        Sub_08012B84(&beam->area, beam->start.x - 2, beam->start.y, beam->start.x + 2, beam->end.y);
        break;
    case TYPE_BEAM_LEFT:
        Sub_08012BAC(&beam->start, enemy->spawnPos.x - 8, enemy->spawnPos.y);
        Sub_08045DA0(enemy);
        Sub_08012B84(&beam->area, beam->end.x, beam->start.y + 2, beam->start.x, beam->start.y + 2);
        break;
    default:
        Sub_08012BAC(&beam->start, enemy->spawnPos.x + 8, enemy->spawnPos.y);
        Sub_08045DA0(enemy);
        Sub_08012B84(&beam->area, beam->start.x, beam->start.y + 2, beam->end.x, beam->start.y + 2);
        break;
    }
    enemy->pos = beam->start;
    Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
    ENEMY_SYNC_RECTS(enemy);
}

void Sub_08045830(struct Enemy *enemy, s32 restore)
{
    struct Beam *beam = ENEMY_WORK(enemy, Beam);
    s32 i;
    s32 dx, dy;

    beam->sprites[0] = Sub_0801AF20(enemy, 1);
    beam->sprites[0]->oam.bits.priority = Sub_0800FC5C(enemy->gs, 0);
    if (enemy->typeId == TYPE_BEAM_UP || enemy->typeId == TYPE_BEAM_DOWN)
        beam->sprites[0]->tiles = gUnk_082C4AD4;
    else
        beam->sprites[0]->tiles = gUnk_082C4AAC;
    SpriteAnim_Start(beam->sprites[0], 0, 0);
    if (!restore)
        SpriteAnim_ApplyFrame(beam->sprites[0], gUnk_082C4A94);

    for (i = 1; i < BEAM_SEGMENTS; i++)
    {
        beam->sprites[i] = (struct SpriteObj *)Sprite_Alloc(enemy->spawnPos.x, enemy->spawnPos.y, beam->sprites[0]->priority);
        beam->sprites[i]->oam = beam->sprites[0]->oam;
        beam->sprites[i]->centerX = beam->sprites[0]->centerX;
        beam->sprites[i]->centerY = beam->sprites[0]->centerY;
        beam->sprites[i]->useCamera = TRUE;
        SET_TILE(beam->sprites[i], beam->sprites[0]->tileNum);
        SpriteAnim_Start(beam->sprites[i], 0, 0);
    }
    Sub_08045C90(beam, TRUE);
    beam->hasSprites = TRUE;

    dx = 0;
    dy = 0;
    switch (enemy->typeId)
    {
    case TYPE_BEAM_UP:
        dy = -8;
        break;
    case TYPE_BEAM_DOWN:
        dy = 8;
        break;
    case TYPE_BEAM_LEFT:
        dx = -8;
        break;
    case TYPE_BEAM_RIGHT:
        dx = 8;
        break;
    }
    beam->flash = Sprite_CreateRetry(&gUnk_082C4B3C, enemy->spawnPos.x + dx, enemy->spawnPos.y + dy, beam->sprites[0]->priority - 1);
    beam->flash->oam.bits.priority = Sub_0801C170();
    beam->flash->tiles = gUnk_082C4B14;
    beam->flash->useCamera = TRUE;
    beam->flash->hidden = TRUE;
    beam->flash->vramAllocated = TRUE;
    SET_TILE(beam->flash, beam->sprites[0]->tileNum + 4);
    if (!restore)
        SpriteAnim_ApplyFrame(beam->flash, gUnk_082C4AFC);
}

void Sub_080459C0(struct Enemy *enemy, struct Beam *beam)
{
    s32 i;

    if (beam->hasSprites)
    {
        Sub_0801B064(beam->sprites[0]);
        for (i = 1; i < BEAM_SEGMENTS; i++)
            CLEAR_SPRITE(beam->sprites[i]);
        CLEAR_SPRITE(beam->flash);
        beam->hasSprites = FALSE;
    }
}

// Lines the segments up behind the tip
void Sub_08045A00(struct Enemy *enemy)
{
    struct Beam *beam = ENEMY_WORK(enemy, Beam);
    s32 i;

    if (beam->hasSprites)
    {
        switch (enemy->typeId)
        {
        case TYPE_BEAM_UP:
            beam->sprites[0]->x = enemy->pos.x;
            beam->sprites[0]->y = enemy->pos.y + 8;
            for (i = 1; i < BEAM_SEGMENTS; i++)
            {
                beam->sprites[i]->x = beam->sprites[0]->x;
                beam->sprites[i]->y = beam->sprites[0]->y + i * 16;
            }
            break;
        case TYPE_BEAM_DOWN:
            beam->sprites[0]->x = enemy->pos.x;
            beam->sprites[0]->y = enemy->pos.y - 8;
            for (i = 1; i < BEAM_SEGMENTS; i++)
            {
                beam->sprites[i]->x = beam->sprites[0]->x;
                beam->sprites[i]->y = beam->sprites[0]->y - i * 16;
            }
            break;
        case TYPE_BEAM_LEFT:
            beam->sprites[0]->x = enemy->pos.x + 8;
            beam->sprites[0]->y = enemy->pos.y;
            for (i = 1; i < BEAM_SEGMENTS; i++)
            {
                beam->sprites[i]->x = beam->sprites[0]->x + i * 16;
                beam->sprites[i]->y = beam->sprites[0]->y;
            }
            break;
        default:
            beam->sprites[0]->x = enemy->pos.x - 8;
            beam->sprites[0]->y = enemy->pos.y;
            for (i = 1; i < BEAM_SEGMENTS; i++)
            {
                beam->sprites[i]->x = beam->sprites[0]->x - i * 16;
                beam->sprites[i]->y = beam->sprites[0]->y;
            }
            break;
        }
    }
}

// Rectangle covered by a segment
void Sub_08045AEC(struct Enemy *enemy, struct SpriteObj *sprite, struct MapRect *out)
{
    struct MapOffset pos;

    if (enemy->typeId == TYPE_BEAM_UP || enemy->typeId == TYPE_BEAM_DOWN)
    {
        Sub_08012BAC(&pos, sprite->x, sprite->y);
        Sub_08012C08(out, &pos, 2, 8);
    }
    else
    {
        Sub_08012BAC(&pos, sprite->x, sprite->y);
        Sub_08012C08(out, &pos, 8, 2);
    }
}

// Updates the rectangles, clipped to the path
void Sub_08045B40(struct Enemy *enemy)
{
    struct Beam *beam = ENEMY_WORK(enemy, Beam);

    switch (enemy->typeId)
    {
    case TYPE_BEAM_UP:
        Sub_08012B84(&enemy->body, enemy->pos.x - 2, enemy->pos.y, enemy->pos.x + 2, enemy->pos.y + BEAM_LENGTH);
        if (enemy->body.top < beam->end.y)
            enemy->body.top = beam->end.y;
        if (enemy->body.bottom > beam->start.y)
            enemy->body.bottom = beam->start.y;
        break;
    case TYPE_BEAM_DOWN:
        Sub_08012B84(&enemy->body, enemy->pos.x - 2, enemy->pos.y - BEAM_LENGTH, enemy->pos.x + 2, enemy->pos.y);
        if (enemy->body.top < beam->start.y)
            enemy->body.top = beam->start.y;
        if (enemy->body.bottom > beam->end.y)
            enemy->body.bottom = beam->end.y;
        break;
    case TYPE_BEAM_LEFT:
        Sub_08012B84(&enemy->body, enemy->pos.x, enemy->pos.y - 2, enemy->pos.x + BEAM_LENGTH, enemy->pos.y + 2);
        if (enemy->body.left < beam->end.x)
            enemy->body.left = beam->end.x;
        if (enemy->body.right > beam->start.x)
            enemy->body.right = beam->start.x;
        break;
    default:
        Sub_08012B84(&enemy->body, enemy->pos.x - BEAM_LENGTH, enemy->pos.y - 2, enemy->pos.x, enemy->pos.y + 2);
        if (enemy->body.left < beam->start.x)
            enemy->body.left = beam->start.x;
        if (enemy->body.right > beam->end.x)
            enemy->body.right = beam->end.x;
        break;
    }
    ENEMY_SYNC_RECTS(enemy);
}

void Sub_08045C90(struct Beam *beam, s32 hidden)
{
    s32 i;

    if (beam->hasSprites)
    {
        for (i = 0; i < BEAM_SEGMENTS; i++)
            beam->sprites[i]->hidden = hidden;
    }
}

// Hides the segments outside the path
void Sub_08045CB4(struct Enemy *enemy)
{
    struct Beam *beam = ENEMY_WORK(enemy, Beam);
    s32 i;

    if (beam->hasSprites)
    {
        switch (enemy->typeId)
        {
        case TYPE_BEAM_UP:
            for (i = 0; i < BEAM_SEGMENTS; i++)
            {
                if (enemy->pos.y + i * 16 < beam->end.y - 16)
                    beam->sprites[i]->hidden = TRUE;
            }
            break;
        case TYPE_BEAM_DOWN:
            for (i = 0; i < BEAM_SEGMENTS; i++)
            {
                if (enemy->pos.y - i * 16 > beam->end.y + 16)
                    beam->sprites[i]->hidden = TRUE;
            }
            break;
        case TYPE_BEAM_LEFT:
            for (i = 0; i < BEAM_SEGMENTS; i++)
            {
                if (enemy->pos.x + i * 16 < beam->end.x - 16)
                    beam->sprites[i]->hidden = TRUE;
            }
            break;
        default:
            for (i = 0; i < BEAM_SEGMENTS; i++)
            {
                if (enemy->pos.x - i * 16 > beam->end.x + 16)
                    beam->sprites[i]->hidden = TRUE;
            }
            break;
        }
        for (i = 1; i < BEAM_SEGMENTS; i++)
        {
            if (beam->travelled < i * 16)
                beam->sprites[i]->hidden = TRUE;
        }
    }
}

// Finds the wall the beam runs into
void Sub_08045DA0(struct Enemy *enemy)
{
    struct Beam *beam = ENEMY_WORK(enemy, Beam);
    s32 i;
    s32 distance, start;

    switch (enemy->typeId)
    {
    case TYPE_BEAM_UP:
        for (i = 1; ; i++)
        {
            if (Sub_0800CFA0(enemy->gs, beam->start.x, beam->start.y - i * 16))
            {
                Sub_08012BAC(&beam->end, enemy->spawnPos.x, beam->start.y - (i - 1) * 16);
                break;
            }
        }
        break;
    case TYPE_BEAM_DOWN:
        for (i = 1; ; i++)
        {
            if (Sub_0800CFA0(enemy->gs, beam->start.x, beam->start.y + i * 16))
            {
                Sub_08012BAC(&beam->end, enemy->spawnPos.x, beam->start.y + i * 16);
                break;
            }
        }
        break;
    case TYPE_BEAM_LEFT:
        for (i = 1; ; i++)
        {
            if (Sub_0800CFA0(enemy->gs, beam->start.x - i * 16, beam->start.y))
            {
                Sub_08012BAC(&beam->end, beam->start.x - (i - 1) * 16, enemy->spawnPos.y);
                break;
            }
        }
        break;
    default:
        for (i = 1; ; i++)
        {
            if (Sub_0800CFA0(enemy->gs, beam->start.x + i * 16, beam->start.y))
            {
                Sub_08012BAC(&beam->end, beam->start.x + i * 16, enemy->spawnPos.y);
                break;
            }
        }
        break;
    }

    if (enemy->typeId == TYPE_BEAM_LEFT || enemy->typeId == TYPE_BEAM_RIGHT)
    {
        distance = abs(beam->start.x);
        start = distance - BEAM_LENGTH;
        distance = start - abs(beam->end.x);
    }
    else
    {
        distance = abs(beam->start.y);
        start = distance - BEAM_LENGTH;
        distance = start - abs(beam->end.y);
    }
    beam->duration = (abs(distance) << 8) / BEAM_SPEED;
}

// Ends the beam at an object standing in the way
void Sub_08045EF4(struct Enemy *enemy)
{
    struct Beam *beam = ENEMY_WORK(enemy, Beam);
    struct Enemy *other;
    s32 pos;

    if (!beam->blocked)
    {
        pos = 0;
        other = Sub_0801BCE0(&pos, 10, &enemy->body);
        if (other != NULL)
        {
            switch (enemy->typeId)
            {
            case TYPE_BEAM_UP:
                beam->end.y = other->body.bottom;
                break;
            case TYPE_BEAM_DOWN:
                beam->end.y = other->body.top - 5;
                break;
            case TYPE_BEAM_LEFT:
                beam->end.x = other->body.right;
                break;
            default:
                beam->end.x = other->body.left;
                break;
            }
            beam->blocked = TRUE;
        }
    }
}

// Derives the period from the two longest delays in the group
void Sub_08045F68(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BeamTimer *timer = ENEMY_WORK(enemy, BeamTimer);
    struct EnemySpawn beam;
    struct BeamDelays delays;
    s32 period;
    s32 count;
    s32 pos;
    u32 index;
    u32 i;
    u32 type;

    timer->group = spawn->param;
    delays.longest = -1;
    delays.second = -1;
    period = 0;
    count = 0;
    for (i = 0; i < ARRAY_COUNT(gUnk_082C4B40); i++)
    {
        type = gUnk_082C4B40[i];
        pos = 0;
        while ((index = Sub_08012310(enemy->gs, type, &pos, spawn->param, 1)) != 0xFF)
        {
            Sub_0801BDC8(enemy->gs, index);
            Sub_08012710(enemy->gs, index, &beam);
            if (delays.longest < (u8)beam.param)
            {
                delays.second = delays.longest;
                delays.longest = (u8)beam.param;
            }
            else if (delays.second < (u8)beam.param)
            {
                delays.second = (u8)beam.param;
            }
            count++;
        }
    }
    if (delays.longest != -1 && delays.second != -1)
    {
        period = (delays.longest - delays.second) * count;
        if (period < delays.longest)
            period = delays.longest + 20;
    }
    if (count == 1)
        timer->period = 60;
    else
        timer->period = period;
    Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
    ENEMY_SYNC_RECTS(enemy);
}

void Sub_08046060(struct Enemy *enemy)
{
    struct BeamTimer *timer = ENEMY_WORK(enemy, BeamTimer);

    timer->timer++;
    if (timer->timer > timer->period)
        timer->timer = 0;
    switch (timer->state)
    {
    case 0:
        if (timer->beamCount == timer->offScreenCount)
        {
            timer->finished = TRUE;
            timer->state++;
        }
        else
        {
            timer->offScreenCount = 0;
        }
        break;
    default:
        Sub_0801B1C4(enemy);
        break;
    }
}

// ---------------------------------------------------------------- Flame jets

#define FLAME_OFF_FRAMES     60
#define FLAME_GROW_FRAMES    6
#define FLAME_ON_FRAMES      60
#define FLAME_SHRINK_FRAMES  12
#define FLAME_PERIOD         (FLAME_OFF_FRAMES + FLAME_GROW_FRAMES + FLAME_ON_FRAMES + FLAME_SHRINK_FRAMES)

#define FLAME_FRAME_DELAY    3

void Sub_080460A4(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Flame *flame = ENEMY_WORK(enemy, Flame);
    u32 offset = spawn->param >> 8;
    u32 dir;
    u32 time;
    s32 frame, delay;

    switch (spawn->param & 0xFF)
    {
    case 0:
        dir = 0;
        enemy->pos.y -= 23;
        break;
    case 1:
        dir = 1;
        enemy->pos.y += 23;
        break;
    case 2:
        dir = 2;
        enemy->pos.x -= 23;
        break;
    default:
        dir = 3;
        enemy->pos.x += 23;
        break;
    }

    time = Mod(Game_GetPlayTime() + offset, FLAME_PERIOD);
    if (time < FLAME_OFF_FRAMES)
    {
        flame->anim = FLAME_OFF;
    }
    else if (time < FLAME_OFF_FRAMES + FLAME_GROW_FRAMES)
    {
        flame->anim = FLAME_GROW;
        time -= FLAME_OFF_FRAMES;
    }
    else if (time < FLAME_OFF_FRAMES + FLAME_GROW_FRAMES + FLAME_ON_FRAMES)
    {
        flame->anim = FLAME_ON;
        time -= FLAME_OFF_FRAMES + FLAME_GROW_FRAMES;
    }
    else
    {
        flame->anim = FLAME_SHRINK;
        time -= FLAME_OFF_FRAMES + FLAME_GROW_FRAMES + FLAME_ON_FRAMES;
    }
    frame = Div(time, FLAME_FRAME_DELAY);
    delay = FLAME_FRAME_DELAY - Mod(time, FLAME_FRAME_DELAY);

    Sub_08046334(enemy, dir);
    SpriteAnim_Start(flame->sprite, frame, delay);
    SpriteAnim_Update(flame->sprite, gUnk_082C6C10[flame->anim]);
    flame->dir = dir;
    if (dir <= 1)
        Sub_08012C08(&enemy->body, &enemy->pos, 7, 15);
    else
        Sub_08012C08(&enemy->body, &enemy->pos, 15, 7);
    ENEMY_SYNC_RECTS(enemy);
}

void Sub_080461B8(struct Enemy *enemy)
{
    struct Flame *flame = ENEMY_WORK(enemy, Flame);

    switch (flame->anim)
    {
    case FLAME_OFF:
        flame->state = FLAME_OFF;
        break;
    case FLAME_GROW:
        flame->state = FLAME_GROW;
        break;
    case FLAME_ON:
        flame->state = FLAME_ON;
        break;
    case FLAME_SHRINK:
        flame->state = FLAME_SHRINK;
        break;
    case FLAME_SHRINK + 1:
    default:
        flame->state = FLAME_OFF;
        flame->anim = FLAME_OFF;
        break;
    }

    Sub_08046368(enemy, flame);
    SpriteAnim_Update(flame->sprite, gUnk_082C6C10[flame->anim]);
    if (flame->sprite->anim.event == ANIM_EVENT_END)
    {
        if (flame->anim == FLAME_OFF)
            Sub_08076360(enemy->gs, &enemy->body, 307);
        SpriteAnim_Start(flame->sprite, 0, 0);
        flame->anim++;
    }
    if (flame->dir == 1)
        flame->sprite->oam.bits.matrixNum = 16;
    else if (flame->dir == 2)
        flame->sprite->oam.bits.matrixNum = 8;
}

void Sub_08046284(struct Enemy *enemy)
{
    Sub_0801B064(ENEMY_WORK(enemy, Flame)->sprite);
}

void Sub_08046290(struct Enemy *enemy)
{
    struct Flame *flame = ENEMY_WORK(enemy, Flame);

    Sub_0801BF48(&flame->savedAnim, flame->sprite);
    Sub_0801B064(flame->sprite);
}

void Sub_080462A8(struct Enemy *enemy)
{
    struct Flame *flame = ENEMY_WORK(enemy, Flame);

    Sub_08046334(enemy, flame->dir);
    Sub_0801BF58(&flame->savedAnim, flame->sprite);
    SpriteAnim_ApplyFrame(flame->sprite, gUnk_082C6C10[flame->anim]);
    Sub_08046368(enemy, flame);
    if (flame->dir == 1)
        flame->sprite->oam.bits.matrixNum = 16;
    else if (flame->dir == 2)
        flame->sprite->oam.bits.matrixNum = 8;
}

u32 Sub_08046314(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct Flame *flame = ENEMY_WORK(enemy, Flame);
    u32 result;

    if (flame->state == FLAME_ON)
    {
        Sub_0801C128(enemy, hit, 0);
        result = TRUE;
    }
    else
    {
        result = FALSE;
    }
    return result;
}

void Sub_08046334(struct Enemy *enemy, u32 dir)
{
    struct Flame *flame = ENEMY_WORK(enemy, Flame);
    s32 shapeSize = 6;

    if (dir <= 1)
        shapeSize = 10;
    flame->sprite = Sub_0801AF20(enemy, shapeSize);
    if (dir <= 1)
        flame->sprite->tiles = gUnk_082C6CA0;
    else
        flame->sprite->tiles = gUnk_082C6C20;
}

void Sub_08046368(struct Enemy *enemy, struct Flame *flame)
{
    Sub_0801AEF0(enemy, flame->sprite);
}
