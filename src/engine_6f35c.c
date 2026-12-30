#include "engine_6f35c.h"

#define HIT_FLASH_TILE         0x109
#define HIT_FLASH_TILE_COUNT   16

#define ENEMY_TYPE_WHEEL       0x96
#define OBJECT_TYPE_WHEEL_POS  0x98
#define OBJECT_TYPE_WHEEL_END  0x99

#define WHEEL_SPEED            0x30000
#define WHEEL_TURN_STEP        0x800
#define WHEEL_TURN_END         0x4000
#define WHEEL_TURN_RADIUS      16

#define SOUND_WHEEL_VANISH     0x116
#define SOUND_WHEEL_APPEAR     0x12F
#define SOUND_WHEEL_ROLL       0x132

// Kinds of wall blocks returned by Sub_080166BC
enum
{
    WALL_NONE,
    WALL_SOLID,
    WALL_CORNER_BOTTOM_RIGHT = 3,
    WALL_CORNER_BOTTOM_LEFT,
    WALL_CORNER_TOP_LEFT,
    WALL_CORNER_TOP_RIGHT
};

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern bool32 Sub_0800D390(struct GameState *gs, const struct MapRect *rect, u32 hitOutside);
extern bool8 Sub_0800DEA8(struct GameState *gs, const struct MapRect *rect);
extern void Sub_0800F77C(struct MapRect *out, s16 x, s16 y);
extern void Sub_0801199C(struct GameState *gs, u32 direction);
extern bool32 Sub_08012D04(const struct MapRect *rect, s16 x, s16 y);
extern s32 Sub_080166BC(struct GameState *gs, const struct MapOffset *pos);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08020814(struct GameState *gs);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern s32 Sub_0803639C(struct GameState *gs);
extern s32 Sub_08076384(struct GameState *gs, const struct MapRect *rect, u32 sound);

// ---------------------------------------------------------------- Marker

// 0x0806F35C
void Sub_0806F35C(struct Enemy *enemy)
{
    struct Marker *marker = ENEMY_WORK(enemy, Marker);

    Sub_0806F3E4(enemy, marker);
    Sub_0806F468(enemy, marker);
}

// 0x0806F378
void Sub_0806F378(struct Enemy *enemy)
{
    struct Marker *marker = ENEMY_WORK(enemy, Marker);

    if (marker->target->gs == NULL || marker->target->typeId != enemy->param)
    {
        Sub_0801B1C4(enemy);
    }
    else
    {
        enemy->pos = marker->target->pos;
        Sub_0806F468(enemy, marker);
    }
}

// 0x0806F3A8
void Sub_0806F3A8(struct Enemy *enemy)
{
    Sub_0806F450(enemy, ENEMY_WORK(enemy, Marker));
}

// 0x0806F3B8
void Sub_0806F3B8(struct Enemy *enemy)
{
    Sub_0806F450(enemy, ENEMY_WORK(enemy, Marker));
}

// 0x0806F3C8
void Sub_0806F3C8(struct Enemy *enemy)
{
    struct Marker *marker = ENEMY_WORK(enemy, Marker);

    Sub_0806F3E4(enemy, marker);
    Sub_0806F468(enemy, marker);
}

// 0x0806F3E4
void Sub_0806F3E4(struct Enemy *enemy, struct Marker *marker)
{
    u32 paletteNum = Sub_08012810(0xA2);
    s32 i;

    for (i = 0; i < MARKER_SPRITE_COUNT; i++)
    {
        marker->sprites[i] = Sub_0801B3A8(enemy, 2, 0);
        marker->sprites[i]->oam.bits.paletteNum = paletteNum;
        marker->sprites[i]->tiles = gUnk_08342510[i];
        SpriteAnim_Start(marker->sprites[i], 0, 0);
        SpriteAnim_Update(marker->sprites[i], gUnk_08235ED0);
        marker->sprites[i]->priority = 100;
    }
}

// 0x0806F450
void Sub_0806F450(struct Enemy *enemy, struct Marker *marker)
{
    s32 i;

    for (i = 0; i < MARKER_SPRITE_COUNT; i++)
        Sub_0801B064(marker->sprites[i]);
}

