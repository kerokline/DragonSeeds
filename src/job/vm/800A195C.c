/* Duel_RunWagerPanel, JOB/VM.X US 0x800A195C. */
#include "common.h"

/* JP (JP disc) draws other text: names of 6 glyphs 16 pixels wide, and lines
   of glyphs 12 pixels wide. The pad masks are the ones of 800A2F60.c in
   JOB/TM.X. */
#ifdef VERSION_JP
#define PAD_OK 0x20
#define PAD_BACK 0x40
#define NAME_LEN 6
#define NAME_GLYPH_W 16
#define NAME_X 0x20
#define EMPTY_LEN 10
#define EMPTY_X 0x1C
#define LINE_GLYPH_W 12
#define KIND_LEN 8
#define COLOR_LEN 2
#define LABEL_LEN 6
#define LABEL_GLYPH_W 16
#define LABEL_DX(j) (s16)((j) * 16 - 8)
#define NONE_LEN 11
#define ITEM_LEN 8
#define END_LEN 6
#define END_GLYPH_W 16
#define PARTS_X -8
#define PARTS_MARK_X 0x48
#define SKILL_X -8
#define SKILL_MARK_X 0x58
#define SKILL_LEFT_X 0x10
#define SKILL_RIGHT_X 0x88
#else
#define PAD_OK 0x40
#define PAD_BACK 0x10
#define NAME_LEN 10
#define NAME_GLYPH_W 8
#define NAME_X 0x28
#define EMPTY_LEN 16
#define EMPTY_X 0x10
#define LINE_GLYPH_W 8
#define KIND_LEN 12
#define COLOR_LEN 7
#define LABEL_LEN 9
#define LABEL_GLYPH_W 8
#define LABEL_DX(j) ((j) - 1) * 8
#define NONE_LEN 16
#define ITEM_LEN 12
#define END_LEN 10
#define END_GLYPH_W 8
#define PARTS_X 0x10
#define PARTS_MARK_X 0x40
#define SKILL_X 8
#define SKILL_MARK_X 0x50
#define SKILL_LEFT_X 0x18
#define SKILL_RIGHT_X 0x80
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4[NAME_LEN];
#ifdef VERSION_JP
    u8 unk10[0x5F - 0x10];
#else
    u8 unk18[0x6F - 0x18];
#endif
    u8 unk6F;
    u8 unk70[5];
    u8 unk75;
    u8 unk76[0x82 - 0x76];
} Rec;

typedef struct {
#ifdef VERSION_JP
    u8 unk0[0x214];
#else
    u8 unk0[0x224];
#endif
    s32 money;
    u8 unk228[0x239 - 0x228];
    u8 unk239[100];
    u8 unk29D[78];
    u8 unk2EB[0x320 - 0x2EB];
#ifdef VERSION_JP
    Rec rec[18];
    u8 padB14[0xD80 - 0xB14];
#else
    Rec rec[25];
    u8 padFD2[0x2E];
#endif
} Save;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} State;

typedef struct {
    s16 unk0;
    s16 unk2;
} D_800AA6AC_t;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Rect6;

typedef struct {
    u8 pad0[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 pad17[0x24 - 0x17];
} Sprite;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[4];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
} Sprite10;

typedef struct {
    u8 unk0[20];
} S20;

extern s32 gPadPressed;
extern s32 gPad2Pressed;
extern s32 gPadRepeat;
extern s32 gPad2Repeat;
extern State gDuelWagers[];
extern s32 gDuelCursors[][16];
extern Save gSave[];
extern D_800AA6AC_t D_800AA6AC[];
extern s16 gSpeciesNames[][KIND_LEN];
extern s16 gTypeNames[][COLOR_LEN];
extern s16 D_800AADD8[];
extern s16 D_800AADF8[];
extern s16 D_800AAE18[];
extern s16 D_800AAE38[][LABEL_LEN];
extern s16 D_800AAE94[];
extern s16 D_800AAE96[];
extern s16 D_800AAEA0[];
extern s16 D_800AAEA8[];
extern s16 D_800AAEBC[];
#ifdef VERSION_JP
extern s16 D_800AAEDC[][NONE_LEN];
#else
extern s16 D_800AAEDC[];
#endif
extern s16 D_800AAEFC[];
extern s32 D_800AAF1C[];
extern s32 D_800AAF28[];
extern s32 D_800AAF34[];
extern s32 D_800AAF40[];
extern s16 gWeaponNames[][ITEM_LEN];
extern s16 gReflectorNames[][ITEM_LEN];
extern Rect6 gMenuButtons[];
extern s32 gFrameCount;
extern u8 D_80092194[];
extern S20 gOt0[];
extern S20 gOt2[];
extern s16 D_800972FC;
extern Sprite gSprites[];
extern Sprite10 gBoxes[];

