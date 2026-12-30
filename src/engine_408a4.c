#include "engine_408a4.h"
#include "math_rng.h"

#define FLAG_CARRIER_BOSS_DEFEATED 112

// Argument of Sub_080121D0
struct ObjectParamMatch
{
    /* 0x0 */ u16 value;
    /* 0x2 */ u8 part;
};

extern s32 Sub_0800D79C(struct GameState *gs, u32 slot, u32 field);
extern bool8 Sub_0800DDD4(struct GameState *gs, const struct MapRect *rect);
extern s32 Sub_0800FC5C(struct GameState *gs, s32 slot);
extern void Sub_0800FCD8(struct GameState *gs, struct MapRect *out);
extern bool32 Sub_0800FDE4(struct GameState *gs);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);          // Shake the screen
extern bool32 Sub_08010BE0(void);
extern u8 Sub_080121D0(u16 roomId, u16 type, const void *arg, u32 filter);
extern s16 Sub_08012688(u16 type);
extern void Sub_08012710(struct GameState *gs, u8 index, struct EnemySpawn *out);
extern const struct EnemyType *Sub_08012A58(s32 type);
extern void Sub_08012BAC(struct MapOffset *point, s16 x, s16 y);
extern void Sub_08012C08(struct MapRect *out, const struct MapOffset *center, s16 width, s16 height);
extern s32 Sub_080175A8(struct GameState *gs);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_08029DF4(u8 speed);                                                 // Fade the music out
extern bool8 Sub_08029E18(void);
extern void Sub_08029E54(u16 song);
extern void Sub_0802A0B0(u16 song);
extern void Sub_0802AF60(struct GameState *gs);
extern void Sub_0802B5F8(struct GameState *gs, s32 count);
extern void Sub_08048A94(const u8 *src, u32 bg, u16 offset, s32 width, s32 height); // Load BG tiles
extern void Sub_0804CEDC(struct GameState *gs, struct MapOffset *pos, s32 arg2, s32 arg3);
extern s32 Sub_080561A4(struct Enemy *enemy);
extern void *Sub_080561FC(struct Enemy *enemy);
extern s32 Sub_08056294(struct Enemy *enemy, struct MapRect *rect);
extern s32 Sub_0807628C(struct GameState *gs);
extern void Sub_080762A4(struct GameState *gs, s32 arg);
extern void Sub_080762F8(struct GameState *gs, u32 music);
extern u32 Sub_0807DA10(struct GameState *gs, s32 maxHp, s32 x, s32 y);             // Create a boss HP bar
extern void Sub_0807DC90(u8 id, s32 oldHp, s32 newHp);

// ---------------------------------------------------------------- Boss

// 0x080408A4
void Sub_080408A4(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct EnemySpawn object;
    struct ObjectParamMatch match;
    struct CarrierBoss *boss = ENEMY_WORK(enemy, CarrierBoss);
    s32 room;
    u8 startIndex;
    u8 endIndex;
    s32 distance;
    s32 margin;

    Sub_0801AED0(enemy, 16);
    enemy->prevPos = enemy->pos;
    Sub_08041248(enemy, boss);
    Sub_080412E0(enemy, boss, FALSE);
    room = GameState_GetMap(enemy->gs);
    match.value = spawn->param;
    match.part = 0;
    startIndex = Sub_080121D0(room, 89, &match, 0);
    endIndex = Sub_080121D0(room, 90, &match, 0);
    Sub_08012710(enemy->gs, startIndex, &object);
    Sub_08012BAC(&boss->start, object.x, object.y);
    Sub_08012710(enemy->gs, endIndex, &object);
    Sub_08012BAC(&boss->end, object.x, object.y);
    if (boss->start.x < boss->end.x)
    {
        distance = boss->end.x;
        margin = boss->start.x;
        margin -= 72;
        distance -= margin;
        boss->spacing = distance / 3;
    }
    else
    {
        distance = boss->start.x;
        margin = boss->end.x;
        margin += 72;
        distance -= margin;
        boss->spacing = distance / 3;
    }
    Sub_080411BC(enemy, boss, 0);
    Sub_080411D0(enemy, boss);
    if (GameFlag_Get(enemy->gs, FLAG_CARRIER_BOSS_DEFEATED))
    {
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
    }
}

