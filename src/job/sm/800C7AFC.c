#include "common.h"

/* Functions in the US exe that are not named yet. */
void func_8001A6DC(s32 arg0);

void func_800D6E60(void);

typedef struct {
    s32 unk0[6];
    s32 unk18;
    s32 unk1C;
} UnkD128;

extern s32 D_8010D384;
extern void *D_8010DAF0;
extern u8 D_800FFD8C[];
extern u8 D_80100CDD;
extern s16 D_80092270;
extern UnkD128 D_8010D128;
extern s32 D_8008A938;
extern s32 D_8010D140;
extern u8 D_80100BD1;

/* US 0x800C7AFC */
void func_800C7AFC(void) {
    if (D_8010D384 < 0) {
        D_8010D384 &= 0x7FFFFFFF;
        D_8010DAF0 = D_800FFD8C;
        D_80100CDD = 0;
    }
    if (D_80100CDD != 0 && D_80092270 == 0 &&
        (D_8010D128.unk1C != 0 || D_8010D128.unk18 != 0)) {
        func_800D6E60();
    }
#ifdef VERSION_JP
    if ((D_8008A938 & 0x60) && D_8010D140 != 0 && D_80100BD1 != 0) {
#else
    if ((D_8008A938 & 0x80) && D_8010D140 != 0 && D_80100BD1 != 0 && D_80100CDD != 0) {
#endif
        func_8001A6DC(3);
        D_8010D384 = 0x80000002;
    }
}
