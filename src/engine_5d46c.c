#include "engine_5d46c.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void Sub_08006BF4(struct SpriteObj *sprite, u32 affineMode);
extern u32 Sub_08011A50(struct GameState *gs, u32 flags);
extern const struct WarpInfo *Sub_08011FF0(u16 roomId);
extern bool32 Sub_0801211C(const struct WarpInfo *warps, const struct MapRect *rect, struct WarpInfo *out, s32 *pos);
extern void Sub_0807394C(s32 arg0, u16 paletteOffset);
extern s32 Sub_08073F30(struct GameState *gs, s32 arg1, s32 arg2, void (*callback)(struct Enemy *enemy), struct Enemy *enemy);
extern bool32 Sub_08073F5C(struct GameState *gs, const struct MapOffset *pos);
extern u16 Sub_080C38EC(u8 slot, u8 isOffset);

#define CREATE_FLASH(x, y) ((struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_0831FF38, x, y, 0))

// 0x0805D46C
void Sub_0805D46C(struct GameState *gs, s16 x, s16 y, u8 kind)
{
    struct FlashPool *pool = gUnk_02036024;
    struct FlashGroup *group = &pool->groups[pool->next];
    s32 i;

    if (group->sprites[0] != NULL)
        Sub_0805D614(group);
    group->gs = gs;
    group->kind = kind;
    if (kind == 0)
    {
        group->count = 3;
        group->sprites[0] = CREATE_FLASH(x, y - 4);
        group->sprites[1] = CREATE_FLASH(x - 4, y + 8);
        group->sprites[2] = CREATE_FLASH(x + 4, y + 4);
    }
    else
    {
        group->count = 4;
        group->sprites[0] = CREATE_FLASH(x - 8, y);
        group->sprites[1] = CREATE_FLASH(x + 4, y - 2);
        group->sprites[2] = CREATE_FLASH(x - 4, y + 10);
        group->sprites[3] = CREATE_FLASH(x + 8, y + 12);
    }
    for (i = 0; i < group->count; i++)
    {
        group->sprites[i]->useCamera = TRUE;
        SET_TILE(group->sprites[i], FLASH_TILE_NUM);
        SpriteAnim_Start(group->sprites[i], 0, 0);
        SpriteAnim_Update(group->sprites[i], gUnk_0831FFD4[0]);
        /* FAKEMATCH: both branches are the same, but one plain store allocates other registers */
        if (Sub_08048AE8(group->gs, group->sprites[i], 8, 8))
            group->sprites[i]->hidden = TRUE;
        else
            group->sprites[i]->hidden = TRUE;
    }
    if (++pool->next >= FLASH_GROUP_COUNT)
        pool->next = 0;
    group->task = Task_Create((TaskFunc)Sub_0805D7F8, group, 0x5806);
}

// 0x0805D614
void Sub_0805D614(struct FlashGroup *group)
{
    s32 i;

    for (i = 0; i < FLASH_SPRITE_COUNT; i++)
    {
        if (group->sprites[i] != NULL)
        {
            CLEAR_SPRITE(group->sprites[i]);
            group->sprites[i] = NULL;
        }
    }
    if (group->task != NULL)
    {
        Task_Destroy(group->task);
        group->task = NULL;
    }
    {
        vu32 zero = 0;
        CpuSet((void *)&zero, group, CPU_SET_SRC_FIXED | CPU_SET_32BIT | (sizeof(*group) / 4));
    }
}

