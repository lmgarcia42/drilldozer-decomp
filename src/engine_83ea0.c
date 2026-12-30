#include "engine_83ea0.h"
#include "charge_fx.h"

#define SOUND_ARENA_RISE    6
#define SOUND_ARENA_BLAST   0x57
#define SOUND_ARENA_BREAK   0x11B
#define SOUND_LIFT          0x11D
#define MUSIC_ARENA_BOSS    0x17B

#define PALETTE_NONE        0xFF

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void Sub_0800DDB4(struct GameState *gs, s16 x, s16 y, s16 *outX, s16 *outY);
extern void Sub_0800E278(struct GameState *gs, struct MapOffset *out);
extern void Sub_0800FCD8(struct GameState *gs, struct MapRect *out);
extern void Sub_0800FDC0(struct GameState *gs, const struct MapRect *rect);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_0801199C(struct GameState *gs, s32 direction);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_080199F0(u16 offset, u32 count, u8 level, u32 color);
extern s32 Sub_08019B6C(void);
extern s32 Sub_08019B78(void);
extern u8 Sub_08019B88(void);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern bool32 Sub_080240F8(struct Enemy *enemy);
extern bool32 Sub_08024240(struct Enemy *enemy);
extern void Sub_08029DF4(u8 speed);
extern u8 Sub_0802A03C(void);
extern void Sub_0802B7C4(s32 arg0);
extern void Sub_0802BB84(void);
extern void Sub_0802E590(struct GameState *gs, struct MapRect *out, s32 index);
extern void Sub_08030190(struct GameState *gs, s16 x, s16 y);
extern s32 Sub_080304C8(struct GameState *gs);
extern struct PlatformRider *Sub_080305C0(struct GameState *gs);
extern u32 Sub_08048684(void);
extern struct Enemy *Sub_080560D8(struct PlatformRider *rider);
extern void Sub_0806763C(struct GameState *gs, s32 mode, s32 arg2);
extern s32 Sub_08067784(void);
extern void Sub_0806B820(struct GameState *gs, s32 id);
extern bool32 Sub_0806B864(void);
extern void Sub_08073364(struct GameState *gs, s32 roomId, s32 warpId, const struct MapOffset *pos, void *callback);
extern struct Entity *Sub_0807E46C(const struct EntityTemplate *template, s32 x, s32 y, u32 paletteNum, const void *arg);
extern void Sub_08083B50(struct Enemy *enemy, struct Arena *arena);
extern void Sub_08083DEC(struct Enemy *enemy, struct Arena *arena, s32 mode);
extern void Sub_08083E18(struct Enemy *enemy, struct Arena *arena);
extern s32 Sub_08083E44(struct Enemy *enemy, struct Arena *arena);
extern void Sub_080DEA2C(void);
extern void Sub_080DED6C(void);
extern s32 Sub_080DED7C(void);

// 0x08083EA0
bool32 Sub_08083EA0(struct Enemy *enemy, struct Arena *arena)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < ARENA_ENEMY_COUNT; i++)
    {
        if (arena->enemies[i] != NULL)
        {
            if (arena->enemies[i]->hitPoints == 0)
                arena->enemies[i] = NULL;
            count++;
        }
    }
    if (count <= 1)
    {
        if (arena->stage > 4)
            return count == 0;
        return TRUE;
    }
    return FALSE;
}

// 0x08083EE8
void Sub_08083EE8(struct Enemy *enemy)
{
    struct Arena *arena = ENEMY_WORK(enemy, Arena);
    s32 i;

    Bg_LoadTiles(0, gUnk_08392620, 0xE0, 0);
    for (i = 0; i < ARENA_BG_COUNT; i++)
    {
        if (gUnk_08394700[arena->stage][i] != NULL)
            Bg_LoadTilemap(i == 0 ? 0 : 3, gUnk_08394700[arena->stage][i], 0x800, 0);
    }
    Sub_08018E94(gUnk_08234A6C, 0xA0, 32);
    Bg_ShowAndSync(0);
    Bg_ShowAndSync(3);
}

// 0x08083F50
void Sub_08083F50(struct Enemy *enemy, struct Arena *arena)
{
    s32 i;

    for (i = 0; i < ARENA_BG_COUNT; i++)
    {
        if (gUnk_08394700[arena->stage][i] != NULL)
            Bg_LoadTilemap(i == 0 ? 0 : 3, gUnk_08394700[arena->stage][i], 0x800, 0);
    }
    Bg_ChangeY(0, arena->scroll << 8, 0);
    Bg_ShowAndSync(0);
    Bg_ShowAndSync(3);
}

