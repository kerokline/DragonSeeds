#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A950_t;

extern D_8008A950_t D_8008A950;
extern s32 D_800C286C;
extern s16 D_800C2748;
extern s32 D_800C2870;
extern s32 D_800C2874;
extern s16 D_8008A756;
extern s32 D_800937C0;
extern u16 D_800B1314[][2];
extern u16 D_800B1358[][2];
extern u16 D_800B1364[][2];
extern u16 D_800B1380[][2];
extern u16 D_800B13A0[][2];
extern u16 D_800B13B0[][2];

void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A938(void);
void func_80018CC4(s32);
void func_80018E8C(void);
void func_8001A840(s32 mode, s16 id, s32 unused, s32 arg3);
void func_800A8154(void);
void func_800A81D4(void);
void func_800A8240(void);
void func_800A8274(void);
void func_800A7564(void);
s32 func_800A7648(u16 (*arg0)[2], s32 arg1);
s32 func_800A78F8(s32 arg0);
s32 func_800A7C4C(s32 arg0);
void func_800A7E44(void);
s32 func_800A7F48(s32 arg0);

/* US 0x800A718C (JOB/DM.X) */
void func_800A718C(void) {
    if (D_8008A950.unk2 != 0) {
        func_80014A68(0x10000, 0x20, 0x60000000, 1);
        D_800C286C = 0;
        D_800C2748 = 0;
        D_800C2870 = 0;
        D_800C2874 = 0;
        D_8008A950.unk2 = 0;
        func_8001A938();
        func_80018CC4(1);
    }
    func_80018E8C();
    D_800C286C++;
    switch (D_800C2748) {
    case 0:
        func_800A8154();
        func_800A7564();
        D_800C2748++;
        break;
    case 1:
        if (func_800A78F8(1) != 0) {
            D_800C2748++;
        }
        break;
    case 2:
        func_800A78F8(0);
        if (func_800A7648(D_800B1314, 0) != 0) {
            func_80014A68(0x10001, 0x20, 0x60000000, 1);
            D_800C2748++;
        }
        break;
    case 3:
        func_800A78F8(0);
        if (D_8008A756 == 0) {
            func_800A81D4();
            func_800A7564();
            func_80014A68(0x10000, 0x20, 0x60000000, 1);
            D_800C2748++;
        }
        break;
    case 4:
        func_800A7C4C(0);
        if (D_8008A756 == 0 && func_800A7648(D_800B1358, 0) != 0) {
            func_800A7564();
            D_800C2748++;
        }
        break;
    case 5:
        if (func_800A7C4C(1) != 0 && func_800A7648(D_800B1364, 0) != 0) {
            func_80014A68(0x10001, 0x20, 0x60000000, 1);
            D_800C2748++;
        }
        break;
    case 6:
        func_800A7C4C(1);
        if (D_8008A756 == 0) {
            func_800A8240();
            func_800A7564();
            func_80014A68(0x10000, 0x20, 0x60000000, 1);
            D_800C2748++;
        }
        break;
    case 7:
        func_800A7E44();
        if (D_8008A756 == 0 && func_800A7648(D_800B1380, 0) != 0) {
            func_80014A68(0x10001, 0x20, 0x60000000, 1);
            D_800C2748++;
        }
        break;
    case 8:
        func_800A7E44();
        if (D_8008A756 == 0) {
            func_800A8274();
            func_800A7564();
            func_80014A68(0x10000, 0x20, 0x60000000, 1);
            D_800C2748++;
        }
        break;
    case 9:
        func_800A7F48(0);
        if (D_8008A756 == 0 && func_800A7648(D_800B13A0, 0) != 0) {
            func_800A7564();
            D_800C2748++;
        }
        break;
    case 10:
        if (func_800A7F48(1) != 0 && func_800A7648(D_800B13B0, 1) != 0) {
            func_80014A68(0x10001, 8, 0x50000000, 1);
            func_8001A840(1, 0, 0x10E, 0x1E);
            D_800C2748++;
        }
        break;
    case 11:
        func_800A7648(D_800B13B0, 1);
        func_800A7F48(0);
        if (D_8008A756 == 0 && (D_800937C0 != 0 || D_800C286C >= 0xD49)) {
            func_8001A938();
            *(s32 *)&D_8008A950 = 0x10006;
        }
        break;
    }
}
