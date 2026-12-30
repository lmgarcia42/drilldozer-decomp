#include "engine_38678.h"
#include "map_table_tilemap.h"
#include "math_rng.h"
#include "dma_heap.h"

#define SOUND_SHUTTER_OPEN   29
#define SOUND_DOOR_LAND      46
#define SOUND_WALK           58
#define SOUND_DRILL_DRIVE    207
#define SOUND_DRILL_SWIM     208
#define SOUND_DRILL_FLY      209
#define SOUND_DRILL_START    259
#define SOUND_SHUTTER_CLOSED 284

#define CPU_SET_FILL  0x01000000
#define CpuFill16(value, dest, size)                                               \
{                                                                                  \
    vu16 tmp = (value);                                                            \
    CpuSet((void *)&tmp, dest, CPU_SET_FILL | ((size) / 2));                       \
}

extern void CpuSet(const void *src, void *dst, u32 control);
extern void *memset(void *s, s32 c, u32 n);
extern s32 Sub_0800D79C(struct GameState *gs, u32 slot, u32 field);
extern bool32 Sub_0800B234(struct GameState *gs, u32 mask);
extern u32 Sub_0800C1E8(struct GameState *gs);
extern u32 Sub_0800CFA0(struct GameState *gs, s16 x, s16 y);                        // Solid block
extern bool8 Sub_0800DDD4(struct GameState *gs, const struct MapRect *rect);
extern void Sub_0800E014(struct GameState *gs, struct MapRect *out);
extern void Sub_0800E17C(s16 dx, s16 dy);
extern void Sub_0800E1DC(struct GameState *gs);
extern void Sub_0800F7AC(struct MapOffset *out, s16 x, s16 y);
extern void Sub_0800FAA8(struct GameState *gs, const struct MapRect *rect, u32 blockId);
extern s32 Sub_0800FC5C(struct GameState *gs, s32 slot);
extern void Sub_0800FCD8(struct GameState *gs, struct MapRect *out);
extern bool32 Sub_0800FDD8(struct GameState *gs);
extern bool32 Sub_0800FDE4(struct GameState *gs);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);          // Screen shake
extern struct Player *Sub_08011720(struct GameState *gs);
extern void Sub_0801174C(struct GameState *gs, s16 *x, s16 *y);
extern void Sub_0801179C(struct GameState *gs, struct MapOffset *out);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_080118BC(struct GameState *gs, u32 hide);
extern void Sub_0801199C(struct GameState *gs, s32 direction);
extern void Sub_08011A20(struct GameState *gs, u32 cameraMode);
extern u32 Sub_08012810(u32 paletteId);
extern void Sub_08012BAC(struct MapOffset *point, s16 x, s16 y);
extern void Sub_08012C08(struct MapRect *out, const struct MapOffset *center, s16 width, s16 height);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_08019B54(s32 arg);
extern u8 Sub_08019B88(void);                                                       // Is a fade running
extern void Sub_08019D9C(s32 offset, s32 count, u8 level, s32 color);
extern void Sub_08020DF8(struct GameState *gs, u32 priority0, u32 priority1, u32 priority2);
extern void Sub_08020E54(s32 paletteId);
extern u32 Sub_080213A8(s32 index);
extern u32 Sub_080213B8(s32 index);
extern u8 Sub_080213D4(struct GameState *gs);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_08021488(struct GameState *gs, s32 arg1, s32 arg2);
extern void Sub_080219D0(s32 angle);
extern void Sub_08029E54(u16 song);
extern bool8 Sub_08029FEC(void);
extern void Sub_0802A0B0(u16 song);
extern bool32 Sub_0802F478(struct GameState *gs);
extern u32 Sub_0802FB6C(struct GameState *gs, s32 x, s32 y);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);
extern s32 Sub_080304C8(struct GameState *gs);
extern struct Enemy *Sub_0805DEA8(s32 typeId, const struct MapOffset *pos);
extern s32 Sub_0805DED8(struct Enemy *door, s32 action);
extern s32 Sub_0805DF60(s32 doorType);
extern s32 Sub_0805E378(struct Enemy *door);
extern s32 Sub_0805E3CC(struct Enemy *door);
extern void Sub_080673E0(s32 arg);
extern void Sub_08075C60(struct GameState *gs, s32 direction);
extern void Sub_0807F794(struct GameState *gs);
extern void Sub_0808075C(struct Player *player, u16 rnd);
extern void Sub_08080674(s32 arg, struct MapOffset *pos);
extern void *Sub_080A6FBC(s32 arg);
extern void Sub_080A6FF0(void *effect);

// 0x08038678
void Sub_08038678(struct Enemy *enemy, const struct EnemySpawn *spawn)
{
    struct ShutterWork *work = ENEMY_WORK(enemy, ShutterWork);
    struct MapOffset pos;
    u32 i;

    Sub_0800F7AC(&pos, enemy->pos.x, enemy->pos.y);
    work->top.x = pos.x + 8;
    work->top.y = pos.y;
    Sub_08012BAC(&enemy->pos, work->top.x, work->top.y);
    work->height = SHUTTER_BLOCK_SIZE;
    for (i = 1; ; i++)
    {
        if (Sub_0800CFA0(enemy->gs, work->top.x, work->top.y + (i * SHUTTER_BLOCK_SIZE + SHUTTER_BLOCK_SIZE / 2)))
        {
            work->height = i * SHUTTER_BLOCK_SIZE;
            break;
        }
    }
    work->length = i;
    Sub_08012C08(&enemy->body, &enemy->pos, 7, 16);
    enemy->body.top = enemy->pos.y;
    enemy->body.bottom = enemy->pos.y + 1;
    enemy->hitRect = enemy->drillRect = enemy->body;
    work->kind = spawn->param;
    work->useFlag = spawn->param >> 8;
    Sub_0803898C(enemy);
    work->sprites[0]->hidden = TRUE;
    work->count = 1;
    work->lastIndex = 0;
    work->last = 0;
    work->state = 0;
}

