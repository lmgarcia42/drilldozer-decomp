#include "engine_44520.h"

// ---------------------------------------------------------------- Bomb crate

#define BOMB_RANGE 31

void Sub_08044520(struct Enemy *enemy)
{
    struct Bomb *bomb = ENEMY_WORK(enemy, Bomb);
    struct MapOffset pos;
    struct MapRect blast;

    switch (bomb->state)
    {
    case BOMB_COVERED:
        if (Sub_0800F870(enemy->gs, enemy->spawnPos.x, enemy->spawnPos.y) == 0)
            bomb->state++;
        break;
    case BOMB_APPEAR:
        Sub_080448B0(enemy);
        bomb->state++;
        // fallthrough
    case BOMB_BURNING:
        bomb->timer++;
        break;
    case BOMB_EXPLODE:
        // Extend the blast in each direction up to the next wall
        pos = enemy->pos;
        while (abs(pos.y - enemy->pos.y) <= BOMB_RANGE)
        {
            pos.y += 16;
            if (Sub_0800CFC4(enemy->gs, &pos) == TRUE && !Sub_0800D838(enemy->gs, pos.x, pos.y))
            {
                pos.y--;
                break;
            }
        }
        blast.bottom = pos.y;

        pos = enemy->pos;
        pos.y--;
        while (abs(pos.y - enemy->pos.y) <= BOMB_RANGE)
        {
            pos.y -= 16;
            if (Sub_0800CFC4(enemy->gs, &pos) == TRUE && !Sub_0800D838(enemy->gs, pos.x, pos.y))
            {
                pos.y += 16;
                break;
            }
        }
        blast.top = pos.y;

        pos = enemy->pos;
        while (abs(pos.x - enemy->pos.x) <= BOMB_RANGE)
        {
            pos.x += 16;
            if (Sub_0800CFC4(enemy->gs, &pos) == TRUE && !Sub_0800D838(enemy->gs, pos.x, pos.y))
            {
                pos.x--;
                break;
            }
        }
        blast.right = pos.x;

        pos = enemy->pos;
        pos.x--;
        while (abs(pos.x - enemy->pos.x) <= BOMB_RANGE)
        {
            pos.x -= 16;
            if (Sub_0800CFC4(enemy->gs, &pos) == TRUE && !Sub_0800D838(enemy->gs, pos.x, pos.y))
            {
                pos.x += 16;
                break;
            }
        }
        blast.left = pos.x;

        Sub_08044914(enemy, &blast);
        Sub_0804495C(enemy, &blast);
        Sub_0804497C(enemy, &blast);
        Sub_08019084(-1, 1, 4, 0, 0x1F);
        enemy->flags ^= ENEMY_CLASS_DESPAWNS >> 1;
        bomb->exploded = TRUE;
        bomb->state = BOMB_EFFECTS;
        // fallthrough
    case BOMB_EFFECTS:
        if (ENEMY_TIMER(enemy) == 0)
        {
            pos.x = enemy->spawnPos.x + gUnk_082C376C[ENEMY_WAIT(enemy)].x;
            pos.y = enemy->spawnPos.y + gUnk_082C376C[ENEMY_WAIT(enemy)].y;
            Sub_0804CEDC(enemy->gs, &pos, 0, 0);
            Sub_0802B56C(enemy->gs, &enemy->pos);
            Sub_08029E54(70);
            ENEMY_TIMER(enemy) = 4;
            if (++ENEMY_WAIT(enemy) == 3)
            {
                Sub_0801B1C4(enemy);
                return;
            }
        }
        else
        {
            ENEMY_TIMER(enemy)--;
        }
        break;
    }

    if (bomb->sprite != NULL)
    {
        SpriteAnim_Update(bomb->sprite, gUnk_082C3754);
        switch (bomb->sprite->anim.event)
        {
        case ANIM_EVENT_NEXT:
        case ANIM_EVENT_LOOP:
            if (gUnk_082C3754[bomb->sprite->anim.index].frame == 2)
                Sub_08029E54(275);
            break;
        case ANIM_EVENT_END:
            if (bomb->state == BOMB_BURNING)
                bomb->state = BOMB_EXPLODE;
            break;
        }
        Sub_080448F4(enemy, bomb);
    }
    Sub_0801C010(enemy, (u32)&bomb->flash);
}

void Sub_0804482C(struct Enemy *enemy)
{
    Sub_080448D8(enemy);
}

