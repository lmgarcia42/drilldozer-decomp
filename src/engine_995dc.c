#include "engine_995dc.h"

#define SOUND_FIRE          0x2C
#define SOUND_DRILLED       0x3D
#define SOUND_FIRE_BURST    0x127

#define ENEMY_TYPE_TURRET   0xB6
#define ENEMY_TYPE_SHELL    0xB7
#define ENEMY_TYPE_SHOT     0x5E

#define TURRET_PRIORITY     0x75
#define TURRET_RANGE        120

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern s32 Sub_080175A8(struct GameState *gs);
extern u16 ArcTan2(s16 x, s16 y);
extern u8 Sub_080A0AB8(u32 typeId, u8 variant, s32 *isNew);                 // Affine matrix shared by the enemies of a type

// 0x080995DC
void Sub_080995DC(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Turret *work = ENEMY_WORK(enemy, Turret);
    struct MapOffset muzzle;
    s32 direction;
    s32 isNew;

    enemy->direction = spawn->param >> 8;
    if (enemy->direction > 3)
    {
        enemy->direction -= 4;
        work->firesBursts = TRUE;
        work->shotCount = 0;
    }
    else
    {
        work->firesBursts = FALSE;
    }
    work->shotParam = (u8)spawn->param;
    if (work->shotParam == 0)
        work->shotParam = 0x60;

    work->sprite = Sub_0801AF20(enemy, 2);
    if (work->sprite != NULL)
    {
        direction = enemy->direction;
        enemy->pos.x += gUnk_083E78E0[direction].x;
        enemy->pos.y += gUnk_083E78E0[direction].y;
        enemy->spawnPos = enemy->pos;
        enemy->prevPos = enemy->pos;
        muzzle.x = enemy->pos.x + gUnk_083E78E0[direction].muzzleX;
        muzzle.y = enemy->pos.y + gUnk_083E78E0[direction].muzzleY;
        work->muzzleX = muzzle.x;
        work->muzzleY = muzzle.y;
        Sub_08012C08(&enemy->drillRect, &muzzle, gUnk_083E78E0[direction].width, gUnk_083E78E0[direction].height);
        Sub_08012C08(&enemy->body, &muzzle, gUnk_083E78E0[direction].width, gUnk_083E78E0[direction].height);
        Sub_08012C08(&enemy->hitRect, &enemy->pos, 8, 6);
        work->sprite->oam.bits.affineMode = gUnk_083E78E0[direction].affineMode;
        if (work->sprite->oam.bits.affineMode != 0)
        {
            work->sprite->oam.bits.matrixNum = Sub_080A0AB8(ENEMY_TYPE_TURRET, direction, &isNew);
            if (isNew)
            {
                SpriteAffine_Start(work->sprite->oam.bits.matrixNum, 0, 0);
                SpriteAffine_Update(work->sprite->oam.bits.matrixNum, gUnk_083E8600[gUnk_083E78E0[direction].affineAnim]);
            }
        }
        SpriteAnim_ApplyFrame(work->sprite, gUnk_083E85B8[ENEMY_ANIM(enemy)]);
        SpriteAnim_Start(work->sprite, 0, 0);
        ENEMY_ANIM(enemy) = 0;
        work->sprite->priority = TURRET_PRIORITY;
        Sub_08099CBC(enemy, TURRET_IDLE);
    }
    else
    {
        Sub_0801B1C4(enemy);
    }
}

// 0x08099798
void Sub_08099798(struct Enemy *enemy)
{
    if (ENEMY_PHASE(enemy) < TURRET_GONE)
    {
        struct Turret *work = ENEMY_WORK(enemy, Turret);

        gUnk_083E7924[ENEMY_PHASE(enemy)](enemy, work);
        SpriteAnim_Update(work->sprite, gUnk_083E85B8[ENEMY_ANIM(enemy)]);
        Sub_0801AEF0(enemy, work->sprite);
    }
    else
    {
        Sub_0801B1C4(enemy);
    }
}

// 0x080997EC
void Sub_080997EC(struct Enemy *enemy)
{
    struct Turret *work = ENEMY_WORK(enemy, Turret);

    if (work->sprite != NULL)
        Sub_0801B064(work->sprite);
    Sub_080561A4(enemy);
}

