#ifndef GUARD_GAME_STATE_H
#define GUARD_GAME_STATE_H

#include "global.h"
#include "irq_dma.h"
#include "input.h"

// GameState.state (index into gGameStateFuncs)
#define GAME_STATE_LOAD        0
#define GAME_STATE_PLAY        1
#define GAME_STATE_RELOAD      2
#define GAME_STATE_DEAD        3
#define GAME_STATE_EXIT        4
#define GAME_STATE_EXIT_NOFADE 5
#define GAME_STATE_MENU_OPEN   6
#define GAME_STATE_MENU_CLOSE  7

#define ENTRANCE_NONE          0xFF
#define ROOM_TIMER_FOREVER     0xFF
#define WARP_TYPE_NONE         0xFFFF
#define SPAWN_DIR_NONE         2

#define GAME_FLAG_COUNT        0x200
#define GAME_FLAG_ROOM_COUNT   100   // flags below this live in roomFlags

struct GameState;

struct Vec2s
{
    s16 x;
    s16 y;
};

struct Vec2i
{
    s32 x;
    s32 y;
};

struct Rect16
{
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
};

struct MapSize
{
    u8 filler00[0x18];
    s16 width;
};

// Callbacks run while opening (0..2) and closing (3..4) a full-screen menu
struct MenuCallbacks
{
    /* 0x00 */ void (*openStart)(struct GameState *gs);
    /* 0x04 */ s32 (*openWait)(struct GameState *gs);
    /* 0x08 */ void (*openDone)(struct GameState *gs);
    /* 0x0C */ void (*closeStart)(struct GameState *gs);
    /* 0x10 */ s32 (*closeWait)(struct GameState *gs);
};

struct GameState
{
    /* 0x000 */ struct Task *task;
    /* 0x004 */ u8 state;
    /* 0x005 */ u8 prevState;
    /* 0x006 */ u8 step;
    /* 0x007 */ u8 subStep;
    /* 0x008 */ u8 unk08;
    /* 0x009 */ u8 unk09_0:1;
                u8 unk09_1:1;
                u8 unk09_2:1;
    /* 0x00A */ u8 menuId;
    /* 0x00B */ u8 menuReady;
    /* 0x00C */ u8 stereoMode;
    /* 0x00D */ u8 unk0D;           // nonzero disables rumble
    /* 0x00E */ u8 unk0E;
    /* 0x00F */ u8 mapArea;
    /* 0x010 */ u8 mapType;
    /* 0x011 */ u8 unk11;
    /* 0x012 */ u8 map;
    /* 0x013 */ u8 entrance;
    /* 0x014 */ u8 stopTasks;
    /* 0x016 */ u16 unk16;
    /* 0x018 */ u16 unk18;
    /* 0x01A */ u16 unk1A;
    /* 0x01C */ u16 unk1C;
    /* 0x01E */ u16 lockFlags;
    /* 0x020 */ u16 stickyLockFlags; // bits GameState_ClearLockFlags leaves set
    /* 0x022 */ u16 unk22;
    /* 0x024 */ u32 unk24;
    /* 0x028 */ struct KeyState keys;
    /* 0x034 */ struct MapSize *mapSize;
    /* 0x038 */ struct Task *updateTask;
    /* 0x03C */ struct Task *unk3C;
    /* 0x040 */ struct Task *drawTask;
    /* 0x044 */ void *player;
    /* 0x048 */ u8 unk48[8];
    /* 0x050 */ u8 itemKeysA[32];   // items are stored as pairs of magic bytes
    /* 0x070 */ u16 clearKeyA;
    /* 0x072 */ u8 unk72;
    /* 0x073 */ u8 unk73;
    /* 0x074 */ u8 energyTanks;
    /* 0x075 */ u8 unk75[32];       // 256-entry bitset
    /* 0x095 */ u8 unk95;
    /* 0x096 */ u8 unk96;
    /* 0x097 */ u8 unk97;
    /* 0x098 */ u32 unk98;
    /* 0x09C */ u32 unk9C;
    /* 0x0A0 */ u32 unkA0;
    /* 0x0A4 */ u32 unkA4;
    /* 0x0A8 */ u16 unkA8;
    /* 0x0AA */ u8 runFlags[52];
    /* 0x0DE */ u16 unkDE[8];
    /* 0x0EE */ u8 unkEE;
    /* 0x0EF */ u8 unkEF;           // drill gear upgrades
    /* 0x0F0 */ u8 unkF0;
    /* 0x0F1 */ u8 unkF1;
    /* 0x0F2 */ u8 unkF2;
    /* 0x0F3 */ u8 unkF3;
    /* 0x0F4 */ s16 energy;
    /* 0x0F6 */ u8 unkF6[2];
    /* 0x0F8 */ u8 unkF8;           // player facing/gear carried through a door
    /* 0x0F9 */ s8 unkF9;
    /* 0x0FA */ s8 unkFA;
    /* 0x0FB */ s8 unkFB;
    /* 0x0FC */ u8 roomFlags[13];
    /* 0x109 */ u8 invincibleTimer;
    /* 0x10A */ u8 unk10A;
    /* 0x10B */ u8 running;
    /* 0x10C */ u8 unk10C;
    /* 0x10E */ u16 clearKeyB;
    /* 0x110 */ u16 unk110;
    /* 0x112 */ u8 unk112[4];
    /* 0x116 */ u8 itemKeysB[34];
    /* 0x138 */ void *doorTask;
    /* 0x13C */ u8 unk13C[8];
    /* 0x144 */ struct MenuCallbacks menuCallbacks;
    /* 0x158 */ struct Vec2s playerPos;
    /* 0x15C */ u8 unk15C;
    /* 0x15D */ u8 unk15D;
    /* 0x15E */ u8 unk15E;
    /* 0x15F */ u8 unk15FNext;
    /* 0x160 */ u8 unk160;
    /* 0x161 */ u8 unk161Next;
};

