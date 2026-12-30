#include "engine_4345c.h"

// ---------------------------------------------------------------- Press

void Sub_0804345C(struct Enemy *enemy)
{
    Sub_08043744(enemy);
    Sub_080436D4(enemy);
}

void Sub_08043470(struct Enemy *enemy)
{
    struct Press *press = ENEMY_WORK(enemy, Press);
    struct MapRect player, area;
    struct Enemy *other;
    s32 pos;
    s16 height;
    s32 value;

    switch (press->state)
    {
    case PRESS_LOWERED:
        if (Sub_08012588(enemy->index) > 0)
        {
            press->released = FALSE;
            press->timer = 0;
            press->speed = 0;
            press->state++;
            press->pauseTimer = 0;
        }
        else if (Sub_0801B5E0(enemy) == 0)
        {
            Sub_08011F10(enemy->index);
            Sub_0801B1C4(enemy);
            return;
        }
        break;
    case PRESS_FOLLOW:
        if (Player_GetDrillGear(enemy->gs) == 3)
            press->released = TRUE;
        height = Sub_08012588(enemy->index);
        enemy->pos.y = enemy->spawnPos.y - height * 64 / 100;
        if (height == 100)
            press->state = PRESS_RAISED;
        else if (press->released)
            press->state = PRESS_RELEASE;
        break;
    case PRESS_RAISED:
        if (press->released)
        {
            if (++press->timer == 90)
            {
                press->timer = 0;
                press->state = PRESS_RELEASE;
            }
        }
        else if (Player_GetDrillGear(enemy->gs) == 3)
        {
            press->released = TRUE;
        }
        break;
    case PRESS_RELEASE:
    {
        s32 value = ((enemy->spawnPos.y - enemy->pos.y) << 8) / 2048;
        Sub_08012568(enemy->index, (value << 8) | 0xFF);
        press->state = PRESS_FALL;
        break;
    }
    case PRESS_FALL:
        Sub_0802E57C(enemy->gs, &player);
        Sub_08012B84(&area, enemy->pos.x - 8, enemy->pos.y - 32, enemy->pos.x + 8, enemy->spawnPos.y + 32);
        if (Sub_08012D78(&player, &area) == TRUE)
        {
            value = Sub_08012588(enemy->index) & 0xFF00;
            value |= 0xFE;
            Sub_08012568(enemy->index, value);
        }
        else
        {
            value = Sub_08012588(enemy->index) & 0xFF00;
            value |= 0xFF;
            Sub_08012568(enemy->index, value);
            press->speed += 0x800;
            enemy->pos.y += press->speed >> 8;
            press->speed &= 0xFF;
            if (enemy->pos.y >= enemy->spawnPos.y)
            {
                Sub_08012568(enemy->index, 0);
                enemy->pos.y = enemy->spawnPos.y;
                press->state = PRESS_LOWERED;
            }
            pos = 0;
            do
            {
                other = Sub_0801BD34(&pos, &enemy->body);
                if (other != NULL)
                {
                    Sub_0801B0B4(other->index);
                    Sub_0801BE28(other);
                    Sub_0801B1C4(other);
                }
            } while (other != NULL);
        }
        break;
    case PRESS_PAUSE:
        if (Player_GetDrillGear(enemy->gs) == 3)
            press->released = TRUE;
        if (++press->pauseTimer == 3)
        {
            press->pauseTimer = 0;
            press->state = PRESS_FOLLOW;
        }
        break;
    }
    Sub_080436D4(enemy);
}

void Sub_08043690(struct Enemy *enemy)
{
    struct Press *press = ENEMY_WORK(enemy, Press);

    Sub_0801B064(press->sprites[0]);
    CLEAR_SPRITE(press->sprites[1]);
}

void Sub_080436A8(struct Enemy *enemy)
{
    struct Press *press = ENEMY_WORK(enemy, Press);

    Sub_0801B064(press->sprites[0]);
    CLEAR_SPRITE(press->sprites[1]);
}

void Sub_080436C0(struct Enemy *enemy)
{
    Sub_08043744(enemy);
    Sub_080436D4(enemy);
}

