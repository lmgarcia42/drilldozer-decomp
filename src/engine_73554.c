#include "engine_73554.h"

#define ENEMY_TYPE_SHOT_TARGET    0xD0

#define BURST_TILE_COUNT          32

#define PALETTE_LEVEL_MAX         16

#define CPU_FILL_32(value, dest, size)                                                  \
{                                                                                       \
    vu32 tmp = (value);                                                                 \
    CpuSet((void *)&tmp, dest, CPU_SET_SRC_FIXED | CPU_SET_32BIT | ((size) / 4 & 0x1FFFFF)); \
}

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void *memset(void *dst, int value, unsigned long size);
extern bool32 Sub_08012D04(const struct MapRect *rect, s16 x, s16 y);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08019D3C(const void *colors, u32 offset, u32 size);
extern void Sub_08019D9C(u16 offset, u8 count, u8 level, u16 color);

// ---------------------------------------------------------------- Burst

// 0x08073554
struct SpriteObj *Sub_08073554(struct Enemy *enemy, u8 shapeSize)
{
    struct SpriteTemplate tpl = {7, 1, 5};
    struct SpriteObj *sprite;

    tpl.paletteNum = Sub_0801C0E4(enemy);
    tpl.shapeSize = shapeSize;
    sprite = (struct SpriteObj *)Sprite_CreateWithAnim(&tpl, enemy->pos.x, enemy->pos.y, 150);
    sprite->useCamera = 1;
    Sprite_AllocTiles((struct Sprite *)sprite, enemy->class->tiles, BURST_TILE_COUNT, 0x19C, 0x264);
    return sprite;
}

// 0x080735C0
void Sub_080735C0(struct SpriteObj *sprite)
{
    Sub_080066B8(sprite->tileNum, BURST_TILE_COUNT);
    CLEAR_SPRITE(sprite);
}

// 0x080735D8
void Sub_080735D8(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct EnemyBurst *burst = ENEMY_WORK(enemy, EnemyBurst);

    ENEMY_PHASE(enemy) = 0;
    enemy->direction = spawn->param;
    burst->sprite = Sub_08073554(enemy, 7);
    Sub_08012C08(&enemy->body, &enemy->pos, 16, 16);
    SpriteAnim_Start(burst->sprite, 0, 0);
    if (enemy->direction == 2)
        SpriteAnim_Update(burst->sprite, gUnk_083615C0[0]);
    else
        SpriteAnim_Update(burst->sprite, gUnk_083615C0[1]);
}

// 0x0807363C
void Sub_0807363C(struct Enemy *enemy)
{
    struct MapOffset pos = enemy->pos;
    struct EnemyBurst *burst = ENEMY_WORK(enemy, EnemyBurst);

    enemy->prevPos = pos;
    switch (ENEMY_PHASE(enemy))
    {
    case 0:
        Sub_08029E54(70);
        ENEMY_PHASE(enemy)++;
        // fall through
    case 1:
        if (enemy->direction == 2)
            pos.x += 32 - gUnk_08361584[burst->sprite->anim.index];
        else
            pos.x += gUnk_08361584[burst->sprite->anim.index] - 32;
        Sub_08012C08(&enemy->hitRect, &pos, (s16)gUnk_08361584[burst->sprite->anim.index], 16);
        if (burst->sprite->anim.event == ANIM_EVENT_END)
        {
            burst->sprite->hidden = 1;
            ENEMY_PHASE(enemy) = 2;
        }
        break;
    case 2:
        Sub_0801B0B4(enemy->index);
        Sub_0801B1C4(enemy);
        return;
    }
    Sub_0801AEF0(enemy, burst->sprite);
    if (enemy->direction == 2)
        SpriteAnim_Update(burst->sprite, gUnk_083615C0[0]);
    else
        SpriteAnim_Update(burst->sprite, gUnk_083615C0[1]);
}

// 0x08073740
void Sub_08073740(struct Enemy *enemy)
{
    Sub_080735C0(ENEMY_WORK(enemy, EnemyBurst)->sprite);
}

