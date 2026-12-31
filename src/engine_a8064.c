#include "engine_a8064.h"

#define SOUND_GEAR_TURNS        0x02
#define SOUND_DRILL_REPELLED    0x17
#define SOUND_GEAR_OUT          0x2D
#define SOUND_GEAR_FLASH        0x4B
#define SOUND_STOMP             0x4F
#define SOUND_GEAR_IN           0x6D
#define SOUND_INTRO             0xE4
#define SOUND_GEAR_LANDS        0x10B
#define SOUND_SHOOT             0x115
#define SONG_BOSS               0x165

#define GAME_FLAG_DEFEATED      0x65
#define GAME_FLAG_INTRO_SEEN    0x69

#define ENEMY_TYPE_SPOT         0xCC
#define ENEMY_TYPE_REWARD_SPOT  0x94
#define ENEMY_TYPE_SHOT         0x5F
#define ENEMY_TYPE_GEAR         0xCB
#define ENEMY_TYPE_REWARD       0xD4

#define PALETTE_SIZE            0x20
#define FLIGHT_TIME             60
#define GEAR_POS_MAX            0x6E
#define GEAR_POS_LOCKED         0x64
#define PUFF_PRIORITY           0x32

// Current animation frame of the first sprite, or one after it
#define PART_FRAME(n) (gUnk_08402258[0].anims[ENEMY_ANIM(enemy)][boss->sprites[0]->anim.index + (n)])

// External subroutines (mapped via .thumb_set in config/ext_funcs.s or linked modules)
extern void *memcpy(void *dest, const void *src, unsigned long size);
extern void Sub_0801199C(struct GameState *gs, u32 direction);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);        // Load palette
extern u8 Sub_08019B88(void);                                               // Is a fade running
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern s32 Sub_080304C8(struct GameState *gs);                              // Facing of the player
extern void Sub_080323AC(struct GameState *gs, s32 speedX, s32 speedY);
extern bool32 Sub_08048AE8(struct GameState *gs, const struct SpriteObj *sprite, u8 halfWidth, u8 halfHeight);
extern s32 Sub_080562A8(struct Enemy *enemy);
extern void Sub_0806763C(struct GameState *gs, s32 mode, s32 arg2);
extern s32 Sub_08067784(void);
extern void Sub_0806B820(struct GameState *gs, s32 id);
extern bool32 Sub_0806B864(void);
extern bool32 Sub_08076894(struct MapOffset from, struct MapOffset to, struct EnemyVec *velocity, float speed, s16 range);
extern s32 Sub_0807697C(struct MapOffset from, struct MapOffset to);        // Distance
extern void Sub_0807F54C(struct GameState *gs, s32 x, s32 y);
extern void Sub_080AF220(s16 x, s16 y, u16 palette);
extern struct SpriteObj *Sub_080B2BF8(struct Enemy *enemy, const struct SpriteFrameTiles *tiles, u32 shapeSize);
extern u16 Sub_080C38EC(u8 slot, u8 isOffset);
extern struct SongHandle *Sub_080EAF80(u32 song);
extern void Sub_080EAFB0(struct SongHandle *handle);

// 0x080A8064
bool32 Sub_080A8064(struct GameState *gs, const struct SpriteObj *sprite, u8 halfWidth, u8 halfHeight)
{
    struct MapRect rect = {
        sprite->y + sprite->offsetY - halfHeight,
        sprite->y + sprite->offsetY + halfHeight,
        sprite->x + sprite->offsetX - halfWidth,
        sprite->x + sprite->offsetX + halfWidth,
    };

    return Sub_0800DDD4(gs, &rect);
}

// 0x080A80CC
void Sub_080A80CC(struct Enemy *enemy, struct GearBoss *boss)
{
    s32 i;

    Sub_080A810C(enemy, boss);
    for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
    {
        SpriteAnim_Start(boss->sprites[i], 0, 0);
        SpriteAnimOffset_ApplyFrame(boss->sprites[i], gUnk_08402258[i].anims[0], OFFSET_MODE_FLIP_XY);
    }
}

// 0x080A810C
void Sub_080A810C(struct Enemy *enemy, struct GearBoss *boss)
{
    struct SpriteObj *sprite;
    s32 i;

    boss->frontPalette = Sub_08012810(0x3E);
    boss->normalPalette = Sub_08012810(0x62);
    boss->palette43 = Sub_08012810(0x43);
    boss->palette44 = Sub_08012810(0x44);
    boss->paletteOffset = Sub_080C38EC(boss->palette44, TRUE);
    Sub_0801C194(enemy);
    for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
    {
        sprite = boss->sprites[i] = Sub_080B2BF8(enemy, gUnk_08402258[i].tiles, gUnk_08402258[i].shapeSize);
        sprite->oam.bits.priority = 2;
        sprite->priority = gUnk_08402258[i].priority;
        if (i == 6 || i == 7)
            sprite->oam.bits.paletteNum = boss->palette43;
        else if (i == 3 || i == 4)
            sprite->oam.bits.paletteNum = boss->palette44;
        else
            sprite->oam.bits.paletteNum = boss->normalPalette;
    }
}

