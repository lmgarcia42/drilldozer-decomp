#include "engine_afae4.h"

extern void Sub_0800E044(struct GameState *gs, struct MapOffset *out);          // Get camera position
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);      // Shake the screen
extern void Sub_08010CA4(struct GameState *gs);
extern void Sub_08011728(struct GameState *gs, s16 *outX, s16 *outY);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);          // Get player position
extern void Sub_080118BC(struct GameState *gs, u32 hide);
extern void Sub_08018E94(const void *palette, u16 offset, u32 size);            // Load palette
extern void Sub_08018EDC(s32 color, u16 offset, u32 size);                      // Fill palette
extern void Sub_08018FC4(void);
extern void Sub_08019084(u32 mask, s32 speed, s32 from, s32 to, s32 color);     // Start a fade
extern void Sub_080191F0(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern s32 Sub_08019928(void);
extern void Sub_08019950(u32 mask, s32 level, u32 color);
extern void Sub_080199F0(u16 offset, u32 count, u8 level, u32 color);
extern void Sub_08019B44(void);
extern void Sub_08019B54(s32 arg);
extern s32 Sub_08019B78(void);                                                  // Get fade level
extern u8 Sub_08019B88(void);                                                   // Is a fade active
extern u8 Sub_080213D4(struct GameState *gs);                                   // Has the animation ended
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_08029DF4(u8 speed);                                             // Fade out the music
extern bool8 Sub_08029E18(void);
extern bool8 Sub_08029F68(void);                                                // Is a sound playing
extern void Sub_08030190(struct GameState *gs, s16 x, s16 y);                   // Place the player
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);                   // Move the player
extern bool32 Sub_080486FC(void);
extern void *Sub_08048714(u8 bg, const void *src, u32 size, u16 offset, u8 isTilemap);
extern void Sub_08067328(struct Task *task, s32 paused);
extern void Sub_08067338(void);
extern struct Task *Sub_08067374(struct GameState *gs, u8 bg, u8 palette, s32 delay, s32 duration);
extern bool32 Sub_0806D59C(struct GameState *gs, s32 id, const void *args);     // Start a player action
extern bool32 Sub_0806D5F8(struct GameState *gs);                               // Has it ended
extern void Sub_0806D8DC(struct GameState *gs);
extern void Sub_0807F324(s32 x, s32 y);
extern void Sub_080ABD10(struct Enemy *enemy, s32 isHidden);
extern void Sub_080ABF0C(struct Enemy *enemy, s32 anim);
extern void Sub_080B6F10(void);
extern u32 Sub_080B6F6C(void);                                                  // Which part of the story
extern void Sub_080C0A40(s32 arg0, s32 arg1);
extern void Sub_080C0B08(void);
extern bool32 Sub_080C0CA8(void);
extern bool32 Sub_080C0D1C(void);
extern struct Entity *Sub_080DC4A4(s32 x, s32 y, s32 arg2);
extern void Sub_080EDB80(struct GameState *gs, s32 arg1, s32 arg2);             // Show the skip prompt
extern void Sub_080EDBA8(void);

// 0x080AFAE4
// Plays a skit and then goes on with the callback
void Sub_080AFAE4(struct GameState *gs, s32 arg1, void (*callback)(void))
{
    struct Skit *skit = Task_GetArg(Task_CreateWithData(Sub_080AFBB4, sizeof(struct Skit), 0x1801));

    skit->gs = gs;
    skit->callback = callback;
    skit->canSkip = FALSE;
    skit->steps = gUnk_0841DE50;
    skit->unk40 = 4;
    skit->unk3A = arg1;
    skit->id = gUnk_030019C8;
    GameState_SetLockFlags(gs, 0xFFFB);
    GameState_InitStickyLockFlags(gs, 0x41);
}

// 0x080AFB44
// Plays a skit and then leaves the map
void Sub_080AFB44(struct GameState *gs, s32 arg1)
{
    struct Skit *skit;

    if (gUnk_030019C8 == SKIT_STORY)
    {
        Sub_080AFAE4(gs, arg1, Sub_080B6F10);
    }
    else
    {
        skit = Task_GetArg(Task_CreateWithData(Sub_080AFBB4, sizeof(struct Skit), 0x1801));
        skit->gs = gs;
        skit->callback = NULL;
        skit->steps = gUnk_0841DE40;
        skit->unk40 = 4;
        skit->unk3A = arg1;
        skit->id = gUnk_030019C8;
        skit->canSkip = FALSE;
        GameState_SetLockFlags(gs, 0xFFFB);
        GameState_InitStickyLockFlags(gs, 0x41);
    }
}

// 0x080AFBB4
void Sub_080AFBB4(struct Task *task, void *arg)
{
    struct Skit *skit = arg;

    if (skit->steps[skit->state](skit))
    {
        Sub_080B0148(skit);
        if (skit->callback == NULL)
        {
            Game_ExitNoFade(skit->gs, skit->id);
        }
        else
        {
            GameState_InitLockFlags(skit->gs, 0xFFFF);
            Sub_08010CA4(skit->gs);
            GameState_StopTasks(skit->gs);
            GameState_InitStickyLockFlags(skit->gs, 0x41);
            skit->callback();
        }
        Task_DestroyWithData(task);
    }
}

// 0x080AFC18
s32 Sub_080AFC18(struct Skit *skit)
{
    switch (skit->step)
    {
    case 0:
        Sub_080673E0(1);
        Sub_08018E94(gUnk_0841DE60, 0, 2);
        skit->step++;
        break;
    case 1:
        Sub_080AFF34(skit);
        Sub_080B03A4(skit);
        if (Sub_0800B490(skit->gs, skit->id) || GameState_HasClearKey(skit->gs))
        {
            Sub_080EDB80(skit->gs, 12, 0x19C);
            skit->canSkip = TRUE;
        }
        Sub_08018E94(gUnk_08333960, 0x160, 0x80);
        Sub_080118BC(skit->gs, TRUE);
        Sub_080AFE8C(skit);
        break;
    }
    return 0;
}

// 0x080AFCA0
s32 Sub_080AFCA0(struct Skit *skit)
{
    if (skit->step == 0)
    {
        GameState_SetLockFlags(skit->gs, 0x10);
        Sub_080AFE98(skit, 13);
        Sub_080B0028(skit);
        skit->unk30 = 0;
        skit->scriptStatus = SKIT_SCRIPT_RUNNING;
        Sub_080B027C(skit);
        skit->timer = 0;
        Sub_080AFE8C(skit);
    }
    return 0;
}

