#include "common.h"

typedef struct {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ u8 unk1C[0x2C];
} Unk8D770;

s32 func_80049AD0(u8 *str);

extern Unk8D770 D_8008D770[];
extern u8 D_80093250[][600];
extern s32 D_800DFCD0[];
extern s32 D_8010D110[];
extern s32 D_8010D118;

#ifdef VERSION_JP
/* A 40-byte record of D_80093250: a 5-digit number at offset 7. */
typedef struct {
    /* 0x00 */ u8 unk0[7];
    /* 0x07 */ u8 unk7[33];
} Unk93250Rec;
#endif

/* US 0x800B8558 */
void func_800B8558(s32 arg0, s32 arg1) {
    u8 buf[8];
    s32 vals[16];
    s32 sums[3];
    s32 cnt[32];
    s32 i;
    s32 m;
    s32 k;
    s32 j;
    s32 n;
    s32 total;
    s32 v;

    for (j = 31; j >= 0; j--) {
        cnt[j] = 0;
    }
    switch (arg1) {
    case 1:
        total = 0;
        if (D_8008D770[arg0].unk18 != 0) {
            sums[0] = 0;
            sums[1] = 0;
            sums[2] = 0;
            /* The block adds one loop-weighted reference to i. Without it,
             * global allocation ranks i below total (US build, cc1 -dl). */
            /* REFACTOR(weight): raises i above total in global allocation */
            do {
                i = 0;
            } while (0);
            if (D_8008D770[arg0].unk18 > 0) {
                do {
                    n = 0;
                    for (k = 0; k < 5; k++) {
#ifdef VERSION_JP
                        /* JP adds i * 40 before arg0 * 600, and keeps the 7
                         * as the load offset. */
                        buf[n] = ((Unk93250Rec *)D_80093250 + i + arg0 * 15)->unk7[k];
#else
                        buf[n] = D_80093250[arg0][(k + 7) + i * 40];
#endif
                        if (n != 0 || buf[0] != '0' || k >= 4) {
                            n++;
                        }
                    }
                    buf[n] = 0;
                    v = func_80049AD0(buf);
                    vals[i] = v;
                    sums[0] += v / 2;
                    sums[1] += vals[i] / 3;
                    total += v;
                    sums[2] += vals[i] / 5;
                    for (j = 0; j < 32; j++) {
                        if (D_800DFCD0[j] == vals[i]) {
                            cnt[j]++;
                        }
                    }
                    i++;
                } while (i < D_8008D770[arg0].unk18);
            }
            m = total - total / 429 * 429;
            D_8010D110[0] = sums[0] % (m + 3);
            D_8010D110[1] = sums[1] % (m + 3);
            D_8010D110[2] = sums[2] % (m + 3);
            if (D_8010D110[0] == D_8010D110[1]) {
                D_8010D110[1] = D_8010D110[0] + 1;
            }
            if (D_8010D110[1] >= m + 4) {
                D_8010D110[1] = 0;
            }
            if (D_8010D110[0] == D_8010D110[2]) {
                D_8010D110[2] = D_8010D110[0] + 1;
            }
            if (D_8010D110[2] >= m + 4) {
                D_8010D110[2] = 0;
            }
            if (D_8010D110[1] == D_8010D110[2]) {
                D_8010D110[2] = D_8010D110[1] + 1;
            }
            if (D_8010D110[2] >= m + 4) {
                D_8010D110[2] = 0;
            }
            for (j = 0; j < 32; j++) {
                if (cnt[j] != 0) {
                    D_8010D118 = j + 0x1B0;
                    return;
                }
            }
            return;
        }
    case 0:
        D_8010D110[0] = 0;
        D_8010D110[1] = 1;
        D_8010D110[2] = 2;
        break;
    case 2:
        D_8010D110[0] = 0;
        D_8010D110[1] = 1;
        D_8010D110[2] = 2;
        break;
    case 3:
        D_8010D110[0] = 0;
        D_8010D110[1] = 1;
        D_8010D110[2] = 2;
        break;
    case 4:
        D_8010D110[0] = 0;
        D_8010D110[1] = 1;
        D_8010D110[2] = 2;
        break;
    default:
        D_8010D110[0] = 0;
        D_8010D110[1] = 1;
        D_8010D110[2] = 2;
        break;
    }
}
