#include "engine_4e038.h"
#include "input.h"
#include "rumble_mgr.h"

#define OBJ_TILES_FIRST    0x19C
#define OBJ_TILES_COUNT    0x264

#define KEYS_SHOULDER      0x0300

#define abs(x) ((x) < 0 ? -(x) : (x))

#define CREATE_SPRITE(tpl, x, y, priority) ((struct SpriteObj *)Sprite_Create(tpl, x, y, priority))
#define CREATE_ANIM_SPRITE(tpl, x, y, priority) ((struct SpriteObj *)Sprite_CreateWithAnim(tpl, x, y, priority))
#define ALLOC_TILES(sprite, tiles, count) \
    Sprite_AllocTiles((struct Sprite *)(sprite), tiles, count, OBJ_TILES_FIRST, OBJ_TILES_COUNT)

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void Sub_0800CCA4(struct GameState *gs, u32 map, u32 entrance, struct MapOffset *pos, bool32 (*callback)(struct GameState *gs)); // Warp
extern void Sub_0800CD10(struct GameState *gs, bool32 (*callback)(struct GameState *gs)); // Warp back
extern void Sub_0800E2A8(struct GameState *gs, const struct MapOffset *pos);
extern void Sub_0800FCD8(struct GameState *gs, struct MapRect *out);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);          // Shake the screen
extern void Sub_080118BC(struct GameState *gs, u32 hide);
extern void Sub_0801199C(struct GameState *gs, u32 direction);
extern s32 Sub_080175B8(struct GameState *gs);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08019D3C(const void *colors, u32 offset, u32 size);
extern void Sub_08019D9C(s32 offset, s32 count, s32 level, s32 color);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern bool32 Sub_0802F478(struct GameState *gs);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_08030190(struct GameState *gs, s16 x, s16 y);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);
extern void Sub_080323AC(struct GameState *gs, s32 speedX, s32 speedY);
extern void Sub_0806B810(struct GameState *gs, u32 scene);
extern u32 Sub_0806B850(void);
extern bool32 Sub_0806C5CC(struct SpriteObj *sprite, u8 direction, u32 applyOnly);

// 0x0804F130
void Sub_0804F130(struct VaultScene *scene)
{
    Sub_080066B8(scene->walls[0]->tileNum, 0x40);
    Sub_080066B8(scene->walls[1]->tileNum, 0x40);
    CLEAR_SPRITE(scene->walls[0]);
    CLEAR_SPRITE(scene->walls[1]);
}

// 0x0804F15C
void Sub_0804F15C(struct VaultScene *scene)
{
    struct SpriteTemplate tpl = {2, 1, 5};
    struct SpriteObj *drill;

    tpl.paletteNum = Sub_08012810(149);
    drill = CREATE_ANIM_SPRITE(&tpl, 0, 0, 126);
    ALLOC_TILES(drill, gUnk_082F40C0, 16);
    SpriteAnim_Start(drill, 0, 0);
    Sub_0806C5CC(drill, 3, FALSE);
    tpl.shapeSize = 5;
    tpl.paletteNum = Sub_08012810(180);
    scene->icons[0] = CREATE_ANIM_SPRITE(&tpl, 0, 0, 125);
    scene->icons[1] = CREATE_ANIM_SPRITE(&tpl, 0, 0, 125);
    SET_TILE(scene->icons[0], Sub_08048684());
    SET_TILE(scene->icons[1], scene->icons[0]->tileNum + 4);
    Dma_RequestCopy(gUnk_082F3CC0, (void *)(0x06010000 + scene->icons[0]->tileNum * 32), 0x100, DMA_REQUEST_32BIT);
    Sub_08019D3C(Sub_0801CEF8(gUnk_082EE9FC[gUnk_0203600C.index]), tpl.paletteNum * 16 + 0x100, 32);
    scene->drill = drill;
}

// 0x0804F270
void Sub_0804F270(struct VaultScene *scene)
{
    Sub_080066B8(scene->drill->tileNum, scene->drill->tileCount);
    CLEAR_SPRITE(scene->drill);
    Sub_0804869C(scene->icons[0]->tileNum);
    CLEAR_SPRITE(scene->icons[0]);
    CLEAR_SPRITE(scene->icons[1]);
}