void Sub_080436D4(struct Enemy *enemy)
{
    struct Press *press = ENEMY_WORK(enemy, Press);

    press->sprites[0]->x = enemy->pos.x;
    press->sprites[0]->y = enemy->pos.y - 16;
    press->sprites[1]->x = enemy->pos.x;
    press->sprites[1]->y = enemy->pos.y + 16;
    Sub_08012C08(&enemy->body, &enemy->pos, 8, 32);
    ENEMY_SYNC_RECTS(enemy);
    if (Sub_0800DDD4(enemy->gs, &enemy->body) == TRUE)
    {
        press->sprites[0]->hidden = 0;
        press->sprites[1]->hidden = 0;
    }
    else
    {
        press->sprites[0]->hidden = 1;
        press->sprites[1]->hidden = 1;
    }
}

void Sub_08043744(struct Enemy *enemy)
{
    struct Press *press = ENEMY_WORK(enemy, Press);

    press->sprites[0] = Sub_0801AF20(enemy, 10);
    press->sprites[0]->oam.bits.priority = Sub_0800FC5C(enemy->gs, 0);
    SpriteAnim_Start(press->sprites[0], 0, 0);
    SpriteAnim_Update(press->sprites[0], gUnk_082BD59C);
    press->sprites[1] = (struct SpriteObj *)Sprite_Alloc(enemy->spawnPos.x, enemy->spawnPos.y, press->sprites[0]->priority);
    press->sprites[1]->oam = press->sprites[0]->oam;
    press->sprites[1]->centerX = press->sprites[0]->centerX;
    press->sprites[1]->centerY = press->sprites[0]->centerY;
    press->sprites[1]->useCamera = TRUE;
    SET_TILE(press->sprites[1], press->sprites[0]->tileNum);
    SpriteAnim_Start(press->sprites[1], 0, 0);
    press->sprites[1]->oam.bits.tileNum += 8;
}

// ---------------------------------------------------------------- Screw

void Sub_080437F4(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Screw *screw = ENEMY_WORK(enemy, Screw);
    struct ObjectParamMatch match;
    s8 side, dir;

    Sub_08012C08(&enemy->body, &enemy->pos, 15, 15);
    ENEMY_SYNC_RECTS(enemy);
    match.value = spawn->param & 0xFF;
    match.part = 0;
    screw->target = Sub_080121D0(GameState_GetMap(enemy->gs), 97, &match, 0);
    Sub_08045124(spawn->param >> 8, &side, &dir);
    Sub_08044D24(enemy, side, dir, &screw->mover);
}

void Sub_08043878(struct Enemy *enemy)
{
    struct Screw *screw = ENEMY_WORK(enemy, Screw);
    u16 height = Sub_08012588(screw->target);
    s32 pos;

    switch (screw->state)
    {
    case 0:
        if ((height & 0xFF) == 0xFF)
        {
            screw->returning = TRUE;
            screw->returnStep = screw->mover.pos / (height >> 8);
            if (screw->returnStep == 0)
                screw->returnStep = screw->mover.pos;
            screw->state++;
        }
        break;
    case 1:
        if ((height & 0xFF) != 0xFE)
        {
            Sub_08044E70(&screw->mover, 3, gUnk_082C4310[2], 0, Sub_08045014(&screw->mover, 1));
            pos = Sub_08044F58(&screw->mover, -screw->returnStep);
            Sub_08044EE4(enemy, &screw->mover);
            if (height == 0 && pos == 0)
                screw->state++;
        }
        break;
    case 2:
        screw->returning = FALSE;
        screw->state = 0;
        break;
    }
    if (height == 0 && Sub_0801B5E0(enemy) == 0)
    {
        Sub_08011F10(enemy->index);
        Sub_0801B1C4(enemy);
    }
    else
    {
        Sub_08044E08(enemy, &screw->mover);
        Sub_08012C08(&enemy->body, &enemy->pos, 15, 15);
    }
}

void Sub_08043970(struct Enemy *enemy)
{
    Sub_08044E64(&ENEMY_WORK(enemy, Screw)->mover);
}

