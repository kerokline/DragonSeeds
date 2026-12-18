#include "common.h"

/* A PsyQ GsCOORDINATE2 (libgs.h layout), only coord.t used here. */
typedef struct {
    u32 flg;
    s16 m[3][3];
    s16 pad;
    s32 t[3];
    u8 rest[0x50 - 0x24];
} GsCOORDINATE2;

/* A PsyQ SVECTOR (libgte.h layout). */
typedef struct {
    s16 vx, vy, vz, pad;
} SVECTOR;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} Struct_800EEDF8;

s32 func_800341A0(s32 a);
s32 func_800340D0(s32 a);

extern s32 D_800EDB58;
extern Struct_800EDBB8 D_800EDBB8[];
extern u8 D_800C8E1C[];
extern s32 D_8008D610[];
extern s16 D_8009203A;
extern GsCOORDINATE2 D_80091DF8[];
extern Struct_800EEDF8 D_800EEDF8[];
extern s32 D_800EDB78;
extern s32 D_800EDB68[][2];
extern s32 D_800EDB38[];
extern s32 D_800EF0E8;
extern s32 D_800884A4;
extern s32 D_800EDC00;
extern s32 D_800EF890[];
extern s32 D_800C8E14[];
extern SVECTOR D_80092028[];
extern s32 D_800C8E3C[];
extern s32 D_800EDB40;
extern s32 D_800EDB1C;
extern u16 D_8008D664;

/* US 0x800BCDE0 */
void func_800BCDE0(void) {
    s32 s;
    s32 o;
    s32 r;
    s32 a;
    s32 v;
    s32 w;

    s = D_800EDB58 & 1;
    if (D_800EDBB8[s].unk4 < D_800C8E1C[D_800EDBB8[s].unk0]) {
        return;
    }
    if (D_800EDB58 < 0) {
        D_800EDB58 &= 0x7FFFFFFF;
        D_8008D610[22] = 20;
        a = D_8009203A;
        D_8008D610[21] = a;
        r = D_80091DF8[s].t[2];
        o = s ^ 1;
        D_80091DF8[o].t[2] -= r;
        D_80091DF8[s].t[2] = 0;
        v = (r * func_800341A0(a)) >> 12;
        w = (r * func_800340D0(a)) >> 12;
        D_80091DF8[2].t[2] += v;
        D_80091DF8[2].t[0] += w;
        D_800EEDF8[o].unk18++;
        if (D_800EDB68[s][D_800EDB78] == 3) {
            D_800EEDF8[s].unkC--;
        } else {
            D_800EEDF8[s].unk10--;
        }
        D_800EDB38[s ^ 1] = -1;
        D_800EF0E8 = s + 13;
        D_800884A4 = 0;
#ifdef VERSION_JP
        D_800EDC00 |= 0x00100000;
#endif
        if (D_800EDB68[0][D_800EDB78] == 4 || D_800EDB68[1][D_800EDB78] == 4) {
            D_800EDC00 &= ~0x02000000;
        }
        D_800EF890[s] = D_800C8E14[s];
    }
    if (D_8008D610[22] >= 0) {
        D_8008D610[22]--;
        D_80092028[2].vy += D_800C8E3C[s];
    } else {
        D_800EF0E8 = 0;
        D_800EDB40 = 1;
        D_800884A4 = -1;
#ifdef VERSION_JP
        D_800EDC00 &= ~0x00100000;
#endif
        D_800EDB58 = 0x80000004;
        if (D_800EDB1C == 3) {
            D_800EDB1C = -1;
        }
    }
    D_80092028[s].vy = D_8008D664 - D_80092028[2].vy + D_800C8E3C[s + 2];
}
