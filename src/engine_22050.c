#include "engine_22050.h"

#define CPU_SET_32BIT (1 << 26)

#define CREATE_SPRITE(tpl, x, y, priority) ((struct SpriteObj *)Sprite_CreateWithAnim(tpl, x, y, priority))
#define SET_TILE(sprite, tile) Sprite_SetTileNum((struct Sprite *)(sprite), tile)
#define CLEAR_SPRITE(sprite) Sprite_Clear((struct Sprite *)(sprite))

#define OBJ_TILE_ADDR(tile) ((void *)(Sprite_GetTileBase() + (tile) * 32))

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
void CpuSet(const void *src, void *dst, u32 control);
s32 Mod(s32 num, s32 denom);
void RumbleMgr_StartPattern(u16 flagMask, u16 duration);
bool32 Sub_080167F4(struct GameState *gs, s16 x, s16 y);
void Sub_0800DDB4(struct GameState *gs, s16 x, s16 y, s16 *outX, s16 *outY);        // World to screen
void Sub_0800E014(struct GameState *gs, struct MapRect *out);
u8 Sub_0800E14C(struct GameState *gs, s32 *x);
void Sub_0800E17C(s16 x, s16 y);
void Sub_08006BF4(struct SpriteObj *sprite, u32 affineMode);
void Sub_0800B254(struct GameState *gs, u16 mask);                                  // Set lock flags
void Sub_0800B260(struct GameState *gs, u16 mask);                                  // Clear lock flags
void Sub_0800F7AC(struct MapOffset *out, s16 x, s16 y);
s32 Sub_0800F870(struct GameState *gs, s16 x, s16 y);                               // Block at a pixel
void Sub_0800F950(struct GameState *gs, u16 tile);
void Sub_0800F96C(struct GameState *gs, struct MapRect *out);
void Sub_0800F9A8(struct GameState *gs, const struct MapOffset *pos, struct MapOffset *out);
void Sub_0800FCC0(struct GameState *gs);
void Sub_0800FCCC(struct GameState *gs);
void Sub_0800FCD8(struct GameState *gs, struct MapRect *out);
void Sub_0800FCE4(struct GameState *gs, struct MapRect *out);
void Sub_0800FCF0(struct GameState *gs, struct MapRect *out);
void Sub_0800FCFC(struct GameState *gs, struct MapRect *out);
void Sub_0800FD08(struct GameState *gs, const struct MapRect *rect);
void Sub_0800FD20(struct GameState *gs, const struct MapRect *rect);
void Sub_0800FDC0(struct GameState *gs, const struct MapRect *rect);
bool32 Sub_0800FDE4(struct GameState *gs);
bool32 Sub_0800FDFC(struct GameState *gs, struct MapRect *out);
void Sub_0800FE28(struct GameState *gs, const struct MapRect *rect);
void Sub_0800FE34(struct GameState *gs);
void Sub_0801174C(struct GameState *gs, s16 *outX, s16 *outY);                      // Player position
u8 Sub_080118A8(struct GameState *gs);
void Sub_08011A20(struct GameState *gs, u32 cameraMode);
u32 Sub_08011A50(struct GameState *gs, u32 flags);
u32 Sub_08011ED4(u32 index, u32 flag);
void Sub_08011F10(u8 index);
u8 Sub_080121D0(u16 roomId, u16 type, const void *arg, u32 filter);
u32 Sub_08012310(struct GameState *gs, u32 type, s32 *pos, u32 value, u32 part);
u32 Sub_0801239C(struct GameState *gs, u32 type, s32 *pos);
u32 Sub_08012510(struct GameState *gs, u32 type, u32 *pos, const struct MapRect *rect);
void Sub_08012710(struct GameState *gs, u8 index, struct EnemySpawn *out);
u32 Sub_080129BC(struct GameState *gs, u32 index);
void Sub_08012B84(struct MapRect *rect, s16 left, s16 top, s16 right, s16 bottom);
void Sub_08012BAC(struct MapOffset *point, s16 x, s16 y);
void Sub_08012C08(struct MapRect *out, const struct MapOffset *center, s16 width, s16 height);
bool32 Sub_08012D40(const struct MapRect *rect, const struct MapOffset *point);
bool32 Sub_08012D78(const struct MapRect *a, const struct MapRect *b);
void Sub_0801AEF0(struct Enemy *enemy, struct SpriteObj *sprite);
struct SpriteObj *Sub_0801AF20(struct Enemy *enemy, u8 shapeSize);                  // Create an enemy sprite
void Sub_0801B064(struct SpriteObj *sprite);                                        // Destroy an enemy sprite
void Sub_0801B0B4(u8 index);
void Sub_0801B1C4(struct Enemy *enemy);                                             // Remove the enemy
bool32 Sub_0801B2F4(struct Enemy *enemy);
u32 Sub_0801B5E0(struct Enemy *enemy);
void Sub_0801BF48(struct SpriteAnimState *state, struct SpriteObj *sprite);
void Sub_0801BF58(struct SpriteAnimState *state, struct SpriteObj *sprite);
void Sub_0801BF68(struct SpriteAffineState *state, u32 matrixNum);
void Sub_0801BF7C(struct SpriteAffineState *state, u32 matrixNum);
u32 Sub_0801C084(struct Enemy *enemy, s32 index);
void Sub_0801CE04(struct Enemy *enemy);
void Sub_0801CE10(struct Enemy *enemy);
void Sub_08020E54(s32 arg);
void Sub_08029E54(s32 songId);                                                      // Play sound
void Sub_0802A0B0(s32 songId);                                                      // Stop sound
s32 Sub_0802BBF8(struct GameState *gs);
struct PlatformRider *Sub_080305C0(struct GameState *gs);
u32 Sub_08048684(void);                                                             // Alloc 16 OBJ tiles
struct Enemy *Sub_080560D8(struct PlatformRider *rider);
bool32 Sub_08056110(struct PlatformRider *rider, struct Enemy *enemy);
void Sub_08056134(struct PlatformRider *rider, struct MapRect *rect, struct MapOffset *pos, struct MapOffset *prevPos);
void Sub_08056150(struct PlatformRider *rider, struct Enemy *enemy, u32 kind, const struct MapRect *body);
void Sub_080762F8(struct GameState *gs, s32 arg);
void Sub_080763D4(struct GameState *gs, s16 x, s16 y, s32 arg);
u8 Sub_08095C64(struct GameState *gs, s16 x, s16 y);                                // Path direction at a pixel
s32 Sub_08095D34(u32 dir);

// ---------------------------------------------------------------- Item-get effects

void Sub_08022050(struct ItemScene *scene)
{
    struct SceneShake *shake = AllocZeroed(sizeof(*shake));

    shake->scene = scene;
    shake->offset = 3;
    Task_Create((TaskFunc)Sub_08022078, shake, 0x200);
}

void Sub_08022078(struct Task *task, struct SceneShake *shake)
{
    shake->scene->spriteA->y += shake->offset;
    shake->scene->spriteB->y += shake->offset;
    (*(struct SpriteObj **)((u8 *)shake->scene->gs->player + 0x2B4))->y += shake->offset;
    shake->offset *= -1;
    if (shake->scene->burstDone)
    {
        Free(shake);
        Task_Destroy(task);
    }
}

