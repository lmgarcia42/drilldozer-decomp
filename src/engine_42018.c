#include "engine_42018.h"

extern void Sub_0806F298(struct GameState *gs, s16 x, s16 y);

#define PIXELS_MOVED(pos, speed) ((((pos) + (speed)) >> 16) - ((pos) >> 16))

// Copies the next script step into the enemy
u32 Sub_08042018(struct Enemy *enemy)
{
    struct TripleEnemy *work = ENEMY_WORK(enemy, TripleEnemy);
    const struct TripleStep *steps;

    work->unk0D = 0xFF;
    ENEMY_PHASE(enemy) = work->nextPhase;
    ENEMY_WAIT(enemy) = work->nextWait;
    work->prevStep = work->nextStep;
    work->unk1A_1 = 0;
    if (ENEMY_PHASE(enemy) == work->prevStep)
    {
        steps = gUnk_082BD24C[work->script];
        if (steps[ENEMY_PHASE(enemy)].autoNext == 1 && steps[ENEMY_PHASE(enemy)].cmd != 5)
        {
            ENEMY_PHASE(enemy)++;
            ENEMY_WAIT(enemy) = 0;
        }
    }
    return 0;
}

u32 Sub_08042084(struct Enemy *enemy)
{
    Sub_0801B0B4(enemy->index);
    Sub_0801BE28(enemy);
    Sub_0801B1C4(enemy);
    return 1;
}

u32 Sub_080420A4(struct Enemy *enemy)
{
    Sub_0801B0B4(enemy->index);
    Sub_0801B1C4(enemy);
    return 1;
}

u32 Sub_080420BC(struct Enemy *enemy)
{
    if (enemy->fallSpeed == 0 && enemy->fallTimer == 0)
        ENEMY_PHASE(enemy)++;
    return 0;
}

void Sub_080420E0(struct Enemy *enemy)
{
    struct TripleEnemy *work = ENEMY_WORK(enemy, TripleEnemy);

    work->sprites[0] = Sub_0801AF20(enemy, 2);
    SpriteAnim_Start(work->sprites[0], 0, 0);
    work->sprites[1] = Sub_0801AF20(enemy, 6);
    work->sprites[1]->tiles = gUnk_082BD1A0;
    SpriteAnim_Start(work->sprites[1], 0, 0);
    work->sprites[2] = Sub_0801AF20(enemy, 2);
    work->sprites[2]->tiles = gUnk_082BD1D4;
    SpriteAnim_Start(work->sprites[2], 0, 0);
}

void Sub_08042134(struct Enemy *enemy, u32 redraw)
{
    const struct AnimOffsetCmd *anims[3];
    struct TripleEnemy *work = ENEMY_WORK(enemy, TripleEnemy);
    s32 i;
    u32 flip;

    switch (ENEMY_ANIM(enemy))
    {
    case 0:
    default:
        for (i = 0; i < 3; i++)
            anims[i] = gUnk_082BCFC0[i];
        break;
    case 1:
        for (i = 0; i < 3; i++)
            anims[i] = gUnk_082BD038[i];
        break;
    case 2:
        for (i = 0; i < 3; i++)
            anims[i] = gUnk_082BD080[i];
        break;
    case 3:
        for (i = 0; i < 3; i++)
            anims[i] = gUnk_082BD0C8[i];
        break;
    case 4:
        for (i = 0; i < 3; i++)
            anims[i] = gUnk_082BD128[i];
        break;
    case 5:
        for (i = 0; i < 3; i++)
            anims[i] = gUnk_082BD170[i];
        break;
    }
    flip = 0;
    if (enemy->direction == 3)
        flip = 1;
    for (i = 0; i < 3; i++)
        work->sprites[i]->anim.hFlip = flip;
    if (redraw == 0)
    {
        if (work->sprites[0]->anim.event != ANIM_EVENT_END)
        {
            for (i = 0; i < 3; i++)
                SpriteAnimOffset_UpdateAndApply(work->sprites[i], anims[i], 0);
        }
        else
        {
            for (i = 0; i < 3; i++)
                SpriteAnimOffset_ApplyOffset(work->sprites[i], anims[i], 0);
        }
    }
    else
    {
        for (i = 0; i < 3; i++)
            SpriteAnimOffset_ApplyFrame(work->sprites[i], anims[i], 0);
    }
    if (work->shake)
    {
        for (i = 0; i < 3; i++)
            work->sprites[i]->offsetX++;
    }
}

void Sub_080422A8(struct Enemy *enemy)
{
    struct TripleEnemy *work = ENEMY_WORK(enemy, TripleEnemy);
    s32 i;

    for (i = 0; i < 3; i++)
        Sub_0801AEF0(enemy, work->sprites[i]);
    if (ENEMY_ANIM(enemy) != 1)
        work->sprites[2]->hidden = 1;
}

