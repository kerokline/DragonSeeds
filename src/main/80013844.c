#include "common.h"

typedef struct {
    u32 p : 24;
    u8 num : 8;
} GsOT_TAG;

typedef struct {
    u32 length;
    GsOT_TAG *org;
    u32 offset;
    u32 point;
    GsOT_TAG *tag;
} GsOT;

void func_80037EB0(void *base);
void func_80037A10(s32 offset, u16 point, GsOT *ot);
extern GsOT gOt0[2];
extern GsOT gOt1[2];
extern GsOT gOt2[2];
extern GsOT gOt3[2];
extern GsOT_TAG D_80088698[2][1 << 4];
extern GsOT_TAG D_80088718[2][1 << 10];
extern GsOT_TAG D_80086448[2][1 << 2];
extern GsOT_TAG D_80086468[2][1 << 2];
extern u16 D_8005ACAC;
extern u16 D_8005ACAE;
extern u16 D_8008A848;
extern u16 D_8008A84A;
extern u8 D_8005B2F8[];
extern u8 D_8006FB18[];

/* US 0x80013844 */
void Gfx_InitOts(void) {
    gOt0[0].length = 4;
    gOt0[0].org = D_80088698[0];
    gOt0[1].length = 4;
    gOt0[1].org = D_80088698[1];
    gOt1[0].length = 10;
    gOt1[0].org = D_80088718[0];
    gOt1[1].length = 10;
    gOt1[1].org = D_80088718[1];
    gOt2[0].length = 2;
    gOt2[0].org = D_80086448[0];
    gOt2[1].length = 2;
    gOt2[1].org = D_80086448[1];
    gOt3[0].length = 2;
    gOt3[0].org = D_80086468[0];
    gOt3[1].length = 2;
    gOt3[1].org = D_80086468[1];
    D_8005ACAC = 0;
    D_8005ACAE = 5;
    D_8008A848 = 11;
    D_8008A84A = 13;
    func_80037EB0(D_8005B2F8);
    func_80037A10(0, D_8005ACAC, &gOt0[0]);
    func_80037A10(0, D_8005ACAE, &gOt1[0]);
    func_80037A10(0, D_8008A848, &gOt2[0]);
    func_80037A10(0, D_8008A84A, &gOt3[0]);
    func_80037EB0(D_8006FB18);
    func_80037A10(0, D_8005ACAC, &gOt0[1]);
    func_80037A10(0, D_8005ACAE, &gOt1[1]);
    func_80037A10(0, D_8008A848, &gOt2[1]);
    func_80037A10(0, D_8008A84A, &gOt3[1]);
}
