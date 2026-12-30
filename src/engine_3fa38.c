#include "engine_3fa38.h"

extern s32 GameState_IsInvincible(struct Room *room);
extern void GameState_SetInvincible(struct Room *room, s32 frames);
extern u32 Sub_0800CFA0(struct Room *room, s16 x, s16 y);
extern void Sub_0800D6B8(struct Room *room, struct MapOffset *pos, struct MapRect *out);
extern void Sub_0800E014(struct Room *room, struct MapRect *out);
extern void Sub_0800FCD8(struct Room *room, struct MapRect *out);
extern void Sub_08010A64(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Sub_08010BE0(void);
extern u32 Sub_08012810(u32 paletteId);
extern u32 Sub_080128C8(u32 paletteId);
extern u32 Sub_0801298C(u16 arg0, s32 arg1);
extern void Sub_08012C08(struct MapRect *out, const struct MapOffset *center, s16 width, s16 height);
extern bool32 Sub_08012D78(const struct MapRect *a, const struct MapRect *b);
extern void Sub_08019D9C(u16 offset, u8 count, u8 level, u16 color);
extern void Sub_0801AEF0(struct BossEnemy *enemy, struct SpriteObj *sprite);
extern void Sub_0801B1C4(void *enemy);
extern struct BossEnemy *Sub_0801B358(const void *def, struct Room *room, s32 arg2, s32 arg3, s16 x, s16 y, s32 arg6);
extern void Sub_08029E54(u16 song);
extern void Sub_0802B184(struct Room *room, struct MapOffset pos, s32 arg2, s32 arg3);
extern s32 Sub_08048450(struct Room *room, s32 arg1, struct MapRect *body, s32 arg3);
extern void Sub_0804CEDC(struct Room *room, struct MapOffset *pos, s32 arg2, s32 arg3);
extern struct BossEnemy *Sub_080560D8(void *player);
extern void Sub_080560EC(void *player, s32 arg1, s32 arg2);
extern s32 Sub_08056294(struct BossEnemy *enemy, struct MapRect *body);
extern void *Sub_0807E46C(const void *def, s32 x, s32 y, s32 arg3, void *posPtr);
extern void Sub_0807E508(void);
extern void Sub_0807E5AC(struct BossFxObj *obj);
extern struct SpriteObj *Sub_0807E8E4(const void *def, s32 x, s32 y, u8 priority);
extern void Sub_0807E98C(struct SpriteObj *sprite);
extern void Sub_0807EADC(struct BossFxObj *obj, struct SpriteObj *sprite);

// 0x0803FA38
void Sub_0803FA38(struct BossEnemy *enemy)
{
    struct BossProjDataFull *data;

    Sub_08040158(enemy);
    data = Sub_08040168(enemy);
    Sub_0804018C(data, Sub_080128C8(17));
    data->sprite->hidden = 1;
    data->sprite->priority = 151;
    data->anim = gUnk_082BABCC;
    enemy->maxHp = 1;
    enemy->hp = 1;
    Sub_08040260(data, 0);
}

// 0x0803FA88
void Sub_0803FA88(struct BossEnemy *enemy)
{
    struct SpriteObj *sprite = Sub_08040168(enemy)->sprite;

    Sub_080066B8(sprite->tileNum, sprite->tileCount);
    Sprite_Clear((struct Sprite *)sprite);
    Sub_0804016C(enemy);
}

// 0x0803FAAC
s32 Sub_0803FAAC(struct BossEnemy *enemy, struct BossArmCollision *col)
{
    struct BossProjDataFull *data = Sub_08040168(enemy);

    if (data->dead == 1)
        return 0;
    if (data->unk10 == 0)
    {
        Sub_0802B184(enemy->room, enemy->pos, 0, 0);
        Sub_08029E54(0x123);
        col->unk02_0 = Sub_0801298C(enemy->unk16, 0);
        Sub_08040260(data, 6);
        Sub_08040308(enemy, data);
    }
    col->damage = 10;
    return 1;
}

// 0x0803FB14
s32 Sub_0803FB14(struct BossEnemy *enemy)
{
    struct BossProjDataFull *data = Sub_08040168(enemy);

    if (data->dead == 1)
        return 0;
    Sub_0802B184(enemy->room, enemy->pos, 0, 0);
    Sub_08029E54(0x123);
    if (GameState_IsInvincible(enemy->room) == 0)
    {
        if (Sub_08048450(enemy->room, -10, &enemy->body, 0) == 0)
        {
            Sub_08040260(data, 6);
            GameState_SetInvincible(enemy->room, 60);
        }
        else
        {
            Sub_08040260(data, 5);
        }
    }
    else
    {
        Sub_08040260(data, 5);
    }
    Sub_08040308(enemy, data);
    return 1;
}

// 0x0803FB94
void Sub_0803FB94(struct BossEnemy *enemy)
{
    struct BossProjDataFull *data = Sub_08040168(enemy);

    data->savedHidden = data->sprite->hidden;
    data->savedPriority = data->sprite->priority;
    SpriteAnim_SaveState(data->sprite, &data->savedAnim);
    Sub_080066B8(data->sprite->tileNum, data->sprite->tileCount);
    Sprite_Clear((struct Sprite *)data->sprite);
}

// 0x0803FBC4
void Sub_0803FBC4(struct BossEnemy *enemy)
{
    struct BossProjDataFull *data;

    Sub_0803D57C();
    data = Sub_08040168(enemy);
    Sub_0804018C(data, Sub_080128C8(17));
    data->sprite->hidden = data->savedHidden;
    data->sprite->priority = data->savedPriority;
    SpriteAnim_RestoreState(data->sprite, &data->savedAnim);
    SpriteAnimOffset_ApplyFrame(data->sprite, data->anim, OFFSET_MODE_RAW);
}

// 0x0803FC0C
void Sub_0803FC0C(struct BossEnemy *enemy)
{
    struct BossProjDataFull *data = Sub_08040168(enemy);
    struct SpriteObj *sprite;

    if (data->destroyFlag == 1)
    {
        Sub_0801B1C4(enemy);
        return;
    }
    sprite = data->sprite;
    if (data->dead == 0 && data->owner->hp <= 0)
    {
        data->dead = 1;
        data->state = 11;
    }
    while (gUnk_082B96A8[data->state](enemy, data, sprite) == 1)
        ;
}

// 0x0803FC64
s32 Sub_0803FC64(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    data->velX.h.pixel = -1;
    sprite->priority = 151;
    sprite->anim.paused = 1;
    sprite->hidden = 0;
    data->state++;
    return 1;
}

// 0x0803FC88
s32 Sub_0803FC88(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    if (++data->timer0 > 7)
        data->state++;
    Sub_08040218(enemy);
    Sub_0801AEF0(enemy, sprite);
    Sub_08040250(data, gUnk_082BABCC);
    return 0;
}

// 0x0803FCC4
s32 Sub_0803FCC4(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    sprite->priority = 149;
    sprite->anim.paused = 0;
    data->timer0 = 0;
    data->state++;
    return 1;
}

// 0x0803FCD8
s32 Sub_0803FCD8(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    data->velY.h.pixel = gUnk_082B95BC[data->timer0];
    enemy->pos.x += data->velX.h.pixel;
    enemy->pos.y += data->velY.h.pixel;
    if (++data->timer0 > 6)
        data->state++;
    Sub_08040218(enemy);
    Sub_0801AEF0(enemy, sprite);
    Sub_08040250(data, gUnk_082BAC64);
    return 0;
}

// 0x0803FD38
s32 Sub_0803FD38(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    struct MapRect rect;

    data->velY.h.pixel++;
    if (data->velY.h.pixel > 6)
        data->velY.h.pixel = 6;
    enemy->pos.x += data->velX.h.pixel;
    enemy->pos.y += data->velY.h.pixel;
    if (Sub_0800CFA0(enemy->room, enemy->pos.x, enemy->pos.y + 8) == 1)
    {
        Sub_0800D6B8(enemy->room, &enemy->pos, &rect);
        enemy->pos.y = rect.top - 8;
        data->state++;
        Sub_08029E54(0x7E);
    }
    Sub_08040218(enemy);
    Sub_0801AEF0(enemy, sprite);
    Sub_08040250(data, gUnk_082BABCC);
    return 0;
}

// 0x0803FDC4
s32 Sub_0803FDC4(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    data->script = gUnk_082B9688[data->unk08];
    data->velX.h.pixel = -3;
    data->dir = 2;
    data->state++;
    return 1;
}

// 0x0803FDF0
s32 Sub_0803FDF0(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    s32 state = data->script[data->scriptIdx].cmd;

    if (state == 4)
        return 0;
    state = gUnk_082B9694[state];
    data->state = state;
    SpriteAnim_Start(sprite, 0, 0);
    data->timer0 = 0;
    data->timer1 = 0;
    data->timer2 = 0;
    return 1;
}

// 0x0803FE30
s32 Sub_0803FE30(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    struct MapRect rect;
    s32 vx;

    enemy->prevPos = enemy->pos;
    vx = data->velX.h.pixel;
    enemy->pos.x += vx;
    if (vx < 0)
        vx = -vx;
    data->timer0 += vx;
    if (data->dir == 2)
        sprite->anim.hFlip = 0;
    else
        sprite->anim.hFlip = 1;
    if (data->timer0 >= data->script[data->scriptIdx].limit)
    {
        data->scriptIdx++;
        data->state = 6;
    }
    Sub_08040218(enemy);
    Sub_0801AEF0(enemy, sprite);
    Sub_08040250(data, gUnk_082BABCC);
    Sub_08040260(data, 2);
    if ((data->sfxTimer & 3) == 0)
        Sub_08029E54(0x7E);
    data->sfxTimer++;
    if (data->unk14 == 1)
    {
        s32 x;

        Sub_0800FCD8(enemy->room, &rect);
        x = rect.left + 80;
        if (enemy->pos.x <= x && enemy->prevPos.x > x)
            Sub_08040260(data, 3);
    }
    if (sprite->hidden == 1)
    {
        Sub_08040260(data, 4);
        Sub_0801B1C4(enemy);
    }
    return 0;
}

// 0x0803FF04
s32 Sub_0803FF04(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    sprite->anim.paused = 1;
    Sub_08040218(enemy);
    Sub_0801AEF0(enemy, sprite);
    Sub_08040250(data, gUnk_082BAC74);
    Sub_08040260(data, 1);
    if (++data->timer0 >= data->script[data->scriptIdx].limit)
    {
        data->scriptIdx++;
        sprite->anim.paused = 0;
        data->state = 6;
    }
    return 0;
}

// 0x0803FF5C
s32 Sub_0803FF5C(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    sprite->hidden = 1;
    data->timer0 = 16;
    data->unk10 = 1;
    Sub_08012C08(&enemy->hurtbox, &enemy->pos, 32, 32);
    Sub_0802B184(enemy->room, enemy->pos, 0, 0);
    Sub_08029E54(0x123);
    data->state = 10;
    return 1;
}

// 0x0803FFA0
s32 Sub_0803FFA0(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    if (--data->timer0 <= 0)
    {
        Sub_08040260(data, 5);
        Sub_0801B1C4(enemy);
    }
    return 0;
}

// 0x0803FFC4
s32 Sub_0803FFC4(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    data->timer0 = 0;
    data->timer1 = 1;
    data->state = 12;
    SpriteAnim_Start(sprite, 0, 0);
    return 1;
}

// 0x0803FFE4
s32 Sub_0803FFE4(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    data->timer0++;
    data->timer1 += (u32)(data->timer0 & 2) >> 1;
    sprite->offsetY = 0;
    if ((data->timer0 & 1) != 0)
        sprite->offsetY = data->timer1;
    Sub_0801AEF0(enemy, sprite);
    Sub_08040250(data, gUnk_082BAC74);
    if (data->timer0 > 12)
    {
        data->timer0 = 0;
        data->state = 13;
        sprite->offsetY = 0;
        SpriteAnim_Start(sprite, 0, 0);
    }
    return 0;
}

// 0x08040044
s32 Sub_08040044(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    if (++data->timer0 > 3)
        data->state = 9;
    Sub_0801AEF0(enemy, sprite);
    Sub_08040250(data, gUnk_082BAC64);
    return 0;
}

// 0x08040074
s32 Sub_08040074(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    enemy->pos.x += data->velX.h.pixel;
    data->velX.raw += 0x4000;
    if (data->dir == 2)
        sprite->anim.hFlip = 0;
    else
        sprite->anim.hFlip = 1;
    Sub_08040218(enemy);
    Sub_0801AEF0(enemy, sprite);
    Sub_08040250(data, gUnk_082BABF4);
    Sub_08040260(data, 2);
    if ((++data->sfxTimer & 3) == 0)
        Sub_08029E54(0x7E);
    if (data->velX.h.pixel >= 0)
    {
        data->velX.raw = 0;
        data->state = 15;
    }
    return 0;
}

// 0x080400F4
s32 Sub_080400F4(struct BossEnemy *enemy, struct BossProjDataFull *data, struct SpriteObj *sprite)
{
    if (++data->timer0 > 3)
    {
        data->timer0 = 0;
        data->timer1++;
        enemy->pos.x--;
        Sub_08029E54(0x7E);
    }
    Sub_08040218(enemy);
    Sub_0801AEF0(enemy, sprite);
    Sub_08040250(data, gUnk_082BAC3C);
    Sub_08040260(data, 2);
    if (data->timer1 > 4)
    {
        data->scriptIdx++;
        data->state = 6;
    }
    return 0;
}

// 0x08040158
void Sub_08040158(struct BossEnemy *enemy)
{
    struct BossProjDataFull *data = (struct BossProjDataFull *)&enemy->data;

    data->room = enemy->room;
    data->self = enemy;
    data->unk14 = enemy->param;
}

// 0x08040168
struct BossProjDataFull *Sub_08040168(struct BossEnemy *enemy)
{
    return (struct BossProjDataFull *)&enemy->data;
}

// 0x0804016C
void Sub_0804016C(struct BossEnemy *enemy)
{
}

// 0x08040170
void Sub_08040170(struct BossEnemy *proj, struct BossEnemy *owner)
{
    struct BossProjDataFull *data = Sub_08040168(proj);

    data->owner = owner;
    data->bossData = Sub_0803D578(owner);
}

// 0x0804018C
void Sub_0804018C(struct BossProjDataFull *data, u8 paletteNum)
{
    struct SpriteObj *sprite;

    while (1)
    {
        sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_082BABA8, data->self->pos.x, data->self->pos.y, 0);
        if (sprite == NULL)
        {
            Sub_0807E508();
            continue;
        }
        break;
    }
    while (1)
    {
        if (Sprite_AllocTiles((struct Sprite *)sprite, gUnk_082BABAC, 16, 0x19C, 0x264) != 0x400)
        {
            SpriteAnim_Start(sprite, 0, 0);
            sprite->oam.bits.paletteNum = paletteNum;
            sprite->useCamera = 1;
            data->sprite = sprite;
            break;
        }
        Sub_0807E508();
    }
}

