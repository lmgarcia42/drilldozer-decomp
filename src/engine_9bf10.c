#include "engine_9bf10.h"

#define SOUND_BREAK             0x66
#define SOUND_HUM               0xE2

#define SPLITTER_PRIORITY       100
#define HUM_INTERVAL            40
#define SPLITTER_SPEED          0x10000
#define MAX_RADIUS              0xA00

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);      // Position of the player
extern void Sub_0802E7C4(struct GameState *gs, struct MapOffset *out);      // Position of the drill
extern bool32 Sub_08048AE8(struct GameState *gs, const struct SpriteObj *sprite, u8 halfWidth, u8 halfHeight);

// 0x0809BF10
// Flies at the player
bool32 Sub_0809BF10(struct Enemy *enemy, struct Splitter *work)
{
    struct MapOffset drill;
    s32 speed;
    s32 deltaX;
    s32 deltaY;
    s32 distX;
    s32 time;

    if (++work->soundTimer >= HUM_INTERVAL)
    {
        Sub_08029E54(SOUND_HUM);
        work->soundTimer = 0;
    }
    Sub_0801C194(enemy);
    Sub_0802E7C4(enemy->gs, &drill);
    speed = Player_GetDrillGear(enemy->gs);
    if (speed == 2)
        speed = 6;
    else if (speed == 1)
        speed = 5;
    else
        speed = 4;

    deltaX = drill.x - enemy->pos.x;
    distX = deltaX;
    if (deltaX < 0)
        distX = -deltaX;
    deltaY = drill.y - enemy->pos.y;
    if (deltaY < 0)
        deltaY = -deltaY;
    time = (distX + deltaY) / speed;
    enemy->speed.x.part.pixel = deltaX / time;
    enemy->speed.y.part.pixel = (drill.y - enemy->pos.y) / time;
    enemy->speed.x.part.frac = 0;
    enemy->speed.y.part.frac = 0;
    Sub_0801C1C8(enemy);
    if (Player_GetDrillGear(enemy->gs) == 3)
    {
        Sub_0809C52C(SPLITTER_ANIM_GUARD, work);
        work->isGuarding = TRUE;
        ENEMY_PHASE(enemy) = SPLITTER_IDLE;
    }
    return TRUE;
}

// 0x0809BFFC
bool32 Sub_0809BFFC(struct Enemy *enemy, struct Splitter *work)
{
    if (++work->timer > 3)
    {
        work->timer = 0;
        Sub_08029E54(SOUND_BREAK);
        Sub_0809C4EC(enemy, 1);
        work->effects[1]->offsetX = -8;
        ENEMY_PHASE(enemy) = SPLITTER_BREAK_2;
    }
    return TRUE;
}

// 0x0809C040
// Falls until the explosion is over
bool32 Sub_0809C040(struct Enemy *enemy, struct Splitter *work)
{
    struct MapOffset player;

    Sub_080117BC(enemy->gs, &player);
    if (work->effects[1] != NULL)
    {
        if (player.y - 80 > work->effects[1]->y)
        {
            work->effects[1]->y += 8;
            if (work->effects[0] != NULL)
                work->effects[0]->y += 8;
            work->pieces[0]->y += 8;
            work->pieces[1]->y += 8;
            work->pieces[2]->y += 8;
            work->pieces[3]->y += 8;
            enemy->pos.y += 8;
        }
    }
    else
    {
        SPLITTER_MOTION(work)->random = Random();
        work->timer = 0;
        SPLITTER_MOTION(work)->radius = 0x100;
        SPLITTER_MOTION(work)->angle[0] = 0;
        SPLITTER_MOTION(work)->angle[1] = 0x40;
        SPLITTER_MOTION(work)->angle[2] = 0x80;
        SPLITTER_MOTION(work)->angle[3] = 0xC0;
        SPLITTER_MOTION(work)->spinTime = 0;
        Sub_0809C2D4(work);
        ENEMY_PHASE(enemy) = SPLITTER_SPIN;
    }
    return TRUE;
}

