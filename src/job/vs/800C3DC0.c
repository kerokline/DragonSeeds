#include "common.h"

typedef struct {
    s16 unk0[8];
    s16 unk10[2];
    s16 unk14[2];
} Struct_800EC0C8;

extern s32 D_800EDBFC;
extern s16 D_800EDB7C[];
extern s16 D_800EC0FC[];
extern s16 D_800EB870[];
extern Struct_800EC0C8 D_800EC0C8;

/* US 0x800C3DC0 */
void func_800C3DC0(void) {
#ifdef VERSION_JP
    if (*(D_800EDB7C + D_800EDBFC) & 0x8000) {
#else
    if (D_800EDB7C[D_800EDBFC] & 0x8000) {
#endif
        D_800EDB7C[D_800EDBFC] &= 0x7FFF;
        D_800EC0FC[D_800EDBFC] = 0;
        D_800EB870[D_800EDBFC] = 0;
        D_800EC0C8.unk14[D_800EDBFC] = 1;
    }
    if (D_800EC0C8.unk14[D_800EDBFC] == 0) {
        D_800EDB7C[D_800EDBFC] = -1;
    }
}
