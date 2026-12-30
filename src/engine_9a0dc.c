#include "engine_9a0dc.h"
#include "engine_4a710.h"

#define A_BUTTON                0x0001
#define B_BUTTON                0x0002

#define SOUND_CHEST             0x72
#define FANFARE_TREASURE        0x14E

#define ENEMY_TYPE_SPECIAL      0x152

#define ITEM_FLAG_HINT_SHOWN    3
#define ITEM_FLAG_MONEY         9
#define MONEY_AMOUNT            150

#define FLAG_OP_SET             0
#define FLAG_OP_GET             2

#define LOCK_FLAG_2             0x02
#define LOCK_FLAG_20            0x20
#define LOCK_FLAGS_OPENING      0x59
#define LOCK_FLAGS_MENU         0x5B
#define LOCK_FLAGS_HINT         0x5F

#define PLAYER_ANIM_NORMAL      0x45

#define TASK_PRIORITY           0x1801

// TreasureScene.step of Sub_0809A6C8
#define STEP_RESUME             50

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017BB0(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern u8 Sub_08019B88(void);                                               // Is a fade running
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_08029B20(u16 song);
extern bool32 Sub_08029B70(u8 resume);
extern void Sub_0802BC14(struct GameState *gs, s32 delta);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_0803062C(struct GameState *gs, s32 type, s32 x, s32 y);
extern bool32 Sub_08030650(struct GameState *gs);
extern void Sub_0806B830(struct GameState *gs, const void *script, s32 arg2);
extern bool32 Sub_0806B864(void);
extern const u8 *Sub_080995C4(u16 id);                                      // Name of a treasure
extern bool32 Sub_080E59C4(struct GameState *gs);
extern bool32 Sub_080F3CC0(struct Enemy *enemy);
extern const u8 *Sub_080F47F4(s32 id);

// 0x0809A0DC
void Sub_0809A0DC(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Chest *work = ENEMY_WORK(enemy, Chest);
    u32 isTaken;

    work->treasure = spawn->param;
    work->flag = spawn->param >> 8;
    Sub_0801AED0(enemy, 12);
    Sub_08012C08(&enemy->body, &enemy->pos, 19, 12);
    ENEMY_SYNC_RECTS(enemy);
    Sub_0801CE04(enemy);
    if (work->treasure == TREASURE_CHEST_MONEY)
        isTaken = Sub_0800B6CC(enemy->gs, ITEM_FLAG_MONEY, FLAG_OP_GET);
    else
        isTaken = Sub_0800B728(enemy->gs, work->treasure, FLAG_OP_GET);
    if (isTaken)
        work->isOpen = TRUE;
    if (Sub_0800F870(enemy->gs, enemy->spawnPos.x, enemy->spawnPos.y) > 0 || work->flag != 0)
        Sub_0809A31C(enemy, work, CHEST_HIDDEN);
    else
        Sub_0809A31C(enemy, work, CHEST_SHOW);
}

// 0x0809A174
void Sub_0809A174(struct Enemy *enemy)
{
    struct Chest *work = ENEMY_WORK(enemy, Chest);
    u32 phase = gUnk_083E90A0[ENEMY_PHASE(enemy)](enemy, work);

    if (phase == CHEST_DELETE)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    if (phase != CHEST_KEEP_PHASE)
        Sub_0809A31C(enemy, work, phase);
    if (work->sprite != NULL && !Sub_0801C50C(enemy))
        Sub_0801CE44(enemy);
    else
        Sub_0801CE04(enemy);
    Sub_0809A37C(enemy, work);
}

// 0x0809A1DC
bool32 Sub_0809A1DC(struct Enemy *enemy, struct MapRect *rect)
{
    struct Chest *work = ENEMY_WORK(enemy, Chest);

    if (work->sprite != NULL && !work->isOpen)
        Sub_0809A31C(enemy, work, CHEST_OPEN);
    return FALSE;
}

// 0x0809A204
void Sub_0809A204(struct Enemy *enemy)
{
    Sub_0809A36C(enemy, ENEMY_WORK(enemy, Chest));
}

// 0x0809A214
void Sub_0809A214(struct Enemy *enemy)
{
    Sub_0809A36C(enemy, ENEMY_WORK(enemy, Chest));
}

// 0x0809A224
void Sub_0809A224(struct Enemy *enemy)
{
    struct Chest *work = ENEMY_WORK(enemy, Chest);

    if (work->sprite != NULL)
    {
        Sub_0809A330(enemy, work);
        Sub_0809A37C(enemy, work);
    }
}

// 0x0809A248
u32 Sub_0809A248(struct Enemy *enemy, struct Chest *work)
{
    if (Sub_0800F870(enemy->gs, enemy->spawnPos.x, enemy->spawnPos.y) == 0
     && (work->flag == 0 || GameFlag_Get(enemy->gs, work->flag)))
        return CHEST_APPEAR;
    return CHEST_KEEP_PHASE;
}

// 0x0809A280
u32 Sub_0809A280(struct Enemy *enemy, struct Chest *work)
{
    return CHEST_SHOW;
}

// 0x0809A284
u32 Sub_0809A284(struct Enemy *enemy, struct Chest *work)
{
    Sub_0809A330(enemy, work);
    if (!work->isOpen)
        return CHEST_CLOSED;
    return CHEST_OPENED;
}

// 0x0809A2A4
u32 Sub_0809A2A4(struct Enemy *enemy, struct Chest *work)
{
    return CHEST_KEEP_PHASE;
}

// 0x0809A2A8
u32 Sub_0809A2A8(struct Enemy *enemy, struct Chest *work)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0809A3B0(enemy, work->treasure);
        ENEMY_STEP(enemy)++;
        work->isOpen = TRUE;
        if (work->treasure == TREASURE_CHEST_MONEY)
        {
            Sub_0800B6CC(enemy->gs, ITEM_FLAG_MONEY, FLAG_OP_SET);
            Sub_0802BC14(enemy->gs, MONEY_AMOUNT);
        }
        else
        {
            Sub_0800B728(enemy->gs, work->treasure, FLAG_OP_SET);
        }
        break;
    case 1:
        if (++ENEMY_COUNT2(enemy) < 5)
            return CHEST_OPENED;
        break;
    }
    return CHEST_KEEP_PHASE;
}

