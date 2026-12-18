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
extern GsOT D_8005AC58[2];
extern GsOT D_8005AC80[2];
extern GsOT D_8008A7B0[2];
extern GsOT D_8008A7D8[2];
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
void func_80013844(void) {
    D_8005AC58[0].length = 4;
    D_8005AC58[0].org = D_80088698[0];
    D_8005AC58[1].length = 4;
    D_8005AC58[1].org = D_80088698[1];
    D_8005AC80[0].length = 10;
    D_8005AC80[0].org = D_80088718[0];
    D_8005AC80[1].length = 10;
    D_8005AC80[1].org = D_80088718[1];
    D_8008A7B0[0].length = 2;
    D_8008A7B0[0].org = D_80086448[0];
    D_8008A7B0[1].length = 2;
    D_8008A7B0[1].org = D_80086448[1];
    D_8008A7D8[0].length = 2;
    D_8008A7D8[0].org = D_80086468[0];
    D_8008A7D8[1].length = 2;
    D_8008A7D8[1].org = D_80086468[1];
    D_8005ACAC = 0;
    D_8005ACAE = 5;
    D_8008A848 = 11;
    D_8008A84A = 13;
    func_80037EB0(D_8005B2F8);
    func_80037A10(0, D_8005ACAC, &D_8005AC58[0]);
    func_80037A10(0, D_8005ACAE, &D_8005AC80[0]);
    func_80037A10(0, D_8008A848, &D_8008A7B0[0]);
    func_80037A10(0, D_8008A84A, &D_8008A7D8[0]);
    func_80037EB0(D_8006FB18);
    func_80037A10(0, D_8005ACAC, &D_8005AC58[1]);
    func_80037A10(0, D_8005ACAE, &D_8005AC80[1]);
    func_80037A10(0, D_8008A848, &D_8008A7B0[1]);
    func_80037A10(0, D_8008A84A, &D_8008A7D8[1]);
}
