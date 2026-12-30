#include "engine_3e97c.h"

extern u32 Sub_0800CFA0(struct Room *room, s16 x, s16 y);
extern void Sub_080117FC(struct Room *room, s32 arg1);
extern u32 Sub_080128C8(u32 paletteId);
extern u32 Sub_0801298C(u16 arg0, s32 arg1);
extern void Sub_08012C08(struct MapRect *out, const struct MapOffset *center, s16 width, s16 height);
extern bool32 Sub_08012D78(const struct MapRect *a, const struct MapRect *b);
extern s32 Sub_08017604(struct Room *room, struct MapRect *out);
extern s32 Player_GetDrillGear(struct Room *room);
extern void Sub_0801B1C4(void *enemy);
extern struct BossEnemy *Sub_0801B2C4(struct BossEnemy *owner, s32 type, u16 param, s32 arg3, s32 arg4);
extern struct BossEnemy *Sub_0801B358(const void *def, struct Room *room, s32 arg2, u16 arg3, s16 x, s16 y, s32 arg6);
extern void Sub_0801BF90(struct BossEnemy *enemy);
extern void Sub_08029E54(u16 song);
extern void Sub_0802AF60(struct Room *room);
extern void Sub_0802AF8C(struct Room *room);
extern void Sub_0802B184(struct Room *room, struct MapOffset pos, s32 arg2, s32 arg3);
extern struct BossProjData *Sub_08040168(struct BossEnemy *proj);
extern void Sub_08040170(struct BossEnemy *proj, struct BossEnemy *owner);
extern void Sub_08040260(struct BossProjData *projData, s32 arg1);
extern void Sub_080406C0(struct Room *room, struct SpriteObj *sprite, s32 w, s32 h);
extern u8 Sub_0807DA84(struct Room *room, s16 maxHp);
extern void Sub_0807DC90(u8 id, s32 oldHp, s32 newHp);

// 0x0803E97C
void Sub_0803E97C(struct BossEnemy *enemy)
{
    struct BossChildData *data;

    Sub_0803EC58(enemy);
    data = Sub_0803EC74(enemy);
    data->sprite = Sub_0803EC84(data->id);
}

// 0x0803E99C
void Sub_0803E99C(struct BossEnemy *enemy)
{
    Sub_0803ECE8(Sub_0803EC74(enemy)->sprite);
    Sub_0803EC78(enemy);
}

// 0x0803E9B8
void Sub_0803E9B8(struct BossEnemy *enemy)
{
    struct BossChildData *data = Sub_0803EC74(enemy);

    Sub_0803ED00(data);
    Sub_0803ECE8(data->sprite);
}

// 0x0803E9D0
void Sub_0803E9D0(struct BossEnemy *enemy)
{
    struct BossChildData *data;

    Sub_0803D57C();
    data = Sub_0803EC74(enemy);
    data->sprite = Sub_0803EC84(data->id);
    Sub_0803ED20(data);
}

// 0x0803E9F4
void Sub_0803E9F4(struct BossEnemy *enemy)
{
    struct BossChildData *data = Sub_0803EC74(enemy);

    while (gUnk_082B9508[data->state](data) == 1)
        ;
}

// 0x0803EA1C
s32 Sub_0803EA1C(struct BossChildData *data)
{
    Sub_0803ED68(data);
    if (data->animId != data->bossData->unk30)
    {
        data->animId = data->bossData->unk30;
        SpriteAnim_Start(data->sprite, 0, 0);
        if (data->id == 1 && data->animId == 1)
            Sub_08029E54(0x116);
    }
    if (data->animId == 2 && data->id == 1 && data->sprite->anim.index == 0 && data->sprite->anim.event != 0)
        Sub_08029E54(0x116);
    Sub_0803EDB4(data);
    Sub_0803ED68(data);
    Sub_080406C0(data->room, data->sprite, 64, 32);
    return 0;
}

