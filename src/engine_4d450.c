#include "engine_4d450.h"
#include "input.h"
#include "dma_heap.h"

#define LOCK_ALL 3

#define KEY_B 0x0002

#define ENEMY_TYPE_VAULT_LINK  121
#define ENEMY_TYPE_VAULT_DOOR  122
#define ENEMY_TYPE_VAULT_DIAL  123
#define ENEMY_TYPE_VAULT_LAMP  308

#define SOUND_WHEEL_LOCKED  18
#define SOUND_HATCH         33
#define SOUND_WHEEL_RISE    87
#define SOUND_NEEDLE        218
#define SOUND_WHEEL_STOP    283
#define SOUND_WHEEL_OPENED  284

#define PALETTE_VAULT 181

#define BG_VAULT 2

// The wheel rises this far out of the hatch
#define WHEEL_HEIGHT 32

#define OBJ_PALETTE_COLOR(paletteNum, color) (((paletteNum) * 16) | (0x100 + (color)))

#define NEXT_STEP(enemy) ENEMY_STEP(enemy)++

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void Sub_0800B254(struct GameState *gs, u32 mask);                           // Set lock flags
extern void Sub_0800B260(struct GameState *gs, u32 mask);                           // Clear lock flags
extern void Sub_0800B380(struct GameState *gs, u32 value);
extern struct KeyState *Sub_0800B534(struct GameState *gs);
extern s32 Sub_0800E4B4(struct GameState *gs, u32 type, const struct MapRect *area); // Find a door
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);          // Shake the screen
extern u32 Sub_080124B0(struct GameState *gs, u32 type, s32 *pos);                  // Find a room object
extern s32 Sub_080175A8(struct GameState *gs);
extern s32 Sub_080175B8(struct GameState *gs);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08019D9C(u16 offset, u8 count, u8 level, u16 color);                // Blend palette
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_0802A0B0(u16 song);                                                 // Stop a sound
extern u32 Sub_0802B668(struct GameState *gs, u32 debris, u8 *hitId);
extern void Sub_0802B6B4(u8 *hitId);
extern bool32 Sub_0802F478(struct GameState *gs);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_0804E038(struct Enemy *enemy, struct VaultWheelWork *wheel, u32 animate); // Create the needle
extern void Sub_0804E0F8(struct SpriteObj *sprite);
extern void Sub_0804E130(struct Enemy *enemy, const struct MapOffset *pos, u32 angle); // Turn the background
extern void Sub_0804E19C(struct Enemy *enemy, struct VaultWheelWork *wheel, u16 angle); // Turn the needle
extern void Sub_0804E220(struct Enemy *enemy, struct VaultWheelWork *wheel);        // Update the sprites
extern bool32 Sub_0804E2A0(struct GameState *gs);                                   // Are all dials solved?
extern void Sub_0804FF84(struct SpriteObj **prompts, u32 hidden);                   // Create the button prompts
extern void Sub_08050058(struct SpriteObj **prompts);
extern void Sub_0805007C(struct SpriteObj **prompts);
extern bool32 Sub_0806C470(struct GameState *gs, struct SpriteObj *sprite, u8 direction); // Walk next to a sprite
extern bool32 Sub_0806C4D4(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern bool32 Sub_0806C550(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern bool32 Sub_0806C5CC(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern bool32 Sub_0806C61C(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern s32 Sub_08073F30(struct GameState *gs, s32 arg1, s32 arg2, void (*callback)(struct Enemy *enemy), struct Enemy *enemy);
extern s32 Sub_0807CC74(u32 arg0, void (*callback)(u32 unused, struct Enemy *enemy), struct Enemy *enemy);
extern void Sub_08084868(struct GameState *gs, s32 paletteId);

// ---------------------------------------------------------------- Wheel

// 0x0804D450
void Sub_0804D450(void)
{
    vu32 tmp = 0;

    CpuSet((void *)&tmp, &gUnk_0203600C, CPU_SET_SRC_FIXED | CPU_SET_32BIT | 2);
}

// 0x0804D470
void Sub_0804D470(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct VaultWheelWork *wheel = ENEMY_WORK(enemy, VaultWheelWork);
    struct EnemySpawn link;
    s32 pos = 0;
    u32 index;
    u32 i;

    if (Sub_0804E2A0(enemy->gs) == TRUE)
    {
        wheel->visible = TRUE;
        wheel->hatch = WHEEL_HATCH_OPEN;
    }
    else
    {
        enemy->flags &= ~(ENEMY_CLASS_DRILLABLE | 8);
    }
    index = Sub_080124B0(enemy->gs, ENEMY_TYPE_VAULT_LINK, &pos);
    Sub_08012710(enemy->gs, index, &link);
    Sub_08012BAC(&wheel->center, link.x, link.y);
    Sub_0804DF48(enemy);
    Sub_0807CC74(0, Sub_0804D844, enemy);
    Sub_0804DF9C(enemy, wheel, TRUE);
    Sub_0804E038(enemy, wheel, TRUE);
    Sub_0804DFCC(enemy, wheel, TRUE);
    for (i = 0; i < VAULT_WHEEL_DIAL_COUNT; i++)
        Sub_0801B2C4(enemy, ENEMY_TYPE_VAULT_DIAL, (u16)i, link.x, link.y);
    for (i = 0; i < VAULT_WHEEL_LAMP_COUNT; i++)
    {
        const struct MapOffset *offsets = gUnk_082EE9E8;
        const struct MapOffset *offset = &offsets[i];
        s32 direction = offset->x < 0 ? 3 : 2;

        Sub_0801B358(&gUnk_08233824, enemy->gs, ENEMY_TYPE_VAULT_LAMP, (u16)((i << 8) | direction), link.x + offset->x, link.y + offset->y, PALETTE_VAULT);
    }
    if (wheel->hatch == WHEEL_HATCH_OPEN)
        enemy->pos.y -= WHEEL_HEIGHT;
    Sub_08012C08(&enemy->body, &enemy->pos, 15, 8);
    enemy->drillRect = enemy->hitRect = enemy->body;
    Sub_0804E220(enemy, wheel);
    Sub_08084868(enemy->gs, PALETTE_VAULT);
}

// 0x0804D5DC
void Sub_0804D5DC(struct Enemy *enemy)
{
    struct VaultWheelWork *wheel = ENEMY_WORK(enemy, VaultWheelWork);
    struct KeyState *keys = Sub_0800B534(enemy->gs);
    s32 gear;
    s32 phase;

    wheel->offsetY = 0;
    gear = Player_GetDrillGear(enemy->gs);
    if (gear == 3)
        Sub_0802B6B4(&enemy->lastHitId);

    if ((keys->pressed & KEY_B) && wheel->control == WHEEL_CONTROL_PLAYER
     && ENEMY_PHASE(enemy) != WHEEL_PHASE_LEAVE && ENEMY_PHASE(enemy) != WHEEL_PHASE_TURN_GEAR3 && gear == 3)
    {
        ENEMY_STEP(enemy) = 0;
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_PHASE(enemy) = WHEEL_PHASE_LEAVE;
    }

    phase = gUnk_082F422C[ENEMY_PHASE(enemy)](enemy, wheel);
    if (phase == WHEEL_PHASE_REMOVE)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    if (phase != WHEEL_PHASE_NO_CHANGE)
    {
        ENEMY_PHASE(enemy) = phase;
        ENEMY_STEP(enemy) = 0;
        ENEMY_COUNT2(enemy) = 0;
    }
    Sub_0804E220(enemy, wheel);
    Sub_0804E130(enemy, &wheel->center, wheel->angle);
    Sub_0804E19C(enemy, wheel, wheel->angle);
    if (wheel->prompts[0] != NULL)
        Sub_0805007C(wheel->prompts);
}

// 0x0804D6B0
void Sub_0804D6B0(struct Enemy *enemy)
{
    struct VaultWheelWork *wheel = ENEMY_WORK(enemy, VaultWheelWork);

    Sub_0801B064(wheel->sprite);
    Sub_0804E0F8(wheel->needle);
    Sub_0801B064(wheel->shadow);
}

// 0x0804D6D0
void Sub_0804D6D0(struct Enemy *enemy)
{
    struct VaultWheelWork *wheel = ENEMY_WORK(enemy, VaultWheelWork);

    Sub_0801BF48(&wheel->savedSprite, wheel->sprite);
    Sub_0801B064(wheel->sprite);
    Sub_0804E0F8(wheel->needle);
    Sub_0801BF48(&wheel->savedShadow, wheel->shadow);
    Sub_0801B064(wheel->shadow);
}

// 0x0804D704
void Sub_0804D704(struct Enemy *enemy)
{
    struct VaultWheelWork *wheel = ENEMY_WORK(enemy, VaultWheelWork);

    Sub_0804DF9C(enemy, wheel, FALSE);
    Sub_0801BF58(&wheel->savedSprite, wheel->sprite);
    Sub_0806C4D4(wheel->sprite, 3, TRUE);
    Sub_0804E038(enemy, wheel, TRUE);
    if (wheel->hatch == WHEEL_HATCH_LOCKED)
    {
        SpriteAnim_Start(wheel->needle, 0, 0);
        SpriteAnim_ApplyFrame(wheel->needle, gUnk_08323DB4);
        Sub_08019D9C(OBJ_PALETTE_COLOR(wheel->needle->oam.bits.paletteNum, 1), 1, 12, 0x7FFF);
    }
    Sub_0804DFCC(enemy, wheel, FALSE);
    Sub_0801BF58(&wheel->savedShadow, wheel->shadow);
    if (wheel->hatch == WHEEL_HATCH_CLOSED)
        SpriteAnim_ApplyFrame(wheel->shadow, gUnk_082F41D0);
    else if (wheel->hatch == WHEEL_HATCH_OPEN)
        SpriteAnim_ApplyFrame(wheel->shadow, gUnk_082F41F0);
    else
        SpriteAnim_ApplyFrame(wheel->shadow, gUnk_082F41E0);
    Sub_0804E220(enemy, wheel);
}

// 0x0804D7CC
// The drill touches the wheel.
u32 Sub_0804D7CC(struct Enemy *enemy)
{
    struct VaultWheelWork *wheel = ENEMY_WORK(enemy, VaultWheelWork);

    if (Sub_0802F478(enemy->gs) && Sub_080175B8(enemy->gs) == 3 && wheel->opened != TRUE)
    {
        if (wheel->control == WHEEL_CONTROL_NONE)
        {
            ENEMY_STEP(enemy) = 0;
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_PHASE(enemy) = WHEEL_PHASE_ENTER;
            wheel->control = WHEEL_CONTROL_ENTERING;
        }
        else
        {
            if (wheel->control == WHEEL_CONTROL_PLAYER)
            {
                wheel->gear = Player_GetDrillGear(enemy->gs);
                wheel->turn = Sub_080175A8(enemy->gs);
                Sub_0802B668(enemy->gs, 0, &enemy->lastHitId);
            }
            Sub_080117FC(enemy->gs, 8);
        }
    }
    return 0;
}

// 0x0804D844
// Restores the background after a menu.
void Sub_0804D844(u32 unused, struct Enemy *enemy)
{
    struct VaultWheelWork *wheel = ENEMY_WORK(enemy, VaultWheelWork);

    Sub_0804DF48(enemy);
    Sub_0804E130(enemy, &wheel->center, wheel->angle);
    Sub_0804E19C(enemy, wheel, wheel->angle);
}

// 0x0804D870
s32 Sub_0804D870(struct Enemy *enemy, struct VaultWheelWork *wheel)
{
    if (wheel->visible && wheel->control != WHEEL_CONTROL_NONE)
    {
        switch (ENEMY_STEP(enemy))
        {
        case 0:
            Sub_0800B380(enemy->gs, 1);
            Sub_08010E20(enemy->gs);
            Sub_0802FF64(enemy->gs, 13);
            SpriteAnim_Start(wheel->sprite, 0, 0);
            NEXT_STEP(enemy);
            break;
        case 1:
            if (Sub_0806C4D4(wheel->sprite, 3, FALSE) == TRUE && Sub_0806C470(enemy->gs, wheel->sprite, 3) == TRUE)
                NEXT_STEP(enemy);
            break;
        case 2:
            Sub_08010E10(enemy->gs);
            Sub_0804FF84(wheel->prompts, TRUE);
            wheel->control = WHEEL_CONTROL_PLAYER;
            return WHEEL_PHASE_IDLE;
        }
    }
    return WHEEL_PHASE_NO_CHANGE;
}

// 0x0804D914
s32 Sub_0804D914(struct Enemy *enemy, struct VaultWheelWork *wheel)
{
    s32 i;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0800B254(enemy->gs, LOCK_ALL);
        SpriteAnim_Start(wheel->sprite, 0, 0);
        NEXT_STEP(enemy);
        break;
    case 1:
        if (Sub_0806C550(wheel->sprite, 3, FALSE) == TRUE)
            NEXT_STEP(enemy);
        break;
    case 2:
        Sub_08050058(wheel->prompts);
        for (i = 0; i < VAULT_WHEEL_PROMPT_COUNT; i++)
            wheel->prompts[i] = NULL;
        Sub_0800B260(enemy->gs, LOCK_ALL);
        Sub_0802FF64(enemy->gs, 0);
        wheel->control = WHEEL_CONTROL_NONE;
        Sub_0800B380(enemy->gs, 0);
        if (wheel->opened == TRUE)
        {
            Sub_08017780(enemy->gs);
            Sub_0802140C(enemy->gs, 1);
            Sub_0800B254(enemy->gs, 1);
            return WHEEL_PHASE_CLOSE;
        }
        return WHEEL_PHASE_ENTER;
    }
    return WHEEL_PHASE_NO_CHANGE;
}

// 0x0804D9D4
s32 Sub_0804D9D4(struct Enemy *enemy, struct VaultWheelWork *wheel)
{
    if (wheel->visible)
    {
        SpriteAnim_Start(wheel->sprite, 0, 0);
        Sub_0806C5CC(wheel->sprite, 3, FALSE);
        SpriteAnim_Start(wheel->sprite, 0, 0);
        if (enemy->drillHitting)
        {
            if (wheel->turn == 0)
            {
                wheel->offsetY = 1;
                Sub_08017780(enemy->gs);
                Sub_0802A0B0(5);
                Sub_08029E54(SOUND_WHEEL_LOCKED);
            }
            else if (wheel->gear != 3)
            {
                if (wheel->gear == 0)
                    return WHEEL_PHASE_TURN_GEAR1;
                if (wheel->gear == 1)
                    return WHEEL_PHASE_TURN_GEAR2;
                if (wheel->gear == 2)
                    return WHEEL_PHASE_TURN_GEAR3;
            }
        }
    }
    return WHEEL_PHASE_NO_CHANGE;
}

// 0x0804DA68
// In first gear the wheel only rattles.
s32 Sub_0804DA68(struct Enemy *enemy, struct VaultWheelWork *wheel)
{
    s32 gear;

    Sub_0806C61C(wheel->sprite, 3, FALSE);
    gear = Player_GetDrillGear(enemy->gs);
    if (gear == 3)
        return WHEEL_PHASE_STOP;
    if (gear == 1)
        return WHEEL_PHASE_TURN_GEAR2;
    if (gear == 2)
        return WHEEL_PHASE_TURN_GEAR3;
    if ((s16)wheel->angle > 0)
        wheel->angle = -0x80;
    else
        wheel->angle = 0x80;
    Sub_08029E54(5);
    return WHEEL_PHASE_NO_CHANGE;
}

// 0x0804DABC
s32 Sub_0804DABC(struct Enemy *enemy, struct VaultWheelWork *wheel)
{
    s32 gear;

    Sub_0806C61C(wheel->sprite, 3, FALSE);
    gear = Player_GetDrillGear(enemy->gs);
    if (gear == 3)
        return WHEEL_PHASE_STOP;
    if (gear == 2)
        return WHEEL_PHASE_TURN_GEAR3;
    if ((s16)wheel->angle > 0)
        wheel->angle = -0x100;
    else
        wheel->angle = 0x100;
    Sub_08029E54(5);
    return WHEEL_PHASE_NO_CHANGE;
}

// 0x0804DB04
// Third gear turns the wheel half around, which opens the vault.
s32 Sub_0804DB04(struct Enemy *enemy, struct VaultWheelWork *wheel)
{
    s32 gear;
    u16 angle;

    Sub_0806C61C(wheel->sprite, 3, FALSE);
    gear = Player_GetDrillGear(enemy->gs);
    if (gear == 3)
    {
        wheel->control = WHEEL_CONTROL_RELEASED;
        return WHEEL_PHASE_RETURN;
    }

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        wheel->angle = 0x300;
        NEXT_STEP(enemy);
        break;
    case 1:
        Sub_08029E54(SOUND_WHEEL_RISE);
        wheel->angle = 0;
        NEXT_STEP(enemy);
        break;
    case 2:
        angle = wheel->angle - 0x200;
        if (wheel->angle > 0x8000 && angle <= 0x8000)
        {
            Sub_0800B254(enemy->gs, 1);
            wheel->angle = 0x8000;
            wheel->opened = TRUE;
            Sub_08010A64(2, 0, 6, 0);
            Sub_0802A0B0(SOUND_WHEEL_RISE);
            Sub_08029E54(SOUND_WHEEL_OPENED);
            return WHEEL_PHASE_LEAVE;
        }
        wheel->angle = angle;
        break;
    }
    return WHEEL_PHASE_NO_CHANGE;
}

// 0x0804DBB4
s32 Sub_0804DBB4(struct Enemy *enemy, struct VaultWheelWork *wheel)
{
    wheel->angle = 0;
    SpriteAnim_Start(wheel->sprite, 0, 0);
    Sub_0806C5CC(wheel->sprite, 3, FALSE);
    return WHEEL_PHASE_IDLE;
}

// 0x0804DBD8
// The wheel turns back.
s32 Sub_0804DBD8(struct Enemy *enemy, struct VaultWheelWork *wheel)
{
    u16 angle;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        SpriteAnim_Start(wheel->sprite, 0, 0);
        Sub_0806C5CC(wheel->sprite, 3, FALSE);
        NEXT_STEP(enemy);
        // fallthrough
    case 1:
        angle = wheel->angle + 0x300;
        if (wheel->angle > angle || wheel->angle < 0x4000)
        {
            wheel->angle = 0;
            Sub_08010A64(2, 0, 6, 0);
            Sub_0802A0B0(SOUND_WHEEL_RISE);
            Sub_08029E54(SOUND_WHEEL_OPENED);
            wheel->control = WHEEL_CONTROL_PLAYER;
            return WHEEL_PHASE_IDLE;
        }
        wheel->angle = angle;
        break;
    }
    return WHEEL_PHASE_NO_CHANGE;
}

// 0x0804DC54
s32 Sub_0804DC54(struct Enemy *enemy, struct VaultWheelWork *wheel)
{
    s32 door = Sub_0800E4B4(enemy->gs, ENEMY_TYPE_VAULT_DOOR, NULL);

    if (door != -1)
    {
        wheel->door = door;
        Sub_08073F30(enemy->gs, 2, 1, Sub_0804DF20, enemy);
    }
    return WHEEL_PHASE_NO_CHANGE;
}

// 0x0804DC94
// All dials are solved: the hatch opens and the wheel rises out of it.
s32 Sub_0804DC94(struct Enemy *enemy, struct VaultWheelWork *wheel)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0800B254(enemy->gs, LOCK_ALL);
        wheel->visible = TRUE;
        wheel->hatch = WHEEL_HATCH_OPEN;
        Sub_08029E54(SOUND_HATCH);
        NEXT_STEP(enemy);
        // fallthrough
    case 1:
        SpriteAnim_Update(wheel->shadow, gUnk_082F41D0);
        if (wheel->shadow->anim.event == ANIM_EVENT_END)
            NEXT_STEP(enemy);
        break;
    case 2:
        if (++ENEMY_COUNT2(enemy) > 20)
        {
            ENEMY_COUNT2(enemy) = 0;
            Sub_08029E54(SOUND_WHEEL_RISE);
            NEXT_STEP(enemy);
        }
        break;
    case 3:
        enemy->pos.y--;
        if (enemy->spawnPos.y - enemy->pos.y >= WHEEL_HEIGHT)
        {
            enemy->pos.y = enemy->spawnPos.y - WHEEL_HEIGHT;
            Sub_0802A0B0(SOUND_WHEEL_RISE);
            Sub_08029E54(SOUND_WHEEL_STOP);
            NEXT_STEP(enemy);
        }
        break;
    case 4:
        ENEMY_COUNT2(enemy)++;
        if (ENEMY_COUNT2(enemy) & 1)
            enemy->pos.y -= 2;
        else
            enemy->pos.y += 2;
        if (ENEMY_COUNT2(enemy) > 3)
        {
            enemy->pos.y = enemy->spawnPos.y - WHEEL_HEIGHT;
            ENEMY_COUNT2(enemy) = 0;
            NEXT_STEP(enemy);
        }
        break;
    case 5:
        if (++ENEMY_COUNT2(enemy) > 30)
        {
            ENEMY_COUNT2(enemy) = 0;
            NEXT_STEP(enemy);
        }
        break;
    default:
        Sub_0800B260(enemy->gs, LOCK_ALL);
        return WHEEL_PHASE_ENTER;
    }
    return WHEEL_PHASE_NO_CHANGE;
}