void Sub_0804397C(struct Enemy *enemy)
{
    Sub_08044E64(&ENEMY_WORK(enemy, Screw)->mover);
}

void Sub_08043988(struct Enemy *enemy)
{
    struct Screw *screw = ENEMY_WORK(enemy, Screw);

    Sub_08044D98(enemy, screw->mover.side, screw->mover.dir, &screw->mover);
    Sub_08044E30(&screw->mover);
}

u32 Sub_080439B0(struct Enemy *enemy, struct DrillHit *hit)
{
    struct Screw *screw = ENEMY_WORK(enemy, Screw);
    s32 height = Sub_08012588(screw->target);
    s32 gear, side, animDir, oldDir, percent;

    if (!screw->returning && (height & 0xFF) != 0xFF && hit->direction > 1u)
    {
        gear = Player_GetDrillGear(enemy->gs);
        side = hit->side;
        animDir = 2;
        if (side == 1)
            animDir = 3;
        oldDir = Sub_08045014(&screw->mover, 1);
        percent = Sub_08044FBC(&screw->mover);
        if ((percent != 0 || oldDir != animDir) && percent != 100)
        {
            Sub_08044E70(&screw->mover, 3, gUnk_082C4310[gear], 0, animDir);
            Sub_08044FD8(enemy, &screw->mover, gear, side, 1);
            height = Sub_08044FBC(&screw->mover);
            Sub_08012568(screw->target, height);
        }
    }
    return 0;
}

// ---------------------------------------------------------------- Blocks

#define UPDATE_BLOCK_BODY(enemy, info)                                                                      \
    Sub_08012B84(&(enemy)->body, (enemy)->pos.x + (info)->left, (enemy)->pos.y + (info)->top,               \
        (enemy)->pos.x + (info)->right, (enemy)->pos.y + (info)->bottom)

void Sub_08043A70(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct DrillBlock *block = ENEMY_WORK(enemy, DrillBlock);
    u8 type = spawn->param;
    const struct DrillBlockType *info = Sub_080444A4(type);

    block->type = type;
    if (!info->respawns)
    {
        block->flag = Sub_080129BC(enemy->gs, enemy->index);
        if (block->flag != 0 && GameFlag_Get(enemy->gs, block->flag) == TRUE && !info->respawns)
        {
            Sub_0801B1C4(enemy);
            return;
        }
    }
    block->despawns = info->despawns;
    if (spawn->param & 0x100)
        block->flips |= BLOCK_FLIP_X;
    if (spawn->param & 0x200)
        block->flips |= BLOCK_FLIP_Y;
    if (gUnk_082C2CAC[type].falls)
        Sub_0801AEB8(enemy, info->bottom);
    UPDATE_BLOCK_BODY(enemy, info);
    ENEMY_SYNC_RECTS(enemy);
    if (Sub_08012588(enemy->index) == 0)
        Sub_08012568(enemy->index, info->hitPoints);
    enemy->hitPoints = Sub_08012588(enemy->index);
    enemy->maxHitPoints = info->hitPoints;
    if (!info->solid)
        enemy->flags ^= 8;
    Sub_08044198(enemy, block, type);
    Sub_080440B0(enemy, block);
    Sub_080442B4(enemy, block);
}

