#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

void Dlg_DrawNextIcon(void);

/* US 0x800C7AFC */
void JunkShop_Intro(void) {
    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        gDlgText = D_800FFD8C;
        gDlgLineDone = 0;
    }
    if (gDlgLineDone != 0 && gSprites[7].x == 0 &&
        (gDlgTextHasMore != 0 || gDlgTextDone != 0)) {
        Dlg_DrawNextIcon();
    }
#ifdef VERSION_JP
    if ((gPadPressed & 0x60) && gDlgTextDone != 0 && gShopMenuOpen != 0) {
#else
    if ((gPadPressed & 0x80) && gDlgTextDone != 0 && gShopMenuOpen != 0 && gDlgLineDone != 0) {
#endif
        Snd_PlaySe(3);
        gJunkShopStep = 0x80000002;
    }
}
