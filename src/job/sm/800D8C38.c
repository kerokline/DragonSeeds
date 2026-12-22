#include "sm.h"

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
} Unk8;

extern u32 D_8010AE48;
extern Unk24 D_8010DC50[];
extern Unk24 D_8010DCC0[];
extern Unk8 gCandleRects[];
extern Unk8 gMiniGameRects[];
extern u16 D_8010CEC8[];
extern u16 D_8010CEF8[];
extern u16 D_8010CF28[];
extern u16 D_8010CE98[];
extern u16 D_8010CE68[];
extern u16 D_8010CE38[];

/* US 0x800D8C38 */
void MuscleGame_StepFlames(void) {
    D_8010DC50[2].unkE = gCandleRects[D_8010CEC8[D_8010AE48 % 24]].unk0;
    D_8010DC50[2].unkF = gCandleRects[D_8010CEC8[D_8010AE48 % 24]].unk2 + 0xA0;
    D_8010DC50[2].unk8 = gCandleRects[D_8010CEC8[D_8010AE48 % 24]].unk4;
    D_8010DC50[2].unkA = gCandleRects[D_8010CEC8[D_8010AE48 % 24]].unk6;
    D_8010DC50[1].unkE = gCandleRects[D_8010CEF8[D_8010AE48 % 24]].unk0;
    D_8010DC50[1].unkF = gCandleRects[D_8010CEF8[D_8010AE48 % 24]].unk2 + 0xA0;
    D_8010DC50[1].unk8 = gCandleRects[D_8010CEF8[D_8010AE48 % 24]].unk4;
    D_8010DC50[1].unkA = gCandleRects[D_8010CEF8[D_8010AE48 % 24]].unk6;
    D_8010DC50[0].unkE = gCandleRects[D_8010CF28[D_8010AE48 % 24]].unk0;
    D_8010DC50[0].unkF = gCandleRects[D_8010CF28[D_8010AE48 % 24]].unk2 + 0xA0;
    D_8010DC50[0].unk8 = gCandleRects[D_8010CF28[D_8010AE48 % 24]].unk4;
    D_8010DC50[0].unkA = gCandleRects[D_8010CF28[D_8010AE48 % 24]].unk6;
    D_8010DCC0[2].unkE = gMiniGameRects[D_8010CE98[D_8010AE48 % 24]].unk0;
    D_8010DCC0[2].unkF = gMiniGameRects[D_8010CE98[D_8010AE48 % 24]].unk2;
    D_8010DCC0[2].unk8 = gMiniGameRects[D_8010CE98[D_8010AE48 % 24]].unk4;
    D_8010DCC0[2].unkA = gMiniGameRects[D_8010CE98[D_8010AE48 % 24]].unk6;
    D_8010DCC0[1].unkE = gMiniGameRects[D_8010CE68[D_8010AE48 % 24]].unk0;
    D_8010DCC0[1].unkF = gMiniGameRects[D_8010CE68[D_8010AE48 % 24]].unk2;
    D_8010DCC0[1].unk8 = gMiniGameRects[D_8010CE68[D_8010AE48 % 24]].unk4;
    D_8010DCC0[1].unkA = gMiniGameRects[D_8010CE68[D_8010AE48 % 24]].unk6;
    D_8010DCC0[0].unkE = gMiniGameRects[D_8010CE38[D_8010AE48 % 24]].unk0;
    D_8010DCC0[0].unkF = gMiniGameRects[D_8010CE38[D_8010AE48 % 24]].unk2;
    D_8010DCC0[0].unk8 = gMiniGameRects[D_8010CE38[D_8010AE48 % 24]].unk4;
    D_8010DCC0[0].unkA = gMiniGameRects[D_8010CE38[D_8010AE48 % 24]].unk6;
}
