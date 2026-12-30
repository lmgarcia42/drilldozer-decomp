#ifndef GUARD_ENGINE_44520_H
#define GUARD_ENGINE_44520_H

#include "engine_42000.h"

// Bomb crate, the hint icon above the player and the rail helpers.

enum
{
    BOMB_COVERED,
    BOMB_APPEAR,
    BOMB_BURNING,
    BOMB_EXPLODE,
    BOMB_EFFECTS
};

struct Bomb
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ u16 timer;
    /* 0x06 */ u8 state;
    /* 0x07 */ s8 exploded;
    /* 0x08 */ u32 flash;
    /* 0x0C */ struct SpriteAnimState anim;
};

enum
{
    HINT_HIDDEN,
    HINT_START,
    HINT_SHOW,
    HINT_BLINK
};

#define HINT_KIND_COUNT 2

struct HintIcon
{
    /* 0x00 */ struct SpriteObj *sprite;
    /* 0x04 */ struct GameState *gs;
    /* 0x08 */ struct Task *task;
    /* 0x0C */ u8 kind;
    /* 0x0D */ u8 state;
    /* 0x0E */ u8 timer;
    /* 0x0F */ u8 frame;
    /* 0x10 */ u8 savedHidden;
};


extern struct HintIcon *gUnk_02035A70;                      // 0x02035A70

extern const struct AnimCmd gUnk_082C3754[];                // 0x082C3754
extern const struct MapOffset gUnk_082C376C[3];             // 0x082C376C (explosion positions)
extern const struct SpriteTemplate gUnk_082C3778;           // 0x082C3778
extern const void *const gUnk_082C3C7C[HINT_KIND_COUNT * 2]; // 0x082C3C7C
extern const u8 gUnk_082C3CE0[][2];                         // 0x082C3CE0 (rail side, direction)

void Sub_08044520(struct Enemy *enemy);
void Sub_0804482C(struct Enemy *enemy);
void Sub_08044838(struct Enemy *enemy);
void Sub_08044854(struct Enemy *enemy);
bool32 Sub_0804488C(void);
u32 Sub_08044890(struct Enemy *enemy);
void Sub_080448B0(struct Enemy *enemy);
void Sub_080448D8(struct Enemy *enemy);
void Sub_080448F4(struct Enemy *enemy, struct Bomb *bomb);
void Sub_08044914(struct Enemy *enemy, const struct MapRect *blast);
void Sub_0804495C(struct Enemy *enemy, const struct MapRect *blast);
void Sub_0804497C(struct Enemy *enemy, const struct MapRect *blast);
bool32 Sub_08044A28(struct Enemy *enemy);
void Sub_08044A3C(void);
void Sub_08044A54(void);
void Sub_08044A8C(void);
void Sub_08044AB0(void);
void Sub_08044B08(struct GameState *gs);
void Sub_08044B38(struct HintIcon *icon);
void Sub_08044B88(s32 kind);
void Sub_08044BBC(void);
void Sub_08044BD4(struct Task *task, struct HintIcon *icon);
void Sub_08044CE0(struct GameState *gs, struct SpriteObj *sprite);
bool32 Sub_08044D04(struct GameState *gs);

s32 GameState_AreTasksStopped(struct GameState *gs);
bool32 GameState_IsInvincible(struct GameState *gs);
bool32 Sub_0800B234(struct GameState *gs, u32 mask);
void Sub_080117BC(struct GameState *gs, struct MapOffset *out);
s32 Sub_080175A8(struct GameState *gs);
void Sub_08019084(s32 paletteMask, s32 speed, s32 from, s32 to, s32 color);
void Sub_0802B56C(struct GameState *gs, struct MapOffset *pos);
void Sub_08030420(struct GameState *gs, s32 x, s32 y);
void Sub_080372A4(struct GameState *gs, const s32 *speedX, const s32 *speedY, s32 duration);
bool32 Sub_08048450(struct GameState *gs, s32 amount, const struct MapRect *rect, s32 arg3);
void Sub_0804CEDC(struct GameState *gs, struct MapOffset *pos, s32 arg2, s32 arg3);

#endif // GUARD_ENGINE_44520_H
