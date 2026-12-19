#include "common.h"

typedef struct {
    s16 x, y, w, h;
} Rect16;

/* The JP exe has a shorter layout of this struct: the fields are 0x10
   lower, and an element is 0xD80 bytes, not 0x1000 (JP disc). */
#ifdef VERSION_JP
typedef struct {
    u8 unk0[0x214];
    s32 unk224;
    s32 unk228;
    s32 unk22C;
    s32 unk230;
    s32 unk234;
    u8 unk238[0xE8];
    u8 unk320[0xA70];
} D_80084350_t;
#else
typedef struct {
    u8 unk0[0x224];
    s32 unk224;
    s32 unk228;
    s32 unk22C;
    s32 unk230;
    s32 unk234;
    u8 unk238[0xE8];
    u8 unk320[0xCE0];
} D_80084350_t;
#endif

typedef struct {
    u8 unk0[4];
    s16 unk4;
    s16 unk6;
    u8 unk8[0x1C];
} D_80092170_t;

typedef struct {
    u8 unk0[0x14];
} D_8005AC58_t;

extern s16 D_8008A962;
extern s32 D_8009E738[];
extern s32 D_8009E730;
extern Rect16 D_8009E6AC[];
#ifdef VERSION_JP
extern D_80084350_t D_80084350[];
#define O1_TEXT_ARG 0x72
#else
/* O1 has no symbol for the array base; retail references 0x80084670 (base + 0x320). */
extern u8 D_80084670[];
#define D_80084350 ((D_80084350_t *)(D_80084670 - 0x320))
#define O1_TEXT_ARG 0x82
#endif
extern s16 D_8008A756;
extern D_80092170_t D_80092170[];
extern s32 D_8005ACA8;
extern u8 D_8009E460[];
extern s16 D_800972FC;
extern D_8005AC58_t D_8005AC58[];
extern D_8005AC58_t D_8008A7D8[];
extern D_80092170_t D_80092078[];
extern D_80092170_t D_80092290[];
extern s32 D_8009E720;
extern s8 D_800884C0;
extern s32 D_8008A960;

void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   s32 arg8);
void func_800197AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_800168F4(void *arg0, void *arg1);
void func_80016AE0(void *src, void *dst, s32 arg2);
void func_800187F4(s32 arg0);
void func_80018BBC(s32 arg0);
void func_8001A7B8(s32 arg0);
void func_8001AC08(void *arg0, s32 x, s32 y, s32 w, s32 h);
void func_8001B3FC(void);
void func_8001B710(void);
void func_80046C6C(s32 arg0);
void func_8001AF98(void *arg0, s32 arg1);
void func_80019130(s32 arg0);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8009E39C(s32 arg0);
void func_800193DC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8009E2D4(void);
void func_8009DF04(void *arg0, s32 arg1, s32 arg2);
void func_8009E304(s32 arg0);
void func_80035440(D_80092170_t *arg0, D_8005AC58_t *arg1, s32 arg2);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A7F0(s32 arg0);
void func_80035610(D_80092170_t *arg0, D_8005AC58_t *arg1, s32 arg2);

