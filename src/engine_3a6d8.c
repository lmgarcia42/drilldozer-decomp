#include "engine_3a6d8.h"

extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern s32 Sub_08010BE0(void);
extern void Sub_080117FC(struct Room *room, u32 events);
extern u32 Sub_0801298C(s32 type, s32 i);
extern void Sub_0801B0B4(u8 index);
extern void Sub_0802140C(struct Room *room, s32 anim);
extern void Sub_08029E54(u16 song);
extern void Sub_0802AF60(struct Room *room);
extern u32 Sub_0802FB6C(struct Room *room, s32 x, s32 y);
extern void Sub_0803EDE8(struct BossEnemy *enemy, struct Boss3C004 *data);
extern void Sub_0803EE98(struct Boss3C004 *data);
extern s32 Sub_0803F90C(struct Boss3C004 *data);
extern void Sub_0803F92C(struct Boss3C004 *data, s32 pattern);
extern void Sub_0803F968(struct Boss3C004 *data, s32 pattern);
extern void Sub_0803F9B0(struct BossEnemy *enemy, struct Boss3C004 *data, s32 idx, s32 arg3, s32 arg4);
extern void Sub_08040314(struct BossEnemy *enemy, struct Boss3C004 *data);
extern void *Sub_0807E46C(const void *def, s32 x, s32 y, s32 arg3, void *posPtr);
extern void Sub_0807E4B4(void *obj);
extern void Sub_0807E608(void *obj, u16 arg1);
extern void Sub_080B2AE0(s32 id);

// 0x0803A6D8
void Sub_0803A6D8(struct BossEnemy *enemy)
{
    struct Boss3C004 *data;
    struct MapOffset pos;

    enemy->hp = enemy->maxHp = 100;
    Sub_0803D540(enemy);
    data = Sub_0803D578(enemy);
    Sub_0803DC90(data);
    BOSS_SET_BASE_POS(data, BOSS_SPAWN_POS(enemy)->x, BOSS_SPAWN_POS(enemy)->y - 56);
    Sub_0803D61C(data);
    Sub_0803D57C();
    Sub_0803DF70(data);
    Sub_0803E8CC(enemy, data);
    Sub_0803EDE8(enemy, data);
    Sub_08040314(enemy, data);
    data->unk1D8 = (u32)Sub_0807E46C(&gUnk_082B96E8, 0, 0, 0, NULL);
    Sub_0803DD80(data, &pos);
    data->unk1DC = Sub_0807E46C(&gUnk_082BAE00, pos.x + 38, pos.y + 10, 0, NULL);
}

// 0x0803A788
void Sub_0803A788(struct BossEnemy *enemy)
{
    struct Boss3C004 *data;

    Sub_0801B0B4(enemy->unk10[4]);
    data = Sub_0803D578(enemy);
    Sub_0803DCC4(data);
    Sub_0803E018(data);
    if (data->unk64 == 1)
        Sub_0803E344(data);
    if (data->unk1D4 != NULL)
        Sub_0807E4B4(data->unk1D4);
    if (data->unk1D8 != 0)
        Sub_0807E4B4((void *)data->unk1D8);
    if (data->unk1DC != NULL)
        Sub_0807E4B4(data->unk1DC);
    Sub_0803D594();
    Sub_0803D56C(enemy);
}

// 0x0803A7F0
s32 Sub_0803A7F0(struct BossEnemy *enemy, struct BossTouchHit *hit)
{
    struct Boss3C004 *data;

    hit->unk2_0 = Sub_0801298C(enemy->unk16, 0);
    data = Sub_0803D578(enemy);
    if (data->unk68 == 1)
        hit->damage = 10;
    else
        hit->damage = 5;
    data->unk20 = 1;
    return 1;
}

// 0x0803A830
s32 Sub_0803A830(struct BossEnemy *enemy)
{
    Sub_0802AF60(enemy->room);
    Sub_080117FC(enemy->room, 0x80);
    return 1;
}

// 0x0803A84C
void Sub_0803A84C(struct BossEnemy *enemy)
{
    struct Boss3C004 *data = Sub_0803D578(enemy);

    Sub_0803D79C(data);
    data->armTile0 = 0x400;
    data->armTile1 = 0x400;
    data->armTile2 = 0x400;
}

