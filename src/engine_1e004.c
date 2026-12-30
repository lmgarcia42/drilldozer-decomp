#include "engine_1e004.h"

#define CPU_SET_FILL  (1 << 24)
#define CPU_SET_32BIT (1 << 26)

#define CpuFill16(value, dest, size)                                               \
{                                                                                  \
    vu16 tmp = value;                                                              \
    CpuSet((void *)&tmp, dest, CPU_SET_FILL | ((size) / 2));                       \
}

#define CpuFill32(value, dest, size)                                               \
{                                                                                  \
    vu32 tmp = value;                                                              \
    CpuSet((void *)&tmp, dest, CPU_SET_FILL | CPU_SET_32BIT | ((size) / 4));       \
}

#define CREATE_SPRITE(tpl, x, y, priority) ((struct SpriteObj *)Sprite_CreateWithAnim(tpl, x, y, priority))
#define SET_TILE(sprite, tile) Sprite_SetTileNum((struct Sprite *)(sprite), tile)
#define CLEAR_SPRITE(sprite) Sprite_Clear((struct Sprite *)(sprite))

#define OBJ_TILE_ADDR(tile) ((void *)(Sprite_GetTileBase() + (tile) * 32))
#define BG_CHAR_ADDR(bg) ((void *)(0x06000000 + (Bg_GetInfo(bg, 1) << 14)))

// Tilemap row of the screen line `offset` pixels below the scroll position
#define TILEMAP_ROW(screen, offset) Mod((((screen)->y >> 8) + (offset)) / 8, 32)

