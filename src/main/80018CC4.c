#include "common.h"

typedef struct {
    u8 minute, second, sector, track;
} CdlLOC;

typedef struct {
    CdlLOC pos;
    u32 size;
    char name[16];
} CdlFILE;

s32 func_80031460(s32 com, u8 *param, u8 *result, s32 arg3);
s32 func_80015A44(CdlFILE *file, char *name);
s32 func_80033368(s32 com, u8 *param, u8 *result);
s32 func_80033254(CdlLOC *loc);
void func_800330D0(u8 *vol);
s32 func_800316A4(s32 mode, CdlFILE *file, s32 a2, s32 a3, s32 a4);
extern u8 D_8005AC40[];
extern s32 D_800931F0;
extern s32 D_80091DEC;
extern s32 D_800937C0;
extern char *D_80051D64[];
extern s32 D_800922E0;
extern s32 D_80092060;
extern s32 D_80091DF0;
extern s32 D_80051D74[][16];
extern u8 D_8008A718[];
extern u8 D_800937C4[4];
extern s32 D_800884DC;

/* US 0x80018CC4 */
s32 func_80018CC4(s32 arg) {
    CdlFILE file;
    u8 param[2];
    s32 ret = 0;
    s32 track;
    s32 pos;

    D_800931F0 = (arg >> 16) & 0xF;
    D_80091DEC = (arg >> 20) & 1;
    D_800937C0 = 0;
    track = arg & 0xFFFF;
    D_8005AC40[0] = 0xC8;
    func_80031460(0xE, D_8005AC40, 0, -1);
    if (func_80015A44(&file, D_80051D64[track]) == 0) {
        ret = 1;
    } else {
        param[0] = 1;
        param[1] = D_800931F0;
        func_80033368(0xD, param, 0);
        pos = func_80033254(&file.pos);
        D_800922E0 = pos;
        D_80091DF0 = pos + D_80051D74[track][D_800931F0];
        D_80092060 = pos;
        D_800937C4[1] = 0;
        D_800937C4[3] = 0;
        D_800937C4[0] = D_8008A718[1] * 90 / 127;
        D_800937C4[2] = D_8008A718[1] * 90 / 127;
        func_800330D0(D_800937C4);
        func_800316A4(0xC8, &file, 0x1B, 0, -1);
#ifndef VERSION_JP
        D_800884DC |= 1;
#endif
    }
    return ret;
}
