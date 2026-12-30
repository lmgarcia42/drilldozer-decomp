#include "engine_5b9f0.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void Sub_0800A87C(struct GameState *gs, s32 state);
extern void Sub_0800FCD8(struct GameState *gs, struct MapRect *out);
extern bool32 Sub_0800FDE4(struct GameState *gs);
extern u32 Sub_08011A50(struct GameState *gs, u32 flags);
extern void Sub_08018E94(const void *src, u16 offset, u16 size);
extern void Sub_08018EDC(u16 value, u16 offset, u16 size);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_08019B44(void);
extern void Sub_08019B54(u32 enable);
extern bool8 Sub_08019B88(void);
extern void Sub_08029B20(u16 song);
extern void Sub_08029BA8(void);
extern void Sub_0802A0A0(void);
extern void Sub_0802A180(void);
extern s32 Sub_0802BBF8(struct GameState *gs);
extern bool32 Sub_08038ED8(struct GameState *gs, u32 group);
extern void Sub_08079718(u32 arg);
extern void Sub_0807BC68(s32 a, s32 b, s32 c, s32 d);
extern void Sub_0807BEB0(void);
extern u8 Sub_0807C898(u8 type, s16 x, s16 y, u8 a3);
extern void Sub_0807C9BC(u8 id);
extern bool32 Sub_0807C9F4(u8 id);
extern void Sub_0807CA28(u8 id);
extern void Sub_0807CA50(u8 id);
extern void Sub_0807CA9C(u8 id, u8 hidden);
extern void Sub_08097930(u8 gearUpId);
extern void Sub_080C38A4(u8 a, u8 b);
extern u16 Sub_080C38EC(u8 slot, u8 isOffset);
extern const u8 *Sub_080D31DC(void);
extern void Sub_080E44D4(struct GameState *gs, u32 arg);

// 0x0805B9F0
void Sub_0805B9F0(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct AlarmTrigger *work = ENEMY_WORK(enemy, AlarmTrigger);

    Sub_08012C08(&enemy->body, &enemy->spawnPos, 1, 1);
    enemy->drillRect = enemy->body;
    Sub_08012C08(&enemy->hitRect, &enemy->spawnPos, 4, 80);
    work->group = spawn->param;
    work->flag = (u16)(spawn->param >> 8);
    if (!GameFlag_Get(enemy->gs, work->flag))
    {
        ENEMY_PHASE(enemy) = 0;
        if (!Sub_0801B5E0(enemy))
        {
            Sub_08011F10(enemy->index);
            Sub_0801B1C4(enemy);
        }
    }
    else
    {
        if (work->flag != 0)
            Sub_08038ED8(enemy->gs, work->group);
        ENEMY_PHASE(enemy) = 5;
    }
}

// 0x0805BA74
void Sub_0805BA74(struct Enemy *enemy)
{
    struct AlarmTrigger *work = ENEMY_WORK(enemy, AlarmTrigger);
    struct MapRect rect;

    switch (ENEMY_PHASE(enemy))
    {
    case 0:
        if (Sub_0800FDE4(enemy->gs) == TRUE)
        {
            Sub_0800FCD8(enemy->gs, &rect);
            if (Sub_08012D40(&rect, &enemy->pos) == TRUE)
                ENEMY_PHASE(enemy) = 1;
        }
        break;
    case 1:
        Sub_08029E54(0x10D);
        Sub_08038ED8(enemy->gs, work->group);
        ENEMY_PHASE(enemy) = 2;
        break;
    case 2:
        if (!Sub_08019B88())
        {
            if (work->flashTimer <= 0)
            {
                Sub_08019084(0xFFFF1FFF, 1, 0, 5, 0x2E5F);
                work->flashTimer = 10;
                ENEMY_PHASE(enemy) = 3;
            }
            else
            {
                work->flashTimer--;
            }
        }
        if (work->timer < 30)
            work->timer++;
        break;
    case 3:
        if (!Sub_08019B88())
        {
            if (work->flashTimer <= 0)
            {
                Sub_08019084(0xFFFF1FFF, 1, 5, 0, 0x2E5F);
                work->flashTimer = 10;
                if (work->timer == 30)
                    ENEMY_PHASE(enemy) = 4;
                else
                    ENEMY_PHASE(enemy) = 2;
            }
            else
            {
                work->flashTimer--;
            }
        }
        if (work->timer < 30)
            work->timer++;
        break;
    case 4:
        if (!Sub_08019B88())
        {
            Sub_0802A0B0(0x10D);
            ENEMY_PHASE(enemy) = 5;
        }
        break;
    case 5:
    default:
        if (!Sub_0800FDE4(enemy->gs))
        {
            GameFlag_Set(enemy->gs, work->flag);
            Sub_0801B0B4(enemy->index);
            Sub_0801B1C4(enemy);
        }
        break;
    }
}

// 0x0805BBD8
void Sub_0805BBD8(struct Enemy *enemy)
{
    Sub_0802A0B0(0x10D);
}

// 0x0805BBE8
u32 Sub_0805BBE8(struct Enemy *enemy)
{
    struct AlarmTrigger *work = ENEMY_WORK(enemy, AlarmTrigger);

    work->triggered = 1;
    return 0;
}

// 0x0805BBF4
void Sub_0805BBF4(struct Enemy *enemy)
{
    Sub_0802A0B0(0x10D);
}