/* US 0x8009D748 (JOB/O1.X) */
void func_8009D748(void) {
    u8 *base;
    s32 i;
    s32 dst;
    s32 src;

    if (D_8008A962 != 0) {
        for (src = 14; src >= 0; src--) {
            D_8009E738[src] = 0;
        }
        D_8009E730 = 0;
        func_8001AF50(0, 0x60000000, -0xA0, 0x34, 0x140, 0x44, 0x96, 0x32, 0);
        func_8001AF50(1, 0x60000000, -4, -0x6C, 0x98, 0x18, 0x96, 0x32, 0);
        func_8001AF50(2, 0x60000000, -0xA0, -0x78, 0x140, 0xF0, 0x96, 0x32, 0);
        func_8001AF50(3, 0x60000000, -0xA0, -0x78, 0x140, 0xF0, 0x96, 0x32, 0);
        func_800197AC(0, 0xAC, 0x140, 0x44);
        func_8001AE4C(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(6, 1, 0x240, 0x100, 0x1000000, 0, 0, 0x80, 0x20, 0, 0, 0x2C0, 0x1F2);
        func_8001AE4C(7, 1, 0x1C0, 0x100, 0x1000000, 0x90, 0x10, 0xB0, 0xE0, 0, 0, 0x2C0, 0x1F2);
        func_8001AE4C(8, 2, 0x1C0, 0, 0x2000000, 0, 0, 0x100, 0xF0, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(9, 2, 0x2C0, 0, 0x2000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x380, 0x1E4);
        func_80018BBC(4);
        func_800187F4(0);
        func_8001A7B8(0);
        func_800168F4("DT\\S2.DAT", (void *)0x80160000);
        i = 0;
        base = (u8 *)0x80160000;
        for (; i < 3; i++) {
            src = ((s32 *)(base + 4))[i];
            src += (s32)base;
            dst = 0x80120000;
            dst += i * 0x8100;
            func_80016AE0((void *)src, (void *)dst, 0);
        }
        func_8001B3FC();
        func_8001B710();
        i = 3;
        base = (u8 *)0x80160000;
        for (; i < 4; i++) {
            src = ((s32 *)(base + 4))[i];
            src += (s32)base;
            func_80016AE0((void *)src, (void *)0x80120000, 0);
            func_8001AC08((void *)0x80120000, D_8009E6AC[i].x, D_8009E6AC[i].y, D_8009E6AC[i].w, D_8009E6AC[i].h);
            func_80046C6C(0);
        }
        func_8001AF98(D_80084350[0].unk320, O1_TEXT_ARG);
        func_8001AF98(D_80084350[1].unk320, O1_TEXT_ARG);
        D_80084350[0].unk228 = 0xC9;
        D_80084350[0].unk22C = 1;
        D_80084350[0].unk230 = 1;
        D_80084350[0].unk234 = 6;
        D_80084350[0].unk224 = 0xC8;
        D_8008A962 = 0;
    }
    switch (D_8009E730) {
    case 0:
        func_80019130(4);
        func_80018BBC(4);
        func_800187F4(1);
        func_8001A7B8(0);
        func_80014A68(0x10000, 0x20, 0x60000000, 0);
        D_8009E730++;
    case 1:
        if (D_8008A756 == 0) {
            D_8009E730++;
        }
        break;
    case 2:
        D_8009E738[4] = 0;
        D_8009E738[6] = 0xB0;
        D_80092170[5].unk4 = -0xA0;
        D_80092170[6].unk4 = 0x60;
        D_8009E730++;
    case 3:
        if (D_8009E738[6] > 0) {
#ifndef VERSION_JP
            /* JP has no test of D_8005ACA8. */
            if (D_8005ACA8 == 0)
#endif
            {
                D_8009E738[6] -= 0x10;
            }
        } else {
            D_8009E738[6] = 0;
        }
        func_8009E39C(0);
        func_800193DC(D_8009E738[6] - 8, -0x68, D_8009E738[2], 0x38);
#ifndef VERSION_JP
        if (D_8005ACA8 == 0)
#endif
        {
            D_8009E738[4]++;
        }
        if (D_8009E738[4] >= 30) {
            D_8009E730++;
        }
        break;
    case 4:
        func_8009E2D4();
        func_8001AE4C(4, 0, 0x300, 0x100, 0, 0xC0, 0xD0, 0x10, 0x10, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(8, 2, 0x1C0, 0, 0x2000000, 0, 0, 0x100, 0xF0, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(9, 2, 0x2C0, 0, 0x2000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x380, 0x1E4);
        D_8009E730++;
    case 5:
        func_8009DF04(D_8009E460, 8, 0xB0);
        func_8009E304(4);
        func_8009E39C(0);
        func_800193DC(-8, -0x68, D_8009E738[2], 0x38);
        func_80035440(D_80092078, &D_8005AC58[D_800972FC], 4);
        if (D_8009E720 == -1) {
            D_8009E730++;
        }
        break;
    case 6:
        func_80014A68(0x10001, 0x20, 0x50000000, 0);
        func_8001A840(1, 0, 0x10E, 0x1E);
        D_8009E730++;
    case 7:
        func_8009E39C(0);
        func_800193DC(-8, -0x68, D_8009E738[2], 0x38);
        if (D_8008A756 == 0) {
            func_8001A7F0(0);
            D_800884C0 = 1;
            D_8009E730++;
        }
        break;
    default:
        D_8008A960 = 0x10006;
        break;
    }
    for (src = 0; src < 2; src++) {
        func_80035610(&D_80092290[src], &D_8008A7D8[D_800972FC], 1);
    }
}