// 0x080AFCDC
s32 Sub_080AFCDC(struct Skit *skit)
{
    switch (skit->step)
    {
    case 0:
        Sub_080B00C4(skit);
        if (skit->scriptStatus == SKIT_SCRIPT_ENDED)
        {
            skit->timer = 0;
            skit->step++;
        }
        else if (skit->scriptStatus > SKIT_SCRIPT_ENDED)
        {
            Sub_08019950(-1, 16, 0);
            Sub_08019B44();
            skit->step = 3;
        }
        break;
    case 1:
        if (++skit->timer >= 50)
            skit->step = 2;
        break;
    case 2:
        Sub_080191F0(-1, -1, 0, 16, 0);
        skit->step++;
        break;
    case 3:
        if (!Sub_08019B88())
            Sub_080AFE8C(skit);
        break;
    }
    return 0;
}

// 0x080AFD70
s32 Sub_080AFD70(struct Skit *skit)
{
    u32 part;

    switch (skit->step)
    {
    case 0:
        Sub_080673E0(1);
        Sub_08018E94(gUnk_0841DE62, 0, 2);
        skit->step++;
        break;
    case 1:
        part = Sub_080B6F6C();
        if (part != 2)
        {
            skit->signs[0] = Sub_080AFFD8(&gUnk_0841C470, 0x97, &gUnk_0841C4C8, gUnk_0841C474);
            if (part != 0)
                skit->signs[1] = Sub_080AFFD8(&gUnk_0841C4A0, 0x98, &gUnk_0841C4CC, gUnk_0841C4A4);
        }
        if ((part != 3 ? Sub_0800B4D0(skit->gs, skit->id) : Sub_0800B490(skit->gs, skit->id)) || GameState_HasClearKey(skit->gs))
        {
            Sub_080EDB80(skit->gs, 12, 0x19C);
            skit->canSkip = TRUE;
        }
        if (part == 3)
            Sub_0800B4B0(skit->gs, 10);
        Sub_08018E94(gUnk_08333960, 0x160, 0x80);
        Sub_080118BC(skit->gs, TRUE);
        Sub_080AFE8C(skit);
        break;
    }
    return 0;
}

// 0x080AFE48
s32 Sub_080AFE48(struct Skit *skit)
{
    if (skit->step == 0)
    {
        GameState_SetLockFlags(skit->gs, 0x10);
        GameState_ClearLockFlags(skit->gs, 8);
        Sub_080AFE98(skit, 7);
        Sub_080B0028(skit);
        skit->unk30 = 0;
        skit->scriptStatus = SKIT_SCRIPT_RUNNING;
        Sub_080B027C(skit);
        skit->timer = 0;
        Sub_080AFE8C(skit);
    }
    return 0;
}

// 0x080AFE8C
void Sub_080AFE8C(struct Skit *skit)
{
    skit->step = 0;
    skit->state++;
}

// 0x080AFE98
// Places the player and the partner on the screen
void Sub_080AFE98(struct Skit *skit, s32 anim)
{
    struct MapOffset pos;
    struct SkitPartner *work;

    Sub_0800E044(skit->gs, &pos);
    pos.x += 120;
    pos.y += 120;
    if (Sub_080B0430(skit) == TRUE)
        pos.y -= 24;
    pos.y -= 12;
    GameState_ClearLockFlags(skit->gs, 2);
    Sub_08030190(skit->gs, pos.x, pos.y);
    skit->partner = Sub_0801B298(skit->gs, 0xD2, 0, pos.x + 20, pos.y - 6);
    Sub_080ABF0C(skit->partner, anim);
    work = ENEMY_WORK(skit->partner, SkitPartner);
    work->sprite->priority = 0;
}

// 0x080AFF20
s32 Sub_080AFF20(struct Skit *skit)
{
    return 1;
}

// 0x080AFF24
s32 Sub_080AFF24(struct Skit *skit)
{
    Sub_0806D8DC(skit->gs);
    return 1;
}

// 0x080AFF34
void Sub_080AFF34(struct Skit *skit)
{
    skit->signs[0] = Sub_080AFFD8(&gUnk_0841C470, 0x97, &gUnk_0841C4C8, gUnk_0841C474);
    skit->signs[1] = Sub_080AFFD8(&gUnk_0841C4A0, 0x98, &gUnk_0841C4CC, gUnk_0841C4A4);
    if (skit->id == SKIT_ENTITY)
    {
        skit->entity = Sub_080DC4A4(gUnk_0841C4D4.x, gUnk_0841C4D4.y, 9);
        Sub_0807E5F8(skit->entity, 0xFFFF);
    }
    if (Sub_080B0430(skit) == TRUE)
    {
        skit->items[0] = Sub_080AFFD8(&gUnk_0841DDCC, 0x99, &gUnk_0841C4D8, gUnk_0841DDD0[0]);
        skit->items[1] = Sub_080AFFD8(&gUnk_0841DDCC, 0x9A, &gUnk_0841C4DC, gUnk_0841DDD0[0]);
        Sub_080B044C(skit);
    }
}

// 0x080AFFD8
struct SpriteObj *Sub_080AFFD8(const struct SpriteTemplate *tpl, u8 priority, const struct MapOffset *pos, const struct SpriteFrameTiles *tiles)
{
    s32 tileCount = gUnk_0841C4E0[tpl->shapeSize];
    struct SpriteObj *sprite;

    sprite = (struct SpriteObj *)Sprite_CreateWithAnim(tpl, pos->x, pos->y, priority);
    Sprite_AllocTiles((struct Sprite *)sprite, tiles, tileCount, 0x19C, 0x264);
    SpriteAnim_Start(sprite, 0, 0);
    return sprite;
}

// 0x080B0028
void Sub_080B0028(struct Skit *skit)
{
    if (skit->signs[0] != NULL)
        Sub_080B0200(skit, skit->signs[0], &gUnk_0841C4C8, gUnk_0841C494);
    if (skit->signs[1] != NULL)
        Sub_080B0200(skit, skit->signs[1], &gUnk_0841C4CC, gUnk_0841C4BC);
    if (skit->gems[0] != NULL)
        Sub_080B0200(skit, skit->gems[0], &gUnk_0841C4D0, gUnk_0841DE88);
    if (skit->gems[1] != NULL)
        Sub_080B0200(skit, skit->gems[1], &gUnk_0841C4D0, gUnk_0841DE88);
    if (Sub_080B0430(skit) == TRUE)
    {
        if (skit->items[0] != NULL)
            Sub_080B0200(skit, skit->items[0], &gUnk_0841C4D8, gUnk_0841DE30);
        if (skit->items[1] != NULL)
            Sub_080B0200(skit, skit->items[1], &gUnk_0841C4DC, gUnk_0841DE38);
    }
}

