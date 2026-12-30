#include "engine_58ec4.h"

// The four blocks making up a 32x32 one (engine_0ec90.h)
struct BreakBlockTiles
{
    /* 0x0 */ u8 blocks[4];
    /* 0x4 */ u16 linkedBlocks[4];
};

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern bool32 Sub_0800D8EC(struct GameState *gs, u32 blockId, const struct MapRect *rect, struct MapRect *out);
extern void Sub_0800EF80(struct BreakBlockTiles *out, s32 a, u32 b);
extern void Sub_0800FBA0(struct GameState *gs, u16 position, struct MapOffset *out);
extern void MapBlock_GetUnkAltTiles(u16 *out);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern u16 Sub_08015ED0(struct GameState *gs);
extern u16 Sub_08015EDC(struct MapLayer *layer, s16 x, s16 y);
extern bool32 Sub_0801642C(struct GameState *gs);
extern s32 Sub_080175B8(struct GameState *gs);
extern void Sub_08019BF8(s32 srcOffset, s32 destOffset, s32 count, s32 mode);
extern void Sub_0802FBC8(struct GameState *gs, struct EnemyVec *out);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);
extern s32 Sub_080304C8(struct GameState *gs);
extern s32 Sub_0807CC74(u32 arg0, void (*callback)(u32 unused, struct SwitchBlocks *blocks), struct SwitchBlocks *blocks);
extern struct SpriteObj *Sub_080B2BF8(struct Enemy *enemy, const struct SpriteFrameTiles *tiles, u32 shapeSize);

#define MAP_LAYER(gs)   ((struct MapLayer *)(gs)->mapSize)

// ---------------------------------------------------------------- Guard shot

// 0x08058EC4
void Sub_08058EC4(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct GuardShot *shot = ENEMY_WORK(enemy, GuardShot);
    struct MapOffset pos;

    shot->state = GUARD_SHOT_START;
    shot->direction = DIR_LEFT;
    shot->sprite = Sub_0801AF20(enemy, 6);
    shot->sprite->oam.bits.paletteNum = Sub_08012810(30);
    pos.x = enemy->pos.x;
    pos.y = enemy->pos.y;
    Sub_08012C08(&enemy->body, &pos, 13, 4);
    Sub_08012C08(&enemy->hitRect, &pos, 13, 4);
    SpriteAnim_Start(shot->sprite, 0, 0);
    if (shot->direction == DIR_LEFT)
        SpriteAnim_Update(shot->sprite, gUnk_083099A0[0]);
    else
        SpriteAnim_Update(shot->sprite, gUnk_083099A0[1]);
}

// 0x08058F58
void Sub_08058F58(struct Enemy *enemy)
{
    struct GuardShot *shot = ENEMY_WORK(enemy, GuardShot);

    if ((enemy->state & ENEMY_STATE_DEAD) || Sub_0801B5E0(enemy) != TRUE)
        shot->state = GUARD_SHOT_REMOVE;
    else if (Sub_08014DC0(enemy->gs, enemy->pos.x, enemy->pos.y))
        shot->state = GUARD_SHOT_REMOVE;

    enemy->prevPos = enemy->pos;
    switch (shot->state)
    {
    case GUARD_SHOT_START:
        if (enemy->direction == DIR_LEFT)
        {
            enemy->speed.x.fixed = -0x30000;
            enemy->speed.y.fixed = 0;
            shot->direction = DIR_LEFT;
        }
        else
        {
            enemy->speed.x.fixed = 0x30000;
            enemy->speed.y.fixed = 0;
            shot->direction = DIR_RIGHT;
        }
        shot->state++;
        break;
    case GUARD_SHOT_FLY:
        if (Sub_0801C2D8(enemy) == TRUE)
            shot->state = GUARD_SHOT_REMOVE;
        break;
    case GUARD_SHOT_REMOVE:
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
        return;
    }

    Sub_0801AEF0(enemy, shot->sprite);
    if (shot->direction == DIR_LEFT)
        SpriteAnim_Update(shot->sprite, gUnk_083099A0[0]);
    else
        SpriteAnim_Update(shot->sprite, gUnk_083099A0[1]);
}

