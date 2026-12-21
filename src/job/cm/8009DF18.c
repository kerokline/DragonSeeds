/* 31 differences (--aligned), 1073 instructions against 1078. First difference: the branch offsets after the D_800A8440 block; the first code difference is the func_800A09E0 argument in the flags & 8 loop (retail branches, this draft makes xor/sltiu). Also: the flags & 4 row loop folds y into its start value (112, not 32). Notes: drafts/notes/r13-cd.md. */
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8[2];
    s32 unk10;
    s32 unk14;
    s32 unk18[2];
} D_800A84A8_t;

typedef struct {
    s32 unk0;
    s32 unk4[2];
    s32 unkC[2][4];
} D_800A84E8_t;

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
    u8 pad0[4];
    s16 x;
    s16 y;
    u8 pad8[0x14 - 0x8];
    u8 r;
    u8 g;
    u8 b;
    u8 pad17[0x24 - 0x17];
} Sprite;

typedef struct {
    u32 attribute;
    s16 x;
    s16 y;
    u16 w;
    u16 h;
    u8 r;
    u8 g;
    u8 b;
} Box;

typedef struct {
    u8 unk0[20];
} Ot;

typedef struct {
    u8 unk0[6];
} D_800A5BE8_t;

typedef struct {
    s16 x;
    s16 n;
} D_800A8244_t;

typedef struct {
    s16 unk0[7];
} D_800A66C8_t;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} D_800A30A4_t;

extern D_800A84A8_t D_800A84A8[];
extern D_800A84E8_t D_800A84E8;
extern s32 D_800A8438[];
extern s32 D_800A8440[][3];
extern D_8008D770_t gCardPort[];
extern s32 gPadPressed;
extern s32 gPad2Pressed;
extern s32 D_8008A774;
extern Sprite D_80092170[];
extern Box D_800931F8[];
extern s16 D_800972FC;
extern Ot D_8005AC58[];
extern Ot D_8008A7B0[];
extern s16 D_800A8394[];
extern s16 D_800A839C[];
extern s16 D_800A80B0[];
extern s16 D_800A80A8[];
extern s16 D_800A80FC[][16];
extern s16 D_800A815C[][8];
extern s16 D_800A8028[];
extern s16 D_800A8038[][8];
extern s16 D_800A37A8[][10];
extern D_800A5BE8_t D_800A5BE8[];
extern D_800A8244_t D_800A8244[];
extern s16 D_800A3458[][12];
extern s16 D_800A1B00[][7];
extern D_800A66C8_t D_800A66C8[];
extern D_800A30A4_t D_800A30A4[];

