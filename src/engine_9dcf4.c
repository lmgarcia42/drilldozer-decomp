#include "engine_9dcf4.h"

#define SOUND_HIT_FLOOR         0x01
#define SOUND_FALL              0x55
#define SOUND_SWEEP_RIGHT       0x67
#define SOUND_SLAM              0x68
#define SOUND_SWING             0x69
#define SOUND_FLASH             0x83
#define SOUND_DRILLED           0x8D
#define SOUND_SWEEP_LEFT        0xBF

#define HAND_PRIORITY           0x96
#define CHAIN_PRIORITY          0x97
#define PALETTE_CHAIN           0x78
#define CHAIN_TILES_SIZE        0x200
#define OBJ_PALETTE_START       0x100
#define COLOR_WHITE             0x7FFF

#define FLOOR_Y                 304
#define FLOOR_MARGIN            12
#define DISSOLVE_END            0xF8
#define MAX_SWEEP_SPEED         0x60000
#define MIN_SWEEP_SPEED         0x10000

#define OBJ_TILE_VRAM(tileNum) ((u8 *)0x06010000 + (tileNum) * 32)

#define ABS(x) ((x) < 0 ? -(x) : (x))

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void Sub_08006BF4(struct SpriteObj *sprite, u32 affineMode);
extern void Sub_0800B380(struct GameState *gs, u32 value);
extern void Sub_0800FCD8(struct GameState *gs, struct MapRect *out);        // Room area
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);  // Shake the screen
extern void Sub_08011728(struct GameState *gs, s16 *outX, s16 *outY);       // Player position
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);      // Center of the player
extern u32 Sub_08012904(u16 type);                                          // Palette of an enemy type
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);  // Start a palette fade
extern u8 Sub_08019B88(void);                                               // Is a fade running
extern void Sub_08019D9C(u16 offset, u8 count, u8 level, u16 color);        // Blend palette
extern bool32 Sub_0802F478(struct GameState *gs);                           // Is the player on the ground
extern s32 Sub_080304C8(struct GameState *gs);                              // Direction the player faces
extern bool32 Sub_08048450(struct GameState *gs, s32 amount, const struct MapRect *rect, s32 arg3);
extern u16 Sub_08048684(void);                                              // Allocate tiles
extern void Sub_08049114(s16 *xs, s16 *ys, s32 count, s16 targetX, s16 targetY, s16 speed, s16 maxLength, s32 iterations);
extern void *Sub_080561FC(struct Enemy *enemy);                             // Player that holds the enemy
extern void Sub_0809F844(struct Task *task, void *data);

// 0x0809DCF4
void Sub_0809DCF4(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct ChainBossHand *work = ENEMY_WORK(enemy, ChainBossHand);

    Sub_0809F130(enemy, work);
    Sub_0809F1AC(enemy, work, FALSE);
    Sub_0809F154(enemy, work);
    Sub_0809F21C(enemy, work, FALSE);
    Sub_0809F1F4(enemy, work, 0);
    Sub_0809F22C(enemy, work, HAND_PHASE_INTRO);
}

// 0x0809DD38
void Sub_0809DD38(struct Enemy *enemy)
{
    struct ChainBossHand *work = ENEMY_WORK(enemy, ChainBossHand);
    u32 result;

    enemy->prevPos = enemy->pos;
    work->boss->handHitFloor = FALSE;
    if (!work->isDead && Sub_0809F79C(work->boss) == TRUE)
        Sub_0809F22C(enemy, work, HAND_PHASE_KILLED);
    else if (ENEMY_PHASE(enemy) != HAND_PHASE_RELEASE && !work->isDead && ENEMY_PHASE(enemy) != HAND_PHASE_STUNNED
          && Sub_0809F780(work->boss) == TRUE)
        Sub_0809F22C(enemy, work, HAND_PHASE_STUNNED);

    result = gUnk_083F3DC0[ENEMY_PHASE(enemy)](enemy, work);
    if (result == HAND_DELETE)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    if (result != HAND_CONTINUE)
        Sub_0809F22C(enemy, work, result);
    Sub_0809F154(enemy, work);
    Sub_0809F1AC(enemy, work, FALSE);
    Sub_0809F624(work->boss, &enemy->pos);
    Sub_0809F658(work->boss, work->shakeX, work->hidden);
    Sub_0801C010(enemy, (u32)&work->flash);
}

// 0x0809DE18
u32 Sub_0809DE18(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct ChainBossHand *work = ENEMY_WORK(enemy, ChainBossHand);

    if (work->isDead || work->isHarmless)
        return 0;

    Sub_0801C128(enemy, hit, 0);
    return 1;
}

// 0x0809DE50
u32 Sub_0809DE50(struct Enemy *enemy, struct DrillHit *hit)
{
    struct ChainBossHand *work = ENEMY_WORK(enemy, ChainBossHand);
    s32 result;

    if (work->isDead || work->isHarmless)
        return 0;

    if (work->isOpen != TRUE || (result = Sub_08056294(enemy, &enemy->body)) == 0)
    {
        Sub_0801BFE4(enemy, (u32)&work->flash, FALSE);
        return 0;
    }
    if (result == 1)
        Sub_0809F22C(enemy, work, HAND_PHASE_CARRY);
    Sub_08029E54(SOUND_DRILLED);
    Sub_0801BFC0(enemy, (u32)&work->flash, TRUE);
    return 1;
}

// 0x0809DEBC
void Sub_0809DEBC(struct Enemy *enemy)
{
    struct ChainBossHand *work = ENEMY_WORK(enemy, ChainBossHand);

    Sub_0809F148(enemy, work);
    Sub_0809F5C4(work->boss);
}

