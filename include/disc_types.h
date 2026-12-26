#ifndef DISC_TYPES_H
#define DISC_TYPES_H
/*
 * Marks for the declarations of disc-data objects (docs/native-data.md).
 * No mark changes the code or the bytes of the PS1 build.
 *
 *   DISC_CONST u8 gTable[12]        `const` on PS1, so the object goes to
 *   s16 *DISC_CONST gLines[4]       .rodata. Nothing on a host, so a loader
 *                                   can fill it. Do not write a bare `const`
 *                                   on an object that has DISC_INIT.
 *
 *   DISC_RODATA u16 gTops[4]        The object goes to .rodata on PS1, but the
 *                                   type is not `const`. The compiler can move
 *                                   a load of a `const` object across a store,
 *                                   and some retail code does not do that.
 *
 *   Glyph gText[293]                An array of glyph codes. The JSON file has
 *   GlyphS gLine[72]                it as decoded text. Glyph is a u16, and
 *                                   GlyphS is an s16: keep the sign that the
 *                                   matching C has.
 *
 *   u8 *PS1_FIXED gBuffers[4]       A pointer that holds a fixed PS1 address
 *                                   and not the address of an object. Its
 *                                   values become PS1_ADDR() (ps1_addr.h).
 *
 *   void Dm_Run(void) IN_IMAGE(dm)  This function or object is in another
 *                                   image than the file that declares it:
 *                                   exe, cm, dm, o1, sm, tm, vm or vs. An exe
 *                                   file must say it, because all overlays
 *                                   load at one address.
 *
 * Include common.h first.
 */
#if defined(GENDATA_SCAN)
/* tools/native/gendata.py reads these marks. */
#define DISC_CONST gendata_const
#define DISC_RODATA gendata_const
#define PS1_FIXED gendata_fixed
#define IN_IMAGE(image) gendata_image(#image)
#else
#ifdef PSX
#define DISC_CONST const
#define DISC_RODATA __attribute__((section(".rodata")))
#else
#define DISC_CONST
#define DISC_RODATA
#endif
#define PS1_FIXED
#define IN_IMAGE(image)
#endif

typedef u16 Glyph;
typedef s16 GlyphS;

#endif