void func_8009F43C(s32 arg0, s32 arg1);
s32 func_8009EFF0(s32 arg0, s32 arg1);
void func_800A09E0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800A15D8(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_8001AF50(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80035360(Box *, Ot *, s32);
void func_80035610(Sprite *, Ot *, s32);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                        s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x8009DF18 (JOB/CM.X) */
s32 func_8009DF18(s32 p, s32 noInput) {
    s32 ret;
    s32 y;
    s32 flags;
    s32 pad;
    s32 i;
    s32 j;
    s32 x;
    s32 n;
    s32 id;
    s32 k;
    s32 m;
    s32 m4;
    s32 type;

    if (noInput != 0) {
        pad = 0;
    } else if (p == 0) {
        pad = gPadPressed;
    } else {
        pad = gPad2Pressed;
    }
    ret = 0;
    flags = 0;

    switch (D_800A84A8[p].unk0) {
    case 0:
        gCardPort[p].unk2C[0] = 0;
        D_800A84A8[p].unk0++;
    case 1:
        if (D_800A84E8.unk4[p] == 1) {
            if (D_800A84E8.unkC[p][3] == 4) {
                D_800A8438[p] = 6;
            } else {
                D_800A84A8[p].unk0++;
                D_800A8438[p] = 2;
            }
        }
        flags |= 1;
        break;
    case 2:
        if (D_800A84E8.unk4[p] == 0) {
            flags |= 1;
            break;
        }
        func_8009F43C(p, D_800A84E8.unkC[p][3]);
        D_800A84A8[p].unk4 = 0;
        D_800A84A8[p].unk10 = 0;
        D_800A84A8[p].unk14 = 0;
        if (gCardPort[p].unk2C[0] != 0) {
            D_800A84A8[p].unk0 = 0;
            flags |= 1;
            break;
        }
        if (gCardPort[p].unk28 != 0) {
            flags |= 1;
            break;
        }
        D_800A84A8[p].unk0++;
    case 3:
        switch (D_800A84A8[p].unk4) {
        case 0:
            D_800A8438[p] = 6;
            D_800A84A8[p].unk4++;
        case 1:
            if (pad & 0x5000) {
                Snd_PlaySe(0);
                D_800A84A8[p].unk10 = (D_800A84A8[p].unk10 + 1) & 1;
            } else if (pad & 0x40) {
                Snd_PlaySe(1);
                if (D_800A84A8[p].unk10 == 0) {
                    D_800A84A8[p].unk0++;
                } else {
                    D_800A84A8[p].unk4++;
                }
            }
            flags |= 0xA;
            break;
        case 2:
            D_800A8438[p] = 0;
            D_800A84A8[p].unk4++;
        case 3:
            if (pad & 0x1000) {
                Snd_PlaySe(0);
                if (D_800A84A8[p].unk14 <= 0) {
                    D_800A84A8[p].unk14 = 2;
                } else {
                    D_800A84A8[p].unk14--;
                }
            } else if (pad & 0x4000) {
                Snd_PlaySe(0);
                if (D_800A84A8[p].unk14 > 1) {
                    D_800A84A8[p].unk14 = 0;
                } else {
                    D_800A84A8[p].unk14++;
                }
            } else if (pad & 0x40) {
                Snd_PlaySe(1);
                D_800A84A8[p].unk4++;
            } else if (pad & 0x10) {
                Snd_PlaySe(4);
                D_800A84A8[p].unk4 = 0;
            }
            flags |= 0x12;
            break;
        case 4:
            D_800A84A8[p].unk4++;
        case 5:
            if (pad & 0x50) {
                Snd_PlaySe(4);
                D_800A84A8[p].unk4 = 2;
            }
            flags |= 4;
            break;
        }
        if (D_800A84E8.unk4[p] == 1 && D_800A84E8.unkC[p][3] == 4) {
            D_800A84A8[p].unk0 = 0;
        }
        break;
    default:
        D_800A8438[p] = 0;
        D_800A84A8[p].unk0 = 100;
        if (pad & 0x10) {
            Snd_PlaySe(4);
            D_800A84A8[p].unk0 = 2;
        }
        ret = 1;
        flags |= 0x22;
        break;
    }

    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);

    if (flags & 1) {
        x = p * 0xA0 + 0x38;
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(D_800A8394[i], x + i * 8, 0x50, 3);
        }
        Text_DrawGlyph(p + 0x5B7, p * 0xA0 + 0x60, 0x50, 3);
        func_8001AE4C(1, 0, 0x280, 0, 0, D_800A8028[p * 4], D_800A8028[p * 4 + 1], 0x30, 0x40,
                      D_800A8028[p * 4 + 2], D_800A8028[p * 4 + 3], 0x3B0, 0x1E0);
        if (D_800A84E8.unkC[p][3] == 4) {
            j = (D_8008A774 + p * 8) & 0xF;
            if (j & 8) {
                id = 0xF - j;
            } else {
                id = j;
            }
            D_80092170[1].y += id;
        }
        func_80035610(&D_80092170[1], &D_8005AC58[D_800972FC], 5);
    }

    x = p * 0xA0 + 0x10;
    y = 0x60;
    if (flags & 2) {
        if (D_800A84E8.unkC[p][3] != 4 || D_800A84A8[p].unk0 >= 100) {
            Text_DrawGlyph(p + 0x5B7, x, 0x50, 3);
            j = 0x50;
            for (i = 0; i < 15; i++) {
                Text_DrawGlyph(D_800A80B0[i], x + (k = i * 8 + 8), j, 3);
            }
            m = 8;
            for (j = 0; j < 3; j++) {
                n = D_800A8440[p][j];
                for (i = 0; i < 10; i++) {
                    Text_DrawGlyph(D_800A37A8[n][i], x + (k = i * 8 + 0x18), y + m, 3);
                }
                m += 16;
            }
        }
    }

    if (flags & 0x10) {
        func_8001AF50(1, 0x50000000, -0xA0, -0x78, 0x60, 0x10, 0x96, 0x32, 0);
        j = (D_8008A774 << 3) & 0xFF;
        if (j & 0x80) {
            id = 0x11F - j;
        } else {
            id = j + 0x20;
        }
        D_800931F8[1].x = x - 0x90;
        D_800931F8[1].y = y + (s16)(D_800A84A8[p].unk14 * 16 - 0x70);
        D_800931F8[1].r = D_800931F8[1].g = D_800931F8[1].b = id;
        func_80035360(&D_800931F8[1], &D_8005AC58[D_800972FC], 4);
        for (j = 0, m = 0x50; j < 3; j++) {
            for (i = 0; i < 16; i++) {
                Text_DrawGlyph(D_800A80FC[j][i], x + i * 8, y + m, 3);
            }
            m += 16;
        }
    }

    if (flags & 8) {
        for (i = 0; i < 2; i++) {
            func_800A09E0(i != D_800A84A8[p].unk10 ? 0 : 1, D_800A815C[i][0] + p * 0xA0,
                          D_800A815C[i][1], D_800A815C[i][6]);
            func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[i][0] + p * 0xA0,
                          D_800A815C[i][1], D_800A815C[i][2], D_800A815C[i][3], D_800A815C[i][4],
                          D_800A815C[i][5], 0x3B0, 0x1E0);
            if (i == D_800A84A8[p].unk10) {
                D_80092170[6].r = D_80092170[6].g = D_80092170[6].b = 0xA0;
            } else {
                D_80092170[6].r = D_80092170[6].g = D_80092170[6].b = 0x30;
            }
            func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
            func_8001AE4C(6, 0, 0x280, 0, 0, D_800A815C[i][0] + p * 0xA0, D_800A815C[i][1],
                          D_800A815C[i][2], D_800A815C[i][3], D_800A815C[i][4], D_800A815C[i][5],
                          0x3B0, 0x1E0);
            D_80092170[6].r = D_80092170[6].g = D_80092170[6].b = 0x40;
            func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        }
    }

    if (flags & 4) {
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        x = p * 0xA0 + 0x10;
        y = 0x50;
        for (j = 0; j < 7; j++) {
            for (i = 0; i < 8; i++) {
                Text_DrawGlyph(D_800A8038[j][i], x + i * 8, y + (j * 16 + 0x20), 3);
            }
        }
        for (j = 0, m4 = 0x60; j < 3; j++) {
            Text_DrawGlyph(D_800A80A8[j], x + 0x68, y + m4, 3);
            m4 += 16;
        }
        j = D_800A84A8[p].unk14;
        n = D_800A8440[p][j];
        for (i = 0; i < 10; i++) {
            Text_DrawGlyph(D_800A37A8[n][i], x + (k = i * 8 + 0x18), y, 3);
        }
        id = D_800A5BE8[n].unk0[0];
        if (id >= 10) {
            id -= 10;
        }
        id = id * 3;
        for (i = 0; i < D_800A8244[id].n; i++) {
            Text_DrawGlyph(D_800A3458[id][i], D_800A8244[id].x + x + i * 8, y + 0x10, 3);
        }
        Text_DrawGlyph(0x5A7, D_800A8244[id].x + x + D_800A8244[id].n * 8, y + 0x10, 3);
        type = D_800A5BE8[n].unk0[1];
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(D_800A1B00[type][j],
                           D_800A8244[id].x + x + D_800A8244[id].n * 8 + (k = j * 8 + 8), y + 0x10, 3);
        }
        func_800A15D8(D_800A66C8[n].unk0[2], x + 0x60, y + 0x20, 3);
        func_800A15D8(func_8009EFF0(0, n), x + 0x60, y + 0x30, 3);
        func_800A15D8(D_800A66C8[n].unk0[6], x + 0x60, y + 0x40, 3);
        func_800A15D8(D_800A66C8[n].unk0[3], x + 0x60, y + 0x50, 3);
        func_800A15D8(D_800A66C8[n].unk0[4], x + 0x58, y + 0x60, 2);
        j = D_800A5BE8[n].unk0[5];
        func_800A15D8(D_800A30A4[j].unk2, x + 0x50, y + 0x70, 3);
        func_800A15D8(D_800A30A4[j].unk4, x + 0x58, y + 0x80, 2);
    }

    if (flags & 0x20) {
        for (i = 0; i < 16; i++) {
            Text_DrawGlyph(D_800A839C[i], i * 8 + 0x10 + p * 0xA0, 0xC0, 3);
        }
    }
    return ret;
}
