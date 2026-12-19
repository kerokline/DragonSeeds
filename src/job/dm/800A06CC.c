#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Mode;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} Voice;

typedef struct {
    u8 pad0[0x24];
} Sprite;

typedef struct {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 b5;
} Song;

typedef struct {
    s16 unk0[7];
} Info;

typedef struct {
    s32 unk0[5];
} S20;

extern Mode D_8008A950;
extern s32 D_800C2708[];
extern s32 D_800C25A0[];
extern s32 D_800C25A4;
extern s32 D_800C25A8;
extern Song D_800AD864[];
extern u8 D_800B008C[];
extern s16 D_800B00D4[][2];
extern s16 D_800B00E4[];
extern s16 D_800B00EC[][4];
extern s16 D_800B011C[];
extern s16 D_800AB424[][10];
extern Info D_800AE344[];
extern Info D_800A954C[];
extern s16 D_80092028[];
extern Voice D_80091DF8;
extern s32 D_8008A8A0;
extern s32 D_8008A940;
extern s32 D_8008A938;
extern s16 D_8008A756;
extern s32 D_8009385C;
extern s32 D_8008A780;
extern Sprite D_800922B4;
extern s16 D_800972FC;
extern S20 D_8008A7D8[];

void func_800139F8(void);
void func_8001B06C(s32 arg0, s32 arg1, s32 arg2);
void func_8001B034(void);
void func_800199AC(s32, s32, s32);
void func_80019F28(void);
void func_80019B74(s32, s32, s32);
void func_8001AFEC(s32 i, s32 j);
void func_8001B834(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void func_8001B490(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_80019E44(s32 i, s32 hold);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800A2EF0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80035610(Sprite *, S20 *, s32);

/* US 0x800A06CC (JOB/DM.X) */
void func_800A06CC(void) {
    s32 i;
    s32 j;
    s32 x;
    s32 y;

    if (D_8008A950.unk2 != 0) {
        D_800C2708[0] = 0;
        D_800C2708[1] = 0;
        D_800C25A0[1] = 0;
        D_800C25A0[2] = 0;
        D_8008A950.unk2 = 0;
    }
    switch (D_800C25A4) {
    case 0:
        func_80014A68(0x10000, 0x20, 0x60000000, 0);
        D_800C25A0[1]++;
        goto wait;
    case 2:
        D_800C25A0[1]++;
    case 3:
        switch (D_800C25A0[2]) {
        case 0:
            D_800C2708[0] = D_800C2708[1];
            func_800139F8();
            func_8001B06C(0, D_800AD864[D_800C2708[0]].b0, D_800B008C[D_800AD864[D_800C2708[0]].b2 + D_800AD864[D_800C2708[0]].b3 * 6]);
            func_8001B034();
            func_800199AC(0, D_800AD864[D_800C2708[0]].b4, D_800AD864[D_800C2708[0]].b5);
            func_80019F28();
            func_80019B74(0, 0, 0);
            func_8001AFEC(0, 0);
            D_80092028[0] = -0x20;
            D_80092028[1] = 0x850;
            D_80092028[2] = 0x800;
            D_80091DF8.unk18 = -0xA0;
            D_80091DF8.unk1C = 0x200;
            D_80091DF8.unk20 = 0x1400;
            D_800C25A0[2]++;
        case 1:
            if (D_8008A8A0 & 0x20) {
                D_80092028[1] += 0x10;
            }
            if (D_8008A8A0 & 0x80) {
                D_80092028[1] -= 0x10;
            }
            if (D_8008A8A0 & 0x40) {
                D_80092028[0] += 8;
            }
            if (D_8008A8A0 & 0x10) {
                D_80092028[0] -= 8;
            }
            if (D_8008A8A0 & 0x8) {
                D_80092028[2] += 8;
            }
            if (D_8008A8A0 & 0x2) {
                D_80092028[2] -= 8;
            }
            if (D_8008A8A0 & 0x2000) {
                D_80091DF8.unk18 += 0x10;
            }
            if (D_8008A8A0 & 0x8000) {
                D_80091DF8.unk18 -= 0x10;
            }
            if (D_8008A8A0 & 0x4000) {
                D_80091DF8.unk1C += 0x10;
            }
            if (D_8008A8A0 & 0x1000) {
                D_80091DF8.unk1C -= 0x10;
            }
            if (D_8008A8A0 & 0x4) {
                D_80091DF8.unk20 += 0x40;
            }
            if (D_8008A8A0 & 0x1) {
                D_80091DF8.unk20 -= 0x40;
            }
            x = 0xA0;
            y = 0x20;
            for (j = 0; j < 4; j++) {
                for (i = 0; i < 2; i++) {
                    func_8001B490(D_800B00D4[j][i], x + i * 16, y + j * 16, 3);
                }
                func_8001B490(D_800B00E4[j], x + 0x78, y + j * 16, 3);
            }
            for (j = 0; j < 5; j++) {
                for (i = 0; i < 4; i++) {
                    func_8001B490(D_800B00EC[j][i], x + i * 16, y + 0x40 + j * 16, 3);
                }
                func_8001B490(D_800B011C[j], x + 0x78, y + 0x40 + j * 16, 3);
            }
            func_8001B490(8, x + 0x68, y + 0x10, 3);
            for (i = 0; i < 6; i++) {
                func_8001B490(D_800AB424[D_800C2708[0]][i], x + 0x28 + i * 16, y, 3);
            }
            func_800A2EF0(D_800AE344[D_800C2708[0]].unk0[0], x + 0x60, y + 0x20, 3);
            func_800A2EF0(D_800AE344[D_800C2708[0]].unk0[2], x + 0x60, y + 0x30, 3);
            func_8001B490((&D_800A954C[D_800AD864[D_800C2708[0]].b1])->unk0[0], x + 0x68, y + 0x40, 3);
            func_8001B490(0x4AB, x + 0x78, y + 0x40, 3);
            func_800A2EF0(D_800AE344[D_800C2708[0]].unk0[3], x + 0x60, y + 0x50, 3);
            func_800A2EF0(D_800AE344[D_800C2708[0]].unk0[4], x + 0x68, y + 0x60, 2);
            func_800A2EF0(D_800AE344[D_800C2708[0]].unk0[5], x + 0x60, y + 0x70, 3);
            func_800A2EF0(D_800AE344[D_800C2708[0]].unk0[6], x + 0x60, y + 0x80, 3);
            if (D_8008A940 & 0x8) {
                if (++D_800C2708[1] >= 0x1D0) {
                    D_800C2708[1] = 0;
                }
            }
            if (D_8008A940 & 0x4) {
                if (--D_800C2708[1] < 0) {
                    D_800C2708[1] = 0x1CF;
                }
            }
            for (i = 0; i < 6; i++) {
                func_8001B490(D_800AB424[D_800C2708[1]][i], x + 0x28 + i * 16, 0xD0, 3);
            }
            func_80019E44(0, 0);
            if (D_8008A938 & 0x20) {
                D_800C25A8 = 0;
            } else if (D_8008A938 & 0x40) {
                D_800C25A0[2]++;
            }
            break;
        default:
            D_800C25A0[1]++;
            break;
        }
        break;
    case 4:
        func_80014A68(0x10001, 0x20, 0x60000000, 0);
        D_800C25A0[1]++;
    case 1:
    case 5:
    wait:
        if (D_8008A756 == 0) {
            D_800C25A0[1]++;
        }
        break;
    default:
        D_8009385C = 1;
        D_8008A780 = 0x10002;
        *(s32 *)&D_8008A950 = 0;
        break;
    }
    func_80035610(&D_800922B4, &D_8008A7D8[D_800972FC], 1);
}
