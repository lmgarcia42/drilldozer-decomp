#include "engine_4cedc.h"

#define OBJ_TILES_FIRST    412
#define OBJ_TILES_COUNT    612

// Explosion kinds without a fixed place in VRAM
#define TILES_ALLOCATED    0xFFFF

// Returned by Sprite_AllocTiles when VRAM is full
#define ALLOC_FAILED       0x400

#define ENEMY_TYPE_SPARKS  278

#define CREATE_ANIM_SPRITE(tpl, x, y, priority) ((struct SpriteObj *)Sprite_CreateWithAnim(tpl, x, y, priority))

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern struct Entity *Sub_0807E46C(const struct EntityTemplate *tpl, s32 x, s32 y, u32 param, u32 arg); // Create
extern void Sub_0807E4B4(struct Entity *entity);                                    // Destroy
extern void *Sub_0807E634(struct Entity *entity);                                   // Get data
extern struct Entity *Sub_0807E694(EntityFunc update);                              // Find by update function

// ------------------------------------------------------------- Explosions

// 0x0804CEDC
struct Entity *Sub_0804CEDC(struct GameState *gs, const struct MapOffset *pos, s32 kind, s32 delay)
{
    return Sub_0807E46C(&gUnk_082EE988, pos->x, pos->y, EXPLOSION_PARAM(kind, delay), 0);
}

// 0x0804CF08
void Sub_0804CF08(struct Entity *entity, s32 oamPriority)
{
    struct Explosion *explosion = Sub_0807E634(entity);

    explosion->sprite->oam.bits.priority = oamPriority;
    explosion->oamPriority = oamPriority;
}

// 0x0804CF30
// Are all explosions over?
bool32 Sub_0804CF30(void)
{
    if (!Sub_0807E694((EntityFunc)Sub_0804CF84))
        return TRUE;
    return FALSE;
}

// 0x0804CF4C
bool32 Sub_0804CF4C(struct Entity *entity, struct Explosion *explosion)
{
    s32 param = entity->paletteNum;

    explosion->delay = param & 0xFF;
    explosion->kind = param >> 8;
    explosion->oamPriority = 1;
    if (!Sub_0804D020(entity, explosion, TRUE))
        return FALSE;
    Sub_0804D130(entity, explosion);
    return TRUE;
}

// 0x0804CF84
void Sub_0804CF84(struct Entity *entity, struct Explosion *explosion)
{
    if (explosion->delay > 0)
    {
        explosion->delay--;
    }
    else
    {
        Sub_0804D130(entity, explosion);
        Sub_0804D194(entity, explosion, FALSE);
        if (explosion->sprite->anim.event == ANIM_EVENT_END)
            Sub_0807E4B4(entity);
    }
}

// 0x0804CFC0
void Sub_0804CFC0(struct Entity *entity, struct Explosion *explosion)
{
    SpriteAnim_SaveState(explosion->sprite, &explosion->savedAnim);
    Sub_0804D114(entity, explosion);
}

// 0x0804CFDC
void Sub_0804CFDC(struct Entity *entity, void *data)
{
    struct Explosion *explosion = data;

    Sub_0804D020(entity, explosion, FALSE);
    SpriteAnim_RestoreState(explosion->sprite, &explosion->savedAnim);
    if (explosion->delay <= 0)
        Sub_0804D194(entity, explosion, TRUE);
    Sub_0804D130(entity, explosion);
}

// 0x0804D014
void Sub_0804D014(struct Entity *entity, struct Explosion *explosion)
{
    Sub_0804D114(entity, explosion);
}

// 0x0804D020
bool32 Sub_0804D020(struct Entity *entity, struct Explosion *explosion, s32 start)
{
    struct SpriteTemplate tpl = {2, 1, 3};

    if (gUnk_082EE980[explosion->kind] == TILES_ALLOCATED)
    {
        explosion->sprite = CREATE_ANIM_SPRITE(&tpl, entity->x, entity->y, 50);
        if (!explosion->sprite)
            return FALSE;
        if (Sprite_AllocTiles((struct Sprite *)explosion->sprite, gUnk_082EE8B0, 16, OBJ_TILES_FIRST, OBJ_TILES_COUNT) == ALLOC_FAILED)
        {
            CLEAR_SPRITE(explosion->sprite);
            return FALSE;
        }
        SpriteAnim_Start(explosion->sprite, 0, 0);
    }
    else
    {
        explosion->sprite = CREATE_ANIM_SPRITE(&gUnk_082EE970[explosion->kind], entity->x, entity->y, 50);
        if (!explosion->sprite)
            return FALSE;
        SET_TILE(explosion->sprite, gUnk_082EE980[explosion->kind]);
    }

    if (start == TRUE)
    {
        SpriteAnim_Start(explosion->sprite, 0, 0);
        Sub_0804D194(entity, explosion, FALSE);
    }
    explosion->sprite->priority = 50;
    explosion->sprite->hidden = TRUE;
    explosion->sprite->oam.bits.priority = explosion->oamPriority;
    explosion->sprite->useCamera = TRUE;
    return TRUE;
}

// 0x0804D114
void Sub_0804D114(struct Entity *entity, struct Explosion *explosion)
{
    if (explosion->kind == 0)
        Sprite_Destroy(explosion->sprite);
    else
        CLEAR_SPRITE(explosion->sprite);
}

