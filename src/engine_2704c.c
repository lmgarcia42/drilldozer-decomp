#include "engine_2704c.h"

void Sub_0802704C(struct RoomObj *obj)
{
    struct BlockAData *data = OBJ_DATA(BlockAData, obj);
    struct ObjVec pos;

    pos.x = obj->pos.x;
    pos.y = obj->pos.y - 16;
    Sub_0800FA88(obj->room, &pos, 0);
    Sub_0800FA88(obj->room, &obj->pos, 0);
    Sub_0801B064(data->sprite);
    Sub_080561A4(obj);
}

void Sub_08027088(struct RoomObj *obj)
{
    struct BlockAData *data = OBJ_DATA(BlockAData, obj);

    data->spriteX = data->sprite->x;
    data->spriteY = data->sprite->y;
    Sub_0801BF48(&data->save, data->sprite);
    Sub_0801B064(data->sprite);
}

void Sub_080270B4(struct RoomObj *obj)
{
    struct BlockAData *data = OBJ_DATA(BlockAData, obj);

    data->sprite = Sub_0801AF20(obj, 2);
    data->sprite->priority = 3;
    Sub_0801BF58(&data->save, data->sprite);
    SpriteAnim_ApplyFrame(data->sprite, gUnk_08245A40[obj->anim]);
    data->sprite->x = data->spriteX;
    data->sprite->y = data->spriteY;
}

s32 Sub_08027104(void)
{
    return 0;
}

s32 Sub_08027108(struct RoomObj *obj, struct HitInfo *hitInfo)
{
    struct BlockAData *data = OBJ_DATA(BlockAData, obj);
    s32 result;
    s16 oldHp;

    data->hit = TRUE;
    data->hitInfo = *hitInfo;
    if (Sub_080175B8(obj->room) <= 1)
        return 0;
    oldHp = obj->hp;
    result = Sub_0801B4B4(obj, hitInfo, -2);
    Sub_0807DBF0(obj->room, oldHp, obj->hp, obj->maxHp);
    if (result == 2)
        obj->state = 5;
    else if (result == 1)
        Sub_08029E54(186);
    return result;
}

bool32 Sub_08027178(struct RoomObj *obj)
{
    if (Sub_080175B8(obj->room) <= 1 || !Sub_08056294(obj, &obj->hitRect))
        return FALSE;
    return TRUE;
}

void Sub_080271A0(struct RoomObj *obj, u8 *kind)
{
    struct ShutterData *data = OBJ_DATA(ShutterData, obj);
    struct ObjVec pos;

    Sub_0801AED0(obj, 16);
    obj->state = 0;
    obj->anim = 0;
    data->sprite = Sub_0801AF20(obj, 2);
    data->sprite2 = Sub_0801AF20(obj, 2);
    if (*kind == 0)
    {
        data->kind = 0;
        data->maxHp = 20;
        data->sprite2->gfx = data->sprite->gfx = gUnk_08246EAC;
    }
    else
    {
        data->kind = 1;
        data->maxHp = 12;
        data->sprite2->gfx = data->sprite->gfx = gUnk_08246ED4;
    }
    obj->maxHp = data->maxHp;
    obj->hp = data->maxHp;
    Sub_0801C194(obj);
    if (obj->dir == OBJ_DIR_LEFT)
        data->flip = 0;
    else
        data->flip = 1;
    data->sprite->priority = 3;
    data->sprite->y = -32;
    data->hit = FALSE;
    data->targetY = 32;
    data->child = NULL;
    pos = obj->pos;
    pos.y += 32;
    Sub_08012C08(&obj->hitRect, &pos, 8, 16);
    Sub_08012C08(&obj->attackRect, &pos, 8, 16);
    data->sprite2->priority = 3;
    data->sprite2->y = -32;
    data->hasSprite2 = TRUE;
    Sub_08027A44(obj);
}

void Sub_080272A4(struct RoomObj *obj)
{
    struct ShutterData *data = OBJ_DATA(ShutterData, obj);
    struct ObjVec player;
    s32 dist;
    u8 oldAnim;

    if (!(obj->flags & 4))
        Sub_080561A4(obj);
    Sub_080117BC(obj->room, &player);
    switch (obj->state)
    {
    case 0:
        dist = player.y - obj->pos.y;
        if (dist < 0)
            dist = -dist;
        if (dist < 80)
        {
            dist = player.x - obj->pos.x;
            if (dist < 0)
                dist = -dist;
            if (dist < 112)
                obj->state = 1;
        }
        break;
    case 1:
        Sub_08027B10(obj);
        obj->timer = 1;
        obj->state = 2;
        break;
    case 2:
        if (data->sprite->y == 0)
        {
            struct ShutterChildData *child;

            data->child = Sub_0801B2C4(obj, 225, (data->flip << 8) | data->kind, obj->pos.x, obj->pos.y);
            child = OBJ_DATA(ShutterChildData, data->child);
            child->parent = obj;
            child->sprite2 = NULL;
        }
        if (Sub_08027710(obj, data) == 1 && Sub_08027730(obj, data) == 1)
        {
            if (data->kind == 0)
                Sub_08010A64(2, 1, 4, 0);
            else
                Sub_08010A64(1, 1, 2, 0);
            Sub_08029E54(284);
            obj->state = 3;
        }
        break;
    case 4:
        if (data->hit == TRUE || --obj->timer == 0 || data->sprite->finished == 1)
            obj->state = 3;
        break;
    case 5:
        Sub_0801B0B4(obj->id);
        Sub_0801BE28(obj);
        Sub_0801B1C4(obj);
        return;
    case 3:
        break;
    }
    oldAnim = obj->anim;
    Sub_08027784(obj, data);
    if (oldAnim != obj->anim)
        SpriteAnim_Start(data->sprite, 0, 0);
    Sub_0801B09C(data->sprite, data->hit);
    data->sprite->flip = data->flip;
    SpriteAnim_Update(data->sprite, gUnk_08246F44[obj->anim]);
    data->sprite2->flip = data->flip;
    SpriteAnim_Update(data->sprite2, gUnk_08246F44[7]);
    data->hit = FALSE;
    Sub_08027484(obj);
    if (Sub_08027A90(data->sprite))
        data->sprite->hidden = FALSE;
    else
        data->sprite->hidden = TRUE;
    if (Sub_08027A90(data->sprite2))
        data->sprite2->hidden = FALSE;
    else
        data->sprite2->hidden = TRUE;
}

void Sub_08027484(struct RoomObj *obj)
{
    struct ShutterData *data = OBJ_DATA(ShutterData, obj);
    const struct AnimFrame *frames;

    if (data->kind == 0)
    {
        frames = gUnk_08246F44[obj->anim];
        if (frames[data->sprite->frame].flags & 1)
        {
            if (data->flip == 0)
                data->sprite->x = -6;
            else
                data->sprite->x = 6;
        }
        else
        {
            data->sprite->x = 0;
        }
    }
}

void Sub_080274D4(struct RoomObj *obj)
{
    struct ShutterData *data = OBJ_DATA(ShutterData, obj);
    struct ObjVec pos;

    pos.x = obj->pos.x;
    pos.y = obj->pos.y - 16;
    Sub_0800FA88(obj->room, &pos, 0);
    pos.x = obj->pos.x;
    pos.y = obj->pos.y;
    Sub_0800FA88(obj->room, &pos, 0);
    pos.x = obj->pos.x;
    pos.y = obj->pos.y + 16;
    Sub_0800FA88(obj->room, &pos, 0);
    Sub_0801B064(data->sprite);
    Sub_080561A4(obj);
    if (data->sprite2 != NULL)
        Sub_0801B064(data->sprite2);
}

void Sub_08027540(struct RoomObj *obj)
{
    struct ShutterData *data = OBJ_DATA(ShutterData, obj);

    data->spriteX = data->sprite->x;
    data->spriteY = data->sprite->y;
    Sub_0801BF48(&data->save, data->sprite);
    Sub_0801B064(data->sprite);
    if (data->sprite2 != NULL)
    {
        data->sprite2X = data->sprite2->x;
        data->sprite2Y = data->sprite2->y;
        Sub_0801B064(data->sprite2);
    }
}

void Sub_08027580(struct RoomObj *obj)
{
    struct ShutterData *data = OBJ_DATA(ShutterData, obj);

    data->sprite = Sub_0801AF20(obj, 2);
    if (data->kind == 0)
        data->sprite->gfx = gUnk_08246EAC;
    else
        data->sprite->gfx = gUnk_08246ED4;
    Sub_0801BF58(&data->save, data->sprite);
    SpriteAnim_ApplyFrame(data->sprite, gUnk_08246F44[obj->anim]);
    data->sprite->x = data->spriteX;
    data->sprite->y = data->spriteY;
    data->sprite->priority = 3;
    if (data->hasSprite2 == TRUE)
    {
        data->sprite2 = Sub_0801AF20(obj, 2);
        if (data->kind == 0)
            data->sprite2->gfx = gUnk_08246EAC;
        else
            data->sprite2->gfx = gUnk_08246ED4;
        data->sprite2->flip = data->flip;
        SpriteAnim_ApplyFrame(data->sprite2, gUnk_08246F44[7]);
        data->sprite2->priority = 3;
        data->sprite2->x = data->sprite2X;
        data->sprite2->y = data->sprite2Y;
    }
    Sub_08027A44(obj);
    Sub_08027A84(obj);
}

