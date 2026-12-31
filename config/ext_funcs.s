/* External Thumb ROM functions referenced by matched C modules.
 * Using .thumb_set ensures GNU ld emits direct Thumb BLs without ARM veneers. */
.global _call_via_r0
.thumb_set _call_via_r0, 0x080F8FB4

.global _call_via_r2
.thumb_set _call_via_r2, 0x080F8FBC

.global _call_via_r3
.thumb_set _call_via_r3, 0x080F8FC0

.global _call_via_r5
.thumb_set _call_via_r5, 0x080F8FC8

.global CpuSet
.thumb_set CpuSet, 0x080F86FC

.global RegisterRamReset
.thumb_set RegisterRamReset, 0x080F8718

.global InputReplay_LoadStream
.thumb_set InputReplay_LoadStream, 0x080051C4

.global Sub_0802BEAC
.thumb_set Sub_0802BEAC, 0x0802BEAC

.global Sub_080DC50C
.thumb_set Sub_080DC50C, 0x080DC50C

.global Sub_080F57F4
.thumb_set Sub_080F57F4, 0x080F57F4

.global Sub_080F86A4
.thumb_set Sub_080F86A4, 0x080F86A4


.global SoftReset
.thumb_set SoftReset, 0x080F871C

.global BgAffineSet
.thumb_set BgAffineSet, 0x080F86F4

.global m4aSoundVSync
.thumb_set m4aSoundVSync, 0x080F68A4

.global __udivsi3
.thumb_set __udivsi3, 0x080F91FC

.global __umodsi3
.thumb_set __umodsi3, 0x080F9274

.global ObjAffineSet
.thumb_set ObjAffineSet, 0x080F8714

.global LZ77UnCompWram
.thumb_set LZ77UnCompWram, 0x080F8710

.global umul3232H32
.thumb_set umul3232H32, 0x080F5EE0

.global SoundMain
.thumb_set SoundMain, 0x080F5EF0

.global SoundMainRAM
.thumb_set SoundMainRAM, 0x080F5F74

.global MPlayJumpTableCopy
.thumb_set MPlayJumpTableCopy, 0x080F66E0

.global MPlayMain
.thumb_set MPlayMain, 0x080F68F0

.global TrackStop
.thumb_set TrackStop, 0x080F6B58

.global ply_note
.thumb_set ply_note, 0x080F6BCC

.global ply_endtie
.thumb_set ply_endtie, 0x080F6DD0

.global ply_lfos
.thumb_set ply_lfos, 0x080F6E38

.global ply_mod
.thumb_set ply_mod, 0x080F6E4C

.global _call_via_r1
.thumb_set _call_via_r1, 0x080F8FB8

.global __divsi3
.thumb_set __divsi3, 0x080F8FF0

.global memcpy
.thumb_set memcpy, 0x080FAA68

.global VBlankIntrWait
.thumb_set VBlankIntrWait, 0x080F8748


.global Sub_0800B254
.thumb_set Sub_0800B254, 0x0800B254

.global Sub_0800B260
.thumb_set Sub_0800B260, 0x0800B260

.global Sub_08018E94
.thumb_set Sub_08018E94, 0x08018E94

.global Mod
.thumb_set Mod, 0x080F8708

.global memset
.thumb_set memset, 0x080FAAC8

.global Sub_080070B4
.thumb_set Sub_080070B4, 0x080070B4

.global Sub_08007B6C
.thumb_set Sub_08007B6C, 0x08007B6C

.global Sub_08007B94
.thumb_set Sub_08007B94, 0x08007B94

.global Sub_08007F74
.thumb_set Sub_08007F74, 0x08007F74

.global Sub_08008024
.thumb_set Sub_08008024, 0x08008024

.global Sub_080086D4
.thumb_set Sub_080086D4, 0x080086D4

.global Sub_08008768
.thumb_set Sub_08008768, 0x08008768

