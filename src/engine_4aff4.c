#include "engine_4aff4.h"
#include "engine_4804c.h"

#define ROOM_OBJECT_ANY_PART 0

#define LOCK_ALL 3

#define MUSIC_LAUNCHER_FIGHT 340

#define GAME_FLAG_LAUNCHER_BEATEN 110

#define CpuFill32(value, dest, size)                                                    \
{                                                                                       \
    vu32 tmp = (value);                                                                 \
    CpuSet((void *)&tmp, dest, CPU_SET_SRC_FIXED | CPU_SET_32BIT | ((size) / 4));       \
}

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern s32 GameState_AreTasksStopped(struct GameState *gs);
extern void Sub_0800B254(struct GameState *gs, u32 mask);                           // Set lock flags
extern void Sub_0800B260(struct GameState *gs, u32 mask);                           // Clear lock flags
extern u32 Sub_0800C1E8(struct GameState *gs);                                      // Room id
extern void Sub_0800FCD8(struct GameState *gs, struct MapRect *out);                // Room area
extern bool32 Sub_0800FDE4(struct GameState *gs);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);              // Player position
extern s32 Sub_0807628C(struct GameState *gs);                                      // Room music

// --------------------------------------------------------- Status bar icon

// 0x0804AFF4
void Sub_0804AFF4(void)
{
    gUnk_02036008 = AllocZeroed(sizeof(struct StatusIcon));
}

// 0x0804B00C
void Sub_0804B00C(void)
{
    struct StatusIcon *icon = gUnk_02036008;

    if (icon != NULL)
    {
        Sub_080066B8(STATUS_ICON_TILE, STATUS_ICON_TILE_COUNT);
        CLEAR_SPRITE(icon->sprite);
        Task_Destroy(icon->task);
        Free(gUnk_02036008);
        gUnk_02036008 = NULL;
    }
}

// 0x0804B044
void Sub_0804B044(void)
{
    CLEAR_SPRITE(gUnk_02036008->sprite);
    Sub_080066B8(STATUS_ICON_TILE, STATUS_ICON_TILE_COUNT);
    Task_Destroy(gUnk_02036008->task);
}

// 0x0804B070
// Creates the icon again, keeping its offset.
void Sub_0804B070(struct GameState *gs)
{
    struct MapOffset offset = gUnk_02036008->offset;

    Sub_0804B0A8(gs);
    gUnk_02036008->sprite->offsetX = offset.x;
    gUnk_02036008->sprite->offsetY = offset.y;
    gUnk_02036008->offset = offset;
}

// 0x0804B094
void Sub_0804B094(void)
{
    Sub_080065D0(STATUS_ICON_TILE, STATUS_ICON_TILE_COUNT, STATUS_ICON_TILE_COUNT);
}

// 0x0804B0A8
void Sub_0804B0A8(struct GameState *gs)
{
    struct StatusIcon *icon = gUnk_02036008;

    CpuFill32(0, icon, sizeof(*icon));
    icon->gs = gs;
    icon->sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_082EBFA0, 82, 10, 25);
    SET_TILE(icon->sprite, STATUS_ICON_TILE);
    SpriteAnim_Start(icon->sprite, 0, 0);
    Sub_0804B114(gs);
    icon->task = Task_Create((TaskFunc)Sub_0804B12C, icon, 0x5801);
}

// 0x0804B114
void Sub_0804B114(struct GameState *gs)
{
}

// 0x0804B118
void Sub_0804B118(void)
{
    struct StatusIcon *icon = gUnk_02036008;

    icon->bouncing = TRUE;
    icon->step = 0;
}

