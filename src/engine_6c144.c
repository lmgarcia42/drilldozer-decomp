#include "engine_6c144.h"

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void Sub_0800DDB4(struct GameState *gs, s16 x, s16 y, s16 *outX, s16 *outY);
extern void Sub_0800E278(struct GameState *gs, struct MapOffset *out);
extern s32 Sub_0800E4B4(struct GameState *gs, u32 type, const struct MapRect *area);
extern void Sub_0800E9AC(struct GameState *gs, struct MapRect *out);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern bool32 Sub_08010B00(struct MapOffset *out);
extern bool32 Sub_08010BE0(void);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern u32 Sub_08011968(struct GameState *gs);
extern void Sub_0801199C(struct GameState *gs, u32 direction);
extern s32 Sub_080175A8(struct GameState *gs);
extern s32 Sub_08017604(struct GameState *gs, struct MapRect *out);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08017E00(struct GameState *gs, s32 side);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern u8 Sub_08019B88(void);
extern void Sub_0802A900(struct GameState *gs, const struct MapOffset *pos, u8 gear);
extern void Sub_0802AF60(struct GameState *gs);
extern void Sub_0802E7C4(struct GameState *gs, struct MapOffset *out);
extern bool32 Sub_0802F478(struct GameState *gs);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_08030190(struct GameState *gs, s16 x, s16 y);
extern s32 Sub_08073F30(struct GameState *gs, s32 arg1, s32 arg2, void (*callback)(struct Enemy *enemy), struct Enemy *enemy);
extern struct SpriteObj *Sub_080B2BF8(struct Enemy *enemy, const struct SpriteFrameTiles *tiles, u32 shapeSize);

// 0x0806C144
void Sub_0806C144(struct Enemy *enemy)
{
    struct Winch *winch = ENEMY_WORK(enemy, Winch);

    Sub_0801B064(winch->drill);
    Sub_0801B064(winch->buttonL);
    Sub_0801B064(winch->buttonR);
    GameVar_Set(enemy->gs, 0, winch->position);
}

// 0x0806C170
void Sub_0806C170(struct Enemy *enemy)
{
    struct Winch *winch = ENEMY_WORK(enemy, Winch);

    Sub_0802A0B0(0x13E);
    Sub_0801BF48(&WINCH_SAVED_ANIMS(winch)[0], winch->drill);
    Sub_0801B064(winch->drill);
    Sub_0801BF48(&WINCH_SAVED_ANIMS(winch)[1], winch->buttonL);
    Sub_0801B064(winch->buttonL);
    Sub_0801BF48(&WINCH_SAVED_ANIMS(winch)[2], winch->buttonR);
    Sub_0801B064(winch->buttonR);
    WINCH_BG_X(winch) = Bg_GetX(3);
}

// 0x0806C1C0
void Sub_0806C1C0(struct Enemy *enemy)
{
    struct EnemySpawn platform;
    s32 pos = 0;
    struct Winch *winch = ENEMY_WORK(enemy, Winch);
    u32 index;

    Bg_LoadTiles(3, gUnk_0833A77C, 0x800, 0);
    Bg_FillTilemapRectRaw(3, 0, 0, 0, 32, 20);
    Bg_LoadTilemap(3, gUnk_08339F7C, 0x800, 0);
    Sub_08018E94(gUnk_082348AC, 0x90, 32);
    Bg_ShowAndSync(3);
    winch->drill = Sub_0806BCF0(enemy->pos);
    Sub_0801BF58(&WINCH_SAVED_ANIMS(winch)[0], winch->drill);
    if (winch->state < 2)
        Sub_0806C4D4(winch->drill, winch->direction, TRUE);
    else if (winch->state == 2)
        Sub_0806C5CC(winch->drill, winch->direction, TRUE);
    else
        Sub_0806C550(winch->drill, winch->direction, TRUE);
    winch->buttonL = Sub_0806BD74(gUnk_0833AF7C[0]);
    Sub_0801BF58(&WINCH_SAVED_ANIMS(winch)[1], winch->buttonL);
    SpriteAnim_ApplyFrame(winch->buttonL, gUnk_082C3CC4);
    winch->buttonR = Sub_0806BDCC(gUnk_0833AF7C[1]);
    Sub_0801BF58(&WINCH_SAVED_ANIMS(winch)[2], winch->buttonR);
    SpriteAnim_ApplyFrame(winch->buttonR, gUnk_0833B044);
    winch->buttonL->hidden = 1;
    winch->buttonR->hidden = 1;
    Sub_0801AEF0(enemy, winch->drill);
    if (!winch->drillFreed)
        winch->drill->hidden = 1;
    pos = 0;
    index = Sub_0801243C(GameState_GetMap(enemy->gs), 148, &pos, 1);
    Sub_08012710(enemy->gs, index, &platform);
    Sub_08012BAC(&winch->platformPos, platform.x, platform.y);
    Bg_ChangeX(3, WINCH_BG_X(winch), 0);
    Bg_ChangeY(3, ((winch->position + 250) << 4) - (winch->screenY << 8), 0);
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
}

