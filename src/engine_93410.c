#include "engine_93410.h"

extern void Sub_0800E278(struct GameState *gs, struct MapOffset *out);
extern void Sub_0800FCCC(struct GameState *gs);
extern void Sub_0800FCE4(struct GameState *gs, struct MapRect *out);
extern void Sub_0800FDC0(struct GameState *gs, const struct MapRect *rect);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_080118BC(struct GameState *gs, u32 hide);
extern void Sub_08011B94(struct GameState *gs, u32 song);
extern bool32 Sub_08012884(u32 paletteId);
extern s32 Sub_08015D54(struct MapLayer *layer, u32 position);
extern u16 Sub_08015EDC(struct MapLayer *layer, s16 x, s16 y);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern u8 Sub_08019B88(void);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern bool32 Sub_0802F478(struct GameState *gs);
extern void Sub_0802FBC8(struct GameState *gs, struct EnemyVec *out);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern s32 Sub_08030104(struct GameState *gs);
extern s32 Sub_080304C8(struct GameState *gs);
extern bool32 Sub_08048450(struct GameState *gs, s32 amount, const struct MapRect *rect, s32 arg3);
extern void Sub_08073160(struct GameState *gs, s32 sides);
extern void Sub_0807318C(struct GameState *gs);
extern void Sub_08073284(struct GameState *gs);
extern s32 Sub_0807628C(struct GameState *gs);
extern void Sub_0807EB1C(struct SpriteObj *sprite, const struct SpriteAnimState *state, const struct AnimOffsetCmd *anim, s32 mode);

extern s16 gUnk_03005704;

extern const struct MapOffset gUnk_083CA770[];
extern const SoftBlockStateFunc gUnk_083CA780[];
extern const struct AnimOffsetCmd gUnk_083CA7AC[];
extern const struct EntitySpriteTemplate gUnk_083CA7BC;
extern const struct EntityTemplate gUnk_083CA7C8;
extern const struct AnimCmd *const gUnk_083CA8C4[];
extern const u8 gUnk_083CA8D0[];
extern const struct AnimCmd gUnk_083CA8E4[];
extern const struct SpriteTemplate gUnk_083CA900;
extern const s16 gUnk_083CA904[64][3];
extern const u8 gUnk_083CAA84[];
extern const u8 gUnk_083CCA84[];
extern const u8 gUnk_083CDA84[];
extern const HazardBgStateFunc gUnk_083CDD44[];

// 0x08093410
void Sub_08093410(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct SoftBlockWork *work = ENEMY_WORK(enemy, SoftBlockWork);

    enemy->spawnPos.x += 8;
    enemy->spawnPos.y += 8;
    enemy->pos = enemy->spawnPos;
    Sub_08093768(enemy, work);
    Sub_080937CC(enemy, work);
    work->paletteHolder = Sub_0809399C(enemy);
    work->anim = 3;
}

// 0x0809344C
void Sub_0809344C(struct Enemy *enemy)
{
    struct SoftBlockWork *work = ENEMY_WORK(enemy, SoftBlockWork);

    Sub_0809385C(enemy, work);
    Sub_08093A04(enemy, work);
}

// 0x08093468
u32 Sub_08093468(struct Enemy *enemy, struct DrillHit *hit)
{
    struct SoftBlockWork *work = ENEMY_WORK(enemy, SoftBlockWork);

    if (!Sub_0809392C(enemy, work) && Sub_08030104(enemy->gs) != -1)
        Sub_08093930(enemy, work);
    return 0;
}

// 0x08093498
u32 Sub_08093498(struct Enemy *enemy, struct DrillHit *hit)
{
    struct SoftBlockWork *work = ENEMY_WORK(enemy, SoftBlockWork);

    if (!Sub_0809392C(enemy, work))
    {
        Sub_08093940(enemy, work);
        Sub_0802FF64(enemy->gs, 29);
    }
    return 0;
}

// 0x080934C4
void Sub_080934C4(struct Enemy *enemy)
{
    struct SoftBlockWork *work = ENEMY_WORK(enemy, SoftBlockWork);

    if (work->hasSprite == 1)
    {
        SpriteAnim_SaveState(work->sprite, &work->animState);
        Sub_08093A04(enemy, work);
    }
}