#define REWARD_TASK_PRIORITY 0x5806

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
void CpuSet(const void *src, void *dst, u32 control);
s32 Mod(s32 num, s32 denom);
bool32 GameState_AreTasksStopped(struct Room *room);
s32 GameState_GetEnergy(struct Room *room);
s32 GameState_GetGearCount(struct Room *room);
s32 GameState_GetUnk11(struct Room *room);
s32 Map_GetArea(u32 map);
void Game_OpenMenu(struct Room *room, s32 menuId);
bool32 Sub_0800B234(struct Room *room, u32 mask);
void Sub_0800B254(struct Room *room, u32 mask);                                     // Set lock flags
void Sub_0800B260(struct Room *room, u32 mask);                                     // Clear lock flags
s32 Sub_0800D79C(struct Room *room, u32 slot, u32 field);
void Sub_0800DDB4(struct Room *room, s16 x, s16 y, s16 *outX, s16 *outY);
void Sub_08011728(struct Room *room, s16 *outX, s16 *outY);                      // Player position
void Sub_0801174C(struct Room *room, s16 *outX, s16 *outY);
u8 Sub_080126B4(u16 type);
u32 Sub_08012810(u32 paletteId);                                                    // OBJ palette slot lookup
s32 Sub_0801295C(u16 type, u32 arg);
void Sub_08012BAC(struct MapOffset *out, s16 x, s16 y);
void Sub_08017780(struct Room *room);
void Sub_08017C24(struct Room *room, s32 arg);
void Sub_08018E94(const u16 *palette, u16 offset, u32 size);                        // Load palette
void Sub_08018EDC(s32 a, s32 b, s32 c);
void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);         // Palette fades
void Sub_080191F0(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
void Sub_080199F0(s32 offset, s32 count, s32 level, s32 color);
void Sub_08019B54(s32 arg);
u8 Sub_08019B88(void);                                                              // Fade active?
void Sub_08019D3C(const u16 *colors, u16 offset, u32 size);
void Sub_08019D9C(s32 offset, s32 count, u8 level, s32 color);                      // Blend palette
void Sub_0801B07C(struct SpriteObj *sprite, const void *tiles);
void Sub_0801DE88(s16 amount);
void Sub_0801DF44(s32 arg);
s32 Sub_08020DB0(struct Room *room);
s32 Sub_08020E44(struct Room *room);
void Sub_08020E54(s32 arg);
void Sub_08020814(struct Room *room);
void Sub_0802140C(struct Room *room, s32 arg);
void Sub_080215FC(struct Room *room, s32 arg);
void Sub_08029B20(s32 songId);
void Sub_08029D38(s32 arg);
void Sub_08029E54(s32 songId);                                                      // Play sound
void Sub_0802A0B0(s32 songId);
void Sub_0802FF64(struct Room *room, s32 arg);
void Sub_0803062C(struct Room *room, s32 type, s16 x, s16 y);
bool32 Sub_08030650(struct Room *room);
void Sub_080481F0(struct Room *room);
void Sub_08048248(struct Room *room);
void Sub_08048278(struct Room *room, struct MapOffset *out);
s32 Sub_08048390(s32 dx, s32 dy);                                                   // Distance
u32 Sub_08048684(void);                                                             // Alloc 16 OBJ tiles
void Sub_0804B118(void);
void Sub_080673E0(s32 arg);
void Sub_0806763C(struct Room *room, s32 arg1, s32 arg2);
s32 Sub_0807628C(struct Room *room);
void Sub_080762A4(struct Room *room, s32 arg);
void *Sub_0807E46C(const void *tpl, s32 x, s32 y, u32 paletteNum, u32 arg);         // Create entity
void Sub_0807E5CC(void *entity, s32 arg);
void Sub_0807E5F8(void *entity, s32 arg);
struct SpriteObj *Sub_0809A78C(s16 x, s16 y, s32 priority);
void Sub_0809A7D0(struct SpriteObj *sprite, s32 applyOnly);

void Sub_0801E004(u32 hidden)
{
    gUnk_0203587C->sprites[2]->hidden = hidden;
    gUnk_0203587C->sprites[3]->hidden = hidden;
}

void Sub_0801E018(const struct MapOffset *offset)
{
    u32 i;

    if (gUnk_0203587C != NULL)
    {
        for (i = 0; i < 6; i++)
        {
            gUnk_0203587C->sprites[i]->offsetX = offset->x;
            gUnk_0203587C->sprites[i]->offsetY = offset->y;
        }
        gUnk_0203587C->offset = *offset;
    }
}

void Sub_0801E054(struct Task *task, void *arg)
{
    struct ScreenPulse *pulse = arg;
    s32 done = 0;

    if (GameState_AreTasksStopped(pulse->room) == TRUE)
    {
        Free(pulse);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(pulse->room, 4) == TRUE)
        return;

    if (pulse->count == 0)
    {
        pulse->step = 3;
        pulse->level = 0;
        pulse->count = 1;
    }
    pulse->level += pulse->step;
    if (pulse->level > 16)
    {
        pulse->level = 16;
        pulse->step *= -1;
    }
    else if (pulse->level < 0)
    {
        pulse->level = 0;
        pulse->step *= -1;
    }
    if (pulse->level == 0)
    {
        if (++pulse->count > 3)
            done++;
    }
    Sub_08019D9C(0x101, 1, pulse->level, 0x7FFF);
    if (done == 1)
    {
        Free(arg);
        Task_Destroy(task);
    }
}

bool32 Sub_0801E0F8(u32 stop)
{
    struct Task *task = Task_FindByFunc(Sub_0801E054);

    if (task != NULL)
    {
        if (stop == TRUE)
        {
            Free(Task_GetArg(task));
            Task_Destroy(task);
        }
        return TRUE;
    }
    return FALSE;
}

void Sub_0801E12C(void)
{
    gRewards = AllocZeroed(sizeof(struct RewardManager));
}

void Sub_0801E144(void)
{
    struct RewardManager *manager;
    s32 i;

    if (gRewards == NULL)
        return;
    manager = gRewards;
    for (i = 0; i < REWARD_COUNT; i++)
    {
        if (manager->rewards[i].task != NULL)
        {
            if (manager->rewards[i].screen != NULL)
            {
                if (manager->rewards[i].screen->task != NULL)
                    Task_Destroy(manager->rewards[i].screen->task);
                Free(manager->rewards[i].screen);
            }
            if (manager->rewards[i].banner != NULL)
                Free(manager->rewards[i].banner);
            Sub_0801EA50(&manager->rewards[i]);
        }
    }
    Free(gRewards);
    gRewards = NULL;
}

void Sub_0801E1B0(void)
{
    struct RewardManager *manager = gRewards;
    s32 i, j;

    for (i = 0; i < REWARD_COUNT; i++)
    {
        struct Reward *reward = &manager->rewards[i];

        if (reward->task != NULL)
        {
            SpriteAnim_SaveState(reward->pieces[0].sprite, &reward->savedAnim);
            for (j = 0; j < REWARD_PIECE_COUNT; j++)
            {
                reward->pieces[j].savedPos.x = reward->pieces[j].sprite->x;
                reward->pieces[j].savedPos.y = reward->pieces[j].sprite->y;
                reward->pieces[j].savedHidden = reward->pieces[j].sprite->hidden;
            }
            for (j = 1; j < reward->pieceCount; j++)
                Sub_0801EB74(&reward->pieces[j]);
            Sub_0801F0C8(reward->pieces[0].sprite);
        }
    }
}

void Sub_0801E250(void)
{
    struct RewardManager *manager = gRewards;
    s32 i, j;

    for (i = 0; i < REWARD_COUNT; i++)
    {
        struct Reward *reward = &manager->rewards[i];

        if (reward->task != NULL)
        {
            reward->pieces[0].sprite = Sub_0801F030(reward->type, reward->pieces[0].savedPos.x, reward->pieces[0].savedPos.y);
            reward->pieces[0].sprite->hidden = reward->pieces[0].savedHidden;
            for (j = 1; j < reward->pieceCount; j++)
            {
                reward->pieces[j].sprite = Sub_0801EA98(reward, j, reward->pieces[j].savedPos.x, reward->pieces[j].savedPos.y);
                reward->pieces[j].sprite->hidden = reward->pieces[j].savedHidden;
            }
            SpriteAnim_RestoreState(reward->pieces[0].sprite, &reward->savedAnim);
            Sub_0801F0E4(reward->pieces[0].sprite, reward->type, TRUE);
        }
    }
}

s32 Sub_0801E2FC(struct RewardManager *manager)
{
    s32 i = manager->next;

    while (manager->rewards[i].task != NULL && manager->rewards[i].type <= REWARD_GEAR_1)
    {
        i++;
        if (i >= REWARD_COUNT)
            i = 0;
    }
    return i;
}

void Sub_0801E340(struct Room *room, const struct MapOffset *pos, s32 type)
{
    struct RewardManager *manager;
    struct Reward *reward;
    s32 i;

    if ((type == REWARD_GEAR_0 || type == REWARD_GEAR_1) && GameState_GetEnergy(room) <= 0)
        return;

    manager = gRewards;
    i = Sub_0801E2FC(manager);
    reward = &manager->rewards[i];
    manager->next = i + 1;
    reward->room = room;
    reward->type = type;
    reward->pos = *pos;
    Sub_0800B254(room, 0x59);
    switch (type)
    {
    case REWARD_GEAR_0:
    case REWARD_GEAR_1:
    case REWARD_ITEM_212:
    case REWARD_ITEM_213:
        Sub_08017C24(room, 2);
        Sub_08017780(reward->room);
        Sub_0803062C(room, type, pos->x, pos->y);
        gUnk_02035880 = TRUE;
        Sub_0802A0B0(13);
        Sub_0802A0B0(67);
        Sub_0802A0B0(0x10D);
        Sub_08029B20(0x14A);
        reward->task = Task_Create(Sub_0801E584, reward, REWARD_TASK_PRIORITY);
        break;
    default:
        reward->task = Task_Create((TaskFunc)Sub_0801E40C, reward, REWARD_TASK_PRIORITY);
        break;
    }
}

void Sub_0801E40C(struct Task *task, struct Reward *reward)
{
    s32 i, count;

    if (GameState_AreTasksStopped(reward->room) == TRUE)
        return;
    if (GameState_GetEnergy(reward->room) <= 0)
        return;
    if (Sub_0800B234(reward->room, 4) == TRUE)
        return;

    switch (reward->state)
    {
    case 0:
        reward->sprite = Sub_0801F030(reward->type, reward->pos.x, reward->pos.y);
        reward->sprite->useCamera = TRUE;
        reward->sprite->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 26);
        reward->sprite->oam.bits.affineMode = 3;
        Sprite_UpdateCenter(reward->sprite);
        reward->sprite->priority = 0x77;
        SpriteAffine_Start(reward->sprite->oam.bits.matrixNum, 0, 0);
        Sub_08029E54(0x108);
        reward->state++;
        // fallthrough
    case 1:
        Sub_0801F0E4(reward->sprite, reward->type, FALSE);
        SpriteAffine_Update(reward->sprite->oam.bits.matrixNum, gUnk_08237810);
        if (SpriteAffine_IsEnded(reward->sprite->oam.bits.matrixNum))
            reward->state++;
        break;
    case 2:
        SpriteMatrix_Free(reward->sprite->oam.bits.matrixNum);
        Sub_0801F0C8(reward->sprite);
        reward->sprite = NULL;
        Sub_0800B260(reward->room, 0x59);
        reward->state++;
        // fallthrough
    case 3:
        reward->pieceCount = 0;
        for (i = 0; i < REWARD_PIECE_COUNT; i++)
        {
            Sub_0801E818(reward, i);
            reward->pieceCount++;
        }
        reward->state++;
        break;
    case 4:
        count = 0;
        for (i = 0; i < reward->pieceCount; i++)
        {
            if (Sub_0801E8F4(reward, i) == TRUE)
                count++;
        }
        if (count == reward->pieceCount)
            reward->state++;
        break;
    case 5:
    default:
        Sub_0801EA24(reward);
        break;
    }
}

