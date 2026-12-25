# My_Bootloader

A two-stage x86 bootloader written in x86 assembly and C, targeting a 1.44MB floppy image.
Built as a learning project to understand the PC boot process from the ground up.

![Hello Kernel](./hello_kernel.png)

## Structure

```
src/
  bootloader/
    stage1/
    stage2/
  kernel/
```

## How it works - overview

**Stage 1** is constrained to a 512 byte sector. Because of this size contriction, stage 1 can only afford to set up critical components (like the memory segments). Most of stage 1 is spent searching the disk for stage 2's binary, so that it can jump to it.

**Stage 2** does the heavy lifting. It switches to protected mode, sets up the GDT, switches to protected 32 bit mode and finally searches and jumps into the kernel itself.

The **Kernel** is a dummy that only exists to prove that the bootloader works. It serves no other purpose currently.

## How it works - in depth

**Stage 1** does the following things, in this order:
1. Sets up the segments' registers
2. Sets up the stack pointer (undes the IP so that the stack doesn't overwrite the bootloader)
3. Canonicalizes CS (Code Segment) and IP (Instruction Pointer) (ensures that the bootloaders starts at a known address)
4. Reads drive geometry, using BIOS' INT 13h
5. Searches the disk for stage 2 and jumps into it. If the same sector read fails 3 times in a row, the bootloader will display an error message and reboot on the next keypress

**Stage 2** does the following things, in this order:
1. Sets up its stack
2. Enables the A20 line
3. Loads the GDT (with entries for both 32 bit and 16bit protected mode)
4. Switches (far jump) to 32bit protected mode
5. Zeros BSS and calls into C
6. Finds the kernel binary and writes it to the kernel's expected start address (0x00100000)
7. Executes the kernel

Stage 2 also implements real mode to protected mode switching to allow BIOS calls from 32-bit C code (disk reads).

## Build

Requires an `i686-elf` cross-compiler (binutils + GCC). You can build it by following the
[OSDev GCC Cross-Compiler guide](https://wiki.osdev.org/GCC_Cross-Compiler) or by running

```bash
make toolchain
```

After you have your cross-compiler, you can compile and run the bootloader:

```bash
make
run.sh
```

## What I learned

- Bootloaders and why they are split into 2 stages
- x86 segmentation, GDT descriptor tables
- BIOS interrups and disk I/O
- How to build a freestanding C environment with a custom linker script and cross-compiler
- FAT12 filesystem layout

## References and credits

Built following nanobyte_dev's ["Building an OS"](https://www.youtube.com/@nanobyte-dev) YouTube series.
Several implementation details and code excerpts adapted from
[OSDev Wiki](https://wiki.osdev.org) tutorials. The intel manual for 64 and IA-32 Architectures
was also very useful.

Big thanks to nanobyte and the os dev community!

## Next

This project is complete as a standalone bootloader. I initially wanted to build an entire hobby OS
from the ground up, Bootloader included, but this project has shown me has intricate a bootloader can get.
Thus, the next project will be a separate kernel booted via Limine. Check the kernel out [here](https://github.com/Vjio/My_Kernel).