// 0x0803874C
void Sub_0803874C(struct Enemy *enemy)
{
    struct ShutterWork *work = ENEMY_WORK(enemy, ShutterWork);
    struct MapRect rect;
    struct SpriteObj *sprite;
    s32 i;

    switch (work->state)
    {
    case 0:
        if (!work->useFlag)
        {
            if (Sub_0800FDE4(enemy->gs) == TRUE)
            {
                work->sprites[0]->hidden = FALSE;
                work->closed = TRUE;
                work->state = 1;
                break;
            }
        }
        else
        {
            if (GameFlag_Get(enemy->gs, 1) == TRUE)
            {
                work->sprites[0]->hidden = FALSE;
                work->closed = TRUE;
                work->state = 1;
                break;
            }
        }
        work->sprites[0]->hidden = TRUE;
        break;
    case 1:
        if (Sub_0800DDD4(enemy->gs, &enemy->body) == TRUE)
        {
            work->state = 2;
        }
        else
        {
            for (i = 0; i < work->length; i++)
            {
                sprite = work->sprites[work->lastIndex];
                sprite->y += (work->length - i) * SHUTTER_BLOCK_SIZE;
                if (i + 1 < work->length)
                    Sub_08038A24(enemy);
            }
            work->state = 4;
        }
        break;
    case 2:
        work->sprites[0]->y += 16;
        work->moved += 16;
        if (work->moved == work->height)
        {
            work->moved = 0;
            Sub_08029E54(SOUND_SHUTTER_CLOSED);
            Sub_08010A64(5, 0, 6, 0);
            work->state = 4;
        }
        else if (work->sprites[0]->y - (work->top.y + work->count * SHUTTER_BLOCK_SIZE) > 0)
        {
            Sub_08038A24(enemy);
        }
        Sub_08038940(work);
        break;
    case 4:
        rect = enemy->body;
        rect.top += 16;
        Sub_0800FAA8(enemy->gs, &rect, 1);
        work->state = 5;
        break;
    case 5:
        if (!work->useFlag)
        {
            if (!Sub_0800FDD8(enemy->gs))
            {
                rect = enemy->body;
                rect.top += 16;
                Sub_0800FAA8(enemy->gs, &rect, 0);
                Sub_08029E54(SOUND_SHUTTER_OPEN);
                work->closed = FALSE;
                work->state = 6;
            }
        }
        else
        {
            if (!GameFlag_Get(enemy->gs, 1))
            {
                rect = enemy->body;
                rect.top += 16;
                Sub_0800FAA8(enemy->gs, &rect, 0);
                Sub_08029E54(SOUND_SHUTTER_OPEN);
                work->closed = FALSE;
                work->state = 6;
            }
        }
        break;
    case 6:
        work->sprites[0]->y -= 16;
        work->moved += 16;
        if (work->moved == work->height)
        {
            work->moved = 0;
            work->state = 7;
        }
        Sub_08038940(work);
        break;
    case 7:
        Sub_0801B1C4(enemy);
        return;
    }
    Sub_08038BC8(enemy);
}

// 0x08038940
void Sub_08038940(struct ShutterWork *work)
{
    s32 i;

    for (i = 1; i < work->count; i++)
    {
        work->sprites[i]->y = work->sprites[0]->y - i * SHUTTER_BLOCK_SIZE;
        if (work->sprites[i]->y < work->top.y)
            work->sprites[i]->hidden = TRUE;
        else
            work->sprites[i]->hidden = FALSE;
    }
}

// 0x0803898C
void Sub_0803898C(struct Enemy *enemy)
{
    ENEMY_WORK(enemy, ShutterWork)->sprites[0] = Sub_0801AF20(enemy, 10);
    ENEMY_WORK(enemy, ShutterWork)->sprites[0]->oam.bits.priority = Sub_0800FC5C(enemy->gs, 0);
    SpriteAnim_Start(ENEMY_WORK(enemy, ShutterWork)->sprites[0], 0, 0);
    if (ENEMY_WORK(enemy, ShutterWork)->kind == 0)
    {
        ENEMY_WORK(enemy, ShutterWork)->sprites[0]->oam.bits.paletteNum = Sub_08012810(141);
        SpriteAnim_Update(ENEMY_WORK(enemy, ShutterWork)->sprites[0], gUnk_082AE714);
    }
    else
    {
        ENEMY_WORK(enemy, ShutterWork)->sprites[0]->oam.bits.paletteNum = Sub_08012810(170);
        ENEMY_WORK(enemy, ShutterWork)->sprites[0]->tiles = gUnk_082AE73C;
        SpriteAnim_Update(ENEMY_WORK(enemy, ShutterWork)->sprites[0], gUnk_082AE734);
    }
}

// 0x08038A24
struct SpriteObj *Sub_08038A24(struct Enemy *enemy)
{
    struct ShutterWork *work = ENEMY_WORK(enemy, ShutterWork);
    struct SpriteObj *sprite;

    work->count++;
    sprite = Sub_08038A6C(enemy, work->lastIndex);
    work->lastIndex++;
    work->sprites[work->lastIndex] = sprite;
    work->last = work->lastIndex;
    return sprite;
}

// 0x08038A6C
struct SpriteObj *Sub_08038A6C(struct Enemy *enemy, s32 index)
{
    struct ShutterWork *work = ENEMY_WORK(enemy, ShutterWork);
    struct SpriteObj *sprite;
    struct SpriteObj *first;

    if (index == 0)
    {
        sprite = Sub_0801AF20(enemy, 10);
        sprite->oam.bits.priority = Sub_0800FC5C(enemy->gs, 0);
        SpriteAnim_Start(sprite, 0, 0);
        if (work->kind == 0)
        {
            sprite->oam.bits.paletteNum = Sub_08012810(141);
            SpriteAnim_Update(sprite, gUnk_082AE70C);
        }
        else
        {
            sprite->oam.bits.paletteNum = Sub_08012810(170);
            sprite->tiles = gUnk_082AE73C;
            SpriteAnim_Update(sprite, gUnk_082AE72C);
        }
    }
    else
    {
        first = work->sprites[1];
        sprite = (struct SpriteObj *)Sprite_Alloc(enemy->pos.x, enemy->pos.y, first->priority);
        sprite->oam.bits.shape = 2;
        sprite->oam.bits.size = 2;
        sprite->oam.bits.paletteNum = first->oam.bits.paletteNum;
        sprite->oam.bits.priority = first->oam.bits.priority;
        sprite->oam.bits.tileNum = first->tileNum;
        sprite->centerX = -8;
        sprite->centerY = -16;
        sprite->useCamera = TRUE;
        Sprite_SetTileNum((struct Sprite *)sprite, first->tileNum);
    }
    return sprite;
}

// 0x08038B84
void Sub_08038B84(struct ShutterWork *work)
{
    s32 i;

    Sub_0801B064(work->sprites[0]);
    if (work->count > 1)
        Sub_0801B064(work->sprites[1]);
    for (i = 2; i < work->count; i++)
        Sprite_Clear((struct Sprite *)work->sprites[i]);
}