void Sub_0801E584(struct Task *task, void *arg)
{
    struct Reward *reward = arg;
    s32 i, count;

    if (GameState_AreTasksStopped(reward->room) == TRUE)
        return;
    if (GameState_GetEnergy(reward->room) <= 0)
        return;
    if (Sub_0800B234(reward->room, 4) == TRUE)
        return;

    switch (reward->state)
    {
    case 0:
        reward->screen = AllocZeroed(sizeof(struct RewardScreen));
        reward->screen->room = reward->room;
        reward->unkE0 = Sub_08020DB0(reward->room);
        if (GameState_GetUnk11(reward->room) == 0)
            Sub_0802FF64(reward->room, 0);
        Sub_08020E54(0);
        reward->state++;
        // fallthrough
    case 1:
        if (++reward->timer > 7)
        {
            Sub_0801FB84(reward->screen);
            reward->timer = 0;
            reward->state++;
        }
        break;
    case 2:
        if (Sub_08030650(reward->room) == TRUE)
            reward->state++;
        break;
    case 3:
        Sub_0802140C(reward->room, 0x45);
        switch (reward->type)
        {
        case REWARD_GEAR_0:
        case REWARD_GEAR_1:
            reward->banner = Sub_0801F178(reward->room);
            break;
        case REWARD_ITEM_212:
            reward->banner = Sub_0801F734(reward->room);
            break;
        case REWARD_ITEM_213:
            reward->banner = Sub_0801F95C(reward->room);
            break;
        }
        reward->state++;
        break;
    case 4:
        Sub_08020814(reward->room);
        switch (reward->type)
        {
        case REWARD_GEAR_0:
        case REWARD_GEAR_1:
            if (Sub_0801F3CC(reward, reward->screen) == TRUE)
                reward->state++;
            break;
        case REWARD_ITEM_212:
        default:
            if (Sub_0801F82C(reward, reward->screen) == TRUE)
                reward->state++;
            break;
        case REWARD_ITEM_213:
            if (Sub_0801FA54(reward, reward->screen) == TRUE)
                reward->state++;
            break;
        }
        break;
    case 5:
        if (Sub_0801FBD4(reward->screen) == TRUE)
        {
            Free(reward->screen);
            reward->screen = NULL;
            reward->state++;
        }
        break;
    case 6:
        if (++reward->timer <= 9)
            break;
        reward->timer = 0;
        Sub_08020E54(Sub_08020E44(reward->room));
        reward->state++;
        // fallthrough
    case 7:
        reward->pieceCount = 0;
        for (i = 0; i < REWARD_PIECE_COUNT; i++)
        {
            Sub_0801E818(reward, i);
            reward->pieceCount++;
        }
        reward->state++;
        break;
    case 8:
        count = 0;
        for (i = 0; i < reward->pieceCount; i++)
        {
            if (Sub_0801E8F4(reward, i) == TRUE)
                count++;
        }
        if (count == reward->pieceCount)
            reward->state++;
        break;
    case 9:
        Sub_0801ED70(reward->type, &reward->pulse);
        if (++reward->timer > 20)
        {
            reward->timer = 0;
            if (reward->type <= REWARD_GEAR_1 && GameState_GetGearCount(reward->room) == 2)
            {
                if (reward->room->id >= 225 && reward->room->id <= 229)
                    Sub_080762A4(reward->room, Sub_0807628C(reward->room));
                else if (Map_GetArea(reward->room->id) == 6)
                    Sub_08029D38(2);
                else
                    Sub_080762A4(reward->room, Sub_0807628C(reward->room));
            }
            else
            {
                Sub_08029D38(2);
            }
            Sub_08017C24(reward->room, 0);
            Sub_0800B260(reward->room, 0x59);
            Sub_080215FC(reward->room, reward->unkE0);
            gUnk_02035880 = FALSE;
            reward->state++;
        }
        break;
    default:
        Sub_0801EA24(reward);
        break;
    }
}

void Sub_0801E818(struct Reward *reward, s32 index)
{
    struct RewardPiece *piece = &reward->pieces[index];
    s32 dx, dy, steps;

    if (index == 0)
        piece->sprite = Sub_0801F030(reward->type, reward->pos.x, reward->pos.y);
    else
        piece->sprite = Sub_0801EA98(reward, index, reward->pos.x, reward->pos.y);
    Sprite_AddCamera(&piece->sprite->x, &piece->sprite->y);
    if (reward->type <= REWARD_GEAR_1)
        Sub_08048278(reward->room, &reward->target);
    else
        Sub_08012BAC(&reward->target, 82, 10);

    dx = piece->sprite->x - reward->target.x;
    if (dx < 0)
        dx = -dx;
    dy = piece->sprite->y - reward->target.y;
    if (dy < 0)
        dy = -dy;
    steps = (Sub_08048390(dx, dy) << 8) / (0x600 - index * 0x80);
    piece->speedX = (dx << 8) / steps;
    piece->speedY = (dy << 8) / steps;
    piece->timer = steps;
    Sub_0801F0E4(piece->sprite, reward->type, FALSE);
    Sub_08029E54(0x84);
}

bool32 Sub_0801E8F4(struct Reward *reward, s32 index)
{
    struct RewardPiece *piece = &reward->pieces[index];
    struct MapOffset pos;
    s32 amount;

    if (piece->timer == 0)
        return TRUE;
    if (index != 0)
        piece->sprite->hidden ^= 1;
    Sub_08012BAC(&pos, piece->sprite->x, piece->sprite->y);
    piece->fracX += piece->speedX;
    piece->fracY += piece->speedY;
    if (piece->sprite->x < reward->target.x)
        piece->sprite->x += piece->fracX >> 8;
    else
        piece->sprite->x -= piece->fracX >> 8;
    if (piece->sprite->y < reward->target.y)
        piece->sprite->y += piece->fracY >> 8;
    else
        piece->sprite->y -= piece->fracY >> 8;
    piece->fracX &= 0xFF;
    piece->fracY &= 0xFF;
    piece->timer--;
    if (index == 0)
    {
        Sub_0801F0E4(piece->sprite, reward->type, FALSE);
        Sub_0801ED70(reward->type, &reward->pulse);
        if (piece->timer == 0)
        {
            switch (reward->type)
            {
            case REWARD_GEAR_0:
            case REWARD_GEAR_1:
                Sub_080481F0(reward->room);
                Sub_08048248(reward->room);
                Sub_08029E54(60);
                break;
            case REWARD_CHIP_2:
            case REWARD_CHIP_3:
            case REWARD_CHIP_4:
                amount = Sub_0801295C(reward->type, 0);
                if (reward->type == REWARD_CHIP_4)
                    amount = 1000;
                Sub_0801DE88(amount);
                Sub_08029E54(122);
                Sub_0804B118();
                break;
            case REWARD_CHIP_5:
                Sub_0801DF44(1);
                Sub_08029E54(122);
                Sub_0804B118();
                break;
            case REWARD_ITEM_212:
            case REWARD_ITEM_213:
                Sub_08029E54(122);
                Sub_0804B118();
            }
            piece->sprite->hidden = TRUE;
            return TRUE;
        }
    }
    else if (piece->timer == 0)
    {
        piece->sprite->hidden = TRUE;
        return TRUE;
    }
    return FALSE;
}

bool32 Sub_0801EA24(struct Reward *reward)
{
    Sub_0801ED70(reward->type, &reward->pulse);
    if (reward->pulse.done == TRUE)
    {
        Sub_0801EA50(reward);
        return TRUE;
    }
    return FALSE;
}

void Sub_0801EA50(struct Reward *reward)
{
    s32 i;

    for (i = 1; i < reward->pieceCount; i++)
        Sub_0801EB74(&reward->pieces[i]);
    Sub_0801F0C8(reward->pieces[0].sprite);
    Task_Destroy(reward->task);
    CpuFill32(0, reward, sizeof(struct Reward));
}

struct SpriteObj *Sub_0801EA98(struct Reward *reward, s32 index, s32 x, s32 y)
{
    const void *tiles;
    struct SpriteObj *sprite;
    s32 tile;

