#include "global.h"
#include "rumble_mgr.h"
#include "gbp_rumble.h"

#define REG_TM3CNT_L  (*(vu16 *)(REG_BASE + 0x10C))
#define REG_TM3CNT_H  (*(vu16 *)(REG_BASE + 0x10E))
#define REG_SIODATA32 (*(vu32 *)(REG_BASE + 0x120))
#define REG_SIOCNT    (*(vu16 *)(REG_BASE + 0x128))
#define REG_RCNT      (*(vu16 *)(REG_BASE + 0x134))

struct SioNormalCnt {
    u8 internalClock:1;
    u8 filler:7;
};
#define REG_SIOCNT_BITS (*(volatile struct SioNormalCnt *)(REG_BASE + 0x128))

#define SIO_START          0x0080
#define SIO_32BIT          0x1000
#define SIO_SO_HIGH        0x0008
#define SIO_IRQ            0x4000
#define GBP_IRQ_FLAGS      0x00C0 // Timer 3 | Serial
#define GBP_TIMEOUT_RELOAD 0xE000
#define GBP_TIMEOUT_START  0x00C1 // enable | IRQ | 1/64 prescaler
#define GBP_DEVICE_ID      0x8002

#define CPU_FILL_32 0x05000000
#define CpuFill32(value, dest, size)                               \
{                                                                  \
    vu32 tmp = (vu32)(value);                                      \
    CpuSet((void *)&tmp, dest, CPU_FILL_32 | ((size) / 4));        \
}

extern void CpuSet(const void *src, void *dest, u32 control); // 0x080F86FC
extern void Irq_EnableFlags(u16 flags);                       // 0x0800102C
extern void Irq_DisableFlags(u16 flags);                      // 0x08001058

// "NINTENDO"
static const u16 sGbpHandshakeIds[] = { 0x494E, 0x544E, 0x4E45, 0x4F44 };

// 0x080C2CCC
void GbpRumble_InitA(void)
{
    gGbpState = GBP_STATE_STOPPED;
}

// 0x080C2CD8
void GbpRumble_InitB(void)
{
    Irq_DisableFlags(GBP_IRQ_FLAGS);
    REG_RCNT = 0;
    REG_SIOCNT = SIO_32BIT | SIO_SO_HIGH;
    REG_SIOCNT |= SIO_IRQ;
    REG_IF = GBP_IRQ_FLAGS;
    Irq_EnableFlags(GBP_IRQ_FLAGS);
    REG_SIOCNT_BITS.internalClock = 0;
    gGbpLinkMode = GBP_LINK_STARTING;
    CpuFill32(0, &gGbpHandshake, sizeof(gGbpHandshake));
    REG_IME = 0;
    REG_SIOCNT |= SIO_START;
    REG_IME = 1;
    REG_TM3CNT_L = GBP_TIMEOUT_RELOAD;
    REG_TM3CNT_H = GBP_TIMEOUT_START;
}

// 0x080C2D74
void GbpRumble_Stop(void)
{
    gGbpLinkMode = GBP_LINK_OFF;
}

// 0x080C2D80
u8 GbpRumble_GetStatus(void)
{
    return gGbpState;
}