// 0x0806F468
void Sub_0806F468(struct Enemy *enemy, struct Marker *marker)
{
    s32 i;
    u32 hidden = TRUE;

    Sub_08012C08(&enemy->body, &enemy->pos, 32, 10);
    enemy->drillRect = enemy->hitRect = enemy->body;
    if (Sub_0800DDD4(enemy->gs, &enemy->body) == TRUE)
        hidden = FALSE;
    for (i = 0; i < MARKER_SPRITE_COUNT; i++)
    {
        marker->sprites[i]->x = enemy->pos.x + gUnk_08341CE8[i][0];
        marker->sprites[i]->y = enemy->pos.y + gUnk_08341CE8[i][1];
        marker->sprites[i]->hidden = hidden;
    }
}

// ---------------------------------------------------------------- Messages

// 0x0806F4D8
const struct SceneMessage *Sub_0806F4D8(struct GameState *gs, u32 id)
{
    bool32 missing = FALSE;
    s32 mapType = GameState_GetMapType(gs);

    if (mapType <= 0)
        missing = TRUE;
    if (gUnk_0834B394[mapType - 1] <= id)
        missing = TRUE;
    if (!missing)
        return &gUnk_0834B304[mapType - 1][id];
    return &gUnk_0834B3E0;
}

// 0x0806F520
const struct SceneMessage *Sub_0806F520(struct GameState *gs, u32 id)
{
    bool32 missing = FALSE;
    s32 mapType = GameState_GetMapType(gs);

    if (mapType <= 0)
        missing = TRUE;
    if (gUnk_0834B3A0[mapType - 1] <= id)
        missing = TRUE;
    if (!missing)
        return &gUnk_0834B334[mapType - 1][id];
    return &gUnk_0834B3E0;
}

// 0x0806F568
const struct SceneMessage *Sub_0806F568(struct GameState *gs, u32 id)
{
    bool32 missing = FALSE;
    s32 mapType = GameState_GetMapType(gs);

    if (mapType <= 0)
        missing = TRUE;
    if (gUnk_0834B3AC[mapType - 1] <= id)
        missing = TRUE;
    if (!missing)
        return &gUnk_0834B364[mapType - 1][id];
    return &gUnk_0834B3E0;
}

// ---------------------------------------------------------------- Hit flash

// 0x0806F5B0
void Sub_0806F5B0(void)
{
    gUnk_0203607C = AllocZeroed(sizeof(struct HitFlash));
}

// 0x0806F5C8
void Sub_0806F5C8(void)
{
    struct HitFlash *flash = gUnk_0203607C;

    flash->savedX = flash->sprite->x;
    flash->savedY = flash->sprite->y;
    SpriteAnim_SaveState(flash->sprite, &flash->savedAnim);
    Sub_080066B8(HIT_FLASH_TILE, HIT_FLASH_TILE_COUNT);
    CLEAR_SPRITE(flash->sprite);
}

// 0x0806F5FC
void Sub_0806F5FC(void)
{
    struct HitFlash *flash = gUnk_0203607C;

    Sub_0806F78C(flash, flash->kind);
    SpriteAnim_RestoreState(flash->sprite, &flash->savedAnim);
    if (flash->kind == 0)
        flash->sprite->oam.bits.size = 1;
    else
        flash->sprite->oam.bits.size = 2;
    flash->sprite->x = flash->savedX;
    flash->sprite->y = flash->savedY;
    Sprite_UpdateCenter(flash->sprite);
    if (Sub_0806F7D4(flash) == TRUE)
        SpriteAnim_ApplyFrame(flash->sprite, gUnk_0834C098[flash->kind]);
    Sub_0806F7E8(flash);
}

// 0x0806F678
void Sub_0806F678(struct GameState *gs)
{
    struct HitFlash *flash = gUnk_0203607C;

    flash->gs = gs;
    flash->active = 0;
    Sub_0806F78C(flash, 0);
    flash->task = Task_Create((TaskFunc)Sub_0806F6D8, flash, 0x3003);
}

