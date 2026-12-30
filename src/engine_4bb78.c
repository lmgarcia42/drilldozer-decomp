#include "engine_4bb78.h"
#include "engine_4804c.h"

#define LOCK_ALL 3

#define MUSIC_LAUNCHER_FIGHT 340

#define SOUND_BOMB_LAUNCH    27
#define SOUND_BOMB_DEFUSED   62
#define SOUND_BOMB_JUMP      120
#define SOUND_BOMB_TICK      204
#define SOUND_BOMB_LAND      267
#define SOUND_BOMB_EXPLODE   290

#define PALETTE_BOMB_LEFT    23
#define PALETTE_BOMB_RIGHT   127

#define OBJ_VRAM_ADDR(tile) ((void *)(0x06010000 + (tile) * 32))
#define OBJ_PALETTE_COLOR(paletteNum, color) (((paletteNum) * 16) | (0x100 + (color)))

#define MATRIX_NUM(sprite) ((sprite)->oam.bits.matrixNum)

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern s32 GameState_AreTasksStopped(struct GameState *gs);
extern void Sub_08006BF4(struct SpriteObj *sprite, u32 affineMode);                 // Allocate a matrix
extern void Sub_0800B254(struct GameState *gs, u32 mask);                           // Set lock flags
extern void Sub_0800B260(struct GameState *gs, u32 mask);                           // Clear lock flags
extern bool32 Sub_0800FDE4(struct GameState *gs);
extern s32 Sub_080175A8(struct GameState *gs);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);  // Fade
extern u8 Sub_08019B88(void);                                                       // Fade active?
extern void Sub_08019D3C(const u16 *colors, u16 offset, u32 size);
extern void Sub_08019D9C(u16 offset, u8 count, u8 level, u16 color);                // Blend palette
extern void Sub_0802A920(struct GameState *gs, const struct MapOffset *pos, u8 gear);
extern void Sub_0802E7C4(struct GameState *gs, struct MapOffset *out);
extern bool32 Sub_0802F478(struct GameState *gs);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern s32 Sub_080304C8(struct GameState *gs);
extern void Sub_080323AC(struct GameState *gs, s32 speedX, s32 speedY);
extern void Sub_0806763C(struct GameState *gs, s32 arg1, s32 arg2);
extern void Sub_0806B810(struct GameState *gs, s32 arg1);
extern s32 Sub_0806B850(void);
extern void Sub_0804CEDC(struct GameState *gs, const struct MapOffset *pos, s32 arg2, s32 arg3);
extern bool32 Sub_0804CF30(void);

// --------------------------------------------------------- Countdown bomb

// 0x0804BB78
void Sub_0804BB78(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct CountdownBomb *bomb = ENEMY_WORK(enemy, CountdownBomb);
    s32 pos = 0;
    s32 index;
    s32 handlePos;
    s32 direction;

    bomb->launcher = Sub_0801BC0C(&pos, ENEMY_TYPE_BOMB_LAUNCHER);
    Sub_08012C08(&enemy->body, &enemy->pos, 10, 10);
    enemy->drillRect = enemy->hitRect = enemy->body;
    if (enemy->typeId == ENEMY_TYPE_BOMB_LEFT)
        enemy->direction = 3;
    else
        enemy->direction = 2;

    if (spawn->param == 0)
        bomb->kind = 0;
    else
        bomb->kind = Random() & 1;
    bomb->digitHidden = TRUE;

    switch (spawn->param)
    {
    case 0:
        handlePos = gUnk_082EC0F0.handlePos;
        bomb->time = gUnk_082EC0F0.time;
        break;
    case 1:
        index = Mod(Random(), 4);
        handlePos = gUnk_082EC0F4[index].handlePos;
        bomb->time = gUnk_082EC0F4[index].time;
        break;
    case 2:
        index = Mod(Random(), 5);
        handlePos = gUnk_082EC104[index].handlePos;
        bomb->time = gUnk_082EC104[index].time;
        break;
    default:
        index = Mod(Random(), 5);
        handlePos = gUnk_082EC118[index].handlePos;
        bomb->time = gUnk_082EC118[index].time;
        break;
    }
    bomb->time--;
    Sub_0804C570(enemy, bomb);
    Sub_0804C7F4(bomb);
    Sub_0804C6A8(enemy, bomb);

    if (enemy->typeId == ENEMY_TYPE_BOMB_LEFT)
    {
        direction = bomb->kind == 0 ? 3 : 2;
    }
    else
    {
        switch (bomb->kind)
        {
        case 0:
            direction = 1;
            break;
        default:
            direction = 0;
            break;
        }
    }
    bomb->handle = Sub_0801B2C4(enemy, ENEMY_TYPE_BOMB_HANDLE, (u16)((direction << 8) | handlePos), enemy->spawnPos.x, enemy->spawnPos.y);
    ENEMY_WORK(bomb->handle, BombHandle)->bomb = enemy;
    Sub_0804CCC8(enemy);
    Sub_08029E54(SOUND_BOMB_LAUNCH);
}

