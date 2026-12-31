#include "engine_1d940.h"
#include "game_state.h"
#include "dma_heap.h"
#include "math_rng.h"
#include "engine_1e004.h"

#define OBJ_VRAM_ADDR(tile)  ((void *)(0x06010000 + (tile) * 32))
#define OBJ_TILE_ADDR(tile)  ((struct ObjTile *)OBJ_VRAM_ADDR(tile))
#define HUD_FRAME_TILE       370
#define HUD_LABEL_TILE       392
#define HUD_TANKS_TILE       386
#define HUD_PALETTE_OFFSET   0x120
#define HUD_TASK_PRIORITY    0x5801
#define PULSE_TASK_PRIORITY  0x5806

#define BAR_LENGTH           5     // columns
#define BAR_COLUMN_ENERGY    20
#define BAR_LEFT_COLUMNS     3     // columns in the first sprite

// Tiles of a bar column (pairs in gEnergyHudBarTiles)
#define BAR_FULL             0
#define BAR_OVER_HALF        2
#define BAR_HALF             4
#define BAR_UNDER_HALF       6
#define BAR_LAST             8     // almost out of energy
#define BAR_EMPTY            10

extern void Sub_08018E94(const void *palette, u16 offset, u32 size);        // Load palette
extern void Sub_08029E54(u16 sound);                                        // Play a sound
extern s32 Div(s32 num, s32 denom);

static const struct MapOffset sPartOffsets[ENERGY_HUD_SPRITE_COUNT] =
{
    { 0,  0},
    {32,  0},
    {51,  8},
    {71,  8},
    { 8, 12},
    {32, 12},
};

// 0x0801D940 (load object tiles)
void Sub_0801D940(const void *tiles, u16 tile, u16 size)
{
    Dma_RequestCopy(tiles, OBJ_VRAM_ADDR(tile), size, DMA_REQUEST_32BIT);
}

// 0x0801D95C
u32 Sub_0801D95C(u32 value, u32 maxValue)
{
    return value * ENERGY_MAX / maxValue;
}

// 0x0801D96C (energy to show while counting between two values)
u32 Sub_0801D96C(u32 oldValue, u32 value, u32 maxValue, s16 timer)
{
    u32 current;

    oldValue *= 100;
    value *= 100;
    maxValue *= 100;
    if (oldValue > value)
        current = value + (oldValue - value) * (ENERGY_COUNT_TIME - timer) / ENERGY_COUNT_TIME;
    else
        current = oldValue + (value - oldValue) * timer / ENERGY_COUNT_TIME;
    return Sub_0801D95C(current, maxValue);
}

// 0x0801D9B8 (create the sprites)
void Sub_0801D9B8(struct EnergyHud *hud)
{
    struct SpriteTemplate templates[ENERGY_HUD_SPRITE_COUNT] =
    {
        {6, 1, 2},
        {6, 1, 2},
        {2, 1, 2},
        {9, 1, 2},
        {5, 1, 2},
        {4, 1, 2},
    };
    struct SpriteObj *sprites[ENERGY_HUD_SPRITE_COUNT];
    s32 i;

    for (i = 0; i < ENERGY_HUD_SPRITE_COUNT; i++)
    {
        sprites[i] = (struct SpriteObj *)Sprite_CreateWithAnim(&templates[i], 80, 80, 24);
        SpriteAnim_Start(sprites[i], 0, 0);
        sprites[i]->hidden = FALSE;
        hud->sprites[i] = sprites[i];
    }
    Sprite_SetTileNum((struct Sprite *)sprites[0], HUD_FRAME_TILE);
    Sprite_SetTileNum((struct Sprite *)sprites[1], HUD_FRAME_TILE + 8);
    Sprite_SetTileNum((struct Sprite *)sprites[2], HUD_LABEL_TILE);
    Sprite_SetTileNum((struct Sprite *)sprites[3], HUD_LABEL_TILE + 16);
    Sprite_SetTileNum((struct Sprite *)sprites[4], HUD_TANKS_TILE);
    Sprite_SetTileNum((struct Sprite *)sprites[5], HUD_TANKS_TILE + 4);
    Dma_RequestFill(0, OBJ_VRAM_ADDR(HUD_TANKS_TILE), 6 * 32, DMA_REQUEST_32BIT);
    Dma_RequestCopy(gUnk_082EBDA0, OBJ_VRAM_ADDR(337), 16 * 32, DMA_REQUEST_32BIT);
}