// 0x0806F6AC
void Sub_0806F6AC(void)
{
    struct HitFlash *flash = gUnk_0203607C;

    if (flash != NULL)
    {
        CLEAR_SPRITE(flash->sprite);
        Task_Destroy(flash->task);
        Free(gUnk_0203607C);
        gUnk_0203607C = NULL;
    }
}

// 0x0806F6D8
void Sub_0806F6D8(struct Task *task, struct HitFlash *flash)
{
    if (GameState_AreTasksStopped(flash->gs) == TRUE)
        return;
    if (Sub_0800B234(flash->gs, 4) == TRUE)
        return;
    switch (flash->active)
    {
    case 0:
        break;
    case 1:
        flash->sprite->hidden = 0;
        SpriteAnim_Update(flash->sprite, gUnk_0834C098[flash->kind]);
        if (flash->sprite->anim.event == 1)
            flash->active = 0;
        break;
    }
    Sub_0806F7E8(flash);
}

// 0x0806F72C
void Sub_0806F72C(s32 x, s32 y, u32 kind)
{
    struct HitFlash *flash = gUnk_0203607C;

    if (kind == HIT_KIND_NO_FLASH)
        return;
    flash->sprite->hidden = 1;
    if (kind == 0)
        flash->sprite->oam.bits.size = 1;
    else
        flash->sprite->oam.bits.size = 2;
    Sprite_UpdateCenter(flash->sprite);
    flash->sprite->x = x;
    flash->sprite->y = y;
    flash->kind = kind;
    flash->active = 1;
    SpriteAnim_Start(flash->sprite, 0, 0);
}

// 0x0806F78C
void Sub_0806F78C(struct HitFlash *flash, u32 kind)
{
    flash->sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_0834B3F0, 0, 0, 50);
    flash->sprite->useCamera = 1;
    flash->sprite->hidden = 1;
    Sprite_AllocTiles((struct Sprite *)flash->sprite, gUnk_0834BFF4, HIT_FLASH_TILE_COUNT, HIT_FLASH_TILE, HIT_FLASH_TILE_COUNT);
    SpriteAnim_Start(flash->sprite, 0, 0);
}

// 0x0806F7D4
bool32 Sub_0806F7D4(struct HitFlash *flash)
{
    if (!flash->active)
        return FALSE;
    return TRUE;
}

// 0x0806F7E8
void Sub_0806F7E8(struct HitFlash *flash)
{
    struct MapRect screen;
    struct MapOffset pos;
    struct MapRect rect;

    if (Sub_0806F7D4(flash))
    {
        Sub_0800E014(flash->gs, &screen);
        Sub_08012BAC(&pos, flash->sprite->x, flash->sprite->y);
        Sub_08012C08(&rect, &pos, 16, 16);
        if (Sub_08012D78(&rect, &screen) == TRUE)
        {
            flash->sprite->hidden = 0;
            return;
        }
    }
    flash->sprite->hidden = 1;
}

// ---------------------------------------------------------------- Wheel

// 0x0806F840
void Sub_0806F840(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Wheel *wheel = ENEMY_WORK(enemy, Wheel);
    struct EnemySpawn target;
    s32 pos = 0;
    u32 index = Sub_08012310(enemy->gs, OBJECT_TYPE_WHEEL_END, &pos, (u8)enemy->param, 2);
    s16 xScale;
    s16 yScale;
    u16 rotation;

    if (index != ENEMY_INDEX_NONE)
    {
        Sub_08012710(enemy->gs, index, &target);
        Sub_08012BAC(&wheel->target, target.x, target.y);
    }
    else
    {
        wheel->noTarget = 1;
        Sub_08012BAC(&wheel->target, 0, 0);
    }
    yScale = 0x100;
    xScale = yScale;
    rotation = 0;
    switch (spawn->param >> 8)
    {
    case 0:
        enemy->direction = 2;
        break;
    case 1:
        enemy->direction = 3;
        xScale = -yScale;
        break;
    case 2:
        enemy->direction = 0;
        rotation = 0xC000;
        break;
    case 3:
        enemy->direction = 1;
        rotation = 0x4000;
        break;
    }
    wheel->hidden = 1;
    wheel->xScale = xScale;
    wheel->yScale = yScale;
    wheel->rotation = rotation;
    Sub_0806FBC0(enemy, wheel);
    Sub_0806FC3C(enemy, wheel);
    Sub_0806FC7C(enemy, wheel, FALSE);
    Sub_0806FCD4(enemy, wheel, TRUE);
}