// 0x0805BC04
void Sub_0805BC04(struct Enemy *enemy)
{
    switch (ENEMY_PHASE(enemy))
    {
    case 2:
    case 3:
        Sub_08029E54(0x10D);
        ENEMY_PHASE(enemy) = 1;
        break;
    }
}

// 0x0805BC28
const void *Sub_0805BC28(s32 a, s32 b, s32 c)
{
    return gUnk_0831F7D0[a][c].tiles;
}

// 0x0805BC3C
const void *Sub_0805BC3C(s32 a, s32 b, s32 c)
{
    return gUnk_0831F7D0[a][c].palettes[b];
}

// 0x0805BC58
s32 Sub_0805BC58(s32 x)
{
    if (x <= 0)
        x = -x;
    return x;
}

// 0x0805BC64
s32 Sub_0805BC64(struct DrillSpin *spin)
{
    struct KeyState *keys = Input_GetKeyState();
    s32 level = Sub_0805BC58(spin->spinDir);
    s32 idx = 0;
    u32 key;

    if (level != 1)
        idx = level - 1;
    if (keys->pressed & L_BUTTON)
    {
        key = L_BUTTON;
        if (spin->lastKey == R_BUTTON && spin->spinDir > 0)
        {
            level = 1;
            idx = 0;
            spin->maxLevel = 0;
            spin->spinDir |= -1;
            spin->holdCount = 0;
            spin->releaseTimer = 0;
            spin->pressTimer = 0;
            spin->curKey = key;
        }
        spin->lastKey = key;
    }
    else if (keys->pressed & R_BUTTON)
    {
        key = R_BUTTON;
        if (spin->lastKey == L_BUTTON && spin->spinDir < 0)
        {
            level = 1;
            idx = 0;
            spin->maxLevel = 0;
            spin->spinDir = 1;
            spin->holdCount = 0;
            spin->releaseTimer = 0;
            spin->pressTimer = 0;
            spin->curKey = key;
        }
        spin->lastKey = key;
    }
    else
    {
        key = 0;
    }
    spin->pressTimer++;
    if (gUnk_0831F730[idx].maxPress < spin->pressTimer)
    {
        key = 0;
        spin->releaseTimer = gUnk_0831F730[idx].maxRelease;
    }
    spin->curKey = key;
    if (gUnk_0831F730[idx].holdTarget < spin->holdCount)
    {
        if (level <= 7)
        {
            level++;
            if (level == 7)
                Sub_08029E54(0xC8);
            if (level == 8)
                Sub_08029E54(0xC9);
        }
        spin->holdCount = 0;
        spin->releaseTimer = 0;
        spin->pressTimer = 0;
    }
    if (key == R_BUTTON || key == L_BUTTON)
    {
        spin->releaseTimer = 0;
        spin->holdCount++;
    }
    else
    {
        spin->releaseTimer++;
        if (gUnk_0831F730[idx].maxRelease < spin->releaseTimer)
        {
            spin->pressTimer = 0;
            spin->holdCount = 0;
            spin->releaseTimer = 0;
            if (level != 1)
                level--;
        }
    }
    if (spin->spinDir > 0)
        spin->spinDir = level;
    else
        spin->spinDir = -level;
    if (idx >= spin->maxLevel)
        spin->maxLevel = idx;
    return idx;
}

// 0x0805BDA8
struct MapOffset Sub_0805BDA8(s32 level, struct DrillSpin *spin)
{
    spin->shakeFrame++;
    spin->shakeFrame %= 4;
    return gUnk_0831F730[level].shakeOffsets[spin->shakeFrame];
}

// 0x0805BDD8
void Sub_0805BDD8(u8 level)
{
    /* FAKEMATCH: preserve redundant r2/r1 register copies preventing lsr #24 + lsl #5 fold */
    register u32 r2 asm("r2") = level;
    register u32 r1 asm("r1") = level;
    asm("" :: "r"(r1), "r"(r2));

    Sub_08018E94(gUnk_0831BC84[r2], 0x70, 0x20);
}

// 0x0805BDF8
void Sub_0805BDF8(struct Task *task, struct StatusScreen *screen)
{
    s32 i;

    for (i = 0; i < 5; i++)
    {
        if (screen->uiSprites[i] != NULL)
            SpriteAnim_Update(screen->uiSprites[i], gUnk_0831F6A8[i]);
    }
    if (screen->buttonIds[0] != 0xFF)
    {
        Sub_0807CA50(screen->buttonIds[0]);
        Sub_0807CA50(screen->buttonIds[1]);
    }
    if (screen->mode == 0 && screen->state != 0)
    {
        Sprite_BuildOam();
        Sub_08019B44();
    }
    gUnk_0831F890[screen->state](task, screen);
}

// 0x0805BE70
void Sub_0805BE70(struct Task *task, struct StatusScreen *screen)
{
    Sub_0805C328(screen);
    Sub_0805C57C(screen, 1);
}

// 0x0805BE88
void Sub_0805BE88(struct Task *task, struct StatusScreen *screen)
{
    if (Sub_0805C434(screen) == TRUE)
        Sub_0805C57C(screen, 2);
}