void Sub_080220D8(struct ItemScene *scene)
{
    struct SceneBurst *burst = AllocZeroed(sizeof(*burst));

    burst->tileNum = Sub_080065D0(900, 123, 112);
    burst->scene = scene;
    Dma_RequestCopy(gUnk_08235F04, OBJ_TILE_ADDR(burst->tileNum), 0xE00, 0);
    Task_Create((TaskFunc)Sub_08022128, burst, 0x200);
}

void Sub_08022128(struct Task *task, struct SceneBurst *burst)
{
    s16 x, y;
    struct MapOffset pos;
    struct SpriteObj *sprite;
    struct SceneExplosion *explosion;

    if (burst->timer == 0)
    {
        x = Random() % 48u;
        y = Random() % 48u;
        if (x > 23)
            x = 24 - x;
        if (y > 23)
            y = 24 - y;
        Sub_0801174C(burst->scene->gs, &pos.x, &pos.y);
        Sprite_AddCamera(&pos.x, &pos.y);
        x += pos.x;
        y += pos.y;
        sprite = CREATE_SPRITE(&gUnk_0823ECC4, x, y, 20);
        if (x < -32 || y < -32 || x > 272 || y > 192)
            sprite->hidden = TRUE;
        SET_TILE(sprite, burst->tileNum);
        SpriteAnim_Start(sprite, 0, 0);
        explosion = Alloc(sizeof(*explosion));
        explosion->sprite = sprite;
        explosion->burst = burst;
        Task_Create((TaskFunc)Sub_080222B4, explosion, 0x120);
        Sub_08029E54(290);
        RumbleMgr_StartPattern(4, 5);
        Sub_08022734(burst->scene, pos.x, pos.y, 0);
        Sub_08022734(burst->scene, pos.x, pos.y, 0);
        burst->timer = 5;
        if (++burst->spawned == 8)
        {
            Task_SetFunc(task, (TaskFunc)Sub_08022284);
            return;
        }
    }
    burst->timer--;
}

void Sub_08022284(struct Task *task, struct SceneBurst *burst)
{
    if (burst->spawned == burst->finished)
    {
        burst->scene->burstDone = TRUE;
        Sub_080066B8(burst->tileNum, 112);
        Free(burst);
        Task_Destroy(task);
    }
}

void Sub_080222B4(struct Task *task, struct SceneExplosion *explosion)
{
    struct SpriteObj *sprite = explosion->sprite;

    SpriteAnim_Update(sprite, gUnk_0823ED10);
    if (sprite->anim.event == ANIM_EVENT_END)
    {
        explosion->burst->finished++;
        CLEAR_SPRITE(sprite);
        Free(explosion);
        Task_Destroy(task);
    }
}

void Sub_080222F0(struct ItemScene *scene)
{
    struct MapOffset pos;
    struct MapOffset screen;
    struct SpriteTemplate tpl = {2, 0, 1};
    struct SceneFlyAway *fly = AllocZeroed(sizeof(*fly));

    fly->scene = scene;
    Sub_0801174C(scene->gs, &pos.x, &pos.y);
    Sub_0800DDB4(scene->gs, pos.x, pos.y, &screen.x, &screen.y);
    fly->sprite = Sprite_CreateWithTiles(&tpl, screen.x, screen.y, 0, gUnk_0823ECCC);
    SpriteAnim_Update(fly->sprite, gUnk_0823ECEC);
    if (screen.y > 192)
        fly->sprite->hidden = TRUE;
    if (!Sub_08011A50(scene->gs, 1))
    {
        Sub_08029E54(238);
    }
    else
    {
        fly->sprite->hidden = TRUE;
        Sub_08029E54(222);
    }
    Sub_08020E54(0);
    Task_Create((TaskFunc)Sub_080223A4, fly, 0x100);
}

void Sub_080223A4(struct Task *task, struct SceneFlyAway *arg)
{
    struct SceneFlyAway *fly = arg;

    if (fly->sprite->y <= 191)
        fly->sprite->hidden = FALSE;
    if (fly->sprite->y < -64)
    {
        Sprite_Destroy(fly->sprite);
        Free(fly);
        Task_Destroy(task);
    }
    else
    {
        fly->sprite->y -= 12;
        SpriteAnim_Update(fly->sprite, gUnk_0823ECEC);
    }
}

void Sub_080223F8(struct ItemScene *scene)
{
    s32 i;
    struct SceneLetter *letter;
    struct SceneLetters *group = AllocZeroed(sizeof(*group));

    group->scene = scene;
    group->tileNum = Sub_080065D0(0, 0x3FF, 32);
    Dma_RequestCopy(gUnk_0823E384, OBJ_TILE_ADDR(group->tileNum), 0x400, 0);
    for (i = 0; i < SCENE_LETTER_COUNT; i++)
    {
        letter = AllocZeroed(sizeof(*letter));
        letter->group = group;
        letter->index = i;
        letter->delay = i * 2;
        letter->targetX = i * 16 + 56;
        if (i > 3)
            letter->targetX += 16;
        letter->sprite = CREATE_SPRITE(&gUnk_0823ECC8, 248, 64, i + 30);
        SET_TILE(letter->sprite, i * 4 + group->tileNum);
        SpriteAnim_Start(letter->sprite, 0, 0);
        Task_Create((TaskFunc)Sub_080224B0, letter, 0x130);
    }
    Sub_080762F8(scene->gs, 0x171);
}

void Sub_080224B0(struct Task *task, struct SceneLetter *letter)
{
    switch (letter->state)
    {
    case 0:
        if (letter->delay == 0)
        {
            letter->state++;
            Sub_08029E54(292);
        }
        else
        {
            letter->delay--;
        }
        break;
    case 1:
        letter->sprite->x -= 16;
        if (letter->sprite->x <= 56)
        {
            letter->sprite->x = 56;
            letter->group->arrived++;
            letter->state++;
        }
        break;
    case 2:
        if (letter->group->arrived == SCENE_LETTER_COUNT)
        {
            letter->delay = 3;
            letter->state++;
        }
        break;
    case 3:
        if (letter->delay == 0)
            letter->state++;
        else
            letter->delay--;
        break;
    case 4:
        letter->sprite->x += 6;
        if (letter->sprite->x >= letter->targetX)
        {
            letter->sprite->x = letter->targetX;
            letter->group->finished++;
            letter->state++;
        }
        break;
    case 5:
        if (letter->group->finished == SCENE_LETTER_COUNT)
        {
            letter->state++;
            if (letter->index == 0)
                letter->group->scene->lettersDone = TRUE;
        }
        break;
    case 6:
        if (letter->group->scene->ending)
        {
            if (letter->index == 0)
            {
                Sub_080066B8(letter->group->tileNum, 32);
                Free(letter->group);
            }
            CLEAR_SPRITE(letter->sprite);
            Free(letter);
            Task_Destroy(task);
        }
        break;
    }
}

const u8 *Sub_080225B8(void)
{
    return gUnk_0823E384;
}

const u8 *Sub_080225C0(void)
{
    return gUnk_0823EA04;
}

void Sub_080225C8(struct GameState *gs)
{
    s32 i;
    u32 tile;
    s32 x;
    s16 y;
    struct SpriteTemplate tpl = {8, 0, 6};
    struct MoneyDisplay *display = AllocZeroed(sizeof(*display));

    display->gs = gs;
    x = 184;
    y = 148;
    for (i = 0; i < MONEY_DIGIT_COUNT; i++)
        display->digits[i] = Sprite_CreateWithTiles(&tpl, x + i * 9, y, 0, gUnk_0823ED30);
    tpl.shapeSize = 1;
    tpl.paletteNum = 3;
    tile = Sub_08048684();
    Dma_RequestCopy(gUnk_0824C240, (void *)(0x06010000 + tile * 32), 0x200, 1);
    display->icon = Sprite_CreateWithTileNum(&tpl, x - 16, y, 0, 0, tile);
    Task_Create(Sub_08022730, display, 0x200);
    Sub_0802268C(gs);
}

