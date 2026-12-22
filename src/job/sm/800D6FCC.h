#ifndef SM_800D6FCC_H
#define SM_800D6FCC_H

#include "sm.h"

/*
 * US 0x800D6FCC. The game also inlines this function: Shop_DrawButtonHelp has a
 * copy of its body. So both C files include this definition. 800D6FCC.c
 * makes the global function, and the other files get a static inline copy.
 */
#ifndef SM_800D6FCC_LINKAGE
#define SM_800D6FCC_LINKAGE static inline
#endif

SM_800D6FCC_LINKAGE void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3,
                                       u8 arg4, s16 arg5, s16 arg6) {
    arg0->unk0 = arg1;
    arg0->unkC = arg2;
    arg0->unkE = arg3;
    arg0->unkF = arg4;
    arg0->unk10 = arg5;
    arg0->unk12 = arg6;
    arg0->unk14 = arg0->unk15 = arg0->unk16 = 0x80;
    arg0->unk18 = arg0->unk1A = 0;
    arg0->unk1C = arg0->unk1E = 0x1000;
    arg0->unk20 = 0;
}

#endif
