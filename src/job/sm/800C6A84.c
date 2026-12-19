#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 func_800149F4(s32 arg0);
void func_8001A6DC(s32 arg0);
void func_8001AD7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80035E30(Unk24 *arg0, void *arg1, s32 arg2);
void func_800D6E60(void);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);
s16 func_800D7080(s32 arg0, s32 arg1);

typedef struct {
/* VERSION_JP: the fields from unk224 on are at 0x10 less, and from
 * unk344 on at 0x20 less. */
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x214];
#else
    /* 0x000 */ u8 unk0[0x224];
#endif
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0x10];
    /* 0x238 */ u8 unk238;
    /* 0x239 */ u8 unk239[0xE7];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 unk321[2];
    /* 0x323 */ u8 unk323;
#ifdef VERSION_JP
    /* 0x324 */ u8 unk324[0x10];
#else
    /* 0x324 */ u8 unk324[0x20];
#endif
    /* 0x344 */ u8 unk344[6];
    /* 0x34A */ u8 unk34A;
    /* 0x34B */ u8 unk34B;
    /* 0x34C */ u8 unk34C[0x32];
    /* 0x37E */ u8 unk37E;
    /* 0x37F */ u8 unk37F[0x10];
    /* 0x38F */ u8 unk38F;
    /* 0x390 */ u8 unk390[5];
    /* 0x395 */ u8 unk395;
#ifdef VERSION_JP
    /* 0x396 */ u8 unk396[0x7A2];
#else
    /* 0x396 */ u8 unk396[0x8B2];
#endif
    /* 0xC48 */ u16 unkC48;
} Unk84350;

extern Unk84350 D_80084350;
extern u8 D_80084588;
extern s16 D_8008A750[];
extern u8 D_8008A7D8[][20];
extern s32 D_8008A938;
extern Unk24 D_80092170[];
extern s16 D_80092270;
extern s16 D_800972FC;
extern u8 D_800FCFC4[];
extern void *D_800FD8D8[];
extern void *D_800FDD84[];
extern void *D_800FDE38[];
extern u8 D_800FDE48[];
extern u8 D_800FDEE0[];
extern void *D_800FE18C[];
extern u8 D_80100BD0;
extern u8 D_80100CDD;
#ifdef VERSION_JP
extern s32 D_8010D128[];
#endif
extern s32 D_8010D140;
extern s32 D_8010D144;
extern u8 D_8010D352;
extern u8 D_8010D353;
extern u8 D_8010D354;
extern u8 D_8010D355;
extern u8 D_8010D356;
extern s32 D_8010D384;
extern void *D_8010DAF0;

