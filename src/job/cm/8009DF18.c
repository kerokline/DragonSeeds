#include "common.h"

/* JP (JP disc) draws other text: glyphs 16 pixels wide, or 12 pixels wide in
   the menu rows, with other lengths and places. The pad masks are the ones of
   800A2F60.c in JOB/TM.X. */
#ifdef VERSION_JP
#define PAD_OK 0x20
#define PAD_BACK 0x40
#define GLYPH_W 16
#define DIGIT_GLYPH 0x22
#define WAIT_X 0x28
#define WAIT_MARK_X 0x68
/* 2D array on JP, flat array on US: the two forms compile differently. */
#define WAIT_UV_DIM [4]
#define WAIT_UV(p, k) D_800A8028[p][k]
#define HEAD_LEN 7
#define HEAD_X 0x10
#define NAME_LEN 6
#define NAME_X 8
#define BAR_W 0x80
#define BAR_X 0xA0
#define MENU_LEN 8
#define MENU_GLYPH_X(x, i) ((x) + (s16)((i) * 12 + 0x10))
#define LABEL_LEN 4
#define LABEL_GLYPH_X(x, i) ((x) + (s16)((i) * 16 + 8))
#define COLON_X 0x60
#define STAT_X 0x58
#define KIND_LEN 8
#define COLOR_LEN 2
#define END_LEN 6
#define END_X 0x20
#else
#define PAD_OK 0x40
#define PAD_BACK 0x10
#define GLYPH_W 8
#define DIGIT_GLYPH 0x5B7
#define WAIT_X 0x38
#define WAIT_MARK_X 0x60
#define WAIT_UV_DIM
#define WAIT_UV(p, k) D_800A8028[(p) * 4 + (k)]
#define HEAD_LEN 15
#define HEAD_X 8
#define NAME_LEN 10
#define NAME_X 0x18
#define BAR_W 0x60
#define BAR_X 0x90
#define MENU_LEN 16
#define MENU_GLYPH_X(x, i) ((x) + (i) * 8)
#define LABEL_LEN 8
#define LABEL_GLYPH_X(x, i) ((x) + (i) * 8)
#define COLON_X 0x68
#define STAT_X 0x60
#define KIND_LEN 12
#define COLOR_LEN 7
#define END_LEN 16
#define END_X 0x10
#endif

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
extern s16 D_800A80FC[][MENU_LEN];
extern s16 D_800A815C[][8];
extern s16 D_800A8028[]WAIT_UV_DIM;
extern s16 D_800A8038[][LABEL_LEN];
extern s16 D_800A37A8[][NAME_LEN];
extern D_800A5BE8_t D_800A5BE8[];
extern D_800A8244_t D_800A8244[];
extern s16 D_800A3458[][KIND_LEN];
extern s16 D_800A1B00[][COLOR_LEN];
extern D_800A66C8_t D_800A66C8[];
extern D_800A30A4_t D_800A30A4[];

void func_8009F43C(s32 arg0, s32 arg1);
s32 func_8009EFF0(s32 arg0, s32 arg1);
#ifdef VERSION_JP
extern char D_8009BB6C_jp[];
void func_8004A140(char *, ...);
#endif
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
#ifdef VERSION_JP
        func_8004A140(D_8009BB6C_jp, p);