// 0x08038BC8
void Sub_08038BC8(struct Enemy *enemy)
{
    struct ShutterWork *work = ENEMY_WORK(enemy, ShutterWork);

    if (!work->closed)
    {
        enemy->body.top = work->top.y;
        enemy->body.bottom = work->sprites[0]->y + 15;
    }
    else
    {
        enemy->body.top = work->top.y;
        enemy->body.bottom = work->top.y + work->height;
    }
}

// 0x08038BF8
void Sub_08038BF8(struct Enemy *enemy)
{
    struct ShutterWork *work = ENEMY_WORK(enemy, ShutterWork);
    struct MapRect rect = enemy->body;

    rect.top += 16;
    Sub_0800FAA8(enemy->gs, &rect, 0);
    Sub_08038B84(work);
}

// 0x08038C38
void Sub_08038C38(struct Enemy *enemy)
{
    struct ShutterWork *work = ENEMY_WORK(enemy, ShutterWork);

    work->savedY = work->sprites[0]->y;
    Sub_08038B84(work);
}

// 0x08038C50
void Sub_08038C50(struct Enemy *enemy)
{
    struct ShutterWork *work = ENEMY_WORK(enemy, ShutterWork);
    s32 i;

    Sub_0803898C(enemy);
    work->sprites[0]->y = work->savedY;
    for (i = 1; i < work->count; i++)
    {
        if (work->sprites[i] != NULL)
            work->sprites[i] = Sub_08038A6C(enemy, i - 1);
    }
    Sub_08038940(work);
}

// 0x08038C9C
void Sub_08038C9C(struct GameState *gs)
{
    struct BgAnimData *data = &gUnk_020359E0;
    const struct BgAnimDef *def;
    s32 i;

    memset(data, 0, sizeof(*data));
    data->gs = gs;
    def = (const struct BgAnimDef *)MapTable_GetUnk10(Sub_0800C1E8(gs));
    if (def != NULL)
    {
        for (i = 0; def->tiles != NULL; def++)
        {
            if (def->group == 0)
            {
                data->anims[i].def = def;
                i++;
            }
        }
    }
    data->enabled = TRUE;
    data->task = Task_Create((TaskFunc)Sub_08038D08, data, 0x5808);
}

// 0x08038D08
void Sub_08038D08(struct Task *task, struct BgAnimData *data)
{
    s32 bg;
    s32 i;
    s32 row;
    s32 rowSize;
    struct BgAnim *anim;
    const u8 *src;

    if (GameState_AreTasksStopped(data->gs) == TRUE)
    {
        Task_Destroy(task);
        return;
    }
    if (Sub_0800B234(data->gs, 4) == TRUE)
        return;
    if (!data->enabled)
        return;
    bg = Sub_0800D79C(data->gs, 0, 2);
    if (bg == -1)
    {
        bg = Sub_0800D79C(data->gs, 1, 2);
        if (bg == -1)
            return;
    }
    for (i = 0; i < BG_ANIM_COUNT; i++)
    {
        anim = &data->anims[i];
        if (anim->def == NULL)
            break;
        if (anim->timer < anim->def->duration)
        {
            anim->timer++;
            continue;
        }
        anim->timer = 0;
        anim->frame++;
        if (anim->frame >= anim->def->frameCount)
            anim->frame = 0;
        rowSize = anim->def->width * 32;
        src = anim->def->tiles + rowSize * anim->def->height * anim->frame;
        for (row = 0; row < anim->def->height; row++)
        {
            Bg_LoadTiles(bg, src, rowSize, anim->def->tileNum + row * 32);
            src += rowSize;
        }
    }
}

// 0x08038E28
bool32 Sub_08038E28(struct GameState *gs, u32 group)
{
    struct BgAnimData *data;
    const struct BgAnimDef *defs;
    s32 i;
    s32 slot;

    if (group == 0)
        return FALSE;
    data = &gUnk_020359E0;
    defs = (const struct BgAnimDef *)MapTable_GetUnk10(Sub_0800C1E8(gs));
    if (defs == NULL)
        return FALSE;
    for (i = 0; ; i++)
    {
        if (defs[i].tiles == NULL)
            return TRUE;
        if (defs[i].group == group)
        {
            slot = Sub_08038E8C(data);
            if (slot == -1)
                return FALSE;
            data->anims[slot].def = &defs[i];
        }
    }
}

// 0x08038E8C
s32 Sub_08038E8C(struct BgAnimData *data)
{
    s32 i;

    for (i = 0; i < BG_ANIM_COUNT; i++)
    {
        if (data->anims[i].def == NULL)
            return i;
    }
    return -1;
}

// 0x08038EAC
bool32 Sub_08038EAC(struct GameState *gs, u32 group)
{
    s32 i;

    for (i = 0; i < BG_ANIM_COUNT; i++)
    {
        if (gUnk_020359E0.anims[i].def != NULL && gUnk_020359E0.anims[i].def->group == group)
            return TRUE;
    }
    return FALSE;
}

// 0x08038ED8
bool32 Sub_08038ED8(struct GameState *gs, u32 group)
{
    if (!Sub_08038EAC(gs, group))
        return Sub_08038E28(gs, group);
    return FALSE;
}

// 0x08038EF8
void Sub_08038EF8(u32 enabled)
{
    gUnk_020359E0.enabled = enabled;
}

// 0x08038F04
void Sub_08038F04(void)
{
    gUnk_02035A6C = AllocZeroed(sizeof(struct DoorScript));
}

// 0x08038F1C
void Sub_08038F1C(void)
{
    if (gUnk_02035A6C != NULL)
    {
        Free(gUnk_02035A6C);
        gUnk_02035A6C = NULL;
    }
}

// 0x08038F38
struct Task *Sub_08038F38(struct GameState *gs, s32 doorType, const struct MapOffset *pos, u32 mode)
{
    struct DoorScript *script = gUnk_02035A6C;
    s32 typeId;

    script->gs = gs;
    script->pos = *pos;
    script->doorType = doorType;
    script->mode = mode;
    CpuFill16(0, &script->state, sizeof(script->state));
    CpuFill16(0, &script->unk14, sizeof(script->unk14));
    typeId = Sub_0805DF60(doorType);
    switch (doorType)
    {
    case 63:
    case 65 ... 71:
    default:
        script->state.door = Sub_0805DEA8(typeId, pos);
        break;
    case 122:
        script->state.door = Sub_0801B298(gs, (u16)typeId, 1, pos->x, pos->y);
        break;
    case 74:
        script->state.door = NULL;
        break;
    }
    if (GameState_GetUnk11(gs) == 0)
        Sub_0802FF64(gs, 0);
    return Task_Create((TaskFunc)Sub_08038FEC, script, 0x5806);
}

