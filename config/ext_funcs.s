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

.global Sub_080486D8
.thumb_set Sub_080486D8, 0x080486D8

.global Sub_080A234C
.thumb_set Sub_080A234C, 0x080A234C

.global Sub_08011934
.thumb_set Sub_08011934, 0x08011934

.global Sub_08011978
.thumb_set Sub_08011978, 0x08011978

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

.global Sub_08049680
.thumb_set Sub_08049680, 0x08049680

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

.global Sub_08011728
.thumb_set Sub_08011728, 0x08011728

.global Sub_0800B254
.thumb_set Sub_0800B254, 0x0800B254

.global Sub_0800B260
.thumb_set Sub_0800B260, 0x0800B260

.global Sub_080117D4
.thumb_set Sub_080117D4, 0x080117D4

.global Sub_080117E8
.thumb_set Sub_080117E8, 0x080117E8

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

.global Sub_080117BC
.thumb_set Sub_080117BC, 0x080117BC

.global Sub_08019078
.thumb_set Sub_08019078, 0x08019078

.global Sub_08019B54
.thumb_set Sub_08019B54, 0x08019B54


.global Sub_08038C9C
.thumb_set Sub_08038C9C, 0x08038C9C

.global Sub_08042C04
.thumb_set Sub_08042C04, 0x08042C04

.global Sub_08059DF8
.thumb_set Sub_08059DF8, 0x08059DF8

.global Sub_08062264
.thumb_set Sub_08062264, 0x08062264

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

.global Sub_08011FF0
.thumb_set Sub_08011FF0, 0x08011FF0

.global Sub_0800EBDC
.thumb_set Sub_0800EBDC, 0x0800EBDC

.global Sub_080118BC
.thumb_set Sub_080118BC, 0x080118BC

.global Sub_08011F70
.thumb_set Sub_08011F70, 0x08011F70

.global Sub_08011FD8
.thumb_set Sub_08011FD8, 0x08011FD8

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

.global Sub_08036778
.thumb_set Sub_08036778, 0x08036778

.global Sub_08036788
.thumb_set Sub_08036788, 0x08036788

.global Sub_08036860
.thumb_set Sub_08036860, 0x08036860

.global Sub_08038F38
.thumb_set Sub_08038F38, 0x08038F38

.global Sub_08039348
.thumb_set Sub_08039348, 0x08039348

.global Sub_080393B4
.thumb_set Sub_080393B4, 0x080393B4

.global Sub_08039724
.thumb_set Sub_08039724, 0x08039724

.global Sub_08039B40
.thumb_set Sub_08039B40, 0x08039B40

.global Sub_08039D30
.thumb_set Sub_08039D30, 0x08039D30

.global Sub_0803A208
.thumb_set Sub_0803A208, 0x0803A208

.global Sub_08048450
.thumb_set Sub_08048450, 0x08048450

.global Sub_08048AD8
.thumb_set Sub_08048AD8, 0x08048AD8

.global Sub_0804955C
.thumb_set Sub_0804955C, 0x0804955C

.global Sub_0804957C
.thumb_set Sub_0804957C, 0x0804957C

.global Sub_080495A4
.thumb_set Sub_080495A4, 0x080495A4

.global Sub_0804D450
.thumb_set Sub_0804D450, 0x0804D450

.global Sub_0805A330
.thumb_set Sub_0805A330, 0x0805A330

.global Sub_0805A368
.thumb_set Sub_0805A368, 0x0805A368

.global Sub_0805CE10
.thumb_set Sub_0805CE10, 0x0805CE10

.global Sub_0805D004
.thumb_set Sub_0805D004, 0x0805D004

.global Sub_08062094
.thumb_set Sub_08062094, 0x08062094

.global Sub_0806AC1C
.thumb_set Sub_0806AC1C, 0x0806AC1C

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

.global Sub_08011704
.thumb_set Sub_08011704, 0x08011704

.global Sub_08011720
.thumb_set Sub_08011720, 0x08011720

.global Sub_08011724
.thumb_set Sub_08011724, 0x08011724

.global Sub_080117FC
.thumb_set Sub_080117FC, 0x080117FC

.global Sub_08011890
.thumb_set Sub_08011890, 0x08011890

.global Sub_080118A8
.thumb_set Sub_080118A8, 0x080118A8

.global Sub_08011A1C
.thumb_set Sub_08011A1C, 0x08011A1C

