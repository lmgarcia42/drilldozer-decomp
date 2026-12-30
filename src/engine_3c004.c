#include "engine_3c004.h"

extern s32 GameState_GetEnergy(struct Room *room);
extern s32 Sub_0800B6CC(struct Room *room, s32 id, s32 op);
extern void Sub_0800CAC4(struct Room *room, u8 bg, u8 priority, const void *tiles, u16 size, u8 screenSize, u8 charBase, u8 mapBase);
extern void Sub_0800CB9C(struct Room *room, u8 bg);
extern u32 Sub_0800CFA0(struct Room *room, s16 x, s16 y);
extern u32 Sub_0800D814(struct Room *room, s16 x, s16 y);
extern void Sub_0800E014(struct Room *room, struct MapRect *out);
extern void Sub_0800E278(struct Room *room, struct MapOffset *out);
extern void Sub_0800F77C(struct MapRect *out, s16 x, s16 y);
extern void Sub_080117FC(struct Room *room, s32 arg1);
extern u32 Sub_08012810(u32 paletteId);
extern bool32 Sub_08012884(u32 paletteId);
extern u32 Sub_080128C8(u32 paletteId);
extern void Sub_08012B84(struct MapRect *rect, s16 left, s16 top, s16 right, s16 bottom);
extern void Sub_08012C08(struct MapRect *out, const struct MapOffset *center, s16 width, s16 height);
extern bool32 Sub_08012D78(const struct MapRect *a, const struct MapRect *b);
extern s32 Sub_080176D8(struct Room *room);
extern s32 Sub_080176FC(struct Room *room);
extern s32 Player_GetDrillGear(struct Room *room);
extern void Sub_08019D9C(u16 offset, u8 count, u8 level, u16 color);
extern void Sub_0801B1C4(void *enemy);
extern void *Sub_0801B358(const void *def, struct Room *room, s32 arg2, s32 arg3, s16 x, s16 y, s32 arg6);
extern void Sub_0801BEE4(struct BossEnemy *enemy, struct BossHitFlags *flags, u16 *outA, u16 *outB);
extern void Sub_0801BF90(struct BossEnemy *enemy);
extern void Sub_08029E54(u16 song);
extern void Sub_0802AF60(struct Room *room);
extern void Sub_0802AF8C(struct Room *room);
extern void Sub_0802B184(struct Room *room, struct MapOffset pos, s32 arg2, s32 arg3);
extern void Sub_080323AC(struct Room *room, s32 speedX, s32 speedY);
extern struct BossChildData *Sub_0803EC74(void *child);
extern void Sub_0803EDD8(void *child);
extern s32 Sub_0803F90C(struct Boss3C004 *data);
extern void Sub_0803F92C(struct Boss3C004 *data, s32 arg1);
extern void Sub_0803F9B0(struct BossEnemy *enemy, struct Boss3C004 *data, s32 idx, s32 arg3, s32 arg4);
extern void Sub_08040448(void *obj, s32 val);
extern s32 Sub_08040478(void *obj);
extern void Sub_080406C0(struct Room *room, struct SpriteObj *sprite, s32 w, s32 h);
extern void Sub_08040744(struct Room *room, s16 x, s16 y, s32 arg3);
extern void Sub_08040764(void);
extern void Sub_08040780(struct Room *room, struct MapOffset *pos, s32 *timer, s32 count);
extern void Sub_080407F4(struct Room *room, struct MapOffset *pos, s32 *timer1, s32 *timer2);
extern void Sub_0804086C(struct Boss3C004 *data);
extern void Sub_0804CEDC(struct Room *room, struct MapOffset *pos, s32 arg2, s32 arg3);
extern u8 Sub_0807DA84(struct Room *room, s16 maxHp);
extern void Sub_0807DC90(u8 id, s32 oldHp, s32 newHp);
extern void *Sub_0807E46C(const void *def, s32 x, s32 y, s32 arg3, void *posPtr);
extern void Sub_0807E608(void *obj, u16 arg1);
extern u8 Sub_0807E9AC(void);
extern void Sub_0807EAA0(struct SpriteObj *sprite);
extern void Sub_080B29E8(s32 x, s32 y);
extern void Sub_080B2AE0(s32 id);
extern s32 Sub_080B2B0C(void);

// 0x0803C004
s32 Sub_0803C004(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    if (Sub_0803F90C(data) == 1)
    {
        Sub_0803F92C(data, 0);
        data->state = 53;
    }
    return 0;
}

// 0x0803C038
s32 Sub_0803C038(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    if (++data->timer0 > 29)
    {
        Sub_0803F92C(data, 13);
        data->state = 54;
    }
    return 0;
}

// 0x0803C070
s32 Sub_0803C070(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    if (Sub_0803F90C(data) == 1)
    {
        data->state = 55;
        return 1;
    }
    return 0;
}

// 0x0803C0A0
s32 Sub_0803C0A0(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    s32 i;

    for (i = 0; i < 10; i++)
    {
        Sub_0801B1C4(data->unk164[i]);
    }
    data->unk24 = 1;
    data->timer0 = 0;
    data->state = 56;
    return 1;
}

// 0x0803C0D4
s32 Sub_0803C0D4(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->velX.h.pixel = 0;
    if (data->offX < -48)
    {
        data->velX.h.pixel = 1;
    }
    else if (data->offX > -48)
    {
        data->velX.h.pixel = -1;
    }
    data->offX += data->velX.h.pixel;
    Sub_0803DA00(data, &data->timer0, 2, 2, 0, 0);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (data->offX == -48)
    {
        data->timer0 = 0;
        data->velX.h.pixel = 0;
        data->unk08 = 1;
        data->state = 57;
    }
    return 0;
}

// 0x0803C16C
s32 Sub_0803C16C(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_0803DB24(data) == 1)
    {
        data->timer0 = 0;
        data->state = 58;
        enemy->hpBarId = Sub_0807DA84(enemy->room, enemy->maxHp);
        return 1;
    }
    Sub_0803D9C4(data, &data->timer0, 1, 0, 2);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803C1D0
