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

.global Sub_080A2364
.thumb_set Sub_080A2364, 0x080A2364


.global Sub_080A234C
.thumb_set Sub_080A234C, 0x080A234C

.global Sub_080660D8
.thumb_set Sub_080660D8, 0x080660D8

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


.global Sub_0807E46C
.thumb_set Sub_0807E46C, 0x0807E46C

.global Sub_0807E4B4
.thumb_set Sub_0807E4B4, 0x0807E4B4

.global Sub_0807E618
.thumb_set Sub_0807E618, 0x0807E618

.global Sub_0807E61C
.thumb_set Sub_0807E61C, 0x0807E61C

.global Sub_0807E634
.thumb_set Sub_0807E634, 0x0807E634

.global Sub_0807E8E4
.thumb_set Sub_0807E8E4, 0x0807E8E4

.global Sub_0807E98C
.thumb_set Sub_0807E98C, 0x0807E98C

.global Sub_0807EA14
.thumb_set Sub_0807EA14, 0x0807EA14

.global Sub_0807EA20
.thumb_set Sub_0807EA20, 0x0807EA20

.global Sub_0807E508
.thumb_set Sub_0807E508, 0x0807E508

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




.global Sub_08059DF8
.thumb_set Sub_08059DF8, 0x08059DF8

.global Sub_080737F8
.thumb_set Sub_080737F8, 0x080737F8

.global Sub_0807381C
.thumb_set Sub_0807381C, 0x0807381C

.global Sub_08073840
.thumb_set Sub_08073840, 0x08073840

.global Sub_08073CB8
.thumb_set Sub_08073CB8, 0x08073CB8

.global Sub_08076264
.thumb_set Sub_08076264, 0x08076264

.global Sub_080762A4
.thumb_set Sub_080762A4, 0x080762A4

.global Sub_0807CC54
.thumb_set Sub_0807CC54, 0x0807CC54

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












.global Sub_0801D174
.thumb_set Sub_0801D174, 0x0801D174

.global Sub_0801D24C
.thumb_set Sub_0801D24C, 0x0801D24C

.global Sub_08021B98
.thumb_set Sub_08021B98, 0x08021B98





.global Sub_0802B924
.thumb_set Sub_0802B924, 0x0802B924

.global Sub_0802BE14
.thumb_set Sub_0802BE14, 0x0802BE14

.global Sub_0802BEA0
.thumb_set Sub_0802BEA0, 0x0802BEA0

















.global Sub_08073864
.thumb_set Sub_08073864, 0x08073864

.global Sub_08073888
.thumb_set Sub_08073888, 0x08073888

.global Sub_080738AC
.thumb_set Sub_080738AC, 0x080738AC

.global Sub_08073DF8
.thumb_set Sub_08073DF8, 0x08073DF8

.global Sub_08073E68
.thumb_set Sub_08073E68, 0x08073E68

.global Sub_08076400
.thumb_set Sub_08076400, 0x08076400

.global Sub_0807CD14
.thumb_set Sub_0807CD14, 0x0807CD14

.global Sub_0807CD3C
.thumb_set Sub_0807CD3C, 0x0807CD3C

.global Sub_0807E444
.thumb_set Sub_0807E444, 0x0807E444

.global Sub_0807E4DC
.thumb_set Sub_0807E4DC, 0x0807E4DC

.global Sub_0807E530
.thumb_set Sub_0807E530, 0x0807E530

.global Sub_0807E56C
.thumb_set Sub_0807E56C, 0x0807E56C

.global Sub_08082BC4
.thumb_set Sub_08082BC4, 0x08082BC4

.global Sub_080A2288
.thumb_set Sub_080A2288, 0x080A2288

.global Sub_080A2340
.thumb_set Sub_080A2340, 0x080A2340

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

.global Sub_08076330
.thumb_set Sub_08076330, 0x08076330

.global Sub_0808D2BC
.thumb_set Sub_0808D2BC, 0x0808D2BC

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


.global Sub_0806D4FC
.thumb_set Sub_0806D4FC, 0x0806D4FC

.global Sub_0806D510
.thumb_set Sub_0806D510, 0x0806D510

