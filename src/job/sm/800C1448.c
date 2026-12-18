#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001A6DC(s32 arg0);

void func_800C4228(s32 arg0);
u8 func_800D360C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800D70C4(s32 arg0);
s16 func_800D7080(s32 arg0, s32 arg1);

extern s32 D_8010D31C;
extern void *D_8010DAF0;
extern u8 D_800F9F9C[];
extern u8 D_800F89C4[];
extern u8 D_80100CDD;
extern u8 D_80100BD2;
extern u8 D_80100BD1;
extern u8 D_80100BD0;
extern u8 D_8010DAF4;
extern u8 D_8010D322;
extern s32 D_8010D294;
extern s16 D_80092270;
extern Unk24 D_80092170[];
extern s32 D_8010D140;
extern s32 D_8005ACA8;
extern s32 D_8008A938;
extern s32 D_8008A940;
extern u8 D_800F874D;

/* US also tests D_80100CDD before it reads the pad. JP does not. */
#ifdef VERSION_JP
#define TEXT_DONE 1
#else
#define TEXT_DONE (D_80100CDD != 0)
#endif

/* US 0x800C1448 */
void func_800C1448(void) {
    if (D_8010D31C < 0) {
        D_8010D31C &= 0x7FFFFFFF;
        D_8010DAF0 = D_800F9F9C;
        D_80100CDD = 0;
        D_80100BD2 = 0;
        D_80100BD1 = 0;
        D_8010DAF4 = 0;
        if (D_80092270 == 0) {
            D_8010D294 = 0;
        } else {
            D_8010D294 = 1;
            D_8010D322 = 0;
        }
    }
    if (D_8010D294 != 0) {
        if (D_8010D322 < 16) {
            D_8010D322++;
            func_800C4228(1);
        } else if (D_80092170[7].unk4 > 0) {
            if (D_80100BD0 < 16) {
                D_80100BD0++;
            }
            D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
                func_800D7080(0, D_80100BD0);
        }
    }
    if (D_80092270 != 0x100 && D_8010D140 != 0) {
        D_80100BD1 = func_800D360C(D_800F89C4, 2, D_80100BD2, D_8010DAF4);
#ifdef VERSION_JP
        if (D_8010DAF4 < 12) {
            D_8010DAF4++;
        }
#else
        if (D_8010DAF4 < 12 && D_8005ACA8 == 0) {
            D_8010DAF4++;
        }
        if (D_80100BD1 != 0) {
            func_800D70C4(3);
        }
#endif
    }
    if (D_8008A938 & SM_PAD_OK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && TEXT_DONE) {
            func_8001A6DC(1);
            D_8010D31C = 0x80000006;
            D_800F874D = D_80100BD2;
        }
    } else if (D_8008A938 & SM_PAD_BACK) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && TEXT_DONE) {
            func_8001A6DC(4);
            D_80100BD2 = 0;
            D_8010D31C = 0x80000002;
        }
    } else if (D_8008A940 & 0x5000) {
        if (D_8010D140 != 0 && D_80100BD1 != 0 && TEXT_DONE) {
            func_8001A6DC(0);
            if (D_80100BD2 == 0) {
                D_80100BD2 = 1;
            } else if (D_80100BD2 == 1) {
                D_80100BD2 = 0;
            }
        }
    }
}