// 0x080934EC
void Sub_080934EC(struct Enemy *enemy)
{
    struct SoftBlockWork *work = ENEMY_WORK(enemy, SoftBlockWork);

    if (work->hasSprite == 1)
    {
        Sub_080939C8(enemy, work);
        SpriteAnim_RestoreState(work->sprite, &work->animState);
        if (work->curAnim != NULL)
            SpriteAnim_ApplyFrame(work->sprite, work->curAnim);
        Sub_0801AEF0(enemy, work->sprite);
    }
}

// 0x08093528
void Sub_08093528(struct Enemy *enemy)
{
    struct SoftBlockWork *work = ENEMY_WORK(enemy, SoftBlockWork);

    while (gUnk_083CA780[work->state](enemy, work) == TRUE)
        ;
}

// 0x08093550
bool32 Sub_08093550(struct Enemy *enemy, struct SoftBlockWork *work)
{
    Sub_08093768(enemy, work);
    return FALSE;
}

// 0x0809355C
bool32 Sub_0809355C(struct Enemy *enemy, struct SoftBlockWork *work)
{
    Sub_080938D8(enemy, work);
    Sub_08093950(enemy, work);
    Sub_08011B94(enemy->gs, 0x77);
    work->anim = 0;
    work->shaking = 1;
    work->state = 2;
    return TRUE;
}

// 0x0809358C
bool32 Sub_0809358C(struct Enemy *enemy, struct SoftBlockWork *work)
{
    Sub_08093768(enemy, work);
    Sub_08093A1C(enemy, work);
    if (work->sprite->anim.event == ANIM_EVENT_END)
    {
        Sub_080938FC(enemy, work);
        Sub_08093960(enemy, work);
        work->shaking = 0;
        work->state = 0;
    }
    return FALSE;
}

// 0x080935C4
bool32 Sub_080935C4(struct Enemy *enemy, struct SoftBlockWork *work)
{
    s32 r;
    s32 count;
    s32 dx;
    s32 step;
    struct MapOffset pos;

    Sub_080938A8(enemy, work);
    Sub_080937BC(enemy);
    Sub_08093950(enemy, work);
    work->respawnTimer = 0;
    work->anim = 1;
    work->shaking = 0;
    work->state = 4;
    r = Random();
    count = (r & 3) + 2;
    dx = 0;
    step = 2;
    do
    {
        pos = enemy->pos;
        pos.x += dx;
        dx += step;
        dx = -dx;
        step = -step;
        if (!(r & 2))
            pos.y += (r & 7);
        else
            pos.y -= (r & 7);
        r >>= 4;
        Sub_0807E46C(&gUnk_083CA7C8, pos.x, pos.y, r & 3, 0);
    } while (--count != 0);
    Sub_08011B94(enemy->gs, 0x17);
    return TRUE;
}

// 0x08093680
bool32 Sub_08093680(struct Enemy *enemy, struct SoftBlockWork *work)
{
    Sub_08093768(enemy, work);
    Sub_08093A1C(enemy, work);
    if (work->sprite->anim.event == ANIM_EVENT_END)
    {
        Sub_08093960(enemy, work);
        work->anim = 3;
        work->state = 5;
    }
    return FALSE;
}

// 0x080936B4
bool32 Sub_080936B4(struct Enemy *enemy, struct SoftBlockWork *work)
{
    struct MapRect playerRect;

    Sub_08093768(enemy, work);
    if (work->respawnTimer <= 29)
    {
        work->respawnTimer++;
        if (work->respawnTimer <= 29)
            return FALSE;
    }
    Sub_0802F8E4(enemy->gs, &playerRect);
    if (Sub_08012D78(&enemy->body, &playerRect))
        return FALSE;
    work->state = 6;
    return TRUE;
}

// 0x080936F8
bool32 Sub_080936F8(struct Enemy *enemy, struct SoftBlockWork *work)
{
    Sub_080937B0(enemy);
    Sub_08093950(enemy, work);
    work->broken = 1;
    work->anim = 2;
    work->state = 7;
    return TRUE;
}

// 0x08093720
bool32 Sub_08093720(struct Enemy *enemy, struct SoftBlockWork *work)
{
    Sub_08093768(enemy, work);
    Sub_08093A1C(enemy, work);
    if (work->sprite->anim.event == ANIM_EVENT_END)
        work->state = 8;
    return FALSE;
}

