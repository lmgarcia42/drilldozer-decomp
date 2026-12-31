#include "engine_b2e54.h"

extern void Sub_08018E94(const void *palette, u16 offset, u32 size);    // Load palette
extern u8 Sub_08019B88(void);                                           // Is a fade active

#define COPY_TILE(src, dest) CpuSet(src, dest, CPU_SET_32BIT | (0x20 / 4))

// Draws a glyph, the tile of its lower half is 4 columns after the upper one
#define DRAW_GLYPH(countdown, glyph, column)                                                \
{                                                                                           \
    COPY_TILE(gUnk_08420340[glyph][0], (countdown)->buffer + (column) * 0x20);              \
    COPY_TILE(gUnk_08420340[glyph][1], (countdown)->buffer + ((column) + 4) * 0x20); \
}


// 0x080B2E54
void Sub_080B2E54(struct GameState *gs, u16 x, u16 y, const u16 *time)
{
    struct Countdown *countdown = AllocZeroed(sizeof(struct Countdown));

    Task_Create(Sub_080B318C, countdown, 0x1801);
    countdown->gs = gs;
    countdown->x = x;
    countdown->y = y;
    countdown->time = time;
    countdown->buffer = AllocZeroed(COUNTDOWN_TILES_SIZE);
    countdown->tiles.size = COUNTDOWN_TILES_SIZE;
    countdown->tiles.tiles = countdown->buffer;
    Sub_080B2F18(countdown);
    Sub_0807CC74(Sub_080B33D0, Sub_080B33F4, countdown);
}

// 0x080B2EC8
void Sub_080B2EC8(void)
{
    struct Task *task = Task_FindByFunc(Sub_080B318C);

    if (task != NULL)
        Sub_080B3394(task, Task_GetArg(task));
}

// 0x080B2EEC
void Sub_080B2EEC(s32 mode)
{
    struct Task *task = Task_FindByFunc(Sub_080B318C);
    struct Countdown *countdown;

    if (task != NULL)
    {
        countdown = Task_GetArg(task);
        if (countdown->mode == COUNTDOWN_IDLE)
        {
            countdown->mode = mode;
            countdown->step = 0;
        }
    }
}

// 0x080B2F18
void Sub_080B2F18(struct Countdown *countdown)
{
    struct SpriteTemplate template = {6, 0, 5};

    template.paletteNum = Sub_08012810(COUNTDOWN_PALETTE);
    countdown->sprites[0] = Sprite_CreateRetryWithTiles(&template, countdown->x - 16, countdown->y,
                                                        COUNTDOWN_PRIORITY, &countdown->tiles);
    countdown->sprites[1] = Sprite_CreateRetry(&template, countdown->x + 16, countdown->y, COUNTDOWN_PRIORITY);
    countdown->sprites[1]->oam.bits.tileNum = countdown->sprites[0]->oam.bits.tileNum + 8;
    countdown->hasSprites = TRUE;
}

