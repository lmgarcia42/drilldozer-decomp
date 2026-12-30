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

/* map_layer */
.global Sub_0807E508
.thumb_set Sub_0807E508, 0x0807E508

.global Sub_08011728
.thumb_set Sub_08011728, 0x08011728

.global Sub_0800FC14
.thumb_set Sub_0800FC14, 0x0800FC14

.global Sub_0800CB9C
.thumb_set Sub_0800CB9C, 0x0800CB9C

.global Sub_0800B254
.thumb_set Sub_0800B254, 0x0800B254

.global Sub_0800B260
.thumb_set Sub_0800B260, 0x0800B260

.global Sub_080117D4
.thumb_set Sub_080117D4, 0x080117D4

.global Sub_080117E8
.thumb_set Sub_080117E8, 0x080117E8

.global Sub_0800E14C
.thumb_set Sub_0800E14C, 0x0800E14C

.global Sub_0800E17C
.thumb_set Sub_0800E17C, 0x0800E17C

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
