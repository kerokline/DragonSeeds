#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Unk8008A738;

extern Unk8008A738 D_8008A738;

/* US 0x80014E48 */
void Pad_OpenPauseMenu(s32 arg0) {
    D_8008A738.unk8 = 1;
    D_8008A738.unk4 = 0;
    D_8008A738.unk0 = 4;
    D_8008A738.unkC = arg0;
}
