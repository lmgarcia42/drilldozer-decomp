#include "engine_a7014.h"

#define SOUND_PLUG              0x57
#define SOUND_PLUG_STOP         0x88

#define PALETTE_SOCKET          0xAF

#define PLUG_DRILL_TIME         8
#define PLUG_PUSH_TIME          10
#define PLUG_SHAKE_TIME         8
#define PLUG_ARROW_DISTANCE     12
#define PLUG_SPRITE_PRIORITY    0x7E

#define BLINK_TIME              16
#define DRILL_BLOCK_TIME        60

#define DIRECTION_NONE          (-1)

#define MAP_LAYER(gs)           ((struct MapLayer *)(gs)->mapSize)

// When there is no room for a sprite, the least important entity makes way
#define CREATE_SPRITE(sprite, template, x, y)                                       \
    (sprite) = Sub_0807E8E4(template, x, y, PLUG_SPRITE_PRIORITY);                  \
    if ((sprite) == NULL && Sub_0807E508() == TRUE)                                 \
        (sprite) = Sub_0807E8E4(template, x, y, PLUG_SPRITE_PRIORITY)

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern struct Player *Sub_08011720(struct GameState *gs);
extern s32 Sub_080119D8(struct Player *player);                         // Drill direction
extern void Sub_08011B94(struct GameState *gs, u32 song);
extern bool32 Sub_08012884(u32 paletteId);
extern s32 Sub_08015D54(struct MapLayer *layer, u32 position);
extern u16 Sub_08015EDC(struct MapLayer *layer, s16 x, s16 y);
extern s32 Sub_08017678(struct GameState *gs, struct MapRect *out);     // Drill tip
extern void Sub_08019D3C(const u16 *colors, u16 offset, u32 size);
extern s32 Sub_08030104(struct GameState *gs);
extern s32 Sub_08030410(s32 dir);                                       // Opposite direction
extern s32 Sub_08036634(struct GameState *gs);
extern void Sub_0803665C(struct GameState *gs, struct Enemy *plug);

// 0x080A7014
void Sub_080A7014(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    Sub_080A702C(enemy, spawn, TRUE);
}

// 0x080A7020
void Sub_080A7020(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    Sub_080A702C(enemy, spawn, FALSE);
}

// 0x080A702C
void Sub_080A702C(struct Enemy *enemy, const struct EnemySpawn *spawn, s32 isVertical)
{
    struct Plug *plug = ENEMY_WORK(enemy, Plug);

    plug->isVertical = isVertical;
    plug->id = spawn->param >> 8;
    plug->gear = spawn->param & 0xFF;
    enemy->spawnPos.x += 8;
    enemy->spawnPos.y += 8;
    enemy->pos = enemy->spawnPos;
    Sub_080A7484(enemy, plug);
    plug->fx = Sub_0807E46C(&gUnk_08400F10, enemy->pos.x, enemy->pos.y, (u32)enemy, (u32)&plug->unk24);
}

// 0x080A7080
void Sub_080A7080(struct Enemy *enemy)
{
    struct Plug *plug = ENEMY_WORK(enemy, Plug);

    Sub_0807E4B4(plug->fx);
}

// 0x080A7090
u32 Sub_080A7090(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct Plug *plug = ENEMY_WORK(enemy, Plug);

    plug->isTouched = TRUE;
    if (!plug->isActive)
    {
        s32 result = Sub_080A72C0(enemy, plug);

        if (result != PLUG_NOT_DRILLED)
        {
            Sub_0803665C(enemy->gs, enemy);
            plug->result = result;
            plug->state = PLUG_START;
            plug->isActive = TRUE;
        }
    }
    return 0;
}

// 0x080A70C8
u32 Sub_080A70C8(struct Enemy *enemy, struct DrillHit *hit)
{
    struct Plug *plug = ENEMY_WORK(enemy, Plug);

    plug->isDrilled = TRUE;
    if (!plug->isActive)
    {
        s32 result = Sub_080A72C0(enemy, plug);

        if (result != PLUG_NOT_DRILLED)
        {
            Sub_0803665C(enemy->gs, enemy);
            plug->result = result;
            plug->state = PLUG_START;
            plug->isActive = TRUE;
        }
    }
    return 0;
}

