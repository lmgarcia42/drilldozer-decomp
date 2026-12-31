#include "engine_b342c.h"

// ---------------------------------------------------------------- Tint

// 0x080B342C
void Sub_080B342C(struct Player *player)
{
    if (player->tint.id != player->tint.next && player->tint.next != TINT_NONE)
        gUnk_084206E8[player->tint.id]->end(player, &player->tint.work);
    while (gUnk_084206E8[player->tint.id] != NULL)
    {
        if (gUnk_084206E8[player->tint.id]->update(player, &player->tint.work) != TRUE)
            break;
    }
    player->tint.next = TINT_NONE;
    Sub_080B39D0(player);
}

// 0x080B34A0
void Sub_080B34A0(struct Player *player, s32 id)
{
    player->tint.next = id;
}

// 0x080B34AC
void Sub_080B34AC(struct Player *player)
{
    if (gUnk_084206E8[player->tint.id] != NULL && gUnk_084206E8[player->tint.id]->suspend != NULL)
        gUnk_084206E8[player->tint.id]->suspend(player, &player->tint.work);
}

// 0x080B34E0
void Sub_080B34E0(struct Player *player)
{
    if (gUnk_084206E8[player->tint.id] != NULL && gUnk_084206E8[player->tint.id]->redraw != NULL)
    {
        gUnk_084206E8[player->tint.id]->redraw(player, &player->tint.work);
        Sub_080B39F8(player);
    }
}

// 0x080B351C
void Sub_080B351C(struct Player *player, s32 id, s32 step)
{
    memset(&player->tint, 0, sizeof(player->tint));
    player->tint.id = id;
    player->tint.step = step;
}

// 0x080B3548
bool32 Sub_080B3548(struct Player *player, union TintWork *work)
{
    return FALSE;
}

// 0x080B354C
void Sub_080B354C(struct Player *player, union TintWork *work)
{
    Sub_080B351C(player, player->tint.next, 0);
}

// 0x080B3560
// Gets darker
bool32 Sub_080B3560(struct Player *player, union TintWork *work)
{
    switch (player->tint.step)
    {
    case 0:
        work->fade.level = 0;
        work->fade.timer = 0;
        player->tint.step = 1;
        // fallthrough
    case 1:
        if (work->fade.level < 8 && ++work->fade.timer > 1)
        {
            work->fade.level++;
            work->fade.timer = 0;
        }
        Sub_08019DC8(TINT_MASK_COMMON, work->fade.level, 0);
        break;
    }
    return FALSE;
}

// 0x080B35A8
void Sub_080B35A8(struct Player *player, union TintWork *work)
{
    if (player->tint.next != 2)
        Sub_08019DC8(TINT_MASK_COMMON, 0, 0);
    Sub_080B351C(player, player->tint.next, 0);
}

// 0x080B35D4
void Sub_080B35D4(struct Player *player, union TintWork *work)
{
    Sub_08019DC8(TINT_MASK_COMMON, work->fade.level, 0);
}

// 0x080B35E8
// Back to normal
bool32 Sub_080B35E8(struct Player *player, union TintWork *work)
{
    switch (player->tint.step)
    {
    case 0:
        work->fade.level = 8;
        work->fade.timer = 0;
        player->tint.step = 1;
        // fallthrough
    case 1:
        if (work->fade.level > 0 && ++work->fade.timer > 1)
        {
            work->fade.level--;
            work->fade.timer = 0;
        }
        Sub_08019DC8(TINT_MASK_COMMON, work->fade.level, 0);
        break;
    }
    return FALSE;
}

// 0x080B3630
void Sub_080B3630(struct Player *player, union TintWork *work)
{
    Sub_08019DC8(TINT_MASK_COMMON, 0, 0);
    Sub_080B351C(player, player->tint.next, 0);
}

// 0x080B3658
void Sub_080B3658(struct Player *player, union TintWork *work)
{
    Sub_08019DC8(TINT_MASK_COMMON, work->fade.level, 0);
}

// 0x080B366C
// Stays dark
bool32 Sub_080B366C(struct Player *player, union TintWork *work)
{
    work->fade.level = 8;
    Sub_08019DC8(TINT_MASK_COMMON, 8, 0);
    return FALSE;
}

// 0x080B3684
void Sub_080B3684(struct Player *player, union TintWork *work)
{
    Sub_08019DC8(TINT_MASK_COMMON, 0, 0);
    Sub_080B351C(player, player->tint.next, 0);
}