.global Sub_08008820
.thumb_set Sub_08008820, 0x08008820

.global Sub_08008848
.thumb_set Sub_08008848, 0x08008848

.global Sub_08008854
.thumb_set Sub_08008854, 0x08008854

.global Sub_08008860
.thumb_set Sub_08008860, 0x08008860

.global Sub_08008888
.thumb_set Sub_08008888, 0x08008888

.global Sub_080088A4
.thumb_set Sub_080088A4, 0x080088A4

.global Sub_08008900
.thumb_set Sub_08008900, 0x08008900

.global Sub_08009280
.thumb_set Sub_08009280, 0x08009280

.global Sub_08009294
.thumb_set Sub_08009294, 0x08009294

.global Sub_080092B4
.thumb_set Sub_080092B4, 0x080092B4

.global Sub_080092CC
.thumb_set Sub_080092CC, 0x080092CC

.global Sub_08009710
.thumb_set Sub_08009710, 0x08009710

.global Sub_0800972C
.thumb_set Sub_0800972C, 0x0800972C

.global Sub_08009748
.thumb_set Sub_08009748, 0x08009748

.global Sub_08009BC4
.thumb_set Sub_08009BC4, 0x08009BC4

.global Sub_0800A87C
.thumb_set Sub_0800A87C, 0x0800A87C

.global Sub_0800BEAC
.thumb_set Sub_0800BEAC, 0x0800BEAC

.global Sub_0800C284
.thumb_set Sub_0800C284, 0x0800C284

.global Sub_0800C2CC
.thumb_set Sub_0800C2CC, 0x0800C2CC

.global Sub_08019078
.thumb_set Sub_08019078, 0x08019078

.global Sub_08019B54
.thumb_set Sub_08019B54, 0x08019B54




.global Div
.thumb_set Div, 0x080F8700

.global Sub_08007034
.thumb_set Sub_08007034, 0x08007034

.global Sub_08007A98
.thumb_set Sub_08007A98, 0x08007A98

.global Sub_08007ECC
.thumb_set Sub_08007ECC, 0x08007ECC

.global Sub_0800EBDC
.thumb_set Sub_0800EBDC, 0x0800EBDC

.global Sub_08018EDC
.thumb_set Sub_08018EDC, 0x08018EDC

.global Sub_08019084
.thumb_set Sub_08019084, 0x08019084

.global Sub_080191F0
.thumb_set Sub_080191F0, 0x080191F0

.global Sub_08019300
.thumb_set Sub_08019300, 0x08019300

.global Sub_08019950
.thumb_set Sub_08019950, 0x08019950

.global Sub_08019B44
.thumb_set Sub_08019B44, 0x08019B44

.global Sub_08019B88
.thumb_set Sub_08019B88, 0x08019B88
















.global Sub_0802B924
.thumb_set Sub_0802B924, 0x0802B924

.global Sub_0802BE14
.thumb_set Sub_0802BE14, 0x0802BE14

.global Sub_0802BEA0
.thumb_set Sub_0802BEA0, 0x0802BEA0

















.global Sub_080A6F8C
.thumb_set Sub_080A6F8C, 0x080A6F8C

.global Sub_080B5898
.thumb_set Sub_080B5898, 0x080B5898

.global Sub_080B5EDC
.thumb_set Sub_080B5EDC, 0x080B5EDC

.global Sub_080C202C
.thumb_set Sub_080C202C, 0x080C202C

.global Sub_080C32B4
.thumb_set Sub_080C32B4, 0x080C32B4

.global Sub_080C371C
.thumb_set Sub_080C371C, 0x080C371C

.global Sub_080C372C
.thumb_set Sub_080C372C, 0x080C372C

.global Sub_080C8CB4
.thumb_set Sub_080C8CB4, 0x080C8CB4

.global Sub_080C8D4C
.thumb_set Sub_080C8D4C, 0x080C8D4C