// 0x0804B12C
void Sub_0804B12C(struct Task *task, struct StatusIcon *icon)
{
    if (GameState_AreTasksStopped(icon->gs) == TRUE)
        return;
    if (Sub_0800B234(icon->gs, 4) == TRUE)
        return;

    switch (icon->bouncing)
    {
    case FALSE:
        break;
    case TRUE:
        switch (icon->step)
        {
        case 0:
            icon->sprite->oam.bits.affineMode = 3;
            icon->sprite->oam.bits.matrixNum = STATUS_ICON_MATRIX;
            Sprite_UpdateCenter(icon->sprite);
            SpriteAffine_Start(STATUS_ICON_MATRIX, 0, 0);
            icon->sprite->offsetY = 0;
            icon->timer = 0;
            icon->step++;
            // fallthrough
        case 1:
            if (icon->timer <= 3)
                icon->sprite->offsetY += 2;
            else
                icon->sprite->offsetY -= 2;
            icon->timer++;
            SpriteAffine_Update(STATUS_ICON_MATRIX, gUnk_082EBFB4);
            if (SpriteAffine_IsEnded(STATUS_ICON_MATRIX))
            {
                SpriteAffine_Start(STATUS_ICON_MATRIX, 0, 0);
                SpriteAffine_Update(STATUS_ICON_MATRIX, gUnk_082EBFA4);
                icon->sprite->oam.bits.matrixNum = 0;
                icon->sprite->oam.bits.affineMode = 0;
                Sprite_UpdateCenter(icon->sprite);
                icon->sprite->offsetY = 0;
                icon->step++;
                icon->timer = 0;
            }
            break;
        case 2:
            if (icon->timer <= 1)
                icon->sprite->offsetY += 2;
            else
                icon->sprite->offsetY -= 2;
            if (++icon->timer > 3)
            {
                icon->timer = 0;
                icon->step = 0;
                icon->bouncing = FALSE;
            }
            break;
        }
        break;
    }
}

// 0x0804B25C
void Sub_0804B25C(u32 hidden)
{
    gUnk_02036008->sprite->hidden = hidden;
}

// 0x0804B26C
void Sub_0804B26C(const struct MapOffset *offset)
{
    struct StatusIcon *icon = gUnk_02036008;

    if (icon != NULL)
    {
        icon->sprite->offsetX = offset->x;
        icon->sprite->offsetY = offset->y;
        icon->offset = *offset;
    }
}

// ---------------------------------------------------------------- Spawner

// 0x0804B290
void Sub_0804B290(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Spawner *spawner = ENEMY_WORK(enemy, Spawner);

    spawner->kind = spawn->param;
    Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
    ENEMY_SYNC_RECTS(enemy);
    ENEMY_TIMER(enemy) = gUnk_082EBFEC[spawner->kind].delay;
}

// 0x0804B2D4
void Sub_0804B2D4(struct Enemy *enemy)
{
    struct Spawner *spawner = ENEMY_WORK(enemy, Spawner);
    const struct SpawnerDef *def = &gUnk_082EBFEC[spawner->kind];
    struct Enemy *child;

    switch (ENEMY_PHASE(enemy))
    {
    case SPAWNER_WAIT_START:
        if (enemy->typeId == ENEMY_TYPE_SPAWNER_INSTANT || Sub_0800FDE4(enemy->gs) == TRUE)
            ENEMY_PHASE(enemy) = SPAWNER_DELAY;
        break;
    case SPAWNER_DELAY:
        if (ENEMY_TIMER(enemy) < def->delay)
        {
            ENEMY_TIMER(enemy)++;
            break;
        }
        if (def->besideRoom)
            child = Sub_0804B46C(enemy);
        else
            child = Sub_0801B2C4(enemy, def->types[spawner->slot], def->params[spawner->slot], enemy->spawnPos.x, enemy->spawnPos.y);
        child->flags &= ~ENEMY_CLASS_DESPAWNS;
        spawner->slot++;
        if (spawner->slot == SPAWNER_TYPE_COUNT || def->types[spawner->slot] == SPAWNER_TYPE_NONE)
        {
            spawner->slot = 0;
            spawner->wave++;
            if (spawner->wave == def->waveCount)
            {
                ENEMY_PHASE(enemy) = SPAWNER_WAIT_KILL_ALL;
                break;
            }
        }
        ENEMY_PHASE(enemy) = SPAWNER_WAIT_KILL;
        break;
    case SPAWNER_WAIT_KILL:
        if (Sub_0804B41C(enemy, def) < def->maxAlive)
        {
            ENEMY_TIMER(enemy) = 0;
            ENEMY_PHASE(enemy) = SPAWNER_DELAY;
        }
        break;
    case SPAWNER_WAIT_KILL_ALL:
        if (Sub_0804B41C(enemy, def) == 0)
            ENEMY_PHASE(enemy) = SPAWNER_DONE;
        break;
    case SPAWNER_DONE:
    default:
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
        break;
    }
}