// 0x08083FA4
void Sub_08083FA4(struct Enemy *enemy, struct Arena *arena)
{
    struct EnemySpawn spawn;
    s32 pos = 0;
    u32 index;

    index = Sub_0801243C(enemy->gs->map, 0x53, &pos, 1);
    Sub_08012710(enemy->gs, index, &spawn);
    arena->area.left = spawn.x - 8;
    arena->area.top = spawn.y - 8;
    pos = 0;
    index = Sub_0801243C(enemy->gs->map, 0x54, &pos, 1);
    Sub_08012710(enemy->gs, index, &spawn);
    arena->area.right = spawn.x + 8;
    arena->area.bottom = spawn.y + 8;
}

// 0x08084020
void Sub_08084020(struct Enemy *enemy)
{
    struct MapOffset scroll;

    Sub_0800E278(enemy->gs, &scroll);
    Bg_ChangeX(0, scroll.x << 8, 1);
    Bg_ChangeY(0, scroll.y << 8, 1);
    Bg_ChangeX(3, scroll.x << 8, 1);
    Bg_ChangeY(3, scroll.y << 8, 1);
}

// 0x08084074
bool32 Sub_08084074(struct Enemy *enemy, struct Arena *arena)
{
    struct MapRect view;

    Sub_0800E014(enemy->gs, &view);
    if (arena->area.right <= view.right && arena->area.left >= view.left
        && arena->area.top <= view.top && arena->area.bottom >= view.bottom)
        return TRUE;
    return FALSE;
}

// 0x080840C8
bool32 Sub_080840C8(struct Enemy *enemy, struct Arena *arena)
{
    struct MapRect view;

    Sub_0800E014(enemy->gs, &view);
    if (arena->area.right <= view.right && arena->area.left >= view.left)
        return TRUE;
    return FALSE;
}

// 0x08084100
void Sub_08084100(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct EnemySpawn other;
    s32 pos = 0;
    struct Arena *arena = ENEMY_WORK(enemy, Arena);
    u32 index;
    s16 x;
    s16 y;
    s32 i;

    arena->baseScroll = (u8)spawn->param + 2;
    arena->stage = 0;
    arena->scroll = arena->baseScroll;
    Sub_08083FA4(enemy, arena);
    x = spawn->x - 120;
    y = spawn->y - 80;
    Sub_0800DDB4(enemy->gs, x, y, &arena->bgX, &arena->bgY);
    Bg_ChangeX(0, -(arena->bgX << 8), 0);
    Bg_ChangeX(3, -(arena->bgX << 8), 0);
    Bg_ChangeY(0, arena->scroll << 8, 0);
    Bg_ChangeY(3, arena->scroll << 8, 0);
    Sub_08012BAC(&arena->center, spawn->x, spawn->y);
    Sub_08083EE8(enemy);
    Sub_08084020(enemy);
    index = Sub_0801243C(enemy->gs->map, 0x94, &pos, 1);
    Sub_08012710(enemy->gs, index, &other);
    arena->enemyPos.x = other.x;
    arena->enemyPos.y = other.y;
    pos = 0;
    index = Sub_0801243C(enemy->gs->map, 0xFF, &pos, 1);
    Sub_08012710(enemy->gs, index, &other);
    arena->exitX = other.x;
    for (i = 0; i < ARENA_ENEMY_COUNT; i++)
        arena->enemies[i] = NULL;
    Sub_0802B7C4(0);
}

