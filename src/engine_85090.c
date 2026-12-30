#include "engine_85090.h"

#define SOUND_BOMB_DROP     0x1B
#define SOUND_BOMB_BOUNCE   0x4E
#define SOUND_BOMB_BEEP     0xCD
#define SOUND_BOMB_EXPLODE  0x122

extern bool32 GameFlag_Get(struct GameState *gs, s32 flag);
extern void Sub_08006BF4(struct SpriteObj *sprite, u32 arg1);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern s32 Sub_080175A8(struct GameState *gs);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_08019D3C(const u16 *colors, u16 offset, u32 size);
extern void Sub_0801CECC(struct Enemy *enemy);
extern bool32 Sub_0802F478(struct GameState *gs);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern bool32 Sub_08048490(struct GameState *gs, s32 amount, const struct MapRect *rect, s32 arg3);
extern void Sub_0804CEDC(struct GameState *gs, const struct MapOffset *pos, s32 kind, s32 delay);
extern void Sub_0804FF84(struct SpriteObj **sprites, u32 hidden);
extern void Sub_08050058(struct SpriteObj **sprites);
extern void Sub_0805007C(struct SpriteObj **sprites);
extern bool32 Sub_0806C470(struct GameState *gs, struct SpriteObj *sprite, u8 direction);
extern bool32 Sub_0806C4D4(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern bool32 Sub_0806C550(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern bool32 Sub_0806C5CC(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern bool32 Sub_0806C61C(struct SpriteObj *sprite, u8 direction, u32 applyOnly);
extern struct Entity *Sub_0807E46C(const struct EntityTemplate *template, s32 x, s32 y, u32 paletteNum, const void *arg);

// 0x08085090
void Sub_08085090(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct LiftSocket *socket = ENEMY_WORK(enemy, LiftSocket);
    s32 pos;

    socket->locked = enemy->param;
    if (socket->locked == 1 && GameFlag_Get(enemy->gs, 0x6B) == 1)
        socket->locked = 0;
    enemy->direction = 3;
    Sub_08012C08(&enemy->body, &enemy->pos, 15, 7);
    enemy->drillRect = enemy->hitRect = enemy->body;
    enemy->drillRect.top = enemy->pos.y - 4;
    enemy->drillRect.bottom = enemy->pos.y + 4;
    socket->sprite = Sub_0801AF20(enemy, 2);
    socket->sprite->priority = 0x7F;
    Sub_0806C4D4(socket->sprite, enemy->direction, 0);
    pos = 0;
    do
    {
        socket->lift = Sub_0801BC0C(&pos, ENEMY_TYPE_LIFT);
    } while (socket->lift->param >> 8 != enemy->param >> 8);
}

// 0x08085120
void Sub_08085120(struct Enemy *enemy)
{
    struct LiftSocket *socket = ENEMY_WORK(enemy, LiftSocket);
    struct Lift *lift = ENEMY_WORK(socket->lift, Lift);
    u32 state;

    lift->gear = LIFT_GEAR_NONE;
    lift->dir = 2;
    if (socket->unlockRequest == 1)
    {
        socket->unlockRequest = 0;
        socket->locked = 0;
    }
    state = gUnk_0839DE28[ENEMY_PHASE(enemy)](enemy, socket);
    if (state == SOCKET_STATE_REMOVE)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    if (state != SOCKET_STATE_KEEP)
        Sub_080854B0(enemy, socket, state);
    Sub_0801AEF0(enemy, socket->sprite);
    Sub_0801C010(enemy, (u32)&enemy->lastHitId);
    Sub_080854F4(enemy, socket);
}

// 0x08085194
u32 Sub_08085194(struct Enemy *enemy, struct DrillHit *hit)
{
    struct LiftSocket *socket = ENEMY_WORK(enemy, LiftSocket);

    if (socket->occupied == 1 || !Sub_0802F478(enemy->gs) || hit->direction != 3)
    {
        if (socket->occupied == 1)
            Sub_080117FC(enemy->gs, 8);
    }
    else
    {
        Sub_080854B0(enemy, socket, SOCKET_STATE_ENTER);
    }
    return 0;
}

// 0x080851DC
void Sub_080851DC(struct Enemy *enemy)
{
    struct LiftSocket *socket = ENEMY_WORK(enemy, LiftSocket);

    Sub_0801B064(socket->sprite);
    if (socket->sprites[0] != NULL)
        Sub_080854D4(enemy, socket);
}

// 0x08085200
void Sub_08085200(struct Enemy *enemy)
{
    struct LiftSocket *socket = ENEMY_WORK(enemy, LiftSocket);

    Sub_0801BF48(&socket->anim, socket->sprite);
    Sub_0801B064(socket->sprite);
    if (socket->sprites[0] != NULL)
    {
        socket->shown = TRUE;
        Sub_080854D4(enemy, socket);
    }
    else
    {
        socket->shown = FALSE;
    }
}

// 0x08085234
void Sub_08085234(struct Enemy *enemy)
{
    struct LiftSocket *socket = ENEMY_WORK(enemy, LiftSocket);

    socket->sprite = Sub_0801AF20(enemy, 2);
    socket->sprite->priority = 0x7F;
    if (socket->shown == TRUE)
        Sub_080854C4(enemy, socket);
    Sub_0801BF58(&socket->anim, socket->sprite);
    switch (ENEMY_PHASE(enemy))
    {
    default:
        SpriteAnim_Start(socket->sprite, 0, 0);
        Sub_0806C4D4(socket->sprite, enemy->direction, 0);
        break;
    case SOCKET_STATE_ENTER:
        Sub_0806C4D4(socket->sprite, enemy->direction, 1);
        break;
    case SOCKET_STATE_DRILL:
        if (!socket->turning)
            Sub_0806C5CC(socket->sprite, enemy->direction, 1);
        else
            Sub_0806C61C(socket->sprite, enemy->direction, 1);
        break;
    case SOCKET_STATE_EXIT:
        Sub_0806C550(socket->sprite, enemy->direction, 1);
        break;
    }
    Sub_0801AEF0(enemy, socket->sprite);
}

// 0x080852E8
u32 Sub_080852E8(struct Enemy *enemy, struct LiftSocket *socket)
{
    return SOCKET_STATE_KEEP;
}

// 0x080852EC
u32 Sub_080852EC(struct Enemy *enemy, struct LiftSocket *socket)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        socket->occupied = TRUE;
        Sub_0802FF64(enemy->gs, 0xD);
        SpriteAnim_Start(socket->sprite, 0, 0);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (Sub_0806C4D4(socket->sprite, enemy->direction, 0) == TRUE
            && Sub_0806C470(enemy->gs, socket->sprite, enemy->direction) == TRUE)
            ENEMY_STEP(enemy)++;
        break;
    case 2:
        if (!socket->locked)
            Sub_080854C4(enemy, socket);
        SpriteAnim_Start(socket->sprite, 0, 0);
        return SOCKET_STATE_DRILL;
    }
    return SOCKET_STATE_KEEP;
}

// 0x08085378
u32 Sub_08085378(struct Enemy *enemy, struct LiftSocket *socket)
{
    s32 gear;
    s32 dir;
    struct Lift *lift;

    if ((GameState_GetKeys(enemy->gs)->pressed & 2) && !socket->locked)
    {
        Sub_08010E20(enemy->gs);
        Sub_08017780(enemy->gs);
        return SOCKET_STATE_EXIT;
    }
    gear = Player_GetDrillGear(enemy->gs);
    dir = Sub_080175A8(enemy->gs);
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        SpriteAnim_Start(socket->sprite, 0, 0);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (gear == LIFT_GEAR_NONE)
        {
            SpriteAnim_Start(socket->sprite, 0, 0);
            Sub_0806C5CC(socket->sprite, enemy->direction, 0);
            socket->turning = FALSE;
        }
        else
        {
            Sub_0806C61C(socket->sprite, enemy->direction, 0);
            socket->turning = TRUE;
        }
        break;
    }
    lift = ENEMY_WORK(socket->lift, Lift);
    lift->gear = gear;
    lift->dir = dir;
    Sub_0801BFC0(enemy, (u32)&enemy->lastHitId, 1);
    return SOCKET_STATE_KEEP;
}