struct ObjTile
{
    u8 data[32];
};

// 0x0801DA84 (draw the bar and the tanks)
void Sub_0801DA84(struct EnergyHud *hud, u16 energy)
{
    s32 rest = energy % ENERGY_PER_TANK;
    s32 tanks = energy / ENERGY_PER_TANK;
    s16 x, y;
    u8 columns[BAR_LENGTH * 2];
    struct ObjTile *top, *bottom;
    struct ObjTile *icon;
    u32 tile;
    s32 column, left, fullTanks;
    s32 i, topCount, bottomCount;

    if (rest == 0 && tanks > 0)
    {
        rest = ENERGY_PER_TANK;
        tanks--;
    }
    x = hud->pos.x;
    y = hud->pos.y;

    memset(columns, BAR_EMPTY, sizeof(columns));
    left = rest;
    column = 0;
    do
    {
        if (left >= BAR_COLUMN_ENERGY)
            columns[column] = BAR_FULL;
        else if (left > 10)
            columns[column] = BAR_OVER_HALF;
        else if (left > 9)
            columns[column] = BAR_HALF;
        else if (left > 0)
            columns[column] = BAR_UNDER_HALF;
        else
            columns[column] = BAR_EMPTY;
        left -= BAR_COLUMN_ENERGY;
        column++;
        if (left <= 0)
            goto filled;  // a break here changes the loop layout
    } while (column != BAR_LENGTH);
filled:
    if (rest > 0 && rest <= 5 && tanks == 0)
        columns[0] = BAR_LAST;

    // The bar spans two sprites; the first one starts with the frame
    tile = hud->sprites[0]->oam.bits.tileNum + 1;
    top = OBJ_TILE_ADDR(tile);
    bottom = OBJ_TILE_ADDR(tile) + 4;
    topCount = bottomCount = 0;
    for (i = 0; i < BAR_LEFT_COLUMNS; i++)
    {
        Dma_RequestCopy(&gEnergyHudBarTiles[columns[i] * 32], &top[topCount], sizeof(*top), DMA_REQUEST_32BIT);
        topCount++;
        Dma_RequestCopy(&gEnergyHudBarTiles[(columns[i] + 1) * 32], &bottom[bottomCount], sizeof(*bottom), DMA_REQUEST_32BIT);
        bottomCount++;
    }
    tile = hud->sprites[1]->oam.bits.tileNum;
    top = OBJ_TILE_ADDR(tile);
    bottom = OBJ_TILE_ADDR(tile) + 4;
    topCount = bottomCount = 0;
    for (; i < BAR_LENGTH; i++)
    {
        Dma_RequestCopy(&gEnergyHudBarTiles[columns[i] * 32], &top[topCount], sizeof(*top), DMA_REQUEST_32BIT);
        topCount++;
        Dma_RequestCopy(&gEnergyHudBarTiles[(columns[i] + 1) * 32], &bottom[bottomCount], sizeof(*bottom), DMA_REQUEST_32BIT);
        bottomCount++;
    }

    // A row of icons for the full and the empty tanks
    fullTanks = tanks;
    for (i = 0, icon = OBJ_TILE_ADDR(HUD_TANKS_TILE); i < ENERGY_TANKS_MAX; i++)
    {
        if (fullTanks > 0)
        {
            Dma_RequestCopy(gEnergyHudFullTankTiles, icon, sizeof(*icon), DMA_REQUEST_32BIT);
            fullTanks--;
        }
        else
        {
            if (i >= hud->gs->energyTanks)
                goto drawn;
            Dma_RequestCopy(gEnergyHudEmptyTankTiles, icon, sizeof(*icon), DMA_REQUEST_32BIT);
        }
        icon++;
    }

drawn:
    for (i = 0; i < ARRAY_COUNT(sPartOffsets); i++)
    {
        hud->sprites[i]->x = x + sPartOffsets[i].x;
        hud->sprites[i]->y = y + sPartOffsets[i].y;
        hud->sprites[i]->offsetX = hud->offset.x;
        hud->sprites[i]->offsetY = hud->offset.y;
    }
}