s32 Sub_08027650(struct RoomObj *obj, struct HitInfo *hitInfo)
{
    struct ShutterData *data = OBJ_DATA(ShutterData, obj);
    u32 gear;
    s32 result;
    s16 oldHp;

    data->hit = TRUE;
    data->hitInfo = *hitInfo;
    gear = Sub_080175B8(obj->room);
    if (gear <= 1)
        return 0;
    if (data->kind == 1)
    {
        if (gear == 2)
            data->flip = 1;
        else if (gear == 3)
            data->flip = 0;
    }
    oldHp = obj->hp;
    result = Sub_0801B4B4(obj, hitInfo, -2);
    Sub_0807DBF0(obj->room, oldHp, obj->hp, obj->maxHp);
    if (result == 2)
    {
        obj->state = 5;
        data->child->state = 5;
    }
    if (result == 1)
        Sub_08029E54(186);
    return result;
}

bool32 Sub_080276E8(struct RoomObj *obj)
{
    if (Sub_080175B8(obj->room) <= 1 || !Sub_08056294(obj, &obj->hitRect))
        return FALSE;
    return TRUE;
}

bool32 Sub_08027710(struct RoomObj *obj, struct ShutterData *data)
{
    data->sprite2->y += 4;
    if (data->sprite2->y > 0)
        return TRUE;
    return FALSE;
}

bool32 Sub_08027730(struct RoomObj *obj, struct ShutterData *data)
{
    obj->timer--;
    if (obj->timer % 4 == 0)
        Sub_08029E54(3);
    if (obj->timer == 0)
    {
        data->sprite->y += 4;
        if (data->sprite->y == data->targetY)
        {
            Sub_08027B10(obj);
            return TRUE;
        }
        obj->timer = 1;
    }
    return FALSE;
}

void Sub_08027784(struct RoomObj *obj, struct ShutterData *data)
{
    s16 unk0;
    s16 unk2;

    if (obj->state == 6)
    {
        obj->anim = 3;
    }
    else if (obj->state == 2)
    {
        obj->anim = 6;
    }
    else if (data->hit == TRUE)
    {
        if (obj->hp <= data->maxHp * 3 / 4)
        {
            if (obj->hp > data->maxHp / 2)
            {
                Sub_08027B54(obj);
                obj->anim = 1;
            }
            else
            {
                obj->anim = 2;
            }
        }
        else
        {
            obj->anim = 0;
        }
    }
    else if (obj->state != 4)
    {
        if (obj->hp != data->maxHp)
        {
            if (obj->hp > data->maxHp * 3 / 4)
            {
                obj->anim = 0;
            }
            else if (obj->hp > data->maxHp / 2)
            {
                obj->anim = 4;
                Sub_08029E54(108);
            }
            else
            {
                obj->anim = 5;
                Sub_08029E54(108);
            }
            Sub_0801BEE4(obj, &data->hitInfo, &unk0, &unk2);
            Sub_0807DBF0(obj->room, obj->hp, obj->maxHp, obj->maxHp);
            obj->hp = data->maxHp;
            obj->state = 4;
            obj->timer = 16;
        }
        else
        {
            obj->anim = 0;
        }
    }
}

void Sub_08027890(struct RoomObj *obj, u8 *kind)
{
    struct ShutterData *data = OBJ_DATA(ShutterData, obj);

    Sub_0801AED0(obj, 16);
    obj->anim = 0;
    obj->timer = 1;
    obj->state = 2;
    data->sprite = Sub_0801AF20(obj, 2);
    data->sprite2 = NULL;
    if (*kind == 0)
    {
        data->kind = 0;
        data->maxHp = 20;
        data->sprite->gfx = gUnk_08246EAC;
    }
    else
    {
        data->kind = 1;
        data->maxHp = 12;
        data->sprite->gfx = gUnk_08246ED4;
    }
    obj->maxHp = data->maxHp;
    obj->hp = data->maxHp;
    Sub_0801C194(obj);
    if (obj->dir == OBJ_DIR_LEFT)
        data->flip = 0;
    else
        data->flip = 1;
    data->sprite->priority = 3;
    data->sprite->y = -32;
    data->hit = FALSE;
    data->targetY = 0;
    Sub_08012C08(&obj->hitRect, &obj->pos, 8, 16);
    Sub_08012C08(&obj->attackRect, &obj->pos, 8, 16);
    data->hasSprite2 = FALSE;
    Sub_08027A44(obj);
}

void Sub_08027978(struct RoomObj *obj)
{
    struct ShutterData *data = OBJ_DATA(ShutterData, obj);
    u8 oldAnim;

    if (!(obj->flags & 4))
        Sub_080561A4(obj);
    switch (obj->state)
    {
    case 3:
        break;
    case 2:
        if (Sub_08027730(obj, data) == 1)
            obj->state = 3;
        break;
    case 4:
        if (data->hit == TRUE)
            obj->state = 3;
        else if (--obj->timer == 0 || data->sprite->finished == 1)
            obj->state = 3;
        break;
    case 5:
        Sub_0801B0B4(obj->id);
        Sub_0801BE28(obj);
        Sub_0801B1C4(obj);
        return;
    }
    oldAnim = obj->anim;
    Sub_08027784(obj, data);
    if (oldAnim != obj->anim)
        SpriteAnim_Start(data->sprite, 0, 0);
    Sub_0801B09C(data->sprite, data->hit);
    data->sprite->flip = data->flip;
    SpriteAnim_Update(data->sprite, gUnk_08246F44[obj->anim]);
    data->hit = FALSE;
    Sub_08027484(obj);
}

void Sub_08027A44(struct RoomObj *obj)
{
    struct ShutterData *data = OBJ_DATA(ShutterData, obj);
    s16 offset;

    if (data->flip == 0)
        offset = 3;
    else
        offset = -3;
    if (data->kind == 0)
    {
        data->sprite->originX += offset;
        if (data->hasSprite2 == TRUE)
            data->sprite2->originX += offset;
    }
}

void Sub_08027A84(struct RoomObj *obj)
{
    Sub_08027484(obj);
}

bool32 Sub_08027A90(struct ObjSprite *sprite)
{
    s16 x;
    s16 y;
    struct SpriteSpan span;

    Sprite_GetScreenPos(sprite, &x, &y);
    span.right = x;
    span.left = x - sprite->width * 2;
    span.bottom = y;
    span.top = y - sprite->height * 2;
    if (span.right >= 240 || span.left < 0 || span.bottom >= 160 || span.top < 0)
        return FALSE;
    return TRUE;
}

void Sub_08027B10(struct RoomObj *obj)
{
    struct ObjVec pos;

    pos.x = obj->pos.x;
    pos.y = obj->pos.y - 16;
    Sub_0800FA88(obj->room, &pos, 1);
    pos.y = obj->pos.y;
    Sub_0800FA88(obj->room, &pos, 1);
    pos.y = obj->pos.y + 16;
    Sub_0800FA88(obj->room, &pos, 1);
}

void Sub_08027B54(struct RoomObj *obj)
{
    struct ShutterData *data = OBJ_DATA(ShutterData, obj);
    s32 gear = Sub_080175B8(obj->room);
    s16 offset;

    if (data->kind == 0)
    {
        if (data->flip == 0 && gear == 2)
            offset = -6;
        else if (data->flip == 1 && gear == 3)
            offset = 6;
        else
            return;
        data->sprite->originX += offset;
        if (data->hasSprite2 == TRUE)
            data->sprite2->originX += offset;
        data->flip ^= 1;
    }
}

void Sub_08027BB4(struct RoomObj *obj, struct WalkerData *data)
{
    if (obj->dir == OBJ_DIR_LEFT)
        obj->velX = -0x20000;
    else
        obj->velX = 0x20000;
    obj->velY = 0;
}

void Sub_08027BDC(struct RoomObj *obj, struct WalkerData *data)
{
    s16 left;
    s16 right;

    if (obj->dir == OBJ_DIR_LEFT)
    {
        left = obj->pos.x - 96;
        right = obj->pos.x + 30;
    }
    else
    {
        left = obj->pos.x - 30;
        right = obj->pos.x + 96;
    }
    Sub_08012B84(&data->range, left, 0, right, 500);
}

void Sub_08027C30(struct RoomObj *obj)
{
    struct WalkerData *data = OBJ_DATA(WalkerData, obj);
    struct ObjVec player;

    obj->state = 0;
    obj->anim = 255;
    Sub_0801AED0(obj, 15);
    data->sprite = Sub_0801AF20(obj, 2);
    Sub_08012C08(&obj->hitRect, &obj->pos, 5, 15);
    Sub_08012C08(&obj->bodyRect, &obj->pos, 7, 6);
    Sub_08012C08(&obj->attackRect, &obj->pos, 12, 15);
    Sub_080117BC(obj->room, &player);
    if (player.x < obj->pos.x)
        obj->dir = 2;
    else
        obj->dir = 3;
    Sub_08027BDC(obj, data);
    obj->state = 1;
}

void Sub_08027CC8(struct RoomObj *obj)
{
    struct WalkerData *data = OBJ_DATA(WalkerData, obj);
    u8 oldAnim;

    if (Sub_0801BBE4(obj))
    {
        Sub_0801CC44(obj, data->hitState);
        Sub_08029E54(120);
        obj->state = 11;
    }
    if (obj->state != 9 && obj->state != 10 && obj->state != 11
     && obj->state != 7 && obj->state != 8
     && obj->hp > 0 && !Sub_0801C49C(obj))
    {
        Sub_0801CE04(obj);
        obj->state = 9;
    }
    if (gUnk_08246F64[obj->state].update(obj, data))
    {
        Sub_0801AEF0(obj, data->sprite);
        oldAnim = obj->anim;
        if (obj->dir == OBJ_DIR_LEFT)
            obj->anim = gUnk_08246F64[obj->state].animLeft;
        else
            obj->anim = gUnk_08246F64[obj->state].animRight;
        if (obj->anim != oldAnim)
            SpriteAnim_Start(data->sprite, 0, 0);
        SpriteAnimOffset_Update(data->sprite, gUnk_082487B4[obj->anim], 0);
        if (obj->state == 8)
            Sub_0801B09C(data->sprite, gUnk_08246F64[obj->state].paletteAnim);
    }
}