// 0x0805BEA4
void Sub_0805BEA4(struct Task *task, struct StatusScreen *screen)
{
    Bg_CopyToTilemapBuffer(0, gUnk_08316ED4, 0, 0);
    Sub_0805C86C(screen);
    Bg_CopyTilemapBufferToVram(0);
    Bg_ShowAndSync(0);

    Bg_CopyToTilemapBuffer(1, gUnk_08317800, 0, 0);
    Bg_CopyTilemapBufferToVram(1);
    Bg_ShowAndSync(1);

    Bg_CopyToTilemapBuffer(2, gUnk_08318E90, 0, 0);
    Bg_CopyTilemapBufferToVram(2);
    Bg_ShowAndSync(2);

    Bg_SetAffineParams(2, 0x6800, 0x6800, 36, 80, 0x100, 0x100, (u16)((u32)(-(screen->rotation << 24)) >> 16));
    if (screen->mode == 0 || screen->mode == 2)
        Sub_08019084(-1, -4, 16, 0, 0xFFFF);
    else
        Sub_08019084(-1, -4, 16, 0, 0);
    Sub_08019B54(0);
    if (screen->isGearUp == 1)
        Sub_0805C57C(screen, 6);
    else
        Sub_0805C57C(screen, 3);
}

// 0x0805BF88
void Sub_0805BF88(struct Task *task, struct StatusScreen *screen)
{
    struct KeyState *keys = Input_GetKeyState();
    struct MapOffset shake;

    if (screen->buttonChoice == 0)
    {
        if (!Sub_08019B88())
        {
            if (keys->pressed & A_BUTTON)
            {
                Sub_08029E54(0x134);
                Sub_0807CA28(screen->buttonIds[0]);
                screen->buttonChoice = 1;
            }
            else if (keys->pressed & (B_BUTTON | SELECT_BUTTON))
            {
                Sub_08029E54(0x126);
                Sub_0807CA28(screen->buttonIds[1]);
                screen->buttonChoice = 2;
            }
        }
    }
    else
    {
        if (++screen->closeTimer > 4)
        {
            if (!Sub_0807C9F4(screen->buttonIds[0]))
                return;
            if (!Sub_0807C9F4(screen->buttonIds[1]))
                return;
            if (screen->buttonChoice == 1)
            {
                Sub_0805C57C(screen, 5);
                Sub_08019084(-1, -4, 0, 16, 0xFFFF);
            }
            else
            {
                Sub_0805C57C(screen, 4);
                if (screen->mode == 0)
                    Sub_08019084(-1, -4, 0, 16, 0xFFFF);
                else
                    Sub_08019084(-1, -4, 0, 16, 0);
            }
        }
    }
    shake = Sub_0805BDA8(Sub_0805BC64(&screen->spin), &screen->spin);
    Sub_0805BDD8(screen->spin.maxLevel);
    screen->rotation += screen->spin.spinDir;
    Bg_SetAffineParams(2, 0x6800, 0x6800, shake.x + 36, shake.y + 80, 0x100, 0x100, (u16)((u32)(-(screen->rotation << 24)) >> 16));
}

// 0x0805C0C0
void Sub_0805C0C0(struct Task *task, struct StatusScreen *screen)
{
    struct KeyState *keys = Input_GetKeyState();

    if (Sub_08019B88())
        return;
    switch (screen->step)
    {
    case 0:
        Sub_0805D190(screen, 13);
        screen->step++;
        break;
    case 1:
        screen->gearTextSprites[0].sprite->hidden = FALSE;
        screen->gearTextSprites[1].sprite->hidden = FALSE;
        screen->step++;
        break;
    default:
        if (screen->step == 6)
        {
            screen->gearTextSprites[0].sprite->hidden = TRUE;
            screen->gearTextSprites[1].sprite->hidden = TRUE;
        }
        if (screen->step == 8)
            Sub_08029B20(0xB7);
        Sub_0805D3D4(screen);
        screen->step++;
        break;
    case 90:
        Sub_08029BA8();
        Sub_0802A0A0();
        Sub_0805D424(screen);
        Sub_0805C57C(screen, 4);
        Sub_08019084(-1, -4, 0, 16, 0xFFFF);
        break;
    }
    if (keys->pressed & L_BUTTON)
        screen->spin.spinDir = -1;
    else if (keys->pressed & R_BUTTON)
        screen->spin.spinDir = 1;
    screen->rotation += screen->spin.spinDir;
    Bg_SetAffineParams(2, 0x6800, 0x6800, 36, 80, 0x100, 0x100, (u16)((u32)(-(screen->rotation << 24)) >> 16));
}

// 0x0805C1CC
void Sub_0805C1CC(struct Task *task, struct StatusScreen *screen)
{
    if (Sub_08019B88())
        return;
    Sub_0805C2F4(screen);
    Sub_0805C418(screen);
    switch (screen->mode)
    {
    case 1:
    case 2:
        Sub_0800A87C(screen->gs, 7);
        break;
    case 0:
    default:
        if (screen->isGearUp == 1)
            Sub_08097930(screen->gearUpId);
        else
            Sub_08079718(1);
        break;
    }
    Sub_0805CA14(screen);
    Sub_0805CCA4(screen);
    Sub_0805CD90(screen);
    Sub_0807BEB0();
    Sub_0800C1D8(screen->gs, screen->spin.maxLevel);
    Sub_08017BB0(screen->gs);
    Free(screen);
    Task_Destroy(task);
}