// 0x080B36AC
void Sub_080B36AC(struct Player *player, union TintWork *work)
{
    Sub_08019DC8(TINT_MASK_COMMON, work->fade.level, 0);
}

// 0x080B36C0
// Pulses red, faster and faster
bool32 Sub_080B36C0(struct Player *player, union TintWork *work)
{
    switch (player->tint.step)
    {
    case 0:
        work->pulse.level = 0;
        work->pulse.speed = gUnk_08420680[0];
        work->pulse.timer = 0;
        work->pulse.pulses = 0;
        player->tint.step = 1;
        // fallthrough
    case 1:
        work->pulse.level += work->pulse.speed;
        if (work->pulse.level >= 12)
        {
            work->pulse.level = 12;
            work->pulse.speed = -work->pulse.speed;
        }
        if (work->pulse.level <= 0)
        {
            if (++work->pulse.pulses > 3)
                work->pulse.pulses = 3;
            work->pulse.speed = gUnk_08420680[work->pulse.pulses];
        }
        Sub_08019DC8(TINT_MASK_HURT, work->pulse.level, 0x1F);
        break;
    }
    return FALSE;
}

// 0x080B3734
void Sub_080B3734(struct Player *player, union TintWork *work)
{
    Sub_08019DC8(TINT_MASK_HURT, work->pulse.level, 0x1F);
}

// 0x080B3748
void Sub_080B3748(struct Player *player, union TintWork *work)
{
    Sub_08019DC8(TINT_MASK_HURT, 0, 0);
    Sub_080B351C(player, player->tint.next, 0);
}

// 0x080B3770
// Pulses white
bool32 Sub_080B3770(struct Player *player, union TintWork *work)
{
    if (player->tint.step == 0)
    {
        work->wave.speed = 4;
        player->tint.step = 1;
    }
    work->wave.level += work->wave.speed;
    if (work->wave.level >= TINT_LEVEL_MAX)
    {
        work->wave.level = TINT_LEVEL_MAX;
        work->wave.speed = -work->wave.speed;
    }
    else if (work->wave.level <= 0)
    {
        work->wave.level = 0;
        work->wave.speed = -work->wave.speed;
    }
    Sub_08019DC8(TINT_MASK_HURT, work->wave.level, 0xFFFF);
    return FALSE;
}

// 0x080B37B8
void Sub_080B37B8(struct Player *player, union TintWork *work)
{
    Sub_08019DC8(TINT_MASK_HURT, 0, 0);
    Sub_080B351C(player, player->tint.next, 0);
}

// 0x080B37E0
void Sub_080B37E0(struct Player *player, union TintWork *work)
{
    Sub_08019DC8(TINT_MASK_HURT, work->wave.level, 0xFFFF);
}

// 0x080B37F8
// From dark to normal and back to dark
bool32 Sub_080B37F8(struct Player *player, union TintWork *work)
{
    switch (player->tint.step)
    {
    case 0:
        work->smooth.level.fixed = 0x80000;
        work->smooth.speed = -0x11111;
        player->tint.step = 1;
        break;
    case 1:
        work->smooth.level.fixed += work->smooth.speed;
        if (work->smooth.level.part.whole <= 0)
        {
            work->smooth.level.fixed = 0;
            work->smooth.speed = -work->smooth.speed;
            player->tint.step = 2;
        }
        Sub_08019DC8(TINT_MASK_HURT, work->smooth.level.part.whole, 0);
        break;
    case 2:
        work->smooth.level.fixed += work->smooth.speed;
        if (work->smooth.level.part.whole >= 8)
        {
            work->smooth.level.fixed = 0x80000;
            player->tint.step = 3;
        }
        Sub_08019DC8(TINT_MASK_HURT, work->smooth.level.part.whole, 0);
        break;
    }
    return FALSE;
}

// 0x080B3884
void Sub_080B3884(struct Player *player, union TintWork *work)
{
    Sub_08019DC8(TINT_MASK_HURT, work->smooth.level.part.whole, 0);
}

// 0x080B3898
void Sub_080B3898(struct Player *player, union TintWork *work)
{
    Sub_08019DC8(TINT_MASK_HURT, 0, 0);
    Sub_080B351C(player, player->tint.next, 0);
}