// 0x08040218
void Sub_08040218(struct BossEnemy *enemy)
{
    Sub_08012C08(&enemy->body, &enemy->pos, 32, 32);
    Sub_08012C08(&enemy->hurtbox, &enemy->pos, 4, 4);
    Sub_08012C08(&enemy->hitbox, &enemy->pos, 16, 16);
}

// 0x08040250
void Sub_08040250(struct BossProjDataFull *data, const struct AnimOffsetCmd *anim)
{
    data->anim = anim;
    SpriteAnimOffset_Update(data->sprite, anim, OFFSET_MODE_RAW);
}

// 0x08040260
void Sub_08040260(struct BossProjDataFull *data, s32 val)
{
    data->bossData->unkCC[data->unk04] = val;
}

// 0x08040270
void Sub_08040270(s32 level)
{
    s32 pal = Sub_080128C8(17);

    if (pal == 0xFF)
        pal = Sub_08012810(17);
    pal <<= 4;
    pal += 0x100;
    Sub_08019D9C(pal + 3, 1, level, 0x5ADF);
    Sub_08019D9C(pal + 2, 1, level, 0x1F);
}

// 0x080402C0
s32 Sub_080402C0(void *arg0, struct BossPalFadeData *fade)
{
    fade->level = 0;
    fade->step = 2;
    return 1;
}

