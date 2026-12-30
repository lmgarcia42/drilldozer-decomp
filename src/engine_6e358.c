#include "engine_6e358.h"

#define ELEVATOR_BOTTOM       0x765C
#define ELEVATOR_SPEED_STEP   15
#define ELEVATOR_SPEED_FRONT  300
#define ELEVATOR_SPEED_BACK   240
#define ELEVATOR_SIGN_SIZE    300

#define ELEVATOR_TILE_COUNT   12

#define ARROW_TILE            0x119
#define ARROW_TILE_COUNT      16
#define PUFF_TILE             0x129
#define PUFF_TILE_COUNT       16

#define ENEMY_TYPE_SWITCH_FRONT 253

#define CpuFill32(value, dest, size)                                                                \
{                                                                                                   \
    vu32 tmp = (value);                                                                             \
    CpuSet((void *)&tmp, dest, CPU_SET_32BIT | CPU_SET_SRC_FIXED | ((size) / 4 & 0x1FFFFF));        \
}

struct PlatformRider;

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void Sub_0800E2A8(struct GameState *gs, const struct MapOffset *pos);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern bool32 Sub_08010B00(struct MapOffset *out);
extern bool32 Sub_08010BE0(void);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern u32 Sub_08011A50(struct GameState *gs, u32 flags);
extern s32 Sub_080175B8(struct GameState *gs);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern u8 Sub_08019B88(void);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_0802E7C4(struct GameState *gs, struct MapOffset *out);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern s32 Sub_080304C8(struct GameState *gs);
extern struct PlatformRider *Sub_080305C0(struct GameState *gs);
extern s32 Sub_080305D0(struct GameState *gs);
extern struct Enemy *Sub_080560D8(struct PlatformRider *rider);
extern void Sub_0805689C(struct GameState *gs, struct MapRect *out);
extern void Sub_08073EB0(s32 arg0);
extern s32 Sub_08073F30(struct GameState *gs, s32 arg1, s32 arg2, void (*callback)(struct Enemy *enemy), struct Enemy *enemy);

// ---------------------------------------------------------------- Elevator

// 0x0806E358
void Sub_0806E358(struct ElevatorRide *ride)
{
    u32 size = ELEVATOR_TILE_COUNT * 32;

    ride->tileNum = Sub_080065D0(0x19C, 0x3FF, size / 32);
    Sprite_QueueTileCopy(gUnk_0833FF84, OBJ_TILE_ADDR(ride->tileNum), size);
    Sub_08018E94(gUnk_0814D368, 0x1E0, 32);

    ride->floorSprite = (struct SpriteObj *)Sprite_Alloc(96, 56, 0);
    ride->floorSprite->oam.bits.shape = 0;
    ride->floorSprite->oam.bits.size = 1;
    ride->floorSprite->oam.bits.paletteNum = 14;
    ride->floorSprite->oam.bits.priority = 0;
    SET_TILE(ride->floorSprite, ride->tileNum);
    SpriteAnim_Start(ride->floorSprite, 0, 0);
    SpriteAnim_Update(ride->floorSprite, gUnk_08340134[2]);

    ride->arrowSprite = (struct SpriteObj *)Sprite_Alloc(80, 56, 0);
    ride->arrowSprite->oam.bits.shape = 0;
    ride->arrowSprite->oam.bits.size = 1;
    ride->arrowSprite->oam.bits.paletteNum = 14;
    ride->arrowSprite->oam.bits.priority = 0;
    SET_TILE(ride->arrowSprite, ride->tileNum);
    SpriteAnim_Start(ride->arrowSprite, 0, 0);
    ride->arrowSprite->hidden = 1;
    if (ride->down == 1)
    {
        ride->floorSprite->x = 128;
        ride->arrowSprite->x = 144;
        SpriteAnim_Update(ride->arrowSprite, gUnk_08340134[1]);
    }
    else
    {
        SpriteAnim_Update(ride->arrowSprite, gUnk_08340134[0]);
    }
}

// 0x0806E4A4
void Sub_0806E4A4(struct Task *task, struct ElevatorRide *ride)
{
    gUnk_08340140[ride->state](task, ride);
}