void Sub_08044838(struct Enemy *enemy)
{
    struct Bomb *bomb = ENEMY_WORK(enemy, Bomb);

    if (bomb->sprite != NULL)
        Sub_0801BF48(&bomb->anim, bomb->sprite);
    Sub_080448D8(enemy);
}

void Sub_08044854(struct Enemy *enemy)
{
    struct Bomb *bomb = ENEMY_WORK(enemy, Bomb);

    if (bomb->sprite != NULL)
    {
        Sub_080448B0(enemy);
        Sub_0801BF58(&bomb->anim, bomb->sprite);
        SpriteAnim_ApplyFrame(bomb->sprite, gUnk_082C3754);
        Sub_080448F4(enemy, bomb);
    }
}

bool32 Sub_0804488C(void)
{
    return FALSE;
}

u32 Sub_08044890(struct Enemy *enemy)
{
    struct Bomb *bomb = ENEMY_WORK(enemy, Bomb);

    if (bomb->state == BOMB_BURNING)
        Sub_0801BFE4(enemy, (u32)&bomb->flash, 0);
    return 0;
}

void Sub_080448B0(struct Enemy *enemy)
{
    struct Bomb *bomb = ENEMY_WORK(enemy, Bomb);

    bomb->sprite = Sub_0801AF20(enemy, 2);
    SpriteAnim_Start(bomb->sprite, 0, 0);
    SpriteAnim_Update(bomb->sprite, gUnk_082C3754);
}

void Sub_080448D8(struct Enemy *enemy)
{
    struct Bomb *bomb = ENEMY_WORK(enemy, Bomb);

    if (bomb->sprite != NULL)
    {
        Sub_0801BF48(&bomb->anim, bomb->sprite);
        Sub_0801B064(bomb->sprite);
    }
}

void Sub_080448F4(struct Enemy *enemy, struct Bomb *bomb)
{
    Sub_0801AEF0(enemy, bomb->sprite);
    if (bomb->exploded == TRUE)
        bomb->sprite->hidden = bomb->exploded;
}

// Damages the enemies in the blast
void Sub_08044914(struct Enemy *enemy, const struct MapRect *blast)
{
    struct Enemy *other;
    s32 pos = 0;

    while ((other = Sub_0801BC98(&pos, blast)) != NULL)
    {
        if (enemy != other && (other->flags & ENEMY_CLASS_DAMAGEABLE))
            Sub_0801BBB0(other, TRUE, Sub_0801C084(enemy, 2), -1);
    }
}

// Damages the blocks in the blast
void Sub_0804495C(struct Enemy *enemy, const struct MapRect *blast)
{
    Sub_0800F470(enemy->gs, blast, Sub_0801C084(enemy, 1), TRUE);
}

// Damages the player and throws them back
void Sub_0804497C(struct Enemy *enemy, const struct MapRect *blast)
{
    s16 playerPos[2];
    struct MapRect player;
    union EnemyCoord speedX, speedY;

    if (GameState_IsInvincible(enemy->gs) == TRUE)
        return;
    Sub_0802E57C(enemy->gs, &player);
    Sub_0801174C(enemy->gs, &playerPos[0], &playerPos[1]);
    speedX.fixed = 0;
    speedY.fixed = 0;
    if (Sub_08012D78(&player, blast) == TRUE)
    {
        Sub_08048450(enemy->gs, -Sub_0801C084(enemy, 0), &enemy->body, 0);
        if (enemy->pos.x > playerPos[0])
            speedX.part.pixel = -7;
        else
            speedX.part.pixel = 7;
        speedY.part.pixel = -4;
        Sub_080372A4(enemy->gs, &speedX.fixed, &speedY.fixed, 14);
    }
}

bool32 Sub_08044A28(struct Enemy *enemy)
{
    struct Bomb *bomb = ENEMY_WORK(enemy, Bomb);

    if (bomb->state == BOMB_EFFECTS)
        return TRUE;
    return FALSE;
}

// ---------------------------------------------------------------- Hint icon

#define HINT_TILE        200
#define HINT_TILE_COUNT  4

void Sub_08044A3C(void)
{
    gUnk_02035A70 = AllocZeroed(sizeof(struct HintIcon));
}

