#ifndef GUARD_INPUT_REPLAY_H
#define GUARD_INPUT_REPLAY_H

#include "global.h"

struct InputReplayStream {
    /* 0x00 */ const void *srcData;
    /* 0x04 */ u16 currentKeys;
    /* 0x06 */ u16 rleActive;
    /* 0x08 */ u16 rleCount;
    /* 0x0A */ u8  unk0A;
    /* 0x0B */ u8  finished;
    /* 0x0C */ u16 totalBits;
    /* 0x0E */ u16 bitPos;
    /* 0x10 */ u8  data[0x2C00];
};

u8   InputReplay_ReadBit(const u8 *buf, u32 bitIdx);
u16  InputReplay_ReadToken(struct InputReplayStream *stream);
void InputReplay_Reset(struct InputReplayStream *stream);
u16  InputReplay_Read(struct InputReplayStream *stream);
bool32 InputReplay_IsFinished(struct InputReplayStream *stream);

#endif // GUARD_INPUT_REPLAY_H
