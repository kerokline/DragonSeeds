#include "sm.h"

/* Functions in the US exe that are not named yet. */
void File_Load(char *name, s32 dst);
void Box_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Dlg_InitWindow(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void Tim_LoadBackground(s32 arg0);
void Portrait_Load(s32 arg0);
void Card_ResetProbe(void);
s32 Card_Probe(s32 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Portrait_Draw(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80035440(void *arg0, void *arg1, s32 arg2);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80049960(s32 arg0, void *arg1);
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);
void Mem_Clear(void *arg0, s32 arg1);
void Menu_DrawChoiceBox(s32 arg0, s32 arg1, s32 arg2);
void Menu_ResetChoiceBox(s32 arg0);
void Dragon_ClearRecord(s32 arg0);
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                        s32 arg6);
void Forest_PickWildDragons(s32 arg0, s32 arg1);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                        s32 arg6, s32 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Gfx_InitView(void);
void Model_LoadDragon(s32 arg0, s32 arg1, s32 arg2);
void Model_LoadGearFiles(void);
void Model_UnpackGear(s32 arg0, s32 arg1, s32 arg2);
void Model_InitCoords(void);
void Model_LinkObjects(s32 arg0, s32 arg1, s32 arg2);
void Model_SetAnim(s32 arg0, s32 arg1);
void Model_Draw(s32 arg0, s32 arg1);
/* Functions in this overlay. */
void Dlg_ResetText(void);
void Dlg_DrawPageIconIfMore(s32 arg0);
void Dlg_DrawPageIcon(s32 arg0);
void Dlg_AnimateFace(s32 arg0);
void Menu_DrawList(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);
void Forest_DrawWildStatus(s32 arg0, s32 arg1);
void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

/* One save record, 0x82 bytes on US. The field name is the offset in the US
 * build. JP names are 6 glyphs, not 10: the fields after the name are 0x10
 * lower, and the record is 0x72 bytes. */
typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
#ifdef VERSION_JP
    /* 0x04 */ u16 unk4[6];
    /* 0x10 */ u8 pad18[8];
#else
    /* 0x04 */ u16 unk4[10];
    /* 0x18 */ u8 pad18[0x10];
#endif
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 unk2A;
    /* 0x2B */ u8 unk2B;
    /* 0x2C */ u8 pad2C[0xA];
    /* 0x36 */ u16 unk36;
    /* 0x38 */ u16 unk38;
    /* 0x3A */ u16 unk3A;
    /* 0x3C */ u16 pad3C;
    /* 0x3E */ u16 unk3E;
    /* 0x40 */ u16 pad40;
    /* 0x42 */ u16 unk42;
    /* 0x44 */ u16 pad44;
    /* 0x46 */ u16 unk46;
    /* 0x48 */ u8 pad48[0x18];
    /* 0x60 */ u8 unk60;
    /* 0x61 */ u8 pad61[0xE];
    /* 0x6F */ u8 unk6F;
    /* 0x70 */ u8 pad70[5];
    /* 0x75 */ u8 unk75;
    /* 0x76 */ u8 pad76[0xC];
} Rec82;

#ifdef VERSION_JP
typedef struct {
    /* 0x000 */ u8 unk0[0x310];
    /* 0x310 */ Rec82 rec[17];
    /* 0xAA2 */ u8 padBC2[0x78];
    /* 0xB1A */ u16 unkC4A;
    /* 0xB1C */ u16 padC4C;
    /* 0xB1E */ u16 unkC4E;
} Unk84350;
#else
typedef struct {
    /* 0x000 */ u8 unk0[0x320];
    /* 0x320 */ Rec82 rec[17];
    /* 0xBC2 */ u8 padBC2[0x88];
    /* 0xC4A */ u16 unkC4A;
    /* 0xC4C */ u16 padC4C;
    /* 0xC4E */ u16 unkC4E;
} Unk84350;
#endif