// 0x08059028
void Sub_08059028(struct Enemy *enemy)
{
    Sub_0801B064(ENEMY_WORK(enemy, GuardShot)->sprite);
}

// 0x08059038
u32 Sub_08059038(struct Enemy *enemy, struct EnemyHit *hit)
{
    Sub_0801C128(enemy, hit, 0);
    enemy->state |= ENEMY_STATE_DEAD;
    return 1;
}

// 0x08059054
u32 Sub_08059054(struct Enemy *enemy, struct DrillHit *hit)
{
    return 0;
}

// 0x08059058
void Sub_08059058(struct Enemy *enemy)
{
    struct GuardShot *shot = ENEMY_WORK(enemy, GuardShot);

    Sub_0801BF48(&shot->savedAnim, shot->sprite);
    Sub_0801B064(shot->sprite);
}

// 0x08059074
void Sub_08059074(struct Enemy *enemy)
{
    struct GuardShot *shot = ENEMY_WORK(enemy, GuardShot);

    shot->sprite = Sub_0801AF20(enemy, 6);
    shot->sprite->oam.bits.paletteNum = Sub_08012810(30);
    Sub_0801BF58(&shot->savedAnim, shot->sprite);
    SpriteAnim_ApplyFrame(shot->sprite, gUnk_083099A0[ENEMY_ANIM(enemy)]);
    Sub_0801AEF0(enemy, shot->sprite);
}

// ---------------------------------------------------------------- Guard wave

// 0x080590CC
void Sub_080590CC(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct GuardWave *wave = ENEMY_WORK(enemy, GuardWave);
    struct MapOffset pos;

    wave->state = GUARD_SHOT_START;
    wave->direction = DIR_LEFT;
    wave->timer = 0;
    wave->sprite = Sub_080B2BF8(enemy, gUnk_0830AE18, 7);
    wave->sprite->oam.bits.paletteNum = Sub_08012810(30);
    pos.x = enemy->pos.x;
    pos.y = enemy->pos.y;
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    Sub_08012C08(&enemy->hitRect, &pos, 24, 24);
    SpriteAnim_Start(wave->sprite, 0, 0);
    if (wave->direction == DIR_LEFT)
        SpriteAnimOffset_Update(wave->sprite, gUnk_0830AE10[0], 0);
    else
        SpriteAnimOffset_Update(wave->sprite, gUnk_0830AE10[1], 0);
}

// 0x0805916C
void Sub_0805916C(struct Enemy *enemy)
{
    struct GuardWave *wave = ENEMY_WORK(enemy, GuardWave);

    enemy->prevPos = enemy->pos;
    switch (wave->state)
    {
    case GUARD_SHOT_START:
        wave->direction = enemy->direction;
        wave->state++;
        break;
    case GUARD_SHOT_FLY:
        if (++wave->timer > 10)
            wave->state = GUARD_SHOT_REMOVE;
        break;
    case GUARD_SHOT_REMOVE:
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
        return;
    }

    Sub_0801AEF0(enemy, wave->sprite);
    Sub_080592A0(wave);
    if (wave->direction == DIR_LEFT)
        SpriteAnimOffset_Update(wave->sprite, gUnk_0830AE10[0], 0);
    else
        SpriteAnimOffset_Update(wave->sprite, gUnk_0830AE10[1], 0);
}

// 0x08059200
void Sub_08059200(struct Enemy *enemy)
{
    Sub_0801B064(ENEMY_WORK(enemy, GuardWave)->sprite);
}

// 0x08059210
u32 Sub_08059210(struct Enemy *enemy, struct EnemyHit *hit)
{
    Sub_0801C128(enemy, hit, 0);
    enemy->state |= ENEMY_STATE_DEAD;
    return 1;
}

// 0x0805922C
u32 Sub_0805922C(struct Enemy *enemy, struct DrillHit *hit)
{
    return 0;
}

// 0x08059230
void Sub_08059230(struct Enemy *enemy)
{
    struct GuardWave *wave = ENEMY_WORK(enemy, GuardWave);

    Sub_0801BF48(&wave->savedAnim, wave->sprite);
    Sub_0801B064(wave->sprite);
}