// 0x080A7100
void Sub_080A7100(struct Enemy *enemy)
{
}

// 0x080A7104
void Sub_080A7104(struct Enemy *enemy)
{
    struct Plug *plug = ENEMY_WORK(enemy, Plug);

    Sub_080A7494(plug->palette);
}

// 0x080A7114
bool32 Sub_080A7114(struct Enemy *enemy, struct Plug *plug)
{
    struct MapRect drill;

    Sub_08017678(enemy->gs, &drill);
    if (Sub_08012D78(&drill, &enemy->drillRect) == TRUE)
    {
        s32 result = Sub_080A72C0(enemy, plug);

        if (result != PLUG_NOT_DRILLED)
        {
            Sub_0803665C(enemy->gs, enemy);
            plug->isActive = TRUE;
            plug->result = result;
            plug->state = PLUG_START;
            return TRUE;
        }
    }
    return FALSE;
}

// 0x080A7160
bool32 Sub_080A7160(struct Enemy *enemy, struct Plug *plug)
{
    plug->state = PLUG_DRILLED;
    Sub_080A7D88(plug->fx, 2);
    Sub_08011B94(enemy->gs, SOUND_PLUG);
    return TRUE;
}

// 0x080A7180
bool32 Sub_080A7180(struct Enemy *enemy, struct Plug *plug)
{
    if (plug->timer < PLUG_DRILL_TIME)
    {
        plug->timer++;
    }
    else if (plug->isConfirmed == TRUE)
    {
        s32 dir = Sub_080A733C(enemy, plug);

        Sub_080A7DCC(plug->fx, dir);
        Sub_080A7D88(plug->fx, 1);
        Sub_080A7DB0(plug->fx, PLUG_FX_START);
        plug->state = PLUG_MOVING;
    }
    return FALSE;
}

// 0x080A71C4
bool32 Sub_080A71C4(struct Enemy *enemy, struct Plug *plug)
{
    if (Sub_0807E618(plug->fx) == ENTITY_STATE_FINISHED)
    {
        plug->isReady = TRUE;
        plug->state = PLUG_DONE;
    }
    return FALSE;
}

// 0x080A71E0
bool32 Sub_080A71E0(struct Enemy *enemy, struct Plug *plug)
{
    if (plug->isReleased == TRUE)
    {
        Sub_080A7D88(plug->fx, 0);
        Sub_080A7DB0(plug->fx, PLUG_FX_STOP);
        plug->state = PLUG_RELEASE;
    }
    return FALSE;
}

// 0x080A7208
bool32 Sub_080A7208(struct Enemy *enemy, struct Plug *plug)
{
    struct MapRect drill;

    if (!plug->isDrilled)
    {
        Sub_08017678(enemy->gs, &drill);
        if (Sub_08012D78(&drill, &enemy->drillRect) == TRUE)
            plug->isDrilled = TRUE;
    }
    if (!plug->isTouched && !plug->isDrilled)
    {
        plug->state = PLUG_IDLE;
        plug->isActive = FALSE;
        plug->timer = 0;
        plug->isConfirmed = FALSE;
        plug->isReady = FALSE;
        plug->isReleased = FALSE;
    }
    return FALSE;
}

// 0x080A7250
void Sub_080A7250(struct Enemy *enemy)
{
    struct Plug *plug = ENEMY_WORK(enemy, Plug);

    while (gUnk_08400E90[plug->state](enemy, plug) == TRUE)
        ;
    plug->isTouched = FALSE;
    plug->isDrilled = FALSE;
    Sub_080A7288(enemy, plug);
}

// 0x080A7288
void Sub_080A7288(struct Enemy *enemy, struct Plug *plug)
{
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 14, 14);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 14, 14);
}