// 0x08099808
u32 Sub_08099808(struct Enemy *enemy, struct EnemyHit *hit)
{
    return 0;
}

// 0x0809980C
u32 Sub_0809980C(struct Enemy *enemy, struct DrillHit *hit)
{
    u32 result = Sub_0801B5D0(enemy, hit);

    if (result == 1)
        Sub_08099CBC(enemy, TURRET_DRILLED);
    else if (result == 2)
        Sub_08099CBC(enemy, TURRET_KILLED);
    return result;
}

// 0x08099838
bool32 Sub_08099838(struct Enemy *enemy, struct MapRect *rect)
{
    if (GameState_GetUnk11(enemy->gs) != 2 && Sub_08056294(enemy, &enemy->body))
        return TRUE;
    return FALSE;
}

// 0x08099860
void Sub_08099860(struct Enemy *enemy)
{
    struct Turret *work = ENEMY_WORK(enemy, Turret);

    Sub_0801BF48(&work->savedAnim, work->sprite);
    Sub_0801B064(work->sprite);
}

// 0x08099878
void Sub_08099878(struct Enemy *enemy)
{
    struct Turret *work = ENEMY_WORK(enemy, Turret);
    s32 direction = enemy->direction;
    s32 isNew;

    work->sprite = Sub_0801AF20(enemy, 2);
    Sub_0801BF58(&work->savedAnim, work->sprite);
    work->sprite->oam.bits.affineMode = gUnk_083E78E0[direction].affineMode;
    if (work->sprite->oam.bits.affineMode != 0)
    {
        work->sprite->oam.bits.matrixNum = Sub_080A0AB8(ENEMY_TYPE_TURRET, direction, &isNew);
        if (isNew)
        {
            SpriteAffine_Start(work->sprite->oam.bits.matrixNum, 0, 0);
            SpriteAffine_Update(work->sprite->oam.bits.matrixNum, gUnk_083E8600[gUnk_083E78E0[direction].affineAnim]);
        }
    }
    SpriteAnim_Start(work->sprite, 0, 0);
    SpriteAnim_ApplyFrame(work->sprite, gUnk_083E85B8[ENEMY_ANIM(enemy)]);
    work->sprite->priority = TURRET_PRIORITY;
    SpriteAnim_ApplyFrame(work->sprite, gUnk_083E85B8[ENEMY_ANIM(enemy)]);
    Sub_0801AEF0(enemy, work->sprite);
}

// 0x0809996C
void Sub_0809996C(struct Enemy *enemy, struct Turret *work)
{
    s8 aim;

    if (++ENEMY_TIMER(enemy) > 1)
    {
        ENEMY_TIMER(enemy) = 0;
        if (Sub_08099CCC(enemy, work))
        {
            aim = Sub_08099D7C(enemy, work);
            if (aim == -1)
            {
                Sub_08099CBC(enemy, TURRET_IDLE);
            }
            else if (aim == ENEMY_ANIM(enemy))
            {
                Sub_08099CBC(enemy, TURRET_AIM);
            }
            else
            {
                ENEMY_ANIM_STEP(enemy) = aim;
                Sub_08099CBC(enemy, TURRET_TURN);
            }
        }
    }
}

// 0x080999E0
void Sub_080999E0(struct Enemy *enemy, struct Turret *work)
{
    if (ENEMY_ANIM(enemy) == ENEMY_ANIM_STEP(enemy) || Sub_08099D7C(enemy, work) == ENEMY_ANIM(enemy))
    {
        Sub_08099CBC(enemy, TURRET_AIM);
    }
    else if (++ENEMY_TIMER(enemy) > 5)
    {
        ENEMY_TIMER(enemy) = 0;
        if (ENEMY_ANIM(enemy) > ENEMY_ANIM_STEP(enemy))
            ENEMY_ANIM(enemy)--;
        else
            ENEMY_ANIM(enemy)++;
        SpriteAnim_Start(work->sprite, 0, 0);
        if (ENEMY_ANIM(enemy) == ENEMY_ANIM_STEP(enemy))
            Sub_08099CBC(enemy, TURRET_AIM);
    }
}