bool32 Sub_08027DC0(struct RoomObj *obj, struct WalkerData *data)
{
    struct ObjVec player;

    Sub_080117BC(obj->room, &player);
    if (player.x < obj->pos.x)
        obj->dir = 2;
    else
        obj->dir = 3;
    Sub_08027BDC(obj, data);
    obj->state = 1;
    return TRUE;
}

bool32 Sub_08027E08(struct RoomObj *obj, struct WalkerData *data)
{
    struct ObjRect sight;
    struct ObjRect player;

    if (obj->dir == OBJ_DIR_LEFT)
        Sub_08012B84(&sight, obj->pos.x - 128, obj->pos.y - 8, obj->pos.x, obj->pos.y + 8);
    else
        Sub_08012B84(&sight, obj->pos.x, obj->pos.y - 8, obj->pos.x + 128, obj->pos.y + 8);
    Sub_0802E57C(obj->room, &player);
    if (Sub_08012D78(&player, &sight) == 1)
    {
        obj->fallSpeed = -0x60000;
        obj->state = 2;
    }
    else
    {
        Sub_08027BB4(obj, data);
        if (!Sub_0801C340(obj))
        {
            Sub_0801C17C(obj);
            Sub_08027BDC(obj, data);
        }
        else if (Sub_0801C72C(obj, &data->range) == 1)
        {
            Sub_0801C17C(obj);
            Sub_08027BDC(obj, data);
        }
    }
    return TRUE;
}

bool32 Sub_08027ED8(struct RoomObj *obj)
{
    obj->velX = 0;
    obj->velY = 0;
    obj->state = 3;
    obj->timer = 20;
    return TRUE;
}

bool32 Sub_08027EF0(struct RoomObj *obj, struct WalkerData *data)
{
    s16 x;
    s16 y;
    struct RoomObj *shot;

    if (data->sprite->frame == 4 && data->sprite->frameTimer == 1)
    {
        if (obj->dir == OBJ_DIR_LEFT)
            x = obj->pos.x - 16;
        else
            x = obj->pos.x + 16;
        y = obj->pos.y + 7;
        shot = Sub_0801B2C4(obj, 94, 1, x, y);
        shot->dir = obj->dir;
        Sub_08029E54(277);
    }
    else if (data->sprite->finished == 1)
    {
        obj->timer = 45;
        obj->state = 4;
    }
    return TRUE;
}

bool32 Sub_08027F74(struct RoomObj *obj)
{
    if (--obj->timer == 0)
        obj->state = 1;
    return TRUE;
}

bool32 Sub_08027F94(struct RoomObj *obj)
{
    Sub_0801B0B4(obj->id);
    obj->timer = 1;
    obj->state = 6;
    return TRUE;
}

bool32 Sub_08027FB4(struct RoomObj *obj)
{
    if (--obj->timer == 0)
    {
        Sub_0801BE28(obj);
        Sub_0801B1C4(obj);
        return FALSE;
    }
    return TRUE;
}

bool32 Sub_08027FE0(struct RoomObj *obj)
{
    obj->timer = 30;
    obj->state = 8;
    Sub_08029E54(61);
    return TRUE;
}

bool32 Sub_08027FFC(struct RoomObj *obj)
{
    if (--obj->timer == 0)
        obj->state = 1;
    return TRUE;
}

bool32 Sub_0802801C(struct RoomObj *obj, struct WalkerData *data)
{
    obj->velX = 0;
    if (Sub_0801CE10(obj) == 1)
    {
        obj->state = 1;
        Sub_08027BDC(obj, data);
    }
    return TRUE;
}

void Sub_08028048(s32 *speed, s16 *accel)
{
    *speed += 0x8000;
    if (*speed > 0x60000)
        *speed = 0x60000;
}

bool32 Sub_08028064(struct RoomObj *obj, struct WalkerData *data)
{
    s32 landed;

    if (obj->dir == OBJ_DIR_LEFT)
        obj->velX = -0x8000;
    else
        obj->velX = 0x8000;
    Sub_08028048(&obj->fallSpeed, &obj->unk60);
    obj->velY = obj->fallSpeed;
    if (obj->velY < 0)
        landed = Sub_0801C7E4(obj, 0);
    else
        landed = Sub_0801CA54(obj, 0);
    if (landed == 1)
    {
        Sub_0801CE04(obj);
        obj->velX = 0;
        obj->velY = 0;
        obj->state = 1;
        Sub_08027BDC(obj, data);
    }
    return TRUE;
}

bool32 Sub_080280D4(struct RoomObj *obj, struct WalkerData *data)
{
    if (Sub_0801CAFC(obj, data->hitState) == 1)
        obj->state = 1;
    return TRUE;
}

void Sub_080280F4(struct RoomObj *obj)
{
    struct WalkerData *data = OBJ_DATA(WalkerData, obj);

    Sub_0801B064(data->sprite);
}

void Sub_08028104(struct RoomObj *obj)
{
    struct WalkerData *data = OBJ_DATA(WalkerData, obj);

    Sub_0801BF48(&data->save, data->sprite);
    Sub_0801B064(data->sprite);
}

void Sub_08028120(struct RoomObj *obj)
{
    struct WalkerData *data = OBJ_DATA(WalkerData, obj);

    data->sprite = Sub_0801AF20(obj, 2);
    Sub_0801BF58(&data->save, data->sprite);
    SpriteAnimOffset_ApplyFrame(data->sprite, gUnk_082487B4[obj->anim], 0);
    Sub_0801AEF0(obj, data->sprite);
}

bool32 Sub_08028164(struct RoomObj *obj, s32 a1)
{
    if (gUnk_08246F64[obj->state].paletteAnim == 1)
        return FALSE;
    Sub_0801C128(obj, a1, 0);
    return TRUE;
}

s32 Sub_08028198(struct RoomObj *obj, struct HitInfo *hitInfo)
{
    s32 result = Sub_0801B5D0(obj, hitInfo);

    if (result == 2)
        obj->state = 5;
    else if (result == 1)
        obj->state = 7;
    return result;
}

s32 Sub_080281C4(struct RoomObj *obj)
{
    s32 result = Sub_0801B670(obj);

    if (result == 2)
        obj->state = 5;
    else if (result == 1)
        obj->state = 7;
    return result;
}

void Sub_080281F0(struct RoomObj *obj, u16 *arg)
{
    struct ShielderData *data = OBJ_DATA(ShielderData, obj);

    Sub_0801AED0(obj, gUnk_08248808.bottom);
    if (*arg == 0)
        Sub_0801C194(obj);
    else if (*arg == 1)
        obj->dir = 3;
    else if (*arg == 2)
        obj->dir = 2;
    Sub_08012B84(&obj->hitRect,
                 obj->pos.x + gUnk_08248808.left, obj->pos.y + gUnk_08248808.top,
                 obj->pos.x + gUnk_08248808.right, obj->pos.y + gUnk_08248808.bottom);
    obj->attackRect = obj->bodyRect = obj->hitRect;
    obj->state = 0;
    obj->anim = 0;
    data->oddStep = FALSE;
    Sub_080288F8(obj, data);
    Sub_08028A74(obj, data);
    data->shield = Sub_0801B2C4(obj, 59, obj->hp, obj->home.x, obj->home.y);
    OBJ_DATA(ShieldData, data->shield)->owner = obj;
    Sub_080289D0(obj, data);
    Sub_08028B84(obj, data, FALSE);
    Sub_08028B2C(obj);
}

void Sub_080282E4(struct RoomObj *obj)
{
    struct ShielderData *data = OBJ_DATA(ShielderData, obj);
    struct ShieldData *shield = OBJ_DATA(ShieldData, data->shield);

    if (shield->gone)
    {
        Sub_0801BF10(obj->room, &obj->pos);
        Sub_0801B0B4(obj->id);
        Sub_0801BE28(obj);
        Sub_0801B1C4(obj);
        return;
    }
    if (shield->broken)
        return;
    if (obj->state != 2 && obj->hp > 0 && !Sub_0801C49C(obj))
    {
        Sub_0801CE04(obj);
        Sub_08028858(obj, 2);
    }
    else if (obj->state != 3 && obj->hp > 0 && data->cooldown == 0 && shield->struck)
    {
        Sub_08028858(obj, 3);
    }
    Sub_080289D0(obj, data);
    Sub_08028B84(obj, data, FALSE);
    if (data->cooldown != 0)
        data->cooldown--;
    data->pushed = FALSE;
    gUnk_08248810[obj->state](obj, data);
    Sub_08028B2C(obj);
    Sub_0801C010(obj, &data->flash);
}

void Sub_080283D0(struct RoomObj *obj)
{
    struct ShielderData *data = OBJ_DATA(ShielderData, obj);
    struct ShieldData *shield = OBJ_DATA(ShieldData, data->shield);
    struct RoomObj *shieldObj;

    Sub_080289A0(obj, data);
    shieldObj = data->shield;
    Sub_08012568(obj->id, shield->shield.hp);
    Sub_0801B1C4(shieldObj);
}

bool32 Sub_080283FC(struct RoomObj *obj, s32 a1)
{
    Sub_0801C128(obj, a1, 0);
    return TRUE;
}