// 0x080C2D8C
void GbpRumble_SerialIsr(void)
{
    u32 data;
    u32 idHalf;

    gGbpRecvData = REG_SIODATA32;
    REG_TM3CNT_H = 0;
    REG_TM3CNT_L = GBP_TIMEOUT_RELOAD;

    if (gGbpLinkMode == GBP_LINK_STARTING)
    {
        gGbpLinkMode = GBP_LINK_RUNNING;
        gGbpState = GBP_STATE_HANDSHAKE;
    }

    switch (gGbpState)
    {
    case GBP_STATE_HANDSHAKE:
        data = REG_SIODATA32;
        idHalf = (data << (16 * gGbpHandshake.shiftMode)) >> 16;
        data = (data << (16 * (1 - gGbpHandshake.shiftMode))) >> 16;
        if (gGbpHandshake.deviceId == 0)
        {
            if ((u16)idHalf == gGbpHandshake.recvId)
            {
                if (gGbpHandshake.count < ARRAY_COUNT(sGbpHandshakeIds))
                {
                    if ((u16)idHalf == (u16)~gGbpHandshake.sendId && (u16)data == (u16)~gGbpHandshake.recvId)
                        gGbpHandshake.count++;
                }
                else
                {
                    gGbpHandshake.deviceId = data;
                    if (data == GBP_DEVICE_ID)
                    {
                        gGbpState = GBP_STATE_SEND_INIT;
                        gGbpSendData = GbpRumble_BuildPacket(GBP_STATE_SEND_INIT);
                        REG_SIODATA32 = gGbpSendData;
                        gGbpHandshake.count = 0;
                        break;
                    }
                    gGbpHandshake.deviceId = 0;
                    gGbpHandshake.count = 0;
                }
            }
            else
            {
                gGbpHandshake.count = 0;
            }
        }
        if (gGbpHandshake.count < ARRAY_COUNT(sGbpHandshakeIds))
            gGbpHandshake.sendId = *(gGbpHandshake.count + sGbpHandshakeIds);
        else
            gGbpHandshake.sendId = 0x8000;
        gGbpHandshake.recvId = ~data;
        REG_SIODATA32 = (gGbpHandshake.sendId << (16 * (1 - gGbpHandshake.shiftMode)))
                      + (gGbpHandshake.recvId << (16 * gGbpHandshake.shiftMode));
        break;
    case GBP_STATE_SEND_INIT:
        if (GbpRumble_CheckResponse(gGbpState))
        {
            gGbpHandshake.count = 0;
            CpuFill32(0, &gGbpHandshake, sizeof(gGbpHandshake));
            gGbpState = GBP_STATE_HANDSHAKE;
        }
        else
        {
            gGbpState = GBP_STATE_SEND_CONFIRM;
        }
        if (gGbpLinkMode == GBP_LINK_OFF)
            gGbpState = GBP_STATE_STOPPING;
        gGbpSendData = GbpRumble_BuildPacket(gGbpState);
        REG_SIODATA32 = gGbpSendData;
        break;
    case GBP_STATE_SEND_CONFIRM:
        if (GbpRumble_CheckResponse(gGbpState))
        {
            gGbpHandshake.count = 0;
            CpuFill32(0, &gGbpHandshake, sizeof(gGbpHandshake));
            gGbpState = GBP_STATE_HANDSHAKE;
        }
        else
        {
            gGbpState = GBP_STATE_ACTIVE;
        }
        if (gGbpLinkMode == GBP_LINK_OFF)
            gGbpState = GBP_STATE_STOPPING;
        gGbpSendData = GbpRumble_BuildPacket(gGbpState);
        REG_SIODATA32 = gGbpSendData;
        break;
    case GBP_STATE_ACTIVE:
        if (GbpRumble_CheckResponse(gGbpState))
        {
            gGbpHandshake.count = 0;
            CpuFill32(0, &gGbpHandshake, sizeof(gGbpHandshake));
            gGbpState = GBP_STATE_HANDSHAKE;
        }
        if (gGbpLinkMode == GBP_LINK_OFF)
            gGbpState = GBP_STATE_STOPPING;
        gGbpSendData = GbpRumble_BuildPacket(gGbpState);
        REG_SIODATA32 = gGbpSendData;
        break;
    case GBP_STATE_STOPPING:
        gGbpState = GBP_STATE_STOPPED;
    case GBP_STATE_STOPPED:
    case GBP_STATE_TIMEOUT:
    default:
        Irq_DisableFlags(GBP_IRQ_FLAGS);
        REG_IF = GBP_IRQ_FLAGS;
        REG_SIOCNT = SIO_32BIT | SIO_SO_HIGH;
        return;
    }

    REG_SIOCNT |= SIO_START;
    REG_TM3CNT_H = GBP_TIMEOUT_START;
}

