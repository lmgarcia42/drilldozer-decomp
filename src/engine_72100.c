#include "engine_72100.h"

#define ENEMY_TYPE_CARRIER_POS    0x94          // room object

#define LOCK_ALL                  0xFFFF

#define TASK_PRIORITY_SCENE       0x1801

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void Sub_0800CCA4(struct GameState *gs, u32 roomId, u32 warpId, const struct MapOffset *pos, void *callback);
extern void Sub_0800E044(struct GameState *gs, struct MapOffset *out);
extern void Sub_0800E2A8(struct GameState *gs, const struct MapOffset *pos);
extern void Sub_0800FCE4(struct GameState *gs, struct MapRect *out);
extern void Sub_0800FDC0(struct GameState *gs, const struct MapRect *rect);
extern bool32 Sub_0800FDFC(struct GameState *gs, struct MapRect *out);
extern void Sub_0800FE28(struct GameState *gs, const struct MapRect *rect);
extern void Sub_0800FE34(struct GameState *gs);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern void Sub_08011728(struct GameState *gs, s16 *outX, s16 *outY);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_080118BC(struct GameState *gs, u32 hide);
extern void Sub_0801199C(struct GameState *gs, u32 direction);
extern bool32 Sub_08012884(u32 paletteId);
extern void Sub_08018F3C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5);
extern void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_080191F0(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
extern void Sub_08019B54(s32 arg);
extern u8 Sub_08019B88(void);
extern void Sub_08019D9C(s32 offset, s32 count, s32 level, s32 color);
extern void Sub_0801FBF4(struct GameState *gs, u8 *outState);
extern void Sub_08020E54(s32 paletteId);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern void Sub_08029B20(u16 song);
extern void Sub_08029DF4(u8 speed);
extern bool8 Sub_08029E18(void);
extern bool8 Sub_08029F68(void);
extern void Sub_0802A180(void);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern void Sub_08030190(struct GameState *gs, s16 x, s16 y);
extern void Sub_0803044C(struct GameState *gs, s32 x, s32 y);
extern void Sub_080554E8(struct GameState *gs);
extern void Sub_0806AC1C(struct GameState *gs, s32 map);
extern void Sub_0806AC7C(struct GameState *gs, s32 map);
extern void Sub_080720D4(struct GameState *gs, s32 typeId);
extern void Sub_08076330(struct GameState *gs);
extern void Sub_0807E4DC(void);
extern void Sub_0808D354(struct Enemy *carrier, s32 command);
extern s32 Sub_0808D370(struct Enemy *carrier);
extern void Sub_0808F38C(struct Enemy *carrier);
extern void Sub_0808F924(struct Enemy *rider, s32 command);
extern void Sub_0808FA18(struct Enemy *rider, s32 arg1, s32 arg2);
extern void Sub_0808FA50(struct Enemy *rider, s16 x, s16 y);
extern void Sub_0808FA7C(struct Enemy *rider, s16 x, s16 y);
extern struct Enemy *Sub_080C1BD0(struct GameState *gs, u32 typeId, u32 param, s16 x, s16 y);
extern void Sub_080C1C14(struct Enemy *capsule);
extern void Sub_080C1C1C(struct Enemy *capsule, const struct MapOffset *pos);
extern void Sub_080C1C84(struct Enemy *capsule, s32 arg1);
extern u32 Sub_080C1E58(struct Enemy *capsule);
extern void Sub_080C1EE0(struct Enemy *capsule, s32 arg1);
extern void Sub_080C1F34(void);
extern void Sub_080EDB80(struct GameState *gs, s32 arg1, s32 arg2);
extern void Sub_080EDBA8(void);
extern void Sub_080EDBE8(s32 arg0);

// ---------------------------------------------------------------- Boss intro

// 0x08072100
void Sub_08072100(struct BossIntro *intro)
{
    intro->step++;
    intro->subStep = 0;
    intro->timer = 0;
}

// 0x08072110
s32 Sub_08072110(struct BossIntro *intro)
{
    switch (intro->subStep)
    {
    case 0:
        Sub_0801199C(intro->gs, 3);
        Sub_0802140C(intro->gs, 1);
        intro->subStep++;
        break;
    case 1:
        Sub_08072100(intro);
        break;
    }
    return 0;
}

// 0x08072148
s32 Sub_08072148(struct BossIntro *intro)
{
    struct Vec2s pos;

    switch (intro->subStep)
    {
    case 0:
        Sub_08011A20(intro->gs, 0);
        intro->subStep++;
        break;
    case 1:
        Sub_0800E044(intro->gs, (struct MapOffset *)&pos);
        pos.x += 64;
        Sub_080675B8(intro->gs, &pos, 2);
        intro->subStep++;
        break;
    case 2:
        if (Sub_08067608())
            Sub_08072100(intro);
        break;
    }
    return 0;
}

// 0x080721A8
s32 Sub_080721A8(struct BossIntro *intro)
{
    switch (intro->subStep)
    {
    case 0:
    case 40:
        Sub_0802140C(intro->gs, 0);
        break;
    case 20:
        Sub_0802140C(intro->gs, 1);
        break;
    case 60:
        Sub_0801199C(intro->gs, 2);
        Sub_08072100(intro);
        return 0;
    }
    intro->subStep++;
    return 0;
}

// 0x080721F8
s32 Sub_080721F8(struct BossIntro *intro)
{
    struct MapOffset pos;

    switch (intro->subStep)
    {
    case 0:
        if (++intro->timer > 20)
        {
            intro->timer = 0;
            intro->subStep++;
        }
        break;
    case 1:
        if (++intro->timer > 20)
        {
            Sub_080554E8(intro->gs);
            Sub_080484E4(intro->gs, 0, 2, &pos);
            ENEMY_WORK(Sub_0801B298(intro->gs, ENEMY_TYPE_BOSS, 0, pos.x, pos.y), EnemyBoss)->waiting = 1;
            Sub_08029E54(70);
            Sub_0802140C(intro->gs, 1);
            intro->timer = 0;
            intro->subStep++;
        }
        break;
    case 2:
        if (++intro->timer > 30)
        {
            Sub_0802140C(intro->gs, 6);
            intro->timer = 0;
            intro->subStep++;
        }
        break;
    case 3:
        Sub_0803044C(intro->gs, -4, 0);
        if (++intro->timer > 10)
        {
            Sub_0801199C(intro->gs, 3);
            Sub_0802140C(intro->gs, 1);
            intro->timer = 0;
            intro->subStep++;
        }
        break;
    case 4:
        if (++intro->timer > 15)
            intro->subStep++;
        break;
    default:
        Sub_08072100(intro);
        break;
    }
    return 0;
}

// 0x080722EC
s32 Sub_080722EC(struct BossIntro *intro)
{
    struct MapOffset pos;

    switch (intro->subStep)
    {
    case 0:
        Sub_0800E044(intro->gs, &pos);
        GameState_InitStickyLockFlags(intro->gs, 1);
        Sub_0806B820(intro->gs, gUnk_08361510[intro->dialog]);
        intro->dialog++;
        intro->subStep++;
        break;
    case 1:
        if (!Sub_0806B864())
        {
            GameState_ResetStickyLockFlags(intro->gs);
            GameState_SetLockFlags(intro->gs, 1);
            intro->subStep++;
        }
        break;
    case 2:
        Sub_08072100(intro);
        break;
    }
    return 0;
}

// 0x08072364
s32 Sub_08072364(struct BossIntro *intro)
{
    switch (intro->subStep)
    {
    case 0:
        Sub_08029E54(253);
        intro->subStep++;
        break;
    case 1:
        if (!Sub_08029F68())
            Sub_08072100(intro);
        break;
    }
    return 0;
}

// 0x0807239C
s32 Sub_0807239C(struct BossIntro *intro)
{
    switch (intro->subStep)
    {
    case 0:
        intro->subStep = 1;
        break;
    case 1:
        Sub_08011A20(intro->gs, 1);
        Sub_0800B6CC(intro->gs, 12, 0);
        if (intro->skippable == TRUE)
        {
            Sub_080EDBA8();
            intro->skippable = FALSE;
        }
        return 1;
    }
    return 0;
}

// 0x080723E0
s32 Sub_080723E0(struct BossIntro *intro)
{
    struct MapOffset cam;
    struct MapOffset pos;

    Sub_0800E044(intro->gs, &cam);
    switch (intro->subStep)
    {
    case 0:
        intro->capsulePos.x.part.pixel = cam.x + 102;
        intro->capsulePos.y.part.pixel = cam.y - 32;
        intro->capsule = Sub_080C1BD0(intro->gs, ENEMY_TYPE_ITEM_CAPSULE, 0, intro->capsulePos.x.part.pixel, intro->capsulePos.y.part.pixel);
        Sub_0802140C(intro->gs, 2);
        intro->subStep++;
        break;
    case 1:
        intro->capsulePos.y.fixed += 0x10000;
        Sub_08012BAC(&pos, intro->capsulePos.x.part.pixel, intro->capsulePos.y.part.pixel);
        Sub_080C1C1C(intro->capsule, &pos);
        if (intro->capsulePos.y.part.pixel >= cam.y + 48)
            intro->subStep++;
        break;
    case 2:
        Sub_08072100(intro);
        break;
    }
    return 0;
}

// 0x0807247C
s32 Sub_0807247C(struct BossIntro *intro)
{
    switch (intro->subStep)
    {
    case 0:
        if (++intro->timer > 60)
        {
            Sub_08012884(Sub_080C1E58(intro->capsule));
            Sub_080C1C14(intro->capsule);
            intro->subStep++;
        }
        else if (intro->timer > 30)
        {
            Sub_080C1EE0(intro->capsule, intro->timer & 1);
        }
        break;
    case 1:
        Sub_08072100(intro);
        break;
    }
    return 0;
}

// 0x080724D0
void Sub_080724D0(struct Task *task, struct BossIntro *intro)
{
    s32 done = 0;

    if (!intro->skipping)
        done = gUnk_08361528[intro->step](intro);
    if (done == 1 || intro->finished == TRUE)
    {
        GameState_ClearLockFlags(intro->gs, 1);
        Sub_080720D4(intro->gs, ENEMY_TYPE_BOSS);
        Task_DestroyWithData(task);
    }
    else if (!intro->skipping && intro->skippable == TRUE)
    {
        if (GameState_GetKeys(intro->gs)->pressed & 8)
        {
            intro->skipping = TRUE;
            Sub_080725BC(intro);
        }
    }
}

// 0x0807254C
void Sub_0807254C(struct GameState *gs)
{
    struct BossIntro *intro;

    Sub_0800B3BC(gs, 1);
    Sub_08029DF4(4);
    GameState_SetLockFlags(gs, 1);
    Sub_08010E10(gs);
    Sub_0800B380(gs, 0);
    intro = Task_GetArg(Task_CreateWithData((TaskFunc)Sub_080724D0, sizeof(struct BossIntro), 0x3003));
    intro->gs = gs;
    if (Sub_0800B6CC(gs, 12, 2) || GameState_HasClearKey(gs) == TRUE)
    {
        intro->skippable = TRUE;
        Sub_080EDB80(gs, 15, 0x3F0);
    }
}

// 0x080725BC
void Sub_080725BC(struct BossIntro *intro)
{
    struct BossIntroSkip *skip = AllocZeroed(sizeof(struct BossIntroSkip));

    skip->gs = intro->gs;
    skip->intro = intro;
    GameState_SetLockFlags(intro->gs, LOCK_ALL);
    Task_Create((TaskFunc)Sub_080725F0, skip, 0x6000);
}

// 0x080725F0
void Sub_080725F0(struct Task *task, struct BossIntroSkip *skip)
{
    s32 searchPos;
    struct MapOffset pos;
    struct Enemy *enemy;

    if (GameState_AreTasksStopped(skip->gs))
    {
        Free(skip);
        Task_Destroy(task);
        return;
    }
    switch (skip->step)
    {
    case 0:
        Sub_0801A004();
        Sub_08018F3C(0, 0, 0x400, 0, 1, 0);
        skip->step++;
        break;
    case 1:
        Sub_08019B54(1);
        Sub_0802A180();
        Sub_080EDBA8();
        skip->step++;
        break;
    case 2:
        Sub_0806405C();
        searchPos = 0;
        while ((enemy = Sub_0801BC0C(&searchPos, ENEMY_TYPE_CAPSULE_LIFT)) != NULL)
            Sub_0801B1C4(enemy);
        searchPos = 0;
        enemy = Sub_0801BC0C(&searchPos, ENEMY_TYPE_ITEM_CAPSULE);
        if (enemy != NULL)
        {
            Sub_08012884(Sub_080C1E58(enemy));
            Sub_0801B1C4(enemy);
        }
        Sub_080117BC(skip->gs, &pos);
        Sub_08030190(skip->gs, 122, pos.y);
        Sub_0801199C(skip->gs, 3);
        Sub_0802140C(skip->gs, 1);
        Sub_0800E044(skip->gs, &pos);
        pos.x = 0;
        Sub_0800E2A8(skip->gs, &pos);
        searchPos = 0;
        enemy = Sub_0801BC0C(&searchPos, ENEMY_TYPE_BOSS);
        if (enemy == NULL)
        {
            Sub_080484E4(skip->gs, 0, 2, &pos);
            enemy = Sub_0801B298(skip->gs, ENEMY_TYPE_BOSS, 0, pos.x, pos.y);
            ENEMY_WORK(enemy, EnemyBoss)->waiting = 1;
        }
        ENEMY_WORK(enemy, EnemyBoss)->skipIntro = 1;
        skip->step++;
        break;
    case 3:
        Sub_08019B54(0);
        Sub_08019084(-1, -4, 16, 0, 0);
        GameState_ResetStickyLockFlags(skip->gs);
        GameState_ClearLockFlags(skip->gs, LOCK_ALL);
        Sub_08011A20(skip->gs, 1);
        Sub_08010E20(skip->gs);
        Sub_0800B380(skip->gs, 1);
        skip->step++;
        break;
    default:
        if (!Sub_08019B88())
        {
            skip->intro->finished = TRUE;
            Sub_08010E10(skip->gs);
            Sub_0800B380(skip->gs, 0);
            Free(skip);
            Task_Destroy(task);
        }
        break;
    }
}

// ---------------------------------------------------------------- Carrier scene

// 0x0807278C
void Sub_0807278C(struct CarrierScene *scene)
{
    scene->step++;
    scene->subStep = 0;
    scene->flashStep = 0;
}

// 0x0807279C
void Sub_0807279C(struct CarrierScene *scene)
{
    if (scene->skippable)
    {
        Sub_080EDB80(scene->gs, 12, 0xA4);
        Sub_080EDBE8(0);
    }
}

// 0x080727BC
s32 Sub_080727BC(struct CarrierScene *scene)
{
    struct EnemySpawn spawn;
    s32 searchPos;
    struct MapOffset pos;
    u32 index;

    switch (scene->subStep)
    {
    case 0:
        searchPos = 0;
        index = Sub_08012310(scene->gs, ENEMY_TYPE_CARRIER_POS, &searchPos, 0, 0);
        Sub_08012710(scene->gs, index, &spawn);
        pos = (struct MapOffset) {spawn.x, spawn.y};
        Sub_08012C08(&scene->area, &pos, 16, 16);
        scene->subStep++;
        break;
    case 1:
        if (!Sub_0800B234(scene->gs, 0x40))
        {
            Sub_080117BC(scene->gs, &pos);
            if (Sub_08012D40(&scene->area, &pos))
            {
                Sub_08029DF4(1);
                Sub_0806763C(scene->gs, 1, 0);
                Sub_08067440(scene->gs);
                Sub_0802FF64(scene->gs, 21);
                Sub_0802140C(scene->gs, 87);
                GameState_SetLockFlags(scene->gs, 0x41);
                Sub_0807278C(scene);
            }
        }
        break;
    case 2:
        break;
    }
    return 0;
}

// 0x0807288C
s32 Sub_0807288C(struct CarrierScene *scene)
{
    struct EnemySpawn spawn;
    struct MapOffset pos;
    struct EnemyCarrier *carrier;

    if (scene->subStep == 0)
    {
        Sub_080117BC(scene->gs, &pos);
        spawn.param = 0;
        spawn.x = pos.x + 156;
        spawn.y = pos.y - 32;
        spawn.type = ENEMY_TYPE_BOSS_CARRIER;
        spawn.index = ENEMY_INDEX_NONE;
        scene->carrier = Sub_0801B188(scene->gs, &spawn, NULL);
        carrier = ENEMY_WORK(scene->carrier, EnemyCarrier);
        scene->rider = carrier->rider;
        Sub_0807278C(scene);
    }
    return 0;
}

// 0x080728DC
s32 Sub_080728DC(struct CarrierScene *scene)
{
    switch (scene->subStep)
    {
    case 0:
        scene->canSkip = TRUE;
        Sub_0807279C(scene);
        scene->timer = 0;
        scene->subStep++;
        break;
    case 1:
        Sub_0803044C(scene->gs, 2, 0);
        if (++scene->timer > 72)
        {
            scene->timer = 0;
            Sub_0807278C(scene);
            Sub_08029E54(135);
        }
        break;
    case 2:
        break;
    }
    return 0;
}

// 0x08072930 (flashes until told to stop)
s32 Sub_08072930(struct CarrierScene *scene)
{
    switch (scene->flashStep)
    {
    case 0:
        if (!scene->flashing)
            return 1;
        Sub_08019084(-1, 1, 0, 5, 0x2E5F);
        Sub_08010A64(3, 1, 10, 1);
        scene->flashStep++;
        break;
    case 1:
        if (!Sub_08019B88())
        {
            Sub_08019084(-1, 1, 5, 0, 0x2E5F);
            scene->flashStep++;
        }
        // fall through
    case 2:
        if (!Sub_08019B88())
        {
            if (!scene->flashing)
                return 1;
            scene->flashStep = 0;
        }
        break;
    }
    return 0;
}

// 0x080729C4
s32 Sub_080729C4(struct CarrierScene *scene)
{
    struct MapOffset cam;
    s32 flashDone;
    s32 dx;
    s32 dy;
    s32 left;
    s32 top;

    Sub_0800E044(scene->gs, &cam);
    Sub_0803044C(scene->gs, 2, 0);
    flashDone = Sub_08072930(scene);
    switch (scene->subStep)
    {
    case 0:
        Sub_0808FA50(scene->rider, cam.x - 32, cam.y + 40);
        Sub_0808F924(scene->rider, 1);
        Sub_0808F924(scene->rider, 5);
        scene->flashing = TRUE;
        scene->subStep++;
        break;
    case 1:
        Sub_0808FA18(scene->rider, 6, 0);
        if (scene->rider->pos.x >= cam.x + 120)
        {
            Sub_0808D354(scene->carrier, 1);
            Sub_08029E54(48);
            scene->subStep++;
        }
        break;
    case 2:
        Sub_0808FA18(scene->rider, 6, 0);
        if (scene->rider->pos.x >= cam.x + 272)
        {
            Sub_0808F924(scene->rider, 0);
            Sub_0808F924(scene->rider, 6);
            scene->subStep++;
        }
        break;
    case 3:
        if (Sub_0808D370(scene->carrier) != 1)
        {
            scene->flashing = FALSE;
            scene->subStep++;
        }
        break;
    case 4:
        if (flashDone)
        {
            dx = cam.x;
            left = scene->carrier->pos.x - 240;
            dx -= left;
            dy = cam.y;
            top = scene->carrier->pos.y - 80;
            dy -= top;
            Sub_0801C258(scene->carrier, dx, dy);
            Sub_0808FA7C(scene->rider, scene->carrier->pos.x, scene->carrier->pos.y);
            Sub_0808F924(scene->rider, 1);
            Sub_0807278C(scene);
        }
        break;
    }
    return 0;
}

// 0x08072B08
s32 Sub_08072B08(struct CarrierScene *scene)
{
    struct Vec2s pos;

    switch (scene->subStep)
    {
    case 0:
        Sub_08011A20(scene->gs, 0);
        Sub_0800E044(scene->gs, (struct MapOffset *)&pos);
        pos.x += 104;
        Sub_080675B8(scene->gs, &pos, 2);
        Sub_0802A0B0(48);
        scene->subStep++;
        break;
    case 1:
        if (Sub_08067608())
            Sub_0807278C(scene);
        break;
    }
    return 0;
}

// 0x08072B64
s32 Sub_08072B64(struct CarrierScene *scene)
{
    switch (scene->subStep)
    {
    case 0:
        Sub_0808D354(scene->carrier, 3);
        scene->subStep++;
        break;
    case 1:
        if (Sub_0808D370(scene->carrier) == 2)
        {
            scene->timer = 0;
            scene->subStep++;
        }
        break;
    case 2:
        if (++scene->timer > 60)
        {
            Sub_0806B810(scene->gs, 6);
            scene->subStep++;
        }
        break;
    case 3:
        if (!Sub_0806B850())
        {
            scene->canSkip = FALSE;
            if (scene->skippable)
                Sub_080EDBA8();
            Sub_0807278C(scene);
        }
        break;
    }
    return 0;
}

// 0x08072BD8
s32 Sub_08072BD8(struct CarrierScene *scene)
{
    struct MapRect screen;

    Sub_0800B6CC(scene->gs, 14, 0);
    Sub_0806763C(scene->gs, 0, 0);
    Sub_08011A20(scene->gs, 1);
    Sub_0800E014(scene->gs, &screen);
    screen.top -= 32;
    screen.bottom += 32;
    screen.right += 8;
    screen.left -= 8;
    Sub_0800FDC0(scene->gs, &screen);
    Sub_080762F8(scene->gs, 380);
    GameState_ClearLockFlags(scene->gs, 0x41);
    Sub_0800B380(scene->gs, 0);
    Sub_0808D354(scene->carrier, 4);
    Sub_0808F924(scene->rider, 3);
    Sub_0807278C(scene);
    return 0;
}

// 0x08072C60
s32 Sub_08072C60(struct CarrierScene *scene)
{
    switch (scene->subStep)
    {
    case 0:
        if (scene->rider->hitPoints == 0)
        {
            Sub_08029DF4(4);
            scene->subStep++;
        }
        break;
    case 1:
        if (scene->carrier->gs == NULL)
        {
            GameState_SetLockFlags(scene->gs, LOCK_ALL);
            Sub_0801B680();
            Sub_0807E4DC();
            Sub_0807278C(scene);
        }
        break;
    }
    return 0;
}

// 0x08072CB4
s32 Sub_08072CB4(struct CarrierScene *scene)
{
    switch (scene->subStep)
    {
    case 0:
        Sub_0806B810(scene->gs, 8);
        GameState_SetLockFlags(scene->gs, 2);
        scene->subStep++;
        break;
    case 1:
        if (!Sub_0806B850())
        {
            GameState_SetLockFlags(scene->gs, 0x41);
            Sub_0807278C(scene);
        }
        break;
    }
    return 0;
}

// 0x08072CFC (limits a move to the given step)
s16 Sub_08072CFC(s32 step, s32 from, s32 to)
{
    s32 delta = to - from;
    s32 distance = delta;

    if (delta < 0)
        distance = -delta;
    if (distance > step)
    {
        if (to > from)
            return step;
        delta = -step;
    }
    return delta;
}

// 0x08072D24
s32 Sub_08072D24(struct CarrierScene *scene)
{
    struct MapOffset cam;
    struct MapOffset pos;
    s16 dx;
    s16 dy;

    switch (scene->subStep)
    {
    case 0:
        Sub_08019084(0xFFFF, 0, 0, 16, 0);
        Sub_0801B680();
        GameState_ClearLockFlags(scene->gs, 2);
        Sub_0802140C(scene->gs, 93);
        scene->subStep++;
        break;
    case 1:
        if (!Sub_08019B88())
            scene->subStep++;
        break;
    case 2:
        Sub_0800E044(scene->gs, &cam);
        Sub_080117BC(scene->gs, &pos);
        if (pos.x != cam.x + 120 || pos.y != cam.y + 112)
        {
            dx = Sub_08072CFC(2, pos.x, cam.x + 120);
            dy = Sub_08072CFC(1, pos.y, cam.y + 112);
            Sub_0803044C(scene->gs, dx, dy);
        }
        else
        {
            Sub_0807278C(scene);
        }
        break;
    }
    return 0;
}

// 0x08072DF0
s32 Sub_08072DF0(struct CarrierScene *scene)
{
    s16 x;
    s16 y;

    switch (scene->subStep)
    {
    case 0:
        GameState_ClearLockFlags(scene->gs, 8);
        Sub_0802140C(scene->gs, 87);
        Sub_08011728(scene->gs, &x, &y);
        scene->capsule = Sub_080C1BD0(scene->gs, ENEMY_TYPE_ITEM_CAPSULE, 3, x, y - 128);
        scene->timer = y - 128;
        scene->subStep++;
        break;
    case 1:
        Sub_08011728(scene->gs, &x, &y);
        scene->timer += 2;
        {
            struct MapOffset pos = {x, scene->timer};

            Sub_080C1C1C(scene->capsule, &pos);
        }
        if (scene->timer >= y - 48)
        {
            scene->timer = 0;
            scene->subStep++;
        }
        break;
    case 2:
        if (++scene->timer > 120)
        {
            Sub_0800B814(scene->gs, 0, 0);
            Sub_0807343C(scene->gs, scene->capsule, 6);
            return 1;
        }
        break;
    }
    return 0;
}

// 0x08072EB8
void Sub_08072EB8(struct CarrierScene *scene)
{
    s16 dx;
    s16 dy;

    Sub_0800E2A8(scene->gs, &gUnk_08361554);
    Sub_08030190(scene->gs, 715, 256);
    Sub_08011A20(scene->gs, 0);
    dx = 832 - scene->carrier->pos.x;
    dy = 232 - scene->carrier->pos.y;
    Sub_0801C258(scene->carrier, dx, dy);
    Sub_0808FA7C(scene->rider, scene->carrier->pos.x, scene->carrier->pos.y);
    Sub_0808F924(scene->rider, 1);
    Sub_0808F38C(scene->carrier);
    Sub_08010A64(0, 0, 0, 0);
    Sub_0806405C();
    Sub_08067624();
}

// 0x08072F38 (START skips to the fight)
s32 Sub_08072F38(struct CarrierScene *scene)
{
    if (!scene->skippable || !scene->canSkip)
        return 0;
    switch (scene->skipStep)
    {
    case 0:
        if (Input_GetKeyState()->pressed & 8)
        {
            Sub_0806405C();
            Sub_08067624();
            GameState_SetLockFlags(scene->gs, 8);
            Sub_08019084(-1, -2, 0, 16, 0);
            scene->skipStep++;
            break;
        }
        return 0;
    case 1:
        if (!Sub_08019B88())
        {
            Sub_08072EB8(scene);
            GameState_ClearLockFlags(scene->gs, 8);
            Sub_08019084(-1, -2, 16, 0, 0);
            Sub_08019D9C(0, 0x200, 0, 0);
            scene->skipStep++;
        }
        break;
    case 2:
        if (!Sub_08019B88())
        {
            Sub_0807278C(scene);
            scene->step = 6;
            scene->canSkip = FALSE;
            Sub_080EDBA8();
        }
        break;
    }
    return 1;
}

// 0x08073000
void Sub_08073000(struct Task *task, void *arg)
{
    struct CarrierScene *scene = arg;

    if (Sub_08072F38(scene))
        return;
    if (GameState_AreTasksStopped(scene->gs))
        Task_DestroyWithData(task);
    else if (gUnk_08361558[scene->step](scene))
        Task_DestroyWithData(task);
}

// 0x08073048
void Sub_08073048(struct GameState *gs)
{
    struct CarrierScene *scene = AllocZeroed(sizeof(struct CarrierScene));

    Task_Create(Sub_08073000, scene, TASK_PRIORITY_SCENE);
    scene->gs = gs;
    scene->skippable = GameState_HasClearKey(gs) | Sub_0800B6CC(gs, 14, 2);
    scene->canSkip = FALSE;
}

// ---------------------------------------------------------------- Scroll locks

// 0x08073088
void Sub_08073088(struct GameState *gs, s32 speedX, s32 speedY)
{
    u16 x;
    u16 y;

    if (speedX < 0)
        x = -speedX | SPEED_SIGN;
    else
        x = speedX;
    if (speedY < 0)
        y = -speedY | SPEED_SIGN;
    else
        y = speedY;
    Map_SetSpeed(SCROLL_STATE(gs)->layer, x, 2);
    Map_SetSpeed(SCROLL_STATE(gs)->layer, y, 3);
    SCROLL_STATE(gs)->scrollMode = SCROLL_MODE_AUTO;
    Task_Create((TaskFunc)Sub_08073114, gs, TASK_PRIORITY_SCENE);
}

// 0x080730EC
void Sub_080730EC(struct GameState *gs)
{
    Map_SetSpeed(SCROLL_STATE(gs)->layer, 0, 2);
    Map_SetSpeed(SCROLL_STATE(gs)->layer, 0, 3);
    SCROLL_STATE(gs)->scrollMode = SCROLL_MODE_NONE;
    Sub_0800FE34(gs);
}

// 0x08073114
void Sub_08073114(struct Task *task, struct GameState *gs)
{
    struct MapRect screen;

    if (SCROLL_STATE(gs)->scrollMode != SCROLL_MODE_AUTO || GameState_AreTasksStopped(gs) == TRUE)
    {
        Task_Destroy(task);
    }
    else if (Sub_0800B234(gs, 0x10) != TRUE && gs->player != NULL)
    {
        Sub_0800E014(gs, &screen);
        Sub_0800FE28(gs, &screen);
    }
}

// 0x08073160
void Sub_08073160(struct GameState *gs, s32 sides)
{
    struct ScrollLock *lock;

    SCROLL_STATE(gs)->scrollMode = SCROLL_MODE_ONE_WAY;
    lock = AllocZeroed(sizeof(struct ScrollLock));
    lock->gs = gs;
    lock->sides = sides;
    Task_Create((TaskFunc)Sub_0807319C, lock, TASK_PRIORITY_SCENE);
}

// 0x0807318C
void Sub_0807318C(struct GameState *gs)
{
    SCROLL_STATE(gs)->scrollMode = SCROLL_MODE_NONE;
    Sub_0800FE34(gs);
}

// 0x0807319C
void Sub_0807319C(struct Task *task, struct ScrollLock *lock)
{
    struct MapRect screen;
    struct MapRect limits;

    if (SCROLL_STATE(lock->gs)->scrollMode != SCROLL_MODE_ONE_WAY || GameState_AreTasksStopped(lock->gs) == TRUE)
    {
        Free(lock);
        Task_Destroy(task);
    }
    else if (Sub_0800B234(lock->gs, 0x10) != TRUE && lock->gs->player != NULL)
    {
        Sub_0800E014(lock->gs, &screen);
        if (!Sub_0800FDFC(lock->gs, &limits))
            Sub_0800FCE4(lock->gs, &limits);
        switch (lock->sides)
        {
        case 3:
            limits.right = screen.right;
            break;
        case 2:
            limits.left = screen.left;
            break;
        case 0:
            limits.top = screen.top;
            break;
        case 1:
            limits.bottom = screen.bottom;
            break;
        case 4:
            limits.left = screen.left;
            limits.top = screen.top;
            break;
        case 5:
            limits.right = screen.right;
            limits.top = screen.top;
            break;
        case 6:
            limits.left = screen.left;
            limits.bottom = screen.bottom;
            break;
        case 7:
            limits.right = screen.right;
            limits.bottom = screen.bottom;
            break;
        }
        Sub_0800FE28(lock->gs, &limits);
    }
}

// ---------------------------------------------------------------- Leaving the room

// 0x08073284
void Sub_08073284(struct GameState *gs)
{
    struct RestartFade *fade = AllocZeroed(sizeof(struct RestartFade));

    fade->gs = gs;
    Sub_0800B380(gs, 1);
    Task_Create((TaskFunc)Sub_080732B4, fade, TASK_PRIORITY_SCENE);
}

// 0x080732B4
void Sub_080732B4(struct Task *task, struct RestartFade *fade)
{
    switch (fade->step)
    {
    case 0:
        Sub_08029E54(66);
        Sub_08029DF4(1);
        Sub_080191F0(-1, 0, 0, 16, 0);
        fade->step++;
        break;
    case 1:
        if (!Sub_08019B88() && Sub_08029E18() == TRUE)
        {
            Sub_08076330(fade->gs);
            fade->step++;
        }
        break;
    case 2:
        if (++fade->timer >= 16)
            fade->step++;
        break;
    default:
        Game_RestartMap(fade->gs);
        Sub_0800B380(fade->gs, 0);
        Free(fade);
        Task_Destroy(task);
        break;
    }
}

// 0x08073348
bool32 Sub_08073348(void)
{
    if (Task_FindByFunc((TaskFunc)Sub_080732B4) == NULL)
        return FALSE;
    return TRUE;
}

// 0x08073364
void Sub_08073364(struct GameState *gs, s32 roomId, s32 warpId, const struct MapOffset *pos, void *callback)
{
    struct WarpFade *fade = AllocZeroed(sizeof(struct WarpFade));

    fade->gs = gs;
    fade->roomId = roomId;
    fade->warpId = warpId;
    if (pos == NULL)
        fade->noPos = TRUE;
    else
        fade->pos = *pos;
    fade->callback = callback;
    Sub_0800B380(gs, 1);
    Task_Create((TaskFunc)Sub_080733B8, fade, TASK_PRIORITY_SCENE);
}

// 0x080733B8
void Sub_080733B8(struct Task *task, struct WarpFade *fade)
{
    switch (fade->step)
    {
    case 0:
        Sub_08029DF4(1);
        Sub_080191F0(-1, -4, 0, 16, 0);
        fade->step++;
        break;
    case 1:
        if (!Sub_08019B88())
        {
            if (!fade->noPos)
                Sub_0800CCA4(fade->gs, fade->roomId, fade->warpId, &fade->pos, fade->callback);
            else
                Sub_0800CCA4(fade->gs, fade->roomId, fade->warpId, NULL, fade->callback);
            Free(fade);
            Task_Destroy(task);
        }
        break;
    }
}

// 0x0807343C
void Sub_0807343C(struct GameState *gs, struct Enemy *capsule, s32 map)
{
    struct CapsuleExit *work = AllocZeroed(sizeof(struct CapsuleExit));

    work->gs = gs;
    work->capsule = capsule;
    work->map = map;
    Task_Create((TaskFunc)Sub_08073468, work, TASK_PRIORITY_SCENE);
}

// 0x08073468
void Sub_08073468(struct Task *task, struct CapsuleExit *work)
{
    struct MapOffset cam;

    switch (work->step)
    {
    case 0:
        Sub_08020E54(0);
        Sub_0801FBF4(work->gs, &work->playerState);
        Sub_080C1C84(work->capsule, 0);
        Sub_080C1F34();
        Sub_08029B20(334);
        work->step++;
        break;
    case 1:
        if (work->playerState == 1)
        {
            Sub_08018F3C(0, 0, 0x400, 1, 0, 1);
            Gfx_ClearDispRegBits(0, 0x1000);
            Sub_0802140C(work->gs, 1);
            Sub_080118BC(work->gs, 1);
            Sub_0800E044(work->gs, &cam);
            Sub_08030190(work->gs, cam.x - 120, cam.y);
            Sub_080C1C14(work->capsule);
            work->step++;
        }
        break;
    case 2:
        if (work->playerState == 2)
            work->step = 3;
        break;
    default:
        Gfx_SetDispRegBits(0, 0x1000);
        Sub_080118BC(work->gs, 0);
        if (work->map == 8)
            Sub_0806AC7C(work->gs, work->map);
        else
            Sub_0806AC1C(work->gs, work->map);
        Free(work);
        Task_Destroy(task);
        break;
    }
}