// 0x080402CC
void Sub_080402CC(void *arg0, struct BossPalFadeData *fade)
{
    Sub_08040270(fade->level);
}

// 0x080402D8
void Sub_080402D8(void *arg0, struct BossPalFadeData *fade)
{
    fade->timer++;
    fade->level += fade->step;
    if (fade->level <= 0)
    {
        fade->level = 0;
        fade->step = -fade->step;
    }
    else if (fade->level > 15)
    {
        fade->level = 16;
        fade->step = -fade->step;
    }
    Sub_08040270(fade->level);
}

// 0x08040308
void Sub_08040308(struct BossEnemy *enemy, struct BossProjDataFull *data)
{
    data->destroyFlag = 1;
    data->sprite->hidden = 1;
}

// 0x08040314
void Sub_08040314(struct BossEnemy *owner, struct Boss3C004 *bossData)
{
    struct BossEnemy *rider = Sub_0801B358(&gUnk_082BAD6C, owner->room, 0x11B, 0, 0, 0, 0);
    struct BossRiderData *data = Sub_08040444(rider);

    data->owner = owner;
    data->bossData = bossData;
    bossData->unk160 = rider;
}

// 0x08040350
void Sub_08040350(struct BossEnemy *enemy)
{
    Sub_08040420(enemy);
}

