// about 173 opcode-aligned difference groups (compare script misaligned: 1585 vs 1587 insns), first: frame 0x60 vs 0x68. k (retail s7) needs two RTL sets to lose REG_EQUIV and be allocated (here k = 0 in both arms of the first if; k then lands in fp, and the two sets stay two instructions). Many other differences remain.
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
    char unk4[0x1C];
    void *unk20;
    s32 unk24;
    s32 unk28;
} D_8008D800_t;

typedef struct {
    u8 unk0[0x28];
} Entry28;

typedef struct {
    u8 unk0[0x24];
} Sprite;

typedef struct {
    u8 pad0[0xE];
    u8 unkE;
    u8 unkF;
    u8 pad10[0x24 - 0x10];
} Sprite2;

typedef struct {
    u8 pad0[0x6];
    s16 unk6;
    u8 pad8[0x4];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 padF;
} Poly;

typedef struct {
    s32 unk0[5];
} S20;

typedef struct {
    char s[0x17];
} Str17;

typedef struct {
    char s[8];
} Str8;

typedef struct {
    char s[4];
} Str4;

extern s16 D_8008A952;
extern s32 gDmModeState;
extern s32 D_800C25A0;
extern s32 D_800C2548;
extern s32 D_800C2558[4];
extern s32 D_800C255C;
extern s32 D_800C2560;
extern s32 D_800C2564;
extern s32 D_800C2568;
extern s32 D_800C256C;
extern s32 D_800C2570;
extern s32 D_800C2708[15];
extern D_8008D770_t gCardPort[];
extern D_8008D800_t gCardRequest;
extern s32 D_8008D778;
extern s32 D_8008D788;
extern s32 D_8008D78C;
extern s32 D_8008D790;
extern s32 D_8008D828;
extern Entry28 gCardDir[];
extern s32 D_800920A0[][15];
extern s16 D_800922F0[][15][64];
extern u8 gSave[];
extern s32 D_800863A0;
extern char D_800863AC[];
extern Str17 D_8008A858;
extern Str8 D_80088690;
extern Str4 D_8008A718;
extern char D_8009D964[];
extern char D_8009D9B0[];
extern Str17 D_8009D9BC;
extern char D_8009D9D4[];
extern char D_8009D9E4[];
extern char D_8009D9F4[];
extern char D_8009DA04[];
extern char D_8009DA10[];
extern char D_8009DA20[];
extern char D_8009DA30[];
extern char D_8009DA40[];
extern s32 D_8008A938;
extern s32 D_8008A940;
extern s16 D_8008A756;
extern u8 D_800884C0;
extern s32 D_8008A774;
extern s32 gMode;
extern s32 D_800AFCA4;
extern s32 gPadPaused;
extern u8 D_800AFDD0[];
extern Sprite D_80092248[];
extern Sprite D_800922B4[];
extern Sprite2 D_80092170[];
extern Poly D_800931F8[];
extern s16 D_800972FC;
extern S20 D_8008A7B0[];
extern S20 D_8008A7D8[];
extern S20 D_8005AC58[];
extern s16 (*D_800B09F4[])[24];
extern s16 D_800B092C[][24];
extern s16 D_800B098C[][26];
extern s16 D_800B0AEC[];
extern u8 D_800B0AF4[];