// 0x0804DDCC
// The wheel sinks back into the hatch and the needle lights up.
s32 Sub_0804DDCC(struct Enemy *enemy, struct VaultWheelWork *wheel)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08029E54(SOUND_WHEEL_RISE);
        NEXT_STEP(enemy);
        // fallthrough
    case 1:
        enemy->pos.y++;
        if (enemy->spawnPos.y <= enemy->pos.y)
        {
            enemy->pos.y = enemy->spawnPos.y;
            Sub_0802A0B0(SOUND_WHEEL_RISE);
            NEXT_STEP(enemy);
        }
        break;
    case 2:
        if (++ENEMY_COUNT2(enemy) > 10)
        {
            Sub_08029E54(SOUND_HATCH);
            SpriteAnim_Start(wheel->shadow, 0, 0);
            NEXT_STEP(enemy);
        }
        break;
    case 3:
        SpriteAnim_Update(wheel->shadow, gUnk_082F41E0);
        if (wheel->shadow->anim.event == ANIM_EVENT_END)
            NEXT_STEP(enemy);
        break;
    case 4:
        wheel->hatch = WHEEL_HATCH_LOCKED;
        enemy->flags &= ~(ENEMY_CLASS_DRILLABLE | 8);
        NEXT_STEP(enemy);
        break;
    case 5:
        Sub_08029E54(SOUND_NEEDLE);
        SpriteAnim_Start(wheel->needle, 0, 0);
        NEXT_STEP(enemy);
        // fallthrough
    case 6:
        SpriteAnim_Update(wheel->needle, gUnk_08323DC8);
        if (wheel->needle->anim.event == ANIM_EVENT_END)
        {
            ENEMY_COUNT2(enemy) = 0;
            NEXT_STEP(enemy);
        }
        break;
    case 7:
        ENEMY_COUNT2(enemy)++;
        Sub_08019D9C(OBJ_PALETTE_COLOR(wheel->needle->oam.bits.paletteNum, 1), 1, ENEMY_COUNT2(enemy), 0x7FFF);
        if (ENEMY_COUNT2(enemy) >= 12)
            NEXT_STEP(enemy);
        break;
    default:
        Sub_0800B260(enemy->gs, 1);
        return WHEEL_PHASE_FIND_DOOR;
    }
    return WHEEL_PHASE_NO_CHANGE;
}