// 0x080B00C4
void Sub_080B00C4(struct Skit *skit)
{
    if (skit->signs[0] != NULL)
        SpriteAnim_Update(skit->signs[0], gUnk_0841C494);
    if (skit->signs[1] != NULL)
        SpriteAnim_Update(skit->signs[1], gUnk_0841C4BC);
    if (skit->gems[0] != NULL)
        SpriteAffine_Update(skit->gems[0]->oam.bits.matrixNum, gUnk_0841C4EC);
    if (skit->gems[1] != NULL)
        SpriteAffine_Update(skit->gems[1]->oam.bits.matrixNum, gUnk_0841C4FC);
    if (Sub_080B0430(skit) == TRUE)
    {
        if (skit->items[0] != NULL)
            SpriteAnim_Update(skit->items[0], gUnk_0841DE30);
        if (skit->items[1] != NULL)
            SpriteAnim_Update(skit->items[1], gUnk_0841DE38);
    }
}

// 0x080B0148
void Sub_080B0148(struct Skit *skit)
{
    if (skit->signs[0] != NULL)
    {
        Sub_080B0228(&skit->signs[0]);
        skit->signs[0] = NULL;
    }
    if (skit->signs[1] != NULL)
    {
        Sub_080B0228(&skit->signs[1]);
        skit->signs[1] = NULL;
    }
    if (skit->gems[0] != NULL)
    {
        Sprite_ResetMatrix(skit->gems[0]->oam.bits.matrixNum);
        Sub_080B0228(&skit->gems[0]);
        skit->gems[0] = NULL;
    }
    if (skit->gems[1] != NULL)
    {
        Sprite_ResetMatrix(skit->gems[1]->oam.bits.matrixNum);
        Sub_080B0228(&skit->gems[1]);
        skit->gems[1] = NULL;
    }
    if (Sub_080B0430(skit) == TRUE)
    {
        if (skit->items[0] != NULL)
        {
            Sub_080B0228(&skit->items[0]);
            skit->items[0] = NULL;
        }
        if (skit->items[1] != NULL)
        {
            Sub_080B0228(&skit->items[1]);
            skit->items[1] = NULL;
        }
    }
    if (skit->id == SKIT_ENTITY && skit->entity != NULL)
        Sub_0807E4B4(skit->entity);
    if (skit->canSkip)
    {
        Sub_080EDBA8();
        skit->canSkip = FALSE;
    }
}

// 0x080B0200
void Sub_080B0200(struct Skit *skit, struct SpriteObj *sprite, const struct MapOffset *pos, const struct AnimCmd *anim)
{
    if (Sub_080B021C(skit, sprite, pos))
        SpriteAnim_Update(sprite, anim);
}

// 0x080B021C
bool32 Sub_080B021C(struct Skit *skit, struct SpriteObj *sprite, const struct MapOffset *pos)
{
    sprite->x = pos->x;
    sprite->y = pos->y;
    return TRUE;
}

// 0x080B0228
void Sub_080B0228(struct SpriteObj **sprite)
{
    if (*sprite != NULL)
    {
        Sub_080066B8((*sprite)->tileNum, (*sprite)->tileCount);
        CLEAR_SPRITE(*sprite);
        *sprite = NULL;
    }
}

// 0x080B024C
void Sub_080B024C(s32 id)
{
    gUnk_030019C8 = id;
}

// 0x080B0258
s32 Sub_080B0258(void)
{
    return gUnk_030019C8;
}

// 0x080B0264
void Sub_080B0264(struct Skit *skit, const struct SkitCmd *script)
{
    Sub_080B0510(skit->gs, script, skit);
    skit->scriptStatus = SKIT_SCRIPT_RUNNING;
}

// 0x080B027C
void Sub_080B027C(struct Skit *skit)
{
    struct Vec2i pos;

    pos.x = 136;
    pos.y = 95;
    switch (skit->id)
    {
    case 0:
        Sub_080B0264(skit, gUnk_084197B4);
        break;
    case 1:
        Sub_080B0264(skit, gUnk_084197B4);
        break;
    case 2:
        Sub_080B0264(skit, gUnk_08419C04);
        break;
    case 3:
        Sub_080B0264(skit, gUnk_08419CD0);
        break;
    case 4:
        Sub_080B0264(skit, gUnk_08419D30);
        break;
    case 5:
        Sub_080B0264(skit, gUnk_08419E08);
        break;
    case 6:
        Sub_080B0264(skit, gUnk_08419E80);
        break;
    case 7:
        Sub_080B0264(skit, gUnk_08419F10);
        break;
    case SKIT_FLASH:
        Sub_080B04F4(skit);
        Sub_080B0264(skit, gUnk_08419FA0);
        break;
    case SKIT_ENTITY:
        Sub_080B0264(skit, gUnk_0841A054);
        break;
    case SKIT_STORY:
        switch (Sub_080B6F6C())
        {
        case 0:
            Sub_080B0264(skit, gUnk_0841A138);
            break;
        case 1:
            Sub_0806D59C(skit->gs, 2, NULL);
            Sub_0806D59C(skit->gs, 4, &pos);
            Sub_0806D59C(skit->gs, 12, NULL);
            Sub_080B0264(skit, gUnk_0841A234);
            break;
        case 2:
            Sub_080B0264(skit, gUnk_0841A33C);
            break;
        case 3:
            Sub_080B0264(skit, gUnk_0841A3CC);
            break;
        }
        break;
    case SKIT_LAST:
        Sub_080B0264(skit, gUnk_0841A414);
        break;
    default:
        Sub_080B0264(skit, gUnk_084197B4);
        break;
    }
}

// 0x080B03A4
void Sub_080B03A4(struct Skit *skit)
{
    s32 i;

    for (i = 0; i < 2; i++)
    {
        skit->gems[i] = Sub_080AFFD8(&gUnk_0841DE64, 0x96, &gUnk_0841C4D0, gUnk_0841DE68);
        skit->gems[i]->oam.bits.affineMode = 1;
        skit->gems[i]->oam.bits.matrixNum = SpriteMatrix_AllocFrom(6, 26);
        SpriteAffine_Start(skit->gems[i]->oam.bits.matrixNum, 0, 0);
        if (skit->id == SKIT_FLASH)
        {
            skit->gems[0]->hidden = TRUE;
            skit->gems[1]->hidden = TRUE;
        }
    }
}

// 0x080B0430
// Does the scene show the equipped item
bool32 Sub_080B0430(struct Skit *skit)
{
    if (skit->id != SKIT_FLASH && skit->id != SKIT_STORY && skit->id != SKIT_LAST)
        return TRUE;
    return FALSE;
}

