#include "engine_419b0.h"

#define ABS(x) ((x) < 0 ? -(x) : (x))

extern void Sub_0800FCE4(struct GameState *gs, struct MapRect *out);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);              // Player position
extern u32 Sub_08011894(struct GameState *gs);
extern void Sub_08012C08(struct MapRect *out, const struct MapOffset *center, s16 width, s16 height);
extern void Sub_08029E54(u16 song);
extern void Sub_080420E0(struct Enemy *enemy);                                      // Create the sprites
extern void Sub_08042134(struct Enemy *enemy, u32 redraw);                          // Animate
extern void Sub_080422A8(struct Enemy *enemy);                                      // Position the sprites
extern void Sub_080422D8(struct Enemy *enemy, u32 anim);                            // Change the animation
extern void Sub_08042304(struct Enemy *enemy, u32 arg1);

// 0x080419B0
void Sub_080419B0(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct Charger *charger = ENEMY_WORK(enemy, Charger);

    Sub_0801AED0(enemy, 14);
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 14);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 8, 14);
    enemy->drillRect = enemy->hitRect;
    Sub_0801C194(enemy);
    Sub_080420E0(enemy);
    charger->script = 0;
    charger->reaction = CHARGER_NO_REACTION;
    Sub_08042304(enemy, 0);
    ENEMY_ANIM(enemy) = 0;
    Sub_08042134(enemy, FALSE);
    Sub_080422A8(enemy);
}

// 0x08041A1C
void Sub_08041A1C(struct Enemy *enemy)
{
    struct Charger *charger = ENEMY_WORK(enemy, Charger);
    const struct ChargerStep *script;

    if (charger->invincible != 0)
        charger->invincible--;
    if (!charger->thrown)
    {
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = 0;
    }
    if (charger->reaction != CHARGER_NO_REACTION)
        script = gUnk_082BD268[charger->reaction];
    else
        script = gUnk_082BD24C[charger->script];
    charger->prevPhase = ENEMY_PHASE(enemy);
    if (gUnk_082BD1E4[script[ENEMY_PHASE(enemy)].cmd](enemy) == 1)
        return;
    if (charger->prevPhase != ENEMY_PHASE(enemy))
        ENEMY_WAIT(enemy) = 0;
    if (script[ENEMY_PHASE(enemy)].falls == TRUE)
        Sub_0801CE10(enemy);
    charger->drillable = script[ENEMY_PHASE(enemy)].drillable;
    Sub_080422A8(enemy);
    Sub_08042134(enemy, FALSE);
}

// 0x08041AD4
void Sub_08041AD4(struct Enemy *enemy)
{
    struct Charger *charger = ENEMY_WORK(enemy, Charger);
    s32 i;

    for (i = 0; i < 3; i++)
        Sub_0801B064(charger->sprites[i]);
}

// 0x08041AF0
void Sub_08041AF0(struct Enemy *enemy)
{
    struct Charger *charger = ENEMY_WORK(enemy, Charger);
    s32 i;

    for (i = 0; i < 3; i++)
    {
        Sub_0801BF48(&charger->savedAnims[i], charger->sprites[i]);
        Sub_0801B064(charger->sprites[i]);
    }
}

// 0x08041B18
void Sub_08041B18(struct Enemy *enemy)
{
    struct Charger *charger = ENEMY_WORK(enemy, Charger);
    s32 i;

    Sub_080420E0(enemy);
    for (i = 0; i < 3; i++)
        Sub_0801BF58(&charger->savedAnims[i], charger->sprites[i]);
    Sub_080422A8(enemy);
    Sub_08042134(enemy, TRUE);
}

// 0x08041B50
u32 Sub_08041B50(struct Enemy *enemy, struct EnemyHit *hit)
{
    Sub_0801C128(enemy, hit, 0);
    return 1;
}