// 0x0804F2A0
void Sub_0804F2A0(struct VaultScene *scene)
{
    struct MapRect screen;

    Sub_0800E014(scene->gs, &screen);
    Sub_08030190(scene->gs, (s16)(screen.left + 32) + scene->pos.x.part.pixel, (s16)(screen.top + 48) + scene->pos.y.part.pixel);
    scene->walls[0]->x = scene->pos.x.part.pixel;
    scene->walls[0]->y = scene->pos.y.part.pixel;
    scene->walls[1]->x = scene->walls[0]->x + 64;
    scene->walls[1]->y = scene->pos.y.part.pixel;
    scene->drill->x = scene->pos.x.part.pixel + 64;
    scene->drill->y = scene->pos.y.part.pixel + 32;
    scene->icons[0]->x = scene->drill->x - 16;
    scene->icons[0]->y = scene->drill->y + 20;
    scene->icons[1]->x = scene->drill->x + 16;
    scene->icons[1]->y = scene->drill->y + 20;
}

// ---------------------------------------------------------------- Dials

// 0x0804F32C
void Sub_0804F32C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct VaultDial *dial = ENEMY_WORK(enemy, VaultDial);
    s32 pos = 0;
    s32 x, y;

    Sub_08012C08(&enemy->body, &enemy->pos, 15, 15);
    VAULT_SYNC_RECTS(enemy);
    dial->wheel = Sub_0801BC0C(&pos, ENEMY_TYPE_VAULT_WHEEL);
    Sub_0804F538(enemy, dial, TRUE);
    Sub_0804F64C(enemy, dial, TRUE);
    Sub_0804F98C(dial);
    x = gUnk_082F43EC[enemy->param].x;
    y = gUnk_082F43EC[enemy->param].y;
    dial->baseAngle = Sub_080485E8(x, y) - 0x4000;
    dial->radius = Sub_08048390(abs(x), abs(y));
    if (!GameFlag_Get(enemy->gs, gUnk_082EE9E4[enemy->param]))
    {
        dial->angle = gUnk_082F439C[enemy->param];
    }
    else
    {
        dial->angle = gUnk_082F43A4[enemy->param];
        dial->solved = TRUE;
    }
    Sub_0804F894(enemy, dial, FALSE);
    Sub_0804F758(enemy, dial);
    Sub_0804F804(enemy, dial);
}

// 0x0804F41C
void Sub_0804F41C(struct Enemy *enemy)
{
    struct VaultDial *dial = ENEMY_WORK(enemy, VaultDial);
    struct KeyState *keys = GameState_GetKeys(enemy->gs);

    dial->prevLight = dial->light;
    if (dial->lockTimer == 0)
    {
        if (!dial->forced)
            Sub_0804FBA4(enemy, dial);
        else if (dial->light != 0)
            dial->light = 0;
    }
    else
    {
        s32 zero;

        dial->lockTimer--;
        dial->delta = 0;
        zero = dial->delta; /* FAKEMATCH: the ROM keeps this 0 in r7 for the lockTimer reset below */
        if (Sub_080175B8(enemy->gs) == -1 || !(keys->held & KEYS_SHOULDER))
        {
            Sub_08017780(enemy->gs);
            dial->lockTimer = zero;
        }
    }
    if (dial->delta != 0)
    {
        dial->angle += dial->delta;
        dial->delta = 0;
    }
    Sub_0804F894(enemy, dial, FALSE);
    Sub_0804F804(enemy, dial);
    Sub_0804F758(enemy, dial);
}

// 0x0804F4C4
void Sub_0804F4C4(struct Enemy *enemy)
{
    struct VaultDial *dial = ENEMY_WORK(enemy, VaultDial);

    Sub_0804F60C(enemy, dial);
    Sub_0804F718(enemy, dial);
}

// 0x0804F4E0
void Sub_0804F4E0(struct Enemy *enemy)
{
    struct VaultDial *dial = ENEMY_WORK(enemy, VaultDial);

    Sub_0804F60C(enemy, dial);
    Sub_0804F718(enemy, dial);
}

// 0x0804F4FC
void Sub_0804F4FC(struct Enemy *enemy)
{
    struct VaultDial *dial = ENEMY_WORK(enemy, VaultDial);

    Sub_0804F538(enemy, dial, TRUE);
    Sub_0804F64C(enemy, dial, TRUE);
    Sub_0804F894(enemy, dial, TRUE);
    Sub_0804F804(enemy, dial);
    Sub_0804F758(enemy, dial);
}

// 0x0804F538
void Sub_0804F538(struct Enemy *enemy, struct VaultDial *dial, u32 animate)
{
    struct SpriteTemplate tpl = {2, 1, 5};
    s32 tileCount;

    tpl.paletteNum = Sub_0801C0E4(enemy);
    if (enemy->param == 1)
    {
        tpl.shapeSize = 3;
        tileCount = 0x40;
    }
    else
    {
        tileCount = 0x10;
    }
    dial->knob = CREATE_ANIM_SPRITE(&tpl, enemy->pos.x, enemy->pos.y, 151);
    dial->knob->useCamera = TRUE;
    dial->knob->tiles = gUnk_082F4108[enemy->param];
    ALLOC_TILES(dial->knob, dial->knob->tiles, tileCount);
    if (animate)
    {
        SpriteAnim_Start(dial->knob, 0, 0);
        SpriteAnim_Update(dial->knob, gUnk_082F41C8);
    }
    dial->knob->oam.bits.affineMode = 1;
    dial->knob->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 26);
}