// 0x0806C350
u32 Sub_0806C350(struct Enemy *enemy, struct DrillHit *hit)
{
    struct Winch *winch = ENEMY_WORK(enemy, Winch);
    struct MapRect drillRect;
    struct MapOffset drillPos;
    u8 damage;
    u8 id;
    u8 side;
    u32 direction;

    if (!winch->drillFreed || winch->drillLoose || Sub_08011968(enemy->gs) != 0)
        return 0;
    if (!winch->dark && !Sub_0802F478(enemy->gs))
        return 0;
    if (winch->state < 2)
    {
        direction = hit->direction;
        if (ENEMY_PHASE(enemy) == 0 && direction == winch->direction)
        {
            Sub_0802FF64(enemy->gs, 13);
            Sub_0801199C(enemy->gs, direction);
            ENEMY_PHASE(enemy) = 1;
        }
        return 0;
    }
    side = hit->side;
    damage = hit->damage;
    id = hit->id;
    Sub_080117FC(enemy->gs, 8);
    if (id == enemy->lastHitId)
        return 0;
    Sub_08017604(enemy->gs, &drillRect);
    Sub_0802E7C4(enemy->gs, &drillPos);
    Sub_0801BFE4(enemy, (u32)winch->unk18, 1);
    Sub_0802AF60(enemy->gs);
    winch->shaking = 0;
    if (side == 1)
    {
        winch->position += damage;
        if (winch->position >= WINCH_POS_MAX)
            winch->position = WINCH_POS_MAX;
    }
    else if (side == 0)
    {
        winch->position -= damage;
        if (winch->position <= 0)
            winch->position = 0;
    }
    else
    {
        winch->shaking = 0;
    }
    winch->shaking = damage * 2;
    if (winch->turnTimer == 0)
        winch->turnTimer = 4;
    return 1;
}

// 0x0806C454
void Sub_0806C454(struct Enemy *enemy)
{
    GameState_InitLockFlags(enemy->gs, 1);
    Game_EnterDoor(enemy->gs, ENEMY_WORK(enemy, Winch)->door);
}

// 0x0806C470
bool32 Sub_0806C470(struct GameState *gs, struct SpriteObj *sprite, u8 direction)
{
    struct MapOffset pos;
    s32 offset = 32;
    s32 step = 1;
    s32 target;

    Sub_080117BC(gs, &pos);
    if (direction != 2)
        offset = -offset;
    target = sprite->x + offset;
    if (target < pos.x)
        step = -step;
    if (target == pos.x)
        return TRUE;
    Sub_08030190(gs, pos.x + step, pos.y);
    return FALSE;
}

