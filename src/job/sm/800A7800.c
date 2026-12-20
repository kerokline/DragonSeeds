#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void Snd_PlaySe(s32 arg0);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_8001B324(s32 *arg0, s32 *arg1);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
void func_80035360(void *arg0, void *arg1, s32 arg2);
/* Functions in this overlay. */
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);
void func_800BF5CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* The field names are the US offsets. JP has shorter name fields. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x220];
#else
    /* 0x000 */ u8 unk0[0x230];
#endif
    /* 0x230 */ s32 unk230;
    /* 0x234 */ s32 unk234;
} Unk84350;

extern s16 D_8008A77A;
extern s32 D_8010D230[];
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s32 D_80084584;
extern s32 D_80084578;
extern s32 D_8008457C;
extern Unk84350 D_80084350;
extern Unk24 D_80092170[];
extern Unk24 D_80092290[];
extern u8 D_800E4B44[][4];
extern s16 D_800E4CD8[][9];
#ifdef VERSION_JP
/* JP-only: the four glyphs of the date label. */
extern s16 D_800E0318_jp[];
#endif
extern u8 D_80093208[];
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];
extern u8 D_8008A7D8[][20];
extern s32 D_8008A778;

/* US 0x800A7800 */
void func_800A7800(void) {
    s32 buf[8];
    s32 i;
    s32 j;

    if (D_8008A77A != 0) {
        for (i = 0; i < 15; i++) {
            D_8010D230[i] = 0;
        }
#ifdef VERSION_JP
        func_8001AF50(1, 0x60000000, -0xC, -0x6C, 0x98, 0x18, 0x96, 0x32, 0);
#else
        func_8001AF50(1, 0x60000000, -0x34, -0x6C, 0xC0, 0x18, 0x96, 0x32, 0);
#endif
        func_8001AE4C(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
        D_8008A77A = 0;
    }
    if (D_8010D230[1] > 0) {
        D_8010D230[1]--;
    }
    if ((gPadPressed & SM_PAD_OK) && D_8010D230[1] == 0) {
        D_8010D230[1] = 12;
        switch (D_8010D230[0]) {
        case 0:
            if (D_80084584 < 19) {
                Snd_PlaySe(0x48);
                Dragon_ApplyGrowth(0, 0, 0, 1, 10, 10, 10);
            } else {
                Snd_PlaySe(4);
            }
            break;
        case 1:
            if (D_80084584 < 16) {
                Snd_PlaySe(0x48);
                Dragon_ApplyGrowth(0, 0, 0, 2, 0, 0, 0);
            } else {
                Snd_PlaySe(4);
            }
            break;
        default:
            Snd_PlaySe(0x48);
            switch (D_80084584) {
            case 6:
                j = 6;
                break;
            case 9:
                j = 5;
                break;
            case 12:
                j = 4;
                break;
            case 15:
                j = 3;
                break;
            case 18:
                j = 2;
                break;
            case 21:
                j = 1;
                break;
            default:
                j = 0;
                break;
            }
            Dragon_ApplyGrowth(0, 0, 0, j, 0, 0, 0);
            break;
        }
    } else if (gPadRepeat & 0x1000) {
        Snd_PlaySe(0);
        if (--D_8010D230[0] < 0) {
            D_8010D230[0] = 2;
        }
    } else if (gPadRepeat & 0x4000) {
        Snd_PlaySe(0);
        if (++D_8010D230[0] >= 3) {
            D_8010D230[0] = 0;
        }
    }
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
    /* JP shows the date as numbers: year, month, and the two fields of
     * D_80084350, with no leading zero. */
    for (i = 0; i < 4; i++) {
        Text_DrawGlyph(D_800E0318_jp[i], i * 32 + 0xB8, 0x10, 3);
    }
    i = D_80084578;
    func_8001B324(&i, buf);
    for (i = 0; i < 4; i++) {
        D_80092170[0].unk6 = -0x68;
        D_80092170[0].unk4 = i * 8 - 8;
        D_80092170[0].unkE = D_800E4B44[buf[i + 4]][0];
        D_80092170[0].unkF = D_800E4B44[buf[i + 4]][2];
        func_80035610(&D_80092170[0], D_8005AC58[D_800972FC], 3);
    }
    i = D_8008457C;
    func_8001B324(&i, buf);
    for (i = 0; i < 2; i++) {
        if (i != 0 || buf[6] != 0) {
            D_80092170[0].unk4 = i * 8 + 0x28;
            D_80092170[0].unk6 = -0x68;
            D_80092170[0].unkE = D_800E4B44[buf[i + 6]][0];
            D_80092170[0].unkF = D_800E4B44[buf[i + 6]][2];
            func_80035610(&D_80092170[0], D_8005AC58[D_800972FC], 3);
        }
    }
    i = D_80084350.unk230;
    func_8001B324(&i, buf);
    for (i = 0; i < 2; i++) {
        if (i != 0 || buf[6] != 0) {
            D_80092170[0].unk4 = i * 8 + 0x48;
            D_80092170[0].unk6 = -0x68;
            D_80092170[0].unkE = D_800E4B44[buf[i + 6]][0];
            D_80092170[0].unkF = D_800E4B44[buf[i + 6]][2];
            func_80035610(&D_80092170[0], D_8005AC58[D_800972FC], 3);
        }
    }
    i = D_80084350.unk234;
    func_8001B324(&i, buf);
    for (i = 0; i < 2; i++) {
        if (i != 0 || buf[6] != 0) {
            D_80092170[0].unk4 = i * 8 + 0x68;
            D_80092170[0].unk6 = -0x68;
            D_80092170[0].unkE = D_800E4B44[buf[i + 6]][0];
            D_80092170[0].unkF = D_800E4B44[buf[i + 6]][2];
            func_80035610(&D_80092170[0], D_8005AC58[D_800972FC], 3);
        }
    }
#else
    i = D_80084578;
    func_8001B324(&i, buf);
    for (i = 0; i < 4; i++) {
        D_80092170[0].unk6 = -0x68;
        D_80092170[0].unk4 = i * 8 + 0x38;
        D_80092170[0].unkE = D_800E4B44[buf[i + 4]][0];
        D_80092170[0].unkF = D_800E4B44[buf[i + 4]][2];
        func_80035610(&D_80092170[0], D_8005AC58[D_800972FC], 3);
    }
    i = D_8008457C - 1;
    for (j = 0; j < 9; j++) {
        Text_DrawGlyph(D_800E4CD8[i][j], 0x70 + j * 8, 0x11, 3);
    }
    i = D_80084350.unk230;
    func_800BF5CC(i, 0xB8, 0x10, 2);
    i = D_80084350.unk234;
    func_800BF5CC(i, 0x100, 0x10, 2);
    for (i = 0; i < 2; i++) {
        D_80092170[0].unk6 = -0x68;
        D_80092170[0].unk4 = i * 8 + 0x78;
        D_80092170[0].unkE = D_800E4B44[0][0];
        D_80092170[0].unkF = D_800E4B44[0][2];
        func_80035610(&D_80092170[0], D_8005AC58[D_800972FC], 3);
    }
    Text_DrawGlyph(0x5AF, 0xC8, 0xF, 3);
    Text_DrawGlyph(0x5AD, 0x110, 0xF, 3);
#endif
    func_80035360(D_80093208, D_8005AC58[D_800972FC], 4);
    func_8001AE4C(4, 0, 0x380, 0x138, 0, 0x70, 0x48, 0x60, 0x18, 0, 0x50, 0x390, 0x1E6);
    if (D_8010D230[0] == 0 && D_80084584 < 19) {
        D_80092170[4].unk12 = 0x1E5;
    }
    func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 4);
    func_8001AE4C(4, 0, 0x380, 0x138, 0, 0x70, 0x68, 0x10, 0x18, 0x60, 0x50, 0x390, 0x1E6);
    if (D_8010D230[0] == 1 && D_80084584 < 16) {
        D_80092170[4].unk12 = 0x1E5;
    }
    func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 4);
    func_8001AE4C(4, 0, 0x380, 0x138, 0, 0x80, 0x68, 0x50, 0x18, 0x10, 0x50, 0x390, 0x1E6);
    if (D_8010D230[0] == 1 && D_80084584 < 16) {
        D_80092170[4].unk12 = 0x1E5;
    }
    func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 4);
    func_8001AE4C(4, 0, 0x380, 0x138, 0, 0x70, 0x88, 0x60, 0x18, 0x70, 0x50, 0x390, 0x1E6);
    if (D_8010D230[0] == 2) {
        D_80092170[4].unk12 = 0x1E5;
    }
    func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 4);
    func_8001AE4C(4, 0, 0x380, 0x138, 0, 0x70, 0x40, 0x60, 0x18, 0, 0x38, 0x390, 0x1E7);
    for (i = 0; i < 3; i++) {
        if (i == D_8010D230[0]) {
            D_80092170[4].unk12 = 0x1E5;
        } else {
            D_80092170[4].unk12 = 0x1E6;
        }
        D_80092170[4].unk6 = i * 32 - 0x30;
        func_80035610(&D_80092170[4], D_8005AC58[D_800972FC], 4);
    }
    for (i = 0; i < 2; i++) {
        func_80035610(&D_80092290[i], D_8008A7D8[D_800972FC], 1);
    }
    if (gPadPressed & SM_PAD_BACK) {
        Snd_PlaySe(4);
        D_8008A778 = 0x10002;
    }
}