// 0x0806F92C
void Sub_0806F92C(struct Enemy *enemy)
{
    struct Wheel *wheel = ENEMY_WORK(enemy, Wheel);
    s32 state = gUnk_0834F5F0[ENEMY_PHASE(enemy)](enemy, wheel);

    if (state != WHEEL_STATE_KEEP)
    {
        if (state == WHEEL_STATE_DESTROYED)
            return;
        Sub_0806FDA8(enemy, wheel, state);
    }
    Sub_0806FC7C(enemy, wheel, FALSE);
    Sub_0806FCD4(enemy, wheel, FALSE);
    Sub_0806FC3C(enemy, wheel);
}

// 0x0806F984
bool32 Sub_0806F984(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct Wheel *wheel = ENEMY_WORK(enemy, Wheel);

    if (wheel->wasHit || wheel->shrinking || wheel->vanishing)
        return FALSE;
    Sub_0801C128(enemy, hit, 0);
    wheel->wasHit = 1;
    wheel->vanishing = 1;
    Sub_0806FDA8(enemy, wheel, WHEEL_STATE_VANISH);
    return TRUE;
}

// 0x0806F9C4
void Sub_0806F9C4(struct Enemy *enemy)
{
    Sub_0806FC1C(enemy, ENEMY_WORK(enemy, Wheel));
}

// 0x0806F9D4
void Sub_0806F9D4(struct Enemy *enemy)
{
    struct Wheel *wheel = ENEMY_WORK(enemy, Wheel);

    Sub_0801BF48(&wheel->savedAnim, wheel->sprite);
    Sub_0801BF68(&wheel->savedAffine, wheel->sprite->oam.bits.matrixNum);
    Sub_0806FC1C(enemy, wheel);
}

// 0x0806FA04
void Sub_0806FA04(struct Enemy *enemy)
{
    struct Wheel *wheel = ENEMY_WORK(enemy, Wheel);

    Sub_0806FBC0(enemy, wheel);
    Sub_0801BF58(&wheel->savedAnim, wheel->sprite);
    Sub_0801BF7C(&wheel->savedAffine, wheel->sprite->oam.bits.matrixNum);
    Sub_0806FC7C(enemy, wheel, TRUE);
    Sub_0806FCD4(enemy, wheel, TRUE);
    Sub_0806FC3C(enemy, wheel);
}

// 0x0806FA50
s32 Sub_0806FA50(struct Enemy *enemy, struct Wheel *wheel)
{
    wheel->hidden = 1;
    return WHEEL_STATE_APPEAR;
}

// 0x0806FA5C
s32 Sub_0806FA5C(struct Enemy *enemy, struct Wheel *wheel)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        wheel->hidden = 0;
        Sub_0806FDBC(enemy, wheel, 0);
        Sub_0807016C(enemy, wheel, SOUND_WHEEL_APPEAR);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (wheel->sprite->anim.event == 1)
        {
            wheel->appeared = 1;
            return WHEEL_STATE_ROLL;
        }
        break;
    }
    return WHEEL_STATE_KEEP;
}