// 0x0809DED4
void Sub_0809DED4(struct Enemy *enemy)
{
    struct ChainBossHand *work = ENEMY_WORK(enemy, ChainBossHand);

    work->blendLevel = 0;
    work->blendTimer = 0;
    Sub_0801BF48(&work->savedAnim, work->sprite);
    Sub_0809F148(enemy, work);
    Sub_0809F5C4(work->boss);
}

// 0x0809DF08
void Sub_0809DF08(struct Enemy *enemy)
{
    struct ChainBossHand *work = ENEMY_WORK(enemy, ChainBossHand);

    Sub_0809F130(enemy, work);
    Sub_0801BF58(&work->savedAnim, work->sprite);
    Sub_0809F1AC(enemy, work, TRUE);
    Sub_0809F154(enemy, work);
    Sub_0809F500(work->boss);
    Sub_0809F658(work->boss, work->shakeX, work->hidden);
}

// ---------------------------------------------------------------- Phases

// 0x0809DF50
u32 Sub_0809DF50(struct Enemy *enemy, struct ChainBossHand *work)
{
    work->isHarmless = TRUE;
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0809F500(work->boss);
        Sub_0809F5E4(work->boss, enemy->pos.x, enemy->pos.y);
        Sub_0809F624(work->boss, &enemy->pos);
        Sub_0809F658(work->boss, work->shakeX, work->hidden);
        work->hidden = TRUE;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (Sub_0809F7D0(work->boss) == TRUE)
        {
            Sub_0801CECC(enemy);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        work->hidden = FALSE;
        enemy->fixedPos.x.fixed += 0x80000;
        enemy->pos.x = enemy->fixedPos.x.part.pixel;
        enemy->pos.y = Sin(ENEMY_COUNT2(enemy), 0) + enemy->fixedPos.y.part.pixel;
        ENEMY_COUNT2(enemy) += 0x20;
        if (enemy->pos.x - enemy->spawnPos.x > 160)
        {
            Sub_0809F7E0(work->boss, TRUE);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    default:
        if (++ENEMY_COUNT2(enemy) > 30)
        {
            work->isHarmless = FALSE;
            work->isFirstSwing = TRUE;
            return gUnk_083F3E44[work->pattern].phases[work->patternStep];
        }
        break;
    }
    return HAND_CONTINUE;
}

// 0x0809E06C
// The core is being drilled
u32 Sub_0809E06C(struct Enemy *enemy, struct ChainBossHand *work)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        if (ENEMY_ANIM(enemy) == 6)
            Sub_0809F1F4(enemy, work, 1);
        if (Sub_0809F780(work->boss) == FALSE)
        {
            work->shakeX = 0;
            ENEMY_STEP(enemy)++;
        }
        else
        {
            work->shakeX ^= 2;
        }
        break;
    case 1:
        if (++ENEMY_COUNT2(enemy) > 30)
            return Sub_0809F4A0(enemy, work);
        break;
    }
    return HAND_CONTINUE;
}