s32 Sub_0803C1D0(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803DA00(data, &data->timer0, 3, 2, 0, 0);
    if (++data->timer1 > 60)
    {
        data->offY = 0;
        data->state = 59;
    }
    if (++data->unk90 > 8)
    {
        if ((Random() & 7) == 0)
        {
            Sub_08029E54(11);
        }
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    return 0;
}

// 0x0803C244
s32 Sub_0803C244(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803E26C(data);
    data->timer0 = 0;
    data->timer1 = 0;
    data->timer2 = 0;
    data->velY.raw = 0x10000;
    data->state = 60;
    return 1;
}

// 0x0803C280
s32 Sub_0803C280(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (data->velY.h.pixel <= 19)
    {
        data->velY.raw += 0xF000;
    }
    data->offY = -data->velY.h.pixel;
    if (++data->timer0 > 14)
    {
        data->timer0 = 0;
        data->timer1 = 4;
        data->basePos.y += data->offY;
        data->offY = 0;
        data->state = 61;
        Sub_08040764();
        Sub_08029E54(124);
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    return 0;
}

// 0x0803C300
s32 Sub_0803C300(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->offY = data->timer1;
    data->timer0++;
    if (data->timer1 != 0)
    {
        if ((data->timer0 & 1) == 0)
        {
            data->offY = 0;
        }
        if ((data->timer0 & 4) == 0)
        {
            data->timer1--;
            data->basePos.y++;
        }
    }
    if (data->timer1 == 0)
    {
        data->timer2++;
    }
    if (data->timer2 > 29)
    {
        data->timer0 = 0;
        data->timer1 = 0;
        data->timer2 = 0;
        data->velX.h.pixel = 5;
        data->state = 77;
        Sub_0803E670(data);
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 0);
    return 0;
}

// 0x0803C3AC
s32 Sub_0803C3AC(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803DA24(data);
    Sub_0803D7D8(data, 0);
    if (data->unk18 <= 1)
    {
        data->unk18++;
    }
    data->timer0 = 0;
    data->timer1 = 0;
    data->offX = 0;
    data->offY = 0;
    data->unk68 = 0;
    data->state = 63;
    return 1;
}

// 0x0803C3F4
s32 Sub_0803C3F4(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    s32 val;

    if (Sub_08040478(data->unk160) == 1)
    {
        data->state = 78;
        return 1;
    }
    if (++data->timer0 <= 16)
    {
        Sub_08040448(data->unk160, 0);
        val = 0;
    }
    else
    {
        Sub_08040448(data->unk160, 1);
        val = 1;
    }
    Sub_0803D7D8(data, val);
    if (data->timer0 > 20)
    {
        data->timer0 = 12;
        if (++data->timer1 > 3)
        {
            data->timer0 = 0;
            if (data->unk18 == 1)
            {
                data->timer1 = 1;
                data->state = 64;
            }
            else
            {
                data->timer0 = 0;
                data->timer1 = 0;
                data->state = 66;
            }
        }
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    return 0;
}

// 0x0803C48C
s32 Sub_0803C48C(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_08040478(data->unk160) == 1)
    {
        data->timer0 = 0;
        data->timer1 = 0;
        data->unk1C = 0;
        Sub_0803DF28(0);
        data->state = 78;
        return 1;
    }
    Sub_08040448(data->unk160, 1);
    Sub_0803D7D8(data, 1);
    if ((++data->timer0 & 1) == 0)
    {
        data->unk1C += data->timer1;
        Sub_0803DF28(data->unk1C);
        if (data->unk1C == 8 && data->timer1 > 0)
        {
            Sub_08029E54(121);
        }
        if (data->unk1C == 16)
        {
            data->timer1 = -data->timer1;
        }
        if (data->unk1C == 0)
        {
            if (Sub_0800B6CC(data->room, 20, 2) == 0)
            {
                Sub_08040448(data->unk160, 0);
                data->unk08 = 1;
                data->state = 65;
            }
            else
            {
                data->state = 66;
            }
        }
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    return 0;
}

// 0x0803C564
s32 Sub_0803C564(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_0803DB24(data) == 1)
    {
        data->state = 62;
        return 1;
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    return 0;
}

// 0x0803C594
s32 Sub_0803C594(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    s32 limit;

    if (Sub_08040478(data->unk160) == 1)
    {
        data->state = 78;
        return 1;
    }
    Sub_08040448(data->unk160, 1);
    Sub_0803D7D8(data, 1);
    limit = 24;
    if (enemy->hp <= 50)
    {
        limit = 8;
    }
    if (++data->timer0 >= limit)
    {
        data->timer0 = 0;
        data->state = 67;
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    return 0;
}

// 0x0803C604
s32 Sub_0803C604(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_08040448(data->unk160, 1);
    Sub_0803D7D8(data, 1);
    data->timer0 = 0;
    data->timer1 = 0;
    data->timer2 = 0;
    data->velX.h.pixel = -5;
    data->unk68 = 1;
    data->state = 68;
    return 1;
}

// 0x0803C654
s32 Sub_0803C654(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_08040478(data->unk160) == 1)
    {
        data->state = 78;
        return 1;
    }
    data->offX += data->velX.h.pixel;
    Sub_0803DA70(data, &data->timer0, -2, 3);
    Sub_0803D61C(data);
    Sub_0803D674(data, 0, 1);
    if (data->offX <= -32)
    {
        data->state = 69;
    }
    if (data->unk20 == 1)
    {
        data->state = 75;
    }
    return 0;
}

// 0x0803C6C8
s32 Sub_0803C6C8(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    s32 energy;
    s32 chance;

    data->unk8C = 0;
    data->state = 72;
    if (enemy->hp <= 50)
    {
        energy = GameState_GetEnergy(enemy->room);
        chance = 40;
        if (energy <= 20)
        {
            chance = 10;
        }
        else if (energy > 79)
        {
            chance = 70;
        }
        if ((u16)(Random() % 100U) < chance)
        {
            data->unk8C = 1;
            data->state = 70;
        }
    }
    return 1;
}

// 0x0803C724
s32 Sub_0803C724(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_08040478(data->unk160) == 1)
    {
        data->state = 78;
        return 1;
    }
    if (data->unk20 == 1)
    {
        data->state = 75;
        return 1;
    }
    if (data->velX.h.pixel < 0)
    {
        data->velX.h.pixel += 2;
    }
    if (data->velX.h.pixel > 0)
    {
        data->velX.h.pixel = 0;
    }
    data->offX += data->velX.h.pixel;
    Sub_0803DA70(data, &data->timer0, -2, 3);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    if (data->velX.h.pixel == 0)
    {
        Sub_08040448(data->unk160, 0);
        Sub_0803D7D8(data, 0);
        data->timer1 = 0;
        data->state = 71;
    }
    return 0;
}

// 0x0803C7C4
s32 Sub_0803C7C4(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->timer2++;
    if (Sub_08040478(data->unk160) == 1)
    {
        data->state = 78;
        return 1;
    }
    if (data->unk20 == 1)
    {
        data->state = 75;
        return 1;
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    if (++data->timer1 > 24)
    {
        data->timer1 = 0;
        data->velX.h.pixel = -5;
        data->state = 72;
    }
    return 0;
}

// 0x0803C834
s32 Sub_0803C834(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_08040478(data->unk160) == 1)
    {
        data->state = 78;
        return 1;
    }
    if (data->unk20 == 1)
    {
        data->state = 75;
        return 1;
    }
    data->offX += data->velX.h.pixel;
    if (data->offX < -120)
    {
        data->state = 73;
    }
    Sub_0803DA70(data, &data->timer0, -2, 3);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803C8A4
s32 Sub_0803C8A4(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803DA24(data);
    Sub_0803D7D8(data, 0);
    data->timer1 = 0;
    data->timer2 = 0;
    data->state = 74;
    return 1;
}

// 0x0803C8D4
s32 Sub_0803C8D4(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_08040478(data->unk160) == 1)
    {
        data->state = 78;
        return 1;
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    data->timer1++;
    if (data->unk8C == 1)
    {
        if (data->timer1 > 3)
        {
            data->timer1 = 0;
            data->state = 77;
        }
    }
    else if (data->timer2 <= 1)
    {
        if (data->timer1 <= 2)
        {
            Sub_08040448(data->unk160, 0);
            Sub_0803D7D8(data, 0);
        }
        else
        {
            Sub_08040448(data->unk160, 1);
            Sub_0803D7D8(data, 1);
        }
        if (data->timer1 > 6)
        {
            data->timer1 = 0;
            data->timer2++;
        }
    }
    else
    {
        Sub_08040448(data->unk160, 0);
        Sub_0803D7D8(data, 0);
        if (++data->timer1 > 16)
        {
            data->timer1 = 0;
            data->timer2 = 0;
            data->state = 77;
        }
    }
    return 0;
}

// 0x0803C99C
s32 Sub_0803C99C(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803DA24(data);
    Sub_0803D7D8(data, 0);
    data->timer1 = 0;
    data->timer2 = 0;
    data->state = 76;
    return 1;
}

// 0x0803C9CC
s32 Sub_0803C9CC(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_08040478(data->unk160) == 1)
    {
        data->state = 78;
        return 1;
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    if (++data->timer1 > 3)
    {
        data->timer1 = 0;
        data->state = 77;
    }
    return 0;
}

// 0x0803CA18
s32 Sub_0803CA18(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_08040478(data->unk160) == 1)
    {
        data->state = 78;
        return 1;
    }
    data->velX.raw = 0;
    if (data->offX > 0)
    {
        data->velX.h.pixel = -5;
        data->offX += data->velX.h.pixel;
        if (data->offX < 0)
        {
            data->offX = 0;
        }
    }
    else if (data->offX < 0)
    {
        data->velX.h.pixel = 5;
        data->offX += data->velX.h.pixel;
        if (data->offX > 0)
        {
            data->offX = 0;
        }
    }
    Sub_0803DA70(data, &data->timer0, -2, 3);
    Sub_0803D61C(data);
    Sub_0803D770(data);
    Sub_0803D7D8(data, 2);
    if (data->offX == 0)
    {
        data->state = 62;
    }
    return 0;
}

// 0x0803CAC4
s32 Sub_0803CAC4(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->timer0 = data->offX;
    data->timer1 = 0;
    data->timer2 = 0;
    data->state = 79;
    data->unk68 = 0;
    Sub_080B2AE0(6);
    return 1;
}

// 0x0803CB00
s32 Sub_0803CB00(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    s32 scale;
    s32 tmp;

    tmp = Sub_08040478(data->unk160);
    if (tmp == 0)
    {
        data->state = 80;
        return 1;
    }
    tmp = Player_GetDrillGear(enemy->room);
    scale = 0;
    switch (tmp)
    {
    case 0:
        scale = 8;
        data->offY = 1;
        break;
    case 1:
        scale = 16;
        data->offY = 2;
        break;
    case 2:
        scale = 24;
        data->offY = 3;
        break;
    }
    data->timer1 = (data->timer1 + 8) & 0xFF;
    data->velX.h.pixel = Sin(data->timer1, scale);
    data->offX = data->timer0 + data->velX.h.pixel;
    Sub_0803DA70(data, &data->timer2, -2, 2);
    tmp = Sub_0803D80C(enemy, data);
    if (tmp != 0)
    {
        Sub_08040448(data->unk160, 0);
        Sub_080323AC(enemy->room, -2, -2);
        data->state = 82;
        if (tmp == 2)
        {
            data->state = 97;
        }
    }
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803CBE8
s32 Sub_0803CBE8(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_08040448(data->unk160, 0);
    Sub_0803D7D8(data, 0);
    Sub_080B2AE0(2);
    data->timer0 = 0;
    data->offY = 0;
    data->state = 81;
    return 1;
}

// 0x0803CC24
s32 Sub_0803CC24(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->velX.h.pixel = 0;
    if (data->offX < 0)
    {
        data->velX.h.pixel = 5;
        data->offX += data->velX.h.pixel;
        if (data->offX > 0)
        {
            data->offX = 0;
        }
    }
    else if (data->offX > 0)
    {
        data->velX.h.pixel = -5;
        data->offX += data->velX.h.pixel;
        if (data->offX < 0)
        {
            data->offX = 0;
        }
    }
    Sub_0803DA70(data, &data->timer2, 2, 2);
    if (data->offX == 0)
    {
        data->offY = 0;
        data->state = 85;
    }
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803CCAC
s32 Sub_0803CCAC(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_08040448(data->unk160, 0);
    data->timer0 = 0;
    data->timer1 = 0;
    data->timer2 = 0;
    data->state = 83;
    return 1;
}

// 0x0803CCE0
s32 Sub_0803CCE0(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    struct MapOffset pos;

    Sub_0803DD80(data, &pos);
    pos.x += gUnk_082B9520[data->unk80].x;
    pos.y += gUnk_082B9520[data->unk80].y;
    if (data->timer0 == 0 && data->timer1 <= 3)
    {
        pos.x += gUnk_082B92B4[data->timer1].x;
        pos.y += gUnk_082B92B4[data->timer1].y;
        Sub_0802B184(enemy->room, pos, 0, 0);
        Sub_08029E54(291);
    }
    if (++data->timer0 > 6)
    {
        data->timer0 = 0;
        data->timer1++;
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    Sub_0803D7D8(data, 1);
    if (data->timer1 > 3)
    {
        data->timer0 = 0;
        data->state = 80;
    }
    return 0;
}

// 0x0803CDB8
s32 Sub_0803CDB8(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    return 0;
}

// 0x0803CDBC
s32 Sub_0803CDBC(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_08040448(data->unk160, 0);
    Sub_0803D7D8(data, 0);
    data->unk84 = 0;
    data->timer0 = 0;
    data->timer1 = 0;
    data->timer2 = 0;
    data->unk68 = 0;
    data->state = 86;
    return 1;
}

// 0x0803CE00
s32 Sub_0803CE00(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    s32 cmd = gUnk_082B92C4[data->timer2];

    if (cmd == 3)
    {
        data->timer0 = 0;
        data->state = 92;
        return 1;
    }
    if (cmd == 4)
    {
        data->timer0 = 0;
        data->state = 93;
        return 1;
    }
    Sub_0803F9B0(enemy, data, data->unk84, cmd, 0);
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    data->state = 87;
    return 0;
}

// 0x0803CE78
s32 Sub_0803CE78(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803D7D8(data, 1);
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    data->state = 88;
    return 0;
}

// 0x0803CEA0
s32 Sub_0803CEA0(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (++data->timer0 > 4)
    {
        data->timer0 = 0;
        data->state = 89;
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    return 0;
}

// 0x0803CED4
s32 Sub_0803CED4(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_0803D7D8(data, 0);
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    data->state = 90;
    return 0;
}

// 0x0803CEFC
s32 Sub_0803CEFC(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (++data->timer0 > 1)
    {
        data->timer0 = 0;
        data->state = 91;
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    return 0;
}

// 0x0803CF30
s32 Sub_0803CF30(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    data->unk84++;
    data->timer2++;
    data->state = 86;
    return 1;
}

// 0x0803CF50
s32 Sub_0803CF50(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (++data->timer0 > 19)
    {
        data->timer2++;
        data->timer0 = 0;
        data->state = 86;
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    return 0;
}

// 0x0803CF90
s32 Sub_0803CF90(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    if (Sub_0803DAB0(data, data->unk84) == 1)
    {
        data->state = 96;
        return 1;
    }
    if (++data->timer0 > 39)
    {
        data->timer0 = 0;
        data->timer1 = 0;
        data->timer2 = 0;
        data->velX.h.pixel = -5;
        data->state = 94;
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    return 0;
}

// 0x0803CFF8
s32 Sub_0803CFF8(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    s32 val;

    if (Sub_08040478(data->unk160) == 1)
    {
        data->state = 78;
        return 1;
    }
    if (data->unk20 == 1 || Sub_0803DAB0(data, data->unk84) == 1)
    {
        data->state = 95;
        return 1;
    }
    if (++data->timer0 <= 8)
    {
        Sub_08040448(data->unk160, 1);
        val = 1;
    }
    else
    {
        Sub_08040448(data->unk160, 0);
        val = 0;
    }
    Sub_0803D7D8(data, val);
    if (data->timer0 > 24)
    {
        data->timer0 = 0;
    }
    data->offX += data->velX.h.pixel;
    Sub_0803DA70(data, &data->timer1, -2, 3);
    Sub_0803D61C(data);
    Sub_0803D674(data, 0, 1);
    if (data->offX <= -32)
    {
        data->state = 95;
    }
    return 0;
}

// 0x0803D0B8
s32 Sub_0803D0B8(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    s32 val;

    if (Sub_08040478(data->unk160) == 1)
    {
        data->state = 78;
        return 1;
    }
    if (++data->timer0 <= 8)
    {
        Sub_08040448(data->unk160, 1);
        val = 1;
    }
    else
    {
        Sub_08040448(data->unk160, 0);
        val = 0;
    }
    Sub_0803D7D8(data, val);
    if (data->timer0 > 24)
    {
        data->timer0 = 0;
    }
    if (data->velX.h.pixel <= 4)
    {
        data->velX.h.pixel += 2;
    }
    else if (data->velX.h.pixel > 5)
    {
        data->velX.h.pixel = 5;
    }
    data->offX += data->velX.h.pixel;
    Sub_0803DA70(data, &data->timer1, -2, 3);
    if (data->offX > 0)
    {
        data->offX = 0;
        data->offY = 0;
        data->state = 96;
    }
    Sub_0803D61C(data);
    Sub_0803D770(data);
    return 0;
}

// 0x0803D180
s32 Sub_0803D180(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_08040448(data->unk160, 0);
    Sub_0803D7D8(data, 0);
    if (Sub_0803DAD4(data, data->unk84) == 1)
    {
        data->velX.raw = 0;
        data->timer0 = 0;
        data->timer1 = 0;
        data->state = 62;
        return 1;
    }
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    return 0;
}

// 0x0803D1E0
s32 Sub_0803D1E0(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    Sub_08040448(data->unk160, 0);
    Sub_080B2AE0(6);
    data->timer0 = 0;
    data->timer1 = 0;
    data->timer2 = 0;
    data->timer3 = 0;
    data->timer4 = 0;
    data->timer5 = 0;
    data->timer6 = 0;
    data->timer7 = 0;
    data->matrix0 = Sub_0807E9AC();
    if (data->matrix0 != 32)
    {
        SpriteAffine_Start(data->matrix0, 0, 0);
    }
    data->matrix1 = Sub_0807E9AC();
    if (data->matrix1 != 32)
    {
        SpriteAffine_Start(data->matrix1, 0, 0);
    }
    data->state++;
    return 1;
}

// 0x0803D268
s32 Sub_0803D268(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    struct MapOffset pos;

    Sub_0803DA44(data, &data->timer4, 2, 2);
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    Sub_0803DD80(data, &pos);
    Sub_08040780(enemy->room, &pos, &data->timer1, data->timer0);
    if (data->timer0 == 0)
    {
        Sub_0803EDD8(data->unk1C8[data->unk80]);
        data->unk80++;
    }
    else if (data->timer0 == 32)
    {
        Sub_0803EDD8(data->unk1C8[data->unk80]);
        data->unk80++;
        data->timer5 = 0;
        data->timer6 = 0;
    }
    if (data->unk80 != 0)
    {
        Sub_080407F4(enemy->room, &pos, &data->timer5, &data->timer6);
    }
    if (data->unk78 <= 5)
    {
        data->unk74++;
        if (data->unk74 >= gUnk_082B9354[data->unk78])
        {
            Sub_0804086C(data);
            data->unk78++;
        }
    }
    if (++data->timer0 > 128)
    {
        while (data->unk78 <= 5)
        {
            Sub_0804086C(data);
            data->unk78++;
        }
        data->timer7 = 0x80000;
        data->velY.raw = -data->timer7;
        data->state++;
    }
    return 0;
}

// 0x0803D390
s32 Sub_0803D390(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    struct MapOffset pos;
    struct MapRect rect;
    s32 x;
    s32 r;
    void *fx;

    data->basePos.y += data->velY.h.pixel;
    if (data->velY.raw < data->timer7)
    {
        data->velY.raw += 0x10000;
    }
    if (data->velY.raw > data->timer7)
    {
        data->velY.raw = data->timer7;
    }
    if (data->velY.raw > 0)
    {
        Sub_0803DD80(data, &pos);
        pos.y += 56;
        if (Sub_0800CFA0(data->room, pos.x, pos.y) != 0)
        {
            Sub_0800F77C(&rect, pos.x, pos.y + 8);
            data->basePos.y = rect.top - 64;
            data->timer7 = 0;
            data->unk08 = 1;
            data->timer7 = 0;
            data->velY.raw = 0;
            for (x = 0; x <= 96; x += 8)
            {
                u32 rnd = Random();

                r = rnd & 3;
                x += r;
                fx = Sub_0807E46C(&gUnk_084479B0, pos.x + x, rect.top + r, -0x8000, NULL);
                if (fx != NULL)
                {
                    Sub_0807E608(fx, 0xFFFF);
                }
            }
            data->state++;
        }
    }
    Sub_0803DA44(data, &data->timer4, 2, 2);
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    Sub_0803DD80(data, &pos);
    Sub_08040780(enemy->room, &pos, &data->timer1, data->timer0);
    data->timer0++;
    return 0;
}

// 0x0803D4EC
s32 Sub_0803D4EC(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    struct MapOffset pos;

    Sub_0803DA44(data, &data->timer4, 4, 2);
    Sub_0803D61C(data);
    Sub_0803D674(data, 2, 2);
    Sub_0803DD80(data, &pos);
    Sub_08040780(enemy->room, &pos, &data->timer1, data->timer0);
    data->timer0++;
    return 0;
}

// 0x0803D540
void Sub_0803D540(struct BossEnemy *enemy)
{
    struct Boss3C004 *data = AllocZeroed(sizeof(struct Boss3C004));

    enemy->data = data;
    data->room = enemy->room;
    data->self = enemy;
    data->matrix0 = 32;
    data->matrix1 = 32;
}

// 0x0803D56C
void Sub_0803D56C(struct BossEnemy *enemy)
{
    Free(enemy->data);
}

// 0x0803D578
struct Boss3C004 *Sub_0803D578(struct BossEnemy *enemy)
{
    return enemy->data;
}

// 0x0803D57C
void Sub_0803D57C(void)
{
    Sub_08012810(15);
    Sub_08012810(16);
    Sub_08012810(17);
}

// 0x0803D594
void Sub_0803D594(void)
{
    Sub_08012884(15);
    Sub_08012884(16);
    Sub_08012884(17);
}

// 0x0803D5AC
void Sub_0803D5AC(struct Boss3C004 *data, struct MapOffset *out)
{
    Sub_0803DD80(data, out);
    out->x += 84;
    out->y += 8;
}

// 0x0803D5C8
void Sub_0803D5C8(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    struct MapOffset pos;

    Sub_0803DD80(data, &pos);
    pos.x += 60;
    pos.y += 28;
    enemy->pos = pos;
    Sub_08012C08(&enemy->body, &pos, 44, 44);
    Sub_08012C08(&enemy->hurtbox, &pos, 52, 44);
    Sub_08012C08(&enemy->hitbox, &pos, 52, 44);
}

// 0x0803D61C
void Sub_0803D61C(struct Boss3C004 *data)
{
    struct MapRect playerRect;
    struct MapRect *body;

    Sub_0803DB38(data);
    Sub_0803D5C8(data->self, data);
    body = &data->self->body;
    Sub_0802F8E4(data->room, &playerRect);
    if (Sub_08012D78(body, &playerRect) != 0)
    {
        Sub_08030420(data->room, body->left - playerRect.right - 1, 0);
    }
}

// 0x0803D674
void Sub_0803D674(struct Boss3C004 *data, s32 arg1, s32 arg2)
{
    struct MapOffset pos;

    Sub_0803E0EC(data, arg1);
    if (data->unk64 == 1)
    {
        Sub_0803E47C(data, arg2);
    }
    else if (arg1 != 2)
    {
        if (++data->unk90 > 8)
        {
            if ((Random() & 7) == 0)
            {
                Sub_08029E54(11);
            }
        }
    }
    if (data->self->hp <= 50)
    {
        Sub_0803D968(data);
    }
    if (data->unk98 == 1)
    {
        if (Sub_080B2B0C() == 6)
        {
            if (data->unk9C == 0)
            {
                data->unk9C = 1;
                data->unkA0 = 3;
            }
            else if (data->unk64 == 0 && data->unkA0 > 1)
            {
                data->unkA0--;
            }
            data->unkA0 = -data->unkA0;
        }
        else
        {
            data->unk9C = 0;
            data->unkA0 = 0;
        }
        Sub_080B29E8(data->self->pos.x - 12, data->self->pos.y - 12 + data->unkA0);
    }
    if (data->unk1DC != NULL)
    {
        Sub_0803DD80(data, &pos);
        data->unk1DC->x = pos.x + 38;
        data->unk1DC->y = pos.y + 10;
    }
}

// 0x0803D770
void Sub_0803D770(struct Boss3C004 *data)
{
    s32 a = Sub_0803D7E4(data->velX.h.pixel);
    s32 b = Sub_0803D7FC(data->velX.h.pixel);

    Sub_0803D674(data, a, b);
}

// 0x0803D79C
void Sub_0803D79C(struct Boss3C004 *data)
{
    Sub_0803E044(data);
    if (data->unk64 == 1)
    {
        Sub_0803E388(data);
    }
}

// 0x0803D7B8
void Sub_0803D7B8(struct Boss3C004 *data)
{
    Sub_0803E074(data);
    if (data->unk64 == 1)
    {
        Sub_0803E3DC(data);
    }
}

// 0x0803D7D4
void Sub_0803D7D4(struct Boss3C004 *data, s32 val)
{
    data->unk34 = val;
}

// 0x0803D7D8
void Sub_0803D7D8(struct Boss3C004 *data, s32 val)
{
    data->unk30 = val;
}

// 0x0803D7DC
void Sub_0803D7DC(struct Boss3C004 *data, s32 val)
{
    data->unk58 = val;
}

// 0x0803D7E0
s32 Sub_0803D7E0(struct Boss3C004 *data)
{
    return data->unk58;
}

// 0x0803D7E4
s32 Sub_0803D7E4(s32 vel)
{
    if (vel < 0)
    {
        return 0;
    }
    if (vel > 0)
    {
        return 1;
    }
    return 2;
}

// 0x0803D7FC
s32 Sub_0803D7FC(s32 vel)
{
    if (vel != 0)
    {
        return 1;
    }
    return 2;
}

// 0x0803D80C
s32 Sub_0803D80C(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    struct BossHitFlags flags;
    struct MapOffset outPos;
    s32 tmp;
    s32 oldHp;

    Sub_080117FC(enemy->room, 1);
    tmp = Sub_080176D8(enemy->room);
    if (tmp != enemy->hitId)
    {
        enemy->hitId = tmp;
        tmp = Sub_080176FC(enemy->room);
        oldHp = enemy->hp;
        enemy->hp -= tmp;
        if (enemy->hp < 0)
        {
            enemy->hp = 0;
        }
        flags.unk0_24 = 3;
        Sub_0801BEE4(enemy, &flags, (u16 *)&outPos.x, (u16 *)&outPos.y);
        Sub_0801BF90(enemy);
        if (enemy->hp == 0)
        {
            Sub_080117FC(enemy->room, 2);
            Sub_0802AF8C(enemy->room);
            Sub_0807DC90(enemy->hpBarId, oldHp, enemy->hp);
        }
        else
        {
            Sub_0807DC90(enemy->hpBarId, oldHp, enemy->hp);
            Sub_0802AF60(enemy->room);
        }
        if (oldHp > 50)
        {
            if (enemy->hp <= 50)
            {
                return 1;
            }
        }
        else if (enemy->hp == 0)
        {
            return 2;
        }
    }
    return 0;
}

// 0x0803D8DC
void Sub_0803D8DC(struct Boss3C004 *data, s32 force)
{
    struct MapOffset pos;
    s32 r;

    if (force == 0 && (data->unk10 & 7) != 0)
    {
        return;
    }
    Sub_0803DD80(data, &pos);
    r = Random() & 15;
    pos.x += 8 + r;
    pos.y += 64;
    Sub_08040744(data->room, pos.x, pos.y, 0);
    r += (data->unk10 & 15) >> 3;
    r &= 15;
    pos.x += 32 + r;
    Sub_08040744(data->room, pos.x, pos.y, 0);
}

// 0x0803D968
void Sub_0803D968(struct Boss3C004 *data)
{
    if (data->unk1D4 == NULL)
    {
        data->unk1D4 = Sub_0807E46C(&gUnk_084479D8, 32, 8, -0x8000, &data->unk1D0);
        if (data->unk1D4 == NULL)
        {
            return;
        }
    }
    Sub_0803DD80(data, &data->unk1D0);
    data->unk1D0.x += 16;
    data->unk1D0.y += 34;
}

// 0x0803D9C4
void Sub_0803D9C4(struct Boss3C004 *data, s32 *timer, s32 val, s32 flip, s32 limit)
{
    data->offY = 0;
    (*timer)++;
    if (flip == 1 && (*timer & 1) != 0)
    {
        val = -val;
    }
    if (*timer >= limit)
    {
        *timer = 0;
        data->offY = val;
    }
}

// 0x0803DA00
void Sub_0803DA00(struct Boss3C004 *data, s32 *timer, s32 val, s32 limit, s32 flip, s32 force)
{
    Sub_0803D9C4(data, timer, val, flip, limit);
    Sub_0803D8DC(data, force);
}

// 0x0803DA24
void Sub_0803DA24(struct Boss3C004 *data)
{
    s32 x = data->unk80;
    s32 active = (u32)(-x | x) >> 31; // FAKEMATCH: forces evaluation of (unk80 != 0) before loading unk160

    Sub_08040448(data->unk160, active);
}

// 0x0803DA44
void Sub_0803DA44(struct Boss3C004 *data, s32 *timer, s32 val, s32 limit)
{
    data->offY = 0;
    if (++(*timer) >= limit)
    {
        *timer = 0;
        data->offY = val;
        Sub_08040764();
    }
}

// 0x0803DA70
void Sub_0803DA70(struct Boss3C004 *data, s32 *timer, s32 val, s32 limit)
{
    data->offY = 0;
    if (++(*timer) >= limit)
    {
        *timer = 0;
        data->offY = val;
        Sub_08040764();
        Sub_08029E54(124);
    }
}

// 0x0803DAA4
s32 Sub_0803DAA4(struct Boss3C004 *data, s32 idx)
{
    return data->unkCC[idx];
}

// 0x0803DAB0
s32 Sub_0803DAB0(struct Boss3C004 *data, s32 count)
{
    do
    {
        count--;
        if (data->unkCC[count] == 6)
        {
            return 1;
        }
    } while (count != 0);
    return 0;
}

// 0x0803DAD4
s32 Sub_0803DAD4(struct Boss3C004 *data, s32 count)
{
    do
    {
        count--;
        if (data->unkCC[count] >= 0)
        {
            if (data->unkCC[count] <= 3)
            {
                return 0;
            }
        }
    } while (count != 0);
    return 1;
}

// 0x0803DAFC
void Sub_0803DAFC(struct BossEnemy *enemy, s32 val)
{
    Sub_0803D578(enemy)->unk04 = val;
}

// 0x0803DB0C
s32 Sub_0803DB0C(struct BossEnemy *enemy)
{
    s32 ret;
    struct Boss3C004 *data = Sub_0803D578(enemy);

    ret = data->unk08;
    if (ret != 0)
    {
        data->unk08 = 0;
    }
    return ret;
}

// 0x0803DB24
s32 Sub_0803DB24(struct Boss3C004 *data)
{
    s32 ret = data->unk04;

    if (ret != 0)
    {
        data->unk04 = 0;
    }
    return ret;
}

// 0x0803DB38
void Sub_0803DB38(struct Boss3C004 *data)
{
    struct MapOffset pos;
    struct MapRect bossRect;
    struct MapRect camRect;
    struct MapOffset endTile;
    s32 width;

    Sub_0803DCE0();
    Sub_0803DD80(data, &pos);
    Sub_0803DE10(data, &pos, &bossRect);
    Sub_0803DE40(data, &camRect);
    Sub_0803DE84(&pos, &camRect);
    Sub_0803DCFC(&pos);
    if (Sub_0803DE98(&bossRect, &camRect) == 0)
    {
        Sub_0803DD24();
        return;
    }
    Sub_0803DEE4(&bossRect, &camRect);
    pos.x = 0;
    pos.y = 0;
    endTile.x = 15;
    endTile.y = 7;
    if (camRect.left > bossRect.left)
    {
        pos.x = camRect.left - bossRect.left - 1;
    }
    if (camRect.top > bossRect.top)
    {
        pos.y = camRect.top - bossRect.top - 1;
    }
    if (camRect.right < bossRect.right)
    {
        endTile.x = camRect.right - bossRect.left + 1;
    }
    if (camRect.bottom < bossRect.bottom)
    {
        endTile.y = camRect.bottom - bossRect.top + 1;
    }
    width = endTile.x - pos.x;
    for (; pos.y < endTile.y; pos.y++)
    {
        Sub_0803DD30(&gUnk_082B48F8[pos.y * 32 + pos.x], pos.x, pos.y, width, 1);
    }
    Sub_0803DD24();
}

// 0x0803DC90
void Sub_0803DC90(struct Boss3C004 *data)
{
    Sub_0800CAC4(data->room, 3, 1, gUnk_082B3ED8, 0xA20, 0, 2, 20);
}

// 0x0803DCC4
void Sub_0803DCC4(struct Boss3C004 *data)
{
    Sub_0800CB9C(data->room, 3);
    Bg_HideAndSync(3);
}

// 0x0803DCE0
void Sub_0803DCE0(void)
{
    Bg_FillTilemapRectRaw(3, 80, 0, 0, 32, 32);
}

// 0x0803DCFC
void Sub_0803DCFC(struct MapOffset *pos)
{
    Bg_ChangeX(3, pos->x << 8, 0);
    Bg_ChangeY(3, pos->y << 8, 0);
}

// 0x0803DD24
void Sub_0803DD24(void)
{
    Bg_CopyTilemapBufferToVram(3);
}

// 0x0803DD30
void Sub_0803DD30(const void *src, s32 x, s32 y, s32 width, s32 height)
{
    Bg_CopyToTilemapRect(3, src, x, y, width, height);
}

// 0x0803DD64
void Sub_0803DD64(struct Boss3C004 *data, s16 x, s16 y)
{
    data->basePos.x = x;
    data->basePos.y = y;
}

// 0x0803DD80
void Sub_0803DD80(struct Boss3C004 *data, struct MapOffset *out)
{
    *out = data->basePos;
    out->x += data->offX;
    out->x += data->shakeX;
    out->y += data->offY;
    out->y += data->shakeY;
}

// 0x0803DDC4
void Sub_0803DDC4(struct Boss3C004 *data, struct MapOffset *out)
{
    *out = data->basePos;
    out->x += data->offX;
    out->x += data->shakeX;
    if (data->unk24 == 1)
    {
        out->y += data->offY;
        out->y += data->shakeY;
    }
}

// 0x0803DE10
void Sub_0803DE10(struct Boss3C004 *data, struct MapOffset *pos, struct MapRect *out)
{
    Sub_08012B84(out, pos->x, pos->y, pos->x + 120, pos->y + 56);
}

// 0x0803DE40
void Sub_0803DE40(struct Boss3C004 *data, struct MapRect *out)
{
    struct MapOffset cam;

    Sub_0800E014(data->room, out);
    Sub_0800E278(data->room, &cam);
    out->left += cam.x;
    out->right += cam.x;
    out->top += cam.y;
    out->bottom += cam.y;
}

// 0x0803DE84
void Sub_0803DE84(struct MapOffset *pos, struct MapRect *rect)
{
    pos->x = rect->left - pos->x;
    pos->y = rect->top - pos->y;
}

// 0x0803DE98
s32 Sub_0803DE98(struct MapRect *a, struct MapRect *b)
{
    if (b->left - 1 > a->right
     || b->right + 1 < a->left
     || b->top - 1 > a->bottom
     || b->bottom + 1 < a->top)
    {
        return 0;
    }
    return 1;
}

// 0x0803DEE4
void Sub_0803DEE4(struct MapRect *a, struct MapRect *b)
{
    b->left >>= 3;
    b->right >>= 3;
    b->top >>= 3;
    b->bottom >>= 3;
    a->left >>= 3;
    a->right >>= 3;
    a->top >>= 3;
    a->bottom >>= 3;
}

// 0x0803DF28
void Sub_0803DF28(s32 level)
{
    s32 pal = Sub_080128C8(16);

    if (pal == 255)
    {
        pal = Sub_08012810(16);
    }
    pal = pal * 16 + 0x109;
    Sub_08019D9C(pal, 3, level, 0xFFFF);
    Sub_08019D9C(72, 8, level, 0xFFFF);
}

// 0x0803DF70
void Sub_0803DF70(struct Boss3C004 *data)
{
    data->bodySprite0 = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_082B97B4, 0, 0, 150);
    data->bodySprite1 = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_082B97B8, 0, 0, 150);
    Sprite_AllocTiles((struct Sprite *)data->bodySprite0, gUnk_082B97BC, 32, 412, 612);
    Sprite_SetTileNum((struct Sprite *)data->bodySprite1, data->bodySprite0->oam.bits.tileNum);
    SpriteAnim_Start(data->bodySprite0, 0, 0);
    data->bodySprite0->oam.bits.paletteNum = Sub_080128C8(15);
    data->bodySprite1->oam.bits.paletteNum = data->bodySprite0->oam.bits.paletteNum;
    data->bodySprite0->useCamera = 1;
    data->bodySprite1->useCamera = 1;
}

// 0x0803E018
void Sub_0803E018(struct Boss3C004 *data)
{
    Sub_080066B8(data->bodySprite0->tileNum, data->bodySprite0->tileCount);
    Sprite_Clear((struct Sprite *)data->bodySprite0);
    Sprite_Clear((struct Sprite *)data->bodySprite1);
}

// 0x0803E044
void Sub_0803E044(struct Boss3C004 *data)
{
    SpriteAnim_SaveState(data->bodySprite0, &data->bodyAnim0);
    SpriteAnim_SaveState(data->bodySprite0, &data->bodyAnim1);
    Sub_0803E018(data);
}

// 0x0803E074
void Sub_0803E074(struct Boss3C004 *data)
{
    const struct AnimOffsetCmd *anim;

    Sub_0803DF70(data);
    SpriteAnim_RestoreState(data->bodySprite0, &data->bodyAnim0);
    SpriteAnim_RestoreState(data->bodySprite1, &data->bodyAnim1);
    anim = gUnk_082B9814[data->animId];
    SpriteAnimOffset_ApplyFrame(data->bodySprite0, anim, 3);
    data->bodySprite1->oam.bits.tileNum = data->bodySprite0->oam.bits.tileNum;
    data->bodySprite1->offsetX = data->bodySprite0->offsetX;
    data->bodySprite1->offsetY = data->bodySprite0->offsetY;
    Sub_0803E1B4(data);
}

// 0x0803E0EC
void Sub_0803E0EC(struct Boss3C004 *data, s32 animId)
{
    const struct AnimOffsetCmd *anim;

    Sub_0803E1B4(data);
    if (animId == 2)
    {
        anim = gUnk_082B9814[data->animId];
        data->bodySprite0->anim.paused = 1;
        SpriteAnimOffset_Update(data->bodySprite0, anim, 3);
    }
    else
    {
        if (data->animId != animId)
        {
            data->animId = animId;
            SpriteAnim_Start(data->bodySprite0, 0, 0);
        }
        data->bodySprite0->anim.paused = 0;
        anim = gUnk_082B9814[data->animId];
        SpriteAnimOffset_Update(data->bodySprite0, anim, 3);
    }
    data->bodySprite1->oam.bits.tileNum = data->bodySprite0->oam.bits.tileNum;
    data->bodySprite1->offsetX = data->bodySprite0->offsetX;
    data->bodySprite1->offsetY = data->bodySprite0->offsetY;
    Sub_080406C0(data->room, data->bodySprite0, 64, 32);
    Sub_080406C0(data->room, data->bodySprite1, 64, 32);
}

// 0x0803E1B4
void Sub_0803E1B4(struct Boss3C004 *data)
{
    struct MapOffset pos;

    Sub_0803DDC4(data, &pos);
    data->bodySprite0->x = pos.x + 56;
    data->bodySprite0->y = pos.y + 51;
    data->bodySprite1->x = pos.x + 29;
    data->bodySprite1->y = pos.y + 51;
}

// 0x0803E1FC
const struct MapOffset *Sub_0803E1FC(struct Boss3C004 *data)
{
    const struct AnimOffsetCmd *anim = gUnk_082B9814[data->animId];
    s32 idx;

    idx = data->bodySprite0->anim.index;
    if (idx > 2)
    {
        idx = 2;
    }
    idx = anim[idx].frame;
    return gUnk_082B981C[idx].off;
}

// 0x0803E234
const struct MapOffset *Sub_0803E234(struct Boss3C004 *data)
{
    const struct AnimOffsetCmd *anim = gUnk_082B9814[data->animId];
    s32 idx;

    idx = data->bodySprite0->anim.index;
    if (idx > 2)
    {
        idx = 2;
    }
    idx = anim[idx].frame;
    return gUnk_082B9840[idx].off;
}

// 0x0803E26C
void Sub_0803E26C(struct Boss3C004 *data)
{
    s32 i;

    for (i = 0; i <= 2; i++)
    {
        data->partSpritesA[i] = Sub_0803E2A8(2, i);
        data->partSpritesB[i] = Sub_0803E2A8(3, i);
    }
    data->unk64 = 1;
}

// 0x0803E2A8
struct SpriteObj *Sub_0803E2A8(s32 kind, s32 idx)
{
    struct SpriteObj *sprite;

    if (kind == 2)
    {
        sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_082BAC84, 0, 0, 147 + idx);
        Sprite_AllocTiles((struct Sprite *)sprite, gUnk_082BAC8C, 16, 412, 612);
    }
    else
    {
        sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_082BAC88, 0, 0, 151 + idx);
        Sprite_AllocTiles((struct Sprite *)sprite, gUnk_082BACAC, 16, 412, 612);
    }
    SpriteAnim_Start(sprite, 0, 0);
    sprite->oam.bits.paletteNum = Sub_080128C8(15);
    sprite->useCamera = 1;
    return sprite;
}

// 0x0803E344
void Sub_0803E344(struct Boss3C004 *data)
{
    s32 i;

    for (i = 0; i <= 2; i++)
    {
        Sub_080066B8(data->partSpritesA[i]->tileNum, data->partSpritesA[i]->tileCount);
        Sprite_Clear((struct Sprite *)data->partSpritesA[i]);
        Sub_080066B8(data->partSpritesB[i]->tileNum, data->partSpritesB[i]->tileCount);
        Sprite_Clear((struct Sprite *)data->partSpritesB[i]);
    }
}

// 0x0803E388
void Sub_0803E388(struct Boss3C004 *data)
{
    s32 i;

    for (i = 0; i <= 2; i++)
    {
        SpriteAnim_SaveState(data->partSpritesA[i], &data->partAnimsA[i]);
        SpriteAnim_SaveState(data->partSpritesB[i], &data->partAnimsB[i]);
    }
    Sub_0803E344(data);
}

// 0x0803E3DC
void Sub_0803E3DC(struct Boss3C004 *data)
{
    const struct AnimOffsetCmd *animA;
    const struct AnimOffsetCmd *animB;
    s32 i;

    Sub_0803E26C(data);
    animA = gUnk_082BAD5C[data->partAnimId];
    animB = gUnk_082BAD64[data->partAnimId];
    for (i = 0; i <= 2; i++)
    {
        SpriteAnim_RestoreState(data->partSpritesA[i], &data->partAnimsA[i]);
        SpriteAnimOffset_ApplyFrame(data->partSpritesA[i], animA, 3);
        SpriteAnim_RestoreState(data->partSpritesB[i], &data->partAnimsB[i]);
        SpriteAnimOffset_ApplyFrame(data->partSpritesB[i], animB, 3);
    }
    Sub_0803E5B0(data);
}

// 0x0803E47C
void Sub_0803E47C(struct Boss3C004 *data, s32 animId)
{
    const struct AnimOffsetCmd *animA;
    const struct AnimOffsetCmd *animB;
    struct SpriteObj *sprite;
    s32 i;

    Sub_0803E5B0(data);
    if (animId == 2)
    {
        animA = gUnk_082BAD5C[data->partAnimId];
        animB = gUnk_082BAD64[data->partAnimId];
        for (i = 0; i <= 2; i++)
        {
            sprite = data->partSpritesA[i];
            sprite->anim.paused = 1;
            SpriteAnimOffset_Update(sprite, animA, 3);
            sprite = data->partSpritesB[i];
            sprite->anim.paused = 1;
            SpriteAnimOffset_Update(sprite, animB, 3);
        }
    }
    else
    {
        if (data->partAnimId != animId)
        {
            data->partAnimId = animId;
        }
        animA = gUnk_082BAD5C[data->partAnimId];
        animB = gUnk_082BAD64[data->partAnimId];
        for (i = 0; i <= 2; i++)
        {
            sprite = data->partSpritesA[i];
            sprite->anim.paused = 0;
            SpriteAnimOffset_Update(sprite, animA, 3);
            sprite = data->partSpritesB[i];
            sprite->anim.paused = 0;
            SpriteAnimOffset_Update(sprite, animB, 3);
        }
    }
    for (i = 0; i <= 2; i++)
    {
        Sub_080406C0(data->room, data->partSpritesA[i], 32, 32);
        Sub_080406C0(data->room, data->partSpritesB[i], 32, 32);
    }
    if (data->matrix0 != 32)
    {
        SpriteAffine_Update(data->matrix0, gUnk_082B9864);
    }
    if (data->matrix1 != 32)
    {
        SpriteAffine_Update(data->matrix1, gUnk_082B9874);
    }
}

// 0x0803E5B0
void Sub_0803E5B0(struct Boss3C004 *data)
{
    struct MapOffset pos;
    const struct MapOffset *offA;
    const struct MapOffset *offB;
    s32 i;

    Sub_0803DD80(data, &pos);
    offA = Sub_0803E1FC(data);
    offB = Sub_0803E234(data);
    for (i = 0; i <= 2; i++)
    {
        if (data->partLaunchedA[i] == 0)
        {
            data->partSpritesA[i]->x = pos.x + offA[i].x;
            data->partSpritesA[i]->y = pos.y + offA[i].y;
        }
        else
        {
            Sub_0803E6BC(data, 2, i);
        }
        if (data->partLaunchedB[i] == 0)
        {
            data->partSpritesB[i]->x = pos.x + offB[i].x;
            data->partSpritesB[i]->y = pos.y + offB[i].y;
        }
        else
        {
            Sub_0803E6BC(data, 3, i);
        }
    }
}

// 0x0803E670
void Sub_0803E670(struct Boss3C004 *data)
{
    s32 i;

    for (i = 0; i <= 2; i++)
    {
        SpriteAnim_Start(data->partSpritesA[i], i, 0);
        SpriteAnim_Start(data->partSpritesB[i], (i + 1) % 4, 0);
    }
}

// 0x0803E6BC
void Sub_0803E6BC(struct Boss3C004 *data, s32 kind, s32 idx)
{
    struct MapRect rect;
    struct SpriteObj *sprite;
    struct BossPartPhys *phys;
    s32 tmp;

    if (kind == 2)
    {
        sprite = data->partSpritesA[idx];
        phys = &data->partPhysA[idx];
    }
    else
    {
        sprite = data->partSpritesB[idx];
        phys = &data->partPhysB[idx];
    }
    switch (phys->state)
    {
    case 0:
        tmp = -phys->maxVelY.raw;
        if (phys->velY.raw > tmp)
        {
            phys->velY.raw -= 0x10000;
            if (phys->velY.raw <= tmp)
            {
                phys->velY.raw = tmp;
                phys->state = 1;
            }
        }
        else
        {
            phys->velY.raw = tmp;
            phys->state = 1;
        }
        phys->posX.raw += phys->velX.raw;
        phys->posY.raw += phys->velY.raw;
        sprite->x = phys->posX.h.pixel;
        sprite->y = phys->posY.h.pixel;
        break;
    case 1:
        tmp = phys->maxVelY.raw;
        if (phys->velY.raw < tmp)
        {
            phys->velY.raw += 0x10000;
            if (phys->velY.raw >= tmp)
            {
                phys->velY.raw = tmp;
            }
        }
        else
        {
            phys->velY.raw = tmp;
        }
        phys->posX.raw += phys->velX.raw;
        phys->posY.raw += phys->velY.raw;
        sprite->x = phys->posX.h.pixel;
        sprite->y = phys->posY.h.pixel;
        tmp = Sub_0800CFA0(data->room, sprite->x, sprite->y);
        if (tmp == 1)
        {
            tmp = Sub_0800D814(data->room, sprite->x, sprite->y);
            if (tmp != 0xC4 && tmp != 0xBF)
            {
                Sub_0800F77C(&rect, sprite->x, sprite->y);
                phys->posY.raw = (rect.top - 16) << 16;
                sprite->y = phys->posY.h.pixel;
                phys->velY.raw = -phys->velY.raw;
                phys->state = 0;
            }
        }
        break;
    case 2:
        break;
    }
    Sub_0807EAA0(sprite);
}

// 0x0803E7D4
void Sub_0803E7D4(struct Boss3C004 *data, s32 kind, s32 idx, struct MapOffset *vel, struct MapOffset *maxVel)
{
    struct SpriteObj *sprite;
    struct BossPartPhys *phys;

    if (kind == 2)
    {
        struct MapOffset pos;

        sprite = data->partSpritesA[idx];
        phys = &data->partPhysA[idx];
        data->partLaunchedA[idx] = 1;
        pos.x = sprite->x - 8;
        pos.y = sprite->y - 16;
        Sub_0804CEDC(data->room, &pos, 0, 0);
    }
    else
    {
        sprite = data->partSpritesB[idx];
        phys = &data->partPhysB[idx];
        data->partLaunchedB[idx] = 1;
    }
    phys->state = 0;
    phys->velX.h.pixel = vel->x;
    phys->velY.h.pixel = vel->y;
    phys->maxVelX.h.pixel = maxVel->x;
    phys->maxVelY.h.pixel = maxVel->y;
    phys->posX.h.pixel = sprite->x;
    phys->posY.h.pixel = sprite->y;
    sprite->oam.bits.affineMode = 3;
    if (maxVel->x < 0)
    {
        sprite->oam.bits.matrixNum = data->matrix0;
    }
    else
    {
        sprite->oam.bits.matrixNum = data->matrix1;
    }
    Sprite_UpdateCenter(sprite);
}

// 0x0803E8CC
void Sub_0803E8CC(struct BossEnemy *enemy, struct Boss3C004 *data)
{
    struct MapOffset pos;
    void *child;
    struct BossChildData *childData;

    Sub_0803DD80(data, &pos);
    child = Sub_0801B358(&gUnk_082B9884, enemy->room, 0x11C, 0, pos.x + 16, pos.y + 24, 16);
    data->unk1C8[0] = child;
    childData = Sub_0803EC74(child);
    childData->owner = enemy;
    childData->bossData = data;
    child = Sub_0801B358(&gUnk_082B9884, enemy->room, 0x11C, 1, pos.x + 16, pos.y + 48, 16);
    data->unk1C8[1] = child;
    childData = Sub_0803EC74(child);
    childData->owner = enemy;
    childData->bossData = data;
}