// 0x0803EA90
s32 Sub_0803EA90(struct BossChildData *data)
{
    Sub_0803ED68(data);
    SpriteAnim_Start(data->sprite, 0, 0);
    data->velX.h.pixel = 0;
    data->velY.h.pixel = 0;
    data->animId = 1;
    data->state = 2;
    data->maxVelY = 8;
    return 1;
}

// 0x0803EABC
s32 Sub_0803EABC(struct BossChildData *data)
{
    Sub_0803ED68(data);
    Sub_0803EDB4(data);
    Sub_080406C0(data->room, data->sprite, 64, 32);
    data->timer++;
    if (data->timer > 10)
    {
        data->timer = 0;
        data->state = 3;
    }
    return 0;
}

// 0x0803EAF0
s32 Sub_0803EAF0(struct BossChildData *data)
{
    struct BossChildFloorOffsets offsets = gUnk_082B9500;

    Sub_0803EDB4(data);
    if (data->velY.h.pixel < data->maxVelY)
        data->velY.h.pixel++;
    data->self->pos.x += data->velX.h.pixel;
    data->self->pos.y += data->velY.h.pixel;
    if (Sub_0800CFA0(data->room, data->self->pos.x, data->self->pos.y + offsets.y[data->id]) == 1)
    {
        data->maxVelY--;
        if (data->maxVelY <= 0)
        {
            data->animId = 0;
            data->state = 5;
            SpriteAnim_Start(data->sprite, 0, 0);
        }
        else
        {
            data->velY.h.pixel = data->maxVelY;
            data->velY.h.frac = 0;
            data->animId = 0;
            data->state = 4;
            SpriteAnim_Start(data->sprite, 0, 0);
        }
    }
    data->sprite->x = data->self->pos.x;
    data->sprite->y = data->self->pos.y;
    Sub_080406C0(data->room, data->sprite, 64, 32);
    return 0;
}

// 0x0803EBA8
s32 Sub_0803EBA8(struct BossChildData *data)
{
    Sub_0803EDB4(data);
    if (data->velY.h.pixel > 0)
        data->velY.h.pixel--;
    data->self->pos.x += data->velX.h.pixel;
    data->self->pos.y -= data->velY.h.pixel;
    if (data->velY.h.pixel <= 0)
    {
        data->velX.h.pixel = -1;
        data->velY.raw = 0;
        data->animId = 1;
        data->state = 3;
        SpriteAnim_Start(data->sprite, 0, 0);
    }
    data->sprite->x = data->self->pos.x;
    data->sprite->y = data->self->pos.y;
    Sub_080406C0(data->room, data->sprite, 64, 32);
    return 0;
}

// 0x0803EC1C
s32 Sub_0803EC1C(struct BossChildData *data)
{
    Sub_0803EDB4(data);
    Sub_080406C0(data->room, data->sprite, 64, 32);
    if (data->sprite->hidden == 0)
    {
        data->timer++;
        data->sprite->hidden = data->timer & 1;
    }
    if (data->timer > 15)
        Sub_0801B1C4(data->self);
    return 0;
}

// 0x0803EC58
void Sub_0803EC58(struct BossEnemy *enemy)
{
    struct BossChildData *data = AllocZeroed(sizeof(struct BossChildData));

    enemy->data = (void *)data;
    data->room = enemy->room;
    data->self = enemy;
    data->id = enemy->param;
}

// 0x0803EC74
struct BossChildData *Sub_0803EC74(struct BossEnemy *enemy)
{
    return (struct BossChildData *)enemy->data;
}

// 0x0803EC78
void Sub_0803EC78(struct BossEnemy *enemy)
{
    Free(enemy->data);
}

// 0x0803EC84
struct SpriteObj *Sub_0803EC84(s32 id)
{
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_082B98C0, 0, 0, 150);

    Sprite_AllocTiles((struct Sprite *)sprite, gUnk_082B98E4[id], 32, 0x19C, 0x264);
    SpriteAnim_Start(sprite, 0, 0);
    sprite->oam.bits.paletteNum = Sub_080128C8(16);
    sprite->useCamera = 1;
    return sprite;
}