// 0x0809E0D8
// Falls down and dissolves together with the chain
u32 Sub_0809E0D8(struct Enemy *enemy, struct ChainBossHand *work)
{
    struct MapOffset to;
    s32 row;
    s32 i;
    s32 j;
    s32 k;
    s32 palette;
    u8 *base;
    u16 *tiles;

    work->isDead = TRUE;
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0800B380(enemy->gs, TRUE);
        Sub_08010E20(enemy->gs);
        if (ENEMY_ANIM(enemy) == 6)
            Sub_0809F1F4(enemy, work, 1);
        Sub_0809F768(work->boss, &to);
        if (enemy->pos.x < to.x)
            to.x += 48;
        else
            to.x -= 48;
        to.y -= 32;
        Sub_0809F260(enemy, work, &enemy->pos, &to, 0, 0x4000, 0x50000, FALSE);
        work->dissolveRow = 63;
        Sub_0801CECC(enemy);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (Sub_0809F318(enemy, work) == TRUE)
            ENEMY_STEP(enemy)++;
        break;
    case 2:
        if (++ENEMY_COUNT2(enemy) > 120)
        {
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        if (!Sub_08019B88())
        {
            if (ENEMY_COUNT2(enemy) < 2)
            {
                Sub_08029E54(SOUND_FLASH);
                Sub_08019084(-1, 0, 10, 0, COLOR_WHITE);
                ENEMY_COUNT2(enemy)++;
            }
            else
            {
                ENEMY_TIMER(enemy) = 0;
                ENEMY_COUNT2(enemy) = 0;
                ENEMY_STEP(enemy)++;
            }
        }
        work->shakeX ^= 3;
        break;
    case 4:
        if (ENEMY_TIMER(enemy) > 30)
        {
            if (ENEMY_COUNT2(enemy) == 0)
            {
                Sub_08029E54(SOUND_FLASH);
                Sub_08019084(-1, 4, 14, 0, COLOR_WHITE);
                ENEMY_COUNT2(enemy)++;
            }
            else if (++ENEMY_COUNT2(enemy) > 30)
            {
                enemy->speed.y.fixed = 0x10000;
                ENEMY_COUNT2(enemy) = 0;
                ENEMY_STEP(enemy)++;
                Sub_08029E54(SOUND_FALL);
            }
        }
        else
        {
            ENEMY_TIMER(enemy)++;
        }
        work->shakeX ^= 3;
        break;
    case 5:
        ENEMY_COUNT2(enemy)++;
        if (work->fadeLevel < 16)
        {
            work->fadeLevel++;
            palette = Sub_080128C8(PALETTE_CHAIN);
            for (i = 0; i < 16; i++)
            {
                Sub_08019D9C(work->sprite->oam.bits.paletteNum * 16 + OBJ_PALETTE_START + i, 1, work->fadeLevel, gUnk_08234DAC[i + 16]);
                Sub_08019D9C(palette * 16 + OBJ_PALETTE_START + i, 1, work->fadeLevel, gUnk_08234DAC[i + 16]);
            }
        }
        if (work->bounces < 3 && ENEMY_COUNT2(enemy) > 20)
        {
            enemy->speed.y.fixed += 0x3000;
            enemy->fixedPos.y.fixed += enemy->speed.y.fixed;
            if (enemy->fixedPos.y.part.pixel >= work->boss->floorY - FLOOR_MARGIN)
            {
                enemy->fixedPos.y.part.pixel = work->boss->floorY - FLOOR_MARGIN;
                enemy->fixedPos.y.part.frac = 0;
                enemy->speed.y.fixed = -enemy->speed.y.fixed / 2;
                work->bounces++;
            }
            enemy->pos.y = enemy->fixedPos.y.part.pixel;
        }
        if (work->dissolveRow < DISSOLVE_END)
        {
            row = (s8)work->dissolveRow;
            for (i = 0; i < ARRAY_COUNT(gUnk_083F3CD0); i++)
            {
                if ((u32)row >= 64)
                {
                    row++;
                    continue;
                }
                base = OBJ_TILE_VRAM(work->sprite->oam.bits.tileNum);
                tiles = (u16 *)(base + (row / 8 * 0x100 + Mod(row, 8) * 4));
                for (k = 0; k < 8; k++)
                {
                    tiles[0] &= gUnk_083F3CD0[i] >> 16;
                    tiles[1] &= gUnk_083F3CD0[i];
                    tiles += 16;
                }
                row++;
            }
            row = (s8)work->dissolveRow - 16;
            for (i = 0; i < ARRAY_COUNT(gUnk_083F3CD0); i++)
            {
                if ((u32)row >= 32)
                {
                    row++;
                    continue;
                }
                for (j = 0; j < CHAIN_TILES_COUNT; j++)
                {
                    base = OBJ_TILE_VRAM(work->boss->chainTiles[j]);
                    tiles = (u16 *)(base + (row / 8 * 0x80 + Mod(row, 8) * 4));
                    for (k = 0; k < 8; k++)
                    {
                        tiles[0] &= gUnk_083F3CD0[i] >> 16;
                        tiles[1] &= gUnk_083F3CD0[i];
                        tiles += 16;
                    }
                }
                row++;
            }
            work->dissolveRow--;
        }
        else
        {
            ENEMY_STEP(enemy)++;
        }
        work->shakeX ^= 3;
        break;
    default:
        return HAND_DELETE;
    }
    return HAND_CONTINUE;
}

// 0x0809E4D8
u32 Sub_0809E4D8(struct Enemy *enemy, struct ChainBossHand *work)
{
    struct MapOffset player;
    struct MapOffset to;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08011728(enemy->gs, &player.x, &player.y);
        if (player.x > enemy->pos.x)
            to.x = enemy->pos.x + (player.x - enemy->pos.x) / 2;
        else
            to.x = player.x + (enemy->pos.x - player.x) / 2;
        to.y = work->boss->floorY - 120;
        if (enemy->pos.y <= to.y)
            return Sub_0809F40C(enemy, work);
        Sub_0809F260(enemy, work, &enemy->pos, &to, 0x20000, 0x4000, 0x70000, FALSE);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (Sub_0809F318(enemy, work) == TRUE)
            return Sub_0809F40C(enemy, work);
        break;
    }
    return HAND_CONTINUE;
}

// 0x0809E5BC
u32 Sub_0809E5BC(struct Enemy *enemy, struct ChainBossHand *work)
{
    s32 offset;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0801CECC(enemy);
        ENEMY_TIMER(enemy) = 0;
        ENEMY_WAIT(enemy) = Random() & 1;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        offset = Sin(ENEMY_COUNT2(enemy), 4);
        if (ENEMY_WAIT(enemy) & 1)
            offset = -offset;
        enemy->pos.x = enemy->fixedPos.x.part.pixel + offset;
        ENEMY_COUNT2(enemy) += 15;
        if (++ENEMY_TIMER(enemy) > 10)
            return Sub_0809F40C(enemy, work);
        break;
    }
    return HAND_CONTINUE;
}

// 0x0809E648
u32 Sub_0809E648(struct Enemy *enemy, struct ChainBossHand *work)
{
    struct MapOffset player;
    struct MapOffset to;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08029E54(SOUND_SLAM);
        Sub_080117BC(enemy->gs, &player);
        to.x = player.x;
        to.y = work->boss->floorY - FLOOR_MARGIN;
        Sub_0809F260(enemy, work, &enemy->pos, &to, 0, 0x800, 0xF0000, FALSE);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        work->gravity += 0x1000;
        if (Sub_0809F318(enemy, work) == TRUE)
        {
            Sub_08029E54(SOUND_HIT_FLOOR);
            Sub_08010A64(3, 1, 4, 0);
            work->boss->handHitFloor = TRUE;
            return Sub_0809F40C(enemy, work);
        }
        break;
    }
    return HAND_CONTINUE;
}

