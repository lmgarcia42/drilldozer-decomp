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

.global Sub_08015A08
.thumb_set Sub_08015A08, 0x08015A08

.global Sub_0802BEAC
.thumb_set Sub_0802BEAC, 0x0802BEAC

.global Sub_080DC50C
.thumb_set Sub_080DC50C, 0x080DC50C

.global Sub_080F57F4
.thumb_set Sub_080F57F4, 0x080F57F4

.global Sub_0802C7E8
.thumb_set Sub_0802C7E8, 0x0802C7E8

.global Sub_080F86A4
.thumb_set Sub_080F86A4, 0x080F86A4

.global Sub_080324A4
.thumb_set Sub_080324A4, 0x080324A4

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

.global Player_GetDrillGear
.thumb_set Player_GetDrillGear, 0x080177F0

.global Sub_080305D0
.thumb_set Sub_080305D0, 0x080305D0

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

.global Sub_08012810
.thumb_set Sub_08012810, 0x08012810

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

.global Sub_0800FC14
.thumb_set Sub_0800FC14, 0x0800FC14

.global Sub_0800B254
.thumb_set Sub_0800B254, 0x0800B254

.global Sub_0800B260
.thumb_set Sub_0800B260, 0x0800B260

.global Sub_080117D4
.thumb_set Sub_080117D4, 0x080117D4

.global Sub_080117E8
.thumb_set Sub_080117E8, 0x080117E8

.global Sub_08010B58
.thumb_set Sub_08010B58, 0x08010B58

.global Sub_08012BAC
.thumb_set Sub_08012BAC, 0x08012BAC

.global Sub_08015D54
.thumb_set Sub_08015D54, 0x08015D54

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

.global Sub_0800F684
.thumb_set Sub_0800F684, 0x0800F684

.global Sub_0800F77C
.thumb_set Sub_0800F77C, 0x0800F77C

.global Sub_0800FBA0
.thumb_set Sub_0800FBA0, 0x0800FBA0

.global Sub_080117BC
.thumb_set Sub_080117BC, 0x080117BC

.global Sub_0801291C
.thumb_set Sub_0801291C, 0x0801291C

.global Sub_08012B10
.thumb_set Sub_08012B10, 0x08012B10

.global Sub_08012B84
.thumb_set Sub_08012B84, 0x08012B84

.global Sub_08015B30
.thumb_set Sub_08015B30, 0x08015B30

.global Sub_08015D14
.thumb_set Sub_08015D14, 0x08015D14

.global Sub_08015EDC
.thumb_set Sub_08015EDC, 0x08015EDC

.global Sub_08015F84
.thumb_set Sub_08015F84, 0x08015F84

.global Sub_08015F94
.thumb_set Sub_08015F94, 0x08015F94

.global Sub_08019078
.thumb_set Sub_08019078, 0x08019078

.global Sub_08019B54
.thumb_set Sub_08019B54, 0x08019B54

.global Sub_0801AEA8
.thumb_set Sub_0801AEA8, 0x0801AEA8

.global Sub_08020ECC
.thumb_set Sub_08020ECC, 0x08020ECC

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

.global Sub_0800E9AC
.thumb_set Sub_0800E9AC, 0x0800E9AC

.global Sub_08011FF0
.thumb_set Sub_08011FF0, 0x08011FF0

.global Sub_080120A8
.thumb_set Sub_080120A8, 0x080120A8

.global Sub_08012D40
.thumb_set Sub_08012D40, 0x08012D40

.global Sub_08016484
.thumb_set Sub_08016484, 0x08016484

.global Sub_080164EC
.thumb_set Sub_080164EC, 0x080164EC

.global Sub_0800E508
.thumb_set Sub_0800E508, 0x0800E508

.global Sub_0800E81C
.thumb_set Sub_0800E81C, 0x0800E81C

.global Sub_0800E9E8
.thumb_set Sub_0800E9E8, 0x0800E9E8

.global Sub_0800EB70
.thumb_set Sub_0800EB70, 0x0800EB70

.global Sub_0800EBDC
.thumb_set Sub_0800EBDC, 0x0800EBDC

.global Sub_0800ECE8
.thumb_set Sub_0800ECE8, 0x0800ECE8

.global Sub_0800F96C
.thumb_set Sub_0800F96C, 0x0800F96C

