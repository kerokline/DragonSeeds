#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

void Dlg_ResetText(void);
void Dlg_DrawNextIcon(void);

typedef struct {
    s32 unk0[6];
    s32 unk18;
    s32 unk1C;
} UnkD128;

extern s32 gReceptionStep;
extern u8 gDlgLineDone;
extern void *gDlgText;
extern u8 D_80100ED0[];
extern u8 D_801019B8[];
extern u8 D_801018AC[];
extern u8 D_801017A0[];
extern u8 D_80101B80[];
extern u8 D_80101708[];
extern u8 D_801015FC[];
extern u8 D_801014F0[];
extern UnkD128 gDlgTextState;
extern s32 gDlgTextDone;
extern u8 gShopMenuOpen;

/* US 0x800CC11C */
void Reception_Talk(void) {
    if (gReceptionStep < 0) {
        if (gFade.unk6 != 0) {
            return;
        }
        gReceptionStep &= 0x7FFFFFFF;
        switch (gSave[0].unkC44 >> 15) {
        case 0:
            gDlgText = D_80100ED0;
            break;
        case 1:
            if (gSave[0].unk320[0].unk0 == 0) {
                if (gSave[0].unk320[17].unk0 == 0) {
                    gDlgText = D_801019B8;
                } else if (gSave[0].unk320[17].unk24[0] == 0) {
                    gDlgText = D_801018AC;
                } else {
                    gDlgText = D_801017A0;
                }
            } else if (gSave[0].unk320[17].unk0 == 0) {
                if (gSave[0].unk320[0].unk3 == 0) {
                    gDlgText = D_80101B80;
                } else {
                    gDlgText = D_80101708;
                }
            } else if (gSave[0].unk320[17].unk24[0] == 0) {
                gDlgText = D_801015FC;
            } else {
                gDlgText = D_801014F0;
            }
            break;
        }
        gDlgLineDone = 0;
    }
    if (gFade.unk6 == 0 && gFade.unk0 == 0) {
        if (gDlgLineDone != 0 && gSprites[7].x == 0 &&
            gSprites[6].r == 0x80 &&
            (gDlgTextState.unk18 != 0 || gDlgTextState.unk1C != 0)) {
            Dlg_DrawNextIcon();
        }
        if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0 && gShopMenuOpen != 0) {
            Snd_PlaySe(3);
            gReceptionStep = 0x80000002;
            Dlg_ResetText();
        }
    }
}