void Sub_08044A54(void)
{
    if (gUnk_02035A70 != NULL)
    {
        Sub_080066B8(HINT_TILE, HINT_TILE_COUNT);
        CLEAR_SPRITE(gUnk_02035A70->sprite);
        Task_Destroy(gUnk_02035A70->task);
        Free(gUnk_02035A70);
        gUnk_02035A70 = NULL;
    }
}

void Sub_08044A8C(void)
{
    gUnk_02035A70->savedHidden = gUnk_02035A70->sprite->hidden;
    CLEAR_SPRITE(gUnk_02035A70->sprite);
    Sub_080066B8(HINT_TILE, HINT_TILE_COUNT);
}

void Sub_08044AB0(void)
{
    Sub_08044B38(gUnk_02035A70);
    Sprite_QueueTileCopy(gUnk_082C3C7C[gUnk_02035A70->kind * 2 + gUnk_02035A70->frame], OBJ_TILE_ADDR(gUnk_02035A70->sprite->oam.bits.tileNum), HINT_TILE_COUNT * 32);
    Sub_08044CE0(gUnk_02035A70->gs, gUnk_02035A70->sprite);
    gUnk_02035A70->sprite->hidden = gUnk_02035A70->savedHidden;
}

void Sub_08044B08(struct GameState *gs)
{
    gUnk_02035A70->gs = gs;
    Sub_08044B38(gUnk_02035A70);
    gUnk_02035A70->task = Task_Create((TaskFunc)Sub_08044BD4, gUnk_02035A70, 0x5806);
}

void Sub_08044B38(struct HintIcon *icon)
{
    s32 tile;

    gUnk_02035A70->sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_082C3778, 0, 0, 20);
    gUnk_02035A70->sprite->useCamera = TRUE;
    gUnk_02035A70->sprite->hidden = TRUE;
    SpriteAnim_Start(gUnk_02035A70->sprite, 0, 0);
    tile = Sub_080065D0(HINT_TILE, HINT_TILE_COUNT, HINT_TILE_COUNT);
    SET_TILE(gUnk_02035A70->sprite, tile);
}

// Shows the icon of the given kind
void Sub_08044B88(s32 kind)
{
    if (gUnk_02035A70->kind == kind)
    {
        if (gUnk_02035A70->state == HINT_HIDDEN)
            gUnk_02035A70->state = HINT_START;
    }
    else
    {
        gUnk_02035A70->timer = 0;
        gUnk_02035A70->state = HINT_START;
        gUnk_02035A70->kind = kind;
    }
}

void Sub_08044BBC(void)
{
    gUnk_02035A70->state = HINT_HIDDEN;
    gUnk_02035A70->sprite->hidden = TRUE;
}

void Sub_08044BD4(struct Task *task, struct HintIcon *icon)
{
    s32 kind;

    if (GameState_AreTasksStopped(icon->gs) == TRUE || Sub_0800B234(icon->gs, 4) == TRUE)
        return;

    switch (icon->state)
    {
    case HINT_HIDDEN:
        return;
    case HINT_START:
        kind = icon->kind;
        if (kind >= HINT_KIND_COUNT)
        {
            icon->state = HINT_HIDDEN;
            icon->sprite->hidden = TRUE;
        }
        Sprite_QueueTileCopy(gUnk_082C3C7C[icon->kind * 2], OBJ_TILE_ADDR(icon->sprite->oam.bits.tileNum), HINT_TILE_COUNT * 32);
        Sub_08044CE0(icon->gs, icon->sprite);
        icon->sprite->hidden = FALSE;
        icon->sprite->anim.index = 0;
        icon->timer = 0;
        icon->state = HINT_SHOW;
        break;
    case HINT_SHOW:
        icon->sprite->hidden = FALSE;
        if (++icon->timer >= 16)
        {
            icon->timer = 0;
            icon->frame ^= 1;
            Sprite_QueueTileCopy(gUnk_082C3C7C[icon->kind * 2 + icon->frame], OBJ_TILE_ADDR(icon->sprite->oam.bits.tileNum), HINT_TILE_COUNT * 32);
        }
        Sub_08044CE0(icon->gs, icon->sprite);
        break;
    case HINT_BLINK:
        icon->sprite->hidden = TRUE;
        if (++icon->timer == 10)
        {
            icon->timer = 0;
            icon->state = HINT_SHOW;
        }
        break;
    }

    if (!Sub_08044D04(icon->gs) || Sub_080175A8(icon->gs) != 2)
        Sub_08044BBC();
}