// 0x08085434
u32 Sub_08085434(struct Enemy *enemy, struct LiftSocket *socket)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        SpriteAnim_Start(socket->sprite, 0, 0);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (Sub_0806C550(socket->sprite, enemy->direction, 0) == TRUE)
            ENEMY_STEP(enemy)++;
        break;
    case 2:
        socket->occupied = FALSE;
        if (socket->sprites[0] != NULL)
            Sub_080854D4(enemy, socket);
        Sub_0802FF64(enemy->gs, 0);
        Sub_08010E10(enemy->gs);
        return SOCKET_STATE_IDLE;
    }
    return SOCKET_STATE_KEEP;
}

// 0x080854B0
void Sub_080854B0(struct Enemy *enemy, struct LiftSocket *socket, u32 state)
{
    ENEMY_PHASE(enemy) = state;
    ENEMY_STEP(enemy) = 0;
    ENEMY_COUNT2(enemy) = 0;
}

// 0x080854C4
void Sub_080854C4(struct Enemy *enemy, struct LiftSocket *socket)
{
    Sub_0804FF84(socket->sprites, 1);
}

// 0x080854D4
void Sub_080854D4(struct Enemy *enemy, struct LiftSocket *socket)
{
    s32 i;

    Sub_08050058(socket->sprites);
    for (i = 0; i < LIFT_SOCKET_SPRITE_COUNT; i++)
        socket->sprites[i] = NULL;
}

