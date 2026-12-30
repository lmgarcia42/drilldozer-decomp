#include "engine_821b0.h"

#define BG_TILE_ADDR(tile) ((void *)(0x06000000 + (tile) * 32))

#define SOUND_PUT_DOWN 236

#define LOCK_CARRY 0x59
#define LOCK_DOOR  0x4B

#define DOOR_DONE 100

// Whole position as one word
#define POS_WORD(pos) (*(s32 *)&(pos))

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern bool32 Sub_0800B234(struct GameState *gs, u32 mask);
extern void Sub_0800B380(struct GameState *gs, u32 value);
extern void Sub_0800ECC8(struct GameState *gs, s32 x, s32 y, u32 arg3, u32 arg4);
extern void Sub_0800F950(struct GameState *gs, u16 tile);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);      // Player position
extern u32 Sub_080124B0(struct GameState *gs, u32 type, s32 *pos);          // Find a room object
extern u32 Sub_08016558(struct GameState *gs, s32 x, s32 y, s32 linked);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08019DC8(u32 mask, u32 level, u32 color);                   // Fade palettes
extern u8 Sub_080213D4(struct GameState *gs);                               // Is the player's animation over
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern s32 Sub_080304C8(struct GameState *gs);                              // Direction the player faces
extern void Sub_08048618(struct MapRect *out, const struct MapOffset *pos, const struct MapRect *rect);
extern bool32 Sub_08073F30(struct GameState *gs, s32 keys, s32 kind, EnemyFunc callback, struct Enemy *enemy); // Button prompt
extern void Sub_080832A8(struct GameState *gs, struct Enemy *block, u32 arg2);
extern struct Enemy *Sub_080832D0(struct GameState *gs);                    // The carried block
extern s32 Sub_08083320(struct GameState *gs);

// ---------------------------------------------------------------- Carried blocks

// 0x080821B0
void Sub_080821B0(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct CarriedBlock *work = ENEMY_WORK(enemy, CarriedBlock);
    struct EnemySpawn socket;
    s32 pos = 0;
    u32 type = spawn->param & 0xFF;
    u32 flag = spawn->param >> 8;

    work->block.type = type;
    work->dropDirection = -1;
    if (type == 13)
        work->block.flips |= BLOCK_FLIP_X;
    if (GameFlag_Get(enemy->gs, flag) == TRUE)
    {
        u32 index = Sub_08012310(enemy->gs, ENEMY_TYPE_BLOCK_SOCKET, &pos, flag, 1);

        if (index == ENEMY_INDEX_NONE)
        {
            Sub_080828EC(enemy, enemy->spawnPos.x, enemy->spawnPos.y, &enemy->pos);
        }
        else
        {
            Sub_08012710(enemy->gs, index, &socket);
            Sub_080828EC(enemy, socket.x, socket.y, &enemy->pos);
        }
    }
    else
    {
        Sub_080828EC(enemy, enemy->spawnPos.x, enemy->spawnPos.y, &enemy->pos);
    }
    Sub_080824D0(enemy, &work->block);
    Sub_08044198(enemy, &work->block, type);
    Sub_080440B0(enemy, &work->block);
    Sub_080442B4(enemy, &work->block);
}

// 0x08082264
void Sub_08082264(struct Enemy *enemy)
{
    struct CarriedBlock *work = ENEMY_WORK(enemy, CarriedBlock);
    struct MapOffset pos;
    struct MapRect player;
    u32 flag = enemy->param >> 8;

    if (GameFlag_Get(enemy->gs, flag) == TRUE)
    {
        Sub_080442B4(enemy, &work->block);
        return;
    }
    if (work->dropDirection != -1)
    {
        Sub_08082B80(enemy->gs);
        enemy->direction = work->dropDirection;
        work->dropDirection = -1;
        work->dropped = TRUE;
    }
    if (work->dropped == TRUE)
    {
        if (Sub_08082824(enemy, enemy->direction) == TRUE)
        {
            Sub_0801B1C4(enemy);
            return;
        }
    }
    else
    {
        struct Enemy *carried = Sub_08082B1C(enemy->gs);

        if (work->carried == TRUE)
        {
            s32 height;

            Sub_080117BC(enemy->gs, &pos);
            enemy->pos.x = pos.x;
            height = Sub_080824BC(enemy);
            enemy->pos.y = pos.y - (height + 31) + Sub_08083320(enemy->gs);
        }
        else if (carried == NULL)
        {
            Sub_0802E57C(enemy->gs, &player);
            if (Sub_08012D78(&enemy->hitRect, &player) == TRUE)
                Sub_08073F30(enemy->gs, 2, 1, Sub_080823A4, enemy);
        }
    }
    Sub_080442B4(enemy, &work->block);
    Sub_080824D0(enemy, &work->block);
}

