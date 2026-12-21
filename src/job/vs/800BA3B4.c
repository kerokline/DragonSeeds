#include "common.h"

/* A PsyQ GsSPRITE (libgs.h layout). */
typedef struct {
    u32 attribute;
    s16 x, y;
    u16 w, h;
    u16 tpage;
    u8 u, v;
    s16 cx, cy;
    u8 r, g, b;
    s16 mx, my;
    s16 scalex, scaley;
    s32 rotate;
} GsSPRITE;

typedef struct {
    u16 x, y, w, h;
    u8 u, pad9, v, padB;
} Row12;

typedef struct {
    Row12 a;
    Row12 b;
} Row24;

typedef struct {
    s32 unk0;
    u8 pad4[0x18];
    s32 unk1C;
    u8 pad20[4];
} Struct_800EEDF8;

typedef struct {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[4];
    s32 unkC;
    u8 pad10[0x24];
    s32 unk34;
    u8 pad38[8];
} Struct_800EE5B8;

typedef struct {
    u16 a, b, c;
    u8 d, e, f, g, h;
    u8 pad[1];
} LogRow;

void func_8001E1E8(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void func_80035E30(GsSPRITE *arg0, void *arg1, s32 arg2);
void func_800BAF20(s32 p, s32 slot, s32 mood);

extern s32 D_800F0518;
extern s32 D_800EDB90[2][2];
extern s32 D_800EDB68[2][2];
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 D_800EDB40;
extern s32 D_8008D610[];
extern s32 D_8009E3AC[];
extern s32 D_800EE0F0[];
extern s32 D_800EDC00;
extern s32 gPadPressed;
extern s32 D_800F0570;
extern s32 D_800C7EC0[][8];
extern u8 D_80088690[];
extern u8 D_80088694;
extern u8 D_80088695;
extern s32 D_800C7F40[];
extern s32 D_800EF890[];
extern s32 D_800C7F5C[];
extern Struct_800EEDF8 D_800EEDF8[];
extern s16 D_800EEE48[];
extern s16 D_80084342;
extern s16 D_800EE0C0[];
extern u8 D_800C7F64[];
extern u8 D_800C7F6C[];
extern u8 D_800C7F74[];
extern GsSPRITE D_80092170[];
extern s32 D_8009E39C[][2];
extern const Row24 D_8009E33C[][2];
extern s32 D_800EEDF0;
extern s16 D_800972FC;
extern u8 D_8005AC58[][0x14];
extern LogRow D_800EDC08[];
extern s32 D_800EE0CC;

#ifdef VERSION_JP
/* JP draws a help panel when bit 4 of D_800EDC00 is set. Its rectangle
 * table has no known US twin. */
extern u8 D_800931F8[][16];
extern Row12 D_8009C744_jp[];
extern s32 D_800EDBF0;
void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_80035360(void *arg0, void *arg1, s32 arg2);

/* JP 0x800B84B0. An older battle phase: one key table for both players,
 * a help panel toggle, and the arrow sprites at fixed places. */
void func_800BA3B4(void) {
    s32 i;
    s32 p;
    s32 k;
    s32 j;
    s32 n[2];
    s32 pad;

    if (D_800F0518 < 0) {
        D_800EDB90[0][0] = -1;
        D_800EDB90[0][1] = -1;
        D_800EDB90[1][0] = -1;
        D_800EDB90[1][1] = -1;
        D_800EE5B8[0].unk34 = -1;
        D_800EE5B8[1].unk34 = -1;
        D_800F0518 &= 0x7FFFFFFF;
        D_800EDB40 = 0;
        D_8008D610[1] = D_8009E3AC[D_800EE0F0[0]] * 30;
        D_8008D610[26] = 30;
        D_8008D610[17] = 0;
        D_8008D610[27] = 0;
        D_8008D610[15] = D_8008D610[2] + (D_8008D610[2] << 16);
    }
    n[1] = 0;
    n[0] = 0;
    if (D_800EDB90[0][0] != -1) {
        n[0] = 1;
    }
    if (D_800EDB90[1][0] != -1) {
        n[1] = 1;
    }
    if (D_800EDC00 & 0x20) {
        if (D_800EDB90[0][1] == -1) {
            s32 key = (u16)gPadPressed;

            for (i = 0; i < 7; i++) {
                if (key == D_800C7EC0[0][i]) {
                    D_800EDB90[0][n[0]] = D_800C7F40[i];
                    D_800EF890[0] = 1;
                }
            }
        }
        if (n[0] > 0 && gPadPressed == D_800C7EC0[0][7]) {
            if (D_800EDB90[0][1] == -1) {
                n[0]--;
            }
            D_800EDB90[0][n[0]] = -1;
            D_800EF890[0] = 4;
        }
    }
    if (D_800EDC00 & 0x40) {
        if (D_800EDB90[1][1] == -1) {
            s32 key = gPadPressed & 0xFFFF0000;

            for (i = 0; i < 7; i++) {
                if (key == (D_800C7EC0[0][i] << 16)) {
                    D_800EDB90[1][n[1]] = D_800C7F40[i];
                    D_800EF890[1] = 1;
                }
            }
        }
        if (n[1] > 0 && gPadPressed == (D_800C7EC0[0][7] << 16)) {
            if (D_800EDB90[1][1] == -1) {
                n[1]--;
            }
            D_800EDB90[1][n[1]] = -1;
            D_800EF890[1] = 4;
        }
    }
    if (--D_8008D610[26] < 0) {
        p = D_800EEDF8[0].unk0 < D_800EEDF8[1].unk0;
        for (k = 0; k < 2; k++) {
            if (!(D_800EDC00 & D_800C7F5C[p])) {
                D_800EEE48[p] = 0;
                i = D_800EEDF8[p].unk0 * 100 / D_800EE5B8[p].unkC;
                if (D_80084342 == 0) {
                    if (i < 80 || D_8008D610[0] < 1800) {
                        D_800EEE48[0] = 0;
                        D_800EEE48[1] = 1;
                    }
                } else {
                    j = D_800EEDF8[p ^ 1].unk0 * 100 / D_800EE5B8[p ^ 1].unkC;
                    if (!(i - j < D_800C7F74[D_800EE0C0[0]])) {
                        D_800EEE48[p] = 2;
                    }
                    if (j - i >= D_800C7F64[D_800EE0C0[0]] || i < D_800C7F6C[D_800EE0C0[0]]
                        || D_800EEDF8[p].unk1C >= 3) {
                        D_800EEE48[p] = 1;
                    }
                }
                func_800BAF20(p, n[p], D_800EEE48[p]);
            }
            p ^= 1;
        }
    }
    pad = gPadPressed;
    switch (D_80084342) {
    case 0:
    case 1:
        pad &= 0xFFFF;
        break;
    case 3:
        pad = 0;
        break;
    }
    if ((pad & 0x08000800) && D_80084342 != 0) {
        D_800EEE48[0] = -1;
        D_800EEE48[1] = -1;
        D_800F0518 = 0x80000007;
    }
    if (pad & 0x01000100) {
        D_800EDC00 ^= 4;
    }
    if (D_8008D610[1] >= 0 && --D_8008D610[1] == 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                if (D_800EDB90[i][j] == -1) {
                    D_800EDB90[i][j] = 6;
                }
            }
        }
    }
    if (D_80084342 == 0 && !(D_800EDC00 & 0x20000)) {
        i = D_8008D610[27] >> 16;
        func_8001E1E8(D_8009E39C[D_800EEDF0][i], &D_80092170[0], 0, 0);
        D_80092170[0].x = D_8009E33C[D_800EEDF0][i].a.x;
        D_80092170[0].y = D_8009E33C[D_800EEDF0][i].a.y;
        D_80092170[0].w = D_8009E33C[D_800EEDF0][i].a.w;
        D_80092170[0].h = D_8009E33C[D_800EEDF0][i].a.h;
        D_80092170[0].u += D_8009E33C[D_800EEDF0][i].a.u;
        D_80092170[0].v += D_8009E33C[D_800EEDF0][i].a.v;
        func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 1);
        func_8001E1E8(2, &D_80092170[0], 0, 0);
        D_80092170[0].x = D_8009E33C[D_800EEDF0][i].b.x;
        D_80092170[0].y = D_8009E33C[D_800EEDF0][i].b.y;
        D_80092170[0].w = D_8009E33C[D_800EEDF0][i].b.w;
        D_80092170[0].h = D_8009E33C[D_800EEDF0][i].b.h;
        D_80092170[0].u += D_8009E33C[D_800EEDF0][i].b.u;
        D_80092170[0].v += D_8009E33C[D_800EEDF0][i].b.v;
        func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 1);
        D_8008D610[27]++;
        if ((D_8008D610[27] & 0xFFFF) >= 150) {
            D_8008D610[27] = (D_8008D610[27] ^ 0x10000) & 0xF0000;
        }
        if (D_800EEDF0 == 1 && i == 0) {
            func_8001E1E8(0, &D_80092170[0], 1, 0);
            D_80092170[0].u = 0;
            D_80092170[0].x = -0x68;
            D_80092170[0].y = -0x20;
            D_80092170[0].w = 0x40;
            D_80092170[0].h = 0x18;
            D_80092170[0].v = 0x80;
            D_80092170[0].cy += 2;
            func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 2);
            D_80092170[0].attribute = 0x50000000;
            D_80092170[0].u = 0x40;
            D_80092170[0].x = -0x58;
            D_80092170[0].y = -0x18;
            D_80092170[0].w = 0x20;
            D_80092170[0].h = 8;
            D_80092170[0].v = 0x90;
            func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 2);
            func_8001E1E8(0, &D_80092170[0], 1, 1);
            D_80092170[0].x = -0x5E;
            D_80092170[0].y = -0x1C;
            D_80092170[0].w = 0x10;
            D_80092170[0].h = 0x10;
            D_80092170[0].u = 0xC0;
            D_80092170[0].v = 0x70;
            D_80092170[0].cy += 4;
            func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 1);
            D_80092170[0].x = -0x43;
            func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 1);
        }
    }
    if (D_800EDC00 & 4) {
        func_8001AF50(D_800972FC, 0x60000000, -0x5F, 0x25, 0xBE, 0x3E, 0x96, 0x32, 0);
        func_80035360(D_800931F8[D_800972FC], &D_8005AC58[D_800972FC], 2);
        func_8001E1E8(6, &D_80092170[0], 0, 0);
        {
            u16 x = D_8009C744_jp[D_800EDBF0].x;
            u16 y = D_8009C744_jp[D_800EDBF0].y;
            u16 w = D_8009C744_jp[D_800EDBF0].w;
            u16 h = D_8009C744_jp[D_800EDBF0].h;
            u8 u = D_8009C744_jp[D_800EDBF0].u;
            u8 v = D_8009C744_jp[D_800EDBF0].v;

            D_80092170[0].x = x;
            D_80092170[0].y = y;
            D_80092170[0].w = w;
            D_80092170[0].h = h;
            D_80092170[0].u = u;
            D_80092170[0].v = v;
        }
        func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 1);
    }
    if (D_800EDB90[0][1] > 0 && D_800EDB90[1][1] > 0) {
        for (i = 0; i < 2; i++) {
            D_800EDB68[i][0] = D_800EDB90[i][0];
            D_800EDB68[i][1] = D_800EDB90[i][1];
            if (D_800EEE48[i] == 2) {
                D_800EEDF8[i].unk1C++;
            } else {
                D_800EEDF8[i].unk1C = 0;
            }
        }
        D_8008D610[1] = -1;
        D_800F0518 = 0x80000004;
        D_800EEDF0++;
        if (D_800EEDF0 >= 2) {
            D_800EDC00 |= 0x20000;
        }
        if (D_80084342 == 1) {
            D_800EDC08[D_800EE0CC].a = D_8008D610[0];
            D_800EDC08[D_800EE0CC].b = D_800EEDF8[0].unk0;
            D_800EDC08[D_800EE0CC].c = D_800EEDF8[1].unk0;
            D_800EDC08[D_800EE0CC].d = D_800EDB68[0][0];
            D_800EDC08[D_800EE0CC].e = D_800EDB68[0][1];
            D_800EDC08[D_800EE0CC].f = D_8008D610[2];
            D_800EDC08[D_800EE0CC].g = D_800EE5B8[0].unk4;
            D_800EDC08[D_800EE0CC].h = D_800EE5B8[1].unk4;
            D_800EE0CC++;
            if (D_800EE0CC >= 100) {
                D_800EE0CC = 0;
            }
        }
    }
}
#else
/* US 0x800BA3B4 */
void func_800BA3B4(void) {
    s32 i;
    s32 p;
    s32 k;
    s32 j;
    s32 hp2;
    s32 n[2];
    s32 pad;
    s32 px;
    s32 py;

    if (D_800F0518 < 0) {
        D_800EDB90[0][0] = -1;
        D_800EDB90[0][1] = -1;
        D_800EDB90[1][0] = -1;
        D_800EDB90[1][1] = -1;
        D_800EE5B8[0].unk34 = -1;
        D_800EE5B8[1].unk34 = -1;
        D_800F0518 &= 0x7FFFFFFF;
        D_800EDB40 = 0;
        D_8008D610[26] = 30;
        D_8008D610[17] = 0;
        D_8008D610[27] = 0;
        D_8008D610[1] = D_8009E3AC[D_800EE0F0[0]] * 30;
        D_8008D610[15] = D_8008D610[2] + (D_8008D610[2] << 16);
    }
    n[1] = 0;
    n[0] = 0;
    if (D_800EDB90[0][0] != -1) {
        n[0] = 1;
    }
    if (D_800EDB90[1][0] != -1) {
        n[1] = 1;
    }
    if (D_800EDC00 & 0x20) {
        if (D_800EDB90[0][1] == -1) {
            j = (u16)gPadPressed;
            for (i = 0; i < 7; i++) {
                if (j == D_800C7EC0[D_80088690[4]][i]) {
                    D_800EDB90[0][n[0]] = D_800C7F40[i];
                    D_800EF890[0] = 1;
                }
            }
        }
        if (n[0] > 0 && gPadPressed == D_800C7EC0[D_80088694][7]) {
            if (D_800EDB90[0][1] == -1) {
                n[0]--;
            }
            D_800EDB90[0][n[0]] = -1;
            D_800EF890[0] = 4;
        }
    }
    if (D_800EDC00 & 0x40) {
        if (D_800EDB90[1][1] == -1) {
            for (i = 0; i < 7; i++) {
                if ((gPadPressed & 0xFFFF0000) == (D_800C7EC0[D_80088690[5]][i] << 16)) {
                    D_800EDB90[1][n[1]] = D_800C7F40[i];
                    D_800EF890[1] = 1;
                }
            }
        }
        if (n[1] > 0 && gPadPressed == (D_800C7EC0[D_80088695][7] << 16)) {
            if (D_800EDB90[1][1] == -1) {
                n[1]--;
            }
            D_800EDB90[1][n[1]] = -1;
            D_800EF890[1] = 4;
        }
    }
    if (--D_8008D610[26] < 0) {
        p = D_800EEDF8[0].unk0 < D_800EEDF8[1].unk0;
        for (k = 0; k < 2; k++) {
            if (!(D_800EDC00 & D_800C7F5C[p])) {
                D_800EEE48[p] = 0;
                i = D_800EEDF8[p].unk0 * 100 / D_800EE5B8[p].unkC;
                if (D_80084342 == 0) {
                    if (i < 80 || D_8008D610[0] < 1800) {
                        D_800EEE48[0] = 0;
                        D_800EEE48[1] = 1;
                    }
                } else {
                    hp2 = D_800EEDF8[p ^ 1].unk0 * 100 / D_800EE5B8[p ^ 1].unkC;
                    if (!(i - hp2 < D_800C7F74[D_800EE0C0[0]])) {
                        D_800EEE48[p] = 2;
                    }
                    if (hp2 - i >= D_800C7F64[D_800EE0C0[0]] || i < D_800C7F6C[D_800EE0C0[0]]
                        || D_800EEDF8[p].unk1C >= 3) {
                        D_800EEE48[p] = 1;
                    }
                }
                func_800BAF20(p, n[p], D_800EEE48[p]);
            }
            p ^= 1;
        }
    }
    pad = D_800F0570;
    if (pad & 0x08000800) {
        D_800EEE48[0] = -1;
        D_800EEE48[1] = -1;
        D_800F0518 = 0x80000007;
        D_8008D610[19] = 3;
        if (pad & 0x08000000) {
            D_8008D610[19] = 4;
        }
    }
    if (D_8008D610[1] >= 0 && --D_8008D610[1] == 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 2; j++) {
                if (D_800EDB90[i][j] == -1) {
                    D_800EDB90[i][j] = 6;
                }
            }
        }
    }
    if (D_80084342 == 0 && !(D_800EDC00 & 0x20000)) {
        i = D_8008D610[27] >> 16;
        func_8001E1E8(D_8009E39C[D_800EEDF0][i], &D_80092170[0], 0, 0);
        D_80092170[0].x = D_8009E33C[D_800EEDF0][i].a.x;
        D_80092170[0].y = D_8009E33C[D_800EEDF0][i].a.y;
        D_80092170[0].w = D_8009E33C[D_800EEDF0][i].a.w;
        D_80092170[0].h = D_8009E33C[D_800EEDF0][i].a.h;
        D_80092170[0].u += D_8009E33C[D_800EEDF0][i].a.u;
        D_80092170[0].v += D_8009E33C[D_800EEDF0][i].a.v;
        func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 1);
        func_8001E1E8(2, &D_80092170[0], 0, 0);
        D_80092170[0].x = D_8009E33C[D_800EEDF0][i].b.x;
        D_80092170[0].y = D_8009E33C[D_800EEDF0][i].b.y;
        D_80092170[0].w = D_8009E33C[D_800EEDF0][i].b.w;
        D_80092170[0].h = D_8009E33C[D_800EEDF0][i].b.h;
        D_80092170[0].u += D_8009E33C[D_800EEDF0][i].b.u;
        D_80092170[0].v += D_8009E33C[D_800EEDF0][i].b.v;
        func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 1);
        D_8008D610[27]++;
        if ((D_8008D610[27] & 0xFFFF) >= 150) {
            D_8008D610[27] = (D_8008D610[27] ^ 0x10000) & 0xF0000;
        }
        if (D_800EEDF0 == 1 && i == 0) {
            func_8001E1E8(0, &D_80092170[0], 1, 0);
            px = D_8009E33C[1][0].a.x;
            py = D_8009E33C[1][0].a.y;
            D_80092170[0].u = 0;
            D_80092170[0].w = 0x40;
            D_80092170[0].h = 0x18;
            D_80092170[0].v = 0x80;
            D_80092170[0].x = px + 0xC;
            D_80092170[0].y = py;
            D_80092170[0].cy += 2;
            func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 2);
            D_80092170[0].attribute = 0x50000000;
            D_80092170[0].u = 0x40;
            D_80092170[0].x = px + 0x1C;
            D_80092170[0].y = py + 8;
            D_80092170[0].w = 0x20;
            D_80092170[0].h = 8;
            D_80092170[0].v = 0x90;
            func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 2);
            func_8001E1E8(0, &D_80092170[0], 1, 1);
            D_80092170[0].x = px + 0x16;
            D_80092170[0].w = 0x10;
            D_80092170[0].h = 0x10;
            D_80092170[0].u = 0xC0;
            D_80092170[0].y = py + 4;
            D_80092170[0].v = 0x70;
            D_80092170[0].cy += 4;
            func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 1);
            D_80092170[0].x = px + 0x31;
            func_80035E30(&D_80092170[0], &D_8005AC58[D_800972FC], 1);
        }
    }
    if (D_800EDB90[0][1] > 0 && D_800EDB90[1][1] > 0) {
        for (i = 0; i < 2; i++) {
            D_800EDB68[i][0] = D_800EDB90[i][0];
            D_800EDB68[i][1] = D_800EDB90[i][1];
            if (D_800EEE48[i] == 2) {
                D_800EEDF8[i].unk1C++;
            } else {
                D_800EEDF8[i].unk1C = 0;
            }
        }
        D_8008D610[1] = -1;
        D_800F0518 = 0x80000004;
        D_800EEDF0++;
        if (D_800EEDF0 >= 2) {
            D_800EDC00 |= 0x20000;
        }
        if (D_80084342 == 1) {
            D_800EDC08[D_800EE0CC].a = D_8008D610[0];
            D_800EDC08[D_800EE0CC].b = D_800EEDF8[0].unk0;
            D_800EDC08[D_800EE0CC].c = D_800EEDF8[1].unk0;
            D_800EDC08[D_800EE0CC].d = D_800EDB68[0][0];
            D_800EDC08[D_800EE0CC].e = D_800EDB68[0][1];
            D_800EDC08[D_800EE0CC].f = D_8008D610[2];
            D_800EDC08[D_800EE0CC].g = D_800EE5B8[0].unk4;
            D_800EDC08[D_800EE0CC].h = D_800EE5B8[1].unk4;
            D_800EE0CC++;
            if (D_800EE0CC >= 100) {
                D_800EE0CC = 0;
            }
        }
    }
}
#endif
