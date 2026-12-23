#include "common.h"
#include "exe.h"

void GsSetWorkBase(void *base);
void GsClearOt(s32 offset, u16 point, GsOT *ot);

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
    GsSetWorkBase(D_8005B2F8[0]);
    GsClearOt(0, D_8005ACAC, &gOt0[0]);
    GsClearOt(0, D_8005ACAE, &gOt1[0]);
    GsClearOt(0, D_8008A848, &gOt2[0]);
    GsClearOt(0, D_8008A84A, &gOt3[0]);
    GsSetWorkBase(D_8005B2F8[1]);
    GsClearOt(0, D_8005ACAC, &gOt0[1]);
    GsClearOt(0, D_8005ACAE, &gOt1[1]);
    GsClearOt(0, D_8008A848, &gOt2[1]);
    GsClearOt(0, D_8008A84A, &gOt3[1]);
}