// 0x0806FAB8
s32 Sub_0806FAB8(struct Enemy *enemy, struct Wheel *wheel)
{
    if (ENEMY_STEP(enemy) == 0)
    {
        Sub_0806FDBC(enemy, wheel, 1);
        ENEMY_STEP(enemy)++;
    }
    if (!wheel->noTarget)
    {
        if (wheel->shrinking)
        {
            if (wheel->shrunk)
            {
                wheel->hidden = 1;
                return WHEEL_STATE_DESTROY;
            }
        }
        else if (Sub_08012D04(&enemy->body, wheel->target.x, wheel->target.y) == TRUE)
        {
            wheel->shrinking = 1;
        }
    }
    if (!Sub_0806FE04(enemy, wheel))
    {
        wheel->vanishing = 1;
        return WHEEL_STATE_VANISH;
    }
    if (++ENEMY_TIMER(enemy) > 2)
    {
        ENEMY_TIMER(enemy) = 0;
        Sub_0807016C(enemy, wheel, SOUND_WHEEL_ROLL);
    }
    return WHEEL_STATE_KEEP;
}

// 0x0806FB58
s32 Sub_0806FB58(struct Enemy *enemy, struct Wheel *wheel)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0806FDBC(enemy, wheel, 2);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        Sub_0807016C(enemy, wheel, SOUND_WHEEL_VANISH);
        ENEMY_STEP(enemy)++;
        // fall through
    case 2:
        if (wheel->sprite->anim.event == 1)
            return WHEEL_STATE_DESTROY;
        break;
    }
    return WHEEL_STATE_KEEP;
}

// 0x0806FBAC
s32 Sub_0806FBAC(struct Enemy *enemy, struct Wheel *wheel)
{
    wheel->hidden = 1;
    Sub_0801B1C4(enemy);
    return WHEEL_STATE_DESTROYED;
}

// 0x0806FBC0
void Sub_0806FBC0(struct Enemy *enemy, struct Wheel *wheel)
{
    u8 matrixNum;

    wheel->sprite = Sub_0801AF20(enemy, 2);
    SpriteAnim_Start(wheel->sprite, 0, 0);
    matrixNum = SpriteMatrix_AllocFrom(6, 26);
    SpriteAffine_Start(matrixNum, 0, 0);
    wheel->sprite->oam.bits.affineMode = 1;
    wheel->sprite->oam.bits.matrixNum = matrixNum;
}

// 0x0806FC1C
void Sub_0806FC1C(struct Enemy *enemy, struct Wheel *wheel)
{
    SpriteMatrix_Free(wheel->sprite->oam.bits.matrixNum);
    Sub_0801B064(wheel->sprite);
}

// 0x0806FC3C
void Sub_0806FC3C(struct Enemy *enemy, struct Wheel *wheel)
{
    Sub_08012C08(&enemy->body, &enemy->pos, 6, 6);
    enemy->drillRect = enemy->hitRect = enemy->body;
    Sub_0801AEF0(enemy, wheel->sprite);
    if (!wheel->sprite->hidden)
        wheel->sprite->hidden = wheel->hidden;
}

// 0x0806FC7C
void Sub_0806FC7C(struct Enemy *enemy, struct Wheel *wheel, bool32 redraw)
{
    if (!redraw)
    {
        if (!wheel->hidden && wheel->sprite->anim.event != 1)
            SpriteAnim_Update(wheel->sprite, gUnk_0834F5E4[ENEMY_ANIM(enemy)]);
    }
    else
    {
        SpriteAnim_ApplyFrame(wheel->sprite, gUnk_0834F5E4[ENEMY_ANIM(enemy)]);
    }
}

// 0x0806FCD4
void Sub_0806FCD4(struct Enemy *enemy, struct Wheel *wheel, bool32 redraw)
{
    bool32 done = FALSE;
    s32 step;

    if (!redraw)
    {
        if (wheel->spin != WHEEL_SPIN_NONE)
        {
            step = WHEEL_TURN_STEP;
            wheel->spinAngle += step;
            if (wheel->spinAngle >= WHEEL_TURN_END)
            {
                step -= wheel->spinAngle - WHEEL_TURN_END;
                done = TRUE;
            }
            switch (wheel->spin)
            {
            case WHEEL_SPIN_RIGHT:
                wheel->rotation += step;
                break;
            case WHEEL_SPIN_LEFT:
                wheel->rotation -= step;
                break;
            }
            if (done == TRUE)
                wheel->spin = WHEEL_SPIN_NONE;
        }
        if (wheel->shrinking && !wheel->shrunk)
        {
            if (wheel->shrinkAmount >= 0x180)
            {
                wheel->shrunk = 1;
            }
            else
            {
                if (wheel->xScale > 0)
                    wheel->xScale += 16;
                else
                    wheel->xScale -= 16;
                if (wheel->yScale > 0)
                    wheel->yScale += 16;
                else
                    wheel->yScale -= 16;
                wheel->shrinkAmount += 16;
            }
        }
    }
    SpriteAffine_SetParams(wheel->sprite->oam.bits.matrixNum, wheel->xScale, wheel->yScale, wheel->rotation);
    SpriteAffine_Apply(wheel->sprite->oam.bits.matrixNum);
}