void Sub_08043BCC(struct Enemy *enemy)
{
    u32 ids[4];
    struct MapRect old;
    s32 pos = 0;
    struct MapRect player, area;
    struct MapOffset point;
    struct MapRect view;
    struct DrillBlock *block = ENEMY_WORK(enemy, DrillBlock);
    const struct DrillBlockType *info;
    struct Enemy *other;

    enemy->prevPos = enemy->pos;
    info = &gUnk_082C2CAC[block->type];
    switch (block->hitResult)
    {
    case 1:
        Sub_080440B0(enemy, block);
        block->hitResult = 0;
        break;
    case 2:
        if (!info->respawns)
            GameFlag_Set(enemy->gs, block->flag);
        Sub_08029E54(26);
        Sub_0801BECC(enemy, 1);
        Sub_0801B1C4(enemy);
        return;
    }
    if (block->type == BLOCK_TYPE_SOLID)
    {
        Sub_08012B84(&old, enemy->pos.x - 8, enemy->pos.y - 8, enemy->pos.x + 8, enemy->pos.y + 8);
        ids[0] = Sub_0800F908(enemy->gs, old.left, old.top);
        ids[1] = Sub_0800F908(enemy->gs, old.right, old.top);
        ids[2] = Sub_0800F908(enemy->gs, old.left, old.bottom);
        ids[3] = Sub_0800F908(enemy->gs, old.right, old.bottom);
        Sub_0800FAA8(enemy->gs, &old, 0);
    }
    else
    {
        old = enemy->body;
    }
    if (Sub_08044410(enemy, block) == TRUE)
    {
        if (block->type == BLOCK_TYPE_SOLID)
            enemy->flags &= ~8;
        Sub_0801CE10(enemy);
        UPDATE_BLOCK_BODY(enemy, info);
        do
        {
            other = Sub_0801BCE0(&pos, 99, &enemy->body);
            if (other != NULL)
            {
                if (other != enemy && gUnk_082C2CAC[ENEMY_WORK(other, DrillBlock)->type].solid)
                {
                    if (enemy->pos.y < other->pos.y)
                        enemy->pos.y = other->body.top - info->bottom - 1;
                    else
                        enemy->pos.y = other->body.bottom - info->top + 1;
                    UPDATE_BLOCK_BODY(enemy, info);
                    Sub_0801CE04(enemy);
                }
            }
        } while (other != NULL);
    }
    else
    {
        UPDATE_BLOCK_BODY(enemy, info);
        if (block->type == BLOCK_TYPE_SOLID)
        {
            Sub_0800FAA8(enemy->gs, &old, 0xBF);
            enemy->flags |= 8;
        }
    }
    if (block->type == BLOCK_TYPE_SOLID)
    {
        Sub_0802F8E4(enemy->gs, &player);
        Sub_08012B84(&area, enemy->pos.x - 16, enemy->pos.y - 16, enemy->pos.x + 15, enemy->pos.y + 15);
        if (Sub_08012D78(&player, &area) == TRUE)
        {
            Sub_08012BAC(&point, old.left, old.top);
            Sub_0800FA88(enemy->gs, &point, ids[0]);
            Sub_08012BAC(&point, old.right, old.top);
            Sub_0800FA88(enemy->gs, &point, ids[1]);
            Sub_08012BAC(&point, old.left, old.bottom);
            Sub_0800FA88(enemy->gs, &point, ids[2]);
            Sub_08012BAC(&point, old.right, old.bottom);
            Sub_0800FA88(enemy->gs, &point, ids[3]);
        }
    }
    ENEMY_SYNC_RECTS(enemy);
    Sub_080442B4(enemy, block);
    Sub_0801C010(enemy, (u32)&block->flash);
    if (block->despawns == TRUE)
    {
        Sub_0800F96C(enemy->gs, &view);
        view.left -= 16;
        view.right += 16;
        view.top -= 16;
        view.bottom += 16;
        if (!Sub_08012D40(&view, &enemy->pos) && !Sub_08012D40(&view, &enemy->spawnPos))
        {
            Sub_08011F10(enemy->index);
            Sub_0801B1C4(enemy);
        }
    }
}

void Sub_08043F50(struct Enemy *enemy)
{
    struct DrillBlock *block = ENEMY_WORK(enemy, DrillBlock);
    struct MapRect rect;

    if (block->sprites[0] != NULL)
        Sub_08044290(block);
    Sub_080561A4(enemy);
    if (block->type == BLOCK_TYPE_SOLID)
    {
        Sub_08012B84(&rect, enemy->pos.x - 8, enemy->pos.y - 8, enemy->pos.x + 8, enemy->pos.y + 8);
        Sub_0800FAA8(enemy->gs, &rect, 0);
    }
}

void Sub_08043FAC(struct Enemy *enemy)
{
    Sub_08043F50(enemy);
}