// 0x080854F4
void Sub_080854F4(struct Enemy *enemy, struct LiftSocket *socket)
{
    if (socket->sprites[0] != NULL)
        Sub_0805007C(socket->sprites);
}

// 0x08085508
void Sub_08085508(struct Enemy *enemy)
{
    struct Bomb *bomb = ENEMY_WORK(enemy, Bomb);

    bomb->scale = 0x100;
    Sub_08085B30(enemy, bomb);
    Sub_08085BE8(enemy, bomb, FALSE);
    Sub_08085E20(enemy, bomb);
}

// 0x08085538
void Sub_08085538(struct Enemy *enemy)
{
    struct Bomb *bomb = ENEMY_WORK(enemy, Bomb);
    u32 state;

    if (bomb->hit == 1)
    {
        bomb->hit = 0;
        Sub_08085ED8(enemy, 4);
    }
    state = gUnk_0839EBB4[ENEMY_PHASE(enemy)](enemy, bomb);
    if (state == BOMB_STATE_REMOVE)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    if (state != BOMB_STATE_KEEP)
        Sub_08085ED8(enemy, state);
    Sub_08085BE8(enemy, bomb, FALSE);
    Sub_08085E20(enemy, bomb);
}

// 0x080855A4
void Sub_080855A4(struct Enemy *enemy)
{
    Sub_08085BA0(enemy, ENEMY_WORK(enemy, Bomb));
}

// 0x080855B4
void Sub_080855B4(struct Enemy *enemy)
{
    struct Bomb *bomb = ENEMY_WORK(enemy, Bomb);

    Sub_0801BF68(&bomb->affine, bomb->body->oam.bits.matrixNum);
    Sub_08085BA0(enemy, bomb);
}

// 0x080855DC
void Sub_080855DC(struct Enemy *enemy)
{
    struct Bomb *bomb = ENEMY_WORK(enemy, Bomb);

    Sub_08085B30(enemy, bomb);
    Sub_08085BE8(enemy, bomb, TRUE);
    Sub_08085E20(enemy, bomb);
    Sub_0801BF7C(&bomb->affine, bomb->body->oam.bits.matrixNum);
}

// 0x08085614
u32 Sub_08085614(struct Enemy *enemy)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        ENEMY_STEP(enemy) = 1;
        // fallthrough
    case 1:
        enemy->fixedPos.y.fixed += 0x10000;
        enemy->pos.y = enemy->fixedPos.y.part.pixel;
        if (enemy->fixedPos.y.part.pixel >= enemy->parent->spawnPos.y - (s16)(ENEMY_COUNT2(enemy) + 0x68))
            return 1;
        break;
    }
    return BOMB_STATE_KEEP;
}