s32 Sub_0802840C(struct RoomObj *obj, struct HitInfo *hitInfo)
{
    struct ShielderData *data = OBJ_DATA(ShielderData, obj);

    if (hitInfo->dir != obj->dir)
    {
        if (Sub_0801BFC0(obj, &data->flash, 0) == 1)
            Sub_08029E54(75);
        if (!data->staggered)
            Sub_08028858(obj, 6);
    }
    return 0;
}

s32 Sub_08028458(struct RoomObj *obj, struct ObjRect *rect)
{
    struct ShielderData *data = OBJ_DATA(ShielderData, obj);
    struct ObjVec pos;
    struct ObjRect armRect;
    struct ObjRect armRect2;
    s32 result = Sub_08012D78(&obj->bodyRect, rect);

    if (result == 0 && (obj->state == 5 || obj->state == 6))
    {
        Sub_08012BAC(&pos, data->sprites[2]->originX + data->sprites[2]->x, data->sprites[2]->originY + data->sprites[2]->y);
        Sub_08012B84(&armRect, pos.x - 16, pos.y - 7, pos.x + 16, pos.y + 7);
        result = Sub_08012D78(&armRect, rect);
        if (result == 0)
        {
            Sub_08012BAC(&pos, data->sprites[3]->originX + data->sprites[3]->x, data->sprites[3]->originY + data->sprites[3]->y);
            Sub_08012B84(&armRect2, pos.x - 16, pos.y - 7, pos.x + 16, pos.y + 7);
            result = Sub_08012D78(&armRect2, rect);
        }
    }
    return result;
}

void Sub_08028530(struct RoomObj *obj)
{
    struct ShielderData *data = OBJ_DATA(ShielderData, obj);
    s32 i;

    for (i = 0; i < 5; i++)
        Sub_0801BF48(&data->saves[i], data->sprites[i]);
    Sub_080289A0(obj, data);
}

void Sub_08028568(struct RoomObj *obj)
{
    struct ShielderData *data = OBJ_DATA(ShielderData, obj);
    s32 i;

    Sub_080288F8(obj, data);
    for (i = 0; i < 5; i++)
        Sub_0801BF58(&data->saves[i], data->sprites[i]);
    Sub_08028A74(obj, data);
    Sub_080289D0(obj, data);
    Sub_08028B84(obj, data, TRUE);
}

bool32 Sub_080285C0(struct RoomObj *obj, struct ShielderData *data)
{
    s32 level = Sub_080290A4(data->shield);
    s32 atEdge;

    if (obj->dir == OBJ_DIR_LEFT)
        obj->velX = -gUnk_082487FC[level];
    else
        obj->velX = gUnk_082487FC[level];
    atEdge = Sub_0801C72C(obj, NULL);
    if (data->sprites[0]->finished == 1)
    {
        data->oddStep ^= 1;
        data->turning = atEdge;
        Sub_08028B0C(obj, data, 2);
        Sub_08028858(obj, 1);
    }
    return TRUE;
}

bool32 Sub_08028648(struct RoomObj *obj, struct ShielderData *data)
{
    if (data->sprites[0]->finished == 1)
    {
        if (data->turning)
        {
            data->turning = FALSE;
            Sub_0801C17C(obj);
        }
        else if (obj->pos.x < obj->home.x - 48)
        {
            obj->dir = 3;
        }
        else if (obj->pos.x > obj->home.x + 48)
        {
            obj->dir = 2;
        }
        if (!data->oddStep)
            Sub_08028B0C(obj, data, 0);
        else
            Sub_08028B0C(obj, data, 1);
        Sub_08028858(obj, 0);
    }
    return TRUE;
}

bool32 Sub_080286CC(struct RoomObj *obj)
{
    if (Sub_0801CE10(obj) == 1)
        Sub_08028858(obj, 0);
    return TRUE;
}

bool32 Sub_080286E8(struct RoomObj *obj, struct ShielderData *data)
{
    struct ShieldData *shield = OBJ_DATA(ShieldData, data->shield);

    if (obj->step == 0)
    {
        Sub_08028B0C(obj, data, 4);
        obj->timer = 0;
        obj->step++;
    }
    else
    {
        obj->timer++;
        if (obj->timer == 45 || !shield->struck)
        {
            obj->timer = 0;
            data->cooldown = 1;
            Sub_08028858(obj, 4);
        }
    }
    return TRUE;
}

bool32 Sub_0802874C(struct RoomObj *obj, struct ShielderData *data)
{
    if (obj->step == 0)
    {
        Sub_08028B0C(obj, data, 5);
        Sub_08029E54(296);
        obj->step++;
    }
    else if (data->sprites[0]->finished == 1)
    {
        Sub_08028858(obj, 5);
    }
    data->cooldown = 3;
    return TRUE;
}

bool32 Sub_08028790(struct RoomObj *obj, struct ShielderData *data)
{
    switch (obj->step)
    {
    case 0:
        if (!data->staggered)
        {
            Sub_0801C17C(obj);
            if (obj->dir == OBJ_DIR_LEFT)
                obj->pos.x -= 8;
            else
                obj->pos.x += 8;
            obj->fixedX = obj->pos.x;
        }
        Sub_08028B0C(obj, data, 3);
        obj->step++;
        break;
    case 1:
        if (data->sprites[0]->finished == 1)
            Sub_08028858(obj, 0);
        break;
    }
    return TRUE;
}

bool32 Sub_08028804(struct RoomObj *obj, struct ShielderData *data)
{
    switch (obj->step)
    {
    case 0:
        obj->timer = 0;
        obj->step++;
        break;
    case 1:
        if (++obj->timer == 30)
        {
            obj->timer = 0;
            Sub_08028858(obj, 5);
        }
        break;
    }
    data->staggered = TRUE;
    return TRUE;
}

void Sub_08028858(struct RoomObj *obj, u32 state)
{
    struct ShielderData *data = OBJ_DATA(ShielderData, obj);

    obj->step = 0;
    obj->state = state;
    data->staggered = FALSE;
}

struct ObjSprite *Sub_08028878(struct RoomObj *obj, const void *anim)
{
    struct SpriteSpec spec = {7, 1, 5, 0};
    struct ObjSprite *sprite;

