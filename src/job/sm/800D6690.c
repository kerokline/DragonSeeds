#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Snd_PlaySe(s32 arg0);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);

typedef struct {
    s32 unk0[6];
    s32 unk18;
    s32 unk1C;
} UnkD128;

typedef struct {
    s32 unk0[3];
} Unk12;

extern Unk12 D_8009FC80;
extern s16 D_8008A750[];
extern u8 gDlgLineDone;
extern void *gDlgText;
extern void *D_8010AE34[];
extern s32 gLabRoom;
extern u8 D_8009225C;
extern UnkD128 gDlgTextState;
extern Unk24 D_8010DB20;
extern s32 D_8008A774;
extern s16 D_800972FC;
extern u8 D_8005AC80[][20];
extern s32 gPadPressed;
extern s32 gDlgTextDone;
extern u8 D_80100BD1;

/* US 0x800D6690 */
void Lab_Explain(s32 *arg0) {
    Unk12 tbl = D_8009FC80;

    if (*arg0 < 0) {
        if (D_8008A750[3] != 0) {
            return;
        }
        *arg0 &= 0x7FFFFFFF;
        gDlgLineDone = 0;
        gDlgText = D_8010AE34[(gLabRoom & 0xF) - 2];
    }
#ifdef VERSION_JP
    if (D_8008A750[3] == 0 && D_8008A750[0] == 0) {
        if (gDlgLineDone != 0 && D_8009225C == 0x80 &&
            (gDlgTextState.unk18 != 0 || gDlgTextState.unk1C != 0)) {
#else
    if (D_8008A750[3] == 0 && D_8008A750[0] == 0 && gDlgLineDone != 0) {
        if (D_8009225C == 0x80 && (gDlgTextState.unk18 != 0 || gDlgTextState.unk1C != 0)) {
#endif
            D_8010DB20.unkA = D_8010DB20.unk8 = 0x10;
            D_8010DB20.unkF = 0x90;
            D_8010DB20.unk4 = 8;
            D_8010DB20.unk6 = 0x58;
            D_8010DB20.unkE = (D_8008A774 * 2 & 0x10) - 0x20;
            func_80035610(&D_8010DB20, D_8005AC80[D_800972FC], 1);
        }
        if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0 && D_80100BD1 != 0) {
            Snd_PlaySe(3);
            *arg0 = tbl.unk0[(gLabRoom & 0xF) - 2];
        }
    }
}