// 0x080A72C0
s32 Sub_080A72C0(struct Enemy *enemy, struct Plug *plug)
{
    s32 drill;                                  // direction, then gear

    if (Sub_08036634(enemy->gs) == 0)
        return PLUG_NOT_DRILLED;
    drill = Sub_080119D8(Sub_08011720(enemy->gs));
    plug->drillDirection = drill;
    if (!plug->isVertical)
    {
        if (drill == DIRECTION_NONE || drill == 0 || drill == 1)
            return PLUG_NOT_DRILLED;
    }
    else
    {
        if (drill == DIRECTION_NONE || drill == 2 || drill == 3)
            return PLUG_NOT_DRILLED;
    }
    drill = Player_GetDrillGear(enemy->gs);
    if (drill != plug->gear)
        return PLUG_WRONG_GEAR;
    return PLUG_RIGHT_GEAR;
}

// 0x080A7318
struct MapRect *Sub_080A7318(struct Enemy *enemy)
{
    return &enemy->body;
}

// 0x080A731C
void Sub_080A731C(struct Enemy *enemy)
{
    struct Plug *plug = ENEMY_WORK(enemy, Plug);

    plug->isConfirmed = TRUE;
}

// 0x080A7324
s32 Sub_080A7324(struct Enemy *enemy)
{
    struct Plug *plug = ENEMY_WORK(enemy, Plug);

    if (plug->isReady == TRUE)
    {
        plug->isReleased = TRUE;
        return plug->result;
    }
    return PLUG_NOT_DRILLED;
}

// 0x080A733C
s32 Sub_080A733C(struct Enemy *enemy, struct Plug *plug)
{
    s32 isBackwards = Sub_08011720(enemy->gs)->unk09C;
    s32 dir = plug->drillDirection;

    if (isBackwards == 0)
        dir = Sub_08030410(dir);
    if (plug->result == PLUG_WRONG_GEAR)
        dir = Sub_08030410(dir);
    return dir;
}

// 0x080A7370
void Sub_080A7370(struct Enemy *enemy)
{
    struct SocketPalette *palette = ENEMY_WORK(enemy, SocketPalette);
    s32 i;

    palette->isActive = TRUE;
    palette->matrixNum = SpriteMatrix_AllocRange(6, 26);
    SpriteAffine_SetParams(palette->matrixNum, 0x100, 0x100, 0x4000);
    SpriteAffine_ApplyInverse(palette->matrixNum);
    Sub_08012810(PALETTE_SOCKET);
    for (i = 0; i < 16; i++)
        palette->colors[i] = gUnk_02034C54[0x80 + i];
}

// 0x080A73C8
void Sub_080A73C8(struct Enemy *enemy)
{
    struct SocketPalette *palette = ENEMY_WORK(enemy, SocketPalette);

    palette->isActive = FALSE;
    Sub_08012884(PALETTE_SOCKET);
    SpriteMatrix_Free(palette->matrixNum);
}

// 0x080A73E4
void Sub_080A73E4(struct Enemy *enemy)
{
    struct SocketPalette *palette = ENEMY_WORK(enemy, SocketPalette);

    palette->isActive = FALSE;
    SpriteAffine_SaveState(palette->matrixNum, &palette->savedMatrix);
    Sub_08012884(PALETTE_SOCKET);
    SpriteMatrix_Free(palette->matrixNum);
}

// 0x080A740C
void Sub_080A740C(struct Enemy *enemy)
{
    struct SocketPalette *palette = ENEMY_WORK(enemy, SocketPalette);

    if (!palette->isActive)
    {
        palette->isActive = TRUE;
        palette->matrixNum = SpriteMatrix_AllocRange(6, 26);
        SpriteAffine_RestoreState(palette->matrixNum, &palette->savedMatrix);
        SpriteAffine_ApplyInverse(palette->matrixNum);
        Sub_08012810(PALETTE_SOCKET);
    }
}

// 0x080A7448
void Sub_080A7448(struct Enemy *enemy)
{
    Sub_080A74A8(enemy, ENEMY_WORK(enemy, SocketPalette));
}