void Sub_0802268C(struct GameState *gs)
{
    s32 i;
    s32 money;
    s32 digit;
    struct MoneyDisplay *display = Task_GetArg(Task_FindByFunc(Sub_08022730));
    s32 divisor = 10000;

    money = Sub_0802BBF8(display->gs);
    for (i = 0; i < MONEY_DIGIT_COUNT; i++)
    {
        digit = money / divisor;
        SpriteAnim_ApplyFrame(display->digits[i], gUnk_0823ED80[digit]);
        money %= divisor;
        divisor /= 10;
    }
}

void Sub_080226F0(struct GameState *gs)
{
    s32 i;
    struct MoneyDisplay *display;
    struct Task *task = Task_FindByFunc(Sub_08022730);

    if (task != NULL)
    {
        display = Task_GetArg(task);
        for (i = 0; i < MONEY_DIGIT_COUNT; i++)
            Sprite_Destroy(display->digits[i]);
        Sprite_Destroy(display->icon);
        Free(display);
        Task_Destroy(task);
    }
}

void Sub_08022730(struct Task *task, void *arg)
{
}

bool32 Sub_08022734(struct ItemScene *scene, s32 x, s32 y, s32 kind)
{
    s32 tile;
    struct SpriteObj *sprite;
    struct SceneDebris *debris;
    struct SpriteTemplate tpl = {1, 0, 3};

    switch (kind)
    {
    case 0:
    default:
        tile = Mod(Random(), 3) * 4 + 313;
        break;
    case 1:
        tile = 325;
        tpl.paletteNum = 2;
        break;
    case 2:
        tile = 329;
        tpl.paletteNum = 2;
        break;
    case 3:
        tile = 333;
        tpl.paletteNum = 2;
        break;
    }
    sprite = Sprite_CreateWithTileNum(&tpl, x, y, 50, 0, tile);
    if (sprite == NULL)
        return FALSE;
    debris = AllocZeroed(sizeof(*debris));
    if (debris == NULL)
    {
        CLEAR_SPRITE(sprite);
        return FALSE;
    }
    debris->scene = scene;
    debris->sprite = sprite;
    debris->x.part.pixel = x;
    debris->y.part.pixel = y;
    debris->speedX = (Mod(Random(), 0x600) + 0x80) << 8;
    debris->speedY = -((Mod(Random(), 0x700) + 0x200) << 8);
    if (Random() & 1)
        debris->speedX = -debris->speedX;
    if (debris->sprite->y > 200)
        debris->sprite->hidden = TRUE;
    Task_Create((TaskFunc)Sub_08022854, debris, 0x5806);
    return TRUE;
}

void Sub_08022854(struct Task *task, struct SceneDebris *debris)
{
    if (debris->scene->ending == TRUE)
    {
        CLEAR_SPRITE(debris->sprite);
        Free(debris);
        Task_Destroy(task);
        return;
    }
    debris->x.fixed += debris->speedX;
    debris->y.fixed += debris->speedY;
    debris->speedY += 0x8000;
    debris->sprite->x = debris->x.part.pixel;
    debris->sprite->y = debris->y.part.pixel;
    if (debris->sprite->x < -16 || debris->sprite->x > 256 || debris->sprite->y > 176)
    {
        CLEAR_SPRITE(debris->sprite);
        Free(debris);
        Task_Destroy(task);
        return;
    }
    SpriteAnim_Update(debris->sprite, gUnk_0823EDD0);
}

// ---------------------------------------------------------------- Item capsules

void Sub_080228CC(struct Enemy *enemy)
{
    bool32 shineDone;
    struct CapsuleWork *work = ENEMY_WORK(enemy, CapsuleWork);

    enemy->prevPos = enemy->pos;
    switch (work->state)
    {
    case 0:
        if ((u8)Sub_0800F870(enemy->gs, enemy->spawnPos.x, enemy->spawnPos.y) == 0)
        {
            if (work->covered)
                work->state++;
            else
                work->state = 3;
        }
        else
        {
            work->covered = TRUE;
        }
        break;
    case 1:
        work->shine = Sub_08022D48(enemy);
        SpriteAnim_Update(work->shine, gUnk_0824052C);
        work->state++;
    case 2:
        SpriteAnim_Update(work->shine, gUnk_0824052C);
        SpriteAffine_Update(work->shine->oam.bits.matrixNum, gUnk_082404F4);
        if (++enemy->unk73 > 20)
        {
            enemy->unk73 = 0;
            work->state++;
        }
        break;
    case 3:
        work->sprite = Sub_0801AF20(enemy, 1);
        work->sprite->priority = 126;
        Sub_0801CE04(enemy);
        SpriteAnim_Start(work->sprite, 0, 0);
        SpriteAnim_Update(work->sprite, work->anim);
        if (!work->covered)
        {
            work->state = 5;
            break;
        }
        Sub_08006BF4(work->sprite, 3);
        Sub_08029E54(321);
        work->state++;
    case 4:
        SpriteAffine_Update(work->sprite->oam.bits.matrixNum, gUnk_082404DC);
        shineDone = FALSE;
        if (work->covered)
        {
            SpriteAnim_Update(work->shine, gUnk_0824052C);
            SpriteAffine_Update(work->shine->oam.bits.matrixNum, gUnk_082404F4);
            if (SpriteAffine_IsEnded(work->shine->oam.bits.matrixNum))
            {
                work->shine->hidden = TRUE;
                shineDone = TRUE;
            }
        }
        else
        {
            shineDone = TRUE;
        }
        if (SpriteAffine_IsEnded(work->sprite->oam.bits.matrixNum) && shineDone == TRUE)
        {
            Sprite_DisableAffine(work->sprite);
            if (work->shine != NULL)
            {
                Sprite_DisableAffine(work->shine);
                Sub_0801B064(work->shine);
                work->shine = NULL;
            }
            work->state++;
        }
        break;
    case 5:
        work->collectable = TRUE;
        Sub_0801CE10(enemy);
        SpriteAnim_Update(work->sprite, work->anim);
        break;
    case 6:
        if (work->item->collect != NULL)
            work->item->collect(enemy);
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
        return;
    }
    if (work->sprite != NULL)
        Sub_0801AEF0(enemy, work->sprite);
    if (work->shine != NULL)
        Sub_0801AEF0(enemy, work->shine);
}

bool32 Sub_08022AC4(struct Enemy *enemy)
{
    return FALSE;
}

s32 Sub_08022AC8(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct CapsuleWork *work = ENEMY_WORK(enemy, CapsuleWork);

    if (work->collectable && work->collected == 0)
    {
        work->collected++;
        work->sprite->hidden = TRUE;
        work->state = 6;
        hit->damage = Sub_0801C084(enemy, 0);
        return (s8)work->item->result;
    }
    return 0;
}