.global Sub_080DC530
.thumb_set Sub_080DC530, 0x080DC530

.global Sub_080DF404
.thumb_set Sub_080DF404, 0x080DF404

.global Sub_080E5978
.thumb_set Sub_080E5978, 0x080E5978

.global Sub_080E7720
.thumb_set Sub_080E7720, 0x080E7720

.global Sub_080F70F8
.thumb_set Sub_080F70F8, 0x080F70F8

.global Sub_0800701C
.thumb_set Sub_0800701C, 0x0800701C

.global Sub_0800896C
.thumb_set Sub_0800896C, 0x0800896C

.global Sub_08009138
.thumb_set Sub_08009138, 0x08009138

.global Sub_0800B2A0
.thumb_set Sub_0800B2A0, 0x0800B2A0

.global Sub_0800B330
.thumb_set Sub_0800B330, 0x0800B330

.global Sub_0800B534
.thumb_set Sub_0800B534, 0x0800B534



.global Sub_0802A900
.thumb_set Sub_0802A900, 0x0802A900

.global Sub_0802A920
.thumb_set Sub_0802A920, 0x0802A920

.global Sub_0802AF60
.thumb_set Sub_0802AF60, 0x0802AF60

.global Sub_0802B8F0
.thumb_set Sub_0802B8F0, 0x0802B8F0

.global Sub_0803591C
.thumb_set Sub_0803591C, 0x0803591C


.global Sub_080B342C
.thumb_set Sub_080B342C, 0x080B342C

.global Sub_080B34AC
.thumb_set Sub_080B34AC, 0x080B34AC

.global Sub_080B34E0
.thumb_set Sub_080B34E0, 0x080B34E0

.global Sub_080B39D0
.thumb_set Sub_080B39D0, 0x080B39D0

.global _call_via_r8
.thumb_set _call_via_r8, 0x080F8FD4

.global CpuFastSet
.thumb_set CpuFastSet, 0x080F86F8

.global Sub_08008BDC
.thumb_set Sub_08008BDC, 0x08008BDC


.global Sub_080F2624
.thumb_set Sub_080F2624, 0x080F2624

.global Sub_080F2674
.thumb_set Sub_080F2674, 0x080F2674

.global Sub_0800C1E8
.thumb_set Sub_0800C1E8, 0x0800C1E8

.global Sub_08009314
.thumb_set Sub_08009314, 0x08009314



.global DivArm
.thumb_set DivArm, 0x080F8704

.global _call_via_r4
.thumb_set _call_via_r4, 0x080F8FC4

.global _call_via_r7
.thumb_set _call_via_r7, 0x080F8FD0

.global Sub_08004224
.thumb_set Sub_08004224, 0x08004224

.global Sub_080199F0
.thumb_set Sub_080199F0, 0x080199F0

.global Sub_08019D3C
.thumb_set Sub_08019D3C, 0x08019D3C

.global Sub_08019D9C
.thumb_set Sub_08019D9C, 0x08019D9C


.global Sub_0801DE88
.thumb_set Sub_0801DE88, 0x0801DE88

.global Sub_0801DF44
.thumb_set Sub_0801DF44, 0x0801DF44









.global Sub_08019D60
.thumb_set Sub_08019D60, 0x08019D60

.global Sub_08006BF4
.thumb_set Sub_08006BF4, 0x08006BF4














.global Sub_080242E0
.thumb_set Sub_080242E0, 0x080242E0

.global Sub_080243E0
.thumb_set Sub_080243E0, 0x080243E0

.global Sub_0802443C
.thumb_set Sub_0802443C, 0x0802443C

.global Sub_08024494
.thumb_set Sub_08024494, 0x08024494

.global Sub_080244BC
.thumb_set Sub_080244BC, 0x080244BC

.global Sub_08024570
.thumb_set Sub_08024570, 0x08024570

