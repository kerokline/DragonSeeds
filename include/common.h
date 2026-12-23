#ifndef COMMON_H
#define COMMON_H

/* Fixed-width types (docs/PLAN.md, section 4). */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

/* INCLUDE_ASM puts the retail asm of a function into a C file. It is for the
   PS1 build and its tools only, so a host build does not get the header. The
   guard is here, and not in include_asm.h, because splat writes that file
   again at each split. */
#if defined(PSX) || defined(M2CTX) || defined(PERMUTER)
#include "include_asm.h"
#endif

#endif