/* US 0x800C6A84 */
void func_800C6A84(void) {
    s16 v;
    void **t;
    s32 n;
    void *p;

    if (D_8010D384 < 0 && D_8008A750[3] == 0) {
        D_8010D384 &= 0x7FFFFFFF;
        D_8010D352 = func_800149F4(2);
        D_8010D353 = 0;
        D_8010D354 = 0;
        D_8010D355 = 0;
        D_8010D356 = 0;
        if (D_80084350.unkC48 >> 15) {
            if (D_80084350.unk320 != 0 &&
                ((D_80084350.unk224 < 40 && D_80084350.unk38F == 100 &&
                  D_80084350.unk395 == 78) ||
                 (D_80084350.unk224 < 10 && D_80084350.unk38F == 100) ||
                 (D_80084350.unk224 < 30 && D_80084350.unk395 == 78))) {
                if (D_80084350.unk323 == 0 && D_80084350.unk344 != 0) {
#ifdef VERSION_JP
                    D_8010DAF0 = D_800FD8D8[func_800149F4(4)];
#else
                    n = 4;
                    t = D_800FD8D8;
                    D_8010DAF0 = t[func_800149F4(n)];
#endif
                } else {
                    D_8010D356 = 1;
                    D_8010D352 = 0;
                    D_80084350.unk238 = 0;
                    D_8010DAF0 = D_800FDE48;
                    if (D_80084350.unk38F == 100) {
                        D_80084350.unk38F = 22;
                    }
                    if (D_80084350.unk395 == 78) {
                        D_80084350.unk395 = 0;
                    }
                }
            } else if (D_80084350.unk320 == 0) {
                p = D_800FD8D8[func_800149F4(4)];
                D_8010D352 = 0;
                D_80084350.unk238 = 0;
                D_8010DAF0 = p;
            } else if (D_80084350.unk34B == 0 && D_80084350.unk34A != 0 &&
                       (D_80084350.unk37E & 0x40)) {
                if (D_80084350.unk34A == 2) {
                    D_8010D355 = 1;
                    func_8001AD7C(5, 0x2C0, 0, 0x2C0, 0x1F8);
                }
                D_80084350.unk37E &= 0xBF;
                D_8010DAF0 = D_800FE18C[D_80084350.unk34A - 1];
                if (D_8010D352 == 0 && D_80084350.unk238 == 0) {
                    D_8010D353 = 3;
                }
            } else if ((D_8010D352 == 0 && D_80084588 == 0) ||
                       (D_80084350.unk323 == 0 && D_80084350.unk344 != 0)) {
                D_8010DAF0 = D_800FD8D8[func_800149F4(4)];
            } else {
                D_8010DAF0 = D_800FDD84[func_800149F4(7)];
            }
        } else {
            D_80084350.unkC48 |= 0x8000;
            D_8010D352 = 0;
            D_80084350.unk238 = 0;
            D_8010DAF0 = D_800FCFC4;
            if (D_80084350.unk320 != 0) {
                if (D_80084350.unk323 != 0) {
                    D_8010D353 = 2;
                } else {
                    D_8010D353 = 0;
                }
            } else {
                D_8010D353 = 1;
            }
        }
        D_80100CDD = 0;
    }
    if (D_80092170[7].unk4 > 0) {
        if (D_8008A750[3] == 0 && D_8008A750[0] == 0) {
            if (D_80100BD0 < 16) {
                D_80100BD0++;
            }
            v = func_800D7080(0, D_80100BD0);
            D_80092170[9].unk4 = v;
            D_80092170[8].unk4 = v;
            D_80092170[7].unk4 = v;
        }
        if (D_80092270 == 0) {
            D_8010D354 = 1;
        }
    } else if (D_80100CDD != 0 && D_8010D354 != 0) {
        if (D_8010D355 != 0) {
            func_800D6FCC(&D_80092170[6], 0x01000000, 11, 0, 0, 0x2C0, 0x1F8);
            D_80092170[6].unkA = 0x90;
            D_80092170[6].unk8 = 0x90;
            D_80092170[6].unk4 = -0x90;
            D_80092170[6].unk6 = -0x68;
            func_80035E30(&D_80092170[6], D_8008A7D8[D_800972FC], 1);
        }
#ifdef VERSION_JP
        /* JP has no test of unk323 and unk344 here. It reads D_8010D140 and
         * D_8010D144 as D_8010D128[6] and [7], and unk238 as D_80084588. */
        if ((D_8010D128[6] != 0 &&
             (D_8010D353 != 0 || D_8010D352 != 0 || D_80084588 != 0 ||
              D_8010D356 != 0)) ||
            D_8010D128[7] != 0) {
#else
        if ((D_8010D140 != 0 &&
             !(D_80084350.unk323 == 0 && D_80084350.unk344 != 0) &&
             (D_8010D353 != 0 || D_8010D352 != 0 || D_80084350.unk238 != 0 ||
              D_8010D356 != 0)) ||
            D_8010D144 != 0) {
#endif
            func_800D6E60();
        }
        if ((D_8008A938 & SM_PAD_CLOSE) && D_8010D140 != 0) {
            if (D_8010D353 == 0) {
                D_8010D355 = 0;
                if ((D_8010D352 == 0 && D_80084588 == 0) ||
                    (D_80084350.unk323 == 0 && D_80084350.unk344 != 0)) {
                    if (D_8010D356 == 0) {
                        D_8010D384 = 0x80000014;
                    } else {
                        func_8001A6DC(10);
                        func_8001A6DC(3);
                        D_8010DAF0 = D_800FDEE0;
                        D_8010D356 = 0;
                        D_80100CDD = 0;
                    }
                } else {
                    func_8001A6DC(3);
                    D_8010D384 = 0x80000002;
                }
            } else {
                func_8001A6DC(3);
                D_80100CDD = 0;
                D_8010DAF0 = D_800FDE38[D_8010D353 - 1];
                D_8010D353 = 0;
            }
        }
    }
}
