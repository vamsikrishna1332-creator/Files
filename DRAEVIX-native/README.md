# DRAEVIX 3.0 — GENESIS (Native Kernel)
This is an experimental, **bare-metal** x86 operating system prototype, not a Python app, Linux shell, or Openbox theme.

**Implemented:** handwritten 512-byte BIOS loader; real-mode VESA selection; switch to 32-bit protected mode; freestanding C kernel; 1024x768x32 framebuffer drawing; purple orbital wallpaper; desktop icons, dock, and F1 terminal / F2 About / F3 Files panels; PS/2 keyboard polling.

**Not yet implemented:** real filesystem, mouse, interactive clickable icons, USB, real application loader, modern GPU drivers, multitasking, memory management, network or storage. Artwork approximates the target Deepin-like screenshot but does not reproduce it exactly.

## Build / test (QEMU, not real hardware)

Requirements: clang, ld.lld, objcopy, Python 3, make, qemu-system-i386.

On Linux:
\`\`\`sh
cd DRAEVIX-native
make CC=clang LD=ld.lld AS=clang
make run
\`\`\`

On Windows CMD with LLVM/binutils/Make/QEMU installed:
\`\`\`cmd
make CC=clang LD=ld.lld AS=clang
qemu-system-i386 -drive file=build\draevix.img,format=raw,if=ide -m 128M -vga std
\`\`\`

**Controls:** F1 terminal; F2 About; F3 Files placeholder; Esc closes panels. A successful build alone doesn't guarantee a successful QEMU boot; boot testing is still pending.

**Safety:** Boot only in QEMU. Never write this prototype to your everyday drive.

## Layout

- src/boot.S — BIOS bootloader
- src/kernel.c — C kernel and desktop
- tools/image.py — raw image packer
- Makefile — build and run targets

## Next milestones

Interrupt-driven PS/2 mouse/keyboard; safer memory initialization; real filesystem; scheduler; executable loader; compositor and clickable UI; actual graphical apps; drivers.