// 0x0804B41C
// Counts the spawned enemies that are still alive.
s32 Sub_0804B41C(struct Enemy *enemy, const struct SpawnerDef *def)
{
    s32 pos = 0;
    s32 count = 0;
    struct Enemy *child;
    s32 i;

    for (;;)
    {
        child = Sub_0801BD88(&pos, enemy);
        if (child == NULL)
            return count;
        for (i = 0; i < SPAWNER_TYPE_COUNT; i++)
        {
            if (def->types[i] == child->typeId)
                break;
        }
        if (i != SPAWNER_TYPE_COUNT)
        {
            count++;
            if (count == def->maxAlive)
                return count;
        }
    }
}

// 0x0804B46C
// Spawns an enemy just outside the room, usually on the side away from the player.
struct Enemy *Sub_0804B46C(struct Enemy *enemy)
{
    s32 nearPlayer = FALSE;
    struct Spawner *spawner = ENEMY_WORK(enemy, Spawner);
    const struct SpawnerDef *def = &gUnk_082EBFEC[spawner->kind];
    struct MapRect room;
    struct MapOffset player;

    Sub_0800FCD8(enemy->gs, &room);
    Sub_080117BC(enemy->gs, &player);
    if (Random() % 100 < 30)
        nearPlayer = TRUE;

    if (player.x < (room.right + room.left) / 2)
    {
        if (nearPlayer == TRUE)
            enemy->spawnPos.x = room.left - 15;
        else
            enemy->spawnPos.x = room.right + 15;
    }
    else
    {
        if (nearPlayer == TRUE)
            enemy->spawnPos.x = room.right + 15;
        else
            enemy->spawnPos.x = room.left - 15;
    }
    return Sub_0801B2C4(enemy, def->types[spawner->slot], def->params[spawner->slot], enemy->spawnPos.x, enemy->spawnPos.y);
}

// ----------------------------------------------------------- Bomb launcher

// 0x0804B520
void Sub_0804B520(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BombLauncher *launcher = ENEMY_WORK(enemy, BombLauncher);
    struct EnemySpawn hatch;
    s32 pos = 0;
    u32 index;

    Sub_08012C08(&enemy->body, &enemy->pos, 1, 1);
    enemy->drillRect = enemy->hitRect = enemy->body;

    index = Sub_08012310(enemy->gs, ENEMY_TYPE_BOMB_LAUNCHER_2, &pos, spawn->param, ROOM_OBJECT_ANY_PART);
    Sub_08012710(enemy->gs, index, &hatch);
    Sub_08012BAC(&launcher->leftPos, hatch.x, hatch.y);
    launcher->bobSpeed = 4;
    Sub_0804B994(enemy, launcher);
    Sub_0804BA4C(enemy, launcher, FALSE);

    if (Sub_0800C1E8(enemy->gs) == ROOM_BOMB_LAUNCHER_FIGHT)
    {
        struct LauncherIntro *intro;

        launcher->isFight = TRUE;
        intro = AllocZeroed(sizeof(*intro));
        intro->gs = enemy->gs;
        Task_Create((TaskFunc)Sub_0804CD34, intro, 0x1801);
    }
}