// Where the next map load places the player (0x02034748)
struct SpawnInfo
{
    /* 0x0 */ u16 unk0;
    /* 0x2 */ u16 unk2;
    /* 0x4 */ u16 x;
    /* 0x6 */ u16 y;
    /* 0x8 */ u8 map;
    /* 0x9 */ u8 entrance;
    /* 0xA */ u16 unkA;
    /* 0xC */ u32 unkC;
};

struct WarpInfo
{
    /* 0x0 */ u8 filler0[4];
    /* 0x4 */ u16 destMap;
    /* 0x6 */ u16 destId;
    /* 0x8 */ u8 id;
    /* 0xA */ u16 type;
    /* 0xC */ u8 dir;
};

struct MapInfo
{
    u8 filler00[0x1E];
    /* 0x1E */ u8 area;
    /* 0x1F */ u8 type;
    /* 0x20 */ u8 unk20;
    u8 filler21[3];
};

struct ExitRequest
{
    void (*callback)(struct GameState *gs);
    s8 fadeType;
};

struct DemoInfo
{
    u8 map;
    u8 entrance;
    u8 gear;
    u8 unk3;
    const void *replay; // LZ77
};

struct Demo
{
    /* 0x000 */ u8 replay[0x800];
    /* 0x800 */ struct GameState *gs;
    /* 0x804 */ u8 index;
    /* 0x805 */ u8 started;
    /* 0x806 */ u8 state;
    /* 0x807 */ u8 timer;
};

struct DebugWarp
{
    u8 state;
    struct GameState *gs;
    void (*callback)(void (*done)(void));
};

typedef s32 (*GameStateFunc)(struct Task *task, struct GameState *gs);

extern struct GameState gGameState; // 0x020345C8