// 0x0803ECE8
void Sub_0803ECE8(struct SpriteObj *sprite)
{
    Sub_080066B8(sprite->tileNum, sprite->tileCount);
    Sprite_Clear((struct Sprite *)sprite);
}

// 0x0803ED00
void Sub_0803ED00(struct BossChildData *data)
{
    data->savedHidden = data->sprite->hidden;
    SpriteAnim_SaveState(data->sprite, &data->savedAnim);
    Sub_0803ECE8(data->sprite);
}

// 0x0803ED20
void Sub_0803ED20(struct BossChildData *data)
{
    const struct AnimOffsetCmd *anim;

    data->sprite->x = data->self->pos.x;
    data->sprite->y = data->self->pos.y;
    data->sprite->hidden = data->savedHidden;
    SpriteAnim_RestoreState(data->sprite, &data->savedAnim);
    anim = gUnk_082B9974[data->id][data->animId];
    SpriteAnimOffset_ApplyFrame(data->sprite, anim, OFFSET_MODE_RAW);
}

// 0x0803ED68
void Sub_0803ED68(struct BossChildData *data)
{
    struct MapOffset pos;

    Sub_0803DD80(data->bossData, &pos);
    pos.x += gUnk_082B9520[data->id].x;
    pos.y += gUnk_082B9520[data->id].y;
    data->self->pos = pos;
    data->sprite->x = pos.x;
    data->sprite->y = pos.y;
}

// 0x0803EDB4
void Sub_0803EDB4(struct BossChildData *data)
{
    const struct AnimOffsetCmd *anim = gUnk_082B9974[data->id][data->animId];

    SpriteAnimOffset_Update(data->sprite, anim, OFFSET_MODE_RAW);
}

// 0x0803EDD8
void Sub_0803EDD8(struct BossEnemy *enemy)
{
    Sub_0803EC74(enemy)->state = 1;
}

// 0x0803EDE8
void Sub_0803EDE8(struct BossEnemy *owner, struct Boss3C004 *bossData)
{
    struct BossArmData *arm;
    s32 i;

    for (i = 0; i < 10; i++)
    {
        struct BossEnemy *seg = Sub_0801B2C4(owner, 0x5D, i, 0, 0);

        arm = Sub_0803F7D8(seg);
        Sub_0803F7DC(seg, owner);
        bossData->unk164[i] = seg;
        bossData->armData[i] = arm;
    }

    i = 0;
    arm = bossData->armData[i];
    Sub_0803F7F8(arm, bossData->armData[i + 1], NULL);
    for (i = 1; i < 9; i++)
    {
        arm = bossData->armData[i];
        Sub_0803F7F8(arm, bossData->armData[i + 1], bossData->armData[i - 1]);
    }
    arm = bossData->armData[i];
    Sub_0803F7F8(arm, NULL, bossData->armData[i - 1]);
}

// 0x0803EE98
void Sub_0803EE98(struct Boss3C004 *bossData)
{
    s32 i = 0;

    for (;;)
    {
        struct BossEnemy *seg = bossData->unk164[i];

        if (Sub_0803F7D8(seg)->idx == 9)
        {
            seg->hpBarId = Sub_0807DA84(seg->room, seg->maxHp);
            break;
        }
        if (++i > 9)
            break;
    }
}

// 0x0803EED8
void Sub_0803EED8(struct BossEnemy *enemy)
{
    struct BossArmData *arm;

    Sub_0803F790(enemy);
    arm = Sub_0803F7D8(enemy);
    arm->sprite = Sub_0803F800(Sub_080128C8(16));
    Sub_0803F860(arm->sprite, arm->idx);
    if (enemy->param == 9)
    {
        enemy->maxHp = 150;
        enemy->hp = 150;
        arm->sfxTimer = 255;
    }
}

