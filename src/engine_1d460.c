#include "engine_1d460.h"
#include "dma_heap.h"
#include "math_rng.h"

#define OBJ_VRAM_ADDR(tile)  ((void *)(0x06010000 + (tile) * 32))
#define GAUGE_TILE           0x161
#define GAUGE_TILES_SIZE     0x160
#define GAUGE_TASK_PRIORITY  0x5800

extern void Sub_08018E94(const void *palette, u16 offset, u32 size);        // Load palette
extern bool32 Sub_0801C030(struct Enemy *enemy, u8 halfWidth, u8 halfHeight); // Is the enemy near the screen
extern bool8 Sub_0800DFC8(struct GameState *gs, s16 x, s16 y);              // Is the position near the screen

// 0x0801D460 (load object tiles)
void Sub_0801D460(const void *tiles, u16 tile, u16 size)
{
    Dma_RequestCopy(tiles, OBJ_VRAM_ADDR(tile), size, 0);
}

// 0x0801D47C (load an object palette)
void Sub_0801D47C(const void *palette, u8 slot)
{
    Sub_08018E94(palette, slot * 16 + 0x100, 32);
}

// 0x0801D494 (gauge level between two values, 0-16)
u8 Sub_0801D494(u16 oldValue, u16 value, u16 maxValue, s16 timer)
{
    u16 current;

    oldValue *= 16;
    value *= 16;
    maxValue *= 16;
    if (oldValue > value)
        current = value + (oldValue - value) * (GAUGE_DRAIN_TIME - timer) / GAUGE_DRAIN_TIME;
    else
        current = oldValue + (value - oldValue) * timer / GAUGE_DRAIN_TIME;
    return current * 16 / maxValue;
}

// 0x0801D4E8 (follow the enemy)
void Sub_0801D4E8(struct HitGauge *gauge)
{
    struct Enemy *enemy = gauge->enemy;

    if (enemy != NULL)
    {
        if (enemy->gs == NULL)
        {
            gauge->enemy = NULL;
        }
        else
        {
            gauge->pos.x = enemy->pos.x + gauge->offset.x;
            gauge->pos.y = enemy->pos.y + gauge->offset.y;
        }
    }
}

// 0x0801D510
struct SpriteObj *Sub_0801D510(void)
{
    struct SpriteTemplate template = {0, 1, 2};
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&template, 80, 80, 1);

    sprite->useCamera = TRUE;
    Sprite_SetTileNum((struct Sprite *)sprite, GAUGE_TILE);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

// 0x0801D550
void Sub_0801D550(struct SpriteObj *sprite, s16 x, s16 y, u8 frame)
{
    sprite->x = x;
    sprite->y = y;
    sprite->hidden = FALSE;
    SpriteAnim_Update(sprite, gGaugePartAnims[frame]);
}

// 0x0801D574
void Sub_0801D574(struct HitGauge *gauge)
{
    s32 i;

    for (i = 0; i < GAUGE_PART_COUNT; i++)
        gauge->sprites[i] = Sub_0801D510();
}

// 0x0801D590 (draw the gauge)
void Sub_0801D590(struct HitGauge *gauge, u8 level)
{
    struct GaugePart parts[GAUGE_PART_COUNT] =
    {
        {-16, -16, 0},
        { -8, -16, 1},
        {  0, -16, 2},
        {  8, -16, 3},
    };
    s32 i;
    s16 x, y;

    level *= GAUGE_PART_COUNT;
    for (i = 0, x = gauge->pos.x, y = gauge->pos.y; i < GAUGE_PART_COUNT; i++)
    {
        Sub_0801D550(gauge->sprites[i], x + parts[i].x, y + parts[i].y, gGaugePartFrames[parts[i].index + level]);
    }
}

// 0x0801D60C (hide the sprites)
void Sub_0801D60C(struct HitGauge *gauge)
{
    s32 i;

    for (i = 0; i < GAUGE_PART_COUNT; i++)
        gauge->sprites[i]->hidden = TRUE;
}

// 0x0801D624 (free the sprites)
void Sub_0801D624(struct HitGauge *gauge)
{
    s32 i;

    for (i = 0; i < GAUGE_PART_COUNT; i++)
        Sub_0801B04C(gauge->sprites[i]);
}

// 0x0801D640
void Sub_0801D640(struct Task *task)
{
    struct HitGauge *gauge = Task_GetArg(task);

    Sub_0801D624(gauge);
    Task_Destroy(task);
    Free(gauge);
    gHitGauge = NULL;
}

// 0x0801D66C (gauge task)
void Sub_0801D66C(struct Task *task, struct HitGauge *gauge)
{
    if (GameState_AreTasksStopped(gauge->gs) == TRUE)
    {
        Sub_0801D640(task);
        return;
    }
    if (Sub_0800B234(gauge->gs, 8) == TRUE)
        return;

    switch (gauge->state)
    {
    case GAUGE_STATE_INIT:
        Sub_0801D7AC(gauge);
        gauge->state = GAUGE_STATE_HIDDEN;
        break;
    case GAUGE_STATE_DRAIN:
        Sub_0801D6D4(gauge);
        break;
    case GAUGE_STATE_HOLD:
        Sub_0801D724(gauge);
        break;
    case GAUGE_STATE_HIDDEN:
        Sub_0801D7AC(gauge);
        break;
    }
}