void Sub_08044CE0(struct GameState *gs, struct SpriteObj *sprite)
{
    struct MapOffset pos;

    Sub_080117BC(gs, &pos);
    sprite->x = pos.x;
    sprite->y = pos.y - 48;
}

bool32 Sub_08044D04(struct GameState *gs)
{
    switch (Sub_080118A8(gs))
    {
    case 0:
    case 1:
    case 25:
        return TRUE;
    default:
        return FALSE;
    }
}

// ---------------------------------------------------------------- Rails

void Sub_08044D24(struct Enemy *enemy, s32 side, s32 dir, struct RailMover *mover)
{
    Sub_08044D98(enemy, side, dir, mover);
    SpriteAnim_Start(mover->sprite, 0, 0);
    SpriteAnim_Update(mover->sprite, gUnk_082C42F0);
    if (dir == 2)
        mover->sprite->oam.bits.matrixNum = 8;
    else if (dir == 0)
        mover->sprite->oam.bits.matrixNum = 16;
    Sub_0804503C(enemy, mover, side, dir, 0, 240, 16);
}

void Sub_08044D98(struct Enemy *enemy, s32 side, s32 dir, struct RailMover *mover)
{
    mover->sprite = Sub_0801AF20(enemy, 2);
    mover->sprite->oam.bits.priority = Sub_0800FC5C(enemy->gs, 0);
    mover->sprite->tiles = gUnk_082C42F8;
    if (dir == 2)
        mover->sprite->oam.bits.matrixNum = 8;
    else if (dir == 0)
        mover->sprite->oam.bits.matrixNum = 16;
    Sub_0801AEF0(enemy, mover->sprite);
}

s32 Sub_08044E08(struct Enemy *enemy, struct RailMover *mover)
{
    s32 frame;

    if (Sub_0804505C(enemy, mover) != TRUE)
    {
        Sub_0801AEF0(enemy, mover->sprite);
        frame = -1;
    }
    else
    {
        frame = Sub_08044E30(mover);
    }
    return frame;
}

s32 Sub_08044E30(struct RailMover *mover)
{
    s32 frame = mover->frame;

    Sprite_QueueTileCopy(mover->sprite->tiles[frame].tiles, OBJ_TILE_ADDR(mover->sprite->oam.bits.tileNum), mover->sprite->tileCount * 32);
    return frame;
}

void Sub_08044E64(struct RailMover *mover)
{
    Sub_0801B064(mover->sprite);
}

void Sub_08044E70(struct RailMover *mover, s32 framesLeft, s32 frameDelay, s32 frameCount, s32 animDir)
{
    mover->frameDelay = frameDelay;
    mover->framesLeft = framesLeft;
    mover->animDir = animDir;
    if (frameCount == 0)
        frameCount = 3;
    mover->frameCount = frameCount;
}

// Places the enemy on the rail
s32 Sub_08044E8C(struct Enemy *enemy, struct RailMover *mover)
{
    s32 offset = mover->pos * 100 / mover->maxPos * mover->length / 100;

    if (mover->dir == 2 || mover->dir == 0)
        offset = -offset;
    if (mover->dir == 2 || mover->dir == 3)
    {
        enemy->pos.x = enemy->spawnPos.x + offset;
        enemy->pos.y = enemy->spawnPos.y;
    }
    else
    {
        enemy->pos.x = enemy->spawnPos.x;
        enemy->pos.y = enemy->spawnPos.y + offset;
    }
    return offset;
}

// Same, and drags the player along
void Sub_08044EE4(struct Enemy *enemy, struct RailMover *mover)
{
    s32 offset, old;

    if (mover->dir == 2 || mover->dir == 3)
    {
        old = enemy->pos.x - enemy->spawnPos.x;
        offset = Sub_08044E8C(enemy, mover);
        if (enemy->drillHitting)
        {
            offset -= old;
            Sub_08030420(enemy->gs, offset, 0);
        }
    }
    else
    {
        old = enemy->pos.y - enemy->spawnPos.y;
        offset = Sub_08044E8C(enemy, mover);
        if (enemy->drillHitting)
        {
            offset -= old;
            Sub_08030420(enemy->gs, 0, offset);
        }
    }
}