// 0x0803EF1C
void Sub_0803EF1C(struct BossEnemy *enemy)
{
    Sub_0803F834(Sub_0803F7D8(enemy));
    Sub_0803F7CC(enemy);
}

// 0x0803EF34
s32 Sub_0803EF34(struct BossEnemy *enemy, struct BossArmCollision *col)
{
    struct BossArmData *arm = Sub_0803F7D8(enemy);

    if (arm->dead == 0)
    {
        if (arm->idx == 9)
            col->damage = 10;
        else
            col->damage = 5;
        col->unk02_0 = Sub_0801298C(enemy->unk16, 0);
        arm->bossData->unk20 = 1;
        return 1;
    }
    return 0;
}

// 0x0803EF7C
s32 Sub_0803EF7C(struct BossEnemy *enemy, struct BossArmHitInfo *hit)
{
    struct BossArmData *arm = Sub_0803F7D8(enemy);
    u32 hitId;
    u32 power;
    s32 gear;
    s16 oldHp;

    if (arm->idx != 9)
        return 0;
    if (enemy->hp <= 0)
        return 0;
    Sub_080117FC(enemy->room, 1);
    {
        u32 raw = *(u32 *)hit;
        hitId = hit->hitId;
        power = (raw << 4) >> 28;
    }
    arm->bossData->armHitFlag = 1;
    gear = Player_GetDrillGear(enemy->room);
    arm->bossData->unk7C = gear;
    if (hitId == enemy->hitId)
        return 0;
    oldHp = enemy->hp;
    if (gear == 2 && arm->bossData->armCharge > 95 && Sub_0803D7E0(arm->bossData) == 1)
    {
        if (power > 1)
        {
            arm->bossData->armDamagedFlag = 1;
            enemy->hp -= 30;
            enemy->hitId = hitId;
            if (enemy->hp <= 30)
                arm->bossData->unk0C = 2;
            else if (enemy->hp <= 60)
                arm->bossData->unk0C = 1;
            else
                arm->bossData->unk0C = 0;
        }
        if (enemy->hp < 0)
            enemy->hp = 0;
    }
    Sub_0801BF90(enemy);
    if (enemy->hp <= 0)
    {
        enemy->hp = 0;
        arm->bossData->armDefeated = 1;
        Sub_080117FC(enemy->room, 2);
        Sub_0802AF8C(enemy->room);
        Sub_0807DC90(enemy->hpBarId, oldHp, enemy->hp);
    }
    else
    {
        Sub_0807DC90(enemy->hpBarId, oldHp, enemy->hp);
        Sub_0802AF60(enemy->room);
    }
    return 1;
}

// 0x0803F0A0
void Sub_0803F0A0(struct BossEnemy *enemy)
{
    struct BossArmData *arm = Sub_0803F7D8(enemy);

    arm->savedHidden = arm->sprite->hidden;
    arm->savedPriority = arm->sprite->oam.bits.priority;
    SpriteAnim_SaveState(arm->sprite, &arm->savedAnim);
    Sub_0803F834(arm);
}