// 0x08038FEC
void Sub_08038FEC(struct Task *task, struct DoorScript *script)
{
    s32 done;
    s32 finished;

    if (script->mode == DOOR_MODE_LEAVE)
    {
        done = Sub_08039044(&script->state, script->gs, &script->pos, script->doorType);
        finished = TRUE;
    }
    else if (script->mode == DOOR_MODE_ENTER)
    {
        done = Sub_08039190(&script->state, script->gs, &script->pos, script->doorType);
        finished = TRUE;
    }
    else
    {
        Sub_080118BC(script->gs, FALSE);
        done = TRUE;
        finished = TRUE;
    }
    if (done && finished)
    {
        GameState_ClearDoorTask(script->gs);
        Task_Destroy(task);
    }
}

// 0x08039044
s32 Sub_08039044(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType)
{
    if (state->door == NULL || state->door->gs == NULL)
        return TRUE;
    switch (state->step)
    {
    case 0:
        if (Sub_080304C8(gs) == 2)
            Sub_0802140C(gs, 0);
        else
            Sub_0802140C(gs, 1);
        state->fade = 0;
        if (state->door->param != 1)
            Sub_08029E54(Sub_0805E378(state->door));
        state->step++;
    case 1:
        if (state->door->param == 1 || Sub_0805DED8(state->door, 0) == 1)
        {
            Sub_0802140C(gs, Sub_080213A8(Sub_080304C8(gs)));
            state->effect = Sub_080A6FBC(14);
            if (state->effect != NULL)
                Sub_08018E94(Sub_0801CEF8(55), 480, 32);
            state->step++;
        }
        break;
    case 2:
        if (state->fade < 10)
        {
            state->fade++;
            Sub_08019D9C(256, 32, state->fade, 0);
            if (state->effect != NULL)
                Sub_08019D9C(480, 16, state->fade, 0);
        }
        if (Sub_080213D4(gs) == TRUE && state->fade >= 10)
        {
            Sub_080118BC(gs, TRUE);
            if (state->effect != NULL)
                Sub_080A6FF0(state->effect);
            state->timer = 0;
            state->step++;
        }
        break;
    case 3:
        if (state->timer == 8)
        {
            Sub_08029E54(Sub_0805E3CC(state->door));
            state->timer++;
        }
        else if (state->timer < 8)
        {
            state->timer++;
        }
        if (Sub_0805DED8(state->door, 1) == 1)
        {
            state->timer = 0;
            state->step++;
        }
        break;
    default:
        return TRUE;
    }
    return FALSE;
}

// 0x08039190
s32 Sub_08039190(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType)
{
    s16 x, y;
    s32 anim;
    s32 dx;

    if (state->door == NULL || state->door->gs == NULL)
        return TRUE;
    if (state->step == 0)
    {
        if (doorType == 63)
            Sub_0805DED8(state->door, 2);
        state->step++;
    }
    if (Sub_08019B88() == TRUE)
        return FALSE;
    switch (state->step)
    {
    case 1:
        Sub_08029E54(Sub_0805E378(state->door));
        state->step++;
    case 2:
        if (Sub_0805DED8(state->door, 0) == 1)
        {
            anim = Sub_080213B8(Sub_080304C8(gs));
            Sub_0802140C(gs, anim);
            Sub_080118BC(gs, FALSE);
            state->fade = 10;
            Sub_08019D9C(256, 32, 10, 0);
            state->step++;
        }
        break;
    case 3:
        if (state->fade != 0)
        {
            state->fade--;
            Sub_08019D9C(256, 32, state->fade, 0);
            Sub_08019B54(0);
        }
        if (Sub_080213D4(gs) == TRUE && state->fade == 0)
        {
            anim = 6;
            if (Sub_080304C8(gs) == 3)
                anim = 7;
            Sub_0802140C(gs, anim);
            state->step++;
        }
        break;
    case 4:
        dx = -2;
        if (Sub_080304C8(gs) == 3)
            dx = 2;
        Sub_0801174C(gs, &x, &y);
        if ((dx > 0 && x > pos->x + 16) || (dx < 0 && x < pos->x - 16))
        {
            anim = 0;
            if (Sub_080304C8(gs) == 3)
                anim = 1;
            Sub_0802140C(gs, anim);
            state->timer = 0;
            state->step++;
        }
        else
        {
            Sub_0803044C(gs, dx, 0);
        }
        break;
    case 5:
        if (state->timer == 8)
        {
            Sub_08029E54(Sub_0805E3CC(state->door));
            state->timer++;
        }
        else if (state->timer < 8)
        {
            state->timer++;
        }
        if (Sub_0805DED8(state->door, 1) == 1)
        {
            state->timer = 0;
            state->step++;
        }
        break;
    default:
        return TRUE;
    }
    return FALSE;
}

// 0x08039348
struct Task *Sub_08039348(struct GameState *gs, s32 doorType, const struct MapOffset *pos, u32 mode)
{
    struct DoorScript *script = gUnk_02035A6C;

    script->gs = gs;
    script->pos = *pos;
    script->doorType = doorType;
    script->mode = mode;
    CpuFill16(0, &script->state, sizeof(script->state));
    CpuFill16(0, &script->unk14, sizeof(script->unk14));
    if (GameState_GetUnk11(gs) == 0)
        Sub_0802FF64(gs, 0);
    return Task_Create((TaskFunc)Sub_080393E4, script, 0x5806);
}

// 0x080393B4
void Sub_080393B4(struct GameState *gs)
{
    u32 i;
    struct Task *task;

    for (i = 0; i < ARRAY_COUNT(gUnk_082B3E9C); i++)
    {
        task = Task_FindByFunc(gUnk_082B3E9C[i]);
        if (task != NULL)
            Task_Destroy(task);
    }
    GameState_ClearDoorTask(gs);
}

