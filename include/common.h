#ifndef COMMON_H
#define COMMON_H

/* Fixed-width types (docs/PLAN.md, section 4). */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

/* An integer with the size of a pointer: 32 bits on PS1, and the size of a
   host pointer on a host. It is only for a function that matches with no
   pointer form, because the compiler puts a pointer first in a sum
   (docs/refactor-targets.md, "Pointers as integers"). All other game code
   keeps a pointer as a pointer (docs/PLAN.md, section 4). */
#if defined(PSX) || defined(M2CTX) || defined(PERMUTER)
typedef s32 sptr;
#else
typedef __INTPTR_TYPE__ sptr;
#endif

/* INCLUDE_ASM puts the retail asm of a function into a C file. It is for the
   PS1 build and its tools only, so a host build does not get the header. The
   guard is here, and not in include_asm.h, because splat writes that file
   again at each split. */
#if defined(PSX) || defined(M2CTX) || defined(PERMUTER)
#include "include_asm.h"
#endif

#endif
