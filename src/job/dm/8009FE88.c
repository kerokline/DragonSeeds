#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Mode;

typedef struct {
    s16 unk0;
    s16 unk2;
} Pair;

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
    s32 unk0[5];
} S20;

extern Mode D_8008A950;
extern s32 D_800C2708[];
extern s32 D_800C25A0[];
extern s32 D_800C25A4;
extern s32 D_800C25A8;
extern s32 D_800C2588;
extern s16 D_800AFF64[];
extern Pair D_800AFF14[];
extern s16 D_80092028[];
extern Voice D_80091DF8;
extern s32 D_8008A8A0;
extern s32 gPadRepeat;
extern s32 gPadPressed;
extern s16 D_8008A756;
extern s16 D_800AFF74[][5];
extern s16 D_800AFFC4[][5];
extern s32 D_8009385C;
extern s32 D_8008A780;
extern s32 D_800AFE30[];
extern char D_8009D900[];
extern char D_8009D908[];
extern char D_8009D910[];
extern char D_8009D918[];
extern char D_8009D920[];
extern s32 D_800922E0;
extern s32 D_80092060;
extern s32 D_80091DF0;
extern s32 D_800937C0;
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
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_80019E44(s32 i, s32 hold);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80018CC4(s32);
void func_80046524(char *, ...);
void func_80018E8C(void);
void func_80035610(Sprite *, S20 *, s32);

/* US 0x8009FE88 (JOB/DM.X) */
void func_8009FE88(void) {
    s32 i;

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
        D_800C25A0[2] = 0;
        D_800C25A0[1]++;
    case 3:
        switch (D_800C25A0[2]) {
        case 0:
            func_800139F8();
            func_8001B06C(0, D_800AFF64[D_800C2708[0]] + D_800AFF14[D_800C2708[1]].unk0, D_800AFF14[D_800C2708[1]].unk2);
            func_8001B034();
            func_800199AC(0, 0, 0);
            func_80019F28();
            func_80019B74(0, 0, 0);
            func_8001AFEC(0, 0);
            D_800C2708[2] = 0;
            D_80092028[0] = -0x20;
            D_80092028[1] = 0x850;
            D_80092028[2] = 0x800;
            D_80091DF8.unk18 = 0;
            D_80091DF8.unk1C = 0x240;
            D_80091DF8.unk20 = 0x1800;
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
            if (gPadRepeat & 0x1000) {
                if (--D_800C2708[0] < 0) {
                    D_800C2708[0] = 7;
                }
            }
            if (gPadRepeat & 0x4000) {
                if (++D_800C2708[0] >= 8) {
                    D_800C2708[0] = 0;
                }
            }
            if (gPadRepeat & 0x8000) {
                if (--D_800C2708[1] < 0) {
                    D_800C2708[1] = 0x13;
                }
            }
            if (gPadRepeat & 0x2000) {
                if (++D_800C2708[1] >= 0x14) {
                    D_800C2708[1] = 0;
                }
            }
            if (gPadRepeat & 0x10) {
                if (++D_800C2708[2] >= 0xC) {
                    D_800C2708[2] = 0;
                }
                func_8001AFEC(0, D_800C2708[2]);
            }
            Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            for (i = 0; i < 5; i++) {
                Text_DrawGlyph(D_800AFF74[D_800C2708[0]][i], i * 12 + 0xA0, 0x10, 3);
            }
            if (D_800AFF14[D_800C2708[1]].unk0 == 0) {
                Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
            } else {
                Text_SetGlyphStyle(0, 0x80, 0x40, 0x40, 0, 0, 0x1000, 0x1000, 0);
            }
            for (i = 0; i < 3; i++) {
                Text_DrawGlyph(D_800AFFC4[D_800C2708[1]][i], i * 12 + 0xA0, 0x20, 3);
            }
            func_80019E44(0, 0);
            if (gPadPressed & 0x20) {
                D_800C25A8 = 0;
            } else if (gPadPressed & 0x40) {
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
    if (gPadPressed & 8) {
        func_80018CC4(D_800AFE30[D_800C2588]);
        if (++D_800C2588 >= 0x2D) {
            D_800C2588 = 0;
        }
    }
    if (gPadPressed & 4) {
        func_80018CC4(D_800AFE30[D_800C2588]);
        if (--D_800C2588 < 0) {
            D_800C2588 = 0x2C;
        }
    }
    if (gPadPressed & 2) {
        func_80018CC4(D_800AFE30[D_800C2588]);
    }
    func_80046524(D_8009D900, D_800C2588);
    func_80018E8C();
    func_80046524(D_8009D908, D_800922E0);
    func_80046524(D_8009D910, D_80092060);
    func_80046524(D_8009D918, D_80091DF0);
    func_80046524(D_8009D920, D_800937C0);
    func_80035610(&D_800922B4, &D_8008A7D8[D_800972FC], 1);
}