#endif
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
            } else if (pad & PAD_OK) {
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
            } else if (pad & PAD_OK) {
                Snd_PlaySe(1);
                D_800A84A8[p].unk4++;
            } else if (pad & PAD_BACK) {
                Snd_PlaySe(4);
                D_800A84A8[p].unk4 = 0;
            }
            flags |= 0x12;
            break;
        case 4:
            D_800A84A8[p].unk4++;
        case 5:
            if (pad & (PAD_OK | PAD_BACK)) {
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
        if (pad & PAD_BACK) {
            Snd_PlaySe(4);
            D_800A84A8[p].unk0 = 2;
        }
        ret = 1;
        flags |= 0x22;
        break;
    }

    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);

    if (flags & 1) {
        x = p * 0xA0 + WAIT_X;
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(D_800A8394[i], x + i * GLYPH_W, 0x50, 3);
        }
        Text_DrawGlyph(p + DIGIT_GLYPH, p * 0xA0 + WAIT_MARK_X, 0x50, 3);
        func_8001AE4C(1, 0, 0x280, 0, 0, WAIT_UV(p, 0), WAIT_UV(p, 1), 0x30, 0x40,
                      WAIT_UV(p, 2), WAIT_UV(p, 3), 0x3B0, 0x1E0);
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
            Text_DrawGlyph(p + DIGIT_GLYPH, x, 0x50, 3);
            j = 0x50;
            for (i = 0; i < HEAD_LEN; i++) {
                Text_DrawGlyph(D_800A80B0[i], x + (s16)(i * GLYPH_W + HEAD_X), j, 3);
            }
            for (j = 0; j < 3; j++) {
                n = D_800A8440[p][j];
                for (i = 0; i < NAME_LEN; i++) {
                    Text_DrawGlyph(D_800A37A8[n][i], x + (s16)(i * GLYPH_W + NAME_X),
                                   y + (s16)(j * 16 + 8), 3);
                }
            }
        }
    }

    if (flags & 0x10) {
        func_8001AF50(1, 0x50000000, -0xA0, -0x78, BAR_W, 0x10, 0x96, 0x32, 0);
        j = (D_8008A774 << 3) & 0xFF;
        if (j & 0x80) {
            id = 0x11F - j;
        } else {
            id = j + 0x20;
        }
        D_800931F8[1].x = x - BAR_X;
        D_800931F8[1].y = y + (s16)(D_800A84A8[p].unk14 * 16 - 0x70);
        D_800931F8[1].r = D_800931F8[1].g = D_800931F8[1].b = id;
        func_80035360(&D_800931F8[1], &D_8005AC58[D_800972FC], 4);
        for (j = 0; j < 3; j++) {
            for (i = 0; i < MENU_LEN; i++) {
                Text_DrawGlyph(D_800A80FC[j][i], MENU_GLYPH_X(x, i), y + (s16)(j * 16 + 0x50), 3);
            }
        }
    }

    if (flags & 8) {
        for (i = 0; i < 2; i++) {
            s32 on;

            /* REFACTOR(weight): the colour set in these arms is dead (the test below selects it
             * again). It keeps the branch: with only `on` in the arms, jump.c makes xor/sltiu. */
            if (i == D_800A84A8[p].unk10) {
                on = 1;
                id = 0xA0;
            } else {
                on = 0;
                id = 0x30;
            }
            func_800A09E0(on, D_800A815C[i][0] + p * 0xA0, D_800A815C[i][1], D_800A815C[i][6]);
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
            for (i = 0; i < LABEL_LEN; i++) {
                Text_DrawGlyph(D_800A8038[j][i], LABEL_GLYPH_X(x, i), y + (s16)(j * 16 + 0x20), 3);
            }
        }
        for (j = 0; j < 3; j++) {
            Text_DrawGlyph(D_800A80A8[j], x + COLON_X, y + (s16)(j * 16 + 0x60), 3);
        }
        j = D_800A84A8[p].unk14;
        n = D_800A8440[p][j];
        for (i = 0; i < NAME_LEN; i++) {
            Text_DrawGlyph(D_800A37A8[n][i], x + (s16)(i * GLYPH_W + NAME_X), y, 3);
        }
        id = D_800A5BE8[n].unk0[0];
        if (id >= 10) {
            id -= 10;
        }
        id = id * 3;
#ifdef VERSION_JP
        for (i = 0; i < 5; i++) {
            Text_DrawGlyph(D_800A3458[id][i], x + i * 16, y + 0x10, 3);
        }
        Text_DrawGlyph(0x5A7, x + 0x50, y + 0x10, 3);
        id = D_800A5BE8[n].unk0[1];
        Text_DrawGlyph(D_800A1B00[id][0], x + 0x58, y + 0x10, 3);
        Text_DrawGlyph(0x4AB, x + 0x68, y + 0x10, 3);
#else
        for (i = 0; i < D_800A8244[id].n; i++) {
            Text_DrawGlyph(D_800A3458[id][i], D_800A8244[id].x + x + i * 8, y + 0x10, 3);
        }
        Text_DrawGlyph(0x5A7, D_800A8244[id].x + x + D_800A8244[id].n * 8, y + 0x10, 3);
        type = D_800A5BE8[n].unk0[1];
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(D_800A1B00[type][j],
                           D_800A8244[id].x + x + D_800A8244[id].n * 8 + (s16)(j * 8 + 8),
                           y + 0x10, 3);
        }
#endif
        func_800A15D8(D_800A66C8[n].unk0[2], x + STAT_X, y + 0x20, 3);
        func_800A15D8(func_8009EFF0(0, n), x + STAT_X, y + 0x30, 3);
        func_800A15D8(D_800A66C8[n].unk0[6], x + STAT_X, y + 0x40, 3);
        func_800A15D8(D_800A66C8[n].unk0[3], x + STAT_X, y + 0x50, 3);
        func_800A15D8(D_800A66C8[n].unk0[4], x + STAT_X - 8, y + 0x60, 2);
        j = D_800A5BE8[n].unk0[5];
        func_800A15D8(D_800A30A4[j].unk2, x + STAT_X - 0x10, y + 0x70, 3);
        func_800A15D8(D_800A30A4[j].unk4, x + STAT_X - 8, y + 0x80, 2);
    }

    if (flags & 0x20) {
        for (i = 0; i < END_LEN; i++) {
            Text_DrawGlyph(D_800A839C[i], i * GLYPH_W + END_X + p * 0xA0, 0xC0, 3);
        }
    }
    return ret;
}
