#include "common.h"

/* JP (JP disc) has shorter names, so the save block and its records are
   smaller, and the fields after the name are 0x10 bytes lower. The text rows
   have 13 glyphs, 12 pixels wide. */
#ifdef VERSION_JP
#define NAME_CUT 0x10
#define SAVE_SIZE 0xD80
#define PAD_OK 0x20
#define ROW_LEN 13
#define ROW_GLYPH_W 12
#else
#define NAME_CUT 0
#define SAVE_SIZE 0x1000
#define PAD_OK 0x40
#define ROW_LEN 24
#define ROW_GLYPH_W 8
#endif
#define REC_SIZE (0x82 - NAME_CUT)
#define REC_OFS (0x320 - NAME_CUT)

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A77C_t;

typedef struct {
    s32 unk0;
    s32 unk4;
} Pair;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3[0x28 - NAME_CUT - 3];
    u8 unk28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
    u8 pad2C[0x5E - 0x2C];
    u8 unk5E;
    u8 pad5F[0x6F - 0x5F];
    u8 unk6F;
    u8 pad70[0x75 - 0x70];
    u8 unk75;
    u8 pad76[0x80 - 0x76];
    s16 unk80;
} Rec;

typedef struct {
    u8 pad0[0x224 - NAME_CUT];
    s32 money;
    u8 pad228[0x320 - 0x228];
#ifdef VERSION_JP
    Rec rec[18];
    u8 padB14[0xD80 - 0xB14];
#else
    Rec rec[25];
    u8 padFD2[0x2E];
#endif
} Save;

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
    s32 unk20;
} D_800A8B50_t;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} D_80092028_t;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 pad24[0x50 - 0x24];
} D_80091DF8_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Anim;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} D_800A824C_t;