// 0x08041B60
u32 Sub_08041B60(struct Enemy *enemy, struct DrillHit *hit)
{
    struct Charger *charger = ENEMY_WORK(enemy, Charger);
    u32 result;

    if (charger->invincible != 0 || !charger->drillable)
        return 0;
    result = Sub_0801B5D0(enemy, hit);
    if (result == 2)
    {
        if (!charger->interrupted)
        {
            charger->savedPhase = ENEMY_PHASE(enemy);
            charger->savedWait = ENEMY_WAIT(enemy);
            charger->savedPrevPhase = charger->prevPhase;
            charger->interrupted++;
        }
        ENEMY_PHASE(enemy) = 0;
        ENEMY_WAIT(enemy) = 0;
        charger->reaction = 1;
    }
    else if (result == 1)
    {
        if (!charger->interrupted)
        {
            charger->savedPhase = ENEMY_PHASE(enemy);
            charger->savedWait = ENEMY_WAIT(enemy);
            charger->savedPrevPhase = charger->prevPhase;
            charger->interrupted++;
        }
        ENEMY_WAIT(enemy) = 0;
        ENEMY_PHASE(enemy) = 0;
        charger->stunTimer = 20;
        charger->reaction = 0;
        Sub_08029E54(56);
    }
    return result;
}

// 0x08041C20
u32 Sub_08041C20(struct Enemy *enemy)
{
    struct Charger *charger = ENEMY_WORK(enemy, Charger);
    u32 result;

    if (charger->invincible != 0)
        return 0;
    result = Sub_0801B670(enemy);
    if (result == 2)
    {
        if (!charger->interrupted)
        {
            charger->savedPhase = ENEMY_PHASE(enemy);
            charger->savedWait = ENEMY_WAIT(enemy);
            charger->savedPrevPhase = charger->prevPhase;
            charger->interrupted++;
        }
        ENEMY_PHASE(enemy) = 0;
        ENEMY_WAIT(enemy) = 0;
        charger->reaction = 1;
    }
    else if (result == 1)
    {
        if (!charger->interrupted)
        {
            charger->savedPhase = ENEMY_PHASE(enemy);
            charger->savedWait = ENEMY_WAIT(enemy);
            charger->savedPrevPhase = charger->prevPhase;
            charger->interrupted++;
        }
        ENEMY_WAIT(enemy) = 0;
        ENEMY_PHASE(enemy) = 0;
        charger->stunTimer = 20;
        charger->reaction = 0;
    }
    return result;
}

// 0x08041CCC (wait for the player)
u32 Sub_08041CCC(struct Enemy *enemy)
{
    struct MapOffset player;
    s32 distance;

    Sub_080117BC(enemy->gs, &player);
    distance = player.x - enemy->pos.x;
    if (ABS(distance) < 110)
        ENEMY_PHASE(enemy)++;
    Sub_0801C194(enemy);
    Sub_080422D8(enemy, 0);
    return 0;
}

// 0x08041D14 (charge)
u32 Sub_08041D14(struct Enemy *enemy)
{
    struct Charger *charger = ENEMY_WORK(enemy, Charger);
    struct MapRect area;
    s32 distance;
    bool32 blocked;

    switch (ENEMY_WAIT(enemy))
    {
    case 0:
        Sub_080422D8(enemy, 3);
        ENEMY_WAIT(enemy)++;
        break;
    case 1:
        if (ENEMY_ANIM(enemy) != 3)
            Sub_080422D8(enemy, 3);
        else if (charger->sprites[0]->anim.event == ANIM_EVENT_END)
            ENEMY_WAIT(enemy) = 2;
        break;
    case 2:
        Sub_08029E54(150);
        Sub_080422D8(enemy, 1);
        charger->startX = enemy->pos.x;
        Sub_0801C17C(enemy);
        ENEMY_WAIT(enemy)++;
        break;
    case 3:
        if (enemy->direction == 2)
            enemy->speed.x.fixed = -0x80000;
        else
            enemy->speed.x.fixed = 0x80000;
        Sub_0800FCE4(enemy->gs, &area);
        blocked = Sub_0801C72C(enemy, &area);
        distance = charger->startX - enemy->pos.x;
        if (ABS(distance) > 200 || blocked == TRUE)
        {
            charger->startX = 0;
            ENEMY_PHASE(enemy)++;
        }
        break;
    }
    return 0;
}

