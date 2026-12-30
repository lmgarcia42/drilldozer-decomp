#ifndef GUARD_GLOBAL_H
#define GUARD_GLOBAL_H

typedef unsigned char       u8;
typedef unsigned short int  u16;
typedef unsigned int        u32;
typedef unsigned long long  u64;
typedef signed char         s8;
typedef signed short int    s16;
typedef signed int          s32;
typedef signed long long    s64;

typedef volatile u8   vu8;
typedef volatile u16  vu16;
typedef volatile u32  vu32;
typedef volatile s8   vs8;
typedef volatile s16  vs16;
typedef volatile s32  vs32;

typedef u8  bool8;
typedef u16 bool16;
typedef u32 bool32;

#ifndef TRUE
#define TRUE  1
#define FALSE 0
#endif

#ifndef NULL
#define NULL ((void *)0)
#endif

#define ARRAY_COUNT(array) (sizeof(array) / sizeof((array)[0]))

// GBA Memory Map Constants
#define EWRAM_START 0x02000000
#define IWRAM_START 0x03000000
#define REG_BASE    0x04000000
#define PLTT        0x05000000
#define VRAM        0x06000000
#define OAM         0x07000000
#define ROM_START   0x08000000
#define SRAM_START  0x0E000000

// Cartridge GPIO registers (used by Drill Dozer's rumble motor!)
#define GPIO_PORT_DATA      (*(vu16 *)0x080000C4)
#define GPIO_PORT_DIRECTION (*(vu16 *)0x080000C6)
#define GPIO_PORT_CONTROL   (*(vu16 *)0x080000C8)

// Key GBA I/O Registers
#define REG_DISPCNT  (*(vu16 *)(REG_BASE + 0x000))
#define REG_DISPSTAT (*(vu16 *)(REG_BASE + 0x004))
#define REG_VCOUNT   (*(vu16 *)(REG_BASE + 0x006))
#define REG_KEYINPUT (*(vu16 *)(REG_BASE + 0x130))
#define REG_IE       (*(vu16 *)(REG_BASE + 0x200))
#define REG_IF       (*(vu16 *)(REG_BASE + 0x202))
#define REG_WAITCNT  (*(vu16 *)(REG_BASE + 0x204))
#define REG_IME      (*(vu16 *)(REG_BASE + 0x208))

#endif // GUARD_GLOBAL_H