// 0x08082354
void Sub_08082354(struct Enemy *enemy)
{
    Sub_08044290(&ENEMY_WORK(enemy, CarriedBlock)->block);
}

// 0x08082360
void Sub_08082360(struct Enemy *enemy)
{
    Sub_08082354(enemy);
}

// 0x0808236C
void Sub_0808236C(struct Enemy *enemy)
{
    struct CarriedBlock *work = ENEMY_WORK(enemy, CarriedBlock);

    Sub_08044198(enemy, &work->block, work->block.type);
    Sub_080440B0(enemy, &work->block);
    Sub_080442B4(enemy, &work->block);
    if (work->carried == TRUE)
        Sub_080444BC(&work->block, 126, 1);
}

// 0x080823A4
void Sub_080823A4(struct Enemy *enemy)
{
    Sub_08017780(enemy->gs);
    GameState_InitLockFlags(enemy->gs, LOCK_CARRY);
    Task_Create((TaskFunc)Sub_080823D0, enemy, 0x1801);
}

// 0x080823D0
void Sub_080823D0(struct Task *task, struct Enemy *enemy)
{
    struct CarriedBlock *work = ENEMY_WORK(enemy, CarriedBlock);
    s32 anim;
    u32 animDone;
    bool32 done;

    switch (work->step)
    {
    case 0:
        work->socket = Sub_08082910(enemy, work);
        if (Sub_080304C8(enemy->gs) == 2)
            anim = 0x67;
        else
            anim = 0x68;
        Sub_0802140C(enemy->gs, anim);
        work->step++;
        // fallthrough
    case 1:
        animDone = Sub_080213D4(enemy->gs);
        if (animDone == TRUE)
            work->step++;
        break;
    case 2:
        if (Sub_080304C8(enemy->gs) == 2)
            anim = 0x69;
        else
            anim = 0x6A;
        Sub_08029E54(SOUND_PUT_DOWN);
        Sub_0802140C(enemy->gs, anim);
        work->step++;
        // fallthrough
    case 3:
        animDone = Sub_080213D4(enemy->gs);
        done = Sub_08082538(enemy);
        if (animDone == TRUE && done == TRUE)
        {
            ENEMY_STEP(enemy) = 0;
            work->step++;
        }
        break;
    default:
        if (work->socket != NULL)
            ENEMY_WORK(work->socket, BlockSocket)->filled = FALSE;
        work->step = 0;
        work->carried = TRUE;
        Sub_08082B5C(enemy->gs, enemy, &work->dropDirection);
        GameState_ClearLockFlags(enemy->gs, LOCK_CARRY);
        Task_Destroy(task);
        break;
    }
}

// 0x080824BC
s32 Sub_080824BC(struct Enemy *enemy)
{
    struct CarriedBlock *work = ENEMY_WORK(enemy, CarriedBlock);

    return Sub_080444A4(work->block.type)->bottom;
}

// 0x080824D0
void Sub_080824D0(struct Enemy *enemy, struct DrillBlock *block)
{
    const struct DrillBlockType *type = Sub_080444A4(block->type);

    Sub_08012B84(&enemy->body, enemy->pos.x + type->left, enemy->pos.y + type->top, enemy->pos.x + type->right, enemy->pos.y + type->bottom);
    enemy->drillRect = enemy->body;
    Sub_08048618(&enemy->hitRect, &enemy->pos, &gUnk_08392518);
}