// 0x0808421C
void Sub_0808421C(struct Enemy *enemy)
{
    struct Arena *arena = ENEMY_WORK(enemy, Arena);
    struct MapRect rect;
    struct MapOffset warpPos = {0xB0, 0x47};

    Sub_08084020(enemy);
    switch (ENEMY_PHASE(enemy))
    {
    case ARENA_STATE_START:
        Sub_08083B50(enemy, arena);
        Sub_08083DEC(enemy, arena, 1);
        arena->stage++;
        ENEMY_PHASE(enemy) = ARENA_STATE_WAIT_ENTER;
        break;
    case ARENA_STATE_WAIT_ENTER:
        if (Sub_080840C8(enemy, arena) != TRUE)
            break;
        Sub_0800FCD8(enemy->gs, &rect);
        rect.right = arena->area.right;
        rect.left = arena->area.left;
        Sub_0800FDC0(enemy->gs, &rect);
        ENEMY_PHASE(enemy) = ARENA_STATE_WAIT_INSIDE;
        // fallthrough
    case ARENA_STATE_WAIT_INSIDE:
        if (Sub_08084074(enemy, arena) != TRUE)
            break;
        arena->entered = TRUE;
        Bg_ShowAndSync(3);
        Sub_0800FDC0(enemy->gs, &arena->area);
        Sub_08083E18(enemy, arena);
        ENEMY_PHASE(enemy) = ARENA_STATE_FIGHT;
        break;
    case ARENA_STATE_SPAWN:
        Sub_08083B50(enemy, arena);
        if (arena->stage == 5)
        {
            ENEMY_PHASE(enemy) = ARENA_STATE_CLEAR_WAIT;
        }
        else
        {
            Sub_08029E54(SOUND_ARENA_RISE);
            ENEMY_PHASE(enemy) = ARENA_STATE_RISE;
        }
        break;
    case ARENA_STATE_FIGHT:
        if (Sub_08083EA0(enemy, arena) != TRUE)
            break;
        if (arena->stage == 6)
            ENEMY_PHASE(enemy) = ARENA_STATE_BOSS_DEFEATED;
        else
            ENEMY_PHASE(enemy) = ARENA_STATE_SPAWN;
        break;
    case ARENA_STATE_RISE:
        switch (Sub_08083E44(enemy, arena))
        {
        case 0:
            break;
        case 1:
            Sub_08083F50(enemy, arena);
            arena->stage++;
            Sub_08083DEC(enemy, arena, 1);
            ENEMY_PHASE(enemy) = ARENA_STATE_FIGHT;
            Sub_0802A0B0(SOUND_ARENA_RISE);
            break;
        case 2:
            Sub_08083E18(enemy, arena);
            break;
        }
        break;
    case ARENA_STATE_CLEAR_WAIT:
        if (arena->clearTimer < 165)
        {
            arena->clearTimer++;
            break;
        }
        arena->clearTimer = 165;
        switch (Sub_080118A8(enemy->gs))
        {
        case 0:
        case 1:
        case 15:
            arena->timer = 0;
            Sub_0806763C(enemy->gs, 1, 0);
            Sub_08017780(enemy->gs);
            Sub_08017C24(enemy->gs, 3);
            Sub_08017C24(enemy->gs, 0);
            GameState_InitLockFlags(enemy->gs, 1);
            if (Sub_080304C8(enemy->gs) == 2)
                Sub_0802140C(enemy->gs, 0);
            else
                Sub_0802140C(enemy->gs, 1);
            ENEMY_PHASE(enemy) = ARENA_STATE_CLEAR_POSE;
            break;
        }
        break;
    case ARENA_STATE_CLEAR_POSE:
        if (arena->timer == 0)
        {
            Sub_08017780(enemy->gs);
            Sub_08017C24(enemy->gs, 3);
            Sub_08017C24(enemy->gs, 0);
            Sub_08029DF4(1);
            GameState_InitLockFlags(enemy->gs, 1);
            if (Sub_080304C8(enemy->gs) == 2)
                Sub_0802140C(enemy->gs, 0);
            else
                Sub_0802140C(enemy->gs, 1);
        }
        else if (arena->timer >= 20)
        {
            Sub_080117BC(enemy->gs, &arena->player);
            if (arena->player.x < arena->area.right - 32)
                Sub_0802140C(enemy->gs, 7);
            else
                Sub_0802140C(enemy->gs, 6);
            ENEMY_PHASE(enemy) = ARENA_STATE_WALK_IN;
            arena->timer = 0;
            break;
        }
        arena->timer++;
        break;
    case ARENA_STATE_WALK_IN:
        Sub_080117BC(enemy->gs, &arena->player);
        if (arena->player.x < arena->area.right - 32)
        {
            if (arena->player.x + 4 >= arena->area.right - 32)
            {
                Sub_08030190(enemy->gs, arena->area.right - 32, arena->player.y);
                ENEMY_PHASE(enemy) = ARENA_STATE_CUTSCENE;
            }
            else
            {
                Sub_08030190(enemy->gs, arena->player.x + 4, arena->player.y);
            }
        }
        else
        {
            if (arena->player.x - 4 <= arena->area.right - 32)
            {
                Sub_08030190(enemy->gs, arena->area.right - 32, arena->player.y);
                ENEMY_PHASE(enemy) = ARENA_STATE_CUTSCENE;
            }
            else
            {
                Sub_08030190(enemy->gs, arena->player.x - 4, arena->player.y);
            }
        }
        break;
    case ARENA_STATE_CUTSCENE:
        if (arena->timer == 0)
        {
            Sub_0801199C(enemy->gs, 2);
            Sub_0802140C(enemy->gs, 0);
        }
        else if (arena->timer == 12)
        {
            Sub_08029E54(SOUND_ARENA_RISE);
        }
        else if (arena->timer == 30)
        {
            if (Sub_08083E44(enemy, arena) != 1)
                break;
            Sub_0802BB84();
            Sub_080DEA2C();
        }
        else if (arena->timer == 31)
        {
            Sub_0806B820(enemy->gs, 0);
            Sub_0802A0B0(SOUND_ARENA_RISE);
        }
        else if (arena->timer == 32)
        {
            if (!Sub_0806B864())
            {
                Sub_0806763C(enemy->gs, 0, 0);
                arena->timer++;
            }
            break;
        }
        else if (arena->timer == 33)
        {
            if (Sub_08067784() == 1)
                break;
            arena->effectTilesLoaded = TRUE;
            SparkFx_AllocTiles();
            ChargeFx_AllocTiles();
            Sub_080762F8(enemy->gs, MUSIC_ARENA_BOSS);
            Sub_08083F50(enemy, arena);
            arena->stage++;
            Sub_08083DEC(enemy, arena, 2);
            Sub_08083E18(enemy, arena);
            GameState_ResetLockFlags(enemy->gs);
            ENEMY_PHASE(enemy) = ARENA_STATE_FIGHT;
            arena->timer = 0;
            break;
        }
        arena->timer++;
        break;
    case ARENA_STATE_BOSS_DEFEATED:
        arena->effectTilesLoaded = FALSE;
        if (arena->timer >= 45)
        {
            switch (Sub_080118A8(enemy->gs))
            {
            case 0:
            case 1:
            case 15:
                Sub_08017780(enemy->gs);
                Sub_08017C24(enemy->gs, 3);
                Sub_08017C24(enemy->gs, 0);
                GameState_InitLockFlags(enemy->gs, 1);
                Sub_080117BC(enemy->gs, &arena->player);
                if (arena->player.x < arena->exitX)
                    Sub_0802140C(enemy->gs, 7);
                else
                    Sub_0802140C(enemy->gs, 6);
                ENEMY_PHASE(enemy) = ARENA_STATE_WALK_OUT;
                break;
            }
            break;
        }
        if (arena->timer == 0)
            Sub_0806763C(enemy->gs, 1, 0);
        arena->timer++;
        break;
    case ARENA_STATE_WALK_OUT:
        Sub_080117BC(enemy->gs, &arena->player);
        if (arena->player.x < arena->exitX)
        {
            if (arena->player.x + 4 >= arena->exitX)
            {
                Sub_08030190(enemy->gs, arena->exitX, arena->player.y);
                ENEMY_TIMER(enemy) = 0;
                ENEMY_PHASE(enemy) = ARENA_STATE_LEAVE;
            }
            else
            {
                Sub_08030190(enemy->gs, arena->player.x + 4, arena->player.y);
            }
        }
        else
        {
            if (arena->player.x - 4 <= arena->exitX)
            {
                Sub_08030190(enemy->gs, arena->exitX, arena->player.y);
                ENEMY_TIMER(enemy) = 0;
                ENEMY_PHASE(enemy) = ARENA_STATE_LEAVE;
            }
            else
            {
                Sub_08030190(enemy->gs, arena->player.x - 4, arena->player.y);
            }
        }
        break;
    case ARENA_STATE_LEAVE:
        if (ENEMY_TIMER(enemy) == 0)
        {
            if (Sub_080304C8(enemy->gs) == 2)
                Sub_0802140C(enemy->gs, 0);
            else
                Sub_0802140C(enemy->gs, 1);
            ENEMY_TIMER(enemy)++;
        }
        else if (++ENEMY_TIMER(enemy) > 30)
        {
            Sub_08029E54(SOUND_ARENA_BREAK);
            Sub_08029E54(SOUND_ARENA_BLAST);
            Sub_080DED6C();
            Sub_08010A64(1, 0, 1, 0);
            ENEMY_PHASE(enemy) = ARENA_STATE_FADE;
        }
        break;
    case ARENA_STATE_FADE:
        if (Sub_080DED7C() == 0)
        {
            Sub_08073364(enemy->gs, 0x35, 0xFF, &warpPos, NULL);
            ENEMY_PHASE(enemy) = ARENA_STATE_DONE;
        }
        break;
    case ARENA_STATE_DONE:
        break;
    }
}

