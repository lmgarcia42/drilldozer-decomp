/* External Thumb ROM functions referenced by matched C modules.
 * Using .thumb_set ensures GNU ld emits direct Thumb BLs without ARM veneers. */
.global InputReplay_LoadStream
.thumb_set InputReplay_LoadStream, 0x080051C4
