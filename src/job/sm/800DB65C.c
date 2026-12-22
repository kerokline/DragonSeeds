#include "common.h"
#include "exe.h"

/* Functions in the US exe that are not named yet. */
void Lzss_Decode(s32 arg0, s32 arg1, s32 arg2);

extern s32 D_80160008;
extern s32 D_8016000C;

/* US 0x800DB65C */
void SpecialGame_LoadEffect(void) {
    s32 *p = (s32 *)0x80160004;

    switch (gSave[0].unk320[0].unk2) {
    case 0:
        Lzss_Decode(*p + 0x80160000, 0x80120000, 0);
        break;
    case 1:
        Lzss_Decode(D_80160008 + 0x80160000, 0x80120000, 0);
        break;
    case 2:
        Lzss_Decode(D_8016000C + 0x80160000, 0x80120000, 0);
        break;
    }
}
