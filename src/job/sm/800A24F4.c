#include "common.h"

typedef struct {
    /* 0x00 */ u8 unk0;
#ifdef VERSION_JP
    /* 0x01 */ u8 unk1[0x51];
#else
    /* 0x01 */ u8 unk1[0x61];
#endif
    /* 0x62 */ s16 unk62;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ u8 unk66[9];
    /* 0x6F */ u8 unk6F;
    /* 0x70 */ u8 unk70[5];
    /* 0x75 */ u8 unk75;
    /* 0x76 */ u8 unk76[0xC];
} Rec;

typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x310];
#else
    /* 0x000 */ u8 unk0[0x320];
#endif
    /* 0x320 */ Rec unk320[1];
} Unk84350;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
} Stat;

/* JP draws fewer, wider glyphs (measured against the JP twin). The
 * VERSION_JP Rec fields are at 0x10 less from unk62 on. */
#ifdef VERSION_JP
#define HEAD_COLS 5
#define HEAD_W 16
#define NAME_COLS 8
#define NAME_W 12
#define NONE_COLS 4
#define LOW_R 0x80
#define LOW_G 0x28
#define LOW_B 0x28
#else
#define HEAD_COLS 9
#define HEAD_W 8
#define NAME_COLS 12
#define NAME_W 8
#define NONE_COLS 8
#define LOW_R 0xFF
#define LOW_G 0x80
#define LOW_B 0
#endif

void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_800BF5CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_80035360(void *arg0, void *arg1, s32 arg2);

extern Unk84350 gSave;
extern s16 D_800E47B8[][HEAD_COLS];
extern s16 D_800E4848[];
extern s16 gWeaponNames[][NAME_COLS];
extern s16 gReflectorNames[][NAME_COLS];
extern s16 D_800E4E78[];
extern Stat gWeaponStats[];
extern Stat gReflectorStats[];
extern u8 D_800931F8[];
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];

/* US 0x800A24F4 */
void func_800A24F4(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 j;
    s32 a70;
    s32 a78;
    Unk84350 *d;
    Unk84350 *r;

    if (gSave.unk320[arg0].unk0 != 0) {
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 8; i++) {
            if (i >= 6) {
                Text_SetGlyphStyle(0, LOW_R, LOW_G, LOW_B, 0, 0, 0x1000, 0x1000, 0);
            }
            for (j = 0; j < HEAD_COLS; j++) {
                Text_DrawGlyph(D_800E47B8[i][j], arg1 + 8 + j * HEAD_W, arg2 + 0x18 + i * 16, 3);
            }
        }
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 8; i++) {
            if (i >= 6) {
                Text_SetGlyphStyle(0, LOW_R, LOW_G, LOW_B, 0, 0, 0x1000, 0x1000, 0);
            }
            Text_DrawGlyph(D_800E4848[i], arg1 + 0x88, arg2 + 0x18 + i * 16, 3);
        }
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        i = gSave.unk320[arg0].unk6F;
        if (i < 100) {
            if (i & 1) {
                Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
            } else {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            }
            for (j = 0; j < NAME_COLS; j++) {
                Text_DrawGlyph(gWeaponNames[i][j], arg1 + 8 + j * NAME_W, arg2 + 8, 3);
            }
        } else {
            for (j = 0; j < NONE_COLS; j++) {
                Text_DrawGlyph(D_800E4E78[j], arg1 + 8 + j * NAME_W, arg2 + 8, 3);
            }
            i = 100;
        }
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        func_800BF5CC(gWeaponStats[i].unk2, arg1 + 0x70, arg2 + 0x18, 3);
        j = gWeaponStats[i].unk6;
        if (j < 0) {
            j = -j;
            Text_DrawGlyph(0x4DA, arg1 + 0x60, arg2 + 0x28, 3);
        }
        func_800BF5CC(j, arg1 + 0x68, arg2 + 0x28, 2);
        Text_DrawGlyph(0x5A8, arg1 + 0x78, arg2 + 0x28, 3);
        j = gWeaponStats[i].unk8;
        j /= 10;
        func_800BF5CC(j, arg1 + 0x80, arg2 + 0x28, 1);
        i = gSave.unk320[arg0].unk75;
        if (i < 78) {
            if (i & 1) {
                Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
            } else {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            }
            for (j = 0; j < NAME_COLS; j++) {
                Text_DrawGlyph(gReflectorNames[i][j], arg1 + 8 + j * NAME_W, arg2 + 0x38, 3);
            }
        } else {
            for (j = 0; j < NONE_COLS; j++) {
                Text_DrawGlyph(D_800E4E78[j], arg1 + 8 + j * NAME_W, arg2 + 0x38, 3);
            }
            i = 78;
        }
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        a78 = arg1 + 0x78;
        func_800BF5CC(gReflectorStats[i].unk4, a78, arg2 + 0x48, 2);
        a70 = arg1 + 0x70;
        func_800BF5CC(gReflectorStats[i].unk2, a70, arg2 + 0x58, 3);
        j = gReflectorStats[i].unk6;
        if (j < 0) {
            j = -j;
            Text_DrawGlyph(0x4DA, arg1 + 0x60, arg2 + 0x68, 3);
        }
        func_800BF5CC(j, arg1 + 0x68, arg2 + 0x68, 2);
        Text_DrawGlyph(0x5A8, a78, arg2 + 0x68, 3);
        j = gReflectorStats[i].unk8;
        j /= 10;
        func_800BF5CC(j, arg1 + 0x80, arg2 + 0x68, 1);
        d = &gSave;
        r = (Unk84350 *)((Rec *)d + arg0);
        j = r->unk320[0].unk64;
        if (j >= 1000) {
            j = 999;
        }
        func_800BF5CC(j, a70, arg2 + 0x78, 3);
        j = r->unk320[0].unk62;
        if (j >= 100) {
            j = 99;
        }
        func_800BF5CC(j, a78, arg2 + 0x88, 2);
        func_8001AF50(0, 0x60000000, arg1 - 0x9C, arg2 - 0x74, 0x98, 0x98, 0x96, 0x32, 0);
        func_80035360(D_800931F8, D_8005AC58[D_800972FC], 4);
    }
}