// 0x0804BCBC
void Sub_0804BCBC(struct Enemy *enemy)
{
    struct CountdownBomb *bomb = ENEMY_WORK(enemy, CountdownBomb);
    struct BombLauncher *launcher = ENEMY_WORK(bomb->launcher, BombLauncher);
    s32 phase;

    // Everything waits while another bomb explodes
    if (!bomb->exploding && launcher->exploding)
    {
        Sub_0804C6A8(enemy, bomb);
        return;
    }

    phase = gUnk_082EE898[ENEMY_PHASE(enemy)](enemy, bomb);
    if (phase >= 0)
    {
        ENEMY_STEP(enemy) = 0;
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_PHASE(enemy) = phase;
    }
    else if (phase == BOMB_PHASE_REMOVED)
    {
        return;
    }

    if (!SpriteAffine_IsEnded(MATRIX_NUM(bomb->body)))
    {
        if (enemy->direction == 3)
            SpriteAffine_Update(MATRIX_NUM(bomb->body), gUnk_082EE870[bomb->affineAnim]);
        else
            SpriteAffine_Update(MATRIX_NUM(bomb->body), gUnk_082EE87C[bomb->affineAnim]);
    }
    if (!SpriteAffine_IsEnded(MATRIX_NUM(bomb->digit)))
        SpriteAffine_Update(MATRIX_NUM(bomb->digit), gUnk_082EE870[bomb->affineAnim]);

    if (bomb->digitFlash > 0)
    {
        bomb->digitFlash -= 0x200;
        if (bomb->digitFlash < 0)
            bomb->digitFlash = 0;
    }

    if (bomb->glowing == TRUE)
    {
        if (!bomb->glowFading)
        {
            bomb->glow += gUnk_082EC164[ENEMY_ANIM(enemy)];
            if (bomb->glow >= 0x1100)
            {
                bomb->glow = 0x1000;
                bomb->glowFading = TRUE;
            }
        }
        else
        {
            bomb->glow -= gUnk_082EC164[ENEMY_ANIM(enemy)];
            if (bomb->glow < 0)
            {
                bomb->glow = 0xFF;
                bomb->glowFading = FALSE;
            }
        }
    }

    bomb->shake ^= 1;
    Sub_0804C6A8(enemy, bomb);
    Sub_0804CCC8(enemy);
}

// 0x0804BE5C
void Sub_0804BE5C(struct Enemy *enemy)
{
    struct CountdownBomb *bomb = ENEMY_WORK(enemy, CountdownBomb);

    Sprite_ResetMatrix(MATRIX_NUM(bomb->body));
    Sprite_ResetMatrix(MATRIX_NUM(bomb->digit));
    Sub_0801B064(bomb->body);
    Sub_0801B064(bomb->digit);
    Sub_0801B1C4(bomb->handle);
}

// 0x0804BE98
// Touching the player sets the bomb off.
u32 Sub_0804BE98(struct Enemy *enemy)
{
    struct CountdownBomb *bomb = ENEMY_WORK(enemy, CountdownBomb);

    if (!bomb->exploding)
    {
        ENEMY_STEP(enemy) = 0;
        ENEMY_COUNT2(enemy) = 0;
        ENEMY_PHASE(enemy) = BOMB_PHASE_EXPLODE;
    }
    return 0;
}

// 0x0804BEC4
void Sub_0804BEC4(struct Enemy *enemy)
{
    struct CountdownBomb *bomb = ENEMY_WORK(enemy, CountdownBomb);

    Sub_0801BF48(&bomb->savedBody, bomb->body);
    Sub_0801BF68(&bomb->savedBodyAffine, MATRIX_NUM(bomb->body));
    Sub_0801BF68(&bomb->savedDigitAffine, MATRIX_NUM(bomb->digit));
    Sprite_ResetMatrix(MATRIX_NUM(bomb->body));
    Sprite_ResetMatrix(MATRIX_NUM(bomb->digit));
    Sub_0801B064(bomb->body);
    Sub_0801B064(bomb->digit);
}