// 0x0806C4D4
bool32 Sub_0806C4D4(struct SpriteObj *sprite, u8 direction, u32 applyOnly)
{
    if (!applyOnly)
    {
        if (sprite->anim.event == ANIM_EVENT_END)
            return TRUE;
        if (direction == 2)
            SpriteAnim_Update(sprite, gUnk_0833AFB8);
        else if (direction == 3)
            SpriteAnim_Update(sprite, gUnk_0833AFA4);
        if (sprite->anim.event == ANIM_EVENT_END)
        {
            Sub_08029E54(0x11B);
            return TRUE;
        }
    }
    else
    {
        if (direction == 2)
            SpriteAnim_ApplyFrame(sprite, gUnk_0833AFB8);
        else if (direction == 3)
            SpriteAnim_ApplyFrame(sprite, gUnk_0833AFA4);
    }
    return FALSE;
}

// 0x0806C550
bool32 Sub_0806C550(struct SpriteObj *sprite, u8 direction, u32 applyOnly)
{
    if (!applyOnly)
    {
        if (sprite->anim.event == ANIM_EVENT_END)
            return TRUE;
        if (direction == 2)
            SpriteAnim_Update(sprite, gUnk_0833AFE0);
        else if (direction == 3)
            SpriteAnim_Update(sprite, gUnk_0833AFCC);
        if (sprite->anim.event == ANIM_EVENT_END)
        {
            Sub_08029E54(0x11B);
            return TRUE;
        }
    }
    else
    {
        if (direction == 2)
            SpriteAnim_ApplyFrame(sprite, gUnk_0833AFE0);
        else if (direction == 3)
            SpriteAnim_ApplyFrame(sprite, gUnk_0833AFCC);
    }
    return FALSE;
}

// 0x0806C5CC
bool32 Sub_0806C5CC(struct SpriteObj *sprite, u8 direction, u32 applyOnly)
{
    if (!applyOnly)
    {
        if (direction == 2)
            SpriteAnim_Update(sprite, gUnk_0833B008);
        else if (direction == 3)
            SpriteAnim_Update(sprite, gUnk_0833AFF4);
    }
    else
    {
        if (direction == 2)
            SpriteAnim_ApplyFrame(sprite, gUnk_0833B008);
        else if (direction == 3)
            SpriteAnim_ApplyFrame(sprite, gUnk_0833AFF4);
    }
    return TRUE;
}

// 0x0806C61C
bool32 Sub_0806C61C(struct SpriteObj *sprite, u8 direction, u32 applyOnly)
{
    if (!applyOnly)
    {
        if (direction == 2)
            SpriteAnim_Update(sprite, gUnk_0833B030);
        else if (direction == 3)
            SpriteAnim_Update(sprite, gUnk_0833B01C);
    }
    else
    {
        if (direction == 2)
            SpriteAnim_ApplyFrame(sprite, gUnk_0833B030);
        else if (direction == 3)
            SpriteAnim_ApplyFrame(sprite, gUnk_0833B01C);
    }
    return TRUE;
}

// 0x0806C66C
bool32 Sub_0806C66C(struct SpriteObj *sprite, u8 direction)
{
    if (direction == 2)
        SpriteAnim_Update(sprite, gUnk_0833B008);
    else if (direction == 3)
        SpriteAnim_Update(sprite, gUnk_0833AFF4);
    if (sprite->anim.index != 1)
        sprite->offsetY = 1;
    else
        sprite->offsetY = -1;
    if (sprite->anim.event == ANIM_EVENT_END)
    {
        sprite->offsetY = 0;
        SpriteAnim_Start(sprite, 0, 0);
        return TRUE;
    }
    return FALSE;
}

// 0x0806C6CC
s32 Sub_0806C6CC(struct Enemy *enemy, struct GateWinch *winch)
{
    Sub_08017780(enemy->gs);
    Sub_08017C24(enemy->gs, 3);
    Sub_08017C24(enemy->gs, 0);
    Sub_08010E20(enemy->gs);
    SpriteAnim_Start(winch->drill, 0, 0);
    winch->state = 1;
    return 1;
}