// 0x080A81CC
void Sub_080A81CC(struct Enemy *enemy, struct GearBoss *boss)
{
    bool32 isOffScreen = FALSE;
    u8 prevAnim = ENEMY_ANIM(enemy);
    struct SpriteObj *sprite;
    s32 i;

    ENEMY_ANIM(enemy) = gUnk_084021B0[ENEMY_PHASE(enemy)].anim;
    if (!Sub_0801C030(enemy, 20, 20))
        isOffScreen = TRUE;

    if (PART_FRAME(0).frame <= ANIM_CMD_MAX)
    {
        if ((PART_FRAME(1).flip & 1) && PART_FRAME(1).frame != 0)
            boss->isInFront = TRUE;
        else
            boss->isInFront = FALSE;
    }
    if (ENEMY_PHASE(enemy) == GEAR_BOSS_GEAR_TURNING)
        boss->isInFront = TRUE;

    if (prevAnim != ENEMY_ANIM(enemy))
    {
        for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
            SpriteAnim_Start(boss->sprites[i], 0, 0);
    }

    if (enemy->pos.y < boss->floorY)
    {
        for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
        {
            if (i != 6 && i != 7 && i != 3 && i != 4)
                boss->sprites[i]->oam.bits.paletteNum = boss->frontPalette;
        }
    }
    else
    {
        for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
        {
            if (i != 6 && i != 7 && i != 3 && i != 4)
                boss->sprites[i]->oam.bits.paletteNum = boss->normalPalette;
        }
    }

    for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
    {
        sprite = boss->sprites[i];
        Sub_0801AEF0(enemy, sprite);
        if (boss->isFrozen == TRUE)
            continue;

        if (sprite->offsetX > 0xFE && sprite->offsetY > 0xFE)
            sprite->hidden = TRUE;
        else
            sprite->hidden = FALSE;
        if (boss->isInFront == TRUE)
            sprite->priority = gUnk_08402258[i].frontPriority;
        else
            sprite->priority = gUnk_08402258[i].priority;
        sprite->anim.vFlip = gUnk_084021B0[ENEMY_PHASE(enemy)].vFlip;
        if (enemy->direction == 2)
            sprite->anim.hFlip = FALSE;
        else
            sprite->anim.hFlip = TRUE;

        if (boss->unk08_1)
        {
            boss->isGearHidden = TRUE;
        }
        else if (ENEMY_PHASE(enemy) == GEAR_BOSS_EXPOSE_GEAR)
        {
            if (i == 3)
            {
                if (boss->sprites[0]->anim.index <= 5)
                {
                    boss->isGearHidden = TRUE;
                    sprite->hidden = FALSE;
                }
                else
                {
                    if (!sprite->hidden)
                    {
                        boss->isGearHidden = FALSE;
                        sprite->hidden = TRUE;
                    }
                    else
                    {
                        boss->isGearHidden = TRUE;
                        sprite->hidden = TRUE;
                    }
                    sprite->hidden = TRUE;
                }
                if (boss->sprites[0]->anim.index <= 3)
                    sprite->priority = gUnk_08402258[i].priority;
                else
                    boss->sprites[3]->priority = boss->sprites[2]->priority + 1;
            }
            else
            {
                if (boss->sprites[0]->anim.index <= 3)
                {
                    sprite->priority = gUnk_08402258[i].priority;
                }
                else
                {
                    boss->sprites[2]->hidden = FALSE;
                    boss->sprites[3]->priority = boss->sprites[2]->priority + 1;
                }
            }
        }
        else if (ENEMY_PHASE(enemy) == GEAR_BOSS_BACK_OFF)
        {
            if (i == 3)
            {
                if (boss->sprites[0]->anim.index > 2)
                {
                    boss->sprites[2]->hidden = TRUE;
                    boss->isGearHidden = TRUE;
                }
                else
                {
                    if (!sprite->hidden)
                        boss->isGearHidden = FALSE;
                    else
                        boss->isGearHidden = TRUE;
                    sprite->priority = 2;
                }
            }
        }
        else if (ENEMY_PHASE(enemy) == GEAR_BOSS_GEAR_TURNING)
        {
            if (i == 3)
            {
                if (!sprite->hidden)
                    boss->isGearHidden = FALSE;
                else
                    boss->isGearHidden = TRUE;
                sprite->hidden = TRUE;
            }
        }
        if (isOffScreen == TRUE)
            sprite->hidden = TRUE;
        if (gUnk_084021B0[ENEMY_PHASE(enemy)].isFlipped)
            sprite->anim.hFlip ^= 1;
        SpriteAnimOffset_Update(sprite, gUnk_08402258[i].anims[ENEMY_ANIM(enemy)], OFFSET_MODE_FLIP_XY);
    }

    if (!boss->sprites[2]->hidden)
    {
        if (ENEMY_ANIM(enemy) == 6 || ENEMY_ANIM(enemy) == 7)
        {
            boss->sprites[2]->hidden = FALSE;
        }
        else if (ENEMY_ANIM(enemy) == 5)
        {
            if (boss->sprites[0]->anim.index > 4)
                boss->sprites[2]->hidden = FALSE;
            else
                boss->sprites[2]->hidden = boss->sprites[3]->hidden;
        }
        else
        {
            boss->sprites[2]->hidden = TRUE;
        }
    }
    if (!boss->sprites[4]->hidden)
    {
        if (ENEMY_ANIM(enemy) == 7)
            boss->sprites[4]->hidden = FALSE;
        else
            boss->sprites[4]->hidden = TRUE;
    }
    for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
    {
        if (!boss->sprites[i]->hidden && !Sub_080A8064(enemy->gs, boss->sprites[i], 20, 20))
            boss->sprites[i]->hidden = TRUE;
    }
    if (boss->stage != GEAR_BOSS_FIGHTING)
    {
        boss->sprites[3]->hidden = TRUE;
        boss->sprites[4]->hidden = TRUE;
    }
}