// 0x080409C8
void Sub_080409C8(struct Enemy *enemy)
{
    struct CarrierBoss *boss = ENEMY_WORK(enemy, CarrierBoss);
    u32 result;

    enemy->prevPos = enemy->pos;
    result = gUnk_082BB750[ENEMY_PHASE(enemy)](enemy, boss);
    if (result == BOSS_REMOVED)
        return;
    if (result != BOSS_PHASE_KEEP)
        Sub_080411BC(enemy, boss, result);
    Sub_080412E0(enemy, boss, FALSE);
    Sub_080411D0(enemy, boss);
}

// 0x08040A18
void Sub_08040A18(struct Enemy *enemy)
{
    Sub_080412C8(enemy, ENEMY_WORK(enemy, CarrierBoss));
    Sub_080561A4(enemy);
}

// 0x08040A30
void Sub_08040A30(struct Enemy *enemy)
{
    struct CarrierBoss *boss = ENEMY_WORK(enemy, CarrierBoss);
    s32 i;

    for (i = 0; i < 2; i++)
        Sub_0801BF48(&boss->savedAnims[i], boss->sprites[i]);
    Sub_080412C8(enemy, boss);
}

// 0x08040A68
void Sub_08040A68(struct Enemy *enemy)
{
    struct CarrierBoss *boss = ENEMY_WORK(enemy, CarrierBoss);
    s32 i;

    Sub_08041248(enemy, boss);
    for (i = 0; i < 2; i++)
        Sub_0801BF58(&boss->savedAnims[i], boss->sprites[i]);
    Sub_080412E0(enemy, boss, TRUE);
    Sub_080411D0(enemy, boss);
    Sub_0804131C(enemy, boss, boss->raised);
}

// 0x08040AC4
u32 Sub_08040AC4(struct Enemy *enemy, struct EnemyHit *hit)
{
    return 0;
}

// 0x08040AC8
u32 Sub_08040AC8(struct Enemy *enemy, struct DrillHit *hit)
{
    struct CarrierBoss *boss;
    s32 oldHitPoints;
    u32 result;

    if (Sub_080561FC(enemy) == NULL)
        return 0;
    boss = ENEMY_WORK(enemy, CarrierBoss);
    oldHitPoints = enemy->hitPoints;
    result = Sub_0801B4B4(enemy, hit, ENEMY_HIT_ALL & ~(ENEMY_HIT_SHOW_GAUGE | ENEMY_HIT_EFFECTS));
    Sub_0807DC90(boss->hpBarId, oldHitPoints, enemy->hitPoints);
    if (result == 2)
    {
        ENEMY_TIMER(enemy) = 1;
        Sub_080411BC(enemy, boss, 7);
        Sub_080561A4(enemy);
    }
    else if (result == 1)
    {
        Sub_08029E54(61);
    }
    return result;
}

// 0x08040B40
u32 Sub_08040B40(struct Enemy *enemy, struct DrillHit *hit)
{
    struct CarrierBoss *boss = ENEMY_WORK(enemy, CarrierBoss);
    u32 direction = hit->direction;

    if (enemy->hitPoints == 0 || !boss->vulnerable || direction != 0)
    {
        Sub_0802AF60(enemy->gs);
        Sub_0802B5F8(enemy->gs, 1);
        Sub_08029E54(75);
    }
    else if (Sub_08056294(enemy, &enemy->body))
    {
        return 1;
    }
    return 0;
}

// 0x08040B98
u32 Sub_08040B98(struct Enemy *enemy)
{
    struct CarrierBoss *boss = ENEMY_WORK(enemy, CarrierBoss);
    u32 result = Sub_0801B670(enemy);

    if (result == 2)
    {
        ENEMY_TIMER(enemy) = 1;
        Sub_080411BC(enemy, boss, 7);
    }
    return result;
}