// 0x0803F0D0
void Sub_0803F0D0(struct BossEnemy *enemy)
{
    struct BossArmData *arm;
    struct Boss3C004 *bossData;

    Sub_0803D57C();
    arm = Sub_0803F7D8(enemy);
    bossData = arm->bossData;
    arm->sprite = Sub_0803F800(Sub_080128C8(16));
    arm->sprite->hidden = arm->savedHidden;
    arm->sprite->priority = 150 - arm->idx;
    arm->sprite->oam.bits.priority = arm->savedPriority;
    arm->sprite->x = enemy->pos.x;
    arm->sprite->y = enemy->pos.y;
    SpriteAnim_RestoreState(arm->sprite, &arm->savedAnim);
    if (bossData->armTile0 == 0x400)
        bossData->armTile0 = Sub_080065D0(0x19C, 0x264, 16);
    if (bossData->armTile1 == 0x400)
        bossData->armTile1 = Sub_080065D0(0x19C, 0x264, 16);
    if (bossData->armTile2 == 0x400)
        bossData->armTile2 = Sub_080065D0(0x19C, 0x264, 16);
    switch (arm->idx)
    {
    case 0:
        Sprite_SetTileNum((struct Sprite *)arm->sprite, bossData->armTile0);
        arm->sprite->tileCount = 16;
        arm->sprite->vramAllocated = 1;
        arm->sprite->tiles = gUnk_082B9754;
        SpriteAnim_ApplyFrame(arm->sprite, gUnk_082B975C);
        break;
    case 9:
        Sprite_SetTileNum((struct Sprite *)arm->sprite, bossData->armTile1);
        arm->sprite->tileCount = 16;
        arm->sprite->vramAllocated = 1;
        arm->sprite->tiles = gUnk_082B976C;
        SpriteAnim_ApplyFrame(arm->sprite, gUnk_082B97AC[arm->animId]);
        break;
    case 8:
        Sprite_SetTileNum((struct Sprite *)arm->sprite, bossData->armTile2);
        arm->sprite->tileCount = 16;
        arm->sprite->vramAllocated = 1;
        arm->sprite->tiles = gUnk_082B9764;
        SpriteAnim_ApplyFrame(arm->sprite, gUnk_082B975C);
        break;
    default:
        arm->sprite->oam.bits.tileNum = bossData->armTile0;
        break;
    }
}

// 0x0803F244
void Sub_0803F244(struct BossEnemy *enemy)
{
    struct BossArmData *arm = Sub_0803F7D8(enemy);
    struct SpriteObj *sprite = arm->sprite;

    while (gUnk_082B95A0[arm->state](arm, sprite) == 1)
        ;
}

// 0x0803F270
s32 Sub_0803F270(struct BossArmData *arm, struct SpriteObj *sprite)
{
    struct MapRect rect;
    s32 flag = 0;

    if (arm->idx == 0)
    {
        Sub_0803D5AC(arm->bossData, &arm->pos);
    }
    else
    {
        Sub_0803F6D8(arm);
        arm->pos = arm->prev->pos;
        arm->pos.x += Cos(arm->angle, arm->radius);
        arm->pos.y += Sin(arm->angle, arm->radius);
    }
    sprite->x = arm->pos.x;
    sprite->y = arm->pos.y;
    arm->self->pos = arm->pos;
    switch (arm->idx)
    {
    case 9:
        if (arm->bossData->armPattern == 4)
        {
            flag = 1;
            if ((arm->unk24 & 7) == 0)
            {
                Sub_0802B184(arm->self->room, arm->self->pos, 0, 0);
                Sub_08029E54(0x123);
            }
            arm->unk24++;
        }
        if (arm->bossData->unk34 == 2)
        {
            sprite->anim.paused = 1;
            SpriteAnim_Update(sprite, gUnk_082B97AC[arm->animId]);
        }
        else
        {
            if (arm->animId != arm->bossData->unk34)
            {
                arm->animId = arm->bossData->unk34;
                SpriteAnim_Start(sprite, 0, 0);
            }
            sprite->anim.paused = 0;
            SpriteAnim_Update(sprite, gUnk_082B97AC[arm->animId]);
        }
        break;
    case 0:
    case 8:
        SpriteAnim_Update(sprite, gUnk_082B975C);
        break;
    default:
        if ((arm->angle >= 0 && arm->angle <= 63) || (arm->angle >= 192 && arm->angle <= 255))
        {
            sprite->priority = arm->prev->sprite->priority + 1;
            sprite->oam.bits.priority = arm->prev->sprite->oam.bits.priority;
        }
        else
        {
            sprite->priority = arm->prev->sprite->priority - 1;
            if (arm->idx == 1)
                sprite->oam.bits.priority = arm->prev->sprite->oam.bits.priority - 1;
            else
                sprite->oam.bits.priority = arm->prev->sprite->oam.bits.priority;
        }
        sprite->oam.bits.tileNum = arm->prev->sprite->oam.bits.tileNum;
        break;
    }
    Sub_08012C08(&arm->self->body, &arm->pos, 12, 12);
    Sub_08012C08(&arm->self->hurtbox, &arm->pos, 12, 12);
    Sub_08012C08(&arm->self->hitbox, &arm->pos, 12, 14);
    Sub_080406C0(arm->room, sprite, 32, 32);
    if (arm->idx == 9)
    {
        s32 val;

        if (flag == 1)
        {
            arm->sfxTimer = 255;
            return 0;
        }
        if (Sub_08017604(arm->room, &rect) == 2)
        {
            arm->sfxTimer = 255;
            return 0;
        }
        if (Sub_08012D78(&arm->self->hitbox, &rect) == 0)
        {
            arm->sfxTimer = 255;
            return 0;
        }
        val = Player_GetDrillGear(arm->self->room);
        if (val == 3)
        {
            arm->sfxTimer = 255;
            return 0;
        }
        switch (val)
        {
        case 0:
            val = 4;
            break;
        case 1:
            val = 2;
            break;
        case 2:
            val = 1;
            break;
        }
        if (arm->bossData->unk34 == 0)
            val++;
        if (arm->bossData->unk34 == 2)
            val <<= 1;
        if (++arm->sfxTimer >= val)
        {
            arm->sfxTimer = 0;
            Sub_08029E54(0x11F);
        }
    }
    return 0;
}

