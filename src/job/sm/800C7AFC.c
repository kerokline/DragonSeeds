#include "common.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);

void Dlg_DrawNextIcon(void);

typedef struct {
    s32 unk0[6];
    s32 unk18;
    s32 unk1C;
} UnkD128;

extern s32 gJunkShopStep;
extern void *gDlgText;
extern u8 D_800FFD8C[];
extern u8 gDlgLineDone;
extern s16 D_80092270;
extern UnkD128 gDlgTextState;
extern s32 gPadPressed;
extern s32 gDlgTextDone;
extern u8 gShopMenuOpen;

/* US 0x800C7AFC */
void JunkShop_Intro(void) {
    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        gDlgText = D_800FFD8C;
        gDlgLineDone = 0;
    }
    if (gDlgLineDone != 0 && D_80092270 == 0 &&
        (gDlgTextState.unk1C != 0 || gDlgTextState.unk18 != 0)) {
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