// 0x0804F60C
void Sub_0804F60C(struct Enemy *enemy, struct VaultDial *dial)
{
    SpriteAffine_SetParams(dial->knob->oam.bits.matrixNum, 0x100, 0x100, 0);
    SpriteMatrix_Free(dial->knob->oam.bits.matrixNum);
    Sub_080066B8(dial->knob->tileNum, dial->knob->tileCount);
    CLEAR_SPRITE(dial->knob);
}

// 0x0804F64C
void Sub_0804F64C(struct Enemy *enemy, struct VaultDial *dial, u32 animate)
{
    struct SpriteTemplate tpl = {1, 1, 5};

    tpl.paletteNum = Sub_0801C0E4(enemy);
    dial->mark = CREATE_ANIM_SPRITE(&tpl, enemy->pos.x, enemy->pos.y, 150);
    dial->mark->useCamera = TRUE;
    dial->mark->tiles = gUnk_082F412C[enemy->param];
    ALLOC_TILES(dial->mark, dial->mark->tiles, 4);
    if (animate)
    {
        SpriteAnim_Start(dial->mark, 0, 0);
        SpriteAnim_Update(dial->mark, gUnk_082F41C8);
    }
    dial->mark->oam.bits.affineMode = 1;
    dial->mark->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 26);
    dial->mark->hidden = TRUE;
}

// 0x0804F718
void Sub_0804F718(struct Enemy *enemy, struct VaultDial *dial)
{
    SpriteAffine_SetParams(dial->mark->oam.bits.matrixNum, 0x100, 0x100, 0);
    SpriteMatrix_Free(dial->mark->oam.bits.matrixNum);
    Sub_080066B8(dial->mark->tileNum, dial->mark->tileCount);
    CLEAR_SPRITE(dial->mark);
}

// 0x0804F758
void Sub_0804F758(struct Enemy *enemy, struct VaultDial *dial)
{
    struct VaultWheel *wheel = ENEMY_WORK(dial->wheel, VaultWheel);
    u16 angle;
    s32 dx, dy;

    angle = (wheel->angle + dial->baseAngle) >> 8;
    dx = Sin(angle, dial->radius);
    dy = Cos(angle, dial->radius);
    enemy->pos.x = enemy->spawnPos.x + dx;
    enemy->pos.y = enemy->spawnPos.y + dy;
    dial->knob->x = enemy->pos.x;
    dial->knob->y = enemy->pos.y;
    angle = (wheel->angle + gUnk_082F43A4[enemy->param]) >> 8;
    dx = Sin(angle, gUnk_082F43AC[enemy->param]);
    dy = Cos(angle, gUnk_082F43AC[enemy->param]);
    dial->mark->x = enemy->pos.x + dx;
    dial->mark->y = enemy->pos.y + dy;
}

// 0x0804F804
void Sub_0804F804(struct Enemy *enemy, struct VaultDial *dial)
{
    struct VaultWheel *wheel = ENEMY_WORK(dial->wheel, VaultWheel);
    s16 angle;

    angle = dial->angle + wheel->angle + gUnk_082F43C0[enemy->param];
    SpriteAffine_SetParams(dial->knob->oam.bits.matrixNum, 0x100, 0x100, angle);
    SpriteAffine_Apply(dial->knob->oam.bits.matrixNum);
    angle = gUnk_082F43A4[enemy->param] + wheel->angle;
    SpriteAffine_SetParams(dial->mark->oam.bits.matrixNum, 0x100, 0x100, angle);
    SpriteAffine_Apply(dial->mark->oam.bits.matrixNum);
}