.global Sub_08011A48
.thumb_set Sub_08011A48, 0x08011A48

.global Sub_08011AC4
.thumb_set Sub_08011AC4, 0x08011AC4

.global Sub_08011ACC
.thumb_set Sub_08011ACC, 0x08011ACC

.global Sub_08011B94
.thumb_set Sub_08011B94, 0x08011B94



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

.global Sub_080372E8
.thumb_set Sub_080372E8, 0x080372E8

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

.global Sub_08011834
.thumb_set Sub_08011834, 0x08011834

.global Sub_08011964
.thumb_set Sub_08011964, 0x08011964

.global Sub_080119D4
.thumb_set Sub_080119D4, 0x080119D4

.global Sub_080119D8
.thumb_set Sub_080119D8, 0x080119D8

.global Sub_080119F0
.thumb_set Sub_080119F0, 0x080119F0

.global Sub_08011A04
.thumb_set Sub_08011A04, 0x08011A04

.global Sub_08011A50
.thumb_set Sub_08011A50, 0x08011A50

.global Sub_08011B74
.thumb_set Sub_08011B74, 0x08011B74


.global Sub_080F2624
.thumb_set Sub_080F2624, 0x080F2624

.global Sub_080F2674
.thumb_set Sub_080F2674, 0x080F2674

.global Sub_08011E4C
.thumb_set Sub_08011E4C, 0x08011E4C

.global Sub_08011E90
.thumb_set Sub_08011E90, 0x08011E90

.global Sub_08011ED4
.thumb_set Sub_08011ED4, 0x08011ED4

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

.global Sub_0805A10C
.thumb_set Sub_0805A10C, 0x0805A10C

.global Sub_0805A324
.thumb_set Sub_0805A324, 0x0805A324

.global Sub_0801174C
.thumb_set Sub_0801174C, 0x0801174C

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



.global Sub_080481F0
.thumb_set Sub_080481F0, 0x080481F0

.global Sub_08048248
.thumb_set Sub_08048248, 0x08048248

.global Sub_08048278
.thumb_set Sub_08048278, 0x08048278

.global Sub_08048390
.thumb_set Sub_08048390, 0x08048390

.global Sub_08048684
.thumb_set Sub_08048684, 0x08048684

.global Sub_0804B118
.thumb_set Sub_0804B118, 0x0804B118

.global Sub_080673E0
.thumb_set Sub_080673E0, 0x080673E0

.global Sub_0806763C
.thumb_set Sub_0806763C, 0x0806763C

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

.global Sub_08011A20
.thumb_set Sub_08011A20, 0x08011A20

.global Sub_08011F10
.thumb_set Sub_08011F10, 0x08011F10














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

.global Sub_08011824
.thumb_set Sub_08011824, 0x08011824

.global Sub_08011840
.thumb_set Sub_08011840, 0x08011840

.global Sub_080118A4
.thumb_set Sub_080118A4, 0x080118A4

.global Sub_080118FC
.thumb_set Sub_080118FC, 0x080118FC

.global Sub_08011950
.thumb_set Sub_08011950, 0x08011950

.global Sub_080119C8
.thumb_set Sub_080119C8, 0x080119C8

.global Sub_08011A38
.thumb_set Sub_08011A38, 0x08011A38

.global Sub_08011A64
.thumb_set Sub_08011A64, 0x08011A64

.global Sub_08011A74
.thumb_set Sub_08011A74, 0x08011A74

.global Sub_08011A78
.thumb_set Sub_08011A78, 0x08011A78

.global Sub_08011A7C
.thumb_set Sub_08011A7C, 0x08011A7C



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

.global Sub_08011988
.thumb_set Sub_08011988, 0x08011988

.global Sub_08011998
.thumb_set Sub_08011998, 0x08011998

.global Sub_080119D0
.thumb_set Sub_080119D0, 0x080119D0

.global Sub_08011A6C
.thumb_set Sub_08011A6C, 0x08011A6C

.global Sub_08011B28
.thumb_set Sub_08011B28, 0x08011B28

.global Sub_08011B34
.thumb_set Sub_08011B34, 0x08011B34

.global Sub_08011B50
.thumb_set Sub_08011B50, 0x08011B50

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

.global Sub_080360A0
.thumb_set Sub_080360A0, 0x080360A0

.global Sub_080360A8
.thumb_set Sub_080360A8, 0x080360A8

.global Sub_0803611C
.thumb_set Sub_0803611C, 0x0803611C