// 0x080B38C0
// Blends into the palette of the other form
bool32 Sub_080B38C0(struct Player *player, union TintWork *work)
{
    struct TintFade *fade = &work->fade;
    const void *palette;

    switch (player->tint.step)
    {
    case 0:
        fade->level = 0;
        fade->timer = 0;
        player->tint.step = 1;
        // fallthrough
    case 1:
        palette = Sub_08020E9C(1, 0);
        if (fade->level < TINT_LEVEL_MAX && ++fade->timer > 0)
        {
            fade->level += 2;
            fade->timer = 0;
        }
        if (fade->level >= TINT_LEVEL_MAX)
        {
            fade->level = TINT_LEVEL_MAX;
            player->tint.step++;
        }
        Sub_08019E48(TINT_MASK_BLEND, 16, fade->level, palette);
        break;
    case 2:
        palette = Sub_08020E9C(1, 0);
        Sub_08019E48(TINT_MASK_BLEND, 16, fade->level, palette);
        break;
    }
    return FALSE;
}

// 0x080B3950
// The palette of the other form at once
bool32 Sub_080B3950(struct Player *player, union TintWork *work)
{
    const void *palette;

    if (player->tint.step == 0)
    {
        work->fade.level = TINT_LEVEL_MAX;
        work->fade.timer = 0;
        player->tint.step = 1;
        palette = Sub_08020E9C(1, 0);
        Sub_08019E48(TINT_MASK_BLEND, 16, work->fade.level, palette);
    }
    return FALSE;
}

// 0x080B3988
void Sub_080B3988(struct Player *player, union TintWork *work)
{
    Sub_08019DC8(TINT_MASK_COMMON, 0, 0);
    Sub_080B351C(player, player->tint.next, 0);
}

// 0x080B39B0
void Sub_080B39B0(struct Player *player, union TintWork *work)
{
    const void *palette = Sub_08020E9C(1, 0);

    Sub_08019E48(TINT_MASK_BLEND, 16, work->fade.level, palette);
}

// ---------------------------------------------------------------- Glow

// 0x080B39D0
void Sub_080B39D0(struct Player *player)
{
    while (gUnk_084206E0[player->glow.step](player) == TRUE)
        ;
}

// 0x080B39F8
void Sub_080B39F8(struct Player *player)
{
    if (player->glow.isActive == TRUE)
    {
        if (Sub_08017800(player) != GLOW_DRILL_READY)
            Sub_080B3A38(player);
        else
            Sub_08019E48(GLOW_PALETTE_COLOR, 1, player->glow.level, &player->glow.color);
    }
}

// 0x080B3A38
void Sub_080B3A38(struct Player *player)
{
    memset(&player->glow, 0, sizeof(player->glow));
}

// 0x080B3A4C
bool32 Sub_080B3A4C(struct Player *player)
{
    if (!Sub_08021430(player, 0x10000) && Sub_08017800(player) == GLOW_DRILL_READY)
    {
        player->glow.step++;
        return TRUE;
    }
    return FALSE;
}

// 0x080B3A80
bool32 Sub_080B3A80(struct Player *player)
{
    s32 value;

    value = Sub_08017800(player);
    if (value != GLOW_DRILL_READY || Sub_08021430(player, 0x10000))
    {
        Sub_080B3A38(player);
        if (player->tint.id != TINT_FORM_CHANGE_A && player->tint.id != TINT_FORM_CHANGE_B)
            Sub_08020F44(player);
        return FALSE;
    }
    player->glow.isActive = TRUE;
    value = Sub_08021430(player, 0x8000);
    if (value == TRUE)
        player->glow.color = GLOW_COLOR_RED;
    else if (Sub_0800B468(player->gs) == 2)
        player->glow.color = GLOW_COLOR_RED;
    else
        player->glow.color = GLOW_COLOR_WHITE;
    value = Sub_080177BC(player);       // the gear, then the speed
    switch (value)
    {
    case 0:
        value = 2;
        break;
    case 1:
        value = 4;
        break;
    case 2:
    default:
        value = 8;
        break;
    }
    if (player->glow.speed > 0)
        player->glow.speed = value;
    else
        player->glow.speed = -value;
    player->glow.level += player->glow.speed;
    if (player->glow.level >= TINT_LEVEL_MAX)
    {
        player->glow.level = TINT_LEVEL_MAX;
        player->glow.speed = -player->glow.speed;
    }
    else if (player->glow.level <= 0)
    {
        player->glow.level = 0;
        player->glow.speed = -player->glow.speed;
    }
    Sub_08019E48(GLOW_PALETTE_COLOR, 1, player->glow.level, &player->glow.color);
    return FALSE;
}