// 0x0804F894
void Sub_0804F894(struct Enemy *enemy, struct VaultDial *dial, u32 force)
{
    s32 palette = dial->knob->oam.bits.paletteNum * 16 + 0x100;

    if (!dial->solved)
    {
        if (dial->prevLight != dial->light || force == TRUE)
        {
            switch (dial->light)
            {
            case 0:
            default:
                Sub_08019D9C(gUnk_082F43D4[enemy->param][0].index + palette, 1, 0, gUnk_082F43D4[enemy->param][0].color);
                Sub_08019D9C(gUnk_082F43D4[enemy->param][1].index + palette, 1, 0, gUnk_082F43D4[enemy->param][1].color);
                break;
            case 1:
                Sub_08019D9C(gUnk_082F43C8[enemy->param].index + palette, 1, 16, gUnk_082F43C8[enemy->param].color);
                break;
            case 2:
                Sub_08019D9C(gUnk_082F43D4[enemy->param][0].index + palette, 1, 16, gUnk_082F43D4[enemy->param][0].color);
                Sub_08019D9C(gUnk_082F43D4[enemy->param][1].index + palette, 1, 16, gUnk_082F43D4[enemy->param][1].color);
                break;
            }
        }
    }
    else if (force == TRUE || !dial->solvedLit)
    {
        dial->solvedLit = TRUE;
        Sub_08019D9C(gUnk_082F43D4[enemy->param][0].index + palette, 1, 16, gUnk_082F43D4[enemy->param][0].color);
        Sub_08019D9C(gUnk_082F43D4[enemy->param][1].index + palette, 1, 16, gUnk_082F43D4[enemy->param][1].color);
    }
}

// 0x0804F98C
void Sub_0804F98C(struct VaultDial *dial)
{
    dial->gear = 3;
    dial->turn = TURN_NONE;
    dial->prevGear = 3;
    dial->prevTurn = TURN_NONE;
    dial->state = 0;
    dial->step = 0;
}

// 0x0804F9A0 (turn the dial for one frame)
bool32 Sub_0804F9A0(s32 gear, s32 turn, struct Enemy *enemy, u32 forced)
{
    struct VaultDial *dial = ENEMY_WORK(enemy, VaultDial);
    bool32 settle = FALSE;
    s32 notch = gUnk_082F438C[enemy->param];
    s32 delta;

    if (turn == TURN_NONE && !forced)
    {
        if (Mod(dial->angle, notch) == 0)
        {
            dial->turn = turn;
            dial->gear = 3;
            return FALSE;
        }
        gear = dial->gear;
        turn = dial->turn;
        settle = TRUE;
    }
    delta = Sub_0804FACC(enemy->param, gear);
    if (turn == TURN_RIGHT)
        delta = -delta;
    if (forced == TRUE)
    {
        s32 target = gUnk_082F43A4[enemy->param];
        s32 angle = dial->angle;
        s32 next = angle + delta;

        if (turn == TURN_LEFT)
        {
            if (angle > target)
                target += 0x10000;
            if (next > target)
                delta -= next - target;
        }
        else
        {
            if (angle < target)
                target -= 0x10000;
            if (next < target)
                delta -= next - target;
        }
    }
    else if (settle == TRUE)
    {
        s32 angle = dial->angle;

        if (angle / notch != (angle + delta) / notch)
        {
            if (delta > 0)
                delta = notch - Mod(angle, notch);
            else
                delta = -Mod(angle, notch);
        }
    }
    Sub_08029E54(5);
    dial->delta = delta;
    dial->gear = gear;
    dial->turn = turn;
    dial->prevGear = gear;
    dial->prevTurn = turn;
    dial->forced = forced;
    return TRUE;
}

// 0x0804FACC
u16 Sub_0804FACC(s32 index, s32 gear)
{
    u16 speed;

    if (index != 1)
    {
        speed = gUnk_082F4394[index];
        switch (gear)
        {
        case 0:
            return speed;
        case 1:
            speed *= 2;
            break;
        case 2:
        default:
            speed *= 3;
            break;
        }
    }
    else
    {
        speed = 0x100;
        if (gear != 0)
        {
            speed = 0xC00;
            if (gear == 1)
                speed = 0x380;
        }
    }
    return speed;
}

// 0x0804FB1C (how the dial moves relative to its mark)
s32 Sub_0804FB1C(struct Enemy *enemy, struct VaultDial *dial)
{
    s32 target = gUnk_082F43A4[enemy->param];
    s32 angle = dial->angle;
    s32 next = (u16)(dial->angle + dial->delta);

    switch (dial->turn)
    {
    case TURN_NONE:
    default:
        if (angle == target)
        {
            if (dial->prevTurn == TURN_RIGHT)
                return 3;
            return dial->prevTurn == TURN_LEFT ? 2 : 1;
        }
        return 4;
    case TURN_LEFT:
        if ((angle <= target && target < next) || ((u32)angle > next && (angle <= target || target < next)))
            return 5;
        return 7;
    case TURN_RIGHT:
        if ((angle >= target && target > next) || ((u32)angle < next && (angle >= target || target > next)))
            return 6;
        return 8;
    }
}