// 0x08040BC4 (phase 0: wait for the player)
u32 Sub_08040BC4(struct Enemy *enemy, struct CarrierBoss *boss)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        if (Sub_0800FDE4(enemy->gs) == TRUE)
        {
            Sub_08029DF4(1);
            ENEMY_STEP(enemy)++;
        }
        break;
    case 1:
        if (++ENEMY_COUNT2(enemy) > 30)
        {
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 2:
        if (Sub_08029E18() == TRUE)
        {
            boss->loadedMax = 3;
            boss->firstLoaded = 0;
            boss->carrierCount = 0;
            boss->vulnerable = FALSE;
            boss->hpBarId = Sub_0807DA10(enemy->gs, enemy->maxHitPoints, 120, 148);
            Sub_080762F8(enemy->gs, 340);
            return 2;
        }
        break;
    }
    return BOSS_PHASE_KEEP;
}

// 0x08040C5C (phase 1: on the ground, can be drilled)
u32 Sub_08040C5C(struct Enemy *enemy, struct CarrierBoss *boss)
{
    boss->vulnerable = TRUE;
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        if (++boss->timer >= 300)
        {
            boss->timer = 0;
            boss->vulnerable = FALSE;
            return 2;
        }
        if (enemy->drillHitting && Sub_080561FC(enemy) != NULL)
        {
            boss->timer = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 1:
        ENEMY_COUNT2(enemy)++;
        boss->shake ^= 1;
        if (ENEMY_COUNT2(enemy) > 90 || Sub_080175A8(enemy->gs) == 2)
        {
            Sub_080561A4(enemy);
            boss->vulnerable = FALSE;
            boss->shake = 0;
            return 2;
        }
        break;
    }
    return BOSS_PHASE_KEEP;
}

// 0x08040D0C (phase 2: rise)
u32 Sub_08040D0C(struct Enemy *enemy, struct CarrierBoss *boss)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08029E54(6);
        Sub_0801CECC(enemy);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        enemy->fixedPos.y.fixed -= 0x10000;
        enemy->pos.y = enemy->fixedPos.y.part.pixel;
        if (enemy->pos.y <= enemy->spawnPos.y - 24)
        {
            enemy->pos.y = enemy->spawnPos.y - 24;
            Sub_0801CECC(enemy);
            Sub_0804131C(enemy, boss, TRUE);
            Sub_0802A0B0(6);
            Sub_08029E54(287);
            if (!boss->firstWaveSent)
                return 3;
            return 6;
        }
        break;
    }
    return BOSS_PHASE_KEEP;
}

// 0x08040D94 (phase 3: send out a wave of carriers)
u32 Sub_08040D94(struct Enemy *enemy, struct CarrierBoss *boss)
{
    struct Carrier *carrier;
    u32 typeId;
    s32 offset;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08029E54(87);
        if (boss->firstLoaded > boss->carrierCount || boss->loadedCount >= boss->loadedMax)
        {
            typeId = CARRIER_EMPTY;
        }
        else if (!boss->firstWaveSent)
        {
            typeId = gUnk_082BB748[boss->loadedCount];
        }
        else if (ENEMY_COUNT2(enemy) == 0 && (Random() & 1))
        {
            typeId = 49;
            ENEMY_COUNT2(enemy)++;
        }
        else
        {
            typeId = 86;
        }
        carrier = ENEMY_WORK(Sub_0801B2C4(enemy, 89, typeId, boss->start.x, boss->start.y), Carrier);
        carrier->boss = enemy;
        carrier->start = boss->start;
        carrier->end = boss->end;
        if (boss->start.x < boss->end.x)
        {
            offset = boss->spacing * (3 - boss->carrierCount) + 36;
            carrier->targetX = boss->start.x + offset;
        }
        else
        {
            offset = boss->spacing * (3 - boss->carrierCount) + 36;
            carrier->targetX = boss->start.x - offset;
        }
        if (typeId != CARRIER_EMPTY)
        {
            boss->loadedCount++;
            boss->firstLoaded++;
        }
        boss->carrierCount++;
        ENEMY_TIMER(enemy) = (boss->spacing << 8) / 1024;
        if (boss->carrierCount == CARRIER_WAVE_SIZE)
        {
            boss->carrierCount = 0;
            boss->loadedCount = 0;
            boss->signal = 0;
            boss->firstWaveSent = TRUE;
            ENEMY_TIMER(enemy) = 0;
            ENEMY_STEP(enemy) = 2;
        }
        else
        {
            ENEMY_STEP(enemy) = 1;
        }
        break;
    case 1:
        Sub_08029E54(87);
        if (--ENEMY_TIMER(enemy) == 0)
            ENEMY_STEP(enemy) = 0;
        break;
    case 2:
        Sub_08029E54(87);
        if (++ENEMY_TIMER(enemy) == 15)
        {
            Sub_0802A0B0(87);
            Sub_08029E54(18);
            ENEMY_TIMER(enemy) = 0;
            boss->waveDone = TRUE;
            return 4;
        }
        break;
    }
    return BOSS_PHASE_KEEP;
}