    spec.palette = Sub_0801C0E4(obj);
    sprite = Sprite_CreateWithAnim(&spec, obj->pos.x, obj->pos.y, 150);
    if (sprite == NULL)
    {
        Sub_0807E508();
        sprite = Sprite_CreateWithAnim(&spec, obj->pos.x, obj->pos.y, 150);
    }
    sprite->unk05 = 1;
    Sprite_AllocTiles(sprite, anim, 32, 412, 612);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

void Sub_080288F8(struct RoomObj *obj, struct ShielderData *data)
{
    s32 i;

    data->sprites[0] = Sub_08028878(obj, gUnk_0824892C);
    data->sprites[2] = Sub_08028878(obj, gUnk_082489B4);
    data->sprites[3] = Sub_08028878(obj, gUnk_082489B4);
    data->sprites[1] = Sub_0801AF20(obj, 2);
    data->sprites[4] = Sub_0801AF20(obj, 2);
    data->sprites[1]->gfx = gUnk_08248964;
    data->sprites[4]->gfx = gUnk_082489C4;
    for (i = 0; i < 5; i++)
        SpriteAnim_Start(data->sprites[i], 0, 0);
    data->sprites[1]->palette = Sub_08012810(44);
    data->marker = Sub_0801AF20(obj, 10);
    data->marker->gfx = gUnk_08248E3C;
    SpriteAnim_Start(data->marker, 0, 0);
    SpriteAnim_Update(data->marker, gUnk_08248E44);
}

void Sub_080289A0(struct RoomObj *obj, struct ShielderData *data)
{
    Sprite_Destroy(data->sprites[0]);
    Sprite_Destroy(data->sprites[2]);
    Sprite_Destroy(data->sprites[3]);
    Sub_0801B064(data->sprites[1]);
    Sub_0801B064(data->sprites[4]);
    Sub_0801B064(data->marker);
}

void Sub_080289D0(struct RoomObj *obj, struct ShielderData *data)
{
    s32 i;
    u8 hidden;

    Sub_08012B84(&obj->hitRect,
                 obj->pos.x + gUnk_08248808.left, obj->pos.y + gUnk_08248808.top,
                 obj->pos.x + gUnk_08248808.right, obj->pos.y + gUnk_08248808.bottom);
    obj->attackRect = obj->bodyRect = obj->hitRect;
    if (Sub_0800DDD4(obj->room, &obj->hitRect) == TRUE)
        hidden = FALSE;
    else
        hidden = TRUE;
    for (i = 0; i < 5; i++)
    {
        data->sprites[i]->originX = obj->pos.x;
        data->sprites[i]->originY = obj->pos.y;
        data->sprites[i]->hidden = hidden;
    }
    data->marker->originX = obj->pos.x;
    data->marker->originY = obj->pos.y - 44;
    hidden = TRUE;
    data->marker->hidden = hidden;
}

void Sub_08028A74(struct RoomObj *obj, struct ShielderData *data)
{
    data->sprites[0]->drawOrder = 123;
    data->sprites[1]->drawOrder = 124;
    data->sprites[2]->drawOrder = 121;
    data->sprites[3]->drawOrder = 126;
    data->sprites[4]->drawOrder = 125;
    data->marker->drawOrder = 120;
}

void Sub_08028A9C(struct RoomObj *obj, u32 priority)
{
    struct ShielderData *data = OBJ_DATA(ShielderData, obj);

    data->sprites[0]->priority = priority;
    data->sprites[1]->priority = priority;
    data->sprites[2]->priority = priority;
    data->sprites[3]->priority = priority;
    data->sprites[4]->priority = priority;
    data->marker->priority = priority;
    Sub_080290F0(data->shield, priority);
}

void Sub_08028B0C(struct RoomObj *obj, struct ShielderData *data, u32 anim)
{
    s32 i;

    obj->anim = anim;
    for (i = 0; i < 5; i++)
        SpriteAnim_Start(data->sprites[i], 0, 0);
}

void Sub_08028B2C(struct RoomObj *obj)
{
    struct ShielderData *data = OBJ_DATA(ShielderData, obj);
    struct RoomObj *shieldObj = data->shield;
    struct ShieldData *shield = OBJ_DATA(ShieldData, shieldObj);
    s32 offset;

    if (!shield->broken)
    {
        shieldObj->dir = obj->dir;
        Sub_080450C0(shieldObj, &shield->shield, 1);
        if (shieldObj->dir == OBJ_DIR_LEFT)
            offset = 37;
        else
            offset = -37;
        shieldObj->home.x = obj->pos.x + offset;
        shieldObj->home.y = obj->pos.y - 12;
        Sub_08044E8C(shieldObj, &shield->shield);
    }
}

void Sub_08028B84(struct RoomObj *obj, struct ShielderData *data, bool32 reset)
{
    const struct AnimFrame *anims[5];
    s32 i;
    s32 walking = 0;
    s32 delay = 0;
    s32 level;
    u8 flip;

    switch (obj->anim)
    {
    default:
    case 0:
        for (i = 0; i < 5; i++)
            anims[i] = gUnk_08248A7C[i];
        walking++;
        break;
    case 1:
        for (i = 0; i < 5; i++)
            anims[i] = gUnk_08248A04[i];
        walking++;
        break;
    case 2:
        if (!data->oddStep)
        {
            for (i = 0; i < 5; i++)
                anims[i] = gUnk_08248B6C[i];
        }
        else
        {
            for (i = 0; i < 5; i++)
                anims[i] = gUnk_08248AF4[i];
        }
        walking++;
        break;
    case 3:
        for (i = 0; i < 5; i++)
            anims[i] = gUnk_08248BE4[i];
        break;
    case 4:
        for (i = 0; i < 5; i++)
            anims[i] = gUnk_08248D74[i];
        break;
    case 5:
        for (i = 0; i < 5; i++)
            anims[i] = gUnk_08248DEC[i];
        break;
    }
    if (walking)
    {
        level = Sub_080290A4(data->shield);
        if (level == 0)
            delay = 0;
        else if (level == 1)
            delay = 1;
        else
            delay = 2;
    }
    flip = obj->dir != OBJ_DIR_LEFT;
    data->shieldOffsetY = 0;
    for (i = 0; i < 5; i++)
    {
        data->sprites[i]->flip = flip;
        if (!reset)
        {
            SpriteAnimOffset_UpdateAndApply(data->sprites[i], anims[i], 0);
            if (walking && data->sprites[i]->finished == 3)
                data->sprites[i]->frameTimer -= delay;
        }
        else
        {
            SpriteAnimOffset_ApplyFrame(data->sprites[i], anims[i], 0);
        }
        if (data->pushed)
        {
            data->sprites[i]->x += data->pushX;
            data->sprites[i]->y += data->pushX;
        }
    }
}

void Sub_08028D50(struct RoomObj *obj, u16 *arg)
{
    struct ShieldData *data = OBJ_DATA(ShieldData, obj);

    Sub_08029038(obj, data);
    SpriteAnim_Start(data->shield.sprite, 0, 0);
    SpriteAnim_Update(data->shield.sprite, gUnk_082C42F0);
    Sub_0804503C(obj, &data->shield, 0, 3, *arg, Sub_08012688(58), 8);
    Sub_08012C08(&obj->hitRect, &obj->pos, 8, 2);
    obj->bodyRect = obj->attackRect = obj->hitRect;
}

void Sub_08028DC0(struct RoomObj *obj)
{
    struct ShieldData *data = OBJ_DATA(ShieldData, obj);

    data->struck = FALSE;
    obj->prevPos = obj->pos;
    if (!(obj->flags & 4))
        Sub_080561A4(obj);
    switch (obj->state)
    {
    case 0:
        Sub_08029060(obj);
        Sub_08044E08(obj, &data->shield);
        break;
    case 1:
        obj->fixedX = obj->pos.x;
        obj->fixedY = obj->pos.y;
        Sub_0801CE04(obj);
        obj->state = 2;
        break;
    case 2:
        if (Sub_0801CE10(obj) == 1)
            obj->state = 3;
        break;
    default:
        if (++obj->timer == 20)
            data->gone = TRUE;
        break;
    }
    Sub_0801C010(obj, &data->flash);
    Sub_080290D0(obj, data);
    Sub_08012C08(&obj->hitRect, &obj->pos, 8, 2);
    obj->bodyRect = obj->attackRect = obj->hitRect;
}

void Sub_08028E90(struct RoomObj *obj)
{
    struct ShieldData *data = OBJ_DATA(ShieldData, obj);

    Sub_08044E64(&data->shield);
}

s32 Sub_08028E9C(void)
{
    return 0;
}

s32 Sub_08028EA0(struct RoomObj *obj, struct HitInfo *hitInfo)
{
    struct ShieldData *data = OBJ_DATA(ShieldData, obj);
    struct ShielderData *owner = OBJ_DATA(ShielderData, data->owner);
    s32 dir = hitInfo->dir;
    s32 side = Sub_080304C8(obj->room);
    s32 contact = Sub_080562A8(obj);
    s32 gear;
    s32 power;
    s32 strength;
    s32 left;
    s32 rating;

    if (obj->state != 0 || owner->cooldown != 0 || dir == 0 || dir == 1
     || data->owner->dir != side || contact == 0)
    {
        if (Sub_080561A4(obj) == 1)
        {
            Sub_080323AC(obj->room, 0, -5);
            Sub_08029E54(23);
        }
        Sub_0801BFC0(obj, &data->flash, 0);
        return 0;
    }
    gear = Player_GetDrillGear(obj->room);
    power = hitInfo->power;
    strength = 2;
    if (power == 1)
        strength = 3;
    rating = Sub_08045014(&data->shield, 1);
    if (Sub_08044FBC(&data->shield) == 100 && rating != strength)
    {
        if (contact == 2)
        {
            Sub_080323AC(obj->room, 0, -5);
            Sub_08029E54(23);
        }
        if (Sub_0801BFC0(obj, &data->flash, 0) == 1)
            Sub_08029E54(75);
        return 0;
    }
    Sub_08044E70(&data->shield, 3, gUnk_082C4310[gear], 2, strength);
    Sub_08044FD8(obj, &data->shield, gear, power, 1);
    left = Sub_08044FBC(&data->shield);
    if (left == 0)
    {
        Sub_0801BE08(data->owner);
        data->shield.hp = 0;
        obj->state = 1;
        data->broken = TRUE;
    }
    else
    {
        data->struck = TRUE;
    }
    Sub_08056294(obj, &obj->hitRect);
    Sub_0801BFC0(obj, &data->flash, 1);
    return 1;
}

void Sub_08029010(struct RoomObj *obj)
{
    struct ShieldData *data = OBJ_DATA(ShieldData, obj);

    Sub_08044E64(&data->shield);
}

void Sub_0802901C(struct RoomObj *obj)
{
    struct ShieldData *data = OBJ_DATA(ShieldData, obj);

    Sub_08029038(obj, data);
    Sub_08044E30(&data->shield);
}

void Sub_08029038(struct RoomObj *obj, struct ShieldData *data)
{
    data->shield.sprite = Sub_0801AF20(obj, 1);
    data->shield.sprite->gfx = gUnk_08248E4C;
    data->shield.sprite->drawOrder = 125;
    Sub_08029060(obj);
}

void Sub_08029060(struct RoomObj *obj)
{
    struct ShieldData *data = OBJ_DATA(ShieldData, obj);

    Sub_080450C0(obj, &data->shield, 1);
    if (obj->dir == OBJ_DIR_LEFT)
        data->shield.sprite->matrixNum = 0;
    else
        data->shield.sprite->matrixNum = 8;
}

s32 Sub_080290A4(struct RoomObj *obj)
{
    struct ShieldData *data = OBJ_DATA(ShieldData, obj);
    s32 hp = data->shield.hp;
    s32 maxHp = data->shield.maxHp;
    s32 third = maxHp / 3;
    s32 level;

    if (hp > third * 2)
        level = 0;
    else if (hp > third)
        level = 1;
    else
        level = 2;
    return level;
}

void Sub_080290D0(struct RoomObj *obj, struct ShieldData *data)
{
    struct ShielderData *owner = OBJ_DATA(ShielderData, data->owner);

    Sub_0801AEF0(obj, data->shield.sprite);
    data->shield.sprite->originY += owner->shieldOffsetY;
}

void Sub_080290F0(struct RoomObj *obj, u32 priority)
{
    struct ShieldData *data = OBJ_DATA(ShieldData, obj);

    data->shield.sprite->priority = priority;
}

s16 Sub_0802910C(struct RoomObj *obj, struct DropperData *data)
{
    return SinDeg((data->x - obj->pos.x) * 2) / 256 + data->y;
}

s32 Sub_08029140(struct RoomObj *obj)
{
    return Sub_08015EB8(obj->room->layer, 1) + 160;
}

s32 Sub_08029158(struct RoomObj *obj, struct DropperData *data)
{
    struct ObjRect player;
    struct ObjRect sight;
    u32 width;
    s16 bottom;

    if (data->kind == 0)
        width = 8;
    else
        width = 32;
    bottom = obj->pos.y + 80;
    Sub_0802E57C(obj->room, &player);
    Sub_08012B84(&sight, obj->pos.x - width / 2, obj->pos.y, obj->pos.x + width / 2, bottom);
    return Sub_08012D78(&player, &sight);
}

bool32 Sub_080291AC(struct RoomObj *obj, struct DropperData *data)
{
    data->range.top = obj->pos.y - 9;
    data->range.bottom = obj->pos.y + 96;
    data->range.left = obj->pos.x - 90;
    data->range.right = obj->hitRect.right + 1;
    return TRUE;
}

void Sub_080291CC(struct RoomObj *obj)
{
    struct DropperData *data;

    Sub_0801AED0(obj, 8);
    data = OBJ_DATA(DropperData, obj);
    data->anim = 0;
    data->mode = 0;
    data->sprite = Sub_0801AF20(obj, 2);
    Sub_08012C08(&obj->hitRect, &obj->pos, 8, 8);
    obj->bodyRect = obj->attackRect = obj->hitRect;
    data->x = obj->pos.x;
    data->y = obj->pos.y;
    Sub_080291AC(obj, data);
    data->kind = Mod(Random(), 2);
    data->dir = 2;
}

s32 Sub_08029230(struct RoomObj *obj, struct ObjRect *range)
{
    struct DropperData *data = OBJ_DATA(DropperData, obj);

    s16 delta = Sub_0802910C(obj, data) - obj->pos.y;
    s16 *velInt = &FIXED_INT(obj->velY);
    s32 frac = 0;

    *velInt = delta;
    FIXED_FRAC(obj->velY) = frac;
    return Sub_0801C56C(obj, range);
}

void Sub_08029260(struct RoomObj *obj)
{
    struct DropperData *data = OBJ_DATA(DropperData, obj);
    u8 oldAnim = data->anim;

    switch (data->mode)
    {
    case 0:
        if (data->dir == OBJ_DIR_LEFT)
            obj->velX = -0x10000;
        else
            obj->velX = 0x10000;
        obj->velY = 0;
        data->mode = 1;
        data->anim = 0;
        break;
    case 1:
        if (!Sub_0802A03C())
            Sub_08029E54(67);
        if (Sub_08029158(obj, data) == 1)
        {
            data->mode = 2;
            data->anim = 1;
        }
        else if (Sub_08029230(obj, &data->range) == 1)
        {
            if (data->dir == OBJ_DIR_LEFT)
            {
                data->dir = 3;
                data->mode = 0;
                data->anim = 0;
            }
            else
            {
                data->dir = 2;
                data->mode = 0;
                data->anim = 0;
            }
        }
        break;
    case 2:
        Sub_0802A0B0(67);
        data->mode = 3;
        data->anim = 1;
        obj->velX = 0;
        if (data->kind == 0)
            obj->velY = 0x40000;
        else
            obj->velY = 0x50000;
        data->floorY = Sub_08029140(obj);
        Sub_08029E54(110);
        break;
    case 3:
        if (obj->pos.y >= data->floorY)
        {
            obj->velX = 0;
            obj->velY = -0x10000;
            data->mode = 4;
            data->anim = 0;
        }
        else if (Sub_0801C56C(obj, NULL) == 1)
        {
            obj->velX = 0;
            obj->velY = -0x10000;
            data->mode = 9;
            data->anim = 1;
        }
        break;
    case 4:
        Sub_08029E54(67);
        obj->velX = 0;
        obj->velY = -0x10000;
        data->mode = 6;
        data->anim = 0;
        break;
    case 5:
        Sub_08029E54(67);
        obj->velX = 0;
        obj->velY = -0x40000;
        data->mode = 6;
        data->anim = 0;
        Sub_08029E54(120);
        break;
    case 6:
        if (obj->pos.y <= Sub_0802910C(obj, data) || Sub_0801C56C(obj, &data->range) == 1)
        {
            obj->velX = 0;
            obj->velY = 0;
            data->mode = 0;
            data->anim = 0;
        }
        break;
    case 7:
        data->timer = 30;
        obj->velX = 0;
        obj->velY = 0;
        data->mode = 8;
        data->anim = 2;
        Sub_08029E54(61);
        break;
    case 8:
        if (Sub_0801BBE4(obj))
        {
            data->timer = 0;
            data->mode = 5;
            data->anim = 0;
        }
        if (!(obj->flags & 2) && --data->timer == 0)
        {
            data->mode = 4;
            data->anim = 0;
            obj->unk68 = 0;
        }
        break;
    case 11:
        data->timer = 30;
        obj->velX = 0;
        obj->velY = 0;
        data->mode = 12;
        data->anim = 0;
        break;
    case 9:
        Sub_08029E54(63);
        data->timer = 60;
        obj->velX = 0;
        obj->velY = 0;
        data->mode = 10;
        data->anim = 1;
        break;
    case 10:
    case 12:
        if (--data->timer == 0)
        {
            data->mode = 4;
            data->anim = 0;
        }
        break;
    case 13:
        Sub_0801B0B4(obj->id);
        data->timer = 1;
        obj->velX = 0;
        obj->velY = 0;
        data->mode = 14;
        data->anim = 2;
        break;
    case 14:
        if (--data->timer == 0)
        {
            Sub_0801BE28(obj);
            Sub_0801B1C4(obj);
            return;
        }
        break;
    }
    Sub_0801AEF0(obj, data->sprite);
    if (data->anim != oldAnim)
        SpriteAnim_Start(data->sprite, 0, 0);
    if (data->dir == OBJ_DIR_LEFT)
        SpriteAnim_Update(data->sprite, gUnk_08248EA4[data->anim][0]);
    else
        SpriteAnim_Update(data->sprite, gUnk_08248EA4[data->anim][1]);
    if (data->anim == 2 || data->mode == 10)
        Sub_0801B09C(data->sprite, 1);
    else
        Sub_0801B09C(data->sprite, 0);
}

void Sub_08029538(struct RoomObj *obj)
{
    struct DropperData *data = OBJ_DATA(DropperData, obj);

    Sub_0801B064(data->sprite);
    Sub_0802A0B0(67);
}

void Sub_0802954C(struct RoomObj *obj)
{
    struct DropperData *data = OBJ_DATA(DropperData, obj);

    Sub_0801BF48(&data->save, data->sprite);
    Sub_0801B064(data->sprite);
    Sub_0802A0B0(67);
}

void Sub_0802956C(struct RoomObj *obj)
{
    struct DropperData *data = OBJ_DATA(DropperData, obj);

    data->sprite = Sub_0801AF20(obj, 2);
    Sub_0801BF58(&data->save, data->sprite);
    if (data->dir == OBJ_DIR_LEFT)
        SpriteAnim_ApplyFrame(data->sprite, gUnk_08248EA4[data->anim][0]);
    else
        SpriteAnim_ApplyFrame(data->sprite, gUnk_08248EA4[data->anim][1]);
    Sub_0801AEF0(obj, data->sprite);
}

bool32 Sub_080295C8(struct RoomObj *obj, s32 a1)
{
    struct DropperData *data = OBJ_DATA(DropperData, obj);

    if (data->mode == 7 || data->mode == 13 || data->mode == 8 || data->mode == 14)
        return FALSE;
    if (data->mode == 2 || data->mode == 3)
    {
        Sub_0801C128(obj, a1, 0);
        data->mode = 11;
    }
    else
    {
        Sub_0801C128(obj, a1, 0);
    }
    return TRUE;
}

s32 Sub_08029610(struct RoomObj *obj, struct HitInfo *hitInfo)
{
    struct DropperData *data = OBJ_DATA(DropperData, obj);
    s32 result = Sub_0801B5D0(obj, hitInfo);

    if (result == 2)
        data->mode = 13;
    else if (result == 1)
        data->mode = 7;
    return result;
}

s32 Sub_08029634(struct RoomObj *obj)
{
    struct DropperData *data = OBJ_DATA(DropperData, obj);
    s32 result = Sub_0801B670(obj);

    if (result == 2)
        data->mode = 13;
    else if (result == 1)
        data->mode = 7;
    return result;
}

void Sub_08029658(struct RoomObj *obj, struct HopperData *data)
{
    obj->unk60 = 0;
    obj->fallSpeed = 0;
    obj->velX = 0;
    obj->velY = 0;
}

void Sub_08029668(s32 *speed, s16 *accel)
{
    *speed += 0x10000;
    if (*speed > 0x60000)
        *speed = 0x60000;
}

void Sub_08029684(struct RoomObj *obj, struct HopperData *data)
{
    if (++data->hops > 3)
    {
        data->hops = 0;
        Sub_0801C17C(obj);
    }
}

void Sub_080296A4(struct RoomObj *obj)
{
    struct HopperData *data = OBJ_DATA(HopperData, obj);

    Sub_0801AED0(obj, 13);
    data->sprite = Sub_0801AF20(obj, 2);
    SpriteAnim_Start(data->sprite, 0, 0);
    obj->state = 0;
    obj->anim = 0;
    Sub_08012C08(&obj->hitRect, &obj->pos, 5, 13);
    Sub_08012C08(&obj->bodyRect, &obj->pos, 5, 13);
    Sub_08012C08(&obj->attackRect, &obj->pos, 5, 13);
    Sub_08029658(obj, data);
    data->hops = 0;
    Sub_0801C194(obj);
}

void Sub_08029714(struct RoomObj *obj)
{
    struct HopperData *data = OBJ_DATA(HopperData, obj);
    u8 oldAnim;

    if (Sub_0801BBE4(obj))
    {
        Sub_0801CC44(obj, &data->hitState);
        Sub_08029E54(120);
        obj->state = 9;
    }
    if (gUnk_082498E4[obj->state].canFall == TRUE && obj->hp > 0 && !Sub_0801C49C(obj))
    {
        Sub_08029658(obj, data);
        obj->state = 1;
    }
    if (gUnk_082498E4[obj->state].update(obj, data) != 1)
    {
        Sub_0801AEF0(obj, data->sprite);
        if (obj->dir == OBJ_DIR_LEFT)
            data->sprite->flip = 0;
        else
            data->sprite->flip = 1;
        oldAnim = obj->anim;
        // FAKEMATCH: volatile store forces the reload of obj->anim before the compare
        *(vu8 *)&obj->anim = gUnk_082498E4[obj->state].anim;
        if (obj->anim != oldAnim)
            SpriteAnim_Start(data->sprite, 0, 0);
        SpriteAnimOffset_Update(data->sprite, gUnk_08249A08[obj->anim], 0);
        Sub_0801B09C(data->sprite, gUnk_082498E4[obj->state].flash);
    }
}

void Sub_0802980C(struct RoomObj *obj)
{
    struct HopperData *data = OBJ_DATA(HopperData, obj);

    Sub_0801B064(data->sprite);
}

void Sub_08029818(struct RoomObj *obj)
{
    struct HopperData *data = OBJ_DATA(HopperData, obj);

    Sub_0801BF48(&data->save, data->sprite);
    Sub_0801B064(data->sprite);
}

void Sub_08029830(struct RoomObj *obj)
{
    struct HopperData *data = OBJ_DATA(HopperData, obj);

    data->sprite = Sub_0801AF20(obj, 2);
    Sub_0801BF58(&data->save, data->sprite);
    SpriteAnimOffset_ApplyFrame(data->sprite, gUnk_08249A08[obj->anim], 0);
    Sub_0801AEF0(obj, data->sprite);
}

bool32 Sub_08029870(struct RoomObj *obj, s32 a1)
{
    struct HopperData *data = OBJ_DATA(HopperData, obj);

    Sub_0801C128(obj, a1, 0);
    data->hops = 0;
    Sub_0801C17C(obj);
    return TRUE;
}

s32 Sub_08029890(struct RoomObj *obj, struct HitInfo *hitInfo)
{
    s32 result = Sub_0801B5D0(obj, hitInfo);

    if (result == 2)
        obj->state = 7;
    else if (result == 1)
        obj->state = 5;
    return result;
}

s32 Sub_080298BC(struct RoomObj *obj)
{
    s32 result = Sub_0801B670(obj);

    if (result == 2)
        obj->state = 7;
    else if (result == 1)
        obj->state = 5;
    return result;
}

s32 Sub_080298E8(struct RoomObj *obj)
{
    obj->fallSpeed = -0x60000;
    obj->unk60 = 0;
    obj->state = 2;
    return 0;
}

s32 Sub_08029904(struct RoomObj *obj, struct HopperData *data)
{
    if (data->sprite->finished == 1 && ++data->loops > 9)
    {
        data->loops = 0;
        obj->fallSpeed = -0x60000;
        obj->unk60 = 0;
        obj->state = 3;
        Sub_08029E54(10);
    }
    return 0;
}

s32 Sub_08029944(struct RoomObj *obj, struct HopperData *data)
{
    if (data->sprite->finished == 1)
    {
        obj->fallSpeed = -0x60000;
        obj->unk60 = 0;
        obj->state = 0;
    }
    return 0;
}

s32 Sub_08029970(struct RoomObj *obj, struct HopperData *data)
{
    obj->velY = 0;
    if (obj->dir == OBJ_DIR_LEFT)
        obj->velX = -0x20000;
    else
        obj->velX = 0x20000;
    if (Sub_0801C654(obj) == 1 && Sub_0801C340(obj) == 1)
    {
        data->hops = 0;
        Sub_0801C17C(obj);
    }
    Sub_08029668(&obj->fallSpeed, &obj->unk60);
    obj->velY = obj->fallSpeed;
    if (obj->velY < 0)
    {
        if (Sub_0801C88C(obj) == 1)
        {
            Sub_08029658(obj, data);
            Sub_08029684(obj, data);
            obj->state = 1;
        }
    }
    else if (Sub_0801C9B4(obj) == 1)
    {
        Sub_08029658(obj, data);
        Sub_08029684(obj, data);
        obj->state = 4;
    }
    return 0;
}

s32 Sub_08029A18(struct RoomObj *obj)
{
    Sub_0801B0B4(obj->id);
    obj->timer = 1;
    obj->state = 8;
    return 0;
}

s32 Sub_08029A38(struct RoomObj *obj)
{
    if (--obj->timer == 0)
    {
        Sub_0801BE28(obj);
        Sub_0801B1C4(obj);
    }
    return 1;
}

s32 Sub_08029A60(struct RoomObj *obj)
{
    obj->timer = 30;
    obj->state = 6;
    Sub_08029E54(61);
    return 0;
}

s32 Sub_08029A7C(struct RoomObj *obj)
{
    if (obj->timer != 0)
        obj->timer--;
    if (obj->timer == 0 && !(obj->flags & 2))
        obj->state = 0;
    return 0;
}

s32 Sub_08029AA8(struct RoomObj *obj, struct HopperData *data)
{
    obj->velX = 0;
    if (Sub_0801CE10(obj) == 1)
    {
        Sub_08029658(obj, data);
        obj->state = 0;
    }
    return 0;
}

s32 Sub_08029AD0(struct RoomObj *obj, struct HopperData *data)
{
    if (Sub_0801CAFC(obj, &data->hitState) == 1)
        obj->state = 0;
    return 0;
}

// Music and sound effect playback

void Sub_08029AF0(u8 muted)
{
    gUnk_03005440 = muted;
}

u8 Sub_08029AFC(void)
{
    return gUnk_03005440;
}

void Sub_08029B08(void)
{
    Sub_08029AF0(FALSE);
}

void Sub_08029B14(void)
{
    Sub_08029AF0(TRUE);
}

void Sub_08029B20(u16 song)
{
    u16 found;
    u32 i;

    for (i = 0; i < 4; i++)
    {
        if (gUnk_0824A444[i].song == song)
            break;
    }
    if (i == 4)
        i = 0;
    m4aMPlayStop(&gUnk_03006AD0);
    found = gUnk_0824A444[i].song;
    gUnk_030012A8 = gUnk_0824A444[i].delay;
    Sub_0802A210(found);
}

bool32 Sub_08029B70(u8 resume)
{
    if (gUnk_030012A8 != 0)
    {
        gUnk_030012A8--;
        return FALSE;
    }
    if (resume)
        m4aMPlayContinue(&gUnk_03006AD0);
    else
        Sub_0802A210(0);
    return TRUE;
}

void Sub_08029BA8(void)
{
    gUnk_030012A8 = 0;
}

void Sub_08029BB4(u16 song)
{
    Sub_0802A230(song);
}

void Sub_08029BC4(void)
{
    u32 i;

    for (i = 0; i < 4; i++)
        Sub_08029BB4(gUnk_0824A444[i].song);
}

void Sub_08029BE4(u16 song, u8 speed)
{
    if (gUnk_03005440)
        song = 0;
    m4aMPlayImmInit(&gUnk_03006AD0);
    m4aMPlayVolumeControl(&gUnk_03006AD0, 0xFFFF, 0);
    Sub_0802A230(song);
    m4aMPlayFadeIn(&gUnk_03006AD0, speed);
}

void Sub_08029C2C(u8 speed)
{
    m4aMPlayFadeOutTemporarily(&gUnk_03006AD0, speed);
}

void Sub_08029C44(u8 speed)
{
    m4aMPlayFadeOutTemporarily(&gUnk_03006B50, speed);
}

void Sub_08029C5C(u8 speed)
{
    m4aMPlayFadeOutTemporarily(&gUnk_03006AD0, speed);
    m4aMPlayFadeOutTemporarily(&gUnk_03006B10, speed);
    m4aMPlayFadeOutTemporarily(&gUnk_03006B50, speed);
    m4aMPlayFadeOutTemporarily(&gUnk_03006BE0, speed);
    m4aMPlayFadeOutTemporarily(&gUnk_03006B90, speed);
}

void Sub_08029CA8(u8 speed)
{
    m4aMPlayFadeOutTemporarily(&gUnk_03006B10, speed);
    m4aMPlayFadeOutTemporarily(&gUnk_03006B50, speed);
    m4aMPlayFadeOutTemporarily(&gUnk_03006BE0, speed);
    m4aMPlayFadeOutTemporarily(&gUnk_03006B90, speed);
}

bool32 Sub_08029CE8(void)
{
    if (!(gUnk_03006AD0.status & SONG_STATUS_PAUSED) && (gUnk_03006AD0.status & SONG_STATUS_TRACKS))
        return FALSE;
    return TRUE;
}

bool32 Sub_08029D10(void)
{
    if (!(gUnk_03006B50.status & SONG_STATUS_PAUSED) && (gUnk_03006B50.status & SONG_STATUS_TRACKS))
        return FALSE;
    return TRUE;
}

void Sub_08029D38(u8 speed)
{
    m4aMPlayFadeIn(&gUnk_03006AD0, speed);
}

void Sub_08029D50(u8 speed)
{
    m4aMPlayFadeIn(&gUnk_03006B50, speed);
}

void Sub_08029D68(u8 speed)
{
    m4aMPlayFadeIn(&gUnk_03006AD0, speed);
    m4aMPlayFadeIn(&gUnk_03006B10, speed);
    m4aMPlayFadeIn(&gUnk_03006B50, speed);
    m4aMPlayFadeIn(&gUnk_03006BE0, speed);
    m4aMPlayFadeIn(&gUnk_03006B90, speed);
}

void Sub_08029DB4(u8 speed)
{
    m4aMPlayFadeIn(&gUnk_03006B10, speed);
    m4aMPlayFadeIn(&gUnk_03006B50, speed);
    m4aMPlayFadeIn(&gUnk_03006BE0, speed);
    m4aMPlayFadeIn(&gUnk_03006B90, speed);
}

void Sub_08029DF4(u8 speed)
{
    GameState_Get();
    Sub_08076330();
    m4aMPlayFadeOut(&gUnk_03006AD0, speed);
}

bool32 Sub_08029E18(void)
{
    if (!(gUnk_03006AD0.status & SONG_STATUS_TRACKS))
        return TRUE;
    return FALSE;
}

void Sub_08029E34(u16 song)
{
    if (gUnk_03005440)
        song = 0;
    Sub_0802A210(song);
}

void Sub_08029E54(u16 song)
{
    if (Sub_080A2358() == 1)
    {
        GameState_Get();
        if (GameState_IsMenuOpen() == 1)
            return;
    }
    Sub_0802A210(song);
}

void Sub_08029E7C(u16 song, s8 pan)
{
    Sub_0802A210(song);
    m4aMPlayImmInit(&gUnk_03006B10);
    m4aMPlayImmInit(&gUnk_03006B50);
    m4aMPlayPanpotControl(&gUnk_03006B10, 0xFFFF, pan);
    m4aMPlayPanpotControl(&gUnk_03006B50, 0xFFFF, pan);
}

void Sub_08029ED0(u16 song, s8 pan)
{
    Sub_0802A210(song);
    m4aMPlayImmInit(&gUnk_03006B10);
    m4aMPlayPanpotControl(&gUnk_03006B10, 0xFFFF, pan);
}

void Sub_08029F04(u16 song, s8 pan)
{
    Sub_0802A210(song);
    m4aMPlayImmInit(&gUnk_03006B50);
    m4aMPlayPanpotControl(&gUnk_03006B50, 0xFFFF, pan);
}

void Sub_08029F38(s8 pan)
{
    m4aMPlayPanpotControl(&gUnk_03006B10, 0xFFFF, pan);
    m4aMPlayPanpotControl(&gUnk_03006B50, 0xFFFF, pan);
}

bool8 Sub_08029F68(void)
{
    if ((gUnk_03006B10.status & SONG_STATUS_PAUSED)
     && (gUnk_03006B50.status & SONG_STATUS_PAUSED)
     && (gUnk_03006BE0.status & SONG_STATUS_PAUSED))
        return FALSE;
    if (!(gUnk_03006B10.status & SONG_STATUS_TRACKS)
     && !(gUnk_03006B50.status & SONG_STATUS_TRACKS)
     && !(gUnk_03006BE0.status & SONG_STATUS_TRACKS))
        return FALSE;
    return TRUE;
}

bool8 Sub_08029FC4(void)
{
    if (!(gUnk_03006AD0.status & SONG_STATUS_PAUSED) && (gUnk_03006AD0.status & SONG_STATUS_TRACKS))
        return TRUE;
    return FALSE;
}

bool8 Sub_08029FEC(void)
{
    if (!(gUnk_03006B50.status & SONG_STATUS_PAUSED) && (gUnk_03006B50.status & SONG_STATUS_TRACKS))
        return TRUE;
    return FALSE;
}

bool8 Sub_0802A014(void)
{
    if (!(gUnk_03006BE0.status & SONG_STATUS_PAUSED) && (gUnk_03006BE0.status & SONG_STATUS_TRACKS))
        return TRUE;
    return FALSE;
}

bool8 Sub_0802A03C(void)
{
    if (!(gUnk_03006B90.status & SONG_STATUS_PAUSED) && (gUnk_03006B90.status & SONG_STATUS_TRACKS))
        return TRUE;
    return FALSE;
}

bool8 Sub_0802A064(void)
{
    if (!Sub_08029FC4() && !Sub_0802A03C() && !Sub_08029F68())
        return FALSE;
    return TRUE;
}

void Sub_0802A090(void)
{
    m4aMPlayStop(&gUnk_03006AD0);
}

void Sub_0802A0A0(void)
{
    m4aMPlayContinue(&gUnk_03006AD0);
}

void Sub_0802A0B0(u16 song)
{
    Sub_0802A230(song);
    switch (gSongTable[song].player)
    {
    case 1:
        if (gUnk_03006B10.songHeader == gSongTable[song].header)
            Sub_08029E54(187);
        break;
    case 2:
        if (gUnk_03006B50.songHeader == gSongTable[song].header)
            Sub_08029E54(188);
        break;
    case 3:
        if (gUnk_03006BE0.songHeader == gSongTable[song].header)
            Sub_08029E54(189);
        break;
    case 4:
        if (gUnk_03006B90.songHeader == gSongTable[song].header)
            Sub_08029E54(190);
        break;
    }
}

void Sub_0802A144(u16 tempo)
{
    m4aMPlayTempoControl(&gUnk_03006AD0, tempo);
}

void Sub_0802A15C(void)
{
    Sub_0802A090();
    Sub_08029E54(187);
    Sub_08029E54(188);
    Sub_08029E54(189);
    Sub_08029E54(190);
}

void Sub_0802A180(void)
{
    Sub_08029E54(187);
    Sub_08029E54(188);
    Sub_08029E54(189);
    Sub_08029E54(190);
}

void Sub_0802A1A0(u8 player, u16 volume)
{
    switch (player)
    {
    case 0:
        m4aMPlayVolumeControl(&gUnk_03006AD0, 0xFFFF, volume);
        break;
    case 1:
        m4aMPlayVolumeControl(&gUnk_03006B10, 0xFFFF, volume);
        break;
    case 2:
        m4aMPlayVolumeControl(&gUnk_03006B50, 0xFFFF, volume);
        break;
    case 3:
        m4aMPlayVolumeControl(&gUnk_03006BE0, 0xFFFF, volume);
        break;
    case 4:
        m4aMPlayVolumeControl(&gUnk_03006B90, 0xFFFF, volume);
        break;
    }
}

void Sub_0802A210(u16 song)
{
    gSoundMainDisabled = TRUE;
    m4aSongNumStart(song);
    gSoundMainDisabled = FALSE;
}

void Sub_0802A230(u16 song)
{
    gSoundMainDisabled = TRUE;
    m4aSongNumStop(song);
    gSoundMainDisabled = FALSE;
}

// Debris and shard effects

void Sub_0802A250(void)
{
    u16 tile;

    tile = Sub_080065D0(112, 4, 4);
    Dma_RequestCopy(gUnk_0824A480, Sprite_GetTileBase() + tile * 32, 128, 0);
    tile = Sub_080065D0(116, 32, 32);
    Dma_RequestCopy(gUnk_0824B700, Sprite_GetTileBase() + tile * 32, 1024, 0);
    Dma_RequestCopy(gUnk_0824BD80, Sprite_GetTileBase() + 0x2720, 384, 0);
}

void Sub_0802A2D0(void)
{
    u16 tile;

    tile = Sub_080065D0(180, 20, 20);
    Dma_RequestCopy(gUnk_0824BB00, Sprite_GetTileBase() + tile * 32, 640, 0);
}

void Sub_0802A304(void *arg, struct ObjVec *pos, s8 dir, s8 strength, u8 small)
{
    struct ObjVec corner;

    Sub_0800F7AC(&corner, pos->x, pos->y);
    if (small == TRUE)
    {
        Sub_0802A568(arg, corner.x + 8, corner.y + 8, dir, strength, small, 0);
        Sub_0802A568(arg, corner.x + 8, corner.y + 8, dir, strength, small, 0);
    }
    else
    {
        Sub_0802A568(arg, corner.x + 16, corner.y + 16, dir, strength, small, 0);
        Sub_0802A568(arg, corner.x + 16, corner.y + 16, dir, strength, small, 0);
        Sub_0802A568(arg, corner.x + 16, corner.y + 16, dir, strength, small, 2);
        Sub_0802A568(arg, corner.x + 16, corner.y + 16, dir, strength, small, 4);
        Sub_0802A568(arg, corner.x + 16, corner.y + 16, dir, strength, small, 6);
        Sub_0802A568(arg, corner.x + 16, corner.y + 16, dir, strength, small, 7);
        if (strength > 1)
        {
            Sub_0802A568(arg, corner.x + 16, corner.y + 16, dir, strength, small, 9);
            Sub_0802A568(arg, corner.x + 16, corner.y + 16, dir, strength, small, 10);
        }
    }
}

void Sub_0802A4D4(void)
{
    gUnk_02035894 = AllocZeroed(sizeof(struct DebrisPool));
    gUnk_02035894->priority = 1;
}

void Sub_0802A4F0(void)
{
    struct DebrisPool *pool = gUnk_02035894;
    s32 i;
    u32 zero;

    if (pool == NULL)
        return;
    for (i = 0; i < 24; i++)
    {
        if (pool->tasks[i] != NULL)
            Sub_0807E4B4(pool->tasks[i]);
    }
    Sub_080066B8(112, 4);
    Sub_080066B8(116, 32);
    zero = 0;
    CpuSet(&zero, gUnk_02035894, 0x05000000 | (sizeof(struct DebrisPool) / 4));
    Free(gUnk_02035894);
    gUnk_02035894 = NULL;
}

void Sub_0802A54C(void)
{
    Sub_080066B8(112, 4);
    Sub_080066B8(116, 32);
}

void Sub_0802A564(void)
{
}