    switch (reward->type)
    {
    case REWARD_GEAR_0:
    case REWARD_GEAR_1:
    default:
        tiles = gUnk_0823EFE4;
        break;
    case REWARD_CHIP_2:
        tiles = gUnk_0823F2E4;
        break;
    case REWARD_CHIP_3:
        tiles = gUnk_0823F5E4;
        break;
    case REWARD_CHIP_4:
    case REWARD_CHIP_5:
        tiles = gUnk_0823FD64;
        break;
    case REWARD_ITEM_212:
        tiles = gUnk_0841827C;
        break;
    case REWARD_ITEM_213:
        tiles = gUnk_084890F0;
        break;
    }
    if (index == 1)
    {
        tile = reward->pieces[0].sprite->tileNum + 4;
        Dma_RequestCopy(tiles, OBJ_TILE_ADDR(tile), 0x100, DMA_REQUEST_32BIT);
    }
    else
    {
        tile = reward->pieces[0].sprite->tileNum + 4;
        if (index > 2)
            tile += 4;
    }
    sprite = CREATE_SPRITE(&gUnk_08237800, x, y, index + 51);
    SET_TILE(sprite, tile);
    SpriteAnim_Start(sprite, 0, 0);
    sprite->oam.bits.paletteNum = 3;
    sprite->hidden = TRUE;
    return sprite;
}

void Sub_0801EB74(struct RewardPiece *piece)
{
    if (piece->sprite != NULL)
        CLEAR_SPRITE(piece->sprite);
}

void Sub_0801EB84(struct SpriteObj *owner, struct SparkleTrail *trail)
{
    s32 tile = owner->tileNum + 4;
    s32 i;

    Dma_RequestCopy(gUnk_08237838, OBJ_TILE_ADDR(tile), 0x100, 0);
    for (i = 0; i < SPARKLE_COUNT; i++)
    {
        trail->sprites[i] = CREATE_SPRITE(&gUnk_08237800, 0, 0, 51);
        SET_TILE(trail->sprites[i], tile);
        SpriteAnim_Start(trail->sprites[i], 0, 0);
        trail->sprites[i]->oam.bits.paletteNum = 3;
        trail->sprites[i]->hidden = TRUE;
    }
    trail->delay = 2;
}

void Sub_0801EBF8(struct SparkleTrail *trail)
{
    s32 i;

    trail->savedHidden = 0;
    for (i = 0; i < SPARKLE_COUNT; i++)
    {
        Sub_08012BAC(&trail->savedPos[i], trail->sprites[i]->x, trail->sprites[i]->y);
        trail->savedHidden = trail->sprites[i]->hidden << i; // BUG: only keeps the last sprite's bit
        SpriteAnim_SaveState(trail->sprites[i], &trail->savedAnims[i]);
    }
}

void Sub_0801EC48(struct SparkleTrail *trail)
{
    s32 i;

    for (i = 0; i < SPARKLE_COUNT; i++)
    {
        trail->sprites[i]->x = trail->savedPos[i].x;
        trail->sprites[i]->y = trail->savedPos[i].y;
        trail->sprites[i]->hidden = (trail->savedHidden >> i) & 1;
        SpriteAnim_RestoreState(trail->sprites[i], &trail->savedAnims[i]);
        SpriteAnim_ApplyFrame(trail->sprites[i], gUnk_08237804);
    }
}

void Sub_0801EC90(struct SparkleTrail *trail)
{
    s32 i;

    for (i = 0; i < SPARKLE_COUNT; i++)
    {
        if (!trail->sprites[i]->hidden)
        {
            SpriteAnim_Update(trail->sprites[i], gUnk_08237804);
            if (++trail->timers[i] == 10)
                trail->sprites[i]->hidden = TRUE;
        }
    }
}

void Sub_0801ECD4(struct SparkleTrail *trail, const struct MapOffset *pos)
{
    if (++trail->delay > 1)
    {
        trail->delay = 0;
        Sub_0801ED0C(trail, trail->next, pos);
        trail->next++;
        if (trail->next == SPARKLE_COUNT)
            trail->next = 0;
    }
}

void Sub_0801ED0C(struct SparkleTrail *trail, s32 index, const struct MapOffset *pos)
{
    trail->sprites[index]->x = pos->x;
    trail->sprites[index]->y = pos->y;
    trail->sprites[index]->hidden = FALSE;
    trail->timers[index] = 0;
}

void Sub_0801ED30(struct SparkleTrail *trail)
{
    s32 i;

    for (i = 0; i < SPARKLE_COUNT; i++)
        CLEAR_SPRITE(trail->sprites[i]);
}

bool32 Sub_0801ED48(struct SparkleTrail *trail)
{
    s32 i;

    for (i = 0; i < SPARKLE_COUNT; i++)
    {
        if (!trail->sprites[i]->hidden)
            break;
    }
    if (i == SPARKLE_COUNT)
        return TRUE;
    return FALSE;
}

void Sub_0801ED70(s32 type, struct RewardPulse *pulse)
{
    s32 color;
    bool32 active;

    if (pulse->done == TRUE)
        return;
    if (type != REWARD_CHIP_2 && type != REWARD_CHIP_4 && type != REWARD_CHIP_3 && type != REWARD_GEAR_0 && type != REWARD_GEAR_1)
    {
        pulse->done = TRUE;
        return;
    }

    if (pulse->timer == 0)
    {
        pulse->step = 2;
        pulse->level = 0;
        pulse->done = FALSE;
        Sub_0801E0F8(TRUE);
    }
    pulse->level += pulse->step;
    if (pulse->level > 16)
    {
        pulse->level = 16;
        pulse->step *= -1;
    }
    else if (pulse->level < 0)
    {
        pulse->level = 0;
        pulse->step *= -1;
    }
    if (pulse->timer < 60)
        pulse->timer++;
    else if (pulse->level == 0)
        pulse->done = TRUE;

    color = 0x3E0;
    switch (type)
    {
    case REWARD_GEAR_0:
    case REWARD_GEAR_1:
        color = 0x1F;
        break;
    }
    active = Sub_0801E0F8(FALSE);
    if (active == TRUE)
    {
        pulse->level = 0;
        pulse->done = active;
    }
    Sub_08019D9C(0x101, 1, pulse->level, color);
}

void Sub_0801EE1C(void)
{
    gRisingItem = AllocZeroed(sizeof(struct RisingItem));
}

void Sub_0801EE34(void)
{
    if (gRisingItem != NULL)
    {
        if (gRisingItem->task != NULL)
            Sub_0801EFF4(gRisingItem);
        Free(gRisingItem);
        gRisingItem = NULL;
    }
}

void Sub_0801EE60(struct Room *room, const struct MapOffset *pos, s32 type)
{
    struct RisingItem *item = gRisingItem;

    item->room = room;
    item->type = type;
    item->pos = *pos;
    Sub_0800B254(room, 0x59);
    Sub_0803062C(room, type, pos->x, pos->y);
    gUnk_02035880 = TRUE;
    item->task = Task_Create((TaskFunc)Sub_0801EEC0, item, REWARD_TASK_PRIORITY);
}

void Sub_0801EEC0(struct Task *task, struct RisingItem *item)
{
    if (GameState_AreTasksStopped(item->room) == TRUE)
        return;

    switch (item->state)
    {
    case 0:
        if (Sub_08030650(item->room) == TRUE)
            item->state++;
        break;
    case 1:
        Sub_0801EF14(item);
        item->state++;
        break;
    case 2:
        if (Sub_0801EF54(item) == TRUE)
            item->state++;
        break;
    default:
        Sub_0801EFB0(item);
        break;
    }
}