// 0x08040F1C (phase 4: wait until the wave is defeated)
u32 Sub_08040F1C(struct Enemy *enemy, struct CarrierBoss *boss)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        boss->timer = 0;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (++boss->timer > 300 || Sub_080413B0(enemy) == 0)
        {
            boss->timer = 0;
            return 5;
        }
        break;
    }
    return BOSS_PHASE_KEEP;
}

// 0x08040F64 (phase 5: come down)
u32 Sub_08040F64(struct Enemy *enemy, struct CarrierBoss *boss)
{
    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08029E54(6);
        Sub_0801CECC(enemy);
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        enemy->fixedPos.y.fixed += 0x10000;
        enemy->pos.y = enemy->fixedPos.y.part.pixel;
        if (enemy->pos.y >= enemy->spawnPos.y)
        {
            enemy->pos.y = enemy->spawnPos.y;
            Sub_0801CECC(enemy);
            Sub_0804131C(enemy, boss, FALSE);
            Sub_0802A0B0(6);
            Sub_08029E54(283);
            return 1;
        }
        break;
    }
    return BOSS_PHASE_KEEP;
}

// 0x08040FDC (phase 6: choose the next wave)
u32 Sub_08040FDC(struct Enemy *enemy, struct CarrierBoss *boss)
{
    s32 count = Sub_080413B0(enemy);

    if (count == 255)
        return BOSS_PHASE_KEEP;
    if (count <= 4)
    {
        boss->loadedMax = 5 - count;
        if (boss->loadedMax > 3)
            boss->loadedMax = 3;
        boss->firstLoaded = Random() % (5 - boss->loadedMax);
        boss->carrierCount = 0;
        boss->signal = CARRIER_SIGNAL_LEAVE;
        boss->waveDone = FALSE;
        return 3;
    }
    return 4;
}