// 0x0804035C
void Sub_0804035C(struct BossEnemy *enemy)
{
    Sub_08040438(enemy);
}

// 0x08040368
void Sub_08040368(struct BossEnemy *enemy)
{
    struct MapOffset pos;
    struct BossRiderData *data = Sub_08040444(enemy);
    void *player;

    Sub_0803DD80(data->bossData, &pos);
    pos.x += 8;
    pos.y += 32;
    enemy->prevPos = enemy->pos;
    enemy->pos = pos;
    Sub_08012C08(&enemy->body, &pos, 12, 12);
    Sub_08012C08(&enemy->hitbox, &pos, 12, 12);
    player = Sub_080305C0(enemy->room);
    if (Sub_080560D8(player) != enemy)
    {
        data->attached = 0;
    }
    else if (data->active == 0)
    {
        data->attached = 0;
        Sub_080560EC(player, 0, 0);
    }
}

// 0x080403E0
s32 Sub_080403E0(struct BossEnemy *enemy, struct BossHitFlags *flags)
{
    struct BossRiderData *data = Sub_08040444(enemy);

    if (data->active == 0)
        return 0;
    if (data->attached != 1)
    {
        if (flags->unk0_24 != 3)
            return 0;
        if (Sub_08056294(enemy, &enemy->body) != 1)
            return 0;
        data->attached = 1;
    }
    return 1;
}