// 0x0806FDA8
void Sub_0806FDA8(struct Enemy *enemy, struct Wheel *wheel, s32 state)
{
    ENEMY_COUNT2(enemy) = 0;
    ENEMY_STEP(enemy) = 0;
    ENEMY_PHASE(enemy) = state;
}

// 0x0806FDBC
void Sub_0806FDBC(struct Enemy *enemy, struct Wheel *wheel, s32 anim)
{
    ENEMY_ANIM(enemy) = anim;
    SpriteAnim_Start(wheel->sprite, 0, 0);
}

// 0x0806FDD0
void Sub_0806FDD0(struct Enemy *enemy, struct Wheel *wheel, u32 spin)
{
    switch (wheel->spin)
    {
    case WHEEL_SPIN_NONE:
        break;
    case WHEEL_SPIN_RIGHT:
        wheel->rotation = wheel->startRotation + WHEEL_TURN_END;
        break;
    case WHEEL_SPIN_LEFT:
        wheel->rotation = wheel->startRotation - WHEEL_TURN_END;
        break;
    }
    wheel->spinAngle = 0;
    wheel->startRotation = wheel->rotation;
    wheel->spin = spin;
}

// 0x0806FE04
bool32 Sub_0806FE04(struct Enemy *enemy, struct Wheel *wheel)
{
    struct MapOffset pos;
    s32 block;

    enemy->speed.x.fixed = 0;
    enemy->speed.y.fixed = 0;
    if (!wheel->turning)
    {
        switch (enemy->direction)
        {
        case 2:
            enemy->speed.x.fixed = -WHEEL_SPEED;
            break;
        case 3:
            enemy->speed.x.fixed = WHEEL_SPEED;
            break;
        case 0:
            enemy->speed.y.fixed = -WHEEL_SPEED;
            break;
        case 1:
            enemy->speed.y.fixed = WHEEL_SPEED;
            break;
        }
    }
    enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
    enemy->fixedPos.y.fixed += enemy->speed.y.fixed;
    enemy->prevPos = enemy->pos;
    enemy->pos.x = enemy->fixedPos.x.part.pixel;
    enemy->pos.y = enemy->fixedPos.y.part.pixel;
    Sub_08012BAC(&pos, enemy->fixedPos.x.part.pixel, enemy->fixedPos.y.part.pixel);
    block = Sub_080166BC(enemy->gs, &pos);
    if (block == WALL_SOLID)
        return FALSE;
    if (block == WALL_NONE && Sub_0800D390(enemy->gs, &enemy->body, 1) == TRUE)
        return FALSE;
    Sub_0806FECC(enemy, wheel, block);
    return TRUE;
}