.global Sub_0800FE4C
.thumb_set Sub_0800FE4C, 0x0800FE4C

.global Sub_0800FEEC
.thumb_set Sub_0800FEEC, 0x0800FEEC

.global Sub_08010A64
.thumb_set Sub_08010A64, 0x08010A64

.global Sub_08010C00
.thumb_set Sub_08010C00, 0x08010C00

.global Sub_08010CA4
.thumb_set Sub_08010CA4, 0x08010CA4

.global Sub_08010FD0
.thumb_set Sub_08010FD0, 0x08010FD0

.global Sub_08011004
.thumb_set Sub_08011004, 0x08011004

.global Sub_080118BC
.thumb_set Sub_080118BC, 0x080118BC

.global Sub_08011F70
.thumb_set Sub_08011F70, 0x08011F70

.global Sub_08011FD8
.thumb_set Sub_08011FD8, 0x08011FD8

.global Sub_08012058
.thumb_set Sub_08012058, 0x08012058

.global Sub_08012194
.thumb_set Sub_08012194, 0x08012194

.global Sub_080125FC
.thumb_set Sub_080125FC, 0x080125FC

.global Sub_080175A8
.thumb_set Sub_080175A8, 0x080175A8

.global Sub_080175B8
.thumb_set Sub_080175B8, 0x080175B8

.global Sub_08017604
.thumb_set Sub_08017604, 0x08017604

.global Sub_08017780
.thumb_set Sub_08017780, 0x08017780

.global Sub_08017C24
.thumb_set Sub_08017C24, 0x08017C24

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

.global Sub_0801ADF0
.thumb_set Sub_0801ADF0, 0x0801ADF0

.global Sub_0801AE20
.thumb_set Sub_0801AE20, 0x0801AE20

.global Sub_0801B0C8
.thumb_set Sub_0801B0C8, 0x0801B0C8

.global Sub_0801B1C4
.thumb_set Sub_0801B1C4, 0x0801B1C4

.global Sub_0801B680
.thumb_set Sub_0801B680, 0x0801B680

.global Sub_0801B6A8
.thumb_set Sub_0801B6A8, 0x0801B6A8

.global Sub_0801B6D4
.thumb_set Sub_0801B6D4, 0x0801B6D4

.global Sub_0801B700
.thumb_set Sub_0801B700, 0x0801B700

.global Sub_0801BC0C
.thumb_set Sub_0801BC0C, 0x0801BC0C

.global Sub_0801C158
.thumb_set Sub_0801C158, 0x0801C158

.global Sub_0801C164
.thumb_set Sub_0801C164, 0x0801C164

.global Sub_0801D174
.thumb_set Sub_0801D174, 0x0801D174

.global Sub_0801D24C
.thumb_set Sub_0801D24C, 0x0801D24C

.global Sub_08020814
.thumb_set Sub_08020814, 0x08020814

.global Sub_0802140C
.thumb_set Sub_0802140C, 0x0802140C

.global Sub_08021B98
.thumb_set Sub_08021B98, 0x08021B98

.global Sub_08029C2C
.thumb_set Sub_08029C2C, 0x08029C2C

.global Sub_08029DF4
.thumb_set Sub_08029DF4, 0x08029DF4

.global Sub_08029E54
.thumb_set Sub_08029E54, 0x08029E54

.global Sub_0802A180
.thumb_set Sub_0802A180, 0x0802A180

.global Sub_0802B924
.thumb_set Sub_0802B924, 0x0802B924

.global Sub_0802BE14
.thumb_set Sub_0802BE14, 0x0802BE14

.global Sub_0802BEA0
.thumb_set Sub_0802BEA0, 0x0802BEA0

.global Sub_0802C128
.thumb_set Sub_0802C128, 0x0802C128

.global Sub_0802F8E4
.thumb_set Sub_0802F8E4, 0x0802F8E4

.global Sub_0802FF64
.thumb_set Sub_0802FF64, 0x0802FF64

.global Sub_080304C8
.thumb_set Sub_080304C8, 0x080304C8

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

.global Sub_0802C04C
.thumb_set Sub_0802C04C, 0x0802C04C

.global Sub_0802C16C
.thumb_set Sub_0802C16C, 0x0802C16C

.global Sub_08076330
.thumb_set Sub_08076330, 0x08076330

.global Sub_0808D2BC
.thumb_set Sub_0808D2BC, 0x0808D2BC
