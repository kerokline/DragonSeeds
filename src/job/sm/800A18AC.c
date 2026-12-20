#include "common.h"

#ifdef VERSION_JP
/* The JP record is 0x72 bytes: the name fields are shorter. The field
 * names are the US offsets. */
typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2[2];
    /* 0x04 */ s16 unk4[8];
    /* 0x14 */ s16 unk24;
    /* 0x16 */ u8 unk26[2];
    /* 0x18 */ u8 unk28;
    /* 0x19 */ u8 unk29;
    /* 0x1A */ u8 unk2A[0xC];
    /* 0x26 */ s16 unk36;
    /* 0x28 */ s16 unk38;
    /* 0x2A */ s16 unk3A;
    /* 0x2C */ u8 unk3C[0x46];
} Rec;

typedef struct {
    /* 0x000 */ u8 unk0[0x214];
    /* 0x214 */ s32 unk224;
    /* 0x218 */ u8 unk228[0xF8];
    /* 0x310 */ Rec unk320[1];
} Unk84350;
#else
typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2[2];
    /* 0x04 */ s16 unk4[10];
    /* 0x18 */ u8 unk18[0xC];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ u8 unk26[2];
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 unk2A[0xC];
    /* 0x36 */ s16 unk36;
    /* 0x38 */ s16 unk38;
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ u8 unk3C[0x46];
} Rec;

typedef struct {
    /* 0x000 */ u8 unk0[0x224];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0xF8];
    /* 0x320 */ Rec unk320[1];
} Unk84350;
#endif

void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_800BF5CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_80035360(void *arg0, void *arg1, s32 arg2);

extern Unk84350 D_80084350;
extern u8 D_800E46DC[][6];
extern u8 D_800E46F0[][6];
#ifdef VERSION_JP
extern s16 D_800DFA00[][8];
extern s16 D_800E45D0[][3];
#else
extern s16 D_800DFA00[][12];
extern s16 D_800E45D0[][11];
#endif
extern s16 D_800E4680[];
extern u8 D_800931F8[];
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];

/* US 0x800A18AC */
void func_800A18AC(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 k;
    u8 t;
    Unk84350 *d;
    Unk84350 *r;

#ifdef VERSION_JP
    /* JP glyphs are 16 pixels wide, and JP reads more glyph codes from
     * D_800E4680. */
    if (D_80084350.unk320[arg0].unk0 != 0) {
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 6; i++) {
            Text_DrawGlyph(D_80084350.unk320[arg0].unk4[i], arg1 + 0x10 + i * 16, arg2 + 8, 3);
        }
        k = D_80084350.unk320[arg0].unk1;
        if (k >= 10) {
            k -= 10;
        }
        k *= 3;
        t = D_800E46DC[(u8)(D_80084350.unk320[arg0].unk29 % 3)][D_80084350.unk320[arg0].unk28];
        if (t == 5) {
            k += 1;
        }
        if (t == 6) {
            k += 2;
        }
        for (i = 0; i < 8; i++) {
            Text_DrawGlyph(D_800DFA00[k][i], arg1 + 0x80 + i * 16, arg2 + 8, 3);
        }
        if (D_80084350.unk320[arg0].unk0 != 2) {
            k = D_800E46F0[(u8)(D_80084350.unk320[arg0].unk29 % 3)][D_80084350.unk320[arg0].unk28];
        } else {
            k = 7;
        }
        for (i = 0; i < 3; i++) {
            Text_DrawGlyph(D_800E45D0[k][i], arg1 + 0x100 + i * 16, arg2 + 8, 3);
        }
        if (D_80084350.unk320[arg0].unk0 != 2) {
            i = D_80084350.unk320[arg0].unk24;
            if (i < 100) {
                func_800BF5CC(i, arg1 + 0x10, arg2 + 0x18, 3);
            } else {
                Text_DrawGlyph(0x470, arg1 + 0x18, arg2 + 0x18, 3);
            }
        } else {
            Text_DrawGlyph(8, arg1 + 0x18, arg2 + 0x18, 3);
        }
        Text_DrawGlyph(D_800E4680[0], arg1 + 0x28, arg2 + 0x18, 3);
        d = &D_80084350;
        r = (Unk84350 *)((Rec *)d + arg0);
        i = r->unk320[0].unk36;
        if (i >= 100) {
            i = 99;
        }
        func_800BF5CC(i, arg1 + 0x70, arg2 + 0x18, 2);
        Text_DrawGlyph(0x5A8, arg1 + 0x80, arg2 + 0x18, 3);
        i = r->unk320[0].unk38;
        i /= 10;
        if (i >= 10) {
            i = 9;
        }
        func_800BF5CC(i, arg1 + 0x88, arg2 + 0x18, 1);
        Text_DrawGlyph(D_800E4680[5], arg1 + 0x48, arg2 + 0x18, 3);
        Text_DrawGlyph(D_800E4680[6], arg1 + 0x58, arg2 + 0x18, 3);
        Text_DrawGlyph(D_800E4680[1], arg1 + 0x90, arg2 + 0x18, 3);
        i = r->unk320[0].unk3A;
        if (i >= 1000) {
            i = 999;
        }
        func_800BF5CC(i, arg1 + 0xD0, arg2 + 0x18, 3);
        Text_DrawGlyph(D_800E4680[2], arg1 + 0xA8, arg2 + 0x18, 3);
        Text_DrawGlyph(D_800E4680[3], arg1 + 0xB8, arg2 + 0x18, 3);
        i = d->unk224;
        if (i > 999999) {
            i = 999999;
        }
        func_800BF5CC(i, arg1 + 0xF8, arg2 + 0x18, 6);
        Text_DrawGlyph(D_800E4680[4], arg1 + 0x128, arg2 + 0x18, 3);
        func_8001AF50(0, 0x60000000, arg1 - 0xA0, arg2 - 0x74, 0x140, 0x34, 0x96, 0x32, 0);
        func_80035360(D_800931F8, D_8005AC58[D_800972FC], 4);
    }