// 0x08084760
void Sub_08084760(struct Enemy *enemy)
{
}

// 0x08084764
void Sub_08084764(struct Enemy *enemy)
{
    struct Arena *arena = ENEMY_WORK(enemy, Arena);

    arena->savedX[0] = Bg_GetX(0);
    arena->savedY[0] = Bg_GetY(0);
    arena->savedX[1] = Bg_GetX(3);
    arena->savedY[1] = Bg_GetY(3);
    Sub_0802A0B0(SOUND_ARENA_RISE);
}

// 0x08084798
void Sub_08084798(struct Enemy *enemy)
{
    struct Arena *arena = ENEMY_WORK(enemy, Arena);
    s32 i;

    Dma_RequestFill(0, (void *)(VRAM + 0x8000), 0x4000, DMA_REQUEST_32BIT);
    Bg_LoadTiles(0, gUnk_08392620, 0xE0, 0);
    for (i = 0; i < ARENA_BG_COUNT; i++)
    {
        if (gUnk_08394700[arena->stage - 1][i] != NULL)
            Bg_LoadTilemap(i == 0 ? 0 : 3, gUnk_08394700[arena->stage - 1][i], 0x800, 0);
    }
    Sub_08018E94(gUnk_08234A6C, 0xA0, 32);
    Bg_ShowAndSync(0);
    if (arena->entered == TRUE)
        Bg_ShowAndSync(3);
    Bg_ChangeX(0, arena->savedX[0], 0);
    Bg_ChangeX(3, arena->savedX[1], 0);
    Bg_ChangeY(0, arena->savedY[0], 0);
    Bg_ChangeY(3, arena->savedY[1], 0);
    Sub_08084020(enemy);
    if (ENEMY_PHASE(enemy) == ARENA_STATE_RISE)
        Sub_08029E54(SOUND_ARENA_RISE);
    if (arena->effectTilesLoaded == TRUE)
    {
        SparkFx_ReloadTiles();
        ChargeFx_ReloadTiles();
    }
}