// 0x08041030 (phase 7: defeated)
u32 Sub_08041030(struct Enemy *enemy, struct CarrierBoss *boss)
{
    struct MapOffset pos;
    s32 searchPos;
    struct Enemy *other;
    s32 music;

    switch (ENEMY_STEP(enemy))
    {
    case 0:
        Sub_08010A64(2, 0, 40, 0);
        ENEMY_TIMER(enemy) = 0;
        ENEMY_STEP(enemy)++;
        // fallthrough
    case 1:
        if (ENEMY_TIMER(enemy) == 0)
        {
            pos.x = enemy->pos.x + gUnk_082BB770[ENEMY_COUNT2(enemy)][0];
            pos.y = enemy->pos.y + gUnk_082BB770[ENEMY_COUNT2(enemy)][1];
            Sub_0804CEDC(enemy->gs, &pos, 0, 0);
            Sub_08029E54(290);
            if (++ENEMY_COUNT2(enemy) == 8)
            {
                ENEMY_COUNT2(enemy) = 0;
                ENEMY_STEP(enemy)++;
            }
            else
            {
                ENEMY_TIMER(enemy) = 8;
            }
        }
        else
        {
            ENEMY_TIMER(enemy)--;
        }
        break;
    case 2:
        if (ENEMY_COUNT2(enemy) == 0)
        {
            ENEMY_COUNT2(enemy)++;
        }
        else
        {
            boss->signal = CARRIER_SIGNAL_EXPLODE;
            Sub_08029DF4(2);
            ENEMY_COUNT2(enemy) = 0;
            ENEMY_STEP(enemy)++;
        }
        break;
    case 3:
        if (Sub_08029E18() == TRUE)
            ENEMY_STEP(enemy)++;
        break;
    case 4:
        if (Sub_08010BE0() != TRUE)
        {
            Sub_08010A64(6, 0, 4, 0);
            music = Sub_0807628C(enemy->gs);
            Sub_080762A4(enemy->gs, music);
            Sub_08019084(-1, 2, 10, 0, 0x7FFF);
            GameFlag_Set(enemy->gs, FLAG_CARRIER_BOSS_DEFEATED);
            searchPos = 0;
            other = Sub_0801BC0C(&searchPos, 78);
            if (other != NULL)
                Sub_0801B1C4(other);
            Sub_0801B0B4(enemy->index);
            Sub_0801BE28(enemy);
            Sub_0801B1C4(enemy);
            return BOSS_REMOVED;
        }
        break;
    }
    return BOSS_PHASE_KEEP;
}

// 0x080411BC (start a phase)
void Sub_080411BC(struct Enemy *enemy, struct CarrierBoss *boss, u32 phase)
{
    ENEMY_STEP(enemy) = 0;
    ENEMY_COUNT2(enemy) = 0;
    ENEMY_PHASE(enemy) = phase;
}

// 0x080411D0 (update the rectangles and sprite positions)
void Sub_080411D0(struct Enemy *enemy, struct CarrierBoss *boss)
{
    u32 hidden;
    s32 i;

    Sub_08012C08(&enemy->body, &enemy->pos, 15, 24);
    enemy->drillRect = enemy->hitRect = enemy->body;
    boss->sprites[0]->x = enemy->pos.x;
    boss->sprites[1]->x = enemy->pos.x;
    boss->sprites[0]->y = enemy->pos.y - 8;
    boss->sprites[1]->y = enemy->pos.y + 16;
    if (Sub_0800DDD4(enemy->gs, &enemy->body) == TRUE)
        hidden = FALSE;
    else
        hidden = TRUE;
    for (i = 0; i < 2; i++)
    {
        boss->sprites[i]->hidden = hidden;
        boss->sprites[i]->x += boss->shake;
    }
}

// 0x08041248 (create the sprites)
void Sub_08041248(struct Enemy *enemy, struct CarrierBoss *boss)
{
    u32 priority = Sub_0800FC5C(enemy->gs, 0);

    boss->sprites[0] = Sub_0801AF20(enemy, 2);
    boss->sprites[0]->oam.bits.priority = priority;
    boss->sprites[0]->priority -= 2;
    SpriteAnim_Start(boss->sprites[0], 0, 0);
    boss->sprites[1] = Sub_0801AF20(enemy, 6);
    boss->sprites[1]->tiles = gUnk_082BB6F8;
    boss->sprites[1]->oam.bits.priority = priority;
    boss->sprites[1]->priority -= 2;
    SpriteAnim_Start(boss->sprites[1], 0, 0);
}

// 0x080412C8
void Sub_080412C8(struct Enemy *enemy, struct CarrierBoss *boss)
{
    s32 i;

    for (i = 0; i < 2; i++)
        Sub_0801B064(boss->sprites[i]);
}

// 0x080412E0
void Sub_080412E0(struct Enemy *enemy, struct CarrierBoss *boss, u32 redraw)
{
    s32 i;

    if (!redraw)
    {
        for (i = 0; i < 2; i++)
            SpriteAnim_Update(boss->sprites[i], gUnk_082BB6E8);
    }
    else
    {
        for (i = 0; i < 2; i++)
            SpriteAnim_ApplyFrame(boss->sprites[i], gUnk_082BB6E8);
    }
}