// 0x0806E4BC
s32 Sub_0806E4BC(struct Task *task, struct ElevatorRide *ride)
{
    switch (ride->step)
    {
    case 0:
        if (Sub_08019B88() == 0)
            break;
        ride->step++;
        break;
    case 10:
        Sub_0806E358(ride);
        ride->step++;
        break;
    case 11:
        Sub_0806E7F4(ride, ELEVATOR_STATE_START);
        break;
    default:
        ride->step++;
        break;
    }
    return 0;
}

// 0x0806E500
s32 Sub_0806E500(struct Task *task, struct ElevatorRide *ride)
{
    switch (ride->step)
    {
    case 0:
        if (Sub_0806E93C(ride) == TRUE)
        {
            Sub_0802FF64(ride->gs, 0);
            GameState_SetLockFlags(ride->gs, 1);
            if (Sub_080304C8(ride->gs) == 2)
                Sub_0802140C(ride->gs, 0);
            else
                Sub_0802140C(ride->gs, 1);
            ride->step++;
        }
        break;
    case 1:
        if (Sub_0806E77C(task, ride) == TRUE)
            ride->step++;
        break;
    case 2:
        Sub_08029E54(0x11A);
        ride->arrowSprite->hidden = 0;
        Sub_0806E7F4(ride, ELEVATOR_STATE_MOVE);
        break;
    }
    return 0;
}

// 0x0806E584
s32 Sub_0806E584(struct Task *task, struct ElevatorRide *ride)
{
    switch (ride->step)
    {
    case 0:
        Sub_0806E800(ride);
        Sub_0806E8CC(ride);
        if (!ride->down)
        {
            if (ride->frontSpeed == 0 && ride->signPassed == 1)
            {
                ride->step++;
                ride->signPassed = 0;
            }
            else if (Sub_0806E8A8(ride->frontPos, 30000, 30000 + ELEVATOR_SIGN_SIZE) == TRUE)
            {
                ride->floorSprite->x = 128;
                if (!ride->signPassed)
                {
                    ride->signPassed = 1;
                    ride->frontPos++;
                }
            }
            else if (Sub_0806E8A8(ride->frontPos, 15750, 15750 + ELEVATOR_SIGN_SIZE) == TRUE)
            {
                ride->braking = 1;
                ride->signPassed = 0;
                ride->frontPos++;
            }
            else if (Sub_0806E8A8(ride->frontPos, 15000, 15000 + ELEVATOR_SIGN_SIZE) == TRUE)
            {
                ride->floorSprite->x = 112;
                if (!ride->signPassed)
                {
                    ride->signPassed = 1;
                    ride->frontPos++;
                }
            }
        }
        else
        {
            if (ride->frontSpeed == 0 && ride->signPassed == 1)
            {
                ride->step++;
                ride->signPassed = 0;
            }
            else if (Sub_0806E8A8(ride->frontPos, 0, ELEVATOR_SIGN_SIZE) == TRUE)
            {
                ride->floorSprite->x = 96;
                if (!ride->signPassed)
                    ride->signPassed = 1;
            }
            else if (Sub_0806E8A8(ride->frontPos, 14250, 14250 + ELEVATOR_SIGN_SIZE) == TRUE)
            {
                ride->braking = 1;
                ride->signPassed = 0;
            }
            else if (Sub_0806E8A8(ride->frontPos, 15000, 15000 + ELEVATOR_SIGN_SIZE) == TRUE)
            {
                ride->floorSprite->x = 112;
                if (!ride->signPassed)
                    ride->signPassed = 1;
            }
        }
        break;
    case 15:
        Sub_08029E54(156);
        Sub_0806E7F4(ride, ELEVATOR_STATE_ARRIVE);
        break;
    default:
        ride->step++;
        break;
    }
    return 1;
}

// 0x0806E6C8
s32 Sub_0806E6C8(struct Task *task, struct ElevatorRide *ride)
{
    switch (ride->step)
    {
    case 0:
        ride->arrowSprite->hidden = 1;
        if (Sub_0806E77C(task, ride) == TRUE)
        {
            ride->timer = 0;
            ride->step++;
        }
        break;
    case 1:
        if (++ride->timer > 15)
        {
            ride->timer = 0;
            ride->step++;
        }
        break;
    case 2:
        ride->step = 3;
        break;
    default:
        Sub_0806E7F4(ride, ELEVATOR_STATE_LEAVE);
        break;
    }
    return 0;
}