void Sub_08022B0C(struct Enemy *enemy)
{
    struct CapsuleWork *work = ENEMY_WORK(enemy, CapsuleWork);

    if (work->sprite != NULL)
    {
        if (work->sprite->oam.bits.affineMode & 1)
            SpriteMatrix_Free(work->sprite->oam.bits.matrixNum);
        Sub_0801B064(work->sprite);
    }
    if (work->shine != NULL)
    {
        if (work->shine->oam.bits.affineMode & 1)
            SpriteMatrix_Free(work->shine->oam.bits.matrixNum);
        Sub_0801B064(work->shine);
    }
}

void Sub_08022B74(struct Enemy *enemy)
{
    struct CapsuleWork *work = ENEMY_WORK(enemy, CapsuleWork);

    if (work->sprite != NULL)
    {
        Sub_0801BF48(&work->savedAnim, work->sprite);
        if (work->sprite->oam.bits.affineMode & 1)
        {
            work->wasAffine = TRUE;
            Sub_0801BF68(&work->savedAffine, work->sprite->oam.bits.matrixNum);
            SpriteMatrix_Free(work->sprite->oam.bits.matrixNum);
        }
        else
        {
            work->wasAffine = FALSE;
        }
        Sub_0801B064(work->sprite);
    }
    if (work->shine != NULL)
    {
        Sub_0801BF48(&work->savedShineAnim, work->shine);
        if (work->shine->oam.bits.affineMode & 1)
        {
            Sub_0801BF68(&work->savedShineAffine, work->shine->oam.bits.matrixNum);
            SpriteMatrix_Free(work->shine->oam.bits.matrixNum);
        }
        Sub_0801B064(work->shine);
    }
}

void Sub_08022C24(struct Enemy *enemy)
{
    struct CapsuleWork *work = ENEMY_WORK(enemy, CapsuleWork);

    if (work->sprite != NULL)
    {
        work->sprite = Sub_0801AF20(enemy, 1);
        work->sprite->priority = 126;
        Sub_0801BF58(&work->savedAnim, work->sprite);
        SpriteAnim_ApplyFrame(work->sprite, work->anim);
        if (work->wasAffine)
        {
            Sub_08006BF4(work->sprite, 3);
            Sub_0801BF7C(&work->savedAffine, work->sprite->oam.bits.matrixNum);
            SpriteAffine_RestoreAndApplyInverse(work->sprite->oam.bits.matrixNum, &work->savedAffine);
        }
        Sub_0801AEF0(enemy, work->sprite);
    }
    if (work->shine != NULL)
    {
        work->shine = Sub_08022D48(enemy);
        Sub_0801BF58(&work->savedShineAnim, work->shine);
        SpriteAnim_ApplyFrame(work->shine, gUnk_0824052C);
        Sub_0801BF7C(&work->savedShineAffine, work->shine->oam.bits.matrixNum);
        SpriteAffine_RestoreAndApplyInverse(work->shine->oam.bits.matrixNum, &work->savedShineAffine);
        Sub_0801AEF0(enemy, work->shine);
    }
}

const struct CapsuleItem *Sub_08022CE8(s32 typeId)
{
    u32 i;

    for (i = 0; i < ARRAY_COUNT(gCapsuleItems); i++)
    {
        if (gCapsuleItems[i].typeId == typeId)
            return &gCapsuleItems[i];
    }
    return &gCapsuleItems[9];
}

void Sub_08022D14(struct Enemy *enemy)
{
    struct CapsuleWork *work = ENEMY_WORK(enemy, CapsuleWork);

    if (work->flag != 0)
        GameFlag_Set(enemy->gs, work->flag);
}

void Sub_08022D30(struct Enemy *enemy)
{
    if (enemy->param != 0)
        Sub_0800B6CC(enemy->gs, enemy->param, 0);
}

struct SpriteObj *Sub_08022D48(struct Enemy *enemy)
{
    struct SpriteObj *sprite = Sub_0801AF20(enemy, 2);

    sprite->priority = 127;
    sprite->oam.bits.paletteNum = 4;
    sprite->tiles = gUnk_082406A0;
    SpriteAnim_Start(sprite, 0, 0);
    Sub_08006BF4(sprite, 1);
    return sprite;
}

void Sub_08022D88(struct Enemy *enemy)
{
    struct CapsuleWork *work;

    if (Sub_0801B2F4(enemy) == TRUE)
        return;
    work = ENEMY_WORK(enemy, CapsuleWork);
    work->anim = gUnk_0824058C[4];
    Sub_08012C08(&enemy->body, &enemy->pos, 7, 5);
    ENEMY_SYNC_RECTS(enemy);
    work->item = Sub_08022CE8(enemy->typeId);
    work->flag = Sub_080129BC(enemy->gs, enemy->index);
    if (GameState_GetUnk11(enemy->gs) == 2)
        enemy->flags ^= 0x10;
    if (work->flag != 0 && GameFlag_Get(enemy->gs, work->flag))
    {
        Sub_080167F4(enemy->gs, enemy->spawnPos.x, enemy->spawnPos.y);
        work->state = 6;
    }
    else
    {
        work->state = 0;
    }
}

void Sub_08022E14(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct CapsuleWork *work = ENEMY_WORK(enemy, CapsuleWork);

    work->anim = gUnk_0824058C[1];
    work->item = Sub_08022CE8(enemy->typeId);
    Sub_08012C08(&enemy->body, &enemy->pos, 7, 7);
    ENEMY_SYNC_RECTS(enemy);
    if (spawn->param != 0 && Sub_0800B6CC(enemy->gs, spawn->param, 2))
    {
        Sub_080167F4(enemy->gs, enemy->spawnPos.x, enemy->spawnPos.y);
        work->state = 6;
    }
    else
    {
        work->state = 0;
    }
}

void Sub_08022E80(struct Enemy *enemy)
{
    struct CapsuleWork *work = ENEMY_WORK(enemy, CapsuleWork);

    work->anim = gUnk_08240654[0];
    work->item = Sub_08022CE8(enemy->typeId);
    Sub_08012C08(&enemy->body, &enemy->pos, 7, 7);
    ENEMY_SYNC_RECTS(enemy);
    if (enemy->gs->unkEF == 0)
    {
        work->state = 0;
    }
    else
    {
        Sub_080167F4(enemy->gs, enemy->spawnPos.x, enemy->spawnPos.y);
        work->state = 6;
    }
}

void Sub_08022EE0(struct Enemy *enemy)
{
    struct CapsuleWork *work = ENEMY_WORK(enemy, CapsuleWork);

    work->anim = gUnk_08240654[0];
    work->item = Sub_08022CE8(enemy->typeId);
    Sub_08012C08(&enemy->body, &enemy->pos, 7, 7);
    ENEMY_SYNC_RECTS(enemy);
    if (enemy->gs->unkF0 != 0)
    {
        Sub_080167F4(enemy->gs, enemy->spawnPos.x, enemy->spawnPos.y);
        work->state = 6;
    }
    else
    {
        work->state = 0;
    }
}

void Sub_08022F3C(struct Enemy *enemy)
{
    struct CapsuleWork *work = ENEMY_WORK(enemy, CapsuleWork);

    work->anim = gUnk_08240654[0];
    work->item = Sub_08022CE8(enemy->typeId);
    Sub_08012C08(&enemy->body, &enemy->pos, 7, 5);
    ENEMY_SYNC_RECTS(enemy);
    work->state = 0;
}

// ---------------------------------------------------------------- Dissolving block

