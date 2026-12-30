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

/* irq_dma */
PROVIDE(gBgControl         = 0x03000010);
PROVIDE(gDispRegBuffer     = 0x03000028);
PROVIDE(gDispRegQueue      = 0x03000088);
PROVIDE(gIrqEnableDirty    = 0x030000E8);
PROVIDE(gIrqEnableFlags    = 0x030000EA);
PROVIDE(gDmaRequests       = 0x030000F0);
PROVIDE(gDmaLocked         = 0x030008F0);
PROVIDE(gDmaCursor         = 0x030008F1);
PROVIDE(gIrqState          = 0x03004B30);
PROVIDE(gTasks             = 0x02020000);
PROVIDE(gTaskFreeStack     = 0x02020B40);
PROVIDE(gTaskFreeIndex     = 0x02020D80);
PROVIDE(gTaskListHead      = 0x02020D84);
PROVIDE(gCurrentTask       = 0x02020D88);
PROVIDE(gSoundMainDisabled = 0x02035890);

/* math_rng */
PROVIDE(gRngValue               = 0x03000A20);
PROVIDE(gDma0Config             = 0x03000A28);
PROVIDE(gDma0State              = 0x03000A34);
PROVIDE(gSprites                = 0x02021848);
PROVIDE(gSpriteOrder            = 0x02023048);
PROVIDE(gSpriteAffineSlots      = 0x020231C8);
PROVIDE(gSpriteUnk_020239C8     = 0x020239C8);
PROVIDE(gSpriteAffineTablePtr   = 0x020239D0);
PROVIDE(gSinTable               = 0x080FAC70);
PROVIDE(gSinDegTable            = 0x080FAD70);
PROVIDE(gSpriteAffineTableA     = 0x080FAF20);
PROVIDE(gSpriteAffineReservedCount = 0x080FAF38);
PROVIDE(gDefaultSprite          = 0x080FAF48);
PROVIDE(gSpriteOamTemplates     = 0x080FAF78);
PROVIDE(gSpriteAnimFuncs        = 0x080FAFD8);

/* oam */
PROVIDE(gOamBuffer              = 0x02020DA4);
PROVIDE(gOamAffineBuffer        = 0x020211A4);
PROVIDE(gOamCount               = 0x020212A4);

/* gbp_rumble */
PROVIDE(gGbpHandshake           = 0x030019E0);
PROVIDE(gGbpSendData            = 0x030019EC);
PROVIDE(gGbpRecvData            = 0x030019F0);
PROVIDE(gGbpState               = 0x030019F4);
PROVIDE(gGbpLinkMode            = 0x030019F5);
PROVIDE(gGbpDeviceParam         = 0x030019F8);
PROVIDE(gRumblePort             = 0x020391C8);
