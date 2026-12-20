/* 12 ideas; 1 diff left: JP 0x800BFB98 beqz on D_8010D29C targets 0x800BFBE4 (retail re-tests D_8010D29C); ours threads the jump past the next test. Data, constant, text and logic fixes in place. JP twin 0x800BF694 size 0xCC8. */
#include "sm.h"

/*
 * This function uses float arithmetic. Under -msoft-float the compiler
 * calls the libgcc helpers (__floatsisf, __mulsf3 and others). The region
 * map gives their US exe addresses.
 */

/* Functions in the US exe that are not named yet. */
void func_8001A6DC(s32 arg0);
void func_8001AD7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035440(void *arg0, void *arg1, s32 arg2);
void func_80035E30(void *arg0, void *arg1, s32 arg2);

void Dlg_DrawText(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_800BF980(void);
void WeaponShop_DrawStock(s32 arg0);
void func_800C490C(u8 arg0);
s32 func_800D39C8(s32 sel, s32 row, s32 count);
void func_800D6E60(void);
s16 func_800D7080(s32 arg0, s32 arg1);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
} Sprite;

typedef struct {
    u8 unk0[0x214];
    s32 unk224;
    u8 unk228[0xF8];
    u8 unk320;
    u8 unk321[0x17];
    /* 0x348 */ u8 unk348;
} Unk84350;

extern Unk84350 gSave;
extern u8 D_80084698;
extern s32 D_8008A774;
extern u8 D_8008A7B0[][20];
extern u8 D_8008A7D8[][20];
extern s32 D_8008A938;
extern s32 D_8008A940;
extern Unk24 D_80092170[];
extern s16 D_800972FC;
extern const u8 D_8009E0DC[];
extern const u8 D_8009E0E0[];
extern s16 D_800F7EDC[][6];
extern s16 D_800F8398[][6];
extern u8 gWeaponShopSale;
extern u8 D_800F874D;
extern u8 D_800F8750[][8];
extern u8 D_800F8768[][8];
extern u8 D_800F8920[2][3];
extern u8 D_800F9F04[];
extern u8 D_800FA034[];
extern u8 D_80100BD0;
extern s32 D_80100BD4;
extern u8 D_80100BD8;
extern u8 D_80100CDD;
extern s32 gDlgTextState[];
extern s32 gDlgTextDone;
extern s16 D_8010D29C;
extern u8 D_8010D29E;
extern Sprite D_8010D2A0;
extern float D_8010D2B0;
extern s16 D_8010D2C8[];
extern s16 D_8010D2D0[];
extern s32 D_8010D31C;
extern u8 D_8010D322;
extern u8 D_8010D323;
extern s16 D_8010D32C;
extern u8 D_8010D34C;
extern Sprite D_8010DAB8;
extern void *D_8010DAF0;
extern u8 D_800FA4F8[];
extern u8 D_8010DAF4;
extern Sprite D_8010DB20;
extern s32 D_8010DB44;