// 0x0805D660
void Sub_0805D660(struct FlashGroup *group)
{
    s32 i;

    for (i = 0; i < group->count; i++)
    {
        if (Sub_08048AE8(group->gs, group->sprites[i], 8, 8))
        {
            if (group->timers[i] >= gUnk_0831FF3C[group->kind][i])
            {
                SpriteAnim_Update(group->sprites[i], gUnk_0831FFD4[0]);
                group->sprites[i]->hidden = FALSE;
            }
        }
        else
        {
            group->sprites[i]->hidden = TRUE;
        }
    }
    if (group->kind == 0)
    {
        if (group->timers[0] % 4 == 0 && group->timers[0] >= gUnk_0831FF3C[group->kind][0])
            group->sprites[0]->x--;
        if (group->timers[1] % 4 == 0 && group->timers[1] >= gUnk_0831FF3C[group->kind][1])
            group->sprites[1]->y++;
        if (group->timers[2] % 4 == 0 && group->timers[2] >= gUnk_0831FF3C[group->kind][2])
            group->sprites[2]->x++;
    }
    else
    {
        if (group->timers[0] % 4 == 0 && group->timers[0] >= gUnk_0831FF3C[group->kind][0])
            group->sprites[0]->x--;
        if (group->timers[1] % 6 == 0 && group->timers[1] >= gUnk_0831FF3C[group->kind][1])
            group->sprites[1]->x++;
        if (group->timers[2] % 6 == 0 && group->timers[2] >= gUnk_0831FF3C[group->kind][2])
            group->sprites[2]->x--;
        if (group->timers[3] % 4 == 0 && group->timers[3] >= gUnk_0831FF3C[group->kind][3])
            group->sprites[3]->x++;
    }
    for (i = 0; i < group->count; i++)
        group->timers[i]++;
    if (group->timers[group->count - 1] > 60)
        Sub_0805D614(group);
}

// 0x0805D7F8
void Sub_0805D7F8(struct Task *task, struct FlashGroup *group)
{
    if (GameState_AreTasksStopped(group->gs) == TRUE)
        return;
    if (Sub_0800B234(group->gs, 0x10) == TRUE)
        return;
    Sub_0805D660(group);
}

// 0x0805D820
void Sub_0805D820(void)
{
    gUnk_02036024 = AllocZeroed(sizeof(struct FlashPool));
}

// 0x0805D838
void Sub_0805D838(void)
{
    struct FlashPool *pool = gUnk_02036024;
    s32 i;

    if (pool != NULL)
    {
        for (i = 0; i < FLASH_GROUP_COUNT; i++)
            Sub_0805D614(&pool->groups[i]);
        Sub_080066B8(FLASH_TILE_NUM, FLASH_TILE_COUNT);
        Free(gUnk_02036024);
        gUnk_02036024 = NULL;
    }
}

// 0x0805D874
void Sub_0805D874(void)
{
    u16 tileNum = Sub_080065D0(FLASH_TILE_NUM, FLASH_TILE_COUNT, FLASH_TILE_COUNT);

    Dma_RequestCopy(gUnk_0831FBB8, OBJ_TILE_ADDR(tileNum), FLASH_TILE_COUNT * 32, 0);
}

// 0x0805D8A8
void Sub_0805D8A8(struct GameState *gs, s16 x, s16 y, u8 kind)
{
    Sub_0805D46C(gs, x, y, kind);
}

// 0x0805D8C0
void Sub_0805D8C0(void)
{
    struct FlashPool *pool = gUnk_02036024;
    s32 i, j;

    for (i = 0; i < FLASH_GROUP_COUNT; i++)
    {
        for (j = 0; j < FLASH_SPRITE_COUNT; j++)
        {
            struct SpriteObj *sprite = pool->groups[i].sprites[j];

            if (sprite != NULL)
            {
                pool->groups[i].savedX[j] = sprite->x;
                pool->groups[i].savedY[j] = pool->groups[i].sprites[j]->y;
                pool->groups[i].savedTileNums[j] = pool->groups[i].sprites[j]->tileNum;
                SpriteAnim_SaveState(sprite, &pool->groups[i].savedAnims[j]);
                CLEAR_SPRITE(pool->groups[i].sprites[j]);
            }
        }
    }
    Sub_080066B8(FLASH_TILE_NUM, FLASH_TILE_COUNT);
}

// 0x0805D95C
void Sub_0805D95C(void)
{
    struct FlashPool *pool = gUnk_02036024;
    s32 i, j;

    for (i = 0; i < FLASH_GROUP_COUNT; i++)
    {
        for (j = 0; j < FLASH_SPRITE_COUNT; j++)
        {
            if (pool->groups[i].sprites[j] != NULL)
            {
                struct SpriteObj *sprite = CREATE_FLASH(pool->groups[i].savedX[j], pool->groups[i].savedY[j]);

                pool->groups[i].sprites[j] = sprite;
                sprite->useCamera = TRUE;
                pool->groups[i].sprites[j]->hidden = TRUE;
                SET_TILE(pool->groups[i].sprites[j], pool->groups[i].savedTileNums[j]);
                SpriteAnim_RestoreState(sprite, &pool->groups[i].savedAnims[j]);
                SpriteAnim_ApplyFrame(sprite, gUnk_0831FFD4[0]);
            }
        }
    }
}