// 0x0806C704
s32 Sub_0806C704(struct Enemy *enemy, struct GateWinch *winch)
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

// 0x0806C74C
s32 Sub_0806C74C(struct Enemy *enemy, struct GateWinch *winch)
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
            Sub_0806CAE0(winch);
            winch->fadeLevel--;
            winch->fadeTimer = 0;
        }
    }
    else
    {
        if (winch->fadeLevel < 0 && ++winch->fadeTimer == 3)
        {
            Sub_0806CAE0(winch);
            winch->fadeLevel++;
            winch->fadeTimer = 0;
        }
    }
    if (winch->position >= WINCH_POS_DARK && winch->position < WINCH_POS_DARK + 4 && winch->darkChanged)
        winch->darkChanged = 0;
    return 1;
}

// 0x0806CA48
s32 Sub_0806CA48(struct Enemy *enemy, struct GateWinch *winch)
{
    if (Sub_0806C550(winch->drill, winch->direction, FALSE) == TRUE)
    {
        SpriteAnim_Start(winch->drill, 0, 0);
        winch->state = 4;
    }
    return 1;
}

// 0x0806CA70
s32 Sub_0806CA70(struct Enemy *enemy, struct GateWinch *winch)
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

// 0x0806CAAC
void Sub_0806CAAC(struct Enemy *enemy, const struct MapOffset *pos)
{
    struct MapOffset scroll;

    Sub_0800E278(enemy->gs, &scroll);
    Bg_ChangeX(3, scroll.x << 8, 1);
    Bg_ChangeY(3, scroll.y << 8, 1);
}

// 0x0806CAE0
void Sub_0806CAE0(struct GateWinch *winch)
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

// 0x0806CB30
struct SpriteObj *Sub_0806CB30(struct MapOffset pos)
{
    struct SpriteTemplate tpl = {2, 1, 5};
    struct SpriteObj *sprite;

    tpl.paletteNum = Sub_08012810(149);
    sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&tpl, pos.x, pos.y - 1, 0);
    sprite->oam.bits.priority = 1;
    sprite->priority = 2;
    sprite->useCamera = 1;
    Sprite_AllocTiles((struct Sprite *)sprite, gUnk_082F40C0, 16, 0x19C, 0x264);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

// 0x0806CBB4
struct SpriteObj *Sub_0806CBB4(struct MapOffset pos)
{
    struct SpriteTemplate tpl = {1, 1, 3};
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_Create(&tpl, pos.x, pos.y, 0);

    Sprite_AllocTiles((struct Sprite *)sprite, gUnk_082C3CA4, 8, 0x19C, 0x264);
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnim_Update(sprite, gUnk_082C3CC4);
    return sprite;
}

// 0x0806CC0C
struct SpriteObj *Sub_0806CC0C(struct MapOffset pos)
{
    struct SpriteTemplate tpl = {6, 1, 3};
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_Create(&tpl, pos.x, pos.y, 0);

    Sprite_AllocTiles((struct Sprite *)sprite, gUnk_082F4138, 8, 0x19C, 0x264);
    SpriteAnim_Start(sprite, 0, 0);
    SpriteAnim_Update(sprite, gUnk_0833DD34);
    return sprite;
}