// 0x08040420
void Sub_08040420(struct BossEnemy *enemy)
{
    struct BossRiderData *data = AllocZeroed(sizeof(struct BossRiderData));

    enemy->data = (void *)data;
    data->self = enemy;
    data->room = enemy->room;
}

// 0x08040438
void Sub_08040438(struct BossEnemy *enemy)
{
    Free(enemy->data);
}

// 0x08040444
struct BossRiderData *Sub_08040444(struct BossEnemy *enemy)
{
    return (struct BossRiderData *)enemy->data;
}

// 0x08040448
void Sub_08040448(struct BossEnemy *enemy, s32 active)
{
    Sub_08040444(enemy)->active = active;
    if (active == 0)
    {
        void *player = Sub_080305C0(enemy->room);

        if (Sub_080560D8(player) == enemy)
            Sub_080560EC(player, 0, 0);
    }
}

// 0x08040478
s32 Sub_08040478(struct BossEnemy *enemy)
{
    return Sub_08040444(enemy)->attached;
}

// 0x08040484
struct SpriteObj *Sub_08040484(s16 x, s16 y, s32 unused)
{
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_082B9710, x, y, 150);

    sprite->useCamera = 1;
    Sprite_SetTileNum((struct Sprite *)sprite, 0xCC);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

// 0x080404C0
void Sub_080404C0(struct BossEnemy *enemy)
{
    struct BossChildData *data;

    Sub_0803EC58(enemy);
    data = Sub_0803EC74(enemy);
    data->sprite = Sub_08040484(enemy->pos.x, enemy->pos.y, 1);
}