typedef struct {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
} Unk91DF8;

typedef struct {
    /* 0x0 */ u8 unk0[3];
    /* 0x3 */ u8 unk3;
    /* 0x4 */ s32 unk4;
} Unk92158;

typedef struct {
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ s32 unk4;
    /* 0x8 */ u8 unk8[0xC];
} Unk5AC58;

typedef struct {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8 unk20[0x28];
} Unk8D770;

typedef struct {
    /* 0x0 */ u8 species;
    /* 0x1 */ u8 type;
    /* 0x2 */ u8 stage;
    /* 0x3 */ u8 path;
    /* 0x4 */ u8 gear0;
    /* 0x5 */ u8 gear1;
} WildForm;

typedef struct {
    /* 0x00 */ u8 unk0[0xC];
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
} Unk931F8Pad;

typedef struct {
    /* 0x00 */ u8 unk0[4];
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 unk8[4];
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
} Unk931F8;

extern s16 D_8008A77A;
extern s16 D_8008A756;
extern s32 gFrameCount;
extern s32 D_8008A778;
extern char D_8009DE74[];
extern s32 D_8010D230[];
extern s32 gSceneState[];
extern s32 D_8010D1E0;
extern s32 D_8010D228;
extern s32 D_8010D234;
extern s32 D_8010D244;
extern s32 D_8010D258;
extern s32 D_8010D25C;
extern s32 D_800E48D4;
extern s32 D_800E48F4;
extern u8 gNowLoading;
extern Unk8D770 gCardPort[];
extern Unk84350 gSave;
extern s32 gPadPaused;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s32 gDlgTextDone;
extern s32 D_80092150;
extern Unk92158 D_80092158[];
extern Unk24 gSprites[];
extern Unk24 D_80092290[];
extern u8 D_80092078[];
extern Unk5AC58 gOt0[];
extern u8 gOt3[][20];
extern s16 D_800972FC;
extern s8 gBiobankLastCell;
extern s16 gModelRots[3];
extern Unk91DF8 gModelCoords;
extern Unk931F8 gBoxes[];
extern s32 gForestWildIds[];
extern WildForm gWildDragonForms[];
extern s16 gWildDragonStats[][7];
#ifdef VERSION_JP
extern u16 D_800DFD50[][6];
extern s16 gSpeciesNames[][8];
extern s16 gTypeNames[][2];
#define FR_UNPAUSED 1
#define FR_NAME_LEN 6
#else
extern u16 D_800DFD50[][10];
extern s16 gSpeciesNames[][12];
extern s16 gTypeNames[][7];
#define FR_UNPAUSED (gPadPaused == 0)
#define FR_NAME_LEN 10
#endif
extern u8 D_800E4694[][6];
extern void *D_800F1938[];
extern void *D_800F321C[];
extern u8 *D_800F3530[];
extern s32 D_800F3540[];
extern s32 D_800F3550[][4];
extern u8 D_800F3590[];
extern u8 D_800F1CDC[];
extern u8 D_800F1D74[];
extern u8 D_800F194C[];
extern u8 D_800F1BAC[];
extern u8 D_800F1C44[];
extern u8 D_800F322C[];
extern u8 D_800F32C4[];
extern u8 D_800F335C[];
extern u8 D_800F33F4[];