.global Sub_0807523C
.thumb_set Sub_0807523C, 0x0807523C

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









.global Sub_0807628C
.thumb_set Sub_0807628C, 0x0807628C

.global Sub_0807E5CC
.thumb_set Sub_0807E5CC, 0x0807E5CC

.global Sub_0807E5F8
.thumb_set Sub_0807E5F8, 0x0807E5F8

.global Sub_0809A78C
.thumb_set Sub_0809A78C, 0x0809A78C

.global Sub_0809A7D0
.thumb_set Sub_0809A7D0, 0x0809A7D0

.global Sub_08019D60
.thumb_set Sub_08019D60, 0x08019D60

.global Sub_08075CB8
.thumb_set Sub_08075CB8, 0x08075CB8

.global Sub_0807EB3C
.thumb_set Sub_0807EB3C, 0x0807EB3C

.global Sub_0807F71C
.thumb_set Sub_0807F71C, 0x0807F71C

.global Sub_0807FB64
.thumb_set Sub_0807FB64, 0x0807FB64

.global Sub_08080A74
.thumb_set Sub_08080A74, 0x08080A74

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

.global Sub_080560D8
.thumb_set Sub_080560D8, 0x080560D8

.global Sub_08056110
.thumb_set Sub_08056110, 0x08056110

.global Sub_08056134
.thumb_set Sub_08056134, 0x08056134

.global Sub_08056150
.thumb_set Sub_08056150, 0x08056150

.global Sub_080762F8
.thumb_set Sub_080762F8, 0x080762F8

.global Sub_080763D4
.thumb_set Sub_080763D4, 0x080763D4

.global Sub_08095C64
.thumb_set Sub_08095C64, 0x08095C64

.global Sub_08095D34
.thumb_set Sub_08095D34, 0x08095D34

.global __modsi3
.thumb_set __modsi3, 0x080F90BC



.global Sub_08024C20
.thumb_set Sub_08024C20, 0x08024C20

.global Sub_08024D6C
.thumb_set Sub_08024D6C, 0x08024D6C

.global Sub_0802BFBC
.thumb_set Sub_0802BFBC, 0x0802BFBC

.global Sub_080560B0
.thumb_set Sub_080560B0, 0x080560B0

.global Sub_080560D0
.thumb_set Sub_080560D0, 0x080560D0

.global Sub_080560EC
.thumb_set Sub_080560EC, 0x080560EC

.global Sub_080560F4
.thumb_set Sub_080560F4, 0x080560F4

.global Sub_0805610C
.thumb_set Sub_0805610C, 0x0805610C

.global Sub_08056130
.thumb_set Sub_08056130, 0x08056130

.global Sub_0805614C
.thumb_set Sub_0805614C, 0x0805614C

.global Sub_0806D550
.thumb_set Sub_0806D550, 0x0806D550

.global Sub_0806D5CC
.thumb_set Sub_0806D5CC, 0x0806D5CC

.global Sub_0808D330
.thumb_set Sub_0808D330, 0x0808D330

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



















.global Sub_08056564
.thumb_set Sub_08056564, 0x08056564

.global Sub_08056D50
.thumb_set Sub_08056D50, 0x08056D50

.global Sub_08057A38
.thumb_set Sub_08057A38, 0x08057A38

.global Sub_08075BC4
.thumb_set Sub_08075BC4, 0x08075BC4

.global Sub_0807F40C
.thumb_set Sub_0807F40C, 0x0807F40C

.global Sub_0807F458
.thumb_set Sub_0807F458, 0x0807F458

.global Sub_0807F588
.thumb_set Sub_0807F588, 0x0807F588

.global Sub_08083858
.thumb_set Sub_08083858, 0x08083858

.global Sub_0809AD7C
.thumb_set Sub_0809AD7C, 0x0809AD7C

.global Sub_0809B648
.thumb_set Sub_0809B648, 0x0809B648

.global Sub_080A512C
.thumb_set Sub_080A512C, 0x080A512C

.global Sub_080B34A0
.thumb_set Sub_080B34A0, 0x080B34A0

.global Sub_080F5C30
.thumb_set Sub_080F5C30, 0x080F5C30