.global Sub_08024584
.thumb_set Sub_08024584, 0x08024584

.global Sub_0802479C
.thumb_set Sub_0802479C, 0x0802479C

.global Sub_0802BBF8
.thumb_set Sub_0802BBF8, 0x0802BBF8

.global __modsi3
.thumb_set __modsi3, 0x080F90BC



.global Sub_08024C20
.thumb_set Sub_08024C20, 0x08024C20

.global Sub_08024D6C
.thumb_set Sub_08024D6C, 0x08024D6C

.global Sub_0802BFBC
.thumb_set Sub_0802BFBC, 0x0802BFBC

.global Sub_08019658
.thumb_set Sub_08019658, 0x08019658



.global Sub_080358DC
.thumb_set Sub_080358DC, 0x080358DC

.global Sub_08035C70
.thumb_set Sub_08035C70, 0x08035C70

.global Sub_08035E74
.thumb_set Sub_08035E74, 0x08035E74

.global Sub_08035EAC
.thumb_set Sub_08035EAC, 0x08035EAC

.global Sub_08035EC8
.thumb_set Sub_08035EC8, 0x08035EC8

.global Sub_08035F9C
.thumb_set Sub_08035F9C, 0x08035F9C



















.global Sub_080A512C
.thumb_set Sub_080A512C, 0x080A512C

.global Sub_080B34A0
.thumb_set Sub_080B34A0, 0x080B34A0

.global Sub_080F5C30
.thumb_set Sub_080F5C30, 0x080F5C30


.global Sub_0802AF8C
.thumb_set Sub_0802AF8C, 0x0802AF8C

/* Merged from w15 (engine_1a004) & w18 (engine_2704c) */
.global _call_via_r6
.thumb_set _call_via_r6, 0x080F8FCC
.global Sub_08019338
.thumb_set Sub_08019338, 0x08019338
.global Sub_0802B184
.thumb_set Sub_0802B184, 0x0802B184
.global Sub_0802B5C8
.thumb_set Sub_0802B5C8, 0x0802B5C8
.global Sub_0802B660
.thumb_set Sub_0802B660, 0x0802B660
.global Sub_0802B668
.thumb_set Sub_0802B668, 0x0802B668
.global Sub_080AD5EC
.thumb_set Sub_080AD5EC, 0x080AD5EC
.global Sub_0802A568
.thumb_set Sub_0802A568, 0x0802A568
/* Merged from w22b (0x0803C004..0x08042018) */
.global Sub_080B29E8
.thumb_set Sub_080B29E8, 0x080B29E8
.global Sub_080B2AE0
.thumb_set Sub_080B2AE0, 0x080B2AE0
.global Sub_080B2B0C
.thumb_set Sub_080B2B0C, 0x080B2B0C
.global Sub_0802B5F8
.thumb_set Sub_0802B5F8, 0x0802B5F8
/* Merged from w21b (0x08036008..0x0803C004) */
.global Sub_08035EE8
.thumb_set Sub_08035EE8, 0x08035EE8
.global Sub_080A6FBC
.thumb_set Sub_080A6FBC, 0x080A6FBC
.global Sub_080A6FF0
.thumb_set Sub_080A6FF0, 0x080A6FF0