// 0x0803F4B8
s32 Sub_0803F4B8(struct BossArmData *arm, struct SpriteObj *sprite)
{
    arm->dead = 1;
    arm->timer = gUnk_082B9528[arm->idx];
    arm->state++;
    return 1;
}

// 0x0803F4D8
s32 Sub_0803F4D8(struct BossArmData *arm, struct SpriteObj *sprite)
{
    sprite->offsetY ^= 1;
    if (--arm->timer <= 0)
    {
        sprite->offsetY = 0;
        arm->timer = 0;
        arm->bounceMax = gUnk_082B9550[arm->idx];
        arm->velX = gUnk_082B9578[arm->idx];
        arm->bounced = 0;
        arm->state++;
        if (arm->idx == 0)
        {
            sprite->priority = 150 - arm->idx;
            sprite->oam.bits.priority = 2;
        }
        else
        {
            sprite->priority = 150 - arm->idx;
            sprite->oam.bits.priority = 1;
        }
    }
    arm->self->pos.x = sprite->x;
    arm->self->pos.y = sprite->y;
    return 0;
}

// 0x0803F564
s32 Sub_0803F564(struct BossArmData *arm, struct SpriteObj *sprite)
{
    if (++arm->timer > arm->bounceMax)
        arm->timer--;
    sprite->y += arm->timer;
    if (arm->bounced != 0 && (arm->timer & 1) != 0)
        sprite->x += arm->velX;
    if (Sub_0800CFA0(arm->room, sprite->x, sprite->y + 16) == 1)
    {
        arm->state++;
        arm->bounceMax--;
        arm->timer = arm->bounceMax;
        arm->bounced = 1;
        Sub_08029E54(0xA3);
        if (arm->bounceMax <= 0)
        {
            arm->state = 5;
            arm->timer = 0;
        }
    }
    arm->self->pos.x = sprite->x;
    arm->self->pos.y = sprite->y;
    return 0;
}

// 0x0803F5E8
s32 Sub_0803F5E8(struct BossArmData *arm, struct SpriteObj *sprite)
{
    arm->timer--;
    sprite->y -= arm->timer;
    if ((arm->timer & 1) != 0)
        sprite->x += arm->velX;
    if (arm->timer <= 0)
    {
        arm->timer = 0;
        arm->state--;
    }
    arm->self->pos.x = sprite->x;
    arm->self->pos.y = sprite->y;
    return 0;
}

