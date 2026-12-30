#ifndef GUARD_GBP_RUMBLE_H
#define GUARD_GBP_RUMBLE_H

#include "global.h"

// Game Boy Player rumble driver: talks to the GBP over 32-bit normal SIO,
// with Timer 3 acting as a link timeout.

enum {
    GBP_STATE_HANDSHAKE,
    GBP_STATE_SEND_INIT,
    GBP_STATE_SEND_CONFIRM,
    GBP_STATE_ACTIVE,       // rumble commands are being sent
    GBP_STATE_STOPPING,
    GBP_STATE_STOPPED,
    GBP_STATE_TIMEOUT
};

enum {
    GBP_LINK_OFF,
    GBP_LINK_STARTING,
    GBP_LINK_RUNNING
};

struct GbpHandshake {
    /*0x0*/ u8  shiftMode;  // selects which SIO halfword carries the ID (always 0)
    /*0x1*/ u8  unk1;
    /*0x2*/ u16 count;      // "NINTENDO" halfwords exchanged so far
    /*0x4*/ u16 sendId;
    /*0x6*/ u16 recvId;
    /*0x8*/ u16 unk8;
    /*0xA*/ u16 deviceId;
};

extern struct GbpHandshake gGbpHandshake; // 0x030019E0
extern u32 gGbpSendData;                  // 0x030019EC
extern u32 gGbpRecvData;                  // 0x030019F0
extern u8  gGbpState;                     // 0x030019F4
extern u8  gGbpLinkMode;                  // 0x030019F5
extern u32 gGbpDeviceParam;               // 0x030019F8
extern s32 gRumblePort;                   // 0x020391C8 (0..3)

void GbpRumble_InitA(void);
void GbpRumble_InitB(void);
void GbpRumble_Stop(void);
u8   GbpRumble_GetStatus(void);
void GbpRumble_SerialIsr(void);
u32  GbpRumble_MakePacket(u32 data, u32 type);
s32  GbpRumble_CheckResponse(u8 state);
u8   GbpRumble_VerifyChecksum(void);
u32  GbpRumble_BuildPacket(u8 state);
u32  GbpRumble_ShiftForPort(u32 cmd);
void GbpRumble_Timer3Isr(void);

#endif // GUARD_GBP_RUMBLE_H