void Sub_08022F7C(struct Enemy *enemy)
{
    enemy->phase = 0;
    if (Sub_0800F870(enemy->gs, enemy->spawnPos.x, enemy->spawnPos.y) == 0)
    {
        Sub_0800F950(enemy->gs, enemy->param);
        ENEMY_WORK(enemy, DissolveWork)->done = TRUE;
        enemy->phase = 2;
    }
}

void Sub_08022FB0(struct Enemy *enemy)
{
    enemy->prevPos = enemy->pos;
    switch (enemy->phase)
    {
    case 0:
        if ((u8)Sub_0800F870(enemy->gs, enemy->spawnPos.x, enemy->spawnPos.y) == 0)
            enemy->phase++;
        break;
    case 1:
        Task_Create((TaskFunc)Sub_08023018, enemy, 0x1801);
        enemy->phase++;
        break;
    case 2:
        break;
    }
}

void Sub_08023000(struct Enemy *enemy)
{
    if (ENEMY_WORK(enemy, DissolveWork)->done == TRUE)
        Sub_0800F950(enemy->gs, enemy->param);
}

#define BG_TILE_ADDR(tile) ((void *)(0x06000000 + (tile) * 32))

void Sub_08023018(struct Task *task, struct Enemy *enemy)
{
    u8 buffer[32];
    s32 i, j, n;
    u32 tile;
    struct DissolveWork *work = ENEMY_WORK(enemy, DissolveWork);

    if (GameState_AreTasksStopped(enemy->gs) == TRUE)
    {
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(enemy->gs, 32) == TRUE)
        return;
    switch (work->state)
    {
    case 0:
        if (++work->timer == 0)
            break;
        Sub_0800B254(enemy->gs, 75);
        CpuSet(BG_TILE_ADDR(enemy->param), buffer, 16);
        n = 0;
        for (i = 0; i < 8; i++)
        {
            for (j = 0; j < 4; j++)
            {
                work->pixels[n++] = buffer[i * 4 + j] & 0xF;
                work->pixels[n++] = buffer[i * 4 + j] >> 4;
            }
        }
        work->timer = 0;
        work->state++;
        break;
    case 1:
        if (++work->timer > 25)
        {
            work->pattern = Random() % 4;
            Sub_08029E54(211);
            work->timer = 0;
            work->state++;
        }
        break;
    case 2:
        if (++work->timer == 0)
            break;
        for (i = gDissolvePatterns[work->pattern][work->step].top; i < gDissolvePatterns[work->pattern][work->step].bottom; i++)
        {
            for (j = gDissolvePatterns[work->pattern][work->step].left; j < gDissolvePatterns[work->pattern][work->step].right; j++)
                work->pixels[i * 8 + j] = 0;
        }
        n = 0;
        tile = enemy->param;
        for (j = 0; j < 64; j += 2)
        {
            buffer[n] = work->pixels[j] | (work->pixels[j + 1] << 4);
            n++;
        }
        CpuSet(buffer, BG_TILE_ADDR(tile), CPU_SET_32BIT | 8);
        work->step++;
        work->timer = 0;
        if (work->step > 7)
            work->state++;
        break;
    default:
        work->done = TRUE;
        Sub_0800F950(enemy->gs, enemy->param);
        Sub_0800B260(enemy->gs, 75);
        Task_Destroy(task);
        break;
    }
}

// ---------------------------------------------------------------- Camera pans

void Sub_08023204(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct MapOffset screen;
    struct CameraPanWork *work = ENEMY_WORK(enemy, CameraPanWork);

    if (spawn->param >> 8 != 0 && GameFlag_Get(enemy->gs, spawn->param >> 8))
    {
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
        return;
    }
    Sub_08012C08(&enemy->body, &enemy->pos, 1, 120);
    ENEMY_SYNC_RECTS(enemy);
    Sub_0800F7AC(&screen, enemy->pos.x, enemy->pos.y);
    work->target.x = screen.x - (u8)spawn->param * 16;
    work->target.y = screen.y;
}

void Sub_08023274(struct Enemy *enemy)
{
    struct MapRect view;
    s32 speed;
    struct CameraPanWork *work = ENEMY_WORK(enemy, CameraPanWork);

    enemy->prevPos = enemy->pos;
    switch (work->state)
    {
    case 0:
        break;
    case 1:
        Sub_0800B254(enemy->gs, 3);
        Sub_08011A20(enemy->gs, 0);
        work->state++;
        break;
    case 2:
        speed = 3;
        Sub_0800E014(enemy->gs, &view);
        if (view.left + speed > work->target.x)
            speed -= view.left + speed - work->target.x;
        if (Sub_0800E14C(enemy->gs, &speed) != 2 && work->target.x > view.left)
            Sub_0800E17C(speed, 0);
        else
            work->state++;
        break;
    case 3:
        Sub_0800B260(enemy->gs, 3);
        Sub_08011A20(enemy->gs, 1);
        work->done = TRUE;
        work->state++;
        break;
    default:
        switch (enemy->step)
        {
        case 0:
            if (Sub_0800FDE4(enemy->gs) == TRUE)
                enemy->step++;
            break;
        case 1:
            if (Sub_0800FDE4(enemy->gs) == FALSE)
                Sub_0801B1C4(enemy);
            break;
        }
        break;
    }
}

u32 Sub_08023354(struct Enemy *enemy)
{
    struct CameraPanWork *work = ENEMY_WORK(enemy, CameraPanWork);

    if (work->state == 0 && Sub_0801B5E0(enemy) == TRUE)
        work->state++;
    return 0;
}

void Sub_0802337C(struct Enemy *enemy)
{
    if (ENEMY_WORK(enemy, CameraPanWork)->done == TRUE && enemy->param >> 8 != 0)
        GameFlag_Set(enemy->gs, enemy->param >> 8);
}

void Sub_0802339C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct MapOffset screen;
    struct CameraPanWork *work = ENEMY_WORK(enemy, CameraPanWork);

    if (spawn->param >> 8 != 0 && GameFlag_Get(enemy->gs, spawn->param >> 8))
    {
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
        return;
    }
    Sub_08012C08(&enemy->body, &enemy->pos, 1, 120);
    ENEMY_SYNC_RECTS(enemy);
    Sub_0800F7AC(&screen, enemy->pos.x, enemy->pos.y);
    work->target.x = (u8)spawn->param * 16 + screen.x;
    work->target.y = screen.y;
}

void Sub_0802340C(struct Enemy *enemy)
{
    struct MapRect view;
    s32 speed;
    struct CameraPanWork *work = ENEMY_WORK(enemy, CameraPanWork);

    enemy->prevPos = enemy->pos;
    switch (work->state)
    {
    case 0:
        break;
    case 1:
        if (Sub_080118A8(enemy->gs) == 2 || Sub_080118A8(enemy->gs) == 3)
            break;
        Sub_0800B254(enemy->gs, 3);
        Sub_08011A20(enemy->gs, 0);
        work->state++;
        break;
    case 2:
        speed = -3;
        Sub_0800E014(enemy->gs, &view);
        view.right += 8;
        view.right -= work->target.x - enemy->spawnPos.x;
        if (view.right + speed < work->target.x)
            speed += work->target.x - view.right - speed;
        if (Sub_0800E14C(enemy->gs, &speed) != 2 && work->target.x < view.right)
            Sub_0800E17C(speed, 0);
        else
            work->state++;
        break;
    case 3:
        Sub_0800B260(enemy->gs, 3);
        Sub_08011A20(enemy->gs, 1);
        work->done = TRUE;
        work->state++;
        break;
    default:
        switch (enemy->step)
        {
        case 0:
            if (Sub_0800FDE4(enemy->gs) == TRUE)
                enemy->step++;
            break;
        case 1:
            if (Sub_0800FDE4(enemy->gs) == FALSE)
                Sub_0801B1C4(enemy);
            break;
        }
        break;
    }
}