// 0x0805DA10
void Sub_0805DA10(u8 palSlot)
{
    gUnk_02036028 = AllocZeroed(sizeof(struct MenuFlashes));
    gUnk_02036028->palSlot = palSlot;
    gUnk_02036028->tileNum = Sub_080065D0(0, 0x3FF, FLASH_TILE_COUNT);
    Sprite_QueueTileCopy(gUnk_0831FBB8, OBJ_TILE_ADDR(gUnk_02036028->tileNum), FLASH_TILE_COUNT * 32);
    Sub_0807394C(0, Sub_080C38EC(gUnk_02036028->palSlot, 1));
}

// 0x0805DA74
void Sub_0805DA74(void)
{
    s32 i;
    struct SpriteObj *sprite;

    if (gUnk_02036028 == NULL)
        return;
    for (i = 0; i < MENU_FLASH_COUNT; i++)
    {
        if (Mod(Random(), 4) == 0 && gUnk_02036028->sprites[i] == NULL)
        {
            sprite = (struct SpriteObj *)Sprite_Alloc(gUnk_0831FF44[i].x, gUnk_0831FF44[i].y, 0);
            gUnk_02036028->sprites[i] = sprite;
            sprite->priority = i;
            sprite->oam.bits.shape = 0;
            sprite->oam.bits.size = 1;
            sprite->oam.bits.paletteNum = Sub_080C38EC(gUnk_02036028->palSlot, 0);
            sprite->oam.bits.priority = 3;
            SET_TILE(sprite, gUnk_02036028->tileNum);
            SpriteAnim_Start(sprite, 0, 0);
            SpriteAnim_ApplyFrame(sprite, gUnk_0831FFD4[0]);
        }
    }
}

// 0x0805DB30
void Sub_0805DB30(void)
{
    s32 i;

    if (gUnk_02036028 == NULL)
        return;
    for (i = 0; i < MENU_FLASH_COUNT; i++)
    {
        struct SpriteObj *sprite = gUnk_02036028->sprites[i];

        if (sprite != NULL)
        {
            SpriteAnim_Update(sprite, gUnk_0831FFD4[0]);
            if (sprite->anim.event == ANIM_EVENT_END)
            {
                CLEAR_SPRITE(sprite);
                gUnk_02036028->sprites[i] = NULL;
            }
        }
    }
}

// 0x0805DB80
void Sub_0805DB80(void)
{
    s32 i;

    if (gUnk_02036028 == NULL)
        return;
    for (i = 0; i < MENU_FLASH_COUNT; i++)
    {
        if (gUnk_02036028->sprites[i] != NULL)
        {
            CLEAR_SPRITE(gUnk_02036028->sprites[i]);
            gUnk_02036028->sprites[i] = NULL;
        }
    }
    Sub_080066B8(gUnk_02036028->tileNum, FLASH_TILE_COUNT);
    Free(gUnk_02036028);
    gUnk_02036028 = NULL;
}

// 0x0805DBD0
void Sub_0805DBD0(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct RoomDoor *door = ENEMY_WORK(enemy, RoomDoor);

    Sub_08012C08(&enemy->body, &enemy->pos, 8, 8);
    enemy->drillRect = enemy->hitRect = enemy->body;
    Sub_0805DCCC(enemy, door, TRUE);
}

// 0x0805DC04
void Sub_0805DC04(struct Enemy *enemy)
{
    if (enemy->param == DOOR_KIND_SHUTTER)
        return;
    if (Sub_0800B3D0(enemy->gs) == 1)
        return;
    if (Sub_0800B234(enemy->gs, 1))
        return;
    if (Sub_08073F5C(enemy->gs, &enemy->spawnPos) != TRUE)
        return;
    if (Sub_08011A50(enemy->gs, 2))
        return;
    if (Sub_080118A8(enemy->gs) == 0x20)
        return;
    Sub_08073F30(enemy->gs, 2, 1, Sub_0805DC90, enemy);
}