// 0x0804B5C4
void Sub_0804B5C4(struct Enemy *enemy)
{
    struct BombLauncher *launcher = ENEMY_WORK(enemy, BombLauncher);
    s32 result;

    if (launcher->exploding)
        return;

    result = gUnk_082EE888[ENEMY_PHASE(enemy)](enemy, launcher);
    if (result == LAUNCHER_NEXT_PHASE)
    {
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_STEP(enemy) = 0;
        ENEMY_PHASE(enemy)++;
    }
    else if (result == LAUNCHER_RESTART_PHASE)
    {
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_STEP(enemy) = 0;
    }
    else if (result == LAUNCHER_REMOVE)
    {
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
        return;
    }

    Sub_0801C0FC(enemy);
    launcher->bobPos += launcher->bobSpeed;
    if (launcher->bobPos > 15)
    {
        launcher->bobPos = 16;
        launcher->bobSpeed *= -1;
    }
    else if (launcher->bobPos <= 0)
    {
        launcher->bobPos = 0;
        launcher->bobSpeed *= -1;
    }
    Sub_0804BA4C(enemy, launcher, FALSE);
}

// 0x0804B664
void Sub_0804B664(struct Enemy *enemy)
{
    Sub_0804BB54(enemy, ENEMY_WORK(enemy, BombLauncher));
}

// 0x0804B674
void Sub_0804B674(struct Enemy *enemy)
{
    struct BombLauncher *launcher = ENEMY_WORK(enemy, BombLauncher);

    Sub_0801BF48(&launcher->savedRight, launcher->rightSprite);
    Sub_0801BF48(&launcher->savedLeft, launcher->leftSprite);
    Sub_0804BB54(enemy, launcher);
}

// 0x0804B69C
void Sub_0804B69C(struct Enemy *enemy)
{
    struct BombLauncher *launcher = ENEMY_WORK(enemy, BombLauncher);

    Sub_0804B994(enemy, launcher);
    Sub_0801BF58(&launcher->savedRight, launcher->rightSprite);
    Sub_0801BF58(&launcher->savedLeft, launcher->leftSprite);
    Sub_0804BA4C(enemy, launcher, TRUE);
}

// 0x0804B6D0
s32 Sub_0804B6D0(struct Enemy *enemy, struct BombLauncher *launcher)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        if (Sub_0800FDE4(enemy->gs) == TRUE && enemy->typeId == ENEMY_TYPE_BOMB_LAUNCHER)
        {
            if (!launcher->isFight)
            {
                Sub_0800B254(enemy->gs, LOCK_ALL);
                Sub_0804CE48();
            }
            Sub_0804BB28(enemy, launcher, HATCH_RIGHT, 1);
            Sub_0804BB28(enemy, launcher, HATCH_LEFT, 1);
            ENEMY_STEP(enemy)++;
        }
        break;
    default:
        if (++ENEMY_COUNT2(enemy) > 30)
            return LAUNCHER_NEXT_PHASE;
        break;
    }
    return LAUNCHER_CONTINUE;
}

// 0x0804B744
s32 Sub_0804B744(struct Enemy *enemy, struct BombLauncher *launcher)
{
    s32 pos = 0;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0804BB28(enemy, launcher, Sub_0804B8F0(enemy, launcher), 2);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (++ENEMY_COUNT2(enemy) > 30)
        {
            if (!launcher->isFight)
            {
                Sub_0800B260(enemy->gs, LOCK_ALL);
                Sub_080762F8(enemy->gs, MUSIC_LAUNCHER_FIGHT);
                Sub_0804CE8C();
            }
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        if (Sub_0801BC0C(&pos, ENEMY_TYPE_BOMB_RIGHT) == NULL)
        {
            launcher->timer = gUnk_082EC12C[launcher->level];
            return LAUNCHER_NEXT_PHASE;
        }
        break;
    }
    return LAUNCHER_CONTINUE;
}