// 0x080B044C
void Sub_080B044C(struct Skit *skit)
{
    s32 item = GameState_GetEquippedItem(skit->gs);

    switch (item)
    {
    case 0:
        skit->items[0]->tiles = gUnk_0841DDD0[0];
        skit->items[1]->tiles = gUnk_0841DDD0[0];
        break;
    case 1:
        skit->items[0]->tiles = gUnk_0841DDD0[1];
        skit->items[1]->tiles = gUnk_0841DDD0[1];
        break;
    case 2:
        skit->items[0]->tiles = gUnk_0841DDD0[2];
        skit->items[1]->tiles = gUnk_0841DDD0[2];
        break;
    case 3:
        skit->items[0]->tiles = gUnk_0841DDD0[3];
        skit->items[1]->tiles = gUnk_0841DDD0[3];
        skit->items[0]->hidden = TRUE;
        skit->items[1]->hidden = TRUE;
        break;
    case 4:
        skit->items[0]->tiles = gUnk_0841DDD0[4];
        skit->items[1]->tiles = gUnk_0841DDD0[4];
        break;
    case 5:
        skit->items[0]->tiles = gUnk_0841DDD0[5];
        skit->items[1]->tiles = gUnk_0841DDD0[5];
        break;
    }
    Sub_08018E94(gUnk_0841DD0C[item], 0x1B0, 0x20);
}

// 0x080B04F4
void Sub_080B04F4(struct Skit *skit)
{
    Sub_080118BC(skit->gs, TRUE);
    Sub_080ABD10(skit->partner, TRUE);
}

// 0x080B0510
void Sub_080B0510(struct GameState *gs, const struct SkitCmd *cmd, struct Skit *skit)
{
    struct SkitScript *script = Task_GetArg(Task_CreateWithData((TaskFunc)Sub_080B0598, sizeof(struct SkitScript), 0x1800));

    script->gs = gs;
    script->state = SKIT_RUN;
    script->step = 0;
    script->keyMask = 0;
    script->cmd = cmd;
    script->hasDialog = FALSE;
    script->status = &skit->scriptStatus;
    script->id = skit->id;
    script->canSkip = &skit->canSkip;
    script->unk92 = 0;
    script->unk93 = 1;
    script->fall = 0;
    script->hasBackdrop = FALSE;
    script->signs[0] = &skit->signs[0];
    script->signs[1] = &skit->signs[1];
    script->gems[0] = &skit->gems[0];
    script->gems[1] = &skit->gems[1];
    script->items[0] = &skit->items[0];
    script->items[1] = &skit->items[1];
    script->partner = &skit->partner;
}

// 0x080B0598
void Sub_080B0598(struct Task *task, struct SkitScript *script)
{
    script->keys = Input_GetKeyState();
    Sub_080B06B4(script->gs, script->keyMask);
    if (Sub_080B1534(script))
        script->isSkipping = TRUE;
    switch (script->state)
    {
    case SKIT_RUN:
        while (Sub_080B0698(script))
            ;
        break;
    case SKIT_END:
        if (script->status != NULL)
        {
            *script->status = SKIT_SCRIPT_ENDED;
            if (script->isSkipping)
                *script->status = SKIT_SCRIPT_SKIPPED;
        }
        Task_DestroyWithData(task);
        return;
    case SKIT_JUMP_START:
        CPU_FILL_16(0, gUnk_02035054, 0x400);
        script->state = SKIT_JUMP;
        return;
    case SKIT_JUMP:
        if (Sub_080B15E0(script))
        {
            Sub_080B17AC(script);
            Sub_0806405C();
            script->isSkipping = FALSE;
            script->state = SKIT_RUN;
        }
        return;
    case SKIT_SKIP:
        if (Sub_080B15E0(script))
        {
            GameState_SetLockFlags(script->gs, 4);
            Sub_0806405C();
            script->state = SKIT_END;
        }
        return;
    }
    if (script->hasDialog == TRUE)
    {
        Sub_08063FBC();
        Sub_08063C9C();
    }
}

// 0x080B0698
// Runs the current command, TRUE to go on with the next one in the same frame
s32 Sub_080B0698(struct SkitScript *script)
{
    return gUnk_0841E828[script->cmd->op].func(script);
}

// 0x080B06B4
void Sub_080B06B4(struct GameState *gs, u16 mask)
{
    gs->keys.held &= mask;
    gs->keys.pressed &= mask;
}

// 0x080B06C8
void Sub_080B06C8(struct SpriteObj **sprite)
{
    if (*sprite != NULL)
    {
        Sub_080066B8((*sprite)->tileNum, (*sprite)->tileCount);
        CLEAR_SPRITE(*sprite);
        *sprite = NULL;
    }
}

// 0x080B06EC
void Sub_080B06EC(struct SkitScript *script)
{
    script->cmd++;
    script->step = 0;
    script->fall = 0;
}

// ---------------------------------------------------------------- Commands

// 0x080B06FC
// End of the script
s32 Sub_080B06FC(struct SkitScript *script)
{
    script->state++;
    Sub_080B06EC(script);
    return 0;
}

// 0x080B0710
// Waits for A or B
s32 Sub_080B0710(struct SkitScript *script)
{
    s32 showArrow = script->cmd->arg1;
    bool32 hideArrow = FALSE;

    if (!showArrow)
        hideArrow = TRUE;
    Sub_08063C80(hideArrow);
    if (script->keys->pressed & 1 || script->keys->pressed & 2)
    {
        Sub_08063C80(TRUE);
        Sub_080B06EC(script);
    }
    return 0;
}

// 0x080B0750
// Starts a player animation
s32 Sub_080B0750(struct SkitScript *script)
{
    s32 anim = script->cmd->arg1;

    Sub_0802140C(script->gs, anim);
    Sub_080B06EC(script);
    return 0;
}

// 0x080B076C
// Plays a player animation to the end
s32 Sub_080B076C(struct SkitScript *script)
{
    s32 anim = script->cmd->arg1;

    switch (script->step)
    {
    case 0:
        Sub_0802140C(script->gs, anim);
        script->step++;
        break;
    case 1:
        if (Sub_080213D4(script->gs) == TRUE)
            Sub_080B06EC(script);
        break;
    }
    return 0;
}

// 0x080B07AC
// Starts a player action
s32 Sub_080B07AC(struct SkitScript *script)
{
    Sub_0806D59C(script->gs, script->cmd->arg1, (const void *)script->cmd->arg2);
    Sub_080B06EC(script);
    return 0;
}

// 0x080B07CC
s32 Sub_080B07CC(struct SkitScript *script)
{
    if (Sub_0806D5F8(script->gs) == TRUE)
        Sub_080B06EC(script);
    return 0;
}