void Game_StartMap(u8 map);
void Demo_Task(struct Task *task, void *arg);
void Demo_Start(void);
void Demo_BeginReplay(struct GameState *gs);
bool32 Demo_IsActive(void);
void Sub_08009BDC(void);
void Sub_08009BEC(void);
void Sub_08009C08(void);
void Sub_08009C18(void);
u8 DebugMap_Get(void);
void DebugMap_Set(u8 map);
void DebugMap_Warp(struct GameState *gs);
void DebugMap_Start(void);
void DebugMap_WarpTaskA(struct Task *task, struct DebugWarp *warp);
void DebugMap_WarpTaskB(struct Task *task, struct DebugWarp *warp);
void Game_ResetAll(void);
void Game_Start(void);
void Game_ResetDispRegs(struct GameState *gs);
void GameState_ResetRoom(struct GameState *gs);
void GameState_ResetRun(struct GameState *gs);
void GameState_ResetProgress(struct GameState *gs);
void Game_MainTask(struct Task *task, struct GameState *gs);
s32 GameState_Load(struct Task *task, struct GameState *gs);
s32 GameState_Play(struct Task *task, struct GameState *gs);
void Game_UpdatePlay(struct GameState *gs);
s32 GameState_Reload(struct Task *task, struct GameState *gs);
s32 GameState_Exit(struct Task *task, struct GameState *gs);
s32 GameState_ExitNoFade(struct Task *task, struct GameState *gs);
s32 GameState_Dead(struct Task *task, struct GameState *gs);
s32 GameState_MenuOpen(struct Task *task, struct GameState *gs);
s32 GameState_MenuClose(struct Task *task, struct GameState *gs);
void GameState_SetState(struct GameState *gs, u8 state);
s32 GameState_GetState(struct GameState *gs);
bool32 GameState_IsPlaying(struct GameState *gs);
void GameState_SwapPrevState(struct GameState *gs);
void *Game_PlayArrival(struct GameState *gs);
void MenuCallback_Nop(struct GameState *gs);
void MenuCallback_FadeInWhite(struct GameState *gs);
void MenuCallback_FadeOutWhite(struct GameState *gs);
void MenuCallback_FadeInBlack(struct GameState *gs);
void MenuCallback_FadeOutBlack(struct GameState *gs);
s32 MenuCallback_IsFadeDone(struct GameState *gs);
void Sub_0800AA40(struct GameState *gs);
void Sub_0800AA4C(struct GameState *gs);
void Sub_0800AA58(struct GameState *gs);
void Game_OpenMenu(struct GameState *gs, s32 menuId);
void Game_SetMenuCallback(struct GameState *gs, u32 index, void *callback);
void Game_UpdateTask(struct Task *task, struct GameState *gs);
void Sub_0800AB64(struct GameState *gs);
void Sub_0800AB94(struct Task *task, struct GameState *gs);
void Sub_0800ABB4(struct Task *task, struct GameState *gs);
void Game_DrawTask(struct Task *task, struct GameState *gs);
void Sub_0800AC48(struct Task *task, struct GameState *gs);
void Game_PlayerDamageTask(struct Task *task, struct GameState *gs);
bool32 Game_CheckPlayerDamage(struct GameState *gs);
void Game_PlayerPosTask(struct Task *task, struct GameState *gs);
bool32 Game_CheckDoors(struct GameState *gs);
void Game_EnterDoor(struct GameState *gs, s32 door);
void Door_WaitThenFadeTask(struct Task *task, struct GameState *gs);
void Door_WaitTask(struct Task *task, struct GameState *gs);
void Door_ReloadTask(struct Task *task, struct GameState *gs);
void Game_RestartMap(struct GameState *gs);
void Sub_0800B118(struct Task *task, struct GameState *gs);
void Sub_0800B150(struct Task *task, struct GameState *gs);
void Game_ExitTo(struct GameState *gs, s32 id, void (*callback)(struct GameState *gs), s32 fadeType);
void Game_ExitToMap(struct GameState *gs, s32 id, s32 map);
void Game_ExitNoFade(struct GameState *gs, s32 id);
s32 GameState_AreTasksStopped(struct GameState *gs);
void GameState_StopTasks(struct GameState *gs);
void GameState_AllowTasks(struct GameState *gs);
bool32 Sub_0800B234(struct GameState *gs, u32 mask);
void GameState_InitLockFlags(struct GameState *gs, u16 mask);
void GameState_ResetLockFlags(struct GameState *gs);
void GameState_SetLockFlags(struct GameState *gs, u16 mask);
void GameState_ClearLockFlags(struct GameState *gs, u16 mask);
void GameState_ToggleLockFlags(struct GameState *gs, u16 mask);
void GameState_InitStickyLockFlags(struct GameState *gs, u16 mask);
void GameState_SetStickyLockFlags(struct GameState *gs, u16 mask);
void GameState_ResetStickyLockFlags(struct GameState *gs);
void GameState_ClearStickyLockFlags(struct GameState *gs, u16 mask);
bool32 GameState_IsInvincible(struct GameState *gs);
void GameState_TickInvincible(struct GameState *gs);
void GameState_SetInvincible(struct GameState *gs, u16 frames);
void Sub_0800B2F8(struct GameState *gs, u16 frames, u32 arg2);
void GameState_SetInvincibleForever(struct GameState *gs);
bool32 GameState_IsInvincibleForever(struct GameState *gs);
void GameState_ClearInvincible(struct GameState *gs);
void GameState_ClearDoorTask(struct GameState *gs);
void Sub_0800B368(struct GameState *gs, u32 value);
u8 Sub_0800B374(struct GameState *gs);
void Sub_0800B380(struct GameState *gs, u32 value);
bool32 GameState_IsMenuOpen(struct GameState *gs);
bool32 GameState_IsMenuReady(struct GameState *gs);
void Sub_0800B3BC(struct GameState *gs, u32 value);
s32 Sub_0800B3D0(struct GameState *gs);
void Sub_0800B3D8(struct GameState *gs, u32 value);
s32 Sub_0800B3EC(struct GameState *gs);
struct GameState *GameState_Get(void);
s32 GameState_GetMapArea(struct GameState *gs);
s32 GameState_GetMapType(struct GameState *gs);
void Sub_0800B404(struct GameState *gs, u8 value);
void Sub_0800B40C(struct GameState *gs, u8 value);
void Sub_0800B414(struct GameState *gs, u8 value);
void Sub_0800B41C(struct GameState *gs, u8 value);
u8 Sub_0800B424(struct GameState *gs);
u8 Sub_0800B42C(struct GameState *gs);
bool32 Sub_0800B434(struct GameState *gs);
u8 Sub_0800B43C(struct GameState *gs);
u8 Sub_0800B444(struct GameState *gs);
void Sub_0800B450(struct GameState *gs, u8 value);
void Sub_0800B45C(struct GameState *gs, u16 *out1, u16 *out2);
u8 Sub_0800B468(struct GameState *gs);
s32 GameState_GetGearCount(struct GameState *gs);
bool32 Sub_0800B490(struct GameState *gs, u32 id);
bool32 Sub_0800B4B0(struct GameState *gs, u32 id);
bool32 Sub_0800B4D0(struct GameState *gs, u32 id);
bool32 Sub_0800B4F0(struct GameState *gs, u32 id);
s16 GameState_GetEnergy(struct GameState *gs);
s16 GameState_SetEnergy(struct GameState *gs, s16 energy);
u8 Sub_0800B524(struct GameState *gs);
void Sub_0800B52C(struct GameState *gs, u8 value);
struct KeyState *GameState_GetKeys(struct GameState *gs);
void GameState_SetStereoMode(struct GameState *gs, u8 mode);
u8 GameState_GetStereoMode(struct GameState *gs);
void GameState_SetUnk0D(struct GameState *gs, u8 value);
u8 Sub_0800B554(struct GameState *gs);
void GameState_SetUnk0E(struct GameState *gs, u8 value);
u8 GameState_GetUnk0E(struct GameState *gs);
void Sub_0800B560(struct GameState *gs, u8 value);
u8 Sub_0800B56C(struct GameState *gs);
void GameState_ClearRoomFlags(struct GameState *gs);
void GameState_ClearRunFlags(struct GameState *gs);
void Sub_0800B5A8(struct GameState *gs);
void Sub_0800B5C8(struct GameState *gs);
void GameFlag_Set(struct GameState *gs, s32 flag);
void GameFlag_Clear(struct GameState *gs, s32 flag);
bool32 GameFlag_Get(struct GameState *gs, s32 flag);
void GameVar_Set(struct GameState *gs, s32 index, u16 value);
u16 GameVar_Get(struct GameState *gs, s32 index);
void GameVar_Clear(struct GameState *gs, s32 index);
s32 Sub_0800B6CC(struct GameState *gs, s32 id, s32 op);
u32 Sub_0800B728(struct GameState *gs, s32 bit, s32 op);
s32 Sub_0800B778(struct GameState *gs);
u32 Sub_0800B7A0(struct GameState *gs, s32 bit, s32 op);
s32 Sub_0800B7DC(struct GameState *gs, s32 bit, s32 op);
s32 Sub_0800B814(struct GameState *gs, s32 bit, s32 op);
void GameState_GiveItem(struct GameState *gs, u32 item);
void GameState_RemoveItem(struct GameState *gs, u32 item);
bool32 GameState_HasItem(struct GameState *gs, u32 item);
void GameState_SetClearKey(struct GameState *gs);
bool32 GameState_HasClearKey(struct GameState *gs);
void Sub_0800BE8C(struct GameState *gs);
void Sub_0800BE9C(struct GameState *gs);
s32 GameState_GetEquippedItem(struct GameState *gs);
void GameState_EquipItem(struct GameState *gs, s32 item);
s32 Sub_0800BF9C(struct GameState *gs);
void Sub_0800BFE0(struct GameState *gs, u32 value);
u32 Game_GetPlayTime(void);
u8 Sub_0800C018(struct GameState *gs);
void Sub_0800C024(struct GameState *gs);
void Sub_0800C034(struct GameState *gs);
void Sub_0800C054(struct GameState *gs);
u8 Sub_0800C06C(struct GameState *gs);
void Sub_0800C078(struct GameState *gs);
void Sub_0800C088(struct GameState *gs);
void Sub_0800C0A4(struct GameState *gs);
void Sub_0800C0BC(struct GameState *gs);
void Sub_0800C0F4(struct GameState *gs, struct Vec2s *pos);
void Sub_0800C150(struct GameState *gs, s8 a, s8 b, s8 c, s8 d);
void Sub_0800C16C(struct GameState *gs);
bool32 Sub_0800C18C(struct GameState *gs);
void Sub_0800C1A4(struct GameState *gs, s8 *a, s8 *b, s8 *c, s8 *d);
void GameState_ClearMapArea(struct GameState *gs);
void Sub_0800C1D8(struct GameState *gs, u8 value);
u8 Sub_0800C1E0(struct GameState *gs);
s32 GameState_GetMap(struct GameState *gs);
void GameState_SetMap(struct GameState *gs, u8 map);
void GameState_SetEntrance(struct GameState *gs, u8 entrance);
s32 GameState_GetUnk11(struct GameState *gs);
s32 Map_GetType(u32 map);
s32 Map_GetArea(u32 map);
void GameState_ApplySpawn(struct GameState *gs);
void Spawn_SetMap(struct GameState *gs, s32 map, s32 entrance);
void Spawn_Set(struct GameState *gs, s32 map, s32 entrance, struct Vec2s *pos);
void Spawn_GetPos(struct Vec2s *pos);
s32 Spawn_GetWarpType(void);
s32 Spawn_GetWarpDir(void);
bool32 GameState_LoadMap(struct GameState *gs);
bool32 Sub_0800C3F0(struct GameState *gs);

#endif // GUARD_GAME_STATE_H
