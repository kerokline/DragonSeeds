#ifndef BSS_H
#define BSS_H
/*
 * Marks for the definitions of the game BSS (docs/native-data.md, "The BSS of
 * the exe"). Only the BSS files (src/main/bss*.c) use them.
 *
 *   s32 gFrameCount BSS;        an object of less than 8 bytes
 *   GsOT gOt0[2] BSS8;          an object of 8 bytes or more
 *   u8 gUnused_8008BAC0[8] BSS8;  bytes that no C uses. The name has the US
 *                               address. A native program does not need it.
 *
 * The retail linker put each object of 8 bytes or more at a multiple of 8.
 * BSS8 does the same. A mark has no effect on a host.
 *
 * GCC 2.8.0 has two traps here:
 *
 * - It writes .comm for an object with no value, and .comm does not hold the
 *   section or the alignment. So the Makefile gives -fno-common to these files.
 * - It writes the objects in the order of their first declaration, not of their
 *   definition. So a BSS file includes exe_types.h first and exe.h last. The
 *   compiler still compares each definition with its declaration in exe.h.
 */
#ifdef PSX
#define BSS __attribute__((section(".bss")))
#define BSS8 __attribute__((section(".bss"), aligned(8)))
#else
#define BSS
#define BSS8
#endif

#endif