// 0x08099A60
void Sub_08099A60(struct Enemy *enemy, struct Turret *work)
{
    if (Sub_08099E34(enemy, work) == TRUE)
    {
        Sub_08099CBC(enemy, TURRET_FIRE);
    }
    else if (++ENEMY_TIMER(enemy) > 60)
    {
        if (Random() & 1)
            Sub_08099CBC(enemy, TURRET_FIRE);
        else
            Sub_08099CBC(enemy, TURRET_IDLE);
    }
}

// 0x08099AA4
void Sub_08099AA4(struct Enemy *enemy, struct Turret *work)
{
    if (!work->firesBursts)
    {
        u16 param = (work->shotParam << 8) | gUnk_083E7910[enemy->direction][ENEMY_ANIM(enemy)];

        Sub_08029E54(SOUND_FIRE);
        Sub_0801B2C4(enemy, ENEMY_TYPE_SHELL, param, work->muzzleX, work->muzzleY);
        Sub_08099CBC(enemy, TURRET_COOL_DOWN);
    }
    else
    {
        u8 direction = gUnk_083E7910[enemy->direction][ENEMY_ANIM(enemy)];

        Sub_0801B2C4(enemy, ENEMY_TYPE_SHOT, 1, work->muzzleX, work->muzzleY)->direction = direction;
        Sub_08029E54(SOUND_FIRE_BURST);
        switch (work->shotCount++)
        {
        case 0:
            if (!(Random() & 1))
                work->reloadTime = 30;
            else
                work->reloadTime = 6;
            Sub_08099CBC(enemy, TURRET_RELOAD);
            break;
        case 1:
            work->reloadTime = 6;
            Sub_08099CBC(enemy, TURRET_RELOAD);
            break;
        case 2:
            work->shotCount = 0;
            Sub_08099CBC(enemy, TURRET_COOL_DOWN);
            break;
        }
    }
}

// 0x08099B90
void Sub_08099B90(struct Enemy *enemy, struct Turret *work)
{
    if (++ENEMY_TIMER(enemy) > 60)
        Sub_08099CBC(enemy, TURRET_IDLE);
}

// 0x08099BB4
void Sub_08099BB4(struct Enemy *enemy, struct Turret *work)
{
    if (++ENEMY_TIMER(enemy) > 5)
        Sub_08099CBC(enemy, TURRET_IDLE);
}

// 0x08099BD8
void Sub_08099BD8(struct Enemy *enemy, struct Turret *work)
{
    ENEMY_TIMER(enemy)++;
    if (work->shotCount == 1)
    {
        if (ENEMY_TIMER(enemy) >= work->reloadTime)
            Sub_08099CBC(enemy, TURRET_FIRE);
    }
    else if (ENEMY_TIMER(enemy) > 6)
    {
        Sub_08099CBC(enemy, TURRET_IDLE);
    }
}

// 0x08099C14
void Sub_08099C14(struct Enemy *enemy, struct Turret *work)
{
    Sub_08029E54(SOUND_DRILLED);
    Sub_08099CBC(enemy, TURRET_SHAKE);
}

// 0x08099C2C
void Sub_08099C2C(struct Enemy *enemy, struct Turret *work)
{
    s16 offset;

    ENEMY_TIMER(enemy)++;
    offset = (ENEMY_TIMER(enemy) & 1) ? 1 : -1;
    if (enemy->direction == 0 || enemy->direction == 1)
        work->sprite->offsetX = offset;
    else
        work->sprite->offsetY = offset;
    if (ENEMY_TIMER(enemy) >= 30 || Sub_080175A8(enemy->gs) == 2)
    {
        Sub_08099CBC(enemy, TURRET_RECOVER);
        work->sprite->offsetX = 0;
        work->sprite->offsetY = 0;
    }
}

// 0x08099C8C
void Sub_08099C8C(struct Enemy *enemy, struct Turret *work)
{
    Sub_0801B0B4(enemy->index);
    Sub_08099CBC(enemy, TURRET_EXPLODE);
}

// 0x08099CA4
void Sub_08099CA4(struct Enemy *enemy, struct Turret *work)
{
    Sub_0801BE28(enemy);
    Sub_08099CBC(enemy, TURRET_GONE);
}

// 0x08099CBC
void Sub_08099CBC(struct Enemy *enemy, u32 phase)
{
    ENEMY_PHASE(enemy) = phase;
    ENEMY_TIMER(enemy) = 0;
}