u32 Sub_08023514(struct Enemy *enemy)
{
    struct CameraPanWork *work = ENEMY_WORK(enemy, CameraPanWork);

    if (work->state == 0 && Sub_0801B5E0(enemy) == TRUE)
        work->state++;
    return 0;
}

void Sub_0802353C(struct Enemy *enemy)
{
    if (ENEMY_WORK(enemy, CameraPanWork)->done == TRUE && enemy->param >> 8 != 0)
        GameFlag_Set(enemy->gs, enemy->param >> 8);
}

// ---------------------------------------------------------------- Camera gates

void Sub_0802355C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct EnemySpawn corner;
    struct ObjectParamMatch match;
    struct MapOffset pos;
    struct MapOffset screen;
    s32 map;
    u8 topLeft, bottomRight;
    struct CameraGateWork *work = ENEMY_WORK(enemy, CameraGateWork);

    if (enemy->typeId == 82 || enemy->typeId == 113)
    {
        work->flag = Sub_080129BC(enemy->gs, enemy->index);
        if (GameFlag_Get(enemy->gs, work->flag) == TRUE)
        {
            Sub_0801B1C4(enemy);
            return;
        }
    }
    Sub_08012C08(&enemy->body, &enemy->pos, 8, 8);
    ENEMY_SYNC_RECTS(enemy);
    map = GameState_GetMap(enemy->gs);
    match.value = (u8)spawn->param;
    match.part = 2;
    topLeft = Sub_080121D0(map, 83, &match, 0);
    bottomRight = Sub_080121D0(map, 84, &match, 0);

    Sub_08012710(enemy->gs, topLeft, &corner);
    Sub_08012BAC(&pos, corner.x, corner.y);
    Sub_0800F9A8(enemy->gs, &pos, &screen);
    work->area.left = screen.x;
    work->area.top = screen.y;
    Sub_08012710(enemy->gs, bottomRight, &corner);
    Sub_08012BAC(&pos, corner.x, corner.y);
    Sub_0800F9A8(enemy->gs, &pos, &screen);
    work->area.right = screen.x + 16;
    work->area.bottom = screen.y + 16;
    Sub_08023844(enemy->gs, &work->area, &work->screen);
    work->condition = spawn->param >> 8;
}

void Sub_08023690(struct Enemy *enemy)
{
    struct MapOffset pos;
    struct MapRect visible;
    struct MapRect view;
    struct MapRect bounds;
    s32 count;
    struct CameraGateWork *work = ENEMY_WORK(enemy, CameraGateWork);

    enemy->prevPos = enemy->pos;
    Sub_0801174C(enemy->gs, &pos.x, &pos.y);
    if (pos.x < work->screen.left || pos.x > work->screen.right)
    {
        Sub_0800FCCC(enemy->gs);
        Sub_0800F96C(enemy->gs, &visible);
        if (!Sub_08012D40(&visible, &enemy->pos))
        {
            Sub_08011F10(enemy->index);
            Sub_0801B1C4(enemy);
        }
        return;
    }
    if (!(pos.x >= work->screen.left && pos.x <= work->screen.right && pos.y >= work->screen.top && pos.y <= work->screen.bottom))
    {
        Sub_0800F96C(enemy->gs, &visible);
        if (!Sub_08012D40(&visible, &enemy->pos))
        {
            Sub_0800FCCC(enemy->gs);
            Sub_08011F10(enemy->index);
            Sub_0801B1C4(enemy);
            return;
        }
    }
    Sub_0800E014(enemy->gs, &view);
    count = 0;
    if (enemy->typeId == 80)
        Sub_0800FCD8(enemy->gs, &bounds);
    else
        Sub_0800FCE4(enemy->gs, &bounds);
    if (view.left >= work->screen.left)
    {
        bounds.left = work->screen.left;
        count++;
    }
    if (view.right <= work->screen.right)
    {
        bounds.right = work->screen.right;
        count++;
    }
    if (count > 1)
    {
        if (view.top >= work->screen.top)
            bounds.top = work->screen.top;
        if (view.bottom <= work->screen.bottom)
            bounds.bottom = work->screen.bottom;
    }
    if (pos.x >= work->screen.left && pos.x <= work->screen.right && pos.y >= work->screen.top && pos.y <= work->screen.bottom)
    {
        if (enemy->typeId == 80)
            Sub_0800FD20(enemy->gs, &bounds);
        else
            Sub_0800FDC0(enemy->gs, &bounds);
    }
    if (gGateConditions[work->condition](enemy, &work->area) == TRUE)
    {
        Sub_0800FCCC(enemy->gs);
        if (work->flag != 0)
            GameFlag_Set(enemy->gs, work->flag);
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
    }
}

void Sub_08023844(struct GameState *gs, const struct MapRect *area, struct MapRect *out)
{
    struct MapRect limits;
    s32 growX, growY;
    s32 side = 0;

    *out = *area;
    growX = area->right - area->left;
    growY = area->bottom - area->top;
    if (growX < 240)
        growX = 240 - growX;
    else
        growX = 0;
    if (growY < 160)
        growY = 160 - growY;
    else
        growY = 0;
    Sub_0800FCE4(gs, &limits);
    while (growX > 0)
    {
        if (side == 0)
        {
            if (out->right + 16 <= limits.right)
                out->right += 16;
            else
                out->left -= 16;
        }
        else
        {
            if (out->left - 16 >= limits.left)
                out->left -= 16;
            else
                out->right += 16;
        }
        side ^= 1;
        growX -= 16;
    }
    while (growY > 0)
    {
        if (side == 0)
        {
            if (out->bottom + 16 <= limits.bottom)
                out->bottom += 16;
            else
                out->top -= 16;
        }
        else
        {
            if (out->top - 16 >= limits.top)
                out->top -= 16;
            else
                out->bottom += 16;
        }
        side ^= 1;
        growY -= 16;
    }
}

bool32 Sub_08023914(struct Enemy *enemy, const struct MapRect *area)
{
    return Sub_08023A9C(enemy, 49, area);
}

bool32 Sub_08023924(struct Enemy *enemy, const struct MapRect *area)
{
    return Sub_08023A9C(enemy, 50, area);
}

bool32 Sub_08023934(struct Enemy *enemy, const struct MapRect *area)
{
    if (Sub_08023A9C(enemy, 49, area) && Sub_08023A9C(enemy, 50, area))
        return TRUE;
    return FALSE;
}

bool32 Sub_08023960(struct Enemy *enemy, const struct MapRect *area)
{
    s32 pos = 0;

    switch (enemy->step)
    {
    case 0:
        if (GameFlag_Get(enemy->gs, 112) == TRUE)
            return TRUE;
        enemy->step++;
        break;
    case 1:
        if (Sub_0801239C(enemy->gs, 88, &pos) != OBJECT_INDEX_NONE)
            enemy->step++;
        break;
    case 2:
        if (++enemy->stepTimer > 60)
            enemy->step++;
        break;
    default:
        return TRUE;
    }
    return FALSE;
}