// 0x080A7458
struct Enemy *Sub_080A7458(struct Enemy *enemy)
{
    s32 pos = 0;
    struct Enemy *palette = Sub_0801BC0C(&pos, ENEMY_TYPE_SOCKET_PALETTE);

    if (palette == NULL)
        palette = Sub_0801B2C4(enemy, ENEMY_TYPE_SOCKET_PALETTE, 0, 0, 0);
    return palette;
}

// 0x080A7484
void Sub_080A7484(struct Enemy *enemy, struct Plug *plug)
{
    plug->palette = Sub_080A7458(enemy);
}

// 0x080A7494
void Sub_080A7494(struct Enemy *enemy)
{
    if (!ENEMY_WORK(enemy, SocketPalette)->isActive)
        Sub_080A740C(enemy);
}

// 0x080A74A8
void Sub_080A74A8(struct Enemy *enemy, struct SocketPalette *palette)
{
    struct BlinkColors blink = gUnk_08400EA8;
    s32 colorA;
    s32 colorB;

    if (palette->timer != 0)
    {
        if (--palette->timer <= 0)
        {
            palette->timer = BLINK_TIME;
            palette->index ^= 1;
        }
    }
    else
    {
        palette->timer = BLINK_TIME;
    }
    colorA = blink.pairs[palette->index][0];
    colorB = blink.pairs[palette->index][1];
    Sub_08019D3C(&palette->colors[colorA], 0x82, sizeof(u16));
    Sub_08019D3C(&palette->colors[colorB], 0x83, sizeof(u16));
}

// 0x080A7518
void Sub_080A7518(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    Sub_080A7578(enemy, spawn, 0);
}

// 0x080A7524
void Sub_080A7524(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    Sub_080A7578(enemy, spawn, 1);
}

// 0x080A7530
void Sub_080A7530(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    Sub_080A7578(enemy, spawn, 2);
}

// 0x080A753C
void Sub_080A753C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    Sub_080A7578(enemy, spawn, 3);
}

// 0x080A7548
void Sub_080A7548(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    Sub_080A7578(enemy, spawn, 4);
}

// 0x080A7554
void Sub_080A7554(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    Sub_080A7578(enemy, spawn, 5);
}

// 0x080A7560
void Sub_080A7560(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    Sub_080A7578(enemy, spawn, 6);
}

// 0x080A756C
void Sub_080A756C(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    Sub_080A7578(enemy, spawn, 7);
}

// 0x080A7578
void Sub_080A7578(struct Enemy *enemy, const struct EnemySpawn *spawn, s32 kind)
{
    struct DrillBlock *block = ENEMY_WORK(enemy, DrillBlock);
    const struct DrillBlockKind *info;

    block->kind = kind;
    info = &gUnk_08400DF0[kind];
    block->rectIndex = info->rectIndices[spawn->param >> 8];
    block->directionA = info->directionA;
    block->directionB = info->directionB;
    block->gearA = info->gearA;
    block->gearB = spawn->param & 0xFF;
    if (block->gearB == 0)
        block->gearB = SOCKET_ANY_GEAR;
    else
        block->gearB--;
    block->palette = Sub_080A7458(enemy);
    Sub_080A77A4(enemy, block);
    Sub_080A76DC(enemy, block);
}

// 0x080A75E0
void Sub_080A75E0(struct Enemy *enemy)
{
    Sub_080A774C(enemy, ENEMY_WORK(enemy, DrillBlock));
}

// 0x080A75F0
u32 Sub_080A75F0(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct DrillBlock *block = ENEMY_WORK(enemy, DrillBlock);
    s32 result = Sub_080A7848(enemy, block);

    if (result != DRILL_BLOCK_NONE)
    {
        block->result = result;
        block->isBusy = TRUE;
        block->state = DRILL_BLOCK_START;
    }
    return 0;
}