void Sub_080422D8(struct Enemy *enemy, u32 anim)
{
    struct TripleEnemy *work = ENEMY_WORK(enemy, TripleEnemy);
    s32 i;

    if (anim != ENEMY_ANIM(enemy))
    {
        ENEMY_ANIM(enemy) = anim;
        for (i = 0; i < 3; i++)
            SpriteAnim_Start(work->sprites[i], 0, 0);
    }
}

void Sub_08042304(struct Enemy *enemy)
{
    struct TripleEnemy *work = ENEMY_WORK(enemy, TripleEnemy);

    work->stun = 20;
}

// ---------------------------------------------------------------- Shots

void Sub_0804230C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    const struct ShotType *type = &gUnk_082BD340[spawn->param];
    struct Shot *shot = ENEMY_WORK(enemy, Shot);

    shot->state = SHOT_START;
    shot->direction = 0;
    Sub_08042620(enemy);
    Sub_08012C08(&enemy->body, &enemy->pos, type->width, type->height);
    enemy->drillRect = enemy->hitRect = enemy->body;
    shot->speed = type->speed << 8;
    shot->deflectable = type->deflectable;
}

// Sets the speed from the direction
void Sub_0804236C(struct Enemy *enemy, struct Shot *shot)
{
    switch (enemy->direction)
    {
    case 2:
        enemy->speed.x.fixed = -shot->speed;
        enemy->speed.y.fixed = 0;
        ENEMY_ANIM(enemy) = 0;
        break;
    case 3:
        enemy->speed.x.fixed = shot->speed;
        enemy->speed.y.fixed = 0;
        ENEMY_ANIM(enemy) = 0;
        break;
    case 0:
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = -shot->speed;
        ENEMY_ANIM(enemy) = 1;
        break;
    case 1:
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = shot->speed;
        ENEMY_ANIM(enemy) = 1;
        break;
    case 4:
        enemy->speed.y.fixed = enemy->speed.x.fixed = -Div(shot->speed << 4, 22);
        ENEMY_ANIM(enemy) = 2;
        break;
    case 6:
    {
        s32 speed = Div(shot->speed << 4, 22);
        enemy->speed.x.fixed = -speed;
        enemy->speed.y.fixed = speed;
        ENEMY_ANIM(enemy) = 3;
        break;
    }
    case 5:
    {
        s32 speed = Div(shot->speed << 4, 22);
        enemy->speed.x.fixed = speed;
        enemy->speed.y.fixed = -speed;
        ENEMY_ANIM(enemy) = 3;
        break;
    }
    case 7:
        enemy->speed.y.fixed = enemy->speed.x.fixed = Div(shot->speed << 4, 22);
        ENEMY_ANIM(enemy) = 2;
        break;
    }
    shot->direction = enemy->direction;
}

void Sub_08042448(struct Enemy *enemy)
{
    struct Shot *shot = ENEMY_WORK(enemy, Shot);
    s32 dx, dy;
    u16 x;
    s32 y;

    if (enemy->state & ENEMY_STATE_DEAD)
        shot->state = SHOT_REMOVE;
    else if (Sub_0801B5E0(enemy) != 1)
        shot->state = SHOT_REMOVE;
    else if (shot->deflectTimer == 0 && Sub_08014DC0(enemy->gs, enemy->pos.x, enemy->pos.y) != 0)
        shot->state = SHOT_REMOVE;
    enemy->prevPos = enemy->pos;
    switch (shot->state)
    {
    case SHOT_START:
        Sub_0804236C(enemy, shot);
        shot->state++;
        break;
    case SHOT_FLY:
        if (Sub_0801C2D8(enemy) == 1)
            shot->state = SHOT_REMOVE;
        break;
    case SHOT_REMOVE:
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
        return;
    case SHOT_DEFLECT:
        x = Random() % 512u;
        y = (u16)(Random() % 1792u);
        if (y & 1)
            y = -(y + 1280);
        else
            y += 1280;
        enemy->speed.y.fixed = y << 8;
        if (enemy->speed.x.fixed > 0)
            enemy->speed.x.fixed = (x + 1536) << 8;
        else
            enemy->speed.x.fixed = -((x + 1536) << 8);
        shot->state = SHOT_DEFLECTED;
        break;
    case SHOT_DEFLECTED:
        dx = PIXELS_MOVED(enemy->fixedPos.x.fixed, enemy->speed.x.fixed);
        dy = PIXELS_MOVED(enemy->fixedPos.y.fixed, enemy->speed.y.fixed);
        Sub_0801C258(enemy, dx, dy);
        if (++shot->deflectTimer == 3)
            shot->state = SHOT_REMOVE;
        break;
    }
    SpriteAnim_ApplyFrame(shot->sprite, gUnk_082BD310[ENEMY_ANIM(enemy)]);
    Sub_0801AEF0(enemy, shot->sprite);
}