// 0x080A8524
// Same as Sub_080A81CC, for sprites that were just created
void Sub_080A8524(struct Enemy *enemy, struct GearBoss *boss)
{
    bool32 isOffScreen = FALSE;
    u8 prevAnim = ENEMY_ANIM(enemy);
    struct SpriteObj *sprite;
    s32 i;

    ENEMY_ANIM(enemy) = gUnk_084021B0[ENEMY_PHASE(enemy)].anim;
    if (!Sub_0801C030(enemy, 20, 20))
        isOffScreen = TRUE;

    if (PART_FRAME(0).frame <= ANIM_CMD_MAX)
    {
        if ((PART_FRAME(1).flip & 1) && PART_FRAME(1).frame != 0)
            boss->isInFront = TRUE;
        else
            boss->isInFront = FALSE;
    }
    if (ENEMY_PHASE(enemy) == GEAR_BOSS_GEAR_TURNING)
        boss->isInFront = TRUE;

    if (prevAnim != ENEMY_ANIM(enemy))
    {
        for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
            SpriteAnim_Start(boss->sprites[i], 0, 0);
    }

    if (enemy->pos.y < boss->floorY)
    {
        for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
        {
            if (i != 6 && i != 7 && i != 3 && i != 4)
                boss->sprites[i]->oam.bits.paletteNum = boss->frontPalette;
        }
    }
    else
    {
        for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
        {
            if (i != 6 && i != 7 && i != 3 && i != 4)
                boss->sprites[i]->oam.bits.paletteNum = boss->normalPalette;
        }
    }

    for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
    {
        sprite = boss->sprites[i];
        Sub_0801AEF0(enemy, sprite);
        if (sprite->offsetX > 0xFE && sprite->offsetY > 0xFE)
            sprite->hidden = TRUE;
        else
            sprite->hidden = FALSE;
        if (boss->isInFront == TRUE)
            sprite->priority = gUnk_08402258[i].frontPriority;
        else
            sprite->priority = gUnk_08402258[i].priority;
        sprite->anim.vFlip = gUnk_084021B0[ENEMY_PHASE(enemy)].vFlip;
        if (enemy->direction == 2)
            sprite->anim.hFlip = FALSE;
        else
            sprite->anim.hFlip = TRUE;

        if (boss->unk08_1)
        {
            boss->isGearHidden = TRUE;
        }
        else if (ENEMY_PHASE(enemy) == GEAR_BOSS_EXPOSE_GEAR)
        {
            if (i == 3)
            {
                if (boss->sprites[0]->anim.index <= 5)
                {
                    boss->isGearHidden = TRUE;
                    sprite->hidden = FALSE;
                }
                else
                {
                    if (!sprite->hidden)
                    {
                        boss->isGearHidden = FALSE;
                        sprite->hidden = TRUE;
                    }
                    else
                    {
                        boss->isGearHidden = TRUE;
                        sprite->hidden = TRUE;
                    }
                    sprite->hidden = TRUE;
                }
                if (boss->sprites[0]->anim.index <= 4)
                    sprite->priority = gUnk_08402258[i].priority;
                else
                    boss->sprites[3]->priority = boss->sprites[2]->priority + 1;
            }
            else
            {
                if (boss->sprites[0]->anim.index <= 3)
                {
                    sprite->priority = gUnk_08402258[i].priority;
                }
                else
                {
                    boss->sprites[3]->priority = boss->sprites[2]->priority + 1;
                }
            }
        }
        else if (ENEMY_PHASE(enemy) == GEAR_BOSS_BACK_OFF)
        {
            if (i == 3)
            {
                if (boss->sprites[0]->anim.index > 2)
                {
                    boss->sprites[2]->hidden = TRUE;
                    boss->isGearHidden = TRUE;
                }
                else
                {
                    if (!sprite->hidden)
                        boss->isGearHidden = FALSE;
                    else
                        boss->isGearHidden = TRUE;
                    sprite->priority = 2;
                }
            }
        }
        else if (ENEMY_PHASE(enemy) == GEAR_BOSS_GEAR_TURNING)
        {
            if (i == 3)
            {
                if (!sprite->hidden)
                    boss->isGearHidden = FALSE;
                else
                    boss->isGearHidden = TRUE;
                sprite->hidden = TRUE;
            }
        }
        if (isOffScreen == TRUE)
            sprite->hidden = TRUE;
        if (gUnk_084021B0[ENEMY_PHASE(enemy)].isFlipped)
            sprite->anim.hFlip ^= 1;
        SpriteAnimOffset_ApplyFrame(sprite, gUnk_08402258[i].anims[ENEMY_ANIM(enemy)], OFFSET_MODE_FLIP_XY);
    }

    if (!boss->sprites[2]->hidden)
    {
        if (ENEMY_ANIM(enemy) == 6 || ENEMY_ANIM(enemy) == 7)
        {
            boss->sprites[2]->hidden = FALSE;
        }
        else if (ENEMY_ANIM(enemy) == 5)
        {
            if (boss->sprites[0]->anim.index > 5)
                boss->sprites[2]->hidden = FALSE;
            else
                boss->sprites[2]->hidden = boss->sprites[3]->hidden;
        }
        else
        {
            boss->sprites[2]->hidden = TRUE;
        }
    }
    if (!boss->sprites[4]->hidden)
    {
        if (ENEMY_ANIM(enemy) == 7)
            boss->sprites[4]->hidden = FALSE;
        else
            boss->sprites[4]->hidden = TRUE;
    }
    for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
    {
        if (!boss->sprites[i]->hidden && !Sub_080A8064(enemy->gs, boss->sprites[i], 20, 20))
            boss->sprites[i]->hidden = TRUE;
    }
    if (boss->stage != GEAR_BOSS_FIGHTING)
    {
        boss->sprites[3]->hidden = TRUE;
        boss->sprites[4]->hidden = TRUE;
    }
}

// 0x080A8870
void Sub_080A8870(struct Enemy *enemy, struct GearBoss *boss)
{
    s32 i;

    for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
    {
        if (boss->sprites[i] != NULL)
            Sub_0801B064(boss->sprites[i]);
    }
}

// 0x080A8890
void Sub_080A8890(struct Enemy *enemy, struct GearBoss *boss, u32 phase)
{
    ENEMY_PHASE(enemy) = phase;
    ENEMY_TIMER(enemy) = 0;
    boss->step = 0;
    boss->shotCount = 0;
}

// 0x080A88AC
void Sub_080A88AC(struct Enemy *enemy)
{
    struct Enemy *gearEnemy = ENEMY_WORK(enemy, GearBossWork)->gear;
    struct BossGear *gear = ENEMY_WORK(gearEnemy, BossGear);
    struct RailMover *mover;
    s32 offset;

    if (!gear->isDetached)
    {
        mover = &gear->mover;
        Sub_080450C0(gearEnemy, mover, TRUE);
        offset = enemy->direction == 2 ? 30 : -30;
        gearEnemy->spawnPos.x = enemy->pos.x + offset;
        gearEnemy->spawnPos.y = enemy->pos.y + 8;
        Sub_08044E8C(gearEnemy, mover);
    }
}

// 0x080A88FC
bool32 Sub_080A88FC(struct Enemy *enemy, struct GearBoss *boss)
{
    struct GearBossWork *work = ENEMY_WORK(enemy, GearBossWork);
    s32 i;

    switch (boss->step)
    {
    case 0:
        for (i = 0; i < GEAR_BOSS_SPOT_COUNT; i++)
        {
            if (!boss->spots[i].isTaken)
            {
                boss->spot = i;
                break;
            }
        }
        work->gear = Sub_0801B2C4(enemy, ENEMY_TYPE_GEAR, (u16)enemy->hitPoints, enemy->spawnPos.x, enemy->spawnPos.y);
        boss->step++;
        break;
    case 1:
        if (!Sub_08019B88() && !Sub_0800B234(enemy->gs, 0xFFFF))
        {
            GameState_InitLockFlags(enemy->gs, 0x77);
            boss->step++;
        }
        break;
    case 2:
        if (GameFlag_Get(enemy->gs, GAME_FLAG_INTRO_SEEN))
        {
            boss->step = 0xFF;
            break;
        }
        GameFlag_Set(enemy->gs, GAME_FLAG_INTRO_SEEN);
        Sub_08017780(enemy->gs);
        Sub_0801199C(enemy->gs, 3);
        Sub_08017C24(enemy->gs, 3);
        Sub_08017C24(enemy->gs, 0);
        GameState_InitLockFlags(enemy->gs, 1);
        Sub_0802140C(enemy->gs, 1);
        boss->step++;
        break;
    case 3:
        Sub_08029E54(SOUND_INTRO);
        Sub_0806B820(enemy->gs, 0);
        boss->step++;
        break;
    case 4:
        if (!Sub_0806B864())
        {
            Sub_080673E0(0);
            Sub_0806763C(enemy->gs, 0, 0);
            GameState_InitLockFlags(enemy->gs, 0x13);
            boss->step++;
        }
        break;
    default:
        if (Sub_08067784() != TRUE)
        {
            boss->sound = Sub_080EAF80(SONG_BOSS);
            GameState_ResetLockFlags(enemy->gs);
            Sub_0801C17C(enemy);
            Sub_080A8890(enemy, boss, GEAR_BOSS_BACK_OFF);
        }
        break;
    }
    return TRUE;
}