// 0x080B07E8
// Runs a player action to the end
s32 Sub_080B07E8(struct SkitScript *script)
{
    switch (script->step)
    {
    case 0:
        Sub_0806D59C(script->gs, script->cmd->arg1, (const void *)script->cmd->arg2);
        script->step++;
        break;
    case 1:
        if (Sub_0806D5F8(script->gs) == TRUE)
            Sub_080B06EC(script);
        break;
    }
    return 0;
}

// 0x080B0824
s32 Sub_080B0824(struct SkitScript *script)
{
    s16 x, y;
    struct Vec2i pos;

    Sub_08011728(script->gs, &x, &y);
    pos.x = x - 20;
    pos.y = y + 13;
    Sub_0806D59C(script->gs, 4, &pos);
    Sub_080B06EC(script);
    return 0;
}

// 0x080B0864
// Opens the text window
s32 Sub_080B0864(struct SkitScript *script)
{
    const struct SkitDialogLayout *layout = &gUnk_0841E6D8[script->cmd->arg1];

    switch (script->step)
    {
    case 0:
        Sub_080622EC(FALSE, 1, 0, &script->window);
        Sub_08062408(layout->frameStyle, 14);
        Sub_080623A8(layout->left, layout->top, layout->width, layout->height, 13);
        Sub_08062430(1);
        script->step++;
        break;
    case 1:
        if (Sub_080624F4())
            script->step++;
        break;
    case 2:
        if (Sub_08062700())
        {
            Sub_08063B64(layout->arrowX, layout->arrowY, 2);
            Sub_08063C80(TRUE);
            Sub_08063E10(16, 12, layout->portrait, 14);
            script->hasDialog = TRUE;
            if (layout->portrait == 0xFF)
            {
                Sub_08063FA0(TRUE);
                Sub_080B06EC(script);
            }
            else
            {
                Sub_08063E38(layout->portrait, 14);
                script->step++;
            }
        }
        break;
    case 3:
        if (!Sub_0806403C())
            Sub_080B06EC(script);
        break;
    }
    return 0;
}

// 0x080B0934
// Closes the text window
s32 Sub_080B0934(struct SkitScript *script)
{
    switch (script->step)
    {
    case 0:
        Sub_08063FA0(TRUE);
        Sub_08063C80(TRUE);
        Sub_08062AB8(script->window.windowId);
        Sub_08063F74();
        Sub_08064020();
        Sub_08063CE8();
        script->hasDialog = FALSE;
        script->step++;
        break;
    case 1:
        if (Sub_08062760())
            script->step++;
        break;
    case 2:
        if (Sub_080627D4())
            Sub_080B06EC(script);
        break;
    }
    return 0;
}

// 0x080B099C
// Changes the portrait
s32 Sub_080B099C(struct SkitScript *script)
{
    const struct SkitDialogLayout *layout = &gUnk_0841E6D8[script->cmd->arg1];

    switch (script->step)
    {
    case 0:
        Sub_08062AB8(script->window.windowId);
        Sub_08063F74();
        Sub_08063E38(layout->portrait, 14);
        script->step++;
        break;
    case 1:
        if (!Sub_0806403C())
            Sub_080B06EC(script);
        break;
    }
    return 0;
}

// 0x080B09F4
// Shows a text and waits for a key
s32 Sub_080B09F4(struct SkitScript *script)
{
    const u8 *text = (const u8 *)script->cmd->arg1;
    s32 hasMore = script->cmd->arg2;
    bool32 hideArrow;

    switch (script->step)
    {
    case 0:
        if (Sub_080627A0(text))
        {
            gUnk_030019CC = 0;
            hideArrow = FALSE;
            if (!hasMore)
                hideArrow = TRUE;
            Sub_08063C80(hideArrow);
            script->step++;
        }
        break;
    case 1:
        if (gUnk_030019CC == 5)
        {
            gUnk_030019CC = 0;
            script->step = 2;
        }
        gUnk_030019CC++;
        break;
    case 2:
        if (script->keys->pressed & 1 || script->keys->pressed & 2)
        {
            if (hasMore == TRUE)
            {
                gUnk_030019CC = 0;
                Sub_08029E54(0x128);
            }
            else
            {
                gUnk_030019CC = 5;
            }
            Sub_080627BC();
            Sub_08063C80(TRUE);
            script->step++;
        }
        break;
    case 3:
        if (gUnk_030019CC == 5)
            Sub_080B06EC(script);
        gUnk_030019CC++;
        break;
    }
    return 0;
}

// 0x080B0AB8
// Shows a text of several pages
s32 Sub_080B0AB8(struct SkitScript *script)
{
    const u8 *text = (const u8 *)script->cmd->arg1;
    s32 hasMore;
    bool32 hideArrow;

    switch (script->step)
    {
    case 0:
        gUnk_02039194 = 0;
        hasMore = Sub_08062684(3, text, gUnk_02035BF4, &gUnk_02039194);
        gUnk_02039198 = hasMore;
        script->step++;
    case 1:
        if (Sub_080627A0(gUnk_02035BF4))
        {
            hideArrow = FALSE;
            if (gUnk_02039198 == 0)
                hideArrow = TRUE;
            Sub_08063C80(hideArrow);
            gUnk_030019CC = 5;
            script->step++;
        }
        break;
    case 2:
        if (gUnk_030019CC != 0)
        {
            gUnk_030019CC--;
        }
        else if (script->keys->pressed & 1 || script->keys->pressed & 2)
        {
            if (gUnk_02039198 != 0)
            {
                gUnk_02039198 = Sub_08062684(3, text, gUnk_02035BF4, &gUnk_02039194);
                Sub_080627BC();
                gUnk_030019CC = 5;
                Sub_08029E54(0x128);
                script->step++;
            }
            else
            {
                Sub_08063C80(TRUE);
                Sub_080B06EC(script);
            }
        }
        break;
    case 3:
        if (gUnk_030019CC == 0 || --gUnk_030019CC == 0)
            script->step = 1;
        break;
    }
    return 0;
}

// 0x080B0BB4
// Opens the backdrop
s32 Sub_080B0BB4(struct SkitScript *script)
{
    switch (script->step)
    {
    case 0:
        script->hasBackdrop = TRUE;
        Sub_080C0A40(0, 1);
        script->step++;
        break;
    case 1:
        if (Sub_080C0CA8())
            Sub_080B06EC(script);
        break;
    }
    return 0;
}

// 0x080B0BF4
// Closes the backdrop
s32 Sub_080B0BF4(struct SkitScript *script)
{
    switch (script->step)
    {
    case 0:
        if (Sub_080C0D1C())
        {
            script->hasBackdrop = FALSE;
            Sub_080C0B08();
            script->step++;
        }
        break;
    case 1:
        Sub_080B06EC(script);
        break;
    }
    return 0;
}

