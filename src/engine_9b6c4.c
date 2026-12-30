#include "engine_9b6c4.h"

#define SOUND_BREAK             0x66
#define SOUND_PIECE_FLIES       0x6A
#define SOUND_NOTICE            0xE1
#define SOUND_HUM               0xE2

#define SPLITTER_PRIORITY       100
#define HUM_INTERVAL            40
#define FLIGHT_TIME             24

// The part of struct Player used here
struct Player
{
    /* 0x000 */ u8 unk000[0x17C];
    /* 0x17C */ union EnemyCoord deltaY;
};

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern struct Player *Sub_08011720(struct GameState *gs);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);      // Position of the player
extern bool32 Sub_08076384(struct GameState *gs, const struct MapRect *rect, s32 song);
extern void Sub_0809C49C(struct Enemy *enemy);
extern void Sub_0809C4EC(struct Enemy *enemy, s32 effect);
extern void Sub_0809C52C(u32 anim, struct Splitter *work);
extern void Sub_0809C554(struct Enemy *enemy, s32 piece);
extern bool32 Sub_0809C5C4(struct SpriteObj *sprite);
extern s32 Sub_0809C644(struct Enemy *enemy, struct Splitter *work);
extern bool32 Sub_0809C6DC(struct Enemy *enemy, struct Splitter *work);
extern void Sub_0809C6FC(struct Enemy *enemy);
extern void Sub_0809C778(struct Enemy *enemy, struct Splitter *work);
extern bool32 Sub_0809C878(struct Enemy *enemy, struct Splitter *work);
extern void Sub_0809C8B4(struct Enemy *enemy);
extern void Sub_0809C964(struct Enemy *enemy, struct Splitter *work, u8 piece);

// 0x0809B6C4
void Sub_0809B6C4(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Splitter *work = ENEMY_WORK(enemy, Splitter);
    s32 i;

    Sub_0801C194(enemy);
    if (enemy->direction == 2)
        work->isFlipped = FALSE;
    else
        work->isFlipped = TRUE;
    Sub_08012C08(&enemy->body, &enemy->pos, 14, 14);
    enemy->hitRect = enemy->body;
    enemy->drillRect = enemy->body;
    work->sprite = Sub_0801AF20(enemy, 2);
    work->sprite->priority = SPLITTER_PRIORITY;
    for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
    {
        work->unk5C[i] = 0;
        work->pieceFlipped[i] = 0;
    }
    work->isBroken = FALSE;
    ENEMY_PHASE(enemy) = SPLITTER_IDLE;
    work->anim = SPLITTER_ANIM_NORMAL;
    work->isGuarding = FALSE;
    work->seesPlayer = FALSE;
    work->unk70 = 0;
    work->soundTimer = 0;
    work->unk71 = 0;
}

// 0x0809B7A4
void Sub_0809B7A4(struct Enemy *enemy)
{
    struct Splitter *work = ENEMY_WORK(enemy, Splitter);
    struct Player *player = Sub_08011720(enemy->gs);
    s32 i;

    if (!gUnk_083EC30C[ENEMY_PHASE(enemy)](enemy, work))
        return;

    Sub_0809C6FC(enemy);
    if (enemy->direction == 2)
        work->isFlipped = FALSE;
    else
        work->isFlipped = TRUE;
    if (work->isBroken)
    {
        for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
        {
            if (work->effects[i] != NULL)
            {
                SpriteAnim_Update(work->effects[i], gUnk_083EC308[0]);
                if (work->effects[i]->anim.event == 1)
                {
                    Sub_0801B064(work->effects[i]);
                    work->effects[i] = NULL;
                }
            }
            if (work->pieceState[i] == PIECE_GONE)
                continue;
            if (work->pieceState[i] != PIECE_FLYING)
            {
                SpriteAnim_Update(work->pieces[i], gUnk_083EC2F8[work->pieceAnim[i]][work->isFlipped]);
                if (Sub_0809C878(enemy, work) == TRUE)
                    work->pieces[i]->y += player->deltaY.part.pixel;
            }
            else
            {
                SpriteAnim_Update(work->pieces[i], gUnk_083EC2F8[work->pieceAnim[i]][work->pieceFlipped[i]]);
            }
            if (Sub_0809C5C4(work->pieces[i]) == TRUE)
                work->pieces[i]->hidden = FALSE;
            else
                work->pieces[i]->hidden = TRUE;
        }
        if (Sub_0809C6DC(enemy, work) == TRUE)
        {
            work->sprite->hidden = TRUE;
            ENEMY_PHASE(enemy) = SPLITTER_DELETE;
        }
        else
        {
            if (Sub_0809C878(enemy, work) == TRUE)
                enemy->pos.y += player->deltaY.part.pixel;
            Sub_0801AEF0(enemy, work->sprite);
            work->sprite->hidden = TRUE;
        }
    }
    else
    {
        Sub_0801AEF0(enemy, work->sprite);
        SpriteAnim_Update(work->sprite, gUnk_083EC2E0[work->anim][work->isFlipped]);
        if (work->anim == SPLITTER_ANIM_HURT)
            Sub_0801B09C(work->sprite, 1);
    }
}