// 0x08093748
bool32 Sub_08093748(struct Enemy *enemy, struct SoftBlockWork *work)
{
    Sub_0809385C(enemy, work);
    Sub_08093960(enemy, work);
    work->broken = 0;
    work->state = 0;
    return TRUE;
}

// 0x08093768
void Sub_08093768(struct Enemy *enemy, struct SoftBlockWork *work)
{
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 16, 17);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 12, 12);
    work->prevPlayerPos = work->playerPos;
    Sub_080117BC(enemy->gs, &work->playerPos);
}

// 0x080937B0
void Sub_080937B0(struct Enemy *enemy)
{
    enemy->flags |= 0xF;
}

// 0x080937BC
void Sub_080937BC(struct Enemy *enemy)
{
    enemy->flags &= 0xFFF0;
}

// 0x080937CC
void Sub_080937CC(struct Enemy *enemy, struct SoftBlockWork *work)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        u16 pos;

        work->tilePos[i] = gUnk_083CA770[i];
        work->tilePos[i].x += enemy->pos.x;
        work->tilePos[i].y += enemy->pos.y;
        pos = Sub_08015EDC((struct MapLayer *)enemy->gs->mapSize, work->tilePos[i].x, work->tilePos[i].y);
        work->linkedBlocks[i] = Sub_08015D54(((struct MapLayer *)enemy->gs->mapSize)->linked, pos);
        work->baseBlockIds[i] = MapBlock_GetId(pos);
    }
}

// 0x0809385C
void Sub_0809385C(struct Enemy *enemy, struct SoftBlockWork *work)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        Sub_0800FA88(enemy->gs, &work->tilePos[i], work->baseBlockIds[i]);
        Sub_0800F9D4(enemy->gs, &work->tilePos[i], work->linkedBlocks[i], 1);
    }
}

// 0x080938A8
void Sub_080938A8(struct Enemy *enemy, struct SoftBlockWork *work)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        Sub_0800FA88(enemy->gs, &work->tilePos[i], 0);
        Sub_0800F9D4(enemy->gs, &work->tilePos[i], 0, 1);
    }
}

// 0x080938D8
void Sub_080938D8(struct Enemy *enemy, struct SoftBlockWork *work)
{
    s32 i;

    for (i = 0; i < 4; i++)
        Sub_0800F9D4(enemy->gs, &work->tilePos[i], 0, 1);
}

// 0x080938FC
void Sub_080938FC(struct Enemy *enemy, struct SoftBlockWork *work)
{
    s32 i;

    for (i = 0; i < 4; i++)
        Sub_0800F9D4(enemy->gs, &work->tilePos[i], work->linkedBlocks[i], 1);
}

// 0x0809392C
u32 Sub_0809392C(struct Enemy *enemy, struct SoftBlockWork *work)
{
    return work->broken;
}

// 0x08093930
void Sub_08093930(struct Enemy *enemy, struct SoftBlockWork *work)
{
    if (work->shaking == 0)
        work->state = 1;
}

// 0x08093940
void Sub_08093940(struct Enemy *enemy, struct SoftBlockWork *work)
{
    work->shaking = 0;
    work->broken = 1;
    work->state = 3;
}

// 0x08093950
void Sub_08093950(struct Enemy *enemy, struct SoftBlockWork *work)
{
    work->hasSprite = 1;
    Sub_080939C8(enemy, work);
}

// 0x08093960
void Sub_08093960(struct Enemy *enemy, struct SoftBlockWork *work)
{
    work->hasSprite = 0;
    Sub_08093A04(enemy, work);
}

// 0x08093970
void Sub_08093970(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    Sub_08093998(ENEMY_WORK(enemy, SoftBlockWork));
}

// 0x0809397C
void Sub_0809397C(struct Enemy *enemy)
{
    Sub_08012884(0x33);
}

// 0x08093988
void Sub_08093988(struct Enemy *enemy)
{
    Sub_08012884(0x33);
}

// 0x08093994
void Sub_08093994(struct Enemy *enemy)
{
}

// 0x08093998
void Sub_08093998(struct SoftBlockWork *work)
{
}

