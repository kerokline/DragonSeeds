#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);

void Dlg_DrawNextIcon(void);
s16 func_800D7080(s32 arg0, s32 arg1);

/* The field names are the US offsets. The JP offsets are lower: the
 * records from 0x320 (US) on are 0x82 bytes on US and 0x72 on JP. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x310];
    /* 0x310 */ u8 unk320;
    /* 0x311 */ u8 unk321[0x791];
    /* 0xAA2 */ u8 unkBC2;
    /* 0xAA3 */ u8 unkBC3[0x13];
    /* 0xAB6 */ s16 unkBE6;
    /* 0xAB8 */ u8 unkBE8[0x5C];
    /* 0xB14 */ u16 unkC44;
#else
    /* 0x000 */ u8 unk0[0x320];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 unk321[0x8A1];
    /* 0xBC2 */ u8 unkBC2;
    /* 0xBC3 */ u8 unkBC3[0x23];
    /* 0xBE6 */ s16 unkBE6;
    /* 0xBE8 */ u8 unkBE8[0x5C];
    /* 0xC44 */ u16 unkC44;
#endif
} Unk84350;

extern s32 gBreedStep;
extern s32 gLabRoom;
extern s32 gReceptionStep;
extern s16 D_8008A750[];
extern Unk84350 gSave;
extern void *gDlgText;
extern u8 D_80101C8C[];
extern u8 D_80102494[];
extern u8 D_801023FC[];
extern u8 D_801022F0[];
extern u8 D_80102258[];
extern u8 D_801020DC[];
extern u8 D_80101FD0[];
extern u8 gDlgLineDone;
extern u8 D_80100BD0;
extern u8 D_80100BD2;
extern s16 D_80100BDC;
extern Unk24 D_80092170[];
extern s32 gDlgTextState[];
extern u8 D_80084F12;
extern s32 gPadPressed;
extern s32 gDlgTextDone;
extern s16 D_80092270;

/* US 0x800CCA68 */
void Breed_Intro(void) {
    if (gBreedStep < 0) {
        if (D_8008A750[3] != 0) {
            return;
        }
        gBreedStep &= 0x7FFFFFFF;
        if (D_8008A750[0] != 0) {
            Fade_Start(0x10000, 0x30, 0x60000000, 0);
        }
        switch ((gSave.unkC44 >> 14) & 1) {
        case 0:
            gDlgText = D_80101C8C;
            gSave.unkC44 |= 0x4000;
            break;
        case 1:
            if (gSave.unk320 == 0) {
                if (gSave.unkBC2 == 0) {
                    gDlgText = D_80102494;
                } else if (gSave.unkBE6 == 0) {
                    gDlgText = D_801023FC;
                } else {
                    gDlgText = D_801022F0;
                }
            } else {
                if (gSave.unkBC2 == 0) {
                    gDlgText = D_80102258;
                } else if (gSave.unkBE6 == 0) {
                    gDlgText = D_801020DC;
                } else {
                    gDlgText = D_80101FD0;
                }
            }
            break;
        }
        gDlgLineDone = 0;
        D_80100BD0 = 0;
    }
    if (D_8008A750[3] != 0 || D_8008A750[0] != 0) {
        return;
    }
    if (D_80100BD0 < 16) {
        D_80100BD0++;
    }
    if (D_80092170[7].unk4 > 0 && D_80092170[6].unk14 == 0x80 &&
        D_80100BDC == 0x240) {
        D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
            func_800D7080(0, D_80100BD0);
    }
    if (gDlgLineDone != 0 && D_80092170[7].unk4 == 0 &&
        D_80092170[6].unk14 == 0x80) {
        if ((gDlgTextState[6] != 0 && D_80084F12 == 0) || gDlgTextState[7] != 0) {
            Dlg_DrawNextIcon();
        }
    }
    if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0 && D_80092270 == 0) {
        if (D_80084F12 != 0) {
#ifdef VERSION_JP
            Snd_PlaySe(3);
#endif
            Fade_Start(0x10001, 0x30, 0x60000000, 0);
            gLabRoom = 0x80000001;
            gReceptionStep = 0x80000002;
            D_80100BD2 = 0;
        } else {
            Snd_PlaySe(3);
            gBreedStep = 0x80000001;
        }
    }
}
