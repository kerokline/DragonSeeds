#ifndef LAYOUT_H
#define LAYOUT_H
/*
 * Compile-time checks of a struct layout (docs/PLAN.md, section 4).
 *
 *   LAYOUT_SIZE(type, size)              the size, on PS1 and on a 64-bit host
 *   LAYOUT_OFFSET(type, member, offset)  a member offset, on both
 *   LAYOUT_SIZE_PS1(type, size)          the size on PS1 only
 *
 * Use LAYOUT_SIZE_PS1 for a type with a pointer in it: a pointer is larger on
 * a 64-bit host. A type that the game reads as raw bytes from the disc or
 * from hardware must not need it.
 *
 * Each check declares one array and uses no memory. If a check is not true,
 * the array has a negative size and the compiler stops.
 */
#ifdef GENDATA_SCAN
/* tools/native/gendata.py reads the types itself. */
#define LAYOUT_SIZE(type, size)
#define LAYOUT_OFFSET(type, member, offset)
#define LAYOUT_SIZE_PS1(type, size)
#else
extern char layout_check[1];

#ifdef PSX
/* The PS1 compilers have no offsetof of their own. */
#define LAYOUT_OFFSET_OF(type, member) ((char *)&((type *)0)->member - (char *)0)
#define LAYOUT_SIZE_PS1(type, size) LAYOUT_SIZE(type, size)
#else
#define LAYOUT_OFFSET_OF(type, member) __builtin_offsetof(type, member)
#define LAYOUT_SIZE_PS1(type, size) extern char layout_check[1]
#endif

#define LAYOUT_SIZE(type, size) \
    extern char layout_check[(sizeof(type) == (size)) ? 1 : -1]
#define LAYOUT_OFFSET(type, member, offset) \
    extern char layout_check[(LAYOUT_OFFSET_OF(type, member) == (offset)) ? 1 : -1]
#endif

#endif