void Sub_0801EF14(struct RisingItem *item)
{
    item->sprite = Sub_0801F030(item->type, item->pos.x, item->pos.y);
    Sprite_AddCamera(&item->sprite->x, &item->sprite->y);
    Sub_0801F0E4(item->sprite, item->type, FALSE);
    Sub_0801EB84(item->sprite, &item->trail);
    Sub_08029B20(0x14E);
}

bool32 Sub_0801EF54(struct RisingItem *item)
{
    struct MapOffset pos;

    Sub_08012BAC(&pos, item->sprite->x, item->sprite->y);
    item->sprite->y -= 2;
    Sub_0801F0E4(item->sprite, item->type, FALSE);
    Sub_0801ECD4(&item->trail, &pos);
    Sub_0801EC90(&item->trail);
    if (++item->timer == 60)
    {
        item->sprite->hidden = TRUE;
        return TRUE;
    }
    return FALSE;
}

bool32 Sub_0801EFB0(struct RisingItem *item)
{
    Sub_0801EC90(&item->trail);
    if (Sub_0801ED48(&item->trail) == TRUE)
    {
        Sub_0800B260(item->room, 0x59);
        Game_OpenMenu(item->room, 1);
        Sub_0801EFF4(item);
        gUnk_02035880 = FALSE;
        return TRUE;
    }
    return FALSE;
}

void Sub_0801EFF4(struct RisingItem *item)
{
    Sub_0801ED30(&item->trail);
    Sub_080066B8(item->sprite->tileNum, 16);
    CLEAR_SPRITE(item->sprite);
    Task_Destroy(item->task);
    CpuFill32(0, item, sizeof(struct RisingItem));
}

struct SpriteObj *Sub_0801F030(s32 type, s16 x, s16 y)
{
    struct SpriteObj *sprite;

    if (type == REWARD_ITEM_184)
    {
        sprite = Sub_0809A78C(x, y, 50);
    }
    else
    {
        sprite = CREATE_SPRITE(&gUnk_08237800, x, y, 50);
        sprite->oam.bits.paletteNum = Sub_08012810(Sub_080126B4(type));
        Sub_0801B07C(sprite, gUnk_08233F68[type]);
        SpriteAnim_Start(sprite, 0, 0);
        switch (type)
        {
        case REWARD_GEAR_0:
        case REWARD_GEAR_1:
        case REWARD_ITEM_212:
        case REWARD_ITEM_213:
            sprite->oam.bits.priority = 0;
            break;
        }
    }
    return sprite;
}

void Sub_0801F0C8(struct SpriteObj *sprite)
{
    if (sprite != NULL)
    {
        Sub_080066B8(sprite->tileNum, 16);
        CLEAR_SPRITE(sprite);
    }
}

void Sub_0801F0E4(struct SpriteObj *sprite, s32 type, bool32 applyOnly)
{
    const struct AnimCmd *anim;

    switch (type)
    {
    case REWARD_GEAR_0:
    case REWARD_GEAR_1:
        anim = gUnk_08240654[0];
        SpriteAnim_Update(sprite, anim);
        break;
    case REWARD_CHIP_5:
        anim = gUnk_0824058C[1];
        break;
    case REWARD_CHIP_2:
    case REWARD_CHIP_3:
    case REWARD_CHIP_4:
    case 6:
    default:
        anim = gUnk_0824058C[4];
        break;
    case REWARD_ITEM_212:
        anim = gUnk_0824058C[2];
        break;
    case REWARD_ITEM_213:
        anim = gUnk_0824058C[3];
        break;
    case REWARD_ITEM_184:
        Sub_0809A7D0(sprite, applyOnly);
        return;
    }
    if (applyOnly == FALSE)
        SpriteAnim_Update(sprite, anim);
    else
        SpriteAnim_ApplyFrame(sprite, anim);
}

struct RewardBanner *Sub_0801F178(struct Room *room)
{
    s16 x, y, screenX, screenY;
    struct SpriteTemplate tpl = {1, 0, 5};
    struct RewardBanner *banner;
    u32 letterTile, bangTile, iconTile;
    s32 i, set;

    banner = AllocZeroed(sizeof(struct RewardBanner));
    banner->iconMatrix = SpriteMatrix_AllocFrom(6, 26);
    SpriteAffine_Start(banner->iconMatrix, 0, 0);
    for (i = 0; i < 4; i++)
    {
        banner->letterMatrix[i] = SpriteMatrix_AllocFrom(6, 26);
        SpriteAffine_Start(banner->letterMatrix[i], 0, 0);
    }
    letterTile = Sub_08048684();
    bangTile = Sub_08048684();
    iconTile = Sub_08048684();
    if (GameState_GetGearCount(room) == 2)
    {
        set = 1;
        Dma_RequestCopy(gUnk_08237CB8, OBJ_TILE_ADDR(letterTile), 0x180, DMA_REQUEST_32BIT);
    }
    else
    {
        set = 0;
        Dma_RequestCopy(gUnk_08237B38, OBJ_TILE_ADDR(letterTile), 0x180, DMA_REQUEST_32BIT);
    }
    Dma_RequestCopy(gUnk_08237E38, OBJ_TILE_ADDR(bangTile), 0x100, DMA_REQUEST_32BIT);
    Dma_RequestCopy(gUnk_08237938, OBJ_TILE_ADDR(iconTile), 0x200, DMA_REQUEST_32BIT);
    Sub_0801174C(room, &x, &y);
    Sub_0800DDB4(room, x, y, &screenX, &screenY);
    screenY -= 30;
    Sub_08018E94(gUnk_0823494C, 0x1E0, 32);
    tpl.paletteNum = 14;
    for (i = 0; i < 4; i++)
    {
        banner->letterY[i] = screenY + gUnk_0823E1A8[set][i].y;
        if (i == 3)
        {
            tpl.shapeSize = 6;
            banner->letters[i] = CREATE_SPRITE(&tpl, screenX + gUnk_0823E1A8[set][i].x, banner->letterY[i], 47);
            SET_TILE(banner->letters[i], bangTile);
        }
        else
        {
            banner->letters[i] = CREATE_SPRITE(&tpl, screenX + gUnk_0823E1A8[set][i].x, banner->letterY[i], 50 - i);
            SET_TILE(banner->letters[i], letterTile + i * 4);
        }
        banner->letters[i]->hidden = TRUE;
    }
    tpl.shapeSize = 2;
    banner->icon = CREATE_SPRITE(&tpl, screenX, screenY + 15, 139);
    SET_TILE(banner->icon, iconTile);
    banner->icon->hidden = TRUE;
    return banner;
}

