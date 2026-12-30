#ifndef GUARD_ENGINE_6AFBC_H
#define GUARD_ENGINE_6AFBC_H

#include "engine_622ec.h"
#include "engine_66104.h"

// One message of a conversation
struct DialogScript
{
    /* 0x0 */ u8 type;
    /* 0x2 */ u16 portrait;
    /* 0x4 */ u8 next;                          // what follows, see DIALOG_NEXT_*
    /* 0x8 */ u32 nextId;
    /* 0xC */ const u8 *text;
};

#define DIALOG_NEXT_END        0
#define DIALOG_NEXT_MESSAGE    2

// Where the messages come from
#define DIALOG_KIND_A          0
#define DIALOG_KIND_B          1
#define DIALOG_KIND_LIST       2

struct DialogTask
{
    /* 0x000 */ struct GameState *gs;
    /* 0x004 */ u8 unk004;
    /* 0x005 */ u8 state;
    /* 0x006 */ u8 timer;
    /* 0x007 */ u8 step;
    /* 0x008 */ u8 delay;
    /* 0x00A */ u16 id;
    /* 0x00C */ u8 kind;
    /* 0x00D */ u8 keyTimer;
    /* 0x00E */ u8 textDone:1;
    /* 0x010 */ s32 textPos;
    /* 0x014 */ const struct DialogScript *script;
    /* 0x018 */ u8 text[0x100];
    /* 0x118 */ struct Task *unk118;
    /* 0x11C */ struct Task *task;
    /* 0x120 */ struct DialogWindow win;
};

// Room event that starts a conversation
struct DialogEvent
{
    /* 0x0 */ u8 unk0[8];
    /* 0x8 */ u8 id;
};

union CameraPos
{
    s32 packed;
    struct Vec2s pos;
};

// Waits for the camera to stop, then starts the conversation
struct DialogCameraWait
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ union CameraPos cam;
    /* 0x8 */ u8 step;
    /* 0x9 */ u8 id;
};

// Waits for the player to land first
struct DialogLandWait
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ const struct DialogEvent *event;
};

// Conversation during which two enemy types are disabled
struct DialogEnemyPause
{
    /* 0x0 */ struct GameState *gs;
    /* 0x4 */ const struct DialogEvent *event;
    /* 0x8 */ s8 timer;
    /* 0x9 */ u8 step;
};

typedef void (*DialogTaskFunc)(struct Task *task, struct DialogTask *work);

extern struct DialogTask *gUnk_02036064;

extern const DialogTaskFunc gUnk_08339F5C[];

void Sub_0806AFBC(struct Task *task, struct DialogTask *work);
void Sub_0806B0C4(struct Task *task, struct DialogTask *work);
void Sub_0806B0E4(struct Task *task, struct DialogTask *work);
void Sub_0806B10C(struct Task *task, struct DialogTask *work);
void Sub_0806B144(struct Task *task, struct DialogTask *work);
void Sub_0806B150(struct Task *task, struct DialogTask *work);
void Sub_0806B280(struct Task *task, struct DialogTask *work);
void Sub_0806B2A4(struct Task *task, struct DialogTask *work);
void Sub_0806B2F0(void);
void Sub_0806B344(struct Task *task, struct DialogTask *work);
void Sub_0806B370(struct Task *task, struct DialogTask *work);
void Sub_0806B3BC(struct GameState *gs, u8 id, s32 kind);
void Sub_0806B524(struct Task *task, struct DialogTask *work, s32 state);
s32 Sub_0806B52C(struct DialogTask *work);
void Sub_0806B534(struct DialogTask *work);
void Sub_0806B538(struct GameState *gs, const struct DialogEvent *event, const void *pos);
void Sub_0806B574(struct Task *task, struct DialogCameraWait *work);
void Sub_0806B600(struct GameState *gs, const struct DialogEvent *event);
void Sub_0806B618(struct GameState *gs, const struct DialogEvent *event, const void *pos);
void Sub_0806B668(struct Task *task, void *arg);
void Sub_0806B6C4(struct GameState *gs, const struct DialogEvent *event);
void Sub_0806B734(struct Task *task, struct DialogEnemyPause *work);
void Sub_0806B7EC(struct GameState *gs, const struct DialogEvent *event);
void Sub_0806B800(s32 timer);
void Sub_0806B810(struct GameState *gs, s32 id);
void Sub_0806B820(struct GameState *gs, s32 id);
void Sub_0806B830(struct GameState *gs, const struct DialogScript *list, u8 index);
s32 Sub_0806B850(void);
bool32 Sub_0806B864(void);
void Sub_0806B878(struct DialogTask *work);
struct DialogTask *Sub_0806B884(void);

#endif // GUARD_ENGINE_6AFBC_H