// 0x080393E4
void Sub_080393E4(struct Task *task, struct DoorScript *script)
{
    s32 done;
    s32 finished;

    if (script->mode == DOOR_MODE_LEAVE)
    {
        done = Sub_0803943C(&script->state, script->gs, &script->pos, script->doorType);
        finished = TRUE;
    }
    else if (script->mode == DOOR_MODE_ENTER)
    {
        done = Sub_08039594(&script->state, script->gs, &script->pos, script->doorType);
        finished = TRUE;
    }
    else
    {
        Sub_080118BC(script->gs, FALSE);
        done = TRUE;
        finished = TRUE;
    }
    if (done && finished)
    {
        GameState_ClearDoorTask(script->gs);
        Task_Destroy(task);
    }
}

// 0x0803943C
s32 Sub_0803943C(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType)
{
    s16 x, y;
    struct MapRect area;
    s32 anim;
    s32 dx;
    s32 vehicle = GameState_GetUnk11(gs);

    switch (state->step)
    {
    case 0:
        Sub_0800E014(gs, &area);
        Sub_0801174C(gs, &x, &y);
        anim = 7;
        if ((area.right - area.left) / 2 > x)
            anim = 6;
        if (vehicle == 1)
        {
            if (anim == 7)
                Sub_08075C60(gs, 3);
            else
                Sub_08075C60(gs, 2);
        }
        else if (vehicle == 2)
        {
            if (anim == 7)
            {
                anim = 150;
                Sub_08021488(gs, 0, 0);
            }
            else
            {
                anim = 148;
                Sub_08021488(gs, 0, 0);
            }
        }
        if (vehicle != 1)
            Sub_0802140C(gs, anim);
        state->timer = 6;
        state->step++;
        break;
    case 1:
        Sub_0800E014(gs, &area);
        Sub_0801174C(gs, &x, &y);
        if (x < area.left - 48 || x > area.right + 48)
        {
            state->step++;
            break;
        }
        dx = 2;
        if ((area.right - area.left) / 2 > x)
            dx = -dx;
        Sub_0803044C(gs, dx, 0);
        if (state->timer == 0)
        {
            Sub_0803A670(vehicle);
            state->timer = 6;
        }
        else
        {
            state->timer--;
        }
        if (vehicle == 2)
            Sub_08021488(gs, 0, 0);
        break;
    case 2:
    default:
        if (vehicle == 2)
            Sub_08021488(gs, 3, 2);
        Sub_080118BC(gs, TRUE);
        return TRUE;
    }
    return FALSE;
}

// 0x08039594
s32 Sub_08039594(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType)
{
    s16 x, y;
    s32 anim;
    s32 dx;
    s32 direction;
    s32 vehicle;

    if (Sub_08019B88() == TRUE)
        return FALSE;
    vehicle = GameState_GetUnk11(gs);
    switch (state->step)
    {
    case 0:
        Sub_0801174C(gs, &x, &y);
        anim = 6;
        dx = 48;
        direction = 2;
        if (Sub_080304C8(gs) == 3)
        {
            anim = 7;
            dx = -dx;
            direction = 3;
        }
        if (vehicle == 1)
        {
            if (anim == 7)
                Sub_08075C60(gs, 3);
            else
                Sub_08075C60(gs, 2);
        }
        else if (vehicle == 2)
        {
            if (anim == 7)
            {
                anim = 150;
                Sub_08021488(gs, 0, 0);
            }
            else
            {
                anim = 148;
                Sub_08021488(gs, 0, 0);
            }
        }
        Sub_0801199C(gs, direction);
        if (vehicle != 1)
            Sub_0802140C(gs, anim);
        Sub_0803044C(gs, dx, 0);
        Sub_080118BC(gs, FALSE);
        state->timer = 6;
        state->step++;
        break;
    case 1:
        Sub_0801174C(gs, &x, &y);
        dx = -2;
        if (Sub_080304C8(gs) == 3)
            dx = 2;
        Sub_0801174C(gs, &x, &y);
        if ((dx > 0 && x > pos->x + 16) || (dx < 0 && x < pos->x - 16))
        {
            state->step++;
            break;
        }
        Sub_0803044C(gs, dx, 0);
        if (state->timer == 0)
        {
            Sub_0803A670(vehicle);
            state->timer = 6;
        }
        else
        {
            state->timer--;
        }
        if (vehicle == 2)
            Sub_08021488(gs, 0, 0);
        break;
    case 2:
    default:
        if (vehicle == 2)
            Sub_08021488(gs, 3, 2);
        Sub_080118BC(gs, FALSE);
        Sub_0803A6B4(vehicle);
        return TRUE;
    }
    return FALSE;
}

// 0x08039724
struct Task *Sub_08039724(struct GameState *gs, s32 doorType, const struct MapOffset *pos, u32 mode)
{
    struct DoorScript *script = gUnk_02035A6C;

    script->gs = gs;
    script->pos = *pos;
    script->doorType = doorType;
    script->mode = mode;
    CpuFill16(0, &script->state, sizeof(script->state));
    CpuFill16(0, &script->unk14, sizeof(script->unk14));
    if (GameState_GetUnk11(gs) == 0)
        Sub_0802FF64(gs, 0);
    return Task_Create((TaskFunc)Sub_08039790, script, 0x5806);
}

// 0x08039790
void Sub_08039790(struct Task *task, struct DoorScript *script)
{
    s32 done;
    s32 finished;

    if (script->mode == DOOR_MODE_LEAVE)
    {
        done = Sub_080397E8(&script->state, script->gs, &script->pos, script->doorType);
        finished = TRUE;
    }
    else if (script->mode == DOOR_MODE_ENTER)
    {
        done = Sub_08039968(&script->state, script->gs, &script->pos, script->doorType);
        finished = TRUE;
    }
    else
    {
        Sub_080118BC(script->gs, FALSE);
        done = TRUE;
        finished = TRUE;
    }
    if (done && finished)
    {
        GameState_ClearDoorTask(script->gs);
        Task_Destroy(task);
    }
}