// 0x0804FBA4
bool32 Sub_0804FBA4(struct Enemy *enemy, struct VaultDial *dial)
{
    s32 event = Sub_0804FCA0(enemy, dial, Sub_0804FB1C(enemy, dial));
    s32 target;
    u16 angle;
    u16 next;
    u16 passed;

    if (dial->result == DIAL_SOLVED && Sub_080175B8(enemy->gs) == -1)
    {
        dial->result = DIAL_FINISHED;
        GameFlag_Set(enemy->gs, gUnk_082EE9E4[enemy->param]);
        if (Sub_0804E2A0(enemy->gs) == TRUE)
            return TRUE;
    }
    else if (event == 3)
    {
        GameFlag_Clear(enemy->gs, gUnk_082EE9E4[enemy->param]);
    }
    target = gUnk_082F43A4[enemy->param];
    next = dial->angle + dial->delta;
    angle = dial->angle;
    passed = 0;
    if (dial->turn == TURN_LEFT)
    {
        if (angle < target && target <= next)
            passed++;
        else if (angle > next && (angle < target || target <= next))
            passed++;
    }
    else if (dial->turn == TURN_RIGHT)
    {
        if (angle > target && target >= next)
            passed++;
        else if (angle < next && (angle > target || target >= next))
            passed++;
    }
    if (passed != 0)
    {
        dial->angle = gUnk_082F43A4[enemy->param];
        dial->delta = 0;
        dial->lockTimer = 6;
        Sub_08010A64(1, 0, 4, 0);
        Sub_08029E54(283);
    }
    return FALSE;
}

// 0x0804FCA0 (follow the combination)
s32 Sub_0804FCA0(struct Enemy *enemy, struct VaultDial *dial, s32 event)
{
    s32 result = 0;
    const s8 *steps;
    s32 step;
    s32 turn;

    if (dial->state == 4)
    {
        dial->light = 0;
        return 3;
    }
    steps = gUnk_082F43B4[enemy->param];
    step = dial->step;
    switch (event)
    {
    case 2:
    case 5:
    case 7:
        turn = 2;
        break;
    default:
        turn = 3;
        break;
    }
    switch (event)
    {
    case 2:
    case 3:
        if (steps[step] == turn)
        {
            switch (dial->state)
            {
            case 0:
            case 3:
                dial->state = 1;
                break;
            case 2:
                dial->state = 1;
                if (steps[step + 1] == DIAL_STEP_END)
                    result = 1;
                else
                    result = 2;
                break;
            }
        }
        else
        {
            dial->state = 1;
        }
        break;
    case 5:
    case 6:
        switch (dial->state)
        {
        case 0:
            if (steps[step] == turn)
                dial->state = 1;
            break;
        case 2:
            if (steps[step] == turn)
            {
                if (steps[step + 1] == turn)
                {
                    if (steps[step + 1] != DIAL_STEP_END)
                    {
                        dial->state = 3;
                        result = 2;
                    }
                    else
                    {
                        if (Sub_0804FF28(enemy, dial, dial->angle + dial->delta) == TRUE)
                            result = 1;
                        else
                            result = 3;
                    }
                }
                else if (Sub_0804FF28(enemy, dial, dial->angle + dial->delta) == TRUE)
                {
                    if (steps[step + 1] == DIAL_STEP_END)
                        result = 1;
                    else
                        result = 2;
                    dial->state = 3;
                }
                else
                {
                    result = 3;
                }
            }
            else
            {
                result = 3;
            }
            break;
        case 3:
            if (turn == DIAL_STEP_END || turn != steps[step])
                result = 3;
            break;
        case 1:
            if (steps[step] == turn)
                dial->state = 2;
            else if (step > 0)
                result = 3;
            else
                dial->state = 0;
            break;
        }
        break;
    case 7:
    case 8:
        switch (dial->state)
        {
        case 1:
            if (steps[step] == turn)
                dial->state = 2;
            break;
        case 3:
            if (!Sub_0804FF28(enemy, dial, dial->angle + dial->delta))
            {
                if (steps[step] == turn && steps[step] != DIAL_STEP_END)
                    dial->state = 2;
                else
                    result = 3;
            }
            break;
        }
        break;
    }
    if (result == 1)
    {
        dial->result = DIAL_SOLVED;
        dial->light = 2;
        dial->step++;
        Sub_08029E54(262);
    }
    else if (result == 2)
    {
        if (steps[step + 1] != steps[step])
            dial->light = 1;
        dial->step++;
    }
    else if (result == 3)
    {
        dial->result = 0;
        dial->state = 4;
        Sub_08029E54(263);
    }
    if (dial->light != 0 && !(result >= 1 && result <= 2) && dial->lockTimer == 0 && dial->delta != 0)
        dial->light = 0;
    return result;
}