// 0x0804131C (switch the background tiles below the boss)
void Sub_0804131C(struct Enemy *enemy, struct CarrierBoss *boss, u32 raised)
{
    u32 bg = Sub_0800D79C(enemy->gs, 0, 2);

    boss->raised = raised;
    if (!raised)
    {
        Sub_08048A94(gUnk_082BB628, bg, 0x180, 1, 2);
        Sub_08048A94(gUnk_082BB628 + 64, bg, 0x1C1, 1, 1);
    }
    else
    {
        Sub_08048A94(gUnk_082BB688, bg, 0x180, 1, 2);
        Sub_08048A94(gUnk_082BB688 + 64, bg, 0x1C1, 1, 1);
    }
}

// 0x080413B0 (count the enemies left on screen, 255 while one is still hanging)
s32 Sub_080413B0(struct Enemy *enemy)
{
    struct MapRect screen;
    s32 posA;
    s32 posB;
    s32 countA;
    s32 countB;

    Sub_0800FCD8(enemy->gs, &screen);
    posA = 0;
    if (Sub_0801BCE0(&posA, 91, &screen) != NULL)
        return 255;
    countA = 0;
    countB = 0;
    posA = 0;
    posB = 0;
    Sub_0800FCD8(enemy->gs, &screen);
    while (Sub_0801BCE0(&posA, 49, &screen) != NULL)
        countA++;
    while (Sub_0801BCE0(&posB, 86, &screen) != NULL)
        countB++;
    return countA + countB;
}

// ---------------------------------------------------------------- Carrier

// 0x08041420
void Sub_08041420(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Carrier *carrier = ENEMY_WORK(enemy, Carrier);

    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    enemy->drillRect = enemy->hitRect = enemy->body;
    Sub_08041824(enemy);
    SpriteAnim_Start(carrier->sprites[0], 0, 0);
    SpriteAnim_Update(carrier->sprites[0], gUnk_082BB718[carrier->anim]);
    SpriteAnim_Start(carrier->sprites[1], 0, 0);
    SpriteAnim_Update(carrier->sprites[1], gUnk_082BB700);
    Sub_080417F8(enemy);
    carrier->typeId = spawn->param;
}