// 0x0805924C
void Sub_0805924C(struct Enemy *enemy)
{
    struct GuardWave *wave = ENEMY_WORK(enemy, GuardWave);

    wave->sprite = Sub_080B2BF8(enemy, gUnk_0830AE18, 7);
    wave->sprite->oam.bits.paletteNum = Sub_08012810(30);
    Sub_0801BF58(&wave->savedAnim, wave->sprite);
    SpriteAnimOffset_Update(wave->sprite, gUnk_0830AE10[0], 0);
    Sub_0801AEF0(enemy, wave->sprite);
}

// 0x080592A0
void Sub_080592A0(struct GuardWave *wave)
{
    wave->sprite->x = wave->guard->pos.x;
    wave->sprite->y = wave->guard->pos.y;
}

// ---------------------------------------------------------------- Timed block

// 0x080592B4
bool32 Sub_080592B4(struct Enemy *enemy)
{
    s32 index = 0;
    struct Enemy *other;

    while (TRUE)
    {
        other = Sub_0801BC98(&index, &enemy->body);
        if (other != NULL && other->typeId != 0xFF)
        {
            if (other->typeId == 0x86)
                continue;
            return TRUE;
        }
        return FALSE;
    }
}

// 0x080592E4
bool32 Sub_080592E4(struct Enemy *enemy, struct TimedBlock *block)
{
    ENEMY_PHASE(enemy) = TIMED_BLOCK_WARN;
    return TRUE;
}

// 0x080592F0
bool32 Sub_080592F0(struct Enemy *enemy, struct TimedBlock *block)
{
    struct MapRect rect;

    if (--block->timer < 0)
    {
        block->timer = -1;
        Sub_0802E57C(enemy->gs, &rect);
        if (Sub_08012D78(&rect, &enemy->body) == TRUE || Sub_080592B4(enemy) == TRUE)
        {
            block->isFree = FALSE;
            return TRUE;
        }
        if (block->isFree == TRUE)
            ENEMY_PHASE(enemy) = TIMED_BLOCK_APPEAR;
        block->isFree = TRUE;
    }
    switch (block->timer)
    {
    case 59:
        Sub_08029E54(0x60);
        break;
    case 29:
        Sub_08029E54(0x61);
        break;
    case 0:
        Sub_08029E54(0x62);
        break;
    }
    return TRUE;
}

// 0x08059378
bool32 Sub_08059378(struct Enemy *enemy, struct TimedBlock *block)
{
    struct BreakBlockTiles tiles;
    struct MapOffset corners[4] = {
        { enemy->pos.x - 16, enemy->pos.y - 16 },
        { enemy->pos.x, enemy->pos.y - 16 },
        { enemy->pos.x - 16, enemy->pos.y },
        { enemy->pos.x, enemy->pos.y },
    };
    struct MapRect rect;
    s32 i;

    Sub_0802E57C(enemy->gs, &rect);
    if (Sub_08012D78(&rect, &enemy->body) == TRUE || Sub_080592B4(enemy) == TRUE)
    {
        block->isFree = FALSE;
        return TRUE;
    }
    block->isFree = TRUE;
    Sub_0800EF80(&tiles, block->tilesArgA, block->tilesArgB);
    Sub_08059548(enemy);
    for (i = 0; i < 4; i++)
    {
        Sub_0800FA88(enemy->gs, &corners[i], 0xBF);
        MapBlock_SetDurability(Sub_08015EDC(MAP_LAYER(enemy->gs), corners[i].x, corners[i].y), gBlockDurability[0xBF]);
    }
    Sub_08029E54(0xB5);
    ENEMY_PHASE(enemy) = TIMED_BLOCK_SOLIDIFY;
    return TRUE;
}

// 0x0805945C
bool32 Sub_0805945C(struct Enemy *enemy, struct TimedBlock *block)
{
    if (block->sprite->anim.event == ANIM_EVENT_END)
    {
        block->sprite->hidden = TRUE;
        ENEMY_PHASE(enemy) = TIMED_BLOCK_DONE;
    }
    return TRUE;
}

