#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void Tim_LoadBackground(s32 arg0);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10,
                   s32 arg11, s32 arg12);

u8 Shop_DrawMenu(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800D6FCC(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                   s32 arg5, s32 arg6);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);
void Shop_DrawButtonHelp(s32 arg0);

/* The field name is the US offset. The JP field is at 0xB14. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0xB14];
#else
    /* 0x000 */ u8 unk0[0xC44];
#endif
    /* 0xC44 */ u16 unkC44;
} Unk84350;

extern s32 gReceptionStep;
extern s32 gLabRoom;
extern s32 gBreedStep;
extern s32 gBiobankStep;
extern s32 gNurseryStep;
extern s16 gFade[];
extern Unk84350 gSave;
extern Unk24 gSprites[];
extern Unk24 D_80092248[];
extern void *gDlgText;
extern u8 D_80101A50[];
extern u8 gDlgLineDone;
extern u8 gShopMenuFrames;
extern u8 gShopSlideStep;
extern u8 gShopMenuOpen;
extern u8 gShopMenuCursor;
extern s16 D_80100BDC;
extern u8 D_80100BEC[];
extern u8 D_8010D38B;
extern s32 gDlgTextDone;
extern s32 gPadPaused;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s16 D_80092270;

/* US 0x800CC338 */
void Reception_Menu(void) {
    s32 flag = 0x80000000;
    /* Set only in the first block, but read in a later one. GCC 2.8.1
       keeps the constant as a REG_EQUIV of `k` and loads it again at the
       add (`lui; addu`), so the retail code always adds 0x80000000. With
       the constant written at the add, cse makes a `subu`. A native build
       must set `k` on each path (it reads an unset local here). */
    s32 k;
    s16 i;
    s32 sel;
    Unk24 *p;
    Unk24 *q;

    if (gReceptionStep < 0 && gFade[3] == 0) {
        gReceptionStep &= 0x7FFFFFFF;
        if (gFade[0] != 0) {
            Fade_Start(0x10000, 0x30, 0x60000000, 0);
        }
        p = &gSprites[6];
        func_800D6FCC(p, 0x01000000, 0, 0, 0, 0x2C0, 0x1F0);
        Tim_LoadBackground(0x10);
        if (!(gSave.unkC44 >> 15)) {
            gSave.unkC44 |= 0x8000;
        }
        gDlgText = D_80101A50;
        gDlgLineDone = 0;
        gBreedStep = flag;
        gBiobankStep = flag;
        gNurseryStep = flag;
        gShopMenuFrames = 0;
        gShopMenuOpen = 0;
        Sprite_Set(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        q = p - 6;
        q[2].unk1A = 8;
        q[3].unk1A = 0xC;
        q[3].unk1E = 0;
        q[2].unk1E = 0;
        D_8010D38B = 0;
        k = 0x80000000;
    }
    if (D_8010D38B != 0) {
        if (gFade[3] == 0 && gFade[0] != 0) {
#ifdef VERSION_JP
            /* Cygnus gives the subu of the constant that retail has. */
            gLabRoom = D_8010D38B + 0x80000000;
#else
            gLabRoom = D_8010D38B + k;
#endif
            gSprites[7].unk4 = gSprites[8].unk4 = gSprites[9].unk4 =
                Shop_SlideDistance(0, 0);
            D_8010D38B = 0;
        } else {
            Shop_DrawMenu(D_80100BEC, 4, gShopMenuCursor, 0x10);
        }
        return;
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
    if (gDlgTextDone != 0) {
        gShopMenuOpen = Shop_DrawMenu(D_80100BEC, 4, gShopMenuCursor, gShopMenuFrames);
#ifdef VERSION_JP
        if (gShopMenuFrames < 12) {
            gShopMenuFrames++;
        }
#else
        if (gShopMenuFrames < 12 && gPadPaused == 0) {
            gShopMenuFrames++;
        }
        if (gShopMenuOpen != 0) {
            Shop_DrawButtonHelp(3);
        }
#endif
    }
    if (gPadPressed & SM_PAD_OK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0 && D_80092270 == 0) {
            if (gShopMenuCursor == 3) {
                sel = 1;
                goto accept;
            }
            for (i = 0; i < 3; i++) {
                if (gShopMenuCursor == i) {
                    Snd_PlaySe(1);
                    Fade_Start(0x10001, 0x30, 0x60000000, 0);
                    D_8010D38B = i + 2;
                }
            }
        }
    } else if (gPadPressed & SM_PAD_BACK) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            sel = 4;
        accept:
            Snd_PlaySe(sel);
            gReceptionStep = 0x80000003;
        }
    } else if (gPadRepeat & 0x1000) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            Snd_PlaySe(0);
            if (gShopMenuCursor != 0) {
                gShopMenuCursor--;
            } else {
                gShopMenuCursor = 3;
            }
        }
    } else if (gPadRepeat & 0x4000) {
        if (gDlgTextDone != 0 && gShopMenuOpen != 0) {
            Snd_PlaySe(0);
            if (gShopMenuCursor < 3) {
                gShopMenuCursor++;
            } else {
                gShopMenuCursor = 0;
            }
        }
    }
}
