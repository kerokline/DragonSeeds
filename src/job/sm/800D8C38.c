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
    D_8010DC50[2].u = gCandleRects[D_8010CEC8[D_8010AE48 % 24]].unk0;
    D_8010DC50[2].v = gCandleRects[D_8010CEC8[D_8010AE48 % 24]].unk2 + 0xA0;
    D_8010DC50[2].w = gCandleRects[D_8010CEC8[D_8010AE48 % 24]].unk4;
    D_8010DC50[2].h = gCandleRects[D_8010CEC8[D_8010AE48 % 24]].unk6;
    D_8010DC50[1].u = gCandleRects[D_8010CEF8[D_8010AE48 % 24]].unk0;
    D_8010DC50[1].v = gCandleRects[D_8010CEF8[D_8010AE48 % 24]].unk2 + 0xA0;
    D_8010DC50[1].w = gCandleRects[D_8010CEF8[D_8010AE48 % 24]].unk4;
    D_8010DC50[1].h = gCandleRects[D_8010CEF8[D_8010AE48 % 24]].unk6;
    D_8010DC50[0].u = gCandleRects[D_8010CF28[D_8010AE48 % 24]].unk0;
    D_8010DC50[0].v = gCandleRects[D_8010CF28[D_8010AE48 % 24]].unk2 + 0xA0;
    D_8010DC50[0].w = gCandleRects[D_8010CF28[D_8010AE48 % 24]].unk4;
    D_8010DC50[0].h = gCandleRects[D_8010CF28[D_8010AE48 % 24]].unk6;
    D_8010DCC0[2].u = gMiniGameRects[D_8010CE98[D_8010AE48 % 24]].unk0;
    D_8010DCC0[2].v = gMiniGameRects[D_8010CE98[D_8010AE48 % 24]].unk2;
    D_8010DCC0[2].w = gMiniGameRects[D_8010CE98[D_8010AE48 % 24]].unk4;
    D_8010DCC0[2].h = gMiniGameRects[D_8010CE98[D_8010AE48 % 24]].unk6;
    D_8010DCC0[1].u = gMiniGameRects[D_8010CE68[D_8010AE48 % 24]].unk0;
    D_8010DCC0[1].v = gMiniGameRects[D_8010CE68[D_8010AE48 % 24]].unk2;
    D_8010DCC0[1].w = gMiniGameRects[D_8010CE68[D_8010AE48 % 24]].unk4;
    D_8010DCC0[1].h = gMiniGameRects[D_8010CE68[D_8010AE48 % 24]].unk6;
    D_8010DCC0[0].u = gMiniGameRects[D_8010CE38[D_8010AE48 % 24]].unk0;
    D_8010DCC0[0].v = gMiniGameRects[D_8010CE38[D_8010AE48 % 24]].unk2;
    D_8010DCC0[0].w = gMiniGameRects[D_8010CE38[D_8010AE48 % 24]].unk4;
    D_8010DCC0[0].h = gMiniGameRects[D_8010CE38[D_8010AE48 % 24]].unk6;
}