// 0x0806CC64
void Sub_0806CC64(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct EnemySpawn platform;
    s32 pos = 0;
    struct GateWinch *winch = ENEMY_WORK(enemy, GateWinch);
    u32 index;
    s16 x;
    s16 y;

    gUnk_02036068 = enemy;
    if (spawn->param == 0)
        winch->direction = 3;
    else
        winch->direction = 2;
    Sub_08012C08(&enemy->body, &enemy->pos, 15, 8);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 8, 1);
    enemy->drillRect = enemy->hitRect;
    Bg_LoadTiles(3, gUnk_0833B86C, 0x1800, 0);
    Bg_LoadTilemap(3, gUnk_0833B06C, 0x800, 0);
    Sub_08018E94(gUnk_082348AC, 0x90, 32);
    winch->drill = Sub_0806CB30(enemy->pos);
    winch->drill->hidden = 1;
    Sub_0806C4D4(winch->drill, winch->direction, FALSE);
    winch->buttonL = Sub_0806CBB4(gUnk_0833DC6C[0]);
    winch->buttonR = Sub_0806CC0C(gUnk_0833DC6C[1]);
    winch->buttonL->hidden = 1;
    winch->buttonR->hidden = 1;
    winch->gate = Sub_080B2BF8(enemy, gUnk_0833DD48, 7);
    winch->gate->priority = 1;
    winch->gate->oam.bits.paletteNum = Sub_08012810(194);
    SpriteAnim_Start(winch->gate, 0, 0);
    if (GameFlag_Get(enemy->gs, GAME_FLAG_WINCH_GATE) == TRUE)
    {
        Sub_0806D3F8();
        SpriteAnim_ApplyFrame(winch->gate, gUnk_0833DD70);
    }
    else
    {
        SpriteAnim_ApplyFrame(winch->gate, gUnk_0833DD60);
    }
    Bg_ShowAndSync(3);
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
    Sub_0806CAE0(winch);
    index = Sub_0801243C(GameState_GetMap(enemy->gs), 147, &pos, 1);
    if (index != ENEMY_INDEX_NONE)
        ENEMY_WORK(Sub_0801BDC8(enemy->gs, index), WinchLinked)->winch = enemy;
    pos = 0;
    do
    {
        index = Sub_0801243C(GameState_GetMap(enemy->gs), 148, &pos, 1);
        Sub_08012710(enemy->gs, index, &platform);
    } while (platform.param != 0);
    Sub_08012BAC(&winch->platformPos, platform.x, platform.y);
    x = platform.x - 152;
    y = platform.y - 88;
    Sub_0800DDB4(enemy->gs, x, y, &winch->screenX, &winch->screenY);
    Bg_ChangeX(3, -(winch->screenX << 8), 0);
    Bg_ChangeY(3, ((winch->position + 250) << 4) - (winch->screenY << 8), 0);
    Sub_0806CAAC(enemy, &winch->platformPos);
    if (winch->dark == 1)
    {
        Sub_08010E20(enemy->gs);
        winch->scrollTimer = 2;
    }
}

// 0x0806CEB4
void Sub_0806CEB4(struct Enemy *enemy)
{
    struct GateWinch *winch = ENEMY_WORK(enemy, GateWinch);
    s16 x;
    s16 y;
    struct MapOffset shake;
    struct MapRect area;
    s32 door;

    if (winch->scrollTimer != 0 && GameState_IsPlaying(enemy->gs) == TRUE && --winch->scrollTimer == 0)
        Sub_08010E10(enemy->gs);
    if (winch->drillFreed)
        winch->drill->hidden = 0;
    Sub_0806CAAC(enemy, &winch->platformPos);
    Sub_0806D420(enemy, winch);
    Sub_0801AEF0(enemy, winch->drill);
    winch->drill->x += 3;
    Sub_08010B00(&shake);
    winch->gate->offsetX = -shake.x;
    winch->gate->offsetY = -shake.y;
    if (ENEMY_PHASE(enemy) != 0)
    {
        gUnk_0833DD80[winch->state](enemy, winch);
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
                Sub_08073F30(enemy->gs, 2, 1, Sub_0806D3DC, enemy);
            }
        }
    }
    if (winch->buttonL != NULL)
        SpriteAnim_Update(winch->buttonL, gUnk_082C3CC4);
    Sub_0801C010(enemy, (u32)winch->unk1C);
}

// 0x0806D048
void Sub_0806D048(struct Enemy *enemy)
{
    struct GateWinch *winch = ENEMY_WORK(enemy, GateWinch);

    Sub_0801B064(winch->drill);
    Sub_0801B064(winch->buttonL);
    Sub_0801B064(winch->buttonR);
    Sub_0801B064(winch->gate);
}