// 0x0809B998
bool32 Sub_0809B998(struct Enemy *enemy, struct MapRect *rect)
{
    struct Splitter *work = ENEMY_WORK(enemy, Splitter);
    struct MapRect player;
    struct MapRect piece;
    struct MapOffset pos;
    bool32 isTouching;
    s32 i;

    Sub_0802E57C(enemy->gs, &player);
    if (work->isBroken)
    {
        isTouching = FALSE;
        for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
        {
            if (work->pieceState[i] == PIECE_GONE)
                continue;
            pos.x = work->pieces[i]->x + work->pieces[i]->offsetX;
            pos.y = work->pieces[i]->y + work->pieces[i]->offsetY;
            Sub_08012C08(&piece, &pos, 8, 8);
            if (Sub_08012D78(&player, &piece) == TRUE)
            {
                if (work->pieceState[i] == PIECE_FLYING)
                    Sub_0809C554(enemy, i);
                isTouching = TRUE;
            }
            if (isTouching)
                return TRUE;
        }
    }
    else if (Sub_08012D78(&player, &enemy->body) == TRUE)
    {
        work->timer = 0;
        ENEMY_PHASE(enemy) = SPLITTER_IDLE;
        return TRUE;
    }
    return FALSE;
}

// 0x0809BA7C
u32 Sub_0809BA7C(struct Enemy *enemy, struct EnemyHit *hit)
{
    s32 index;

    if (ENEMY_WORK(enemy, Splitter)->isBroken)
        index = 1;
    else
        index = 0;
    Sub_0801C128(enemy, hit, index);
    return 1;
}

// 0x0809BA9C
u32 Sub_0809BA9C(struct Enemy *enemy, struct DrillHit *hit)
{
    struct Splitter *work = ENEMY_WORK(enemy, Splitter);
    u32 result;
    u32 i;

    if (work->isGuarding || work->isBroken)
        return 0;

    result = Sub_0801B5D0(enemy, hit);
    if (result == 2)
    {
        Sub_0801B0B4(enemy->index);
        work->timer = 0;
        work->isBroken = TRUE;
        ENEMY_PHASE(enemy) = SPLITTER_BREAK;
        for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
        {
            work->pieceState[i] = PIECE_WAITING;
            work->pieceAnim[i] = 0;
        }
        Sub_0809C49C(enemy);
        Sub_08029E54(SOUND_BREAK);
        Sub_0809C4EC(enemy, 0);
        work->effects[0]->offsetX = 8;
    }
    else if (result == 1)
    {
        work->timer = 0;
        Sub_0809C52C(SPLITTER_ANIM_HURT, work);
        ENEMY_PHASE(enemy) = SPLITTER_HURT;
    }
    return result;
}

// 0x0809BB44
void Sub_0809BB44(struct Enemy *enemy)
{
    struct Splitter *work = ENEMY_WORK(enemy, Splitter);
    s32 i;

    work->sprite = Sub_0801AF20(enemy, 2);
    work->sprite->priority = SPLITTER_PRIORITY;
    work->sprite->tiles = gUnk_083EC178;
    Sub_0801AEF0(enemy, work->sprite);
    SpriteAnim_ApplyFrame(work->sprite, gUnk_083EC2E0[work->anim][work->isFlipped]);
    if (work->isBroken)
    {
        Sub_0809C49C(enemy);
        for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
        {
            if (work->pieceState[i] != PIECE_GONE)
            {
                work->pieces[i]->x = work->piecePos[i].x;
                work->pieces[i]->y = work->piecePos[i].y;
                work->pieces[i]->offsetX = work->pieceOffset[i].x;
                work->pieces[i]->offsetY = work->pieceOffset[i].y;
            }
        }
        if (ENEMY_PHASE(enemy) == SPLITTER_BREAK_2)
        {
            Sub_0809C4EC(enemy, 1);
            Sub_0801BF58(&work->savedAnim, work->effects[1]);
        }
    }
    Sub_0809C8B4(enemy);
}