// 0x08082538
bool32 Sub_08082538(struct Enemy *enemy)
{
    struct CarriedBlock *work = ENEMY_WORK(enemy, CarriedBlock);
    struct MapOffset pos;
    const struct MapOffset *player;
    s32 distance;
    s32 height;

    Sub_080117BC(enemy->gs, &pos);
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        distance = pos.x - enemy->pos.x;
        if (distance < 0)
            distance = -distance;
        enemy->speed.x.fixed = ((u32)distance << 16) / 10;
        enemy->fixedPos.x.fixed = 0;
        enemy->fixedPos.x.part.pixel = enemy->pos.x;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (++ENEMY_COUNT2(enemy) <= 1)
            break;
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 2:
        if (pos.x > enemy->pos.x)
            enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
        else
            enemy->fixedPos.x.fixed -= enemy->speed.x.fixed;
        enemy->pos.x = enemy->fixedPos.x.part.pixel;
        enemy->pos.y += gUnk_08392544[ENEMY_COUNT2(enemy)];
        if (++ENEMY_COUNT2(enemy) <= 9)
            break;
        enemy->pos.x = pos.x;
        enemy->spawnPos = pos;
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_STEP(enemy)++;
        break;
    case 3:
        height = Sub_080824BC(enemy);
        player = &pos;
        height += 31;
        enemy->pos.y = player->y - height;
        Sub_080444BC(&work->block, 126, 1);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 4:
        if (++ENEMY_COUNT2(enemy) <= 6)
            break;
        ENEMY_COUNT2(enemy) = 0;
        enemy->pos.y += 2;
        ENEMY_STEP(enemy)++;
        break;
    case 5:
        if (++ENEMY_COUNT2(enemy) <= 2)
            break;
        ENEMY_COUNT2(enemy) = 0;
        enemy->pos.y -= 2;
        ENEMY_STEP(enemy)++;
        break;
    case 6:
        Sub_080442B4(enemy, &work->block);
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_STEP(enemy)++;
        // fallthrough
    default:
        return TRUE;
    }
    Sub_080442B4(enemy, &work->block);
    return FALSE;
}

// 0x080826C8
bool32 Sub_080826C8(struct Enemy *enemy, const struct MapOffset *target)
{
    struct CarriedBlock *work = ENEMY_WORK(enemy, CarriedBlock);
    struct MapOffset pos;
    s32 distance;

    Sub_080828EC(enemy, target->x, target->y, &pos);
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        distance = pos.x - enemy->pos.x;
        if (distance < 0)
            distance = -distance;
        enemy->speed.x.fixed = ((u32)distance << 16) / 10;
        enemy->fixedPos.x.fixed = 0;
        enemy->fixedPos.x.part.pixel = enemy->pos.x;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (++ENEMY_COUNT2(enemy) <= 3)
            break;
        Sub_08029E54(SOUND_PUT_DOWN);
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 2:
        if (pos.x > enemy->pos.x)
            enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
        else
            enemy->fixedPos.x.fixed -= enemy->speed.x.fixed;
        enemy->pos.x = enemy->fixedPos.x.part.pixel;
        enemy->pos.y += gUnk_08392550[ENEMY_COUNT2(enemy)];
        if (enemy->pos.y > pos.y)
            enemy->pos.y = pos.y;
        if (ENEMY_COUNT2(enemy) == 5)
            Sub_080444BC(&work->block, 0, 0);
        if (++ENEMY_COUNT2(enemy) <= 9)
            break;
        enemy->pos.x = pos.x;
        enemy->pos.y = pos.y;
        enemy->spawnPos = *target;
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_STEP(enemy)++;
        break;
    case 3:
        ENEMY_COUNT2(enemy) = 0;
        Sub_080444BC(&work->block, 0, 0);
        Sub_080442B4(enemy, &work->block);
        ENEMY_STEP(enemy)++;
        // fallthrough
    default:
        return TRUE;
    }
    Sub_080442B4(enemy, &work->block);
    return FALSE;
}