// 0x08059478
bool32 Sub_08059478(struct Enemy *enemy, struct TimedBlock *block)
{
    struct BreakBlockTiles tiles;
    struct MapOffset corners[4] = {
        { enemy->pos.x - 16, enemy->pos.y - 16 },
        { enemy->pos.x, enemy->pos.y - 16 },
        { enemy->pos.x - 16, enemy->pos.y },
        { enemy->pos.x, enemy->pos.y },
    };
    s32 i;
    u16 position;

    Sub_0800EF80(&tiles, block->tilesArgA, block->tilesArgB);
    for (i = 0; i < 4; i++)
    {
        Sub_0800FA88(enemy->gs, &corners[i], tiles.blocks[i]);
        Sub_0800F9D4(enemy->gs, &corners[i], tiles.linkedBlocks[i], TRUE);
        position = Sub_08015EDC(MAP_LAYER(enemy->gs), corners[i].x, corners[i].y);
        MapBlock_SetDurability(position, gBlockDurability[MAP_LAYER(enemy->gs)->map->attributes[position]]);
    }
    Sub_0801B0B4(enemy->index);
    Sub_0801B1C4(enemy);
    return FALSE;
}

// 0x08059548
// Pushes the player out of the block
void Sub_08059548(struct Enemy *enemy)
{
    s32 dx = 0;
    s32 dy = 0;
    struct MapOffset pos;
    struct MapRect rect;
    struct EnemyVec speed = { { 0 }, { 0 } };
    s32 playerEdge;
    s32 blockEdge;

    Sub_080117BC(enemy->gs, &pos);
    Sub_0802E57C(enemy->gs, &rect);
    if (Sub_08012D78(&rect, &enemy->body) == TRUE)
    {
        Sub_0802FBC8(enemy->gs, &speed);
        if (Sub_080304C8(enemy->gs) == DIR_RIGHT)
        {
            playerEdge = rect.right + speed.x.part.pixel;
            blockEdge = enemy->body.left;
            if (playerEdge > blockEdge)
                dx = blockEdge - playerEdge;
        }
        else
        {
            playerEdge = rect.left + speed.x.part.pixel;
            blockEdge = enemy->body.right;
            if (playerEdge < blockEdge)
                dx = blockEdge - playerEdge;
        }
        dx += enemy->speed.x.part.pixel;
        dy += enemy->speed.y.part.pixel;
        Sub_0803044C(enemy->gs, dx, dy);
    }
}

// 0x080595F0
void Sub_080595F0(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct TimedBlock *block = ENEMY_WORK(enemy, TimedBlock);

    ENEMY_PHASE(enemy) = TIMED_BLOCK_INIT;
    ENEMY_ANIM(enemy) = 0xFF;
    block->isFree = FALSE;
    block->timer = 90;
    block->sprite = Sub_0801AF20(enemy, 2);
    block->sprite->hidden = TRUE;
    block->sprite->oam.bits.paletteNum = 3;
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 16, 16);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 16, 16);
}

// 0x0805965C
void Sub_0805965C(struct Enemy *enemy)
{
    struct TimedBlock *block = ENEMY_WORK(enemy, TimedBlock);
    u8 anim;

    if (gUnk_0830AE40[ENEMY_PHASE(enemy)].func(enemy, block))
    {
        Sub_0801AEF0(enemy, block->sprite);
        anim = ENEMY_ANIM(enemy);
        ENEMY_ANIM(enemy) = gUnk_0830AE40[ENEMY_PHASE(enemy)].anim;
        if (ENEMY_ANIM(enemy) != anim)
            SpriteAnim_Start(block->sprite, 0, 0);
        if (Sub_0801C030(enemy, 16, 16))
            block->sprite->hidden = FALSE;
        else
            block->sprite->hidden = TRUE;
        SpriteAnim_Update(block->sprite, gUnk_0830B8CC[ENEMY_ANIM(enemy)]);
    }
}

// 0x080596E8
void Sub_080596E8(struct Enemy *enemy)
{
    Sub_0801B064(ENEMY_WORK(enemy, TimedBlock)->sprite);
}

// 0x080596F8
u32 Sub_080596F8(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct TimedBlock *block = ENEMY_WORK(enemy, TimedBlock);

    block->isFree = FALSE;
    return 0;
}

// 0x08059704
u32 Sub_08059704(struct Enemy *enemy, struct DrillHit *hit)
{
    return 0;
}