/* Merged from w23 (0x08042018..0x0804804C) */
.global Sub_0802B56C
.thumb_set Sub_0802B56C, 0x0802B56C
.global Sub_0802B7E4
.thumb_set Sub_0802B7E4, 0x0802B7E4
.global Sub_0802B7F4
.thumb_set Sub_0802B7F4, 0x0802B7F4
.global Sub_08093BA4
.thumb_set Sub_08093BA4, 0x08093BA4
.global Sub_0809F810
.thumb_set Sub_0809F810, 0x0809F810
.global Sub_080A0814
.thumb_set Sub_080A0814, 0x080A0814
.global Sub_080AB9DC
.thumb_set Sub_080AB9DC, 0x080AB9DC
.global Sub_080ACBD0
.thumb_set Sub_080ACBD0, 0x080ACBD0
.global Sub_080ACD70
.thumb_set Sub_080ACD70, 0x080ACD70
.global Sub_080AFB44
.thumb_set Sub_080AFB44, 0x080AFB44
.global Sub_080B2E54
.thumb_set Sub_080B2E54, 0x080B2E54
.global Sub_080B2EEC
.thumb_set Sub_080B2EEC, 0x080B2EEC
.global Sub_080BF39C
.thumb_set Sub_080BF39C, 0x080BF39C
.global Sub_080BF3C4
.thumb_set Sub_080BF3C4, 0x080BF3C4
.global Sub_080D0DA0
.thumb_set Sub_080D0DA0, 0x080D0DA0
.global Sub_080D7954
.thumb_set Sub_080D7954, 0x080D7954
.global Sub_080DBF38
.thumb_set Sub_080DBF38, 0x080DBF38
.global Sub_080DDE6C
.thumb_set Sub_080DDE6C, 0x080DDE6C
.global Sub_080E1B10
.thumb_set Sub_080E1B10, 0x080E1B10
.global Sub_080E7B58
.thumb_set Sub_080E7B58, 0x080E7B58
.global Sub_080E8710
.thumb_set Sub_080E8710, 0x080E8710
.global Sub_080EAE18
.thumb_set Sub_080EAE18, 0x080EAE18
.global Sub_080EB374
.thumb_set Sub_080EB374, 0x080EB374
.global Sub_080EB7D4
.thumb_set Sub_080EB7D4, 0x080EB7D4
.global Sub_080EDC00
.thumb_set Sub_080EDC00, 0x080EDC00
.global Sub_080EEAE0
.thumb_set Sub_080EEAE0, 0x080EEAE0
.global Sub_080F1CA0
.thumb_set Sub_080F1CA0, 0x080F1CA0
.global Sub_080F1E1C
.thumb_set Sub_080F1E1C, 0x080F1E1C
.global Sub_080F1EAC
.thumb_set Sub_080F1EAC, 0x080F1EAC
.global Sub_080F1EC8
.thumb_set Sub_080F1EC8, 0x080F1EC8
.global Sub_080F1F00
.thumb_set Sub_080F1F00, 0x080F1F00
.global Sub_080F3CE4
.thumb_set Sub_080F3CE4, 0x080F3CE4

/* Merged from w24 (0x0804804C..0x0804E038) */
.global Sqrt
.thumb_set Sqrt, 0x080F8744
.global ArcTan2
.thumb_set ArcTan2, 0x080F86F0
.global __floatsisf
.thumb_set __floatsisf, 0x080FA8EC
.global __fixsfsi
.thumb_set __fixsfsi, 0x080FA94C
.global __addsf3
.thumb_set __addsf3, 0x080FA380
.global __subsf3
.thumb_set __subsf3, 0x080FA3AC
.global __mulsf3
.thumb_set __mulsf3, 0x080FA3E0
.global __divsf3
.thumb_set __divsf3, 0x080FA544
.global __gtsf2
.thumb_set __gtsf2, 0x080FA7CC
.global __gesf2
.thumb_set __gesf2, 0x080FA814
.global __lesf2
.thumb_set __lesf2, 0x080FA8A4
.global __muldi3
.thumb_set __muldi3, 0x080F918C
.global __fixunssfsi
.thumb_set __fixunssfsi, 0x080F9088
.global Sub_0802B6B4
.thumb_set Sub_0802B6B4, 0x0802B6B4
/* Merged from w25 (0x0804E038..0x08054070) */
.global Sub_08019BF8
.thumb_set Sub_08019BF8, 0x08019BF8
.global Sub_0802B6C0
.thumb_set Sub_0802B6C0, 0x0802B6C0
.global Sub_0804EE74
.thumb_set Sub_0804EE74, 0x0804EE74
/* Merged from w26, w27, w28, w29 */
.global Sub_080AD21C
.thumb_set Sub_080AD21C, 0x080AD21C
.global Sub_080B1850
.thumb_set Sub_080B1850, 0x080B1850
.global Sub_080B1E40
.thumb_set Sub_080B1E40, 0x080B1E40
.global Sub_080C38A4
.thumb_set Sub_080C38A4, 0x080C38A4
.global Sub_080C38EC
.thumb_set Sub_080C38EC, 0x080C38EC
.global Sub_080D31DC
.thumb_set Sub_080D31DC, 0x080D31DC
.global Sub_080E44D4
.thumb_set Sub_080E44D4, 0x080E44D4
.global Sub_0801DFE4
.thumb_set Sub_0801DFE4, 0x0801DFE4
.global Sub_080EDB80
.thumb_set Sub_080EDB80, 0x080EDB80
.global Sub_080EDBA8
.thumb_set Sub_080EDBA8, 0x080EDBA8

