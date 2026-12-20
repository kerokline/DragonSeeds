#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

void func_800CA994(void);
void JunkShop_DrawItems(void);
u8 func_800D360C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800D70C4(s32 arg0);
s16 func_800D7080(s32 arg0, s32 arg1);

/* The field names are the US offsets. The JP offsets are lower: the
 * records from 0x320 (US) on are 0x82 bytes on US and 0x72 on JP. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x228];
    /* 0x228 */ u8 unk238;
#else
    /* 0x000 */ u8 unk0[0x238];
    /* 0x238 */ u8 unk238;
#endif
} Unk84350;

extern s32 gJunkShopStep;
extern void *gDlgText;
extern u8 D_800FE978[];
extern u8 D_800FCFB4[];
extern u8 gDlgLineDone;
extern u8 D_80100BD2;
extern u8 D_80100BD1;
extern u8 D_80100BD0;
extern u8 D_8010DAF4;
extern u8 D_8010D322;
extern u8 D_80084588;
extern s16 D_80092270;
extern Unk24 D_80092170[];
extern s32 gDlgTextDone;
extern s32 gPadPaused;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern Unk84350 gSave;

/* US 0x800C70E0 */
void JunkShop_Menu(void) {
    s16 i;
    u8 sel;

    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        gDlgText = D_800FE978;
        gDlgLineDone = 0;
        D_8010DAF4 = 0;
        D_80100BD2 = 0;
        D_80100BD1 = 0;
    }
    if (D_8010D322 - 1U < 31) {
        D_8010D322++;
        if (D_80084588 == 0) {
            JunkShop_DrawItems();
        } else {
            func_800CA994();
        }
    } else {
        if (D_80092170[7].unk4 > 0) {
            if (D_80100BD0 < 16) {
                D_80100BD0++;
            }
            D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
                func_800D7080(0, D_80100BD0);
        }
        if (gDlgTextDone != 0) {
            D_80100BD1 = func_800D360C(D_800FCFB4, 3, D_80100BD2, D_8010DAF4);
#ifdef VERSION_JP
            if (D_8010DAF4 < 12) {
                D_8010DAF4++;
            }
#else
            if (D_8010DAF4 < 12 && gPadPaused == 0) {
                D_8010DAF4++;
            }
            if (D_80100BD1 != 0) {
                func_800D70C4(3);
            }
#endif
        }
    }
    if (gDlgTextDone != 0 && D_80100BD1 != 0) {
        if (gPadPressed & SM_PAD_OK) {
            if (D_80092270 == 0) {
                for (i = 0; i < 3; i++) {
                    sel = D_80100BD2;
                    if (sel == i) {
                        Snd_PlaySe(1);
                        gJunkShopStep = sel + 0x80000003;
                        if (gSave.unk238 != 0 && D_80100BD2 == 0) {
                            gJunkShopStep = 0x80000007;
                        }
                    }
                }
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gJunkShopStep = 0x80000004;
        } else if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            if (D_80100BD2 != 0) {
                D_80100BD2--;
            } else {
                D_80100BD2 = 2;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            if (D_80100BD2 < 2) {
                D_80100BD2++;
            } else {
                D_80100BD2 = 0;
            }
        }
    }
}