// 0x0801D6D4
void Sub_0801D6D4(struct HitGauge *gauge)
{
    gauge->timer++;
    gauge->level = Sub_0801D494(gauge->oldValue, gauge->value, gauge->maxValue, gauge->timer);
    if (gauge->timer >= GAUGE_DRAIN_TIME)
    {
        gauge->timer = 0;
        gauge->state = GAUGE_STATE_HOLD;
    }
    if (gauge->prevLevel != gauge->level)
        gauge->prevLevel = gauge->level;
    Sub_0801D4E8(gauge);
    Sub_0801D590(gauge, gauge->level);
}

// 0x0801D724
void Sub_0801D724(struct HitGauge *gauge)
{
    if (++gauge->timer >= GAUGE_HOLD_TIME)
    {
        gauge->timer = 0;
        gauge->state = GAUGE_STATE_HIDDEN;
    }
    Sub_0801D4E8(gauge);
    Sub_0801D590(gauge, gauge->level);

    // Hide it early once its owner leaves the screen
    if (gauge->enemy != NULL)
    {
        if (!Sub_0801C030(gauge->enemy, (gauge->enemy->body.right - gauge->enemy->body.left) >> 1,
                          (gauge->enemy->body.bottom - gauge->enemy->body.top) >> 1))
            Sub_0801D7AC(gauge);
    }
    else
    {
        if (!Sub_0800DFC8(gauge->gs, gauge->pos.x, gauge->pos.y))
            Sub_0801D7AC(gauge);
    }
}

// 0x0801D7AC
void Sub_0801D7AC(struct HitGauge *gauge)
{
    Sub_0801D60C(gauge);
}

// 0x0801D7B8 (create the gauge)
void Sub_0801D7B8(struct GameState *gs)
{
    struct HitGauge *gauge = AllocZeroed(sizeof(*gauge));

    Task_Create((TaskFunc)Sub_0801D66C, gauge, GAUGE_TASK_PRIORITY);
    gHitGauge = gauge;
    gauge->gs = gs;
    gauge->enemy = NULL;
    gauge->state = GAUGE_STATE_INIT;
    Sub_0801D460(gGaugeTiles, GAUGE_TILE, GAUGE_TILES_SIZE);
    Sub_0801D574(gauge);
}

// 0x0801D804 (show the hit points of an enemy, following it)
void Sub_0801D804(struct Enemy *enemy, s16 x, s16 y, u16 oldHitPoints, u16 hitPoints, u16 maxHitPoints)
{
    struct HitGauge *gauge;

    if (maxHitPoints != 1)
    {
        gauge = gHitGauge;
        gauge->timer = 0;
        gauge->prevLevel = -1;
        gauge->state = GAUGE_STATE_DRAIN;
        gauge->enemy = enemy;
        gauge->offset.x = x;
        gauge->offset.y = y;
        gauge->maxValue = maxHitPoints;
        gauge->oldValue = hitPoints;
        gauge->value = hitPoints;
    }
}

// 0x0801D848 (show hit points at a fixed position)
void Sub_0801D848(s16 x, s16 y, u16 oldHitPoints, u16 hitPoints, u16 maxHitPoints)
{
    struct HitGauge *gauge;

    if (maxHitPoints != 1)
    {
        gauge = gHitGauge;
        gauge->timer = 0;
        gauge->prevLevel = -1;
        gauge->state = GAUGE_STATE_DRAIN;
        gauge->enemy = NULL;
        gauge->pos.x = x;
        gauge->pos.y = y;
        gauge->maxValue = maxHitPoints;
        gauge->oldValue = hitPoints;
        gauge->value = hitPoints;
    }
}

// 0x0801D888 (show the durability of a block)
void Sub_0801D888(u16 position, s16 x, s16 y, u16 oldDurability, u16 newDurability, u16 maxDurability)
{
    struct HitGauge *gauge;

    if (maxDurability != 1)
    {
        gauge = gHitGauge;
        gauge->timer = 0;
        gauge->prevLevel = -1;
        gauge->state = GAUGE_STATE_DRAIN;
        gauge->enemy = NULL;
        gauge->offset.x = 0;
        gauge->offset.y = 0;
        gauge->maxValue = maxDurability;
        gauge->oldValue = newDurability;
        gauge->value = newDurability;
        gauge->pos.x = x;
        gauge->pos.y = y;
        gauge->blockPosition = position;
    }
}

// 0x0801D8D4 (dismiss the gauge)
void Sub_0801D8D4(void)
{
    gHitGauge->timer = 0;
    gHitGauge->state = GAUGE_STATE_HIDDEN;
}

// 0x0801D8E8 (free the sprites while another screen is shown)
void Sub_0801D8E8(void)
{
    struct HitGauge *gauge = gHitGauge;

    gauge->savedHidden = gauge->sprites[0]->hidden;
    Sub_0801D624(gauge);
}

// 0x0801D900 (and bring them back)
void Sub_0801D900(void)
{
    struct HitGauge *gauge = gHitGauge;

    Sub_0801D460(gGaugeTiles, GAUGE_TILE, GAUGE_TILES_SIZE);
    Sub_0801D574(gauge);
    Sub_0801D590(gauge, gauge->level);
    if (gauge->savedHidden == TRUE)
        Sub_0801D7AC(gauge);
}