// 0x0803A868
void Sub_0803A868(struct BossEnemy *enemy)
{
    struct Boss3C004 *data = Sub_0803D578(enemy);

    Sub_0803D57C();
    Sub_0803DC90(data);
    Sub_0803DB38(data);
    Sub_0803D7B8(data);
    if (data->unk1C != 0)
        Sub_0803DF28(data->unk1C);
}

// 0x0803A898
void Sub_0803A898(struct BossEnemy *enemy)
{
    struct Boss3C004 *data = Sub_0803D578(enemy);

    if (data->armDefeated == 1)
    {
        data->armDefeated = 0;
        data->state = 51;
    }
    while (gUnk_082B936C[data->state](enemy, data) == 1)
        ;
    data->unk10++;
    data->armHitFlag = 0;
    data->armDamagedFlag = 0;
    data->unk20 = 0;
}

// 0x0803A8E0
s32 Sub_0803A8E0(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803D7D8(data, 0);
    Sub_0803D7D4(data, 2);
    Sub_0803F92C(data, 5);
    Sub_0803D7DC(data, 1);
    BOSS_HOME(data).x = data->basePos.x - 96;
    BOSS_HOME(data).y = data->basePos.y;
    data->state = 1;
    return 1;
}

// 0x0803A930
s32 Sub_0803A930(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    s32 val;

    val = Sub_0803DB24(data);
    if (val == 2)
    {
        data->state = 10;
        return 1;
    }
    if (val == 1)
    {
        data->timer1 = val;
        data->unk98 = val;
        data->state = 2;
        Sub_08029E54(71);
        return 1;
    }
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803A97C
s32 Sub_0803A97C(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_0803DB24(data) == 2)
    {
        data->state = 10;
        return 1;
    }
    Sub_0803D9C4(data, &data->timer0, data->timer1, 0, 2);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if ((++data->timer2 & 15) == 0)
    {
        data->timer1++;
        data->timer2 = 0;
        if (data->timer1 > 2)
        {
            data->timer1 -= 2;
            data->state = 3;
        }
    }
    return 0;
}

// 0x0803A9EC
s32 Sub_0803A9EC(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_0803DB24(data) == 2)
    {
        data->state = 10;
        return 1;
    }
    Sub_0803D9C4(data, &data->timer0, data->timer1, 0, 2);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (++data->timer2 > 29)
    {
        data->timer2 = 0;
        data->state = 4;
        Sub_0802140C(data->room, 3);
        Sub_0803F92C(data, 6);
        Sub_08029E54(123);
    }
    return 0;
}

// 0x0803AA68
s32 Sub_0803AA68(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_0803DB24(data) == 2)
    {
        data->state = 10;
        return 1;
    }
    if (Sub_0803F90C(data) == 1)
    {
        Sub_0803F92C(data, 7);
        data->state = 5;
        return 1;
    }
    Sub_0803D9C4(data, &data->timer0, data->timer1, 0, 2);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803AAC8
s32 Sub_0803AAC8(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_0803DB24(data) == 2)
    {
        data->state = 10;
        return 1;
    }
    if (++data->timer2 > 23)
    {
        data->timer2 = 0;
        Sub_08029E54(170);
        Sub_0803D7D4(data, 1);
        data->state = 6;
    }
    Sub_0803D9C4(data, &data->timer0, data->timer1, 0, 2);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803AB34
s32 Sub_0803AB34(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_0803DB24(data) == 2)
    {
        data->state = 10;
        return 1;
    }
    if (++data->timer2 == 24)
        Sub_0803D7D4(data, 2);
    if (data->timer2 > 59)
    {
        data->timer2 = 0;
        data->state = 7;
        Sub_0803F92C(data, 8);
        Sub_08029E54(123);
    }
    Sub_0803D9C4(data, &data->timer0, data->timer1, 0, 2);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803ABB0
s32 Sub_0803ABB0(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_0803DB24(data) == 2)
    {
        data->state = 10;
        return 1;
    }
    if (Sub_0803F90C(data) == 1)
    {
        if (++data->timer2 > 29)
        {
            data->timer2 = 0;
            Sub_08029E54(123);
            Sub_0803F92C(data, 9);
            data->state = 8;
        }
    }
    Sub_0803D9C4(data, &data->timer0, data->timer1, 0, 2);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803AC28