// 0x08082824
bool32 Sub_08082824(struct Enemy *enemy, s32 direction)
{
    struct CarriedBlock *work = ENEMY_WORK(enemy, CarriedBlock);
    s32 i;
    s32 affineMode;

    enemy->direction = direction;
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0801CD90(enemy, &gUnk_08392528, &work->bounces, 2);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (Sub_0801CCF0(enemy, &gUnk_08392528, &work->bounces, 1) == TRUE)
            ENEMY_STEP(enemy)++;
        break;
    case 2:
        ENEMY_COUNT2(enemy)++;
        affineMode = (ENEMY_COUNT2(enemy) & 1) ? 2 : 0;
        for (i = 0; i < work->block.spriteCount; i++)
            work->block.sprites[i]->oam.bits.affineMode = affineMode;
        if (ENEMY_COUNT2(enemy) > 20)
            ENEMY_STEP(enemy)++;
        break;
    default:
        return TRUE;
    }
    return FALSE;
}

// 0x080828EC
void Sub_080828EC(struct Enemy *enemy, s32 x, s32 y, struct MapOffset *out)
{
    struct CarriedBlock *work = ENEMY_WORK(enemy, CarriedBlock);
    const struct DrillBlockType *type = Sub_080444A4(work->block.type);

    out->x = x;
    out->y = y - type->bottom;
}

// 0x08082910
struct Enemy *Sub_08082910(struct Enemy *enemy, struct CarriedBlock *work)
{
    s32 pos = 0;
    struct Enemy *socket;

    do
    {
        socket = Sub_0801BC0C(&pos, ENEMY_TYPE_BLOCK_SOCKET);
        if (socket == NULL)
            return NULL;
    } while (POS_WORD(socket->pos) != POS_WORD(enemy->spawnPos));
    return socket;
}

// ---------------------------------------------------------------- Sockets

// 0x08082940
void Sub_08082940(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BlockSocket *work = ENEMY_WORK(enemy, BlockSocket);
    u32 flag = spawn->param >> 8;

    if (GameFlag_Get(enemy->gs, flag) == TRUE)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    Sub_08048618(&enemy->body, &enemy->pos, &gUnk_08392520);
    ENEMY_SYNC_RECTS(enemy);
    work->filled = Sub_08082AE4(enemy);
}

// 0x08082998
void Sub_08082998(struct Enemy *enemy)
{
    struct BlockSocket *work = ENEMY_WORK(enemy, BlockSocket);
    struct MapRect player;

    if (Sub_08082B1C(enemy->gs) != NULL && !work->filled)
    {
        Sub_0802E57C(enemy->gs, &player);
        if (Sub_08012D78(&enemy->hitRect, &player) == TRUE)
            Sub_08073F30(enemy->gs, 2, 1, Sub_080829F4, enemy);
    }
}

// 0x080829E8
void Sub_080829E8(struct Enemy *enemy)
{
}

// 0x080829EC
void Sub_080829EC(struct Enemy *enemy)
{
}

// 0x080829F0
void Sub_080829F0(struct Enemy *enemy)
{
}

// 0x080829F4
void Sub_080829F4(struct Enemy *enemy)
{
    GameState_InitLockFlags(enemy->gs, LOCK_CARRY);
    Task_Create((TaskFunc)Sub_08082A18, enemy, 0x1801);
}

// 0x08082A18
void Sub_08082A18(struct Task *task, struct Enemy *enemy)
{
    struct BlockSocket *work = ENEMY_WORK(enemy, BlockSocket);
    struct Enemy *block;
    s32 anim;
    bool32 done;
    u32 blockFlag;
    u32 flag;

    switch (work->step)
    {
    case 0:
        if (Sub_080304C8(enemy->gs) == 2)
            anim = 0x6F;
        else
            anim = 0x70;
        Sub_0802140C(enemy->gs, anim);
        work->step++;
        // fallthrough
    case 1:
        block = Sub_08082B1C(enemy->gs);
        done = Sub_080826C8(block, &enemy->spawnPos);
        if (Sub_080213D4(enemy->gs) == TRUE && done == TRUE)
        {
            ENEMY_STEP(block) = 0;
            work->step++;
        }
        break;
    case 2:
        work->step = 0;
        block = Sub_08082B1C(enemy->gs);
        ENEMY_WORK(block, CarriedBlock)->carried = FALSE;
        Sub_08082B80(enemy->gs);
        work->filled = TRUE;
        blockFlag = block->param >> 8;
        flag = enemy->param >> 8;
        if (flag != 0 && flag == blockFlag)
            GameFlag_Set(enemy->gs, flag);
        else
            Sub_08029E54(263);
        GameState_ClearLockFlags(enemy->gs, LOCK_CARRY);
        Task_Destroy(task);
        break;
    }
}