// 0x080A8A48
bool32 Sub_080A8A48(struct Enemy *enemy, struct GearBoss *boss)
{
    float distance = Sub_0807697C(enemy->pos, boss->spots[boss->spot].pos);

    if (boss->time == 0.0f)
        boss->time = distance / FLIGHT_TIME;
    if (ENEMY_TIMER(enemy) < FLIGHT_TIME)
    {
        Sub_08076894(enemy->pos, boss->spots[boss->spot].pos, &boss->speed, boss->time, 1000);
        enemy->speed.x.fixed = boss->speed.x.fixed;
        enemy->speed.y.fixed = boss->speed.y.fixed;
        if (boss->speed.x.fixed > 0)
            enemy->direction = 3;
        else
            enemy->direction = 2;
        Sub_0801C1C8(enemy);
        ENEMY_TIMER(enemy)++;
    }
    else
    {
        boss->time = 0.0f;
        boss->speed.x.fixed = 0;
        boss->speed.y.fixed = 0;
        enemy->speed.x.fixed = (boss->spots[boss->spot].pos.x - enemy->pos.x) << 16;
        enemy->speed.y.fixed = (boss->spots[boss->spot].pos.y - enemy->pos.y) << 16;
        Sub_0801C1C8(enemy);
        if (boss->spots[boss->spot].side)
            enemy->direction = 3;
        else
            enemy->direction = 2;
        Sub_080A8890(enemy, boss, GEAR_BOSS_DESCEND);
    }
    return TRUE;
}

// 0x080A8B54
bool32 Sub_080A8B54(struct Enemy *enemy, struct GearBoss *boss)
{
    float distance;
    struct MapOffset target = {
        boss->spots[boss->spot].pos.x,
        boss->spots[boss->spot].pos.y - 0x58,
    };

    distance = Sub_0807697C(enemy->pos, target);
    if (boss->time == 0.0f)
        do { boss->time = distance / FLIGHT_TIME; } while (0);  /* FAKEMATCH: the loop only raises the register priority of distance */
    ENEMY_TIMER(enemy)++;
    if (ENEMY_TIMER(enemy) < FLIGHT_TIME)
    {
        Sub_08076894(enemy->pos, target, &boss->speed, boss->time, 1000);
        enemy->speed.x.fixed = boss->speed.x.fixed;
        enemy->speed.y.fixed = boss->speed.y.fixed;
        Sub_0801C1C8(enemy);
    }
    else
    {
        boss->time = 0.0f;
        boss->speed.x.fixed = 0;
        boss->speed.y.fixed = 0;
        enemy->speed.x.fixed = (boss->spots[boss->spot].pos.x - enemy->pos.x) << 16;
        enemy->speed.y.fixed = (boss->spots[boss->spot].pos.y - enemy->pos.y) << 16;
        Sub_080A8890(enemy, boss, GEAR_BOSS_STOMP);
    }
    return TRUE;
}

// 0x080A8C28
bool32 Sub_080A8C28(struct Enemy *enemy, struct GearBoss *boss)
{
    u8 speedsX[12];
    u8 speedsY[12];

    memcpy(speedsX, gUnk_084022F8, sizeof(speedsX));
    memcpy(speedsY, gUnk_08402304, sizeof(speedsY));
    ENEMY_TIMER(enemy)++;
    if (ENEMY_TIMER(enemy) >= ARRAY_COUNT(speedsX))
    {
        Sub_080A8890(enemy, boss, GEAR_BOSS_LAND);
    }
    else
    {
        if (enemy->direction == 2)
            enemy->speed.x.fixed = -(speedsX[ENEMY_TIMER(enemy)] << 16);
        else
            enemy->speed.x.fixed = speedsX[ENEMY_TIMER(enemy)] << 16;
        enemy->speed.y.fixed = -(speedsY[ENEMY_TIMER(enemy)] << 16);
        Sub_0801C1C8(enemy);
    }
    return TRUE;
}

// 0x080A8CB0
bool32 Sub_080A8CB0(struct Enemy *enemy, struct GearBoss *boss)
{
    u8 speedsX[16];
    u8 speedsY[16];

    memcpy(speedsX, gUnk_08402310, sizeof(speedsX));
    memcpy(speedsY, gUnk_08402320, sizeof(speedsY));
    if (++ENEMY_TIMER(enemy) > 16)
    {
        if (boss->sprites[0]->anim.event == ANIM_EVENT_END)
            Sub_080A8890(enemy, boss, GEAR_BOSS_SHOOT);
    }
    else
    {
        if (ENEMY_TIMER(enemy) <= 5)
            boss->isFrozen = TRUE;
        else
            boss->isFrozen = FALSE;
        if (enemy->direction == 2)
            enemy->speed.x.fixed = -(speedsX[ENEMY_TIMER(enemy)] << 16);
        else
            enemy->speed.x.fixed = speedsX[ENEMY_TIMER(enemy)] << 16;
        enemy->speed.y.fixed = speedsY[ENEMY_TIMER(enemy)] << 16;
        if (Sub_0801C624(enemy))
        {
            Sub_0807F54C(enemy->gs, enemy->pos.x, enemy->pos.y + 22);
            ENEMY_TIMER(enemy) = 16;
        }
        else
        {
            Sub_0801C1C8(enemy);
        }
    }
    return TRUE;
}

// 0x080A8D78
bool32 Sub_080A8D78(struct Enemy *enemy, struct GearBoss *boss)
{
    s32 x, y;

    switch (boss->step)
    {
    case 0:
        ENEMY_TIMER(enemy)++;
        if (ENEMY_TIMER(enemy) > 30)
        {
            ENEMY_TIMER(enemy) = 0;
            boss->unk08_1 = FALSE;
            boss->isFrozen = FALSE;
            boss->step++;
        }
        else
        {
            boss->isFrozen = TRUE;
        }
        break;
    case 1:
        if (boss->sprites[0]->anim.index == 3)
        {
            if (enemy->direction == 2)
                x = enemy->pos.x - 26;
            else
                x = enemy->pos.x + 26;
            y = enemy->pos.y + 14;
            Sub_08029E54(SOUND_SHOOT);
            Sub_0801B2C4(enemy, ENEMY_TYPE_SHOT, 0, x, y)->direction = enemy->direction;
            boss->step++;
            boss->shotCount++;
            if (boss->shotCount > 2)
            {
                ENEMY_TIMER(enemy) = 0;
                boss->step = 3;
            }
        }
        break;
    case 2:
        ENEMY_TIMER(enemy)++;
        if (ENEMY_TIMER(enemy) > 7)
        {
            ENEMY_TIMER(enemy) = 0;
            boss->step = 1;
        }
        break;
    case 3:
        ENEMY_TIMER(enemy)++;
        if (ENEMY_TIMER(enemy) > 10)
        {
            Sub_080A8890(enemy, boss, GEAR_BOSS_EXPOSE_GEAR);
            boss->isFrozen = TRUE;
        }
        break;
    }
    return TRUE;
}