// 0x08059708
u32 Sub_08059708(struct Enemy *enemy, struct DrillHit *hit)
{
    return 0;
}

// 0x0805970C
void Sub_0805970C(struct Enemy *enemy)
{
    struct TimedBlock *block = ENEMY_WORK(enemy, TimedBlock);

    Sub_0801BF48(&block->savedAnim, block->sprite);
    Sub_0801B064(block->sprite);
}

// 0x08059728
void Sub_08059728(struct Enemy *enemy)
{
    struct TimedBlock *block = ENEMY_WORK(enemy, TimedBlock);

    block->sprite = Sub_0801AF20(enemy, 2);
    block->sprite->oam.bits.paletteNum = 3;
    Sub_0801BF58(&block->savedAnim, block->sprite);
    SpriteAnim_ApplyFrame(block->sprite, gUnk_0830B8CC[ENEMY_ANIM(enemy)]);
    Sub_0801AEF0(enemy, block->sprite);
    if (Sub_0801C030(enemy, 16, 16))
        block->sprite->hidden = FALSE;
    else
        block->sprite->hidden = TRUE;
}

// ---------------------------------------------------------------- Crack block

// 0x08059790
void Sub_08059790(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct CrackBlock *block = ENEMY_WORK(enemy, CrackBlock);

    enemy->pos.x += 16;
    enemy->pos.y += 16;
    Sub_08012B84(&enemy->body, enemy->spawnPos.x, enemy->spawnPos.y, enemy->spawnPos.x + 31, enemy->spawnPos.y + 31);
    ENEMY_SYNC_RECTS(enemy);
    enemy->spawnPos = enemy->pos;
    block->direction = Sub_080175B8(enemy->gs);
}

// 0x080597E8
void Sub_080597E8(struct Enemy *enemy)
{
    struct CrackBlock *block = ENEMY_WORK(enemy, CrackBlock);
    struct MapOffset pos;
    struct MapOffset corner;
    s32 i;

    switch (ENEMY_PHASE(enemy))
    {
    case CRACK_BLOCK_WAIT:
        if (Sub_080118A8(enemy->gs) == 16)
        {
            block->isCracked = TRUE;
            ENEMY_PHASE(enemy) = CRACK_BLOCK_START;
            return;
        }
        if (enemy->drillHitting)
            return;
        Sub_0801B1C4(enemy);
        return;
    case CRACK_BLOCK_START:
        Sub_08059BD8(enemy, block, TRUE);
        Sub_0800FBA0(enemy->gs, enemy->param, &pos);
        Sub_0800F9D4(enemy->gs, &pos, 0, TRUE);
        Sub_08012BAC(&corner, pos.x + 16, pos.y);
        Sub_0800F9D4(enemy->gs, &corner, 0, TRUE);
        Sub_08012BAC(&corner, pos.x, pos.y + 16);
        Sub_0800F9D4(enemy->gs, &corner, 0, TRUE);
        Sub_08012BAC(&corner, pos.x + 16, pos.y + 16);
        Sub_0800F9D4(enemy->gs, &corner, 0, TRUE);
        Sub_08059CF8(enemy, block, 1);
        ENEMY_PHASE(enemy) = CRACK_BLOCK_DRILLED;
        break;
    case CRACK_BLOCK_DRILLED:
        if (Sub_080118A8(enemy->gs) == 7)
        {
            ENEMY_PHASE(enemy) = CRACK_BLOCK_BROKEN;
        }
        else if (!enemy->drillHitting)
        {
            ENEMY_PHASE(enemy) = CRACK_BLOCK_RELEASED;
        }
        else if (ENEMY_ANIM(enemy) == 0 && block->sprites[0]->anim.event == ANIM_EVENT_END)
        {
            for (i = 0; i < CRACK_BLOCK_PIECES; i++)
                SpriteAnim_Start(block->sprites[i], 0, 0);
            ENEMY_ANIM(enemy) = 1;
        }
        break;
    case CRACK_BLOCK_RELEASED:
        Sub_08059CF8(enemy, block, 2);
        for (i = 0; i < CRACK_BLOCK_PIECES; i++)
            SpriteAnim_Start(block->sprites[i], 0, 0);
        ENEMY_ANIM(enemy) = 2;
        ENEMY_PHASE(enemy) = CRACK_BLOCK_END;
        break;
    case CRACK_BLOCK_BROKEN:
        Sub_08059CF8(enemy, block, 3);
        for (i = 0; i < CRACK_BLOCK_PIECES; i++)
            SpriteAnim_Start(block->sprites[i], 0, 0);
        ENEMY_ANIM(enemy) = 3;
        ENEMY_PHASE(enemy) = CRACK_BLOCK_END;
        break;
    case CRACK_BLOCK_END:
        if (block->sprites[0]->anim.event == ANIM_EVENT_END && (block->moveDone == TRUE || block->move == 0))
            ENEMY_PHASE(enemy) = CRACK_BLOCK_REMOVE;
        break;
    case CRACK_BLOCK_REMOVE:
    default:
        Sub_0801B1C4(enemy);
        return;
    }

    if (block->sprites[0]->anim.event != ANIM_EVENT_END)
    {
        for (i = 0; i < CRACK_BLOCK_PIECES; i++)
            SpriteAnim_Update(block->sprites[i], gUnk_0830F1F8[ENEMY_ANIM(enemy)]);
    }
    Sub_08059D04(enemy, block);
    Sub_08059D90(enemy, block);
    Sub_08059C88(enemy, block);
}

