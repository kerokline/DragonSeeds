#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void func_80035440(void *arg0, void *arg1, s32 arg2);

void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Dlg_ResetText(void);
void JunkShop_DrawItems(void);
s32 Menu_DrawChoices(s32 arg0, s32 arg1, s32 arg2);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern s32 gJunkShopStep;
extern u8 D_800FCEA4;
extern s16 D_8010D380;
extern u8 gDlgLineDone;
extern u8 D_8010D322;
extern u8 gShopSlideStep;
extern s16 D_8010D358;
extern s16 D_8010D35A;
extern u8 gChoiceCursor;
extern s32 gChoiceFrames;
extern void *D_800FF374[];
extern s32 gJunkDayItems[];
extern s16 D_80092270;
extern void *gDlgText;
extern Unk24 gSprites[];
extern u8 D_8010DAB8[];
extern s16 D_800972FC;
extern u8 gOt3[][20];
extern s32 gDlgTextDone;
extern s32 gDlgTextHasMore;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern u8 D_80084672;
extern u8 D_800FF988[];
extern u8 D_80100AB4[];
extern u8 gShopMenuFrames;

/* US 0x800C73E8 */
void JunkShop_BuyItem(void) {
    s32 ok = 0;

    if (gJunkShopStep < 0) {
        gJunkShopStep &= 0x7FFFFFFF;
        switch (D_800FCEA4) {
        case 1:
        case 3:
            D_8010D380 = 0;
            break;
        case 2:
            D_8010D380 = 1;
            break;
        }
        gDlgLineDone = 0;
        D_8010D322 = 0;
        gShopSlideStep = 0;
        D_8010D358 = 0;
        D_8010D35A = 0;
        gChoiceCursor = 0;
        gChoiceFrames = 0;
        gDlgText = D_800FF374[gJunkDayItems[D_8010D380]];
        gSprites[7].unk4 = 0;
    }
    if (gSprites[7].unk4 < 0x100) {
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        gSprites[7].unk4 = gSprites[8].unk4 = gSprites[9].unk4 =
            Shop_SlideDistance(1, gShopSlideStep);
    } else if (gSprites[7].unk4 == 0x100) {
        if (D_8010D322 < 14) {
            D_8010D322++;
        } else {
            D_8010D35A = 1;
        }
        JunkShop_DrawItems();
    }
    if (D_8010D35A != 0) {
        func_80035440(D_8010DAB8, gOt3[D_800972FC], 0);
        if (gDlgLineDone != 0) {
            Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
        } else {
            gDlgLineDone = 1;
            Dlg_ResetText();
        }
    }
#ifdef VERSION_JP
    if (D_8010D358 != 0 && gDlgTextDone != 0) {
        ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
    }
    if (D_8010D358 == 0 && D_8010D35A != 0) {
#else
    if (D_8010D358 != 0 && gDlgTextDone != 0) {
        ok = Menu_DrawChoices(gChoiceCursor, 0, 2);
    } else if (gDlgTextHasMore != 0 && D_80092270 == 0x100) {
        Dlg_DrawNextIcon();
    }
    if (D_8010D358 == 0) {
        if (D_8010D35A == 0) {
            return;
        }
#endif
        if ((gPadPressed & SM_PAD_OK) && gDlgTextDone != 0) {
            Snd_PlaySe(1);
            if (gJunkDayItems[D_8010D380] == D_80084672 || gJunkDayItems[D_8010D380] >= 3) {
                gDlgText = D_800FF988;
            } else {
                gDlgText = D_80100AB4;
            }
            gDlgLineDone = 0;
            D_8010D358 = 1;
        } else if ((gPadPressed & SM_PAD_BACK) && gDlgTextDone != 0) {
            Snd_PlaySe(4);
            gJunkShopStep = 0x80000002;
            gShopMenuFrames = 0;
            gShopSlideStep = 0;
            D_8010D322 = 15;
        } else if ((gPadRepeat & 0xA000) && D_800FCEA4 == 3) {
            Snd_PlaySe(0);
            switch (D_8010D380) {
            case 0:
                D_8010D380 = 1;
                break;
            case 1:
                D_8010D380 = 0;
                break;
            }
            gDlgLineDone = 0;
            gDlgText = D_800FF374[gJunkDayItems[D_8010D380]];
        }
#ifdef VERSION_JP
    } else if (D_8010D358 != 0 && gDlgTextDone != 0 && ok) {
#else
    } else if (gDlgTextDone != 0 && ok) {
#endif
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            if (gChoiceCursor == 0) {
                gJunkShopStep = 0x80000006;
            } else {
                gJunkShopStep = 0x80000002;
                gShopMenuFrames = 0;
                gShopSlideStep = 0;
                D_8010D322 = 15;
            }
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gJunkShopStep = 0x80000002;
            gShopMenuFrames = 0;
            gShopSlideStep = 0;
            D_8010D322 = 15;
        } else if (gPadRepeat & 0x5000) {
            Snd_PlaySe(0);
            gChoiceCursor ^= 1;
        }
    }
}