// 0x0809E704
// Opens for a while and blinks
u32 Sub_0809E704(struct Enemy *enemy, struct ChainBossHand *work)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0809F21C(enemy, work, TRUE);
        Sub_0809F1F4(enemy, work, 4);
        work->blendLevel = 0;
        work->blendTimer = 0;
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (++work->blendTimer > 2)
        {
            work->blendTimer = 0;
            work->blendLevel ^= 12;
            Sub_08019D9C(Sub_08012904(enemy->typeId) * 16 + OBJ_PALETTE_START, 16, work->blendLevel, COLOR_WHITE);
        }
        ENEMY_COUNT2(enemy)++;
        if (ENEMY_COUNT2(enemy) > 45)
        {
            Sub_0809F21C(enemy, work, FALSE);
            Sub_0809F1F4(enemy, work, 3);
            return Sub_0809F40C(enemy, work);
        }
        break;
    }
    return HAND_CONTINUE;
}

// 0x0809E7B8
u32 Sub_0809E7B8(struct Enemy *enemy, struct ChainBossHand *work)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0809F1F4(enemy, work, 5);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (++ENEMY_COUNT2(enemy) > 10)
            return Sub_0809F40C(enemy, work);
        break;
    }
    return HAND_CONTINUE;
}

// 0x0809E800
// Swings around the core, sometimes open
u32 Sub_0809E800(struct Enemy *enemy, struct ChainBossHand *work)
{
    struct MapOffset to;
    s16 offsetX;
    s16 offsetY;
    u8 oldAngle;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0809F768(work->boss, &to);
        to.y = work->boss->floorY - 88;
        if (work->isFirstSwing == TRUE)
        {
            Sub_0809F260(enemy, work, &enemy->pos, &to, 0, 0x3000, 0x1E000, TRUE);
            work->isFirstSwing = FALSE;
        }
        else
        {
            Sub_0809F260(enemy, work, &enemy->pos, &to, 0, 0x4000, 0x50000, TRUE);
        }
        work->swingCount = Mod(Random(), 4) + 2;
        Sub_08029E54(SOUND_SWING);
        ENEMY_WAIT(enemy) = 0;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (Sub_0809F318(enemy, work) != TRUE)
            break;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 2:
        work->from = enemy->pos;
        ENEMY_TIMER(enemy) = 0;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 3:
        offsetX = Sin(ENEMY_COUNT2(enemy), 90);
        offsetY = -Sin((u8)(ENEMY_COUNT2(enemy) * 2), 20);
        if (work->amplitude > 0)
            offsetX = -offsetX;
        enemy->pos.x = work->from.x + offsetX;
        enemy->pos.y = work->from.y + offsetY;
        oldAngle = ENEMY_COUNT2(enemy);
        ENEMY_COUNT2(enemy) += 4;
        if (oldAngle > ENEMY_COUNT2(enemy) || (oldAngle < 0x80 && ENEMY_COUNT2(enemy) >= 0x80))
        {
            ENEMY_TIMER(enemy)++;
            Sub_08029E54(SOUND_SWING);
            if (ENEMY_TIMER(enemy) >= work->swingCount)
            {
                Sub_0809F21C(enemy, work, FALSE);
                Sub_0809F1F4(enemy, work, 3);
                return Sub_0809F40C(enemy, work);
            }
        }
        break;
    }

    if (++ENEMY_WAIT(enemy) > 30)
    {
        ENEMY_WAIT(enemy) = 0;
        if (!work->isOpen)
        {
            Sub_0809F21C(enemy, work, TRUE);
            Sub_0809F1F4(enemy, work, 2);
        }
        else
        {
            Sub_0809F21C(enemy, work, FALSE);
            Sub_0809F1F4(enemy, work, 3);
        }
    }
    return HAND_CONTINUE;
}

// 0x0809E9BC
// Leaves the room on the side of the player
u32 Sub_0809E9BC(struct Enemy *enemy, struct ChainBossHand *work)
{
    s16 player[2];
    struct MapRect area;
    struct MapOffset to;
    s16 distLeft;
    s16 distRight;

    Sub_0800FCD8(enemy->gs, &area);
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08011728(enemy->gs, &player[0], &player[1]);
        distLeft = player[0] - area.left;
        distRight = area.right - player[0];
        if (distLeft < distRight)
            to.x = area.left - 48;
        else
            to.x = area.right + 48;
        if (work->pattern == 0)
        {
            if (Random() & 1)
            {
                to.y = work->boss->floorY - FLOOR_MARGIN;
                work->isLow = TRUE;
            }
            else
            {
                to.y = work->boss->floorY - 32;
                work->isLow = FALSE;
            }
        }
        else
        {
            if (Random() & 1)
            {
                to.y = work->boss->floorY - FLOOR_MARGIN;
                work->isLow = TRUE;
            }
            else
            {
                to.y = work->boss->floorY - 32;
                work->isLow = FALSE;
            }
        }
        Sub_0809F260(enemy, work, &enemy->pos, &to, 0x10000, 0x8000, 0xF0000, FALSE);
        ENEMY_STEP(enemy)++;
        break;
    case 1:
        if (Sub_0809F318(enemy, work) == TRUE)
        {
            work->isSlow = FALSE;
            return Sub_0809F40C(enemy, work);
        }
        break;
    }
    return HAND_CONTINUE;
}