// 0x0805C250
void Sub_0805C250(struct Task *task, struct StatusScreen *screen)
{
    u8 mode;

    if (Sub_08019B88())
        return;
    mode = screen->mode;
    Sub_0805C2F4(screen);
    Sub_0805C418(screen);
    Sub_0805CA14(screen);
    Sub_0805CCA4(screen);
    Sub_0805CD90(screen);
    Sub_0807BEB0();
    Sub_0800C1D8(screen->gs, screen->spin.maxLevel);
    Sub_08017BB0(screen->gs);
    Free(screen);
    Task_Destroy(task);
    if (mode == 0)
        Sub_080E44D4(GameState_Get(), 0);
    else
        Sub_080E44D4(GameState_Get(), 1);
}

// 0x0805C2C4
void Sub_0805C2C4(struct StatusScreen *screen)
{
    s32 i;

    for (i = 0; i < 7; i++)
    {
        if (screen->windows[i] == 0xFF)
            screen->windows[i] = Window_Add(&gUnk_0831F6DC[i]);
    }
}

// 0x0805C2F4
void Sub_0805C2F4(struct StatusScreen *screen)
{
    s32 i;

    for (i = 0; i < 7; i++)
    {
        Window_FillPixels(screen->windows[i], 0);
        Window_CopyToVram(screen->windows[i], 2);
        Window_Remove(screen->windows[i]);
        screen->windows[i] = 0xFF;
    }
}

// 0x0805C328
void Sub_0805C328(struct StatusScreen *screen)
{
    Dma_RequestFill(0, (void *)VRAM, 0x8000, 1);
    Dma_RequestFill(0, (void *)(VRAM + 0x8000), 0x4000, 1);
    Sub_08018EDC(0, 0, 0x400);
    Gfx_SetDispReg(0, 0);
    Gfx_InitBgSystem();
    Bg_InitFromTemplates(1, gUnk_0831F724, 3);
    Bg_ChangeX(0, 0, 0);
    Bg_ChangeY(0, 0, 0);
    Bg_ChangeX(1, 0, 0);
    Bg_ChangeY(1, 0, 0);
    Bg_ChangeX(2, 0, 0);
    Bg_ChangeY(2, 0, 0);
    Bg_ChangeX(3, 0, 0);
    Bg_ChangeY(3, 0, 0);
    Window_Init(gUnk_0831F71C);
    Sub_0805C2C4(screen);
    Text_DeactivateAllPrinters();
    Gfx_SetDispReg(0, 0x1040);
    Bg_SetTilemapBuffer(0, screen->bg0Tilemap);
    Bg_SetTilemapBuffer(1, screen->bg1Tilemap);
    Bg_SetTilemapBuffer(2, screen->bg2Tilemap);
    Sub_08019B54(1);
}

// 0x0805C418
void Sub_0805C418(struct StatusScreen *screen)
{
    Bg_UnsetTilemapBuffer(0);
    Bg_UnsetTilemapBuffer(1);
    Bg_UnsetTilemapBuffer(2);
    Window_FreeAll();
}

// 0x0805C434
bool32 Sub_0805C434(struct StatusScreen *screen)
{
    switch (screen->step)
    {
    case 0:
        Sub_080C38A4(0, 15);
        break;
    case 1:
        Sub_08018E94(gUnk_0831BAE4, 0, 0x1A0);
        Sub_0805BDD8(screen->spin.maxLevel);
        break;
    case 2:
        break;
    case 3:
        Sub_08048714(1, gUnk_08317084, 0, 0x100, 0);
        break;
    case 4:
        if (screen->gs->unkF3 != 0)
        {
            Sub_08048714(1, Sub_0805BC28(3, screen->unk0C, 2), 0, 0, 0);
            Sub_08018E94(Sub_0805BC3C(3, screen->unk0C, 2), 0x30, 0x20);
        }
        else
        {
            Sub_08048714(1, Sub_0805BC28(screen->unk0B, screen->unk0C, 2), 0, 0, 0);
            Sub_08018E94(Sub_0805BC3C(screen->unk0B, screen->unk0C, 2), 0x30, 0x20);
        }
        break;
    case 5:
        Sub_08048714(2, gUnk_08318430, 0, 0, 0);
        break;
    case 6:
        Sub_08048714(0, gUnk_08316984, 0, 0, 0);
        break;
    default:
        if (Sub_080486FC() == TRUE)
            return FALSE;
        Sub_0805C8A0(screen);
        Sub_0805CA5C(screen);
        Sub_0805CCD8(screen);
        Sub_0807BC68(2, 8, 4, 5);
        if (screen->isGearUp == 1)
        {
            Sub_0807CA9C(screen->buttonIds[0], TRUE);
            Sub_0807CA9C(screen->buttonIds[1], TRUE);
        }
        return TRUE;
    }
    screen->step++;
    return FALSE;
}

// 0x0805C57C
void Sub_0805C57C(struct StatusScreen *screen, u8 state)
{
    screen->state = state;
    screen->step = 0;
}

// 0x0805C584
void Sub_0805C584(struct StatusScreen *screen, u8 *buf)
{
    u8 curStr[32];
    u8 maxStr[12];
    s32 cur = screen->gs->energy;
    s32 max = (screen->gs->energyTanks + 1) * 100;

    Sub_0804ABB0(curStr, cur, 0, 5);
    Sub_0804ABB0(maxStr, max, 0, 5);
    Sub_0804AADC(curStr, gUnk_0847343C);
    Sub_0804AADC(curStr, maxStr);
    Sub_0804AABC(buf, curStr);
}

// 0x0805C5DC
void Sub_0805C5DC(struct StatusScreen *screen, u8 *buf)
{
    Sub_0804ABB0(buf, Sub_0802BBF8(screen->gs), 2, 5);
}