void Sub_0804258C(struct Enemy *enemy)
{
    struct Shot *shot = ENEMY_WORK(enemy, Shot);

    Sub_0801B064(shot->sprite);
}

void Sub_0804259C(struct Enemy *enemy)
{
    Sub_0804258C(enemy);
}

void Sub_080425A8(struct Enemy *enemy)
{
    Sub_08042620(enemy);
}

u32 Sub_080425B4(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct Shot *shot = ENEMY_WORK(enemy, Shot);

    if (shot->deflectTimer != 0)
        return 0;
    enemy->state |= ENEMY_STATE_DEAD;
    Sub_0801C128(enemy, hit, 0);
    shot->sprite->hidden = 1;
    return 1;
}

u32 Sub_080425E8(struct Enemy *enemy)
{
    struct Shot *shot = ENEMY_WORK(enemy, Shot);

    if (shot->deflectable && shot->deflectTimer == 0)
    {
        shot->state = SHOT_DEFLECT;
        shot->deflectTimer = 1;
        Sub_08029E54(75);
        Sub_0806F298(enemy->gs, enemy->pos.x, enemy->pos.y);
    }
    return 0;
}

void Sub_08042620(struct Enemy *enemy)
{
    const struct ShotType *type = &gUnk_082BD340[enemy->param];
    struct Shot *shot = ENEMY_WORK(enemy, Shot);

    shot->sprite = Sub_0801AF20(enemy, 0);
    if (type->deflectable == 0)
        shot->sprite->tiles = gUnk_082BD338;
    SpriteAnim_Start(shot->sprite, 0, 0);
    SpriteAnim_Update(shot->sprite, gUnk_082BD310[ENEMY_ANIM(enemy)]);
}

// ---------------------------------------------------------------- Scanline effects

void Sub_0804267C(u8 top, u8 bottom, u8 frequency, u8 amplitude, u8 delay, u8 reg, u8 addScroll)
{
    struct Dma0Config cfg;
    u16 scroll;
    u16 angle = 0;
    s32 i;

    scroll = Sub_0804293C(reg, addScroll);
    CPU_FILL_16(scroll, gUnk_03005450, sizeof(gUnk_03005450));
    for (i = 0; i < 512; i++)
    {
        gUnk_030015A8[i] = Sin(angle, amplitude);
        angle += frequency;
    }
    switch (reg)
    {
    case 0:
        cfg.dst = REG_BASE + 0x10;
        break;
    case 1:
        cfg.dst = REG_BASE + 0x14;
        break;
    case 2:
        cfg.dst = REG_BASE + 0x18;
        break;
    case 3:
        cfg.dst = REG_BASE + 0x1C;
        break;
    case 4:
        cfg.dst = REG_BASE + 0x12;
        break;
    case 5:
        cfg.dst = REG_BASE + 0x16;
        break;
    case 6:
        cfg.dst = REG_BASE + 0x1A;
        break;
    case 7:
        cfg.dst = REG_BASE + 0x1E;
        break;
    }
    cfg.src = (u32)gUnk_03005450;
    cfg.cnt = 0xA2600001;
    Dma0_Init(&cfg);
    gUnk_030019A8.pos = 0;
    gUnk_030019A8.period = 256 / frequency;
    gUnk_030019A8.top = top;
    gUnk_030019A8.height = bottom - top;
    gUnk_030019A8.reg = reg;
    gUnk_030019A8.addScroll = addScroll;
    gUnk_030019A8.buffer = 1;
    gUnk_030019A8.timer = delay;
    gUnk_030019A8.delay = delay;
}

void Sub_080427E4(u8 frequency, u8 amplitude)
{
    u16 angle = 0;
    s32 i;

    for (i = 0; i < 512; i++)
    {
        gUnk_030015A8[i] = Sin(angle, amplitude);
        angle += frequency;
    }
}