// 0x0809EAD0
// Crosses the room, fastest in the middle
u32 Sub_0809EAD0(struct Enemy *enemy, struct ChainBossHand *work)
{
    s16 player[2];
    struct MapRect area;
    s16 center;
    s32 acceleration;
    s32 braking;

    Sub_0800FCD8(enemy->gs, &area);
    center = area.left + (area.right - area.left) / 2;
    if (!work->isSlow)
    {
        acceleration = 0x5000;
        braking = 0x4000;
    }
    else
    {
        acceleration = 0x4000;
        braking = 0x2000;
    }

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08011728(enemy->gs, &player[0], &player[1]);
        if (player[0] > enemy->pos.x)
        {
            Sub_08029E54(SOUND_SWEEP_RIGHT);
            enemy->speed.x.fixed = MIN_SWEEP_SPEED;
        }
        else
        {
            Sub_08029E54(SOUND_SWEEP_LEFT);
            enemy->speed.x.fixed = -MIN_SWEEP_SPEED;
        }
        Sub_0801CECC(enemy);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
        if (enemy->speed.x.fixed > 0)
        {
            if (enemy->fixedPos.x.part.pixel > center)
            {
                enemy->speed.x.fixed -= braking;
                if (enemy->speed.x.fixed < MIN_SWEEP_SPEED)
                    enemy->speed.x.fixed = MIN_SWEEP_SPEED;
            }
            else
            {
                enemy->speed.x.fixed += acceleration;
                if (enemy->speed.x.fixed > MAX_SWEEP_SPEED)
                    enemy->speed.x.fixed = MAX_SWEEP_SPEED;
            }
        }
        else
        {
            if (enemy->fixedPos.x.part.pixel < center)
            {
                enemy->speed.x.fixed += braking;
                if (enemy->speed.x.fixed > -MIN_SWEEP_SPEED)
                    enemy->speed.x.fixed = -MIN_SWEEP_SPEED;
            }
            else
            {
                enemy->speed.x.fixed -= acceleration;
                if (enemy->speed.x.fixed < -MAX_SWEEP_SPEED)
                    enemy->speed.x.fixed = -MAX_SWEEP_SPEED;
            }
        }
        enemy->fixedPos.x.fixed += enemy->speed.x.fixed;
        enemy->pos.x = enemy->fixedPos.x.part.pixel;
        if ((enemy->speed.x.fixed > 0 && enemy->fixedPos.x.part.pixel > area.right + 48)
         || (enemy->speed.x.fixed < 0 && enemy->fixedPos.x.part.pixel < area.left - 48))
        {
            Sub_0801CECC(enemy);
            return Sub_0809F40C(enemy, work);
        }
        break;
    }
    return HAND_CONTINUE;
}

// 0x0809EC48
u32 Sub_0809EC48(struct Enemy *enemy, struct ChainBossHand *work)
{
    struct MapRect area;
    struct MapOffset to;

    Sub_0800FCD8(enemy->gs, &area);
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        to.x = enemy->pos.x;
        if (work->isLow == TRUE)
        {
            to.y = work->boss->floorY - 32;
            work->isLow = FALSE;
        }
        else
        {
            to.y = work->boss->floorY - FLOOR_MARGIN;
            work->isLow = TRUE;
        }
        Sub_0809F260(enemy, work, &enemy->pos, &to, 0x8000, 0, 0xF0000, FALSE);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (Sub_0809F318(enemy, work) == TRUE)
        {
            work->isSlow = TRUE;
            return Sub_0809F40C(enemy, work);
        }
        break;
    }
    return HAND_CONTINUE;
}

// 0x0809ED08
// Swings the player that grabbed it over the core
u32 Sub_0809ED08(struct Enemy *enemy, struct ChainBossHand *work)
{
    struct MapOffset to;
    struct MapOffset player;
    s32 hitPoints;
    s32 level;
    u32 isReversed;
    s16 offsetX;
    s16 offsetY;
    u16 oldAngle;
    u16 newAngle;

    hitPoints = Sub_0809F774(work->boss);
    if (hitPoints >= 50)
        level = 0;
    else if (hitPoints >= 25)
        level = 1;
    else
        level = 2;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0809F768(work->boss, &to);
        Sub_080117BC(enemy->gs, &player);
        isReversed = TRUE;
        if (Sub_080304C8(enemy->gs) == 2)
        {
            to.x -= 40;
            ENEMY_WAIT(enemy) = 3;
            if (player.x < to.x)
                isReversed = FALSE;
        }
        else
        {
            to.x += 40;
            ENEMY_WAIT(enemy) = 2;
            if (player.x > to.x)
                isReversed = FALSE;
        }
        to.y -= 64;
        Sub_0809F260(enemy, work, &enemy->pos, &to, gUnk_083F3E6C[level].startSpeed, gUnk_083F3E6C[level].gravity,
                     gUnk_083F3E6C[level].maxSpeed, isReversed);
        Sub_0809F1F4(enemy, work, 6);
        work->angle = 0;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (Sub_0809F318(enemy, work) != TRUE)
            break;
        if (Sub_080561FC(enemy) == NULL)
            return Sub_0809F4A0(enemy, work);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 2:
        work->from = enemy->pos;
        ENEMY_TIMER(enemy) = 0;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 3:
        offsetX = Sin(work->angle >> 8, 96);
        offsetY = -Sin((u8)((work->angle >> 8) * 2), 32);
        if (ENEMY_WAIT(enemy) == 3)
            offsetX = -offsetX;
        enemy->pos.x = work->from.x + offsetX;
        enemy->pos.y = work->from.y + offsetY;
        oldAngle = work->angle;
        if (level == 0)
        {
            if (work->angle > 0x3000 && work->angle < 0x4000)
                work->angle += 0x100;
            else
                work->angle += gUnk_083F3E90[0];
        }
        else
        {
            work->angle += gUnk_083F3E90[level];
        }
        newAngle = work->angle;
        if (oldAngle < 0xA000 && newAngle >= 0xA000)
        {
            if (++ENEMY_TIMER(enemy) != 0)
            {
                if (Sub_080561FC(enemy) != NULL)
                    return HAND_PHASE_THROW;
                return HAND_PHASE_RELEASE;
            }
        }
        if (Sub_080561FC(enemy) == NULL)
            return HAND_PHASE_RELEASE;
        break;
    }
    return HAND_CONTINUE;
}