// 0x0804DF1C
s32 Sub_0804DF1C(struct Enemy *enemy, struct VaultWheelWork *wheel)
{
    return WHEEL_PHASE_REMOVE;
}

// 0x0804DF20
void Sub_0804DF20(struct Enemy *enemy)
{
    struct VaultWheelWork *wheel = ENEMY_WORK(enemy, VaultWheelWork);

    ENEMY_PHASE(enemy) = WHEEL_PHASE_DONE;
    ENEMY_STEP(enemy) = 0;
    ENEMY_COUNT2(enemy) = 0;
    Game_EnterDoor(enemy->gs, wheel->door);
}

// 0x0804DF48
void Sub_0804DF48(struct Enemy *enemy)
{
    struct VaultWheelWork *wheel = ENEMY_WORK(enemy, VaultWheelWork);

    Sub_08048714(BG_VAULT, gUnk_082EEA04, 0, 0, FALSE);
    Bg_LoadTilemap(BG_VAULT, gUnk_082EF740, 256, 0);
    Sub_0804E130(enemy, &wheel->center, 0);
    Sub_0804E19C(enemy, wheel, 0);
    Bg_ShowAndSync(BG_VAULT);
}

// 0x0804DF9C
void Sub_0804DF9C(struct Enemy *enemy, struct VaultWheelWork *wheel, u32 stand)
{
    wheel->sprite = Sub_0801AF20(enemy, 2);
    wheel->sprite->priority = 126;
    SpriteAnim_Start(wheel->sprite, 0, 0);
    if (stand)
        Sub_0806C4D4(wheel->sprite, 3, FALSE);
}

// 0x0804DFCC
void Sub_0804DFCC(struct Enemy *enemy, struct VaultWheelWork *wheel, u32 showHatch)
{
    wheel->shadow = Sub_0801AF9C(enemy, 7);
    wheel->shadow->priority = 125;
    wheel->shadow->tiles = gUnk_082F4150;
    wheel->shadow->oam.bits.paletteNum = Sub_08012810(PALETTE_VAULT);
    SpriteAnim_Start(wheel->shadow, 0, 0);
    if (showHatch)
    {
        if (wheel->hatch == WHEEL_HATCH_CLOSED)
            SpriteAnim_ApplyFrame(wheel->shadow, gUnk_082F41D0);
        else
            SpriteAnim_ApplyFrame(wheel->shadow, gUnk_082F41F0);
    }
}
