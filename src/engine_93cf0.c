#include "engine_93cf0.h"

extern void Sub_0800FCCC(struct GameState *gs);
extern void Sub_08010A64(s32 amplitude, s32 mode, s32 cycles, s32 period);
extern void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
extern void Sub_080118BC(struct GameState *gs, u32 hide);
extern void Sub_08017780(struct GameState *gs);
extern void Sub_08017C24(struct GameState *gs, u32 mode);
extern u8 Sub_08019B88(void);
extern void Sub_0802140C(struct GameState *gs, s32 anim);
extern bool32 Sub_0802F478(struct GameState *gs);
extern void Sub_0802FF64(struct GameState *gs, s32 state);
extern s32 Sub_080304C8(struct GameState *gs);
extern bool32 Sub_08048450(struct GameState *gs, s32 amount, const struct MapRect *rect, s32 arg3);
extern void Sub_0807318C(struct GameState *gs);
extern void Sub_08073284(struct GameState *gs);
extern s32 Sub_0807628C(struct GameState *gs);
extern void Sub_08094260(struct HazardBgTask *data);
extern s16 Sub_08094304(struct HazardBgTask *data);
extern bool32 Sub_0809438C(struct HazardBgTask *data);
extern bool32 Sub_08094428(struct HazardBgTask *data, u32 unused);
extern bool32 Sub_0809445C(struct HazardBgTask *data);
extern void Sub_080944B8(struct SpriteObj **spritePtr);

extern s16 gUnk_03005704;

extern const u8 gUnk_083CA8D0[];
extern const struct AnimCmd gUnk_083CA8E4[];
extern const struct SpriteTemplate gUnk_083CA900;
extern const s16 gUnk_083CA904[64][3];
extern const u8 gUnk_083CAA84[];
extern const u8 gUnk_083CCA84[];
extern const u8 gUnk_083CDA84[];
extern const HazardBgStateFunc gUnk_083CDD44[];

// 0x08093CF0
void Sub_08093CF0(struct Task *task, struct HazardBgTask *data)
{
    if (GameState_AreTasksStopped(data->gs) == TRUE)
    {
        Sub_0807CCB4(data->callbackSlot);
        Free(data);
        Task_Destroy(task);
        return;
    }
    if (data->state != 6 && data->state != 7 && data->state != 3)
    {
        if (Sub_0800B234(data->gs, 4) == TRUE || Sub_0800B234(data->gs, 0x59) == TRUE)
            return;
    }
    Bg_ChangeY(3, Sub_08094304(data) << 4, 0);
    if (GameState_IsPlaying(data->gs))
        gUnk_083CDD44[data->state](data);
}

// 0x08093D74
void Sub_08093D74(struct HazardBgTask *data)
{
    struct EnemySpawn spawn;
    s32 pos = 0;
    u32 idx;

    idx = Sub_08012310(data->gs, 0x94, &pos, 0, 0);
    if (idx != 0xFF)
    {
        data->mode = 0;
        Sub_08012710(data->gs, idx, &spawn);
        Sub_08012BAC(&data->triggerPos, spawn.x, spawn.y);
        Sub_08093DD0(data);
    }
    else
    {
        data->mode = 1;
        Sub_08093DD0(data);
    }
}

// 0x08093DD0
void Sub_08093DD0(struct HazardBgTask *data)
{
    data->unk04 = 0x400;
    data->scrollY = 0;
}

// 0x08093DDC
void Sub_08093DDC(struct HazardBgTask *data)
{
    struct MapOffset playerPos;

    Sub_080117BC(data->gs, &playerPos);
    if (playerPos.x >= data->triggerPos.x)
    {
        Sub_08094428(data, 1);
        Sub_080762F8(data->gs, 0x167);
        data->state = 1;
    }
}

// 0x08093E18
void Sub_08093E18(struct HazardBgTask *data)
{
    data->unk04 = 0;
    data->scrollY = 0;
    data->state = 2;
}

// 0x08093E24
void Sub_08093E24(struct HazardBgTask *data)
{
    if (Sub_08019B88() == 1)
        return;
    if (data->mode == 0)
    {
        if (Sub_0809445C(data) == TRUE)
            return;
        if (data->mode == 0)
            data->scrollY -= 5;
        else
            data->scrollY += 4;
    }
    else
    {
        data->scrollY += 4;
    }
    Bg_ChangeY(3, Sub_08094304(data) << 4, 0);
    Sub_08094260(data);
    if (Sub_0809438C(data) == TRUE)
    {
        GameState_InitLockFlags(data->gs, 1);
        Sub_08011A20(data->gs, 0);
        if (Sub_08048450(data->gs, -15, NULL, 0) == TRUE)
        {
            data->state = 8;
        }
        else
        {
            s32 dir;

            GameState_ClearLockFlags(data->gs, 3);
            data->timer = 15;
            data->state = 3;
            GameState_SetLockFlags(data->gs, 1);
            dir = Sub_080304C8(data->gs);
            if (dir == 2)
                dir = 0x18;
            else
                dir = 0x19;
            Sub_0802140C(data->gs, dir);
            Sub_0802A0B0(0x5F);
            Sub_08029E54(0x6F);
            Sub_08029E54(0xF0);
            Sub_08017780(data->gs);
            Sub_08017C24(data->gs, 3);
            Sub_08017C24(data->gs, 0);
            if (GameState_GetUnk11(data->gs) == 0)
                Sub_0802FF64(data->gs, 0);
        }
    }
}

