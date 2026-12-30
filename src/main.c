#include "global.h"
#include "input.h"
#include "main.h"

// External BIOS & Engine subroutines (mapped via .thumb_set in config/ext_funcs.s)
extern void CpuSet(const void *src, void *dst, u32 control);        // 0x080F86FC
extern void RegisterRamReset(u32 flags);                            // 0x080F8718
extern void m4aSoundInit(void);                                     // 0x080F6F04
extern void Rng_Seed(u32 seed);                                     // 0x080051C4
extern struct KeyState *Input_GetKeyState(void);                    // 0x08002DD0
extern void Main_SoftReset(void);                                   // 0x08000710
extern void Main_VBlankIntrWait(void);                              // 0x080006A8
extern void Gfx_InitDisplay(void);                                  // 0x080010C0
extern void Gfx_ResetRegs(void);                                    // 0x08000E78
extern void Gfx_InitOam(void);                                      // 0x08000994
extern void Heap_Init(void *start, u32 size);                       // 0x080016B0
extern void Gfx_InitBgSystem(void);                                 // 0x08001800
extern void Gfx_InitSubSystem(void);                                // 0x08000820
extern void Gfx_FinishFrame(void);                                  // 0x08000868
extern u16  Gfx_GetDispReg(u32 regIdx);                             // 0x08000F88
extern void Gfx_SetDispReg(u32 regIdx, u16 val);                    // 0x08000F28
extern void Irq_EnableFlags(u16 flags);                             // 0x0800102C
extern void Sub_08015A08(void);
extern void Sub_0802BEAC(void);
extern void Sub_080DC50C(void);
extern void Sub_080F57F4(void);
extern u32  Sub_080C2B94(void);
extern void RumbleMgr_Init(void);                                   // 0x080C31FC
extern void Sub_0802C7E8(void);
extern void Sub_080F86A4(void);
extern void Sub_080324A4(void);
extern void Sub_080A2364(void);
extern void Sub_080486D8(void);
extern void Sub_080A234C(void);

extern u8 gHeapBuffer[];          // 0x02000000
extern const u32 gIntrTableRom[]; // 0x080FAB1C
extern const u32 gIntrMainRom[];  // 0x0800010C
extern u32 gIntrTableRam[];       // 0x03004AF0
extern u32 gIntrMainRam[];        // 0x03004B50

#define REG_WAITCNT     (*(vu16 *)(REG_BASE + 0x204))
#define REG_INTR_VECTOR (*(vu32 *)0x03007FFC)
#define CPU_SET_32BIT   0x04000000
#define CPU_SET_FILL    0x01000000

// 0x0800024C
void AgbMain(void)
{
    u32 zero;

    RegisterRamReset(0xFE);
    zero = 0;
    CpuSet(&zero, (void *)EWRAM_START, CPU_SET_32BIT | CPU_SET_FILL | 0xFFFE);
    *(vu16 *)PLTT = 0x7FFF;
    REG_IME = 0;
    REG_WAITCNT = 0x4014;

    Gfx_InitDisplay();
    Gfx_ResetRegs();
    Irq_Init();
    REG_IME = 1;

    m4aSoundInit();
    Main_InitVCount();
    Gfx_InitOam();
    Gfx_InitBgSystem();
    Sub_08015A08();
    Input_Init();
    Gfx_InitSubSystem();
    Heap_Init(gHeapBuffer, 0x20000);
    Sub_0802BEAC();
    Main_InitRng();
    Sub_080DC50C();
    Main_InitState();
    REG_IME = 1;

    if (gColdBootFlag == 0)
    {
        u32 bootRes;
        Sub_080F57F4();
        bootRes = Sub_080C2B94();
        gBootCheckResult = (u8)bootRes;
        gColdBootFlag = 1;
    }

    RumbleMgr_Init();
    // FAKEMATCH: agbcc allocates r1/r0 instead of r0/r1 for a plain global store here.
    {
        register u8 *softReset asm("r0") = &gSoftResetDisabled;
        *softReset = 0;
    }
    Sub_0802C7E8();
    Sub_080F86A4();
    Sub_080324A4();
    Sub_080A2364();

    while (1)
    {
        struct KeyState *keys;

        gVBlankReady = 1;
        Input_Update();
        keys = Input_GetKeyState();
        if (gSoftResetDisabled == 0 && (keys->held & 0xF) == 0xF)
            Main_SoftReset();

        if (gMain.callback != NULL)
            gMain.callback();

        Gfx_FinishFrame();
        gMain.frameCount++;
        Main_WaitVBlank();

        while (1)
        {
            if ((REG_VCOUNT & 0xFF) <= 159)
                break;
        }
    }
}

// 0x0800037C
void Main_WaitVBlank(void)
{
    if (gVBlankCounter == 0)
    {
        gVBlankReady = 0;
        Main_VBlankIntrWait();
        gVBlankCounter = gVBlankFrameDiv;
    }
    else
    {
        do
        {
            if (gVBlankCounter == 1)
                gVBlankReady = 0;
            Main_VBlankIntrWait();
        } while (gVBlankCounter != 0);
        gVBlankCounter = gVBlankFrameDiv;
    }
}

// 0x080003D4
void Main_InitState(void)
{
    gVBlankFrameDiv = 2;
    gMain.frameCount = 0;
    gMain.callback = NULL;
    gMainInitFlag = 1;
    Sub_080486D8();
    Sub_080A234C();
}

// 0x08000404
void Main_InitRng(void)
{
    Rng_Seed(0x07D3);
}

// 0x08000414
void Main_InitVCount(void)
{
    u16 dispstat = Gfx_GetDispReg(4) & 0xFF;
    dispstat |= (150 << 8);
    dispstat |= 0x20;
    Gfx_SetDispReg(4, dispstat);
    Irq_EnableFlags(4);
}

// 0x0800043C
u32 Main_GetFrameCount(void)
{
    return gMain.frameCount;
}

// 0x08000448
void Irq_Init(void)
{
    CpuSet(gIntrTableRom, gIntrTableRam, CPU_SET_32BIT | 14);
    CpuSet(gIntrMainRom, gIntrMainRam, CPU_SET_32BIT | 0x200);
    REG_INTR_VECTOR = (u32)gIntrMainRam;
    gVBlankCounter = 0;
    gVBlankFrameDiv = 1;
    Irq_SetVBlankCallback(NULL);
    Irq_SetHBlankCallback(NULL);
    Irq_SetSerialCallback(NULL);
    Irq_SetVCountCallback(NULL);
    Irq_SetTimerCallback(NULL);
    REG_IME = 1;
    Irq_EnableFlags(0x2005);
}

// 0x080004CC
void Irq_SetVBlankCallback(IrqCallback cb)
{
    gIrqCallbacks[0] = cb;
}

// 0x080004D8
void Irq_SetHBlankCallback(IrqCallback cb)
{
    gIrqCallbacks[1] = cb;
}

// 0x080004E4
void Irq_SetVCountCallback(IrqCallback cb)
{
    gIrqCallbacks[2] = cb;
}

// 0x080004F0
void Irq_SetSerialCallback(IrqCallback cb)
{
    gIrqCallbacks[3] = cb;
}

// 0x080004FC
void Irq_SetTimerCallback(IrqCallback cb)
{
    gIrqCallbacks[4] = cb;
}