// 0x080397E8
s32 Sub_080397E8(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType)
{
    s16 x, y;
    struct MapRect view;
    struct MapRect area;
    s32 anim;
    s32 dy;
    s32 vehicle = GameState_GetUnk11(gs);

    Sub_0800FCD8(gs, &view);
    Sub_0800E014(gs, &area);
    switch (state->step)
    {
    case 0:
        Sub_0801174C(gs, &x, &y);
        anim = 7;
        if ((area.bottom - area.top) / 2 > y)
            anim = 6;
        if (vehicle == 1)
        {
            Sub_080304C8(gs);
            if (anim == 7)
                Sub_08075C60(gs, 1);
            else
                Sub_08075C60(gs, 0);
        }
        else if (vehicle == 2)
        {
            anim = 146;
            Sub_08021488(gs, 0, 0);
        }
        if (vehicle != 1)
            Sub_0802140C(gs, anim);
        state->timer = 6;
        state->step++;
        break;
    case 1:
        Sub_0801174C(gs, &x, &y);
        if (y < area.top - 48 || y > area.bottom + 48)
        {
            state->step++;
            break;
        }
        dy = 2;
        if (vehicle == 2)
        {
            if ((view.bottom - view.top) / 2 > y)
                dy = -dy;
        }
        else
        {
            if ((area.bottom - area.top) / 2 > y)
                dy = -dy;
        }
        Sub_0803044C(gs, 0, dy);
        if (state->timer == 0)
        {
            Sub_0803A670(vehicle);
            state->timer = 6;
        }
        else
        {
            state->timer--;
        }
        if (vehicle == 2)
            Sub_08021488(gs, 0, 0);
        break;
    case 2:
    default:
        if (vehicle == 2)
            Sub_08021488(gs, 3, 2);
        Sub_080118BC(gs, TRUE);
        return TRUE;
    }
    return FALSE;
}

// 0x08039968
s32 Sub_08039968(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType)
{
    s16 x, y;
    struct MapRect view;
    s32 anim;
    s32 dy;
    s32 offset;
    s32 distance;
    s32 vehicle;

    if (Sub_08019B88() == TRUE)
        return FALSE;
    vehicle = GameState_GetUnk11(gs);
    Sub_0800FCD8(gs, &view);
    if (vehicle == 1 || vehicle == 2)
    {
        offset = 48;
        distance = 56;
        if ((view.bottom - view.top) / 2 > pos->y)
            distance = 24;
    }
    else
    {
        offset = 48;
        distance = 16;
    }
    switch (state->step)
    {
    case 0:
        Sub_0801174C(gs, &x, &y);
        anim = 6;
        dy = offset;
        if ((view.bottom - view.top) / 2 > pos->y)
        {
            anim = 7;
            dy = -dy;
        }
        if (vehicle == 1)
        {
            if (anim == 7)
                Sub_08075C60(gs, 1);
            else
                Sub_08075C60(gs, 0);
        }
        else if (vehicle == 2)
        {
            anim = 146;
            Sub_08021488(gs, 0, 0);
        }
        if (vehicle != 1)
            Sub_0802140C(gs, anim);
        Sub_0803044C(gs, 0, dy);
        Sub_080118BC(gs, FALSE);
        state->timer = 6;
        state->step++;
        break;
    case 1:
        Sub_0801174C(gs, &x, &y);
        dy = -2;
        if ((view.bottom - view.top) / 2 > pos->y)
            dy = 2;
        Sub_0801174C(gs, &x, &y);
        if ((dy > 0 && y > pos->y + distance) || (dy < 0 && y < pos->y - distance))
        {
            state->step++;
            break;
        }
        Sub_0803044C(gs, 0, dy);
        if (state->timer == 0)
        {
            Sub_0803A670(vehicle);
            state->timer = 6;
        }
        else
        {
            state->timer--;
        }
        if (vehicle == 2)
            Sub_08021488(gs, 0, 0);
        break;
    case 2:
    default:
        if (vehicle == 2)
            Sub_08021488(gs, 3, 2);
        Sub_080118BC(gs, FALSE);
        Sub_0803A6B4(vehicle);
        return TRUE;
    }
    return FALSE;
}

// 0x08039B40
struct Task *Sub_08039B40(struct GameState *gs, s32 doorType, const struct MapOffset *pos, u32 mode)
{
    struct DoorScript *script = gUnk_02035A6C;

    script->gs = gs;
    script->pos = *pos;
    script->doorType = doorType;
    script->mode = mode;
    CpuFill16(0, &script->state, sizeof(script->state));
    CpuFill16(0, &script->unk14, sizeof(script->unk14));
    if (GameState_GetUnk11(gs) == 0)
        Sub_0802FF64(gs, 0);
    return Task_Create((TaskFunc)Sub_08039BAC, script, 0x5806);
}

// 0x08039BAC
void Sub_08039BAC(struct Task *task, struct DoorScript *script)
{
    s32 done;
    s32 finished;

    if (script->mode == DOOR_MODE_LEAVE)
    {
        done = Sub_08039C04(&script->state, script->gs, &script->pos, script->doorType);
        finished = TRUE;
    }
    else if (script->mode == DOOR_MODE_ENTER)
    {
        done = Sub_08039CA4(&script->state, script->gs, &script->pos, script->doorType);
        finished = TRUE;
    }
    else
    {
        Sub_080118BC(script->gs, FALSE);
        done = TRUE;
        finished = TRUE;
    }
    if (done && finished)
    {
        GameState_ClearDoorTask(script->gs);
        Task_Destroy(task);
    }
}

// 0x08039C04
s32 Sub_08039C04(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType)
{
    switch (state->step)
    {
    case 0:
        if (Sub_080304C8(gs) == 2)
            Sub_0802140C(gs, 0);
        else
            Sub_0802140C(gs, 1);
        state->fade = 0;
        state->step++;
    case 1:
        Sub_0802140C(gs, Sub_080213A8(Sub_080304C8(gs)));
        state->step++;
        break;
    case 2:
        if (state->fade < 10)
        {
            state->fade++;
            Sub_08019D9C(256, 32, state->fade, 0);
        }
        if (Sub_080213D4(gs) == TRUE && state->fade >= 10)
        {
            Sub_080118BC(gs, TRUE);
            state->step++;
        }
        break;
    default:
        return TRUE;
    }
    return FALSE;
}

// 0x08039CA4
s32 Sub_08039CA4(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType)
{
    if (Sub_08019B88() == TRUE)
        return FALSE;
    switch (state->step)
    {
    case 0:
        Sub_0802140C(gs, Sub_080213B8(Sub_080304C8(gs)));
        Sub_080118BC(gs, FALSE);
        state->fade = 10;
        Sub_08019D9C(256, 32, 10, 0);
        state->step++;
        break;
    case 1:
        if (state->fade != 0)
        {
            state->fade--;
            Sub_08019D9C(256, 32, state->fade, 0);
            Sub_08019B54(0);
        }
        if (Sub_080213D4(gs) == TRUE && state->fade == 0)
            state->step++;
        break;
    default:
        return TRUE;
    }
    return FALSE;
}