// 0x08084868
void Sub_08084868(struct GameState *gs, u32 paletteId)
{
    struct PaletteTint *tint = AllocZeroed(sizeof(struct PaletteTint));

    tint->gs = gs;
    tint->paletteId = paletteId;
    Task_Create(Sub_08084890, tint, 0x5808);
}

// 0x08084890
void Sub_08084890(struct Task *task, void *arg)
{
    struct PaletteTint *tint = arg;
    u32 paletteNum;
    s32 level;

    if (GameState_AreTasksStopped(tint->gs))
    {
        Free(arg);
        Task_Destroy(task);
        return;
    }
    if (Sub_08019B6C() == 1 || !Sub_08019B88() || GameState_IsMenuReady(tint->gs) == TRUE)
    {
        tint->level = -1;
        return;
    }
    paletteNum = Sub_080128C8(tint->paletteId);
    if (paletteNum == PALETTE_NONE)
        return;
    level = Sub_08019B78();
    if (level != tint->level)
    {
        tint->level = level;
        Sub_080199F0(paletteNum * 16 + 0x100, 16, level, 0);
    }
}

// 0x0808490C
void Sub_0808490C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Lift *lift = ENEMY_WORK(enemy, Lift);

    enemy->fixedPos.y.part.pixel -= LIFT_HEIGHT;
    lift->lastPos = enemy->spawnPos;
    lift->gear = LIFT_GEAR_NONE;
    lift->dir = 2;
    Sub_08085064(enemy, lift);
    Sub_08084DE0(enemy, lift);
    Sub_08084E80(enemy, lift, FALSE);
    Sub_08084F0C(enemy, lift);
}