// 0x0809EF18
// Slams the player into the floor
u32 Sub_0809EF18(struct Enemy *enemy, struct ChainBossHand *work)
{
    struct MapOffset player;
    struct MapOffset core;
    struct MapOffset to;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_080117BC(enemy->gs, &player);
        Sub_0809F768(work->boss, &core);
        if (enemy->pos.x < core.x)
            to.x = enemy->pos.x - 32;
        else
            to.x = enemy->pos.x + 32;
        to.y = work->boss->floorY - FLOOR_MARGIN;
        Sub_0809F260(enemy, work, &enemy->pos, &to, 0, 0x8000, 0xF0000, FALSE);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (Sub_0809F318(enemy, work) == TRUE)
        {
            if (Sub_080561FC(enemy) != NULL)
            {
                Sub_080561A4(enemy);
                Sub_08048450(enemy->gs, -Sub_0801C084(enemy, 1), &enemy->hitRect, 0);
            }
            Sub_0809F21C(enemy, work, FALSE);
            Sub_0809F1F4(enemy, work, 3);
            Sub_08010A64(3, 1, 4, 0);
            work->boss->handHitFloor = TRUE;
            return Sub_0809F4A0(enemy, work);
        }
        break;
    }
    return HAND_CONTINUE;
}

// 0x0809F024
// The player let go: leaves the room until the player is back on the ground
u32 Sub_0809F024(struct Enemy *enemy, struct ChainBossHand *work)
{
    struct MapRect area;
    struct MapOffset player;
    struct MapOffset to;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_0800FCD8(enemy->gs, &area);
        Sub_080117BC(enemy->gs, &player);
        if (enemy->pos.x > player.x)
            to.x = area.right + 48;
        else
            to.x = area.left - 48;
        to.y = work->boss->floorY - FLOOR_MARGIN;
        Sub_0809F260(enemy, work, &enemy->pos, &to, 0x10000, 0x4000, 0x50000, FALSE);
        Sub_0809F21C(enemy, work, FALSE);
        Sub_0809F1F4(enemy, work, 3);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (Sub_0809F318(enemy, work) == TRUE)
            ENEMY_STEP(enemy)++;
        break;
    case 2:
        if (Sub_0802F478(enemy->gs) == TRUE)
            return Sub_0809F4A0(enemy, work);
        if (!work->isDead && Sub_0809F780(work->boss) == TRUE)
            return HAND_PHASE_STUNNED;
        break;
    }
    return HAND_CONTINUE;
}

// ---------------------------------------------------------------- Helpers of the hand

// 0x0809F130
void Sub_0809F130(struct Enemy *enemy, struct ChainBossHand *work)
{
    work->sprite = Sub_0801AF9C(enemy, 3);
    work->sprite->priority = HAND_PRIORITY;
}

// 0x0809F148
void Sub_0809F148(struct Enemy *enemy, struct ChainBossHand *work)
{
    Sub_0801B064(work->sprite);
}

// 0x0809F154
void Sub_0809F154(struct Enemy *enemy, struct ChainBossHand *work)
{
    Sub_0801AEF0(enemy, work->sprite);
    work->sprite->x += work->shakeX;
    if (work->hidden)
        work->sprite->hidden = TRUE;
    Sub_08012C08(&enemy->body, &enemy->pos, 12, 12);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 8, 8);
    enemy->drillRect = enemy->body;
}

// 0x0809F1AC
void Sub_0809F1AC(struct Enemy *enemy, struct ChainBossHand *work, u32 isPaused)
{
    if (!isPaused)
    {
        if (work->sprite->anim.event != 1)
            SpriteAnim_Update(work->sprite, gUnk_083F3DA4[ENEMY_ANIM(enemy)]);
    }
    else
    {
        SpriteAnim_ApplyFrame(work->sprite, gUnk_083F3DA4[ENEMY_ANIM(enemy)]);
    }
}

// 0x0809F1F4
void Sub_0809F1F4(struct Enemy *enemy, struct ChainBossHand *work, u32 anim)
{
    if (ENEMY_ANIM(enemy) != anim)
    {
        ENEMY_ANIM(enemy) = anim;
        ENEMY_ANIM_STEP(enemy) = 0;
        SpriteAnim_Start(work->sprite, 0, 0);
    }
}

// 0x0809F21C
void Sub_0809F21C(struct Enemy *enemy, struct ChainBossHand *work, u32 isOpen)
{
    if (work->isOpen != isOpen)
        work->isOpen = isOpen;
}

// 0x0809F22C
void Sub_0809F22C(struct Enemy *enemy, struct ChainBossHand *work, u32 phase)
{
    ENEMY_PHASE(enemy) = phase;
    ENEMY_STEP(enemy) = 0;
    ENEMY_COUNT2(enemy) = 0;
    Sub_08019D9C(Sub_08012904(enemy->typeId) * 16 + OBJ_PALETTE_START, 16, 0, COLOR_WHITE);
}