// 0x08039D30
struct Task *Sub_08039D30(struct GameState *gs, s32 doorType, const struct MapOffset *pos, u32 mode)
{
    struct DoorScript *script = gUnk_02035A6C;
    struct Task *task;

    script->gs = gs;
    script->pos = *pos;
    script->doorType = doorType;
    script->mode = mode;
    CpuFill16(0, &script->state, sizeof(script->state));
    CpuFill16(0, &script->unk14, sizeof(script->unk14));
    if (mode == DOOR_MODE_ENTER)
    {
        task = Task_Create((TaskFunc)Sub_0803A1E4, script, 0x2300);
    }
    else
    {
        Sub_080673E0(1);
        task = Task_Create((TaskFunc)Sub_0803A0A4, script, 0x2300);
    }
    return task;
}

// 0x08039DA4
s32 Sub_08039DA4(struct DoorScript *script)
{
    struct GameState *gs = script->gs;
    struct DoorState *state = &script->state;
    struct MapOffset pos;

    switch (state->step)
    {
    case 0:
        Sub_08011A20(gs, 0);
        Sub_080117BC(gs, &pos);
        pos.y -= 20;
        Sub_08080674(1, &pos);
        if (Sub_080304C8(gs) == 2)
            Sub_0802140C(gs, 14);
        else
            Sub_0802140C(gs, 15);
        state->timer = 0;
        state->step++;
        break;
    case 1:
        Sub_0801179C(gs, &pos);
        Sub_0803044C(gs, 0, 1);
        Sub_0800E17C(0, 1);
        Sub_0800E1DC(gs);
        state->timer++;
        if (state->timer == 36)
        {
            Sub_08029E54(SOUND_DOOR_LAND);
            Sub_08020E54(3);
            Sub_0807F794(gs);
        }
        if (state->timer % 6 == 0)
            Sub_0808075C(Sub_08011720(gs), Random());
        if (state->timer >= 40)
        {
            state->timer = 26;
            state->step++;
        }
        break;
    case 2:
        if (--state->timer == 0)
        {
            if (Sub_080304C8(gs) == 2)
                Sub_0802140C(gs, 14);
            else
                Sub_0802140C(gs, 15);
            Sub_08019084(0xFFFCFFFF, -2, 0, 16, 0);
            Sub_08020DF8(gs, 99, 99, 99);
            state->timer = 0;
            state->step++;
        }
        break;
    case 3:
        if (!Sub_08019B88())
        {
            Sub_0801179C(gs, &pos);
            pos.x += 16;
            pos.y += 16;
            gUnk_0300159C.x = (120 - pos.x) / 12;
            gUnk_0300159C.y = (80 - pos.y) / 12;
            gUnk_030015A0.x = (120 - pos.x) % 12;
            gUnk_030015A0.y = (80 - pos.y) % 12;
            state->timer = 0;
            state->step++;
        }
        break;
    case 4:
    {
        struct MapOffset step;
        s32 dx;

        step.x = 0;
        step.y = 0;
        if (gUnk_030015A0.x > 0)
            step.x = 1;
        else if (gUnk_030015A0.x < 0)
            step.x = -1;
        dx = step.x;
        gUnk_030015A0.x -= dx;
        if (gUnk_030015A0.y > 0)
            step.y = 1;
        else if (gUnk_030015A0.y < 0)
            step.y = -1;
        gUnk_030015A0.y -= step.y;
        Sub_0803044C(gs, gUnk_0300159C.x + step.x, gUnk_0300159C.y + step.y);
        if (++state->timer == 12)
        {
            if (Sub_080304C8(gs) == 2)
                Sub_0802140C(gs, 62);
            else
                Sub_0802140C(gs, 63);
            state->timer = 10;
            state->step++;
        }
        break;
    }
    case 5:
        if (--state->timer == 0)
        {
            if (Sub_080304C8(gs) == 2)
                Sub_08075C60(gs, 2);
            else
                Sub_08075C60(gs, 3);
            Sub_08029E54(SOUND_DRILL_DRIVE);
            Sub_08029E54(SOUND_DRILL_START);
            state->timer = 30;
            state->step++;
        }
        break;
    case 6:
        if (--state->timer == 0)
        {
            Sub_08019084(0x30000, -2, 0, 16, 0);
            state->step++;
        }
        break;
    case 7:
        if (!Sub_08019B88())
            return TRUE;
        break;
    }
    return FALSE;
}

// 0x0803A0A4
void Sub_0803A0A4(struct Task *task, struct DoorScript *script)
{
    if (Sub_08039DA4(script))
    {
        GameState_ClearDoorTask(script->gs);
        Task_Destroy(task);
    }
}

// 0x0803A0C8
s32 Sub_0803A0C8(struct DoorScript *script)
{
    struct GameState *gs = script->gs;
    struct DoorState *state = &script->state;
    struct MapOffset pos;

    switch (state->step)
    {
    case 0:
        if (Sub_080304C8(gs) == 2)
            Sub_08075C60(gs, 2);
        else
            Sub_08075C60(gs, 3);
        state->step++;
        break;
    case 1:
        if (!Sub_08019B88())
        {
            Sub_080118BC(gs, FALSE);
            state->timer = 0;
            state->step++;
        }
        break;
    case 2:
        if (Sub_0802F478(gs) == TRUE)
            state->step++;
        else if (Sub_080304C8(gs) == 2)
            Sub_0802FB6C(gs, -3, gUnk_082B3EAC[state->timer]);
        else
            Sub_0802FB6C(gs, 3, gUnk_082B3EAC[state->timer]);
        if (state->timer == 2)
        {
            Sub_080117BC(gs, &pos);
            pos.y -= 16;
            Sub_08080674(1, &pos);
        }
        if (gUnk_082B3EAC[state->timer] == 0)
        {
            if (Sub_080304C8(gs) == 2)
                Sub_0802140C(gs, 0);
            else
                Sub_0802140C(gs, 1);
        }
        if (++state->timer == 22)
            state->timer--;
        break;
    case 3:
        return TRUE;
    }
    return FALSE;
}

// 0x0803A1E4
void Sub_0803A1E4(struct Task *task, struct DoorScript *script)
{
    if (Sub_0803A0C8(script))
    {
        GameState_ClearDoorTask(script->gs);
        Task_Destroy(task);
    }
}

// 0x0803A208
struct Task *Sub_0803A208(struct GameState *gs, s32 doorType, const struct MapOffset *pos, u32 mode)
{
    struct DoorScript *script = gUnk_02035A6C;