// 0x08041DE8 (fire volleys of shots)
u32 Sub_08041DE8(struct Enemy *enemy)
{
    struct Charger *charger = ENEMY_WORK(enemy, Charger);
    s32 x;
    s32 y;
    u8 unused;

    switch (ENEMY_WAIT(enemy))
    {
    case 0:
        Sub_0801C194(enemy);
        Sub_080422D8(enemy, 2);
        charger->shotTimer = 3;
        charger->shotCount = 0;
        charger->volleyCount = 0;
        charger->playerHurt = FALSE;
        ENEMY_WAIT(enemy)++;
        break;
    case 1:
        if (++charger->shotTimer > 3)
        {
            charger->shotTimer = 0;
            charger->shotCount++;
            if (enemy->direction == 2)
                x = enemy->pos.x - 16;
            else
                x = enemy->pos.x + 16;
            y = enemy->pos.y + 2;
            Sub_08029E54(15);
            Sub_0801B2C4(enemy, 94, 0, x, y)->direction = enemy->direction;
            Sub_0801C194(enemy);
            if (charger->shotCount >= charger->shotMax || charger->playerHurt)
            {
                charger->shotCount = 0;
                Sub_080422D8(enemy, 0);
                ENEMY_WAIT(enemy)++;
            }
        }
        break;
    case 2:
        /* FAKEMATCH: discarded copy, a plain increment leaves a zero register behind that gets reused below */
        unused = charger->shotTimer++;
        if (!charger->playerHurt)
        {
            if (charger->shotTimer == 60)
            {
                charger->shotTimer = 0;
                if (++charger->volleyCount > 2)
                {
                    ENEMY_PHASE(enemy)++;
                }
                else
                {
                    ENEMY_WAIT(enemy) = 1;
                    Sub_080422D8(enemy, 2);
                }
            }
        }
        else
        {
            charger->shotTimer = 0;
            ENEMY_PHASE(enemy)++;
        }
        break;
    }
    if (!charger->playerHurt)
        charger->playerHurt = Sub_08011894(enemy->gs);
    return 0;
}

// 0x08041F38 (stunned by the drill)
u32 Sub_08041F38(struct Enemy *enemy)
{
    struct Charger *charger = ENEMY_WORK(enemy, Charger);

    if (Sub_0801BBE4(enemy))
    {
        charger->stunTimer = 0;
        charger->shake = FALSE;
        charger->thrown = TRUE;
        Sub_0801CC44(enemy, &charger->bounces);
        Sub_08029E54(120);
        ENEMY_PHASE(enemy)++;
        Sub_080422D8(enemy, 5);
    }
    else if (--charger->stunTimer == 0 && !enemy->drillHitting)
    {
        charger->shake = FALSE;
        charger->thrown = FALSE;
        Sub_080422D8(enemy, 0);
        ENEMY_PHASE(enemy)++;
    }
    else
    {
        Sub_080422D8(enemy, 4);
    }
    return 0;
}

// 0x08041FCC (bounce after being thrown)
u32 Sub_08041FCC(struct Enemy *enemy)
{
    struct Charger *charger = ENEMY_WORK(enemy, Charger);

    if (charger->thrown)
    {
        if (Sub_0801CAFC(enemy, &charger->bounces) != TRUE)
            return 0;
        Sub_0801CE04(enemy);
        charger->thrown = FALSE;
        Sub_080422D8(enemy, 0);
    }
    ENEMY_PHASE(enemy)++;
    return 0;
}
