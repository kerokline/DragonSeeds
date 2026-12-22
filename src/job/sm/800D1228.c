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

extern s32 gNurseryStep;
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
extern s32 gDlgTextState[];
extern s32 gDlgTextDone;

/* US 0x800D1228 */
void Nursery_Greet(void) {
    if (gNurseryStep < 0) {
        if (gFade.unk6 != 0) {
            return;
        }
        gNurseryStep &= 0x7FFFFFFF;
        if (gFade.unk0 != 0) {
            Fade_Start(0x10000, 0x30, 0x60000000, 0);
        }
        D_8010D3DC = 0;
        if (gSave[0].unk320[0].unk0 == 0) {
            if (gSave[0].unk320[17].unk0 == 0) {
                gDlgText = D_801085D8;
            } else if (gSave[0].unk320[17].unk24[0] == 0) {
                gDlgText = D_80108540;
            } else {
                if (gSave[0].unk320[17].unk24[0] < 4) {
                    switch ((gSave[0].unkC44 >> 11) & 1) {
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
                Model_LoadDragon(0, gSave[0].unk320[17].unk1,
                              D_80100C2C[gSave[0].unk320[17].unk28[1]][gSave[0].unk320[17].unk28[0]]);
                Model_LoadGearFiles();
            }
        } else {
            if (gSave[0].unk320[17].unk0 == 0) {
                gDlgText = D_80108434;
            } else if (gSave[0].unk320[17].unk24[0] == 0) {
                gDlgText = D_80108244;
            } else {
                gDlgText = D_80108054;
            }
        }
        gDlgLineDone = 0;
        gShopSlideStep = 0;
    }
    if (gFade.unk6 != 0 || gFade.unk0 != 0) {
        return;
    }
    if (gShopSlideStep < 16) {
        gShopSlideStep++;
    }
    if (gSprites[7].x > 0 && gSprites[6].r == 0x80 &&
        D_80100BDC == 0x240) {
        gSprites[7].x = gSprites[8].x = gSprites[9].x =
            Shop_SlideDistance(0, gShopSlideStep);
    }
    if (gDlgLineDone != 0 && gSprites[7].x == 0 &&
        gSprites[6].r == 0x80) {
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