// 0x080A8E88
bool32 Sub_080A8E88(struct Enemy *enemy, struct GearBoss *boss)
{
    switch (boss->step)
    {
    case 0:
        if (!boss->unk08_1)
        {
            if (enemy->direction == 2)
                enemy->direction = 3;
            else
                enemy->direction = 2;
            boss->isFrozen = FALSE;
        }
        else
        {
            ENEMY_TIMER(enemy) = 60;
        }
        Sub_08029E54(SOUND_GEAR_OUT);
        boss->step++;
    case 1:
        if (boss->sprites[0]->anim.event == ANIM_EVENT_END || boss->unk08_1)
        {
            boss->unk08_2 = TRUE;
            boss->step++;
        }
        else
        {
            boss->unk08_2 = FALSE;
            break;
        }
    case 2:
        if (ENEMY_TIMER(enemy) > 60 && !ENEMY_WORK(ENEMY_WORK(enemy, GearBossWork)->gear, BossGear)->isTurning)
        {
            boss->isGearExposed = FALSE;
            boss->isFrozen = FALSE;
            Sub_080A8890(enemy, boss, GEAR_BOSS_BACK_OFF);
            Sub_08018E94(gUnk_08234FAC, boss->paletteOffset, PALETTE_SIZE);
            Sub_08029E54(SOUND_GEAR_IN);
            break;
        }
        if (Sub_08019B88() == TRUE)
            break;
        if (boss->paletteTimer == 0)
            Sub_08018E94(gUnk_08234FAC, boss->paletteOffset, PALETTE_SIZE);
        else if (boss->paletteTimer == 8)
            Sub_08018E94(gUnk_08402190, boss->paletteOffset, PALETTE_SIZE);
        boss->paletteTimer++;
        boss->paletteTimer %= 16;
        if (ENEMY_WORK(ENEMY_WORK(enemy, GearBossWork)->gear, BossGear)->isTurning)
        {
            Sub_08029E54(SOUND_GEAR_TURNS);
            boss->isGearExposed = TRUE;
            Sub_080A8890(enemy, boss, GEAR_BOSS_GEAR_TURNING);
            Sub_08018E94(gUnk_08234FAC, boss->paletteOffset, PALETTE_SIZE);
        }
        else
        {
            ENEMY_TIMER(enemy)++;
        }
        break;
    }
    return TRUE;
}

// 0x080A8FE4
bool32 Sub_080A8FE4(struct Enemy *enemy, struct GearBoss *boss)
{
    if (ENEMY_TIMER(enemy) > 60 || !ENEMY_WORK(ENEMY_WORK(enemy, GearBossWork)->gear, BossGear)->isTurning)
    {
        boss->isGearExposed = FALSE;
        boss->isFrozen = FALSE;
        Sub_080A8890(enemy, boss, GEAR_BOSS_BACK_OFF);
        Sub_08029E54(SOUND_GEAR_IN);
    }
    else
    {
        boss->isGearExposed = TRUE;
        ENEMY_TIMER(enemy)++;
    }
    return TRUE;
}

// 0x080A903C
bool32 Sub_080A903C(struct Enemy *enemy, struct GearBoss *boss)
{
    Sub_0801B1C4(enemy);
    return FALSE;
}

// 0x080A9048
bool32 Sub_080A9048(struct Enemy *enemy, struct GearBoss *boss)
{
    u8 speedsY[25];
    u8 speedsX[25];

    memcpy(speedsY, gUnk_08402350, sizeof(speedsY));
    memcpy(speedsX, gUnk_08402369, sizeof(speedsX));
    if (ENEMY_TIMER(enemy) > 20)
    {
        Sub_080A8890(enemy, boss, GEAR_BOSS_BACK_OFF_END);
    }
    else if (boss->sprites[0]->anim.index > 2)
    {
        if (ENEMY_TIMER(enemy) == 0)
        {
            if (enemy->direction == 2)
                Sub_080A9BF4(enemy->pos.x + 10, enemy->pos.y + 10);
            else
                Sub_080A9BF4(enemy->pos.x - 10, enemy->pos.y + 10);
        }
        if (enemy->direction == 2)
            enemy->speed.x.fixed = -(speedsX[ENEMY_TIMER(enemy)] << 16);
        else
            enemy->speed.x.fixed = speedsX[ENEMY_TIMER(enemy)] << 16;
        enemy->speed.y.fixed = -(speedsY[ENEMY_TIMER(enemy)] << 16);
        Sub_0801C1C8(enemy);
        ENEMY_TIMER(enemy)++;
    }
    return TRUE;
}

// 0x080A9108
bool32 Sub_080A9108(struct Enemy *enemy, struct GearBoss *boss)
{
    if (boss->sprites[0]->anim.event == ANIM_EVENT_END)
        Sub_080A8890(enemy, boss, GEAR_BOSS_FALL);
    return TRUE;
}

// 0x080A9124
bool32 Sub_080A9124(struct Enemy *enemy, struct GearBoss *boss)
{
    if (boss->sprites[0]->anim.event == ANIM_EVENT_END)
    {
        Sub_080AF220(enemy->pos.x, boss->floorY - 8, boss->palette44);
        Sub_080A8890(enemy, boss, GEAR_BOSS_HOP);
        Sub_08029E54(SOUND_STOMP);
    }
    return TRUE;
}

// 0x080A915C
bool32 Sub_080A915C(struct Enemy *enemy, struct GearBoss *boss)
{
    switch (boss->step)
    {
    case 0:
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = 0x80000;
    case 1:
        if (enemy->pos.y > boss->floorY)
        {
            enemy->speed.y.fixed = 0;
            Sub_080AF220(enemy->pos.x, boss->floorY - 8, boss->palette44);
            Sub_080A8890(enemy, boss, GEAR_BOSS_FALL_AWAY);
            Sub_08029E54(SOUND_STOMP);
        }
        else
        {
            Sub_0801C1C8(enemy);
        }
        break;
    }
    return TRUE;
}