#else
    if (D_80084350.unk320[arg0].unk0 != 0) {
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 10; i++) {
            Text_DrawGlyph(D_80084350.unk320[arg0].unk4[i], arg1 + 0x10 + i * 8, arg2 + 8, 3);
        }
        k = D_80084350.unk320[arg0].unk1;
        if (k >= 10) {
            k -= 10;
        }
        k *= 3;
        t = D_800E46DC[(u8)(D_80084350.unk320[arg0].unk29 % 3)][D_80084350.unk320[arg0].unk28];
        if (t == 5) {
            k += 1;
        }
        if (t == 6) {
            k += 2;
        }
        for (i = 0; i < 12; i++) {
            Text_DrawGlyph(D_800DFA00[k][i], arg1 + 0x70 + i * 8, arg2 + 8, 3);
        }
        if (D_80084350.unk320[arg0].unk0 != 2) {
            k = D_800E46F0[(u8)(D_80084350.unk320[arg0].unk29 % 3)][D_80084350.unk320[arg0].unk28];
        } else {
            k = 7;
        }
        for (i = 0; i < 11; i++) {
            Text_DrawGlyph(D_800E45D0[k][i], arg1 + 0xE0 + i * 8, arg2 + 8, 3);
        }
        if (D_80084350.unk320[arg0].unk0 != 2) {
            i = D_80084350.unk320[arg0].unk24;
            if (i < 100) {
                func_800BF5CC(i, arg1 + 0x38, arg2 + 0x18, 3);
            } else {
                Text_DrawGlyph(0x470, arg1 + 0x40, arg2 + 0x18, 3);
            }
        } else {
            Text_DrawGlyph(8, arg1 + 0x40, arg2 + 0x18, 3);
        }
        Text_DrawGlyph(0x5C0, arg1 + 0x20, arg2 + 0x18, 3);
        Text_DrawGlyph(0x5C6, arg1 + 0x28, arg2 + 0x18, 3);
        Text_DrawGlyph(0x5C4, arg1 + 0x30, arg2 + 0x18, 3);
        d = &D_80084350;
        r = (Unk84350 *)((Rec *)d + arg0);
        i = r->unk320[0].unk36;
        if (i >= 100) {
            i = 99;
        }
        func_800BF5CC(i, arg1 + 0x70, arg2 + 0x18, 2);
        Text_DrawGlyph(0x5A8, arg1 + 0x80, arg2 + 0x18, 3);
        i = r->unk320[0].unk38;
        i /= 10;
        if (i >= 10) {
            i = 9;
        }
        func_800BF5CC(i, arg1 + 0x88, arg2 + 0x18, 1);
        Text_DrawGlyph(D_800E4680[1], arg1 + 0x90, arg2 + 0x18, 3);
        i = r->unk320[0].unk3A;
        if (i >= 1000) {
            i = 999;
        }
        func_800BF5CC(i, arg1 + 0xD0, arg2 + 0x18, 3);
        Text_DrawGlyph(0x5C7, arg1 + 0xB8, arg2 + 0x18, 3);
        Text_DrawGlyph(0x5CF, arg1 + 0xC0, arg2 + 0x18, 3);
        i = d->unk224;
        if (i > 999999) {
            i = 999999;
        }
        func_800BF5CC(i, arg1 + 0xF8, arg2 + 0x18, 6);
        Text_DrawGlyph(D_800E4680[4], arg1 + 0x128, arg2 + 0x18, 3);
        func_8001AF50(0, 0x60000000, arg1 - 0xA0, arg2 - 0x74, 0x140, 0x34, 0x96, 0x32, 0);
        func_80035360(D_800931F8, D_8005AC58[D_800972FC], 4);
    }
#endif
}