// 0x0804FF28 (is the angle within two notches of the mark)
bool32 Sub_0804FF28(struct Enemy *enemy, struct VaultDial *dial, u16 angle)
{
    u16 target = gUnk_082F43A4[enemy->param];
    s32 margin = gUnk_082F438C[enemy->param] * 2;
    u16 low = angle - margin;
    u16 high = angle + margin;

    if (low < high)
    {
        if (low <= target && target <= high)
            return TRUE;
    }
    else
    {
        if ((low <= target && high <= target) || (low >= target && high >= target))
            return TRUE;
    }
    return FALSE;
}

// ---------------------------------------------------------------- Button prompts

// 0x0804FF84
void Sub_0804FF84(struct SpriteObj **sprites, u32 hidden)
{
    struct SpriteTemplate tpl = {6, 1, 3};
    s32 i;

    for (i = 0; i < 3; i++)
    {
        sprites[i] = CREATE_SPRITE(&tpl, gUnk_082F435C[i].x, gUnk_082F435C[i].y, 150);
        ALLOC_TILES(sprites[i], &gUnk_082F4138[i], 8);
        SpriteAnim_Start(sprites[i], 0, 0);
        SpriteAnim_Update(sprites[i], gUnk_082F41C8);
    }
    tpl.shapeSize = 1;
    sprites[3] = Sprite_CreateRetryWithTiles(&tpl, gUnk_082F435C[3].x, gUnk_082F435C[3].y, 150, &gUnk_082C3CA4[0]);
    SpriteAnim_Update(sprites[3], gUnk_082C3CC4);
    tpl.shapeSize = 6;
    sprites[4] = Sprite_CreateRetryWithTiles(&tpl, gUnk_082F435C[4].x, gUnk_082F435C[4].y, 150, &gUnk_082C3CA4[2]);
    SpriteAnim_Update(sprites[4], gUnk_082C3CC4);
    sprites[1]->hidden = hidden;
    sprites[2]->hidden = hidden;
    sprites[4]->hidden = hidden;
}

// 0x08050058
void Sub_08050058(struct SpriteObj **sprites)
{
    s32 i;

    for (i = 0; i < VAULT_PROMPT_COUNT; i++)
    {
        Sub_080066B8(sprites[i]->tileNum, sprites[i]->tileCount);
        CLEAR_SPRITE(sprites[i]);
    }
}

// 0x0805007C
void Sub_0805007C(struct SpriteObj **sprites)
{
    s32 i;

    for (i = 3; i < VAULT_PROMPT_COUNT; i++)
        SpriteAnim_Update(sprites[i], gUnk_082C3CC4);
}

// 0x0805009C
void Sub_0805009C(struct SpriteObj **sprites, u32 hidden)
{
    s32 i;

    for (i = 0; i < VAULT_PROMPT_COUNT; i++)
        sprites[i]->hidden = hidden;
}

// ---------------------------------------------------------------- Moving between the vault and the close-up

// 0x080500B0
void Sub_080500B0(struct GameState *gs)
{
    struct MapOffset pos;
    s32 count = 0;
    u32 i;

    for (i = 0; i < VAULT_DIAL_COUNT; i++)
    {
        if (GameFlag_Get(gs, gUnk_082EE9E4[i]) == TRUE)
            count++;
    }
    GameVar_Set(gs, 0, count);
    GameVar_Set(gs, 1, 1);
    Sub_08012BAC(&pos, 0, 0);
    Sub_0800CCA4(gs, 57, 0xFF, &pos, Sub_08050120);
}

// 0x08050110
void Sub_08050110(struct GameState *gs)
{
    Sub_0800CD10(gs, Sub_08050198);
}

// 0x08050120
bool32 Sub_08050120(struct GameState *gs)
{
    struct MapRect rect;
    struct MapOffset pos;
    struct VaultScene *scene;

    Sub_0800FCD8(gs, &rect);
    Sub_08012BAC(&pos, rect.right - 444, rect.top + 40);
    Sub_0800E2A8(gs, &pos);
    Sub_080118BC(gs, 1);
    Sub_08011A20(gs, 0);
    Sub_08010E20(gs);
    Sub_0800B380(gs, 1);
    scene = gUnk_02036014;
    Task_Create((TaskFunc)Sub_0804E7C8, scene, 0x2300);
    return TRUE;
}

// 0x08050198
bool32 Sub_08050198(struct GameState *gs)
{
    struct VaultReturn *work;
    s32 count;
    u32 i;

    GameVar_Set(gs, 1, 0);
    Sub_0801199C(gs, 3);
    count = 0;
    for (i = 0; i < VAULT_DIAL_COUNT; i++)
    {
        if (GameFlag_Get(gs, gUnk_082EE9E4[i]) == TRUE)
            count++;
    }
    if (count != GameVar_Get(gs, 0))
    {
        GameState_SetLockFlags(gs, 1);
        GameState_InitStickyLockFlags(gs, 1);
        work = AllocZeroed(sizeof(*work));
        work->gs = gs;
        work->solvedCount = count;
        Task_Create((TaskFunc)Sub_0805020C, work, 0x1801);
    }
    return TRUE;
}