void Sub_08043FB8(struct Enemy *enemy)
{
    struct DrillBlock *block = ENEMY_WORK(enemy, DrillBlock);

    Sub_08044198(enemy, block, block->type);
    Sub_080440B0(enemy, block);
    Sub_080442B4(enemy, block);
}

u32 Sub_08043FE0(struct Enemy *enemy, struct DrillHit *hit)
{
    struct DrillBlock *block = ENEMY_WORK(enemy, DrillBlock);
    u32 result;

    if (!gUnk_082C2CAC[block->type].drillable)
        return 0;
    if (enemy->maxHitPoints == 0)
    {
        Sub_0801BFE4(enemy, (u32)&block->flash, 0);
        return 0;
    }
    result = Sub_0801B5D0(enemy, hit);
    if (result == 2)
    {
        block->hitResult = result;
    }
    else if (result == 1)
    {
        Sub_08029E54(141);
        block->hitResult = result;
    }
    return result;
}

u32 Sub_08044044(struct Enemy *enemy)
{
    struct DrillBlock *block = ENEMY_WORK(enemy, DrillBlock);
    u32 result;

    if (enemy->maxHitPoints == 0)
        return 0;
    result = Sub_0801B61C(enemy, 0xFFFE);
    if (result == 2)
        block->hitResult = result;
    else if (result == 1)
        block->hitResult = result;
    return result;
}

bool32 Sub_0804407C(struct Enemy *enemy)
{
    struct DrillBlock *block = ENEMY_WORK(enemy, DrillBlock);

    if (!gUnk_082C2CAC[block->type].hurts || !Sub_08056294(enemy, &enemy->body))
        return FALSE;
    return TRUE;
}

// Loads the tiles for the current damage
void Sub_080440B0(struct Enemy *enemy, struct DrillBlock *block)
{
    const struct DrillBlockType *info = &gUnk_082C2CAC[block->type];
    s32 size;
    s32 offset;
    s32 i;

    switch (block->frame)
    {
    case 2:
        if (enemy->hitPoints != enemy->maxHitPoints)
            block->frame = 1;
        else
            block->frame = 0;
        break;
    case 3:
        if (enemy->hitPoints < enemy->maxHitPoints / 2)
            block->frame = 2;
        else if (enemy->hitPoints < enemy->maxHitPoints)
            block->frame = 1;
        else
            block->frame = 0;
        break;
    case 1:
    default:
        block->frame = 0;
        break;
    }
    size = SpriteShape_GetTileCount(block->sprites[0]->oam.bits.shape, block->sprites[0]->oam.bits.size,
        block->sprites[0]->oam.bits.bpp) * 32;
    offset = block->frame * (block->spriteCount * size);
    for (i = 0; i < block->spriteCount; i++)
        Sprite_QueueTileCopy(info->tiles + i * size + offset, OBJ_TILE_ADDR(block->sprites[i]->oam.bits.tileNum), size);
}

void Sub_08044198(struct Enemy *enemy, struct DrillBlock *block, u32 type)
{
    const struct DrillBlockType *info = &gUnk_082C2CAC[type];
    u32 palette = Sub_08012810(info->paletteId);
    s32 shape = info->shape;
    s32 count;
    s32 i;

    switch (shape)
    {
    case 3:
        count = 4;
        shape = 2;
        break;
    case 7:
    case 11:
        count = 2;
        shape = 2;
        break;
    default:
        count = 1;
        break;
    }
    for (i = 0; i < count; i++)
    {
        block->sprites[i] = Sub_0801AF20(enemy, shape);
        block->sprites[i]->tiles = &gUnk_082C2F8C[type];
        SpriteAnim_Start(block->sprites[i], 0, 0);
        block->sprites[i]->oam.bits.paletteNum = palette;
        block->sprites[i]->priority = 165;
        if (block->flips & BLOCK_FLIP_X)
            block->sprites[i]->oam.bits.matrixNum |= 8;
        if (block->flips & BLOCK_FLIP_Y)
            block->sprites[i]->oam.bits.matrixNum |= 16;
    }
    block->spriteCount = count;
}

