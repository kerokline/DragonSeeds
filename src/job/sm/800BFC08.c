#include "common.h"

/* Functions in the US exe that are not named yet. */
s32 func_800149F4(s32 arg0);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} UnkD128;

extern s32 D_8005ACA8;
extern s32 D_8008A774;
extern UnkD128 D_8010D128;
extern UnkD128 D_8010D230;

/* US 0x800BFC08 */
void func_800BFC08(void) {
    s32 t;

    if (D_8005ACA8 == 0) {
        if (D_8010D128.unk8 != D_8010D128.unkC && D_8010D128.unk14 == 0) {
            t = D_8008A774 & 3;
            if (t == 0) {
                D_8010D230.unk8++;
                t = D_8010D230.unk8 & 0xF;
                if (t >= 3) {
                    D_8010D230.unk8 = 0;
                }
            }
        } else {
            t = D_8008A774 & 3;
            if (t == 0) {
                D_8010D230.unk8 = 0;
                if (func_800149F4(20) == 0) {
                    D_8010D230.unk8 = 16;
                }
            }
        }
    }
}