// 0x0806FECC
void Sub_0806FECC(struct Enemy *enemy, struct Wheel *wheel, s32 block)
{
    struct MapRect cell;
    struct MapRect prevCell;
    struct MapOffset prev;
    bool32 done = FALSE;
    u32 spin = WHEEL_SPIN_NONE;
    s32 dx;
    s32 dy;

    if (!wheel->turning)
    {
        if (block < WALL_CORNER_BOTTOM_RIGHT || block > WALL_CORNER_TOP_RIGHT)
            return;
        if (wheel->lastBlock == block)
            return;
        prev = enemy->prevPos;
        Sub_0800F77C(&cell, enemy->pos.x, enemy->pos.y);
        Sub_0800F77C(&prevCell, prev.x, prev.y);
        if (cell.top == prevCell.top && cell.left == prevCell.left)
        {
            switch (enemy->direction)
            {
            case 2:
                prev.x += 16;
                break;
            case 3:
                prev.x -= 16;
                break;
            case 0:
                prev.y += 16;
                break;
            case 1:
                prev.y -= 16;
                break;
            }
            Sub_0800F77C(&prevCell, prev.x, prev.y);
        }
        switch (block)
        {
        case WALL_CORNER_BOTTOM_RIGHT:
            if (enemy->direction == 3)
            {
                enemy->pos.x = prevCell.right;
                wheel->nextDirection = 0;
                spin = WHEEL_SPIN_RIGHT;
            }
            else
            {
                enemy->pos.y = prevCell.bottom;
                wheel->nextDirection = 2;
                spin = WHEEL_SPIN_LEFT;
            }
            break;
        case WALL_CORNER_BOTTOM_LEFT:
            if (enemy->direction == 2)
            {
                enemy->pos.x = prevCell.left;
                wheel->nextDirection = 0;
                spin = WHEEL_SPIN_LEFT;
            }
            else
            {
                enemy->pos.y = prevCell.bottom;
                wheel->nextDirection = 3;
                spin = WHEEL_SPIN_RIGHT;
            }
            break;
        case WALL_CORNER_TOP_LEFT:
            if (enemy->direction == 2)
            {
                enemy->pos.x = prevCell.left;
                wheel->nextDirection = 1;
                spin = WHEEL_SPIN_RIGHT;
            }
            else
            {
                enemy->pos.y = prevCell.top;
                wheel->nextDirection = 3;
                spin = WHEEL_SPIN_LEFT;
            }
            break;
        case WALL_CORNER_TOP_RIGHT:
            if (enemy->direction == 3)
            {
                enemy->pos.x = prevCell.right;
                wheel->nextDirection = 1;
                spin = WHEEL_SPIN_LEFT;
            }
            else
            {
                enemy->pos.y = prevCell.top;
                wheel->nextDirection = 2;
                spin = WHEEL_SPIN_RIGHT;
            }
            break;
        }
        wheel->turnPos = enemy->pos;
        wheel->turning = 1;
        wheel->turnAngle = 0;
        wheel->lastBlock = block;
        Sub_0806FDD0(enemy, wheel, spin);
    }
    else
    {
        enemy->prevPos = enemy->pos;
        wheel->turnAngle += WHEEL_TURN_STEP;
        if (wheel->turnAngle >= WHEEL_TURN_END)
        {
            wheel->turnAngle = WHEEL_TURN_END;
            done = TRUE;
        }
        if (enemy->direction == 2 || enemy->direction == 3)
        {
            dx = Sin(wheel->turnAngle >> 8, WHEEL_TURN_RADIUS);
            dy = Cos(wheel->turnAngle >> 8, WHEEL_TURN_RADIUS);
            dy = WHEEL_TURN_RADIUS - dy;
        }
        else
        {
            dx = Cos(wheel->turnAngle >> 8, WHEEL_TURN_RADIUS);
            dx = WHEEL_TURN_RADIUS - dx;
            dy = Sin(wheel->turnAngle >> 8, WHEEL_TURN_RADIUS);
        }
        if (enemy->direction == 2 || wheel->nextDirection == 2)
            dx = -dx;
        if (enemy->direction == 0 || wheel->nextDirection == 0)
            dy = -dy;
        enemy->pos.x = wheel->turnPos.x + dx;
        enemy->pos.y = wheel->turnPos.y + dy;
        if (done == TRUE)
        {
            enemy->direction = wheel->nextDirection;
            wheel->turning = 0;
        }
    }
    Sub_0801CECC(enemy);
}