void Sub_08044290(struct DrillBlock *block)
{
    s32 i;

    for (i = 0; i < block->spriteCount; i++)
        Sub_0801B064(block->sprites[i]);
}

// Places the sprites
void Sub_080442B4(struct Enemy *enemy, struct DrillBlock *block)
{
    const struct MapOffset *offsets;
    u32 hidden;
    s32 i;

    switch (gUnk_082C2CAC[block->type].shape)
    {
    case 3:
        if ((block->flips & (BLOCK_FLIP_X | BLOCK_FLIP_Y)) == (BLOCK_FLIP_X | BLOCK_FLIP_Y))
            offsets = gUnk_082C312C;
        else if (block->flips & BLOCK_FLIP_X)
            offsets = gUnk_082C310C;
        else if (block->flips & BLOCK_FLIP_Y)
            offsets = gUnk_082C311C;
        else
            offsets = gUnk_082C30FC;
        block->sprites[0]->x = enemy->pos.x + offsets[0].x;
        block->sprites[0]->y = enemy->pos.y + offsets[0].y;
        block->sprites[1]->x = enemy->pos.x + offsets[1].x;
        block->sprites[1]->y = enemy->pos.y + offsets[1].y;
        block->sprites[2]->x = enemy->pos.x + offsets[2].x;
        block->sprites[2]->y = enemy->pos.y + offsets[2].y;
        block->sprites[3]->x = enemy->pos.x + offsets[3].x;
        block->sprites[3]->y = enemy->pos.y + offsets[3].y;
        break;
    case 7:
        if (block->flips & BLOCK_FLIP_X)
        {
            block->sprites[0]->x = enemy->pos.x + 16;
            block->sprites[1]->x = enemy->pos.x - 16;
        }
        else
        {
            block->sprites[0]->x = enemy->pos.x - 16;
            block->sprites[1]->x = enemy->pos.x + 16;
        }
        block->sprites[0]->y = enemy->pos.y;
        block->sprites[1]->y = enemy->pos.y;
        break;
    case 11:
        block->sprites[0]->x = enemy->pos.x;
        block->sprites[1]->x = enemy->pos.x;
        if (block->flips & BLOCK_FLIP_Y)
        {
            block->sprites[0]->y = enemy->pos.y + 16;
            block->sprites[1]->y = enemy->pos.y - 16;
        }
        else
        {
            block->sprites[0]->y = enemy->pos.y - 16;
            block->sprites[1]->y = enemy->pos.y + 16;
        }
        break;
    default:
        block->sprites[0]->x = enemy->pos.x;
        block->sprites[0]->y = enemy->pos.y;
        break;
    }
    hidden = Sub_0800DE38(enemy->gs, &enemy->body) != TRUE;
    for (i = 0; i < block->spriteCount; i++)
        block->sprites[i]->hidden = hidden;
}

bool32 Sub_08044410(struct Enemy *enemy, struct DrillBlock *block)
{
    struct MapRect view;
    struct MapRect area;

    Sub_0800E014(enemy->gs, &view);
    if (enemy->body.top <= view.bottom)
    {
        area = view;
        area.left -= 16;
        area.right += 16;
        if (enemy->body.left <= area.right && enemy->body.right >= area.left
         && gUnk_082C2CAC[block->type].falls && !Sub_0801C49C(enemy))
            return TRUE;
    }
    return FALSE;
}

const struct DrillBlockType *Sub_080444A4(u32 type)
{
    if (type >= BLOCK_TYPE_COUNT)
        type = 0;
    return &gUnk_082C2CAC[type];
}

void Sub_080444BC(struct DrillBlock *block, s32 priority, s32 mode)
{
    s32 i;

    if (mode == 0)
    {
        for (i = 0; i < block->spriteCount; i++)
            block->sprites[i]->priority = priority - 91;
    }
    else
    {
        for (i = 0; i < block->spriteCount; i++)
            block->sprites[i]->priority = priority;
    }
}

void Sub_080444FC(struct Enemy *enemy)
{
    Sub_08012C08(&enemy->body, &enemy->pos, 15, 15);
    ENEMY_SYNC_RECTS(enemy);
}
