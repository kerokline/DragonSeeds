#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8[4];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C[7];
} D_8008D770_t;

typedef struct {
    s32 unk0[11];
} D_8008D800_t;

typedef struct {
    u8 unk0[0x28];
} Entry28;

typedef struct {
    u8 unk0[0x24];
} Sprite;

typedef struct {
    s32 unk0[5];
} S20;

extern s16 D_8008A952;
extern s32 D_8008A950;
extern s32 D_800C25A0[];
extern s32 D_800C25A4;
extern s32 D_800C26F0;
extern s32 D_800C2710;
extern s32 D_800C2714;
extern s32 D_800C2548;
extern D_8008D770_t D_8008D770[];
extern D_8008D800_t D_8008D800;
extern Entry28 D_80093250[];
extern char D_8009D958[];
extern char D_8009D964[];
extern char D_8009D974[];
extern char D_8009D97C[];
extern s32 gPadPressed;
extern s16 D_8008A756;
extern u8 D_800884C0;
extern s32 D_8008A780;
extern s32 D_800AFCA4;
extern u8 D_800AFDD0[];
extern Sprite D_80092248[];
extern s16 D_800972FC;
extern S20 D_8008A7B0[];
extern S20 D_8008A7D8[];
extern s16 *D_800B0488[];
extern s16 D_800B0498[];
#ifdef VERSION_JP
/* JP-only texts (JP disc): 4 rows of 19 glyphs. */
extern s16 D_800ACFC0_jp[][20];
extern s16 D_800AD060_jp[][20];
#endif

/* JP (JP disc) reads other button bits. */
#ifdef VERSION_JP
#define BTN_A 0x20
#define BTN_B 0x40
#else
#define BTN_A 0x40
#define BTN_B 0x10
#endif

s32 func_8001A624(void);
void func_80018218(D_8008D800_t arg0);
s32 func_8001A654(s32 count, Entry28 *p);
void func_8004A140(char *, ...);
s32 func_80049FE0(void *, char *, s32);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32);
void func_8009F30C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AE4C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80035610(Sprite *, S20 *, s32);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x800A0F84 (JOB/DM.X) */
void func_800A0F84(void) {
    s32 i;
    s32 j;
    s16 *text;
    s32 y;
    s32 k;
    u8 *p;

    if (D_8008A952 != 0) {
        D_800C26F0 = 0;
        D_800C2710 = 0;
        for (i = 3; i >= 0; i--) {
            D_800C25A0[i] = 0;
        }
        D_8008D770[0].unk1C = 8;
        D_8008D770[1].unk1C = 8;
        D_8008A952 = 0;
    }
    D_800C2548++;
    if (D_800C2548 >= 14) {
        D_800C2548 = 0;
    }
    switch (D_800C25A4) {
    case 0:
        D_800C25A0[1]++;
    case 1:
        if (func_8001A624() == -1) {
            D_8008D770[0].unk20 = 0;
            D_8008D800.unk0[0] = 0;
            D_800C25A0[1]++;
        }
        break;
    case 2:
        func_80018218(D_8008D800);
        if (D_8008D770[0].unk20 != 0) {
            D_800C25A0[1]++;
        }
        break;
    case 3:
        func_80018218(D_8008D800);
        if (D_8008D770[0].unk0 != 3 && D_8008D770[0].unk28 == 0) {
            if (D_8008D770[0].unk0 == 1 && D_8008D770[0].unk18 == 0) {
                D_800C2710 = D_8008D770[0].unk0;
                D_800C25A0[1]++;
            } else if (D_8008D770[0].unk0 == 2) {
                D_800C2710 = 1;
                D_800C25A0[1]++;
            } else if (D_8008D770[0].unk4 != 4) {
                k = func_8001A654(D_8008D770[0].unk18, D_80093250);
                func_8004A140(D_8009D958, k);
                if (k >= 15) {
                    j = 0;
                    D_800C2710 = 1;
                    for (i = 0; i < D_8008D770[0].unk18; i++) {
                        if (func_80049FE0(&D_80093250[i], D_8009D964, 12) == 0) {
                            j++;
                        }
                    }
#ifdef VERSION_JP
                    /* JP has one result text and no debug prints here. */
                    if (j > 0) {
                        D_800C26F0 = 1;
                    }
#else
                    if (j > 0) {
                        D_800C26F0 = 2;
                        func_8004A140(D_8009D974);
                    } else {
                        D_800C26F0 = 1;
                        func_8004A140(D_8009D97C);
                    }
#endif
                    D_800C25A0[1]++;
                } else {
                    D_800C2710 = 0;
                    D_800C25A0[1]++;
                }
            } else {
                D_800C2710 = 0;
                D_800C25A0[1]++;
            }
        }
        break;
    case 4:
        if (D_800C2710 == 0) {
            D_800884C0 = 1;
            D_8008A780 = D_800AFCA4;
            break;
        }
        func_80014A68(0x10000, 0x20, 0x60000000, 0);
        D_800C25A0[1]++;
        goto wait;
    case 6:
        D_800C25A0[1]++;
    case 7:
        if (gPadPressed & BTN_A) {
            D_800C2714 = 0;
            Snd_PlaySe(1);
            D_800C25A0[1]++;
        } else if (gPadPressed & BTN_B) {
            D_800C2714 = 1;
            Snd_PlaySe(4);
            D_800C25A0[1]++;
        }
        break;
    case 8:
        func_80014A68(0x10001, 0x20, 0x60000000, 0);
        D_800C25A0[1]++;
    case 5:
    case 9:
    wait:
        if (D_8008A756 == 0) {
            D_800C25A0[1]++;
        }
        break;
    default:
        if (D_800C2714 == 0) {
            D_800884C0 = 1;
            D_8008A780 = D_800AFCA4;
        } else {
            D_8008A950 = 0x10007;
        }
        break;
    }
    p = D_800AFDD0;
    func_8009F30C(1, 0x20, 0x28, p[0xE]);
    func_8001AE4C(6, 0, 0x340, 0, 0x50000000, 0x20, 0x28, p[0xA], p[0xB], p[0xC], p[0xD], 0x3A0, 0x1E0);
    func_80035610(&D_80092248[0], &D_8008A7B0[D_800972FC], 0);
    func_80035610(&D_80092248[3], &D_8008A7D8[D_800972FC], 1);
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
    /* JP draws 19 wider glyphs in each row from one of two texts, and 8
       glyphs in the last line. */
    if (D_800C26F0 == 0) {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 19; i++) {
                Text_DrawGlyph(D_800ACFC0_jp[j][i], i * 14 + 0x18, j * 16 + 0x70, 0x20001);
            }
        }
    } else {
        for (j = 0; j < 4; j++) {
            for (i = 0; i < 19; i++) {
                Text_DrawGlyph(D_800AD060_jp[j][i], i * 14 + 0x18, j * 16 + 0x70, 0x20001);
            }
        }
    }
    for (i = 0; i < 8; i++) {
        Text_DrawGlyph(D_800B0498[i], i * 14 + 0xB0, 0xC0, 0x20001);
    }
#else
    text = D_800B0488[D_800C26F0];
    for (j = 0; j < 4; j++) {
        y = j * 16 + 0x70;
        k = j * 0x24;
        for (i = 0; i < 0x24; i++) {
            Text_DrawGlyph((&text[i])[k], i * 8 + 0x10, y, 0x20001);
        }
    }
    for (i = 0; i < 10; i++) {
        Text_DrawGlyph(D_800B0498[i], i * 8 + 0xB0, 0xC0, 0x20001);
    }
#endif
}