// 0x08085664
u32 Sub_08085664(struct Enemy *enemy, struct Bomb *bomb)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        enemy->fixedPos.y.fixed += 0x10000;
        if (++ENEMY_COUNT2(enemy) > 5)
        {
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 1:
        enemy->fixedPos.y.fixed += -0x10000;
        if (++ENEMY_COUNT2(enemy) > 5)
        {
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)--;
        }
        break;
    }
    enemy->pos.y = enemy->fixedPos.y.part.pixel;
    if (Sub_08012D78(&enemy->drillRect, &enemy->parent->body) == TRUE)
        return 3;
    if (!bomb->held && bomb->timer < 300 && ++bomb->timer >= 300)
        return 2;
    return BOMB_STATE_KEEP;
}

// 0x08085710
u32 Sub_08085710(struct Enemy *enemy, struct Bomb *bomb)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        bomb->hidden = TRUE;
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        Sub_08019084(-1, 4, 5, 0, 0x1F);
        Sub_08010A64(3, 0, 12, 0);
        ENEMY_TIMER(enemy) = 0;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 2:
        if (Mod(ENEMY_TIMER(enemy), 3) == 0)
        {
            struct MapRect view;
            struct MapOffset pos;

            Sub_0800E014(enemy->gs, &view);
            Sub_08029E54(SOUND_BOMB_EXPLODE);
            pos.x = view.left + gUnk_0839EBA0[ENEMY_COUNT2(enemy)].x;
            pos.y = view.top + gUnk_0839EBA0[ENEMY_COUNT2(enemy)].y;
            Sub_0804CEDC(enemy->gs, &pos, 0, 0);
            if (++ENEMY_COUNT2(enemy) == 5)
            {
                ENEMY_TIMER(enemy) = 0;
                ENEMY_COUNT2(enemy) = 0;
                ENEMY_STEP(enemy)++;
                break;
            }
        }
        ENEMY_TIMER(enemy)++;
        break;
    case 3:
        if (++ENEMY_COUNT2(enemy) > 5)
        {
            Sub_08048490(enemy->gs, -Sub_0801C084(enemy, 0), 0, 0);
            bomb->exploded = TRUE;
            ENEMY_STEP(enemy)++;
        }
        break;
    default:
        return BOMB_STATE_REMOVE;
    }
    return BOMB_STATE_KEEP;
}

// 0x08085854
u32 Sub_08085854(struct Enemy *enemy, struct Bomb *bomb)
{
    s32 i;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        bomb->held = TRUE;
        Sub_08085BBC(enemy, bomb, 1);
        SpriteAffine_SetAndApply(bomb->body->oam.bits.matrixNum, 0x100, 0x100, 0);
        for (i = 0; i < 4; i++)
        {
            s32 x = Mod(Random(), 24);
            s32 y = Mod(Random(), 24);

            if (x > 11)
                x = 12 - x;
            if (y > 11)
                y = 12 - y;
            Sub_0807E46C(&gUnk_0839EC24, enemy->pos.x + x, enemy->pos.y + y, Mod(Random(), 5), NULL);
        }
        Sub_08029E54(SOUND_BOMB_BEEP);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (++ENEMY_COUNT2(enemy) > 30)
            return 5;
        break;
    }
    return BOMB_STATE_KEEP;
}

// 0x08085938
u32 Sub_08085938(struct Enemy *enemy, struct Bomb *bomb)
{
    bomb->held = TRUE;
    if (++ENEMY_COUNT2(enemy) > 15)
        return 3;
    return BOMB_STATE_KEEP;
}