// 0x0807374C
u32 Sub_0807374C(struct Enemy *enemy, struct EnemyHit *hit)
{
    struct EnemyBurst *burst = ENEMY_WORK(enemy, EnemyBurst);

    if (Sub_0800B234(enemy->gs, 2))
        return FALSE;
    ENEMY_WORK(burst->owner, EnemyBurstOwner)->burstHit = 1;
    Sub_0801C128(enemy, hit, 0);
    enemy->state |= ENEMY_STATE_DEAD;
    return TRUE;
}

// 0x0807378C
void Sub_0807378C(struct Enemy *enemy)
{
    struct EnemyBurst *burst = ENEMY_WORK(enemy, EnemyBurst);

    Sub_0801BF48(&burst->savedAnim, burst->sprite);
    Sub_080735C0(burst->sprite);
}

// 0x080737A4
void Sub_080737A4(struct Enemy *enemy)
{
    struct EnemyBurst *burst = ENEMY_WORK(enemy, EnemyBurst);

    burst->sprite = Sub_08073554(enemy, 7);
    Sub_0801BF58(&burst->savedAnim, burst->sprite);
    if (enemy->direction == 2)
        SpriteAnim_ApplyFrame(burst->sprite, gUnk_083615C0[0]);
    else
        SpriteAnim_ApplyFrame(burst->sprite, gUnk_083615C0[1]);
    Sub_0801AEF0(enemy, burst->sprite);
}

// ---------------------------------------------------------------- Room modules

// 0x080737F8
bool32 Sub_080737F8(struct GameState *gs)
{
    u32 i;

    for (i = 0; i < ROOM_MODULE_COUNT; i++)
        gUnk_083627F8[i]->funcs[0](gs);
    return TRUE;
}

// 0x0807381C
bool32 Sub_0807381C(struct GameState *gs)
{
    u32 i;

    for (i = 0; i < ROOM_MODULE_COUNT; i++)
        gUnk_083627F8[i]->funcs[1](gs);
    return TRUE;
}

// 0x08073840
bool32 Sub_08073840(struct GameState *gs)
{
    u32 i;

    for (i = 0; i < ROOM_MODULE_COUNT; i++)
        gUnk_083627F8[i]->funcs[2](gs);
    return TRUE;
}

// 0x08073864
bool32 Sub_08073864(struct GameState *gs)
{
    u32 i;

    for (i = 0; i < ROOM_MODULE_COUNT; i++)
        gUnk_083627F8[i]->funcs[3](gs);
    return TRUE;
}

// 0x08073888
bool32 Sub_08073888(struct GameState *gs)
{
    u32 i;

    for (i = 0; i < ROOM_MODULE_COUNT; i++)
        gUnk_083627F8[i]->funcs[4](gs);
    return TRUE;
}

// 0x080738AC
bool32 Sub_080738AC(struct GameState *gs)
{
    u32 i;

    for (i = 0; i < ROOM_MODULE_COUNT; i++)
        gUnk_083627F8[i]->funcs[5](gs);
    return TRUE;
}

// 0x080738D0
void Sub_080738D0(struct GameState *gs)
{
}

// 0x080738D4
void Sub_080738D4(struct GameState *gs)
{
}

// 0x080738D8
void Sub_080738D8(struct GameState *gs)
{
}

// 0x080738DC
void Sub_080738DC(struct GameState *gs)
{
}

// 0x080738E0
void Sub_080738E0(struct GameState *gs)
{
}

// 0x080738E4
void Sub_080738E4(struct GameState *gs)
{
}

// 0x080738E8 (loads the common object graphics)
void Sub_080738E8(struct GameState *gs)
{
    Dma_RequestCopy(gUnk_08362BD0, OBJ_TILE_ADDR(0xE8), 0xA0, 0);
    Dma_RequestCopy(gUnk_08362850, OBJ_TILE_ADDR(0xED), 0x380, 0);
    Sub_08018E94(gUnk_08362C70, 0x130, 0x40);
    Sub_08018E94(gUnk_08362CB0, 0x1D0, 0x20);
}

// 0x0807394C
void Sub_0807394C(s8 index, s32 offset)
{
    if (index < 0)
        Sub_08018E94(gUnk_08362C70, offset, 0x40);
    else
        Sub_08018E94(&gUnk_08362C70[index * 16], offset, 0x20);
}