// 0x080B0C2C
s32 Sub_080B0C2C(struct SkitScript *script)
{
    script->skipLocked = script->cmd->arg1;
    Sub_080B06EC(script);
    return 0;
}

// 0x080B0C44
s32 Sub_080B0C44(struct SkitScript *script)
{
    Sub_080627BC();
    Sub_080B06EC(script);
    return 0;
}

// 0x080B0C5C
s32 Sub_080B0C5C(struct SkitScript *script)
{
    if (Sub_080627A0((const u8 *)script->cmd->arg1))
    {
        Sub_08063C80(TRUE);
        Sub_080B06EC(script);
    }
    return 0;
}

// 0x080B0C80
// Waits a number of frames
s32 Sub_080B0C80(struct SkitScript *script)
{
    if (++script->step > (u32)script->cmd->arg1)
        Sub_080B06EC(script);
    return 0;
}

// 0x080B0CA0
// Plays a sound
s32 Sub_080B0CA0(struct SkitScript *script)
{
    switch (script->step)
    {
    case 0:
        if (script->cmd->arg1 != 0)
            Sub_08029E54(script->cmd->arg1);
        if (script->cmd->arg2 != 0)
            Sub_080B06EC(script);
        else
            script->step++;
        break;
    case 1:
        if (!Sub_08029F68())
            Sub_080B06EC(script);
        break;
    }
    return 0;
}

// 0x080B0CF0
// Plays music
s32 Sub_080B0CF0(struct SkitScript *script)
{
    Sub_0802A0B0(script->cmd->arg1);
    Sub_080B06EC(script);
    return 0;
}

// 0x080B0D0C
s32 Sub_080B0D0C(struct SkitScript *script)
{
    GameState_SetLockFlags(script->gs, script->cmd->arg1);
    Sub_080B06EC(script);
    return 0;
}

// 0x080B0D28
s32 Sub_080B0D28(struct SkitScript *script)
{
    GameState_ClearLockFlags(script->gs, script->cmd->arg1);
    Sub_080B06EC(script);
    return 0;
}

// 0x080B0D44
s32 Sub_080B0D44(struct SkitScript *script)
{
    Sub_0803044C(script->gs, script->cmd->arg1, script->cmd->arg2);
    Sub_080B06EC(script);
    return 0;
}

// 0x080B0D64
// Shows or hides an actor
s32 Sub_080B0D64(struct SkitScript *script)
{
    struct Enemy *partner = *script->partner;
    bool8 hidden = script->cmd->arg2 != 0;
    struct SpriteObj *sprite;

    switch (script->cmd->arg1)
    {
    case 1:
        sprite = *script->signs[0];
        break;
    case 2:
        sprite = *script->signs[1];
        break;
    case 3:
        sprite = *script->gems[0];
        break;
    case 4:
        sprite = *script->gems[1];
        break;
    case 5:
        sprite = *script->items[0];
        break;
    case 6:
        sprite = *script->items[1];
        break;
    default:
        Sub_080ABD10(partner, hidden);
        Sub_080B06EC(script);
        return 0;
    }
    sprite->hidden = hidden;
    Sub_080B06EC(script);
    return 1;
}

// 0x080B0DEC
s32 Sub_080B0DEC(struct SkitScript *script)
{
    Sub_08030190(script->gs, script->cmd->arg1, script->cmd->arg2);
    Sub_080B06EC(script);
    return 0;
}

// 0x080B0E10
s32 Sub_080B0E10(struct SkitScript *script)
{
    struct SpriteObj *sprite = *script->signs[0];

    sprite->x = script->cmd->arg1;
    sprite->y = script->cmd->arg2;
    Sub_080B06EC(script);
    return 0;
}

// 0x080B0E2C
s32 Sub_080B0E2C(struct SkitScript *script)
{
    struct SpriteObj *sprite = *script->signs[1];

    sprite->x = script->cmd->arg1;
    sprite->y = script->cmd->arg2;
    Sub_080B06EC(script);
    return 0;
}

// 0x080B0E48
// Fades to black
s32 Sub_080B0E48(struct SkitScript *script)
{
    Sub_08019084(-1, (s8)script->cmd->arg1, 0, 16, 0);
    Sub_08019B54(0);
    Sub_080B06EC(script);
    script->isFadedOut = TRUE;
    return 0;
}

// 0x080B0E80
// Fades in from black
s32 Sub_080B0E80(struct SkitScript *script)
{
    Sub_08019084(-1, (s8)script->cmd->arg1, 16, 0, 0);
    Sub_08019B54(0);
    Sub_080B06EC(script);
    script->isFadedOut = FALSE;
    GameState_ClearLockFlags(script->gs, 4);
    return 0;
}

// 0x080B0EC4
// Fades to white
s32 Sub_080B0EC4(struct SkitScript *script)
{
    Sub_08019084(-1, (s8)script->cmd->arg1, 0, 16, 0xFFFF);
    Sub_08019B54(0);
    Sub_080B06EC(script);
    script->isFadedOut = TRUE;
    return 0;
}

// 0x080B0F04
// Fades in from white
s32 Sub_080B0F04(struct SkitScript *script)
{
    Sub_08019084(-1, (s8)script->cmd->arg1, 16, 0, 0xFFFF);
    Sub_08019B54(0);
    Sub_080B06EC(script);
    script->isFadedOut = FALSE;
    GameState_ClearLockFlags(script->gs, 4);
    return 0;
}

// 0x080B0F4C
// Waits for the fade
s32 Sub_080B0F4C(struct SkitScript *script)
{
    s32 level;

    if (script->isFadedOut == TRUE && Sub_08019928() == 1)
        GameState_SetLockFlags(script->gs, 4);
    level = Sub_08019B78();
    Sub_080199F0(0x1B0, 16, level, 0);
    if (!Sub_08019B88())
        Sub_080B06EC(script);
    return 0;
}

// 0x080B0F98
// The gems fly off one after the other
s32 Sub_080B0F98(struct SkitScript *script)
{
    struct SpriteObj *gem1 = *script->gems[0];
    struct SpriteObj *gem2 = *script->gems[1];
    s32 dx;

    switch (script->step)
    {
    case 0:
        if (script->timer < ARRAY_COUNT(gUnk_0841E708))
        {
            gem1->x += gUnk_0841E708[script->timer][0];
            gem1->y += gUnk_0841E708[script->timer][1];
            if (script->timer == 0)
            {
                Sub_08029E54(0x3E);
                RumbleMgr_StartPattern(4, 10);
            }
            if (script->timer == 15)
                Sub_08029E54(0x10B);
        }
        if (script->timer >= 16)
        {
            dx = gUnk_0841E708[script->timer - 16][0];
            gem2->x -= dx;
            gem2->y += gUnk_0841E708[script->timer - 16][1];
            if (script->timer == 16)
            {
                Sub_08029E54(0x3E);
                RumbleMgr_StartPattern(4, 10);
            }
            if (script->timer == 31)
                Sub_08029E54(0x10B);
        }
        if (++script->timer >= ARRAY_COUNT(gUnk_0841E708) + 16)
        {
            script->timer = 0;
            script->step++;
        }
        break;
    case 1:
        gem1->hidden = TRUE;
        gem2->hidden = TRUE;
        script->timer = 0;
        script->step++;
        break;
    case 2:
        if (++script->timer >= 30)
        {
            script->timer = 0;
            script->step = 3;
        }
        break;
    case 3:
        Sub_080B06EC(script);
        break;
    }
    return 0;
}