// 0x0806E72C
s32 Sub_0806E72C(struct Task *task, struct ElevatorRide *ride)
{
    CLEAR_SPRITE(ride->floorSprite);
    CLEAR_SPRITE(ride->arrowSprite);
    Sub_080066B8(ride->tileNum, ELEVATOR_TILE_COUNT);
    Sub_08011A20(ride->gs, 1);
    Sub_0800B380(ride->gs, 0);
    GameState_ClearLockFlags(ride->gs, 1);
    Game_EnterDoor(ride->gs, 0);
    Free(ride);
    Task_Destroy(task);
    return 0;
}

// 0x0806E77C
// Shakes the screen once; TRUE when done
bool32 Sub_0806E77C(struct Task *task, struct ElevatorRide *ride)
{
    struct MapOffset shake;

    switch (ride->timer)
    {
    case 0:
        ride->timer = 1;
        break;
    case 1:
        Sub_08010A64(1, 0, 2, 0);
        ride->timer++;
        break;
    case 2:
        if (!Sub_08010BE0())
        {
            Sub_08029E54(0x121);
            ride->timer++;
        }
        Sub_08010B00(&shake);
        ride->floorSprite->offsetY = -shake.y;
        ride->arrowSprite->offsetY = -shake.y;
        break;
    default:
        return TRUE;
    }
    return FALSE;
}

// 0x0806E7F4
void Sub_0806E7F4(struct ElevatorRide *ride, s32 state)
{
    ride->state = state;
    ride->step = 0;
    ride->timer = 0;
}

// 0x0806E800
void Sub_0806E800(struct ElevatorRide *ride)
{
    if (!ride->braking)
    {
        if (++ride->frontTimer > 4)
        {
            ride->frontTimer = 0;
            ride->frontSpeed += ELEVATOR_SPEED_STEP;
            if (ride->frontSpeed > ELEVATOR_SPEED_FRONT)
                ride->frontSpeed = ELEVATOR_SPEED_FRONT;
        }
        if (++ride->backTimer > 7)
        {
            ride->backTimer = 0;
            ride->backSpeed += ELEVATOR_SPEED_STEP;
            if (ride->backSpeed > ELEVATOR_SPEED_BACK)
                ride->backSpeed = ELEVATOR_SPEED_BACK;
        }
    }
    else
    {
        if (++ride->frontTimer > 4)
        {
            ride->frontTimer = 0;
            if (ride->frontSpeed > 0)
                ride->frontSpeed -= ELEVATOR_SPEED_STEP;
            else
                ride->frontSpeed = 0;
        }
        if (++ride->backTimer > 7)
        {
            ride->backTimer = 0;
            if (ride->backSpeed > 0)
                ride->backSpeed -= ELEVATOR_SPEED_STEP;
            else
                ride->backSpeed = 0;
        }
    }
}

// 0x0806E8A8
bool32 Sub_0806E8A8(s16 value, s16 min, s16 max)
{
    if (value >= min && value <= max)
        return TRUE;
    return FALSE;
}

// 0x0806E8CC
void Sub_0806E8CC(struct ElevatorRide *ride)
{
    if (!ride->down)
    {
        ride->frontPos += ride->frontSpeed;
        ride->backPos += ride->backSpeed;
        Bg_ChangeY(0, -(ride->frontPos << 4), 0);
        Bg_ChangeY(3, -(ride->backPos << 4), 0);
    }
    else
    {
        ride->frontPos -= ride->frontSpeed;
        ride->backPos -= ride->backSpeed;
        Bg_ChangeY(0, -(ride->frontPos << 4), 0);
        Bg_ChangeY(3, -(ride->backPos << 4), 0);
    }
}

// 0x0806E93C
bool32 Sub_0806E93C(struct ElevatorRide *ride)
{
    if (GameState_IsPlaying(ride->gs) == TRUE)
        return TRUE;
    return FALSE;
}

