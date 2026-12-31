#include "engine_b2254.h"

// ---------------------------------------------------------------- Plug

// 0x080B2254
void Sub_080B2254(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Plug *plug = ENEMY_WORK(enemy, Plug);

    plug->kind = spawn->param;
    plug->group = spawn->param >> 8;
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    ENEMY_SYNC_RECTS(enemy);
    if (GameFlag_Get(enemy->gs, PLUG_FLAG) == TRUE)
    {
        Sub_0801B1C4(enemy);
    }
    else
    {
        plug->sprite = Sub_0801AF20(enemy, 2);
        SpriteAnim_Update(plug->sprite, gUnk_0841F6C0[plug->kind]);
        Sub_0801AEF0(enemy, plug->sprite);
    }
}

// 0x080B22C0
void Sub_080B22C0(struct Enemy *enemy)
{
    struct Plug *plug = ENEMY_WORK(enemy, Plug);
    s32 iter = 0;
    struct Enemy *other;
    u32 i;
    s32 offset;

    enemy->prevPos = enemy->pos;
    switch (ENEMY_PHASE(enemy))
    {
    case PLUG_DRILLED:
        while ((other = Sub_0801BC0C(&iter, PLUG_VICTIM_TYPE)) != NULL)
        {
            if (other->param >> 8 == enemy->param >> 8)
                Sub_0801BBB0(other, TRUE, PLUG_VICTIM_DAMAGE, -1);
        }
        Sub_08029E54(0x31);
        // fallthrough
    case PLUG_BROKEN:
        for (i = 0, offset = 0; i < PLUG_CHUNK_COUNT; offset += PLUG_CHUNK_SPACING, i++)
        {
            if (Sub_0807E46C(&gUnk_0841F730, enemy->body.left + offset, enemy->pos.y, i, 0) == NULL)
                break;
            if (Sub_0807E46C(&gUnk_0841F758, enemy->body.left + offset, enemy->pos.y, i, 0) == NULL)
                break;
        }
        Sub_0801B1C4(enemy);
        break;
    case PLUG_IDLE:
    default:
        Sub_0801AEF0(enemy, plug->sprite);
        break;
    }
}

// 0x080B2384
void Sub_080B2384(struct Enemy *enemy)
{
    if (ENEMY_WORK(enemy, Plug)->sprite != NULL)
    {
        Sub_080561A4(enemy);
        Sub_0801B064(ENEMY_WORK(enemy, Plug)->sprite);
    }
}

// 0x080B23A0
void Sub_080B23A0(struct Enemy *enemy)
{
    Sub_080B2384(enemy);
}

// 0x080B23AC
void Sub_080B23AC(struct Enemy *enemy)
{
    struct Plug *plug = ENEMY_WORK(enemy, Plug);

    plug->sprite = Sub_0801AF20(enemy, 2);
    SpriteAnim_Update(plug->sprite, gUnk_0841F6C0[plug->kind]);
    Sub_0801AEF0(enemy, plug->sprite);
}

// 0x080B23DC
u32 Sub_080B23DC(struct Enemy *enemy, const struct DrillHit *hit)
{
    u32 result = Sub_0801B4B4(enemy, hit, ENEMY_HIT_ALL & ~ENEMY_HIT_EFFECTS);

    if (result == 2)
    {
        ENEMY_PHASE(enemy) = PLUG_DRILLED;
        GameFlag_Set(enemy->gs, PLUG_FLAG);
    }
    return result;
}

// 0x080B2408
u32 Sub_080B2408(struct Enemy *enemy)
{
    u32 result = Sub_0801B61C(enemy, ENEMY_HIT_ALL & ~ENEMY_HIT_SHOW_GAUGE);

    if (result == 2)
        ENEMY_PHASE(enemy) = PLUG_BROKEN;
    return result;
}

// 0x080B242C
bool32 Sub_080B242C(struct Enemy *enemy)
{

    if (Sub_08056294(enemy, &enemy->body))
        return TRUE;
    else
        return FALSE;
}

// ---------------------------------------------------------------- Chunk

// 0x080B2444
bool32 Sub_080B2444(struct Entity *entity, void *data)
{
    struct PlugChunk *chunk = data;
    s32 random;

    chunk->kind = entity->paletteNum;
    if (!Sub_080B257C(entity, chunk))
        return FALSE;
    chunk->x = entity->x << 8;
    chunk->y = entity->y << 8;
    chunk->speedX = gUnk_0841F6E8[chunk->kind].speedX;
    chunk->speedY = gUnk_0841F6E8[chunk->kind].speedY;
    random = Mod(Random(), 0x200);
    if (random > 0x100)
        random -= 0x200;
    chunk->speedX += random;
    chunk->speedY += Mod(Random(), 0x200);
    return TRUE;
}

// 0x080B24CC
void Sub_080B24CC(struct Entity *entity, struct PlugChunk *chunk)
{
    chunk->x += chunk->speedX;
    chunk->y += chunk->speedY;
    chunk->sprite->x = chunk->x >> 8;
    chunk->sprite->y = chunk->y >> 8;
    SpriteAnim_Update(chunk->sprite, gUnk_0841F6C8);
    Sub_08048B48(ENTITY_GS(entity), chunk->sprite, 16, 16);
    if (chunk->sprite->hidden == TRUE)
        Sub_0807E4B4(entity);
}

