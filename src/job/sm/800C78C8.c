#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 func_800149F4(s32 arg0);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void func_800BE048(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);
void func_800D6E60(void);

/* The field name is the US offset. On JP, unk238 is at 0x228. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x228];
    /* 0x228 */ u8 unk238;
#else
    /* 0x000 */ u8 unk0[0x238];
    /* 0x238 */ u8 unk238;
#endif
} Unk84350;

extern s32 D_8010D384;
extern s16 D_8008A750[];
extern u8 D_800FCEA4;
extern void *D_8010DAF0;
extern u8 D_800FEAA8[];
extern void *D_80100358[];
extern u8 D_80100CDD;
extern u8 D_8010D35C;
extern Unk84350 D_80084350;
extern s16 D_80092270;
extern s32 D_8010D144;
extern s32 D_8010D140;
extern s32 D_8008A938;
extern s32 D_8008A778;

/* US 0x800C78C8 */
void func_800C78C8(void) {
    s32 t = D_8010D384;

    if (t < 0) {
        if (D_8008A750[3] != 0) {
            goto check;
        }
        D_8010D384 = t & 0x7FFFFFFF;
        if ((t & 0xF0) == 0) {
            if (D_800FCEA4 == 0) {
                D_8010DAF0 = D_800FEAA8;
            } else {
                D_8010DAF0 = D_80100358[func_800149F4(5)];
            }
            D_80100CDD = 0;
            D_8010D35C = 0;
        } else {
            D_8010D35C = 1;
        }
        if (D_80084350.unk238 & 1) {
            D_80084350.unk238 &= 0xFE;
        }
    }
check:
#ifndef VERSION_JP
    if (D_80100CDD != 0) {
#endif
        switch (D_8010D35C) {
        case 0:
            if (D_8008A750[3] != 0) {
                break;
            }
            if (D_8008A750[0] == 0) {
#ifdef VERSION_JP
                if (D_80100CDD != 0 && D_80092270 == 0 && D_8010D144 != 0) {
#else
                if (D_80092270 == 0 && D_8010D144 != 0) {
#endif
                    func_800D6E60();
                }
                if (D_8010D140 != 0 && (D_8008A938 & SM_PAD_CLOSE)) {
                    func_80014A68(0x10001, 0x20, 0x50000000, 0);
                    func_8001A840(1, 0, 0x10E, 0x1E);
                }
            } else if (D_8010D140 != 0) {
                func_800BE048(0, 0, 0, 1, 0, 0, 0);
                D_8008A778 = 0x10001;
            }
            break;
        case 1:
            if (D_8008A750[3] != 0) {
                break;
            }
            if (D_8008A750[0] == 0) {
                func_80014A68(0x10001, 0x20, 0x50000000, 0);
                func_8001A840(1, 0, 0x10E, 0x1E);
            } else {
                func_800BE048(0, 0, 0, 1, 0, 0, 0);
                D_8008A778 = 0x10001;
            }
            break;
        }
#ifndef VERSION_JP
    }
#endif
}