// 0x0804D130
// Shows the explosion while it is on screen.
void Sub_0804D130(struct Entity *entity, struct Explosion *explosion)
{
    struct MapRect rect;

    Sub_08012B84(&rect, entity->x - 16, entity->y - 16, entity->x + 16, entity->y + 16);
    if (Sub_0800DE38((struct GameState *)entity->unk24, &rect) == TRUE)
    {
        explosion->sprite->hidden = FALSE;
        if (explosion->delay > 0)
            explosion->sprite->hidden = TRUE;
    }
    else
    {
        explosion->sprite->hidden = TRUE;
    }
}

// 0x0804D194
void Sub_0804D194(struct Entity *entity, struct Explosion *explosion, s32 applyOnly)
{
    if (!applyOnly)
        SpriteAnim_Update(explosion->sprite, gUnk_082EE960[explosion->kind]);
    else
        SpriteAnim_ApplyFrame(explosion->sprite, gUnk_082EE960[explosion->kind]);
}

// 0x0804D1C8
// Eight pairs of sparks, every second one a little later.
void Sub_0804D1C8(struct GameState *gs, const struct MapOffset *pos)
{
    s32 i;

    for (i = 0; i < 8; i += 2)
        Sub_0801B358(&gUnk_08233428, gs, ENEMY_TYPE_SPARKS, (u16)i, pos->x, pos->y, 0);
    for (i = 1; i < 8; i += 2)
        Sub_0801B358(&gUnk_08233428, gs, ENEMY_TYPE_SPARKS, (u16)(i | (4 << 8)), pos->x, pos->y, 0);
}

// ----------------------------------------------------------------- Sparks

// 0x0804D238
void Sub_0804D238(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct SparkPair *sparks = ENEMY_WORK(enemy, SparkPair);
    s32 i;

    ENEMY_TIMER(enemy) = spawn->param >> 8;
    Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
    enemy->drillRect = enemy->hitRect = enemy->body;
    for (i = 0; i < SPARK_COUNT; i++)
    {
        sparks->sprites[i] = Sub_0804D418(enemy);
        sparks->sprites[i]->hidden = TRUE;
    }
    sparks->angle = (u8)spawn->param << 12;
    Sub_0804D3A8(enemy, sparks);
}

// 0x0804D2A4
void Sub_0804D2A4(struct Enemy *enemy)
{
    struct SparkPair *sparks = ENEMY_WORK(enemy, SparkPair);
    s32 i;

    if (ENEMY_TIMER(enemy) != 0)
    {
        ENEMY_TIMER(enemy)--;
        return;
    }
    if (sparks->sprites[0]->anim.event == ANIM_EVENT_END)
    {
        Sub_0801B1C4(enemy);
        return;
    }

    sparks->radius += 0x380;
    Sub_0804D3A8(enemy, sparks);
    for (i = 0; i < SPARK_COUNT; i++)
    {
        sparks->sprites[i]->hidden = FALSE;
        SpriteAnim_Update(sparks->sprites[i], gUnk_082EE9B0);
    }
}

// 0x0804D300
void Sub_0804D300(struct Enemy *enemy)
{
    struct SparkPair *sparks = ENEMY_WORK(enemy, SparkPair);
    s32 i;

    for (i = 0; i < SPARK_COUNT; i++)
        CLEAR_SPRITE(sparks->sprites[i]);
}

// 0x0804D31C
void Sub_0804D31C(struct Enemy *enemy)
{
    struct SparkPair *sparks = ENEMY_WORK(enemy, SparkPair);
    s32 i;

    for (i = 0; i < SPARK_COUNT; i++)
    {
        Sub_0801BF48(&sparks->savedAnims[i], sparks->sprites[i]);
        CLEAR_SPRITE(sparks->sprites[i]);
    }
}

// 0x0804D344
void Sub_0804D344(struct Enemy *enemy)
{
    struct SparkPair *sparks = ENEMY_WORK(enemy, SparkPair);
    s32 i;

    for (i = 0; i < SPARK_COUNT; i++)
    {
        sparks->sprites[i] = Sub_0804D418(enemy);
        Sub_0801BF58(&sparks->savedAnims[i], sparks->sprites[i]);
        SpriteAnim_ApplyFrame(sparks->sprites[i], gUnk_082EE9B0);
        Sub_0804D3A8(enemy, sparks);
        if (ENEMY_TIMER(enemy) != 0)
            sparks->sprites[i]->hidden = TRUE;
    }
}

// 0x0804D3A8
void Sub_0804D3A8(struct Enemy *enemy, struct SparkPair *sparks)
{
    s32 i;

    for (i = 0; i < SPARK_COUNT; i++)
    {
        s16 x = Sin((sparks->angle >> 8) + i * 128, sparks->radius >> 8);
        s16 y = Cos((sparks->angle >> 8) + i * 128, sparks->radius >> 8);

        sparks->sprites[i]->x = x + enemy->spawnPos.x;
        sparks->sprites[i]->y = y + enemy->spawnPos.y;
    }
}

// 0x0804D418
struct SpriteObj *Sub_0804D418(struct Enemy *enemy)
{
    struct SpriteObj *sprite = Sprite_CreateRetry(&gUnk_082EE9D0, enemy->pos.x, enemy->pos.y, 50);

    sprite->useCamera = TRUE;
    SET_TILE(sprite, 237);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}
