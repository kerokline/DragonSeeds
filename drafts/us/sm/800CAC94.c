// 337 differences (shifted), first: register allocation, see below. /* 362 of 370 instructions, 337 differences (shifted). First difference: register allocation. Retail keeps &D_8010D328 in t1 and the constant 2 in t2, both caller-saved and spilled to sp+0x30/0x34 around each call. Ours gives 2 a caller-saved reg (after the *(tbl[row] + k) form) but rematerializes &D_8010D328. Found: (s16)(k * 8 + 0xA0) gives the retail add order; chained stores p->unk14 = p->unk15 = p->unk16 store unk16 first. Tried a pointer local in several places, u8/s32 c, s16 v. */
#include "sm.h"

void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
void func_8001B490(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_8001B834(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_800C3EE0(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
} UnkDAE0;

extern s16 D_800972FC;
extern u8 D_8008A7D8[][20];
extern UnkDAE0 D_8010DAE0;
extern Unk24 D_8010D328;
extern u8 D_8010D322;
extern u8 D_800FCEA4;
extern s16 D_800FCEA8[][10];
extern s16 D_800FCF70[];
extern s32 gJunkDayItems[];
extern s16 D_8010D380;

/* US 0x800CAC94 */
void JunkShop_DrawItems(void) {
    s16 dir[2];
    s16 i;
    s16 j;
    s16 k;
    s32 v;
    u8 c;

    dir[0] = -1;
    dir[1] = 1;
    D_8010DAE0.unk8 = 0x68;
    for (i = 0; i < 2; i++) {
        D_8010D328.unk4 = D_8010DAE0.unk4 =
            i * 0x98 + dir[i] * (D_8010D322 - 14) * (D_8010D322 - 14) - 0x80;
        if (D_800FCEA4 - 1 == i || D_800FCEA4 == 3) {
            switch (D_800FCEA4) {
                case 1:
                    v = 2 - i;
                    break;
                case 2:
                    v = i + 1;
                    break;
                case 3:
                    v = 2 - ((1 - i) * D_8010D380 + i * (1 - D_8010D380));
                    break;
                default:
                    goto skip;
            }
            D_8010D328.unk14 = D_8010D328.unk15 = D_8010D328.unk16 = v << 6;
        skip:
            D_8010D328.unkF = i * 0x68;
            D_8010D328.unk12 = i + 0x1F9;
            func_80035610(&D_8010D328, D_8008A7D8[D_800972FC], 1);
        }
        switch (D_800FCEA4) {
            case 2:
                c = i * 64 + 0x40;
                break;
            case 1:
                c = (2 - i) << 6;
                break;
            case 3:
                c = ((1 - i) * (2 - D_8010D380) + i * (D_8010D380 + 1)) << 6;
                break;
            default:
                c = 0x40;
                break;
        }
        func_8001B834(0, c, c, c, 0, 0, 0x1000, 0x1000, 0);
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                D_8010DAE0.unk4 -= 8;
                for (k = 0; k < 10; k++) {
                    func_8001B490(*(D_800FCEA8[gJunkDayItems[i]] + k), D_8010DAE0.unk4 + (s16)(k * 8 + 0xA0), 0x98, 0x20001);
                }
                switch (D_800FCEA4) {
                    case 2:
                        c = i * 64 + 0x40;
                        break;
                    case 1:
                        c = (2 - i) << 6;
                        break;
                    case 3:
                        c = ((1 - i) * (2 - D_8010D380) + i * (D_8010D380 + 1)) << 6;
                        break;
                }
                func_800C3EE0(D_800FCF70[gJunkDayItems[i]], (s16)(D_8010DAE0.unk4 + 0x110), 0x98, c);
                D_8010DAE0.unk8 = 0x78;
            } else {
                D_8010DAE0.unk8 = 0x68;
            }
            D_8010DAE0.unk6 = j * 0x6C - 0x4C;
            D_8010DAE0.unkA = 0x68 - j * 0x58;
            D_8010DAE0.unkC = 0;
            switch (D_800FCEA4) {
                case 2:
                    v = i;
                    break;
                case 1:
                    v = 1 - i;
                    break;
                case 3:
                    v = (1 - i) * (1 - D_8010D380) + i * D_8010D380;
                    break;
                default:
                    D_8010DAE0.unkE = 0;
                    D_8010DAE0.unkD = 0;
                    goto draw;
            }
            D_8010DAE0.unkD = v * 0x32;
            D_8010DAE0.unkE = v * 0x96;
        draw:
            func_80035360(&D_8010DAE0, D_8008A7D8[D_800972FC], 1);
        }
    }
}
