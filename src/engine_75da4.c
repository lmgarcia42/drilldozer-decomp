#include "engine_75da4.h"

#define SONG_NONE              0
#define SONG_14F               0x14F   // plays once unkEF and unkF0 are both set
#define SONG_65                0x65

// External subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern bool8 Sub_0800DDD4(struct GameState *gs, const struct MapRect *rect);
extern bool8 Sub_0800DE38(struct GameState *gs, const struct MapRect *rect);
extern bool8 Sub_0800DF94(struct GameState *gs, s16 x, s16 y);
extern bool8 Sub_0800DFC8(struct GameState *gs, s16 x, s16 y);
extern u32 Sub_08011A50(struct GameState *gs, u32 flags);
extern void Sub_08029BE4(u16 song, u8 speed);
extern void Sub_08029E34(u32 song);
extern void Sub_08029E54(u16 song);
extern void Sub_0802A0B0(u16 song);
extern s32 Sub_080B0258(void);
extern s32 Sub_080B6EE8(void);

// Song that story progress sets for a map, -1 for the map's own song
// 0x08075DA4
s32 Sub_08075DA4(struct GameState *gs, s32 map)
{
    s32 song = -1;

    switch (map)
    {
    case 0x4A:
        song = SONG_NONE;
        break;
    case 0x4B:
        song = 0x14C;
        break;
    case 0xB1:
        song = SONG_NONE;
        break;
    case 0xB2:
        song = 0x15A;
        break;
    case 0xB5:
        song = MapTable_GetUnk1C(map);
        break;
    case 0x05:
        song = SONG_NONE;
        break;
    case 0x06:
        if (!GameFlag_Get(gs, 0x6E))
            song = SONG_NONE;
        break;
    case 0xB4:
        song = 0x159;
        break;
    case 0xB3:
        if (Sub_080B0258() == 10)
            song = Sub_080B6EE8();
        else
            song = gs->unk22;
        break;
    case 0x1A:
        song = SONG_NONE;
        break;
    case 0x1B:
        song = SONG_NONE;
        break;
    case 0x1F:
        if (!GameFlag_Get(gs, 0x6B))
            song = SONG_NONE;
        break;
    case 0x41:
        if (!GameFlag_Get(gs, 0x6B))
            song = SONG_NONE;
        break;
    case 0x39:
        if (GameVar_Get(gs, 1))
            song = 0x151;
        break;
    case 0x7E:
        if (!GameFlag_Get(gs, 0x64))
            song = 0x163;
        break;
    case 0x7F:
        song = SONG_NONE;
        break;
    case 0x89:
        if (GameFlag_Get(gs, 0x65) == TRUE)
            song = 0x17B;
        else
            song = SONG_NONE;
        break;
    case 0x8A:
        song = SONG_NONE;
        break;
    case 0x90:
        if (!GameFlag_Get(gs, 0x69))
        {
            song = SONG_NONE;
            break;
        }
        // fallthrough
    case 0x8D:
    case 0x8E:
    case 0x8F:
    case 0x91:
    case 0x9A:
        if (Sub_08011A50(gs, 1))
            song = 0x151;
        break;
    case 0x96:
        if (!GameFlag_Get(gs, 0x69))
            song = 0x163;
        break;
    case 0x97:
        song = SONG_NONE;
        break;
    case 0x9D:
        if (!GameFlag_Get(gs, 0x6E))
            song = SONG_NONE;
        break;
    case 0x98:
        if (GameVar_Get(gs, 4))
            song = SONG_NONE;
        else
            song = 0x17D;
        break;
    case 0xA9:
        song = SONG_NONE;
        break;
    case 0x4D:
    case 0x4E:
    case 0x4F:
    case 0x50:
        song = 0x15F;
        break;
    case 0xE1:
    case 0xE2:
    case 0xE3:
    case 0xE4:
    case 0xE5:
        if (Sub_08076310(gs) == TRUE)
            song = SONG_14F;
        break;
    case 0x23:
    case 0x9E:
        if (!GameFlag_Get(gs, 0x6D))
            song = SONG_NONE;
        break;
    }

    if (song == -1 && Sub_08076310(gs) == TRUE && Map_GetArea(gs->map) != 6)
        song = SONG_14F;
    return song;
}

// 0x08076264
s32 Sub_08076264(struct GameState *gs, s32 map)
{
    s32 song = Sub_08075DA4(gs, map);

    if (song == -1)
        song = MapTable_GetUnk1C(map);
    return song;
}

// 0x0807628C
s32 Sub_0807628C(struct GameState *gs)
{
    return Sub_08076264(gs, GameState_GetMap(gs));
}

// Starts the music of the map that was entered
// 0x080762A4
bool32 Sub_080762A4(struct GameState *gs, s32 song)
{
    if (MapTable_GetUnk1C(gs->map) == song)
    {
        if (song == SONG_NONE)
        {
            Sub_08029E34(SONG_NONE);
            gs->unk22 = song;
            return TRUE;
        }
        if (gs->unk22 == SONG_14F)
            return FALSE;
    }
    if (gs->unk22 == song)
    {
        if ((u16)song == SONG_NONE)
            Sub_08029E34(song);
        return FALSE;
    }
    Sub_08029E34((u16)song);
    gs->unk22 = song;
    return TRUE;
}

// 0x080762F8
bool32 Sub_080762F8(struct GameState *gs, s32 song)
{
    Sub_08029E34((u16)song);
    gs->unk22 = song;
    return TRUE;
}

// 0x08076310
bool8 Sub_08076310(struct GameState *gs)
{
    if (gs->unkEF && gs->unkF0)
        return TRUE;
    return FALSE;
}

// 0x08076330
void Sub_08076330(struct GameState *gs)
{
    gs->unk22 = SONG_NONE;
}

// Plays a sound effect every interval calls
// 0x08076338
bool32 Sub_08076338(s32 song, s32 interval, u8 *timer)
{
    if (*timer == 0)
    {
        Sub_08029E54(song);
        *timer = interval;
        return TRUE;
    }
    (*timer)--;
    return FALSE;
}

// 0x08076360
bool32 Sub_08076360(struct GameState *gs, const struct MapRect *rect, s32 song)
{
    if (Sub_0800DDD4(gs, rect) == TRUE)
    {
        Sub_08029E54(song);
        return TRUE;
    }
    return FALSE;
}

// 0x08076384
bool32 Sub_08076384(struct GameState *gs, const struct MapRect *rect, s32 song)
{
    if (Sub_0800DE38(gs, rect) == TRUE)
    {
        Sub_08029E54(song);
        return TRUE;
    }
    return FALSE;
}

// 0x080763A8
bool32 Sub_080763A8(struct GameState *gs, s16 x, s16 y, s32 song)
{
    if (Sub_0800DF94(gs, x, y) == TRUE)
    {
        Sub_08029E54(song);
        return TRUE;
    }
    return FALSE;
}

// 0x080763D4
bool32 Sub_080763D4(struct GameState *gs, s16 x, s16 y, s32 song)
{
    if (Sub_0800DFC8(gs, x, y) == TRUE)
    {
        Sub_08029E54(song);
        return TRUE;
    }
    return FALSE;
}

// 0x08076400
void Sub_08076400(void)
{
    Sub_0802A0B0(SONG_65);
}

// 0x0807640C
void Sub_0807640C(struct GameState *gs, s32 song, u8 speed)
{
    Sub_080762F8(gs, song);
    Sub_08029BE4(song, speed);
}
