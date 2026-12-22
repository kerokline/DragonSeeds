/* Trade_RunOfferPanel, JOB/TM.X US 0x800A0E18. */
#include "common.h"

/* JP (JP disc) draws other text: names of 6 glyphs 16 pixels wide, and lines
   of glyphs 12 pixels wide. The pad masks are the ones of 800A2F60.c. */
#ifdef VERSION_JP
#define PAD_OK 0x20
#define PAD_BACK 0x40
#define NAME_LEN 6
#define NAME_GLYPH_W 16
#define NAME_X 0x20
#define EMPTY_LEN 10
#define EMPTY_X 0x1C
#define END_LEN 7
#define END_X 0x20
#define LINE_GLYPH_W 12
#define LABEL_LEN 6
#define LABEL_GLYPH_W 16
#define KIND_LEN 8
#define COLOR_LEN 2
#else
#define PAD_OK 0x40
#define PAD_BACK 0x10
#define NAME_LEN 10
#define NAME_GLYPH_W 8
#define NAME_X 0x28
#define EMPTY_LEN 16
#define EMPTY_X 0x10
#define END_LEN 16
#define END_X 0x10
#define LINE_GLYPH_W 8
#define LABEL_LEN 16
#define LABEL_GLYPH_W 8
#define KIND_LEN 12
#define COLOR_LEN 7
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4[NAME_LEN];
#ifdef VERSION_JP
    u8 unk10[0x62];
#else
    u8 unk18[0x6A];
#endif
} Rec;

#ifdef VERSION_JP
typedef struct {
    u8 pad0[0x214];
    s32 money;
    u8 pad218[0x310 - 0x218];
    Rec rec[18];
    u8 padB14[0xD80 - 0xB14];
} Save;
#else
typedef struct {
    u8 pad0[0x224];
    s32 money;
    u8 pad228[0x320 - 0x228];
    Rec rec[25];
    u8 padFD2[0x2E];
} Save;
#endif

typedef struct {
    s32 state;
    s32 unk4;
    s32 cursor[2];
    s32 digit[3];
    s32 slot;
    s32 money;
} D_800A8B50_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} D_800A8AC0_t;

typedef struct {
    s16 unk0;
    s16 unk2;
} D_800A81C4_t;

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 u;
    s16 v;
    s16 unkC;
    s16 unkE;
} Win;

typedef struct {
    u8 pad0[0x14];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 pad17[0xD];
} Sprite;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
} Box;

typedef struct {
    u8 unk0[0x14];
} Ot;

extern Save gSave[];
extern D_800A8B50_t gTradeOffers[];
extern D_800A8AC0_t D_800A8AC0[];
extern D_800A81C4_t D_800A81C4[];
extern s16 gSpeciesNames[][KIND_LEN];
extern s16 gTypeNames[][COLOR_LEN];
extern s16 D_800A88A0[];
extern s16 D_800A88C0[][LABEL_LEN];
extern s16 D_800A8900[];
extern s16 D_800A8904[];
extern Win gMenuButtons[];
extern Sprite gSprites[];
extern Box gBoxes[];
extern Ot gOt0[];
extern Ot gOt2[];
extern s16 D_800972FC;
extern s32 gFrameCount;
extern u32 gPadPressed;
extern u32 gPad2Pressed;
extern u32 gPadRepeat;
extern u32 gPad2Repeat;