// 0x08093F14
void Sub_08093F14(struct HazardBgTask *data)
{
    if ((data->timer % 2) == 1)
        data->blinkHide ^= 1;
    Sub_080118BC(data->gs, data->blinkHide);
    if (--data->timer == 0)
    {
        GameState_InitLockFlags(data->gs, 0xFFFF);
        Sub_08073284(data->gs);
        data->state = 4;
    }
}

// 0x08093F64
void Sub_08093F64(struct HazardBgTask *data)
{
}

// 0x08093F68
void Sub_08093F68(struct HazardBgTask *data)
{
    struct EnemySpawn spawn;
    s32 pos = 0;
    struct MapOffset playerPos;
    struct MapRect breakRect;
    struct MapOffset blockPos;
    u32 idx;

    Bg_ChangeY(3, 0x4000, 0);
    idx = Sub_08012310(data->gs, 0x94, &pos, 0xFE, 0);
    if (idx != 0xFF)
    {
        Sub_08012710(data->gs, idx, &spawn);
        Sub_080117BC(data->gs, &playerPos);
        if (spawn.x < playerPos.x && Sub_0802F478(data->gs))
        {
            Sub_08017780(data->gs);
            Sub_08017C24(data->gs, 3);
            Sub_08017C24(data->gs, 0);
            if (GameState_GetUnk11(data->gs) == 0)
                Sub_0802FF64(data->gs, 0);
            GameState_InitLockFlags(data->gs, 1);
            Sub_0802140C(data->gs, 1);
            data->bgX = 0;
            Sub_08012B84(&breakRect, 0, 0, 240, 480);
            if (Sub_0800F470(data->gs, &breakRect, 50, 1) == TRUE)
                Sub_08029E54(0x1A);
            blockPos.x = spawn.x - 32;
            blockPos.y = spawn.y + 32;
            Sub_0800FA88(data->gs, &blockPos, 1);
            data->timer = 0;
            data->state = 6;
        }
    }
}

// 0x0809406C
void Sub_0809406C(struct HazardBgTask *data)
{
    data->scrollY -= 64;
    data->scrollY -= gUnk_083CA8D0[data->timer];
    Bg_ChangeY(3, Sub_08094304(data) << 4, 0);
    if (++data->timer > 17)
    {
        data->timer = 0;
        Sub_08010A64(6, 1, 5, 0);
        Sub_0802A0B0(0x1A);
        Sub_08029E54(0x105);
        data->state = 7;
    }
}

// 0x080940D4
void Sub_080940D4(struct HazardBgTask *data)
{
    u32 i;

    Bg_ChangeY(3, Sub_08094304(data) << 4, 0);
    for (i = 0; i < 64; i++)
    {
        if (data->timer == gUnk_083CA904[i][2])
        {
            data->sprites[i] = (struct SpriteObj *)Sprite_CreateWithAnim(&gUnk_083CA900, gUnk_083CA904[i][0], gUnk_083CA904[i][1], 150);
            SET_TILE(data->sprites[i], 0xCC);
            SpriteAnim_Start(data->sprites[i], 0, 0);
        }
        if (data->sprites[i] != NULL)
        {
            SpriteAnim_Update(data->sprites[i], gUnk_083CA8E4);
            if (data->sprites[i]->anim.event == ANIM_EVENT_END)
                Sub_080944B8(&data->sprites[i]);
        }
    }
    if (++data->timer == 50)
    {
        Sub_080762F8(data->gs, Sub_0807628C(data->gs));
        GameState_ResetLockFlags(data->gs);
        Sub_0800FCCC(data->gs);
        Sub_0807318C(data->gs);
        data->state = 8;
    }
}

// 0x080941C4
void Sub_080941C4(struct HazardBgTask *data)
{
}

// 0x080941C8
void Sub_080941C8(struct HazardBgTask *data)
{
    Bg_LoadTiles(3, gUnk_083CDA84, 0x2A0, 0);
    if (data->mode == 0)
        Bg_LoadTilemap(3, gUnk_083CAA84, 0x2000, 0);
    else
        Bg_LoadTilemap(3, gUnk_083CCA84, 0x1000, 0);
    Bg_ShowAndSync(3);
}

// 0x08094218
void Sub_08094218(struct GameState *gs, struct HazardBgTask *data)
{
    Sub_080941C8(data);
    Bg_ChangeX(3, data->bgX + (data->bgXDelta << 8), 0);
    if (data->state == 5)
        Bg_ChangeY(3, 0x4000, 0);
    else
        Bg_ChangeY(3, gUnk_03005704 << 4, 0);
}