// 0x0806E954
void Sub_0806E954(struct GameState *gs, u8 down)
{
    struct ElevatorRide *ride = AllocZeroed(sizeof(struct ElevatorRide));
    struct MapOffset pos;

    ride->gs = gs;
    ride->state = ELEVATOR_STATE_INIT;
    ride->step = 0;
    ride->timer = 0;
    Bg_ChangeY(0, 0, 0);
    Bg_ChangeX(0, 0, 0);
    Bg_ChangeY(3, 0, 0);
    Bg_ChangeX(3, 0, 0);
    Bg_ChangeY(1, 0, 0);
    Bg_ChangeX(1, 0, 0);
    ride->braking = 0;
    ride->down = down;
    if (down == 1)
    {
        ride->frontPos = ELEVATOR_BOTTOM;
        ride->backPos = ELEVATOR_BOTTOM;
    }
    Sub_0800B380(ride->gs, 1);
    Sub_08010E20(ride->gs);
    Bg_LoadTiles(0, gUnk_0833F784, 0x800, 0);
    Bg_LoadTilemap(0, gUnk_0833EF84, 0x800, 0);
    Bg_LoadTilemap(3, gUnk_0833E784, 0x800, 0);
    Bg_ShowAndSync(0);
    Bg_ShowAndSync(3);
    Task_Create((TaskFunc)Sub_0806E4A4, ride, 0x5808);
    pos.x = 0;
    pos.y = 8;
    Sub_0800E2A8(gs, &pos);
    Sub_08073EB0(0);
    Bg_ChangeY(0, -(ride->frontPos << 4), 0);
    Bg_ChangeY(3, -(ride->backPos << 4), 0);
}

// ---------------------------------------------------------------- Drill arrow

// 0x0806EA58
void Sub_0806EA58(void)
{
    gUnk_02036074 = AllocZeroed(sizeof(struct DrillArrow));
}

// 0x0806EA70
void Sub_0806EA70(void)
{
    struct DrillArrow *arrow = gUnk_02036074;

    arrow->savedX = arrow->sprite->x;
    arrow->savedY = arrow->sprite->y;
    arrow->hidden = arrow->sprite->hidden;
    SpriteAnim_SaveState(arrow->sprite, &arrow->savedAnim);
    Sub_080066B8(ARROW_TILE, ARROW_TILE_COUNT);
    CLEAR_SPRITE(arrow->sprite);
}

// 0x0806EAB8
void Sub_0806EAB8(void)
{
    struct DrillArrow *arrow = gUnk_02036074;

    Sub_0806ECB8(arrow);
    SpriteAnim_RestoreState(arrow->sprite, &arrow->savedAnim);
    SpriteAnim_ApplyFrame(arrow->sprite, gUnk_083411EC[arrow->direction]);
    arrow->sprite->x = arrow->savedX;
    arrow->sprite->y = arrow->savedY;
    arrow->sprite->hidden = arrow->hidden;
}

// 0x0806EB04
void Sub_0806EB04(struct GameState *gs)
{
    struct DrillArrow *arrow = gUnk_02036074;

    arrow->gs = gs;
    Sub_0806ECB8(arrow);
    arrow->task = Task_Create((TaskFunc)Sub_0806EB68, arrow, 0x3003);
}

// 0x0806EB30
void Sub_0806EB30(void)
{
    struct DrillArrow *arrow = gUnk_02036074;

    if (arrow != NULL)
    {
        Sub_080066B8(ARROW_TILE, ARROW_TILE_COUNT);
        CLEAR_SPRITE(arrow->sprite);
        Task_Destroy(arrow->task);
        Free(gUnk_02036074);
        gUnk_02036074 = NULL;
    }
}

// 0x0806EB68
void Sub_0806EB68(struct Task *task, struct DrillArrow *arrow)
{
    struct MapOffset pos;
    s32 drillState;
    s32 direction;
    u8 index;

    if (GameState_AreTasksStopped(arrow->gs) == TRUE)
        return;
    if (Sub_0800B234(arrow->gs, 4) == TRUE)
        return;
    drillState = Sub_080305D0(arrow->gs);
    if (drillState == 2)
    {
        arrow->drillState = drillState;
        arrow->sprite->hidden = 1;
        arrow->blocked = 0;
        arrow->active = 0;
        return;
    }
    if (arrow->blocked)
        return;
    if (!arrow->active)
    {
        if (!Sub_0806ED4C(arrow))
        {
            arrow->blocked = 1;
            return;
        }
        arrow->step = 0;
    }
    arrow->drillState = drillState;
    arrow->active = 1;
    arrow->sprite->hidden = 0;
    switch (arrow->step)
    {
    case 0:
        direction = Sub_080175B8(arrow->gs);
        Sub_0802E7C4(arrow->gs, &pos);
        Sub_0806ED00(arrow->gs, direction, &pos);
        arrow->sprite->x = pos.x;
        arrow->sprite->y = pos.y;
        switch (direction)
        {
        case 0:
            index = 0;
            break;
        case 1:
            index = 1;
            break;
        case 2:
            index = 2;
            break;
        default:
            index = 3;
            break;
        }
        SpriteAnim_Start(arrow->sprite, 0, 0);
        SpriteAnim_Update(arrow->sprite, gUnk_083411EC[index]);
        arrow->direction = index;
        arrow->step++;
        break;
    case 1:
        direction = Sub_080175B8(arrow->gs);
        Sub_0802E7C4(arrow->gs, &pos);
        Sub_0806ED00(arrow->gs, direction, &pos);
        arrow->sprite->x = pos.x;
        arrow->sprite->y = pos.y;
        index = arrow->direction;
        SpriteAnim_Update(arrow->sprite, gUnk_083411EC[index]);
        break;
    }
}