// 0x080A7610
u32 Sub_080A7610(struct Enemy *enemy, struct DrillHit *hit)
{
    struct DrillBlock *block = ENEMY_WORK(enemy, DrillBlock);
    s32 result = Sub_080A7848(enemy, block);

    if (result != DRILL_BLOCK_NONE)
    {
        block->result = result;
        block->isBusy = TRUE;
        block->state = DRILL_BLOCK_START;
    }
    return 0;
}

// 0x080A7630
void Sub_080A7630(struct Enemy *enemy)
{
}

// 0x080A7634
void Sub_080A7634(struct Enemy *enemy)
{
}

// 0x080A7638
void Sub_080A7638(struct Enemy *enemy)
{
    struct DrillBlock *block = ENEMY_WORK(enemy, DrillBlock);
    struct MapRect drill;
    s32 result;

    switch (block->state)
    {
    case DRILL_BLOCK_IDLE:
        Sub_080A781C(enemy);
        Sub_08017678(enemy->gs, &drill);
        if (!Sub_08012D78(&drill, &enemy->drillRect))
            break;
        result = Sub_080A7848(enemy, block);
        if (result == DRILL_BLOCK_NONE)
            break;
        block->result = result;
        block->isBusy = TRUE;
        block->state = DRILL_BLOCK_START;
        // fallthrough
    case DRILL_BLOCK_START:
        Sub_080A777C(enemy, block, gUnk_08401100[block->result]);
        block->isBusy = TRUE;
        block->timer = 0;
        block->state = DRILL_BLOCK_TURNED;
        // fallthrough
    case DRILL_BLOCK_TURNED:
        if (++block->timer <= DRILL_BLOCK_TIME)
            break;
        block->state = DRILL_BLOCK_RESET;
        // fallthrough
    case DRILL_BLOCK_RESET:
        block->isBusy = FALSE;
        block->result = DRILL_BLOCK_NONE;
        block->state = DRILL_BLOCK_IDLE;
        block->timer = 0;
        Sub_080A777C(enemy, block, gUnk_08401100[DRILL_BLOCK_NONE]);
        break;
    }
}

// 0x080A76DC
void Sub_080A76DC(struct Enemy *enemy, struct DrillBlock *block)
{
    s32 i;

    for (i = 0; i < SOCKET_BLOCK_COUNT; i++)
    {
        u16 position;

        block->blockPos[i] = gUnk_08401110[i];
        block->blockPos[i].x += enemy->pos.x;
        block->blockPos[i].y += enemy->pos.y;
        position = Sub_08015EDC(MAP_LAYER(enemy->gs), block->blockPos[i].x, block->blockPos[i].y);
        block->savedBlocks[i] = Sub_08015D54(MAP_LAYER(enemy->gs)->linked, position);
    }
}

// 0x080A774C
void Sub_080A774C(struct Enemy *enemy, struct DrillBlock *block)
{
    s32 i;

    for (i = 0; i < SOCKET_BLOCK_COUNT; i++)
        Sub_0800F9D4(enemy->gs, &block->blockPos[i], block->savedBlocks[i], TRUE);
}

// 0x080A777C
void Sub_080A777C(struct Enemy *enemy, struct DrillBlock *block, const u32 *mapBlocks)
{
    s32 i;

    for (i = 0; i < SOCKET_BLOCK_COUNT; i++)
        Sub_0800F9D4(enemy->gs, &block->blockPos[i], mapBlocks[i], TRUE);
}

// 0x080A77A4
void Sub_080A77A4(struct Enemy *enemy, struct DrillBlock *block)
{
    const s16 *rect;

    enemy->spawnPos.x += 8;
    enemy->spawnPos.y += 8;
    enemy->pos = enemy->spawnPos;
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    rect = gUnk_08401120[block->rectIndex];
    enemy->hitRect.left = enemy->pos.x + rect[2];
    enemy->hitRect.right = enemy->pos.x + rect[3];
    enemy->hitRect.top = enemy->pos.y + rect[0];
    enemy->hitRect.bottom = enemy->pos.y + rect[1];
    enemy->drillRect = enemy->hitRect;
}