// 0x080404E8
void Sub_080404E8(struct BossEnemy *enemy)
{
    Sprite_Clear((struct Sprite *)Sub_0803EC74(enemy)->sprite);
    Sub_0803EC78(enemy);
}

// 0x08040504
void Sub_08040504(struct BossEnemy *enemy)
{
    struct BossChildData *data = Sub_0803EC74(enemy);

    data->savedHidden = data->sprite->hidden;
    SpriteAnim_SaveState(data->sprite, &data->savedAnim);
    Sprite_Clear((struct Sprite *)data->sprite);
}

// 0x08040528
void Sub_08040528(struct BossEnemy *enemy)
{
    struct BossChildData *data = Sub_0803EC74(enemy);

    data->sprite = Sub_08040484(enemy->pos.x, enemy->pos.y, 1);
    data->sprite->x = data->self->pos.x;
    data->sprite->y = data->self->pos.y;
    data->sprite->offsetX = data->maxVelY;
    data->sprite->hidden = data->savedHidden;
    SpriteAnim_ApplyFrame(data->sprite, gUnk_082B9714);
}

// 0x08040570
void Sub_08040570(struct BossEnemy *enemy)
{
    struct BossChildData *data = Sub_0803EC74(enemy);

    data->maxVelY = Sin(data->timer, 8);
    data->sprite->offsetX = data->maxVelY;
    data->timer = (data->timer + 4) & 0xFF;
    enemy->pos.y--;
    data->sprite->x = enemy->pos.x;
    data->sprite->y = enemy->pos.y;
    data->sprite->hidden ^= 1;
    SpriteAnim_Update(data->sprite, gUnk_082B9714);
    if (data->sprite->anim.event == 1 && ++data->endTimer > 8)
        Sub_0801B1C4(enemy);
}

// 0x080405DC
s32 Sub_080405DC(struct BossFxObj *obj, struct BossFxData *data)
{
    data->sprite = Sub_0807E8E4(&gUnk_082BADF4, obj->x, obj->y, 152);
    if (data->sprite == NULL)
        return 0;
    data->sprite->oam.bits.paletteNum = Sub_08012810(16);
    data->anim = gUnk_082BADEC;
    SpriteAnim_ApplyFrame(data->sprite, gUnk_082BADEC);
    return 1;
}

