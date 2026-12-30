#include "global.h"
#include "input.h"
#include "input_replay.h"

extern void InputReplay_LoadStream(const void *srcData); // 0x080051C4

// 0x080C1F44
u8 InputReplay_ReadBit(const u8 *buf, u32 bitIdx)
{
    u32 byteIdx = bitIdx >> 3;
    u32 shift = 7 - (bitIdx & 7);
    return (buf[byteIdx] >> shift) & 1;
}

// 0x080C1F58
u16 InputReplay_ReadToken(struct InputReplayStream *stream)
{
    u16 value;
    s32 i;

    if (!stream->finished)
    {
        value = 0;
        {
            u8 *data = stream->data;
            for (i = 0; i < 11; i++)
            {
                value <<= 1;
                value |= InputReplay_ReadBit(data, stream->bitPos++);
            }
        }

        {
            u32 bitPos = stream->bitPos;
            // FAKEMATCH: pinned to r1; otherwise agbcc gives the constant r0 and swaps the pair.
            register u32 maxByte asm("r1");

            if (bitPos >= stream->totalBits || (bitPos >> 3) > (maxByte = sizeof(stream->data) - 1))
                stream->finished = 1;
        }

        return value;
    }
    return 0;
}

// 0x080C1FB0
void InputReplay_Reset(struct InputReplayStream *stream)
{
    stream->bitPos = 0;
    stream->finished = 0;
    stream->rleActive = 0;
    stream->currentKeys = 0;
    InputReplay_LoadStream(stream->srcData);
}

// 0x080C1FC8
u16 InputReplay_Read(struct InputReplayStream *stream)
{
    u16 token;

    if (stream->rleActive == 0)
    {
        token = InputReplay_ReadToken(stream);
        if (token != 0x07FF)
        {
            stream->currentKeys = token;
            stream->rleCount = 0;
        }
        else
        {
            stream->rleCount = InputReplay_ReadToken(stream);
            stream->rleActive = 1;
        }
    }

    if (stream->rleCount != 0)
    {
        stream->rleCount--;
        if (stream->rleCount == 0)
            stream->rleActive = 0;
    }

    if ((*(u32 *)&stream->rleCount & 0xFF00FFFF) == 0x01000000)
        Input_StopReplay();

    return stream->currentKeys;
}

// 0x080C202C
bool32 InputReplay_IsFinished(struct InputReplayStream *stream)
{
    if ((*(u32 *)&stream->rleCount & 0xFF00FFFF) == 0x01000000)
        return TRUE;
    return FALSE;
}