/* Merged from w29 */
.global Sub_080BA958
.thumb_set Sub_080BA958, 0x080BA958
.global Sub_080BA9C0
.thumb_set Sub_080BA9C0, 0x080BA9C0
.global Sub_0802B0E8
.thumb_set Sub_0802B0E8, 0x0802B0E8
.global Sub_080B024C
.thumb_set Sub_080B024C, 0x080B024C
/* Merged from w27, w28 */
.global Sub_080C38D4
.thumb_set Sub_080C38D4, 0x080C38D4
.global Sub_0802BC14
.thumb_set Sub_0802BC14, 0x0802BC14
.global Sub_080EDBD0
.thumb_set Sub_080EDBD0, 0x080EDBD0

/* Merged from w26 */
.global Sub_080EB308
.thumb_set Sub_080EB308, 0x080EB308
.global Sub_0802BC48
.thumb_set Sub_0802BC48, 0x0802BC48
.global Sub_080B2BF8
.thumb_set Sub_080B2BF8, 0x080B2BF8

/* Merged from w31 */
.global Sub_080D9154
.thumb_set Sub_080D9154, 0x080D9154
.global Sub_080EAF80
.thumb_set Sub_080EAF80, 0x080EAF80
.global Sub_080EAFB0
.thumb_set Sub_080EAFB0, 0x080EAFB0
.global Sub_08019250
.thumb_set Sub_08019250, 0x08019250
.global Sub_080C1BD0
.thumb_set Sub_080C1BD0, 0x080C1BD0
.global Sub_080C1C14
.thumb_set Sub_080C1C14, 0x080C1C14
.global Sub_080C1C1C
.thumb_set Sub_080C1C1C, 0x080C1C1C
.global Sub_080C1C84
.thumb_set Sub_080C1C84, 0x080C1C84
.global Sub_080C1E10
.thumb_set Sub_080C1E10, 0x080C1E10
.global Sub_080C1F34
.thumb_set Sub_080C1F34, 0x080C1F34
.global Sub_080DC4A4
.thumb_set Sub_080DC4A4, 0x080DC4A4