// ---------------------------------------------------------------- Palette animations

// 0x08073984
void Sub_08073984(struct GameState *gs)
{
    struct PaletteAnimState *state = &gUnk_02036080;
    const struct PaletteAnim *anims;
    s32 i;

    memset(state, 0, sizeof(*state));
    state->gs = gs;
    anims = (const struct PaletteAnim *)MapTable_GetUnk14(GameState_GetMap(gs));
    if (anims != NULL)
    {
        for (i = 0; anims[i].colors != NULL; i++)
        {
            if (anims[i].group == 0)
                Sub_08073D4C(&state->slots[i], &anims[i]);
        }
    }
    state->task = Task_Create((TaskFunc)Sub_08073AFC, state, 0x5808);
}

// 0x080739EC
void Sub_080739EC(struct GameState *gs)
{
    if (gUnk_02036080.task != NULL)
    {
        Task_Destroy(gUnk_02036080.task);
        gUnk_02036080.task = NULL;
    }
}

// 0x08073A08
void Sub_08073A08(struct GameState *gs)
{
    Task_Destroy(gUnk_02036080.task);
}

// 0x08073A1C
void Sub_08073A1C(struct GameState *gs)
{
    struct PaletteAnimState *state = &gUnk_02036080;
    struct PaletteAnimSlot *slot;
    const struct PaletteAnim *anim;
    u16 level;
    s32 offset;
    s32 frame;
    s32 count;
    s32 i;
    s32 j;

    state->task = Task_Create((TaskFunc)Sub_08073AFC, state, 0x5808);
    for (i = 0; i < PALETTE_ANIM_SLOT_COUNT; i++)
    {
        slot = &state->slots[i];
        anim = slot->anim;
        if (anim == NULL)
            break;
        level = slot->level;
        if (anim->frameCount == 0)
        {
            offset = anim->offset;
            if (!anim->singleColor)
            {
                for (j = 0; j < anim->count; j++)
                    Sub_08019D9C(offset + j, 1, level >> 8, anim->colors[j]);
            }
            else
            {
                Sub_08019D9C(offset, anim->count, level >> 8, anim->colors[0]);
            }
        }
        else
        {
            frame = slot->frame;
            count = anim->count;
            frame *= 2;
            Sub_08019D3C(&anim->colors[count * frame], anim->offset, count * 2);
        }
    }
}

// 0x08073AFC
void Sub_08073AFC(struct Task *task, struct PaletteAnimState *state)
{
    struct PaletteAnimSlot *slot;
    const struct PaletteAnim *anim;
    s32 level;
    u16 oldLevel;
    s32 offset;
    s32 frame;
    s32 count;
    s32 index;
    s32 done;
    s32 i;
    s32 j;

    if (GameState_AreTasksStopped(state->gs) == TRUE)
        return;
    if (Sub_0800B234(state->gs, 4) == TRUE)
        return;
    for (i = 0; i < PALETTE_ANIM_SLOT_COUNT; i++)
    {
        slot = &state->slots[i];
        anim = slot->anim;
        if (anim == NULL)
            break;
        level = slot->level;
        oldLevel = level;
        done = FALSE;
        if (anim->frameCount == 0)
        {
            if (!slot->reverse)
            {
                level += slot->speed;
                if (level >> 8 > PALETTE_LEVEL_MAX)
                {
                    level = 0x10FF;
                    done = TRUE;
                }
            }
            else
            {
                level -= slot->speed;
                if (level < 0)
                {
                    level = 0xFF;
                    done = TRUE;
                }
            }
            slot->level = level;
            if ((level & 0xFF00) != (oldLevel & 0xFF00))
            {
                offset = anim->offset;
                if (!anim->singleColor)
                {
                    for (j = 0; j < anim->count; j++)
                        Sub_08019D9C(offset + j, 1, level >> 8, anim->colors[j]);
                }
                else
                {
                    Sub_08019D9C(offset, anim->count, level >> 8, anim->colors[0]);
                }
            }
            if (done)
            {
                if (!anim->pingPong)
                    slot->level = 0;
                else
                    slot->reverse ^= 1;
            }
        }
        else if (slot->timer < anim->duration)
        {
            slot->timer++;
        }
        else
        {
            slot->timer = 0;
            frame = slot->frame;
            if (!slot->reverse)
            {
                frame++;
                if (frame == anim->frameCount - 1)
                    done = TRUE;
            }
            else
            {
                frame--;
                if (frame == 0)
                    done = TRUE;
            }
            slot->frame = frame;
            count = anim->count;
            index = frame * 2;
            Sub_08019D3C(&anim->colors[count * index], anim->offset, count * 2);
            if (done)
            {
                if (!anim->pingPong)
                    slot->frame = 0;
                else
                    slot->reverse ^= 1;
            }
        }
    }
}