// 0x08040628
void Sub_08040628(struct BossFxObj *obj, struct BossFxData *data)
{
    Sub_0807E98C(data->sprite);
}

// 0x08040634
void Sub_08040634(struct BossFxObj *obj, struct BossFxData *data)
{
    SpriteAnim_SaveState(data->sprite, &data->savedAnim);
    Sub_0807E98C(data->sprite);
}

// 0x0804064C
void Sub_0804064C(struct BossFxObj *obj, struct BossFxData *data)
{
    data->sprite = Sub_0807E8E4(&gUnk_082BADF4, obj->x, obj->y, 152);
    if (data->sprite == NULL)
    {
        Sub_0807E5AC(obj);
        return;
    }
    data->sprite->oam.bits.paletteNum = Sub_08012810(16);
    SpriteAnim_RestoreState(data->sprite, &data->savedAnim);
    SpriteAnim_ApplyFrame(data->sprite, data->anim);
    Sub_0807EADC(obj, data->sprite);
}

// 0x080406A4
void Sub_080406A4(struct BossFxObj *obj, struct BossFxData *data)
{
    SpriteAnim_Update(data->sprite, data->anim);
    Sub_0807EADC(obj, data->sprite);
}

// 0x080406C0
void Sub_080406C0(struct Room *room, struct SpriteObj *sprite, s32 w, s32 h)
{
    struct MapRect spriteRect;
    struct MapRect camRect;
    s16 cx = sprite->x + sprite->offsetX;
    s16 cy = sprite->y + sprite->offsetY;

    w >>= 1;
    h >>= 1;
    w += 8;
    h += 8;
    spriteRect.left = cx - w;
    spriteRect.right = cx + w;
    spriteRect.top = cy - h;
    spriteRect.bottom = cy + h;
    Sub_0800E014(room, &camRect);
    if (!Sub_08012D78(&spriteRect, &camRect))
        sprite->hidden = 1;
    else
        sprite->hidden = 0;
}

// 0x08040744
void Sub_08040744(struct Room *room, s32 x, s32 y, s32 unused)
{
    Sub_0807E46C(&gUnk_084479B0, x, y, -0x2000, NULL);
}

// 0x08040764
void Sub_08040764(void)
{
    if (Sub_08010BE0() == 0)
        Sub_08010A64(1, 0, 1, 0);
}

// 0x08040780
void Sub_08040780(struct Room *room, struct MapOffset *pos, s32 *timer, s32 count)
{
    struct MapOffset p = *pos;

    if ((count & 3) == 0)
    {
        p.x += gUnk_082B9730[*timer].x;
        p.y += gUnk_082B9730[*timer].y;
        Sub_0804CEDC(room, &p, 0, 0);
        Sub_08029E54(0x123);
        *timer = (*timer + 1) & 7;
    }
}

// 0x080407F4
void Sub_080407F4(struct Room *room, struct MapOffset *pos, s32 *timer1, s32 *timer2)
{
    struct MapOffset p = *pos;

    if (*timer1 > 3)
        return;
    if (*timer2 == 0)
    {
        const struct MapOffset *base = gUnk_082B9520;

        p.x += base->x + gUnk_082B92B4[*timer1].x;
        p.y += base->y + gUnk_082B92B4[*timer1].y;
        Sub_0802B184(room, p, 0, 0);
    }
    if (++(*timer2) > 6)
    {
        *timer2 = 0;
        (*timer1)++;
    }
}

// 0x0804086C
void Sub_0804086C(struct Boss3C004 *data)
{
    Sub_0803E7D4(data,
                 gUnk_082B92F4[data->unk78].kind,
                 gUnk_082B92F4[data->unk78].idx,
                 (struct MapOffset *)&gUnk_082B9324[data->unk78],
                 (struct MapOffset *)&gUnk_082B933C[data->unk78]);
}