void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void Menu_MoveListCursor(s32 win, s32 pad, s32 total, s32 *cursor, s32 *top);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_80035610(void *arg0, void *arg1, s32 arg2);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4, s16 arg5, u8 arg6, u8 arg7, u8 arg8);
void Menu_DrawFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Text_DrawNumberWide(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Dragon_DrawName(s32 arg0, s32 arg1);
void Dragon_DrawStats(s32 arg0, s32 arg1);

/* US 0x800A0E18 (JOB/TM.X) */
s32 Trade_RunOfferPanel(s32 arg0, s32 arg1) {
    s32 pressed;
    s32 rep;
    s32 ret = 0;
    s32 i;
    s32 k;
    s32 rows;
    s32 slot;
    s32 empty;
    s32 n;
    s32 x;

    if (arg0 != 0) {
        rep = pressed = 0;
    } else if (arg1 == 0) {
        pressed = gPadPressed;
        rep = gPadRepeat;
    } else {
        pressed = gPad2Pressed;
        rep = gPad2Repeat;
    }
    switch (gTradeOffers[arg1].state) {
    case 0:
        gTradeOffers[arg1].cursor[0] = 0;
        gTradeOffers[arg1].cursor[1] = 0;
        gTradeOffers[arg1].state++;
    case 1:
        gTradeOffers[arg1].state++;
    case 2:
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        Menu_MoveListCursor(4, rep, 17, &gTradeOffers[arg1].cursor[0], &gTradeOffers[arg1].cursor[1]);
        slot = gTradeOffers[arg1].cursor[0] + gTradeOffers[arg1].cursor[1];
        empty = gSave[arg1].rec[slot].unk0 == 0;
        if (pressed & PAD_OK) {
            if (empty == 0) {
                Snd_PlaySe(1);
                gTradeOffers[arg1].state++;
            } else {
                Snd_PlaySe(4);
            }
        }
        if (17 - gTradeOffers[arg1].cursor[1] < 5) { rows = 17 - gTradeOffers[arg1].cursor[1]; } else { rows = 4; }
        for (k = gTradeOffers[arg1].cursor[1]; k < gTradeOffers[arg1].cursor[1] + rows; k++) {
            if (gSave[arg1].rec[k].unk0 != 0) {
                for (i = 0; i < NAME_LEN; i++) {
                    Text_DrawGlyph(gSave[arg1].rec[k].unk4[i], i * NAME_GLYPH_W + NAME_X + arg1 * 160,
                                   (k - gTradeOffers[arg1].cursor[1]) * 16 + 0x68, 3);
                }
            }
        }
        if (empty != 0) {
            for (i = 0; i < EMPTY_LEN; i++) {
                Text_DrawGlyph(D_800A88A0[i], i * LINE_GLYPH_W + EMPTY_X + arg1 * 160, 0xC0, 3);
            }
        } else {
            n = gSave[arg1].rec[slot].unk1;
            if (n >= 10) {
                n -= 10;
            }
            n *= 3;
#ifdef VERSION_JP
            for (i = 0; i < 5; i++) {
                Text_DrawGlyph(gSpeciesNames[n][i], i * 16 + 0x10 + arg1 * 160, 0xC0, 3);
            }
            Text_DrawGlyph(0x5A7, arg1 * 160 + 0x60, 0xC0, 3);
            n = gSave[arg1].rec[slot].unk2;
            Text_DrawGlyph(gTypeNames[n][0], arg1 * 160 + 0x70, 0xC0, 3);
            Text_DrawGlyph(0x4AB, arg1 * 160 + 0x80, 0xC0, 3);
#else
            for (i = 0; i < D_800A81C4[n].unk2; i++) {
                Text_DrawGlyph(gSpeciesNames[n][i], D_800A81C4[n].unk0 + 0x10 + i * 8 + arg1 * 160, 0xC0, 3);
            }
            Text_DrawGlyph(0x5A7, D_800A81C4[n].unk0 + (s16)(D_800A81C4[n].unk2 * 8 + 0x10) + arg1 * 160, 0xC0, 3);
            rows = gSave[arg1].rec[slot].unk2;
            for (i = 0; i < 4; i++) {
                Text_DrawGlyph(gTypeNames[rows][i], D_800A81C4[n].unk0 + (s16)(D_800A81C4[n].unk2 * 8 + 0x10) + (s16)(i * 8 + 8) + arg1 * 160, 0xC0, 3);
            }
#endif
        }
        i = gFrameCount & 8;
        if (i == 0) {
            if (gTradeOffers[arg1].cursor[1] > 0) {
                Sprite_Set(1, 0, 0x300, 0x100, 0, arg1 * 160 + 0x48, 0x60, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
                func_80035610(&gSprites[1], &gOt0[D_800972FC], 3);
            }
            if (gTradeOffers[arg1].cursor[1] + 4 < 17) {
                Sprite_Set(1, 0, 0x300, 0x100, 0, arg1 * 160 + 0x48, 0xA8, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
                func_80035610(&gSprites[1], &gOt0[D_800972FC], 3);
            }
        }
        Box_Set(1, 0x50000000, arg1 * 160 - 0x80, -0x78, 0x60, 0x10, 0x96, 0x32, 0);
        k = (gFrameCount << 3) & 0xFF;
        i = 1;
        if (k & 0x80) {
            n = 0x11F - k;
        } else {
            n = k + 0x20;
        }
        gBoxes[i].unk6 = gTradeOffers[arg1].cursor[0] * 16 - 16;
        gBoxes[i].unkC = n;
        gBoxes[i].unkD = n;
        gBoxes[i].unkE = n;
        func_80035360(&gBoxes[1], &gOt0[D_800972FC], 4);
        break;
    case 3:
        gTradeOffers[arg1].slot = gTradeOffers[arg1].cursor[0] + gTradeOffers[arg1].cursor[1];
        gTradeOffers[arg1].state++;
    case 4:
        Dragon_DrawStats(arg1, gTradeOffers[arg1].slot);
        if (pressed & PAD_OK) {
            Snd_PlaySe(1);
            gTradeOffers[arg1].state++;
        } else if (pressed & PAD_BACK) {
            Snd_PlaySe(4);
            gTradeOffers[arg1].state = 1;
        }
        break;
    case 5:
        gTradeOffers[arg1].digit[0] = 0;
        gTradeOffers[arg1].digit[1] = 0;
        gTradeOffers[arg1].digit[2] = 1;
        gTradeOffers[arg1].state++;
    case 6:
        D_800A8AC0[arg1].unk0 = 2;
        gTradeOffers[arg1].state++;
    case 7:
        if (pressed & PAD_OK) {
            D_800A8AC0[arg1].unk4 = 0;
            D_800A8AC0[arg1].unk4 += gTradeOffers[arg1].digit[0] * 10000;
            D_800A8AC0[arg1].unk4 += gTradeOffers[arg1].digit[1] * 1000;
            D_800A8AC0[arg1].unk4 += gTradeOffers[arg1].digit[2] * 100;
            if (gSave[arg1].money >= D_800A8AC0[arg1].unk4) {
                Snd_PlaySe(1);
                gTradeOffers[arg1].money = D_800A8AC0[arg1].unk4;
                gTradeOffers[arg1].state++;
            } else {
                Snd_PlaySe(4);
            }
        } else if (pressed & PAD_BACK) {
            Snd_PlaySe(4);
            gTradeOffers[arg1].state = 1;
        } else if (rep & 0x2000) {
            Snd_PlaySe(0);
            D_800A8AC0[arg1].unk0++;
            if (D_800A8AC0[arg1].unk0 >= 3) {
                D_800A8AC0[arg1].unk0 = 0;
            }
        } else if (rep & 0x8000) {
            Snd_PlaySe(0);
            D_800A8AC0[arg1].unk0--;
            if (D_800A8AC0[arg1].unk0 < 0) {
                D_800A8AC0[arg1].unk0 = 2;
            }
        } else if (rep & 0x1000) {
            Snd_PlaySe(0x13);
            gTradeOffers[arg1].digit[D_800A8AC0[arg1].unk0]++;
            if (gTradeOffers[arg1].digit[D_800A8AC0[arg1].unk0] >= 10) {
                gTradeOffers[arg1].digit[D_800A8AC0[arg1].unk0] = 0;
            }
        } else if (rep & 0x4000) {
            Snd_PlaySe(0x13);
            gTradeOffers[arg1].digit[D_800A8AC0[arg1].unk0]--;
            if (gTradeOffers[arg1].digit[D_800A8AC0[arg1].unk0] < 0) {
                gTradeOffers[arg1].digit[D_800A8AC0[arg1].unk0] = 9;
            }
        }
        for (i = 0; i < LABEL_LEN; i++) {
            Text_DrawGlyph(D_800A88C0[0][i], D_800A8900[0] + (s16)(i * LABEL_GLYPH_W - 8) + arg1 * 160, 0x88, 3);
        }
        for (i = 0; i < LABEL_LEN; i++) {
            Text_DrawGlyph(D_800A88C0[1][i], D_800A8900[1] + (s16)(i * LABEL_GLYPH_W - 8) + arg1 * 160, 0xB8, 3);
        }
        i = gFrameCount & 8;
        if (i == 0) {
            i = D_800A8AC0[arg1].unk0 * 16;
            x = i + 0x24;
            Sprite_Set(1, 0, 0x300, 0x100, 0, arg1 * 160 + x, 0x98, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
            func_80035610(&gSprites[1], &gOt0[D_800972FC], 3);
            Sprite_Set(1, 0, 0x300, 0x100, 0, arg1 * 160 + x, 0xB0, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
            func_80035610(&gSprites[1], &gOt0[D_800972FC], 3);
        }
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            Text_DrawGlyph(gTradeOffers[arg1].digit[i] + 0x21, i * 16 + 0x20 + arg1 * 160, 0xA0, 3);
        }
        for (i = 0; i < 2; i++) {
            Text_DrawGlyph(0x21, i * 16 + 0x50 + arg1 * 160, 0xA0, 3);
        }
        Text_DrawGlyph(0x31, arg1 * 160 + 0x70, 0xA0, 3);
        Text_DrawNumberWide(gSave[arg1].money, arg1 * 160 + 0x18, 0xC8, 6);
        Text_DrawGlyph(0x31, arg1 * 160 + 0x78, 0xC8, 3);
        Dragon_DrawName(arg1, gTradeOffers[arg1].slot);
        break;
    case 8:
        D_800A8AC0[arg1].unk0 = 0;
        gTradeOffers[arg1].state++;
    case 9:
        if (pressed & 0x5000) {
            Snd_PlaySe(0);
            D_800A8AC0[arg1].unk0++;
        } else if (pressed & PAD_OK) {
            Snd_PlaySe(1);
            if (D_800A8AC0[arg1].unk0 == 0) {
                gTradeOffers[arg1].state++;
            } else {
                gTradeOffers[arg1].state = 6;
            }
        } else if (pressed & PAD_BACK) {
            Snd_PlaySe(4);
            gTradeOffers[arg1].state = 6;
        }
        D_800A8AC0[arg1].unk0 &= 1;
        Dragon_DrawName(arg1, gTradeOffers[arg1].slot);
        Text_DrawNumberWide(gTradeOffers[arg1].money, arg1 * 160 + 0x20, 0x88, 5);
        Text_DrawGlyph(0x31, arg1 * 160 + 0x70, 0x88, 3);
        for (i = 0; i < 2; i++) {
            if (i == D_800A8AC0[arg1].unk0) {
                Menu_DrawFrame(1, gMenuButtons[i + 2].x + arg1 * 160,
                              gMenuButtons[i + 2].y, gMenuButtons[i + 2].unkC);
            } else {
                Menu_DrawFrame(0, gMenuButtons[i + 2].x + arg1 * 160,
                              gMenuButtons[i + 2].y, gMenuButtons[i + 2].unkC);
            }
            Sprite_Set(6, 0, 0x280, 0, 0x50000000, gMenuButtons[i + 2].x + arg1 * 160,
                          gMenuButtons[i + 2].y, gMenuButtons[i + 2].w, gMenuButtons[i + 2].h,
                          gMenuButtons[i + 2].u, gMenuButtons[i + 2].v, 0x3B0, 0x1E0);
            if (i == D_800A8AC0[arg1].unk0) {
                gSprites[6].unk14 = gSprites[6].unk15 = gSprites[6].unk16 = 0xA0;
            } else {
                gSprites[6].unk14 = gSprites[6].unk15 = gSprites[6].unk16 = 0x30;
            }
            func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
            Sprite_Set(6, 0, 0x280, 0, 0, gMenuButtons[i + 2].x + arg1 * 160,
                          gMenuButtons[i + 2].y, gMenuButtons[i + 2].w, gMenuButtons[i + 2].h,
                          gMenuButtons[i + 2].u, gMenuButtons[i + 2].v, 0x3B0, 0x1E0);
            gSprites[6].unk14 = gSprites[6].unk15 = gSprites[6].unk16 = 0x40;
            func_80035610(&gSprites[6], &gOt2[D_800972FC], 0);
        }
        break;
    default:
        Dragon_DrawName(arg1, gTradeOffers[arg1].slot);
        for (i = 0; i < END_LEN; i++) {
            Text_DrawGlyph(D_800A8904[i], i * LINE_GLYPH_W + END_X + arg1 * 160, 0xC0, 3);
        }
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        Text_DrawNumberWide(gTradeOffers[arg1].money, arg1 * 160 + 0x20, 0x88, 5);
        ret = 1;
        Text_DrawGlyph(0x31, arg1 * 160 + 0x70, 0x88, 3);
        break;
    }
    return ret;
}