// 0x080A91BC
bool32 Sub_080A91BC(struct Enemy *enemy, struct GearBoss *boss)
{
    s32 prevSpot;
    s32 spot;

    switch (boss->step)
    {
    case 0:
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = 0x80000;
    case 1:
        if (enemy->pos.y > boss->spots[boss->spot].pos.y)
        {
            enemy->speed.y.fixed = 0;
            boss->unk14 = 0;
            prevSpot = boss->spot;
            do
            {
                spot = Mod(Random(), GEAR_BOSS_SPOT_COUNT);
                boss->spot = spot;
            } while (prevSpot == spot);
            if (boss->stage > GEAR_BOSS_GEAR_LOST)
            {
                GameState_ResetLockFlags(enemy->gs);
                Sub_0801B1C4(enemy);
                return FALSE;
            }
            Sub_080A8890(enemy, boss, GEAR_BOSS_FLY);
        }
        else
        {
            Sub_0801C1C8(enemy);
        }
        break;
    }
    return TRUE;
}

// 0x080A9238
void Sub_080A9238(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    s32 pos = 0;
    struct GearBossWork *work = ENEMY_WORK(enemy, GearBossWork);
    struct GearBoss *boss;
    struct EnemySpawn object;
    u32 index;
    s32 i;

    work->boss = AllocZeroed(sizeof(struct GearBoss));
    boss = work->boss;
    if (GameFlag_Get(enemy->gs, GAME_FLAG_DEFEATED))
    {
        if (!Sub_0800B434(enemy->gs))
        {
            index = Sub_0801243C(enemy->gs->map, ENEMY_TYPE_REWARD_SPOT, &pos, TRUE);
            if (index == ENEMY_INDEX_NONE)
            {
                Sub_0801B2C4(enemy, ENEMY_TYPE_REWARD, 0, 240, 150);
            }
            else
            {
                Sub_08012710(enemy->gs, index, &object);
                Sub_0801B2C4(enemy, ENEMY_TYPE_REWARD, 0, object.x, object.y);
            }
        }
        Sub_080A8890(enemy, boss, GEAR_BOSS_DELETE);
        return;
    }

    if (!GameFlag_Get(enemy->gs, GAME_FLAG_INTRO_SEEN))
        Sub_080673E0(1);
    ENEMY_PHASE(enemy) = GEAR_BOSS_INTRO;
    ENEMY_ANIM(enemy) = 0;
    Sub_0801AED0(enemy, 22);
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 22);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 16, 22);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 16, 22);
    Sub_080A80CC(enemy, boss);
    Sub_080A81CC(enemy, boss);
    index = 0;                  /* FAKEMATCH: keeps the 0 apart from the known result of GameFlag_Get */
    pos = index;
    for (i = 0; i < GEAR_BOSS_SPOT_COUNT; i++)
    {
        index = Sub_0801243C(enemy->gs->map, ENEMY_TYPE_SPOT, &pos, TRUE);
        Sub_08012710(enemy->gs, index, &object);
        boss->spots[i].isTaken = object.param;
        boss->spots[i].side = object.param >> 8;
        boss->spots[i].pos.x = object.x;
        boss->spots[i].pos.y = object.y;
    }
    do { boss->floorY = object.y - 0x58; } while (0);   /* FAKEMATCH: raises the register priority of boss */
    for (i = 0; i < GEAR_BOSS_SPOT_COUNT; i++)
    {
        if (!boss->spots[i].isTaken)
        {
            if (boss->spots[i].side)
                enemy->direction = 3;
            else
                enemy->direction = 2;
            break;
        }
    }
    enemy->direction = 3;
}

// 0x080A93BC
void Sub_080A93BC(struct Enemy *enemy)
{
    struct GearBoss *boss = GEAR_BOSS(enemy);

    enemy->prevPos = enemy->pos;
    if (boss->stage == GEAR_BOSS_GEAR_LOST && !Sub_0800B234(enemy->gs, 1)
     && Sub_080118A8(enemy->gs) != 2 && Sub_080118A8(enemy->gs) != 3)
    {
        Sub_0802140C(enemy->gs, 1);
        GameState_InitLockFlags(enemy->gs, 1);
        boss->stage++;
    }
    else if (boss->stage == GEAR_BOSS_DEFEATED)
    {
        Sub_0801B2C4(enemy, ENEMY_TYPE_REWARD, 1, enemy->pos.x, enemy->pos.y)->direction = enemy->direction;
        GameFlag_Set(enemy->gs, GAME_FLAG_DEFEATED);
        Sub_0802FF64(enemy->gs, 0);
        GameState_InitLockFlags(enemy->gs, 1);
        boss->stage++;
    }
    if (gUnk_084021B0[ENEMY_PHASE(enemy)].func(enemy, boss))
    {
        Sub_080A81CC(enemy, boss);
        Sub_0801C010(enemy, (u32)boss->flash);
        Sub_080A88AC(enemy);
    }
}

// 0x080A9488
void Sub_080A9488(struct Enemy *enemy)
{
    struct GearBoss *boss = GEAR_BOSS(enemy);

    Sub_080A8870(enemy, boss);
    if (boss != NULL)
        Free(boss);
}

// 0x080A94A8
u32 Sub_080A94A8(struct Enemy *enemy, struct EnemyHit *hit)
{
    Sub_0801C128(enemy, hit, 0);
    return 1;
}

// 0x080A94B8
u32 Sub_080A94B8(struct Enemy *enemy, struct DrillHit *hit)
{
    struct GearBoss *boss = GEAR_BOSS(enemy);

    Sub_080117FC(enemy->gs, 8);
    Sub_0801BFE4(enemy, (u32)boss->flash, FALSE);
    if (ENEMY_PHASE(enemy) != GEAR_BOSS_EXPOSE_GEAR && ENEMY_PHASE(enemy) != GEAR_BOSS_GEAR_TURNING)
        Sub_080117FC(enemy->gs, 0x80);
    return 0;
}

// 0x080A94F4
void Sub_080A94F4(struct Enemy *enemy)
{
    struct GearBoss *boss = GEAR_BOSS(enemy);
    s32 i;

    boss->savedDirection = enemy->direction;
    for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
    {
        if (boss->sprites[i] != NULL)
        {
            boss->savedPriority[i] = boss->sprites[i]->priority;
            boss->savedHidden[i] = boss->sprites[i]->hidden;
            Sub_0801BF48(&boss->savedAnim[i], boss->sprites[i]);
            Sub_0801B064(boss->sprites[i]);
        }
    }
}

// 0x080A954C
void Sub_080A954C(struct Enemy *enemy)
{
    struct GearBoss *boss = GEAR_BOSS(enemy);
    u8 isFrozen = boss->isFrozen;
    s32 i;

    if (ENEMY_PHASE(enemy) == GEAR_BOSS_LAND)
        boss->isFrozen = FALSE;
    Sub_080A810C(enemy, boss);
    enemy->direction = boss->savedDirection;
    for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
    {
        Sub_0801BF58(&boss->savedAnim[i], boss->sprites[i]);
        Sub_0801AEF0(enemy, boss->sprites[i]);
    }
    if (ENEMY_PHASE(enemy) == GEAR_BOSS_EXPOSE_GEAR)
        Sub_080A8524(enemy, boss);
    else
        Sub_080A8524(enemy, boss);
    for (i = 0; i < GEAR_BOSS_SPRITE_COUNT; i++)
    {
        boss->sprites[i]->priority = boss->savedPriority[i];
        boss->sprites[i]->hidden = boss->savedHidden[i];
    }
    boss->isFrozen = isFrozen;
}