s32 Sub_08044F58(struct RailMover *mover, s32 delta)
{
    if (delta > 0)
    {
        if (mover->pos + delta > mover->maxPos)
            mover->pos = mover->maxPos;
        else
            mover->pos += delta;
    }
    else
    {
        if (mover->pos + delta < 0)
            mover->pos = 0;
        else
            mover->pos += delta;
    }
    Sub_08029E54(167);
    return mover->pos;
}

s32 Sub_08044F98(struct RailMover *mover, s32 delta, s32 side)
{
    if (mover->side == 1)
    {
        if (side == 0)
            delta = -delta;
    }
    else
    {
        if (side == 1)
            delta = -delta;
    }
    return Sub_08044F58(mover, delta);
}

// Position in percent
s32 Sub_08044FBC(struct RailMover *mover)
{
    return Div(mover->pos * 100, mover->maxPos);
}

s32 Sub_08044FD4(s32 gear)
{
    return gear + 1;
}

s32 Sub_08044FD8(struct Enemy *enemy, struct RailMover *mover, s32 gear, s32 side, s32 push)
{
    s32 pos = Sub_08044F98(mover, Sub_08044FD4(gear), side);

    if (push == 0)
        Sub_08044E8C(enemy, mover);
    else
        Sub_08044EE4(enemy, mover);
    return pos;
}

s32 Sub_08045014(struct RailMover *mover, s32 side)
{
    if (side == 0)
    {
        if (mover->side == 1)
            return 3;
        else
            return 2;
    }
    else
    {
        if (mover->side == 1)
            return 2;
        else
            return 3;
    }
}

void Sub_0804503C(struct Enemy *enemy, struct RailMover *mover, s32 side, s32 dir, s32 pos, s32 maxPos, s32 length)
{
    mover->frameDelay = 0;
    mover->side = side;
    mover->dir = dir;
    mover->pos = pos;
    mover->maxPos = maxPos;
    mover->length = length;
    mover->frameCount = 3;
}

bool32 Sub_0804505C(struct Enemy *enemy, struct RailMover *mover)
{
    bool32 changed = FALSE;

    if (mover->framesLeft > 0)
    {
        if (mover->frameTimer > mover->frameDelay)
        {
            mover->frameTimer = 0;
            if (mover->animDir == 3)
            {
                mover->frame++;
                if (mover->frame >= mover->frameCount)
                    mover->frame = 0;
            }
            else
            {
                mover->frame--;
                if (mover->frame < 0)
                    mover->frame = mover->frameCount - 1;
            }
            changed = TRUE;
            mover->framesLeft--;
        }
        else
        {
            mover->frameTimer++;
        }
    }
    return changed;
}

s32 Sub_080450C0(struct Enemy *enemy, struct RailMover *mover, s32 reverse)
{
    if (reverse == 0)
    {
        switch (enemy->direction)
        {
        case 3:
            mover->dir = 2;
            break;
        case 2:
            mover->dir = 3;
            break;
        case 0:
            mover->dir = 1;
            break;
        case 1:
            mover->dir = 0;
            break;
        }
    }
    else
    {
        mover->dir = enemy->direction;
    }
    return mover->dir;
}

bool32 Sub_08045104(struct Enemy *enemy, struct RailMover *mover, s32 side)
{
    if (mover->side == 1)
    {
        if (side == 1)
            return TRUE;
        else
            return FALSE;
    }
    else
    {
        if (side == 0)
            return TRUE;
        else
            return FALSE;
    }
}

void Sub_08045124(s32 index, s8 *side, s8 *dir)
{
    *side = gUnk_082C3CE0[index][0];
    *dir = gUnk_082C3CE0[index][1];
}

// Where the enemy would be after moving by delta
s32 Sub_08045144(struct Enemy *enemy, struct RailMover *mover, s32 delta, struct MapOffset *out)
{
    s32 offset;
    s32 pos = mover->pos;

    if (delta > 0)
    {
        if (pos + delta > mover->maxPos)
            pos = mover->maxPos;
        else
            pos += delta;
    }
    else
    {
        pos += delta;
        if (pos < 0)
            pos = 0;
    }
    offset = pos * 100 / mover->maxPos * mover->length / 100;
    if (mover->dir == 2 || mover->dir == 0)
        offset = -offset;
    if (mover->dir == 2 || mover->dir == 3)
    {
        out->x = enemy->spawnPos.x + offset;
        out->y = enemy->spawnPos.y;
    }
    else
    {
        out->x = enemy->spawnPos.x;
        out->y = enemy->spawnPos.y + offset;
    }
    return pos;
}