// 0x08082AE4
bool32 Sub_08082AE4(struct Enemy *enemy)
{
    s32 pos = 0;
    struct Enemy *block;

    do
    {
        block = Sub_0801BC0C(&pos, ENEMY_TYPE_CARRIED_BLOCK);
        if (block == NULL)
            return FALSE;
    } while (ENEMY_WORK(block, CarriedBlock)->carried || POS_WORD(block->spawnPos) != POS_WORD(enemy->pos));
    return TRUE;
}

static inline bool32 IsEnemyActive(struct Enemy *enemy)
{
    bool8 active = enemy->gs != NULL;

    return active;
}

// 0x08082B1C
struct Enemy *Sub_08082B1C(struct GameState *gs)
{
    if (Sub_080118A8(gs) == 25)
    {
        struct Enemy *block = Sub_080832D0(gs);

        if (IsEnemyActive(block) && block->typeId == ENEMY_TYPE_CARRIED_BLOCK
         && ENEMY_WORK(block, CarriedBlock)->carried == TRUE)
            return block;
    }
    return NULL;
}

// 0x08082B5C
bool32 Sub_08082B5C(struct GameState *gs, struct Enemy *enemy, s8 *dropDirection)
{
    if (Sub_08082B1C(gs) != NULL)
        return FALSE;
    Sub_080832A8(enemy->gs, enemy, 0);
    return TRUE;
}

// 0x08082B80
void Sub_08082B80(struct GameState *gs)
{
    Sub_0802FF64(gs, 0);
}

// 0x08082B8C
bool32 Sub_08082B8C(struct GameState *gs, s32 direction)
{
    struct Enemy *block = Sub_080832D0(gs);

    if (IsEnemyActive(block) && block->typeId == ENEMY_TYPE_CARRIED_BLOCK
     && ENEMY_WORK(block, CarriedBlock)->carried == TRUE)
    {
        ENEMY_WORK(block, CarriedBlock)->dropDirection = direction;
        return TRUE;
    }
    return FALSE;
}

// 0x08082BC4
bool32 Sub_08082BC4(struct GameState *gs)
{
    struct Enemy *block = Sub_08082B1C(gs);

    if (block == NULL)
        return FALSE;
    ENEMY_WAIT(block) = Sub_080304C8(gs);
    Task_Create(Sub_08082BFC, block, 0x5806);
    return TRUE;
}

// 0x08082BFC
void Sub_08082BFC(struct Task *task, void *data)
{
    struct Enemy *enemy = data;
    struct CarriedBlock *work = ENEMY_WORK(enemy, CarriedBlock);

    if (GameState_AreTasksStopped(enemy->gs) == TRUE)
    {
        Task_Destroy(task);
        return;
    }
    if (Sub_08082824(enemy, ENEMY_WAIT(enemy)) == TRUE)
    {
        Task_Destroy(task);
        return;
    }
    Sub_080442B4(enemy, &work->block);
    Sub_080824D0(enemy, &work->block);
}

// ---------------------------------------------------------------- Door

// Are all carried blocks of the room in their sockets?
// 0x08082C40
bool32 Sub_08082C40(struct GameState *gs)
{
    struct EnemySpawn block;
    s32 pos = 0;
    u32 index;

    do
    {
        index = Sub_080124B0(gs, ENEMY_TYPE_CARRIED_BLOCK, &pos);
        if (index == ENEMY_INDEX_NONE)
            return TRUE;
        Sub_08012710(gs, index, &block);
    } while (block.param >> 8 == 0 || GameFlag_Get(gs, block.param >> 8));
    return FALSE;
}