// 0x0806ECB8
void Sub_0806ECB8(struct DrillArrow *arrow)
{
    arrow->sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_08340154, 0, 0, 50);
    arrow->sprite->useCamera = 1;
    arrow->sprite->hidden = 1;
    Sprite_AllocTiles((struct Sprite *)arrow->sprite, gUnk_0834115C, ARROW_TILE_COUNT, ARROW_TILE, ARROW_TILE_COUNT);
    SpriteAnim_Start(arrow->sprite, 0, 0);
}

// 0x0806ED00
void Sub_0806ED00(struct GameState *gs, s32 direction, struct MapOffset *out)
{
    struct MapRect rect;

    Sub_0805689C(gs, &rect);
    switch (direction)
    {
    case 0:
        out->y = rect.bottom - 8;
        break;
    case 1:
        out->y = rect.top + 8;
        break;
    case 2:
        out->x = rect.right - 8;
        break;
    default:
        out->x = rect.left + 8;
        break;
    }
}

// 0x0806ED4C
bool32 Sub_0806ED4C(struct DrillArrow *arrow)
{
    struct Enemy *enemy = Sub_080560D8(Sub_080305C0(arrow->gs));
    u32 i;

    if (enemy != NULL)
    {
        for (i = 0; i < ARRAY_COUNT(gUnk_08340158); i++)
        {
            if (enemy->typeId == gUnk_08340158[i])
                return FALSE;
        }
    }
    return TRUE;
}

// ---------------------------------------------------------------- Wall switch

// 0x0806ED80
bool32 Sub_0806ED80(struct Enemy *enemy, struct WallSwitch *sw)
{
    return gUnk_083411FC[sw->state](enemy, sw);
}

// 0x0806ED98
bool32 Sub_0806ED98(struct Enemy *enemy, struct WallSwitch *sw)
{
    if (sw->pressed)
    {
        sw->state = 1;
        Sub_0802140C(enemy->gs, sw->playerAnim);
    }
    return TRUE;
}

// 0x0806EDB4
bool32 Sub_0806EDB4(struct Enemy *enemy, struct WallSwitch *sw)
{
    bool32 done;

    if (sw->unk01 == 0)
        done = Sub_0806EE64(enemy, sw);
    else
        done = Sub_0806EE64(enemy, sw);
    if (sw->sprite->anim.index == 1 && sw->sprite->anim.timer == 1)
    {
        GameFlag_Set(enemy->gs, sw->flag);
        Sub_08029E54(0x11B);
    }
    if (done == TRUE)
    {
        sw->isOn = 1;
        sw->state = 2;
        GameState_ClearLockFlags(enemy->gs, 1);
    }
    return TRUE;
}

// 0x0806EE10
bool32 Sub_0806EE10(struct Enemy *enemy, struct WallSwitch *sw)
{
    SpriteAnim_Update(sw->sprite, gUnk_08341A9C[4]);
    if (sw->sprite->anim.event == ANIM_EVENT_END)
    {
        SpriteAnim_Start(sw->sprite, 0, 0);
        sw->state = 3;
        Sub_08010A64(1, 0, 1, 0);
    }
    return TRUE;
}

// 0x0806EE4C
bool32 Sub_0806EE4C(struct Enemy *enemy, struct WallSwitch *sw)
{
    GameFlag_Set(enemy->gs, sw->flag);
    sw->state = 0;
    sw->pressed = FALSE;
    return FALSE;
}