// 0x0809A318
u32 Sub_0809A318(struct Enemy *enemy, struct Chest *work)
{
    return CHEST_KEEP_PHASE;
}

// 0x0809A31C
void Sub_0809A31C(struct Enemy *enemy, struct Chest *work, u32 phase)
{
    ENEMY_PHASE(enemy) = phase;
    ENEMY_STEP(enemy) = 0;
    ENEMY_COUNT2(enemy) = 0;
}

// 0x0809A330
void Sub_0809A330(struct Enemy *enemy, struct Chest *work)
{
    work->sprite = Sub_0801AF20(enemy, 2);
    if (!work->isOpen)
        SpriteAnimOffset_Update(work->sprite, gUnk_083E9030, 0);
    else
        SpriteAnimOffset_Update(work->sprite, gUnk_083E9040, 0);
}

// 0x0809A36C
void Sub_0809A36C(struct Enemy *enemy, struct Chest *work)
{
    if (work->sprite != NULL)
        Sub_0801B064(work->sprite);
}

// 0x0809A37C
void Sub_0809A37C(struct Enemy *enemy, struct Chest *work)
{
    if (work->sprite != NULL)
        Sub_0801AEF0(enemy, work->sprite);
}

// 0x0809A38C
// Opens the lid
bool32 Sub_0809A38C(struct Enemy *enemy)
{
    struct SpriteObj *sprite = ENEMY_WORK(enemy, Chest)->sprite;

    if (sprite->anim.event == 1)
        return TRUE;
    SpriteAnimOffset_Update(sprite, gUnk_083E9050, 0);
    return FALSE;
}

// 0x0809A3B0
void Sub_0809A3B0(struct Enemy *enemy, u32 treasure)
{
    struct TreasureScene *scene = AllocZeroed(sizeof(struct TreasureScene));

    scene->gs = enemy->gs;
    scene->enemy = enemy;
    scene->treasure = treasure;
    Sub_0800B380(scene->gs, 1);
    Sub_08017780(scene->gs);
    Sub_0802FF64(scene->gs, 0);
    Sub_08017C24(scene->gs, 2);
    GameState_InitLockFlags(scene->gs, LOCK_FLAGS_OPENING);
    GameState_SetLockFlags(scene->gs, LOCK_FLAG_2);
    Task_Create((TaskFunc)Sub_0809A410, scene, TASK_PRIORITY);
}

