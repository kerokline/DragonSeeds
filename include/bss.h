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
 *   u8 gUnused_80060328_jp[0x20] BSS8;  the same on JP, with the JP address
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
 *
 * The JP exe has game and library objects in one block, so bss_jp.c also has
 * marks for the BSS of the PsyQ library. They define nothing on a host:
 *
 *   LIB_BSS8(D_80064EC0, 0x18);  the library bytes between two game objects.
 *                               LIB_BSS is the same, not at a multiple of 8.
 *   LIB_LABEL(D_80064EC4, D_80064EC0, 0x4);  one more label of the library, at
 *                               that offset. An array in C is always at 4n, so
 *                               C cannot define each label as an object.
 *
 * psyq.h declares some of these labels with their C type. So the C name of a
 * block is lib_ and the label, and only the assembly has the name of the label.
 */
#if defined(GENDATA_SCAN)
/* tools/native/gendata.py reads this mark. */
#define BSS = GENDATA_BSS
#define BSS8 = GENDATA_BSS
#define LIB_BSS(name, size) struct LibBssPs1Only
#define LIB_BSS8(name, size) struct LibBssPs1Only
#define LIB_LABEL(name, base, offset) struct LibBssPs1Only
#elif defined(PSX)
#define BSS __attribute__((section(".bss")))
#define BSS8 __attribute__((section(".bss"), aligned(8)))
#define LIB_BSS(name, size) u8 lib_##name[size] __asm__(#name) BSS
#define LIB_BSS8(name, size) u8 lib_##name[size] __asm__(#name) BSS8
#define LIB_LABEL(name, base, offset) \
    __asm__(".globl " #name "\n" #name " = " #base " + (" #offset ")")
#else
#define BSS
#define BSS8
#define LIB_BSS(name, size) struct LibBssPs1Only
#define LIB_BSS8(name, size) struct LibBssPs1Only
#define LIB_LABEL(name, base, offset) struct LibBssPs1Only
#endif

#endif