// 0x08085958
u32 Sub_08085958(struct Enemy *enemy, struct Bomb *bomb)
{
    s32 done = 0;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08085BBC(enemy, bomb, 2);
        Sub_08029E54(SOUND_BOMB_DROP);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        enemy->fixedPos.y.fixed += 0x80000;
        enemy->pos.y = enemy->fixedPos.y.part.pixel;
        if (enemy->pos.y + 6 >= enemy->parent->spawnPos.y)
        {
            enemy->fixedPos.y.part.pixel -= (u16)(enemy->pos.y - (enemy->parent->spawnPos.y - 6));
            enemy->pos.y = enemy->fixedPos.y.part.pixel;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        bomb->broken = TRUE;
        Sub_0801CECC(enemy);
        bomb->pos2.x.part.pixel = bomb->sprite->x;
        bomb->pos2.y.part.pixel = bomb->sprite->y;
        enemy->speed.x.fixed = 0x7000;
        enemy->speed.y.fixed = -0x60000;
        bomb->speed2.x.fixed = -0x7000;
        bomb->speed2.y.fixed = -0x50000;
        if (Random() & 1)
        {
            enemy->speed.x.fixed = -enemy->speed.x.fixed;
            bomb->speed2.x.fixed = -bomb->speed2.x.fixed;
        }
        Sub_08029E54(SOUND_BOMB_BOUNCE);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 3:
        enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
        enemy->fixedPos.y.fixed += enemy->speed.y.fixed;
        bomb->pos2.x.fixed += bomb->speed2.x.fixed;
        bomb->pos2.y.fixed += bomb->speed2.y.fixed;
        enemy->speed.y.fixed += 0x10000;
        bomb->speed2.y.fixed += 0x10000;
        if (enemy->fixedPos.y.part.pixel + 6 >= enemy->parent->spawnPos.y)
        {
            enemy->fixedPos.y.part.pixel = enemy->parent->spawnPos.y - 6;
            enemy->fixedPos.y.part.frac = 0;
            bomb->bounces++;
            if (bomb->bounces <= 1)
                enemy->speed.y.fixed = -0x28000;
            else
                done++;
        }
        if (bomb->pos2.y.part.pixel + 8 >= enemy->parent->spawnPos.y)
        {
            bomb->pos2.y.part.pixel = enemy->parent->spawnPos.y - 8;
            bomb->pos2.y.part.frac = 0;
            bomb->bounces2++;
            if (bomb->bounces2 <= 1)
                bomb->speed2.y.fixed = -0x28000;
            else
                done++;
        }
        if (done > 1)
            ENEMY_STEP(enemy)++;
        break;
    default:
        bomb->blinking = TRUE;
        ENEMY_COUNT2(enemy)++;
        bomb->sprite->hidden = ENEMY_COUNT2(enemy) & 1;
        bomb->body->hidden = ENEMY_COUNT2(enemy) & 1;
        if (ENEMY_COUNT2(enemy) > 20)
            return BOMB_STATE_REMOVE;
        break;
    }
    return BOMB_STATE_KEEP;
}

// 0x08085B30
void Sub_08085B30(struct Enemy *enemy, struct Bomb *bomb)
{
    u32 paletteNum;

    bomb->sprite = Sub_0801AF20(enemy, 6);
    bomb->body = Sub_0801AF20(enemy, 2);
    if ((u8)enemy->param == 0)
        paletteNum = Sub_08012810(0x28);
    else if ((u8)enemy->param == 1)
        paletteNum = Sub_08012810(0x29);
    else
        paletteNum = Sub_08012810(0x48);
    bomb->body->oam.bits.paletteNum = paletteNum;
    bomb->sprite->oam.bits.paletteNum = paletteNum;
    bomb->body->priority = 0x9B;
    bomb->sprite->priority = 0x9C;
    Sub_08006BF4(bomb->body, 3);
}

// 0x08085BA0
void Sub_08085BA0(struct Enemy *enemy, struct Bomb *bomb)
{
    Sprite_DisableAffine(bomb->body);
    Sub_0801B064(bomb->sprite);
    Sub_0801B064(bomb->body);
}

// 0x08085BBC
void Sub_08085BBC(struct Enemy *enemy, struct Bomb *bomb, u32 anim)
{
    if (bomb->animId != anim)
    {
        SpriteAnim_Start(bomb->sprite, 0, 0);
        ENEMY_ANIM_STEP(enemy) = 0;
        ENEMY_ANIM(enemy) = 0;
    }
    bomb->animId = anim;
}