.global Sub_0801D1A0
.thumb_set Sub_0801D1A0, 0x0801D1A0

.global Sub_0801D1E4
.thumb_set Sub_0801D1E4, 0x0801D1E4

.global Sub_0801D2C0
.thumb_set Sub_0801D2C0, 0x0801D2C0

.global Sub_0801D364
.thumb_set Sub_0801D364, 0x0801D364

.global Sub_0801D888
.thumb_set Sub_0801D888, 0x0801D888

.global Sub_0802AF8C
.thumb_set Sub_0802AF8C, 0x0802AF8C

/* Merged from w15 (engine_1a004) & w18 (engine_2704c) */
.global _call_via_r6
.thumb_set _call_via_r6, 0x080F8FCC
.global Sub_08019338
.thumb_set Sub_08019338, 0x08019338
.global Sub_0801D804
.thumb_set Sub_0801D804, 0x0801D804
.global Sub_0801D848
.thumb_set Sub_0801D848, 0x0801D848
.global Sub_0802B184
.thumb_set Sub_0802B184, 0x0802B184
.global Sub_0802B5C8
.thumb_set Sub_0802B5C8, 0x0802B5C8
.global Sub_0802B660
.thumb_set Sub_0802B660, 0x0802B660
.global Sub_0802B668
.thumb_set Sub_0802B668, 0x0802B668
.global Sub_0806F72C
.thumb_set Sub_0806F72C, 0x0806F72C
.global Sub_080AD5EC
.thumb_set Sub_080AD5EC, 0x080AD5EC
.global Sub_0802A568
.thumb_set Sub_0802A568, 0x0802A568
.global Sub_080561A4
.thumb_set Sub_080561A4, 0x080561A4
.global Sub_08056294
.thumb_set Sub_08056294, 0x08056294
.global Sub_080562A8
.thumb_set Sub_080562A8, 0x080562A8
.global Sub_0807DBF0
.thumb_set Sub_0807DBF0, 0x0807DBF0
.global Sub_080A2358
.thumb_set Sub_080A2358, 0x080A2358

/* Merged from w22b (0x0803C004..0x08042018) */
.global Sub_0807DA84
.thumb_set Sub_0807DA84, 0x0807DA84
.global Sub_0807DC90
.thumb_set Sub_0807DC90, 0x0807DC90
.global Sub_0807E5AC
.thumb_set Sub_0807E5AC, 0x0807E5AC
.global Sub_0807E608
.thumb_set Sub_0807E608, 0x0807E608
.global Sub_0807E9AC
.thumb_set Sub_0807E9AC, 0x0807E9AC
.global Sub_0807EAA0
.thumb_set Sub_0807EAA0, 0x0807EAA0
.global Sub_0807EADC
.thumb_set Sub_0807EADC, 0x0807EADC
.global Sub_080B29E8
.thumb_set Sub_080B29E8, 0x080B29E8
.global Sub_080B2AE0
.thumb_set Sub_080B2AE0, 0x080B2AE0
.global Sub_080B2B0C
.thumb_set Sub_080B2B0C, 0x080B2B0C
.global Sub_0802B5F8
.thumb_set Sub_0802B5F8, 0x0802B5F8
.global Sub_080561FC
.thumb_set Sub_080561FC, 0x080561FC
.global Sub_0807DA10
.thumb_set Sub_0807DA10, 0x0807DA10