// 0x0809A410
void Sub_0809A410(struct Task *task, struct TreasureScene *scene)
{
    s32 result;

    if (GameState_AreTasksStopped(scene->gs) == TRUE || GameState_GetEnergy(scene->gs) <= 0)
    {
        Free(scene);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(scene->gs, LOCK_FLAG_20) == TRUE)
        return;

    result = gUnk_083E90B8[scene->state](scene);
    if (result == 1)
    {
        scene->state++;
        scene->timer = 0;
        scene->step = 0;
    }
    else if (result == -1)
    {
        Free(scene);
        Task_Destroy(task);
    }
}

// 0x0809A494
s32 Sub_0809A494(struct TreasureScene *scene)
{
    switch (scene->step)
    {
    case 0:
        Sub_0800B380(scene->gs, 0);
        scene->step++;
        // fallthrough
    case 1:
        if (++scene->timer != 0)
            return 1;
        break;
    }
    return 0;
}

// 0x0809A4D4
s32 Sub_0809A4D4(struct TreasureScene *scene)
{
    bool32 isOpen;

    if (scene->enemy->typeId == ENEMY_TYPE_SPECIAL)
        isOpen = Sub_080F3CC0(scene->enemy);
    else
        isOpen = Sub_0809A38C(scene->enemy);

    switch (scene->step)
    {
    case 0:
        Sub_0802A0B0(0xD);
        Sub_0802A0B0(0x43);
        Sub_0802A0B0(0x10D);
        Sub_08029E54(SOUND_CHEST);
        scene->step++;
        // fallthrough
    case 1:
        scene->timer++;
        if (isOpen == TRUE)
        {
            scene->timer = 0;
            scene->step++;
        }
        break;
    case 2:
        GameState_ClearLockFlags(scene->gs, LOCK_FLAG_2);
        Sub_0803062C(scene->gs, 0xB8, scene->enemy->pos.x, scene->enemy->pos.y);
        scene->step++;
        break;
    case 3:
        if (Sub_08030650(scene->gs) == TRUE)
            scene->step++;
        break;
    case 4:
        if (isOpen == TRUE)
        {
            Sub_0802140C(scene->gs, PLAYER_ANIM_NORMAL);
            scene->step++;
        }
        break;
    case 5:
        Sub_08029B20(FANFARE_TREASURE);
        return 1;
    }
    return 0;
}

// 0x0809A5B0
s32 Sub_0809A5B0(struct TreasureScene *scene)
{
    u8 text[64];

    switch (scene->step)
    {
    case 0:
        Sub_080622EC(0, 1, 0, &scene->window);
        Sub_080623A8(3, 5, 24, 3, 13);
        Sub_08062408(0, 14);
        Sub_08062430(0);
        Sub_08062450(0xFF);
        scene->step++;
        break;
    case 1:
        if (Sub_080624F4() == TRUE)
            scene->step++;
        break;
    case 2:
        if (Sub_08062700() == TRUE)
            scene->step++;
        break;
    case 3:
        Sub_0804AF60();
        if (scene->treasure >= TREASURE_FIRST_SPECIAL)
            Sub_0804AF7C(2, Sub_080F47F4(scene->treasure - TREASURE_FIRST_SPECIAL));
        else if (scene->treasure == TREASURE_CHEST_MONEY)
            Sub_0804AF7C(2, gUnk_083457FC);
        else
            Sub_0804AF7C(2, Sub_080995C4(scene->treasure));
        Sub_0804AF98(text, gUnk_083457F8);
        if (Sub_080627A0(text) == TRUE)
            scene->step++;
        break;
    case 4:
        if (Sub_08029B70(1))
            scene->step++;
        break;
    case 5:
        if (GameState_GetKeys(scene->gs)->pressed & (A_BUTTON | B_BUTTON))
            scene->step++;
        break;
    case 6:
        if (Sub_08062760() == TRUE)
            scene->step++;
        break;
    case 7:
        if (Sub_080627D4() == TRUE)
            scene->step++;
        break;
    default:
        return 1;
    }
    return 0;
}