// 0x0805C5F8
void Sub_0805C5F8(struct StatusScreen *screen)
{
    u8 win = screen->windows[0];

    Window_FillPixels(win, 0);
    Sub_0802C860(win, 0, 2, 4, gUnk_0831F3FC, 0, Sub_0805CFCC(screen->gs->map, screen->mode));
    Window_PutTilemap(win);
    Window_CopyToVram(win, 2);
}

// 0x0805C644
void Sub_0805C644(struct StatusScreen *screen)
{
    u8 win = screen->windows[1];

    Window_FillPixels(win, 0);
    Sub_0802C860(win, 0, 5, 0, gUnk_0831F3FC, 0, gUnk_0831F474[screen->unk0C]);
    Window_PutTilemap(win);
    Window_CopyToVram(win, 2);
}

// 0x0805C694
void Sub_0805C694(struct StatusScreen *screen)
{
    u8 win = screen->windows[2];

    Window_FillPixels(win, 0);
    Sub_0802C860(win, 0, 5, 0, gUnk_0831F3FC, 0, gUnk_0831F490[screen->unk0B]);
    Window_PutTilemap(win);
    Window_CopyToVram(win, 2);
}

// 0x0805C6E4
void Sub_0805C6E4(struct StatusScreen *screen)
{
    u8 win = screen->windows[3];
    s32 gear;

    if (screen->gs->unkEF != 0)
    {
        if (screen->gs->unkF0 != 0)
            gear = 3;
        else
            gear = 2;
    }
    else
    {
        if (screen->gs->unkF0 != 0)
            gear = 2;
        else
            gear = 1;
    }
    if (Sub_08011A50(screen->gs, 32) != 0)
        gear = 0;
    Window_FillPixels(win, 0);
    Sub_0802C860(win, 0, 5, 0, gUnk_0831F3FC, 0, gUnk_0831F480[gear]);
    Window_PutTilemap(win);
    Window_CopyToVram(win, 2);
}

// 0x0805C76C
void Sub_0805C76C(struct StatusScreen *screen)
{
    u8 win = screen->windows[4];
    u8 buf[20];

    Sub_0805C584(screen, buf);
    Window_FillPixels(win, 0);
    Sub_0802C860(win, 0, 5, 0, gUnk_0831F3FC, 0, buf);
    Window_PutTilemap(win);
    Window_CopyToVram(win, 2);
}

// 0x0805C7B8
void Sub_0805C7B8(struct StatusScreen *screen)
{
    u8 win = screen->windows[5];
    u8 buf[20];

    Sub_0805C5DC(screen, buf);
    Window_FillPixels(win, 0);
    Sub_0802C860(win, 0, 5, 0, gUnk_0831F3FC, 0, buf);
    Window_PutTilemap(win);
    Window_CopyToVram(win, 2);
}

// 0x0805C804
void Sub_0805C804(struct StatusScreen *screen)
{
    u8 win = screen->windows[6];

    if (screen->isGearUp == 1)
        return;
    Window_FillPixels(win, 0);
    Sub_0802C860(win, 0, 8, 0, gUnk_0831F3FC, 0, gUnk_0831F404);
    Sub_0802C860(win, 0, 0, 10, gUnk_0831F3FC, 0, gUnk_0831F40C);
    Window_PutTilemap(win);
    Window_CopyToVram(win, 2);
}

// 0x0805C86C
void Sub_0805C86C(struct StatusScreen *screen)
{
    Sub_0805C5F8(screen);
    Sub_0805C644(screen);
    Sub_0805C694(screen);
    Sub_0805C6E4(screen);
    Sub_0805C76C(screen);
    Sub_0805C7B8(screen);
    Sub_0805C804(screen);
}

// 0x0805C8A0
void Sub_0805C8A0(struct StatusScreen *screen)
{
    s32 i;

    screen->uiTileNum = Sub_080065D0(0, 0x3FF, 56);
    Sprite_QueueTileCopy(gUnk_08319764, OBJ_TILE_ADDR(screen->uiTileNum), 56 * 32);
    Sub_08018E94(&gUnk_0831BB04[0], 0x100, 0x20);
    Sub_08018E94(&gUnk_0831BB04[16], 0x110, 0x20);
    for (i = 0; i < 7; i++)
    {
        if (i == 5 || i == 6)
            continue;
        screen->uiSprites[i] = (struct SpriteObj *)Sprite_Alloc(gUnk_0831F8AC[i].x, gUnk_0831F8AC[i].y, 0);
        screen->uiSprites[i]->oam.bits.shape = 0;
        screen->uiSprites[i]->oam.bits.size = 1;
        screen->uiSprites[i]->oam.bits.paletteNum = 0;
        screen->uiSprites[i]->oam.bits.priority = 0;
        SET_TILE(screen->uiSprites[i], screen->uiTileNum);
        SpriteAnim_Start(screen->uiSprites[i], 0, 0);
        if (i < 5)
        {
            SpriteAnim_ApplyFrame(screen->uiSprites[i], gUnk_0831F6A8[i]);
            screen->uiSprites[i]->oam.bits.paletteNum = 0;
        }
        else if (i == 5)
        {
            SpriteAnim_ApplyFrame(screen->uiSprites[5], gUnk_0831F6BC[0]);
            screen->uiSprites[5]->oam.bits.paletteNum = 1;
        }
        else if (i == 6)
        {
            SpriteAnim_ApplyFrame(screen->uiSprites[6], gUnk_0831F6C4[0]);
            screen->uiSprites[6]->oam.bits.paletteNum = 1;
        }
    }
    screen->buttonIds[0] = Sub_0807C898(0, gUnk_0831F8AC[5].x, gUnk_0831F8AC[5].y, 12);
    screen->buttonIds[1] = Sub_0807C898(1, gUnk_0831F8AC[6].x, gUnk_0831F8AC[6].y, 12);
    Sub_0805CDC4(screen, FALSE);
}

