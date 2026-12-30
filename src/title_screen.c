#include "title_screen.h"
#include "input.h"
#include "game_state.h"
#include "game_init.h"
#include "window.h"
#include "rumble_mgr.h"

#define KEY_A      (1 << 0)
#define KEY_START  (1 << 3)

#define CREATE_SPRITE(tpl, x, y, priority) ((struct SpriteObj *)Sprite_CreateWithAnim(tpl, x, y, priority))
#define ALLOC_TILES(sprite, tiles, count) Sprite_AllocTiles((struct Sprite *)(sprite), tiles, count, 0, 0x400)
#define CLEAR_SPRITE(sprite) Sprite_Clear((struct Sprite *)(sprite))

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
void Sub_08018E94(const void *palette, u16 offset, u32 size);                       // Load palette
void Sub_08018EDC(s32 color, s32 offset, s32 size);                                 // Fill palette
void Sub_08019078(void);
void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);         // Start a palette fade
void Sub_08019658(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Sub_08019950(s32 mask, s32 level, s32 color);
void Sub_08019B44(void);
u8 Sub_08019B88(void);                                                              // Fade active?
void Sub_08029E54(s32 songId);                                                      // Play sound
void Sub_0802A090(void);
void Sub_0802A0B0(s32 songId);                                                      // Stop sound
void Sub_0802A15C(void);
u32 Sub_0802C624(void);
void Sub_080762F8(struct GameState *gs, u32 music);                                 // Play music
void Sub_080A512C(void);
void Sub_080F5C30(s32 arg);

void Sub_080324A4(void)
{
    gUnk_03005444 = 0;
    Sub_08032CD8();
    Irq_EnableFlags(0x2005);
    Sub_0802A15C();
    Sub_080324E0(Task_GetArg(Task_CreateWithData((TaskFunc)Sub_08032590, sizeof(struct TitleScreen), 0)));
}

void Sub_080324E0(struct TitleScreen *title)
{
    s32 i;

    title->state = 0;
    title->subState = 0;
    title->timer = 0;
    title->scroll = 0;
    title->demoTimer = 0;
    title->scrollTimer = 0;
    title->scrollStep = 0;
    title->rotation = 224;
    title->scale = 0x300;
    title->blink = 0;
    title->leaving = 0;
    title->lettersActive = FALSE;
    title->lettersCreated = FALSE;
    title->skippable = FALSE;
    title->smokeActive = FALSE;
    title->unk8E = 0;
    title->scrollPart1 = FALSE;
    title->scrollPart2 = FALSE;
    title->skipped = 0;
    title->unk104 = 16;
    title->unk105 = 0;
    for (i = 0; i < ARRAY_COUNT(title->letters); i++)
        title->letters[i] = NULL;
    for (i = 0; i < TITLE_SMOKE_COUNT; i++)
        title->smokeTimers[i] = 0;
    Sub_08033B2C(title);
}

void Sub_08032590(struct Task *task, struct TitleScreen *title)
{
    s32 i;
    u16 color = 0xFFFF;

    switch (title->state)
    {
    case TITLE_STATE_ALLOC:
        title->tilemap0 = AllocZeroed(0x1000);
        title->tilemap1 = AllocZeroed(0x800);
        title->tilemap2 = AllocZeroed(0x800);
        title->affineTilemap = AllocZeroed(0x200);
        Sub_08033870(title, 0);
        Sub_08018E94(&color, 0, 0x400);
        title->demoTimer = 0;
        title->state++;
        break;
    case TITLE_STATE_RESET:
        Bg_ChangeX(0, 0, 0);
        title->scroll = 0;
        title->demoTimer = 0;
        title->state++;
        break;
    case TITLE_STATE_LOGO:
        if (Sub_08032DA0(title))
        {
            title->timer = 90;
            title->state++;
        }
        break;
    case TITLE_STATE_LOGO_WAIT:
        if (--title->timer == 0)
        {
            Sub_080762F8(GameState_Get(), 0x158);
            title->state++;
        }
        else if (Sub_0803335C(title))
        {
            title->skipped = 1;
            Sub_080762F8(GameState_Get(), 0x177);
            title->timer = 5;
            title->scroll = 0x5F000;
            title->state++;
        }
        break;
    case TITLE_STATE_SCROLL:
        if (title->scrollStep < 22)
        {
            title->scrollTimer++;
            if (gTitleScrollSteps[title->scrollStep][1] <= title->scrollTimer)
            {
                title->scrollTimer = 0;
                title->scrollStep++;
            }
            title->scroll += gTitleScrollSteps[title->scrollStep][0] << 8;
        }
        Bg_ChangeX(0, (title->scroll >> 8) << 8, 0);
        if (!title->scrollPart1 && (title->scroll >> 8) >= 0x500)
        {
            Sub_08033A38(title);
            Sub_08033A7C(title);
            Bg_CopyTilemapBufferToVram(0);
            title->scrollPart1 = TRUE;
        }
        if (!title->scrollPart2 && (title->scroll >> 8) >= 0x100)
        {
            Sub_08033AB8(title);
            Bg_CopyTilemapBufferToVram(0);
            title->scrollPart2 = TRUE;
        }
        if ((title->scroll >> 8) >= 0x5F0)
        {
            Sub_08019078();
            Bg_ChangeX(0, 0x5F000, 0);
            title->skippable = TRUE;
            title->state++;
        }
        else if (Sub_0803335C(title))
        {
            title->skipped = 1;
            Sub_080762F8(GameState_Get(), 0x177);
            title->scroll = 0x5F000;
            title->timer = 5;
        }
        break;
    case TITLE_STATE_SCROLL_DONE:
        Bg_HideAndSync(2);
        Sub_08033804();
        title->state++;
        break;
    case TITLE_STATE_IMPACT:
        if (++title->timer > 4)
        {
            Bg_ChangeX(0, 0, 0);
            Sub_0803323C(title, 1);
            Bg_CopyTilemapBufferToVram(0);
            Sub_08029E54(209);
            title->timer = 0;
            title->state++;
        }
        break;
    case TITLE_STATE_SHAKE_1:
        if (!(title->timer & 1))
        {
            Sub_08029E54(141);
            Bg_ChangeX(0, 0x100, 1);
        }
        else
        {
            Bg_ChangeX(0, 0x100, 2);
        }
        if (++title->timer > 9 && !Bg_IsDmaBusy())
        {
            title->smokeActive = TRUE;
            Sub_080338C8(title);
            Sub_0803398C(title);
            Sub_0803323C(title, 2);
            title->timer = 0;
            title->state++;
        }
        break;
    case TITLE_STATE_SHAKE_2:
        if (!(title->timer & 1))
        {
            Sub_08029E54(141);
            Bg_ChangeX(0, 0x200, 1);
        }
        else
        {
            Bg_ChangeX(0, 0x200, 2);
        }
        if (title->smokeActive)
        {
            Sub_0803398C(title);
            Sub_08033A00(title, 0, -2);
        }
        if (++title->timer > 24)
        {
            title->timer = 0;
            title->state++;
        }
        break;
    case TITLE_STATE_SHAKE_3:
        if (title->timer % 2 == 1)
        {
            Sub_08029E54(141);
            Bg_ChangeX(0, 0x300, 1);
        }
        else
        {
            Bg_ChangeX(0, 0x300, 2);
        }
        if (title->smokeActive)
        {
            Sub_0803398C(title);
            Sub_080339B4(title);
            Sub_08033A00(title, 2, -2);
        }
        if (++title->timer > 29)
        {
            title->scroll = 0;
            Bg_ChangeX(0, 0x5F000, 0);
            Sub_0802A0B0(141);
            if (title->smokeActive)
            {
                title->smokeActive = FALSE;
                Sub_08033970(title);
            }
            Sub_08019950(-1, 16, 0);
            Sub_08033824(title);
            title->state++;
        }
        break;
    case TITLE_STATE_LETTERS_INIT:
        if (Sub_08032E94(title))
        {
            Sub_080332A0(title, 0);
            Sub_08029E54(0x123);
            title->lettersActive = TRUE;
            title->lettersCreated = TRUE;
            title->state++;
        }
        break;
    case TITLE_STATE_ZOOM_IN:
        if (Sub_080332A0(title, 0))
        {
            title->lettersActive = FALSE;
            Sub_08033674(title);
            Sub_08033728(title);
            title->skippable = FALSE;
            Sub_0802A0B0(209);
            title->scale = 0x198;
            Sub_08033854(title);
            if (!title->skipped)
                title->timer = 14;
            else
                title->timer = 10;
            title->state++;
        }
        break;
    case TITLE_STATE_FLASH:
        if (title->timer == 3)
            Sub_08019084(-1, -8, 0, 16, 0xFFFF);
        if (--title->timer == 0)
            title->state++;
        break;
    case TITLE_STATE_SCREEN_INIT:
        if (Sub_08033128(title))
        {
            title->fadeStarted = FALSE;
            for (i = 0; i < TITLE_NOTICE_COUNT; i++)
                title->notice[i]->hidden = FALSE;
            title->state++;
        }
        break;
    case TITLE_STATE_PRESS_START:
        Sub_08033D84(title);
        if (!title->fadeStarted)
        {
            Sub_08019950(-1, 0, 0);
            title->fadeStarted = TRUE;
        }
        Sub_08033E00(title);
        if (Sub_08032F7C(title))
        {
            Bg_ShowAndSync(2);
            Sub_08033E58(title);
            for (i = 0; i < 10; i++)
                title->letters[i]->hidden = FALSE;
            Sub_08033D68(title);
            title->leaving = TRUE;
            title->lettersActive = TRUE;
            for (i = 0; i < ARRAY_COUNT(title->letters); i++)
                SpriteAffine_Start(title->letters[i]->oam.bits.matrixNum, 0, 0);
            Bg_HideAndSync(0);
            Bg_HideAndSync(1);
            Sub_0802A090();
            Sub_08029E54(209);
            title->state++;
        }
        if (++title->demoTimer > 450)
        {
            Sub_08019084(-1, -4, 0, 16, 0xFFFF);
            Sub_0802A090();
            title->state = TITLE_STATE_TO_DEMO;
        }
        break;
    case TITLE_STATE_ZOOM_OUT:
        if (Sub_080332A0(title, 1))
        {
            title->lettersActive = FALSE;
            Sub_08019084(-1, -4, 0, 16, 0xFFFF);
            title->state++;
        }
        break;
    case TITLE_STATE_TO_MENU:
        if (!Sub_08019B88())
        {
            Sub_0802A0B0(209);
            for (i = 0; i < ARRAY_COUNT(title->letters); i++)
            {
                Sprite_ResetMatrix(title->letters[i]->oam.bits.matrixNum);
                Sub_08033650(&title->letters[i]);
            }
            Window_FreeAll();
            Sub_0803332C(title);
            Task_DestroyWithData(task);
            Sub_08033AF4();
            return;
        }
        break;
    case TITLE_STATE_TO_DEMO:
        if (!Sub_08019B88())
        {
            for (i = 0; i < ARRAY_COUNT(title->letters); i++)
            {
                Sprite_ResetMatrix(title->letters[i]->oam.bits.matrixNum);
                Sub_08033650(&title->letters[i]);
            }
            Sub_08033E58(title);
            Sub_08033D68(title);
            Window_FreeAll();
            Sub_0803332C(title);
            Task_DestroyWithData(task);
            Demo_Start();
            return;
        }
        break;
    case TITLE_STATE_SKIP:
        if (Sub_08033380(title))
        {
            for (i = 0; i < TITLE_NOTICE_COUNT; i++)
                title->notice[i]->hidden = FALSE;
            title->scale = 0x198;
            title->rotation = 0;
            Sub_080332A0(title, 0);
            Bg_ShowAndSync(0);
            RumbleMgr_StopAll();
            title->state = TITLE_STATE_PRESS_START;
        }
        break;
    }

    if (title->lettersActive)
    {
        Sub_08033674(title);
        Sub_08033728(title);
    }
    if (title->skippable && Sub_0803335C(title) == TRUE)
    {
        title->subState = 0;
        title->state = TITLE_STATE_SKIP;
    }
    Sprite_BuildOam();
    Sub_08019B44();
}

void Sub_08032CD8(void)
{
    Dma_RequestFill(0, (void *)VRAM, 0x8000, 1);
    Dma_RequestFill(0, (void *)(VRAM + 0x8000), 0x8000, 1);
    Dma_RequestFill(0, (void *)(VRAM + 0x10000), 0x8000, 1);
    Sub_08018EDC(0, 0, 0x400);
    Gfx_SetDispReg(0x00, 0);
    Sub_08019078();
    Gfx_InitBgSystem();
    Sprite_InitSystem(0);
    Bg_InitFromTemplates(0, gUnk_082AD0F8, 3);
    Bg_ChangeX(0, 0, 0);
    Bg_ChangeY(0, 0, 0);
    Bg_ChangeX(1, 0, 0);
    Bg_ChangeY(1, 0, 0);
    Bg_ChangeX(2, 0, 0);
    Bg_ChangeY(2, 0, 0);
    Gfx_SetDispReg(0x50, 0);
    Gfx_SetDispReg(0x52, 0);
    Gfx_SetDispReg(0x54, 0);
    Gfx_SetDispReg(0x00, 0x1040);
}

bool32 Sub_08032DA0(struct TitleScreen *title)
{
    switch (title->subState)
    {
    case 0:
        Sub_08032E24(title, 0);
        title->subState++;
        break;
    case 1:
        if (!Bg_IsDmaBusy())
        {
            Sub_08018E94(gUnk_082A2698, 0, 0x200);
            Gfx_SetDispReg(0x50, 0xBF);
            Gfx_SetDispReg(0x54, 16);
            Sub_08019658(191, 3, 16, 0, 0);
            Bg_ShowAndSync(0);
            title->subState++;
        }
        break;
    case 2:
        title->subState = 0;
        return TRUE;
    }
    return FALSE;
}

void Sub_08032E24(struct TitleScreen *title, u8 useAffine)
{
    Bg_LoadTiles(0, gUnk_0829B658, 0x2C00, 0);
    Sub_08032E54(title, useAffine);
    Bg_CopyTilemapBufferToVram(0);
}

void Sub_08032E54(struct TitleScreen *title, u8 useAffine)
{
    if (!useAffine)
        Bg_CopyToTilemapBuffer(0, gUnk_0827D1D8, 0x1000, 0);
    else
        Bg_CopyToTilemapRectWithPalette(0, gUnk_0827F1D8, 0, 0, 32, 32, 17);
}

bool32 Sub_08032E94(struct TitleScreen *title)
{
    u16 color = 0;

    switch (title->subState)
    {
    case 0:
        Sub_08032F08(title);
        title->subState++;
        break;
    case 1:
        if (!Bg_IsDmaBusy())
        {
            Sub_08033518(title);
            Sub_08018E94(gUnk_082A2458, 0, 0x200);
            Sub_08018E94(&color, 0xB0, 2);
            Sub_08018E94(&color, 0, 2);
            Bg_ShowAndSync(2);
            title->subState = 0;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

void Sub_08032F08(struct TitleScreen *title)
{
    Sub_08033870(title, 1);
    Dma_RequestFill(0, (void *)VRAM, 0x4000, 1);
    Bg_HideAndSync(0);
    Bg_SetAttribute(2, 4, 1);
    Bg_SetAttribute(2, 7, 2);
    Sub_08033044(title);
    Bg_SetAffineParams(2, 0x3E00, 0x3F00, 119, 80, title->scale, title->scale, title->rotation << 8);
}

bool32 Sub_08032F7C(struct TitleScreen *title)
{
    struct KeyState *keys = Input_GetKeyState();

    switch (title->subState)
    {
    case 0:
        Sub_08033014(title);
        title->timer = 0;
        title->subState++;
        break;
    case 1:
        if (!Bg_IsDmaBusy())
            title->subState++;
        break;
    case 2:
        title->timer++;
        if (!(title->timer & 15))
        {
            if (title->blink)
                Bg_ShowAndSync(1);
            else
                Bg_HideAndSync(1);
            title->blink ^= 1;
        }
        if ((keys->pressed & KEY_START) || (keys->pressed & KEY_A))
        {
            Sub_08029E54(0x134);
            title->subState = 0;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

void Sub_08033014(struct TitleScreen *title)
{
    Bg_LoadTiles(1, gUnk_0829AA58, 0xC00, 0);
    Bg_CopyToTilemapBuffer(1, gUnk_0827C9D8, 0x800, 0);
    Bg_CopyTilemapBufferToVram(1);
}

void Sub_08033044(struct TitleScreen *title)
{
    Bg_LoadTiles(2, gUnk_0829E258, 0x4000, 0);
    Sub_0803306C(title);
    Bg_CopyTilemapBufferToVram(2);
}

void Sub_0803306C(struct TitleScreen *title)
{
    s32 x, y;

    for (y = 0; y < 16; y++)
    {
        for (x = 0; x < 16; x++)
            title->affineTilemap[y * 16 + x] = y * 16 + x;
    }
}

void Sub_08033094(struct TitleScreen *title)
{
    Bg_LoadTiles(0, gUnk_08289458, 0x5400, 0);
    Sub_080330BC(title);
    Bg_CopyTilemapBufferToVram(0);
}

void Sub_080330BC(struct TitleScreen *title)
{
    s32 x, y;

    for (y = 0; y < 30; y++)
    {
        for (x = 0; x < 30; x++)
            title->tilemap0[y * 32 + x] = 0;
    }
    for (y = 4; y < 22; y++)
    {
        for (x = 1; x < 30 && y < 14; x++)
        {
            if (x > 32)
                title->tilemap0[y * 32 + x] = 0;
            else
                title->tilemap0[y * 32 + x] = (y - 4) * 32 + (x - 1);
        }
    }
}

bool32 Sub_08033128(struct TitleScreen *title)
{
    switch (title->subState)
    {
    case 0:
        Sub_0803317C(title);
        title->subState++;
        break;
    case 1:
        if (!Bg_IsDmaBusy() && !Sub_08019B88())
        {
            Bg_HideAndSync(2);
            Sub_08033DAC(title);
            Bg_ShowAndSync(0);
            title->subState = 0;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

void Sub_0803317C(struct TitleScreen *title)
{
    s32 i;
    u16 color = 0;

    Dma_RequestFill(0, (void *)VRAM, 0x4000, 1);
    Bg_HideAndSync(0);
    Sub_08018E94(gUnk_082A2698, 0, 0x200);
    Sub_08018E94(gUnk_082A2258, 0, 0x200);
    Sub_08018E94(gUnk_082AD700, 0, 0x80);
    Sub_08018E94(&gUnk_082AD700[0xD0], 0xD0, 0x60);
    Sub_08018E94(&gUnk_082AD700[0xD0], 0x1D0, 0x60);
    Sub_08018E94(&color, 0xB0, 2);
    Sub_08018E94(&color, 0, 2);
    Bg_ChangeX(0, 0, 0);
    Bg_ChangeY(0, 0, 0);
    Sub_08033094(title);
    Sub_08033C68(title);
    Sub_08033D84(title);
    for (i = 0; i < TITLE_NOTICE_COUNT; i++)
        title->notice[i]->hidden = TRUE;
}

void Sub_0803323C(struct TitleScreen *title, u8 step)
{
    if (step > 2)
        step = 2;
    if (step == 1)
        Bg_LoadTiles(0, gUnk_082A2898, 0x5000, 0);
    else if (step == 2)
        Bg_LoadTiles(0, gUnk_082A7898, 0x5000, 0);
    Bg_CopyToTilemapRectWithPalette(0, gUnk_082AC898, 0, 0, 32, 32, 17);
    Bg_CopyTilemapBufferToVram(0);
}

bool32 Sub_080332A0(struct TitleScreen *title, u8 mode)
{
    Bg_SetAffineParams(2, 0x3E00, 0x3F00, 119, 80, title->scale, title->scale, title->rotation << 8);
    title->rotation += 48;
    if (title->rotation > 255)
        title->rotation = 0;
    title->scale -= 45;
    if (mode > 1)
        mode = 0;
    switch (mode)
    {
    case 0:
        if (title->scale <= 0x198)
        {
            title->scale = 0x198;
            return TRUE;
        }
        break;
    case 1:
        if (title->scale <= 0x80)
        {
            title->scale = 0x80;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

void Sub_0803332C(struct TitleScreen *title)
{
    Free(title->tilemap0);
    Free(title->tilemap1);
    Free(title->tilemap2);
    Free(title->affineTilemap);
}

bool32 Sub_0803335C(struct TitleScreen *title)
{
    struct KeyState *keys = Input_GetKeyState();

    if ((keys->pressed & KEY_START) || (keys->pressed & KEY_A))
        return TRUE;
    return FALSE;
}

// Jumps straight to the finished title screen
bool32 Sub_08033380(struct TitleScreen *title)
{
    s32 i;
    u16 color = 0;

    switch (title->subState)
    {
    case 0:
        Gfx_SetDispReg(0x50, 0);
        Gfx_SetDispReg(0x52, 0);
        Gfx_SetDispReg(0x54, 0);
        Sub_08019078();
        if (!title->lettersCreated)
        {
            Sub_08033824(title);
            Sub_08019950(-1, 16, 0xFFFF);
        }
        if (title->smokeActive)
        {
            title->smokeActive = FALSE;
            Sub_08033970(title);
        }
        Sub_08033854(title);
        Sub_0802A0B0(141);
        Sub_0802A0B0(0x123);
        Sub_0802A0B0(209);
        title->scale = 0x198;
        title->lettersActive = FALSE;
        title->skippable = FALSE;
        title->subState++;
        break;
    case 1:
        if (!title->lettersCreated)
        {
            Sub_08032F08(title);
            Bg_HideAndSync(2);
            Sub_08033518(title);
        }
        Sub_0803317C(title);
        Bg_HideAndSync(0);
        Bg_HideAndSync(2);
        Sub_08033DAC(title);
        Sub_08018E94(&color, 0, 2);
        Sub_08018E94(&color, 0xB0, 2);
        Sub_08033674(title);
        for (i = 0; i < ARRAY_COUNT(title->letters); i++)
        {
            if (title->letters[i] != NULL)
            {
                title->letters[i]->x = gTitleLetterTargets[i].x;
                title->letters[i]->y = gTitleLetterTargets[i].y;
            }
            if (i > 9)
                title->letters[i]->hidden = TRUE;
            SpriteAffine_Start(title->letters[i]->oam.bits.matrixNum, 0, 0);
            SpriteAffine_Update(title->letters[i]->oam.bits.matrixNum, gUnk_082AD294[0]);
        }
        title->subState++;
        break;
    case 2:
        if (!Bg_IsDmaBusy())
        {
            Sub_08018E94(&color, 0xB0, 2);
            Sub_08018E94(&color, 0, 2);
            title->subState = 0;
            return TRUE;
        }
        break;
    }
    return FALSE;
}

// ---------------------------------------------------------------- Title letters

void Sub_08033518(struct TitleScreen *title)
{
    s32 i;

    for (i = 0; i < ARRAY_COUNT(title->letters); i++)
    {
        title->letters[i] = Sub_080335A0(i);
        title->letters[i]->priority = gTitleLetterPriorities[i];
        title->letters[i]->oam.bits.affineMode = 1;
        title->letters[i]->oam.bits.matrixNum = i;
        Sprite_UpdateCenter(title->letters[i]);
        SpriteAffine_Start(title->letters[i]->oam.bits.matrixNum, 0, 0);
    }
    Sub_08018E94(gUnk_082A2658, 0x100, 0x20);
}

struct SpriteObj *Sub_080335A0(u8 index)
{
    switch (gTitleLetterKinds[index])
    {
    case 0:
    case 1:
    case 2:
        return Sub_08033608(&gUnk_082AD1A0, 0, &gTitleLetterStarts[index], gUnk_082AD1A4, 16);
    case 3:
    case 4:
    case 5:
    case 6:
        return Sub_08033608(&gUnk_082AD1BC, 0, &gTitleLetterStarts[index], gUnk_082AD1C0, 64);
    }
    return NULL;
}

struct SpriteObj *Sub_08033608(const struct SpriteTemplate *tpl, u8 priority, const struct MapOffset *pos, const struct SpriteFrameTiles *tiles, u8 tileCount)
{
    struct SpriteObj *sprite = CREATE_SPRITE(tpl, pos->x, pos->y, priority);

    ALLOC_TILES(sprite, tiles, tileCount);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

void Sub_08033650(struct SpriteObj **sprite)
{
    if (*sprite != NULL)
    {
        Sub_080066B8((*sprite)->tileNum, (*sprite)->tileCount);
        CLEAR_SPRITE(*sprite);
        *sprite = NULL;
    }
}

void Sub_08033674(struct TitleScreen *title)
{
    s32 i;
    const struct AnimCmd *anim;

    for (i = 0; i < ARRAY_COUNT(title->letters); i++)
    {
        if (title->letters[i] != NULL)
        {
            switch (gTitleLetterKinds[i])
            {
            case 0:
                anim = gUnk_082AD1E0;
                break;
            case 1:
                anim = gUnk_082AD1E8;
                break;
            case 2:
                anim = gUnk_082AD1F0;
                break;
            case 3:
                anim = gUnk_082AD204;
                break;
            case 4:
                anim = gUnk_082AD20C;
                break;
            case 5:
                anim = gUnk_082AD214;
                break;
            case 6:
                anim = gUnk_082AD21C;
                break;
            default:
                return;
            }
            SpriteAffine_Update(title->letters[i]->oam.bits.matrixNum, gUnk_082AD24C[i]);
            SpriteAnim_Update(title->letters[i], anim);
        }
    }
}

void Sub_08033728(struct TitleScreen *title)
{
    s32 i;

    for (i = 0; i < ARRAY_COUNT(title->letters); i++)
    {
        if (title->letters[i] != NULL && !title->letters[i]->hidden)
        {
            struct MapOffset extra;
            s32 extraX;

            extra.x = 0;
            extra.y = 0;
            if (title->letterRests[i].x > 0)
                extra.x = 1;
            else if (title->letterRests[i].x < 0)
                extra.x = -1;
            extraX = extra.x;
            title->letterRests[i].x -= extraX;
            if (title->letterRests[i].y > 0)
                extra.y = 1;
            else if (title->letterRests[i].y < 0)
                extra.y = -1;
            title->letterRests[i].y -= extra.y;
            if (!title->leaving)
            {
                title->letters[i]->x += title->letterSteps[i].x + extra.x;
                title->letters[i]->y += title->letterSteps[i].y + extra.y;
            }
            else
            {
                title->letters[i]->x += title->letterSteps[i].x * 4;
                title->letters[i]->y += title->letterSteps[i].y * 4;
            }
            if (!Sub_08033BC4(title, i))
                title->letters[i]->hidden = TRUE;
        }
    }
}

// ---------------------------------------------------------------- Backgrounds

void Sub_08033804(void)
{
    Gfx_SetDispReg(0x50, 0);
    Gfx_SetDispReg(0x52, 0);
    Gfx_SetDispReg(0x54, 0);
}

void Sub_08033824(struct TitleScreen *title)
{
    Sub_08033804();
    Bg_HideAndSync(2);
    Bg_UnsetTilemapBuffer(2);
    Gfx_InitBgSystem();
    Sprite_InitSystem(1);
    Bg_InitFromTemplates(1, gUnk_082AD0F8, 3);
}

void Sub_08033854(struct TitleScreen *title)
{
    Bg_SetAttribute(0, 4, 1);
    Bg_SetAttribute(0, 3, 0);
}

void Sub_08033870(struct TitleScreen *title, u8 useAffine)
{
    if (!useAffine)
    {
        Bg_SetTilemapBuffer(0, title->tilemap0);
        Bg_SetTilemapBuffer(1, title->tilemap1);
        Bg_SetTilemapBuffer(2, title->tilemap2);
    }
    else
    {
        Bg_SetTilemapBuffer(0, title->tilemap0);
        Bg_SetTilemapBuffer(1, title->tilemap1);
        Bg_SetTilemapBuffer(2, title->affineTilemap);
    }
}

// ---------------------------------------------------------------- Smoke

void Sub_080338C8(struct TitleScreen *title)
{
    s32 i;
    struct MapOffset pos = {122, 80};

    title->smoke[0] = Sub_08033608(&gUnk_082AD298, 0, &pos, gUnk_082AD29C, 1);
    pos.x = 132;
    pos.y = 78;
    title->smoke[1] = Sub_08033608(&gUnk_082AD298, 0, &pos, gUnk_082AD2A4, 1);
    pos.x = 126;
    pos.y = 87;
    title->smoke[2] = Sub_08033608(&gUnk_082AD298, 0, &pos, gUnk_082AD2AC, 1);
    for (i = 0; i < TITLE_SMOKE_COUNT; i++)
        Sprite_UpdateCenter(title->smoke[i]);
    Sub_08018E94(gUnk_082A2698, 0x100, 0x20);
}

void Sub_08033970(struct TitleScreen *title)
{
    s32 i;

    for (i = 0; i < TITLE_SMOKE_COUNT; i++)
        Sub_08033650(&title->smoke[i]);
}

void Sub_0803398C(struct TitleScreen *title)
{
    s32 i;

    for (i = 0; i < TITLE_SMOKE_COUNT; i++)
    {
        if (title->smoke[i] != NULL)
            SpriteAnim_Update(title->smoke[i], gUnk_082AD2B4);
    }
}

void Sub_080339B4(struct TitleScreen *title)
{
    s32 i;
    struct SpriteObj *sprite;

    for (i = 0; i < TITLE_SMOKE_COUNT; i++)
    {
        sprite = title->smoke[i];
        if (sprite != NULL)
        {
            if (title->smokeTimers[i] < i * 4)
            {
                title->smokeTimers[i]++;
            }
            else
            {
                asm("" :: "r"(sprite) : "memory"); // FAKEMATCH: the original reloads the sprite here
                sprite = title->smoke[i];
                sprite->y += i + 6;
                sprite = title->smoke[i];
                if (sprite->y > 170)
                    sprite->y = 170;
            }
        }
    }
}

void Sub_08033A00(struct TitleScreen *title, s16 offsetA, s16 offsetB)
{
    s32 i;

    for (i = 0; i < TITLE_SMOKE_COUNT; i++)
    {
        if (title->smoke[i] != NULL)
        {
            if (title->smoke[i]->offsetX == 0 || title->smoke[i]->offsetX == offsetA)
                title->smoke[i]->offsetX = offsetB;
            else
                title->smoke[i]->offsetX = offsetA;
        }
    }
}

// ---------------------------------------------------------------- Scrolling tilemap

void Sub_08033A38(struct TitleScreen *title)
{
    s32 x, y;

    for (y = 32; y < 64; y++)
    {
        for (x = 30; x < 32; x++)
            title->tilemap0[y * 32 + x] = gUnk_0827F1D8[(y - 32) * 32 + (x - 30)];
    }
}

void Sub_08033A7C(struct TitleScreen *title)
{
    s32 x, y;

    for (y = 0; y < 32; y++)
    {
        for (x = 0; x < 30; x++)
            title->tilemap0[y * 32 + x] = gUnk_0827F1D8[y * 32 + (x + 2)];
    }
}

void Sub_08033AB8(struct TitleScreen *title)
{
    s32 x, y;

    for (y = 0; y < 32; y++)
    {
        for (x = 0; x < 32; x++)
            title->tilemap0[y * 32 + x] = gUnk_0827D1D8[(y + 32) * 32 + x];
    }
}

void Sub_08033AF4(void)
{
    switch (Sub_0802C624())
    {
    case 0:
    case 3:
        Sub_080A512C();
        break;
    case 1:
        Sub_080F5C30(0);
        RumbleMgr_StopAll();
        break;
    case 2:
        Sub_080F5C30(1);
        RumbleMgr_StopAll();
        break;
    }
}

// Splits the way of every letter into 8 steps
void Sub_08033B2C(struct TitleScreen *title)
{
    s32 i;
    struct MapOffset delta;

    for (i = 0; i < ARRAY_COUNT(title->letters); i++)
    {
        delta.x = gTitleLetterTargets[i].x - gTitleLetterStarts[i].x;
        delta.y = gTitleLetterTargets[i].y - gTitleLetterStarts[i].y;
        title->letterSteps[i].x = delta.x / 8;
        title->letterRests[i].x = delta.x % 8;
        title->letterSteps[i].y = delta.y / 8;
        title->letterRests[i].y = delta.y % 8;
        if (i > 9)
        {
            title->letterSteps[i].x = gUnk_082AD190[i - 10].x;
            title->letterSteps[i].y = gUnk_082AD190[i - 10].y;
            title->letterRests[i].x = 0;
            title->letterRests[i].y = 0;
        }
    }
}

// Whether a letter is on the screen
bool32 Sub_08033BC4(struct TitleScreen *title, u8 index)
{
    struct MapRect rect;
    s32 size;

    switch (gTitleLetterKinds[index])
    {
    case 0:
    case 1:
    case 2:
        size = 16;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        size = 32;
        break;
    default:
        return TRUE;
    }
    rect.top = title->letters[index]->y - size;
    rect.bottom = title->letters[index]->y + size;
    rect.left = title->letters[index]->x - size;
    rect.right = title->letters[index]->x + size;
    if (rect.top > 160 || rect.bottom < 0 || rect.right < 0 || rect.left > 240)
        return FALSE;
    return TRUE;
}

// ---------------------------------------------------------------- Copyright notice and the spinning drill

void Sub_08033C68(struct TitleScreen *title)
{
    s32 i;
    struct MapOffset pos = {48, 152};

    title->notice[0] = Sub_08033608(&gUnk_082AD2C0, 0, &pos, gUnk_082AD2C4, 8);
    pos.x += 32;
    title->notice[1] = Sub_08033608(&gUnk_082AD2C0, 0, &pos, gUnk_082AD2CC, 8);
    pos.x += 32;
    title->notice[2] = Sub_08033608(&gUnk_082AD2C0, 0, &pos, gUnk_082AD2D4, 8);
    pos.x += 32;
    title->notice[3] = Sub_08033608(&gUnk_082AD2C0, 0, &pos, gUnk_082AD2DC, 8);
    pos.x += 32;
    title->notice[4] = Sub_08033608(&gUnk_082AD2C0, 0, &pos, gUnk_082AD2E4, 8);
    pos.x += 32;
    title->notice[5] = Sub_08033608(&gUnk_082AD2C0, 0, &pos, gUnk_082AD2EC, 8);
    for (i = 0; i < TITLE_NOTICE_COUNT; i++)
        Sprite_UpdateCenter(title->notice[i]);
    Sub_08018E94(gUnk_082A2598, 0x110, 0x20);
}

void Sub_08033D68(struct TitleScreen *title)
{
    s32 i;

    for (i = 0; i < TITLE_NOTICE_COUNT; i++)
        Sub_08033650(&title->notice[i]);
}

void Sub_08033D84(struct TitleScreen *title)
{
    s32 i;

    for (i = 0; i < TITLE_NOTICE_COUNT; i++)
    {
        if (title->notice[i] != NULL)
            SpriteAnim_Update(title->notice[i], gUnk_082AD2F4);
    }
}

void Sub_08033DAC(struct TitleScreen *title)
{
    title->drill = Sub_08033E30(title);
    title->drill->oam.bits.bpp = 1;
    title->drill->oam.bits.affineMode = 1;
    title->drill->oam.bits.matrixNum = 30;
    SpriteAffine_Start(title->drill->oam.bits.matrixNum, 0, 0);
}

void Sub_08033E00(struct TitleScreen *title)
{
    SpriteAnim_Update(title->drill, gUnk_082AD90C);
    SpriteAffine_Update(title->drill->oam.bits.matrixNum, gUnk_082ADAA4[0]);
}

struct SpriteObj *Sub_08033E30(struct TitleScreen *title)
{
    return Sub_08033608(&gUnk_082AD900, 0, &gUnk_082AD918, gUnk_082AD904, 16);
}

void Sub_08033E58(struct TitleScreen *title)
{
    Sprite_ResetMatrix(title->drill->oam.bits.matrixNum);
    Sub_08033650(&title->drill);
}
