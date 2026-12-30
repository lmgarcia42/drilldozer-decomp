#include "game_state.h"
#include "dma_heap.h"
#include "math_rng.h"
#include "sprite_core.h"

extern struct GameState gGameState;             // 0x020345C8
extern u8 gDebugMap;                            // 0x0203472C
extern u32 gPlayTime;                           // 0x02034730
extern struct ExitRequest gExitRequest;         // 0x02034734
extern u8 gDemoIndex;                           // 0x0203473C
extern struct SpawnInfo gSpawnInfo;             // 0x02034748
extern u32 gUnk_02034758[5];
extern u32 gUnk_02035888;
extern struct MapSize gUnk_02025A60;

extern const struct MapInfo gMapInfo[];         // 0x0821B314
extern const u16 gUnk_08221228[11];
extern const struct DemoInfo gDemos[3];         // 0x08221BA4
extern const GameStateFunc gGameStateFuncs[8];  // 0x08221BBC
extern const struct MenuCallbacks gUnk_08221BDC;
extern const struct MenuCallbacks gUnk_08221BF0;
extern const struct MenuCallbacks gUnk_08221C04;
extern const struct MenuCallbacks gUnk_08221C18;

void CpuSet(const void *src, void *dst, u32 control);
void LZ77UnCompWram(const void *src, void *dst);
void *memset(void *dst, int c, unsigned long n);
s32 Mod(s32 num, s32 denom);