// 0x08059A4C
void Sub_08059A4C(struct Enemy *enemy)
{
    struct CrackBlock *block = ENEMY_WORK(enemy, CrackBlock);
    s32 position = enemy->param;
    u16 tiles[4];
    struct MapOffset pos;
    struct MapOffset corner;
    u8 durability;

    if (block->isCracked == TRUE)
    {
        MapBlock_GetUnkAltTiles(tiles);
        Sub_0800FBA0(enemy->gs, position, &pos);
        Sub_0800F9D4(enemy->gs, &pos, tiles[0], TRUE);
        Sub_08012BAC(&corner, pos.x + 16, pos.y);
        Sub_0800F9D4(enemy->gs, &corner, tiles[1], TRUE);
        Sub_08012BAC(&corner, pos.x, pos.y + 16);
        Sub_0800F9D4(enemy->gs, &corner, tiles[2], TRUE);
        Sub_08012BAC(&corner, pos.x + 16, pos.y + 16);
        Sub_0800F9D4(enemy->gs, &corner, tiles[3], TRUE);
        Sub_08059C64(enemy, block);
    }
    durability = MapBlock_GetDurability(position);
    MapBlock_SetDurability(position, durability ^ 0xF);
}

// 0x08059B18
void Sub_08059B18(struct Enemy *enemy)
{
    struct CrackBlock *block = ENEMY_WORK(enemy, CrackBlock);
    s32 i;

    if (block->sprites[0] != NULL)
    {
        for (i = 0; i < CRACK_BLOCK_PIECES; i++)
            Sub_0801BF48(&block->savedAnims[i], block->sprites[i]);
        Sub_08059C64(enemy, block);
        block->isHidden = TRUE;
    }
}

// 0x08059B60
void Sub_08059B60(struct Enemy *enemy)
{
    struct CrackBlock *block = ENEMY_WORK(enemy, CrackBlock);
    s32 i;

    if (block->isHidden == TRUE)
    {
        Sub_08059BD8(enemy, block, FALSE);
        for (i = 0; i < CRACK_BLOCK_PIECES; i++)
        {
            Sub_0801BF58(&block->savedAnims[i], block->sprites[i]);
            SpriteAnim_ApplyFrame(block->sprites[i], gUnk_0830F1F8[ENEMY_ANIM(enemy)]);
        }
        Sub_08059C88(enemy, block);
        block->isHidden = FALSE;
    }
}

// 0x08059BD4
u32 Sub_08059BD4(struct Enemy *enemy, struct EnemyHit *hit)
{
    return 0;
}

// 0x08059BD8
void Sub_08059BD8(struct Enemy *enemy, struct CrackBlock *block, s32 update)
{
    s32 i;
    struct SpriteObj *sprite;

    for (i = 0; i < CRACK_BLOCK_PIECES; i++)
    {
        sprite = Sub_0801AF20(enemy, 2);
        sprite->tiles = gUnk_0830F0D4[i];
        SpriteAnim_Start(sprite, 0, 0);
        if (update == TRUE)
            SpriteAnim_Update(sprite, gUnk_0830F1F8[ENEMY_ANIM(enemy)]);
        block->sprites[i] = sprite;
    }
    Sub_08019BF8(16, Sub_08012810(0x9A) * 16 + 0x100, 16, 2);
}

