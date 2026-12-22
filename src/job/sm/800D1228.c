#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Gfx_InitView(void);
s32 Rng_Range(s32 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void Model_LoadGearFiles(void);
void Model_LoadDragon(s32 arg0, s32 arg1, s32 arg2);

void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

/* The field names are the US offsets. The JP offsets are lower: the record
 * at 0x320 (US) is 0x10 shorter on JP, and the fields before it are 0x10
 * lower. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x310];
    /* 0x310 */ u8 unk320;
    /* 0x311 */ u8 unk321[0x791];
    /* 0xAA2 */ u8 unkBC2;
    /* 0xAA3 */ u8 unkBC3;
    /* 0xAA4 */ u8 unkBC4[0x12];
    /* 0xAB6 */ s16 unkBE6;
    /* 0xAB8 */ u8 unkBE8[2];
    /* 0xABA */ u8 unkBEA;
    /* 0xABB */ u8 unkBEB;
    /* 0xABC */ u8 unkBEC[0x58];
    /* 0xB14 */ u16 unkC44;
#else
    /* 0x000 */ u8 unk0[0x320];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 unk321[0x8A1];
    /* 0xBC2 */ u8 unkBC2;
    /* 0xBC3 */ u8 unkBC3;
    /* 0xBC4 */ u8 unkBC4[0x22];
    /* 0xBE6 */ s16 unkBE6;
    /* 0xBE8 */ u8 unkBE8[2];
    /* 0xBEA */ u8 unkBEA;
    /* 0xBEB */ u8 unkBEB;
    /* 0xBEC */ u8 unkBEC[0x58];
    /* 0xC44 */ u16 unkC44;
#endif
} Unk84350;

extern s32 gNurseryStep;
extern s16 gFade[];
extern Unk84350 gSave;
extern s16 D_8010D3DC;
extern void *gDlgText;
extern u8 D_801085D8[];
extern u8 D_80108540[];
extern u8 D_80108670[];
extern void *D_80108E08[];
extern u8 D_80109658[];
extern u8 D_80108434[];
extern u8 D_80108244[];
extern u8 D_80108054[];
extern u8 D_80100C2C[][6];
extern u8 gDlgLineDone;
extern u8 gShopSlideStep;
extern s16 D_80100BDC;
extern Unk24 gSprites[];
extern s32 gDlgTextState[];
extern s32 gPadPressed;
extern s32 gDlgTextDone;

/* US 0x800D1228 */
void Nursery_Greet(void) {
    if (gNurseryStep < 0) {
        if (gFade[3] != 0) {
            return;
        }
        gNurseryStep &= 0x7FFFFFFF;
        if (gFade[0] != 0) {
            Fade_Start(0x10000, 0x30, 0x60000000, 0);
        }
        D_8010D3DC = 0;
        if (gSave.unk320 == 0) {
            if (gSave.unkBC2 == 0) {
                gDlgText = D_801085D8;
            } else if (gSave.unkBE6 == 0) {
                gDlgText = D_80108540;
            } else {
                if (gSave.unkBE6 < 4) {
                    switch ((gSave.unkC44 >> 11) & 1) {
                    case 0:
                        gDlgText = D_80108670;
                        break;
                    case 1:
                        gDlgText = D_80108E08[Rng_Range(4)];
                        break;
                    }
                    D_8010D3DC = 1;
                } else {
                    gDlgText = D_80109658;
                    D_8010D3DC = 1;
                }
                Gfx_InitView();
                Model_LoadDragon(0, gSave.unkBC3,
                              D_80100C2C[gSave.unkBEB][gSave.unkBEA]);
                Model_LoadGearFiles();
            }
        } else {
            if (gSave.unkBC2 == 0) {
                gDlgText = D_80108434;
            } else if (gSave.unkBE6 == 0) {
                gDlgText = D_80108244;
            } else {
                gDlgText = D_80108054;
            }
        }
        gDlgLineDone = 0;
        gShopSlideStep = 0;
    }
    if (gFade[3] != 0 || gFade[0] != 0) {
        return;
    }
    if (gShopSlideStep < 16) {
        gShopSlideStep++;
    }
    if (gSprites[7].unk4 > 0 && gSprites[6].unk14 == 0x80 &&
        D_80100BDC == 0x240) {
        gSprites[7].unk4 = gSprites[8].unk4 = gSprites[9].unk4 =
            Shop_SlideDistance(0, gShopSlideStep);
    }
    if (gDlgLineDone != 0 && gSprites[7].unk4 == 0 &&
        gSprites[6].unk14 == 0x80) {
        if (gDlgTextState[6] != 0 || gDlgTextState[7] != 0) {
            Dlg_DrawNextIcon();
        }
    }
    if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0) {
        Snd_PlaySe(3);
        switch (D_8010D3DC) {
        case 0:
            gNurseryStep = 0x80000001;
            break;
        case 1:
            gNurseryStep = 0x80000003;
            break;
        }
    }
}