// 0x080A7800
void Sub_080A7800(struct Enemy *enemy)
{
    enemy->flags |= 7;
}

// 0x080A780C
void Sub_080A780C(struct Enemy *enemy)
{
    enemy->flags &= ~7;
}

// 0x080A781C
void Sub_080A781C(struct Enemy *enemy)
{
    if (Sub_0800DDD4(enemy->gs, &enemy->hitRect) == TRUE)
        Sub_080A7800(enemy);
    else
        Sub_080A780C(enemy);
}

// 0x080A7848
s32 Sub_080A7848(struct Enemy *enemy, struct DrillBlock *block)
{
    s32 dir = Sub_08030104(enemy->gs);
    s32 gear = Player_GetDrillGear(enemy->gs);
    s32 needed;

    if (block->isBusy && block->direction == dir)
        return DRILL_BLOCK_NONE;
    if (dir != block->directionA && dir != block->directionB)
        return DRILL_BLOCK_NONE;
    block->direction = dir;
    if (dir == block->directionA)
    {
        needed = block->gearA;
        if (needed == SOCKET_ANY_GEAR)
            return DRILL_BLOCK_NONE;
        if (gear == SOCKET_ANY_GEAR)
            return DRILL_BLOCK_GEAR_TOO_LOW;
        if (gear == needed)
            return DRILL_BLOCK_RIGHT_GEAR;
        if (gear < needed)
            return DRILL_BLOCK_GEAR_TOO_LOW;
        return DRILL_BLOCK_GEAR_TOO_HIGH;
    }
    else
    {
        needed = block->gearB;
        if (needed == SOCKET_ANY_GEAR)
            return DRILL_BLOCK_NONE;
        if (gear == SOCKET_ANY_GEAR)
            return DRILL_BLOCK_GEAR_TOO_LOW;
        if (gear == needed)
            return DRILL_BLOCK_RIGHT_GEAR;
        if (gear < needed)
            return DRILL_BLOCK_GEAR_TOO_LOW;
        return DRILL_BLOCK_GEAR_TOO_HIGH;
    }
}

// 0x080A78B4
bool32 Sub_080A78B4(struct Entity *entity, struct PlugFx *fx)
{
    struct Plug *plug;

    fx->enemy = (struct Enemy *)entity->paletteNum;
    plug = ENEMY_WORK(fx->enemy, Plug);
    fx->isVertical = plug->isVertical;
    fx->gear = plug->gear;
    Sub_080A7B88(entity, fx);
    Sub_080A7CFC(entity, fx);
    SpriteAnim_Start(fx->body, 0, 0);
    SpriteAnim_Start(fx->arrowA, 0, 0);
    SpriteAnim_Start(fx->arrowB, 0, 0);
    fx->bodyScript = gUnk_08401078[fx->gear];
    fx->arrowBScript = fx->arrowAScript = gUnk_084010B4[fx->arrowAnim];
    SpriteAnim_ApplyFrame(fx->body, fx->bodyScript);
    SpriteAnim_ApplyFrame(fx->arrowA, fx->arrowAScript);
    SpriteAnim_ApplyFrame(fx->arrowB, fx->arrowBScript);
    return TRUE;
}

// 0x080A7938
void Sub_080A7938(struct Entity *entity, struct PlugFx *fx)
{
    Sub_0807E98C(fx->body);
    Sub_0807E98C(fx->arrowA);
    Sub_0807E98C(fx->arrowB);
}

// 0x080A7954
void Sub_080A7954(struct Entity *entity, struct PlugFx *fx)
{
    SpriteAnim_SaveState(fx->body, &fx->savedBody);
    SpriteAnim_SaveState(fx->arrowA, &fx->savedArrowA);
    SpriteAnim_SaveState(fx->arrowB, &fx->savedArrowB);
    Sub_0807E98C(fx->body);
    Sub_0807E98C(fx->arrowA);
    Sub_0807E98C(fx->arrowB);
}