void Snd_PlaySe(s32 arg0);
void Text_SetGlyphStyle(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Menu_MoveListCursor(s32, s32, s32, s32 *, s32 *);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Box_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80035610(void *, S20 *, s32);
void func_80035360(void *, S20 *, s32);
void Text_DrawNumberWide(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Dragon_DrawName(s32 arg0, s32 arg1);
void Menu_DrawFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

#define HIGHLIGHT(off)                              \
    {                                               \
        s32 t;                                      \
                                                    \
        t = gFrameCount * 8;                         \
        i = t & 0xFF;                               \
        j = 1;                                      \
        if (t & 0x80) {                             \
            n = 0x11F - i;                          \
        } else {                                    \
            n = i + 0x20;                           \
        }                                           \
        gBoxes[j].unk6 = gDuelCursors[arg1][0] * 16 + (off); \
        gBoxes[j].unkC = n;                     \
        gBoxes[j].unkD = n;                     \
        gBoxes[j].unkE = n;                     \
    }                                               \
    func_80035360(&gBoxes[1], &gOt0[D_800972FC], 4)

#define ARROW(x, y, v)                                                               \
    Sprite_Set(1, 0, 0x300, 0x100, 0, x, y, 8, 8, 0xD8, v, 0x380, 0x1E4);         \
    func_80035610(D_80092194, &gOt0[D_800972FC], 3)

/* US 0x800A195C (JOB/VM.X) */
s32 Duel_RunWagerPanel(s32 arg0, s32 arg1) {
    s32 rows;
    s32 pad;
    s32 ret;
    s32 pad2;
    s32 sel;
    s32 empty;
    s32 i;
    s32 j;
    s32 n;
    s32 x;
    u8 list[100];

    ret = 0;
    if (arg0 != 0) {
        pad = 0;
        pad2 = 0;
    } else if (arg1 == 0) {
        pad = gPadPressed;
        pad2 = gPadRepeat;
    } else {
        pad = gPad2Pressed;
        pad2 = gPad2Repeat;
    }
    switch (gDuelWagers[arg1].unk8) {
    case 0:
        gDuelCursors[arg1][0] = 0;
        gDuelCursors[arg1][1] = 0;
        gDuelCursors[arg1][2] = 0;
        gDuelCursors[arg1][3] = 0;
        gDuelWagers[arg1].unk8++;
    case 1:
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        Menu_MoveListCursor(4, pad2, 0x11, &gDuelCursors[arg1][0], &gDuelCursors[arg1][0] + 1);
        sel = gDuelCursors[arg1][0] + gDuelCursors[arg1][1];
        if (gSave[arg1].rec[sel].unk0 == 0) {
            empty = 1;
        } else if (gSave[arg1].rec[sel].unk6F >= 100 || gSave[arg1].rec[sel].unk75 >= 78) {
            empty = 2;
        } else if (gSave[arg1].rec[sel].unk3 == 0) {
            empty = 3;
        } else {
            empty = 0;
        }
        if (pad & PAD_OK) {
            if (empty == 0) {
                Snd_PlaySe(1);
                gDuelWagers[arg1].unk8++;
            } else {
                Snd_PlaySe(4);
            }
        }
        {
            s32 t;

            t = 0x11 - gDuelCursors[arg1][1];
            rows = 4;
            if (t < 5) {
                rows = t;
            }
        }
        for (i = gDuelCursors[arg1][1]; i < gDuelCursors[arg1][1] + rows; i++) {
            if (gSave[arg1].rec[i].unk0 != 0) {
                for (j = 0; j < NAME_LEN; j++) {
                    Text_DrawGlyph(gSave[arg1].rec[i].unk4[j], j * NAME_GLYPH_W + NAME_X + arg1 * 160,
                                   (i - gDuelCursors[arg1][1]) * 16 + 0x68, 3);
                }
            }
        }
        switch (empty) {
        case 1:
            for (j = 0; j < EMPTY_LEN; j++) {
                Text_DrawGlyph(D_800AADD8[j], j * LINE_GLYPH_W + EMPTY_X + arg1 * 160, 0xC0, 3);
            }
            break;
        case 2:
            for (j = 0; j < EMPTY_LEN; j++) {
                Text_DrawGlyph(D_800AADF8[j], j * LINE_GLYPH_W + EMPTY_X + arg1 * 160, 0xC0, 3);
            }
            break;
        case 3:
            for (j = 0; j < EMPTY_LEN; j++) {
                Text_DrawGlyph(D_800AAE18[j], j * LINE_GLYPH_W + EMPTY_X + arg1 * 160, 0xC0, 3);
            }
            break;
        case 0:
        default:
            n = gSave[arg1].rec[sel].unk1;
            if (n >= 10) {
                n -= 10;
            }
            n *= 3;
#ifdef VERSION_JP
            for (j = 0; j < 5; j++) {
                Text_DrawGlyph(gSpeciesNames[n][j], j * 16 + 0x10 + arg1 * 160, 0xC0, 3);
            }
            Text_DrawGlyph(0x5A7, arg1 * 160 + 0x60, 0xC0, 3);
            n = gSave[arg1].rec[sel].unk2;
            Text_DrawGlyph(gTypeNames[n][0], arg1 * 160 + 0x70, 0xC0, 3);
            Text_DrawGlyph(0x4AB, arg1 * 160 + 0x80, 0xC0, 3);
#else
            for (j = 0; j < D_800AA6AC[n].unk2; j++) {
                Text_DrawGlyph(gSpeciesNames[n][j], D_800AA6AC[n].unk0 + 0x10 + j * 8 + arg1 * 160, 0xC0, 3);
            }
            Text_DrawGlyph(0x5A7, D_800AA6AC[n].unk0 + (s16)(D_800AA6AC[n].unk2 * 8 + 0x10) + arg1 * 160, 0xC0, 3);
            rows = gSave[arg1].rec[sel].unk2;
            for (j = 0; j < 4; j++) {
                Text_DrawGlyph(gTypeNames[rows][j], D_800AA6AC[n].unk0 + (s16)(D_800AA6AC[n].unk2 * 8 + 0x10) + (s16)(j * 8 + 8) + arg1 * 160, 0xC0, 3);
            }
#endif
            break;
        }
        if ((j = gFrameCount & 8) == 0) {
            if (gDuelCursors[arg1][1] > 0) {
                ARROW(arg1 * 160 + 0x48, 0x60, 0x90);
            }
            if (gDuelCursors[arg1][1] + 4 < 0x11) {
                ARROW(arg1 * 160 + 0x48, 0xA8, 0x98);
            }
        }
        Box_Set(1, 0x50000000, arg1 * 160 - 0x80, -0x78, 0x60, 0x10, 0x96, 0x32, 0);
        HIGHLIGHT(-0x10);
        break;
    case 2:
        gDuelWagers[arg1].unk18 = gDuelCursors[arg1][0] + gDuelCursors[arg1][1];
        gDuelWagers[arg1].unk8++;
    case 3:
        gDuelWagers[arg1].unk8++;
    case 4:
        gDuelCursors[arg1][0] = 0;
        gDuelWagers[arg1].unk8++;
    case 5:
        if (pad & PAD_OK) {
            Snd_PlaySe(1);
            switch (gDuelCursors[arg1][0]) {
            case 0:
                gDuelWagers[arg1].unk20 = 0;
                gDuelWagers[arg1].unk8 = 6;
                break;
            case 1:
                gDuelWagers[arg1].unk20 = 1;
                gDuelWagers[arg1].unk8 = 8;
                break;
            case 2:
                gDuelWagers[arg1].unk20 = 2;
                gDuelWagers[arg1].unk8 = 10;
                break;
            default:
                gDuelWagers[arg1].unk8 = 0;
                break;
            }
        } else if (pad & PAD_BACK) {
            Snd_PlaySe(4);
            gDuelWagers[arg1].unk8 = 0;
        } else if (pad2 & 0x1000) {
            Snd_PlaySe(0);
            gDuelCursors[arg1][0]--;
        } else if (pad2 & 0x4000) {
            Snd_PlaySe(0);
            gDuelCursors[arg1][0]++;
        }
        gDuelCursors[arg1][0] &= 3;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < LABEL_LEN; j++) {
                Text_DrawGlyph(D_800AAE38[i][j], D_800AAE94[i] + j * LABEL_GLYPH_W + arg1 * 160, i * 16 + 0x88, 3);
            }
        }
        Box_Set(1, 0x50000000, arg1 * 160 - 0x80, -0x78, 0x60, 0x10, 0x96, 0x32, 0);
        HIGHLIGHT(0x10);
        Dragon_DrawName(arg1, gDuelWagers[arg1].unk18);
        break;
    case 6:
        i = 0;
        for (j = 0; j < 100; j++) {
            if (gSave[arg1].unk239[j] != 0) {
                i = 1;
                break;
            }
        }
        if (i != 0) {
            gDuelWagers[arg1].unk24 = 0;
        } else {
            gDuelWagers[arg1].unk24 = -1;
        }
        for (j = 0; j < 15; j++) {
            gDuelCursors[arg1][j] = 0;
        }
        gDuelWagers[arg1].unk8++;
    case 7:
        if (gDuelWagers[arg1].unk24 < 0) {
            for (j = 0; j < NONE_LEN; j++) {
                Text_DrawGlyph(D_800AAEBC[j], j * LINE_GLYPH_W + 0x1C + arg1 * 160, 0xC0, 3);
            }
            if (pad & (PAD_OK | PAD_BACK)) {
                Snd_PlaySe(4);
                gDuelWagers[arg1].unk8 = 4;
            }
        } else {
            if (pad2 & 0x2000) {
                Snd_PlaySe(0);
                gDuelCursors[arg1][4]++;
                if (gDuelCursors[arg1][4] >= 3) {
                    gDuelCursors[arg1][4] = 0;
                }
            } else if (pad2 & 0x8000) {
                Snd_PlaySe(0);
                gDuelCursors[arg1][4]--;
                if (gDuelCursors[arg1][4] < 0) {
                    gDuelCursors[arg1][4] = 2;
                }
            }
            gDuelCursors[arg1][0] = gDuelCursors[arg1][gDuelCursors[arg1][4] * 2 + 8];
            gDuelCursors[arg1][1] = gDuelCursors[arg1][gDuelCursors[arg1][4] * 2 + 9];
            gDuelCursors[arg1][3] = 0;
            for (j = D_800AAF34[gDuelCursors[arg1][4]];
                 j < D_800AAF34[gDuelCursors[arg1][4]] + D_800AAF1C[gDuelCursors[arg1][4]]; j++) {
                if (gSave[arg1].unk239[j] != 0) {
                    list[gDuelCursors[arg1][3]] = j;
                    gDuelCursors[arg1][3]++;
                }
            }
            if (pad & PAD_BACK) {
                Snd_PlaySe(4);
                gDuelWagers[arg1].unk8 = 4;
            } else if (pad & PAD_OK) {
                if (gDuelCursors[arg1][3] > 0) {
                    Snd_PlaySe(1);
                    gDuelWagers[arg1].unk24 = list[gDuelCursors[arg1][0] + gDuelCursors[arg1][1]];
                    gDuelWagers[arg1].unk8 = 12;
                } else {
                    Snd_PlaySe(4);
                }
            } else {
                Menu_MoveListCursor(4, pad2, gDuelCursors[arg1][3], &gDuelCursors[arg1][0], &gDuelCursors[arg1][0] + 1);
            }
            gDuelCursors[arg1][gDuelCursors[arg1][4] * 2 + 8] = gDuelCursors[arg1][0];
            gDuelCursors[arg1][gDuelCursors[arg1][4] * 2 + 9] = gDuelCursors[arg1][1];
            for (j = 0; j < LABEL_LEN; j++) {
                Text_DrawGlyph(D_800AAE38[0][j], D_800AAE94[0] + PARTS_X + j * LABEL_GLYPH_W + arg1 * 160, 0x80, 3);
            }
            Text_DrawGlyph(D_800AAEA0[gDuelCursors[arg1][4]], D_800AAE96[0] + arg1 * 160 + PARTS_MARK_X, 0x80, 3);
            if ((j = gFrameCount & 8) == 0) {
                Sprite_Set(3, 0, 0x300, 0x100, 0, arg1 * 160 + 0x20, 0x84, 8, 8, 0xD8, 0x80, 0x380, 0x1E4);
                func_80035610(&gSprites[3], &gOt0[D_800972FC], 4);
                Sprite_Set(3, 0, 0x300, 0x100, 0, arg1 * 160 + 0x78, 0x84, 8, 8, 0xD8, 0x88, 0x380, 0x1E4);
                func_80035610(&gSprites[3], &gOt0[D_800972FC], 4);
            }
            {
                s32 t;

                t = gDuelCursors[arg1][3] - gDuelCursors[arg1][1];
                rows = 4;
                if (t < 5) {
                    rows = t;
                }
            }
            for (i = gDuelCursors[arg1][1]; i < gDuelCursors[arg1][1] + rows; i++) {
                if (list[i] & 1) {
                    Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
                } else {
                    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
                }
                n = list[i];
                for (j = 0; j < ITEM_LEN; j++) {
                    Text_DrawGlyph(gWeaponNames[n][j], j * LINE_GLYPH_W + 0x20 + arg1 * 160,
                                   i * 16 + 0x98 - gDuelCursors[arg1][1] * 16, 3);
                }
            }
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            if ((j = gFrameCount & 8) == 0) {
                if (gDuelCursors[arg1][1] > 0) {
                    ARROW(arg1 * 160 + 0x48, 0x90, 0x90);
                }
                if (gDuelCursors[arg1][1] + 4 <= gDuelCursors[arg1][3] - 1) {
                    Sprite_Set(1, 0, 0x300, 0x100, 0, arg1 * 160 + 0x48, 0xD8, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
                    func_80035610(D_80092194, &gOt0[D_800972FC], 3);
                }
            }
            if (gDuelCursors[arg1][3] > 0) {
                Box_Set(1, 0x50000000, arg1 * 160 - 0x80, -0x78, 0x60, 0x10, 0x96, 0x32, 0);
                HIGHLIGHT(0x20);
            }
        }
        Dragon_DrawName(arg1, gDuelWagers[arg1].unk18);
        break;
    case 8:
        i = 0;
        for (j = 0; j < 78; j++) {
            if (gSave[arg1].unk29D[j] != 0) {
                i = 1;
                break;
            }
        }
        if (i != 0) {
            gDuelWagers[arg1].unk24 = 0;
        } else {
            gDuelWagers[arg1].unk24 = -1;
        }
        for (j = 0; j < 15; j++) {
            gDuelCursors[arg1][j] = 0;
        }
        gDuelWagers[arg1].unk8++;
    case 9:
        if (gDuelWagers[arg1].unk24 < 0) {
#ifdef VERSION_JP
            for (i = 0; i < 2; i++) {
                for (j = 0; j < NONE_LEN; j++) {
                    Text_DrawGlyph(D_800AAEDC[i][j], j * LINE_GLYPH_W + 0x1C + arg1 * 160, i * 16 + 0xB0, 3);
                }
            }
#else
            for (j = 0; j < 16; j++) {
                Text_DrawGlyph(D_800AAEDC[j], j * 8 + 0x1C + arg1 * 160, 0xB0, 3);
            }
#endif
            if (pad & (PAD_OK | PAD_BACK)) {
                Snd_PlaySe(4);
                gDuelWagers[arg1].unk8 = 4;
            }
        } else {
            if (pad2 & 0x2000) {
                Snd_PlaySe(0);
                gDuelCursors[arg1][4]++;
                if (gDuelCursors[arg1][4] >= 3) {
                    gDuelCursors[arg1][4] = 0;
                }
            } else if (pad2 & 0x8000) {
                Snd_PlaySe(0);
                gDuelCursors[arg1][4]--;
                if (gDuelCursors[arg1][4] < 0) {
                    gDuelCursors[arg1][4] = 2;
                }
            }
            gDuelCursors[arg1][0] = gDuelCursors[arg1][gDuelCursors[arg1][4] * 2 + 8];
            gDuelCursors[arg1][1] = gDuelCursors[arg1][gDuelCursors[arg1][4] * 2 + 9];
            gDuelCursors[arg1][3] = 0;
            for (j = D_800AAF40[gDuelCursors[arg1][4]];
                 j < D_800AAF40[gDuelCursors[arg1][4]] + D_800AAF28[gDuelCursors[arg1][4]]; j++) {
                if (gSave[arg1].unk29D[j] != 0) {
                    list[gDuelCursors[arg1][3]] = j;
                    gDuelCursors[arg1][3]++;
                }
            }
            if (pad & PAD_BACK) {
                Snd_PlaySe(4);
                gDuelWagers[arg1].unk8 = 4;
            } else if (pad & PAD_OK) {
                if (gDuelCursors[arg1][3] > 0) {
                    Snd_PlaySe(1);
                    gDuelWagers[arg1].unk24 = list[gDuelCursors[arg1][0] + gDuelCursors[arg1][1]];
                    gDuelWagers[arg1].unk8 = 12;
                } else {
                    Snd_PlaySe(4);
                }
            } else {
                Menu_MoveListCursor(4, pad2, gDuelCursors[arg1][3], &gDuelCursors[arg1][0], &gDuelCursors[arg1][0] + 1);
            }
            gDuelCursors[arg1][gDuelCursors[arg1][4] * 2 + 8] = gDuelCursors[arg1][0];
            gDuelCursors[arg1][gDuelCursors[arg1][4] * 2 + 9] = gDuelCursors[arg1][1];
            for (j = 0; j < LABEL_LEN; j++) {
                Text_DrawGlyph(D_800AAE38[1][j], D_800AAE94[1] + SKILL_X + j * LABEL_GLYPH_W + arg1 * 160, 0x80, 3);
            }
            Text_DrawGlyph(D_800AAEA0[gDuelCursors[arg1][4]], D_800AAE96[0] + arg1 * 160 + SKILL_MARK_X, 0x80, 3);
            if ((j = gFrameCount & 8) == 0) {
                Sprite_Set(3, 0, 0x300, 0x100, 0, arg1 * 160 + SKILL_LEFT_X, 0x84, 8, 8, 0xD8, 0x80, 0x380, 0x1E4);
                func_80035610(&gSprites[3], &gOt0[D_800972FC], 4);
                Sprite_Set(3, 0, 0x300, 0x100, 0, arg1 * 160 + SKILL_RIGHT_X, 0x84, 8, 8, 0xD8, 0x88, 0x380, 0x1E4);
                func_80035610(&gSprites[3], &gOt0[D_800972FC], 4);
            }
            {
                s32 t;

                t = gDuelCursors[arg1][3] - gDuelCursors[arg1][1];
                rows = 4;
                if (t < 5) {
                    rows = t;
                }
            }
            for (i = gDuelCursors[arg1][1]; i < gDuelCursors[arg1][1] + rows; i++) {
                if (list[i] & 1) {
                    Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
                } else {
                    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
                }
                n = list[i];
                for (j = 0; j < ITEM_LEN; j++) {
                    Text_DrawGlyph(gReflectorNames[n][j], j * LINE_GLYPH_W + 0x20 + arg1 * 160,
                                   i * 16 + 0x98 - gDuelCursors[arg1][1] * 16, 3);
                }
            }
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            if ((j = gFrameCount & 8) == 0) {
                if (gDuelCursors[arg1][1] > 0) {
                    ARROW(arg1 * 160 + 0x48, 0x90, 0x90);
                }
                if (gDuelCursors[arg1][1] + 4 <= gDuelCursors[arg1][3] - 1) {
                    Sprite_Set(1, 0, 0x300, 0x100, 0, arg1 * 160 + 0x48, 0xD8, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
                    func_80035610(D_80092194, &gOt0[D_800972FC], 3);
                }
            }
            if (gDuelCursors[arg1][3] > 0) {
                Box_Set(1, 0x50000000, arg1 * 160 - 0x80, -0x78, 0x60, 0x10, 0x96, 0x32, 0);
                HIGHLIGHT(0x20);
            }
        }
        Dragon_DrawName(arg1, gDuelWagers[arg1].unk18);
        break;
    case 10:
        if (gSave[arg1].money >= 100) {
            gDuelWagers[arg1].unk24 = 0;
        } else {
            gDuelWagers[arg1].unk24 = -1;
        }
        for (j = 0; j < 15; j++) {
            gDuelCursors[arg1][j] = 0;
        }
        gDuelCursors[arg1][2] = 1;
        gDuelCursors[arg1][0] = 0;
        gDuelCursors[arg1][1] = 0;
        gDuelCursors[arg1][3] = 2;
        gDuelWagers[arg1].unk8++;
    case 11:
        if (gDuelWagers[arg1].unk24 < 0) {
            for (j = 0; j < NONE_LEN; j++) {
                Text_DrawGlyph(D_800AAEFC[j], j * LINE_GLYPH_W + 0x1C + arg1 * 160, 0xC0, 3);
            }
            if (pad & (PAD_OK | PAD_BACK)) {
                Snd_PlaySe(4);
                gDuelWagers[arg1].unk8 = 4;
            }
        } else {
            if (pad & PAD_OK) {
                gDuelCursors[arg1][4] = 0;
                gDuelCursors[arg1][4] = gDuelCursors[arg1][0] * 10000;
                gDuelCursors[arg1][4] += gDuelCursors[arg1][1] * 1000;
                gDuelCursors[arg1][4] += gDuelCursors[arg1][2] * 100;
                if (gDuelCursors[arg1][4] >= 100 && gSave[arg1].money >= gDuelCursors[arg1][4]) {
                    Snd_PlaySe(1);
                    gDuelWagers[arg1].unk24 = gDuelCursors[arg1][4];
                    gDuelWagers[arg1].unk8 = 12;
                } else {
                    Snd_PlaySe(4);
                }
            } else if (pad & PAD_BACK) {
                Snd_PlaySe(4);
                gDuelWagers[arg1].unk8 = 4;
            } else if (pad2 & 0x2000) {
                Snd_PlaySe(0);
                gDuelCursors[arg1][3]++;
                if (gDuelCursors[arg1][3] >= 3) {
                    gDuelCursors[arg1][3] = 0;
                }
            } else if (pad2 & 0x8000) {
                Snd_PlaySe(0);
                gDuelCursors[arg1][3]--;
                if (gDuelCursors[arg1][3] < 0) {
                    gDuelCursors[arg1][3] = 2;
                }
            } else if (pad2 & 0x1000) {
                Snd_PlaySe(0x13);
                gDuelCursors[arg1][gDuelCursors[arg1][3]]++;
                if (gDuelCursors[arg1][gDuelCursors[arg1][3]] >= 10) {
                    gDuelCursors[arg1][gDuelCursors[arg1][3]] = 0;
                }
            } else if (pad2 & 0x4000) {
                Snd_PlaySe(0x13);
                gDuelCursors[arg1][gDuelCursors[arg1][3]]--;
                if (gDuelCursors[arg1][gDuelCursors[arg1][3]] < 0) {
                    gDuelCursors[arg1][gDuelCursors[arg1][3]] = 9;
                }
            }
            for (j = 0; j < LABEL_LEN; j++) {
                Text_DrawGlyph(D_800AAE38[2][j], D_800AAE94[2] + LABEL_DX(j) + arg1 * 160, 0x88, 3);
            }
            for (j = 0; j < LABEL_LEN; j++) {
                Text_DrawGlyph(D_800AAE38[4][j], D_800AAE94[4] + LABEL_DX(j) + arg1 * 160, 0xB8, 3);
            }
            if ((j = gFrameCount & 8) == 0) {
                j = gDuelCursors[arg1][3] * 16;
                x = arg1 * 160;
                {
                    s32 y;

                    y = j + 0x24;
                    x += y;
                }
                ARROW(x, 0x98, 0x90);
                ARROW(x, 0xB0, 0x98);
            }
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            for (j = 0; j < 3; j++) {
                Text_DrawGlyph(gDuelCursors[arg1][j] + 0x21, j * 16 + 0x20 + arg1 * 160, 0xA0, 3);
            }
            for (j = 0; j < 2; j++) {
                Text_DrawGlyph(0x21, j * 16 + 0x50 + arg1 * 160, 0xA0, 3);
            }
            Text_DrawGlyph(0x31, arg1 * 160 + 0x70, 0xA0, 3);
            Text_DrawNumberWide(gSave[arg1].money, arg1 * 160 + 0x18, 0xC8, 6);
            Text_DrawGlyph(0x31, arg1 * 160 + 0x78, 0xC8, 3);
        }
        Dragon_DrawName(arg1, gDuelWagers[arg1].unk18);
        break;
    case 12:
        gDuelWagers[arg1].unk10 = 0;
        gDuelWagers[arg1].unk8++;
    case 13:
        if ((pad2 & 0x1000) || (pad & 0x4000)) {
            Snd_PlaySe(0);
            gDuelWagers[arg1].unk10++;
        } else if (pad & PAD_OK) {
            Snd_PlaySe(1);
            if (gDuelWagers[arg1].unk10 != 0) {
                gDuelWagers[arg1].unk8 = 4;
            } else {
                gDuelWagers[arg1].unk8 = 100;
            }
        } else if (pad & PAD_BACK) {
            Snd_PlaySe(4);
            gDuelWagers[arg1].unk8 = 4;
        }
        gDuelWagers[arg1].unk10 &= 1;
        for (j = 0; j < 2; j++) {
            if (j == gDuelWagers[arg1].unk10) {
                Menu_DrawFrame(1, gMenuButtons[j + 2].unk0 + arg1 * 160, gMenuButtons[j + 2].unk2, gMenuButtons[j + 2].unkC);
            } else {
                Menu_DrawFrame(0, gMenuButtons[j + 2].unk0 + arg1 * 160, gMenuButtons[j + 2].unk2, gMenuButtons[j + 2].unkC);
            }
            Sprite_Set(6, 0, 0x280, 0, 0x50000000, gMenuButtons[j + 2].unk0 + arg1 * 160, gMenuButtons[j + 2].unk2,
                          gMenuButtons[j + 2].unk4, gMenuButtons[j + 2].unk6, gMenuButtons[j + 2].unk8,
                          gMenuButtons[j + 2].unkA, 0x3B0, 0x1E0);
            if (j == gDuelWagers[arg1].unk10) {
                gSprites[6].unk16 = 0xA0;
                gSprites[6].unk15 = 0xA0;
                gSprites[6].unk14 = 0xA0;
            } else {
                gSprites[6].unk16 = 0x30;
                gSprites[6].unk15 = 0x30;
                gSprites[6].unk14 = 0x30;
            }
            func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
            Sprite_Set(6, 0, 0x280, 0, 0, gMenuButtons[j + 2].unk0 + arg1 * 160, gMenuButtons[j + 2].unk2,
                          gMenuButtons[j + 2].unk4, gMenuButtons[j + 2].unk6, gMenuButtons[j + 2].unk8,
                          gMenuButtons[j + 2].unkA, 0x3B0, 0x1E0);
            gSprites[6].unk16 = 0x40;
            gSprites[6].unk15 = 0x40;
            gSprites[6].unk14 = 0x40;
            func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
        }
        Dragon_DrawName(arg1, gDuelWagers[arg1].unk18);
        if (gDuelWagers[arg1].unk24 & 1) {
            Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
        } else {
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        }
        switch (gDuelWagers[arg1].unk20) {
        case 0:
            for (j = 0; j < ITEM_LEN; j++) {
                Text_DrawGlyph(gWeaponNames[gDuelWagers[arg1].unk24][j], j * LINE_GLYPH_W + 0x20 + arg1 * 160, 0x88, 3);
            }
            break;
        case 1:
            for (j = 0; j < ITEM_LEN; j++) {
                Text_DrawGlyph(gReflectorNames[gDuelWagers[arg1].unk24][j], j * LINE_GLYPH_W + 0x20 + arg1 * 160, 0x88, 3);
            }
            break;
        default:
            Text_DrawNumberWide(gDuelWagers[arg1].unk24, arg1 * 160 + 0x20, 0x88, 5);
            Text_DrawGlyph(0x31, arg1 * 160 + 0x70, 0x88, 3);
            break;
        }
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        break;
    default:
        Dragon_DrawName(arg1, gDuelWagers[arg1].unk18);
        for (j = 0; j < END_LEN; j++) {
            Text_DrawGlyph(D_800AAEA8[j], j * END_GLYPH_W + 0x20 + arg1 * 160, 0xC0, 3);
        }
        if (gDuelWagers[arg1].unk24 & 1) {
            Text_SetGlyphStyle(0, 0x28, 0x80, 0x28, 0, 0, 0x1000, 0x1000, 0);
        } else {
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        }
        switch (gDuelWagers[arg1].unk20) {
        case 0:
            for (j = 0; j < ITEM_LEN; j++) {
                Text_DrawGlyph(gWeaponNames[gDuelWagers[arg1].unk24][j], j * LINE_GLYPH_W + 0x20 + arg1 * 160, 0x88, 3);
            }
            break;
        case 1:
            for (j = 0; j < ITEM_LEN; j++) {
                Text_DrawGlyph(gReflectorNames[gDuelWagers[arg1].unk24][j], j * LINE_GLYPH_W + 0x20 + arg1 * 160, 0x88, 3);
            }
            break;
        default:
            Text_DrawNumberWide(gDuelWagers[arg1].unk24, arg1 * 160 + 0x20, 0x88, 5);
            Text_DrawGlyph(0x31, arg1 * 160 + 0x70, 0x88, 3);
            break;
        }
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        ret = 1;
        break;
    }
    return ret;
}