// 0x08084954
void Sub_08084954(struct Enemy *enemy)
{
    struct Lift *lift = ENEMY_WORK(enemy, Lift);
    struct MapOffset player;
    struct PlatformRider *rider;
    struct Enemy *platform;
    s32 state;
    s32 i;

    enemy->prevPos = enemy->pos;
    Sub_08024240(enemy);
    if (!lift->active)
    {
        if (++ENEMY_TIMER(enemy) > 30)
        {
            ENEMY_WAIT(enemy) = ENEMY_PHASE(enemy);
            lift->active = TRUE;
        }
    }
    else
    {
        lift->lastPos = enemy->pos;
    }
    if (lift->active)
        Sub_08084D14(enemy, lift);
    state = gUnk_0839DE1C[ENEMY_PHASE(enemy)](enemy, lift);
    if (state == LIFT_STATE_REMOVE)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    if (state != LIFT_STATE_KEEP)
        Sub_08084FF0(enemy, state);
    Sub_08084E80(enemy, lift, FALSE);
    if (Sub_08084F0C(enemy, lift) == TRUE)
    {
        lift->sparkTimer++;
        if (!lift->active || !lift->rising)
        {
            if (lift->sparkTimer > 4)
            {
                u32 kind;

                lift->sparkTimer = 0;
                kind = 0;
                for (i = 0; i < gUnk_0839ED00; i++)
                    Sub_0807E46C(&gUnk_0839EC6C, enemy->pos.x, enemy->spawnPos.y, kind << 16 | i, &lift->sparkTileNum);
            }
        }
        else
        {
            if (lift->sparkTimer > 4)
            {
                u32 kind;

                lift->sparkTimer = 0;
                kind = 1;
                for (i = 0; i < gUnk_0839ED00; i++)
                    Sub_0807E46C(&gUnk_0839EC6C, enemy->pos.x, enemy->spawnPos.y, kind << 16 | i, &lift->sparkTileNum);
            }
        }
    }
    rider = Sub_080305C0(enemy->gs);
    platform = NULL;
    Sub_080117BC(enemy->gs, &player);
    if (rider != NULL)
        platform = Sub_080560D8(rider);
    if (platform != NULL || enemy->gs->playerPos.y <= enemy->body.top || player.y <= enemy->body.top)
        Sub_080240F8(enemy);
}

// 0x08084AE0
void Sub_08084AE0(struct Enemy *enemy)
{
    Sub_08084E60(enemy, ENEMY_WORK(enemy, Lift));
}

// 0x08084AF0
void Sub_08084AF0(struct Enemy *enemy)
{
    Sub_08084E60(enemy, ENEMY_WORK(enemy, Lift));
}

// 0x08084B00
void Sub_08084B00(struct Enemy *enemy)
{
    struct Lift *lift = ENEMY_WORK(enemy, Lift);

    Sub_08085064(enemy, lift);
    Sub_08084DE0(enemy, lift);
    Sub_08084E80(enemy, lift, TRUE);
    Sub_08084F0C(enemy, lift);
}

// 0x08084B30
s32 Sub_08084B30(struct Enemy *enemy, struct Lift *lift)
{
    if (lift->gear != LIFT_GEAR_NONE)
    {
        if (!Sub_0802A03C())
            Sub_08029E54(SOUND_LIFT);
        return LIFT_STATE_MOVE;
    }
    return LIFT_STATE_KEEP;
}

// 0x08084B5C
s32 Sub_08084B5C(struct Enemy *enemy, struct Lift *lift)
{
    s32 gear;
    s32 dir;

    lift->atLimit = FALSE;
    gear = lift->gear;
    dir = lift->dir;
    if (gear == LIFT_GEAR_NONE)
    {
        if (!Sub_0802A03C())
            Sub_08029E54(SOUND_LIFT);
        lift->shake = 0;
        return LIFT_STATE_RETURN;
    }
    switch (ENEMY_STEP(enemy))
    {
    case 0:
    {
        struct EnemyVec delta;

        delta.x.fixed = 0;
        delta.y.fixed = 0;
        if (dir == 1)
        {
            delta.x.fixed = gUnk_0839D958[gear];
            Sub_08085004(enemy, lift, &delta);
            if (enemy->fixedPos.x.part.pixel - enemy->spawnPos.x > LIFT_RANGE)
            {
                enemy->fixedPos.x.fixed = 0;
                enemy->fixedPos.x.part.pixel = enemy->spawnPos.x + LIFT_RANGE;
                lift->atLimit = TRUE;
                lift->limitDir = dir;
                lift->shake = 0;
                ENEMY_STEP(enemy)++;
            }
        }
        else
        {
            delta.x.fixed = -gUnk_0839D958[gear];
            Sub_08085004(enemy, lift, &delta);
            if (enemy->spawnPos.x - enemy->fixedPos.x.part.pixel > LIFT_RANGE)
            {
                enemy->fixedPos.x.fixed = 0;
                enemy->fixedPos.x.part.pixel = enemy->spawnPos.x - LIFT_RANGE;
                lift->atLimit = TRUE;
                lift->limitDir = dir;
                lift->shake = 0;
                ENEMY_STEP(enemy)++;
            }
        }
        break;
    }
    case 1:
        if (lift->limitDir != dir)
        {
            lift->shake = 0;
            ENEMY_STEP(enemy)--;
        }
        else if (dir == 1)
        {
            if (lift->shake == 0)
                lift->shake = -2;
            else
                lift->shake = 0;
        }
        else
        {
            if (lift->shake == 0)
                lift->shake = 2;
            else
                lift->shake = 0;
        }
        break;
    }
    return LIFT_STATE_KEEP;
}