// 0x0804B7F4
s32 Sub_0804B7F4(struct Enemy *enemy, struct BombLauncher *launcher)
{
    s32 posA = 0;
    s32 posB = 0;

    if (launcher->timer > 0 || Sub_0801BC0C(&posA, ENEMY_TYPE_BOMB_LEFT) == NULL || Sub_0801BC0C(&posB, ENEMY_TYPE_BOMB_RIGHT) == NULL)
        launcher->timer++;

    if (launcher->timer > gUnk_082EC12C[launcher->level])
    {
        Sub_0804BB28(enemy, launcher, Sub_0804B8F0(enemy, launcher), 2);
        launcher->timer = 0;
        if (launcher->bombCount == LAUNCHER_BOMB_COUNT)
            return LAUNCHER_NEXT_PHASE;
    }
    return LAUNCHER_CONTINUE;
}

// 0x0804B870
s32 Sub_0804B870(struct Enemy *enemy, struct BombLauncher *launcher)
{
    s32 posA = 0;
    s32 posB = 0;
    s32 music;

    if (ENEMY_STEP(enemy) == 0 && Sub_0801BC0C(&posA, ENEMY_TYPE_BOMB_LEFT) == NULL && Sub_0801BC0C(&posB, ENEMY_TYPE_BOMB_RIGHT) == NULL)
    {
        if (launcher->isFight)
            GameFlag_Set(enemy->gs, GAME_FLAG_LAUNCHER_BEATEN);
        Sub_0804BB28(enemy, launcher, HATCH_RIGHT, 0);
        Sub_0804BB28(enemy, launcher, HATCH_LEFT, 0);
        music = Sub_0807628C(enemy->gs);
        Sub_080762F8(enemy->gs, music);
        Sub_0801B0B4(enemy->index);
        ENEMY_STEP(enemy)++;
    }
    return LAUNCHER_CONTINUE;
}

// 0x0804B8F0
// Launches a bomb and returns the hatch it came from.
s32 Sub_0804B8F0(struct Enemy *enemy, struct BombLauncher *launcher)
{
    struct MapOffset bombPos;
    u32 typeId;
    s32 pos = 0;

    switch (launcher->bombCount)
    {
    case 0:
        bombPos = launcher->leftPos;
        typeId = ENEMY_TYPE_BOMB_RIGHT;
        break;
    case 1:
        bombPos = enemy->spawnPos;
        typeId = ENEMY_TYPE_BOMB_LEFT;
        break;
    default:
        if (Random() & 1)
        {
            if (Sub_0801BC0C(&pos, ENEMY_TYPE_BOMB_RIGHT) != NULL)
            {
                bombPos = enemy->spawnPos;
                typeId = ENEMY_TYPE_BOMB_LEFT;
            }
            else
            {
                bombPos = launcher->leftPos;
                typeId = ENEMY_TYPE_BOMB_RIGHT;
            }
        }
        else
        {
            if (Sub_0801BC0C(&pos, ENEMY_TYPE_BOMB_LEFT) == NULL)
            {
                bombPos = enemy->spawnPos;
                typeId = ENEMY_TYPE_BOMB_LEFT;
            }
            else
            {
                bombPos = launcher->leftPos;
                typeId = ENEMY_TYPE_BOMB_RIGHT;
            }
        }
        break;
    }

    Sub_0801B2C4(enemy, typeId, launcher->level, bombPos.x, bombPos.y);
    launcher->bombCount++;
    Sub_0804B96C(launcher);
    if (bombPos.x == enemy->spawnPos.x)
        return HATCH_RIGHT;
    return HATCH_LEFT;
}

// 0x0804B96C
void Sub_0804B96C(struct BombLauncher *launcher)
{
    s32 count = launcher->bombCount;

    if (count > 12)
        launcher->level = 3;
    else if (count > 6)
        launcher->level = 2;
    else if (count > 0)
        launcher->level = 1;
    else
        launcher->level = 0;
}