// 0x0805020C
void Sub_0805020C(struct Task *task, struct VaultReturn *work)
{
    s32 pos = 0;
    s32 count;

    if (GameState_AreTasksStopped(work->gs) == TRUE)
    {
        Free(work);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(work->gs, 0x20) == TRUE)
        return;
    if (work->step == 0)
    {
        work->panel = Sub_0801BC0C(&pos, ENEMY_TYPE_VAULT_PANEL);
        if (work->panel != NULL)
        {
            Sub_0804E78C(work->panel);
            work->step++;
        }
    }
    if (!GameState_IsPlaying(work->gs))
        return;
    switch (work->step)
    {
    case 0:
        break;
    case 1:
        if (++work->timer > 60)
        {
            work->timer = 0;
            work->step++;
        }
        break;
    case 2:
        if (ENEMY_WORK(work->panel, VaultPanel)->lampDone == TRUE)
            work->step++;
        break;
    case 3:
        count = work->solvedCount;
        if (count >= 1 && count <= 3)
            Sub_0806B810(work->gs, gUnk_082EE9F8[count - 1]);
        work->step++;
        break;
    case 4:
        if (Sub_0806B850() == 0)
            work->step++;
        break;
    default:
        GameState_ResetStickyLockFlags(work->gs);
        GameState_ClearLockFlags(work->gs, 1);
        Free(work);
        Task_Destroy(task);
        break;
    }
}

// ---------------------------------------------------------------- Vault door

// 0x080502FC
void Sub_080502FC(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct VaultDoor *door = ENEMY_WORK(enemy, VaultDoor);

    enemy->direction = spawn->param;
    door->kind = spawn->param >> 8;
    Sub_08012C08(&enemy->body, &enemy->pos, 32, 16);
    VAULT_SYNC_RECTS(enemy);
    if (Sub_0804E2A0(enemy->gs) == TRUE)
        ENEMY_ANIM(enemy) = 2;
    else
        ENEMY_ANIM(enemy) = 0;
    Sub_08050480(enemy, door);
    Sub_080504FC(enemy, door, FALSE);
    Sub_0805059C(enemy, door);
}

// 0x08050364
void Sub_08050364(struct Enemy *enemy)
{
    struct VaultDoor *door = ENEMY_WORK(enemy, VaultDoor);

    if (ENEMY_ANIM(enemy) == 0 && Sub_0804E2A0(enemy->gs) == TRUE)
    {
        enemy->unk72[7]++;
        if (((door->kind == 0 || door->kind == 2) && enemy->unk72[7] > 60)
         || ((door->kind == 1 || door->kind == 3) && enemy->unk72[7] > 80))
        {
            ENEMY_ANIM(enemy) = 1;
            SpriteAnim_Start(door->front, 0, 0);
            SpriteAnim_Start(door->back, 0, 0);
            if (door->kind <= 1)
                Sub_08029E54(129);
        }
    }
    if (door->kind <= 1 && ENEMY_ANIM(enemy) == 1 && door->front->anim.event == ANIM_EVENT_END)
    {
        ENEMY_ANIM(enemy) = 2;
        Sub_08029E54(29);
    }
    Sub_080504FC(enemy, door, FALSE);
    Sub_0805059C(enemy, door);
}

// 0x0805040C
void Sub_0805040C(struct Enemy *enemy)
{
    Sub_080504E4(enemy, ENEMY_WORK(enemy, VaultDoor));
}

// 0x0805041C
void Sub_0805041C(struct Enemy *enemy)
{
    struct VaultDoor *door = ENEMY_WORK(enemy, VaultDoor);

    Sub_0801BF48(&door->savedAnims[0], door->front);
    Sub_0801BF48(&door->savedAnims[1], door->back);
    Sub_080504E4(enemy, door);
}

// 0x08050444
void Sub_08050444(struct Enemy *enemy)
{
    struct VaultDoor *door = ENEMY_WORK(enemy, VaultDoor);

    Sub_08050480(enemy, door);
    Sub_0801BF58(&door->savedAnims[0], door->front);
    Sub_0801BF58(&door->savedAnims[1], door->back);
    Sub_080504FC(enemy, door, TRUE);
    Sub_0805059C(enemy, door);
}