bool32 Sub_080239C4(struct Enemy *enemy, const struct MapRect *area)
{
    s32 pos = 0;

    if (Sub_0801239C(enemy->gs, 92, &pos) != OBJECT_INDEX_NONE)
        return TRUE;
    return FALSE;
}

bool32 Sub_080239E8(struct Enemy *enemy, const struct MapRect *area)
{
    s32 pos = 0;

    if (Sub_0801239C(enemy->gs, 115, &pos) != OBJECT_INDEX_NONE)
        return TRUE;
    return FALSE;
}

bool32 Sub_08023A0C(struct Enemy *enemy, const struct MapRect *area)
{
    return Sub_08023A9C(enemy, 58, area);
}

bool32 Sub_08023A1C(struct Enemy *enemy, const struct MapRect *area)
{
    return Sub_08023A9C(enemy, 154, area);
}

bool32 Sub_08023A2C(struct Enemy *enemy, const struct MapRect *area)
{
    return Sub_08023A9C(enemy, 142, area);
}

bool32 Sub_08023A3C(struct Enemy *enemy, const struct MapRect *area)
{
    return Sub_08023A9C(enemy, 180, area);
}

bool32 Sub_08023A4C(struct Enemy *enemy, const struct MapRect *area)
{
    return Sub_08023A9C(enemy, 239, area);
}

bool32 Sub_08023A5C(struct Enemy *enemy, const struct MapRect *area)
{
    return Sub_08023A9C(enemy, 208, area);
}

bool32 Sub_08023A6C(struct Enemy *enemy, const struct MapRect *area)
{
    return Sub_08023A9C(enemy, 185, area);
}

bool32 Sub_08023A7C(struct Enemy *enemy, const struct MapRect *area)
{
    return Sub_08023A9C(enemy, 160, area);
}

bool32 Sub_08023A8C(struct Enemy *enemy, const struct MapRect *area)
{
    return Sub_08023A9C(enemy, 131, area);
}

// Whether no object of a type is left inside the area
bool32 Sub_08023A9C(struct Enemy *enemy, s32 typeId, const struct MapRect *area)
{
    struct MapRect rect;

    Sub_08012B84(&rect, area->left, area->top, area->right, area->bottom);
    if (Sub_080121D0(GameState_GetMap(enemy->gs), typeId, &rect, 1) == OBJECT_INDEX_NONE)
        return TRUE;
    return FALSE;
}

void Sub_08023AEC(struct Enemy *enemy)
{
    struct MapOffset pos;
    struct MapRect visible;
    struct MapRect view;
    struct MapRect bounds;
    struct MapRect area;
    struct MapRect limits;
    s32 count;
    u32 iter;
    u32 index;
    struct CameraGateWork *work = ENEMY_WORK(enemy, CameraGateWork);

    enemy->prevPos = enemy->pos;
    Sub_0801174C(enemy->gs, &pos.x, &pos.y);
    if (pos.x < work->screen.left || pos.x > work->screen.right)
    {
        Sub_0800FCCC(enemy->gs);
        Sub_0800FE34(enemy->gs);
        Sub_0800F96C(enemy->gs, &visible);
        if (!Sub_08012D40(&visible, &enemy->pos))
        {
            Sub_08011F10(enemy->index);
            Sub_0801B1C4(enemy);
        }
        return;
    }
    if (!(pos.x >= work->screen.left && pos.x <= work->screen.right && pos.y >= work->screen.top && pos.y <= work->screen.bottom))
    {
        Sub_0800F96C(enemy->gs, &visible);
        if (!Sub_08012D40(&visible, &enemy->pos))
        {
            Sub_0800FCCC(enemy->gs);
            Sub_0800FE34(enemy->gs);
            Sub_08011F10(enemy->index);
            Sub_0801B1C4(enemy);
            return;
        }
    }
    Sub_0800E014(enemy->gs, &view);
    Sub_0800FCD8(enemy->gs, &bounds);
    count = 0;
    if (view.left >= work->screen.left)
    {
        bounds.left = work->screen.left;
        count++;
    }
    if (view.right <= work->screen.right)
    {
        bounds.right = work->screen.right;
        count++;
    }
    if (count > 1)
    {
        if (view.top >= work->screen.top)
            bounds.top = work->screen.top;
        if (view.bottom <= work->screen.bottom)
            bounds.bottom = work->screen.bottom;
    }
    area.top = bounds.top - 32;
    area.left = bounds.left - 32;
    area.bottom = bounds.bottom + 32;
    area.right = bounds.right + 32;
    Sub_0800FCF0(enemy->gs, &limits);
    if (area.top < limits.top)
        area.top = limits.top;
    if (area.left < limits.left)
        area.left = limits.left;
    if (area.bottom > limits.bottom)
        area.bottom = limits.bottom;
    if (area.right > limits.right)
        area.right = limits.right;
    if (pos.x >= work->screen.left && pos.x <= work->screen.right && pos.y >= work->screen.top && pos.y <= work->screen.bottom)
    {
        Sub_0800FD20(enemy->gs, &bounds);
        Sub_0800FE28(enemy->gs, &bounds);
        Sub_0800FD08(enemy->gs, &area);
    }
    iter = 0;
    do
    {
        index = Sub_08012510(enemy->gs, 110, &iter, &area);
        if (index == OBJECT_INDEX_NONE)
        {
            Sub_0800FE34(enemy->gs);
            Sub_0800FCCC(enemy->gs);
            Sub_0801B0B4(enemy->index);
            if (work->flag != 0)
                GameFlag_Set(enemy->gs, work->flag);
            Sub_0801B1C4(enemy);
            return;
        }
    } while (Sub_08011ED4(index, 2));
}

void Sub_08023D5C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct EnemySpawn corner;
    s32 pos;
    u32 index;
    struct CameraGateWork *work = ENEMY_WORK(enemy, CameraGateWork);
    u8 id = spawn->param;

    work->condition = spawn->param >> 8;
    Sub_08012C08(&enemy->body, &enemy->pos, 8, 8);
    ENEMY_SYNC_RECTS(enemy);
    GameState_GetMap(enemy->gs);
    pos = 0;
    index = Sub_08012310(enemy->gs, 84, &pos, id, 2);
    Sub_08012710(enemy->gs, index, &corner);
    work->area.right = corner.x + 8;
    work->area.bottom = corner.y + 8;
}

void Sub_08023DCC(struct Enemy *enemy)
{
    struct MapRect bounds;
    struct MapRect area;
    struct MapRect camera;
    struct MapRect view;
    u32 iter;
    struct MapRect saved;
    u32 index;
    struct CameraGateWork *work = ENEMY_WORK(enemy, CameraGateWork);

    enemy->prevPos = enemy->pos;
    switch (enemy->phase)
    {
    case 0:
        Sub_0800FCD8(enemy->gs, &bounds);
        bounds.right = work->area.right;
        Sub_0800FD20(enemy->gs, &bounds);
        Sub_0800FCE4(enemy->gs, &area);
        area.left = bounds.left - 32;
        area.right = bounds.right + 32;
        Sub_0800FD08(enemy->gs, &area);
        if (Sub_0800FDFC(enemy->gs, &camera) == TRUE)
        {
            camera.right = work->area.right;
            Sub_0800FE28(enemy->gs, &camera);
        }
        enemy->phase++;
        break;
    case 1:
        Sub_0800E014(enemy->gs, &view);
        Sub_0800FCD8(enemy->gs, &bounds);
        if (view.left == bounds.right - 240)
        {
            bounds.left = view.left;
            Sub_0800FD20(enemy->gs, &bounds);
            enemy->phase++;
        }
        break;
    case 2:
        Sub_0800FCE4(enemy->gs, &area);
        iter = 0;
        do
        {
            index = Sub_08012510(enemy->gs, 110, &iter, &area);
            if (index == OBJECT_INDEX_NONE)
            {
                enemy->phase++;
                break;
            }
        } while (Sub_08011ED4(index, 2));
        break;
    default:
        Sub_0800FCC0(enemy->gs);
        Sub_0800FCD8(enemy->gs, &bounds);
        Sub_0800FCFC(enemy->gs, &saved);
        bounds.left = saved.left;
        bounds.right = saved.right;
        Sub_0800FD20(enemy->gs, &bounds);
        Sub_0800FCF0(enemy->gs, &area);
        if (Sub_0800FDFC(enemy->gs, &camera) == TRUE)
        {
            camera.right = area.right;
            Sub_0800FE28(enemy->gs, &camera);
        }
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
        break;
    }
}