// 0x08059C64
void Sub_08059C64(struct Enemy *enemy, struct CrackBlock *block)
{
    s32 i;

    if (block->sprites[0] != NULL)
    {
        for (i = 0; i < CRACK_BLOCK_PIECES; i++)
        {
            Sub_0801B064(block->sprites[i]);
            block->sprites[i] = NULL;
        }
    }
}

// 0x08059C88
void Sub_08059C88(struct Enemy *enemy, struct CrackBlock *block)
{
    bool32 hidden;
    s32 i;

    if (Sub_0800DDD4(enemy->gs, &enemy->body) == TRUE)
        hidden = FALSE;
    else
        hidden = TRUE;

    block->sprites[0]->x = enemy->pos.x - 16;
    block->sprites[0]->y = enemy->pos.y - 16;
    block->sprites[1]->x = enemy->pos.x + 16;
    block->sprites[1]->y = enemy->pos.y - 16;
    block->sprites[2]->x = enemy->pos.x - 16;
    block->sprites[2]->y = enemy->pos.y + 16;
    block->sprites[3]->x = enemy->pos.x + 16;
    block->sprites[3]->y = enemy->pos.y + 16;
    for (i = 0; i < CRACK_BLOCK_PIECES; i++)
        block->sprites[i]->hidden = hidden;
}

// 0x08059CF8
void Sub_08059CF8(struct Enemy *enemy, struct CrackBlock *block, u32 move)
{
    block->move = move;
    block->moveStep = 0;
    block->moveDone = FALSE;
}

// 0x08059D04
void Sub_08059D04(struct Enemy *enemy, struct CrackBlock *block)
{
    struct MapOffset offset;
    s32 x;

    if (block->moveDone != TRUE && block->move != 0)
    {
        offset = gUnk_0830F24C[block->move][block->moveStep];

        if (offset.x == CRACK_BLOCK_MOVE_END)
        {
            block->moveDone = TRUE;
            return;
        }
        switch (block->direction)
        {
        case 2:
            x = offset.x;
            offset.x = -x;
            break;
        case 1:
            x = offset.x;
            offset.x = offset.y;
            offset.y = x;
            break;
        case 0:
            x = offset.x;
            offset.x = offset.y;
            offset.y = -x;
            break;
        case 3:
            break;
        default:
            block->moveDone = TRUE;
            return;
        }
        block->moveStep++;
        enemy->pos.x = enemy->spawnPos.x + offset.x;
        enemy->pos.y = enemy->spawnPos.y + offset.y;
    }
}

// 0x08059D90
// Shakes with the drill
void Sub_08059D90(struct Enemy *enemy, struct CrackBlock *block)
{
    s32 distance;

    if (block->move == 1 && block->moveDone == TRUE)
    {
        distance = Player_GetDrillGear(enemy->gs);
        distance++;
        if (block->shakeSide)
            distance = -distance;
        if (block->direction == 0 || block->direction == 1)
            enemy->pos.x += distance;
        else
            enemy->pos.y += distance;
        block->shakeSide ^= 1;
        if (block->shakeCount % 8 == 0)
            Sub_08029E54(0x41);
        block->shakeCount++;
    }
}

// ---------------------------------------------------------------- Switch blocks

// 0x08059DF8
void Sub_08059DF8(struct GameState *gs)
{
    gUnk_0203601C = NULL;
    if (Sub_0801642C(gs) == TRUE)
        Sub_08059E28(gs);
    gUnk_02036020 = 1;
}

// 0x08059E28
void Sub_08059E28(struct GameState *gs)
{
    struct SwitchBlocks *blocks = AllocZeroed(sizeof(struct SwitchBlocks));

    blocks->gs = gs;
    blocks->solidBlock = SWITCH_BLOCK_B;
    blocks->tiles[0] = gUnk_0830F25C[0][0];
    blocks->tiles[1] = gUnk_0830F25C[0][1];
    blocks->tiles[2] = gUnk_0830F25C[7][0];
    blocks->tiles[3] = gUnk_0830F25C[7][1];
    gUnk_0203601C = Task_Create((TaskFunc)Sub_08059E84, blocks, 0x2002);
    Sub_0807CC74(0, Sub_08059EC4, blocks);
}