// 0x080B1098
s32 Sub_080B1098(struct SkitScript *script)
{
    struct SkitSparks *sparks = Task_GetArg(Task_CreateWithData((TaskFunc)Sub_080B10C4, sizeof(struct SkitSparks), 0x1802));

    sparks->gs = script->gs;
    Sub_080B06EC(script);
    return 0;
}

// 0x080B10C4
void Sub_080B10C4(struct Task *task, struct SkitSparks *sparks)
{
    s32 i;

    for (i = 0; i < ARRAY_COUNT(gUnk_0841E7B4); i++)
    {
        if (sparks->timer == gUnk_0841E7B4[i][2])
        {
            sparks->sprites[i] = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_0841E824, gUnk_0841E7B4[i][0], gUnk_0841E7B4[i][1], 0x96);
            SET_TILE(sparks->sprites[i], 0xCC);
            SpriteAnim_Start(sparks->sprites[i], 0, 0);
        }
        if (sparks->sprites[i] != NULL)
        {
            SpriteAnim_Update(sparks->sprites[i], gUnk_0841E808);
            if (sparks->sprites[i]->anim.event == ANIM_EVENT_END)
                Sub_080B06C8(&sparks->sprites[i]);
        }
    }
    if (++sparks->timer == 100)
        Task_DestroyWithData(task);
}

// 0x080B117C
void Sub_080B117C(struct Task *task, struct SkitSparks *sparks)
{
    s32 i;

    for (i = 0; i < ARRAY_COUNT(gUnk_0841E7B4); i++)
    {
        if (sparks->sprites[i] != NULL)
            Sub_080B06C8(&sparks->sprites[i]);
    }
    Task_DestroyWithData(task);
}

// 0x080B11AC
// Shakes the screen
s32 Sub_080B11AC(struct SkitScript *script)
{
    Sub_08010A64(script->cmd->arg1, 2, script->cmd->arg2, 0);
    Sub_080B06EC(script);
    return 0;
}

// 0x080B11CC
// Starts an animation of the partner
s32 Sub_080B11CC(struct SkitScript *script)
{
    Sub_080ABF0C(*script->partner, script->cmd->arg1);
    Sub_080B06EC(script);
    return 0;
}

// 0x080B11EC
// Calls a script
s32 Sub_080B11EC(struct SkitScript *script)
{
    script->returnCmd = (const struct SkitCmd *)script->cmd->arg2;
    script->cmd = (const struct SkitCmd *)script->cmd->arg1;
    return 1;
}

// 0x080B11FC
s32 Sub_080B11FC(struct SkitScript *script)
{
    script->cmd = script->returnCmd;
    return 0;
}

// 0x080B1204
// Loads the picture behind the scene, or scrolls it up
s32 Sub_080B1204(struct SkitScript *script)
{
    if (script->cmd->arg1 == 0)
    {
        switch (script->step)
        {
        case 0:
            Bg_InitFromTemplate(&gUnk_0841E998);
            Sub_08048714(3, gUnk_0841DEBC, 0, 0, FALSE);
            Sub_08048714(3, gUnk_0841E23C, 0, 0, TRUE);
            Sub_08018E94(gUnk_0841DE9C, 0x50, 0x20);
            script->step++;
            break;
        case 1:
            if (!Sub_080486FC())
            {
                Bg_ShowAndSync(3);
                Sub_080B06EC(script);
            }
            break;
        }
    }
    else
    {
        Sub_080B1394(280, 90);
        Sub_080B13D0();
        Sub_080B06EC(script);
    }
    return 0;
}

// 0x080B1298
// Waits for the picture to stop
s32 Sub_080B1298(struct SkitScript *script)
{
    if (Task_FindByFunc((TaskFunc)Sub_080B1400) == NULL)
        Sub_080B06EC(script);
    return 0;
}

// 0x080B12B8
s32 Sub_080B12B8(struct SkitScript *script)
{
    switch (script->step)
    {
    case 0:
        script->task = Sub_08067374(script->gs, 1, 12, 1, 60);
        script->timer = 0;
        script->step++;
        break;
    case 1:
        if (++script->timer >= 56)
        {
            Sub_08067328(script->task, TRUE);
            GameState_SetLockFlags(script->gs, 4);
            Sub_08019084(-1, -2, 0, 16, 0);
            Sub_08029DF4(2);
            script->step++;
        }
        break;
    case 2:
        if (!Sub_08019B88() && Sub_08029E18() == TRUE)
            script->step++;
        break;
    case 3:
        if (Sub_0806D5F8(script->gs))
        {
            Sub_0806D59C(script->gs, 14, NULL);
            Sub_08018EDC(0, 0, 0x400);
            Sub_080B06EC(script);
        }
        break;
    }
    return 0;
}

// 0x080B1370
s32 Sub_080B1370(struct SkitScript *script)
{
    Sub_08030190(script->gs, 156, 109);
    Sub_0802140C(script->gs, 74);
    Sub_080B06EC(script);
    return 1;
}

// ---------------------------------------------------------------- Picture

// 0x080B1394
void Sub_080B1394(u16 distance, s32 frames)
{
    struct SkitScroll *scroll = Alloc(sizeof(struct SkitScroll));

    if (scroll != NULL)
    {
        scroll->frames = frames;
        scroll->target = distance << 8;
        scroll->speed = Div(scroll->target, frames);
        Task_Create((TaskFunc)Sub_080B1400, scroll, 0x1801);
    }
}

// 0x080B13D0
void Sub_080B13D0(void)
{
    struct SkitBlink *blink = Alloc(sizeof(struct SkitBlink));

    if (blink != NULL)
    {
        blink->timer = 0;
        blink->isLit = FALSE;
        blink->isLast = FALSE;
        Task_Create((TaskFunc)Sub_080B143C, blink, 0x1801);
    }
}

