#include "common.h"
#include "exe.h"

void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);

extern u8 gDragonClassTable[][6];
extern u8 gStageNameIndex[][6];
#ifdef VERSION_JP
extern s16 gSpeciesNames[][8];
extern s16 gStageNames[][3];
#else
extern s16 gSpeciesNames[][12];
extern s16 gStageNames[][11];
#endif
extern s16 D_800E4680[];

/* US 0x800A18AC */
void Dragon_DrawSummary(s32 arg0, s32 arg1, s32 arg2) {
    s32 i;
    s32 k;
    u8 t;
    SaveData *d;
    SaveData *r;

#ifdef VERSION_JP
    /* JP glyphs are 16 pixels wide, and JP reads more glyph codes from
     * D_800E4680. */
    if (gSave[0].unk320[arg0].unk0 != 0) {
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 6; i++) {
            Text_DrawGlyph(gSave[0].unk320[arg0].unk4[i], arg1 + 0x10 + i * 16, arg2 + 8, 3);
        }
        k = gSave[0].unk320[arg0].unk1;
        if (k >= 10) {
            k -= 10;
        }
        k *= 3;
        t = gDragonClassTable[(u8)(gSave[0].unk320[arg0].unk28[1] % 3)][gSave[0].unk320[arg0].unk28[0]];
        if (t == 5) {
            k += 1;
        }
        if (t == 6) {
            k += 2;
        }
        for (i = 0; i < 8; i++) {
            Text_DrawGlyph(gSpeciesNames[k][i], arg1 + 0x80 + i * 16, arg2 + 8, 3);
        }
        if (gSave[0].unk320[arg0].unk0 != 2) {
            k = gStageNameIndex[(u8)(gSave[0].unk320[arg0].unk28[1] % 3)][gSave[0].unk320[arg0].unk28[0]];
        } else {
            k = 7;
        }
        for (i = 0; i < 3; i++) {
            Text_DrawGlyph(gStageNames[k][i], arg1 + 0x100 + i * 16, arg2 + 8, 3);
        }
        if (gSave[0].unk320[arg0].unk0 != 2) {
            i = gSave[0].unk320[arg0].unk24[0];
            if (i < 100) {
                Text_DrawNumber(i, arg1 + 0x10, arg2 + 0x18, 3);
            } else {
                Text_DrawGlyph(0x470, arg1 + 0x18, arg2 + 0x18, 3);
            }
        } else {
            Text_DrawGlyph(8, arg1 + 0x18, arg2 + 0x18, 3);
        }
        Text_DrawGlyph(D_800E4680[0], arg1 + 0x28, arg2 + 0x18, 3);
        d = &gSave[0];
        r = (SaveData *)((DragonRec *)d + arg0);
        i = r->unk320[0].unk36;
        if (i >= 100) {
            i = 99;
        }
        Text_DrawNumber(i, arg1 + 0x70, arg2 + 0x18, 2);
        Text_DrawGlyph(0x5A8, arg1 + 0x80, arg2 + 0x18, 3);
        i = r->unk320[0].unk38;
        i /= 10;
        if (i >= 10) {
            i = 9;
        }
        Text_DrawNumber(i, arg1 + 0x88, arg2 + 0x18, 1);
        Text_DrawGlyph(D_800E4680[5], arg1 + 0x48, arg2 + 0x18, 3);
        Text_DrawGlyph(D_800E4680[6], arg1 + 0x58, arg2 + 0x18, 3);
        Text_DrawGlyph(D_800E4680[1], arg1 + 0x90, arg2 + 0x18, 3);
        i = r->unk320[0].unk3A;
        if (i >= 1000) {
            i = 999;
        }
        Text_DrawNumber(i, arg1 + 0xD0, arg2 + 0x18, 3);
        Text_DrawGlyph(D_800E4680[2], arg1 + 0xA8, arg2 + 0x18, 3);
        Text_DrawGlyph(D_800E4680[3], arg1 + 0xB8, arg2 + 0x18, 3);
        i = d->unk224;
        if (i > 999999) {
            i = 999999;
        }
        Text_DrawNumber(i, arg1 + 0xF8, arg2 + 0x18, 6);
        Text_DrawGlyph(D_800E4680[4], arg1 + 0x128, arg2 + 0x18, 3);
        Box_Set(0, 0x60000000, arg1 - 0xA0, arg2 - 0x74, 0x140, 0x34, 0x96, 0x32, 0);
        GsSortBoxFill(gBoxes, &gOt0[D_800972FC], 4);
    }