// 0x0804B994
void Sub_0804B994(struct Enemy *enemy, struct BombLauncher *launcher)
{
    struct SpriteTemplate template = {6, 1, 5};

    launcher->rightSprite = Sub_0801AF20(enemy, 6);
    launcher->rightSprite->priority = 125;
    launcher->rightSprite->tiles = gUnk_082EE5FC;
    template.paletteNum = launcher->rightSprite->oam.bits.paletteNum;
    launcher->rightSprite2 = Sprite_CreateRetry(&template, enemy->pos.x, enemy->pos.y, 125);
    launcher->rightSprite2->useCamera = TRUE;
    SET_TILE(launcher->rightSprite2, launcher->rightSprite->tileNum + 8);

    launcher->leftSprite = Sub_0801AF20(enemy, 6);
    launcher->leftSprite->priority = 125;
    launcher->leftSprite->tiles = gUnk_082EE5FC;
    launcher->leftSprite2 = Sprite_CreateRetry(&template, enemy->pos.x, enemy->pos.y, 125);
    launcher->leftSprite2->useCamera = TRUE;
    SET_TILE(launcher->leftSprite2, launcher->leftSprite->tileNum + 8);
}

// 0x0804BA4C
void Sub_0804BA4C(struct Enemy *enemy, struct BombLauncher *launcher, u32 redraw)
{
    launcher->rightSprite->x = enemy->pos.x - 16;
    launcher->rightSprite->y = enemy->pos.y - 16;
    launcher->rightSprite2->x = enemy->pos.x + 16;
    launcher->rightSprite2->y = enemy->pos.y - 16;
    launcher->leftSprite->x = launcher->leftPos.x - 16;
    launcher->leftSprite->y = launcher->leftPos.y - 16;
    launcher->leftSprite2->x = launcher->leftPos.x + 16;
    launcher->leftSprite2->y = launcher->leftPos.y - 16;
    Sub_08048B48(enemy->gs, launcher->rightSprite, 48, 32);
    Sub_08048B48(enemy->gs, launcher->rightSprite2, 48, 32);
    Sub_08048B48(enemy->gs, launcher->leftSprite, 48, 32);
    Sub_08048B48(enemy->gs, launcher->leftSprite2, 48, 32);

    if (!redraw)
    {
        if (launcher->rightSprite->anim.event != ANIM_EVENT_END)
            SpriteAnim_Update(launcher->rightSprite, gUnk_082EE7A4[launcher->rightAnim]);
        if (launcher->leftSprite->anim.event != ANIM_EVENT_END)
            SpriteAnim_Update(launcher->leftSprite, gUnk_082EE7A4[launcher->leftAnim]);
    }
    else
    {
        SpriteAnim_ApplyFrame(launcher->rightSprite, gUnk_082EE7A4[launcher->rightAnim]);
        SpriteAnim_ApplyFrame(launcher->leftSprite, gUnk_082EE7A4[launcher->leftAnim]);
    }
}

// 0x0804BB28
void Sub_0804BB28(struct Enemy *enemy, struct BombLauncher *launcher, s32 hatch, u32 anim)
{
    if (hatch == HATCH_RIGHT)
    {
        SpriteAnim_Start(launcher->rightSprite, 0, 0);
        launcher->rightAnim = anim;
    }
    else
    {
        SpriteAnim_Start(launcher->leftSprite, 0, 0);
        launcher->leftAnim = anim;
    }
}

// 0x0804BB54
void Sub_0804BB54(struct Enemy *enemy, struct BombLauncher *launcher)
{
    CLEAR_SPRITE(launcher->rightSprite2);
    CLEAR_SPRITE(launcher->leftSprite2);
    Sub_0801B064(launcher->rightSprite);
    Sub_0801B064(launcher->leftSprite);
}