/* US 0x800B5EDC */
void Forest_Run(void) {
    s32 i;
    s32 j;
    s32 n;
    s32 x;
    s32 y;
    s32 sp;
    s32 idx;
    s32 row;
    s32 c;
    s32 form;
    void *text;
    s32 arg;

    if (D_8008A77A != 0) {
        File_Load(D_8009DE74, 0x80160000);
        for (i = 14; i >= 0; i--) {
            D_8010D230[i] = 0;
        }
        Box_Set(0, 0x60000000, -0xA0, 0x34, 0x140, 0x44, 0x96, 0x32, 0);
        Dlg_InitWindow(0, 0xAC, 0x140, 0x44);
        Sprite_Set(2, 0, 0x300, 0x100, 0, 0, 0, 0x48, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(3, 0, 0x380, 0x120, 0, 0, 0, 0x50, 0x18, 0, 0x20, 0x380, 0x1E6);
        Sprite_Set(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4);
        Sprite_Set(6, 1, 0x240, 0x31C, 0x1000000, 0x90, 0x1F0, 0x80, 0x20, 0, 0x1E0, 0x2C0, 0x1F2);
        Sprite_Set(7, 1, 0x1C0, 0x100, 0x1000000, 0x90, 0x10, 0xB0, 0xE0, 0, 0, 0x2C0, 0x1F2);
        Sprite_Set(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Sprite_Set(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Tim_LoadBackground(D_800E48D4);
        Portrait_Load(D_800E48F4);
        gSceneState[1] = 0;
        gCardPort[0].unk1C = 8;
        gCardPort[1].unk1C = 8;
        gNowLoading = 0;
        D_8008A77A = 0;
    }
    switch (gSceneState[1]) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x50000000, 0);
        D_8010D230[4] = 0;
        D_8010D230[0] = 0xB0;
        Card_ResetProbe();
        gSceneState[1]++;
    case 1:
        D_8010D230[10] = Card_Probe(1);
        if (D_8008A756 != 0) {
            break;
        }
        if (D_8010D230[0] > 0) {
            if (FR_UNPAUSED) {
                D_8010D230[0] -= 0x10;
            }
        } else {
            D_8010D230[0] = 0;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(D_8010D230[0] - 8, -0x68, D_8010D230[2], 0x40);
        D_8010D230[4]++;
        if (D_8010D230[4] < 0x1E) {
            break;
        }
        if (D_8010D230[10] == 0) {
            break;
        }
#ifndef VERSION_JP
        if (D_8010D230[0] != 0) {
            break;
        }
#endif
        gSceneState[1]++;
        D_8010D228 = 0;
        if (gSave.rec[0].unk0 == 0 || gSave.rec[0].unk3 == 0) {
            D_8010D228 = 1;
        }
        j = 0;
        for (i = 1; i < 0x11; i++) {
            if (gSave.rec[i].unk0 == 0) {
                j = 1;
                break;
            }
        }
        if (D_8010D258 == 1 && j != 0 &&
            ((gSave.unkC4E & 8) || (gSave.rec[0].unk3 != 0 && gSave.rec[0].unk28 == 3))) {
        } else {
            D_8010D228 |= 2;
        }
        break;
    case 2:
        Dlg_ResetText();
        if (!(gSave.unkC4A & 1)) {
            gSave.unkC4A |= 1;
            D_8010D234 = 3;
        } else if (!((D_8010D228 >> 1) & 1)) {
            D_8010D234 = 4;
        } else {
            D_8010D234 = Rng_Range(3);
        }
        gSceneState[2] = 0;
        gSceneState[1]++;
    case 3:
        text = D_800F1938[D_8010D230[1]];
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
            gSceneState[1]++;
        }
        break;
    case 4:
        gSprites[2].unk1A = 8;
        gSprites[2].unk1E = 0;
        gSprites[3].unk1A = 0xC;
        gSprites[3].unk1E = 0;
        D_8010D230[3] = 0;
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gSceneState[1]++;
    case 5:
        if (D_8008A756 == 0) {
            Menu_DrawList(D_800F3530[D_8010D228], D_800F3540[D_8010D228], -1, D_8010D230[3]);
            if (FR_UNPAUSED) {
                D_8010D230[3]++;
            }
            if (D_8010D230[3] >= 10) {
                gSceneState[1]++;
            }
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        break;
    case 6:
        gSprites[2].unk1E = 0x1000;
        gSprites[3].unk1E = 0x1000;
        gSceneState[1]++;
    case 7:
        if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            if (--gSceneState[2] < 0) {
                gSceneState[2] = D_800F3540[D_8010D228] - 1;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            gSceneState[2]++;
            if (gSceneState[2] >= D_800F3540[D_8010D228]) {
                gSceneState[2] = 0;
            }
        }
        Menu_DrawList(D_800F3530[D_8010D228], D_800F3540[D_8010D228], gSceneState[2], D_8010D230[3]);
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            gSceneState[1] = D_800F3550[D_8010D228][gSceneState[2]];
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gSceneState[1] = 8;
        }
#ifndef VERSION_JP
        Sprite_Set(1, 0, 0x300, 0x100, 0, 0x10, 0x7A, 0x38, 0x30, 0xB8, 0xA0, 0x380, 0x1E4);
        func_80035610(&gSprites[1], &gOt0[D_800972FC], 2);
#endif
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        break;
    case 8:
        Dlg_ResetText();
        gSceneState[3] = 0;
        gSceneState[1]++;
    case 9:
        text = D_800F1CDC;
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        switch (gSceneState[3]) {
        case 0:
            if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                Fade_Start(0x10001, 0x20, 0x50000000, 0);
                Snd_FadeBgm(1, 0, 0x10E, 0x1E);
                gSceneState[3]++;
            }
            break;
        case 1:
            if (D_8008A756 == 0) {
                gSceneState[3] = 2;
            }
            break;
        default:
            gSceneState[1] = 0x64;
            break;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        break;
    case 10:
        Dlg_ResetText();
        gSprites[2].unk1A = 8;
        gSprites[2].unk1E = 0;
        gSprites[3].unk1A = 0xC;
        gSprites[3].unk1E = 0;
        D_8010D230[3] = 0;
        gSceneState[1]++;
    case 11:
        text = D_800F1D74;
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        if (gDlgTextDone != 0) {
            Menu_DrawList(D_800F3590, 4, -1, D_8010D230[3]);
            if (FR_UNPAUSED) {
                D_8010D230[3]++;
            }
            if (D_8010D230[3] >= 10) {
                gSceneState[1]++;
            }
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        break;
    case 12:
        gSprites[2].unk1E = 0x1000;
        gSprites[3].unk1E = 0x1000;
        gSceneState[1]++;
    case 13:
        text = D_800F1D74;
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            if (--gSceneState[3] < 0) {
                gSceneState[3] = 3;
            }
        } else if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            if (++gSceneState[3] >= 4) {
                gSceneState[3] = 0;
            }
        }
        Menu_DrawList(D_800F3590, 4, gSceneState[3], 0x1E);
        if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            gSceneState[1]++;
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gSceneState[1] = 4;
        }
#ifndef VERSION_JP
        Sprite_Set(1, 0, 0x300, 0x100, 0, 0x10, 0x7A, 0x38, 0x30, 0xB8, 0xA0, 0x380, 0x1E4);
        func_80035610(&gSprites[1], &gOt0[D_800972FC], 2);
#endif
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        break;
    case 14:
        Dlg_ResetText();
        D_8010D234 = Rng_Range(5);
        gSceneState[1]++;
    case 15:
        text = D_800F321C[gSceneState[3]];
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        if (gDlgTextDone != 0) {
            Dlg_DrawPageIcon(4);
            if (gPadPressed & SM_PAD_CLOSE) {
                Snd_PlaySe(3);
                gSceneState[1] = 10;
            }
        }
        break;
    case 16:
        Dlg_ResetText();
        D_8010D244 = 0;
        Menu_ResetChoiceBox(0);
        gSceneState[1]++;
    case 17:
        text = D_800F194C;
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        if (gDlgTextDone != 0) {
            if (D_80092150 != 0) {
                if (gPadPressed & 0x5000) {
                    Snd_PlaySe(0);
                    D_8010D230[5]++;
                } else if (gPadPressed & SM_PAD_OK) {
                    Snd_PlaySe(1);
                    if (D_8010D230[5] == 0) {
                        gSceneState[1] = 0x12;
                    } else {
                        gSceneState[1] = 0x14;
                    }
                } else if (gPadPressed & SM_PAD_BACK) {
                    Snd_PlaySe(4);
                    gSceneState[1] = 0x14;
                }
            }
            D_8010D230[5] &= 1;
            Menu_DrawChoiceBox(D_8010D230[5], 0, 2);
        }
        break;
    case 18:
        Dlg_ResetText();
        gBiobankLastCell = 0;
        gSceneState[1]++;
    case 19:
        text = D_800F1BAC;
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
            gSceneState[1] = 4;
            Dragon_ClearRecord(0);
            D_8010D228 |= 1;
            if (!(gSave.unkC4E & 8)) {
                D_8010D228 |= 2;
            }
        }
        break;
    case 20:
        Dlg_ResetText();
        gSceneState[1]++;
    case 21:
        text = D_800F1C44;
        Dlg_DrawText(text, 8, 0xB0, -1, -1);
        Dlg_DrawPageIconIfMore(4);
        Dlg_AnimateFace(0);
        Portrait_Draw(-8, -0x68, D_8010D230[2], 0x40);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
            gSceneState[1] = 4;
        }
        break;
    case 22:
        Forest_PickWildDragons(1, D_8010D230[10]);
        D_8010D1E0 = 0;
        D_8010D230[0] = 0;
        gSceneState[3] = 0;
        gSceneState[1]++;
    case 23:
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        switch (gSceneState[3]) {
        case 0:
            Dlg_ResetText();
            gSceneState[3]++;
        case 1:
            text = D_800F322C;
            Dlg_DrawText(text, 8, 0xB0, -1, -1);
            if (gDlgTextDone != 0) {
                Dlg_DrawPageIcon(4);
                if (gPadPressed & SM_PAD_CLOSE) {
                    Snd_PlaySe(3);
                    gSceneState[3]++;
                }
            }
            break;
        case 2:
            Dlg_ResetText();
            D_8010D230[0] = 0;
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            gSceneState[3]++;
        case 3:
            if (D_8008A756 == 0) {
                text = D_800F32C4;
                Dlg_DrawText(text, 8, 0xB0, -1, -1);
                if (gDlgTextDone != 0) {
                    if (gPadPressed & SM_PAD_OK) {
                        Snd_PlaySe(1);
                        gSceneState[3]++;
                    } else if (gPadPressed & SM_PAD_BACK) {
                        Snd_PlaySe(4);
                        gSceneState[1] = 4;
                    } else {
                        if (gPadPressed & 0x1000) {
                            Snd_PlaySe(0);
                            if (D_8010D1E0 > 0) {
                                D_8010D1E0--;
                            } else {
                                D_8010D1E0 = 2;
                            }
                        }
                        if (gPadPressed & 0x4000) {
                            Snd_PlaySe(0);
                            if (D_8010D1E0 >= 2) {
                                D_8010D1E0 = 0;
                            } else {
                                D_8010D1E0++;
                            }
                        }
                    }
                }
            }
            x = 0x10;
            y = 0x38;
            /* REFACTOR(weight): the form names are read through a byte offset
             * (c = row * 24) set before the inner loop, not as
             * gSpeciesNames[row][i]. The address is the same, but loop.c then
             * has no row-multiply movables in the inner loop, so it keeps
             * the hoists of retail. Same form in sub-state 5. */
            for (n = 0; n < 3; n++) {
                c = gWildDragonForms[gForestWildIds[n]].species;
                if (c >= 10) {
                    c -= 10;
                }
                c *= 3;
#ifdef VERSION_JP
                for (i = 0; i < 5; i++) {
                    Text_DrawGlyph(gSpeciesNames[c][i], x + i * 16, y + n * 0x10, 3);
                }
#else
                c *= 24;
                for (i = 0; i < 10; i++) {
                    Text_DrawGlyph(*(s16 *)((u8 *)gSpeciesNames + c + i * 2), x + i * 8, y + n * 0x10, 3);
                }
#endif
                Text_DrawGlyph(0x5A7, x + 0x50, y + n * 0x10, 3);
                c = gWildDragonForms[gForestWildIds[n]].type;
#ifdef VERSION_JP
                Text_DrawGlyph(gTypeNames[c][0], x + 0x58, y + n * 0x10, 3);
                Text_DrawGlyph(0x4AB, x + 0x68, y + n * 0x10, 3);
#else
                for (j = 0; j < 4; j++) {
                    Text_DrawGlyph(gTypeNames[c][j], x + 0x58 + j * 8, y + n * 0x10, 3);
                }
#endif
            }
            Box_Set(1, 0x50000000, -0xA0, -0x78, 0x78, 0x10, 0x96, 0x32, 0);
            n = (gFrameCount << 3) & 0xFF;
            if (n & 0x80) {
                c = n = 0x11F - n;
            } else {
                c = n = n + 0x20;
            }
            gBoxes[1].unk4 = x - 0xA0;
            gBoxes[1].unkE = c;
            gBoxes[1].unkD = c;
            gBoxes[1].unkC = c;
            gBoxes[1].unk6 = y - 0x78 + D_8010D1E0 * 16;
            func_80035360(&gBoxes[1], &gOt0[D_800972FC], 4);
            Box_Set(1, 0x60000000, x - 0xA4, y - 0x7C, 0x80, 0x38, 0x96, 0x32, 0);
            func_80035360(&gBoxes[1], &gOt0[D_800972FC], 4);
            break;
        case 4:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            gSceneState[3]++;
        case 5:
            arg = -1;
            if (D_8008A756 == 0) {
                gSceneState[3]++;
            }
            Dlg_DrawText(D_800F32C4, 8, 0xB0, arg, arg);
            x = 0x10;
            y = 0x38;
            for (n = 0; n < 3; n++) {
                c = gWildDragonForms[gForestWildIds[n]].species;
                if (c >= 10) {
                    c -= 10;
                }
                c *= 3;
#ifdef VERSION_JP
                for (i = 0; i < 5; i++) {
                    Text_DrawGlyph(gSpeciesNames[c][i], x + i * 16, y + n * 0x10, 3);
                }
#else
                c *= 24;
                for (i = 0; i < 5; i++) {
                    Text_DrawGlyph(*(s16 *)((u8 *)gSpeciesNames + c + i * 2), x + i * 8, y + n * 0x10, 3);
                }
#endif
                Text_DrawGlyph(0x5A7, x + 0x50, y + n * 0x10, 3);
                c = gWildDragonForms[gForestWildIds[n]].type;
#ifdef VERSION_JP
                Text_DrawGlyph(gTypeNames[c][0], x + 0x58, y + n * 0x10, 3);
                Text_DrawGlyph(0x4AB, x + 0x68, y + n * 0x10, 3);
#else
                for (j = 0; j < 4; j++) {
                    Text_DrawGlyph(gTypeNames[c][j], x + 0x58 + j * 8, y + n * 0x10, 3);
                }
#endif
            }
            break;
        case 6:
            D_8010D230[3] = gWildDragonStats[gForestWildIds[D_8010D1E0]][0];
            D_8010D230[4] = gWildDragonStats[gForestWildIds[D_8010D1E0]][2];
            D_8010D230[5] = gWildDragonStats[gForestWildIds[D_8010D1E0]][3];
            D_8010D230[6] = gWildDragonStats[gForestWildIds[D_8010D1E0]][4];
            D_8010D230[7] = gWildDragonStats[gForestWildIds[D_8010D1E0]][5];
            D_8010D230[8] = gWildDragonStats[gForestWildIds[D_8010D1E0]][6];
            Gfx_InitView();
            Model_LoadDragon(0, gWildDragonForms[gForestWildIds[D_8010D1E0]].species,
                          D_800E4694[gWildDragonForms[gForestWildIds[D_8010D1E0]].path]
                                    [gWildDragonForms[gForestWildIds[D_8010D1E0]].stage]);
            Model_LoadGearFiles();
            Model_UnpackGear(0, gWildDragonForms[gForestWildIds[D_8010D1E0]].gear0,
                          gWildDragonForms[gForestWildIds[D_8010D1E0]].gear1);
            Model_InitCoords();
            Model_LinkObjects(0, 0, 0);
            Model_SetAnim(0, 0);
            gModelRots[0] = -0x20;
            gModelRots[1] = 0x850;
            gModelRots[2] = 0x800;
            gModelCoords.unk18 = -0xA0;
            gModelCoords.unk1C = 0x200;
            gModelCoords.unk20 = 0x1400;
            form = gWildDragonForms[gForestWildIds[D_8010D1E0]].species;
            if (form == 8 || form == 0x12) {
                n = D_800E4694[gWildDragonForms[gForestWildIds[D_8010D1E0]].path]
                              [gWildDragonForms[gForestWildIds[D_8010D1E0]].stage];
                if (n != 0) {
                    if (n < 3) {
                        gModelCoords.unk1C = 0x300;
                    } else if (n < 0xB) {
                        if (n > 8) {
                            gModelCoords.unk1C = 0x300;
                        }
                    }
                }
            }
            Fade_Start(0x10000, 0x20, 0x60000000, 0);
            D_8010D230[0] = 0xB0;
            gSceneState[3]++;
            break;
        case 7:
            if (D_8008A756 == 0) {
                gSceneState[3]++;
            }
            Forest_DrawWildStatus(0xA0, 0x18);
            Model_Draw(0, 0);
            break;
        case 8:
            Dlg_ResetText();
            D_80092158[0].unk3 = 1;
            D_80092158[0].unk4 = 0xE1000000;
            D_80092158[1].unk3 = 1;
            D_80092158[1].unk4 = 0xE1000000;
            D_8010D234 = 0;
            Menu_ResetChoiceBox(0);
            gSceneState[3]++;
        case 9:
            text = D_800F335C;
            Dlg_DrawText(text, 8, 0xB0, -1, -1);
            if (gDlgTextDone != 0) {
                if (D_80092150 != 0) {
                    if (gPadPressed & 0x5000) {
                        Snd_PlaySe(0);
                        D_8010D230[1]++;
                    } else if (gPadPressed & SM_PAD_OK) {
                        Snd_PlaySe(1);
                        if (D_8010D230[1] == 0) {
                            D_8010D230[11] = 0;
                            gSceneState[3]++;
                        } else {
                            D_8010D230[11] = 1;
                            gSceneState[3] = 0xE;
                        }
                    } else if (gPadPressed & SM_PAD_BACK) {
                        Snd_PlaySe(4);
                        D_8010D25C = 1;
                        gSceneState[3] = 0xE;
                    }
                }
                D_8010D230[1] &= 1;
                Menu_DrawChoiceBox(D_8010D230[1], 0, 2);
            }
            Forest_DrawWildStatus(0xA0, 0x18);
            Model_Draw(0, 0);
            break;
        case 10:
            Dlg_ResetText();
            D_8010D230[0] = 0xB0;
            gSceneState[3]++;
        case 11:
            if (D_8010D230[0] > 0) {
                D_8010D230[0] -= 0x10;
                Forest_DrawWildStatus(0x150 - D_8010D230[0], 0x18);
            } else {
                D_8010D230[0] = 0;
                text = D_800F33F4;
                Dlg_DrawText(text, 8, 0xB0, -1, -1);
                Dlg_DrawPageIconIfMore(4);
                if (gDlgTextDone != 0 && (gPadPressed & SM_PAD_CLOSE)) {
                    j = 0;
                    for (i = 1; i < 0x11; i++) {
                        if (gSave.rec[i].unk0 == 0) {
                            j = i;
                            break;
                        }
                    }
                    Mem_Clear(&gSave.rec[j], sizeof(Rec82));
                    n = D_8010D1E0;
                    gSave.rec[j].unk0 = 2;
                    for (i = 0; i < FR_NAME_LEN; i++) {
                        gSave.rec[j].unk4[i] = D_800DFD50[gForestWildIds[n]][i];
                    }
                    gSave.rec[j].unk1 = gWildDragonForms[gForestWildIds[n]].species;
                    gSave.rec[j].unk2 = gWildDragonForms[gForestWildIds[n]].type;
                    gSave.rec[j].unk28 = gWildDragonForms[gForestWildIds[n]].stage;
                    gSave.rec[j].unk29 = gWildDragonForms[gForestWildIds[n]].path;
                    gSave.rec[j].unk6F = gWildDragonForms[gForestWildIds[n]].gear0;
                    gSave.rec[j].unk75 = gWildDragonForms[gForestWildIds[n]].gear1;
#ifdef VERSION_JP
                    gSave.rec[j].unk2A = 5;
#else
                    gSave.rec[j].unk2A = 3;
                    gSave.rec[j].unk2B = 5;
#endif
                    gSave.rec[j].unk3 = 1;
                    gSave.rec[j].unk36 = D_8010D230[3];
                    gSave.rec[j].unk38 = gWildDragonStats[gForestWildIds[D_8010D1E0]][1];
                    gSave.rec[j].unk3A = D_8010D230[4];
                    gSave.rec[j].unk46 = D_8010D230[5];
                    gSave.rec[j].unk60 = D_8010D230[6];
                    gSave.rec[j].unk42 = D_8010D230[7];
                    gSave.rec[j].unk3E = D_8010D230[8];
                    j = 0;
                    for (i = 1; i < 0x11; i++) {
                        if (gSave.rec[i].unk0 == 0) {
                            j = 1;
                            break;
                        }
                    }
                    if (j == 0) {
                        D_8010D228 |= 2;
                    }
                    gSceneState[3]++;
                }
            }
            Model_Draw(0, 0);
            break;
        case 12:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            gSceneState[3]++;
        case 13:
            if (D_8008A756 == 0) {
                gSceneState[3] = 0x64;
            }
            text = D_800F33F4;
            Dlg_DrawText(text, 8, 0xB0, -1, -1);
            if (D_8010D25C != 0) {
                Forest_DrawWildStatus(0xA0, 0x18);
            }
            Model_Draw(0, 0);
            break;
        case 14:
            Fade_Start(0x10001, 0x20, 0x60000000, 0);
            gSceneState[3]++;
        case 15:
            if (D_8008A756 == 0) {
                gSceneState[3] = 2;
            }
            if (D_8010D25C != 0) {
                Forest_DrawWildStatus(0xA0, 0x18);
            }
            Model_Draw(0, 0);
            break;
        default:
            D_8010D230[0] = 0;
            gSceneState[1] = 4;
            break;
        }
        Dlg_AnimateFace(0);
        Portrait_Draw(D_8010D230[0] - 8, -0x68, D_8010D230[2], 0x40);
        func_80035440(D_80092078, &gOt0[D_800972FC], 4);
        func_80049960(gOt0[D_800972FC].unk4 + 0x10, &D_80092158[D_800972FC]);
        break;
    default:
        Dragon_ApplyGrowth(0, 0, 0, 1, 0, 0, 0);
        D_8008A778 = 0x10001;
        break;
    }
    for (i = 0; i < 2; i++) {
        func_80035610(&D_80092290[i], gOt3[D_800972FC], 1);
    }
}