// 0x0801DC5C (free the sprites)
void Sub_0801DC5C(struct EnergyHud *hud)
{
    s32 i;

    for (i = 0; i < ENERGY_HUD_SPRITE_COUNT; i++)
        Sprite_Clear((struct Sprite *)hud->sprites[i]);
}

// 0x0801DC78
void Sub_0801DC78(struct Task *task)
{
    struct EnergyHud *hud = Task_GetArg(task);

    Sub_0801DC5C(hud);
    Task_Destroy(task);
    Free(hud);
    gEnergyHud = NULL;
}

// 0x0801DCA4 (energy display task)
void Sub_0801DCA4(struct Task *task, struct EnergyHud *hud)
{
    if (GameState_AreTasksStopped(hud->gs) == TRUE)
    {
        Sub_0801DC78(task);
        return;
    }
    if (Sub_0800B234(hud->gs, 0xFFFF) == TRUE)
        return;

    switch (hud->state)
    {
    case ENERGY_HUD_INIT:
        hud->state = ENERGY_HUD_IDLE;
        break;
    case ENERGY_HUD_COUNT:
        Sub_0801DD1C(hud);
        break;
    case ENERGY_HUD_IDLE:
        Sub_0801DD60(hud);
        break;
    case ENERGY_HUD_DEMO:
        Sub_0801DD1C(hud);
        if (hud->state != ENERGY_HUD_DEMO)
        {
            Sub_0801DE14(ENERGY_MAX, 0);
            hud->state = ENERGY_HUD_DEMO;
        }
        break;
    }
}

// 0x0801DD1C
void Sub_0801DD1C(struct EnergyHud *hud)
{
    hud->timer++;
    hud->level = Sub_0801D96C(hud->oldValue, hud->value, hud->maxValue, hud->timer);
    if (hud->timer >= ENERGY_COUNT_TIME)
    {
        hud->timer = 0;
        hud->state = ENERGY_HUD_IDLE;
    }
    if (hud->prevLevel != hud->level)
        hud->prevLevel = hud->level;
    Sub_0801DA84(hud, hud->level);
}

// 0x0801DD60
void Sub_0801DD60(struct EnergyHud *hud)
{
    hud->level = Sub_0801D95C(hud->gs->energy, ENERGY_MAX);
    Sub_0801DA84(hud, hud->level);
}

// 0x0801DD84 (create the energy display)
void Sub_0801DD84(struct GameState *gs)
{
    struct EnergyHud *hud = AllocZeroed(sizeof(*hud));

    Task_Create((TaskFunc)Sub_0801DCA4, hud, HUD_TASK_PRIORITY);
    gEnergyHud = hud;
    hud->gs = gs;
    hud->state = ENERGY_HUD_INIT;
    hud->pos.x = 104;
    hud->pos.y = 8;
    Sub_0801D940(gEnergyHudFrameTiles, HUD_FRAME_TILE, 0x200);
    Sub_0801D940(gEnergyHudLabelTiles, HUD_LABEL_TILE, 0x280);
    Sub_08018E94(gEnergyHudPalette, HUD_PALETTE_OFFSET, 32);
    Sub_0801D9B8(hud);
    Sub_0801DA84(hud, Sub_0801D95C(hud->gs->energy, ENERGY_MAX));
}