// 0x08041494
void Sub_08041494(struct Enemy *enemy)
{
    s32 arrived = FALSE;
    struct Carrier *carrier = ENEMY_WORK(enemy, Carrier);
    struct CarrierBoss *boss = ENEMY_WORK(carrier->boss, CarrierBoss);
    struct Enemy *cargo;

    if (carrier->state != CARRIER_EXPLODE && carrier->state != CARRIER_IDLE && boss->signal == CARRIER_SIGNAL_EXPLODE)
    {
        ENEMY_TIMER(enemy) = 1;
        if (carrier->state != CARRIER_IDLE)
            carrier->state = CARRIER_EXPLODE;
    }
    switch (carrier->state)
    {
    case CARRIER_START:
        if (carrier->typeId != CARRIER_EMPTY)
        {
            cargo = Sub_0801B2C4(enemy, 91, carrier->typeId, enemy->pos.x, enemy->pos.y + 48);
            carrier->cargo = cargo;
            ENEMY_WORK(cargo, Cargo)->sprite->oam.bits.priority = Sub_0800FC5C(enemy->gs, 0);
        }
        carrier->state++;
        break;
    case CARRIER_ARRIVE:
        carrier->speed += 0x400;
        if (carrier->start.x < carrier->end.x)
        {
            enemy->pos.x += carrier->speed >> 8;
            if (enemy->pos.x >= carrier->targetX)
                arrived = TRUE;
        }
        else
        {
            enemy->pos.x -= carrier->speed >> 8;
            if (enemy->pos.x <= carrier->targetX)
                arrived = TRUE;
        }
        carrier->speed &= 0xFF;
        if (carrier->typeId != CARRIER_EMPTY)
        {
            carrier->cargo->pos.x = enemy->pos.x;
            carrier->cargo->pos.y = enemy->pos.y + 48;
        }
        if (arrived)
        {
            carrier->sprites[0]->oam.bits.priority = 1;
            carrier->state++;
        }
        break;
    case CARRIER_DROP:
        carrier->anim = 0;
        SpriteAnim_Update(carrier->sprites[0], gUnk_082BB718[0]);
        if (carrier->sprites[0]->anim.event == ANIM_EVENT_END)
        {
            if (carrier->typeId != CARRIER_EMPTY)
            {
                Sub_0801B1C4(carrier->cargo);
                carrier->cargo = Sub_0801B2C4(enemy, carrier->typeId, 0, enemy->pos.x, enemy->pos.y + 61);
                carrier->cargo->flags &= ~ENEMY_CLASS_DESPAWNS;
                carrier->cargo->hitPoints = Sub_08012688(carrier->typeId);
                carrier->cargo->maxHitPoints = Sub_08012688(carrier->typeId);
            }
            SpriteAnim_Start(carrier->sprites[0], 0, 0);
            carrier->dropped = TRUE;
            carrier->state++;
        }
        break;
    case CARRIER_CLOSE:
        carrier->anim = 1;
        SpriteAnim_Update(carrier->sprites[0], gUnk_082BB718[1]);
        if (carrier->sprites[0]->anim.event == ANIM_EVENT_END)
        {
            carrier->sprites[0]->oam.bits.priority = Sub_0800FC5C(enemy->gs, 0);
            carrier->state++;
        }
        break;
    case CARRIER_DEPART:
        Sub_08029E54(87);
        carrier->speed += 0x400;
        if (carrier->start.x < carrier->end.x)
        {
            enemy->pos.x += carrier->speed >> 8;
            if (enemy->pos.x > carrier->end.x)
            {
                carrier->state = CARRIER_IDLE;
                return;
            }
        }
        else
        {
            enemy->pos.x -= carrier->speed >> 8;
            if (enemy->pos.x < carrier->end.x - 32)
            {
                Sub_0802A0B0(87);
                carrier->state = CARRIER_IDLE;
                return;
            }
        }
        carrier->speed &= 0xFF;
        break;
    case CARRIER_EXPLODE:
        if (ENEMY_TIMER(enemy) != 0)
        {
            ENEMY_TIMER(enemy)--;
            break;
        }
        if (carrier->cargo != NULL)
        {
            if (!carrier->dropped)
                Sub_0801B1C4(carrier->cargo);
            else if (enemy->gs != NULL)
                carrier->cargo->flags |= ENEMY_CLASS_DESPAWNS;
        }
        enemy->pos.y += 32;
        Sub_0801BE28(enemy);
        Sub_0801B1C4(enemy);
        return;
    case CARRIER_IDLE:
    default:
        if (boss->signal == CARRIER_SIGNAL_LEAVE)
        {
            Sub_0801B1C4(enemy);
            return;
        }
        if (boss->signal == CARRIER_SIGNAL_EXPLODE)
        {
            if (carrier->typeId != CARRIER_EMPTY && enemy->gs != NULL)
                carrier->cargo->flags |= ENEMY_CLASS_DESPAWNS;
            Sub_0801B1C4(enemy);
            return;
        }
        break;
    }
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    Sub_080417F8(enemy);
}

// 0x0804176C
void Sub_0804176C(struct Enemy *enemy)
{
    struct Carrier *carrier = ENEMY_WORK(enemy, Carrier);

    Sub_0801B064(carrier->sprites[0]);
    Sub_0801B064(carrier->sprites[1]);
}

// 0x08041784
void Sub_08041784(struct Enemy *enemy)
{
    struct Carrier *carrier = ENEMY_WORK(enemy, Carrier);

    Sub_0801BF48(&carrier->savedAnim, carrier->sprites[0]);
    Sub_0801B064(carrier->sprites[0]);
    Sub_0801B064(carrier->sprites[1]);
}

