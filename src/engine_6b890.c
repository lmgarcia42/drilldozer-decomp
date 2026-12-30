#include "engine_6b890.h"

// External subroutines (mapped via build/w29/ext_funcs.s or linked modules)
extern u32 Sub_0800C1E8(struct GameState *gs);
extern void Sub_0800DDB4(struct GameState *gs, s16 x, s16 y, s16 *outX, s16 *outY);
extern void Sub_0800E278(struct GameState *gs, struct MapOffset *out);
extern s32 Sub_0800E4B4(struct GameState *gs, u32 type, const struct MapRect *area);
extern void Sub_0800E9AC(struct GameState *gs, struct MapRect *out);
extern s32 Sub_0800F870(struct GameState *gs, s16 x, s16 y);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern bool32 Sub_08010BE0(void);
extern void Sub_08010E10(struct GameState *gs);
extern void Sub_08010E20(struct GameState *gs);
extern void Sub_0801174C(struct GameState *gs, s16 *outX, s16 *outY);
extern s32 Sub_080175A8(struct GameState *gs);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08017E00(struct GameState *gs, s32 side);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern u8 Sub_08019B88(void);
extern void Sub_08029E54(u16 song);
extern void Sub_0802A0B0(u16 song);
extern void Sub_0802A900(struct GameState *gs, const struct MapOffset *pos, u8 gear);
extern void Sub_0802E7C4(struct GameState *gs, struct MapOffset *out);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_0806C454(struct Enemy *enemy);
extern bool32 Sub_0806C470(struct GameState *gs, struct SpriteObj *sprite, u8 direction);
extern bool32 Sub_0806C4D4(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern bool32 Sub_0806C550(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern bool32 Sub_0806C5CC(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern bool32 Sub_0806C61C(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern bool32 Sub_0806C66C(struct SpriteObj *sprite, u8 direction);
extern s32 Sub_08073F30(struct GameState *gs, s32 arg1, s32 arg2, void (*callback)(struct Enemy *enemy), struct Enemy *enemy);

#define ENEMY_WORK(enemy, name) ((struct name *)((enemy)->unk72 + 10))
#define ENEMY_PHASE(enemy)      ((enemy)->unk72[4])

// 0x0806B890
s32 Sub_0806B890(struct Enemy *enemy, struct Winch *winch)
{
    Sub_08017780(enemy->gs);
    Sub_08017C24(enemy->gs, 3);
    Sub_08017C24(enemy->gs, 0);
    Sub_08010E20(enemy->gs);
    SpriteAnim_Start(winch->drill, 0, 0);
    winch->state = 1;
    return 1;
}

// 0x0806B8C8
s32 Sub_0806B8C8(struct Enemy *enemy, struct Winch *winch)
{
    if (Sub_0806C4D4(winch->drill, winch->direction, FALSE) == TRUE
     && Sub_0806C470(enemy->gs, winch->drill, winch->direction) == TRUE)
    {
        Sub_08010E10(enemy->gs);
        winch->buttonL->hidden = 0;
        winch->buttonR->hidden = 0;
        winch->state = 2;
        SpriteAnim_Start(winch->drill, 0, 0);
    }
    return 1;
}

// 0x0806B910
s32 Sub_0806B910(struct Enemy *enemy, struct Winch *winch)
{
    struct MapOffset pos;
    struct KeyState *keys = Input_GetKeyState();

    winch->buttonL->hidden = 0;
    winch->buttonR->hidden = 0;
    Bg_ChangeY(3, ((winch->position + 250) << 4) - (winch->screenY << 8), 0);
    if (winch->turnTimer == 4 && winch->limit == WINCH_LIMIT_NONE && winch->shaking && !Sub_08010BE0())
    {
        Sub_08010A64(1, 0, 1, 2);
        winch->shaking = 0;
    }
    if (((keys->pressed & 0x200) && winch->limit == 2) || ((keys->pressed & 0x100) && winch->limit == 3))
    {
        Sub_08029E54(18);
        winch->locked = 1;
        Sub_0802E7C4(enemy->gs, &pos);
        Sub_0802A900(enemy->gs, &pos, 2);
    }
    else if (keys->pressed & 2)
    {
        winch->state = 3;
        SpriteAnim_Start(winch->drill, 0, 0);
        Sub_0806C5CC(winch->drill, winch->direction, TRUE);
        Sub_0802A0B0(0x13E);
        Sub_08010A64(0, 0, 0, 0);
        winch->shaking = 0;
        winch->locked = 0;
        winch->turnTimer = 0;
        Sub_08017780(enemy->gs);
        Sub_08017C24(enemy->gs, 3);
        Sub_08017C24(enemy->gs, 0);
    }
    else if (!winch->locked)
    {
        if (winch->position >= WINCH_POS_MAX)
        {
            if (winch->limit == WINCH_LIMIT_NONE)
            {
                Sub_08017780(enemy->gs);
                if (Sub_0806C66C(winch->drill, winch->direction) == TRUE)
                {
                    winch->limit = 3;
                    winch->locked = 1;
                    SpriteAnim_Start(winch->drill, 0, 0);
                    Sub_0806C5CC(winch->drill, winch->direction, FALSE);
                }
            }
            Sub_08017E00(enemy->gs, 1);
            Sub_0802A0B0(0x13E);
        }
        else if (winch->position <= 0)
        {
            if (winch->limit == WINCH_LIMIT_NONE)
            {
                Sub_08017780(enemy->gs);
                if (Sub_0806C66C(winch->drill, winch->direction) == TRUE)
                {
                    winch->limit = 2;
                    winch->locked = 1;
                    SpriteAnim_Start(winch->drill, 0, 0);
                    Sub_0806C5CC(winch->drill, winch->direction, FALSE);
                }
            }
            Sub_08017E00(enemy->gs, 0);
            Sub_0802A0B0(0x13E);
        }
        else
        {
            if (winch->turnTimer != 0)
            {
                winch->turnTimer--;
                Sub_0806C61C(winch->drill, winch->direction, FALSE);
                Sub_08029E54(0x13E);
            }
            else
            {
                SpriteAnim_Start(winch->drill, 0, 0);
                Sub_0806C5CC(winch->drill, winch->direction, FALSE);
                Sub_0802A0B0(0x13E);
            }
            winch->limit = WINCH_LIMIT_NONE;
            Sub_08017E00(enemy->gs, 2);
        }
    }
    if (winch->locked && !Sub_08010BE0() && Sub_0806C66C(winch->drill, winch->direction) == TRUE)
        winch->locked = 0;
    if (winch->position > WINCH_POS_DARK)
    {
        if (winch->dark == 0)
        {
            winch->dark = 1;
            winch->fadeOut = 1;
            winch->fadeTimer = 0;
            winch->darkChanged = 1;
        }
    }
    else
    {
        if (winch->dark == 1)
        {
            winch->dark = 0;
            winch->fadeOut = 0;
            winch->fadeTimer = 0;
            winch->darkChanged = 0;
        }
    }
    if (winch->fadeOut)
    {
        if (winch->fadeLevel > -8 && ++winch->fadeTimer == 3)
        {
            Sub_0806BCA0(winch);
            winch->fadeLevel--;
            winch->fadeTimer = 0;
        }
    }
    else
    {
        if (winch->fadeLevel < 0 && ++winch->fadeTimer == 3)
        {
            Sub_0806BCA0(winch);
            winch->fadeLevel++;
            winch->fadeTimer = 0;
        }
    }
    if (winch->position >= WINCH_POS_DARK && winch->position < WINCH_POS_DARK + 4 && winch->darkChanged)
        winch->darkChanged = 0;
    return 1;
}

// 0x0806BC08
s32 Sub_0806BC08(struct Enemy *enemy, struct Winch *winch)
{
    if (Sub_0806C550(winch->drill, winch->direction, FALSE) == TRUE)
    {
        SpriteAnim_Start(winch->drill, 0, 0);
        winch->state = 4;
    }
    return 1;
}

// 0x0806BC30
s32 Sub_0806BC30(struct Enemy *enemy, struct Winch *winch)
{
    GameState_ClearLockFlags(enemy->gs, 1);
    Sub_0802FF64(enemy->gs, 0);
    winch->state = 0;
    ENEMY_PHASE(enemy) = 0;
    Sub_08017E00(enemy->gs, 2);
    winch->buttonL->hidden = 1;
    winch->buttonR->hidden = 1;
    return 1;
}

// 0x0806BC6C
void Sub_0806BC6C(struct Enemy *enemy, const struct MapOffset *pos)
{
    struct MapOffset scroll;

    Sub_0800E278(enemy->gs, &scroll);
    Bg_ChangeX(3, scroll.x << 8, 1);
    Bg_ChangeY(3, scroll.y << 8, 1);
}

// 0x0806BCA0
void Sub_0806BCA0(struct Winch *winch)
{
    u16 color = winch->fadeOut ? 0x4210 : 0x1CE7;
    s32 r = color & 31;
    s32 g = (color >> 5) & 31;
    s32 b = (color >> 10) & 31;
    u16 backdrop;

    r -= winch->fadeLevel;
    g -= winch->fadeLevel;
    b -= winch->fadeLevel;
    backdrop = (b << 10) | (g << 5) | r;
    Sub_08018E94(&backdrop, 0, 2);
}

// 0x0806BCF0
struct SpriteObj *Sub_0806BCF0(struct MapOffset pos)
{
    struct SpriteTemplate tpl = {2, 1, 5};
    struct SpriteObj *sprite;

    tpl.paletteNum = Sub_08012810(149);
    sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&tpl, pos.x, pos.y - 1, 0);
    sprite->oam.bits.priority = 1;
    sprite->priority = 0;
    sprite->useCamera = 1;
    Sprite_AllocTiles((struct Sprite *)sprite, gUnk_082F40C0, 16, 0x19C, 0x264);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

// 0x0806BD74
struct SpriteObj *Sub_0806BD74(struct MapOffset pos)
{
    struct SpriteTemplate tpl = {1, 1, 3};
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_Create(&tpl, pos.x, pos.y, 0);

    Sprite_AllocTiles((struct Sprite *)sprite, gUnk_082C3CA4, 8, 0x19C, 0x264);
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnim_Update(sprite, gUnk_082C3CC4);
    return sprite;
}

// 0x0806BDCC
struct SpriteObj *Sub_0806BDCC(struct MapOffset pos)
{
    struct SpriteTemplate tpl = {6, 1, 3};
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_Create(&tpl, pos.x, pos.y, 0);

    Sprite_AllocTiles((struct Sprite *)sprite, gUnk_082F4138, 8, 0x19C, 0x264);
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnim_Update(sprite, gUnk_0833B044);
    return sprite;
}

// 0x0806BE24
void Sub_0806BE24(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct EnemySpawn platform;
    s32 pos = 0;
    struct Winch *winch = ENEMY_WORK(enemy, Winch);
    u32 index;
    s16 x;
    s16 y;

    if (spawn->param == 0)
        winch->direction = 3;
    else
        winch->direction = 2;
    Sub_08012C08(&enemy->body, &enemy->pos, 15, 8);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 8, 1);
    enemy->drillRect = enemy->hitRect;
    Bg_LoadTiles(3, gUnk_0833A77C, 0x800, 0);
    Bg_LoadTilemap(3, gUnk_08339F7C, 0x800, 0);
    Sub_08018E94(gUnk_082348AC, 0x90, 32);
    winch->drill = Sub_0806BCF0(enemy->pos);
    winch->drill->hidden = 1;
    Sub_0806C4D4(winch->drill, winch->direction, FALSE);
    winch->buttonL = Sub_0806BD74(gUnk_0833AF7C[0]);
    winch->buttonR = Sub_0806BDCC(gUnk_0833AF7C[1]);
    winch->buttonL->hidden = 1;
    winch->buttonR->hidden = 1;
    Bg_ShowAndSync(3);
    winch->position = GameVar_Get(enemy->gs, 0);
    if (winch->position == WINCH_POS_MAX)
        winch->limit = 3;
    else if (winch->position == 0)
        winch->limit = 2;
    else
        winch->limit = WINCH_LIMIT_NONE;
    if (winch->position > WINCH_POS_DARK)
        winch->dark = 1;
    else
        winch->dark = 0;
    if (winch->dark)
    {
        winch->fadeOut = 1;
        winch->fadeLevel = -8;
    }
    Sub_0806BCA0(winch);
    index = Sub_0801243C(Sub_0800C1E8(enemy->gs), 147, &pos, 1);
    if (index != ENEMY_INDEX_NONE)
        ENEMY_WORK(Sub_0801BDC8(enemy->gs, index), WinchLinked)->winch = enemy;
    pos = 0;
    index = Sub_0801243C(Sub_0800C1E8(enemy->gs), 148, &pos, 1);
    Sub_08012710(enemy->gs, index, &platform);
    Sub_08012BAC(&winch->platformPos, platform.x, platform.y);
    x = platform.x - 72;
    y = platform.y - 44;
    Sub_0800DDB4(enemy->gs, x, y, &winch->screenX, &winch->screenY);
    Bg_ChangeX(3, -(winch->screenX << 8), 0);
    Bg_ChangeY(3, ((winch->position + 250) << 4) - (winch->screenY << 8), 0);
    Sub_0806BC6C(enemy, &winch->platformPos);
    if (winch->dark == 1)
    {
        Sub_08010E20(enemy->gs);
        winch->scrollTimer = 2;
    }
}

// 0x0806BFEC
void Sub_0806BFEC(struct Enemy *enemy)
{
    struct Winch *winch = ENEMY_WORK(enemy, Winch);
    s16 x;
    s16 y;
    struct MapRect area;
    s32 door;

    if (winch->scrollTimer != 0 && GameState_IsPlaying(enemy->gs) == TRUE && --winch->scrollTimer == 0)
        Sub_08010E10(enemy->gs);
    if (winch->drillFreed)
        winch->drill->hidden = 0;
    Sub_0806BC6C(enemy, &winch->platformPos);
    if (ENEMY_PHASE(enemy) != 0)
    {
        gUnk_0833B058[winch->state](enemy, winch);
    }
    else
    {
        if (!winch->drillFreed)
        {
            if (Sub_0800F870(enemy->gs, enemy->pos.x, enemy->pos.y) == 0)
            {
                winch->drillFreed = 1;
                winch->drillLoose = 1;
            }
        }
        else if (winch->drillLoose)
        {
            if (Sub_080175A8(enemy->gs) == 2)
                winch->drillLoose = 0;
            winch->drillLoose = 0;
        }
        if (winch->dark == 1)
        {
            Sub_0800E9AC(enemy->gs, &area);
            Sub_0801174C(enemy->gs, &x, &y);
            area.left = x - 48;
            area.right = x + 48;
            door = Sub_0800E4B4(enemy->gs, 74, &area);
            if (door != -1 && Sub_08019B88() == 0 && Sub_0800B234(enemy->gs, 0xFFFF) == 0)
            {
                winch->door = door;
                Sub_08073F30(enemy->gs, 2, 1, Sub_0806C454, enemy);
            }
        }
    }
    if (winch->buttonL != NULL)
        SpriteAnim_Update(winch->buttonL, gUnk_082C3CC4);
    Sub_0801C010(enemy, (u32)winch->unk18);
}