// 0x0805DC68
void Sub_0805DC68(struct Enemy *enemy)
{
    Sub_0801B064(ENEMY_WORK(enemy, RoomDoor)->sprite);
}

// 0x0805DC74
void Sub_0805DC74(struct Enemy *enemy)
{
    Sub_0801B064(ENEMY_WORK(enemy, RoomDoor)->sprite);
}

// 0x0805DC80
void Sub_0805DC80(struct Enemy *enemy)
{
    Sub_0805DCCC(enemy, ENEMY_WORK(enemy, RoomDoor), TRUE);
}

// 0x0805DC90
void Sub_0805DC90(struct Enemy *enemy)
{
    struct WarpInfo warp;
    s32 pos = 0;

    if (Sub_0801211C(Sub_08011FF0(GameState_GetMap(enemy->gs)), &enemy->body, &warp, &pos) == TRUE)
        Game_EnterDoor(enemy->gs, warp.id);
}

// 0x0805DCCC
void Sub_0805DCCC(struct Enemy *enemy, struct RoomDoor *door, s32 animate)
{
    u32 area = GameState_GetMapArea(enemy->gs);
    s32 map;

    if (area > 9)
        area = 1;
    door->sprite = Sub_0801AF20(enemy, 2);
    door->sprite->oam.bits.priority = Sub_0800FC5C(enemy->gs, 0);
    map = GameState_GetMap(enemy->gs);
    switch (enemy->param)
    {
    case DOOR_KIND_NORMAL:
    default:
        switch (map)
        {
        case 0x19:
        case 0x23:
            door->sprite->tiles = gUnk_08323BF8;
            door->sprite->oam.bits.paletteNum = Sub_08012810(0xA7);
            break;
        case 0x49:
            door->sprite->tiles = gUnk_08323C70;
            door->sprite->oam.bits.priority = 1;
            door->sprite->priority += 20;
            door->sprite->oam.bits.paletteNum = Sub_08012810(0x96);
            break;
        default:
            door->sprite->tiles = gUnk_08323C38[area];
            door->sprite->oam.bits.paletteNum = Sub_08012810(gUnk_08323C5C[area]);
            break;
        }
        break;
    case DOOR_KIND_VAULT:
        door->sprite->x++;
        door->sprite->tiles = gUnk_08323C70;
        door->sprite->oam.bits.paletteNum = Sub_08012810(0x96);
        door->sprite->oam.bits.priority = 2;
        if (animate == TRUE)
            SpriteAnim_Update(door->sprite, gUnk_08323DB4);
        return;
    case DOOR_KIND_2:
        door->sprite->tiles = gUnk_08323C90;
        door->sprite->oam.bits.paletteNum = Sub_08012810(0x9F);
        break;
    case DOOR_KIND_3:
        door->sprite->tiles = gUnk_08323D20[area];
        door->sprite->oam.bits.paletteNum = Sub_08012810(gUnk_08323D8C[area]);
        break;
    case DOOR_KIND_SHUTTER:
        if (map == 0x7F)
        {
            door->sprite->y -= 8;
            door->sprite->oam.bits.priority = 1;
        }
        door->sprite->tiles = gUnk_08323D20[area];
        door->sprite->oam.bits.paletteNum = Sub_08012810(gUnk_08323D8C[area]);
        if (animate == TRUE)
            SpriteAnim_Update(door->sprite, gUnk_08323DDC);
        return;
    }
    if (animate == TRUE)
        SpriteAnim_Update(door->sprite, gUnk_08323DA0);
}

// 0x0805DEA8
struct Enemy *Sub_0805DEA8(s32 typeId, const struct MapOffset *pos)
{
    s32 searchPos = 0;
    struct Enemy *enemy;

    do
    {
        enemy = Sub_0801BC0C(&searchPos, typeId);
        if (enemy == NULL)
            return NULL;
    } while (enemy->spawnPos.x != pos->x || enemy->spawnPos.y != pos->y);
    return enemy;
}

