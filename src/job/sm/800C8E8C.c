#include "sm.h"

/* The field names are the US offsets. On JP, unk224 is at 0x214 and unk348
 * is at 0x328. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x214];
    /* 0x214 */ s32 unk224;
    /* 0x218 */ u8 unk228[0x110];
    /* 0x328 */ u8 unk348;
#else
    /* 0x000 */ u8 unk0[0x224];
    /* 0x224 */ s32 unk224;
    /* 0x228 */ u8 unk228[0x120];
    /* 0x348 */ u8 unk348;
#endif
} Unk84350;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2[10];
} Unk12;

/* Functions in the US exe that are not named yet. */
s32 func_800149F4(s32 arg0);
void func_8001A6DC(s32 arg0);
void func_80035440(void *arg0, void *arg1, s32 arg2);

void func_800BC434(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_800BF980(void);
void func_800C490C(s32 arg0);
void func_800CA994(void);
s32 func_800D39C8(s32 arg0, s32 arg1, s32 arg2);
void func_800D6E60(void);
s16 func_800D7080(s32 arg0, s32 arg1);

extern s32 D_8010D384;
extern u8 D_8010D322;
extern u8 D_8010D323;
extern s16 D_8010D35E;
extern s16 D_8010D360;
extern u8 D_80100BD8;
extern s32 D_80100BD4;
extern u8 D_80100BD0;
extern u8 D_80100CDD;
extern Unk24 D_80092170[];
extern void *D_8010DAF0;
extern u8 D_8010DAB8[];
extern s16 D_800972FC;
extern u8 D_8008A7D8[][20];
extern s32 D_8010D140;
extern s32 D_8008A938;
extern s32 D_8008A940;
extern u8 D_80084698;
extern u8 D_8010D34C;
extern u8 D_800FF988[];
extern u8 D_800FFCF4[];
extern u8 D_800FEA10[];
extern void *D_800FF978[];
extern u8 D_8010DAF4;
extern Unk84350 D_80084350;
extern u8 D_800F874D;
extern Unk12 D_800FC634[];
extern Unk12 D_800FCAF0[];

/* US 0x800C8E8C */
void func_800C8E8C(void) {
    s32 ok = 0;

    if (D_8010D384 < 0) {
        D_8010D384 &= 0x7FFFFFFF;
        D_8010D322 = 0;
        D_8010D35E = 0;
        D_8010D360 = 0;
        D_80100BD8 = 0;
        D_80100BD4 = 0;
        D_80100BD0 = 0;
    }
    if (D_80092170[7].unk4 < 0x100) {
        if (D_80100BD0 < 16) {
            D_80100BD0++;
        }
        D_80092170[7].unk4 = D_80092170[8].unk4 = D_80092170[9].unk4 =
            func_800D7080(1, D_80100BD0);
    } else if (D_80092170[7].unk4 == 0x100) {
        if (D_8010D322 < 16) {
            D_8010D322++;
        } else {
            D_8010D360 = 1;
        }
        func_800CA994();
    }
    if (D_8010D360 != 0) {
        if (D_8010D35E == 0) {
            func_800C490C(D_8010D323);
        } else if (D_80100CDD != 0) {
            func_800BC434(D_8010DAF0, 8, 0xB0, -1, -1);
        } else {
            D_80100CDD = 1;
            func_800BF980();
        }
        func_80035440(D_8010DAB8, D_8008A7D8[D_800972FC], 0);
    }
    if (D_8010D140 != 0) {
        switch (D_8010D35E) {
        case 1:
            ok = func_800D39C8(D_80100BD8, 0, 2);
            break;
        case 2:
            func_800D6E60();
            break;
        }
    }
    if (D_8010D35E == 0 && D_8010D360 != 0) {
        if ((D_8008A938 & SM_PAD_OK) && D_8010D140 != 0) {
            func_8001A6DC(1);
            if (D_80084698 > D_8010D34C) {
                D_8010DAF0 = D_800FF988;
            } else {
                D_8010DAF0 = D_800FFCF4;
            }
            D_80100CDD = 0;
            D_8010D35E = 1;
        } else if ((D_8008A938 & SM_PAD_BACK) && D_8010D140 != 0) {
            func_8001A6DC(4);
            D_8010D384 = 0x80000002;
            D_8010DAF4 = 0;
            D_80100BD0 = 0;
            D_8010D322 = 15;
        }
    } else if (D_8010D35E == 1 && D_8010D140 != 0 && ok) {
        if (D_8008A938 & SM_PAD_OK) {
            if (D_80100BD8 == 0) {
                func_8001A6DC(1);
                if (D_80084350.unk348 > D_8010D34C) {
                    D_8010D384 = 0x80000008;
                } else {
                    D_8010D384 = 0x8000000A;
                    switch (D_800F874D & 1) {
                    case 0:
                        if (D_80084350.unk224 >= D_800FC634[D_8010D323].unk0) {
                            D_80084350.unk224 -= D_800FC634[D_8010D323].unk0;
                            func_8001A6DC(9);
                        } else {
                            D_8010DAF0 = D_800FEA10;
                            D_80100CDD = 0;
                            D_8010D384 = 10;
                        }
                        break;
                    case 1:
                        if (D_80084350.unk224 >= D_800FCAF0[D_8010D323].unk0) {
                            D_80084350.unk224 -= D_800FCAF0[D_8010D323].unk0;
                            func_8001A6DC(9);
                        } else {
                            D_8010DAF0 = D_800FEA10;
                            D_80100CDD = 0;
                            D_8010D384 = 10;
                        }
                        break;
                    }
                    D_80100BD0 = 0;
                    D_8010D322 = 16;
                }
            } else {
                func_8001A6DC(1);
                D_80100BD4 = 0;
                D_80100BD8 = 0;
                D_8010D35E = 2;
                D_8010DAF0 = D_800FF978[func_800149F4(4)];
                D_80100CDD = 0;
            }
        } else if (D_8008A938 & SM_PAD_BACK) {
            func_8001A6DC(4);
            D_80100BD8 = 0;
            D_80100BD4 = 0;
            D_8010D35E = 2;
            D_8010DAF0 = D_800FF978[func_800149F4(4)];
            D_80100CDD = 0;
        } else if (D_8008A940 & 0x5000) {
            func_8001A6DC(0);
            D_80100BD8 ^= 1;
        }
    } else if (D_8010D35E == 2 && D_8010D140 != 0 && (D_8008A938 & SM_PAD_CLOSE)) {
        func_8001A6DC(3);
        D_8010DAF4 = 0;
        D_80100BD0 = 0;
        D_8010D322 = 15;
        D_8010D384 = 0x80000002;
    }
}