// 0x080417A8
void Sub_080417A8(struct Enemy *enemy)
{
    struct Carrier *carrier = ENEMY_WORK(enemy, Carrier);

    Sub_08041824(enemy);
    Sub_0801BF58(&carrier->savedAnim, carrier->sprites[0]);
    SpriteAnim_ApplyFrame(carrier->sprites[0], gUnk_082BB718[carrier->anim]);
    SpriteAnim_Start(carrier->sprites[1], 0, 0);
    SpriteAnim_Update(carrier->sprites[1], gUnk_082BB700);
    Sub_080417F8(enemy);
}

// 0x080417F8 (position the sprites)
void Sub_080417F8(struct Enemy *enemy)
{
    struct Carrier *carrier = ENEMY_WORK(enemy, Carrier);

    Sub_0801AEF0(enemy, carrier->sprites[0]);
    Sub_0801AEF0(enemy, carrier->sprites[1]);
    carrier->sprites[1]->y += 8;
    carrier->sprites[0]->y += 40;
}

// 0x08041824 (create the sprites)
void Sub_08041824(struct Enemy *enemy)
{
    struct Carrier *carrier = ENEMY_WORK(enemy, Carrier);

    carrier->sprites[0] = Sub_0801AF20(enemy, 2);
    carrier->sprites[0]->oam.bits.priority = Sub_0800FC5C(enemy->gs, 0);
    carrier->sprites[0]->priority--;
    carrier->sprites[1] = Sub_0801AF20(enemy, 10);
    carrier->sprites[1]->oam.bits.priority = Sub_0800FC5C(enemy->gs, 0);
    carrier->sprites[1]->priority--;
    carrier->sprites[1]->tiles = gUnk_082BB738;
}

// ---------------------------------------------------------------- Cargo

// 0x080418A4
void Sub_080418A4(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Cargo *cargo = ENEMY_WORK(enemy, Cargo);

    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    enemy->drillRect = enemy->hitRect = enemy->body;
    cargo->typeId = spawn->param;
    Sub_08041930(enemy, spawn->param);
}

// 0x080418DC
void Sub_080418DC(struct Enemy *enemy)
{
    struct Cargo *cargo = ENEMY_WORK(enemy, Cargo);

    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    Sub_0801AEF0(enemy, cargo->sprite);
}

// 0x080418FC
void Sub_080418FC(struct Enemy *enemy)
{
    Sub_0801B064(ENEMY_WORK(enemy, Cargo)->sprite);
}

// 0x08041908
void Sub_08041908(struct Enemy *enemy)
{
    Sub_0801B064(ENEMY_WORK(enemy, Cargo)->sprite);
}

// 0x08041914
void Sub_08041914(struct Enemy *enemy)
{
    struct Cargo *cargo = ENEMY_WORK(enemy, Cargo);

    Sub_08041930(enemy, cargo->typeId);
    Sub_0801AEF0(enemy, cargo->sprite);
}

// 0x08041930 (create the sprite with the graphics of the carried enemy type)
void Sub_08041930(struct Enemy *enemy, u32 typeId)
{
    struct Cargo *cargo = ENEMY_WORK(enemy, Cargo);
    u16 savedTypeId = enemy->typeId;
    const struct EnemyClass *savedClass = enemy->class;
    const struct EnemyType *savedType = enemy->type;

    enemy->typeId = typeId;
    enemy->class = gEnemyClasses[typeId];
    enemy->type = Sub_08012A58(typeId);
    cargo->sprite = Sub_0801AF20(enemy, 2);
    cargo->sprite->oam.bits.priority = Sub_0800FC5C(enemy->gs, 0);
    SpriteAnim_Start(cargo->sprite, 0, 0);
    SpriteAnim_Update(cargo->sprite, gUnk_082BB740);
    Sub_0801AEF0(enemy, cargo->sprite);
    enemy->typeId = savedTypeId;
    enemy->class = savedClass;
    enemy->type = savedType;
}