s32 Sub_080C202C(u8 *replay);
void Sub_08019950(s32 mask, s32 level, s32 color);
void Sub_08018EDC(s32 a, s32 b, s32 c);
void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color); // Palette fades
void Sub_080191F0(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
void Sub_08019300(u32 paletteMask);
void Sub_08019B44(void);
void Sub_08019B54(s32 arg);
u8 Sub_08019B88(void);                          // Fade active?
void Sub_08010A64(s32 a, s32 b, s32 c, s32 d);
void *Sub_08010C00(struct GameState *gs, s16 x, s16 y, s8 dir);
s8 Sub_08048AD8(s8 dir);
void Sub_0801C164(s32 arg);
void Sub_0801AEA8(u8 map);
void Sub_0801B0C8(void);
void Sub_08029E54(s32 songId);
void Sub_08029DF4(s32 speed);
void Sub_08029C2C(s32 arg);
void Sub_08073DF8(u16 keys);
s32 Sub_08073E68(void);
void Sub_080B5898(void (*callback)(void));
void Sub_080B5EDC(void (*done)(void));
void Sub_080E7720(void);
void Sub_0800CCA4(struct GameState *gs, u8 map, s32 entrance, s32 c, s32 d);
s32 Sub_0800C428(struct GameState *gs);
s32 Sub_0800C7EC(struct GameState *gs, s32 arg);
s32 Sub_0800C6DC(struct GameState *gs);
s32 Sub_0800C7C4(struct GameState *gs);
s32 Sub_0800C9B4(struct GameState *gs, u8 *step);
void Sub_080118BC(struct GameState *gs, s32 arg);
void Sub_080DF404(struct GameState *gs, s32 arg);
s32 Sub_080304C8(struct GameState *gs);
s32 Sub_08036778(struct GameState *gs);
s32 Sub_08036788(struct GameState *gs);
void Sub_08036860(struct GameState *gs, struct Vec2s *pos, s8 a, s8 b, s8 c, s8 d);
void Sub_0802140C(struct GameState *gs, s32 arg);
void Sub_080A2288(struct GameState *gs, s32 arg);
void Sub_0805CE10(struct GameState *gs, s32 arg);
void Sub_080E5978(struct GameState *gs, s32 arg);
void *Sub_08038F38(struct GameState *gs, s32 type, struct Vec2s *pos, s32 arriving);
void *Sub_08039348(struct GameState *gs, s32 type, struct Vec2s *pos, s32 arriving);
void *Sub_08039724(struct GameState *gs, s32 type, struct Vec2s *pos, s32 arriving);
void *Sub_08039B40(struct GameState *gs, s32 type, struct Vec2s *pos, s32 arriving);
void *Sub_08039D30(struct GameState *gs, s32 type, struct Vec2s *pos, s32 arriving);
void *Sub_0803A208(struct GameState *gs, s32 type, struct Vec2s *pos, s32 arriving);
void Sub_0800F96C(struct GameState *gs, struct Vec2i *out);
void *Sub_08011FD8(u8 map);
void *Sub_08011FF0(u8 map);
void Sub_08012058(struct GameState *gs, void *list, struct Vec2i *pos, s32 arg3, void (*func)(void));
s32 Sub_08012194(void *warps, u8 id, struct WarpInfo *out);
void Sub_080C32B4(struct GameState *gs, s32 arg);
s32 Sub_08017604(struct GameState *gs, struct Vec2i *out);
s8 Sub_080175B8(struct GameState *gs);
s32 Sub_080175A8(struct GameState *gs);
void Sub_0800ECE8(struct GameState *gs, struct Vec2i *pos, s32 dir);
void Sub_080117BC(struct GameState *gs, struct Vec2s *out);
void Sub_0802F8E4(struct GameState *gs, struct Rect16 *out);
s32 Sub_0800FE4C(struct GameState *gs, struct Vec2s *pos, s16 *damage, u32 *kind);
s32 Sub_0800FEEC(struct GameState *gs, s16 *damage);
void Sub_0802FF64(struct GameState *gs, s32 arg);
s32 Sub_0805A368(void);
void Sub_0800F77C(struct Vec2i *out, s32 x, s32 y);
s32 Sub_08048450(struct GameState *gs, s32 delta, struct Vec2i *pos, s32 kind);
s32 Sub_0800E508(struct GameState *gs);
u16 Sub_0800E9E8(struct GameState *gs, s32 door, struct Vec2s *out);
s32 Sub_08076264(struct GameState *gs, s32 map);
void Sub_08017C24(struct GameState *gs, s32 arg);
s32 Sub_0801BC0C(u32 *out, s32 id);
void Sub_0801B1C4(void);
void Sub_0806AC1C(struct GameState *gs, s32 mapType);
void Sub_080F86A4(u8 mode);
void Sub_08012B84(u8 *obj, s32 a, s32 b, s32 c, s32 d);
s32 Sub_0800EB70(s32 map, s32 entrance, struct Vec2s *out);
void Sub_0800EBDC(u16 map, struct Vec2s *pos, struct Vec2s *out);
void Sub_08011F70(u8 map);
void Sub_080125FC(u8 map);
void Sub_0800701C(void);
void Sub_0800C558(struct GameState *gs);
void Sub_0800C744(struct GameState *gs);
void Sub_0800C784(struct GameState *gs);
void Sub_0800CAB8(struct GameState *gs);
void Sub_0800CD68(struct GameState *gs);
void Sub_0800E16C(void);
void Sub_0800E1DC(struct GameState *gs);
void Sub_0800E81C(struct GameState *gs);
void Sub_08010CA4(struct GameState *gs);
void Sub_08010FD0(struct GameState *gs);
void Sub_08011004(struct GameState *gs);
void Sub_0801291C(void);
void Sub_08017780(struct GameState *gs);
void Sub_0801ADF0(void);
void Sub_0801AE20(void);
void Sub_0801B680(void);
void Sub_0801B6A8(void);
void Sub_0801B6D4(void);
void Sub_0801B700(struct GameState *gs);
void Sub_0801C158(void);
void Sub_0801D174(void);
void Sub_0801D24C(struct GameState *gs);
void Sub_08020814(struct GameState *gs);
void Sub_08021B98(struct GameState *gs);
void Sub_0802A180(void);
void Sub_0802B924(struct GameState *gs);
void Sub_0802BE14(struct GameState *gs);
void Sub_0802BEA0(void);
void Sub_0802C128(void);
void Sub_080324A4(void);
void Sub_080393B4(struct GameState *gs);
void Sub_0804955C(void);
void Sub_0804957C(void);
void Sub_080495A4(void);
void Sub_0804D450(void);
void Sub_0805A330(struct GameState *gs);
void Sub_0805D004(struct GameState *gs);
void Sub_08062094(struct GameState *gs);
void Sub_08073864(struct GameState *gs);
void Sub_08073888(struct GameState *gs);
void Sub_080738AC(struct GameState *gs);
void Sub_08076400(void);
void Sub_0807CD14(struct GameState *gs);
void Sub_0807CD3C(struct GameState *gs);
void Sub_0807E444(void);
void Sub_0807E4DC(void);
void Sub_0807E530(void);
void Sub_0807E56C(void);
void Sub_08082BC4(struct GameState *gs);
void Sub_080A2340(struct GameState *gs);
void Sub_080A234C(void);
void Sub_080A6F8C(struct GameState *gs);
void Sub_080C371C(void);
void Sub_080C372C(void);
void Sub_080C8CB4(struct GameState *gs);
void Sub_080C8D4C(struct GameState *gs);
void Sub_080DC530(void);
void Sub_080F70F8(void);

#define CPU_FILL32(value, dst, size)                                \
{                                                                   \
    vu32 tmp = (value);                                             \
    CpuSet((void *)&tmp, (dst), 0x05000000 | ((size) / 4));         \
}

// 0x08009878
void Game_StartMap(u8 map)
{
    struct GameState *gs = &gGameState;

    gs->map = map;
    gs->entrance = ENTRANCE_NONE;
    GameState_ResetRun(gs);
    GameState_ResetRoom(gs);
    if (gs->unk15D == 1)
    {
        gs->unkEF = 1;
        gs->unkF0 = 1;
    }
    if (Map_GetType(map) == 9)
        gs->unkF3 = 1;
    Game_Start();
}

// 0x080098CC
void Demo_Task(struct Task *task, void *arg)
{
    struct Demo *demo = arg;
    u8 *replay = demo->replay;

    switch (demo->state)
    {
    case 0:
        if (!demo->started)
            break;
        if (!(Input_GetKeyState()->rawPressed & 0xF) && !Sub_080C202C(replay))
            break;
        Sub_08019950(-1, 16, 0x7FFF);
        Sub_08018EDC(0x7FFF, 0, 0x400);
        GameState_SetLockFlags(demo->gs, 0xFFFF);
        GameState_SetStickyLockFlags(demo->gs, 0xFFFF);
        Input_StopReplay();
        Sub_080F70F8();
        demo->state++;
        break;
    case 1:
        Sub_08019B54(1);
        if (Bg_GetTilemapBuffer(0))
            Bg_UnsetTilemapBuffer(0);
        if (Bg_GetTilemapBuffer(1))
            Bg_UnsetTilemapBuffer(1);
        if (Bg_GetTilemapBuffer(2))
            Bg_UnsetTilemapBuffer(2);
        if (Bg_GetTilemapBuffer(3))
            Bg_UnsetTilemapBuffer(3);
        demo->state++;
        break;
    case 2:
        GameState_StopTasks(demo->gs);
        demo->state++;
        break;
    case 3:
        if (demo->gs->updateTask != NULL || demo->gs->drawTask != NULL)
            break;
        demo->state++;
        break;
    case 4:
        Sub_080C371C();
        Sub_0801B680();
        Sub_0807E4DC();
        Sub_0801AE20();
        demo->state++;
        break;
    case 5:
        Sub_080393B4(demo->gs);
        Sub_08073864(demo->gs);
        Sub_08010CA4(demo->gs);
        GameState_ClearInvincible(demo->gs);
        Dma0_Disable();
        demo->timer = 30;
        demo->state++;
        break;
    case 6:
        if (demo->timer != 0)
        {
            demo->timer--;
        }
        else
        {
            Task_Destroy(demo->gs->task);
            Task_Destroy(task);
            Free(demo);
            Sub_080324A4();
        }
        break;
    }
}

// 0x08009A74
void Demo_Start(void)
{
    struct GameState *gs;
    struct Demo *demo = Alloc(sizeof(struct Demo));

    if (demo == NULL)
        return;

    demo->index = gDemoIndex++;
    if (gDemoIndex > 2)
        gDemoIndex = 0;
    demo->started = FALSE;
    if (Task_Create(Demo_Task, demo, 0xFFF) == NULL)
    {
        Free(demo);
        return;
    }
    demo->state = 0;
    LZ77UnCompWram(gDemos[demo->index].replay, demo->replay);
    demo->gs = gs = &gGameState;
    gs->map = gDemos[demo->index].map;
    gs->entrance = gDemos[demo->index].entrance;
    GameState_ResetRun(gs);
    GameState_ResetRoom(gs);
    if (gDemos[demo->index].unk3 != 0)
        gs->unkF3 = 1;
    if (gDemos[demo->index].gear != 0)
    {
        gs->unkEF = 1;
        if (gDemos[demo->index].gear > 1)
            gs->unkF0 = 1;
    }
    if (!GameState_HasClearKey(gs))
        gs->energy = (gs->energyTanks + 1) * 100;
    else
        gs->energy = 1;
    Sub_080C372C();
    Game_Start();
}

// 0x08009B90
void Demo_BeginReplay(struct GameState *gs)
{
    struct Task *task = Task_FindByFunc(Demo_Task);

    if (task != NULL)
    {
        struct Demo *demo = Task_GetArg(task);

        Input_StartReplay(demo);
        demo->started = TRUE;
        Sub_0800B5A8(gs);
    }
}

// 0x08009BC4
bool32 Demo_IsActive(void)
{
    return Task_FindByFunc(Demo_Task) != NULL ? TRUE : FALSE;
}

// 0x08009BDC
void Sub_08009BDC(void)
{
    Sub_080B5898(Sub_08009BEC);
}

// 0x08009BEC
void Sub_08009BEC(void)
{
    u16 unk22 = gGameState.unk22;

    Game_ResetAll();
    gGameState.unk22 = unk22;
    Game_StartMap(75);
}

// 0x08009C08
void Sub_08009C08(void)
{
    Sub_080B5898(Sub_08009C18);
}

// 0x08009C18
void Sub_08009C18(void)
{
    Game_StartMap(75);
}

// 0x08009C24
u8 DebugMap_Get(void)
{
    return gDebugMap;
}

// 0x08009C30
void DebugMap_Set(u8 map)
{
    gDebugMap = map;
    Game_StartMap(178);
}

// 0x08009C44
void DebugMap_Warp(struct GameState *gs)
{
    s32 area = Map_GetArea(gDebugMap);
    s32 type = Map_GetType(gDebugMap);

    if (area == 2 && type == 3)
    {
        struct DebugWarp *warp = AllocZeroed(sizeof(struct DebugWarp));

        warp->callback = Sub_080B5EDC;
        warp->gs = gs;
        Task_Create((TaskFunc)DebugMap_WarpTaskA, warp, 0x1801);
    }
    else if (area == 4 && type == 7)
    {
        struct DebugWarp *warp = AllocZeroed(sizeof(struct DebugWarp));

        warp->callback = (void *)Sub_080E7720;
        warp->gs = gs;
        Task_Create((TaskFunc)DebugMap_WarpTaskB, warp, 0x1801);
    }
    else
    {
        if (area == 3 && type == 5)
            Sub_0800B4F0(gs, 5);
        Sub_0800CCA4(gs, gDebugMap, 0xFF, 0, 0);
    }
}

// 0x08009CDC
void DebugMap_Start(void)
{
    Game_StartMap(gDebugMap);
}

// 0x08009CF0
void DebugMap_WarpTaskA(struct Task *task, struct DebugWarp *warp)
{
    switch (warp->state)
    {
    case 0:
        GameState_StopTasks(warp->gs);
        warp->state++;
        break;
    case 1:
        if (warp->gs->updateTask == NULL && warp->gs->drawTask == NULL)
            warp->state = 2;
        break;
    case 2:
        Sub_0801B680();
        Sub_0807E4DC();
        Sub_0801AE20();
        Sub_08073864(warp->gs);
        Sub_08010CA4(warp->gs);
        Task_Destroy(warp->gs->task);
        Dma0_Disable();
        warp->state++;
        break;
    case 3:
        warp->callback(DebugMap_Start);
        Task_Destroy(task);
        Free(warp);
        break;
    }
}

// 0x08009D78
void DebugMap_WarpTaskB(struct Task *task, struct DebugWarp *warp)
{
    switch (warp->state)
    {
    case 0:
        GameState_StopTasks(warp->gs);
        warp->state++;
        break;
    case 1:
        if (warp->gs->updateTask == NULL && warp->gs->drawTask == NULL)
            warp->state = 2;
        break;
    case 2:
        Sub_0801B680();
        Sub_0807E4DC();
        Sub_0801AE20();
        Sub_08073864(warp->gs);
        Sub_08010CA4(warp->gs);
        Task_Destroy(warp->gs->task);
        Dma0_Disable();
        warp->state++;
        break;
    case 3:
        ((void (*)(void))warp->callback)();
        Task_Destroy(task);
        Free(warp);
        break;
    }
}

// 0x08009DF8
void Game_ResetAll(void)
{
    struct GameState *gs = &gGameState;
    u8 unk0E = gs->unk0E;
    u8 stereoMode = gs->stereoMode;
    u8 unk0D = gs->unk0D;
    s32 hasItem0 = GameState_HasItem(gs, 0);
    s32 hasClearKey = GameState_HasClearKey(gs);

    CPU_FILL32(0, gs, sizeof(struct GameState));
    gs->unk0E = unk0E;
    gs->stereoMode = stereoMode;
    gs->unk0D = unk0D;
    if (hasItem0 == 1)
    {
        GameState_GiveItem(gs, 0);
        if (hasClearKey == 1)
            GameState_SetClearKey(gs);
    }
    GameState_ResetProgress(gs);
    GameState_ResetRun(gs);
    GameState_ResetRoom(gs);
}

// 0x08009E78
void Game_Start(void)
{
    struct GameState *gs = &gGameState;

    GameState_AllowTasks(gs);
    GameState_ResetLockFlags(gs);
    Sub_0801ADF0();
    Sub_0807E444();
    Sub_080A234C();
    gs->task = Task_Create((TaskFunc)Game_MainTask, gs, 0x1000);
    gs->state = GAME_STATE_LOAD;
    gs->prevState = GAME_STATE_LOAD;
    gs->step = 0;
    gs->subStep = 0;
    gs->unk09_0 = 0;
    gs->unk09_1 = 0;
    gs->unk09_2 = 0;
    gs->unk15C = 0;
    gs->menuId = 0;
    gs->menuReady = 0;
    gs->running = 1;
    gs->invincibleTimer = 0;
    Spawn_SetMap(gs, gs->map, gs->entrance);
}

// 0x08009EFC
void Game_ResetDispRegs(struct GameState *gs)
{
    Gfx_SetDispReg(0x10, 0);
    Gfx_SetDispReg(0x12, 0);
    Gfx_SetDispReg(0x14, 0);
    Gfx_SetDispReg(0x16, 0);
    Gfx_SetDispReg(0x18, 0);
    Gfx_SetDispReg(0x1A, 0);
    Gfx_SetDispReg(0x1C, 0);
    Gfx_SetDispReg(0x1E, 0);
    Gfx_SetDispReg(0x50, 0x3F3F);
    Gfx_SetDispReg(0x52, 0);
    Gfx_SetDispReg(0x54, 0);
}

// 0x08009F60
void GameState_ResetRoom(struct GameState *gs)
{
    GameState_ClearRoomFlags(gs);
    Sub_0800C054(gs);
    Sub_0800C0A4(gs);
}

// 0x08009F7C
void GameState_ResetRun(struct GameState *gs)
{
    if (!GameState_HasClearKey(gs))
        gs->energy = (gs->energyTanks + 1) * 100;
    else
        gs->energy = 1;
    gs->unkEF = 0;
    gs->unkF0 = 0;
    gs->unkF1 = 0;
    gs->unkF2 = 0;
    gs->invincibleTimer = 0;
    gs->unkF3 = 0;
    gs->unkEE = 0;
    GameState_ClearRunFlags(gs);
    Sub_0800C16C(gs);
    Sub_0804D450();
}

// 0x08009FE4
void GameState_ResetProgress(struct GameState *gs)
{
    gs->energyTanks = 0;
    gs->unk73 = 0;
    gs->unk98 = 0;
    gs->unkA8 = 0;
    Sub_0800B5C8(gs);
}

// 0x0800A004
void Game_MainTask(struct Task *task, struct GameState *gs)
{
    s32 result;

    Random();
    gs->keys = *Input_GetKeyState();
    gUnk_02035888 = 0;
    do
    {
        result = gGameStateFuncs[gs->state](task, gs);
        if (result == 1)
            break;
    } while (result == -1);
}

// 0x0800A04C
s32 GameState_Load(struct Task *task, struct GameState *gs)
{
    struct Vec2s pos;

    switch (gs->step)
    {
    case 0:
        if (GameState_LoadMap(gs) != 1)
            break;
        Sub_080DC530();
        Sub_0802C128();
        Dma0_Disable();
        Game_ResetDispRegs(gs);
        Sub_0804955C();
        CPU_FILL32(0, &gExitRequest, sizeof(gExitRequest));
        GameState_ResetRoom(gs);
        Sub_0800B450(gs, 0);
        Sub_0800B380(gs, 0);
        Sub_0800B3BC(gs, 0);
        Sub_0800B3D8(gs, 0);
        Sub_08010A64(0, 3, 0, 0);
        gs->step++;
        break;
    case 1:
        if (Sub_0800C3F0(gs) != 1)
            break;
        gs->step++;
        break;
    case 2:
        if (Sub_0800C428(gs) != 1)
            break;
        gs->step++;
        break;
    case 3:
        if (Sub_0800C7EC(gs, 0) != 1)
            break;
        gs->step++;
        break;
    case 4:
    {
        s8 dir;
        s32 type;

        Spawn_GetPos(&pos);
        if (pos.x > gs->mapSize->width / 2)
            dir = 2;
        else
            dir = 3;
        if (Spawn_GetWarpDir() == 1)
            dir = Sub_08048AD8(dir);
        pos.y += 15;
        gs->player = Sub_08010C00(gs, pos.x, pos.y, dir);
        type = Spawn_GetWarpType();
        if (type == 72 || type == 73)
            Sub_0800C0F4(gs, &pos);
        Sub_080118BC(gs, 1);
        GameState_SetLockFlags(gs, 1);
        gs->step++;
        break;
    }
    case 5:
        if (Sub_0800C6DC(gs) != 1)
            break;
        Sub_0800CD68(gs);
        gs->step++;
        break;
    case 6:
        Sub_080C8D4C(gs);
        Sub_0801C164(1);
        Sub_0800C784(gs);
        gs->step++;
        break;
    case 7:
        Sub_0801AEA8(gs->map);
        Sub_0801C158();
        Sub_0800CAB8(gs);
        gs->updateTask = Task_Create((TaskFunc)Game_UpdateTask, gs, 0x1800);
        gs->drawTask = Task_Create((TaskFunc)Game_DrawTask, gs, 0x8000);
        gs->unk3C = Task_Create((TaskFunc)Sub_0800AB94, gs, 0x6001);
        Task_Create((TaskFunc)Sub_0800AC48, gs, 0x7F00);
        Task_Create((TaskFunc)Sub_0800ABB4, gs, 0x7F01);
        Task_Create((TaskFunc)Game_PlayerDamageTask, gs, 0x7F02);
        Task_Create((TaskFunc)Game_PlayerPosTask, gs, 0x2280);
        Sub_0800E16C();
        Sub_0800AB64(gs);
        Sub_0800E81C(gs);
        Demo_BeginReplay(gs);
        gs->step++;
        break;
    case 8:
        Sub_0800C744(gs);
        gs->step++;
        break;
    case 9:
        if (Sub_0800C7C4(gs) == 1)
        {
            Sub_0800C558(gs);
            gs->step++;
        }
        break;
    case 10:
        if (GameState_GetUnk11(gs) == 1)
            Sub_0802BE14(gs);
        gs->doorTask = Game_PlayArrival(gs);
        if (Demo_IsActive())
        {
            Sub_08019084(-1, -2, 16, 0, 0x7FFF);
        }
        else if (gs->map == 0xB1)
        {
            Sub_08019084(-1, 2, 16, 0, 0x7FFF);
        }
        else
        {
            switch (gs->map)
            {
            case 0xE8 ... 0xEE:
            case 0xF7:
                Sub_08019084(-1, -4, 16, 0, 0);
                break;
            default:
                Sub_08019084(-1, -2, 16, 0, 0);
                break;
            }
        }
        Sub_08019B54(0);
        GameState_SetLockFlags(gs, 0x59);
        gs->step++;
        break;
    case 11:
        if (gs->doorTask == NULL && Sub_08019B88() == 0)
        {
            GameState_ClearLockFlags(gs, 0x59);
            gs->step++;
        }
        break;
    case 12:
        GameState_SetState(gs, GAME_STATE_PLAY);
        Sub_080DC530();
        break;
    }
    return 0;
}

// 0x0800A364
s32 GameState_Play(struct Task *task, struct GameState *gs)
{
    struct KeyState *keys = GameState_GetKeys(gs);
    s32 opened = FALSE;

    if (gs->energy == 0)
    {
        GameState_SetState(gs, GAME_STATE_DEAD);
    }
    else
    {
        if (!Sub_0800B234(gs, 1) && !gs->unk09_0)
        {
            if (keys->pressed & 8)
            {
                Sub_0802A180();
                Sub_08029E54(0x125);
                Sub_080A2340(gs);
                GameState_SetLockFlags(gs, 0x7F);
                opened = TRUE;
            }
            else if (keys->pressed & 4)
            {
                Sub_0802A180();
                Sub_08029E54(0x125);
                Sub_0805D004(gs);
                GameState_SetLockFlags(gs, 0x7F);
                opened = TRUE;
            }
        }
        if (!opened)
            Game_UpdatePlay(gs);
        GameState_TickInvincible(gs);
    }
    return 0;
}

// 0x0800A408
void Game_UpdatePlay(struct GameState *gs)
{
    s32 busy = FALSE;
    struct KeyState *keys = GameState_GetKeys(gs);

    if (Sub_0800B234(gs, 0x40) != 1)
    {
        Sub_08073DF8(keys->pressed);
        if (Sub_08073E68() == 1)
            busy = TRUE;
        if (!busy)
            Game_CheckDoors(gs);
        Sub_0800AB64(gs);
        if (!Demo_IsActive())
            Sub_08062094(gs);
    }
}

// 0x0800A454
s32 GameState_Reload(struct Task *task, struct GameState *gs)
{
    if (!Demo_IsActive())
    {
        switch (gs->step)
        {
        case 0:
            GameState_StopTasks(gs);
            Dma0_Disable();
            gs->step++;
            break;
        case 1:
            if (gs->updateTask == NULL && gs->drawTask == NULL)
            {
                Sub_080DC530();
                Sub_080C8CB4(gs);
                Sub_0801B680();
                Sub_0807E4DC();
                Sub_08073864(gs);
                Sub_08010CA4(gs);
                GameState_ClearInvincible(gs);
                gs->step++;
                Sub_080DC530();
            }
            break;
        case 2:
            if (++gs->subStep > 2)
            {
                gs->subStep = 0;
                gs->step++;
            }
            break;
        default:
            gs->step = 0;
            gs->subStep = 0;
            GameState_AllowTasks(gs);
            GameState_ResetLockFlags(gs);
            GameState_SetState(gs, GAME_STATE_LOAD);
            break;
        }
    }
    return 0;
}

// 0x0800A4FC
s32 GameState_Exit(struct Task *task, struct GameState *gs)
{
    switch (gs->step)
    {
    case 0:
        Sub_08029DF4(4);
        if (gExitRequest.fadeType == 0)
            Sub_080191F0(-1, -1, 0, 16, 0);
        else if (gExitRequest.fadeType == 1)
            Sub_080191F0(-1, -1, 0, 16, 0x7FFF);
        gs->step++;
        break;
    case 1:
        if (Sub_08019B88() == 0)
        {
            GameState_StopTasks(gs);
            gs->step++;
        }
        break;
    case 2:
        if (gs->updateTask == NULL && gs->drawTask == NULL)
            gs->step = 3;
        break;
    default:
        Sub_080DC530();
        Sub_0801B680();
        Sub_0807E4DC();
        Sub_0801AE20();
        Sub_08073864(gs);
        Sub_08010CA4(gs);
        Task_Destroy(task);
        Dma0_Disable();
        Sub_080DC530();
        gs->running = 0;
        if (gExitRequest.callback == NULL)
            Sub_080DF404(gs, 0);
        else
            gExitRequest.callback(gs);
        return 1;
    }
    return 0;
}

// 0x0800A5EC
s32 GameState_ExitNoFade(struct Task *task, struct GameState *gs)
{
    switch (gs->step)
    {
    case 0:
        gs->step = 1;
    case 1:
        if (Sub_08019B88() == 0)
        {
            GameState_StopTasks(gs);
            gs->step++;
        }
        break;
    case 2:
        if (gs->updateTask == NULL && gs->drawTask == NULL)
            gs->step = 3;
        break;
    default:
        Sub_080DC530();
        Sub_0801B680();
        Sub_0807E4DC();
        Sub_0801AE20();
        Sub_08073864(gs);
        Sub_08010CA4(gs);
        Task_Destroy(task);
        Dma0_Disable();
        Sub_080DC530();
        gs->running = 0;
        Sub_080DF404(gs, 0);
        return 1;
    }
    return 0;
}

// 0x0800A680
s32 GameState_Dead(struct Task *task, struct GameState *gs)
{
    switch (gs->step)
    {
    case 0:
    {
        u32 mask;

        Sub_08076400();
        Sub_08029C2C(6);
        GameState_SetLockFlags(gs, 0xFFFF);
        mask = 0x30000;
        Sub_08019300(mask);
        Sub_080191F0(~mask, 0, 0, 16, 0);
        gs->step++;
        break;
    }
    case 1:
        if (Sub_08019B88() == 0)
        {
            GameState_StopTasks(gs);
            gs->step++;
        }
        break;
    default:
        if (gs->updateTask == NULL && gs->drawTask == NULL)
        {
            Sub_080DC530();
            Sub_0801B680();
            Sub_0807E4DC();
            Sub_0801AE20();
            Sub_08073864(gs);
            Task_Destroy(task);
            Sub_08021B98(gs);
            Sub_080DC530();
            return 1;
        }
        break;
    }
    return 0;
}

// 0x0800A720
s32 GameState_MenuOpen(struct Task *task, struct GameState *gs)
{
    switch (gs->step)
    {
    case 0:
        GameState_SetLockFlags(gs, 0x7F);
        gs->menuCallbacks.openStart(gs);
        gs->step++;
        break;
    case 1:
        if (gs->menuCallbacks.openWait(gs))
        {
            Sub_080DC530();
            Sub_0802BEA0();
            Sub_0801B6A8();
            Sub_0807E530();
            Sub_08010FD0(gs);
            Sub_080DC530();
            gs->step++;
        }
        break;
    case 2:
        Sub_08073888(gs);
        Sub_0807CD14(gs);
        Sub_0804957C();
        gs->step++;
        break;
    case 3:
        gs->menuCallbacks.openDone(gs);
        gs->step++;
        break;
    default:
        gs->menuReady = 1;
        break;
    }
    return 0;
}

// 0x0800A7B0
s32 GameState_MenuClose(struct Task *task, struct GameState *gs)
{
    switch (gs->step)
    {
    case 0:
        gs->unk08 = 0;
        gs->menuId = 0;
        gs->menuReady = 0;
        gs->step++;
        break;
    case 1:
        if (Sub_0800C9B4(gs, &gs->unk08) == 1)
        {
            Sub_08019B54(1);
            gs->step++;
        }
        break;
    case 2:
        Sub_080DC530();
        Sub_080495A4();
        Sub_08011004(gs);
        Sub_0801B6D4();
        Sub_0807E56C();
        Sub_080DC530();
        gs->step++;
        break;
    case 3:
        Sub_080738AC(gs);
        Sub_0807CD3C(gs);
        gs->step++;
        break;
    case 4:
        if (GameState_GetUnk11(gs) == 1)
            Sub_0802BE14(gs);
        gs->menuCallbacks.closeStart(gs);
        gs->step++;
        break;
    default:
        if (gs->menuCallbacks.closeWait(gs))
        {
            GameState_ClearLockFlags(gs, 0x7F);
            GameState_SetState(gs, GAME_STATE_PLAY);
            return -1;
        }
        break;
    }
    return 0;
}

// 0x0800A87C
void GameState_SetState(struct GameState *gs, u8 state)
{
    gs->step = 0;
    gs->prevState = gs->state;
    gs->state = state;
}

// 0x0800A888
s32 GameState_GetState(struct GameState *gs)
{
    return gs->state;
}

// 0x0800A88C
bool32 GameState_IsPlaying(struct GameState *gs)
{
    if (GameState_GetState(gs) == GAME_STATE_PLAY)
        return TRUE;
    return FALSE;
}

// 0x0800A8A0
void GameState_SwapPrevState(struct GameState *gs)
{
    u8 state;

    gs->step = 0;
    state = gs->state;
    gs->state = gs->prevState;
    gs->prevState = state;
}

// 0x0800A8B0
void *Game_PlayArrival(struct GameState *gs)
{
    struct Vec2s pos;
    void *task;
    s32 type = Spawn_GetWarpType();

    Spawn_GetPos(&pos);
    if (GameState_GetMap(gs) == 5)
        type = WARP_TYPE_NONE;

    switch (type)
    {
    case 67:
    case 68:
    case WARP_TYPE_NONE:
        Sub_080118BC(gs, 0);
        task = NULL;
        if (Sub_080304C8(gs) == 2)
            Sub_0802140C(gs, 0);
        else
            Sub_0802140C(gs, 1);
        Sub_08020814(gs);
        break;
    case 64:
    case 65:
        task = Sub_08039348(gs, type, &pos, 1);
        break;
    case 66:
        task = Sub_08039724(gs, type, &pos, 1);
        break;
    case 69:
        task = Sub_08039D30(gs, type, &pos, 1);
        break;
    default:
        task = Sub_08038F38(gs, type, &pos, 1);
        break;
    case 74:
        task = Sub_08039B40(gs, type, &pos, 1);
        break;
    case 72:
    case 73:
        task = Sub_0803A208(gs, type, &pos, 1);
        break;
    }
    return task;
}

// 0x0800A98C
void MenuCallback_Nop(struct GameState *gs)
{
}

// 0x0800A990
void MenuCallback_FadeInWhite(struct GameState *gs)
{
    Sub_08019084(-1, -4, 16, 0, 0xFFFF);
    Sub_08019B54(0);
}

// 0x0800A9B8
void MenuCallback_FadeOutWhite(struct GameState *gs)
{
    Sub_080191F0(-1, -4, 0, 16, 0xFFFF);
    Sub_08019B54(0);
}

// 0x0800A9E0
void MenuCallback_FadeInBlack(struct GameState *gs)
{
    Sub_08019084(-1, -4, 16, 0, 0);
    Sub_08019B54(0);
}

// 0x0800AA04
void MenuCallback_FadeOutBlack(struct GameState *gs)
{
    Sub_080191F0(-1, -4, 0, 16, 0);
    Sub_08019B54(0);
}

// 0x0800AA28
s32 MenuCallback_IsFadeDone(struct GameState *gs)
{
    if (Sub_08019B88() != 0)
        return FALSE;
    return TRUE;
}

// 0x0800AA40
void Sub_0800AA40(struct GameState *gs)
{
    Sub_080A2288(gs, 1);
}

// 0x0800AA4C
void Sub_0800AA4C(struct GameState *gs)
{
    Sub_0805CE10(gs, 1);
}

// 0x0800AA58
void Sub_0800AA58(struct GameState *gs)
{
    Sub_080E5978(gs, 1);
}

// 0x0800AA64
void Game_OpenMenu(struct GameState *gs, s32 menuId)
{
    switch (menuId)
    {
    case 2:
        gs->menuCallbacks = gUnk_08221BF0;
        break;
    case 3:
        gs->menuCallbacks = gUnk_08221BDC;
        break;
    case 5:
        gs->menuCallbacks = gUnk_08221C18;
        break;
    case 4:
        gs->menuCallbacks = gUnk_08221C04;
        break;
    default:
        gs->menuCallbacks = gUnk_08221C04;
        break;
    }
    gs->menuId = menuId;
    GameState_SetState(gs, GAME_STATE_MENU_OPEN);
}

// 0x0800AAD4
void Game_SetMenuCallback(struct GameState *gs, u32 index, void *callback)
{
    switch (index)
    {
    case 3:
        gs->menuCallbacks.closeStart = callback;
        break;
    case 4:
        gs->menuCallbacks.closeWait = callback;
        break;
    case 2:
        gs->menuCallbacks.openDone = callback;
        break;
    case 0:
        gs->menuCallbacks.openStart = callback;
        break;
    case 1:
        gs->menuCallbacks.openWait = callback;
        break;
    }
}

// 0x0800AB24
void Game_UpdateTask(struct Task *task, struct GameState *gs)
{
    if (GameState_AreTasksStopped(gs) == 1)
    {
        gs->updateTask = NULL;
        Task_Destroy(task);
    }
    else
    {
        Sub_0800E16C();
        if (!Sub_0800B234(gs, 8))
            gPlayTime++;
    }
}

// 0x0800AB64
void Sub_0800AB64(struct GameState *gs)
{
    struct Vec2i pos;

    Sub_0800F96C(gs, &pos);
    Sub_08012058(gs, Sub_08011FD8(gs->map), &pos, 0xFE, Sub_0801B0C8);
}

// 0x0800AB94
void Sub_0800AB94(struct Task *task, struct GameState *gs)
{
    if (GameState_AreTasksStopped(gs) == 1)
    {
        gs->updateTask = NULL;
        Task_Destroy(task);
    }
}

// 0x0800ABB4
void Sub_0800ABB4(struct Task *task, struct GameState *gs)
{
    if (GameState_AreTasksStopped(gs) == 1)
        Task_Destroy(task);
    else if (Sub_0800B234(gs, 8) != 1)
        Sub_0801B700(gs);
}

// 0x0800ABE4
void Game_DrawTask(struct Task *task, struct GameState *gs)
{
    struct GameState *gs2 = gs;

    Sub_0802B924(gs);
    if (GameState_AreTasksStopped(gs) == 1)
    {
        gs->drawTask = NULL;
        Task_Destroy(task);
    }
    else
    {
        if (!Sub_0800B234(gs, 4))
        {
            Sub_0800C034(gs);
            Sub_0800C088(gs);
        }
        if (!Sub_0800B234(gs, 16))
            Sub_0800E1DC(gs);
        Sprite_BuildOam();
        Sub_08019B44();
        Sub_080C32B4(gs2, 0);
    }
}

// 0x0800AC48
void Sub_0800AC48(struct Task *task, struct GameState *gs)
{
    struct Vec2i pos;
    struct GameState *gs2 = gs;

    if (GameState_AreTasksStopped(gs) == 1)
    {
        Task_Destroy(task);
    }
    else if (Sub_0800B234(gs, 1) != 1)
    {
        if (Sub_08017604(gs, &pos) != 2)
            Sub_0800ECE8(gs, &pos, Sub_080175B8(gs));
        Sub_0801D24C(gs2);
    }
}

// 0x0800ACA0
void Game_PlayerDamageTask(struct Task *task, struct GameState *gs)
{
    if (GameState_AreTasksStopped(gs) == 1)
        Task_Destroy(task);
    else if (Sub_0800B234(gs, 1) != 1)
        Game_CheckPlayerDamage(gs);
}

// 0x0800ACD0
bool32 Game_CheckPlayerDamage(struct GameState *gs)
{
    s16 damage;
    struct Vec2s pos;
    struct Rect16 feet;
    u32 kind;
    struct Vec2i hitPos;
    s32 source;

    if (gs->energy <= 0)
        return FALSE;

    Sub_080117BC(gs, &pos);
    Sub_0802F8E4(gs, &feet);
    kind = 0;
    if (!GameState_IsInvincible(gs))
    {
        source = Sub_0800FE4C(gs, &pos, &damage, &kind);
        if (damage == 0)
        {
            pos.y = feet.unk0;
            source = Sub_0800FE4C(gs, &pos, &damage, &kind);
            if (damage == 0)
            {
                source = Sub_0800FEEC(gs, &damage);
                if (damage == 0)
                    return FALSE;
            }
        }
        if (source == 175)
            Sub_0802FF64(gs, 0);
    }
    else
    {
        if (Sub_0800B3EC(gs))
            return FALSE;
        source = Sub_0800FE4C(gs, &pos, &damage, &kind);
        if (source == 175 && damage != 0 && Sub_0805A368() != 1)
        {
            Sub_0802FF64(gs, 0);
            Sub_0802FF64(gs, 6);
        }
        else
        {
            return FALSE;
        }
    }

    Sub_0800F77C(&hitPos, pos.x, pos.y);
    switch (kind)
    {
    case 0:
    default:
        Sub_08029E54(111);
        break;
    case 1:
        Sub_08029E54(22);
        break;
    }
    if (!Sub_08048450(gs, -damage, &hitPos, kind) && source == 175)
        Sub_0805A330(gs);
    return TRUE;
}

// 0x0800AE00
void Game_PlayerPosTask(struct Task *task, struct GameState *gs)
{
    if (GameState_AreTasksStopped(gs) == 1)
        Task_Destroy(task);
    else if (gs->player != NULL)
        Sub_080117BC(gs, &gs->playerPos);
}

// 0x0800AE30
bool32 Game_CheckDoors(struct GameState *gs)
{
    if (Sub_0800B3D0(gs) != 1)
    {
        s32 door = Sub_0800E508(gs);

        if (door != -1)
        {
            Game_EnterDoor(gs, door);
            return TRUE;
        }
    }
    return FALSE;
}

// 0x0800AE60
void Game_EnterDoor(struct GameState *gs, s32 door)
{
    struct WarpInfo warp;
    struct Vec2s pos;
    u32 fx = 0;
    u16 destMap;
    u16 oldMusic;

    Sub_08012194(Sub_08011FF0(gs->map), door, &warp);
    destMap = Sub_0800E9E8(gs, door, &pos);
    GameState_SetLockFlags(gs, 0x59);
    Sub_0800C16C(gs);
    oldMusic = gs->unk22;
    if (oldMusic != Sub_08076264(gs, destMap))
        Sub_08029DF4(4);
    Sub_08082BC4(gs);
    Sub_080A6F8C(gs);

    switch (warp.type)
    {
    default:
        if (warp.id != warp.destId || warp.destMap != gs->map)
            gs->doorTask = Sub_08038F38(gs, warp.type, &pos, 0);
        break;
    case 64:
        gs->doorTask = Sub_08039348(gs, warp.type, &pos, 0);
        break;
    case 66:
        gs->doorTask = Sub_08039724(gs, warp.type, &pos, 0);
        break;
    case 69:
        gs->doorTask = Sub_08039D30(gs, warp.type, &pos, 0);
        break;
    case 74:
        gs->doorTask = Sub_08039B40(gs, warp.type, &pos, 0);
        break;
    case 72:
        Sub_0800C0BC(gs);
        gs->doorTask = Sub_0803A208(gs, warp.type, &pos, 0);
        break;
    case 75:
        break;
    }

    GameState_ClearInvincible(gs);
    Sub_080118BC(gs, 0);
    if (Sub_080175A8(gs) != 2)
    {
        Sub_08017780(gs);
        Sub_08017C24(gs, 3);
        Sub_08017C24(gs, 0);
        if (Sub_0801BC0C(&fx, 0x110))
            Sub_0801B1C4();
    }
    else
    {
        Sub_08017C24(gs, 3);
        Sub_08017C24(gs, 0);
    }
    if (warp.type != 72 && !GameState_GetUnk11(gs))
        Sub_0802FF64(gs, 0);

    if (warp.type == 75 || (warp.id == warp.destId && warp.destMap == gs->map))
        Sub_0806AC1C(gs, GameState_GetMapType(gs));
    else if (warp.type != 69)
        Task_Create((TaskFunc)Door_WaitThenFadeTask, gs, 0x6020);
    else
        Task_Create((TaskFunc)Door_WaitTask, gs, 0x6020);
}

// 0x0800B058
void Door_WaitThenFadeTask(struct Task *task, struct GameState *gs)
{
    if (gs->doorTask == NULL)
    {
        if (Demo_IsActive())
            Sub_080191F0(-1, -2, 0, 16, 0x7FFF);
        else
            Sub_080191F0(-1, -2, 0, 16, 0);
        Task_SetFunc(task, (TaskFunc)Door_ReloadTask);
    }
}

// 0x0800B0B8
void Door_WaitTask(struct Task *task, struct GameState *gs)
{
    if (gs->doorTask == NULL)
        Task_SetFunc(task, (TaskFunc)Door_ReloadTask);
}

// 0x0800B0D8
void Door_ReloadTask(struct Task *task, struct GameState *gs)
{
    if (Sub_08019B88() == 0)
    {
        GameState_SetState(gs, GAME_STATE_RELOAD);
        Task_Destroy(task);
    }
}

// 0x0800B0FC
void Game_RestartMap(struct GameState *gs)
{
    Spawn_SetMap(gs, gs->map, gs->entrance);
    GameState_SetState(gs, GAME_STATE_RELOAD);
}

// 0x0800B118
void Sub_0800B118(struct Task *task, struct GameState *gs)
{
    if (gs->doorTask == NULL)
    {
        Sub_08019084(-1, -2, 0, 16, 0);
        Task_SetFunc(task, (TaskFunc)Sub_0800B150);
    }
}

// 0x0800B150
void Sub_0800B150(struct Task *task, struct GameState *gs)
{
    if (Sub_08019B88() == 0)
    {
        GameState_ResetRun(gs);
        GameState_SetState(gs, GAME_STATE_EXIT);
        Task_Destroy(task);
    }
}

// 0x0800B17C
void Game_ExitTo(struct GameState *gs, s32 id, void (*callback)(struct GameState *gs), s32 fadeType)
{
    if (id != -1 && id != 10)
        Sub_0800B4B0(gs, id);
    GameState_ResetRun(gs);
    GameState_InitLockFlags(gs, 0xFFFF);
    GameState_SetState(gs, GAME_STATE_EXIT);
    gExitRequest.callback = callback;
    gExitRequest.fadeType = fadeType;
}

// 0x0800B1C0
void Game_ExitToMap(struct GameState *gs, s32 id, s32 map)
{
    Spawn_SetMap(gs, map, ENTRANCE_NONE);
    Sub_0800B4B0(gs, id);
    GameState_ResetRun(gs);
    GameState_InitLockFlags(gs, 0xFFFF);
    GameState_SetState(gs, GAME_STATE_RELOAD);
}

// 0x0800B1F8
void Game_ExitNoFade(struct GameState *gs, s32 id)
{
    Sub_0800B4B0(gs, id);
    GameState_ResetRun(gs);
    GameState_InitLockFlags(gs, 0xFFFF);
    GameState_SetState(gs, GAME_STATE_EXIT_NOFADE);
}

// 0x0800B220
s32 GameState_AreTasksStopped(struct GameState *gs)
{
    return gs->stopTasks;
}

// 0x0800B224
void GameState_StopTasks(struct GameState *gs)
{
    gs->stopTasks = TRUE;
}

// 0x0800B22C
void GameState_AllowTasks(struct GameState *gs)
{
    gs->stopTasks = FALSE;
}

// 0x0800B234
// Tests lockFlags
bool32 Sub_0800B234(struct GameState *gs, u32 mask)
{
    if (gs->lockFlags & mask)
        return TRUE;
    return FALSE;
}

// 0x0800B248
void GameState_InitLockFlags(struct GameState *gs, u16 mask)
{
    gs->lockFlags = mask;
}

// 0x0800B24C
void GameState_ResetLockFlags(struct GameState *gs)
{
    gs->lockFlags = 0;
    gs->stickyLockFlags = 0;
}

// 0x0800B254
void GameState_SetLockFlags(struct GameState *gs, u16 mask)
{
    gs->lockFlags |= mask;
}

// 0x0800B260
void GameState_ClearLockFlags(struct GameState *gs, u16 mask)
{
    gs->lockFlags = (gs->lockFlags & ~mask) | gs->stickyLockFlags;
}

// 0x0800B270
void GameState_ToggleLockFlags(struct GameState *gs, u16 mask)
{
    gs->lockFlags ^= mask;
}

// 0x0800B27C
void GameState_InitStickyLockFlags(struct GameState *gs, u16 mask)
{
    gs->stickyLockFlags = mask;
}

// 0x0800B280
void GameState_SetStickyLockFlags(struct GameState *gs, u16 mask)
{
    gs->stickyLockFlags |= mask;
}

// 0x0800B28C
void GameState_ResetStickyLockFlags(struct GameState *gs)
{
    gs->stickyLockFlags = 0;
}

// 0x0800B294
void GameState_ClearStickyLockFlags(struct GameState *gs, u16 mask)
{
    gs->stickyLockFlags &= ~mask;
}

// 0x0800B2A0
bool32 GameState_IsInvincible(struct GameState *gs)
{
    if (gs->invincibleTimer != 0)
        return TRUE;
    return FALSE;
}

// 0x0800B2BC
void GameState_TickInvincible(struct GameState *gs)
{
    if (gs->invincibleTimer != ROOM_TIMER_FOREVER && gs->invincibleTimer != 0)
        gs->invincibleTimer--;
}

// 0x0800B2DC
void GameState_SetInvincible(struct GameState *gs, u16 frames)
{
    if (gs->invincibleTimer != ROOM_TIMER_FOREVER)
        gs->invincibleTimer = frames;
}

// 0x0800B2F8
void Sub_0800B2F8(struct GameState *gs, u16 frames, u32 arg2)
{
    if (gs->invincibleTimer != ROOM_TIMER_FOREVER)
    {
        gs->invincibleTimer = frames;
        Sub_0800B368(gs, arg2);
    }
}

// 0x0800B320
void GameState_SetInvincibleForever(struct GameState *gs)
{
    gs->invincibleTimer = ROOM_TIMER_FOREVER;
}

// 0x0800B330
bool32 GameState_IsInvincibleForever(struct GameState *gs)
{
    if (gs->invincibleTimer == ROOM_TIMER_FOREVER)
        return TRUE;
    return FALSE;
}

// 0x0800B34C
void GameState_ClearInvincible(struct GameState *gs)
{
    gs->invincibleTimer = 0;
}

// 0x0800B35C
void GameState_ClearDoorTask(struct GameState *gs)
{
    gs->doorTask = NULL;
}

// 0x0800B368
void Sub_0800B368(struct GameState *gs, u32 value)
{
    gs->unk10A = value;
}

// 0x0800B374
u8 Sub_0800B374(struct GameState *gs)
{
    return gs->unk10A;
}

// 0x0800B380
void Sub_0800B380(struct GameState *gs, u32 value)
{
    gs->unk09_0 = value;
}

// 0x0800B394
bool32 GameState_IsMenuOpen(struct GameState *gs)
{
    if (gs->menuId == 0)
        return FALSE;
    return TRUE;
}

// 0x0800B3A8
bool32 GameState_IsMenuReady(struct GameState *gs)
{
    if (gs->menuReady == 0)
        return FALSE;
    return TRUE;
}

// 0x0800B3BC
void Sub_0800B3BC(struct GameState *gs, u32 value)
{
    gs->unk09_1 = value;
}

// 0x0800B3D0
s32 Sub_0800B3D0(struct GameState *gs)
{
    return gs->unk09_1;
}

// 0x0800B3D8
void Sub_0800B3D8(struct GameState *gs, u32 value)
{
    gs->unk09_2 = value;
}

// 0x0800B3EC
s32 Sub_0800B3EC(struct GameState *gs)
{
    return gs->unk09_2;
}

// 0x0800B3F4
struct GameState *GameState_Get(void)
{
    return &gGameState;
}

// 0x0800B3FC
s32 GameState_GetMapArea(struct GameState *gs)
{
    return gs->mapArea;
}

// 0x0800B400
s32 GameState_GetMapType(struct GameState *gs)
{
    return gs->mapType;
}

// 0x0800B404
void Sub_0800B404(struct GameState *gs, u8 value)
{
    gs->unkEF = value;
}

// 0x0800B40C
void Sub_0800B40C(struct GameState *gs, u8 value)
{
    gs->unkF0 = value;
}

// 0x0800B414
void Sub_0800B414(struct GameState *gs, u8 value)
{
    gs->unkF1 = value;
}

// 0x0800B41C
void Sub_0800B41C(struct GameState *gs, u8 value)
{
    gs->unkF2 = value;
}

// 0x0800B424
u8 Sub_0800B424(struct GameState *gs)
{
    return gs->unkEF;
}

// 0x0800B42C
// Returns unkEF, not unkF0: looks like a copy-paste bug in the original.
u8 Sub_0800B42C(struct GameState *gs)
{
    return gs->unkEF;
}

// 0x0800B434
bool32 Sub_0800B434(struct GameState *gs)
{
    return gs->unkF1;
}

// 0x0800B43C
u8 Sub_0800B43C(struct GameState *gs)
{
    return gs->unkF2;
}

// 0x0800B444
u8 Sub_0800B444(struct GameState *gs)
{
    return gs->unk15C;
}

// 0x0800B450
void Sub_0800B450(struct GameState *gs, u8 value)
{
    gs->unk15C = value;
}

// 0x0800B45C
void Sub_0800B45C(struct GameState *gs, u16 *out1, u16 *out2)
{
    *out1 = gs->unk1A;
    *out2 = gs->unk1C;
}

// 0x0800B468
u8 Sub_0800B468(struct GameState *gs)
{
    return gs->unk73;
}

// 0x0800B470
s32 GameState_GetGearCount(struct GameState *gs)
{
    s32 count = gs->unkEF != 0;

    if (gs->unkF0 != 0)
        count++;
    return count;
}

// 0x0800B490
bool32 Sub_0800B490(struct GameState *gs, u32 id)
{
    u32 bit = id - 1;

    if (bit > 17 || !(gs->unk98 & (1 << bit)))
        return FALSE;
    return TRUE;
}

// 0x0800B4B0
bool32 Sub_0800B4B0(struct GameState *gs, u32 id)
{
    u32 bit = id - 1;

    if (bit > 17)
        return FALSE;
    gs->unk98 |= 1 << bit;
    return TRUE;
}

// 0x0800B4D0
bool32 Sub_0800B4D0(struct GameState *gs, u32 id)
{
    u32 bit = id - 1;

    if (bit > 17 || !(gs->unk9C & (1 << bit)))
        return FALSE;
    return TRUE;
}

// 0x0800B4F0
bool32 Sub_0800B4F0(struct GameState *gs, u32 id)
{
    u32 bit = id - 1;

    if (bit > 17)
        return FALSE;
    gs->unk9C |= 1 << bit;
    return TRUE;
}

// 0x0800B510
s16 GameState_GetEnergy(struct GameState *gs)
{
    return gs->energy;
}

// 0x0800B518
s16 GameState_SetEnergy(struct GameState *gs, s16 energy)
{
    gs->energy = energy;
    return gs->energy;
}

// 0x0800B524
u8 Sub_0800B524(struct GameState *gs)
{
    return gs->unkEE;
}

// 0x0800B52C
void Sub_0800B52C(struct GameState *gs, u8 value)
{
    gs->unkEE = value;
}

// 0x0800B534
struct KeyState *GameState_GetKeys(struct GameState *gs)
{
    return &gs->keys;
}

// 0x0800B538
void GameState_SetStereoMode(struct GameState *gs, u8 mode)
{
    gs->stereoMode = mode;
    Sub_080F86A4(mode);
}

// 0x0800B54C
u8 GameState_GetStereoMode(struct GameState *gs)
{
    return gs->stereoMode;
}

// 0x0800B550
void GameState_SetUnk0D(struct GameState *gs, u8 value)
{
    gs->unk0D = value;
}

// 0x0800B554
u8 Sub_0800B554(struct GameState *gs)
{
    return gs->unk0D;
}

// 0x0800B558
void GameState_SetUnk0E(struct GameState *gs, u8 value)
{
    gs->unk0E = value;
}

// 0x0800B55C
u8 GameState_GetUnk0E(struct GameState *gs)
{
    return gs->unk0E;
}

// 0x0800B560
void Sub_0800B560(struct GameState *gs, u8 value)
{
    gs->unk10C = value;
}

// 0x0800B56C
u8 Sub_0800B56C(struct GameState *gs)
{
    return gs->unk10C;
}

// 0x0800B578
void GameState_ClearRoomFlags(struct GameState *gs)
{
    memset(gs->roomFlags, 0, sizeof(gs->roomFlags));
}

// 0x0800B588
void GameState_ClearRunFlags(struct GameState *gs)
{
    memset(gs->runFlags, 0, 51);
    memset(gs->unkDE, 0, sizeof(gs->unkDE));
}

// 0x0800B5A8
void Sub_0800B5A8(struct GameState *gs)
{
    memset(gs->runFlags, 0, 51);
    memset(gs->unkDE, 0, sizeof(gs->unkDE));
}

// 0x0800B5C8
void Sub_0800B5C8(struct GameState *gs)
{
    memset(gs->unk75, 0, sizeof(gs->unk75));
}

// 0x0800B5D8
void GameFlag_Set(struct GameState *gs, s32 flag)
{
    s32 index;
    s32 bit;

    if (flag < GAME_FLAG_COUNT)
    {
        if (flag < GAME_FLAG_ROOM_COUNT)
        {
            index = flag >> 3;
            bit = flag & 7;
            gs->roomFlags[index] |= 1 << bit;
        }
        else
        {
            flag -= GAME_FLAG_ROOM_COUNT;
            index = flag >> 3;
            bit = flag & 7;
            gs->runFlags[index] |= 1 << bit;
        }
    }
}

// 0x0800B614
void GameFlag_Clear(struct GameState *gs, s32 flag)
{
    s32 index;
    s32 bit;

    if (flag < GAME_FLAG_COUNT)
    {
        if (flag < GAME_FLAG_ROOM_COUNT)
        {
            index = flag >> 3;
            bit = flag & 7;
            if ((gs->roomFlags[index] >> bit) & 1)
                gs->roomFlags[index] ^= 1 << bit;
        }
        else
        {
            flag -= GAME_FLAG_ROOM_COUNT;
            index = flag >> 3;
            bit = flag & 7;
            if ((gs->runFlags[index] >> bit) & 1)
                gs->runFlags[index] ^= 1 << bit;
        }
    }
}

// 0x0800B660
bool32 GameFlag_Get(struct GameState *gs, s32 flag)
{
    s32 index;
    s32 bit;

    if (flag < GAME_FLAG_COUNT)
    {
        if (flag < GAME_FLAG_ROOM_COUNT)
        {
            index = flag >> 3;
            bit = flag & 7;
            if ((gs->roomFlags[index] >> bit) & 1)
                return TRUE;
        }
        else
        {
            flag -= GAME_FLAG_ROOM_COUNT;
            index = flag >> 3;
            bit = flag & 7;
            if ((gs->runFlags[index] >> bit) & 1)
                return TRUE;
        }
    }
    return FALSE;
}

// 0x0800B6A8
void GameVar_Set(struct GameState *gs, s32 index, u16 value)
{
    gs->unkDE[index] = value;
}

// 0x0800B6B4
u16 GameVar_Get(struct GameState *gs, s32 index)
{
    return gs->unkDE[index];
}

// 0x0800B6C0
void GameVar_Clear(struct GameState *gs, s32 index)
{
    gs->unkDE[index] = 0;
}

// The functions below take op 0 = set, 1 = clear, anything else = query,
// and return the resulting bit.

// 0x0800B6CC
s32 Sub_0800B6CC(struct GameState *gs, s32 id, s32 op)
{
    s32 index;
    s32 bit;

    if (id > 255)
        return 0;
    index = id / 8;
    bit = Mod(id, 8);
    if (op == 0)
        gs->unk75[index] |= 1 << bit;
    else if (op == 1)
        gs->unk75[index] &= ~(1 << bit);
    return (gs->unk75[index] & (1 << bit)) >> bit;
}

// 0x0800B728
u32 Sub_0800B728(struct GameState *gs, s32 bit, s32 op)
{
    if (op == 0)
    {
        gs->unkA0 |= 1 << bit;
        gs->unkA4 |= 1 << bit;
    }
    else if (op == 1)
    {
        gs->unkA0 &= ~(1 << bit);
        gs->unkA4 &= ~(1 << bit);
    }
    return (gs->unkA0 & (1 << bit)) >> bit;
}

// 0x0800B778
s32 Sub_0800B778(struct GameState *gs)
{
    s32 i;
    s32 count = 0;
    u32 bits = gs->unkA0;

    for (i = 0; i < 32; i++)
    {
        if (bits & 1)
            count++;
        bits >>= 1;
    }
    return count;
}

// 0x0800B7A0
u32 Sub_0800B7A0(struct GameState *gs, s32 bit, s32 op)
{
    if (op == 0)
        gs->unkA4 |= 1 << bit;
    else if (op == 1)
        gs->unkA4 &= ~(1 << bit);
    return (gs->unkA4 & (1 << bit)) >> bit;
}

// 0x0800B7DC
s32 Sub_0800B7DC(struct GameState *gs, s32 bit, s32 op)
{
    if (op == 0)
        gs->unk97 |= 1 << bit;
    else if (op == 1)
        gs->unk97 &= ~(1 << bit);
    return (gs->unk97 & (1 << bit)) >> bit;
}

// 0x0800B814
s32 Sub_0800B814(struct GameState *gs, s32 bit, s32 op)
{
    if (op == 0)
        gs->unk96 |= 1 << bit;
    else if (op == 1)
        gs->unk96 &= ~(1 << bit);
    return (gs->unk96 & (1 << bit)) >> bit;
}

// 0x0800B84C
void GameState_GiveItem(struct GameState *gs, u32 item)
{
    switch (item)
    {
    case 0:
        gs->itemKeysA[0] = 120;
        gs->itemKeysB[0] = 222;
        break;
    case 1:
        gs->itemKeysA[3] = 23;
        gs->itemKeysB[1] = 95;
        break;
    case 2:
        gs->itemKeysA[4] = 10;
        gs->itemKeysB[3] = 82;
        break;
    case 3:
        gs->itemKeysA[8] = 146;
        gs->itemKeysB[4] = 251;
        break;
    case 4:
        gs->itemKeysA[9] = 102;
        gs->itemKeysB[5] = 66;
        break;
    case 5:
        gs->itemKeysA[10] = 87;
        gs->itemKeysB[10] = 199;
        break;
    case 6:
        gs->itemKeysA[12] = 200;
        gs->itemKeysB[11] = 144;
        break;
    case 7:
        gs->itemKeysA[13] = 48;
        gs->itemKeysB[12] = 79;
        break;
    case 8:
        gs->itemKeysA[14] = 65;
        gs->itemKeysB[13] = 235;
        break;
    case 9:
        gs->itemKeysA[15] = 156;
        gs->itemKeysB[15] = 87;
        break;
    case 10:
        gs->itemKeysA[16] = 55;
        gs->itemKeysB[16] = 181;
        break;
    case 11:
        gs->itemKeysA[19] = 164;
        gs->itemKeysB[17] = 228;
        break;
    case 12:
        gs->itemKeysA[20] = 206;
        gs->itemKeysB[20] = 187;
        break;
    case 13:
        gs->itemKeysA[21] = 51;
        gs->itemKeysB[21] = 8;
        break;
    case 14:
        gs->itemKeysA[23] = 18;
        gs->itemKeysB[25] = 250;
        break;
    case 15:
        gs->itemKeysA[24] = 113;
        gs->itemKeysB[26] = 81;
        break;
    case 16:
        gs->itemKeysA[25] = 75;
        gs->itemKeysB[27] = 158;
        break;
    case 17:
        gs->itemKeysA[30] = 111;
        gs->itemKeysB[28] = 50;
        break;
    case 18:
        gs->itemKeysA[31] = 84;
        gs->itemKeysB[30] = 210;
        break;
    }
}

// 0x0800BA00
void GameState_RemoveItem(struct GameState *gs, u32 item)
{
    switch (item)
    {
    case 0:
        gs->itemKeysA[0] = 0;
        gs->itemKeysB[0] = 0;
        break;
    case 1:
        gs->itemKeysA[3] = 0;
        gs->itemKeysB[1] = 0;
        break;
    case 2:
        gs->itemKeysA[4] = 0;
        gs->itemKeysB[3] = 0;
        break;
    case 3:
        gs->itemKeysA[8] = 0;
        gs->itemKeysB[4] = 0;
        break;
    case 4:
        gs->itemKeysA[9] = 0;
        gs->itemKeysB[5] = 0;
        break;
    case 5:
        gs->itemKeysA[10] = 0;
        gs->itemKeysB[10] = 0;
        break;
    case 6:
        gs->itemKeysA[12] = 0;
        gs->itemKeysB[11] = 0;
        break;
    case 7:
        gs->itemKeysA[13] = 0;
        gs->itemKeysB[12] = 0;
        break;
    case 8:
        gs->itemKeysA[14] = 0;
        gs->itemKeysB[13] = 0;
        break;
    case 9:
        gs->itemKeysA[15] = 0;
        gs->itemKeysB[15] = 0;
        break;
    case 10:
        gs->itemKeysA[16] = 0;
        gs->itemKeysB[16] = 0;
        break;
    case 11:
        gs->itemKeysA[19] = 0;
        gs->itemKeysB[17] = 0;
        break;
    case 12:
        gs->itemKeysA[20] = 0;
        gs->itemKeysB[20] = 0;
        break;
    case 13:
        gs->itemKeysA[21] = 0;
        gs->itemKeysB[21] = 0;
        break;
    case 14:
        gs->itemKeysA[23] = 0;
        gs->itemKeysB[25] = 0;
        break;
    case 15:
        gs->itemKeysA[24] = 0;
        gs->itemKeysB[26] = 0;
        break;
    case 16:
        gs->itemKeysA[25] = 0;
        gs->itemKeysB[27] = 0;
        break;
    case 17:
        gs->itemKeysA[30] = 0;
        gs->itemKeysB[28] = 0;
        break;
    case 18:
        gs->itemKeysA[31] = 0;
        gs->itemKeysB[30] = 0;
        break;
    }
}

// 0x0800BB9C
bool32 GameState_HasItem(struct GameState *gs, u32 item)
{
    switch (item)
    {
    case 0:
        if (gs->itemKeysA[0] == 120 && gs->itemKeysB[0] == 222)
            return TRUE;
        break;
    case 1:
        if (gs->itemKeysA[3] == 23 && gs->itemKeysB[1] == 95)
            return TRUE;
        break;
    case 2:
        if (gs->itemKeysA[4] == 10 && gs->itemKeysB[3] == 82)
            return TRUE;
        break;
    case 3:
        if (gs->itemKeysA[8] == 146 && gs->itemKeysB[4] == 251)
            return TRUE;
        break;
    case 4:
        if (gs->itemKeysA[9] == 102 && gs->itemKeysB[5] == 66)
            return TRUE;
        break;
    case 5:
        if (gs->itemKeysA[10] == 87 && gs->itemKeysB[10] == 199)
            return TRUE;
        break;
    case 6:
        if (gs->itemKeysA[12] == 200 && gs->itemKeysB[11] == 144)
            return TRUE;
        break;
    case 7:
        if (gs->itemKeysA[13] == 48 && gs->itemKeysB[12] == 79)
            return TRUE;
        break;
    case 8:
        if (gs->itemKeysA[14] == 65 && gs->itemKeysB[13] == 235)
            return TRUE;
        break;
    case 9:
        if (gs->itemKeysA[15] == 156 && gs->itemKeysB[15] == 87)
            return TRUE;
        break;
    case 10:
        if (gs->itemKeysA[16] == 55 && gs->itemKeysB[16] == 181)
            return TRUE;
        break;
    case 11:
        if (gs->itemKeysA[19] == 164 && gs->itemKeysB[17] == 228)
            return TRUE;
        break;
    case 12:
        if (gs->itemKeysA[20] == 206 && gs->itemKeysB[20] == 187)
            return TRUE;
        break;
    case 13:
        if (gs->itemKeysA[21] == 51 && gs->itemKeysB[21] == 8)
            return TRUE;
        break;
    case 14:
        if (gs->itemKeysA[23] == 18 && gs->itemKeysB[25] == 250)
            return TRUE;
        break;
    case 15:
        if (gs->itemKeysA[24] == 113 && gs->itemKeysB[26] == 81)
            return TRUE;
        break;
    case 16:
        if (gs->itemKeysA[25] == 75 && gs->itemKeysB[27] == 158)
            return TRUE;
        break;
    case 17:
        if (gs->itemKeysA[30] == 111 && gs->itemKeysB[28] == 50)
            return TRUE;
        break;
    case 18:
        if (gs->itemKeysA[31] == 84 && gs->itemKeysB[30] == 210)
            return TRUE;
        break;
    }
    return FALSE;
}

// 0x0800BE40
void GameState_SetClearKey(struct GameState *gs)
{
    gs->clearKeyA = 0x240A;
    gs->clearKeyB = 0xAC01;
}

// 0x0800BE5C
bool32 GameState_HasClearKey(struct GameState *gs)
{
    if (gs->clearKeyA == 0x240A && gs->clearKeyB == 0xAC01)
        return TRUE;
    return FALSE;
}

// 0x0800BE8C
void Sub_0800BE8C(struct GameState *gs)
{
    gs->unk15D = 1;
}

// 0x0800BE9C
void Sub_0800BE9C(struct GameState *gs)
{
    gs->unk15D = 0;
}

// 0x0800BEAC
s32 GameState_GetEquippedItem(struct GameState *gs)
{
    if (GameState_HasItem(gs, 3) == 1)
        return 1;
    if (GameState_HasItem(gs, 4) == 1)
        return 2;
    if (GameState_HasItem(gs, 5) == 1)
        return 3;
    if (GameState_HasItem(gs, 6) == 1)
        return 4;
    if (GameState_HasItem(gs, 7) == 1)
        return 5;
    return 0;
}

// 0x0800BF08
void GameState_EquipItem(struct GameState *gs, s32 item)
{
    GameState_RemoveItem(gs, 3);
    GameState_RemoveItem(gs, 4);
    GameState_RemoveItem(gs, 5);
    GameState_RemoveItem(gs, 6);
    GameState_RemoveItem(gs, 7);
    GameState_GiveItem(gs, 2);
    switch (item)
    {
    case 1:
        GameState_GiveItem(gs, 3);
        break;
    case 2:
        GameState_GiveItem(gs, 4);
        break;
    case 3:
        GameState_GiveItem(gs, 5);
        break;
    case 4:
        GameState_GiveItem(gs, 6);
        break;
    case 5:
        GameState_GiveItem(gs, 7);
        break;
    }
}

// 0x0800BF9C
s32 Sub_0800BF9C(struct GameState *gs)
{
    if (gs->unk72 == 0)
        return 0;
    if (gs->unk72 > 10 || gUnk_08221228[gs->unk72] != gs->unk110)
    {
        Sub_0800BFE0(gs, 0);
        return 0;
    }
    return gs->unk72;
}

// 0x0800BFE0
void Sub_0800BFE0(struct GameState *gs, u32 value)
{
    if (value > 10)
        value = 0;
    gs->unk72 = value;
    gs->unk110 = gUnk_08221228[value];
}

// 0x0800C00C
u32 Game_GetPlayTime(void)
{
    return gPlayTime;
}

// 0x0800C018
u8 Sub_0800C018(struct GameState *gs)
{
    return gs->unk15E;
}

// 0x0800C024
void Sub_0800C024(struct GameState *gs)
{
    gs->unk15FNext = 1;
}

// 0x0800C034
void Sub_0800C034(struct GameState *gs)
{
    gs->unk15E = gs->unk15FNext;
    gs->unk15FNext = 0;
}

// 0x0800C054
void Sub_0800C054(struct GameState *gs)
{
    gs->unk15E = 0;
    gs->unk15FNext = 0;
}

// 0x0800C06C
u8 Sub_0800C06C(struct GameState *gs)
{
    return gs->unk160;
}

// 0x0800C078
void Sub_0800C078(struct GameState *gs)
{
    gs->unk161Next = 1;
}

// 0x0800C088
void Sub_0800C088(struct GameState *gs)
{
    gs->unk160 = gs->unk161Next;
    gs->unk161Next = 0;
}

// 0x0800C0A4
void Sub_0800C0A4(struct GameState *gs)
{
    gs->unk160 = 0;
    gs->unk161Next = 0;
}

// 0x0800C0BC
void Sub_0800C0BC(struct GameState *gs)
{
    gs->unkF8 = Sub_080175B8(gs);
    gs->unkF9 = Sub_080304C8(gs);
    gs->unkFA = Sub_08036778(gs);
    gs->unkFB = Sub_08036788(gs);
}

// 0x0800C0F4
void Sub_0800C0F4(struct GameState *gs, struct Vec2s *pos)
{
    if (Sub_0800C18C(gs) == 1)
        Sub_08036860(gs, pos, gs->unkF8, gs->unkF9, gs->unkFA, gs->unkFB);
    else
        Sub_08036860(gs, pos, 3, 3, 0, 1);
}

// 0x0800C150
void Sub_0800C150(struct GameState *gs, s8 a, s8 b, s8 c, s8 d)
{
    gs->unkF8 = a;
    gs->unkF9 = b;
    gs->unkFA = c;
    gs->unkFB = d;
}

// 0x0800C16C
void Sub_0800C16C(struct GameState *gs)
{
    gs->unkF8 = -1;
    gs->unkF9 = -1;
    gs->unkFA = SPAWN_DIR_NONE;
    gs->unkFB = SPAWN_DIR_NONE;
}

// 0x0800C18C
bool32 Sub_0800C18C(struct GameState *gs)
{
    if (gs->unkFA != SPAWN_DIR_NONE)
        return TRUE;
    return FALSE;
}

// 0x0800C1A4
void Sub_0800C1A4(struct GameState *gs, s8 *a, s8 *b, s8 *c, s8 *d)
{
    *a = gs->unkF8;
    *b = gs->unkF9;
    *c = gs->unkFA;
    *d = gs->unkFB;
}

// 0x0800C1D0
void GameState_ClearMapArea(struct GameState *gs)
{
    gs->mapArea = 0;
}

// 0x0800C1D8
void Sub_0800C1D8(struct GameState *gs, u8 value)
{
    gs->unk95 = value;
}

// 0x0800C1E0
u8 Sub_0800C1E0(struct GameState *gs)
{
    return gs->unk95;
}

// 0x0800C1E8
s32 GameState_GetMap(struct GameState *gs)
{
    return gs->map;
}

// 0x0800C1EC
void GameState_SetMap(struct GameState *gs, u8 map)
{
    gs->map = map;
}

// 0x0800C1F0
void GameState_SetEntrance(struct GameState *gs, u8 entrance)
{
    gs->entrance = entrance;
}

// 0x0800C1F4
s32 GameState_GetUnk11(struct GameState *gs)
{
    return gs->unk11;
}

// 0x0800C1F8
s32 Map_GetType(u32 map)
{
    return gMapInfo[map].type;
}

// 0x0800C20C
s32 Map_GetArea(u32 map)
{
    return gMapInfo[map].area;
}

// 0x0800C220
void GameState_ApplySpawn(struct GameState *gs)
{
    const struct MapInfo *info = gMapInfo;
    struct SpawnInfo *spawn = &gSpawnInfo;

    gs->mapSize = &gUnk_02025A60;
    gs->map = spawn->map;
    gs->entrance = spawn->entrance;
    gs->unk16 = spawn->unk0;
    gs->unk18 = spawn->unk2;
    gs->mapType = Map_GetType(gs->map);
    gs->mapArea = Map_GetArea(gs->map);
    gs->unk11 = info[gs->map].unk20;
    Sub_08012B84(gs->unk48, 0, 0, 0, 0);
}

// 0x0800C284
void Spawn_SetMap(struct GameState *gs, s32 map, s32 entrance)
{
    struct Vec2s pos;

    CPU_FILL32(0, gUnk_02034758, sizeof(gUnk_02034758));
    Spawn_Set(gs, map, Sub_0800EB70(map, entrance, &pos), &pos);
}

// 0x0800C2CC
void Spawn_Set(struct GameState *gs, s32 map, s32 entrance, struct Vec2s *pos)
{
    struct Vec2s out;

    Sub_0800EBDC(map, pos, &out);
    gSpawnInfo.map = map;
    gSpawnInfo.entrance = entrance;
    gSpawnInfo.unk0 = out.x;
    gSpawnInfo.unk2 = out.y;
    gSpawnInfo.x = pos->x;
    gSpawnInfo.y = pos->y;
    gSpawnInfo.unkA = Sub_08076264(gs, map);
    gSpawnInfo.unkC = 0;
}

// 0x0800C330
void Spawn_GetPos(struct Vec2s *pos)
{
    pos->x = gSpawnInfo.x;
    pos->y = gSpawnInfo.y;
}

// 0x0800C340
s32 Spawn_GetWarpType(void)
{
    struct WarpInfo warp;

    if (gSpawnInfo.entrance != ENTRANCE_NONE
     && Sub_08012194(Sub_08011FF0(gSpawnInfo.map), gSpawnInfo.entrance, &warp))
        return warp.type;
    return WARP_TYPE_NONE;
}

// 0x0800C378
s32 Spawn_GetWarpDir(void)
{
    struct WarpInfo warp;

    if (gSpawnInfo.entrance != ENTRANCE_NONE
     && Sub_08012194(Sub_08011FF0(gSpawnInfo.map), gSpawnInfo.entrance, &warp))
        return warp.dir;
    return -1;
}

// 0x0800C3AC
bool32 GameState_LoadMap(struct GameState *gs)
{
    switch (gs->subStep)
    {
    case 0:
        GameState_ApplySpawn(gs);
        Sub_0800701C();
        Sub_0801D174();
        break;
    case 1:
        Sub_08011F70(gs->map);
        Sub_080125FC(gs->map);
        Sub_0801291C();
        return TRUE;
    }
    gs->subStep++;
    return FALSE;
}

// 0x0800C3F0
bool32 Sub_0800C3F0(struct GameState *gs)
{
    if (Dma_CheckRequest(-1) == -1)
        return FALSE;
    Oam_ResetAndTransfer();
    Sprite_InitSystem(0);
    Sub_08006724(0, 0);
    gs->subStep = 0;
    return TRUE;
}
