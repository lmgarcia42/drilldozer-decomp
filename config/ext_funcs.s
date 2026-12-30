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

.global m4aSoundInit
.thumb_set m4aSoundInit, 0x080F6F04

.global InputReplay_LoadStream
.thumb_set InputReplay_LoadStream, 0x080051C4

.global Input_GetKeyState
.thumb_set Input_GetKeyState, 0x08002DD0

.global Heap_Init
.thumb_set Heap_Init, 0x080016B0

.global Gfx_InitBgSystem
.thumb_set Gfx_InitBgSystem, 0x08001800

.global Sub_08015A08
.thumb_set Sub_08015A08, 0x08015A08

.global Sub_0802BEAC
.thumb_set Sub_0802BEAC, 0x0802BEAC

.global Sub_080DC50C
.thumb_set Sub_080DC50C, 0x080DC50C

.global Sub_080F57F4
.thumb_set Sub_080F57F4, 0x080F57F4

.global Sub_080C2B94
.thumb_set Sub_080C2B94, 0x080C2B94

.global GbpRumble_InitA
.thumb_set GbpRumble_InitA, 0x080C2CCC

.global GbpRumble_InitB
.thumb_set GbpRumble_InitB, 0x080C2CD8

.global GbpRumble_SerialIsr
.thumb_set GbpRumble_SerialIsr, 0x080C2D8C

.global GbpRumble_Timer3Isr
.thumb_set GbpRumble_Timer3Isr, 0x080C31C0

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

.global GbpRumble_GetStatus
.thumb_set GbpRumble_GetStatus, 0x080C2D80

.global SoftReset
.thumb_set SoftReset, 0x080F871C

.global BgAffineSet
.thumb_set BgAffineSet, 0x080F86F4

.global m4aSoundVSync
.thumb_set m4aSoundVSync, 0x080F68A4

.global m4aSoundMain
.thumb_set m4aSoundMain, 0x080F6FB8

.global Dma_ProcessRequests
.thumb_set Dma_ProcessRequests, 0x080010F8

.global Dma_RequestCopy
.thumb_set Dma_RequestCopy, 0x08001370

.global __udivsi3
.thumb_set __udivsi3, 0x080F91FC

.global __umodsi3
.thumb_set __umodsi3, 0x080F9274

.global Sub_08002AB8
.thumb_set Sub_08002AB8, 0x08002AB8

.global Sub_080065D0
.thumb_set Sub_080065D0, 0x080065D0

.global Sub_080066B8
.thumb_set Sub_080066B8, 0x080066B8

.global Sub_08006724
.thumb_set Sub_08006724, 0x08006724

.global Sub_0800686C
.thumb_set Sub_0800686C, 0x0800686C