#else
    if (gSave[0].unk320[arg0].unk0 != 0) {
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 10; i++) {
            Text_DrawGlyph(gSave[0].unk320[arg0].unk4[i], arg1 + 0x10 + i * 8, arg2 + 8, 3);
        }
        k = gSave[0].unk320[arg0].unk1;
        if (k >= 10) {
            k -= 10;
        }
        k *= 3;
        t = gDragonClassTable[(u8)(gSave[0].unk320[arg0].unk28[1] % 3)][gSave[0].unk320[arg0].unk28[0]];
        if (t == 5) {
            k += 1;
        }
        if (t == 6) {
            k += 2;
        }
        for (i = 0; i < 12; i++) {
            Text_DrawGlyph(gSpeciesNames[k][i], arg1 + 0x70 + i * 8, arg2 + 8, 3);
        }
        if (gSave[0].unk320[arg0].unk0 != 2) {
            k = gStageNameIndex[(u8)(gSave[0].unk320[arg0].unk28[1] % 3)][gSave[0].unk320[arg0].unk28[0]];
        } else {
            k = 7;
        }
        for (i = 0; i < 11; i++) {
            Text_DrawGlyph(gStageNames[k][i], arg1 + 0xE0 + i * 8, arg2 + 8, 3);
        }
        if (gSave[0].unk320[arg0].unk0 != 2) {
            i = gSave[0].unk320[arg0].unk24[0];
            if (i < 100) {
                Text_DrawNumber(i, arg1 + 0x38, arg2 + 0x18, 3);
            } else {
                Text_DrawGlyph(0x470, arg1 + 0x40, arg2 + 0x18, 3);
            }
        } else {
            Text_DrawGlyph(8, arg1 + 0x40, arg2 + 0x18, 3);
        }
        Text_DrawGlyph(0x5C0, arg1 + 0x20, arg2 + 0x18, 3);
        Text_DrawGlyph(0x5C6, arg1 + 0x28, arg2 + 0x18, 3);
        Text_DrawGlyph(0x5C4, arg1 + 0x30, arg2 + 0x18, 3);
        d = &gSave[0];
        r = (SaveData *)((DragonRec *)d + arg0);
        i = r->unk320[0].unk36;
        if (i >= 100) {
            i = 99;
        }
        Text_DrawNumber(i, arg1 + 0x70, arg2 + 0x18, 2);
        Text_DrawGlyph(0x5A8, arg1 + 0x80, arg2 + 0x18, 3);
        i = r->unk320[0].unk38;
        i /= 10;
        if (i >= 10) {
            i = 9;
        }
        Text_DrawNumber(i, arg1 + 0x88, arg2 + 0x18, 1);
        Text_DrawGlyph(D_800E4680[1], arg1 + 0x90, arg2 + 0x18, 3);
        i = r->unk320[0].unk3A;
        if (i >= 1000) {
            i = 999;
        }
        Text_DrawNumber(i, arg1 + 0xD0, arg2 + 0x18, 3);
        Text_DrawGlyph(0x5C7, arg1 + 0xB8, arg2 + 0x18, 3);
        Text_DrawGlyph(0x5CF, arg1 + 0xC0, arg2 + 0x18, 3);
        i = d->unk224;
        if (i > 999999) {
            i = 999999;
        }
        Text_DrawNumber(i, arg1 + 0xF8, arg2 + 0x18, 6);
        Text_DrawGlyph(D_800E4680[4], arg1 + 0x128, arg2 + 0x18, 3);
        Box_Set(0, 0x60000000, arg1 - 0xA0, arg2 - 0x74, 0x140, 0x34, 0x96, 0x32, 0);
        GsSortBoxFill(gBoxes, &gOt0[D_800972FC], 4);
    }
#endif
}