// 0x080A798C
void Sub_080A798C(struct Entity *entity, struct PlugFx *fx)
{
    Sub_080A7B88(entity, fx);
    Sub_080A7CFC(entity, fx);
    Sub_0807EB04(fx->body, &fx->savedBody, fx->bodyScript);
    Sub_0807EB04(fx->arrowA, &fx->savedArrowA, fx->arrowAScript);
    Sub_0807EB04(fx->arrowB, &fx->savedArrowB, fx->arrowBScript);
}

// 0x080A79C8
bool32 Sub_080A79C8(struct Entity *entity, struct PlugFx *fx)
{
    return FALSE;
}

// 0x080A79CC
bool32 Sub_080A79CC(struct Entity *entity, struct PlugFx *fx)
{
    fx->offsetX = 0;
    fx->offsetY = 0;
    fx->timer = 0;
    fx->state = PLUG_FX_PUSH;
    Sub_08011B94(ENTITY_GS(entity), SOUND_PLUG);
    return TRUE;
}

// 0x080A79E8
bool32 Sub_080A79E8(struct Entity *entity, struct PlugFx *fx)
{
    struct DirectionOffsets speeds = gUnk_08400EE8;
    struct Player *player;

    fx->offsetX += speeds.dirs[fx->direction].x;
    fx->offsetY += speeds.dirs[fx->direction].y;
    player = Sub_08011720(ENTITY_GS(entity));
    player->offsetX = fx->offsetX;
    player->offsetY = fx->offsetY;
    if ((fx->timer & 3) == 0)
        Sub_080A7DDC(entity->x + fx->offsetX, entity->y + fx->offsetY, fx->direction, 0);
    if (++fx->timer >= PLUG_PUSH_TIME)
    {
        Sub_0807E61C(entity, ENTITY_STATE_FINISHED);
        fx->state = PLUG_FX_PUSHED;
    }
    return FALSE;
}

// 0x080A7A74
bool32 Sub_080A7A74(struct Entity *entity, struct PlugFx *fx)
{
    return FALSE;
}

// 0x080A7A78
bool32 Sub_080A7A78(struct Entity *entity, struct PlugFx *fx)
{
    struct Player *player;

    fx->timer = 0;
    fx->state = PLUG_FX_SHAKE;
    fx->offsetX >>= 1;
    fx->offsetY >>= 1;
    player = Sub_08011720(ENTITY_GS(entity));
    player->offsetX = 0;
    player->offsetY = 0;
    Sub_080A7DDC(entity->x + fx->offsetX, entity->y + fx->offsetY, fx->direction, 1);
    Sub_08011B94(ENTITY_GS(entity), SOUND_PLUG_STOP);
    return TRUE;
}

// 0x080A7ACC
bool32 Sub_080A7ACC(struct Entity *entity, struct PlugFx *fx)
{
    fx->offsetX = -fx->offsetX;
    fx->offsetY = -fx->offsetY;
    if ((++fx->timer & 1) == 0)
    {
        if (fx->offsetX < 0)
            fx->offsetX++;
        else if (fx->offsetX > 0)
            fx->offsetX--;
        if (fx->offsetY < 0)
            fx->offsetY++;
        else if (fx->offsetY > 0)
            fx->offsetY--;
    }
    if (fx->timer >= PLUG_SHAKE_TIME)
    {
        fx->offsetX = 0;
        fx->offsetY = 0;
        fx->state = PLUG_FX_IDLE;
    }
    return FALSE;
}

// 0x080A7B20
void Sub_080A7B20(struct Entity *entity, struct PlugFx *fx)
{
    while (gUnk_08400EF8[fx->state](entity, fx) == TRUE)
        ;
    fx->bodyScript = gUnk_08401078[fx->gear];
    fx->arrowBScript = fx->arrowAScript = gUnk_084010B4[fx->arrowAnim];
    SpriteAnim_Update(fx->body, fx->bodyScript);
    SpriteAnim_Update(fx->arrowA, fx->arrowAScript);
    SpriteAnim_Update(fx->arrowB, fx->arrowBScript);
    Sub_080A7CFC(entity, fx);
}