typedef struct {
    u8 pad0[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 pad17[0x24 - 0x17];
} Sprite;

typedef struct {
    u8 unk0[20];
} D_8008A7B0_t;

extern D_8008A77C_t D_8008A77C;
extern s16 D_8008A77E;
extern Save gSave[];
extern u8 D_800A817C[][6];
extern D_800A8B50_t D_800A8B50[];
extern D_80092028_t D_80092028[];
extern D_80091DF8_t D_80091DF8[];
extern s32 D_800A8B14;
extern Pair D_800A8B10;
extern Anim D_800A8AC0[];
extern s32 gPadPaused;
extern s16 D_8008A756;
extern s32 D_800A8BD8;
extern s32 gPadPressed;
extern s32 gPad2Pressed;
extern D_800A824C_t D_800A824C[];
extern Sprite D_80092170[];
extern s16 D_800972FC;
extern D_8008A7B0_t D_8008A7B0[];
extern D_8008A7B0_t D_8008A7D8[];
extern u8 D_800922B4[];
extern s32 D_800A8B38;
extern s16 D_800A8924[][ROW_LEN];

void func_800139F8(void);
void func_8001B06C(s32 arg0, s32 arg1, s32 arg2);
void func_8001B034(void);
void func_800199AC(s32, s32, s32);
void func_80019F28(void);
void func_80019B74(s32, s32, s32);
void func_8001AFEC(s32 i, s32 j);
void func_80019E44(s32 i, s32 hold);
s32 func_800340D0(s32);
void Mem_Clear(void *, s32);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void func_800A4B60(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_80035610(void *arg0, void *arg1, s32 arg2);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                        s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x800A20F8 (JOB/TM.X) */
void func_800A20F8(void) {
    Rec tmp;
    s32 j;
    s32 k;
    u8 *r;
    u8 *p;
    D_80092028_t *q;
    D_80091DF8_t *d;
    s32 t;
    s32 i;

    if (D_8008A77E != 0) {
        func_800139F8();
        for (i = 0; i < 2; i++) {
            p = (u8 *)gSave + (D_800A8B50[i].unk1C * REC_SIZE + i * SAVE_SIZE);
            func_8001B06C(i, p[REC_OFS + 0x1], D_800A817C[p[REC_OFS + 0x29 - NAME_CUT]][p[REC_OFS + 0x28 - NAME_CUT]]);
            func_8001B034();
            j = p[REC_OFS + 0x6F - NAME_CUT];
            if ((u32)j >= 100) {
                j = 0;
            }
            /* REFACTOR(weight): raises the refs of k so it gets s0. */
            do {
                k = p[REC_OFS + 0x75 - NAME_CUT];
                if ((u32)k >= 0x4E) {
                    k = 0;
                }
            } while (0);
            func_800199AC(i, j, k);
            func_80019F28();
            func_80019B74(i, p[REC_OFS + 0x6F - NAME_CUT] >= 100, p[REC_OFS + 0x75 - NAME_CUT] >= 0x4E);
            func_8001AFEC(i, 0);
        }
        D_80092028[0].unk0 = -0x20;
        D_80092028[0].unk2 = 0x850;
        D_80092028[0].unk4 = 0x800;
        D_80091DF8[0].unk18 = -0x400;
        D_80091DF8[0].unk1C = 0x240;
        D_80091DF8[0].unk20 = 0x2800;
        q = &D_80092028[1];
        q->unk0 = -0x20;
        q->unk2 = 0x850;
        q->unk4 = 0x800;
        d = &D_80091DF8[1];
        d->unk18 = 0x400;
        d->unk1C = 0x240;
        d->unk20 = 0x2800;
        for (i = 0; i < 2; i++) {
            t = D_800A8B50[i].unk1C;
            r = (u8 *)gSave + (t * REC_SIZE + i * SAVE_SIZE);
            if (r[REC_OFS + 0x1] == 8 || r[REC_OFS + 0x1] == 0x12) {
                /* REFACTOR(weight): second half of the k weight. */
                do {
                    k = D_800A817C[r[REC_OFS + 0x29 - NAME_CUT]][r[REC_OFS + 0x28 - NAME_CUT]];
                    if (k != 0) {
                        if (k < 3) {
                            goto hit;
                        }
                        if (k < 11) {
                            if (k >= 9) {
                            hit:
                                D_80091DF8[i].unk1C = 0x340;
                            }
                        }
                    }
                } while (0);
            }
        }
        D_800A8B14 = 0;
        D_8008A77E = 0;
    }
    switch (D_800A8B14) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        D_800A8B10.unk4++;
    case 1:
        if (D_8008A756 == 0) {
            D_800A8B10.unk4++;
        }
        func_80019E44(0, 0);
        break;
    case 2:
        D_800A8AC0[0].unk0 = 0xC00;
        D_800A8AC0[0].unk4 = 0;
        D_800A8AC0[0].unk8 = 0;
        D_800A8AC0[0].unkC = 0;
        D_800A8B10.unk4++;
    case 3:
        if (D_800A8AC0[0].unk8 < 0x11) {
            D_800A8AC0[0].unk8++;
        } else if (D_800A8AC0[0].unk4 < 0x7C1) {
#ifndef VERSION_JP
            if (gPadPaused == 0)
#endif
            {
                D_800A8AC0[0].unk4 += 0x40;
                D_800A8AC0[0].unk0 = (D_800A8AC0[0].unk0 + 0x40) & 0xFFF;
            }
        } else if (D_800A8AC0[0].unkC < 0x11) {
#ifndef VERSION_JP
            if (gPadPaused == 0)
#endif
            {
                D_800A8AC0[0].unkC++;
            }
        } else {
            D_800A8B10.unk4++;
        }
        t = (func_800340D0(D_800A8AC0[0].unk0) << 10) >> 12; D_80091DF8[0].unk18 = t;
        func_80019E44(0, 0);
        break;
    case 4:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        D_800A8B10.unk4++;
    case 5:
        if (D_8008A756 == 0) {
            D_800A8B10.unk4++;
        }
        func_80019E44(0, 0);
        break;
    case 6:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        D_800A8B10.unk4++;
    case 7:
        if (D_8008A756 == 0) {
            D_800A8B10.unk4++;
        }
        func_80019E44(1, 0);
        break;
    case 8:
        D_800A8AC0[1].unk0 = 0x400;
        D_800A8AC0[1].unk4 = 0;
        D_800A8AC0[1].unk8 = 0;
        D_800A8AC0[1].unkC = 0;
        D_800A8B10.unk4++;
    case 9:
        if (D_800A8AC0[1].unk8 < 0x11) {
            D_800A8AC0[1].unk8++;
        } else if (D_800A8AC0[1].unk4 < 0x7C1) {
#ifndef VERSION_JP
            if (gPadPaused == 0)
#endif
            {
                D_800A8AC0[1].unk4 += 0x40;
                D_800A8AC0[1].unk0 = (D_800A8AC0[1].unk0 + 0x40) & 0xFFF;
            }
        } else if (D_800A8AC0[1].unkC < 0x11) {
#ifndef VERSION_JP
            if (gPadPaused == 0)
#endif
            {
                D_800A8AC0[1].unkC++;
            }
        } else {
            D_800A8B10.unk4++;
        }
        t = (func_800340D0(D_800A8AC0[1].unk0) << 10) >> 12; D_80091DF8[1].unk18 = t;
        func_80019E44(1, 0);
        break;
    case 10:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        D_800A8B10.unk4++;
    case 11:
        if (D_8008A756 == 0) {
            D_800A8B10.unk4++;
        }
        func_80019E44(1, 0);
        break;
    case 12:
        i = D_800A8B50[0].unk1C;
        j = D_800A8B50[1].unk1C;
        Mem_Clear(&tmp, REC_SIZE);
        tmp = gSave[0].rec[i];
        Mem_Clear(&gSave[0].rec[i], REC_SIZE);
        gSave[0].rec[i] = gSave[1].rec[j];
        Mem_Clear(&gSave[1].rec[j], REC_SIZE);
        gSave[1].rec[j] = tmp;
        if (gSave[0].rec[i].unk2A == 0) {
            gSave[0].rec[i].unk2A = 1;
            gSave[0].rec[i].unk2B = 0;
            gSave[0].rec[i].unk5E = 0;
        }
        if (gSave[1].rec[j].unk2A == 0) {
            gSave[1].rec[j].unk2A = 1;
            gSave[1].rec[j].unk2B = 0;
            gSave[1].rec[j].unk5E = 0;
        }
        gSave[0].money += D_800A8B50[1].unk20;
        gSave[1].money += D_800A8B50[0].unk20;
        gSave[0].money -= D_800A8B50[0].unk20;
        gSave[1].money -= D_800A8B50[1].unk20;
        if (gSave[0].money > 99999999) {
            gSave[0].money = 99999999;
        }
        if (gSave[1].money > 99999999) {
            gSave[1].money = 99999999;
        }
        D_800A8B10.unk4++;
    case 13:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        func_8001A840(0, 0, 0x10E, 0x1E);
        D_800A8B10.unk4++;
    case 14:
        if (D_8008A756 == 0) {
            D_800A8B10.unk4++;
        }
        break;
    case 15:
        D_800A8BD8 = 0;
        D_800A8B10.unk4++;
    case 16:
        if ((gPadPressed & 0x5000) || (gPad2Pressed & 0x5000)) {
            Snd_PlaySe(0);
            D_800A8BD8++;
        } else if ((gPadPressed & PAD_OK) || (gPad2Pressed & PAD_OK)) {
            Snd_PlaySe(1);
            D_800A8B10.unk4++;
        }
        D_800A8BD8 &= 1;
        break;
    case 17:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        D_800A8B10.unk4++;
    case 18:
        if (D_8008A756 == 0) {
            D_800A8B10.unk4++;
        }
        break;
    default:
        if (D_800A8BD8 == 0) {
            *(s32 *)&D_8008A77C = 0x10002;
        } else {
            *(s32 *)&D_8008A77C = 0x10004;
        }
        break;
    }
    if (D_800A8B14 >= 12) {
        for (j = 0; j < 2; j++) {
            if (j == D_800A8BD8) {
                func_800A4B60(1, D_800A824C[j + 5].unk0, D_800A824C[j + 5].unk2, D_800A824C[j + 5].unkC);
            } else {
                func_800A4B60(0, D_800A824C[j + 5].unk0, D_800A824C[j + 5].unk2, D_800A824C[j + 5].unkC);
            }
            func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A824C[j + 5].unk0, D_800A824C[j + 5].unk2,
                          D_800A824C[j + 5].unk4, D_800A824C[j + 5].unk6, D_800A824C[j + 5].unk8,
                          D_800A824C[j + 5].unkA, 0x3B0, 0x1E0);
            if (j == D_800A8BD8) {
                D_80092170[6].unk16 = 0xA0;
                D_80092170[6].unk15 = 0xA0;
                D_80092170[6].unk14 = 0xA0;
            } else {
                D_80092170[6].unk16 = 0x30;
                D_80092170[6].unk15 = 0x30;
                D_80092170[6].unk14 = 0x30;
            }
            func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
            func_8001AE4C(6, 0, 0x280, 0, 0, D_800A824C[j + 5].unk0, D_800A824C[j + 5].unk2,
                          D_800A824C[j + 5].unk4, D_800A824C[j + 5].unk6, D_800A824C[j + 5].unk8,
                          D_800A824C[j + 5].unkA, 0x3B0, 0x1E0);
            D_80092170[6].unk16 = 0x40;
            D_80092170[6].unk15 = 0x40;
            D_80092170[6].unk14 = 0x40;
            func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        }
#ifndef VERSION_JP
        if (gPadPaused == 0)
#endif
        {
            D_800A8B38++;
        }
        if (D_800A8B38 >= 14) {
            D_800A8B38 = 0;
        }
        func_800A4B60(1, 0x20, 0x28, 0);
        func_8001AE4C(6, 0, 0x340, 0, 0x50000000, 0x20, 0x28, 0x50, 0x18, 0x50, 0x30, 0x3A0, 0x1E0);
        func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (k = 0; k < 3; k++) {
            for (j = 0; j < ROW_LEN; j++) {
                Text_DrawGlyph(D_800A8924[k][j], j * ROW_GLYPH_W + 0x78, k * 16 + 0x18, 3);
            }
        }
        func_8001AE4C(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
        func_80035610(D_800922B4, &D_8008A7D8[D_800972FC], 1);
    }
}
