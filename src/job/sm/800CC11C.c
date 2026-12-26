#include "sm.h"

/* Functions in the US exe. */
void Snd_PlaySe(s32 arg0);

void Dlg_ResetText(void);
void Dlg_DrawNextIcon(void);

/* US 0x800CC11C */
void Reception_Talk(void) {
    if (gReceptionStep < 0) {
        if (gFade.unk6 != 0) {
            return;
        }
        gReceptionStep &= 0x7FFFFFFF;
        switch (gSave[0].unkC44 >> 15) {
        case 0:
            gDlgText = gReceptionFirstTalkText;
            break;
        case 1:
            if (gSave[0].unk320[0].unk0 == 0) {
                if (gSave[0].unk320[17].unk0 == 0) {
                    gDlgText = gReceptionNoDragonText;
                } else if (gSave[0].unk320[17].unk24[0] == 0) {
                    gDlgText = gReceptionNoDragonWaitText;
                } else {
                    gDlgText = gReceptionNoDragonReadyText;
                }
            } else if (gSave[0].unk320[17].unk0 == 0) {
                if (gSave[0].unk320[0].unk3 == 0) {
                    gDlgText = gReceptionCocoonText;
                } else {
                    gDlgText = gReceptionDragonText;
                }
            } else if (gSave[0].unk320[17].unk24[0] == 0) {
                gDlgText = gReceptionDragonWaitText;
            } else {
                gDlgText = gReceptionDragonReadyText;
            }
            break;
        }
        gDlgLineDone = 0;
    }
    if (gFade.unk6 == 0 && gFade.unk0 == 0) {
        if (gDlgLineDone != 0 && gSprites[7].x == 0 &&
            gSprites[6].r == 0x80 &&
            (gDlgTextDone != 0 || gDlgTextHasMore != 0)) {
            Dlg_DrawNextIcon();
        }
        if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0 && gShopMenuOpen != 0) {
            Snd_PlaySe(3);
            gReceptionStep = 0x80000002;
            Dlg_ResetText();
        }
    }
}