// 0x0806D06C
void Sub_0806D06C(struct Enemy *enemy)
{
    struct GateWinch *winch = ENEMY_WORK(enemy, GateWinch);

    Sub_0802A0B0(0x13E);
    Sub_0801BF48(&winch->savedAnims[0], winch->drill);
    Sub_0801B064(winch->drill);
    Sub_0801BF48(&winch->savedAnims[1], winch->buttonL);
    Sub_0801B064(winch->buttonL);
    Sub_0801BF48(&winch->savedAnims[2], winch->buttonR);
    Sub_0801B064(winch->buttonR);
    Sub_0801BF48(&winch->savedAnims[3], winch->gate);
    winch->savedGateY = winch->gate->y;
    Sub_0801B064(winch->gate);
    winch->savedBgX = Bg_GetX(3);
}

// 0x0806D0D0
void Sub_0806D0D0(struct Enemy *enemy)
{
    struct EnemySpawn platform;
    s32 pos = 0;
    struct GateWinch *winch = ENEMY_WORK(enemy, GateWinch);
    u32 index;

    Bg_LoadTiles(3, gUnk_0833B86C, 0x1800, 0);
    Bg_FillTilemapRectRaw(3, 0, 0, 0, 32, 20);
    Bg_LoadTilemap(3, gUnk_0833B06C, 0x800, 0);
    Sub_08018E94(gUnk_082348AC, 0x90, 32);
    Bg_ShowAndSync(3);
    winch->drill = Sub_0806CB30(enemy->pos);
    Sub_0801BF58(&winch->savedAnims[0], winch->drill);
    if (winch->state < 2)
        Sub_0806C4D4(winch->drill, winch->direction, TRUE);
    else if (winch->state == 2)
        Sub_0806C5CC(winch->drill, winch->direction, TRUE);
    else
        Sub_0806C550(winch->drill, winch->direction, TRUE);
    winch->buttonL = Sub_0806CBB4(gUnk_0833DC6C[0]);
    Sub_0801BF58(&winch->savedAnims[1], winch->buttonL);
    SpriteAnim_ApplyFrame(winch->buttonL, gUnk_0833DD34);
    winch->buttonR = Sub_0806CC0C(gUnk_0833DC6C[1]);
    Sub_0801BF58(&winch->savedAnims[2], winch->buttonR);
    SpriteAnim_ApplyFrame(winch->buttonR, gUnk_0833DD34);
    winch->buttonL->hidden = 1;
    winch->buttonR->hidden = 1;
    Sub_0801AEF0(enemy, winch->drill);
    winch->drill->x += 3;
    if (!winch->drillFreed)
        winch->drill->hidden = 1;
    winch->gate = Sub_080B2BF8(enemy, gUnk_0833DD48, 7);
    winch->gate->priority = 0;
    winch->gate->y = winch->savedGateY;
    winch->gate->oam.bits.paletteNum = Sub_08012810(194);
    Sub_0801BF58(&winch->savedAnims[3], winch->gate);
    if (GameFlag_Get(enemy->gs, GAME_FLAG_WINCH_GATE) == TRUE)
        SpriteAnim_ApplyFrame(winch->gate, gUnk_0833DD70);
    else
        SpriteAnim_ApplyFrame(winch->gate, gUnk_0833DD60);
    pos = 0;
    index = Sub_0801243C(GameState_GetMap(enemy->gs), 148, &pos, 1);
    Sub_08012710(enemy->gs, index, &platform);
    Sub_08012BAC(&winch->platformPos, platform.x, platform.y);
    Bg_ChangeX(3, winch->savedBgX, 0);
    Bg_ChangeY(3, ((winch->position + 250) << 4) - (winch->screenY << 8), 0);
    if (winch->position > WINCH_POS_DARK)
        winch->dark = 1;
    else
        winch->dark = 0;
    if (winch->dark)
    {
        winch->fadeOut = 1;
        winch->fadeLevel = -8;
    }
    Sub_0806CAE0(winch);
}