// ---------------------------------------------------------------- Path-following platform

void Sub_08023F24(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct MapOffset pos;
    struct PlatformWork *work = ENEMY_WORK(enemy, PlatformWork);

    Sub_08024494(enemy, &enemy->pos, &enemy->body);
    ENEMY_SYNC_RECTS(enemy);
    Sub_0800F9A8(enemy->gs, &enemy->spawnPos, &pos);
    enemy->pos.x = pos.x + 8;
    enemy->pos.y = pos.y + 8;
    work->flag = spawn->param >> 8;
    work->dir = spawn->param;
    work->speed = spawn->param + 1;
    work->state = 0;
    Sub_080244BC(enemy, &work->left, &work->right);
    Sub_0802443C(enemy, work->left, work->right);
}

void Sub_08023F94(struct Enemy *enemy)
{
    u8 dir;
    u8 reversed;
    bool32 waiting = FALSE;
    struct PlatformWork *work = ENEMY_WORK(enemy, PlatformWork);

    enemy->prevPos = enemy->pos;
    Sub_08024240(enemy);
    switch (work->state)
    {
    case 0:
        if (work->flag == 0 || (s32)GameFlag_Get(enemy->gs, work->flag) > 0)
        {
            if (GameState_IsPlaying(enemy->gs) == TRUE)
                work->state++;
        }
        else
        {
            waiting = TRUE;
        }
        break;
    case 1:
        dir = Sub_08095C64(enemy->gs, enemy->pos.x, enemy->pos.y);
        if (dir != PATH_DIR_NONE)
        {
            Sub_080242C4(enemy, dir);
            work->state++;
        }
        break;
    case 2:
        if (work->timer != 0)
        {
            work->timer--;
        }
        else
        {
            Sub_080763D4(enemy->gs, enemy->pos.x, enemy->pos.y, 9);
            reversed = work->reversed;
            Sub_08024494(enemy, &enemy->pos, &enemy->body);
            enemy->body.top++;
            Sub_080242E0(enemy, 0);
            if (work->reversed != reversed)
                SpriteAnim_Start(work->left, 0, 0);
            dir = Sub_08095C64(enemy->gs, enemy->pos.x, enemy->pos.y);
            Sub_080243E0(enemy, dir);
        }
        break;
    }
    Sub_0802443C(enemy, work->left, work->right);
    if (!waiting)
        Sub_08024584(work->left, work->timer, work->reversed, FALSE);
    Sub_080240F8(enemy);
}

void Sub_0802408C(struct Enemy *enemy)
{
    struct PlatformWork *work = ENEMY_WORK(enemy, PlatformWork);

    Sub_0802A0B0(13);
    Sub_08024570(work->left, work->right);
}

void Sub_080240A8(struct Enemy *enemy)
{
    struct PlatformWork *work = ENEMY_WORK(enemy, PlatformWork);

    Sub_08024570(work->left, work->right);
    Sub_0802A0B0(13);
}

void Sub_080240C0(struct Enemy *enemy)
{
    struct PlatformWork *work = ENEMY_WORK(enemy, PlatformWork);

    Sub_080244BC(enemy, &work->left, &work->right);
    Sub_0802443C(enemy, work->left, work->right);
    Sub_08024584(work->left, work->timer, work->reversed, TRUE);
}

u32 Sub_080240F0(void)
{
    return 0;
}

u32 Sub_080240F4(void)
{
    return 0;
}

// Lets the player land on the platform
bool32 Sub_080240F8(struct Enemy *enemy)
{
    struct MapRect rect;
    struct MapOffset pos;
    struct MapOffset prevPos;
    s32 kind;
    struct MapOffset savedPos;
    struct MapRect savedBody;
    s32 top;
    struct PlatformRider *rider = Sub_080305C0(enemy->gs);

    if (Sub_08056110(rider, enemy) != TRUE)
        return FALSE;
    Sub_08056134(rider, &rect, &pos, &prevPos);
    if (Sub_08012D78(&enemy->body, &rect) == TRUE)
    {
        if (Sub_0802479C(&rect, &pos, &prevPos, &kind) == enemy)
        {
            Sub_08056150(rider, enemy, enemy->class->platform->kind, &enemy->body);
            return TRUE;
        }
        return FALSE;
    }
    top = enemy->prevPos.y + (enemy->body.top - enemy->pos.y);
    if (pos.y == top - 1 && enemy->prevPos.y < enemy->pos.y)
    {
        savedPos = enemy->pos;
        savedBody = enemy->body;
        Sub_08012B84(&enemy->body,
            enemy->prevPos.x - (enemy->pos.x - enemy->body.left),
            enemy->prevPos.y - (enemy->pos.y - enemy->body.top) - 1,
            enemy->prevPos.x + (enemy->body.right - enemy->pos.x),
            enemy->prevPos.y + (enemy->body.bottom - enemy->pos.y));
        enemy->pos = enemy->prevPos;
        if (Sub_08012D78(&enemy->body, &rect) == TRUE && Sub_0802479C(&rect, &pos, &prevPos, &kind) == enemy)
        {
            Sub_08056150(rider, enemy, enemy->class->platform->kind, &enemy->body);
            enemy->body = savedBody;
            enemy->pos = savedPos;
            return TRUE;
        }
        enemy->body = savedBody;
        enemy->pos = savedPos;
    }
    return FALSE;
}

// Drops the player once he is no longer above the platform
bool32 Sub_08024240(struct Enemy *enemy)
{
    struct MapRect rect;
    struct MapOffset pos;
    struct MapOffset prevPos;
    struct PlatformRider *rider = Sub_080305C0(enemy->gs);
    struct Enemy *platform = Sub_080560D8(rider);

    if (platform == enemy && rider->state == 1)
    {
        Sub_08056134(rider, &rect, &pos, &prevPos);
        rect.bottom++;
        if (!Sub_08012D78(&platform->body, &rect))
        {
            Sub_08056150(rider, NULL, 0, NULL);
            if (platform->body.left > rect.right || platform->body.right < rect.left)
                gUnk_02035888 = platform;
            return TRUE;
        }
    }
    return FALSE;
}

void Sub_080242C4(struct Enemy *enemy, u8 dir)
{
    struct PlatformWork *work = ENEMY_WORK(enemy, PlatformWork);

    if (dir != PATH_DIR_NONE)
        work->dir = Sub_08095D34(dir);
}