// 0x0805CA14
void Sub_0805CA14(struct StatusScreen *screen)
{
    s32 i;

    for (i = 0; i < 7; i++)
    {
        if (i == 5 || i == 6)
            continue;
        if (screen->uiSprites[i] != NULL)
            CLEAR_SPRITE(screen->uiSprites[i]);
    }
    Sub_080066B8(screen->uiTileNum, 56);
    Sub_0807C9BC(screen->buttonIds[0]);
    Sub_0807C9BC(screen->buttonIds[1]);
}

// 0x0805CA5C
void Sub_0805CA5C(struct StatusScreen *screen)
{
    s32 i;

    screen->drillTileNum[0] = Sub_080065D0(0, 0x3FF, 64);
    screen->drillTileNum[1] = Sub_080065D0(0, 0x3FF, 64);
    Sprite_QueueTileCopy(Sub_0805BC28(screen->unk0B, screen->unk0C, 0), OBJ_TILE_ADDR(screen->drillTileNum[0]), 64 * 32);
    Sprite_QueueTileCopy(Sub_0805BC28(screen->unk0B, screen->unk0C, 1), OBJ_TILE_ADDR(screen->drillTileNum[1]), 64 * 32);
    Sub_08018E94(Sub_0805BC3C(screen->unk0B, screen->unk0C, 0), 0x120, 0x20);
    Sub_08018E94(Sub_0805BC3C(screen->unk0B, screen->unk0C, 1), 0x130, 0x20);
    screen->drillSprites[0] = (struct SpriteObj *)Sprite_Alloc(2, 22, 0);
    screen->drillSprites[1] = (struct SpriteObj *)Sprite_Alloc(32, 65, 0);
    for (i = 0; i < 2; i++)
    {
        screen->drillSprites[i]->oam.bits.shape = 0;
        screen->drillSprites[i]->oam.bits.size = 3;
        screen->drillSprites[i]->hidden = FALSE;
    }
    screen->drillSprites[0]->oam.bits.priority = 1;
    screen->drillSprites[1]->oam.bits.priority = 0;
    screen->drillSprites[0]->oam.bits.paletteNum = 2;
    SET_TILE(screen->drillSprites[0], screen->drillTileNum[0]);
    SpriteAnim_Start(screen->drillSprites[0], 0, 0);
    SpriteAnim_Update(screen->drillSprites[0], gUnk_0831F6CC);
    screen->drillSprites[1]->oam.bits.paletteNum = 3;
    SET_TILE(screen->drillSprites[1], screen->drillTileNum[1]);
    SpriteAnim_Start(screen->drillSprites[1], 0, 0);
    SpriteAnim_Update(screen->drillSprites[1], gUnk_0831F6D4);
    switch (screen->unk0B)
    {
    case 0:
    default:
        if (screen->gs->unkF3 != 0)
        {
            screen->drillSprites[0]->hidden = TRUE;
            screen->drillSprites[1]->hidden = TRUE;
        }
        Sub_08011A50(screen->gs, 32);
        screen->drillSprites[0]->x += 19;
        screen->drillSprites[0]->y += 4;
        screen->drillSprites[1]->x -= 3;
        screen->drillSprites[1]->y += 12;
        screen->drillSprites[1]->oam.bits.priority = 1;
        break;
    case 1:
        screen->drillSprites[0]->x += 20;
        screen->drillSprites[0]->y += 5;
        screen->drillSprites[0]->oam.bits.priority = 2;
        screen->drillSprites[1]->x -= 30;
        screen->drillSprites[1]->y -= 13;
        break;
    case 2:
        screen->drillSprites[0]->x -= 5;
        screen->drillSprites[0]->y += 19;
        screen->drillSprites[0]->oam.bits.priority = 0;
        screen->drillSprites[1]->x += 2;
        screen->drillSprites[1]->y -= 27;
        screen->drillSprites[1]->oam.bits.priority = 2;
        break;
    }
}

// 0x0805CCA4
void Sub_0805CCA4(struct StatusScreen *screen)
{
    s32 i;

    for (i = 0; i < 2; i++)
    {
        if (screen->drillSprites[i] != NULL)
            CLEAR_SPRITE(screen->drillSprites[i]);
    }
    Sub_080066B8(screen->drillTileNum[0], 64);
    Sub_080066B8(screen->drillTileNum[1], 64);
}

// 0x0805CCD8
void Sub_0805CCD8(struct StatusScreen *screen)
{
    s32 i;

    screen->tankTileNum = Sub_080065D0(0, 0x3FF, 2);
    Sprite_QueueTileCopy(gUnk_08237784, OBJ_TILE_ADDR(screen->tankTileNum), 2 * 32);
    Sub_08018E94(gUnk_08237144, 0x140, 0x20);
    for (i = 0; i < screen->energyTanks; i++)
    {
        struct SpriteObj *sprite = (struct SpriteObj *)Sprite_Alloc(182 + i * 8, 111, 0);

        screen->tankSprites[i] = sprite;
        sprite->oam.bits.shape = 0;
        sprite->oam.bits.size = 0;
        sprite->oam.bits.paletteNum = 4;
        SET_TILE(sprite, screen->tankTileNum);
        SpriteAnim_Start(sprite, 0, 0);
    }
}