/* Merged from w32, w33, w34 */
.global Sub_08018F3C
.thumb_set Sub_08018F3C, 0x08018F3C
.global Sub_080C1E58
.thumb_set Sub_080C1E58, 0x080C1E58
.global Sub_080C1EE0
.thumb_set Sub_080C1EE0, 0x080C1EE0
.global Sub_080EDBE8
.thumb_set Sub_080EDBE8, 0x080EDBE8
.global Sub_080B0258
.thumb_set Sub_080B0258, 0x080B0258
.global Sub_080B6EE8
.thumb_set Sub_080B6EE8, 0x080B6EE8
.global __eqsf2
.thumb_set __eqsf2, 0x080FA73C
.global __adddf3
.thumb_set __adddf3, 0x080F97C0
.global __subdf3
.thumb_set __subdf3, 0x080F97F0
.global __gtdf2
.thumb_set __gtdf2, 0x080F9E1C
.global __gedf2
.thumb_set __gedf2, 0x080F9E68
.global __floatsidf
.thumb_set __floatsidf, 0x080F9F4C
.global __fixdfsi
.thumb_set __fixdfsi, 0x080F9FC8
.global __negdf2
.thumb_set __negdf2, 0x080FA03C
.global Sub_08019F64
.thumb_set Sub_08019F64, 0x08019F64
.global Sub_080B6830
.thumb_set Sub_080B6830, 0x080B6830
.global Sub_080B6DB4
.thumb_set Sub_080B6DB4, 0x080B6DB4
.global Sub_080BE1AC
.thumb_set Sub_080BE1AC, 0x080BE1AC
.global Sub_080D31E4
.thumb_set Sub_080D31E4, 0x080D31E4
.global Sub_0807BA04
.thumb_set Sub_0807BA04, 0x0807BA04
.global Sub_08076894
.thumb_set Sub_08076894, 0x08076894
/* Merged from w34 */
.global Sub_08019DC8
.thumb_set Sub_08019DC8, 0x08019DC8
.global Sub_080B5228
.thumb_set Sub_080B5228, 0x080B5228

/* Merged from w33 */
.global Sub_0802B78C
.thumb_set Sub_0802B78C, 0x0802B78C

/* Merged from w36 */
.global Sub_08019230
.thumb_set Sub_08019230, 0x08019230
.global Sub_080ABA30
.thumb_set Sub_080ABA30, 0x080ABA30
.global Sub_080ABB88
.thumb_set Sub_080ABB88, 0x080ABB88
.global Sub_080ABBA4
.thumb_set Sub_080ABBA4, 0x080ABBA4
.global Sub_080B3400
.thumb_set Sub_080B3400, 0x080B3400
/* Merged from w32 */
.global Sub_08076DD0
.thumb_set Sub_08076DD0, 0x08076DD0

/* Merged from w37 */
.global Sub_0802B8CC
.thumb_set Sub_0802B8CC, 0x0802B8CC
.global Sub_0802BAEC
.thumb_set Sub_0802BAEC, 0x0802BAEC
.global Sub_0802BB38
.thumb_set Sub_0802BB38, 0x0802BB38
.global Sub_0802BBD0
.thumb_set Sub_0802BBD0, 0x0802BBD0
.global Sub_0802BBD8
.thumb_set Sub_0802BBD8, 0x0802BBD8
.global Sub_0802BBE8
.thumb_set Sub_0802BBE8, 0x0802BBE8
.global Sub_08092C88
.thumb_set Sub_08092C88, 0x08092C88
.global Sub_08094260
.thumb_set Sub_08094260, 0x08094260
.global Sub_08019928
.thumb_set Sub_08019928, 0x08019928