// 0x08085BE8
void Sub_08085BE8(struct Enemy *enemy, struct Bomb *bomb, u32 redraw)
{
    void *dest = (void *)(VRAM + 0x10000 + bomb->body->tileNum * 32);
    u16 level;

    switch (bomb->animId)
    {
    case 0:
        if (!redraw)
        {
            if (++ENEMY_ANIM_STEP(enemy) > 4)
            {
                ENEMY_ANIM_STEP(enemy) = 0;
                ENEMY_ANIM(enemy)++;
                if (ENEMY_ANIM(enemy) > 3)
                    ENEMY_ANIM(enemy) = 0;
                Dma_RequestCopy(gUnk_0839E338[gUnk_0839EB60[ENEMY_ANIM(enemy)]], dest, 0x200, DMA_REQUEST_32BIT);
            }
            SpriteAnim_Update(bomb->sprite, gUnk_0839EB64);
            bomb->flashTimer++;
            level = bomb->timer / 60u;
            if (level > 4)
                level = 4;
            if (gUnk_0839EB98[level] < bomb->flashTimer)
            {
                bomb->flashTimer = 0;
                if (++bomb->flashFrame > 2)
                    bomb->flashFrame = 0;
                Sub_08019D3C(gUnk_0839EB84[bomb->flashFrame], bomb->sprite->oam.bits.paletteNum << 4 | 0x10D, 6);
            }
            if (bomb->timer != 0)
            {
                if (++bomb->shrinkTimer > 2)
                {
                    bomb->shrinkTimer = 0;
                    bomb->scale--;
                    SpriteAffine_SetAndApply(bomb->body->oam.bits.matrixNum, (s16)bomb->scale, (s16)bomb->scale, 0);
                }
            }
        }
        else
        {
            Dma_RequestCopy(gUnk_0839E338[ENEMY_ANIM(enemy)], dest, 0x200, DMA_REQUEST_32BIT);
            SpriteAnim_ApplyFrame(bomb->sprite, gUnk_0839EB64);
            Sub_08019D3C(gUnk_0839EB84[bomb->flashFrame], bomb->sprite->oam.bits.paletteNum << 4 | 0x10D, 6);
        }
        break;
    case 1:
        if (!redraw)
        {
            if (ENEMY_ANIM_STEP(enemy) == 0)
            {
                ENEMY_ANIM_STEP(enemy)++;
                Dma_RequestCopy(gUnk_0839E938, dest, 0x200, DMA_REQUEST_32BIT);
                SpriteAnim_Update(bomb->sprite, gUnk_0839EB7C);
            }
        }
        else
        {
            Dma_RequestCopy(gUnk_0839E938, dest, 0x200, DMA_REQUEST_32BIT);
            SpriteAnim_ApplyFrame(bomb->sprite, gUnk_0839EB7C);
        }
        break;
    case 2:
        if (!redraw)
        {
            if (ENEMY_ANIM_STEP(enemy) == 0)
            {
                ENEMY_ANIM_STEP(enemy)++;
                Dma_RequestCopy(gUnk_0839E938, dest, 0x200, DMA_REQUEST_32BIT);
                SpriteAnim_Update(bomb->sprite, gUnk_0839EB74);
            }
        }
        else
        {
            Dma_RequestCopy(gUnk_0839E938, dest, 0x200, DMA_REQUEST_32BIT);
            SpriteAnim_ApplyFrame(bomb->sprite, gUnk_0839EB74);
        }
        break;
    }
}

// 0x08085E20
void Sub_08085E20(struct Enemy *enemy, struct Bomb *bomb)
{
    if (!bomb->broken)
    {
        bomb->body->x = enemy->pos.x;
        bomb->body->y = enemy->pos.y;
        bomb->sprite->x = enemy->pos.x + 1;
        bomb->sprite->y = enemy->pos.y - 15;
    }
    else
    {
        bomb->body->x = enemy->fixedPos.x.part.pixel;
        bomb->body->y = enemy->fixedPos.y.part.pixel;
        bomb->sprite->x = bomb->pos2.x.part.pixel;
        bomb->sprite->y = bomb->pos2.y.part.pixel;
    }
    Sub_08012C08(&enemy->body, &enemy->pos, 6, 6);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 7, 7);
    enemy->hitRect = enemy->body;
    if (bomb->hidden == TRUE)
    {
        bomb->body->hidden = TRUE;
        bomb->sprite->hidden = TRUE;
    }
    else if (bomb->blinking != TRUE)
    {
        if (Sub_0800DDD4(enemy->gs, &enemy->body) == TRUE)
        {
            bomb->body->hidden = FALSE;
            bomb->sprite->hidden = FALSE;
        }
        else
        {
            bomb->body->hidden = TRUE;
            bomb->sprite->hidden = TRUE;
        }
    }
}

// 0x08085ED8
void Sub_08085ED8(struct Enemy *enemy, u32 state)
{
    ENEMY_PHASE(enemy) = state;
    ENEMY_COUNT2(enemy) = 0;
    ENEMY_STEP(enemy) = 0;
}