// 0x0809C0F0
// The pieces circle each other and rise to the ceiling
bool32 Sub_0809C0F0(struct Enemy *enemy, struct Splitter *work)
{
    struct SpriteObj sprite;
    s32 rise = gUnk_083E9F63[SPLITTER_MOTION(work)->spinTime];
    s32 i;

    if (SPLITTER_MOTION(work)->spinTime < 18)
        SPLITTER_MOTION(work)->spinTime++;
    for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
    {
        SPLITTER_MOTION(work)->angle[i] -= 28;
        work->pieces[i]->offsetX = Sin(SPLITTER_MOTION(work)->angle[i], SPLITTER_MOTION(work)->radius >> 8);
        work->pieces[i]->offsetY = Cos(SPLITTER_MOTION(work)->angle[i], SPLITTER_MOTION(work)->radius >> 8);
        sprite = *work->pieces[0];
        sprite.y -= 52;
        sprite.y -= rise;
        if (Sub_08048AE8(enemy->gs, &sprite, 16, 16) != TRUE)
        {
            Sub_0809C1E4(enemy, work);
            work->timer = 0;
            ENEMY_PHASE(enemy) = SPLITTER_SPREAD;
            return TRUE;
        }
        work->pieces[i]->y -= rise;
    }
    SPLITTER_MOTION(work)->radius += 0x40;
    if (SPLITTER_MOTION(work)->radius > MAX_RADIUS)
        SPLITTER_MOTION(work)->radius = MAX_RADIUS;
    return TRUE;
}

// 0x0809C1E4
// Moves the enemy and all pieces to the center of the circle
void Sub_0809C1E4(struct Enemy *enemy, struct Splitter *work)
{
    s32 i;

    enemy->pos.y = work->pieces[0]->y + work->pieces[0]->offsetY;
    Sub_0801AEF0(enemy, work->sprite);
    for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
    {
        work->pieces[i]->offsetX = 0;
        work->pieces[i]->offsetY = 0;
        Sub_0801AEF0(enemy, work->pieces[i]);
    }
}

// 0x0809C224
// The pieces move to their cells
bool32 Sub_0809C224(struct Enemy *enemy, struct Splitter *work)
{
    s32 i;

    for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
    {
        work->pieces[i]->offsetX += (3 - work->pieceOrder[i] % PIECE_CELL_COLUMNS) * 2;
        work->pieces[i]->offsetY += work->pieceOrder[i] / PIECE_CELL_COLUMNS - 1;
    }
    if (++work->timer == 8)
    {
        Sub_0801C194(enemy);
        work->timer = 0;
        ENEMY_PHASE(enemy) = SPLITTER_BROKEN;
        for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
        {
            work->pieceAnim[i] = 1;
            SpriteAnim_Start(work->pieces[i], 0, 0);
        }
    }
    return TRUE;
}

// 0x0809C2D4
// Chooses a cell for each piece
void Sub_0809C2D4(struct Splitter *work)
{
    s32 i;
    s32 choice;
    s32 random;
    s32 tries;

    for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
    {
        if (i == 0)
        {
            random = SPLITTER_MOTION(work)->random >> 13;
            choice = random % 7;
        }
        else if (i == 1)
        {
            random = (SPLITTER_MOTION(work)->random >> 10) & 7;
            choice = random % 7;
        }
        else if (i == 2)
        {
            for (tries = 0; tries < PIECE_CHOICE_COUNT; tries++)
            {
                random = (SPLITTER_MOTION(work)->random >> 6) & 0xF;
                choice = (random + tries) % PIECE_CHOICE_COUNT;
                if (work->pieceOrder[0] != gUnk_083E9F00[i][choice]
                 && work->pieceOrder[1] != gUnk_083E9F00[i][choice]
                 && work->pieceOrder[0] + PIECE_CELL_COLUMNS != gUnk_083E9F00[i][choice]
                 && work->pieceOrder[1] - PIECE_CELL_COLUMNS != gUnk_083E9F00[i][choice])
                    break;
            }
        }
        else
        {
            for (tries = 0; tries < PIECE_CHOICE_COUNT; tries++)
            {
                random = (SPLITTER_MOTION(work)->random >> 2) & 0xF;
                choice = (random + tries) % PIECE_CHOICE_COUNT;
                if (work->pieceOrder[0] != gUnk_083E9F00[i][choice]
                 && work->pieceOrder[1] != gUnk_083E9F00[i][choice]
                 && work->pieceOrder[2] != gUnk_083E9F00[i][choice]
                 && work->pieceOrder[0] + PIECE_CELL_COLUMNS != gUnk_083E9F00[i][choice]
                 && work->pieceOrder[1] - PIECE_CELL_COLUMNS != gUnk_083E9F00[i][choice])
                    break;
            }
        }
        work->pieceOrder[i] = gUnk_083E9F00[i][choice];
    }
}

// 0x0809C448
bool32 Sub_0809C448(struct Enemy *enemy, struct Splitter *work)
{
    if (++work->timer == 30)
        ENEMY_PHASE(enemy) = SPLITTER_IDLE;
    return TRUE;
}

// 0x0809C46C
bool32 Sub_0809C46C(struct Enemy *enemy, struct Splitter *work)
{
    if (++SPLITTER_MOTION(work)->deleteTimer >= 32)
    {
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
        return FALSE;
    }
    return TRUE;
}