// 0x0806D2D4
u32 Sub_0806D2D4(struct Enemy *enemy, struct DrillHit *hit)
{
    struct GateWinch *winch = ENEMY_WORK(enemy, GateWinch);
    struct MapRect drillRect;
    struct MapOffset drillPos;
    u8 damage;
    u8 id;
    u8 side;
    u32 direction;

    if (!winch->drillFreed || winch->drillLoose || Sub_08011968(enemy->gs) != 0)
        return 0;
    if (!winch->dark && !Sub_0802F478(enemy->gs))
        return 0;
    if (winch->state < 2)
    {
        direction = hit->direction;
        if (ENEMY_PHASE(enemy) == 0 && direction == winch->direction)
        {
            Sub_0802FF64(enemy->gs, 13);
            Sub_0801199C(enemy->gs, direction);
            ENEMY_PHASE(enemy) = 1;
        }
        return 0;
    }
    side = hit->side;
    damage = hit->damage;
    id = hit->id;
    Sub_080117FC(enemy->gs, 8);
    if (id == enemy->lastHitId)
        return 0;
    Sub_08017604(enemy->gs, &drillRect);
    Sub_0802E7C4(enemy->gs, &drillPos);
    Sub_0801BFE4(enemy, (u32)winch->unk1C, 1);
    Sub_0802AF60(enemy->gs);
    winch->shaking = 0;
    if (side == 1)
    {
        winch->position += damage;
        if (winch->position >= WINCH_POS_MAX)
            winch->position = WINCH_POS_MAX;
    }
    else if (side == 0)
    {
        winch->position -= damage;
        if (winch->position <= 0)
            winch->position = 0;
    }
    else
    {
        winch->shaking = 0;
    }
    winch->shaking = damage * 2;
    if (winch->turnTimer == 0)
        winch->turnTimer = 4;
    return 1;
}

// 0x0806D3DC
void Sub_0806D3DC(struct Enemy *enemy)
{
    GameState_InitLockFlags(enemy->gs, 1);
    Game_EnterDoor(enemy->gs, ENEMY_WORK(enemy, GateWinch)->door);
}

// 0x0806D3F8
void Sub_0806D3F8(void)
{
    ENEMY_WORK(gUnk_02036068, GateWinch)->gateOpening = 1;
}

// 0x0806D40C
u32 Sub_0806D40C(void)
{
    return ENEMY_WORK(gUnk_02036068, GateWinch)->gateOpening;
}

// 0x0806D420
void Sub_0806D420(struct Enemy *enemy, struct GateWinch *winch)
{
    if (!winch->gateOpening)
        return;
    if (GameFlag_Get(enemy->gs, GAME_FLAG_WINCH_GATE) == TRUE)
    {
        winch->gateStep = 0;
        winch->gateOpening = 0;
        enemy->speed.y.fixed = -31 << 16;
        Sub_0801C1C8(enemy);
        return;
    }
    switch (winch->gateStep)
    {
    case 0:
        if (GameFlag_Get(enemy->gs, GAME_FLAG_WINCH_GATE) == TRUE)
            SpriteAnim_Update(winch->gate, gUnk_0833DD70);
        else
            SpriteAnim_Update(winch->gate, gUnk_0833DD60);
        if (winch->gate->anim.event == ANIM_EVENT_END)
        {
            Sub_08029E54(87);
            winch->gateStep++;
        }
        break;
    case 1:
        enemy->speed.y.fixed = -1 << 16;
        Sub_0801C1C8(enemy);
        if (enemy->pos.y < enemy->spawnPos.y - 31)
        {
            Sub_0802A0B0(87);
            Sub_08029E54(0x11B);
            winch->gateStep++;
        }
        break;
    default:
        winch->gateStep = 0;
        winch->gateOpening = 0;
        break;
    }
}