// 0x0809F260
// Starts a movement along a curve. The speeds are along the y axis.
void Sub_0809F260(struct Enemy *enemy, struct ChainBossHand *work, const struct MapOffset *from, const struct MapOffset *to,
                  s32 startSpeed, s32 gravity, s32 maxSpeed, u32 isReversed)
{
    struct MapOffset player;
    struct MapOffset target;
    s32 distance;
    s16 amplitude;
    u8 angleRange;

    Sub_080117BC(enemy->gs, &player);
    distance = to->x - from->x;
    if (distance < 0)
        distance = -distance;
    if ((s16)distance < 16)
    {
        angleRange = 0x80;
        amplitude = 0;
    }
    else
    {
        angleRange = 0x40;
        amplitude = to->x - from->x;
    }
    if (from->y > to->y)
    {
        startSpeed = -startSpeed;
        gravity = -gravity;
        maxSpeed = -maxSpeed;
    }
    target = *to;
    if (isReversed == TRUE)
    {
        amplitude = -amplitude;
        target.x = enemy->pos.x;
        enemy->pos.x = to->x;
    }
    enemy->speed.x.fixed = 0;
    enemy->speed.y.fixed = startSpeed;
    work->from = *from;
    work->to = target;
    work->gravity = gravity;
    work->maxSpeed = maxSpeed;
    work->amplitude = amplitude;
    work->angleRange = angleRange;
    work->isReversed = isReversed;
    Sub_0801CECC(enemy);
}

// 0x0809F318
// Continues the movement; returns TRUE when it is over
bool32 Sub_0809F318(struct Enemy *enemy, struct ChainBossHand *work)
{
    s32 length;
    s32 distance;
    s32 angle;

    enemy->fixedPos.y.fixed += enemy->speed.y.fixed;
    enemy->speed.y.fixed += work->gravity;
    if (enemy->speed.y.fixed < 0)
    {
        if (enemy->speed.y.fixed < work->maxSpeed)
            enemy->speed.y.fixed = work->maxSpeed;
        if (enemy->fixedPos.y.part.pixel < work->to.y)
            enemy->fixedPos.y.part.pixel = work->to.y;
    }
    else
    {
        if (enemy->speed.y.fixed > work->maxSpeed)
            enemy->speed.y.fixed = work->maxSpeed;
        if (enemy->fixedPos.y.part.pixel > work->to.y)
            enemy->fixedPos.y.part.pixel = work->to.y;
    }

    length = work->to.y - work->from.y;
    if (length < 0)
        length = -length;
    distance = enemy->fixedPos.y.part.pixel - work->from.y;
    if (distance < 0)
        distance = -distance;
    angle = work->angleRange * distance / length;
    if (!work->isReversed)
        enemy->fixedPos.x.part.pixel = Sin(angle, ABS(work->amplitude));
    else
        enemy->fixedPos.x.part.pixel = Cos(angle, ABS(work->amplitude));
    if (work->amplitude < 0)
        enemy->fixedPos.x.part.pixel *= -1;
    enemy->fixedPos.x.part.pixel += work->from.x;
    enemy->pos.x = enemy->fixedPos.x.part.pixel;
    enemy->pos.y = enemy->fixedPos.y.part.pixel;
    if (enemy->fixedPos.y.part.pixel == work->to.y)
    {
        Sub_0801CECC(enemy);
        return TRUE;
    }
    return FALSE;
}

// 0x0809F40C
// Next phase of the pattern
u32 Sub_0809F40C(struct Enemy *enemy, struct ChainBossHand *work)
{
    if (++work->patternStep >= gUnk_083F3E44[work->pattern].count)
        return Sub_0809F448(enemy, work);
    return gUnk_083F3E44[work->pattern].phases[work->patternStep];
}

// 0x0809F448
// Chooses a pattern by the hit points of the core
u32 Sub_0809F448(struct Enemy *enemy, struct ChainBossHand *work)
{
    s32 hitPoints = Sub_0809F774(work->boss);

    if (hitPoints >= 50)
    {
        if (Random() & 1)
            work->pattern = 0;
        else
            work->pattern = 1;
    }
    else if (hitPoints >= 25)
    {
        work->pattern = 2;
    }
    else
    {
        if (Random() & 1)
            work->pattern = 3;
        else
            work->pattern = 4;
    }
    work->patternStep = 0;
    return gUnk_083F3E44[work->pattern].phases[0];
}

// 0x0809F4A0
// Skips to the next swing of the pattern
u32 Sub_0809F4A0(struct Enemy *enemy, struct ChainBossHand *work)
{
    while (gUnk_083F3E44[work->pattern].phases[work->patternStep] != HAND_PHASE_SWING)
    {
        if (++work->patternStep >= gUnk_083F3E44[work->pattern].count)
            return Sub_0809F448(enemy, work);
    }
    return gUnk_083F3E44[work->pattern].phases[work->patternStep];
}

// ---------------------------------------------------------------- Chain