// 0x0809C498
bool32 Sub_0809C498(struct Enemy *enemy, struct Splitter *work)
{
    return FALSE;
}

// 0x0809C49C
void Sub_0809C49C(struct Enemy *enemy)
{
    struct Splitter *work = ENEMY_WORK(enemy, Splitter);
    s32 i;

    for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
    {
        if (work->pieceState[i] == PIECE_GONE)
            continue;
        work->pieces[i] = Sub_0801AF20(enemy, 1);
        work->pieces[i]->priority = SPLITTER_PRIORITY;
        work->pieces[i]->tiles = gUnk_083EC1B0;
        SpriteAnim_Start(work->pieces[i], 0, 0);
        Sub_0801AEF0(enemy, work->pieces[i]);
    }
}

// 0x0809C4EC
void Sub_0809C4EC(struct Enemy *enemy, s32 effect)
{
    struct Splitter *work = ENEMY_WORK(enemy, Splitter);

    work->effects[effect] = Sub_0801AF20(enemy, 2);
    work->effects[effect]->priority = SPLITTER_PRIORITY;
    work->effects[effect]->tiles = gUnk_083EC1F0;
    SpriteAnim_Start(work->effects[effect], 0, 0);
    SpriteAnim_ApplyFrame(work->effects[effect], gUnk_083EC308[0]);
}

// 0x0809C52C
bool32 Sub_0809C52C(u32 anim, struct Splitter *work)
{
    if (anim == work->anim)
        return FALSE;

    SpriteAnim_Start(work->sprite, 0, 0);
    work->anim = anim;
    return TRUE;
}

// 0x0809C554
// Blows up a flying piece
void Sub_0809C554(struct Enemy *enemy, s32 piece)
{
    struct Splitter *work = ENEMY_WORK(enemy, Splitter);

    Sub_0809C4EC(enemy, piece);
    work->effects[piece]->x = work->pieces[piece]->x;
    work->effects[piece]->y = work->pieces[piece]->y;
    work->effects[piece]->offsetX = work->pieces[piece]->offsetX;
    work->effects[piece]->offsetY = work->pieces[piece]->offsetY;
    if (!Sub_0809C5C4(work->effects[piece]))
        work->effects[piece]->hidden = TRUE;
    else
        Sub_08029E54(SOUND_BREAK);
    Sub_0801B064(work->pieces[piece]);
    work->pieceState[piece] = PIECE_GONE;
}

// 0x0809C5C4
// Is the sprite on the screen
bool32 Sub_0809C5C4(struct SpriteObj *sprite)
{
    struct MapRect rect;
    s16 x;
    s16 y;

    Sprite_GetScreenPos(sprite, &x, &y);
    rect.left = x;
    rect.right = x - (u16)sprite->centerX * 2;
    rect.top = y;
    rect.bottom = y - (u16)sprite->centerY * 2;
    if (rect.left >= 240 || rect.right < 0 || rect.top >= 160 || rect.bottom < 0)
        return FALSE;
    return TRUE;
}

// 0x0809C644
// Follows the player while the pieces attack; returns the distance moved
s32 Sub_0809C644(struct Enemy *enemy, struct Splitter *work)
{
    struct MapOffset player;
    s32 speed;
    s32 dir;

    Sub_080117BC(enemy->gs, &player);
    speed = 2;
    if (SPLITTER_MOTION(work)->slowTime != 0)
    {
        SPLITTER_MOTION(work)->slowTime--;
        speed = 1;
    }
    if (enemy->direction == 2)
    {
        if (player.x - 48 < enemy->pos.x)
        {
            dir = -1;
        }
        else
        {
            dir = 1;
            Sub_0801C194(enemy);
            SPLITTER_MOTION(work)->slowTime = 8;
        }
    }
    else
    {
        if (player.x + 48 < enemy->pos.x)
        {
            dir = -1;
            Sub_0801C194(enemy);
            SPLITTER_MOTION(work)->slowTime = 8;
        }
        else
        {
            dir = 1;
        }
    }
    Sub_0801C258(enemy, speed * dir, 0);
    return speed * dir;
}

// 0x0809C6DC
// Are all pieces gone
bool32 Sub_0809C6DC(struct Enemy *enemy, struct Splitter *work)
{
    s32 i;

    for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
    {
        if (work->pieceState[i] != PIECE_GONE)
            return FALSE;
    }
    return TRUE;
}