// 0x0809A6C8
s32 Sub_0809A6C8(struct TreasureScene *scene)
{
    switch (scene->step)
    {
    case 0:
        GameState_SetLockFlags(scene->gs, LOCK_FLAG_2);
        GameState_InitStickyLockFlags(scene->gs, LOCK_FLAGS_MENU);
        if (scene->treasure >= TREASURE_FIRST_SPECIAL)
            scene->step = STEP_RESUME;
        else if (scene->treasure == TREASURE_CHEST_MONEY)
            scene->step = STEP_RESUME;
        else if (!Sub_0809A7F4(scene->gs, 1))
            scene->step = STEP_RESUME;
        else
            scene->step++;
        break;
    case 1:
        if (Task_FindByFunc((TaskFunc)Sub_0809A868) == NULL)
            scene->step = STEP_RESUME;
        break;
    case STEP_RESUME:
        GameState_ResetStickyLockFlags(scene->gs);
        if (scene->treasure < TREASURE_FIRST_SPECIAL && scene->treasure != TREASURE_CHEST_MONEY
         && Sub_080E59C4(scene->gs) == TRUE)
        {
            Game_OpenMenu(scene->gs, 5);
            scene->step++;
            break;
        }
        GameState_ClearLockFlags(scene->gs, LOCK_FLAGS_MENU);
        Sub_08017C24(scene->gs, 0);
        Sub_08017BB0(scene->gs);
        return -1;
    case STEP_RESUME + 1:
        if (GameState_IsPlaying(scene->gs) == TRUE)
        {
            Sub_08017C24(scene->gs, 0);
            Sub_08017BB0(scene->gs);
            return -1;
        }
        break;
    }
    return 0;
}

// 0x0809A78C
struct SpriteObj *Sub_0809A78C(s16 x, s16 y, s32 priority)
{
    struct SpriteTemplate tpl;
    struct SpriteObj *sprite;

    *(u32 *)&tpl = 0x30101;
    sprite = Sprite_CreateRetryWithTiles(&tpl, x, y, priority, gUnk_083E90C8);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

// 0x0809A7D0
void Sub_0809A7D0(struct SpriteObj *sprite, s32 applyOnly)
{
    if (!applyOnly)
        SpriteAnim_Update(sprite, gUnk_083E90E8);
    else
        SpriteAnim_ApplyFrame(sprite, gUnk_083E90E8);
}

// 0x0809A7F4
bool32 Sub_0809A7F4(struct GameState *gs, u32 kind)
{
    struct TreasureHint *hint;
    s32 count;

    if (Demo_IsActive() == TRUE)
        return FALSE;
    if (kind == 0 && Sub_0800B6CC(gs, ITEM_FLAG_HINT_SHOWN, FLAG_OP_GET))
        return FALSE;
    if (kind == 1)
    {
        count = Sub_0800B778(gs);
        if (count > 2)
            return FALSE;
        if (count == 2 && !Sub_0800B728(gs, 0, FLAG_OP_GET))
            return FALSE;
    }
    if (Task_FindByFunc((TaskFunc)Sub_0809A868) != NULL)
        return FALSE;
    hint = AllocZeroed(sizeof(struct TreasureHint));
    hint->gs = gs;
    hint->kind = kind;
    Task_Create((TaskFunc)Sub_0809A868, hint, TASK_PRIORITY);
    return TRUE;
}

// 0x0809A868
void Sub_0809A868(struct Task *task, struct TreasureHint *hint)
{
    if (GameState_AreTasksStopped(hint->gs) == TRUE || !GameState_IsPlaying(hint->gs))
    {
        Free(hint);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(hint->gs, LOCK_FLAG_20) == TRUE)
        return;
    if (Sub_08019B88() == TRUE)
        return;
    if (!GameState_IsPlaying(hint->gs))
        return;

    switch (hint->state)
    {
    case 0:
        if (++hint->timer > 0)
            hint->state++;
        break;
    case 1:
        GameState_SetLockFlags(hint->gs, LOCK_FLAGS_HINT);
        if (hint->kind != 2 && hint->kind != 0)
            Sub_0806B830(hint->gs, gUnk_0834ABD4, 0);
        hint->state++;
        break;
    case 2:
        if (Sub_0806B864())
            break;
        GameState_ClearLockFlags(hint->gs, LOCK_FLAGS_HINT);
        if (hint->kind != 2)
        {
            if (hint->kind == 0)
                Sub_0800B6CC(hint->gs, ITEM_FLAG_HINT_SHOWN, FLAG_OP_SET);
        }
        Free(hint);
        Task_Destroy(task);
        break;
    }
}