s32 func_8001A624(void);
void func_80018218(D_8008D800_t arg0);
void func_8004A140(char *, ...);
s32 func_80049FE0(void *, char *, s32);
void func_80049ED0(char *, void *);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Mem_Clear(void *, s32);
void func_8001A6DC(s32);
void func_80019540(s32, s32, s32, s32 *, s32 *);
void func_8009F30C(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800A32A4(s32);
void func_8001AE4C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8001AF50(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80035610(void *, S20 *, s32);
void func_80035360(void *, S20 *, s32);
void func_8001B834(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void func_8001B490(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x800A1624 (JOB/DM.X) */
void func_800A1624(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 sum;
    s32 c;
    s32 m;
    s16 (*tbl)[24];

    if (D_8008A952 != 0) {
        for (i = 14; i >= 0; i--) {
            D_800C2708[i] = 0;
        }
        D_800C25A0 = 0;
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        Mem_Clear(gSave, 0x1000);
        Mem_Clear(gSave + 0x1000, 0x1000);
        gCardPort[0].unk1C = 8;
        gCardPort[1].unk1C = 8;
        D_800863A0 = 0;
        D_8008A952 = 0;
        k = 0;
    } else {
        k = 0;
    }
    switch (D_800C25A0) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        D_800C2558[0] = 0;
        D_800C2558[1] = 0;
        D_800C2558[2] = 0;
        D_800C2558[3] = 0;
        D_800C25A0++;
    case 1:
        if (func_8001A624() == -1) {
            D_8008D790 = 0;
            gCardRequest.unk0 = k;
            D_800C25A0++;
        }
        D_800C2558[0] = 0;
        D_800C2558[1] = 0;
        break;
    case 2:
        func_80018218(gCardRequest);
        D_800C2558[0] = 0;
        D_800C2558[1] = 0;
        if (D_8008D790 != 0) {
            D_800C25A0++;
        }
        break;
    case 3:
        D_800C2570 = 0;
        D_800C256C = 0;
        D_800C25A0++;
    case 4:
        func_80018218(gCardRequest);
        if (gPadPaused != 0) {
            break;
        }
        if (gCardPort[0].unk0 == 3 || gCardPort[0].unk28 != 0) {
            D_800C2558[0] = 0;
            D_800C2558[1] = 0;
            D_800C2558[2] = 0;
            D_800C2558[3] = 0;
        } else if (gCardPort[0].unk0 == 1 && gCardPort[0].unk18 == 0) {
            D_800C2558[0] = gCardPort[0].unk0;
            D_800C2558[1] = gCardPort[0].unk0;
            D_800C2558[2] = 0;
            D_800C2558[3] = 0;
            if (D_8008A938 & 0x50) {
                func_8001A6DC(4);
                D_800C25A0 = 0x14;
            }
        } else if (gCardPort[0].unk0 == 2) {
            D_800C2558[0] = gCardPort[0].unk0;
            D_800C2558[1] = 1;
            D_800C2558[2] = 0;
            D_800C2558[3] = 0;
            if (D_8008A938 & 0x50) {
                func_8001A6DC(4);
                D_800C25A0 = 0x14;
            }
        } else if (gCardPort[0].unk4 == 4) {
            D_800C2558[0] = 3;
            D_800C2558[1] = 1;
            D_800C2558[2] = 0;
            D_800C2558[3] = 0;
            if (D_8008A938 & 0x50) {
                func_8001A6DC(4);
                D_800C25A0 = 0x14;
            }
        } else {
            D_800C2558[2] = 0;
            D_800C2558[3] = 0;
            D_800C25A0++;
        }
        break;
    case 5:
        j = 0;
        gCardRequest.unk0 = k;
        for (i = 0; i < D_8008D788; i++) {
            if (func_80049FE0(&gCardDir[i], D_8009D964, 12) == 0) {
                D_800920A0[k][j] = i;
                j++;
            }
        }
        D_800C2708[3] = j;
        D_800C2708[1] = 0;
        D_800C2708[2] = 0;
        D_800C25A0++;
    case 6:
        if (D_800C2708[3] == 0) {
            func_80018218(gCardRequest);
            if (D_800C2570 < 4) {
                func_8004A140(D_8009D9B0, D_800C2570);
                D_8008D78C = 5;
                D_800C25A0 = 4;
                D_800C2558[0] = 0;
                D_800C2558[1] = 0;
                D_800C2570++;
            } else {
                D_800C2558[0] = 3;
                D_800C2558[1] = 1;
            }
            if (gCardPort[0].unk0 == 3 || gCardPort[0].unk0 == 1) {
                D_800C25A0 = 3;
            }
            if (D_8008A938 & 0x50) {
                D_800C25A0 = 0x14;
            }
            break;
        }
        D_800C25A0++;
    case 7:
        gCardRequest.unk0 = k;
        func_80049ED0(gCardRequest.unk4, &gCardDir[D_800920A0[k][D_800C2708[1]]]);
        gCardRequest.unk24 = 0x200;
        gCardRequest.unk28 = 0x80;
        gCardRequest.unk20 = D_800922F0[k][D_800C2708[1]];
        gCardPort[0].unk1C = 3;
        gCardPort[0].unk8[0] = 8;
        D_800C25A0++;
    case 8:
        func_80018218(gCardRequest);
        switch (D_8008D778) {
        case 0:
            if (++D_800C2708[1] < D_800C2708[3]) {
                D_800C25A0 = 7;
            } else {
                D_800C25A0++;
            }
            break;
        case 8:
            break;
        default:
            if (D_800C256C == 0) {
                D_800C256C = 1;
                D_800C25A0 = 4;
            } else {
                D_800C25A0 = 0x11;
            }
            break;
        }
        if (gCardPort[0].unk0 == 3 || gCardPort[0].unk0 == 1) {
            D_800C25A0 = 3;
        }
        break;
    case 9:
        D_800C2708[0] = 0;
        D_800C2708[1] = 0;
        if (gPadPaused != 0) {
            break;
        }
        D_800C25A0++;
    case 10:
        func_80018218(gCardRequest);
        func_80019540(6, D_8008A940, D_800C2708[3], &D_800C2708[0], &D_800C2708[1]);
        D_800C2558[0] = 5;
        D_800C2558[1] = 0;
        func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        D_800C2558[2] = 1;
        D_800C2558[3] = 1;
        if (gCardPort[0].unk0 == 3 || gCardPort[0].unk0 == 1) {
            D_800C25A0 = 3;
        }
        if (D_8008A938 & 0x40) {
            func_8001A6DC(1);
            D_800C25A0++;
        } else if (D_8008A938 & 0x10) {
            func_8001A6DC(4);
            D_800C25A0 = 0x14;
        }
        break;
    case 11:
        D_800C2564 = 0;
        D_800C25A0++;
    case 12:
        func_80018218(gCardRequest);
        D_800C2558[0] = 6;
        D_800C2558[1] = 0;
        D_800C2558[2] = 2;
        if (gCardPort[0].unk0 == 3 || gCardPort[0].unk0 == 1) {
            D_800C25A0 = 3;
        }
        if (D_8008A938 & 0x40) {
            func_8001A6DC(1);
            D_800C25A0++;
        } else if (D_8008A938 & 0x10) {
            func_8001A6DC(4);
            D_800C25A0 = 10;
        }
        break;
    case 13:
        gCardRequest.unk0 = k;
        func_80049ED0(gCardRequest.unk4, &gCardDir[D_800920A0[k][D_800C2708[0] + D_800C2708[1]]]);
        gCardRequest.unk20 = gSave;
        gCardRequest.unk24 = 0x1000;
        gCardRequest.unk28 = 0x1000;
        gCardPort[0].unk1C = 3;
        gCardPort[0].unk8[0] = 8;
        D_800C25A0++;
    case 14:
        func_80018218(gCardRequest);
        switch (D_8008D778) {
        case 0:
            func_80049ED0(D_800863AC, &gCardDir[D_800920A0[k][D_800C2708[0] + D_800C2708[1]]]);
            D_8008A858 = D_8009D9BC;
            for (i = 0; i < 20; i++) {
                D_8008A858.s[i] = gSave[i + 0x1E];
            }
            func_8004A140(D_8009D9D4, D_800863AC);
            func_8004A140(D_8009D9E4, &D_8008A858);
            sum = 0;
            for (i = 0; i < D_8008D828 - 1; i++) {
                sum += gSave[i];
            }
            sum &= 0xFF;
            c = gSave[i];
            func_8004A140(D_8009D9F4, sum, c);
            if (sum == c) {
                D_800C25A0 = 0x64;
            } else {
                D_800C25A0 = 0xF;
            }
            break;
        case 8:
            break;
        default:
            func_8004A140(D_8009DA04);
            D_800C25A0 = 0xF;
            break;
        }
        D_800C2558[0] = 7;
        D_800C2558[1] = 0;
        D_800C2558[2] = 1;
        break;
    case 15:
        gCardRequest.unk0 = k;
        func_80049ED0(gCardRequest.unk4, &gCardDir[D_800920A0[k][D_800C2708[0] + D_800C2708[1]]]);
        gCardRequest.unk20 = gSave;
        gCardRequest.unk28 = 0x1000;
        gCardRequest.unk24 = 0;
        gCardPort[0].unk1C = 3;
        gCardPort[0].unk8[0] = 8;
        D_800C25A0++;
    case 16:
        func_80018218(gCardRequest);
        switch (D_8008D778) {
        case 0:
            func_80049ED0(D_800863AC, &gCardDir[D_800920A0[k][D_800C2708[0] + D_800C2708[1]]]);
            D_8008A858 = D_8009D9BC;
            for (i = 0; i < 20; i++) {
                D_8008A858.s[i] = gSave[i + 0x1E];
            }
            func_8004A140(D_8009DA10, D_800863AC);
            func_8004A140(D_8009DA20, &D_8008A858);
            sum = 0;
            for (i = 0; i < D_8008D828 - 1; i++) {
                sum += gSave[i];
            }
            sum &= 0xFF;
            c = gSave[i];
            func_8004A140(D_8009DA30, sum, c);
            if (sum == c) {
                D_800C25A0 = 0x64;
            } else {
                D_800C25A0 = 0x11;
            }
            break;
        case 8:
            D_800C2558[0] = 7;
            D_800C2558[1] = 0;
            break;
        default:
            func_8004A140(D_8009DA40);
            D_800C25A0 = 0x11;
            break;
        }
        D_800C2560 = 1;
        break;
    case 17:
        if (gPadPaused != 0) {
            break;
        }
        D_800C2558[0] = 4;
        D_800C2558[1] = 1;
        D_800C2558[2] = 0;
        D_800C2558[3] = 0;
        if (D_8008A938 & 0x50) {
            D_800C25A0 = 0x14;
        }
        break;
    case 20:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        D_800C25A0++;
    case 21:
        if (D_8008A756 != 0 || gPadPaused != 0) {
            break;
        }
        D_800C25A0++;
        break;
    case 22:
        gDmModeState = 0x10007;
        break;
    case 100:
        if (gPadPaused != 0) {
            break;
        }
        D_800C2558[2] = 0;
        D_800C2558[3] = 0;
        Fade_Start(0x10001, 0x20, 0x50000000, 0);
        D_800C25A0++;
    case 101:
        if (D_8008A756 != 0) {
            break;
        }
        D_800884C0 = 1;
        D_800C25A0++;
        break;
    default:
        D_80088690 = *(Str8 *)&gSave[0xFE7];
        D_8008A718 = *(Str4 *)&gSave[0xFE3];
        gMode = D_800AFCA4;
        break;
    }
    D_800C2548++;
    if (D_800C2548 >= 14) {
        D_800C2548 = 0;
    }
    func_8009F30C(1, 0x20, 0x28, D_800AFDD0[6]);
    func_8001AE4C(6, 0, 0x340, 0, 0x50000000, 0x20, 0x28, D_800AFDD0[2], D_800AFDD0[3], D_800AFDD0[4], D_800AFDD0[5], 0x3A0, 0x1E0);
    func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
    tbl = D_800B09F4[D_800C2558[0]];
    func_8001B834(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (j = 0; j < 3; j++) {
        for (i = 0; i < 24; i++) {
            func_8001B490(tbl[j][i], i * 8 + 0x78, j * 16 + 0x20, 0x20001);
        }
    }
    if (D_800C255C == 0) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 24; i++) {
                func_8001B490(D_800B092C[j][i], i * 8 + 0x78, j * 16 + 0x58, 0x20001);
            }
        }
    }
    if (gPadPaused == 0) {
        D_800C2568 = D_800C25A0;
    }
    if (D_800C2568 >= 11 && D_800C2568 != 0x11 && D_800C2568 != 0x14 && D_800C2568 != 0x15 && D_800C2568 != 0x16) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < 26; i++) {
                func_8001B490(D_800B098C[j][i], i * 8 + 0x38, j * 16 + 0xC0, 0x20001);
            }
        }
    }
    if (D_800C2558[2] != 0) {
        func_800A32A4(k);
        func_8001AF50(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x80, 0x80, 0x80);
        m = 2;
        if (D_800C2558[2] == m) {
            n = D_8008A774 * 8;
            c = n & 0xFF;
            if (n & 0x80) {
                n = 0x11F - c;
            } else {
                n = c + 0x20;
            }
            D_800931F8[m].unkC = n;
            D_800931F8[m].unkD = n;
            D_800931F8[m].unkE = n;
        }
        func_80035360(&D_800931F8[m], &D_8005AC58[D_800972FC], 4);
    }
    if (D_800C2564 != 0) {
        m = D_800C2708[3] - D_800C2708[1];
        n = 6;
        if (m < 7) {
            n = m;
        }
        for (j = D_800C2708[1]; j < D_800C2708[1] + n; j++) {
            for (i = 0; i < 10; i++) {
                func_8001B490(D_800922F0[k][j][i], i * 8 + 0x18, (j - D_800C2708[1]) * 16 + 0x70, 3);
            }
        }
        for (i = 0; i < 4; i++) {
            func_8001B490(D_800B0AEC[i], i * 8 + 0x28, 0x58, 3);
        }
        func_8001AE4C(0, 0, 0x312, 0x100, 0, 0x50, 0x58, 8, 0x10, 0, 0, 0x380, 0x1E4);
        D_80092170[0].unkE = D_800B0AF4[4];
        D_80092170[0].unkF = D_800B0AF4[6];
        func_80035610(&D_80092170[0], &D_8005AC58[D_800972FC], 3);
        if (D_800C2708[1] > 0) {
            func_8001AE4C(1, 0, 0x300, 0x100, 0, 0x3C, 0x68, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
            func_80035610(&D_80092170[1], &D_8005AC58[D_800972FC], 3);
        }
        if (D_800C2708[3] - 1 >= D_800C2708[1] + 6) {
            func_8001AE4C(1, 0, 0x300, 0x100, 0, 0x3C, 0xD0, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
            func_80035610(&D_80092170[1], &D_8005AC58[D_800972FC], 3);
        }
        func_8001AF50(1, 0x50000000, -0x8C, -0x78, 0x58, 0x10, 0x96, 0x32, 0);
        m = 1;
        n = D_8008A774 * 8;
        c = n & 0xFF;
        if (n & 0x80) {
            n = 0x11F - c;
        } else {
            n = c + 0x20;
        }
        D_800931F8[m].unkC = n;
        D_800931F8[m].unkD = n;
        D_800931F8[m].unkE = n;
        D_800931F8[m].unk6 = D_800C2708[0] * 16 - 8;
        func_80035360(&D_800931F8[1], &D_8005AC58[D_800972FC], 4);
    }
    func_80035610(D_800922B4, &D_8008A7D8[D_800972FC], 1);
}