    script->gs = gs;
    script->pos = *pos;
    script->doorType = doorType;
    script->mode = mode;
    CpuFill16(0, &script->state, sizeof(script->state));
    CpuFill16(0, &script->unk14, sizeof(script->unk14));
    return Task_Create((TaskFunc)Sub_0803A260, script, 0x5806);
}

// 0x0803A260
void Sub_0803A260(struct Task *task, struct DoorScript *script)
{
    s32 done;
    s32 finished;

    if (script->mode == DOOR_MODE_LEAVE)
    {
        done = Sub_0803A2B8(&script->state, script->gs, &script->pos, script->doorType);
        finished = TRUE;
    }
    else if (script->mode == DOOR_MODE_ENTER)
    {
        done = Sub_0803A428(&script->state, script->gs, &script->pos, script->doorType);
        finished = TRUE;
    }
    else
    {
        Sub_080118BC(script->gs, FALSE);
        done = TRUE;
        finished = TRUE;
    }
    if (done && finished)
    {
        GameState_ClearDoorTask(script->gs);
        Task_Destroy(task);
    }
}

// 0x0803A2B8
s32 Sub_0803A2B8(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType)
{
    s8 exitSide, facing, unused1, unused2;
    s16 x, y;
    struct MapRect area;
    struct MapRect view;
    s32 anim;
    s32 speed;

    GameState_GetUnk11(gs);
    Sub_0800E014(gs, &area);
    Sub_0800FCD8(gs, &view);
    Sub_0800C1A4(gs, &exitSide, &facing, &unused1, &unused2);
    Sub_0801174C(gs, &x, &y);
    switch (state->step)
    {
    case 0:
        if (facing == 2)
            anim = 33;
        else
            anim = 35;
        Sub_080219D0(Sub_0803A62C(facing, exitSide));
        Sub_08021488(gs, 0, 0);
        Sub_0802140C(gs, anim);
        if (!Sub_08029FEC())
            Sub_08029E54(SOUND_DRILL_FLY);
        state->step++;
        break;
    case 1:
        speed = 2;
        if (exitSide == 2 || exitSide == 3)
        {
            if (x < area.left - 48 || x > area.right + 48)
            {
                state->step = 2;
                break;
            }
            if ((view.right - view.left) / 2 > x)
                speed = -speed;
            Sub_0803044C(gs, speed, 0);
        }
        else
        {
            if (y < area.top - 48 || y > area.bottom + 48)
            {
                state->step = 2;
                break;
            }
            if ((view.bottom - view.top) / 2 > y)
                speed = -speed;
            Sub_0803044C(gs, 0, speed);
        }
        break;
    case 2:
    default:
        Sub_08021488(gs, 3, 2);
        Sub_080118BC(gs, TRUE);
        return TRUE;
    }
    return FALSE;
}

// 0x0803A428
s32 Sub_0803A428(struct DoorState *state, struct GameState *gs, struct MapOffset *pos, u32 doorType)
{
    s16 x, y;
    s8 exitSide, facing, unused1, unused2;
    struct MapRect area;
    struct MapRect view;
    s32 anim;
    s32 speed;

    if (Sub_08019B88() == TRUE)
        return FALSE;
    GameState_GetUnk11(gs);
    Sub_0801174C(gs, &x, &y);
    Sub_0800C1A4(gs, &exitSide, &facing, &unused1, &unused2);
    Sub_0800E014(gs, &area);
    Sub_0800FCD8(gs, &view);
    switch (state->step)
    {
    case 0:
        if (exitSide == 2 || exitSide == 3)
        {
            speed = 48;
            if ((view.right - view.left) / 2 > x)
                speed = -speed;
            Sub_0803044C(gs, speed, 0);
        }
        else
        {
            speed = 48;
            if ((view.bottom - view.top) / 2 > y)
                speed = -speed;
            Sub_0803044C(gs, 0, speed);
        }
        if (facing == 2)
            anim = 33;
        else
            anim = 35;
        Sub_08021488(gs, 0, 0);
        Sub_080219D0(Sub_0803A62C(facing, exitSide));
        Sub_0802140C(gs, anim);
        Sub_080118BC(gs, FALSE);
        if (!Sub_08029FEC())
            Sub_08029E54(SOUND_DRILL_FLY);
        state->step++;
        break;
    case 1:
        speed = -2;
        if (exitSide == 2 || exitSide == 3)
        {
            if ((view.right - view.left) / 2 > x)
                speed = 2;
            if ((speed > 0 && x > pos->x + 24) || (speed < 0 && x < pos->x - 24))
            {
                state->step++;
                break;
            }
            Sub_0803044C(gs, speed, 0);
        }
        else
        {
            if ((view.bottom - view.top) / 2 > y)
                speed = 2;
            if ((speed > 0 && y > pos->y + 24) || (speed < 0 && y < pos->y - 24))
            {
                state->step++;
                break;
            }
            Sub_0803044C(gs, 0, speed);
        }
        break;
    case 2:
    default:
        Sub_08021488(gs, 3, 2);
        Sub_080118BC(gs, FALSE);
        return TRUE;
    }
    return FALSE;
}

// 0x0803A62C
s32 Sub_0803A62C(s32 facing, s32 exitSide)
{
    if (facing == 3)
    {
        switch (exitSide)
        {
        case 0:
            return 64;
        case 1:
            return 192;
        case 2:
            return 128;
        default:
            return 0;
        }
    }
    else
    {
        switch (exitSide)
        {
        case 3:
            return 128;
        case 0:
            return 192;
        case 1:
            return 64;
        case 2:
            return 0;
        default:
            return 0;
        }
    }
}

// 0x0803A670
void Sub_0803A670(s32 vehicle)
{
    switch (vehicle)
    {
    case 0:
        Sub_08029E54(SOUND_WALK);
        break;
    case 1:
        if (!Sub_08029FEC())
            Sub_08029E54(SOUND_DRILL_DRIVE);
        break;
    case 2:
        if (!Sub_08029FEC())
            Sub_08029E54(SOUND_DRILL_SWIM);
        break;
    }
}

// 0x0803A6B4
void Sub_0803A6B4(s32 vehicle)
{
    switch (vehicle)
    {
    case 0:
        break;
    case 1:
        Sub_0802A0B0(SOUND_DRILL_DRIVE);
        break;
    case 2:
        Sub_0802A0B0(SOUND_DRILL_SWIM);
        break;
    }
}