.global Sub_08036234
.thumb_set Sub_08036234, 0x08036234

.global Sub_08036258
.thumb_set Sub_08036258, 0x08036258

.global Sub_080362B0
.thumb_set Sub_080362B0, 0x080362B0

.global Sub_08036308
.thumb_set Sub_08036308, 0x08036308

.global Sub_08036364
.thumb_set Sub_08036364, 0x08036364

.global Sub_08036414
.thumb_set Sub_08036414, 0x08036414

.global Sub_08036450
.thumb_set Sub_08036450, 0x08036450

.global Sub_0803649C
.thumb_set Sub_0803649C, 0x0803649C

.global Sub_080364EC
.thumb_set Sub_080364EC, 0x080364EC

.global Sub_08036520
.thumb_set Sub_08036520, 0x08036520

.global Sub_08036D44
.thumb_set Sub_08036D44, 0x08036D44

.global Sub_0803778C
.thumb_set Sub_0803778C, 0x0803778C

.global Sub_08037908
.thumb_set Sub_08037908, 0x08037908

.global Sub_08037D04
.thumb_set Sub_08037D04, 0x08037D04

.global Sub_080385B0
.thumb_set Sub_080385B0, 0x080385B0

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

.global Sub_08011D14
.thumb_set Sub_08011D14, 0x08011D14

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
.global Sub_08011A84
.thumb_set Sub_08011A84, 0x08011A84
.global Sub_08011CE4
.thumb_set Sub_08011CE4, 0x08011CE4
.global Sub_08011EB0
.thumb_set Sub_08011EB0, 0x08011EB0
.global Sub_08011F50
.thumb_set Sub_08011F50, 0x08011F50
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
.global Sub_0804A710
.thumb_set Sub_0804A710, 0x0804A710
.global Sub_0804A780
.thumb_set Sub_0804A780, 0x0804A780
.global Sub_0804A7D0
.thumb_set Sub_0804A7D0, 0x0804A7D0
.global Sub_0804A894
.thumb_set Sub_0804A894, 0x0804A894
.global Sub_0804A934
.thumb_set Sub_0804A934, 0x0804A934
.global Sub_0804A9F8
.thumb_set Sub_0804A9F8, 0x0804A9F8
.global Sub_0804AFE4
.thumb_set Sub_0804AFE4, 0x0804AFE4
.global Sub_0806F72C
.thumb_set Sub_0806F72C, 0x0806F72C
.global Sub_080AD5EC
.thumb_set Sub_080AD5EC, 0x080AD5EC
.global Sub_0802A568
.thumb_set Sub_0802A568, 0x0802A568
.global Sub_08044E08
.thumb_set Sub_08044E08, 0x08044E08
.global Sub_08044E30
.thumb_set Sub_08044E30, 0x08044E30
.global Sub_08044E64
.thumb_set Sub_08044E64, 0x08044E64
.global Sub_08044E70
.thumb_set Sub_08044E70, 0x08044E70
.global Sub_08044E8C
.thumb_set Sub_08044E8C, 0x08044E8C
.global Sub_08044FBC
.thumb_set Sub_08044FBC, 0x08044FBC
.global Sub_08044FD8
.thumb_set Sub_08044FD8, 0x08044FD8
.global Sub_08045014
.thumb_set Sub_08045014, 0x08045014
.global Sub_0804503C
.thumb_set Sub_0804503C, 0x0804503C
.global Sub_080450C0
.thumb_set Sub_080450C0, 0x080450C0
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
.global Sub_0804CEDC
.thumb_set Sub_0804CEDC, 0x0804CEDC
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
.global Sub_08011894
.thumb_set Sub_08011894, 0x08011894
.global Sub_0802B5F8
.thumb_set Sub_0802B5F8, 0x0802B5F8
.global Sub_080420E0
.thumb_set Sub_080420E0, 0x080420E0
.global Sub_08042134
.thumb_set Sub_08042134, 0x08042134
.global Sub_080422A8
.thumb_set Sub_080422A8, 0x080422A8
.global Sub_080422D8
.thumb_set Sub_080422D8, 0x080422D8
.global Sub_08042304
.thumb_set Sub_08042304, 0x08042304
.global Sub_08048A94
.thumb_set Sub_08048A94, 0x08048A94
.global Sub_080561FC
.thumb_set Sub_080561FC, 0x080561FC
.global Sub_0807DA10
.thumb_set Sub_0807DA10, 0x0807DA10