// 0x0806EE64
bool32 Sub_0806EE64(struct Enemy *enemy, struct WallSwitch *sw)
{
    if (sw->isOn)
        SpriteAnim_Update(sw->sprite, gUnk_08341A9C[3]);
    else
        SpriteAnim_Update(sw->sprite, gUnk_08341A9C[2]);
    if (sw->sprite->anim.event == ANIM_EVENT_END)
    {
        SpriteAnim_Start(sw->sprite, 0, 0);
        return TRUE;
    }
    return FALSE;
}

// 0x0806EEB0
void Sub_0806EEB0(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct WallSwitch *sw = ENEMY_WORK(enemy, WallSwitch);

    Sub_08012C08(&enemy->body, &enemy->pos, 6, 6);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 13, 16);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 13, 16);
    sw->state = 0;
    sw->pressed = FALSE;
    sw->unk01 = 0;
    sw->flag = spawn->param;
    sw->isOn = GameFlag_Get(enemy->gs, sw->flag);
    Sub_0801AED0(enemy, 6);
    sw->sprite = Sub_0801AF20(enemy, 10);
    sw->sprite->offsetY = -2;
    if (enemy->typeId == ENEMY_TYPE_SWITCH_FRONT)
        sw->sprite->oam.bits.priority = 1;
    else
        sw->sprite->oam.bits.priority = 3;
    SpriteAnim_Start(sw->sprite, 0, 0);
    if (sw->isOn)
        SpriteAnim_ApplyFrame(sw->sprite, gUnk_08341A9C[1]);
    else
        SpriteAnim_ApplyFrame(sw->sprite, gUnk_08341A9C[0]);
    Sub_0801AEF0(enemy, sw->sprite);
}

// 0x0806EF78
void Sub_0806EF78(struct Enemy *enemy)
{
    struct WallSwitch *sw = ENEMY_WORK(enemy, WallSwitch);

    if (Sub_0806ED80(enemy, sw))
        Sub_0801AEF0(enemy, sw->sprite);
}

// 0x0806EF98
void Sub_0806EF98(struct Enemy *enemy)
{
    struct WallSwitch *sw = ENEMY_WORK(enemy, WallSwitch);

    Sub_0801B064(sw->sprite);
}

// 0x0806EFA8
u32 Sub_0806EFA8(struct Enemy *enemy)
{
    struct WallSwitch *sw = ENEMY_WORK(enemy, WallSwitch);
    struct MapOffset pos;

    if (sw->pressed != TRUE)
    {
        Sub_080117BC(enemy->gs, &pos);
        Sub_080304C8(enemy->gs);
        if (pos.x < enemy->pos.x)
            sw->playerAnim = 79;
        else
            sw->playerAnim = 78;
        if (Sub_08011A50(enemy->gs, 1) == 0)
            Sub_08073F30(enemy->gs, 2, 1, Sub_0806F004, enemy);
    }
    return 0;
}

// 0x0806F004
void Sub_0806F004(struct Enemy *enemy)
{
    struct WallSwitch *sw = ENEMY_WORK(enemy, WallSwitch);

    sw->pressed = TRUE;
    Sub_08017780(enemy->gs);
    Sub_08017C24(enemy->gs, 3);
    Sub_08017C24(enemy->gs, 0);
    Sub_0802FF64(enemy->gs, 0);
    GameState_InitLockFlags(enemy->gs, 1);
}

// 0x0806F03C
void Sub_0806F03C(struct Enemy *enemy)
{
    struct WallSwitch *sw = ENEMY_WORK(enemy, WallSwitch);

    Sub_0801BF48(&sw->savedAnim, sw->sprite);
    Sub_0801B064(sw->sprite);
}

// 0x0806F058
void Sub_0806F058(struct Enemy *enemy)
{
    struct WallSwitch *sw = ENEMY_WORK(enemy, WallSwitch);

    sw->sprite = Sub_0801AF20(enemy, 10);
    if (enemy->typeId == ENEMY_TYPE_SWITCH_FRONT)
        sw->sprite->oam.bits.priority = 1;
    else
        sw->sprite->oam.bits.priority = 3;
    sw->isOn = GameFlag_Get(enemy->gs, sw->flag);
    Sub_0801BF58(&sw->savedAnim, sw->sprite);
    if (sw->isOn)
        SpriteAnim_ApplyFrame(sw->sprite, gUnk_08341A9C[1]);
    else
        SpriteAnim_ApplyFrame(sw->sprite, gUnk_08341A9C[0]);
    if (sw->state == 2)
        SpriteAnim_ApplyFrame(sw->sprite, gUnk_08341A9C[4]);
    Sub_0801AEF0(enemy, sw->sprite);
}

