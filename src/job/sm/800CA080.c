#include "sm.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
} UnkDAE0;

/* The field names are the US offsets. The JP offsets are lower: the
 * records from 0x320 (US) on are 0x82 bytes on US and 0x72 on JP. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x214];
    /* 0x214 */ s32 unk224;
    /* 0x218 */ u8 unk228[0x11];
    /* 0x229 */ u8 unk239[0x64];
    /* 0x28D */ u8 unk29D[0x9B];
    /* 0x328 */ u8 unk348;
    /* 0x329 */ u8 unk349[0x46];
    /* 0x36F */ u8 unk38F;
    /* 0x370 */ u8 unk390[0x5];
    /* 0x375 */ u8 unk395;
#else
    /* 0x000 */ u8 unk0[0x224];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0x11];
    /* 0x239 */ u8 unk239[0x64];
    /* 0x29D */ u8 unk29D[0xAB];
    /* 0x348 */ u8 unk348;
    /* 0x349 */ u8 unk349[0x46];
    /* 0x38F */ u8 unk38F;
    /* 0x390 */ u8 unk390[5];
    /* 0x395 */ u8 unk395;
#endif
} Unk84350;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2[10];
} Unk12;

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035E30(void *arg0, void *arg1, s32 arg2);

void Dlg_DrawNextIcon(void);
s16 func_800D7080(s32 arg0, s32 arg1);

extern s32 gJunkShopStep;
extern u8 D_800F874D;
extern u8 gDlgLineDone;
extern u8 D_8010D323;
extern u8 D_8010D322;
extern u8 D_8010D34C;
extern s16 D_8010D32C;
extern u8 D_8010D328[];
extern u8 D_80084698;
extern Unk84350 D_80084350;
extern Unk12 D_800FC634[];
extern Unk12 D_800FCAF0[];
extern void *gDlgText;
extern u8 D_800FF60C[];
extern u8 D_800FFC5C[];
extern u8 D_800FCEA4;
extern UnkDAE0 D_8010DAE0;
extern s16 D_800972FC;
extern u8 D_8008A7B0[][20];
extern Unk24 D_80092170[];
extern s16 D_80092270;
extern u8 D_80100BD0;
extern s32 D_8010D128[];
extern s32 D_8010D140;
extern s32 gPadPressed;

/* US 0x800CA080 */
void JunkShop_SendHome(void) {
    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        switch ((D_800F874D >> 1) & 1) {
        case 0:
            switch (D_800F874D & 1) {
            case 0:
                if (D_80084350.unk239[D_8010D323] >= 200) {
                    gDlgText = D_800FF60C;
                    D_80084350.unk224 += D_800FC634[D_8010D323].unk0;
                    if (D_80084350.unk224 > 99999999) {
                        D_80084350.unk224 = 99999999;
                    }
                    Snd_PlaySe(9);
                } else {
                    D_80084350.unk239[D_8010D323]++;
                    gDlgText = D_800FFC5C;
                }
                break;
            case 1:
                if (D_80084350.unk29D[D_8010D323] >= 200) {
                    gDlgText = D_800FF60C;
                    D_80084350.unk224 += D_800FCAF0[D_8010D323].unk0;
                    if (D_80084350.unk224 > 99999999) {
                        D_80084350.unk224 = 99999999;
                    }
                    Snd_PlaySe(9);
                } else {
                    D_80084350.unk29D[D_8010D323]++;
                    gDlgText = D_800FFC5C;
                }
                break;
            }
            break;
        case 1:
            switch (D_800F874D & 1) {
            case 0:
                if (D_80084350.unk239[D_80084350.unk38F] < 200) {
                    D_80084350.unk239[D_80084350.unk38F]++;
                    gDlgText = D_800FFC5C;
                    if (D_80084350.unk348 > D_8010D34C) {
                        D_80084350.unk38F = D_8010D323;
                    }
                } else {
                    gDlgText = D_800FF60C;
                }
                break;
            case 1:
                if (D_80084350.unk29D[D_80084350.unk395] >= 200) {
                    gDlgText = D_800FF60C;
                } else {
                    D_80084350.unk29D[D_80084350.unk395]++;
                    gDlgText = D_800FFC5C;
                    if (D_80084350.unk348 > D_8010D34C) {
                        D_80084350.unk395 = D_8010D323;
                    }
                }
                break;
            }
            break;
        }
        gDlgLineDone = 0;
    }
    if (D_8010D322 < 32) {
        D_8010D322++;
        D_8010DAE0.unkD = 0x32;
        D_8010DAE0.unkC = 0;
        D_8010DAE0.unkE = 0x96;
        if (D_80084698 > D_8010D34C) {
            D_8010D32C = D_8010DAE0.unk4 =
                (14 - D_8010D322) * (D_8010D322 - 14) - 0x70;
        } else {
            D_8010D32C = D_8010DAE0.unk4 =
                (16 - D_8010D322) * (D_8010D322 - 16) - 0x34;
        }
        D_8010DAE0.unk6 = -0x48;
        D_8010DAE0.unk8 = D_8010DAE0.unkA = 0x68;
        func_80035E30(D_8010D328, D_8008A7B0[D_800972FC], 1);
        func_80035360(&D_8010DAE0, D_8008A7B0[D_800972FC], 1);
    } else if (D_80092170[7].unk4 > 0) {
        if (D_80100BD0 < 16) {
            D_80100BD0++;
        }
        D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
            func_800D7080(0, D_80100BD0);
    }
#ifdef VERSION_JP
    if (gDlgLineDone != 0 && D_80092270 == 0 && D_8010D140 != 0) {
        Dlg_DrawNextIcon();
    }
#else
    if (gDlgLineDone != 0 && D_80092270 == 0) {
        if (D_8010D128[6] != 0 || (D_8010D128[7] != 0 && gDlgText == D_800FF60C)) {
            Dlg_DrawNextIcon();
        }
    }
#endif
    if (D_8010D140 != 0 && D_80092270 == 0 && (gPadPressed & SM_PAD_CLOSE)) {
        Snd_PlaySe(3);
        D_800FCEA4 = 0;
        gJunkShopStep = 0x80000004;
    }
}