// ---------------------------------------------------------------- Gear

// 0x080A960C
void Sub_080A960C(struct Enemy *enemy, struct BossGear *gear)
{
    struct SpriteObj *sprite;

    gear->mover.sprite = Sub_0801AF20(enemy, 6);
    gear->mover.sprite->oam.bits.priority = 2;
    sprite = gear->mover.sprite;
    sprite->tiles = gUnk_08407C34;
    sprite->priority = 0xA0;
    sprite->oam.bits.paletteNum = Sub_08012810(0x44);
    Sub_080A9658(enemy);
}

// 0x080A9658
// Puts the gear where the boss would show its own
void Sub_080A9658(struct Enemy *enemy)
{
    struct BossGear *gear = ENEMY_WORK(enemy, BossGear);
    struct GearBoss *boss = GEAR_BOSS(enemy->parent);

    gear->mover.sprite->x = boss->sprites[3]->x;
    gear->mover.sprite->y = boss->sprites[3]->y;
    gear->mover.sprite->offsetX = boss->sprites[3]->offsetX;
    gear->mover.sprite->offsetY = boss->sprites[3]->offsetY;
    gear->mover.sprite->priority = boss->sprites[3]->priority;
    gear->mover.sprite->anim.hFlip = boss->sprites[3]->anim.hFlip;
    gear->mover.sprite->oam.bits.paletteNum = boss->sprites[3]->oam.bits.paletteNum;
    if (enemy->direction == 2)
        gear->mover.sprite->anim.hFlip = TRUE;
    else
        gear->mover.sprite->anim.hFlip = FALSE;
    if ((ENEMY_PHASE(gear->boss) == GEAR_BOSS_GEAR_TURNING || ENEMY_PHASE(gear->boss) == GEAR_BOSS_EXPOSE_GEAR)
     && Sub_08048AE8(enemy->gs, gear->mover.sprite, 32, 32) == TRUE)
        gear->mover.sprite->hidden = GEAR_BOSS(enemy->parent)->isGearHidden;
    else
        gear->mover.sprite->hidden = TRUE;
}

// 0x080A9700
void Sub_080A9700(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct BossGear *gear = ENEMY_WORK(enemy, BossGear);
    s8 side, dir;
    s32 pos;

    Sub_080A960C(enemy, gear);
    SpriteAnim_Start(gear->mover.sprite, 0, 0);
    SpriteAnimOffset_ApplyFrame(gear->mover.sprite, gUnk_08407C4C, OFFSET_MODE_RAW);
    pos = GameVar_Get(enemy->gs, 0);
    if (pos == 0)
        pos = GEAR_POS_MAX;
    Sub_08045124(1, &side, &dir);
    Sub_0804503C(enemy, &gear->mover, side, dir, pos, GEAR_POS_MAX, 14);
    gear->boss = enemy->parent;
    Sub_08012C08(&enemy->body, &enemy->pos, 13, 4);
    enemy->drillRect = enemy->hitRect = enemy->body;
}

// 0x080A978C
void Sub_080A978C(struct Enemy *enemy)
{
    struct BossGear *gear = ENEMY_WORK(enemy, BossGear);
    struct SpriteObj *sprite = gear->mover.sprite;

    gear->isTurning = FALSE;
    enemy->prevPos = enemy->pos;
    enemy->direction = enemy->parent->direction;
    if (!enemy->drillTouching)
        Sub_080561A4(enemy);
    switch (ENEMY_PHASE(enemy))
    {
    case BOSS_GEAR_ATTACHED:
        Sub_080A9658(enemy);
        break;
    case BOSS_GEAR_FLIES_OFF:
        enemy->fixedPos.x.part.pixel = enemy->pos.x;
        enemy->fixedPos.y.part.pixel = enemy->pos.y;
        if (enemy->direction == 2)
            enemy->speed.x.fixed = -(gUnk_08407C24[gear->step] << 16);
        else
            enemy->speed.x.fixed = gUnk_08407C24[gear->step] << 16;
        enemy->speed.y.fixed = gUnk_08407C2C[gear->step] << 16;
        Sub_0801C1C8(enemy);
        gear->step++;
        if (gear->step == 4)
            ENEMY_PHASE(enemy) = BOSS_GEAR_FALL;
        break;
    case BOSS_GEAR_FALL:
        gear->mover.sprite->priority = 0x95;
        enemy->fixedPos.x.part.pixel = enemy->pos.x;
        enemy->fixedPos.y.part.pixel = enemy->pos.y;
        enemy->fallSpeed = 0x10000;
        Sub_0801CE04(enemy);
        SpriteAnim_Start(sprite, 0, 0);
        SpriteAnimOffset_ApplyFrame(gear->mover.sprite, gUnk_08407C4C, OFFSET_MODE_RAW);
        ENEMY_PHASE(enemy) = BOSS_GEAR_FALLING;
        break;
    case BOSS_GEAR_FALLING:
        if (Sub_0801CE10(enemy))
        {
            Sub_08029E54(SOUND_GEAR_LANDS);
            ENEMY_PHASE(enemy) = BOSS_GEAR_ON_GROUND;
        }
        break;
    case BOSS_GEAR_ON_GROUND:
        ENEMY_TIMER(enemy)++;
        if (ENEMY_TIMER(enemy) == 20)
        {
            Sub_0801B0B4(enemy->index);
            Sub_0801BE28(enemy);
            Sub_0801B1C4(enemy);
            gear->isGone = TRUE;
            return;
        }
        break;
    }
    Sub_0801C010(enemy, (u32)&gear->flash);
    sprite->x = enemy->pos.x;
    sprite->y = enemy->pos.y;
    Sub_08012C08(&enemy->body, &enemy->pos, 13, 4);
    ENEMY_SYNC_RECTS(enemy);
    if (ENEMY_PHASE(enemy) == BOSS_GEAR_ATTACHED)
    {
        if (GEAR_BOSS(enemy->parent)->isGearExposed)
            SpriteAnimOffset_Update(gear->mover.sprite, gUnk_08407C4C, OFFSET_MODE_RAW);
        else
            SpriteAnimOffset_ApplyFrame(gear->mover.sprite, gUnk_08407C4C, OFFSET_MODE_RAW);
    }
}

// 0x080A9968
void Sub_080A9968(struct Enemy *enemy)
{
    struct BossGear *gear = ENEMY_WORK(enemy, BossGear);

    GameVar_Set(enemy->gs, 0, gear->mover.pos);
    Sub_08044E64(&gear->mover);
}

