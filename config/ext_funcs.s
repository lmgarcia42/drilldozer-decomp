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

.global Sub_0800B234
.thumb_set Sub_0800B234, 0x0800B234

.global Sub_0800B554
.thumb_set Sub_0800B554, 0x0800B554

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

.global Sub_0800C150
.thumb_set Sub_0800C150, 0x0800C150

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