/* Merged from w21b (0x08036008..0x0803C004) */
.global Sub_08035EE8
.thumb_set Sub_08035EE8, 0x08035EE8
.global Sub_080804A8
.thumb_set Sub_080804A8, 0x080804A8
.global Sub_0805DEA8
.thumb_set Sub_0805DEA8, 0x0805DEA8
.global Sub_0805DED8
.thumb_set Sub_0805DED8, 0x0805DED8
.global Sub_0805DF60
.thumb_set Sub_0805DF60, 0x0805DF60
.global Sub_0805E378
.thumb_set Sub_0805E378, 0x0805E378
.global Sub_0805E3CC
.thumb_set Sub_0805E3CC, 0x0805E3CC
.global Sub_08075C60
.thumb_set Sub_08075C60, 0x08075C60
.global Sub_0807F794
.thumb_set Sub_0807F794, 0x0807F794
.global Sub_08080674
.thumb_set Sub_08080674, 0x08080674
.global Sub_0808075C
.thumb_set Sub_0808075C, 0x0808075C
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
.global Sub_0806E954
.thumb_set Sub_0806E954, 0x0806E954
.global Sub_0806F298
.thumb_set Sub_0806F298, 0x0806F298
.global Sub_08073048
.thumb_set Sub_08073048, 0x08073048
.global Sub_08076360
.thumb_set Sub_08076360, 0x08076360
.global Sub_0807CD78
.thumb_set Sub_0807CD78, 0x0807CD78
.global Sub_0807D890
.thumb_set Sub_0807D890, 0x0807D890
.global Sub_08084868
.thumb_set Sub_08084868, 0x08084868
.global Sub_0808ADE8
.thumb_set Sub_0808ADE8, 0x0808ADE8
.global Sub_0808CB3C
.thumb_set Sub_0808CB3C, 0x0808CB3C
.global Sub_08093BA4
.thumb_set Sub_08093BA4, 0x08093BA4
.global Sub_08095ADC
.thumb_set Sub_08095ADC, 0x08095ADC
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
.global Sub_0807E694
.thumb_set Sub_0807E694, 0x0807E694
.global Sub_0802B6B4
.thumb_set Sub_0802B6B4, 0x0802B6B4
.global Sub_0806C470
.thumb_set Sub_0806C470, 0x0806C470
.global Sub_0806C4D4
.thumb_set Sub_0806C4D4, 0x0806C4D4
.global Sub_0806C550
.thumb_set Sub_0806C550, 0x0806C550
.global Sub_0806C5CC
.thumb_set Sub_0806C5CC, 0x0806C5CC
.global Sub_0806C61C
.thumb_set Sub_0806C61C, 0x0806C61C
.global Sub_08073F30
.thumb_set Sub_08073F30, 0x08073F30
.global Sub_0807CC74
.thumb_set Sub_0807CC74, 0x0807CC74

/* Merged from w25 (0x0804E038..0x08054070) */
.global Sub_08019BF8
.thumb_set Sub_08019BF8, 0x08019BF8
.global Sub_0802B6C0
.thumb_set Sub_0802B6C0, 0x0802B6C0
.global Sub_0804EE74
.thumb_set Sub_0804EE74, 0x0804EE74
.global Sub_08076338
.thumb_set Sub_08076338, 0x08076338