// 0x0803F62C
s32 Sub_0803F62C(struct BossArmData *arm, struct SpriteObj *sprite)
{
    sprite->hidden ^= 1;
    if (++arm->timer > 29)
        arm->state++;
    arm->self->pos.x = sprite->x;
    arm->self->pos.y = sprite->y;
    return 0;
}

// 0x0803F65C
s32 Sub_0803F65C(struct BossArmData *arm, struct SpriteObj *sprite)
{
    arm->bossData->armDone[arm->idx] = 1;
    arm->sprite->hidden = 1;
    return 0;
}

// 0x0803F674
void Sub_0803F674(s32 *angle, s32 target, s32 step)
{
    s32 d1, d2;

    if (step < 0)
        step = -step;
    target &= 0xFF;
    if (*angle < target)
    {
        d1 = target - *angle;
        d2 = *angle - target + 256;
        if (d1 < d2)
        {
            *angle += step;
            if (*angle > target)
                *angle = target;
        }
        else
        {
            *angle -= step;
        }
        *angle &= 0xFF;
    }
    else if (*angle > target)
    {
        d1 = *angle - target;
        d2 = *angle - 256;
        d2 = target - d2;
        if (d1 < d2)
        {
            *angle -= step;
            if (*angle < target)
                *angle = target;
        }
        else
        {
            *angle += step;
        }
        *angle &= 0xFF;
    }
}

// 0x0803F6D8
void Sub_0803F6D8(struct BossArmData *arm)
{
    struct Boss3C004 *bossData = arm->bossData;
    const struct BossArmStep *step;

    if (bossData->armDone[arm->idx] == 1)
        return;
    step = gUnk_082BAB38[bossData->armPattern][arm->idx];
    step = &step[arm->scriptIdx];
    if (step == NULL)
    {
        bossData->armDone[arm->idx] = 1;
        return;
    }
    if (bossData->armLockRadius == 0)
    {
        if (arm->radius != step->targetRadius)
        {
            if (arm->radius < step->targetRadius)
            {
                arm->radius += step->radiusSpeed;
                if (arm->radius > step->targetRadius)
                    arm->radius = step->targetRadius;
            }
            else
            {
                arm->radius -= step->radiusSpeed;
                if (arm->radius < step->targetRadius)
                    arm->radius = step->targetRadius;
            }
        }
    }
    if (arm->bossData->armLockAngle == 0)
    {
        Sub_0803F674(&arm->angle, step->targetAngle, step->angleSpeed);
        if (arm->angle == step->targetAngle && arm->radius == step->targetRadius)
        {
            if (step->mode == 0)
                arm->scriptIdx++;
            else if (step->mode == 1)
                arm->scriptIdx = 0;
            else
                arm->bossData->armDone[arm->idx] = 1;
        }
    }
}

// 0x0803F790
void Sub_0803F790(struct BossEnemy *enemy)
{
    struct BossArmData *arm = AllocZeroed(sizeof(struct BossArmData));

    enemy->data = (void *)arm;
    arm->room = enemy->room;
    arm->self = enemy;
    arm->idx = enemy->param;
    arm->angle = gUnk_082B997C[enemy->param];
    arm->radius = gUnk_082B99A4[enemy->param];
}

// 0x0803F7CC
void Sub_0803F7CC(struct BossEnemy *enemy)
{
    Free(enemy->data);
}

// 0x0803F7D8
struct BossArmData *Sub_0803F7D8(struct BossEnemy *enemy)
{
    return (struct BossArmData *)enemy->data;
}

// 0x0803F7DC
void Sub_0803F7DC(struct BossEnemy *enemy, struct BossEnemy *owner)
{
    struct BossArmData *arm = Sub_0803F7D8(enemy);

    arm->owner = owner;
    arm->bossData = Sub_0803D578(owner);
}