// 0x0804BF28
void Sub_0804BF28(struct Enemy *enemy)
{
    struct CountdownBomb *bomb = ENEMY_WORK(enemy, CountdownBomb);

    Sub_0804C570(enemy, bomb);
    Sub_0801BF58(&bomb->savedBody, bomb->body);
    if (bomb->bodyAnim == BOMB_BODY_CLOSED)
        SpriteAnim_ApplyFrame(bomb->body, gUnk_082EE75C);
    else if (bomb->bodyAnim == BOMB_BODY_ARMED)
        SpriteAnim_ApplyFrame(bomb->body, gUnk_082EE770);
    else
        SpriteAnim_ApplyFrame(bomb->body, gUnk_082EE778);
    Sub_0804C7F4(bomb);
    Sub_0804C6A8(enemy, bomb);
    Sub_0801BF7C(&bomb->savedBodyAffine, MATRIX_NUM(bomb->body));
    Sub_0801BF7C(&bomb->savedDigitAffine, MATRIX_NUM(bomb->digit));
    SpriteAffine_RestoreAndApplyInverse(MATRIX_NUM(bomb->body), &bomb->savedBodyAffine);
    SpriteAffine_RestoreAndApplyInverse(MATRIX_NUM(bomb->digit), &bomb->savedDigitAffine);
}

// 0x0804BFD0
s32 Sub_0804BFD0(struct Enemy *enemy, struct CountdownBomb *bomb)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        if (Sub_0801CE10(enemy) == TRUE)
        {
            Sub_08029E54(SOUND_BOMB_LAND);
            Sub_0801CEB8(enemy, -0x60000);
            Sub_0804C874(enemy, bomb, 1);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 1:
        if (Sub_0801CE78(enemy, 0x60000, 0x10000) == TRUE)
            ENEMY_STEP(enemy)++;
        break;
    case 2:
        SpriteAnim_Update(bomb->body, gUnk_082EE75C);
        if (bomb->body->anim.event == ANIM_EVENT_END)
        {
            Sub_0804C874(enemy, bomb, 2);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        if (SpriteAffine_IsEnded(MATRIX_NUM(bomb->body)))
        {
            SpriteAnim_Start(bomb->body, 0, 0);
            SpriteAnim_Update(bomb->body, gUnk_082EE770);
            bomb->bodyAnim = BOMB_BODY_ARMED;
            ENEMY_WORK(bomb->handle, BombHandle)->activated = TRUE;
            ENEMY_STEP(enemy)++;
        }
        break;
    default:
        if (ENEMY_WORK(bomb->handle, BombHandle)->ready)
        {
            ENEMY_ANIM(enemy) = bomb->time / FRAMES_PER_SECOND;
            bomb->digitFlash = 0x1200;
            Sub_08029E54(SOUND_BOMB_TICK);
            bomb->glowing = TRUE;
            bomb->digitHidden = FALSE;
            bomb->handleActive = TRUE;
            return BOMB_PHASE_TICK;
        }
        break;
    }
    return BOMB_PHASE_CONTINUE;
}

// 0x0804C0E0
s32 Sub_0804C0E0(struct Enemy *enemy, struct CountdownBomb *bomb)
{
    struct BombHandle *handle = ENEMY_WORK(bomb->handle, BombHandle);

    bomb->body->offsetX = 0;
    bomb->digit->offsetX = 0;
    bomb->body->offsetY = 0;
    bomb->digit->offsetY = 0;

    if (Sub_0804C834(enemy, bomb) == TRUE)
        return BOMB_PHASE_EXPLODE;
    bomb->handleTorn = handle->torn;
    if (bomb->handleTorn)
        return BOMB_PHASE_DEFUSED;

    if (handle->pulled)
    {
        if (bomb->shake)
        {
            bomb->body->offsetX = 1;
            bomb->digit->offsetX = 1;
        }
        if (Sub_080175A8(enemy->gs) != 2)
        {
            struct MapOffset drill;

            Sub_0802E7C4(enemy->gs, &drill);
            bomb->body->offsetY = drill.y - enemy->pos.y - 1;
            bomb->digit->offsetY = drill.y - enemy->pos.y - 1;
        }
    }
    else if (handle->pushed)
    {
        return BOMB_PHASE_HANDLE_FREE;
    }
    return BOMB_PHASE_CONTINUE;
}