// 0x08050480
void Sub_08050480(struct Enemy *enemy, struct VaultDoor *door)
{
    door->front = Sub_0801B3A8(enemy, 2, 181);
    door->back = Sub_0801B3A8(enemy, 2, 181);
    if (enemy->direction == 3)
    {
        door->front->x = enemy->pos.x - 32;
        door->front->y = enemy->pos.y;
        door->back->x = enemy->pos.x + 32;
        door->back->y = enemy->pos.y;
    }
    else
    {
        door->front->x = enemy->pos.x + 32;
        door->front->y = enemy->pos.y;
        door->back->x = enemy->pos.x - 32;
        door->back->y = enemy->pos.y;
    }
}

// 0x080504E4
void Sub_080504E4(struct Enemy *enemy, struct VaultDoor *door)
{
    Sub_0801B064(door->front);
    Sub_0801B064(door->back);
}

// 0x080504FC
void Sub_080504FC(struct Enemy *enemy, struct VaultDoor *door, u32 redraw)
{
    if (!redraw)
    {
        if (door->front->anim.event == ANIM_EVENT_END)
            return;
        SpriteAnim_Update(door->front, gUnk_082F4468[ENEMY_ANIM(enemy)]);
        SpriteAnim_Update(door->back, gUnk_082F4474[ENEMY_ANIM(enemy)]);
    }
    else
    {
        SpriteAnim_ApplyFrame(door->front, gUnk_082F4468[ENEMY_ANIM(enemy)]);
        SpriteAnim_ApplyFrame(door->back, gUnk_082F4474[ENEMY_ANIM(enemy)]);
    }
    if (enemy->direction == 2)
    {
        door->front->oam.bits.matrixNum = 8;
        door->back->oam.bits.matrixNum = 8;
    }
}

// 0x0805059C
void Sub_0805059C(struct Enemy *enemy, struct VaultDoor *door)
{
    Sub_0801AEF0(enemy, door->front);
    door->back->hidden = door->front->hidden;
}

// ---------------------------------------------------------------- Dialogue trigger

// 0x080505B4
void Sub_080505B4(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 32);
    VAULT_SYNC_RECTS(enemy);
    if (GameFlag_Get(enemy->gs, gUnk_082EE9E4[(u8)enemy->param]) == TRUE)
        Sub_0801B1C4(enemy);
}

// 0x080505F4
void Sub_080505F4(struct Enemy *enemy)
{
    struct MapOffset player;

    if (GameFlag_Get(enemy->gs, gUnk_082EE9E4[(u8)enemy->param]) == TRUE)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    Sub_0801174C(enemy->gs, &player.x, &player.y);
    switch (ENEMY_PHASE(enemy))
    {
    case 0:
        if (Sub_08012D40(&enemy->body, &player) == TRUE)
        {
            Sub_08010E20(enemy->gs);
            Sub_08017780(enemy->gs);
            Sub_0802FF64(enemy->gs, 0);
            if (!Sub_0802F478(enemy->gs))
                Sub_080323AC(enemy->gs, 0, 0);
            ENEMY_PHASE(enemy)++;
        }
        break;
    case 1:
        if (Sub_0802F478(enemy->gs) == TRUE)
            ENEMY_PHASE(enemy)++;
        break;
    case 2:
        if (++ENEMY_TIMER(enemy) > 30)
        {
            ENEMY_TIMER(enemy) = 0;
            ENEMY_PHASE(enemy)++;
        }
        break;
    case 3:
        Sub_0806B810(enemy->gs, gUnk_082F4480[(u8)enemy->param]);
        ENEMY_PHASE(enemy)++;
        break;
    case 4:
        if (Sub_0806B850() == 0)
        {
            Sub_08010E10(enemy->gs);
            GameState_SetLockFlags(enemy->gs, 1);
            ENEMY_PHASE(enemy)++;
        }
        break;
    case 5:
        if (enemy->param & 0x100)
            Sub_0802140C(enemy->gs, 7);
        else
            Sub_0802140C(enemy->gs, 6);
        ENEMY_PHASE(enemy)++;
        break;
    case 6:
        if (enemy->param & 0x100)
            Sub_0803044C(enemy->gs, 3, 0);
        else
            Sub_0803044C(enemy->gs, -3, 0);
        if (++ENEMY_WAIT(enemy) > 6)
            ENEMY_PHASE(enemy)++;
        break;
    default:
        if (enemy->param & 0x100)
            Sub_0801199C(enemy->gs, 3);
        else
            Sub_0801199C(enemy->gs, 2);
        GameState_ClearLockFlags(enemy->gs, 1);
        ENEMY_WAIT(enemy) = 0;
        ENEMY_PHASE(enemy) = 0;
        break;
    }
}
