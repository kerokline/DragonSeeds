#include "sm.h"

/* A PsyQ POLY_G4 (libgpu.h layout). */
typedef struct {
    /* 0x00 */ u32 tag;
    /* 0x04 */ u8 r0;
    /* 0x05 */ u8 g0;
    /* 0x06 */ u8 b0;
    /* 0x07 */ u8 code;
    /* 0x08 */ s16 x0;
    /* 0x0A */ s16 y0;
    /* 0x0C */ u8 r1;
    /* 0x0D */ u8 g1;
    /* 0x0E */ u8 b1;
    /* 0x0F */ u8 pad1;
    /* 0x10 */ s16 x1;
    /* 0x12 */ s16 y1;
    /* 0x14 */ u8 r2;
    /* 0x15 */ u8 g2;
    /* 0x16 */ u8 b2;
    /* 0x17 */ u8 pad2;
    /* 0x18 */ s16 x2;
    /* 0x1A */ s16 y2;
    /* 0x1C */ u8 r3;
    /* 0x1D */ u8 g3;
    /* 0x1E */ u8 b3;
    /* 0x1F */ u8 pad3;
    /* 0x20 */ s16 x3;
    /* 0x22 */ s16 y3;
} POLY_G4;

/* Functions in the US exe that are not named yet. */
void func_80035440(void *arg0, void *arg1, s32 arg2);
void func_80035E30(void *arg0, void *arg1, s32 arg2);
void func_800468F0(s32 arg0);
void func_80046C6C(s32 arg0);
void func_800499C0(void *arg0, s32 arg1);
void func_800499F0(void *arg0, s32 arg1);
void func_80049A40(void *arg0);

void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void Dlg_ResetText(void);
void Shop_DrawFace(Unk24 arg0, Unk24 arg1);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern s32 gPadPaused;
extern u8 gShopSlideStep;
extern u8 D_8010DAA0;
extern u8 D_8010D388;
extern u8 D_8010D389;
extern s16 gFade[];
extern u8 gDlgLineDone;
extern Unk24 gSprites[];
extern void *gDlgText;
extern u8 D_80101450[];
extern u8 D_80107DA4[];
extern u8 D_80109DA0[];
extern u8 D_801023FC[];
extern u8 D_80101FD0[];
extern u8 D_801061D4[];
extern u8 D_801045D4[];
extern u8 D_801048A8[];
extern u8 D_801051E8[];
extern u8 D_801052F4[];
extern u8 D_80105B94[];
extern u8 D_801014F0[];
extern u8 D_801015FC[];
extern u8 D_801017A0[];
extern u8 D_8010538C[];
extern u8 D_801020DC[];
extern u8 D_801067A8[];
#ifdef VERSION_JP
/* JP text objects (JP addresses) that have no US name yet. */
extern u8 D_800F4EA0_jp[];
extern u8 D_800F769C_jp[];
extern u8 D_800F672C_jp[];
extern u8 D_800F68CC_jp[];
extern u8 D_800F6D44_jp[];
extern u8 D_800F6DAC_jp[];
extern u8 D_800F6E14_jp[];
extern u8 D_800F72F4_jp[];
extern u8 D_80101B80[];
extern u8 D_80101708[];
extern u8 D_800F783C_jp[];
#endif
extern s32 gLabRoom;
extern s32 gNurseryStep;
extern POLY_G4 D_8010DAB8;
extern s16 D_800972FC;
extern u8 gOt3[][20];
extern void (*gLabRoomFuncs[])(void);

/* US 0x800CB2AC */
void Lab_RunRoom(void) {
    s16 i;

#ifndef VERSION_JP
    if (gPadPaused == 0) {
        D_8010D388 = gShopSlideStep;
        D_8010D389 = D_8010DAA0;
    } else {
        gShopSlideStep = D_8010D388;
        D_8010DAA0 = D_8010D389;
    }
#endif
    if (gFade[3] == 0) {
        if (gFade[0] == 0) {
            if (gDlgLineDone == 1 && gSprites[7].unk4 == 0 &&
                gSprites[6].unk14 == 0x80) {
#ifdef VERSION_JP
                if (gDlgText == D_80107DA4 || gDlgText == D_80109DA0) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0, -1);
                } else if (gDlgText == D_800F4EA0_jp) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0xD, -1);
                } else if (gDlgText == D_801014F0 || gDlgText == D_801015FC ||
                           gDlgText == D_801023FC || gDlgText == D_800F769C_jp ||
                           gDlgText == D_800F672C_jp || gDlgText == D_800F68CC_jp ||
                           gDlgText == D_800F6D44_jp || gDlgText == D_800F6DAC_jp ||
                           gDlgText == D_800F6E14_jp || gDlgText == D_800F72F4_jp) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110000);
                } else if (gDlgText == D_80101B80) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 2);
                } else if (gDlgText == D_80101FD0) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110003);
                } else if (gDlgText == D_80101708) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0xD);
                } else if (gDlgText == D_801017A0) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110013);
                } else if (gDlgText == D_800F783C_jp) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x11000D);
                } else if (gDlgText == D_801020DC) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x11002B);
                } else if (gDlgText == D_801067A8) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0, 0x11005E);
                } else {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
                }
