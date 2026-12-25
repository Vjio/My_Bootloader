// looking on os dev wiki, you can see which parts of the mem are occupied by the bios
// and which are free to be used
#pragma once

// 0x00000000 - 0x000003FF - interrupt vector table
// 0x00000400 - 0x000004FF - BIOS data area

// 0x00000500 - 0x0009FC00 - free real mode memory, up to the bootloader to use
#define STAGE_2_START       0x00000500

// 0x00020000 - 0x00030000 - FAT driver
#define MEMORY_FAT_ADDR     ((void*)0x20000)
#define MEMORY_FAT_SIZE     0x00010000

// 0x00030000 - 0x00040000 - Kernel binary buffer
#define MEMORY_LOAD_KERNEL  ((void*)0x30000)
#define MEMORY_LOAD_SIZE    0x00010000

// 0x0009FC00 - 0x0009FFFF - Extended BIOS data area
// 0x000A0000 - 0x000BFFFF - Video Memory
// 0x000C0000 - 0x000C7FFF - Video BIOS
// 0x000C0000 - 0X000EFFFF - Memory mapped I/O
// 0x000F0000 - 0x000FFFFF - BIOS

// kernel and user memory
#define MEMORY_KERNEL_ADDR  ((void*)0x100000)