bool32 Sub_0801F3CC(struct Reward *reward, struct RewardScreen *screen)
{
    struct RewardBanner *banner = reward->banner;
    s32 i;
    s32 done = 0;

    if (banner == NULL)
        return TRUE;

    switch (banner->state)
    {
    case 0:
        banner->icon->oam.bits.matrixNum = banner->iconMatrix;
        banner->icon->oam.bits.affineMode = 3;
        banner->icon->hidden = FALSE;
        Sprite_UpdateCenter(banner->icon);
        Sub_0801FBA4(screen);
        banner->state++;
        // fallthrough
    case 1:
        SpriteAffine_Update(banner->icon->oam.bits.matrixNum, gUnk_0823E018);
        banner->timer++;
        if (banner->timer % 10 == 0 && banner->letterCount < 4)
        {
            banner->letters[banner->letterCount]->oam.bits.matrixNum = banner->letterMatrix[banner->letterCount];
            banner->letters[banner->letterCount]->oam.bits.affineMode = 3;
            banner->letters[banner->letterCount]->hidden = FALSE;
            Sprite_UpdateCenter(banner->letters[banner->letterCount]);
            banner->letterSpeed[banner->letterCount] = -0x280;
            banner->letterCount++;
        }
        for (i = 0; i < banner->letterCount; i++)
        {
            if (!SpriteAffine_IsEnded(banner->letters[i]->oam.bits.matrixNum))
            {
                if (i != 3)
                    SpriteAffine_Update(banner->letters[i]->oam.bits.matrixNum, gUnk_0823E068);
                else
                    SpriteAffine_Update(banner->letters[3]->oam.bits.matrixNum, gUnk_0823E0C8);
            }
            else
            {
                banner->letters[i]->y = banner->letterY[i];
                done++;
            }
            if (i != 3)
            {
                if (banner->bounceStep[i] < 6)
                {
                    banner->letters[i]->y = banner->letterY[i] + gUnk_0823E1C8[i][banner->bounceStep[i]];
                    if (++banner->bounceTimer[i] > gUnk_0823E1DC[banner->bounceStep[i]])
                    {
                        banner->bounceStep[i]++;
                        banner->bounceTimer[i] = 0;
                    }
                }
                else
                {
                    banner->letters[i]->y = banner->letterY[i];
                    done++;
                }
            }
            else if (SpriteAffine_IsEnded(banner->letters[3]->oam.bits.matrixNum))
            {
                if (++banner->shakeTimer <= 10)
                {
                    if (banner->shakeTimer & 1)
                    {
                        banner->letters[3]->x += 2;
                        banner->letters[3]->y -= 1;
                    }
                    else
                    {
                        banner->letters[3]->x -= 2;
                        banner->letters[3]->y += 1;
                    }
                }
                else
                {
                    done++;
                }
            }
        }
        if (done == 8)
        {
            banner->timer = 0;
            banner->state++;
        }
        break;
    case 2:
        SpriteAffine_Update(banner->icon->oam.bits.matrixNum, gUnk_0823E018);
        if (++banner->timer == 10)
            GameState_GetGearCount(reward->room);
        if (banner->timer > 30)
        {
            SpriteAffine_Start(banner->icon->oam.bits.matrixNum, 0, 0);
            Sub_0801FBC0(screen);
            banner->state++;
        }
        break;
    case 3:
        SpriteAffine_Update(banner->icon->oam.bits.matrixNum, gUnk_0823E058);
        if (SpriteAffine_IsEnded(banner->icon->oam.bits.matrixNum))
            banner->state++;
        break;
    default:
        Sub_080066B8(banner->letters[0]->tileNum, 16);
        Sub_080066B8(banner->letters[3]->tileNum, 16);
        Sub_080066B8(banner->icon->tileNum, 16);
        SpriteMatrix_Free(banner->iconMatrix);
        for (i = 0; i < 4; i++)
            SpriteMatrix_Free(banner->letterMatrix[i]);
        for (i = 0; i < 4; i++)
            CLEAR_SPRITE(banner->letters[i]);
        CLEAR_SPRITE(banner->icon);
        Free(reward->banner);
        reward->banner = NULL;
        return TRUE;
    }
    return FALSE;
}

struct RewardBanner *Sub_0801F734(struct Room *room)
{
    s16 x, y, screenX, screenY;
    struct SpriteTemplate tpl = {8, 0, 5};
    struct RewardBanner *banner;
    u32 tile;

    banner = AllocZeroed(sizeof(struct RewardBanner));
    Sub_0801174C(room, &x, &y);
    Sub_0800DDB4(room, x, y, &screenX, &screenY);
    screenY -= 30;
    banner->iconMatrix = SpriteMatrix_AllocFrom(6, 26);
    SpriteAffine_Start(banner->iconMatrix, 0, 0);
    tile = Sub_08048684();
    Dma_RequestCopy(gUnk_08237F38, OBJ_TILE_ADDR(tile), 0x200, 0);
    Sub_08018E94(gUnk_08238138, 0x1E0, 32);
    tpl.paletteNum = 14;
    tpl.shapeSize = 2;
    banner->icon = CREATE_SPRITE(&tpl, screenX, screenY + 15, 139);
    SET_TILE(banner->icon, tile);
    banner->icon->hidden = TRUE;
    return banner;
}

bool32 Sub_0801F82C(struct Reward *reward, struct RewardScreen *screen)
{
    struct RewardBanner *banner = reward->banner;

    if (banner == NULL)
        return TRUE;

    switch (banner->state)
    {
    case 0:
        banner->icon->oam.bits.matrixNum = banner->iconMatrix;
        banner->icon->oam.bits.affineMode = 3;
        banner->icon->hidden = FALSE;
        Sprite_UpdateCenter(banner->icon);
        Sub_0806763C(reward->room, 2, 0);
        Sub_080673E0(0);
        Sub_0801FBA4(screen);
        banner->state++;
        // fallthrough
    case 1:
        SpriteAffine_Update(banner->icon->oam.bits.matrixNum, gUnk_0823E108);
        banner->timer++;
        banner->state++;
        break;
    case 2:
        SpriteAffine_Update(banner->icon->oam.bits.matrixNum, gUnk_0823E108);
        if (++banner->timer > 50)
        {
            SpriteAffine_Start(banner->icon->oam.bits.matrixNum, 0, 0);
            Sub_0801FBC0(screen);
            banner->state++;
        }
        break;
    case 3:
        SpriteAffine_Update(banner->icon->oam.bits.matrixNum, gUnk_0823E148);
        if (SpriteAffine_IsEnded(banner->icon->oam.bits.matrixNum))
            banner->state++;
        break;
    default:
        Sub_080066B8(banner->icon->tileNum, 16);
        SpriteMatrix_Free(banner->iconMatrix);
        CLEAR_SPRITE(banner->icon);
        Free(reward->banner);
        reward->banner = NULL;
        return TRUE;
    }
    return FALSE;
}

struct RewardBanner *Sub_0801F95C(struct Room *room)
{
    s16 x, y, screenX, screenY;
    struct SpriteTemplate tpl = {8, 0, 5};
    struct RewardBanner *banner;
    u32 tile;

    banner = AllocZeroed(sizeof(struct RewardBanner));
    Sub_0801174C(room, &x, &y);
    Sub_0800DDB4(room, x, y, &screenX, &screenY);
    screenY -= 30;
    banner->iconMatrix = SpriteMatrix_AllocFrom(6, 26);
    SpriteAffine_Start(banner->iconMatrix, 0, 0);
    tile = Sub_08048684();
    Dma_RequestCopy(gUnk_08238158, OBJ_TILE_ADDR(tile), 0x200, 0);
    Sub_08018E94(gUnk_08238358, 0x1E0, 32);
    tpl.paletteNum = 14;
    tpl.shapeSize = 2;
    banner->icon = CREATE_SPRITE(&tpl, screenX, screenY + 15, 139);
    SET_TILE(banner->icon, tile);
    banner->icon->hidden = TRUE;
    return banner;
}