// 0x08084C7C
s32 Sub_08084C7C(struct Enemy *enemy, struct Lift *lift)
{
    s32 done = 0;
    s32 gear = lift->gear;
    struct EnemyVec delta;

    if (lift->atLimit == TRUE && gear == LIFT_GEAR_NONE)
        lift->atLimit = FALSE;
    if (!lift->atLimit && gear != LIFT_GEAR_NONE)
        return LIFT_STATE_MOVE;
    delta.x.fixed = 0;
    delta.y.fixed = 0;
    if (enemy->fixedPos.x.part.pixel > enemy->spawnPos.x)
    {
        delta.x.fixed = -0x3000;
        Sub_08085004(enemy, lift, &delta);
        if (enemy->fixedPos.x.part.pixel <= enemy->spawnPos.x)
            done++;
    }
    else
    {
        delta.x.fixed = 0x3000;
        Sub_08085004(enemy, lift, &delta);
        if (enemy->fixedPos.x.part.pixel >= enemy->spawnPos.x)
            done++;
    }
    if (done > 0)
    {
        enemy->fixedPos.x.fixed = 0;
        enemy->fixedPos.x.part.pixel = enemy->spawnPos.x;
        return LIFT_STATE_IDLE;
    }
    return LIFT_STATE_KEEP;
}

// 0x08084D14
bool32 Sub_08084D14(struct Enemy *enemy, struct Lift *lift)
{
    switch (lift->liftStep)
    {
    case 0:
        lift->rising = TRUE;
        lift->liftStep++;
        // fallthrough
    case 1:
        enemy->fixedPos.y.fixed -= 0x20000;
        if (enemy->fixedPos.y.part.pixel <= enemy->spawnPos.y - LIFT_HEIGHT_MAX)
        {
            enemy->fixedPos.y.fixed = 0;
            enemy->fixedPos.y.part.pixel = enemy->spawnPos.y - LIFT_HEIGHT_MAX;
            lift->liftStep++;
        }
        break;
    case 2:
        enemy->fixedPos.y.fixed += gUnk_0839D964[Mod(lift->liftTimer, 1)];
        if (++lift->liftTimer > 30)
        {
            lift->rising = FALSE;
            lift->liftStep++;
        }
        break;
    case 3:
        enemy->fixedPos.y.fixed += 0x20000;
        if (enemy->fixedPos.y.part.pixel >= enemy->spawnPos.y - LIFT_HEIGHT)
        {
            enemy->fixedPos.y.fixed = 0;
            enemy->fixedPos.y.part.pixel = enemy->spawnPos.y - LIFT_HEIGHT;
            lift->liftStep++;
        }
        break;
    default:
        lift->liftStep = 0;
        lift->liftTimer = 0;
        lift->active = FALSE;
        ENEMY_TIMER(enemy) = 0;
        return TRUE;
    }
    return FALSE;
}

// 0x08084DE0
void Sub_08084DE0(struct Enemy *enemy, struct Lift *lift)
{
    struct SpriteTemplate tpl = {10, 3, 5};
    s32 i;

    lift->sprites[0] = Sub_0801AF20(enemy, 10);
    lift->sprites[0]->oam.bits.priority = 3;
    tpl.paletteNum = lift->sprites[0]->oam.bits.paletteNum;
    for (i = 1; i < LIFT_SPRITE_COUNT; i++)
    {
        lift->sprites[i] = (struct SpriteObj *)Sprite_CreateWithAnim(&tpl, enemy->pos.x, enemy->pos.y, 0x96);
        SET_TILE(lift->sprites[i], lift->sprites[0]->tileNum + 8);
        SpriteAnim_Start(lift->sprites[i], 0, 0);
        lift->sprites[i]->useCamera = TRUE;
    }
}