/* US 0x800C1D68 */
void func_800C1D68(void) {
    float have;
    s16 v;
    s16 i;
    s16 ok = 0;
    s32 sel = 0;
    s32 idx;
    s32 tv;
    s32 t;
    Sprite *s;
    Sprite *p;
    Sprite *r;
    Sprite *q;

    if (D_8010D31C < 0) {
        D_8010D31C &= 0x7FFFFFFF;
        D_8010D322 = 0;
        D_8010D32C = 0xEC;
        D_8010D323 = 0;
        D_8010D2A0.unk4 = -0x90;
        D_8010D2A0.unk6 = -0x50;
        D_8010D2A0.unk8 = 0xA0;
        D_8010D2A0.unkA = 0x10;
        switch (D_80084698) {
        case 0:
        case 1:
            D_8010D34C = 0;
            break;
        case 2:
            D_8010D34C = 1;
            break;
        default:
            D_8010D34C = 2;
            break;
        }
        switch (D_800F874D & 1) {
        case 0:
            func_8001AD7C(D_8009E0DC[D_8010D34C] + D_800F8750[D_8010D34C][D_8010D323], 0x280,
                          0, 0x2C0, 0x1F8);
            break;
        case 1:
            func_8001AD7C(D_8009E0E0[D_8010D34C] + D_800F8768[D_8010D34C][D_8010D323], 0x280,
                          0, 0x2C0, 0x1F8);
            break;
        }
        D_8010D29C = 0;
        D_80100BD8 = 0;
        D_80100BD4 = 0;
        D_8010D2A0.unkE = 0;
        D_8010D2A0.unkD = 0;
        D_8010D2A0.unkC = 0;
        D_8010D29E = 1;
        D_80100BD0 = 0;
        if (gWeaponShopSale != 0) {
            D_8010D2B0 = 0.8f;
        } else {
            D_8010D2B0 = 1.0f;
        }
    }
    if (D_80092170[7].unk4 < 0x100) {
        if (D_80100BD0 < 16) {
            D_80100BD0++;
        }
        v = func_800D7080(1, D_80100BD0);
        D_80092170[9].unk4 = v;
        D_80092170[8].unk4 = v;
        D_80092170[7].unk4 = v;
    } else if (D_80092170[7].unk4 == 0x100) {
        if (D_8010D322 < 16) {
            D_8010D322++;
        } else {
            ok = 1;
        }
        if (ok) {
            if (D_8010D29C == 0) {
                D_8010D2A0.unk0 = 0x50000000;
                D_8010D2A0.unk4 = -0x90;
                D_8010D2A0.unk8 = 0xA0;
                D_8010D2A0.unkA = 0x10;
                D_8010D2A0.unk6 = D_8010D323 * 16 - 0x50;
                t = D_8008A774 * 8;
                i = t & 0xF8;
                /* REFACTOR(count): three pointers to one record give the
                 * three base copies (v1, a1, a2) that retail uses. */
                s = &D_8010D2A0;
                p = &D_8010D2A0;
                r = &D_8010D2A0;
                if (t & 0x80) {
                    s->unkE = 0x1F - i;
                } else {
                    s->unkE = i + 0x20;
                }
                s->unkC = p->unkD = r->unkE;
            } else {
                D_8010D2A0.unkC = 0x80;
                D_8010D2A0.unkD = 0x80;
                D_8010D2A0.unkE = 0x80;
            }
            func_80035360(&D_8010D2A0, D_8008A7D8[D_800972FC], 0);
        }
        WeaponShop_DrawStock(0);
    }
    if (D_8010D32C == 0x28) {
        if (D_8010D29C == 0) {
            switch (D_800F874D & 1) {
            case 0:
                func_800C490C((D_800F8750[D_8010D34C][D_8010D323] +
                               D_800F8920[0][D_8010D34C]) * 2);
                break;
            case 1:
                func_800C490C((D_800F8768[D_8010D34C][D_8010D323] +
                               *(D_800F8920[1] + D_8010D34C)) * 2);
                break;
            }
            if (D_8010DB44 & 8) {
                i = 0;
                D_8010DB20.unk8 = 8;
                D_8010DB20.unkA = 8;
                D_8010DB20.unkE = 0xD8;
                D_8010DB20.unk6 = -0x5C;
                q = &D_8010DB20;
                for (; i < 2; i++) {
                    q->unkF = i * 8 - 0x80;
                    q->unk4 = i * 0x66 - 0x78;
                    func_80035E30(q, D_8008A7B0[D_800972FC], 1);
                }
            }
        }
        func_80035440(&D_8010DAB8, D_8008A7D8[D_800972FC], 0);
    }
    if (D_80100CDD != 0) {
        if (D_8010D29C != 0) {
            if (D_8010DAF0 == D_800FA4F8) {
                Dlg_DrawText(D_8010DAF0, 8, 0xB0, -1, 0);
            } else {
                Dlg_DrawText(D_8010DAF0, 8, 0xB0, -1, -1);
            }
        }
    } else {
        D_80100CDD = 1;
        func_800BF980();
    }
    if (D_8010D29C != 0) {
        if (gDlgTextDone != 0) {
            sel = func_800D39C8(D_80100BD8, 0, 2);
        }
    }
    if (D_8010D29C == 0 && D_8010D32C == 0x28) {
        if (D_8008A938 & SM_PAD_OK) {
            func_8001A6DC(1);
            if (gSave.unk348 <= D_8010D34C && gSave.unk320 != 0) {
                D_8010DAF0 = D_800FA4F8;
            } else {
                D_8010DAF0 = D_800FA034;
            }
            D_80100CDD = 0;
            D_8010D29C = 1;
        } else if (D_8008A938 & SM_PAD_BACK) {
            func_8001A6DC(4);
            D_8010D31C = 0x80000003;
            D_8010DAF4 = 0;
            D_80100BD0 = 0;
        } else if (D_8008A940 & 0x1000) {
            func_8001A6DC(0);
            switch (D_800F874D & 1) {
            case 0:
                if (D_8010D323 != 0) {
                    D_8010D323--;
                } else {
                    D_8010D323 = D_8010D2C8[D_8010D34C] + 1;
                }
                break;
            case 1:
                if (D_8010D323 != 0) {
                    D_8010D323--;
                } else {
                    D_8010D323 = D_8010D2D0[D_8010D34C];
                }
                break;
            }
            switch (D_800F874D & 1) {
            case 0:
                func_8001AD7C(D_8009E0DC[D_8010D34C] + D_800F8750[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                func_8001AD7C(D_8009E0E0[D_8010D34C] + D_800F8768[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else if (D_8008A940 & 0x4000) {
            func_8001A6DC(0);
            switch (D_800F874D & 1) {
            case 0:
                if (D_8010D323 < D_8010D2C8[D_8010D34C] + 1) {
                    D_8010D323++;
                } else {
                    D_8010D323 = 0;
                }
                break;
            case 1:
                if (D_8010D323 < D_8010D2D0[D_8010D34C]) {
                    D_8010D323++;
                } else {
                    D_8010D323 = 0;
                }
                break;
            }
            switch (D_800F874D & 1) {
            case 0:
                func_8001AD7C(D_8009E0DC[D_8010D34C] + D_800F8750[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                func_8001AD7C(D_8009E0E0[D_8010D34C] + D_800F8768[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else if (D_8008A940 & 0x8000) {
            func_8001A6DC(0);
            if (D_8010D34C != 0) {
                D_8010D34C--;
            } else {
                D_8010D34C = 2;
            }
            D_8010D323 = 0;
            switch (D_800F874D & 1) {
            case 0:
                func_8001AD7C(D_8009E0DC[D_8010D34C] + D_800F8750[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                func_8001AD7C(D_8009E0E0[D_8010D34C] + D_800F8768[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        } else if (D_8008A940 & 0x2000) {
            func_8001A6DC(0);
            if (D_8010D34C < 2) {
                D_8010D34C++;
            } else if (D_8010D34C == 2) {
                D_8010D34C = 0;
            }
            D_8010D323 = 0;
            switch (D_800F874D & 1) {
            case 0:
                func_8001AD7C(D_8009E0DC[D_8010D34C] + D_800F8750[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            case 1:
                func_8001AD7C(D_8009E0E0[D_8010D34C] + D_800F8768[D_8010D34C][D_8010D323],
                              0x280, 0, 0x2C0, 0x1F8);
                break;
            }
        }
    } else if (D_8010D29C != 0 && gDlgTextDone != 0 && sel != 0) {
        if (D_8008A938 & SM_PAD_OK) {
            func_8001A6DC(1);
            if (D_80100BD8 == 0) {
                D_80100BD0 = 0;
                D_8010D322 = 0;
                if (gSave.unk348 > D_8010D34C) {
                    D_8010D31C = 0x80000007;
                } else {
                    D_8010D31C = 0x80000009;
                    switch (D_800F874D & 1) {
                    case 0:
                        have = gSave.unk224;
                        tv = D_800F7EDC[idx = (D_800F8750[D_8010D34C][D_8010D323] +
                                               D_800F8920[0][D_8010D34C]) * 2][0];
                        if (have >= tv * D_8010D2B0) {
                            gSave.unk224 = have - tv * D_8010D2B0;
                            func_8001A6DC(9);
                        } else {
                            D_8010DAF0 = D_800F9F04;
                            D_8010D31C = 9;
                        }
                        break;
                    case 1:
                        have = gSave.unk224;
                        tv = D_800F8398[idx = (D_800F8768[D_8010D34C][D_8010D323] +
                                               *(D_800F8920[1] + D_8010D34C)) * 2][0];
                        if (have >= tv * D_8010D2B0) {
                            gSave.unk224 = have - tv * D_8010D2B0;
                            func_8001A6DC(9);
                        } else {
                            D_8010DAF0 = D_800F9F04;
                            D_8010D31C = 9;
                        }
                        break;
                    }
                }
            } else {
                D_8010D29C = 0;
                D_80100BD8 = 0;
                D_80100BD4 = 0;
            }
        } else if (D_8008A938 & SM_PAD_BACK) {
            func_8001A6DC(4);
            D_8010D29C = 0;
            D_80100BD8 = 0;
            D_80100BD4 = 0;
        } else if (D_8008A940 & 0x5000) {
            func_8001A6DC(0);
            D_80100BD8 ^= 1;
        }
    }
}