// 0x080A7B88
void Sub_080A7B88(struct Entity *entity, struct PlugFx *fx)
{
    u8 paletteNum;

    if (!fx->isVertical)
    {
        CREATE_SPRITE(fx->body, &gUnk_08400EB8, entity->x, entity->y);
        CREATE_SPRITE(fx->arrowA, &gUnk_08400ED0, entity->x - PLUG_ARROW_DISTANCE, entity->y);
        CREATE_SPRITE(fx->arrowB, &gUnk_08400ED0, entity->x + PLUG_ARROW_DISTANCE, entity->y);
        fx->arrowB->anim.hFlip = TRUE;
    }
    else
    {
        CREATE_SPRITE(fx->body, &gUnk_08400EC4, entity->x, entity->y);
        CREATE_SPRITE(fx->arrowA, &gUnk_08400EDC, entity->x, entity->y - PLUG_ARROW_DISTANCE);
        CREATE_SPRITE(fx->arrowB, &gUnk_08400EDC, entity->x, entity->y + PLUG_ARROW_DISTANCE);
        fx->arrowB->anim.vFlip = TRUE;
    }
    paletteNum = Sub_08012810(PALETTE_SOCKET);
    fx->body->oam.bits.paletteNum = paletteNum;
    fx->arrowA->oam.bits.paletteNum = paletteNum;
    fx->arrowB->oam.bits.paletteNum = paletteNum;
}

// 0x080A7CFC
void Sub_080A7CFC(struct Entity *entity, struct PlugFx *fx)
{
    fx->body->x = entity->x;
    fx->body->y = entity->y;
    if (!fx->isVertical)
    {
        fx->arrowA->x = entity->x - PLUG_ARROW_DISTANCE;
        fx->arrowA->y = entity->y;
        fx->arrowB->x = entity->x + PLUG_ARROW_DISTANCE;
        fx->arrowB->y = entity->y;
    }
    else
    {
        fx->arrowA->x = entity->x;
        fx->arrowA->y = entity->y - PLUG_ARROW_DISTANCE;
        fx->arrowB->x = entity->x;
        fx->arrowB->y = entity->y + PLUG_ARROW_DISTANCE;
    }
    fx->body->offsetX = fx->offsetX;
    fx->body->offsetY = fx->offsetY;
    fx->arrowA->offsetX = fx->offsetX;
    fx->arrowA->offsetY = fx->offsetY;
    fx->arrowB->offsetX = fx->offsetX;
    fx->arrowB->offsetY = fx->offsetY;
    Sub_0807EAA0(fx->body);
    Sub_0807EAA0(fx->arrowA);
    Sub_0807EAA0(fx->arrowB);
}

// 0x080A7D88
void Sub_080A7D88(struct Entity *entity, s32 arrowAnim)
{
    struct PlugFx *fx = Sub_0807E634(entity);

    fx->arrowAnim = arrowAnim;
    SpriteAnim_Start(fx->arrowA, 0, 0);
    SpriteAnim_Start(fx->arrowB, 0, 0);
}

// 0x080A7DB0
void Sub_080A7DB0(struct Entity *entity, s32 state)
{
    struct PlugFx *fx = Sub_0807E634(entity);

    fx->state = state;
    Sub_0807E61C(entity, 0);
}

// 0x080A7DCC
void Sub_080A7DCC(struct Entity *entity, s32 direction)
{
    struct PlugFx *fx = Sub_0807E634(entity);

    fx->direction = direction;
}

// 0x080A7DDC
void Sub_080A7DDC(s32 x, s32 y, s32 direction, s32 kind)
{
    struct DirectionOffsets offsets = gUnk_08400FB8;
    u32 arg;

    x += offsets.dirs[direction].x;
    y += offsets.dirs[direction].y;
    arg = (kind << 16) | (direction & 0xFFFF);
    Sub_0807E46C(&gUnk_08400FC8, x, y, arg, 0);
}
