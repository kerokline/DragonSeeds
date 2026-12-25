#include "common.h"
#include "exe.h"

void File_Load(u8 *name, u8 *dst);
void Lzss_Decode(u8 *src, u8 *dst, u8 *stop);
void Tex_Load(u8 *data, s32 arg1, s32 arg2);

/* US 0x8001B06C */
void Model_LoadDragon(s32 arg0, s32 arg1, s32 arg2) {
    s32 *p;
    s32 n;

    File_Load(gDragonFiles[arg1][arg2], PS1_ADDR(0x80160000));
    p = PS1_ADDR(0x80160000);
    n = *p;
    Lzss_Decode((u8 *)PS1_ADDR(0x80160000) + *++p, (u8 *)D_80051EF4[arg0], 0);
    Lzss_Decode((u8 *)PS1_ADDR(0x80160000) + *++p, (u8 *)D_80051EEC[arg0], 0);
    p++;
    if (arg0 == 0) {
        Lzss_Decode((u8 *)PS1_ADDR(0x80160000) + *p, D_80051EFC[0], 0);
    }
    for (; n >= 4; n--) {
        Lzss_Decode((u8 *)PS1_ADDR(0x80160000) + *++p, PS1_ADDR(0x80150000), 0);
        Tex_Load(PS1_ADDR(0x80150000), arg0, 0x13);
    }
}