// 0x0809BC00
void Sub_0809BC00(struct Enemy *enemy)
{
    struct Splitter *work = ENEMY_WORK(enemy, Splitter);
    s32 i;

    Sub_0801B064(work->sprite);
    if (work->isBroken)
    {
        for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
        {
            if (work->pieceState[i] != PIECE_GONE)
            {
                work->piecePos[i].x = work->pieces[i]->x;
                work->piecePos[i].y = work->pieces[i]->y;
                work->pieceOffset[i].x = work->pieces[i]->offsetX;
                work->pieceOffset[i].y = work->pieces[i]->offsetY;
                Sub_0801B064(work->pieces[i]);
            }
            if (work->effects[i] != NULL)
            {
                Sub_0801B064(work->effects[i]);
                work->effects[i] = NULL;
            }
        }
    }
}

// 0x0809BC88
void Sub_0809BC88(struct Enemy *enemy)
{
    struct Splitter *work = ENEMY_WORK(enemy, Splitter);

    if (work->effects[1] != NULL)
        Sub_0801BF48(&work->savedAnim, work->effects[1]);
    Sub_0809BC00(enemy);
}

// 0x0809BCA8
u32 Sub_0809BCA8(struct Enemy *enemy)
{
    return 0;
}

// 0x0809BCAC
u32 Sub_0809BCAC(struct Enemy *enemy)
{
    return 0;
}

// 0x0809BCB0
bool32 Sub_0809BCB0(struct Enemy *enemy, struct Splitter *work)
{
    struct MapOffset player;
    struct MapRect view;
    s32 i;
    s32 moveX;
    s32 time;
    s16 x;
    s16 y;

    Sub_080117BC(enemy->gs, &player);
    if (work->isBroken)
    {
        work->timer++;
        moveX = Sub_0809C644(enemy, work);
        for (i = 0; i < SPLITTER_PIECE_COUNT; i++)
        {
            if (work->pieceState[i] != PIECE_WAITING)
                continue;
            if (work->soundTimer >= HUM_INTERVAL)
            {
                Sub_08029E54(SOUND_HUM);
                work->soundTimer = 0;
            }
            work->pieces[i]->x += moveX;
            work->pieces[i]->y += Sin(work->angle, 2);
            if (gUnk_083E9F24[work->pieceOrder[i]] == work->timer)
            {
                work->pieceState[i] = PIECE_FLYING;
                Sub_0809C964(enemy, work, i);
                SpriteAnim_Start(work->pieces[i], 0, 0);
                Sub_08029E54(SOUND_PIECE_FLIES);
                x = work->pieces[i]->x + work->pieces[i]->offsetX;
                y = work->pieces[i]->y + work->pieces[i]->offsetY;
                time = FLIGHT_TIME - gUnk_083E9F4E[work->pieceOrder[i]];
                work->pieceSpeed[i].x = (player.x - x) / time;
                work->pieceSpeed[i].y = (player.y - y) / time;
            }
        }
        work->angle += 10;
    }
    else
    {
        Sub_0800E014(enemy->gs, &view);
        if (view.left < enemy->body.left && view.right > enemy->body.right)
        {
            if (player.y < enemy->pos.y)
            {
                if (view.top < enemy->body.top && view.bottom > enemy->body.bottom - 16)
                    work->seesPlayer = TRUE;
            }
            else
            {
                if (view.top < enemy->body.top + 16 && view.bottom > enemy->body.bottom)
                    work->seesPlayer = TRUE;
            }
        }
        if (Player_GetDrillGear(enemy->gs) == 3)
        {
            Sub_0809C52C(SPLITTER_ANIM_GUARD, work);
            work->isGuarding = TRUE;
        }
        else if (work->seesPlayer)
        {
            Sub_0809C52C(SPLITTER_ANIM_NORMAL, work);
            work->isGuarding = FALSE;
            Sub_08029E54(SOUND_NOTICE);
            Sub_0801C194(enemy);
            ENEMY_PHASE(enemy) = SPLITTER_ATTACK;
            work->soundTimer = 0;
            return TRUE;
        }
        Sub_0809C778(enemy, work);
        if (work->soundTimer >= HUM_INTERVAL)
        {
            Sub_08076384(enemy->gs, &enemy->body, SOUND_HUM);
            work->soundTimer = 0;
        }
    }
    work->soundTimer++;
    return TRUE;
}
