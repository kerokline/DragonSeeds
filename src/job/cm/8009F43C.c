#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8[4];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C[7];
} D_8008D770_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} D_800A8440_t;

extern D_8008D770_t D_8008D770[];
#ifdef VERSION_JP
/* JP adds the row and the record before the symbol only with a real
 * array of 40-byte records. */
typedef struct {
    u8 unk0[40];
} D_80093250_t;
extern D_80093250_t D_80093250[][15];
#define F43C_CHAR(i, n) D_80093250[arg0][i].unk0[(n) + 7]
#else
extern u8 D_80093250[][600];
#define F43C_CHAR(i, n) D_80093250[arg0][(n) + 7 + (i) * 40]
#endif
extern s32 D_800A3728[];
extern D_800A8440_t D_800A8440[];

s32 func_80049AD0(u8 *s);

/* US 0x8009F43C (JOB/CM.X) */
void func_8009F43C(s32 arg0, s32 arg1) {
    u8 buf[8];
    s32 vals[16];
    s32 sums[3];
    s32 counts[32];
    s32 n;
    s32 i;
    s32 j;
    s32 k;
    s32 total;
    s32 mod;

    for (k = 31; k >= 0; k--) {
        counts[k] = 0;
    }
    switch (arg1) {
    case 1:
        if (D_8008D770[arg0].unk18 != 0) {
            sums[0] = 0;
            sums[1] = 0;
            sums[2] = 0;
            /* REFACTOR(weight): one more reference for total. It then ranks
             * above arg0 in global allocation, and gets s2. */
            do { total = 0; } while (0);
            for (i = 0; i < D_8008D770[arg0].unk18; i++) {
                s32 v;

                for (n = j = 0; n < 5; n++) {
                    buf[j] = F43C_CHAR(i, n);
                    if (j != 0 || buf[0] != 0x30 || n >= 4) {
                        j++;
                    }
                }
                buf[j] = 0;
                v = func_80049AD0(buf);
                vals[i] = v;
                sums[0] += vals[i] / 2;
                sums[1] += vals[i] / 3;
                sums[2] += vals[i] / 5;
                total += v;
                for (k = 0; k < 32; k++) {
                    if (D_800A3728[k] == vals[i]) {
                        counts[k]++;
                    }
                }
            }
            mod = total % 429 + 3;
            /* REFACTOR(weight): a dead use of i after the last use of total.
             * cse2 then keeps i, not total, in the loop entry test, and combine
             * folds it to blez. */
            n = i;
            D_800A8440[arg0].unk0 = sums[0] % mod;
            D_800A8440[arg0].unk4 = sums[1] % mod;
            D_800A8440[arg0].unk8 = sums[2] % mod;
            if (D_800A8440[arg0].unk0 == D_800A8440[arg0].unk4) {
                D_800A8440[arg0].unk4++;
            }
            if (D_800A8440[arg0].unk4 >= mod + 1) {
                D_800A8440[arg0].unk4 = 0;
            }
            if (D_800A8440[arg0].unk0 == D_800A8440[arg0].unk8) {
                D_800A8440[arg0].unk8++;
            }
            if (D_800A8440[arg0].unk8 >= mod + 1) {
                D_800A8440[arg0].unk8 = 0;
            }
            if (D_800A8440[arg0].unk4 == D_800A8440[arg0].unk8) {
                D_800A8440[arg0].unk8++;
            }
            if (D_800A8440[arg0].unk8 >= mod + 1) {
                D_800A8440[arg0].unk8 = 0;
            }
            for (k = 0; k < 32; k++) {
                if (counts[k] != 0) {
                    D_800A8440[arg0].unk8 = k + 0x1B0;
                    break;
                }
            }
            break;
        }
    case 0:
        D_800A8440[arg0].unk4 = 1;
        D_800A8440[arg0].unk0 = 0;
        D_800A8440[arg0].unk8 = 2;
        break;
    case 2:
        D_800A8440[arg0].unk4 = 1;
        D_800A8440[arg0].unk0 = 0;
        D_800A8440[arg0].unk8 = 2;
        break;
    case 3:
        D_800A8440[arg0].unk4 = 1;
        D_800A8440[arg0].unk0 = 0;
        D_800A8440[arg0].unk8 = 2;
        break;
    case 4:
        D_800A8440[arg0].unk4 = 1;
        D_800A8440[arg0].unk0 = 0;
        D_800A8440[arg0].unk8 = 2;
        break;
    default:
        D_800A8440[arg0].unk4 = 1;
        D_800A8440[arg0].unk0 = 0;
        D_800A8440[arg0].unk8 = 2;
        break;
    }
}
