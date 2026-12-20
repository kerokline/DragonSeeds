// 2 differences, first: lui t2 D_8008A830 before lui t1 D_8008A828 (sched2 LUID tie; see NOTES.md)
/* near miss: 38 differences; first difference: register allocation (lui t3/t2 for the 0x88888889 constant) and schedule of the size stores */
#include "common.h"

typedef struct {
    s16 w;
    s16 h;
} ScreenSize;

void func_80035FB0(u16 w, u16 h, u16 n, s32 a, s32 b);
void func_80037160(u16 a, u16 b, u16 c, u16 d);
void func_80037200(void);
void func_80036770(s32 a, s32 b);
extern s32 D_8008A768;
extern s16 D_800884D4;
extern s32 D_80086440;
extern s32 D_80086488;
extern s32 D_800884E0;
extern s32 D_8008A968[2];
extern s32 D_8008A978[2];
extern s32 D_8008A980[2];
extern s32 D_8008A990[2];
extern ScreenSize D_80051910[];
extern s32 D_8008A828[2];
extern s32 D_8008A830[2];
extern s32 D_8008A838[2];
extern s32 D_8008A840[2];
extern s32 D_80086438;
extern s32 D_8008643C;
extern s32 D_8005AC38;
extern u8 D_8009728E;
extern u8 D_80086350[3];
extern s32 D_800884A8;

void func_8001365C(void) {
    s32 w;
    s32 h;

    D_8008A768 = 2;
    D_800884D4 = 0;
    D_80086440 = 1;
    D_80086488 = 0;
    D_800884E0 = 0;
    D_8008A968[0] = 0;
    D_8008A978[0] = 0;
    D_8008A968[1] = 0;
    D_8008A980[0] = 0;
    D_8008A990[0] = 0;
    D_8008A980[1] = 0;
    h = D_80051910[1].h;
    w = D_80051910[1].w;
    D_8008A978[1] = h;
    D_8008A990[1] = h;
    D_8008A830[0] = h;
    D_8008A828[0] = w;
    D_8008A828[1] = w;
    D_8008A830[1] = h;
    D_8008A838[0] = w;
    D_8008A840[0] = h;
    D_8008A838[1] = w;
    D_8008A840[1] = h;
    D_80086438 = w >> 1;
    D_8008643C = h >> 1;
    D_8005AC38 = h / 480;
    func_80035FB0(D_8008A828[0], D_8008A830[0], D_8005AC38 + 4, 0, 0);
    if (D_8005AC38 == 0) {
        func_80037160(D_8008A980[1], D_8008A980[1], D_8008A980[0], D_8008A990[0]);
    } else {
        func_80037160(D_8008A980[0], D_8008A980[0], D_8008A980[0], D_8008A990[0]);
    }
    func_80037200();
    func_80036770(D_80086438, D_8008643C);
    D_8009728E = 0;
    D_80086350[0] = 0;
    D_80086350[1] = 0;
    D_80086350[2] = 0;
    D_800884A8 = 1;
}
