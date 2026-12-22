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
extern s32 gDmModeState;
extern s32 gDmSteps[];
extern s32 gDmStep;
extern s32 D_800C26F0;
extern s32 D_800C2710;
extern s32 D_800C2714;
extern s32 gTitleGlowFrame;
extern D_8008D770_t gCardPort[];
extern D_8008D800_t gCardRequest;
extern Entry28 gCardDir[];
extern char D_8009D958[];
extern char D_8009D964[];
extern char D_8009D974[];
extern char D_8009D97C[];
extern s32 gPadPressed;
extern s16 D_8008A756;
extern u8 gNowLoading;
extern s32 gMode;
extern s32 D_800AFCA4;
extern u8 gTitleItemRects[];
extern Sprite D_80092248[];
extern s16 D_800972FC;
extern S20 gOt2[];
extern S20 gOt3[];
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

s32 Card_Sync(void);
void Card_Update(D_8008D800_t arg0);
s32 Card_CountBlocks(s32 count, Entry28 *p);
void func_8004A140(char *, ...);
s32 func_80049FE0(void *, char *, s32);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32);
void Title_DrawItemFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80035610(Sprite *, S20 *, s32);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x800A0F84 (JOB/DM.X) */
void NewGame_CheckCard(void) {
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
            gDmSteps[i] = 0;
        }
        gCardPort[0].unk1C = 8;
        gCardPort[1].unk1C = 8;
        D_8008A952 = 0;
    }
    gTitleGlowFrame++;
    if (gTitleGlowFrame >= 14) {
        gTitleGlowFrame = 0;
    }
    switch (gDmStep) {
    case 0:
        gDmSteps[1]++;
    case 1:
        if (Card_Sync() == -1) {
            gCardPort[0].unk20 = 0;
            gCardRequest.unk0[0] = 0;
            gDmSteps[1]++;
        }
        break;
    case 2:
        Card_Update(gCardRequest);
        if (gCardPort[0].unk20 != 0) {
            gDmSteps[1]++;
        }
        break;
    case 3:
        Card_Update(gCardRequest);
        if (gCardPort[0].unk0 != 3 && gCardPort[0].unk28 == 0) {
            if (gCardPort[0].unk0 == 1 && gCardPort[0].unk18 == 0) {
                D_800C2710 = gCardPort[0].unk0;
                gDmSteps[1]++;
            } else if (gCardPort[0].unk0 == 2) {
                D_800C2710 = 1;
                gDmSteps[1]++;
            } else if (gCardPort[0].unk4 != 4) {
                k = Card_CountBlocks(gCardPort[0].unk18, gCardDir);
                func_8004A140(D_8009D958, k);
                if (k >= 15) {
                    j = 0;
                    D_800C2710 = 1;
                    for (i = 0; i < gCardPort[0].unk18; i++) {
                        if (func_80049FE0(&gCardDir[i], D_8009D964, 12) == 0) {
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
                    gDmSteps[1]++;
                } else {
                    D_800C2710 = 0;
                    gDmSteps[1]++;
                }
            } else {
                D_800C2710 = 0;
                gDmSteps[1]++;
            }
        }
        break;
    case 4:
        if (D_800C2710 == 0) {
            gNowLoading = 1;
            gMode = D_800AFCA4;
            break;
        }
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
        goto wait;
    case 6:
        gDmSteps[1]++;
    case 7:
        if (gPadPressed & BTN_A) {
            D_800C2714 = 0;
            Snd_PlaySe(1);
            gDmSteps[1]++;
        } else if (gPadPressed & BTN_B) {
            D_800C2714 = 1;
            Snd_PlaySe(4);
            gDmSteps[1]++;
        }
        break;
    case 8:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gDmSteps[1]++;
    case 5:
    case 9:
    wait:
        if (D_8008A756 == 0) {
            gDmSteps[1]++;
        }
        break;
    default:
        if (D_800C2714 == 0) {
            gNowLoading = 1;
            gMode = D_800AFCA4;
        } else {
            gDmModeState = 0x10007;
        }
        break;
    }
    p = gTitleItemRects;
    Title_DrawItemFrame(1, 0x20, 0x28, p[0xE]);
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x20, 0x28, p[0xA], p[0xB], p[0xC], p[0xD], 0x3A0, 0x1E0);
    func_80035610(&D_80092248[0], &gOt2[D_800972FC], 0);
    func_80035610(&D_80092248[3], &gOt3[D_800972FC], 1);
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