// 0x080B2FA4
void Sub_080B2FA4(struct Countdown *countdown)
{
    switch (countdown->mode)
    {
    case COUNTDOWN_IDLE:
    default:
        break;
    case COUNTDOWN_FLASH:
        if (Sub_0800B234(countdown->gs, 0x40) == TRUE)
        {
            countdown->mode = COUNTDOWN_IDLE;
            countdown->step = 0;
            break;
        }
        if (Sub_08019B88())
            break;
        if (countdown->delay != 0)
        {
            countdown->delay--;
            break;
        }
        switch (countdown->step)
        {
        case 0:
            countdown->color = 0;
            countdown->delay = 0;
            countdown->unk34 = 0;
            countdown->step++;
            // fallthrough
        case 1:
            countdown->delay = 2;
            if (++countdown->color == 5)
                countdown->step++;
            break;
        case 2:
            countdown->delay = 2;
            if (--countdown->color == 0)
                countdown->step++;
            break;
        case 3:
            countdown->mode = COUNTDOWN_IDLE;
            countdown->step = 0;
            break;
        }
        Sub_08018E94(&gUnk_083AD988[0][countdown->color], (countdown->sprites[0]->oam.bits.paletteNum << 4) | 0x10E, 2);
        Sub_08018E94(&gUnk_083AD988[1][countdown->color], (countdown->sprites[0]->oam.bits.paletteNum << 4) | 0x10F, 2);
        break;
    case COUNTDOWN_FLY_IN:
        switch (countdown->step)
        {
        case 0:
            countdown->pos[0].x.part.pixel = 104;
            countdown->pos[1].x.part.pixel = 136;
            countdown->pos[0].y.part.pixel = -28;
            countdown->pos[1].y.part.pixel = 188;
            countdown->step++;
            break;
        case 1:
            countdown->pos[0].y.part.pixel += 12;
            countdown->pos[1].y.part.pixel -= 12;
            if (countdown->pos[0].y.part.pixel == 80)
            {
                countdown->timer = 11;
                countdown->step++;
            }
            break;
        case 2:
            if (--countdown->timer == 0)
                countdown->step++;
            break;
        case 3:
            countdown->pos[0].x.fixed += (countdown->x - 120) << 12;
            countdown->pos[1].x.fixed += (countdown->x - 120) << 12;
            countdown->pos[0].y.fixed += (countdown->y - 80) << 12;
            countdown->pos[1].y.fixed += (countdown->y - 80) << 12;
            if (countdown->pos[0].y.part.pixel >= countdown->y)
            {
                countdown->sprites[0]->x = countdown->x - 16;
                countdown->sprites[0]->y = countdown->y;
                countdown->sprites[1]->x = countdown->x + 16;
                countdown->sprites[1]->y = countdown->y;
                countdown->mode = COUNTDOWN_IDLE;
                countdown->step = 0;
            }
            break;
        }
        countdown->sprites[0]->x = countdown->pos[0].x.part.pixel;
        countdown->sprites[0]->y = countdown->pos[0].y.part.pixel;
        countdown->sprites[1]->x = countdown->pos[1].x.part.pixel;
        countdown->sprites[1]->y = countdown->pos[1].y.part.pixel;
        break;
    }
}

// 0x080B318C
void Sub_080B318C(struct Task *task, void *arg)
{
    struct Countdown *countdown = arg;
    u16 time;
    s32 minutes;
    s32 rest;
    s32 seconds;
    s32 hundredths;

    if (GameState_AreTasksStopped(countdown->gs) == TRUE || *countdown->time == 0)
    {
        Sub_080B3394(task, countdown);
        return;
    }
    Sub_080B2FA4(countdown);
    time = *countdown->time;
    minutes = time / COUNTDOWN_FRAMES_PER_MINUTE;
    rest = time % COUNTDOWN_FRAMES_PER_MINUTE;
    seconds = rest / COUNTDOWN_FRAMES_PER_SECOND;
    hundredths = rest % COUNTDOWN_FRAMES_PER_SECOND * 334 / 100;
    DRAW_GLYPH(countdown, minutes / 10, 0);
    DRAW_GLYPH(countdown, minutes % 10, 1);
    DRAW_GLYPH(countdown, COUNTDOWN_GLYPH_MINUTE_MARK, 2);
    DRAW_GLYPH(countdown, seconds / 10, 3);
    DRAW_GLYPH(countdown, seconds % 10, 8);
    DRAW_GLYPH(countdown, COUNTDOWN_GLYPH_SECOND_MARK, 9);
    DRAW_GLYPH(countdown, hundredths / 10, 10);
    DRAW_GLYPH(countdown, hundredths % 10, 11);
    if (countdown->hasSprites)
    {
        Dma_RequestCopy(countdown->buffer, (void *)(0x06010000 + countdown->sprites[0]->oam.bits.tileNum * 32),
                        COUNTDOWN_TILES_SIZE, 0x20);
    }
}

// 0x080B3394
void Sub_080B3394(struct Task *task, struct Countdown *countdown)
{
    Sprite_Destroy(countdown->sprites[0]);
    Sprite_Destroy(countdown->sprites[1]);
    Free(countdown->buffer);
    Free(countdown);
    Task_Destroy(task);
    Sub_0807CCD4(Sub_080B33D0, Sub_080B33F4);
}

// 0x080B33D0
void Sub_080B33D0(void *ctx, void *data)
{
    struct Countdown *countdown = data;

    Sprite_Destroy(countdown->sprites[0]);
    Sprite_Destroy(countdown->sprites[1]);
    countdown->hasSprites = FALSE;
}

// 0x080B33F4
void Sub_080B33F4(void *ctx, void *data)
{
    Sub_080B2F18(data);
}

// 0x080B3400
bool32 Sub_080B3400(struct GameState *gs, s32 mode)
{
    struct Task *task = Task_FindByFunc(Sub_080B318C);

    if (task != NULL && ((struct Countdown *)Task_GetArg(task))->mode == mode)
        return TRUE;
    return FALSE;
}
