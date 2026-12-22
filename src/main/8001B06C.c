#include "common.h"

void File_Load(s32 file, u8 *dst);
void Lzss_Decode(u8 *src, u8 *dst, s32 arg2);
void Tex_Load(u8 *data, s32 arg1, s32 arg2);
extern s32 D_80051F1C[][11];
extern u8 *D_80051EF4[];
extern u8 *D_80051EEC[];
extern u8 *D_80051EFC;

/* US 0x8001B06C */
void Model_LoadDragon(s32 arg0, s32 arg1, s32 arg2) {
    s32 *p;
    s32 n;

    File_Load(D_80051F1C[arg1][arg2], (u8 *)0x80160000);
    p = (s32 *)0x80160000;
    n = *p;
    Lzss_Decode((u8 *)0x80160000 + *++p, D_80051EF4[arg0], 0);
    Lzss_Decode((u8 *)0x80160000 + *++p, D_80051EEC[arg0], 0);
    p++;
    if (arg0 == 0) {
        Lzss_Decode((u8 *)0x80160000 + *p, D_80051EFC, 0);
    }
    for (; n >= 4; n--) {
        Lzss_Decode((u8 *)0x80160000 + *++p, (u8 *)0x80150000, 0);
        Tex_Load((u8 *)0x80150000, arg0, 0x13);
    }
}
