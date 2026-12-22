#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A950_t;

extern D_8008A950_t gDmModeState;
extern s32 gPrologueTimer;
extern s16 gPrologueStep;
extern s32 D_800C2870;
extern s32 gPrologueScroll;
extern s16 D_8008A756;
extern s32 gXaDone;
extern u16 D_800B1314[][2];
extern u16 D_800B1358[][2];
extern u16 D_800B1364[][2];
extern u16 D_800B1380[][2];
extern u16 D_800B13A0[][2];
extern u16 D_800B13B0[][2];

void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_StopXa(void);
void Snd_PlayXa(s32);
void Snd_UpdateXa(void);
void Snd_FadeBgm(s32 mode, s16 id, s32 unused, s32 arg3);
void Prologue_LoadPicture1(void);
void Prologue_LoadPicture2(void);
void Prologue_LoadPicture3(void);
void Prologue_LoadPicture4(void);
void Prologue_LoadText(void);
s32 Prologue_ScrollText(u16 (*arg0)[2], s32 arg1);
s32 Prologue_DrawPicture1(s32 arg0);
s32 Prologue_DrawPicture2(s32 arg0);
void Prologue_DrawPicture3(void);
s32 Prologue_DrawPicture4(s32 arg0);

/* US 0x800A718C (JOB/DM.X) */
void Prologue_Run(void) {
    if (gDmModeState.unk2 != 0) {
        Fade_Start(0x10000, 0x20, 0x60000000, 1);
        gPrologueTimer = 0;
        gPrologueStep = 0;
        D_800C2870 = 0;
        gPrologueScroll = 0;
        gDmModeState.unk2 = 0;
        Snd_StopXa();
        Snd_PlayXa(1);
    }
    Snd_UpdateXa();
    gPrologueTimer++;
    switch (gPrologueStep) {
    case 0:
        Prologue_LoadPicture1();
        Prologue_LoadText();
        gPrologueStep++;
        break;
    case 1:
        if (Prologue_DrawPicture1(1) != 0) {
            gPrologueStep++;
        }
        break;
    case 2:
        Prologue_DrawPicture1(0);
        if (Prologue_ScrollText(D_800B1314, 0) != 0) {
            Fade_Start(0x10001, 0x20, 0x60000000, 1);
            gPrologueStep++;
        }
        break;
    case 3:
        Prologue_DrawPicture1(0);
        if (D_8008A756 == 0) {
            Prologue_LoadPicture2();
            Prologue_LoadText();
            Fade_Start(0x10000, 0x20, 0x60000000, 1);
            gPrologueStep++;
        }
        break;
    case 4:
        Prologue_DrawPicture2(0);
        if (D_8008A756 == 0 && Prologue_ScrollText(D_800B1358, 0) != 0) {
            Prologue_LoadText();
            gPrologueStep++;
        }
        break;
    case 5:
        if (Prologue_DrawPicture2(1) != 0 && Prologue_ScrollText(D_800B1364, 0) != 0) {
            Fade_Start(0x10001, 0x20, 0x60000000, 1);
            gPrologueStep++;
        }
        break;
    case 6:
        Prologue_DrawPicture2(1);
        if (D_8008A756 == 0) {
            Prologue_LoadPicture3();
            Prologue_LoadText();
            Fade_Start(0x10000, 0x20, 0x60000000, 1);
            gPrologueStep++;
        }
        break;
    case 7:
        Prologue_DrawPicture3();
        if (D_8008A756 == 0 && Prologue_ScrollText(D_800B1380, 0) != 0) {
            Fade_Start(0x10001, 0x20, 0x60000000, 1);
            gPrologueStep++;
        }
        break;
    case 8:
        Prologue_DrawPicture3();
        if (D_8008A756 == 0) {
            Prologue_LoadPicture4();
            Prologue_LoadText();
            Fade_Start(0x10000, 0x20, 0x60000000, 1);
            gPrologueStep++;
        }
        break;
    case 9:
        Prologue_DrawPicture4(0);
        if (D_8008A756 == 0 && Prologue_ScrollText(D_800B13A0, 0) != 0) {
            Prologue_LoadText();
            gPrologueStep++;
        }
        break;
    case 10:
        if (Prologue_DrawPicture4(1) != 0 && Prologue_ScrollText(D_800B13B0, 1) != 0) {
            Fade_Start(0x10001, 8, 0x50000000, 1);
            Snd_FadeBgm(1, 0, 0x10E, 0x1E);
            gPrologueStep++;
        }
        break;
    case 11:
        Prologue_ScrollText(D_800B13B0, 1);
        Prologue_DrawPicture4(0);
        if (D_8008A756 == 0 && (gXaDone != 0 || gPrologueTimer >= 0xD49)) {
            Snd_StopXa();
            *(s32 *)&gDmModeState = 0x10006;
        }
        break;
    }
}