// 0x080B251C
void Sub_080B251C(struct Entity *entity, struct PlugChunk *chunk)
{
    SpriteAnim_SaveState(chunk->sprite, &chunk->anim);
    Sub_080B25EC(entity, chunk);
}

// 0x080B2538
void Sub_080B2538(struct Entity *entity, struct PlugChunk *chunk)
{
    Sub_080B257C(entity, chunk);
    SpriteAnim_RestoreState(chunk->sprite, &chunk->anim);
    SpriteAnim_ApplyFrame(chunk->sprite, gUnk_0841F6C8);
}

// 0x080B255C
void Sub_080B255C(struct Entity *entity, struct PlugChunk *chunk)
{
    Sub_080496DC(gUnk_0841F680);
    Sub_080B25EC(entity, chunk);
}

// 0x080B257C
struct SpriteObj *Sub_080B257C(struct Entity *entity, struct PlugChunk *chunk)
{
    struct SpriteTemplate template = {0, 1, 3};
    struct SpriteObj *sprite;
    s32 tile;

    sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&template, entity->x, entity->y, CHUNK_SPRITE_PRIORITY);
    if (sprite == NULL)
        return NULL;
    tile = Sub_08049700(gUnk_083263B4, CHUNK_TILES_SIZE);
    sprite->useCamera = TRUE;
    SET_TILE(sprite, tile + gUnk_0841F6E8[chunk->kind].frame * 4);
    SpriteAnim_Start(sprite, 0, 0);
    chunk->sprite = sprite;
    return sprite;
}

// 0x080B25EC
void Sub_080B25EC(struct Entity *entity, struct PlugChunk *chunk)
{
    CLEAR_SPRITE(chunk->sprite);
}

// ---------------------------------------------------------------- Spark

// 0x080B25F8
bool32 Sub_080B25F8(struct Entity *entity, void *data)
{
    struct PlugChunk *spark = data;
    s32 offset;

    if (!Sub_080B2764(entity, spark))
        return FALSE;
    offset = Mod(Random(), 24);
    if (offset >= 12)
        offset -= 24;
    spark->x = entity->x << 8;
    spark->y = (entity->y + offset) << 8;
    spark->speedX = Mod(Random(), 0x40);
    spark->speedY = Mod(Random(), 0x40);
    if (spark->speedX & 1)
        spark->speedX = -spark->speedX;
    if (spark->speedY & 1)
        spark->speedY = -spark->speedY;
    spark->blink = Random() & 1;
    spark->sprite->hidden = spark->blink;
    return TRUE;
}

// 0x080B2684
void Sub_080B2684(struct Entity *entity, struct PlugChunk *spark)
{
    spark->x += spark->speedX;
    spark->y += spark->speedY;
    spark->sprite->x = spark->x >> 8;
    spark->sprite->y = spark->y >> 8;
    SpriteAnim_Update(spark->sprite, gUnk_0841F6DC);
    if (++spark->timer > SPARK_LIFETIME)
    {
        Sub_0807E4B4(entity);
    }
    else
    {
        Sub_08048B48(ENTITY_GS(entity), spark->sprite, 16, 16);
        spark->blink ^= 1;
        if (!spark->sprite->hidden)
            spark->sprite->hidden = spark->blink;
    }
}

// 0x080B26F4
void Sub_080B26F4(struct Entity *entity, struct PlugChunk *spark)
{
    SpriteAnim_SaveState(spark->sprite, &spark->anim);
    spark->savedHidden = spark->sprite->hidden;
    Sub_080B27C0(entity, spark);
}

// 0x080B2718
void Sub_080B2718(struct Entity *entity, struct PlugChunk *spark)
{
    Sub_080B2764(entity, spark);
    SpriteAnim_RestoreState(spark->sprite, &spark->anim);
    SpriteAnim_ApplyFrame(spark->sprite, gUnk_0841F6DC);
    spark->sprite->hidden = spark->savedHidden;
}

// 0x080B2744
void Sub_080B2744(struct Entity *entity, struct PlugChunk *spark)
{
    Sub_080496DC(gUnk_0841F680);
    Sub_080B27C0(entity, spark);
}

// 0x080B2764
struct SpriteObj *Sub_080B2764(struct Entity *entity, struct PlugChunk *spark)
{
    struct SpriteTemplate template = {0, 1, 4};
    struct SpriteObj *sprite;
    s32 tile;

    sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&template, entity->x, entity->y, CHUNK_SPRITE_PRIORITY);
    if (sprite == NULL)
        return NULL;
    tile = Sub_08049700(gUnk_0841F680, SPARK_TILES_SIZE);
    sprite->useCamera = TRUE;
    SET_TILE(sprite, tile);
    SpriteAnim_Start(sprite, 0, 0);
    spark->sprite = sprite;
    return sprite;
}

// 0x080B27C0
void Sub_080B27C0(struct Entity *entity, struct PlugChunk *spark)
{
    CLEAR_SPRITE(spark->sprite);
}