// 0x080B1400
void Sub_080B1400(struct Task *task, struct SkitScroll *scroll)
{
    if (scroll->frames != 0)
    {
        Bg_ChangeY(3, scroll->speed, 1);
        scroll->frames--;
    }
    else
    {
        Bg_ChangeY(3, scroll->target, 0);
        Free(scroll);
        Task_Destroy(task);
    }
}

// 0x080B143C
void Sub_080B143C(struct Task *task, struct SkitBlink *blink)
{
    if (++blink->timer > 5)
    {
        blink->timer = 0;
        blink->isLit ^= 1;
        if (!Sub_08019B88())
        {
            if (blink->isLast)
            {
                Free(blink);
                Task_Destroy(task);
            }
            else
            {
                if (blink->isLit)
                    Sub_08018EDC(gUnk_0841DE9C[5], 0x5B, 6);
                else
                    Sub_08018E94(gUnk_0841DE9C, 0x50, 0x20);
                Sub_08018FC4();
            }
        }
        else
        {
            // Only change what the fade works on
            if (blink->isLit)
                CPU_FILL_16(gUnk_0841DE9C[5], gUnk_02034D0A, 6)
            else
                CpuSet(gUnk_0841DE9C, gUnk_02034CF4, 16);
            blink->isLast = TRUE;
        }
    }
}

// 0x080B14F0
void Sub_080B14F0(void)
{
    struct Task *task;

    task = Task_FindByFunc((TaskFunc)Sub_080B1400);
    if (task != NULL)
    {
        Free(Task_GetArg(task));
        Task_Destroy(task);
    }
    task = Task_FindByFunc((TaskFunc)Sub_080B143C);
    if (task != NULL)
    {
        Free(Task_GetArg(task));
        Task_Destroy(task);
    }
}

// ---------------------------------------------------------------- Skipping

// 0x080B1534
// Checks whether Start skips the scene
bool8 Sub_080B1534(struct SkitScript *script)
{
    if (!Sub_08019B88() && *script->canSkip && !script->isSkipping && Input_GetKeyState()->pressed & 8)
    {
        switch (script->id)
        {
        case 1:
            if (!script->skipLocked)
            {
                script->cmd = gUnk_08419ACC;
                script->skipLocked = TRUE;
                GameState_SetLockFlags(script->gs, 4);
                script->state = SKIT_JUMP_START;
                return TRUE;
            }
            break;
        case SKIT_STORY:
            switch (Sub_080B6F6C())
            {
            case 0:
                Sub_080B14F0();
                break;
            case 1:
                if (!script->skipLocked)
                {
                    script->cmd = gUnk_0841A390;
                    script->skipLocked = TRUE;
                    GameState_SetLockFlags(script->gs, 4);
                    script->state = SKIT_JUMP_START;
                    return TRUE;
                }
                break;
            }
            break;
        }
        script->state = SKIT_SKIP;
        return TRUE;
    }
    return FALSE;
}

// 0x080B15E0
// Stops everything the script has started, FALSE while the sparks are left
bool8 Sub_080B15E0(struct SkitScript *script)
{
    struct SpriteObj *gem1;
    struct SpriteObj *gem2;
    struct Task *task = Task_FindByFunc((TaskFunc)Sub_080B10C4);

    if (task != NULL)
    {
        Task_SetFunc(task, (TaskFunc)Sub_080B117C);
        return FALSE;
    }
    Sub_08029E54(0xBB);
    Sub_08029E54(0xBC);
    Sub_08029E54(0xBD);
    Sub_08029E54(0xBE);
    Sub_08010A64(0, -1, 0, 0);
    gem1 = *script->gems[0];
    gem2 = *script->gems[1];
    gem1->hidden = TRUE;
    gem2->hidden = TRUE;
    if (script->hasBackdrop)
    {
        script->hasBackdrop = FALSE;
        Sub_080C0B08();
    }
    Sub_08067338();
    RumbleMgr_StopAll();
    return TRUE;
}

// 0x080B1658
// Starts the rumble
s32 Sub_080B1658(struct SkitScript *script)
{
    switch (script->cmd->arg1)
    {
    case 0:
        RumbleMgr_StartPattern(1, 250);
        RumbleMgr_StartPattern(4, 100);
        break;
    case 1:
        RumbleMgr_StartPattern(4, 10);
        break;
    }
    Sub_080B06EC(script);
    return 0;
}

// 0x080B1694
// The player and the partner sink with the item
s32 Sub_080B1694(struct SkitScript *script)
{
    struct Enemy *partner = *script->partner;
    struct SpriteObj *item1 = *script->items[0];
    struct SpriteObj *item2 = *script->items[1];
    struct MapOffset pos;
    s16 dy;
    s32 isOdd;

    Sub_080117BC(script->gs, &pos);
    switch (script->step)
    {
    case 0:
        if (item1->y >= 104)
        {
            Sub_08029E54(0x12);
            script->timer = 10;
            script->step++;
        }
        else
        {
            Sub_08029E54(9);
            script->fall += 8;
            dy = script->fall >> 4;
            script->fall &= 15;
            item1->y += dy;
            Sub_08030190(script->gs, pos.x, pos.y + dy);
            partner->pos.y += dy;
        }
        break;
    case 1:
        isOdd = script->timer & 1;
        dy = -1;
        if (!isOdd)
            dy = 1;
        item1->y += dy;
        Sub_08030190(script->gs, pos.x, pos.y + dy);
        partner->pos.y += dy;
        if (--script->timer == 0)
        {
            item1->hidden = TRUE;
            item2->hidden = TRUE;
            script->step++;
        }
        break;
    case 2:
        script->unk92 = 0;
        script->unk93 = 1;
        script->timer = 30;
        script->step++;
        break;
    case 3:
        if (--script->timer == 0)
            Sub_080B06EC(script);
        break;
    }
    return 0;
}

// 0x080B17AC
// The state after Sub_080B1694
void Sub_080B17AC(struct SkitScript *script)
{
    struct Enemy *partner = *script->partner;
    struct SpriteObj *item1 = *script->items[0];
    struct SpriteObj *item2 = *script->items[1];
    struct MapOffset pos;

    Sub_080117BC(script->gs, &pos);
    pos.y = 108;
    Sub_08030190(script->gs, pos.x, pos.y);
    partner->pos.y = 94;
    item1->hidden = TRUE;
    item2->hidden = TRUE;
    script->unk92 = 0;
    script->unk93 = 1;
    script->timer = 0;
    Sub_080ABF0C(partner, 7);
}

// 0x080B1820
s32 Sub_080B1820(struct SkitScript *script)
{
    struct MapOffset pos;

    Sub_080117BC(script->gs, &pos);
    Sub_0807F324(pos.x, pos.y - 24);
    Sub_080B06EC(script);
    return 0;
}
