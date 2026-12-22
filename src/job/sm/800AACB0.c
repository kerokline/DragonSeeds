#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Num_SplitDigits(s32 *arg0, s32 *arg1);
void Text_DrawGlyph(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void GsSortSprite(void *arg0, void *arg1, s32 arg2);

void Text_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    /* 0x0 */ u8 unk0;
    /* 0x1 */ u8 unk1;
    /* 0x2 */ u8 unk2;
    /* 0x3 */ u8 unk3;
} Unk4;

extern s32 gSaveListCursor[2];
extern s16 gMonthNames[][9];
#ifdef VERSION_JP
/* A JP-only text object (JP address). */
extern s16 D_800E0318_jp[];
#endif
extern Unk4 gDigitRects[];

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
        gSprites[0].y = 8;
        gSprites[0].x = v * 8 - 0x20;
        gSprites[0].u = gDigitRects[buf[v + 4]].unk0;
        gSprites[0].v = gDigitRects[buf[v + 4]].unk2;
        GsSortSprite(&gSprites[0], &gOt0[D_800972FC], 3);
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
        gSprites[0].y = 8;
        gSprites[0].x = v * 8 + 0x48;
        gSprites[0].u = gDigitRects[buf[v + 4]].unk0;
        gSprites[0].v = gDigitRects[buf[v + 4]].unk2;
        GsSortSprite(&gSprites[0], &gOt0[D_800972FC], 3);
    }
    for (v = 0; v < 10; v++) {
        Text_DrawGlyph(D_800922F0[arg0][gSaveListCursor[0] + gSaveListCursor[1]].unk0[v],
                      (s16)(v * 8 + 0x80), 0x90, 3);
    }
}
#endif