#else
                if (gDlgText == D_80101450 || gDlgText == D_80107DA4 ||
                    gDlgText == D_80109DA0) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0x13, -1);
                } else if (gDlgText == D_801023FC) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110007);
                } else if (gDlgText == D_80101FD0 || gDlgText == D_801061D4 ||
                           gDlgText == D_801045D4 || gDlgText == D_801048A8 ||
                           gDlgText == D_801051E8 || gDlgText == D_801052F4 ||
                           gDlgText == D_80105B94) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110000);
                } else if (gDlgText == D_801014F0) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110013);
                } else if (gDlgText == D_801015FC || gDlgText == D_801017A0) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110026);
                } else if (gDlgText == D_8010538C) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x110039);
                } else if (gDlgText == D_801020DC) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, 0x11005F);
                } else if (gDlgText == D_801067A8) {
                    Dlg_DrawText(gDlgText, 8, 0xB0, 0x13, 0x1100AB);
                } else {
                    Dlg_DrawText(gDlgText, 8, 0xB0, -1, -1);
                }
#endif
            } else if (gDlgLineDone == 0) {
                gDlgLineDone = 1;
                Dlg_ResetText();
            }
        }
        if (gFade[3] == 0 && gFade[0] != 0) {
            gSprites[7].unk4 = gSprites[8].unk4 = gSprites[9].unk4 =
                Shop_SlideDistance(0, 0);
        }
    }
    if (gSprites[7].unk4 == 0 && gSprites[6].unk14 == 0x80 && gDlgLineDone != 2 &&
        (gLabRoom != 4 || gNurseryStep != 3)) {
        Shop_DrawFace(gSprites[8], gSprites[9]);
    }
    if (gSprites[7].unk4 != 0xC4 && gSprites[6].unk14 == 0x80 && gDlgLineDone != 2 &&
        (gLabRoom != 4 || gNurseryStep != 3)) {
        func_80035E30(&gSprites[7], gOt3[D_800972FC], 0);
    }
    if (gSprites[7].unk4 == 0 && gSprites[6].unk14 == 0x80 && gDlgLineDone != 2 &&
        gNurseryStep != 3) {
        func_80049A40(&D_8010DAB8);
        func_800499C0(&D_8010DAB8, 1);
        func_800499F0(&D_8010DAB8, 1);
        D_8010DAB8.x0 = -0xA0;
        D_8010DAB8.y0 = 0x34;
        D_8010DAB8.x1 = 0xA0;
        D_8010DAB8.y1 = 0x34;
        D_8010DAB8.x2 = -0xA0;
        D_8010DAB8.y2 = 0x78;
        D_8010DAB8.x3 = 0xA0;
        D_8010DAB8.y3 = 0x78;
        D_8010DAB8.r0 = 0;
        D_8010DAB8.g0 = 0x32;
        D_8010DAB8.b0 = 0x96;
        D_8010DAB8.r1 = 0;
        D_8010DAB8.g1 = 0x32;
        D_8010DAB8.b1 = 0x96;
        D_8010DAB8.r2 = 0;
        D_8010DAB8.g2 = 0;
        D_8010DAB8.b2 = 0;
        D_8010DAB8.r3 = 0;
        D_8010DAB8.g3 = 0;
        D_8010DAB8.b3 = 0;
        func_80035440(&D_8010DAB8, gOt3[D_800972FC], 0);
    }
    gLabRoomFuncs[gLabRoom]();
    for (i = 0; i < 2; i++) {
        gSprites[6].unkC = i * 2 + 7;
        gSprites[6].unk8 = 0x100 - i * 192;
        gSprites[6].unkA = 0xF0;
        gSprites[6].unk4 = i * 256 - 0xA0;
        gSprites[6].unk6 = -0x78;
        func_80035E30(&gSprites[6], gOt3[D_800972FC], 1);
    }
    func_80046C6C(0);
    func_800468F0(1);
}