bool32 Sub_0801FA54(struct Reward *reward, struct RewardScreen *screen)
{
    struct RewardBanner *banner = reward->banner;

    if (banner == NULL)
        return TRUE;

    switch (banner->state)
    {
    case 0:
        banner->icon->oam.bits.matrixNum = banner->iconMatrix;
        banner->icon->oam.bits.affineMode = 3;
        banner->icon->hidden = FALSE;
        Sprite_UpdateCenter(banner->icon);
        Sub_0806763C(reward->room, 2, 0);
        Sub_080673E0(0);
        Sub_0801FBA4(screen);
        banner->state++;
        // fallthrough
    case 1:
        SpriteAffine_Update(banner->icon->oam.bits.matrixNum, gUnk_0823E158);
        banner->timer++;
        banner->state++;
        break;
    case 2:
        SpriteAffine_Update(banner->icon->oam.bits.matrixNum, gUnk_0823E158);
        if (++banner->timer > 50)
        {
            SpriteAffine_Start(banner->icon->oam.bits.matrixNum, 0, 0);
            Sub_0801FBC0(screen);
            banner->state++;
        }
        break;
    case 3:
        SpriteAffine_Update(banner->icon->oam.bits.matrixNum, gUnk_0823E198);
        if (SpriteAffine_IsEnded(banner->icon->oam.bits.matrixNum))
            banner->state++;
        break;
    default:
        Sub_080066B8(banner->icon->tileNum, 16);
        SpriteMatrix_Free(banner->iconMatrix);
        CLEAR_SPRITE(banner->icon);
        Free(reward->banner);
        reward->banner = NULL;
        return TRUE;
    }
    return FALSE;
}

void Sub_0801FB84(struct RewardScreen *screen)
{
    screen->task = Task_Create((TaskFunc)Sub_0801FD80, screen, REWARD_TASK_PRIORITY);
}

void Sub_0801FBA4(struct RewardScreen *screen)
{
    screen->step = 0;
    screen->mode = 1;
}

void Sub_0801FBC0(struct RewardScreen *screen)
{
    screen->closing = TRUE;
}

bool32 Sub_0801FBD4(struct RewardScreen *screen)
{
    if (screen->finished)
        return TRUE;
    return FALSE;
}

void Sub_0801FBF4(struct Room *room, u8 *outState)
{
    struct RewardScreen *screen = AllocZeroed(sizeof(struct RewardScreen));

    screen->room = room;
    if (outState != NULL)
        *outState = 0;
    screen->outState = outState;
    Sub_080215FC(room, 0);
    Sub_0802140C(room, 0x45);
    CpuFill16(0xFF, screen->tilemap, sizeof(screen->tilemap));
    Dma_RequestFill(0, BG_CHAR_ADDR(1), 0x2000, DMA_REQUEST_32BIT);
    Bg_LoadTiles(1, gUnk_08238B78, 0x1C60, 0);
    Sub_08018E94(gUnk_0823A7D8, 0xE0, 32);
    Bg_CopyToTilemapRect(1, screen->tilemap, 0, 0, 32, 32);
    Bg_CopyTilemapBufferToVram(1);
    Bg_ShowAndSync(1);
    Sub_0801FB84(screen);
    screen->mode = 1;
    screen->standalone = TRUE;
    Task_Create((TaskFunc)Sub_0801FCD8, screen, REWARD_TASK_PRIORITY);
}

void Sub_0801FCD8(struct Task *task, struct RewardScreen *screen)
{
    if (GameState_AreTasksStopped(screen->room) == TRUE)
    {
        Free(screen);
        Task_Destroy(task);
        return;
    }

    switch (screen->openState)
    {
    case 0:
        if (++screen->openTimer > 60)
        {
            Sub_0801FBC0(screen);
            screen->openState++;
        }
        break;
    case 1:
        if (!Sub_08019B88())
        {
            if (screen->outState != NULL)
                *screen->outState = 1;
            screen->openState++;
        }
        break;
    case 2:
        if (Sub_0801FBD4(screen) == TRUE)
        {
            if (screen->outState != NULL)
                *screen->outState = 2;
            Free(screen);
            Task_Destroy(task);
        }
        break;
    }
}

void Sub_0801FD80(struct Task *task, struct RewardScreen *screen)
{
    register const RewardScreenFunc *funcs asm("r1") = gRewardScreenFuncs; // FAKEMATCH: r0/r1 swapped without it
    u32 mode = funcs[screen->mode](screen);

    if (mode == REWARD_SCREEN_END)
    {
        Task_Destroy(task);
    }
    else if (mode != REWARD_SCREEN_STAY)
    {
        screen->step = 0;
        screen->mode = mode;
    }
}

// Mode 0: the backdrop scrolls up, accelerating
u32 Sub_0801FDC8(struct RewardScreen *screen)
{
    u32 next;
    s32 wrapped;
    const u16 *src;

    switch (screen->step)
    {
    case 0:
        Sub_0800D79C(screen->room, 2, 3);
        Gfx_SetDispReg(0x50, 0);
        Sub_080215FC(screen->room, 0);
        CpuFill16(0xFF, screen->tilemap, sizeof(screen->tilemap));
        screen->x = 0;
        screen->y = 0x6000;
        Dma_RequestFill(0, BG_CHAR_ADDR(1), 0x2000, DMA_REQUEST_32BIT);
        Bg_LoadTiles(1, gUnk_08238378, 0x800, 0);
        Sub_08018E94(gUnk_0823A7D8, 0xE0, 32);
        Bg_CopyToTilemapRect(1, screen->tilemap, 0, 0, 32, 32);
        Bg_ChangeX(1, screen->x, 0);
        Bg_ChangeY(1, screen->y, 0);
        Bg_CopyTilemapBufferToVram(1);
        Bg_ShowAndSync(1);
        CpuSet(gUnk_0823A818[screen->scroll >> 11], screen->tilemap[TILEMAP_ROW(screen, 160)], 32);
        screen->speed = 0xA00;
        Sub_080191F0(0xBFFF, 2, 0, 16, 0x3A7F);
        screen->step++;
        break;
    case 1:
        screen->y += screen->speed;
        screen->scroll += screen->speed;
        screen->speed += 5;
        if (screen->speed > 0x7F8)
            screen->speed = 0x7F8;

        next = screen->scroll + 0x800;
        wrapped = screen->wrapped;
        if (wrapped == 0)
        {
            if (screen->scroll > 0xFFFF)
            {
                screen->scroll -= 0x10000;
                if (++screen->wrapCount != 0)
                    screen->wrapped++;
            }
            if (next > 0xFFFF)
            {
                next -= 0x10000;
                wrapped++;
            }
            if (screen->wrapped != 0)
                goto draw_wrapped;
            src = gUnk_0823A818[screen->scroll >> 11];
            CpuSet(src, screen->tilemap[TILEMAP_ROW(screen, 160)], 32);
        }
        else
        {
        draw_wrapped:
            if ((screen->scroll >> 8) < 0x200)
            {
                src = gUnk_0823B018[screen->scroll >> 11];
                CpuSet(src, screen->tilemap[TILEMAP_ROW(screen, 160)], 32);
            }
            else
            {
                CpuFill16(0xE000, screen->tilemap[TILEMAP_ROW(screen, 160)], 0x40);
            }
        }

        if (wrapped == 0)
        {
            src = gUnk_0823A818[next >> 11];
            CpuSet(src, screen->tilemap[TILEMAP_ROW(screen, 168)], 32);
        }
        else if ((next >> 8) < 0x200)
        {
            src = gUnk_0823B018[next >> 11];
            CpuSet(src, screen->tilemap[TILEMAP_ROW(screen, 168)], 32);
        }
        else
        {
            CpuFill16(0xE000, screen->tilemap[TILEMAP_ROW(screen, 168)], 0x40);
        }

        Bg_CopyToTilemapRect(1, screen->tilemap, 0, 0, 32, 32);
        Bg_CopyTilemapBufferToVram(1);
        Bg_ChangeY(1, screen->y, 0);
        break;
    }
    return REWARD_SCREEN_STAY;
}