// 0x08073CB8 (starts the animations of a group)
bool32 Sub_08073CB8(struct GameState *gs, s32 group)
{
    struct PaletteAnimState *state;
    const struct PaletteAnim *anims;
    s32 slot;
    s32 i;

    if (group == 0)
        return FALSE;
    state = &gUnk_02036080;
    anims = (const struct PaletteAnim *)MapTable_GetUnk14(GameState_GetMap(gs));
    if (anims == NULL)
        return FALSE;
    for (i = 0; ; i++)
    {
        if (anims[i].colors == NULL)
            return TRUE;
        if (anims[i].group == group)
        {
            slot = Sub_08073D28(state);
            if (slot == -1)
                return FALSE;
            Sub_08073D4C(&state->slots[slot], &anims[i]);
        }
    }
}

// 0x08073D28 (finds a free slot)
s32 Sub_08073D28(struct PaletteAnimState *state)
{
    s32 i;

    for (i = 0; i < PALETTE_ANIM_SLOT_COUNT; i++)
    {
        if (state->slots[i].anim == NULL)
            return i;
    }
    return -1;
}

// 0x08073D4C
void Sub_08073D4C(struct PaletteAnimSlot *slot, const struct PaletteAnim *anim)
{
    slot->anim = anim;
    if (anim->frameCount == 0)
        slot->speed = 0x1000 / anim->duration;
}

// 0x08073D78 (is a group running)
bool32 Sub_08073D78(struct GameState *gs, s32 group)
{
    struct PaletteAnimState *state = &gUnk_02036080;
    s32 i;

    for (i = 0; i < PALETTE_ANIM_SLOT_COUNT; i++)
    {
        if (state->slots[i].anim != NULL && state->slots[i].anim->group == group)
            return TRUE;
    }
    return FALSE;
}

// 0x08073DAC
bool32 Sub_08073DAC(struct GameState *gs, s32 group)
{
    if (!Sub_08073D78(gs, group))
        return Sub_08073CB8(gs, group);
    return FALSE;
}

// ---------------------------------------------------------------- Button prompt

// 0x08073DCC
void Sub_08073DCC(struct GameState *gs)
{
    CPU_FILL_32(0, &gUnk_020360F4, sizeof(gUnk_020360F4));
    gUnk_020360F4.enabled = TRUE;
}

// 0x08073DF8
void Sub_08073DF8(u32 pressed)
{
    gUnk_020360F4.pressed = pressed;
    if (!gUnk_020360F4.shown)
        Sub_08073F14();
    gUnk_020360F4.shown = FALSE;
}

// 0x08073E20
bool32 Sub_08073E20(struct GameState *gs, s32 keys, PromptFunc callback, void *arg)
{
    if (!gUnk_020360F4.enabled || gUnk_020360F4.callback != NULL || !Sub_08048938(gs))
        return FALSE;
    gUnk_020360F4.callback = callback;
    gUnk_020360F4.arg = arg;
    gUnk_020360F4.keys = keys;
    return TRUE;
}

// 0x08073E68
bool32 Sub_08073E68(void)
{
    PromptFunc callback = gUnk_020360F4.callback;

    if (callback == NULL || !gUnk_020360F4.enabled || !(gUnk_020360F4.pressed & gUnk_020360F4.keys))
    {
        gUnk_020360F4.callback = NULL;
        return FALSE;
    }
    callback(gUnk_020360F4.arg);
    gUnk_020360F4.callback = NULL;
    gUnk_020360F4.arg = NULL;
    gUnk_020360F4.keys = 0;
    Sub_08073F14();
    return TRUE;
}