// 0x0805DED8
s32 Sub_0805DED8(struct Enemy *enemy, s32 action)
{
    struct RoomDoor *door = ENEMY_WORK(enemy, RoomDoor);
    bool32 done = FALSE;

    if (action == DOOR_ACTION_OPEN)
    {
        SpriteAnim_Update(door->sprite, gUnk_08323DA0);
        if (door->sprite->anim.event == ANIM_EVENT_END)
            done = TRUE;
    }
    else if (action == DOOR_ACTION_CLOSE)
    {
        if (enemy->param == DOOR_KIND_SHUTTER)
        {
            done = Sub_0805DFF4(enemy, door);
        }
        else
        {
            SpriteAnim_Update(door->sprite, gUnk_08323DB4);
            if (door->sprite->anim.event == ANIM_EVENT_END)
                done = TRUE;
        }
    }
    else if (action == DOOR_ACTION_RESET)
    {
        SpriteAnim_Start(door->sprite, 0, 0);
        SpriteAnim_Update(door->sprite, gUnk_08323DA0);
        done = TRUE;
    }
    else
    {
        return TRUE;
    }
    if (done == TRUE)
        SpriteAnim_Start(door->sprite, 0, 0);
    else
        return FALSE;
    return TRUE;
}

// 0x0805DF60
s32 Sub_0805DF60(s32 doorType)
{
    /* FAKEMATCH: every type gives the same result, but the frame setup needs the redundant case */
    switch (doorType)
    {
    case DOOR_KIND_SHUTTER:
        return ENEMY_TYPE_DOOR;
    default:
        return ENEMY_TYPE_DOOR;
    }
}

// 0x0805DF68
bool32 Sub_0805DF68(struct Enemy *enemy, u8 *step)
{
    struct RoomDoor *door = ENEMY_WORK(enemy, RoomDoor);

    switch (*step)
    {
    case 0:
        Sub_08006BF4(door->sprite, 3);
        (*step)++;
    case 1:
        door->sprite->offsetY ^= 6;
        SpriteAffine_Update(door->sprite->oam.bits.matrixNum, gUnk_08323DE4);
        if (SpriteAffine_IsEnded(door->sprite->oam.bits.matrixNum))
            (*step)++;
        break;
    case 2:
        Sprite_DisableAffine(door->sprite);
        door->sprite->offsetX = 0;
        door->sprite->offsetY = 0;
        (*step)++;
    default:
        return TRUE;
    }
    return FALSE;
}

// 0x0805DFF4
bool32 Sub_0805DFF4(struct Enemy *enemy, struct RoomDoor *door)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        SpriteAnim_Update(door->sprite, gUnk_08323DB4);
        if (door->sprite->anim.event == ANIM_EVENT_END)
            ENEMY_STEP(enemy)++;
        break;
    case 1:
        Sub_0805E1A0(enemy, door);
        ENEMY_STEP(enemy)++;
    case 2:
        door->locks[0]->hidden = FALSE;
        SpriteAffine_Update(door->locks[0]->oam.bits.matrixNum, gUnk_08323DFC);
        if (!SpriteAffine_IsEnded(door->locks[0]->oam.bits.matrixNum))
            break;
        Sub_08029E54(0x11C);
        ENEMY_STEP(enemy)++;
    case 3:
        door->bolt->hidden = FALSE;
        SpriteAffine_Update(door->bolt->oam.bits.matrixNum, gUnk_08323E3C);
        if (SpriteAffine_IsEnded(door->bolt->oam.bits.matrixNum))
            ENEMY_STEP(enemy)++;
        break;
    case 4:
        door->bolt->hidden = TRUE;
        SpriteAffine_Start(door->bolt->oam.bits.matrixNum, 0, 0);
        ENEMY_STEP(enemy)++;
    case 5:
        door->locks[1]->hidden = FALSE;
        SpriteAffine_Update(door->locks[1]->oam.bits.matrixNum, gUnk_08323E1C);
        if (!SpriteAffine_IsEnded(door->locks[1]->oam.bits.matrixNum))
            break;
        Sub_08029E54(0x11C);
        ENEMY_STEP(enemy)++;
    case 6:
        door->bolt->hidden = FALSE;
        SpriteAffine_Update(door->bolt->oam.bits.matrixNum, gUnk_08323E54);
        if (SpriteAffine_IsEnded(door->bolt->oam.bits.matrixNum))
            ENEMY_STEP(enemy)++;
        break;
    case 7:
        door->bolt->hidden = TRUE;
        ENEMY_STEP(enemy)++;
        break;
    default:
        SpriteAnim_Start(door->sprite, 0, 0);
        SpriteAnim_Update(door->sprite, gUnk_08323DDC);
        Sub_0805E2C0(enemy, door);
        return TRUE;
    }
    return FALSE;
}