// 0x08084E60
void Sub_08084E60(struct Enemy *enemy, struct Lift *lift)
{
    s32 i;

    Sub_0801B064(lift->sprites[0]);
    for (i = 1; i < LIFT_SPRITE_COUNT; i++)
        CLEAR_SPRITE(lift->sprites[i]);
}

// 0x08084E80
void Sub_08084E80(struct Enemy *enemy, struct Lift *lift, u32 redraw)
{
    u32 offset;

    if (!redraw)
    {
        ENEMY_ANIM_STEP(enemy)++;
        if (ENEMY_ANIM_STEP(enemy) <= 2)
            return;
        ENEMY_ANIM_STEP(enemy) = 0;
        ENEMY_ANIM(enemy)++;
        if (ENEMY_ANIM(enemy) > 3)
            ENEMY_ANIM(enemy) = 0;
    }
    offset = lift->sprites[0]->tileNum * 32;
    Dma_RequestCopy(&gUnk_0839D968[ENEMY_ANIM(enemy)][0], (void *)(VRAM + 0x10000 + offset), 0x100, DMA_REQUEST_32BIT);
    Dma_RequestCopy(&gUnk_0839D968[ENEMY_ANIM(enemy)][0x80], (void *)(VRAM + 0x10100 + offset), 0x80, DMA_REQUEST_32BIT);
    Dma_RequestCopy(&gUnk_0839D968[ENEMY_ANIM(enemy)][0x80], (void *)(VRAM + 0x10180 + offset), 0x80, DMA_REQUEST_32BIT);
}

// 0x08084F0C
bool32 Sub_08084F0C(struct Enemy *enemy, struct Lift *lift)
{
    struct MapRect view;
    struct MapRect rect;
    bool32 visible = FALSE;
    s32 i;

    enemy->pos.x = enemy->fixedPos.x.part.pixel + lift->shake;
    enemy->pos.y = enemy->fixedPos.y.part.pixel;
    for (i = 0; i < LIFT_SPRITE_COUNT; i++)
    {
        lift->sprites[i]->x = enemy->pos.x;
        lift->sprites[i]->y = enemy->pos.y + (i * 2 + 1) * 16;
    }
    Sub_0800E014(enemy->gs, &view);
    for (i = 0; i < LIFT_SPRITE_COUNT; i++)
    {
        Sub_08012B84(&rect, lift->sprites[i]->x - 24, lift->sprites[i]->y - 24, lift->sprites[i]->x + 24, lift->sprites[i]->y + 24);
        if (!Sub_08012D78(&rect, &view))
        {
            lift->sprites[i]->hidden = TRUE;
        }
        else
        {
            lift->sprites[i]->hidden = FALSE;
            visible = TRUE;
        }
    }
    Sub_08012B84(&enemy->body, enemy->pos.x - 7, enemy->pos.y, enemy->pos.x + 7, enemy->pos.y + 16);
    enemy->drillRect = enemy->hitRect = enemy->body;
    return visible;
}

// 0x08084FF0
void Sub_08084FF0(struct Enemy *enemy, u32 state)
{
    ENEMY_PHASE(enemy) = state;
    ENEMY_STEP(enemy) = 0;
    ENEMY_COUNT2(enemy) = 0;
}

// 0x08085004
bool32 Sub_08085004(struct Enemy *enemy, struct Lift *lift, const struct EnemyVec *delta)
{
    struct MapRect player;
    struct MapRect rect;
    s32 x;
    s32 y;

    Sub_0802E590(enemy->gs, &player, 0);
    x = enemy->fixedPos.x.fixed + delta->x.fixed;
    y = enemy->fixedPos.y.fixed + delta->y.fixed;
    Sub_08012B84(&rect, (x >> 16) - 15, y >> 16, (x >> 16) + 15, enemy->spawnPos.y);
    Sub_08012D78(&rect, &player);
    enemy->fixedPos.x.fixed += delta->x.fixed;
    enemy->fixedPos.y.fixed += delta->y.fixed;
    return TRUE;
}

// 0x08085064
void Sub_08085064(struct Enemy *enemy, struct Lift *lift)
{
    lift->sparkTileNum = Sub_08048684();
    Dma_RequestCopy(gUnk_0839DD68, (void *)(VRAM + 0x10000 + lift->sparkTileNum * 32), 0x80, DMA_REQUEST_32BIT);
}