s32 Sub_0803AC28(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_0803DB24(data) == 2)
    {
        data->state = 10;
        return 1;
    }
    if (Sub_0803F90C(data) == 1)
    {
        data->timer3 = 0;
        data->timer4 = BOSS_LAST_ARM(data)->pos.x;
        data->timer5 = BOSS_LAST_ARM(data)->pos.y;
        Sub_08029E54(26);
        Sub_0803F92C(data, 1);
        Sub_08010A64(4, 0, 16, 0);
        Sub_0802140C(data->room, 1);
        data->state = 9;
    }
    Sub_0803D9C4(data, &data->timer0, data->timer1, 0, 2);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803ACD4
s32 Sub_0803ACD4(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_0803DB24(data) == 2)
    {
        data->state = 10;
        return 1;
    }
    Sub_0803D9C4(data, &data->timer0, data->timer1, 0, 2);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (Sub_08010BE0() == 0)
    {
        if (++data->timer2 > 29)
        {
            data->timer2 = 0;
            data->timer3 = 0;
            data->timer4 = 0;
            data->timer5 = 0;
            data->unk08 = 1;
            data->state = 11;
        }
    }
    else if (--data->timer3 <= 0)
    {
        struct MapOffset pos;
        u32 rnd;
        void *obj;

        pos.x = data->timer4 - 16;
        pos.y = data->timer5;
        rnd = Random();
        pos.x += rnd & 63;
        pos.y += rnd & 15;
        data->timer3 = rnd & 3;
        obj = Sub_0807E46C(&gUnk_084479B0, pos.x, pos.y, -0x8000, NULL);
        if (obj != NULL)
            Sub_0807E608(obj, 0xFFFF);
    }
    return 0;
}

// 0x0803ADDC
s32 Sub_0803ADDC(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->unk98 = 1;
    data->timer1 = 1;
    data->timer2 = 0;
    Sub_0803F968(data, 12);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    data->state = 11;
    return 0;
}

// 0x0803AE1C
s32 Sub_0803AE1C(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_0803DB24(data) == 1)
    {
        data->timer0 = 0;
        data->timer1 = 0;
        Sub_0803D7D4(data, 1);
        Sub_0803F92C(data, 10);
        Sub_0803EE98(data);
        data->state = 12;
        return 1;
    }
    Sub_0803D9C4(data, &data->timer0, data->timer1, 0, 2);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803AE8C