// 0x0804C190
// The handle was pushed instead of pulled: the bomb jumps off the drill.
s32 Sub_0804C190(struct Enemy *enemy, struct CountdownBomb *bomb)
{
    struct MapOffset drill;

    if (Sub_0804C834(enemy, bomb) == TRUE)
        return BOMB_PHASE_EXPLODE;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        bomb->handleActive = FALSE;
        if (Sub_080175A8(enemy->gs) != 2)
        {
            Sub_0802E7C4(enemy->gs, &drill);
            bomb->body->offsetY = drill.y - enemy->pos.y - 1;
            bomb->digit->offsetY = drill.y - enemy->pos.y - 1;
        }
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (bomb->shake)
        {
            bomb->body->offsetX = 1;
            bomb->digit->offsetX = 1;
        }
        else
        {
            bomb->body->offsetX = 0;
            bomb->digit->offsetX = 0;
        }
        ENEMY_COUNT2(enemy)++;
        if (Sub_080175A8(enemy->gs) == 2 || ENEMY_COUNT2(enemy) == 10)
        {
            bomb->body->offsetX = 0;
            bomb->digit->offsetX = 0;
            enemy->pos.y += bomb->body->offsetY;
            bomb->body->offsetY = 0;
            bomb->digit->offsetY = 0;
            ENEMY_COUNT2(enemy) = 0;
            Sub_0801CEB8(enemy, -0x60000);
            Sub_08029E54(SOUND_BOMB_JUMP);
            Sub_0802E7C4(enemy->gs, &drill);
            Sub_0802A920(enemy->gs, &drill, Player_GetDrillGear(enemy->gs));
            Sub_0802A920(enemy->gs, &drill, Player_GetDrillGear(enemy->gs));
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        if (Sub_0801CE78(enemy, 0x60000, 0x10000) == TRUE)
        {
            Sub_0801CEB8(enemy, -0x30000);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        if (Sub_0801CE78(enemy, 0x60000, 0x10000) == TRUE)
        {
            bomb->handleActive = TRUE;
            return BOMB_PHASE_TICK;
        }
        break;
    }
    return BOMB_PHASE_CONTINUE;
}

// 0x0804C304
s32 Sub_0804C304(struct Enemy *enemy, struct CountdownBomb *bomb)
{
    struct BombLauncher *launcher = ENEMY_WORK(bomb->launcher, BombLauncher);
    struct MapRect camera;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        launcher->exploding = TRUE;
        bomb->exploding = TRUE;
        Sub_0800B254(enemy->gs, LOCK_ALL);
        Sub_0804CE48();
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        Sub_08019084(-1, 4, 5, 0, 31);
        ENEMY_STEP(enemy)++;
        break;
    case 2:
        if (Mod(ENEMY_TIMER(enemy), 3) == 0)
        {
            Sub_0800E014(enemy->gs, &camera);
            Sub_08029E54(SOUND_BOMB_EXPLODE);
            {
                struct MapOffset pos = {
                    camera.left + gUnk_082EC134[ENEMY_COUNT2(enemy)].x,
                    camera.top + gUnk_082EC134[ENEMY_COUNT2(enemy)].y
                };

                Sub_0804CEDC(enemy->gs, &pos, 0, 0);
            }
            ENEMY_COUNT2(enemy)++;
            if (ENEMY_COUNT2(enemy) == 5)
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
        if (Sub_0804CF30() == TRUE)
            ENEMY_STEP(enemy)++;
        break;
    default:
        if (!Sub_08019B88())
        {
            launcher->exploding = FALSE;
            Sub_0804CE8C();
            Sub_0800B260(enemy->gs, LOCK_ALL);
            Sub_08048490(enemy->gs, -Sub_0801C084(enemy, 0), &enemy->body, 0);
            return BOMB_PHASE_REMOVE;
        }
        break;
    }
    return BOMB_PHASE_CONTINUE;
}

// 0x0804C464
s32 Sub_0804C464(struct Enemy *enemy, struct CountdownBomb *bomb)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08029E54(SOUND_BOMB_DEFUSED);
        enemy->pos.x += bomb->body->offsetX;
        enemy->pos.y += bomb->body->offsetY;
        bomb->body->offsetX = 0;
        bomb->body->offsetY = 0;
        Sub_0801CD90(enemy, &gUnk_082EC148, &ENEMY_COUNT2(enemy), 1);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (Sub_0801CCF0(enemy, &gUnk_082EC148, &ENEMY_COUNT2(enemy), 2) == TRUE)
        {
            Sub_08029E54(SOUND_BOMB_LAND);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        if (++ENEMY_COUNT2(enemy) > 4)
        {
            SpriteAnim_Start(bomb->body, 0, 0);
            SpriteAnim_Update(bomb->body, gUnk_082EE778);
            bomb->offsetY ^= -2;
            bomb->bodyAnim = BOMB_BODY_DEFUSED;
            bomb->defused = TRUE;
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        if (ENEMY_COUNT2(enemy) <= 3)
            bomb->offsetY ^= -2;
        else
            bomb->offsetY = 0;
        if (++ENEMY_COUNT2(enemy) > 30)
            return BOMB_PHASE_REMOVE;
        break;
    }
    return BOMB_PHASE_CONTINUE;
}

// 0x0804C560
s32 Sub_0804C560(struct Enemy *enemy, struct CountdownBomb *bomb)
{
    Sub_0801B1C4(enemy);
    return BOMB_PHASE_REMOVED;
}

// 0x0804C570
void Sub_0804C570(struct Enemy *enemy, struct CountdownBomb *bomb)
{
    s32 paletteId;
    u32 paletteNum;

    bomb->body = Sub_0801AF20(enemy, 2);
    bomb->digit = Sub_0801AF20(enemy, 0);
    bomb->body->priority = 126;
    bomb->digit->priority = 125;
    if (bomb->kind == 0)
    {
        bomb->body->tiles = gUnk_082EE63C;
        bomb->digit->tiles = gUnk_082EE69C;
    }
    else
    {
        bomb->body->tiles = gUnk_082EE66C;
        bomb->digit->tiles = gUnk_082EE6EC;
    }

    paletteId = enemy->typeId == ENEMY_TYPE_BOMB_LEFT ? PALETTE_BOMB_LEFT : PALETTE_BOMB_RIGHT;
    paletteNum = Sub_08012810(paletteId);
    Sub_08019D3C(Sub_0801CEF8(paletteId), paletteNum * 16 + 0x100, 32);
    bomb->body->oam.bits.paletteNum = paletteNum;
    bomb->digit->oam.bits.paletteNum = paletteNum;
    SpriteAnim_Start(bomb->body, 0, 0);
    SpriteAnim_Start(bomb->digit, 0, 0);
    SpriteAnim_Update(bomb->body, gUnk_082EE75C);
    Sub_08006BF4(bomb->body, 3);
    Sub_08006BF4(bomb->digit, 3);
    if (enemy->direction == 3)
        SpriteAffine_Update(MATRIX_NUM(bomb->body), gUnk_082EE870[bomb->affineAnim]);
    else
        SpriteAffine_Update(MATRIX_NUM(bomb->body), gUnk_082EE87C[bomb->affineAnim]);
    SpriteAffine_Update(MATRIX_NUM(bomb->digit), gUnk_082EE870[bomb->affineAnim]);
}

// 0x0804C6A8
void Sub_0804C6A8(struct Enemy *enemy, struct CountdownBomb *bomb)
{
    Sub_08012C08(&enemy->body, &enemy->pos, 10, 10);
    enemy->drillRect = enemy->hitRect = enemy->body;

    bomb->body->x = enemy->pos.x;
    bomb->body->y = enemy->pos.y + bomb->offsetY;
    bomb->digit->x = enemy->pos.x;
    bomb->digit->y = enemy->pos.y + bomb->offsetY;
    if (enemy->direction == 2)
        bomb->digit->x++;

    if (bomb->exploding || !Sub_0800DDD4(enemy->gs, &enemy->body))
    {
        bomb->body->hidden = TRUE;
        bomb->digit->hidden = TRUE;
    }
    else
    {
        bomb->body->hidden = FALSE;
        if (!bomb->digitHidden)
            bomb->digit->hidden = FALSE;
        else
            bomb->digit->hidden = TRUE;
    }

    Sub_08019D9C(OBJ_PALETTE_COLOR(bomb->digit->oam.bits.paletteNum, 7), 2, bomb->digitFlash >> 8, 30);
    if (bomb->kind == 0)
        Sub_08019D9C(OBJ_PALETTE_COLOR(bomb->body->oam.bits.paletteNum, 2), 2, bomb->glow >> 8, 0x7FFF);
    else
        Sub_08019D9C(OBJ_PALETTE_COLOR(bomb->body->oam.bits.paletteNum, 4), 2, bomb->glow >> 8, 0x7FFF);
}

// 0x0804C7B8
bool32 Sub_0804C7B8(struct Enemy *enemy, struct CountdownBomb *bomb)
{
    if (Div(bomb->time, FRAMES_PER_SECOND) != ENEMY_ANIM(enemy))
    {
        Sub_08029E54(SOUND_BOMB_TICK);
        ENEMY_ANIM(enemy) = bomb->time / FRAMES_PER_SECOND;
        Sub_0804C7F4(bomb);
        return TRUE;
    }
    return FALSE;
}

// 0x0804C7F4
// Loads the digit for the seconds left.
void Sub_0804C7F4(struct CountdownBomb *bomb)
{
    s32 seconds = Div(bomb->time, FRAMES_PER_SECOND);
    const struct SpriteFrameTiles *frame;

    if (seconds > 9)
        seconds = 9;
    else if (seconds < 0)
        seconds = 0;
    frame = &bomb->digit->tiles[seconds];
    Dma_RequestCopy(frame->tiles, OBJ_VRAM_ADDR(bomb->digit->tileNum), frame->size, 1);
}

// 0x0804C834
// Returns TRUE when the time is up.
bool32 Sub_0804C834(struct Enemy *enemy, struct CountdownBomb *bomb)
{
    struct BombLauncher *launcher = ENEMY_WORK(bomb->launcher, BombLauncher);

    if (!launcher->exploding)
    {
        bomb->time--;
        if (Sub_0804C7B8(enemy, bomb) == TRUE)
            bomb->digitFlash = 0x1200;
    }
    if (bomb->time <= 0)
        return TRUE;
    return FALSE;
}

// 0x0804C874
void Sub_0804C874(struct Enemy *enemy, struct CountdownBomb *bomb, u32 anim)
{
    bomb->affineAnim = anim;
    SpriteAffine_Start(MATRIX_NUM(bomb->body), 0, 0);
    SpriteAffine_Start(MATRIX_NUM(bomb->digit), 0, 0);
}

// ----------------------------------------------------------------- Handle

// 0x0804C8A4
void Sub_0804C8A4(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BombHandle *handle = ENEMY_WORK(enemy, BombHandle);
    s8 side;
    s8 dir;

    Sub_0804CBEC(enemy, handle);
    SpriteAnim_Start(handle->mover.sprite, 0, 0);
    SpriteAnim_Update(handle->mover.sprite, gUnk_082C42F0);
    Sub_08045124(spawn->param >> 8, &side, &dir);
    Sub_0804503C(enemy, &handle->mover, side, dir, gUnk_082EC0EC[(u8)spawn->param], 240, 10);
    Sub_08012C08(&enemy->body, &enemy->pos, 7, 3);
    ENEMY_SYNC_RECTS(enemy);
}

// 0x0804C92C
void Sub_0804C92C(struct Enemy *enemy)
{
    struct BombHandle *handle = ENEMY_WORK(enemy, BombHandle);

    handle->pulled = FALSE;
    handle->pushed = FALSE;
    if (handle->gone)
    {
        handle->mover.sprite->hidden = TRUE;
        return;
    }

    switch (ENEMY_PHASE(enemy))
    {
    case HANDLE_PHASE_INACTIVE:
        Sub_0804CC84(enemy);
        Sub_08044E08(enemy, &handle->mover);
        if (handle->activated)
            ENEMY_PHASE(enemy) = HANDLE_PHASE_WIGGLE;
        break;
    case HANDLE_PHASE_WIGGLE:
        handle->wiggleTimer++;
        if (handle->wiggleTimer % 3 == 0)
        {
            // Both directions use the same offset
            if (Sub_08044FBC(&handle->mover) > 75)
            {
                if (enemy->direction == 3)
                    handle->offsetX = -2;
                else
                    handle->offsetX = -2;
            }
            else
            {
                if (enemy->direction == 3)
                    handle->offsetX = 2;
                else
                    handle->offsetX = 2;
            }
        }
        else
        {
            handle->offsetX = 0;
            if (handle->wiggleTimer > 10)
            {
                handle->ready = TRUE;
                handle->activated = FALSE;
                ENEMY_PHASE(enemy) = HANDLE_PHASE_READY;
            }
        }
        Sub_0804CC84(enemy);
        Sub_08044E08(enemy, &handle->mover);
        break;
    case HANDLE_PHASE_READY:
        Sub_0804CC84(enemy);
        Sub_08044E08(enemy, &handle->mover);
        break;
    case HANDLE_PHASE_TORN:
        if (enemy->flags & 8)
            enemy->flags ^= 8;
        Sub_0801CC44(enemy, &ENEMY_WAIT(enemy));
        enemy->speed.x.fixed = -enemy->speed.x.fixed;
        ENEMY_PHASE(enemy) = HANDLE_PHASE_FALL;
        break;
    case HANDLE_PHASE_FALL:
        if (Sub_0801CAFC(enemy, &ENEMY_WAIT(enemy)) == TRUE)
        {
            ENEMY_WAIT(enemy) = 0;
            ENEMY_PHASE(enemy) = HANDLE_PHASE_GONE;
        }
        break;
    case HANDLE_PHASE_GONE:
    default:
        if (++ENEMY_TIMER(enemy) == 20)
            handle->gone = TRUE;
        break;
    }
    Sub_0804CC0C(enemy, handle);
    Sub_0801C010(enemy, (u32)&handle->flash);
}

// 0x0804CA9C
void Sub_0804CA9C(struct Enemy *enemy)
{
    Sub_08044E64(&ENEMY_WORK(enemy, BombHandle)->mover);
}

// 0x0804CAA8
u32 Sub_0804CAA8(struct Enemy *enemy, struct DrillHit *hit)
{
    struct BombHandle *handle = ENEMY_WORK(enemy, BombHandle);
    struct CountdownBomb *bomb = ENEMY_WORK(handle->bomb, CountdownBomb);
    u32 side = hit->side;

    if (!bomb->handleActive)
        return 0;
    if (bomb->exploding)
        return 0;
    if (ENEMY_PHASE(enemy) == HANDLE_PHASE_READY)
    {
        Sub_0801BFC0(enemy, (u32)&handle->flash, TRUE);
        if (hit->direction >= 2u)
        {
            s32 playerDirection = Sub_080304C8(enemy->gs);

            if (enemy->direction != playerDirection)
            {
                if (Sub_08045104(enemy, &handle->mover, side) == TRUE)
                {
                    handle->pushed = TRUE;
                }
                else
                {
                    s32 gear;
                    s32 frameCount;
                    s32 frame;

                    handle->pulled = TRUE;
                    gear = Player_GetDrillGear(enemy->gs);
                    frameCount = 2;
                    if (side == 1)
                        frameCount = 3;
                    frame = Sub_08045014(&handle->mover, 1);
                    if (Sub_08044FBC(&handle->mover) == 100 && frame != frameCount)
                        return 0;

                    Sub_08044E70(&handle->mover, 3, gUnk_082C4310[gear], 2, frameCount);
                    Sub_08044FD8(enemy, &handle->mover, gear, side, 1);
                    if (Sub_08044FBC(&handle->mover) == 0)
                    {
                        Sub_0801BE08(handle->bomb);
                        ENEMY_PHASE(enemy) = HANDLE_PHASE_TORN;
                        handle->torn = TRUE;
                    }
                }
            }
        }
    }
    return 0;
}

// 0x0804CBBC
void Sub_0804CBBC(struct Enemy *enemy)
{
    Sub_08044E64(&ENEMY_WORK(enemy, BombHandle)->mover);
}

// 0x0804CBC8
void Sub_0804CBC8(struct Enemy *enemy)
{
    struct BombHandle *handle = ENEMY_WORK(enemy, BombHandle);

    Sub_0804CBEC(enemy, handle);
    Sub_08044E30(&handle->mover);
    Sub_0804CC0C(enemy, handle);
}

// 0x0804CBEC
void Sub_0804CBEC(struct Enemy *enemy, struct BombHandle *handle)
{
    handle->mover.sprite = Sub_0801AF20(enemy, 1);
    handle->mover.sprite->priority = 127;
    Sub_0804CC84(enemy);
}

// 0x0804CC0C
void Sub_0804CC0C(struct Enemy *enemy, struct BombHandle *handle)
{
    struct CountdownBomb *bomb = ENEMY_WORK(handle->bomb, CountdownBomb);
    struct SpriteObj *sprite = handle->mover.sprite;

    Sub_08012C08(&enemy->body, &enemy->pos, 7, 3);
    ENEMY_SYNC_RECTS(enemy);
    sprite->x = enemy->pos.x + handle->offsetX;
    sprite->y = enemy->pos.y;

    if (!bomb->exploding)
    {
        if (bomb->digit->hidden == TRUE && !handle->activated)
            sprite->hidden = TRUE;
        else if (Sub_0800DDD4(enemy->gs, &enemy->body) == TRUE)
            sprite->hidden = FALSE;
        else
            sprite->hidden = TRUE;
    }
    else
    {
        sprite->hidden = TRUE;
    }
}

// 0x0804CC84
void Sub_0804CC84(struct Enemy *enemy)
{
    struct BombHandle *handle = ENEMY_WORK(enemy, BombHandle);

    Sub_080450C0(enemy, &handle->mover, 0);
    if (enemy->direction == 2)
        handle->mover.sprite->oam.bits.matrixNum = 0;
    else
        handle->mover.sprite->oam.bits.matrixNum = 8;
}

// 0x0804CCC8
// Keeps the handle attached to the bomb.
void Sub_0804CCC8(struct Enemy *enemy)
{
    struct CountdownBomb *bomb = ENEMY_WORK(enemy, CountdownBomb);
    struct Enemy *handleEnemy = bomb->handle;
    struct BombHandle *handle = ENEMY_WORK(handleEnemy, BombHandle);
    s32 distanceX, distanceY;

    if (!handle->torn)
    {
        handleEnemy->direction = enemy->direction;
        Sub_080450C0(handleEnemy, &handle->mover, 0);
        // FAKEMATCH: the zero Y distance is only there for the operand order
        distanceY = 0;
        distanceX = handleEnemy->direction == 2 ? -18 : 19;
        handleEnemy->spawnPos.x = enemy->pos.x + distanceX + bomb->body->offsetX;
        handleEnemy->spawnPos.y = enemy->pos.y + distanceY + bomb->body->offsetY;
        Sub_08044E8C(handleEnemy, &handle->mover);
    }
}

// --------------------------------------------------------- Launcher fight

// 0x0804CD34
void Sub_0804CD34(struct Task *task, struct LauncherIntro *intro)
{
    if (GameState_AreTasksStopped(intro->gs) == TRUE)
    {
        Free(intro);
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(intro->gs, 0x20) == TRUE)
        return;

    switch (intro->step)
    {
    case 0:
        if (Sub_0800FDE4(intro->gs) == TRUE)
        {
            Sub_0800B380(intro->gs, TRUE);
            Sub_0806763C(intro->gs, 1, 0);
            Sub_08010E20(intro->gs);
            Sub_08017780(intro->gs);
            Sub_0802FF64(intro->gs, 0);
            if (!Sub_0802F478(intro->gs))
                Sub_080323AC(intro->gs, 0, 0);
            intro->step++;
        }
        break;
    case 1:
        if (Sub_0802F478(intro->gs) == TRUE)
            intro->step++;
        break;
    case 2:
        if (++intro->timer > 110)
        {
            Sub_0800B254(intro->gs, 8);
            GameState_InitStickyLockFlags(intro->gs, 8);
            Sub_0806B810(intro->gs, 6);
            intro->timer = 0;
            intro->step++;
        }
        break;
    case 3:
        if (Sub_0806B850() == 0)
            intro->step++;
        break;
    default:
        Sub_0806763C(intro->gs, 0, 0);
        GameState_ResetStickyLockFlags(intro->gs);
        Sub_0800B260(intro->gs, 8);
        Sub_080762F8(intro->gs, MUSIC_LAUNCHER_FIGHT);
        Sub_0800B380(intro->gs, FALSE);
        Sub_08010E10(intro->gs);
        Free(intro);
        Task_Destroy(task);
        break;
    }
}

// 0x0804CE48
// Disables the enemies of types 182 and 183.
void Sub_0804CE48(void)
{
    struct Enemy *enemy;
    s32 pos = 0;

    while ((enemy = Sub_0801BC0C(&pos, 182)) != NULL)
        enemy->state |= ENEMY_STATE_DISABLED;

    pos = 0;
    while ((enemy = Sub_0801BC0C(&pos, 183)) != NULL)
        enemy->state |= ENEMY_STATE_DISABLED;
}

// 0x0804CE8C
void Sub_0804CE8C(void)
{
    struct Enemy *enemy;
    s32 pos = 0;

    while ((enemy = Sub_0801BC0C(&pos, 182)) != NULL)
        enemy->state &= ~ENEMY_STATE_DISABLED;

    pos = 0;
    while ((enemy = Sub_0801BC0C(&pos, 183)) != NULL)
        enemy->state &= ~ENEMY_STATE_DISABLED;
}