// 0x0805CD90
void Sub_0805CD90(struct StatusScreen *screen)
{
    s32 i;

    for (i = 0; i < screen->energyTanks; i++)
    {
        if (screen->tankSprites[i] != NULL)
            CLEAR_SPRITE(screen->tankSprites[i]);
    }
    Sub_080066B8(screen->tankTileNum, 2);
}

// 0x0805CDC4
void Sub_0805CDC4(struct StatusScreen *screen, u8 hidden)
{
    s32 i;

    for (i = 0; i < 7; i++)
        screen->uiSprites[i]->hidden = hidden;
    for (i = 0; i < 2; i++)
        screen->drillSprites[i]->hidden = hidden;
    for (i = 0; i < screen->energyTanks; i++)
        screen->tankSprites[i]->hidden = hidden;
}

// 0x0805CE10
void Sub_0805CE10(struct GameState *gs, u8 mode)
{
    struct StatusScreen *screen = AllocZeroed(sizeof(struct StatusScreen));
    s32 i;

    screen->gs = gs;
    screen->mode = mode;
    screen->state = 0;
    screen->step = 0;
    Dma0_Disable();
    Sub_0802A180();
    if (screen->gs->unkEF != 0)
    {
        if (screen->gs->unkF0 != 0)
            screen->gearLevel = 2;
        else
            screen->gearLevel = 1;
    }
    else
    {
        if (screen->gs->unkF0 != 0)
            screen->gearLevel = 1;
        else
            screen->gearLevel = 0;
    }
    screen->spin.maxLevel = Sub_0800C1E0(screen->gs);
    if (screen->spin.maxLevel > 8)
        screen->spin.maxLevel = 0;
    screen->buttonIds[0] = 0xFF;
    screen->buttonIds[1] = 0xFF;
    if (screen->mode == 3)
    {
        screen->isGearUp = 1;
        screen->mode = 0;
    }
    screen->spin.spinDir = 1;
    screen->spin.curKey = R_BUTTON;
    screen->spin.lastKey = R_BUTTON;
    screen->rotation = 0;
    screen->energyTanks = screen->gs->energyTanks;
    for (i = 0; i < 10; i++)
        screen->windows[i] |= 0xFF;
    if (screen->gs->unk73 == 1)
        screen->unk0C = 1;
    else if (screen->gs->unk73 == 2)
        screen->unk0C = 2;
    else
        screen->unk0C = 0;
    screen->unk0B = GameState_GetUnk11(gs);
    if (screen->mode == 0)
        screen->unk0B = 0;
    Gfx_ClearDispRegBits(0x50, 0xC0);
    Task_Create((TaskFunc)Sub_0805BDF8, screen, 50);
}

// 0x0805CF00
void Sub_0805CF00(struct GameState *gs, u8 mode, u8 gearUpId)
{
    struct StatusScreen *screen = AllocZeroed(sizeof(struct StatusScreen));
    s32 i;

    screen->gs = gs;
    screen->mode = mode;
    screen->state = 0;
    screen->step = 0;
    Dma0_Disable();
    Sub_0802A180();
    screen->spin.maxLevel = Sub_0800C1E0(screen->gs);
    screen->buttonIds[0] = 0xFF;
    screen->buttonIds[1] = 0xFF;
    screen->gearUpId = gearUpId;
    if (screen->mode == 3)
    {
        screen->isGearUp = 1;
        screen->mode = 0;
    }
    screen->spin.spinDir = 1;
    screen->spin.curKey = R_BUTTON;
    screen->spin.lastKey = R_BUTTON;
    screen->rotation = 0;
    screen->energyTanks = screen->gs->energyTanks;
    for (i = 0; i < 10; i++)
        screen->windows[i] |= 0xFF;
    if (screen->gs->unk73 == 1)
        screen->unk0C = 1;
    else if (screen->gs->unk73 == 2)
        screen->unk0C = 2;
    else
        screen->unk0C = 0;
    screen->unk0B = GameState_GetUnk11(gs);
    if (screen->mode == 0)
        screen->unk0B = 0;
    Gfx_ClearDispRegBits(0x50, 0xC0);
    Task_Create((TaskFunc)Sub_0805BDF8, screen, 50);
}

// 0x0805CFCC
const u8 *Sub_0805CFCC(s32 map, u8 mode)
{
    const u8 *ret;

    if (map == 0xFF)
        ret = Sub_080D31DC();
    else if (mode != 0)
        ret = gUnk_0821F214[map];
    else
        ret = Sub_080D31DC();
    return ret;
}

// 0x0805CFF8
const u8 *Sub_0805CFF8(s32 map)
{
    return Sub_0805CFCC(map, 1);
}

// 0x0805D004
void Sub_0805D004(struct GameState *gs)
{
    Game_OpenMenu(gs, 2);
}