// ---------------------------------------------------------------- Dust puffs

// 0x0806F0E4
void Sub_0806F0E4(struct GameState *gs, s16 x, s16 y)
{
    struct PuffPool *pool = gUnk_02036078;
    struct Puff *puff = &pool->puffs[pool->next];

    if (puff->sprite != NULL)
        Sub_0806F1A4(puff);
    puff->gs = gs;
    puff->sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_08341CB0, x, y, 0);
    puff->sprite->useCamera = 1;
    SET_TILE(puff->sprite, PUFF_TILE);
    SpriteAnim_Start(puff->sprite, 0, 0);
    SpriteAnim_ApplyFrame(puff->sprite, gUnk_08341CD4);
    if (++pool->next >= PUFF_COUNT)
        pool->next = 0;
    puff->task = Task_Create((TaskFunc)Sub_0806F1E0, puff, 0x5806);
}

// 0x0806F180
void Sub_0806F180(struct Puff *puff)
{
    if (puff->sprite->anim.event == ANIM_EVENT_END)
        Sub_0806F1A4(puff);
    else
        SpriteAnim_Update(puff->sprite, gUnk_08341CD4);
}

// 0x0806F1A4
void Sub_0806F1A4(struct Puff *puff)
{
    if (puff->sprite != NULL)
    {
        CLEAR_SPRITE(puff->sprite);
        puff->sprite = NULL;
    }
    if (puff->task != NULL)
    {
        Task_Destroy(puff->task);
        puff->task = NULL;
    }
    CpuFill32(0, puff, sizeof(struct Puff));
}

// 0x0806F1E0
void Sub_0806F1E0(struct Task *task, struct Puff *puff)
{
    if (GameState_AreTasksStopped(puff->gs) == TRUE)
        return;
    if (Sub_0800B234(puff->gs, 4) == TRUE)
        return;
    Sub_0806F180(puff);
}

// 0x0806F208
void Sub_0806F208(void)
{
    gUnk_02036078 = AllocZeroed(sizeof(struct PuffPool));
}

// 0x0806F220
void Sub_0806F220(void)
{
    struct PuffPool *pool = gUnk_02036078;
    s32 i;

    if (pool != NULL)
    {
        for (i = 0; i < PUFF_COUNT; i++)
            Sub_0806F1A4(&pool->puffs[i]);
        Sub_080066B8(PUFF_TILE, PUFF_TILE_COUNT);
        Free(gUnk_02036078);
        gUnk_02036078 = NULL;
    }
}

// 0x0806F260
void Sub_0806F260(void)
{
    u16 tileNum = Sub_080065D0(PUFF_TILE, PUFF_TILE_COUNT, PUFF_TILE_COUNT);

    Dma_RequestCopy(gUnk_08341AB0, OBJ_TILE_ADDR(tileNum), 0x200, 0);
}

// 0x0806F298
void Sub_0806F298(struct GameState *gs, s16 x, s16 y)
{
    Sub_0806F0E4(gs, x, y);
}

// 0x0806F2AC
void Sub_0806F2AC(void)
{
    struct PuffPool *pool = gUnk_02036078;
    s32 i;

    for (i = 0; i < PUFF_COUNT; i++)
    {
        pool->puffs[i].savedX = pool->puffs[i].sprite->x;
        pool->puffs[i].savedY = pool->puffs[i].sprite->y;
        pool->puffs[i].savedTileNum = pool->puffs[i].sprite->tileNum;
        if (pool->puffs[i].sprite != NULL)
            CLEAR_SPRITE(pool->puffs[i].sprite);
    }
    Sub_080066B8(PUFF_TILE, PUFF_TILE_COUNT);
}

// 0x0806F2FC
void Sub_0806F2FC(void)
{
    struct PuffPool *pool = gUnk_02036078;
    s32 i;

    for (i = 0; i < PUFF_COUNT; i++)
    {
        if (pool->puffs[i].sprite != NULL)
        {
            pool->puffs[i].sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_08341CB0, pool->puffs[i].savedX, pool->puffs[i].savedY, 0);
            pool->puffs[i].sprite->useCamera = 1;
            pool->puffs[i].sprite->hidden = 1;
            SET_TILE(pool->puffs[i].sprite, pool->puffs[i].savedTileNum);
        }
    }
}