/* Merged from w38 */
.global Sub_080A0AB8
.thumb_set Sub_080A0AB8, 0x080A0AB8
.global Sub_080E59C4
.thumb_set Sub_080E59C4, 0x080E59C4
.global Sub_080F3CC0
.thumb_set Sub_080F3CC0, 0x080F3CC0
.global Sub_080F47F4
.thumb_set Sub_080F47F4, 0x080F47F4
/* Merged from w35 */
.global Sub_08019B6C
.thumb_set Sub_08019B6C, 0x08019B6C
.global Sub_08019B78
.thumb_set Sub_08019B78, 0x08019B78
.global Sub_0802B7C4
.thumb_set Sub_0802B7C4, 0x0802B7C4
.global Sub_0802BB84
.thumb_set Sub_0802BB84, 0x0802BB84
.global Sub_080DEA2C
.thumb_set Sub_080DEA2C, 0x080DEA2C
.global Sub_080DED6C
.thumb_set Sub_080DED6C, 0x080DED6C
.global Sub_080DED7C
.thumb_set Sub_080DED7C, 0x080DED7C
.global Sub_080DC4D8
.thumb_set Sub_080DC4D8, 0x080DC4D8
.global Sub_080E76AC
.thumb_set Sub_080E76AC, 0x080E76AC
.global Sub_080E76E0
.thumb_set Sub_080E76E0, 0x080E76E0
.global Sub_080E7718
.thumb_set Sub_080E7718, 0x080E7718
.global Sub_08086050
.thumb_set Sub_08086050, 0x08086050
.global Sub_080ABAFC
.thumb_set Sub_080ABAFC, 0x080ABAFC
.global Sub_080ABBC0
.thumb_set Sub_080ABBC0, 0x080ABBC0
.global Sub_080C1C4C
.thumb_set Sub_080C1C4C, 0x080C1C4C

/* Merged from w35, w39, w40 */
.global Sub_080894DC
.thumb_set Sub_080894DC, 0x080894DC
.global Sub_080C1EE8
.thumb_set Sub_080C1EE8, 0x080C1EE8
.global Sub_0809F7B8
.thumb_set Sub_0809F7B8, 0x0809F7B8
.global Sub_0809F7C8
.thumb_set Sub_0809F7C8, 0x0809F7C8
.global Sub_0809F7E8
.thumb_set Sub_0809F7E8, 0x0809F7E8
.global Sub_080A0BF8
.thumb_set Sub_080A0BF8, 0x080A0BF8
.global Sub_080A184C
.thumb_set Sub_080A184C, 0x080A184C
.global Sub_080A1B54
.thumb_set Sub_080A1B54, 0x080A1B54
.global Sub_080A3844
.thumb_set Sub_080A3844, 0x080A3844
.global Sub_080A3F98
.thumb_set Sub_080A3F98, 0x080A3F98
.global Sub_080A3FF4
.thumb_set Sub_080A3FF4, 0x080A3FF4
.global Sub_080A4050
.thumb_set Sub_080A4050, 0x080A4050
.global Sub_080A40A0
.thumb_set Sub_080A40A0, 0x080A40A0
.global Sub_080A41EC
.thumb_set Sub_080A41EC, 0x080A41EC
.global Sub_080A4300
.thumb_set Sub_080A4300, 0x080A4300
.global Sub_080A43E0
.thumb_set Sub_080A43E0, 0x080A43E0
.global Sub_080A4580
.thumb_set Sub_080A4580, 0x080A4580
.global Sub_080A4670
.thumb_set Sub_080A4670, 0x080A4670
.global Sub_080A46AC
.thumb_set Sub_080A46AC, 0x080A46AC
.global Sub_080A47AC
.thumb_set Sub_080A47AC, 0x080A47AC
.global Sub_080A47FC
.thumb_set Sub_080A47FC, 0x080A47FC
.global Sub_080A4820
.thumb_set Sub_080A4820, 0x080A4820
.global Sub_080A4914
.thumb_set Sub_080A4914, 0x080A4914
.global Sub_080A4BA0
.thumb_set Sub_080A4BA0, 0x080A4BA0
.global Sub_080A4BDC
.thumb_set Sub_080A4BDC, 0x080A4BDC
.global Sub_080A4D00
.thumb_set Sub_080A4D00, 0x080A4D00
.global Sub_080A4D54
.thumb_set Sub_080A4D54, 0x080A4D54
.global Sub_080A4D84
.thumb_set Sub_080A4D84, 0x080A4D84
.global Sub_080A4F10
.thumb_set Sub_080A4F10, 0x080A4F10
.global Sub_080A4F40
.thumb_set Sub_080A4F40, 0x080A4F40
.global Sub_080A50E4
.thumb_set Sub_080A50E4, 0x080A50E4
