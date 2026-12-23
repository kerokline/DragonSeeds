#include "common.h"
#include "exe.h"

/* Functions in the US exe that are not named yet. */
void Lzss_Decode(void *arg0, void *arg1, void *stop);

/* US 0x800DB65C */
void SpecialGame_LoadEffect(void) {
    s32 *p = PS1_ADDR(0x80160004);

    switch (gSave[0].unk320[0].unk2) {
    case 0:
        Lzss_Decode(*p + (u8 *)PS1_ADDR(0x80160000), PS1_ADDR(0x80120000), 0);
        break;
    case 1:
        Lzss_Decode(D_80160008 + (u8 *)PS1_ADDR(0x80160000), PS1_ADDR(0x80120000), 0);
        break;
    case 2:
        Lzss_Decode(D_8016000C + (u8 *)PS1_ADDR(0x80160000), PS1_ADDR(0x80120000), 0);
        break;
    }
}