// 0x0809C6FC
void Sub_0809C6FC(struct Enemy *enemy)
{
    struct Splitter *work = ENEMY_WORK(enemy, Splitter);
    s32 i;
    s16 flightTime;

    for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
    {
        if (work->pieceState[i] == PIECE_FLYING)
        {
            work->pieces[i]->offsetX += work->pieceSpeed[i].x;
            work->pieces[i]->offsetY += work->pieceSpeed[i].y;
            work->unk5C[i]++;
            flightTime = 34 - gUnk_083E9F4E[work->pieceOrder[i]];
            if (work->unk5C[i] == flightTime)
                Sub_0809C554(enemy, i);
        }
    }
}

// 0x0809C778
// Hovers near the player, or back and forth
void Sub_0809C778(struct Enemy *enemy, struct Splitter *work)
{
    struct MapOffset player;
    s32 chance;

    Sub_080117BC(enemy->gs, &player);
    if (work->seesPlayer)
    {
        if (enemy->direction == 2)
        {
            if (player.x - 64 < enemy->pos.x)
            {
                enemy->speed.x.fixed = -SPLITTER_SPEED;
            }
            else
            {
                enemy->speed.x.fixed = SPLITTER_SPEED;
                Sub_0801C194(enemy);
            }
        }
        else
        {
            if (player.x + 64 < enemy->pos.x)
            {
                enemy->speed.x.fixed = -SPLITTER_SPEED;
                Sub_0801C194(enemy);
            }
            else
            {
                enemy->speed.x.fixed = SPLITTER_SPEED;
            }
        }
    }
    else
    {
        if (enemy->direction == 2)
            enemy->speed.x.fixed = -SPLITTER_SPEED;
        else
            enemy->speed.x.fixed = SPLITTER_SPEED;
        if (++SPLITTER_MOTION(work)->turnTimer >= 64)
        {
            SPLITTER_MOTION(work)->turnTimer = 0;
            if (enemy->direction == 2)
                enemy->direction = 3;
            else
                enemy->direction = 2;
        }
    }
    enemy->speed.y.part.pixel = Sin(work->angle, 2);
    enemy->speed.y.part.frac = 0;
    chance = Random() % 10;
    if (chance > 4)
        work->angle += 10;
    Sub_0801C1C8(enemy);
}

// 0x0809C878
// Do the pieces move along with the player
bool32 Sub_0809C878(struct Enemy *enemy, struct Splitter *work)
{
    u8 state;

    if (ENEMY_PHASE(enemy) == SPLITTER_BROKEN || ENEMY_PHASE(enemy) == SPLITTER_SPIN
     || ENEMY_PHASE(enemy) == SPLITTER_SPREAD)
    {
        state = Sub_080118A8(enemy->gs);
        if (state != 0x06 && state != 0x1C && state != 0x25 && state != 0x16 && state != 0x28)
            return TRUE;
    }
    return FALSE;
}

// 0x0809C8B4
void Sub_0809C8B4(struct Enemy *enemy)
{
    struct Splitter *work = ENEMY_WORK(enemy, Splitter);
    s32 i;

    if (work->isBroken)
    {
        for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
        {
            if (work->effects[i] != NULL)
                SpriteAnim_ApplyFrame(work->effects[i], gUnk_083EC308[0]);
            if (work->pieceState[i] == PIECE_GONE)
                continue;
            SpriteAnim_ApplyFrame(work->pieces[i], gUnk_083EC2F8[work->pieceAnim[i]][work->isFlipped]);
            if (Sub_0809C5C4(work->pieces[i]) == TRUE)
                work->pieces[i]->hidden = FALSE;
            else
                work->pieces[i]->hidden = TRUE;
        }
        Sub_0801AEF0(enemy, work->sprite);
        work->sprite->hidden = TRUE;
    }
}

// 0x0809C964
// Chooses the animation of a piece that starts to fly
void Sub_0809C964(struct Enemy *enemy, struct Splitter *work, u8 piece)
{
    struct MapOffset player;

    Sub_080117BC(enemy->gs, &player);
    work->pieceAnim[piece] = 1;
    if (player.x < work->pieces[piece]->x + work->pieces[piece]->offsetX)
        work->pieceFlipped[piece] = FALSE;
    else
        work->pieceFlipped[piece] = TRUE;
    if (player.x < work->pieces[piece]->x + work->pieces[piece]->offsetX
     && player.x + 32 > work->pieces[piece]->x + work->pieces[piece]->offsetX)
    {
        work->pieceFlipped[piece] = FALSE;
        work->pieceAnim[piece] = 0;
    }
    if (player.x > work->pieces[piece]->x + work->pieces[piece]->offsetX
     && player.x - 32 < work->pieces[piece]->x + work->pieces[piece]->offsetX)
    {
        work->pieceFlipped[piece] = FALSE;
        work->pieceAnim[piece] = 0;
    }
}