// 0x08099CCC
// Is the player near and on the open side of the turret
bool32 Sub_08099CCC(struct Enemy *enemy, struct Turret *work)
{
    struct MapRect player;
    s32 distanceX;
    s32 distanceY;

    Sub_0802E57C(enemy->gs, &player);
    switch (enemy->direction)
    {
    case 0:
        if (work->muzzleY >= player.top)
            break;
        return FALSE;
    case 1:
        if (work->muzzleY <= player.bottom)
            break;
        return FALSE;
    case 2:
        if (work->muzzleX <= player.right)
            break;
        return FALSE;
    default:
        return FALSE;
    case 3:
        if (work->muzzleX < player.left)
            return FALSE;
        break;
    }
    distanceX = player.left + ((player.right - player.left) >> 1);
    distanceY = player.top + ((player.bottom - player.top) >> 1);
    distanceX -= work->muzzleX;
    distanceX *= distanceX;
    distanceY -= work->muzzleY;
    distanceY *= distanceY;
    if (distanceX + distanceY <= TURRET_RANGE * TURRET_RANGE)
        return TRUE;
    return FALSE;
}

// 0x08099D7C
// Animation that points at the player
s8 Sub_08099D7C(struct Enemy *enemy, struct Turret *work)
{
    s16 x;
    s16 y;
    u16 angle;

    Sub_0801174C(enemy->gs, &x, &y);
    angle = ArcTan2(work->muzzleX - x, work->muzzleY - y);
    angle -= gUnk_083E78E0[enemy->direction].angle;
    if (angle < 0x1000 || angle >= 0xF000)
        return 0;
    if (angle < 0x3000)
        return 1;
    if (angle < 0x5000)
        return 2;
    if (angle < 0x7000)
        return 3;
    if (angle < 0x9000)
        return 4;
    return -1;
}

// 0x08099E34
// Would a shot hit the player
bool32 Sub_08099E34(struct Enemy *enemy, struct Turret *work)
{
    struct MapRect player;

    Sub_0802E57C(enemy->gs, &player);
    player.right += 3;
    player.left -= 3;
    player.top -= 3;
    player.bottom += 3;
    switch (gUnk_083E7910[enemy->direction][ENEMY_ANIM(enemy)])
    {
    case SHOT_DIR_0:
    case SHOT_DIR_1:
        return work->muzzleX <= player.right && work->muzzleX >= player.left;
    case SHOT_DIR_2:
    case SHOT_DIR_3:
        return work->muzzleY <= player.bottom && work->muzzleY >= player.top;
    case SHOT_DIR_UP_LEFT:
        return Sub_08099F54(work->muzzleX, work->muzzleY, -1, -1, &player);
    case SHOT_DIR_DOWN_LEFT:
        return Sub_08099F54(work->muzzleX, work->muzzleY, -1, 1, &player);
    case SHOT_DIR_UP_RIGHT:
        return Sub_08099F54(work->muzzleX, work->muzzleY, 1, -1, &player);
    case SHOT_DIR_DOWN_RIGHT:
        return Sub_08099F54(work->muzzleX, work->muzzleY, 1, 1, &player);
    }
    return FALSE;
}

// 0x08099F54
// Does a diagonal ray cross the edges of the rectangle
bool32 Sub_08099F54(s16 x, s16 y, s16 dirX, s16 dirY, const struct MapRect *rect)
{
    s32 cross;

    if ((rect->right >= x && dirX == 1) || (rect->right <= x && dirX == -1))
    {
        cross = y + (rect->right - x) * dirX * dirY;
        if (cross < rect->bottom && cross > rect->top)
            return TRUE;
    }
    if ((rect->left >= x && dirX == 1) || (rect->left <= x && dirX == -1))
    {
        cross = y + (rect->left - x) * dirX * dirY;
        if (cross < rect->bottom && cross > rect->top)
            return TRUE;
    }
    if ((rect->top >= y && dirY == 1) || (rect->top <= y && dirY == -1))
    {
        cross = x + (rect->top - y) * dirY * dirX;
        if (cross < rect->right && cross > rect->left)
            return TRUE;
    }
    if ((rect->bottom >= y && dirY == 1) || (rect->bottom <= y && dirY == -1))
    {
        cross = x + (rect->bottom - y) * dirY * dirX;
        if (cross < rect->right && cross > rect->left)
            return TRUE;
    }
    return FALSE;
}