// 0x080C3010 - packet layout: type[31:28] data[27:4] xor-checksum[3:0]
u32 GbpRumble_MakePacket(u32 data, u32 type)
{
    u32 packet;
    u32 checksum;
    u8 i;

    packet = ((data & 0xFFFFFF) << 4) | (type << 28);
    checksum = packet >> 28;
    for (i = 6; i != 0; i--)
        checksum ^= (packet >> (i * 4)) & 0xF;
    packet |= checksum & 0xF;
    return packet;
}

// 0x080C3048 - returns 0 if the GBP's reply is the expected one, 1 otherwise
s32 GbpRumble_CheckResponse(u8 state)
{
    u32 type = gGbpRecvData >> 28;

    if (GbpRumble_VerifyChecksum())
        return 1;

    switch (state)
    {
    case GBP_STATE_SEND_INIT:
        gGbpDeviceParam = ((gGbpRecvData << 4) >> 8) & 1;
        if (type != 1)
            return 1;
        break;
    case GBP_STATE_SEND_CONFIRM:
        if (type != 2)
            return 1;
        if (gGbpDeviceParam != (gGbpRecvData << 4) >> 8)
            return 1;
        break;
    case GBP_STATE_ACTIVE:
        if (type != 3)
            return 1;
        break;
    default:
        return 1;
    }
    return 0;
}

// 0x080C30B4 - returns 0 if the received checksum is valid
u8 GbpRumble_VerifyChecksum(void)
{
    u32 data = gGbpRecvData >> 4;
    u32 expected = gGbpRecvData & 0xF;
    u32 checksum = (data & 0xF000000) >> 24;
    u8 i;

    for (i = 6; i != 0; i--)
        checksum ^= (data >> ((i - 1) * 4)) & 0xF;
    if (checksum == expected)
        return 0;
    return 1;
}

// 0x080C30F0
u32 GbpRumble_BuildPacket(u8 state)
{
    u32 packet; // uninitialized for unhandled states/commands, as in the original

    switch (state)
    {
    case GBP_STATE_SEND_CONFIRM:
        packet = GbpRumble_MakePacket(gGbpDeviceParam, 2);
        break;
    case GBP_STATE_ACTIVE:
        if (gRumbleCmd == 0)
            packet = GbpRumble_MakePacket(GbpRumble_ShiftForPort(0), 4);
        if (gRumbleCmd == 1)
            packet = GbpRumble_MakePacket(GbpRumble_ShiftForPort(1), 4);
        if (gRumbleCmd == 2)
            packet = GbpRumble_MakePacket(GbpRumble_ShiftForPort(2), 4);
        break;
    case GBP_STATE_SEND_INIT:
    case GBP_STATE_STOPPING:
    case GBP_STATE_STOPPED:
    case GBP_STATE_TIMEOUT:
        packet = GbpRumble_MakePacket(1, 1);
        break;
    }
    return packet;
}

// 0x080C3184
u32 GbpRumble_ShiftForPort(u32 cmd)
{
    u32 shifted; // uninitialized for ports > 3, as in the original

    switch (gRumblePort)
    {
    case 0:
        shifted = cmd;
        break;
    case 1:
        shifted = cmd << 2;
        break;
    case 2:
        shifted = cmd << 4;
        break;
    case 3:
        shifted = cmd << 6;
        break;
    }
    return shifted;
}

// 0x080C31C0 - link timed out: shut everything down
void GbpRumble_Timer3Isr(void)
{
    Irq_DisableFlags(GBP_IRQ_FLAGS);
    REG_IF = GBP_IRQ_FLAGS;
    REG_SIOCNT = SIO_32BIT | SIO_SO_HIGH;
    REG_TM3CNT_H = 0;
    REG_TM3CNT_L = GBP_TIMEOUT_RELOAD;
    gGbpState = GBP_STATE_TIMEOUT;
}