// 0x0805E1A0
void Sub_0805E1A0(struct Enemy *enemy, struct RoomDoor *door)
{
    s32 area = GameState_GetMapArea(enemy->gs);
    s32 i;

    for (i = 0; i < 2; i++)
    {
        door->locks[i] = Sub_0801AF20(enemy, 2);
        door->locks[i]->x = door->sprite->x;
        door->locks[i]->y = door->sprite->y;
        door->locks[i]->tiles = gUnk_08323D44[area];
        door->locks[i]->priority = door->sprite->priority - (i + 1);
        door->locks[i]->oam.bits.paletteNum = door->sprite->oam.bits.paletteNum;
        door->locks[i]->hidden = TRUE;
        SpriteAnim_Start(door->locks[i], 0, 0);
        SpriteAnim_Update(door->locks[i], gUnk_08235ED0);
        Sub_08006BF4(door->locks[i], 3);
    }
    door->locks[1]->x--;
    door->bolt = Sub_0801AF20(enemy, 2);
    door->bolt->x = door->sprite->x;
    door->bolt->y = door->sprite->y;
    door->bolt->tiles = gUnk_08323D68[area];
    door->bolt->priority = door->sprite->priority - 3;
    door->bolt->oam.bits.paletteNum = door->sprite->oam.bits.paletteNum;
    door->bolt->hidden = TRUE;
    SpriteAnim_Start(door->bolt, 0, 0);
    SpriteAnim_Update(door->bolt, gUnk_08235ED0);
    Sub_08006BF4(door->bolt, 3);
}

// 0x0805E2C0
void Sub_0805E2C0(struct Enemy *enemy, struct RoomDoor *door)
{
    s32 i;

    for (i = 0; i < 2; i++)
    {
        SpriteMatrix_Free(door->locks[i]->oam.bits.matrixNum);
        Sub_0801B064(door->locks[i]);
    }
    SpriteMatrix_Free(door->bolt->oam.bits.matrixNum);
    Sub_0801B064(door->bolt);
}

// 0x0805E300
s32 Sub_0805E300(struct Enemy *enemy)
{
    const struct SpriteFrameTiles *tiles = ENEMY_WORK(enemy, RoomDoor)->sprite->tiles;

    if (tiles == gUnk_08323BD8)
        return 0;
    if (tiles == gUnk_08323BF8)
        return 1;
    if (tiles == gUnk_08323C18)
        return 2;
    if (tiles == gUnk_08323CB0)
        return 3;
    if (tiles == gUnk_08323CE8)
        return 4;
    if (tiles == gUnk_08323C70)
        return 5;
    if (tiles == gUnk_08323C90)
        return 6;
    return 0;
}

// 0x0805E378
s32 Sub_0805E378(struct Enemy *enemy)
{
    s32 look = Sub_0805E300(enemy);
    s32 song = 0xDA;

    switch (look)
    {
    case 1:
        song = 0x36;
        break;
    case 2:
        song = 0xD7;
        break;
    case 4:
        song = 0x35;
        break;
    case 0:
    case 3:
    case 5:
    case 6:
        song = 0xDA;
        break;
    }
    Sub_08029E54(0xBB);
    return song;
}

// 0x0805E3CC
s32 Sub_0805E3CC(struct Enemy *enemy)
{
    s32 look = Sub_0805E300(enemy);
    s32 song = 0xDB;

    switch (look)
    {
    case 1:
        song = 0x37;
        break;
    case 2:
        song = 0xD8;
        break;
    case 4:
        song = 0x27;
        break;
    case 0:
    case 3:
    case 5:
    case 6:
        song = 0xDB;
        break;
    }
    Sub_08029E54(0xBB);
    return song;
}
