#include "common.h"

/* JP (JP disc) draws other text: lines of 13 glyphs 12 pixels wide, and
   labels with glyphs 16 pixels wide and other positions and glyph codes. */
#ifdef VERSION_JP
#define LINE_LEN 13
#define LINE_GLYPH_W 12
#define LABEL_X 0x28
#define LABEL_GLYPH_W 16
#define MARK_GLYPH 0x22
#define MARK_X 0x68
#else
#define LINE_LEN 24
#define LINE_GLYPH_W 8
#define LABEL_X 0x38
#define LABEL_GLYPH_W 8
#define MARK_GLYPH 0x5B7
#define MARK_X 0x60
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A77C_t;

typedef struct {
    s32 unk0;
    s32 unk4;
} D_800A8B10_t;

typedef struct {
    u8 unk0[20];
} D_8008A7B0_t;

extern D_8008A77C_t gTmStep;
extern D_800A8B10_t D_800A8B10;
extern s16 D_8008A756;
extern s32 gPadPaused;
extern s32 gMenuFrameTimer;
extern u8 D_80092248[];
extern u8 D_800922B4[];
extern s16 D_800972FC;
extern D_8008A7B0_t gOt2[];
extern D_8008A7B0_t gOt3[];
extern s16 D_800A8840[][LINE_LEN];
extern s16 D_800A8428[];

void Trade_ResetOffer(s32 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 Trade_RunOfferPanel(s32 arg0, s32 arg1);
void Menu_DrawFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_80035610(void *arg0, void *arg1, s32 arg2);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                   s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x800A09C8 (JOB/TM.X) */
void Trade_Offer(void) {
    s32 res[2];
    s32 i;
    s32 j;

    if (gTmStep.unk2 != 0) {
        Trade_ResetOffer(0);
        Trade_ResetOffer(1);
        D_800A8B10.unk4 = 0;
        gTmStep.unk2 = 0;
    }
    switch (D_800A8B10.unk4) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        D_800A8B10.unk4++;
        goto common;
    case 2:
        D_800A8B10.unk4++;
    case 3:
        res[0] = Trade_RunOfferPanel(0, 0);
        res[1] = Trade_RunOfferPanel(0, 1);
        if (res[0] != 0 && res[1] != 0) {
            D_800A8B10.unk4++;
        }
        break;
    case 4:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        Snd_FadeBgm(1, 0, 0x10E, 0x1E);
        D_800A8B10.unk4++;
    case 1:
    case 5:
    common:
        if (D_8008A756 == 0) {
            D_800A8B10.unk4++;
        }
        Trade_RunOfferPanel(1, 0);
        Trade_RunOfferPanel(1, 1);
        break;
    default:
        *(s32 *)&gTmStep = 0x10003;
        break;
    }
#ifdef VERSION_JP
    gMenuFrameTimer++;
#else
    if (gPadPaused == 0) {
        gMenuFrameTimer++;
    }
#endif
    if (gMenuFrameTimer >= 14) {
        gMenuFrameTimer = 0;
    }
    Menu_DrawFrame(1, 0x20, 0x28, 0);
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x20, 0x28, 0x50, 0x18, 0x50, 0x30, 0x3A0, 0x1E0);
    func_80035610(D_80092248, &gOt2[D_800972FC], 0);
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < LINE_LEN; j++) {
            Text_DrawGlyph(D_800A8840[i][j], j * LINE_GLYPH_W + 0x78, i * 16 + 0x28, 3);
        }
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(D_800A8428[j], (s16)(i * 0xA0 + LABEL_X) + j * LABEL_GLYPH_W, 0x50, 3);
        }
        Text_DrawGlyph(i + MARK_GLYPH, i * 0xA0 + MARK_X, 0x50, 3);
    }
    Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    func_80035610(D_800922B4, &gOt3[D_800972FC], 1);
}