// 0x0807016C
void Sub_0807016C(struct Enemy *enemy, struct Wheel *wheel, u32 sound)
{
    if (Sub_0800DEA8(enemy->gs, &enemy->body))
    {
        if (!Sub_08076384(enemy->gs, &enemy->body, sound))
        {
            switch (sound)
            {
            case SOUND_WHEEL_ROLL:
                Sub_08029E54(0xD4);
                break;
            case SOUND_WHEEL_VANISH:
                Sub_08029E54(0xD6);
                break;
            }
        }
    }
}

// ---------------------------------------------------------------- Wheel event

// 0x080701B4
void Sub_080701B4(struct Enemy *enemy)
{
    Sub_08012C08(&enemy->body, &enemy->pos, 10, 10);
    ENEMY_SYNC_RECTS(enemy);
}

// 0x080701D8
void Sub_080701D8(struct Enemy *enemy)
{
    struct WheelEvent *event = ENEMY_WORK(enemy, WheelEvent);
    s32 state = gUnk_0834F604[ENEMY_PHASE(enemy)](enemy, event);

    if (state == WHEEL_EVENT_KEEP)
        return;
    if (state == WHEEL_EVENT_DESTROYED)
        return;
    ENEMY_COUNT2(enemy) = 0;
    ENEMY_STEP(enemy) = 0;
    ENEMY_PHASE(enemy) = state;
}

// 0x08070218
bool32 Sub_08070218(struct Enemy *enemy)
{
    if (ENEMY_PHASE(enemy) == WHEEL_EVENT_IDLE)
        ENEMY_PHASE(enemy) = WHEEL_EVENT_START;
    return FALSE;
}

// 0x08070230
s32 Sub_08070230(struct Enemy *enemy, struct WheelEvent *event)
{
    return WHEEL_EVENT_KEEP;
}

// 0x08070234
s32 Sub_08070234(struct Enemy *enemy, struct WheelEvent *event)
{
    s32 anim;
    u32 direction;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        if (Sub_0803639C(enemy->gs) == 2)
        {
            anim = 0;
            direction = 2;
        }
        else
        {
            anim = 1;
            direction = 3;
        }
        Sub_08017780(enemy->gs);
        Sub_0802FF64(enemy->gs, 0);
        Sub_0802140C(enemy->gs, anim);
        Sub_08020814(enemy->gs);
        Sub_0801199C(enemy->gs, direction);
        GameState_SetLockFlags(enemy->gs, 1);
        Sub_08017C24(enemy->gs, 3);
        ENEMY_STEP(enemy)++;
        // fall through
    case 1:
        if (++ENEMY_COUNT2(enemy) > 30)
            return WHEEL_EVENT_RELEASE;
        break;
    }
    return WHEEL_EVENT_KEEP;
}

// 0x080702B8
s32 Sub_080702B8(struct Enemy *enemy, struct WheelEvent *event)
{
    struct EnemySpawn spawn;
    s32 pos;
    u32 index;

    switch (ENEMY_STEP(enemy))
    {
        do {} while (0); /* FAKEMATCH: keeps cse from reusing the step register for pos = 0 */
    case 0:
        pos = 0;
        while (TRUE)
        {
            index = Sub_08012310(enemy->gs, OBJECT_TYPE_WHEEL_POS, &pos, (u8)enemy->param, 2);
            if (index == ENEMY_INDEX_NONE)
            {
                ENEMY_STEP(enemy)++;
                break;
            }
            Sub_08012710(enemy->gs, index, &spawn);
            event->wheel = Sub_0801B2C4(enemy, ENEMY_TYPE_WHEEL, spawn.param, spawn.x, spawn.y);
        }
        break;
    case 1:
        if (ENEMY_WORK(event->wheel, Wheel)->appeared)
            return WHEEL_EVENT_END;
        break;
    }
    return WHEEL_EVENT_KEEP;
}

// 0x08070340
s32 Sub_08070340(struct Enemy *enemy, struct WheelEvent *event)
{
    GameState_ClearLockFlags(enemy->gs, 1);
    Sub_08017C24(enemy->gs, 0);
    Sub_0801B0B4(enemy->index);
    Sub_0801B1C4(enemy);
    return WHEEL_EVENT_DESTROYED;
}