// Mode 1: rays centered on the player, with a cycling palette
u32 Sub_08020108(struct RewardScreen *screen)
{
    s16 x, y, screenX, screenY;
    u8 offsetX, offsetY;
    u8 row, srcRow, srcColumn, k;
    s32 i, j, color;

    switch (screen->step)
    {
    case 0:
        Sub_08019B54(0);
        Bg_LoadTiles(1, gUnk_08238B78, 0x1C60, 0);
        CpuFill16(0xE036, screen->tilemap, sizeof(screen->tilemap));
        Sub_0801174C(screen->room, &x, &y);
        Sub_0800DDB4(screen->room, x, y, &screenX, &screenY);
        screenX -= 4;
        screenY -= 0;
        offsetX = -screenX;
        offsetY = -screenY;
        screen->x = (offsetX & 7) << 8;
        screen->y = (offsetY & 7) << 8;
        row = 0;
        srcColumn = offsetX >> 3;
        srcRow = offsetY >> 3;
        for (k = 0; k < 32; k++)
        {
            CpuSet(&gUnk_0823C018[srcRow * 64 + srcColumn], screen->tilemap[row], 32);
            row++;
            srcRow++;
        }
        Bg_CopyToTilemapRect(1, screen->tilemap, 0, 0, 32, 32);
        Sub_08018E94(gUnk_0823A7F8, 0xE0, 32);
        Bg_ChangeX(1, screen->x, 0);
        Bg_ChangeY(1, screen->y, 0);
        Bg_CopyTilemapBufferToVram(1);
        screen->step++;
        break;
    case 1:
        if (screen->closing)
        {
            Sub_08019084(-1, 0, 0, 16, 0x7FFF);
            screen->closing = FALSE;
            screen->fading = TRUE;
        }
        else if (screen->fading && !Sub_08019B88())
        {
            return 2;
        }
        if (++screen->timer == 44)
        {
            Sub_08018EDC(0, 0x100, 64);
            screen->timer++;
        }
        if (++screen->paletteTimer > 4)
        {
            screen->paletteTimer = 0;
            if (++screen->paletteStep > 3)
                screen->paletteStep = 0;
            for (i = 0, j = 2; j < 6; i++, j++)
            {
                color = i + 2;
                color += screen->paletteStep;
                if (color > 5)
                    color -= 4;
                Sub_08019D3C(&gUnk_0823A7F8[j], color + 0xE0, 2);
            }
        }
        break;
    }
    return REWARD_SCREEN_STAY;
}

// Mode 2: fade out
u32 Sub_08020338(struct RewardScreen *screen)
{
    s16 x, y;
    void *entity;

    switch (screen->step)
    {
    case 0:
        Bg_SetAttribute(1, 7, Sub_0800D79C(screen->room, 2, 3));
        Bg_ChangeX(1, 0, 0);
        Bg_ChangeY(1, 0, 0);
        Bg_FillTilemapRectRaw(1, 0xFF, 0, 0, 32, 32);
        Bg_CopyTilemapBufferToVram(1);
        if (screen->standalone == TRUE)
            Sub_080215FC(screen->room, 1);
        Sub_08020E54(0);
        Sub_080199F0(0x100, 32, 16, 0x7FFF);
        Sub_08019084(-1, -2, 16, 0, 0x7FFF);
        if (screen->standalone == FALSE)
        {
            screen->timer = 8;
            screen->step++;
        }
        else
        {
            screen->step = 4;
        }
        break;
    case 1:
        if (++screen->timer > 8)
        {
            Sub_08011728(screen->room, &x, &y);
            entity = Sub_0807E46C(gUnk_08485930, x, y - 12, 0, 0);
            Sub_0807E5CC(entity, 1);
            Sub_0807E5F8(entity, 32);
            Sub_08029E54(0x103);
            screen->timer = 16;
            screen->step++;
        }
        break;
    case 2:
        screen->timer++;
        Sub_08019D9C(0x101, 1, screen->timer, 0x1F);
        if (screen->timer > 15)
            screen->step++;
        break;
    case 3:
        screen->timer--;
        Sub_08019D9C(0x101, 1, screen->timer, 0x1F);
        if (screen->timer == 0)
            screen->step++;
        break;
    case 4:
        if (!Sub_08019B88())
            screen->step++;
        break;
    default:
        screen->finished = TRUE;
        return REWARD_SCREEN_END;
    }
    return REWARD_SCREEN_STAY;
}

bool32 Sub_08020520(void)
{
    if (gUnk_02035880 == TRUE)
        return TRUE;
    return FALSE;
}

// Draws the rays on any background
void Sub_0802053C(struct Room *room, s32 bg, s32 palette, u16 *tilemap)
{
    s16 x, y, screenX, screenY;
    u8 offsetX, offsetY;
    u8 row, srcRow, srcColumn, i;
    u16 scrollX, scrollY;
    s32 j;

    Dma_RequestFill(0, BG_CHAR_ADDR(bg), 0x2000, DMA_REQUEST_32BIT);
    Bg_LoadTiles(bg, gUnk_08238B78, 0x1C60, 0);
    CpuFill16(0xE036, tilemap, sizeof(tilemap)); // BUG: only clears 4 bytes
    Sub_0801174C(room, &x, &y);
    Sub_0800DDB4(room, x, y, &screenX, &screenY);
    screenX -= 4;
    screenY -= 0;
    offsetX = -screenX;
    offsetY = -screenY;
    scrollX = (offsetX & 7) << 8;
    scrollY = (offsetY & 7) << 8;
    asm("" : : "r"(tilemap)); // FAKEMATCH: extra reference so tilemap wins r7 over srcColumn
    row = 0;
    srcColumn = offsetX >> 3;
    srcRow = offsetY >> 3;
    for (i = 0; i < 32; i++)
    {
        CpuSet(&gUnk_0823C018[srcRow * 64 + srcColumn], &tilemap[row * 32], 32);
        row++;
        srcRow++;
    }
    for (j = 0; j < 0x400; j++)
        tilemap[j] = (tilemap[j] & 0xFFF) | (palette << 12);
    Bg_CopyToTilemapRect(bg, tilemap, 0, 0, 32, 32);
    Sub_08018E94(gUnk_0823A7F8, palette * 16, 32);
    Bg_ChangeX(bg, scrollX, 0);
    Bg_ChangeY(bg, scrollY, 0);
    Bg_CopyTilemapBufferToVram(bg);
}

// Cycles the palette of the rays drawn by Sub_0802053C
void Sub_080206A0(s32 palette, u8 *timer, u8 *step)
{
    s32 i, j, color;

    if (++*timer > 4)
    {
        *timer = 0;
        if (++*step > 3)
            *step = 0;
        for (i = 0, j = 2; j < 6; i++, j++)
        {
            color = i + 2;
            color += *step;
            if (color > 5)
                color -= 4;
            Sub_08019D3C(&gUnk_0823A7F8[j], palette * 16 + color, 2);
        }
    }
}