// 0x08082C88
void Sub_08082C88(struct Enemy *enemy)
{
    if (Sub_08082C40(enemy->gs) == TRUE)
    {
        Sub_08082D34(enemy, 2);
        ENEMY_PHASE(enemy) = DOOR_DONE;
    }
}

// 0x08082CAC
void Sub_08082CAC(struct Enemy *enemy)
{
    struct SocketDoor *work = ENEMY_WORK(enemy, SocketDoor);

    switch (ENEMY_PHASE(enemy))
    {
    case 0:
        if (Sub_08082C40(enemy->gs) == TRUE)
        {
            Sub_0800B380(enemy->gs, 1);
            ENEMY_PHASE(enemy)++;
        }
        break;
    case 1:
        Task_Create(Sub_08082D74, enemy, 0x1801);
        work->dissolving = TRUE;
        ENEMY_PHASE(enemy)++;
        break;
    case 2:
        ENEMY_PHASE(enemy) = DOOR_DONE;
        break;
    }
}

// 0x08082D0C
void Sub_08082D0C(struct Enemy *enemy)
{
    struct SocketDoor *work = ENEMY_WORK(enemy, SocketDoor);

    if (Sub_08082C40(enemy->gs) == TRUE && !work->dissolving)
        Sub_08082D34(enemy, 2);
}

// 0x08082D34
void Sub_08082D34(struct Enemy *enemy, s32 mode)
{
    if (mode == 0 || mode == 2)
        Sub_0800ECC8(enemy->gs, enemy->pos.x - 8, enemy->pos.y - 8, 1, 0);
    if (mode == 1 || mode == 2)
        Sub_0800F950(enemy->gs, enemy->param);
}

// 0x08082D74
void Sub_08082D74(struct Task *task, void *data)
{
    struct Enemy *enemy = data;
    u8 buffer[32];
    s32 i, j, n;
    u32 tile;
    struct SocketDoor *work = ENEMY_WORK(enemy, SocketDoor);

    if (GameState_AreTasksStopped(enemy->gs) == TRUE)
    {
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(enemy->gs, 32) == TRUE)
        return;
    switch (work->step)
    {
    case 0:
        if (++work->timer == 0)
            break;
        Sub_0800B380(enemy->gs, 0);
        GameState_SetLockFlags(enemy->gs, LOCK_DOOR);
        work->paletteNum = Sub_08016558(enemy->gs, enemy->pos.x, enemy->pos.y, 1);
        if (enemy->param != 0)
        {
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
            work->pattern = Random() % gUnk_08240748;
        }
        Sub_08029E54(187);
        Sub_08029E54(262);
        work->timer = 0;
        work->step++;
        break;
    case 1:
        if (++work->timer <= 25)
            break;
        Sub_08029E54(218);
        work->timer = 100;
        work->step++;
        break;
    case 2:
        if (++work->timer == 0)
            break;
        work->fade++;
        Sub_08019DC8(1 << work->paletteNum, work->fade, 0);
        work->timer = 0;
        if (work->fade <= 15)
            break;
        Sub_08082D34(enemy, 0);
        if (enemy->param == 0)
            work->step = DOOR_DONE;
        else
            work->step++;
        break;
    case 3:
        if (++work->timer <= 14)
            break;
        Sub_08029E54(211);
        work->timer = 0;
        work->step++;
        // fallthrough
    case 4:
        if (++work->timer == 0)
            break;
        for (i = gDissolvePatterns[work->pattern][work->frame].top; i < gDissolvePatterns[work->pattern][work->frame].bottom; i++)
        {
            for (j = gDissolvePatterns[work->pattern][work->frame].left; j < gDissolvePatterns[work->pattern][work->frame].right; j++)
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
        work->frame++;
        work->timer = 0;
        if (work->frame >= gUnk_08240748)
            work->step++;
        break;
    default:
        work->dissolving = FALSE;
        Sub_08082D34(enemy, 2);
        GameState_ClearLockFlags(enemy->gs, LOCK_DOOR);
        Task_Destroy(task);
        break;
    }
}
