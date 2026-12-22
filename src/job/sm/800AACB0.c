#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Num_SplitDigits(s32 *arg0, s32 *arg1);
void Text_DrawGlyph(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void func_80035610(void *arg0, void *arg1, s32 arg2);

void Text_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* The field names are the US offsets. The name at unk0 is shorter on JP,
 * so the fields after it are 0x10 lower. */
typedef struct {
#ifdef VERSION_JP
    /* 0x00 */ s16 unk0[12];
    /* 0x18 */ s32 unk28;
    /* 0x1C */ s32 unk2C;
    /* 0x20 */ s32 unk30;
    /* 0x24 */ s32 unk34;
    /* 0x28 */ u8 unk38[0x58];
#else
    /* 0x00 */ s16 unk0[20];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ u8 unk34[0x4C];
#endif
} Unk80;

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
} Unk4;

extern Unk80 D_800922F0[][15];
extern s32 gSaveListCursor[2];
extern s16 gMonthNames[][9];
#ifdef VERSION_JP
/* A JP-only text object (JP address). */
extern s16 D_800E0318_jp[];
#endif
extern Unk4 gDigitRects[];
extern Unk24 gSprites[];
extern s16 D_800972FC;
extern u8 gOt0[][20];

/* US 0x800AACB0 */
#ifdef VERSION_JP
/* The JP screen is laid out for JP text: a fixed 4-glyph label, three
 * values, and a name of 6 glyphs of 16 pixels. */
void Save_DrawFileInfo(s32 arg0) {
    s32 buf[8];
    s32 v;

    for (v = 0; v < 4; v++) {
        Text_DrawGlyph(D_800E0318_jp[v], (s16)(v * 32 + 0xA0), 0x80, 3);
    }
    Sprite_Set(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
    v = D_800922F0[arg0][gSaveListCursor[0] + gSaveListCursor[1]].unk28;
    Num_SplitDigits(&v, buf);
    for (v = 0; v < 4; v++) {
        gSprites[0].unk6 = 8;
        gSprites[0].unk4 = v * 8 - 0x20;
        gSprites[0].unkE = gDigitRects[buf[v + 4]].unk0;
        gSprites[0].unkF = gDigitRects[buf[v + 4]].unk2;
        func_80035610(&gSprites[0], gOt0[D_800972FC], 3);
    }
    v = D_800922F0[arg0][gSaveListCursor[0] + gSaveListCursor[1]].unk2C;
    Text_DrawNumber(v, 0xB0, 0x80, 2);
    v = D_800922F0[arg0][gSaveListCursor[0] + gSaveListCursor[1]].unk30;
    Text_DrawNumber(v, 0xD0, 0x80, 2);
    v = D_800922F0[arg0][gSaveListCursor[0] + gSaveListCursor[1]].unk34;
    Text_DrawNumber(v, 0xF0, 0x80, 2);
    for (v = 0; v < 6; v++) {
        Text_DrawGlyph(D_800922F0[arg0][gSaveListCursor[0] + gSaveListCursor[1]].unk0[v],
                      (s16)(v * 16 + 0x80), 0x90, 3);
    }
}
#else
void Save_DrawFileInfo(s32 arg0) {
    s32 buf[8];
    s32 v;
    s32 i;

    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    v = D_800922F0[arg0][gSaveListCursor[0] + gSaveListCursor[1]].unk2C - 1;
    for (i = 0; i < 9; i++) {
        Text_DrawGlyph(gMonthNames[v][i], (s16)(i * 8 + 0x80), 0x81, 3);
    }
    v = D_800922F0[arg0][gSaveListCursor[0] + gSaveListCursor[1]].unk30;
    Text_DrawNumber(v, 0xC8, 0x80, 2);
    Text_DrawGlyph(0x5AF, 0xD8, 0x7F, 3);
    Sprite_Set(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
    v = D_800922F0[arg0][gSaveListCursor[0] + gSaveListCursor[1]].unk28;
    Num_SplitDigits(&v, buf);
    for (v = 0; v < 4; v++) {
        gSprites[0].unk6 = 8;
        gSprites[0].unk4 = v * 8 + 0x48;
        gSprites[0].unkE = gDigitRects[buf[v + 4]].unk0;
        gSprites[0].unkF = gDigitRects[buf[v + 4]].unk2;
        func_80035610(&gSprites[0], gOt0[D_800972FC], 3);
    }
    for (v = 0; v < 10; v++) {
        Text_DrawGlyph(D_800922F0[arg0][gSaveListCursor[0] + gSaveListCursor[1]].unk0[v],
                      (s16)(v * 8 + 0x80), 0x90, 3);
    }
}
#endif