/* Merged from w26, w27, w28, w29 */
.global Sub_080622EC
.thumb_set Sub_080622EC, 0x080622EC
.global Sub_080624F4
.thumb_set Sub_080624F4, 0x080624F4
.global Sub_08062684
.thumb_set Sub_08062684, 0x08062684
.global Sub_08062700
.thumb_set Sub_08062700, 0x08062700
.global Sub_08062760
.thumb_set Sub_08062760, 0x08062760
.global Sub_080627A0
.thumb_set Sub_080627A0, 0x080627A0
.global Sub_080627BC
.thumb_set Sub_080627BC, 0x080627BC
.global Sub_080627D4
.thumb_set Sub_080627D4, 0x080627D4
.global Sub_08063B64
.thumb_set Sub_08063B64, 0x08063B64
.global Sub_08063C80
.thumb_set Sub_08063C80, 0x08063C80
.global Sub_08063C9C
.thumb_set Sub_08063C9C, 0x08063C9C
.global Sub_08063CE8
.thumb_set Sub_08063CE8, 0x08063CE8
.global Sub_0806F4D8
.thumb_set Sub_0806F4D8, 0x0806F4D8
.global Sub_08073284
.thumb_set Sub_08073284, 0x08073284
.global Sub_080AD21C
.thumb_set Sub_080AD21C, 0x080AD21C
.global Sub_080B1850
.thumb_set Sub_080B1850, 0x080B1850
.global Sub_080B1E40
.thumb_set Sub_080B1E40, 0x080B1E40
.global Sub_08079718
.thumb_set Sub_08079718, 0x08079718
.global Sub_0807BC68
.thumb_set Sub_0807BC68, 0x0807BC68
.global Sub_0807BEB0
.thumb_set Sub_0807BEB0, 0x0807BEB0
.global Sub_0807C898
.thumb_set Sub_0807C898, 0x0807C898
.global Sub_0807C9BC
.thumb_set Sub_0807C9BC, 0x0807C9BC
.global Sub_0807C9F4
.thumb_set Sub_0807C9F4, 0x0807C9F4
.global Sub_0807CA28
.thumb_set Sub_0807CA28, 0x0807CA28
.global Sub_0807CA50
.thumb_set Sub_0807CA50, 0x0807CA50
.global Sub_0807CA9C
.thumb_set Sub_0807CA9C, 0x0807CA9C
.global Sub_08097930
.thumb_set Sub_08097930, 0x08097930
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
.global Sub_080623A8
.thumb_set Sub_080623A8, 0x080623A8
.global Sub_08062450
.thumb_set Sub_08062450, 0x08062450
.global Sub_080624C4
.thumb_set Sub_080624C4, 0x080624C4
.global Sub_0806405C
.thumb_set Sub_0806405C, 0x0806405C
.global Sub_08064C14
.thumb_set Sub_08064C14, 0x08064C14
.global Sub_08064CA0
.thumb_set Sub_08064CA0, 0x08064CA0
.global Sub_08064D1C
.thumb_set Sub_08064D1C, 0x08064D1C
.global Sub_0806505C
.thumb_set Sub_0806505C, 0x0806505C
.global Sub_08066080
.thumb_set Sub_08066080, 0x08066080
.global Sub_0805D8A8
.thumb_set Sub_0805D8A8, 0x0805D8A8
.global Sub_080EDB80
.thumb_set Sub_080EDB80, 0x080EDB80
.global Sub_080EDBA8
.thumb_set Sub_080EDBA8, 0x080EDBA8

/* Merged from w29 */
.global Sub_0806D59C
.thumb_set Sub_0806D59C, 0x0806D59C
.global Sub_0806D5F8
.thumb_set Sub_0806D5F8, 0x0806D5F8
.global Sub_0806D8DC
.thumb_set Sub_0806D8DC, 0x0806D8DC
.global Sub_080BA958
.thumb_set Sub_080BA958, 0x080BA958
.global Sub_080BA9C0
.thumb_set Sub_080BA9C0, 0x080BA9C0
.global Sub_0802B0E8
.thumb_set Sub_0802B0E8, 0x0802B0E8
.global Sub_080B024C
.thumb_set Sub_080B024C, 0x080B024C
.global Sub_080623EC
.thumb_set Sub_080623EC, 0x080623EC
.global Sub_08062430
.thumb_set Sub_08062430, 0x08062430
.global Sub_08063D1C
.thumb_set Sub_08063D1C, 0x08063D1C
.global Sub_08063D80
.thumb_set Sub_08063D80, 0x08063D80
.global Sub_08063D9C
.thumb_set Sub_08063D9C, 0x08063D9C
.global Sub_08063DDC
.thumb_set Sub_08063DDC, 0x08063DDC
.global Sub_08063E10
.thumb_set Sub_08063E10, 0x08063E10
.global Sub_08063E38
.thumb_set Sub_08063E38, 0x08063E38
.global Sub_08063F74
.thumb_set Sub_08063F74, 0x08063F74
.global Sub_08063FBC
.thumb_set Sub_08063FBC, 0x08063FBC
.global Sub_08064020
.thumb_set Sub_08064020, 0x08064020
.global Sub_0806403C
.thumb_set Sub_0806403C, 0x0806403C
.global Sub_0806F520
.thumb_set Sub_0806F520, 0x0806F520
.global Sub_0806F568
.thumb_set Sub_0806F568, 0x0806F568
.global Sub_08073EB0
.thumb_set Sub_08073EB0, 0x08073EB0
.global Sub_0806C454
.thumb_set Sub_0806C454, 0x0806C454
.global Sub_0806C66C
.thumb_set Sub_0806C66C, 0x0806C66C