// 0x0809399C
struct Enemy *Sub_0809399C(struct Enemy *enemy)
{
    s32 pos = 0;
    struct Enemy *found = Sub_0801BC0C(&pos, 0xB3);

    if (found == NULL)
        found = Sub_0801B2C4(enemy, 0xB3, 0, 0, 0);
    return found;
}

// 0x080939C8
void Sub_080939C8(struct Enemy *enemy, struct SoftBlockWork *work)
{
    if (work->sprite == NULL)
    {
        work->sprite = Sub_0801AF20(enemy, 2);
        work->sprite->oam.bits.paletteNum = Sub_08012810(0x33);
    }
    SpriteAnim_Start(work->sprite, 0, 0);
}

// 0x08093A04
void Sub_08093A04(struct Enemy *enemy, struct SoftBlockWork *work)
{
    if (work->sprite != NULL)
    {
        Sub_0801B064(work->sprite);
        work->sprite = NULL;
    }
}

// 0x08093A1C
void Sub_08093A1C(struct Enemy *enemy, struct SoftBlockWork *work)
{
    work->sprite->hidden = FALSE;
    Sub_0801AEF0(enemy, work->sprite);
    if (work->anim == 3)
    {
        work->prevAnim = work->anim;
        work->sprite->hidden = TRUE;
        work->curAnim = NULL;
    }
    else
    {
        if (work->anim != work->prevAnim)
        {
            work->prevAnim = work->anim;
            SpriteAnim_Start(work->sprite, 0, 0);
        }
        work->curAnim = gUnk_083CA8C4[work->prevAnim];
        SpriteAnim_Update(work->sprite, work->curAnim);
    }
}

// 0x08093A6C
bool32 Sub_08093A6C(struct Entity *entity, struct BlockBubbleData *data)
{
    struct BlockBubbleData *base = data;

    data->sprite = Sub_0807E8E4(&gUnk_083CA7BC, entity->x, entity->y, 127);
    if (data->sprite == NULL)
        return FALSE;
    SpriteAnim_Start(data->sprite, 0, 0);
    SpriteAnimOffset_ApplyFrame(data->sprite, gUnk_083CA7AC, OFFSET_MODE_FLIP_XY);
    data->angleSpeed = 2;
    if (entity->paletteNum & 1)
        data->angleSpeed = -2;
    base->velY = (-(s32)(entity->paletteNum + 2)) << 16;
    base->baseX.part.pixel = entity->x;
    base->baseY.part.pixel = entity->y;
    return TRUE;
}

// 0x08093AD8
void Sub_08093AD8(struct Entity *entity, struct BlockBubbleData *data)
{
    Sub_0807E98C(data->sprite);
}

// 0x08093AE4
void Sub_08093AE4(struct Entity *entity, struct BlockBubbleData *data)
{
    SpriteAnim_SaveState(data->sprite, &data->animState);
    Sub_0807E98C(data->sprite);
}

// 0x08093AFC
void Sub_08093AFC(struct Entity *entity, struct BlockBubbleData *data)
{
    data->sprite = Sub_0807E8E4(&gUnk_083CA7BC, entity->x, entity->y, 127);
    if (data->sprite == NULL)
    {
        Sub_0807E5AC(entity);
    }
    else
    {
        Sub_0807EB1C(data->sprite, &data->animState, gUnk_083CA7AC, OFFSET_MODE_RAW);
        Sub_0807EADC(entity, data->sprite);
    }
}

// 0x08093B40
void Sub_08093B40(struct Entity *entity, struct BlockBubbleData *data)
{
    s32 x;
    s32 y;

    data->offX.part.pixel = Sin(data->angle, 8);
    data->offY.fixed += data->velY;
    x = data->baseX.fixed + data->offX.fixed;
    y = data->baseY.fixed + data->offY.fixed;
    data->angle = (data->angle + data->angleSpeed) & 0xFF;
    entity->x = x >> 16;
    entity->y = y >> 16;
    Sub_0807EADC(entity, data->sprite);
    SpriteAnimOffset_Update(data->sprite, gUnk_083CA7AC, OFFSET_MODE_FLIP_XY);
    if (data->sprite->hidden)
        Sub_0807E4B4(entity);
}