// 0x0809F500
void Sub_0809F500(struct ChainBoss *boss)
{
    struct SpriteTemplate template = {2, 1, 3};
    s32 i;
    s32 tiles;

    for (i = 0; i < CHAIN_TILES_COUNT; i++)
    {
        boss->chainTiles[i] = Sub_08048684();
        Dma_RequestCopy(gUnk_083EF330 + i * CHAIN_TILES_SIZE, (void *)(0x06010000 + boss->chainTiles[i] * 32), CHAIN_TILES_SIZE, 1);
    }
    template.paletteNum = Sub_08012810(PALETTE_CHAIN);
    for (i = 0; i < CHAIN_LINK_COUNT; i++)
    {
        boss->links[i] = Sprite_CreateRetry(&template, 0, 0, CHAIN_PRIORITY + i);
        boss->links[i]->useCamera = TRUE;
        boss->links[i]->priority = CHAIN_PRIORITY + i;
        Sub_08006BF4(boss->links[i], 1);
        SpriteAnim_Start(boss->links[i], 0, 0);
        if (i < 4)
            tiles = 0;
        else if (i < 8)
            tiles = 1;
        else if (i < 12)
            tiles = 2;
        else
            tiles = 3;
        SET_TILE(boss->links[i], boss->chainTiles[tiles]);
    }
}

// 0x0809F5C4
void Sub_0809F5C4(struct ChainBoss *boss)
{
    s32 i;

    for (i = 0; i < CHAIN_LINK_COUNT; i++)
    {
        Sprite_DisableAffine(boss->links[i]);
        CLEAR_SPRITE(boss->links[i]);
    }
}

// 0x0809F5E4
void Sub_0809F5E4(struct ChainBoss *boss, s32 x, s32 y)
{
    s32 i;

    for (i = 0; i < CHAIN_POINT_COUNT; i++)
    {
        boss->linkX[i] = x;
        boss->linkY[i] = y;
        boss->unk08E[i] = 45;
        boss->unk0AA[i] = -45;
    }
    boss->unk08E[CHAIN_POINT_COUNT - 1] = 45;
    boss->unk0AA[CHAIN_POINT_COUNT - 1] = -225;
}

// 0x0809F624
u32 Sub_0809F624(struct ChainBoss *boss, const struct MapOffset *pos)
{
    Sub_08049114(boss->linkX, boss->linkY, CHAIN_POINT_COUNT, pos->x, pos->y, 12, 800, 3);
    return 0;
}

// 0x0809F658
void Sub_0809F658(struct ChainBoss *boss, s8 shakeX, u32 hidden)
{
    struct MapRect view;
    struct MapRect rect;
    s32 distance;
    s32 scale;
    s32 i;

    for (i = 0; i < CHAIN_LINK_COUNT; i++)
    {
        boss->links[i]->x = boss->linkX[i] + shakeX;
        boss->links[i]->y = boss->linkY[i];
    }
    for (i = 0; i < CHAIN_LINK_COUNT; i++)
    {
        distance = boss->linkY[i] - boss->linkY[i + 1];
        if (distance < 0)
            distance = -distance;
        if ((s16)distance < 4)
            scale = 0x180;
        else if ((s16)distance < 8)
            scale = 0x100;
        else if ((s16)distance < 12)
            scale = 0xC0;
        else
            scale = 0x80;
        SpriteAffine_SetAndApply(boss->links[i]->oam.bits.matrixNum, 0x100, scale, 0);
    }

    if (hidden == TRUE)
    {
        for (i = 0; i < CHAIN_LINK_COUNT; i++)
            boss->links[i]->hidden = TRUE;
    }
    else
    {
        Sub_0800E014(boss->gs, &view);
        for (i = 0; i < CHAIN_LINK_COUNT; i++)
        {
            boss->links[i]->hidden = FALSE;
            Sub_08012B84(&rect, boss->links[i]->x - 16, boss->links[i]->y - 16, boss->links[i]->x + 16, boss->links[i]->y + 16);
            if (!Sub_08012D78(&view, &rect))
                boss->links[i]->hidden = TRUE;
        }
    }
}

// ---------------------------------------------------------------- Boss

// 0x0809F768
void Sub_0809F768(struct ChainBoss *boss, struct MapOffset *out)
{
    *out = boss->core->pos;
}

// 0x0809F774
s32 Sub_0809F774(struct ChainBoss *boss)
{
    return boss->core->hitPoints;
}

// 0x0809F780
bool32 Sub_0809F780(struct ChainBoss *boss)
{
    if (ENEMY_WORK(boss->core, ChainBossCore)->isDrilled)
        return TRUE;
    return FALSE;
}

// 0x0809F79C
bool32 Sub_0809F79C(struct ChainBoss *boss)
{
    if (boss->core->hitPoints == 0)
        return TRUE;
    return FALSE;
}

// 0x0809F7B8
s32 Sub_0809F7B8(struct ChainBoss *boss)
{
    s32 value = boss->startCore;

    boss->startCore = FALSE;
    return value;
}

// 0x0809F7C8
void Sub_0809F7C8(struct ChainBoss *boss, s32 isReady)
{
    boss->coreIsReady = isReady;
}

// 0x0809F7D0
s32 Sub_0809F7D0(struct ChainBoss *boss)
{
    s32 value = boss->startHand;

    boss->startHand = FALSE;
    return value;
}

// 0x0809F7E0
void Sub_0809F7E0(struct ChainBoss *boss, s32 isReady)
{
    boss->handIsReady = isReady;
}

// 0x0809F7E8
void Sub_0809F7E8(struct ChainBoss *boss, s32 glow)
{
    boss->glow = glow;
    if (glow == GLOW_FADE)
    {
        boss->glowLevel = 16;
    }
    else
    {
        boss->glowLevel = 0;
        boss->glowSpeed = 1;
    }
}

// 0x0809F810
void Sub_0809F810(struct GameState *gs)
{
    struct ChainBoss *boss = AllocZeroed(sizeof(struct ChainBoss));

    boss->gs = gs;
    boss->floorY = FLOOR_Y;
    Task_Create(Sub_0809F844, boss, 0x3003);
}