void Sub_08042828(void)
{
    s16 scroll;
    s32 i;

    if (gUnk_030019A8.timer == 0)
    {
        gUnk_030019A8.timer = gUnk_030019A8.delay;
        scroll = Sub_0804293C(gUnk_030019A8.reg, gUnk_030019A8.addScroll);
        CPU_FILL_16(scroll, gUnk_03005450[gUnk_030019A8.buffer], sizeof(gUnk_03005450[0]));
        if (gUnk_030019A8.addScroll)
        {
            for (i = 0; i < gUnk_030019A8.height; i++)
                gUnk_03005450[gUnk_030019A8.buffer][gUnk_030019A8.top + i] = scroll + gUnk_030015A8[gUnk_030019A8.pos + i];
        }
        else
        {
            CpuSet(&gUnk_030015A8[gUnk_030019A8.pos], &gUnk_03005450[gUnk_030019A8.buffer][gUnk_030019A8.top], gUnk_030019A8.height);
        }
        Dma0_SetParam(0, (u32)gUnk_03005450[gUnk_030019A8.buffer]);
        if (++gUnk_030019A8.pos == gUnk_030019A8.period)
            gUnk_030019A8.pos = 0;
        gUnk_030019A8.buffer ^= 1;
    }
    else
    {
        gUnk_030019A8.timer--;
    }
}

s16 Sub_0804293C(u8 reg, u8 addScroll)
{
    s32 value;
    u32 negative;

    if (addScroll)
    {
        if (reg & 4)
            value = Bg_GetY(reg & 3);
        else
            value = Bg_GetX(reg);
    }
    else
    {
        value = 0;
    }
    if (value < 0)
    {
        value = -value;
        negative = 1;
    }
    else
    {
        negative = 0;
    }
    value >>= 8;
    if (negative)
        value = -value;
    return value;
}

// Opens a circular window
void Sub_08042984(u8 x, u8 y, u8 radius)
{
    struct Dma0Config cfg;
    u16 dispcnt;

    cfg.src = (u32)gUnk_03005450;
    cfg.dst = REG_BASE + 0x40;
    cfg.cnt = 0xA2600001;
    Dma0_Init(&cfg);
    dispcnt = Gfx_GetDispReg(0x00);
    Gfx_SetDispReg(0x00, dispcnt | 0x2000);
    Gfx_SetDispReg(0x44, 0xFF);
    Gfx_SetDispReg(0x48, 0x1F);
    Gfx_SetDispReg(0x4A, 0);
    Sub_080429FC(x, y, radius);
}

void Sub_080429FC(u8 x, u8 y, u8 radius)
{
    u16 fill = 0;
    s16 row = -1;
    s32 i, j;
    s16 left, right, bottom;
    s16 offset;

    CPU_FILL_16(fill, gUnk_03005450, sizeof(gUnk_03005450));
    for (i = 0; i < 128; i++)
    {
        offset = Sin(i, radius);
        if (i == 64)
            offset = Sin(64, radius);
        left = x - offset;
        if (left < 0)
            left = 0;
        right = x + offset;
        if (right > 239)
            right = 239;
        offset = Cos(i, radius);
        bottom = y - offset;
        if (bottom >= 0)
        {
            if (bottom > 159)
                bottom = 159;
            if (row == -1)
                row = bottom;
            if (row <= bottom)
            {
                for (j = row; j < bottom + 1; j++)
                    gUnk_03005450[0][j] = ((left & 0xFF) << 8) | (right & 0xFF);
                row = bottom;
            }
        }
        if (row > 159)
            break;
    }
}

void Sub_08042B14(u32 value)
{
    struct Dma0Config cfg;

    CPU_FILL_16(value, gUnk_03005450, sizeof(gUnk_03005450));
    cfg.dst = REG_BASE + 0x18;
    cfg.src = (u32)gUnk_03005450;
    cfg.cnt = 0xA2600001;
    Dma0_Init(&cfg);
}

// Blanks the scanlines between two block rows
void Sub_08042B50(s32 y, s32 bottom, s32 top, u32 value, u32 buffer)
{
    s16 row = Sub_08015F70(y);
    s32 offset = Mod(y, 16);
    s32 extra = 10;
    s32 topY, bottomY, height, start, count, end, i;
    u16 *dest;

    if (offset > 0)
        extra = 11;
    if (row <= top && row + extra > bottom)
    {
        if (bottom < row)
            bottom = row;
        top++;
        bottomY = top << 4;
        height = bottomY - y;
        if (height > SCANLINES)
            bottomY += SCANLINES - height;
        topY = bottom << 4;
        y -= offset;
        if (bottom > row)
        {
            start = topY - offset - y;
            count = bottomY - topY;
        }
        else
        {
            start = topY - y;
            count = bottomY - (topY + offset);
        }
        end = start + count;
        if (end > SCANLINES)
            count += SCANLINES - end;
        if (start > 0)
            start--;
        else
            count--;
        dest = gUnk_03005450[buffer];
        for (i = 0; i < count; i++)
            dest[start + i] = value;
    }
}

bool32 Sub_08042C04(u32 value)
{
    u32 i;

    for (i = 0; i < 2; i++)
    {
        if (value == gUnk_082BD348[i])
            return TRUE;
    }
    return FALSE;
}

void Sub_08042C2C(void)
{
}

void Sub_08042C30(void)
{
}