// 0x08073EB0
void Sub_08073EB0(s32 enabled)
{
    gUnk_020360F4.enabled = enabled;
    if (!enabled)
        Sub_08073F14();
}

// 0x08073ED8
u32 Sub_08073ED8(void)
{
    return gUnk_020360F4.enabled;
}

// 0x08073EE8
bool32 Sub_08073EE8(s32 kind)
{
    if (!Sub_08073ED8())
        return FALSE;
    Sub_08044B88(kind);
    gUnk_020360F4.shown = TRUE;
    return TRUE;
}

// 0x08073F14
void Sub_08073F14(void)
{
    gUnk_020360F4.shown = FALSE;
    Sub_08044BBC();
}

// 0x08073F30
bool32 Sub_08073F30(struct GameState *gs, s32 keys, s32 kind, PromptFunc callback, void *arg)
{
    Sub_08073EE8(kind);
    return Sub_08073E20(gs, keys, callback, arg);
}

// 0x08073F5C
bool32 Sub_08073F5C(struct GameState *gs, const struct MapOffset *pos)
{
    struct MapRect rect;

    Sub_0802E57C(gs, &rect);
    return Sub_08012D04(&rect, pos->x, pos->y);
}

// ---------------------------------------------------------------- Shot

// 0x08073F80
bool32 Sub_08073F80(struct Enemy *enemy, struct EnemyShot *shot)
{
    s32 searchPos = 0;
    struct Enemy *other;

    while ((other = Sub_0801BC98(&searchPos, &enemy->body)) != NULL)
    {
        if (other->typeId == ENEMY_TYPE_SHOT_TARGET)
        {
            Sub_0801BBB0(other, 1, 255, -1);
            ENEMY_PHASE(enemy) = 2;
        }
    }
    return TRUE;
}

// 0x08073FC4
bool32 Sub_08073FC4(struct Enemy *enemy, struct EnemyShot *shot)
{
    SpriteAnim_Start(shot->sprite, 0, 0);
    ENEMY_PHASE(enemy) = 1;
    return TRUE;
}

// 0x08073FE0
bool32 Sub_08073FE0(struct Enemy *enemy, struct EnemyShot *shot)
{
    switch (shot->kind)
    {
    case SHOT_STILL:
        break;
    case SHOT_UP:
    case SHOT_DOWN:
        if (Sub_0801C7E4(enemy, &shot->range))
        {
            Sub_0801C17C(enemy);
            Sub_080740F8(enemy, shot);
            Sub_0807407C(enemy, shot);
        }
        break;
    case SHOT_LEFT:
    case SHOT_RIGHT:
        if (Sub_0801C56C(enemy, &shot->range))
        {
            Sub_0801C17C(enemy);
            Sub_080740F8(enemy, shot);
            Sub_0807407C(enemy, shot);
        }
        break;
    }
    return TRUE;
}

// 0x08074064
bool32 Sub_08074064(struct Enemy *enemy, struct EnemyShot *shot)
{
    Sub_0801BE28(enemy);
    Sub_0801B1C4(enemy);
    return FALSE;
}

// 0x0807407C
void Sub_0807407C(struct Enemy *enemy, struct EnemyShot *shot)
{
    switch (shot->kind)
    {
    case SHOT_STILL:
    default:
        enemy->speed.x.fixed = 0;
        enemy->speed.y.fixed = 0;
        break;
    case SHOT_UP:
    case SHOT_DOWN:
        if (enemy->direction == 0)
            enemy->speed.y.fixed = -0x10000;
        else
            enemy->speed.y.fixed = 0x10000;
        enemy->speed.x.fixed = 0;
        break;
    case SHOT_LEFT:
    case SHOT_RIGHT:
        if (enemy->direction == 2)
            enemy->speed.x.fixed = -0x10000;
        else
            enemy->speed.x.fixed = 0x10000;
        enemy->speed.y.fixed = 0;
        break;
    }
}

