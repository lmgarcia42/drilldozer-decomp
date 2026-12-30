/* Known IWRAM / EWRAM / ROM data symbols for Drill Dozer (USA, V49E) */
PROVIDE(gMain              = 0x03000000);
PROVIDE(gSoftResetDisabled = 0x03000008);
PROVIDE(gKeyState          = 0x03000950);
PROVIDE(gInputCtrl         = 0x03000960);

PROVIDE(gFlashTimerNum     = 0x030042A0);
PROVIDE(gFlashTimerCount   = 0x030042A2);
PROVIDE(gFlashTimerReg     = 0x030042A4);
PROVIDE(gFlashSavedIme     = 0x030042A8);
PROVIDE(gRumbleEnabled     = 0x030042AC);
PROVIDE(gRumbleActive      = 0x030042AD);
PROVIDE(gRumbleCounter     = 0x030042B0);
PROVIDE(gRumbleTarget      = 0x030042B4);
PROVIDE(gRumblePortData    = 0x030042B8);
PROVIDE(gRumblePortDir     = 0x030042BA);
PROVIDE(gRumbleTimerReg    = 0x030042BC);

PROVIDE(gIntrTableRam      = 0x03004AF0);
PROVIDE(gVBlankFrameDiv    = 0x03004B28);
PROVIDE(gVBlankCounter     = 0x03004B2C);
PROVIDE(gIrqCallbacks      = 0x03004B30);
PROVIDE(gIntrMainRam       = 0x03004B50);
PROVIDE(gVBlankReady       = 0x03005350);
PROVIDE(gFlashTimeoutFlag  = 0x03006C20);
PROVIDE(gReadFlash1        = 0x03006C24);
PROVIDE(ProgramFlashSector = 0x03006C2C);
PROVIDE(gFlash             = 0x03006C30);
PROVIDE(gFlashMaxTime      = 0x03006C40);

PROVIDE(gHeapBuffer        = 0x02000000);
PROVIDE(gMainInitFlag      = 0x02034C50);
PROVIDE(gRumbleCmd         = 0x020391C4);
PROVIDE(gRumbleFlags       = 0x020391CC);
PROVIDE(gRumbleTimers      = 0x020391CE);
PROVIDE(gRumbleMode        = 0x020391D4);
PROVIDE(gRumbleOnTime      = 0x020391D5);
PROVIDE(gRumbleOffTime     = 0x020391D6);
PROVIDE(gRumblePulse       = 0x020391D8);
PROVIDE(gBootCheckResult   = 0x0203FFF8);
PROVIDE(gColdBootFlag      = 0x0203FFFC);

PROVIDE(gIntrMainRom       = 0x0800010C);
PROVIDE(gIntrTableRom      = 0x080FAB1C);
PROVIDE(gDrillRumbleBase   = 0x08451BC0);
PROVIDE(gDrillRumbleAmp    = 0x08451BC3);
PROVIDE(gDrillRumbleFreq   = 0x08451BC6);