// 0x0801DE14 (start counting to a new value)
void Sub_0801DE14(u16 oldEnergy, u16 energy)
{
    struct EnergyHud *hud = gEnergyHud;

    hud->timer = 0;
    hud->prevLevel = -1;
    hud->state = ENERGY_HUD_COUNT;
    hud->maxValue = ENERGY_MAX;
    // Losing energy shows on the first frame
    if (Div(oldEnergy, 5) > Div(energy, 5))
    {
        if (oldEnergy % 5 != 0)
        {
            oldEnergy -= oldEnergy % 5;
        }
        else
        {
            oldEnergy -= 5;
            if (oldEnergy < energy)
                oldEnergy = energy;
        }
    }
    hud->oldValue = oldEnergy;
    hud->value = energy;
    if (energy > ENERGY_MAX)
        hud->value = ENERGY_MAX;
}

// 0x0801DE88 (change the player's energy; TRUE once it runs out)
bool32 Sub_0801DE88(s16 amount)
{
    s16 *energy;
    struct ScreenPulse *pulse;
    s16 maxEnergy;
    s16 oldEnergy;
    bool32 result;

    if (gEnergyHud->state == ENERGY_HUD_INIT)
        return FALSE;

    maxEnergy = (gEnergyHud->gs->energyTanks + 1) * ENERGY_PER_TANK;
    energy = &gEnergyHud->gs->energy;
    oldEnergy = *energy;
    *energy += amount;
    if (*energy > maxEnergy)
        *energy = maxEnergy;
    if (gEnergyHud->state != ENERGY_HUD_IDLE)
        oldEnergy = gEnergyHud->level;

    // Low energy warning
    if (amount < 0 && oldEnergy > ENERGY_LOW && *energy <= ENERGY_LOW && *energy > 0)
    {
        Sub_08029E54(304);
        if (Task_FindByFunc(Sub_0801E054) == NULL)
        {
            pulse = AllocZeroed(sizeof(*pulse));
            pulse->room = (struct Room *)gEnergyHud->gs;
            Task_Create(Sub_0801E054, pulse, PULSE_TASK_PRIORITY);
        }
    }
    if (*energy > 0)
    {
        Sub_0801DE14(oldEnergy, *energy);
        result = FALSE;
    }
    else
    {
        *energy = 0;
        Sub_0801DE14(oldEnergy, 0);
        result = TRUE;
    }
    return result;
}

// 0x0801DF44 (add energy tanks and refill the energy)
s32 Sub_0801DF44(s32 count)
{
    u8 *energyTanks = &gEnergyHud->gs->energyTanks;
    s32 tanks = *energyTanks;

    tanks += count;
    if (tanks > ENERGY_TANKS_MAX)
        tanks = ENERGY_TANKS_MAX;
    *energyTanks = tanks;
    Sub_0801DE88((tanks + 1) * ENERGY_PER_TANK - gEnergyHud->gs->energy);
    return tanks;
}

// 0x0801DF80 (free the sprites while another screen is shown)
void Sub_0801DF80(void)
{
    Sub_0801DC5C(gEnergyHud);
}

// 0x0801DF94 (and bring them back)
void Sub_0801DF94(void)
{
    Sub_0801D940(gEnergyHudFrameTiles, HUD_FRAME_TILE, 0x200);
    Sub_0801D940(gEnergyHudLabelTiles, HUD_LABEL_TILE, 0x280);
    Sub_08018E94(gEnergyHudPalette, HUD_PALETTE_OFFSET, 32);
    Sub_0801D9B8(gEnergyHud);
    Sub_0801DA84(gEnergyHud, gEnergyHud->level);
}

// 0x0801DFE4 (hide the bar and the tanks)
void Sub_0801DFE4(u32 hidden)
{
    gEnergyHud->sprites[0]->hidden = hidden;
    gEnergyHud->sprites[1]->hidden = hidden;
    gEnergyHud->sprites[4]->hidden = hidden;
    gEnergyHud->sprites[5]->hidden = hidden;
}