// 0x080740F8
void Sub_080740F8(struct Enemy *enemy, struct EnemyShot *shot)
{
    struct MapOffset pos = enemy->pos;
    s16 left;
    s16 top;
    s16 right;
    s16 bottom;

    switch (shot->kind)
    {
    case SHOT_STILL:
    default:
        right = 0;
        left = 0;
        bottom = 0;
        top = 0;
        break;
    case SHOT_UP:
    case SHOT_DOWN:
        if (enemy->direction == 0)
        {
            top = pos.y - 96;
            bottom = pos.y + 16;
        }
        else
        {
            top = pos.y - 16;
            bottom = pos.y + 96;
        }
        left = 0;
        right = 0x200;
        break;
    case SHOT_LEFT:
    case SHOT_RIGHT:
        if (enemy->direction == 2)
        {
            left = pos.x - 96;
            right = pos.x + 16;
        }
        else
        {
            left = pos.x - 16;
            right = pos.x + 96;
        }
        top = 0;
        bottom = 0x200;
        break;
    }
    Sub_08012B84(&shot->range, left, top, right, bottom);
}

// 0x080741C0
void Sub_080741C0(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct EnemyShot *shot = ENEMY_WORK(enemy, EnemyShot);

    ENEMY_TIMER(enemy) = 0;
    ENEMY_PHASE(enemy) = 0;
    ENEMY_ANIM(enemy) = 0xFF;
    shot->kind = spawn->param;
    Sub_0801AED0(enemy, 7);
    Sub_08012C08(&enemy->body, &enemy->pos, 7, 7);
    Sub_08012C08(&enemy->hitRect, &enemy->pos, 4, 4);
    Sub_08012C08(&enemy->drillRect, &enemy->pos, 4, 4);
    shot->sprite = Sub_0801AF20(enemy, 1);
    enemy->direction = gUnk_08362FE0[shot->kind];
    Sub_080740F8(enemy, shot);
    Sub_0807407C(enemy, shot);
}

// 0x08074248
void Sub_08074248(struct Enemy *enemy)
{
    struct EnemyShot *shot = ENEMY_WORK(enemy, EnemyShot);

    if (gUnk_08362FD4[ENEMY_PHASE(enemy)](enemy, shot))
    {
        Sub_08073F80(enemy, shot);
        Sub_0801AEF0(enemy, shot->sprite);
        SpriteAnim_Update(shot->sprite, gUnk_08363078[0]);
    }
}

// 0x08074290
void Sub_08074290(struct Enemy *enemy)
{
    Sub_0801B064(ENEMY_WORK(enemy, EnemyShot)->sprite);
}

// 0x0807429C
u32 Sub_0807429C(struct Enemy *enemy, struct EnemyHit *hit)
{
    Sub_0801C128(enemy, hit, 0);
    ENEMY_PHASE(enemy) = 2;
    return TRUE;
}

// 0x080742B4
u32 Sub_080742B4(struct Enemy *enemy, struct DrillHit *hit)
{
    if (!GameState_IsInvincible(enemy->gs))
    {
        Sub_08048450(enemy->gs, -Sub_0801C084(enemy, 0), &enemy->body, 0);
        ENEMY_PHASE(enemy) = 2;
    }
    return TRUE;
}

// 0x080742EC
u32 Sub_080742EC(struct Enemy *enemy)
{
    return FALSE;
}

// 0x080742F0
void Sub_080742F0(struct Enemy *enemy)
{
    struct EnemyShot *shot = ENEMY_WORK(enemy, EnemyShot);

    Sub_0801BF48(&shot->savedAnim, shot->sprite);
    Sub_0801B064(shot->sprite);
}

// 0x08074308
void Sub_08074308(struct Enemy *enemy)
{
    struct EnemyShot *shot = ENEMY_WORK(enemy, EnemyShot);

    shot->sprite = Sub_0801AF20(enemy, 1);
    Sub_0801BF58(&shot->savedAnim, shot->sprite);
    SpriteAnim_ApplyFrame(shot->sprite, gUnk_08363078[0]);
}