// 0x0805D010
void Sub_0805D010(struct DrillIcon *icon, u8 index, s16 x, s16 y, u8 palSlot)
{
    struct SpriteObj *sprite;

    icon->tileNum = Sub_080065D0(0, 0x3FF, 56);
    Sprite_QueueTileCopy(gUnk_08319764, OBJ_TILE_ADDR(icon->tileNum), 56 * 32);
    Sub_08018E94(gUnk_0831BB04, Sub_080C38EC(palSlot, 1), 0x20);
    sprite = (struct SpriteObj *)Sprite_Alloc(x, y, 0);
    icon->sprite = sprite;
    sprite->priority = 0;
    sprite->oam.bits.shape = 0;
    sprite->oam.bits.size = 1;
    sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
    sprite->oam.bits.priority = 0;
    SET_TILE(sprite, (u16)(icon->tileNum + index * 8));
    SpriteAnim_Start(sprite, 0, 0);
}

// 0x0805D10C
void Sub_0805D10C(struct DrillIcon *icon)
{
    if (icon->sprite != NULL)
    {
        Sub_080066B8(icon->tileNum, 56);
        if (icon->sprite != NULL)
            CLEAR_SPRITE(icon->sprite);
    }
}

// 0x0805D130
void Sub_0805D130(u8 bg)
{
    Bg_CopyToTilemapBuffer(bg, gUnk_083193D0, 0, 0);
    Bg_CopyTilemapBufferToVram(bg);
    Bg_ShowAndSync(bg);
}

// 0x0805D15C
void Sub_0805D15C(s32 bg)
{
    Sub_08018E94(gUnk_0831BBC4, 0x70, 0x20);
    Sub_08048714((u8)bg, gUnk_083195E8, 0, 0, 0);
}

// 0x0805D190
void Sub_0805D190(struct StatusScreen *screen, u8 palSlot)
{
    s32 i;
    s32 x, y;
    s32 secondX;
    struct SpriteObj *sprite;

    Sub_08018E94(gUnk_08362C90, Sub_080C38EC(palSlot, 1), 0x20);
    x = gUnk_0831FBA0[screen->gearUpId].x;
    y = gUnk_0831FBA0[screen->gearUpId].y;
    for (i = 0; i < 40; i++)
    {
        screen->sparkleDelay[i] = -i;
        screen->sparkleSprites[i].tileNum = Sub_08049680(gUnk_0831F8C8, 0x280, 0x280);
        sprite = screen->sparkleSprites[i].sprite = (struct SpriteObj *)Sprite_Alloc(x, y, i);
        sprite->oam.bits.shape = 0;
        sprite->oam.bits.size = 1;
        sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot, 0);
        SET_TILE(sprite, screen->sparkleSprites[i].tileNum);
        SpriteAnim_Start(sprite, 0, 0);
        SpriteAnim_ApplyFrame(sprite, gUnk_0831FB70);
        sprite->x += i * 8;
        sprite->y += (i % 2) * 12;
        sprite->hidden = TRUE;
    }

    Sub_08018E94(gUnk_0831AA64, Sub_080C38EC(palSlot + 1, 1), 0x20);
    x = gUnk_0831FBAC[screen->gearUpId].x;
    y = gUnk_0831FBAC[screen->gearUpId].y;
    if (screen->gearUpId == 0)
        secondX = x + 64;
    else
        secondX = x + 40;
    for (i = 0; i < 2; i++)
    {
        screen->gearTextSprites[i].tileNum = Sub_08049680(gUnk_08319E64, 0xC00, 0xC00);
        if (i == 1)
            x = secondX;
        sprite = screen->gearTextSprites[i].sprite = (struct SpriteObj *)Sprite_Alloc(x, y, i + 60);
        sprite->hidden = TRUE;
        sprite->oam.bits.shape = 1;
        sprite->oam.bits.size = 3;
        sprite->oam.bits.paletteNum = Sub_080C38EC(palSlot + 1, 0);
        SET_TILE(sprite, screen->gearTextSprites[i].tileNum);
        SpriteAnim_Start(sprite, 0, 0);
    }
    if (screen->gearUpId == 0)
        SpriteAnim_ApplyFrame(screen->gearTextSprites[0].sprite, gUnk_0831FB90);
    else
        SpriteAnim_ApplyFrame(screen->gearTextSprites[0].sprite, gUnk_0831FB88);
    SpriteAnim_ApplyFrame(screen->gearTextSprites[1].sprite, gUnk_0831FB98);
}

// 0x0805D3D4
void Sub_0805D3D4(struct StatusScreen *screen)
{
    s32 i;

    for (i = 0; i < 40; i++)
    {
        struct SpriteObj *sprite = screen->sparkleSprites[i].sprite;

        if (screen->sparkleDelay[i] < 0)
        {
            screen->sparkleDelay[i]++;
            sprite->hidden = TRUE;
        }
        else if (sprite->anim.event == ANIM_EVENT_END)
        {
            sprite->hidden = TRUE;
        }
        else
        {
            sprite->hidden = FALSE;
            SpriteAnim_Update(sprite, gUnk_0831FB70);
        }
    }
}

// 0x0805D424
void Sub_0805D424(struct StatusScreen *screen)
{
    s32 i;

    Sub_080496DC(gUnk_0831F8C8);
    Sub_080496DC(gUnk_08319E64);
    for (i = 0; i < 40; i++)
        CLEAR_SPRITE(screen->sparkleSprites[i].sprite);
    for (i = 0; i < 2; i++)
        CLEAR_SPRITE(screen->gearTextSprites[i].sprite);
}