// 0x08059E84
void Sub_08059E84(struct Task *task, struct SwitchBlocks *blocks)
{
    if (GameState_AreTasksStopped(blocks->gs) == TRUE)
        Sub_0805A0F0(task);
    else if (Sub_0800B234(blocks->gs, 4) != TRUE)
        gUnk_0830F66C[blocks->state](blocks);
}

// 0x08059EC4
void Sub_08059EC4(u32 unused, struct SwitchBlocks *blocks)
{
    Sub_0805A078(blocks);
}

// 0x08059ED0
bool32 Sub_08059ED0(struct SwitchBlocks *blocks)
{
    blocks->changing = FALSE;
    blocks->blocked = FALSE;
    blocks->state = 1;
    return FALSE;
}

// 0x08059EE8
bool32 Sub_08059EE8(struct SwitchBlocks *blocks)
{
    struct MapRect rect;
    struct MapRect found;
    u32 next;
    u32 current;

    Sub_0802F8E4(blocks->gs, &rect);
    if (blocks->solidBlock == SWITCH_BLOCK_A)
    {
        next = SWITCH_BLOCK_B;
        current = SWITCH_BLOCK_A;
    }
    else
    {
        next = SWITCH_BLOCK_A;
        current = SWITCH_BLOCK_B;
    }
    if (Sub_0800D8EC(blocks->gs, current, &rect, &found) != TRUE && ++blocks->timer > 45)
    {
        blocks->timer = 0;
        blocks->solidBlock = next;
        blocks->frame = 0;
        blocks->delay = 2;
        blocks->changing = TRUE;
        blocks->state = 2;
    }
    return FALSE;
}

// 0x08059F44
bool32 Sub_08059F44(struct SwitchBlocks *blocks)
{
    struct MapRect rect;
    struct MapRect found;
    u32 block;
    u16 tile;
    u8 frameA, frameB;
    u8 *destA, *destB;

    if (blocks->delay <= 1)
    {
        blocks->delay++;
        return FALSE;
    }
    if (blocks->frame == 6)
    {
        block = blocks->solidBlock == SWITCH_BLOCK_A ? SWITCH_BLOCK_B : SWITCH_BLOCK_A;
        Sub_0802F8E4(blocks->gs, &rect);
        if (Sub_0800D8EC(blocks->gs, block, &rect, &found) == TRUE)
        {
            blocks->blocked = TRUE;
            blocks->frame -= 2;
        }
        else
        {
            blocks->changing = FALSE;
            blocks->state = 0;
        }
    }
    blocks->delay = 0;
    tile = Sub_08015ED0(blocks->gs);
    if (blocks->solidBlock == SWITCH_BLOCK_A)
    {
        frameA = gUnk_0830F65C[blocks->frame];
        frameB = gUnk_0830F664[blocks->frame];
    }
    else
    {
        frameA = gUnk_0830F664[blocks->frame];
        frameB = gUnk_0830F65C[blocks->frame];
    }
    destA = (u8 *)(VRAM + (tile + 0x100) * 32);
    destB = (u8 *)(VRAM + (tile + 0x102) * 32);
    blocks->tiles[0] = gUnk_0830F25C[frameA][0];
    blocks->tiles[1] = gUnk_0830F25C[frameA][1];
    Dma_RequestCopy(blocks->tiles[0], destA, 0x40, 1);
    Dma_RequestCopy(blocks->tiles[1], destA + 0x400, 0x40, 1);
    blocks->tiles[2] = gUnk_0830F25C[frameB + 4][0];
    blocks->tiles[3] = gUnk_0830F25C[frameB + 4][1];
    Dma_RequestCopy(blocks->tiles[2], destB, 0x40, 1);
    Dma_RequestCopy(blocks->tiles[3], destB + 0x400, 0x40, 1);
    if (blocks->state != 0)
        blocks->frame++;
    return FALSE;
}
