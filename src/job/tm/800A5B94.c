#include "common.h"
#include "exe.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} D_800A81C4_t;

extern D_800A81C4_t D_800A81C4[];
#ifdef VERSION_JP
extern s16 gSpeciesNames[][8];
extern s16 gTypeNames[][2];
extern s16 D_800A8A84[][4];
extern s16 gWeaponNames[][8];
extern s16 gReflectorNames[][8];
#else
extern s16 gSpeciesNames[][12];
extern s16 gTypeNames[][7];
extern s16 D_800A8A84[][7];
extern s16 gWeaponNames[][12];
extern s16 gReflectorNames[][12];
#endif

void Text_SetGlyphStyle(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* US 0x800A5B94 (JOB/TM.X) */
#ifdef VERSION_JP
/* JP 0x800A3D88: JP draws other text: 6 name glyphs 16 pixels wide, 5
   glyphs from the first table, one glyph and glyph 0x4AB from the second
   table, rows of 4 glyphs and of 8 glyphs 12 pixels wide, and no length
   table. */
void Dragon_DrawStats(s32 arg0, s32 arg1) {
    s32 d;
    s32 e;
    s32 i;
    s32 j;
    s32 n;
    s32 v;

    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 6; i++) {
        Text_DrawGlyph(gSave[arg0].unk320[arg1].unk4[i], i * 16 + 0x20 + arg0 * 160, 0x60, 3);
    }
    /* REFACTOR(weight): a loop that runs once raises the use count of i. It then
       ranks between the two values of the row loop below, and gets s2. */
    do {
        n = gSave[arg0].unk320[arg1].unk1;
        if (n >= 10) {
            n -= 10;
        }
        n *= 3;
        for (i = 0; i < 5; i++) {
            Text_DrawGlyph(gSpeciesNames[n][i], i * 16 + 0x10 + arg0 * 160, 0x70, 3);
        }
    } while (0);
    Text_DrawGlyph(0x5A7, arg0 * 160 + 0x60, 0x70, 3);
    n = gSave[arg0].unk320[arg1].unk2;
    Text_DrawGlyph(gTypeNames[n][0], arg0 * 160 + 0x70, 0x70, 3);
    Text_DrawGlyph(0x4AB, arg0 * 160 + 0x80, 0x70, 3);
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(D_800A8A84[j][i], arg0 * 160 + (s16)(i * 16 + 0x10), j * 16 + 0x80, 3);
        }
    }
    Text_DrawNumber(gSave[arg0].unk320[arg1].unk3A, arg0 * 160 + 0x58, 0x80, 3);
    Text_DrawNumber(gSave[arg0].unk320[arg1].unk42, arg0 * 160 + 0x58, 0x90, 3);
    Text_DrawNumber(gSave[arg0].unk320[arg1].unk46, arg0 * 160 + 0x58, 0xA0, 3);
    Text_DrawGlyph(0x5A7, arg0 * 160 + 0x74, 0xA0, 3);
    Text_DrawNumber(gSave[arg0].unk320[arg1].unk60, arg0 * 160 + 0x80, 0xA0, 2);
    Text_DrawNumber(gSave[arg0].unk320[arg1].unk3E, arg0 * 160 + 0x58, 0xB0, 3);
    v = gSave[arg0].unk320[arg1].unk6F[0].unk0;
    if (v < 100) {
        if (v & 1) {
            Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
        } else {
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        }
        for (d = 0; d < 8; d++) {
            Text_DrawGlyph(gWeaponNames[v][d], d * 12 + 0x20 + arg0 * 160, 0xC0, 3);
        }
    }
    v = gSave[arg0].unk320[arg1].unk6F[1].unk0;
    if (v < 78) {
        if (v & 1) {
            Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
        } else {
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        }
        for (e = 0; e < 8; e++) {
            Text_DrawGlyph(gReflectorNames[v][e], e * 12 + 0x20 + arg0 * 160, 0xD0, 3);
        }
    }
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
}
#else
void Dragon_DrawStats(s32 arg0, s32 arg1) {
    s32 i;
    s32 j;
    s32 n;
    s32 v;
    s32 w;

    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 10; i++) {
        Text_DrawGlyph(gSave[arg0].unk320[arg1].unk4[i], i * 8 + 0x28 + arg0 * 160, 0x60, 3);
    }
    n = gSave[arg0].unk320[arg1].unk1;
    if (n >= 10) {
        n -= 10;
    }
    n *= 3;
    for (i = 0; i < D_800A81C4[n].unk2; i++) {
        Text_DrawGlyph(gSpeciesNames[n][i], D_800A81C4[n].unk0 + 0x10 + i * 8 + arg0 * 160, 0x70, 3);
    }
    Text_DrawGlyph(0x5A7, D_800A81C4[n].unk0 + (s16)(D_800A81C4[n].unk2 * 8 + 0x10) + arg0 * 160, 0x70, 3);
    w = gSave[arg0].unk320[arg1].unk2;
    for (i = 0; i < 4; i++) {
        Text_DrawGlyph(gTypeNames[w][i], D_800A81C4[n].unk0 + (s16)(D_800A81C4[n].unk2 * 8 + 0x10) + (s16)(i * 8 + 8) + arg0 * 160, 0x70, 3);
    }
    for (j = 0; j < 4; j++) {
        for (i = 0; i < 7; i++) {
            Text_DrawGlyph(D_800A8A84[j][i], arg0 * 160 + (s16)(i * 8 + 0x10), j * 16 + 0x80, 3);
        }
    }
    Text_DrawNumber(gSave[arg0].unk320[arg1].unk3A, arg0 * 160 + 0x58, 0x80, 3);
    Text_DrawNumber(gSave[arg0].unk320[arg1].unk42, arg0 * 160 + 0x58, 0x90, 3);
    Text_DrawNumber(gSave[arg0].unk320[arg1].unk46, arg0 * 160 + 0x58, 0xA0, 3);
    Text_DrawGlyph(0x5A7, arg0 * 160 + 0x74, 0xA0, 3);
    Text_DrawNumber(gSave[arg0].unk320[arg1].unk60, arg0 * 160 + 0x80, 0xA0, 2);
    Text_DrawNumber(gSave[arg0].unk320[arg1].unk3E, arg0 * 160 + 0x58, 0xB0, 3);
    v = gSave[arg0].unk320[arg1].unk6F[0].unk0;
    if (v < 100) {
        if (v & 1) {
            Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
        } else {
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        }
        for (i = 0; i < 12; i++) {
            Text_DrawGlyph(gWeaponNames[v][i], i * 8 + 0x20 + arg0 * 160, 0xC0, 3);
        }
    }
    v = gSave[arg0].unk320[arg1].unk6F[1].unk0;
    if (v < 78) {
        if (v & 1) {
            Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
        } else {
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        }
        for (i = 0; i < 12; i++) {
            Text_DrawGlyph(gReflectorNames[v][i], i * 8 + 0x20 + arg0 * 160, 0xD0, 3);
        }
    }
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
}
#endif
