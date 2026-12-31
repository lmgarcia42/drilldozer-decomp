#ifndef GUARD_ENGINE_B2E54_H
#define GUARD_ENGINE_B2E54_H

#include "engine_42000.h"
#include "engine_7cc54.h"

// The countdown "MM:SS.CC" made of two sprites that share one tile buffer.
// It can flash red or fly in from the middle of the screen.

#define COUNTDOWN_PALETTE       0x5F
#define COUNTDOWN_TILES_SIZE    0x200
#define COUNTDOWN_FRAMES_PER_MINUTE 1800
#define COUNTDOWN_FRAMES_PER_SECOND 30
#define COUNTDOWN_PRIORITY      0x96

// Columns of the tile buffer, two 8x8 tiles high
#define COUNTDOWN_GLYPH_MINUTE_MARK 10
#define COUNTDOWN_GLYPH_SECOND_MARK 11

// Countdown.mode
enum
{
    COUNTDOWN_IDLE,
    COUNTDOWN_FLASH,
    COUNTDOWN_FLY_IN
};

struct Countdown
{
    /* 0x00 */ struct GameState *gs;
    /* 0x04 */ struct SpriteObj *sprites[2];
    /* 0x0C */ u8 *buffer;
    /* 0x10 */ struct SpriteFrameTiles tiles;
    /* 0x18 */ const u16 *time;
    /* 0x1C */ u16 x;
    /* 0x1E */ u16 y;
    /* 0x20 */ struct EnemyVec pos[2];          // of the sprites while flying in
    /* 0x30 */ u8 mode;                         // COUNTDOWN_*
    /* 0x31 */ u8 step;
    /* 0x32 */ u8 color;
    /* 0x33 */ u8 delay;
    /* 0x34 */ u8 unk34;
    /* 0x35 */ u8 timer;
    /* 0x36 */ u8 hasSprites:1;
}; // size 0x38

extern const u16 gUnk_083AD988[2][12];                      // colors 14 and 15 while flashing
extern const u8 gUnk_08420340[][2][0x20];                   // glyphs

void Sub_080B2E54(struct GameState *gs, u16 x, u16 y, const u16 *time);
void Sub_080B2EC8(void);
void Sub_080B2EEC(s32 mode);
void Sub_080B2F18(struct Countdown *countdown);
void Sub_080B2FA4(struct Countdown *countdown);
void Sub_080B318C(struct Task *task, void *arg);
void Sub_080B3394(struct Task *task, struct Countdown *countdown);
void Sub_080B33D0(void *ctx, void *data);
void Sub_080B33F4(void *ctx, void *data);
bool32 Sub_080B3400(struct GameState *gs, s32 mode);

#endif // GUARD_ENGINE_B2E54_H