s32 Sub_0803AE8C(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (data->basePos.x == BOSS_HOME(data).x)
    {
        data->velX.h.pixel = -1;
        data->state = 13;
        return 1;
    }
    if (data->armHitFlag == 1)
    {
        data->state = 14;
        return 1;
    }
    data->velX.h.pixel = 0;
    if (data->basePos.x > BOSS_HOME(data).x)
        data->velX.h.pixel = -1;
    else
        data->velX.h.pixel = 1;
    if ((s32)++data->unk94 > 3)
    {
        data->unk94 = 0;
        Sub_08029E54(170);
    }
    data->basePos.x += data->velX.h.pixel;
    Sub_0803DA00(data, &data->timer0, 1, 2, 0, 0);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803AF44
s32 Sub_0803AF44(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (data->armHitFlag == 1)
    {
        data->armCharge = 0;
        data->state = 14;
        return 1;
    }
    if (data->basePos.x != BOSS_HOME(data).x)
    {
        data->state = 12;
        return 1;
    }
    if (data->velX.h.pixel > -2)
        data->velX.raw -= 0x4000;
    if ((s32)++data->unk94 > 3)
    {
        data->unk94 = 0;
        Sub_08029E54(170);
    }
    data->offX += data->velX.h.pixel;
    Sub_0803DA00(data, &data->timer0, 1, 2, 0, 0);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (data->offX <= -32)
        data->state = 15;
    return 0;
}

// 0x0803AFFC
s32 Sub_0803AFFC(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    s32 val;
    s32 level;

    if (data->armHitFlag == 0)
    {
        data->state = 13;
        return 0;
    }
    val = data->unk7C;
    level = val;
    switch (level)
    {
    case 0:
        data->armCharge++;
        break;
    case 1:
        data->armCharge += 2;
        break;
    case 2:
        data->armCharge += 3;
        break;
    }
    val = level + 1;
    Sub_0803DA00(data, &data->timer0, val, 2, 1, 0);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (data->armDamagedFlag == 1)
    {
        Sub_0803D7DC(data, 0);
        data->state = 16;
    }
    return 0;
}

// 0x0803B078
s32 Sub_0803B078(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (data->armHitFlag == 1)
    {
        data->armCharge = 0;
        data->state = 14;
        return 1;
    }
    if (data->velX.h.pixel <= 1)
        data->velX.raw += 0x4000;
    data->offX += data->velX.h.pixel;
    Sub_0803DA00(data, &data->timer0, 1, 2, 0, 0);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (data->offX > 15)
        data->state = 13;
    return 0;
}

// 0x0803B0F4
s32 Sub_0803B0F4(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->timer0 = 0;
    data->offY = 0;
    Sub_0803D7D4(data, 0);
    Sub_0803F92C(data, 4);
    Sub_080B2AE0(6);
    data->state = 17;
    return 1;
}

// 0x0803B12C
s32 Sub_0803B12C(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->velX.h.pixel = 0;
    if (data->basePos.x != BOSS_HOME(data).x)
    {
        if (data->basePos.x < BOSS_HOME(data).x)
            data->velX.h.pixel = 1;
        else if (data->basePos.x > BOSS_HOME(data).x)
            data->velX.h.pixel = -1;
        data->basePos.x += data->velX.h.pixel;
    }
    else
    {
        if (data->offX < 0)
            data->velX.h.pixel = 1;
        else if (data->offX > 0)
            data->velX.h.pixel = -1;
        data->offX += data->velX.h.pixel;
    }
    Sub_0803DA00(data, &data->timer0, 2, 2, 1, 0);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (Sub_0803F90C(data) == 1)
    {
        Sub_0803F92C(data, 3);
        data->state = 18;
    }
    return 0;
}

// 0x0803B1E8
s32 Sub_0803B1E8(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->velX.h.pixel = 0;
    if (data->basePos.x != BOSS_HOME(data).x)
    {
        if (data->basePos.x < BOSS_HOME(data).x)
            data->velX.h.pixel = 1;
        else if (data->basePos.x > BOSS_HOME(data).x)
            data->velX.h.pixel = -1;
        data->basePos.x += data->velX.h.pixel;
    }
    else
    {
        if (data->offX < 0)
            data->velX.h.pixel = 1;
        else if (data->offX > 0)
            data->velX.h.pixel = -1;
        data->offX += data->velX.h.pixel;
    }
    Sub_0803DA00(data, &data->timer0, 1, 2, 1, 0);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (data->offX == 0 && data->basePos.x == BOSS_HOME(data).x)
    {
        data->velX.raw = 0;
        data->timer0 = 0;
        data->state = 19;
        Sub_080B2AE0(2);
    }
    return 0;
}

// 0x0803B2C8
s32 Sub_0803B2C8(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->offY = 0;
    if (++data->timer0 > 30)
        data->state = 20;
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    return 0;
}

// 0x0803B304
s32 Sub_0803B304(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->timer0 = 0;
    data->velX.raw = -1;
    data->state = 21;
    return 1;
}

// 0x0803B324
s32 Sub_0803B324(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->offX += data->velX.h.pixel;
    if (data->velX.h.pixel > -2)
        data->velX.raw -= 0x4000;
    Sub_0803DA00(data, &data->timer0, 1, 2, 0, 0);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (data->offX <= -80)
        data->state = 22;
    return 0;
}

// 0x0803B398
s32 Sub_0803B398(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->offX += data->velX.h.pixel;
    if (data->velX.h.pixel <= 1)
        data->velX.raw += 0x4000;
    Sub_0803DA00(data, &data->timer0, 1, 2, 0, 0);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (data->offX > 7)
    {
        Sub_0803D7D4(data, 2);
        data->timer1 = 0;
        data->state = 23;
    }
    return 0;
}

// 0x0803B414
s32 Sub_0803B414(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    s32 limit = 16;

    data->velX.h.pixel = 0;
    if (data->offX > 0)
        data->velX.h.pixel = -1;
    else if (data->offX < 0)
        data->velX.h.pixel = 1;
    data->offX += data->velX.h.pixel;
    if (data->velX.h.pixel != 0)
        Sub_0803DA00(data, &data->timer0, 1, 2, 0, 0);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (data->timer1 < limit)
    {
        data->timer1++;
    }
    else if (data->offX == 0)
    {
        data->unk14 = 1;
        data->state = 24;
    }
    return 0;
}

// 0x0803B4B0
s32 Sub_0803B4B0(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->timer0 = 0;
    data->timer1 = 0;
    data->timer2 = 0;
    data->velX.raw = 0;
    data->offY = 0;
    data->unk94 = 0;
    Sub_0803F92C(data, 11);
    Sub_08029E54(123);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    data->state = 25;
    return 0;
}

// 0x0803B504
s32 Sub_0803B504(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_0803F90C(data) == 1)
    {
        if (++data->timer1 > 15)
        {
            data->timer1 = 0;
            data->velX.raw = 0;
            data->offY = 0;
            data->state = 26;
            Sub_08029E54(123);
            Sub_0803F92C(data, 9);
        }
    }
    Sub_0803D9C4(data, &data->timer0, 1, 0, 2);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803B574
s32 Sub_0803B574(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_0803F90C(data) == 1)
    {
        data->timer2 = 0;
        data->timer3 = BOSS_LAST_ARM(data)->pos.x;
        data->timer4 = BOSS_LAST_ARM(data)->pos.y;
        data->state = 27;
        Sub_08029E54(26);
        Sub_0803F92C(data, 1);
        Sub_08010A64(4, 0, 16, 0);
    }
    Sub_0803D9C4(data, &data->timer0, 1, 0, 2);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803B5F8
s32 Sub_0803B5F8(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803D9C4(data, &data->timer0, 1, 0, 2);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (Sub_08010BE0() == 0)
    {
        if (++data->timer1 > 3)
        {
            data->timer1 = 0;
            data->timer2 = 0;
            data->timer3 = 0;
            data->timer4 = 0;
            data->state = 28;
        }
    }
    else if (--data->timer2 <= 0)
    {
        struct MapOffset pos;
        u32 rnd;

        pos.x = data->timer3 - 16;
        pos.y = data->timer4;
        rnd = Random();
        pos.x += rnd & 63;
        pos.y += rnd & 15;
        data->timer2 = rnd & 3;
        Sub_0807E46C(&gUnk_084479B0, pos.x, pos.y, -0x8000, NULL);
    }
    return 0;
}

// 0x0803B6DC
s32 Sub_0803B6DC(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (data->timer1 <= 7)
    {
        if (data->timer1 == 0)
            Sub_0803D7D4(data, 0);
        if ((data->timer1 & 3) == 0)
            Sub_08029E54(170);
    }
    else if (data->timer1 <= 15)
    {
        if (data->timer1 == 8)
            Sub_0803D7D4(data, 1);
        if ((data->timer1 & 1) != 0)
            Sub_08029E54(170);
    }
    if (++data->timer1 > 15)
    {
        data->timer1 = 0;
        data->state = 29;
    }
    Sub_0803D9C4(data, &data->timer0, 1, 0, 2);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803B770
s32 Sub_0803B770(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->timer0 = 0;
    data->timer1 = 0;
    data->timer2 = 0;
    data->timer3 = 0;
    data->timer4 = 0;
    data->unk94 = 0;
    data->armCharge = 0;
    if (data->unk20 != 1)
    {
        data->velX.raw = -1;
        data->state = 30;
        Sub_0803D7DC(data, 1);
        Sub_0803F92C(data, 2);
        Sub_0803D7D4(data, 1);
    }
    else
    {
        data->state = 34;
    }
    return 1;
}

// 0x0803B7DC
s32 Sub_0803B7DC(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (data->armHitFlag != 0 && Sub_0803D7E0(data) == 1)
    {
        data->state = 31;
        return 1;
    }
    if (data->unk20 == 1)
    {
        data->state = 34;
        return 1;
    }
    if (data->velX.h.pixel > -4)
        data->velX.raw -= 0x8000;
    data->offX += data->velX.h.pixel;
    Sub_0803DA00(data, &data->timer0, 1, 2, 0, 0);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (data->armCharge != 0)
        data->armCharge--;
    if ((s32)++data->unk94 > 3)
    {
        data->unk94 = 0;
        Sub_08029E54(170);
    }
    if (data->offX < -64)
        data->state = 33;
    return 0;
}

// 0x0803B894
s32 Sub_0803B894(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->timer0 = 0;
    data->timer1 = 0;
    data->unk94 = 0;
    data->state = 32;
    return 1;
}

// 0x0803B8B8
s32 Sub_0803B8B8(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    s32 val;
    s32 level;

    data->offY = 0;
    data->armLockAngle = 0;
    data->armLockRadius = 0;
    if (data->armHitFlag == 0)
    {
        data->state = 30;
        return 1;
    }
    if (data->armDamagedFlag == 1)
    {
        data->state = 36;
        return 1;
    }
    data->timer1++;
    data->armLockRadius = 1;
    data->velX.h.pixel = -1;
    if (data->offX > -64 && (data->timer1 & 3) == 0)
    {
        val = Sub_0802FB6C(data->room, data->velX.h.pixel * 4, 0);
        if ((val & 1) == 0)
            data->offX -= data->velX.h.pixel;
    }
    val = data->unk7C;
    level = val;
    switch (level)
    {
    case 0:
        data->armCharge++;
        break;
    case 1:
        data->armCharge += 2;
        break;
    case 2:
        data->armCharge += 3;
        break;
    }
    val = level + 1;
    Sub_0803DA00(data, &data->timer0, val, 2, 1, 0);
    if (data->timer1 > 85)
    {
        Sub_0803D7DC(data, 0);
        data->armLockRadius = 0;
        data->offY = 0;
        data->state = 30;
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 0, 0);
    return 0;
}

// 0x0803B9C0
s32 Sub_0803B9C0(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803D7DC(data, 0);
    data->timer0 = 0;
    data->timer1 = 0;
    data->offY = 0;
    data->velX.raw = 0;
    data->armLockAngle = 0;
    data->armLockRadius = 0;
    data->state = 34;
    return 1;
}

// 0x0803B9FC
s32 Sub_0803B9FC(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    if (++data->timer0 > 15 || data->unk20 == 1)
    {
        data->timer0 = 0;
        data->state = 35;
        Sub_0803F92C(data, 3);
        Sub_0803D7D4(data, 0);
    }
    if ((s32)++data->unk94 > 3)
    {
        data->unk94 = 0;
        Sub_08029E54(170);
    }
    return 0;
}

// 0x0803BA60
s32 Sub_0803BA60(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->velX.h.pixel = 0;
    if (data->offX < 0)
        data->velX.h.pixel = 1;
    else if (data->offX > 0)
        data->velX.h.pixel = -1;
    data->offX += data->velX.h.pixel;
    Sub_0803DA00(data, &data->timer0, 1, 2, 0, 0);
    if (data->offX == 0)
    {
        data->timer0 = 0;
        data->offY = 0;
        data->state = 19;
    }
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803BAE8
s32 Sub_0803BAE8(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->timer0 = 0;
    data->offY = 0;
    Sub_0803D7DC(data, 0);
    Sub_0803D7D4(data, 0);
    Sub_0803F92C(data, 4);
    Sub_080B2AE0(6);
    data->state = 37;
    return 1;
}

// 0x0803BB28
s32 Sub_0803BB28(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->velX.h.pixel = 0;
    if (data->offX < 0)
        data->velX.h.pixel = 1;
    else if (data->offX > 0)
        data->velX.h.pixel = -1;
    data->offX += data->velX.h.pixel;
    Sub_0803DA00(data, &data->timer0, 2, 2, 0, 0);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (Sub_0803F90C(data) == 1)
    {
        Sub_0803F92C(data, 3);
        data->state = 38;
    }
    return 0;
}

// 0x0803BBAC
s32 Sub_0803BBAC(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->velX.h.pixel = 0;
    if (data->offX < 0)
        data->velX.h.pixel = 1;
    else if (data->offX > 0)
        data->velX.h.pixel = -1;
    data->offX += data->velX.h.pixel;
    Sub_0803DA00(data, &data->timer0, 2, 2, 0, 0);
    if (data->offX == 0)
    {
        data->timer0 = 0;
        data->offY = 0;
        data->state = 39;
    }
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803BC34
s32 Sub_0803BC34(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    if (++data->timer0 > 30)
    {
        Sub_080B2AE0(2);
        data->state = 40;
    }
    return 0;
}

// 0x0803BC6C
s32 Sub_0803BC6C(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->unk84 = 0;
    data->unk88 = 0;
    data->state = 41;
    return 1;
}

// 0x0803BC84
s32 Sub_0803BC84(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    const s32 *kinds = gUnk_082B92A8[data->unk0C];
    s32 flag = 0;

    if (data->unk84 == gUnk_082B9284[data->unk0C])
    {
        flag = 1;
        data->unk88 = data->unk84;
    }
    Sub_0803F9B0(enemy, data, data->unk84, kinds[data->unk84], flag);
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    data->state = 42;
    return 0;
}

// 0x0803BCE8
s32 Sub_0803BCE8(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->timer0 = 0;
    Sub_0803D7D8(data, 1);
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    data->state = 43;
    return 0;
}

// 0x0803BD1C
s32 Sub_0803BD1C(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    if (++data->timer0 > 7)
        data->state = 44;
    return 0;
}

// 0x0803BD4C
s32 Sub_0803BD4C(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->timer0 = 0;
    Sub_0803D7D8(data, 0);
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    data->state = 45;
    return 0;
}

// 0x0803BD80
s32 Sub_0803BD80(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    if (++data->timer0 > 1)
    {
        data->timer0 = 0;
        data->state = 46;
    }
    return 0;
}

// 0x0803BDB4
s32 Sub_0803BDB4(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (++data->unk84 < gUnk_082B9278[data->unk0C])
        data->state = 41;
    else
        data->state = 47;
    return 1;
}

// 0x0803BDE4
s32 Sub_0803BDE4(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    if (Sub_0803DAA4(data, data->unk88) == 3)
        data->state = 48;
    if (Sub_0803DAB0(data, data->unk84) == 1)
        data->state = 50;
    if (Sub_0803DAD4(data, data->unk84) == 1)
    {
        Sub_0803F92C(data, 7);
        Sub_0803D7D4(data, 2);
        data->state = 23;
    }
    return 0;
}

// 0x0803BE48
s32 Sub_0803BE48(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (data->velX.h.pixel > -2)
        data->velX.raw -= 0x4000;
    data->offX += data->velX.h.pixel;
    Sub_0803DA00(data, &data->timer0, 1, 2, 0, 0);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (data->offX <= -40)
    {
        data->timer1 = 46;
        data->state = 49;
    }
    if (Sub_0803DAB0(data, data->unk84) == 1)
    {
        data->timer1 = 1;
        data->state = 49;
    }
    return 0;
}

// 0x0803BEE4
s32 Sub_0803BEE4(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (data->offX <= 15)
    {
        if (data->velX.h.pixel <= 1)
            data->velX.raw += 0x4000;
        data->offX += data->velX.h.pixel;
        Sub_0803DA00(data, &data->timer0, 1, 2, 0, 0);
    }
    else
    {
        data->offY = 0;
        data->velX.raw = 0;
        if (--data->timer1 < 0)
            data->state = 50;
    }
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803BF70
s32 Sub_0803BF70(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->velX.raw = 0;
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (Sub_0803DAD4(data, data->unk84) == 1)
    {
        Sub_0803F92C(data, 7);
        Sub_0803D7D4(data, 2);
        data->state = 23;
    }
    return 0;
}

// 0x0803BFB8
s32 Sub_0803BFB8(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->timer0 = 0;
    data->timer1 = 0;
    data->offY = 0;
    data->velX.raw = 0;
    data->armLockAngle = 0;
    data->armLockRadius = 0;
    Sub_0803F92C(data, 4);
    data->state = 52;
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    return 0;
}