// 0x080A998C
bool32 Sub_080A998C(struct Enemy *enemy, struct MapRect *rect)
{
    return FALSE;
}

// 0x080A9990
u32 Sub_080A9990(struct Enemy *enemy, struct EnemyHit *hit)
{
    return 0;
}

// 0x080A9994
u32 Sub_080A9994(struct Enemy *enemy, struct DrillHit *hit)
{
    struct BossGear *gear = ENEMY_WORK(enemy, BossGear);
    s32 side, pos, prevDir, animDir, drillGear, newPos;
    s32 direction, facing, isTouching;
    struct GearBoss *boss = GEAR_BOSS(gear->boss);

    side = hit->side;
    direction = hit->direction;
    facing = Sub_080304C8(enemy->gs);
    isTouching = Sub_080562A8(enemy);
    gear->isTurning = FALSE;
    pos = Sub_08044FBC(&gear->mover);
    prevDir = Sub_08045014(&gear->mover, 1);
    animDir = 2;
    if (side == 1)
        animDir = 3;
    if (ENEMY_PHASE(enemy) != BOSS_GEAR_ATTACHED
     || (ENEMY_PHASE(gear->boss) != GEAR_BOSS_EXPOSE_GEAR && ENEMY_PHASE(gear->boss) != GEAR_BOSS_GEAR_TURNING)
     || !GEAR_BOSS(enemy->parent)->unk08_2
     || direction == 0 || direction == 1 || facing != enemy->direction
     || (pos == GEAR_POS_LOCKED && prevDir != animDir)
     || !isTouching)
    {
        if (Sub_080561A4(enemy) == TRUE)
        {
            Sub_080323AC(enemy->gs, 0, -5);
            Sub_08029E54(SOUND_DRILL_REPELLED);
        }
        Sub_0801BFC0(enemy, (u32)&gear->flash, FALSE);
        return 0;
    }

    drillGear = Player_GetDrillGear(enemy->gs);
    side = hit->side;
    animDir = 2;
    if (side == 1)
        animDir = 3;
    prevDir = Sub_08045014(&gear->mover, 1);
    pos = Sub_08044FBC(&gear->mover);
    if (pos == GEAR_POS_LOCKED && prevDir != animDir)
    {
        Sub_080323AC(enemy->gs, 0, -2);
        Sub_08029E54(SOUND_DRILL_REPELLED);
        if (Sub_0801BFC0(enemy, (u32)&gear->flash, FALSE) == TRUE)
            Sub_08029E54(SOUND_GEAR_FLASH);
        return 0;
    }
    Sub_08044E70(&gear->mover, 3, gUnk_082C4310[drillGear], 3, animDir);
    Sub_08044FD8(enemy, &gear->mover, drillGear, side, 1);
    newPos = Sub_08044FBC(&gear->mover);
    if (newPos == 0)
    {
        Sub_080EAFB0(boss->sound);
        boss->stage = GEAR_BOSS_GEAR_LOST;
        Sub_0801BE08(gear->boss);
        gear->mover.pos = 0;
        ENEMY_PHASE(enemy) = BOSS_GEAR_FLIES_OFF;
        gear->isDetached = TRUE;
        Sub_080323AC(enemy->gs, 0, 3);
        Sub_08017780(enemy->gs);
    }
    else
    {
        gear->isTurning = TRUE;
        Sub_08056294(enemy, &enemy->body);
    }
    Sub_0801BFC0(enemy, (u32)&gear->flash, TRUE);
    return 1;
}

// 0x080A9B78
void Sub_080A9B78(struct Enemy *enemy)
{
    struct BossGear *gear = ENEMY_WORK(enemy, BossGear);

    gear->savedX = gear->mover.sprite->x;
    gear->savedY = gear->mover.sprite->y;
    Sub_08044E64(&gear->mover);
}

// 0x080A9B94
void Sub_080A9B94(struct Enemy *enemy)
{
    struct BossGear *gear = ENEMY_WORK(enemy, BossGear);

    Sub_080A960C(enemy, gear);
    Sub_080A88AC(enemy->parent);
    if (ENEMY_PHASE(enemy) == BOSS_GEAR_ATTACHED)
    {
        if (GEAR_BOSS(enemy->parent)->isGearExposed)
            SpriteAnimOffset_Update(gear->mover.sprite, gUnk_08407C4C, OFFSET_MODE_RAW);
        else
            SpriteAnimOffset_ApplyFrame(gear->mover.sprite, gUnk_08407C4C, OFFSET_MODE_RAW);
    }
    gear->mover.sprite->x = gear->savedX;
    gear->mover.sprite->y = gear->savedY;
}

// ---------------------------------------------------------------- Puff

// 0x080A9BF4
void Sub_080A9BF4(s32 x, s32 y)
{
    struct MapOffset pos = {x, y};

    Sub_0807E46C(&gUnk_08407C94, pos.x, pos.y, 0, 0);
}

// 0x080A9C1C
bool32 Sub_080A9C1C(struct Entity *entity, struct GearBossPuff *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D8E4, entity->x, entity->y, PUFF_PRIORITY);
    if (fx->sprite == NULL)
        return FALSE;
    SpriteAnim_Start(fx->sprite, 0, 0);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_08407C64, OFFSET_MODE_RAW);
    return TRUE;
}

// 0x080A9C5C
void Sub_080A9C5C(struct Entity *entity, struct GearBossPuff *fx)
{
    Sub_0807E98C(fx->sprite);
}

// 0x080A9C68
void Sub_080A9C68(struct Entity *entity, struct GearBossPuff *fx)
{
    SpriteAnim_SaveState(fx->sprite, &fx->anim);
    Sub_0807E98C(fx->sprite);
}

// 0x080A9C80
void Sub_080A9C80(struct Entity *entity, struct GearBossPuff *fx)
{
    fx->sprite = Sub_0807E8E4(&gUnk_0838D8E4, entity->x, entity->y, PUFF_PRIORITY);
    if (fx->sprite == NULL)
    {
        Sub_0807E5AC(entity);
        return;
    }
    SpriteAnim_RestoreState(fx->sprite, &fx->anim);
    SpriteAnimOffset_ApplyFrame(fx->sprite, gUnk_08407C64, OFFSET_MODE_RAW);
    Sub_0807EADC(entity, fx->sprite);
}

// 0x080A9CC8
void Sub_080A9CC8(struct Entity *entity, struct GearBossPuff *fx)
{
    SpriteAnimOffset_Update(fx->sprite, gUnk_08407C64, OFFSET_MODE_RAW);
    if (fx->sprite->anim.event == ANIM_EVENT_END)
        Sub_0807E4B4(entity);
    else
        Sub_0807EADC(entity, fx->sprite);
}