// 0x0803F7F8
void Sub_0803F7F8(struct BossArmData *arm, struct BossArmData *next, struct BossArmData *prev)
{
    arm->next = next;
    arm->prev = prev;
}

// 0x0803F800
struct SpriteObj *Sub_0803F800(u8 paletteNum)
{
    struct SpriteObj *sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_082B9750, 0, 0, 0);

    sprite->oam.bits.paletteNum = paletteNum;
    sprite->useCamera = 1;
    return sprite;
}

// 0x0803F834
void Sub_0803F834(struct BossArmData *arm)
{
    struct SpriteObj *sprite = arm->sprite;

    switch (arm->idx)
    {
    case 0:
    case 8:
    case 9:
        Sub_080066B8(sprite->tileNum, sprite->tileCount);
        break;
    }
    Sprite_Clear((struct Sprite *)sprite);
}

// 0x0803F860
void Sub_0803F860(struct SpriteObj *sprite, s32 idx)
{
    sprite->priority = 150 - idx;
    switch (idx)
    {
    case 0:
        Sprite_AllocTiles((struct Sprite *)sprite, gUnk_082B9754, 16, 0x19C, 0x264);
        SpriteAnim_Start(sprite, 0, 0);
        sprite->oam.bits.priority = 2;
        break;
    case 9:
        Sprite_AllocTiles((struct Sprite *)sprite, gUnk_082B976C, 16, 0x19C, 0x264);
        SpriteAnim_Start(sprite, 0, 0);
        break;
    case 8:
        Sprite_AllocTiles((struct Sprite *)sprite, gUnk_082B9764, 16, 0x19C, 0x264);
        SpriteAnim_Start(sprite, 0, 0);
        break;
    }
}

// 0x0803F90C
s32 Sub_0803F90C(struct Boss3C004 *bossData)
{
    s32 i;

    for (i = 1; i < 10; i++)
    {
        if (bossData->armDone[i] == 0)
            return 0;
    }
    return 1;
}

// 0x0803F92C
void Sub_0803F92C(struct Boss3C004 *bossData, s32 pattern)
{
    s32 i;

    if (pattern == bossData->armPattern)
        return;
    bossData->armPattern = pattern;
    for (i = 0; i < 10; i++)
    {
        bossData->armDone[i] = 0;
        bossData->armData[i]->scriptIdx = 0;
        bossData->armData[i]->unk24 = 0;
        if (pattern == 13)
            bossData->armData[i]->state = 1;
    }
}

// 0x0803F968
void Sub_0803F968(struct Boss3C004 *bossData, s32 pattern)
{
    s32 i;

    bossData->armPattern = pattern;
    for (i = 0; i < 10; i++)
    {
        bossData->armDone[i] = 0;
        bossData->armData[i]->scriptIdx = 0;
        bossData->armData[i]->unk24 = 0;
        if (gUnk_082BAB38[pattern][i] != NULL)
        {
            bossData->armData[i]->angle = gUnk_082BAB38[pattern][i]->targetAngle;
            bossData->armData[i]->radius = gUnk_082BAB38[pattern][i]->targetRadius;
        }
    }
}

// 0x0803F9B0
void Sub_0803F9B0(struct BossEnemy *owner, struct Boss3C004 *bossData, s32 arg2, s32 arg3, s32 arg4)
{
    struct MapOffset pos;
    struct BossEnemy *proj;
    struct BossProjData *projData;

    Sub_0803DD80(bossData, &pos);
    pos.x += 24;
    pos.y += 36;
    proj = Sub_0801B358(&gUnk_082BAB6C, owner->room, 0x11A, arg4, pos.x, pos.y, 17);
    projData = Sub_08040168(proj);
    projData->unk04 = arg2;
    projData->unk08 = arg3;
    projData->unk14 = arg4;
    Sub_08040170(proj, owner);
    Sub_08040260(projData, 0);
}
