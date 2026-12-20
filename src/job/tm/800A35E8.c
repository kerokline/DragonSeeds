#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
} State;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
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
    u8 *unk20;
    s32 unk24;
    s32 unk28;
} D_8008D800_t;

typedef struct {
    u8 unk0[0x28];
} Entry28;

typedef struct {
    u8 magic[4];
    char title[0x40];
    u8 pad44[0x1C];
    u8 clut[0x20];
    u8 icon[3][0x80];
    u8 rest[0xE00];
} SaveHeader;

typedef struct {
    u8 unk0[0x14];
} S20;

extern s32 gPadPressed;
extern s32 D_8008A93C;
extern State D_800A8B98[];
extern D_8008D770_t D_8008D770[];
extern D_8008D800_t D_8008D800;
extern s32 D_8005ACA8;
extern s32 D_800A8B30[];
extern s32 D_800A8B40[];
extern s32 D_800A8AE0[];
extern Entry28 D_80093250[][15];
extern char D_800863AC[][0x68];
extern SaveHeader D_80084350[];
extern char D_8008A858[][0x20];
extern u8 D_800A7E50[];
extern u8 D_800A7F3C[];
extern u8 D_800A7FFC[];
/* The save title and the debug formats stay in asm rodata: a C string would
   put them in this object, and the jump table after them needs 4 bytes of
   padding that one object cannot give at this address. */
extern char D_8009D93C[];
extern char D_8009D958[];
extern char D_8009D964[];
extern char D_8009D968[];
extern s16 D_800A823C[];
extern s32 D_8008A774;
extern struct { u8 pad[0x2A]; u16 unk2A; } D_80092170;
extern u8 D_80092194[];
extern S20 D_8005AC58[];
extern s16 D_800972FC;
extern s16 D_800A8640[][16];
extern s16 D_800A8680[][16];
extern s16 D_800A84C0[][16];
extern s16 D_800A8740[][16];
extern s16 D_800A89B4[][16];
extern s16 D_800A89F4[][16];
extern s16 D_800A8A34[][16];

s32 func_8001A624(void);
void func_80018218(D_8008D800_t arg0);
void Snd_PlaySe(s32);
s32 func_80049FE0(void *, void *, s32);
void func_80049DB0(char *, char *);
void func_80049C60(void *, s32);
void func_80049ED0(char *, char *);
void func_8004A140(char *, ...);
void func_8001AE4C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80035610(void *, S20 *, s32);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void *memcpy(void *dst, const void *src, u32 n);

/* US 0x800A35E8 (JOB/TM.X) */
s32 func_800A35E8(s32 arg0, s32 arg1) {
    /* REFACTOR(count): a local copy of the parameter. It halves the life
       of the index, so global allocation ranks it above the draw loop
       values. */
    s32 player = arg1;
    s32 ret;
    s32 flags;
    s32 other;
    s32 pad;
    s32 i;
    s32 j;
    s32 n;
    s32 v;
    s32 t;

    flags = 0;
    other = (player + 1) & 1;
    ret = 0;
    if (arg0 != 0) {
        pad = 0;
    } else if (player == 0) {
        pad = gPadPressed;
    } else {
        pad = D_8008A93C;
    }
    switch (D_800A8B98[player].unk8) {
    case 1:
        flags |= 1;
        if (func_8001A624() == -1) {
            D_8008D770[player].unk20 = 0;
            D_8008D800.unk0 = player;
            D_800A8B98[player].unk8++;
        }
        break;
    case 2:
        flags |= 1;
        func_80018218(D_8008D800);
        if (D_8008D770[player].unk20 != 0) {
            D_800A8B98[player].unk8++;
        }
        break;
    case 3:
        D_800A8B98[player].unk8++;
    case 4:
        func_80018218(D_8008D800);
        if (D_8005ACA8 == 0) {
            flags |= 1;
            if (D_8008D770[player].unk0 != 3 && D_8008D770[player].unk28 == 0) {
                D_800A8B98[player].unk10 = 1;
                if (D_800A8AE0[0] != 0) {
                    D_800A8B40[player] = 0;
                    D_800A8B98[player].unk0 = 0;
                    D_800A8B98[player].unk8++;
                } else if (D_8008D770[player].unk0 == 1 && D_8008D770[player].unk18 == 0) {
                    D_800A8B40[player] = 7;
                    D_800A8B98[player].unk0 = 0;
                    D_800A8B98[player].unk8 = 0;
                    D_800A8B98[player].unk18 = 2;
                    D_800A8B98[player].unk1C = 2;
                } else if (D_8008D770[player].unk0 == 2) {
                    D_800A8B40[player] = 7;
                    D_800A8B98[player].unk0 = 0;
                    D_800A8B98[player].unk8 = 0;
                    D_800A8B98[player].unk18 = 3;
                    D_800A8B98[player].unk1C = 3;
                } else if ((v = D_8008D770[player].unk4) == 4) {
                    D_800A8B40[player] = 7;
                    D_800A8B98[player].unk0 = 0;
                    D_800A8B98[player].unk8 = 0;
                    D_800A8B98[player].unk18 = v;
                    D_800A8B98[player].unk1C = v;
                } else {
                    i = 0;
                    for (j = 0; j < D_8008D770[player].unk18; j++) {
                        if (func_80049FE0(&D_80093250[player][j], D_800863AC[player], 0x11) == 0) {
                            i++;
                        }
                    }
                    if (i == 0) {
                        D_800A8B40[player] = 7;
                        D_800A8B98[player].unk0 = 0;
                        D_800A8B98[player].unk8 = 0;
                        D_800A8B98[player].unk18 = 5;
                        D_800A8B98[player].unk1C = 5;
                    } else {
                        D_800A8B40[player] = 0;
                        D_800A8B98[player].unk18 = 6;
                        D_800A8B98[player].unk0 = 0;
                        D_800A8B98[player].unk1C = 6;
                        if (D_800A8B98[player].unk18 == 6 && D_800A8B98[other].unk18 == 6) {
                            D_800A8AE0[0] = 1;
                            D_800A8B98[player].unk8++;
                        } else {
                            D_800A8B98[player].unk8 = 0;
                        }
                    }
                }
            }
        }
        break;
    case 5:
        D_800A8B98[player].unk8++;
    case 0:
    case 6:
        flags |= 1;
        if (D_800A8B98[other].unk0 == 0) {
            D_800A8B98[player].unk0 = 1;
            D_800A8B98[player].unk8++;
        }
        break;
    /* REFACTOR(count): the same body as case 1. Cross-jumping keeps one
       copy, but the flags references of both copies count in global
       allocation. */
    case 7:
        flags |= 1;
        if (func_8001A624() == -1) {
            D_8008D770[player].unk20 = 0;
            D_8008D800.unk0 = player;
            D_800A8B98[player].unk8++;
        }
        break;
    case 8:
        flags |= 1;
        func_80018218(D_8008D800);
        if (D_8008D770[player].unk20 != 0) {
            D_800A8B98[player].unk8++;
        }
        break;
    case 9: {
        s32 w;
        flags |= 1;
        func_80018218(D_8008D800);
        if (D_8008D770[player].unk0 != 3 && D_8008D770[player].unk28 == 0) {
            if (D_8008D770[player].unk0 == 1 && D_8008D770[player].unk18 == 0) {
                D_800A8B40[player] = 6;
                D_800A8B98[player].unk8 = 5;
                D_800A8B98[player].unk0 = 0;
                D_800A8B98[player].unk18 = 2;
                D_800A8B98[player].unk1C = 2;
            } else if (D_8008D770[player].unk0 == 2) {
                D_800A8B40[player] = 6;
                D_800A8B98[player].unk8 = 5;
                D_800A8B98[player].unk0 = 0;
                D_800A8B98[player].unk18 = 3;
                D_800A8B98[player].unk1C = 3;
            } else if ((w = D_8008D770[player].unk4) == 4) {
                D_800A8B40[player] = 6;
                D_800A8B98[player].unk0 = 0;
                D_800A8B98[player].unk8 = 5;
                D_800A8B98[player].unk18 = w;
                D_800A8B98[player].unk1C = w;
            } else {
                D_800A8B40[player] = 0;
                D_800A8B98[player].unk8++;
            }
        }
        break;
    }
    case 10: {
        u8 sum;
        u8 *p;
        D_800A8B40[player] = 0;
        D_80084350[player].magic[0] = 'S';
        D_80084350[player].magic[1] = 'C';
        D_80084350[player].magic[2] = 0x13;
        D_80084350[player].magic[3] = 1;
        memcpy(D_80084350[player].title, D_8009D93C, 27);
        func_80049DB0(D_80084350[player].title, D_8008A858[player]);
        func_80049C60(D_80084350[player].pad44, 0x1C);
        memcpy(D_80084350[player].clut, D_800A7E50, 0x20);
        memcpy(D_80084350[player].icon[0], D_800A7E50 + 0x2C, 0x80);
        memcpy(D_80084350[player].icon[1], D_800A7F3C, 0x80);
        memcpy(D_80084350[player].icon[2], D_800A7FFC, 0x80);
        D_8008D800.unk0 = player;
        func_80049ED0(D_8008D800.unk4, D_800863AC[player]);
        sum = 0;
        D_8008D800.unk28 = 0x1000;
        D_8008D800.unk20 = (u8 *)&D_80084350[player];
        D_8008D800.unk24 = 0;
        D_8008D770[player].unk1C = 2;
        D_8008D770[player].unk24 = 0;
        p = (u8 *)&D_80084350[player];
        for (j = 0; j < D_8008D800.unk28 - 1; j++) {
            sum += *p++;
        }
        *p = sum;
        func_8004A140(D_8009D958, sum, *p);
        func_8004A140(D_8009D964, D_8008D800.unk4);
        func_8004A140(D_8009D968, 0x1000);
        D_8008D770[player].unkC = 8;
        D_800A8B98[player].unk8++;
    }
    case 11:
        /* REFACTOR(count): two ORs, not one, add a flags reference and
           give flags its saved register. */
        flags |= 1;
        flags |= 4;
        func_80018218(D_8008D800);
        if (D_8008D770[player].unkC == 0) {
            if (D_8008D770[player].unk28 == 0) {
                D_800A8B98[player].unk8++;
            }
        } else if (D_8008D770[player].unkC != 8) {
            D_800A8B98[player].unk8 = 14;
        }
        break;
    case 12: {
        u8 sum;
        u8 *p;
        D_8008D800.unk0 = player;
        func_80049ED0(D_8008D800.unk4, D_800863AC[player]);
        sum = 0;
        D_8008D800.unk24 = 0x1000;
        D_8008D800.unk28 = 0x1000;
        D_8008D800.unk20 = (u8 *)&D_80084350[player];
        D_8008D770[player].unk1C = 2;
        D_8008D770[player].unk24 = 0;
        p = (u8 *)&D_80084350[player];
        for (j = 0; j < D_8008D800.unk28 - 1; j++) {
            sum += *p++;
        }
        *p = sum;
        func_8004A140(D_8009D958, sum, *p);
        func_8004A140(D_8009D964, D_8008D800.unk4);
        func_8004A140(D_8009D968, 0x1000);
        D_8008D770[player].unkC = 8;
        D_800A8B98[player].unk8++;
    }
    case 13:
        /* REFACTOR(count): two ORs, not one, add a flags reference and
           give flags its saved register. */
        flags |= 1;
        flags |= 4;
        func_80018218(D_8008D800);
        if (D_8008D770[player].unkC == 0) {
            if (D_8008D770[player].unk28 == 0) {
                D_800A8B98[player].unk8 = 100;
            }
        } else if (D_8008D770[player].unkC != 8) {
            D_800A8B98[player].unk8 = 14;
        }
        break;
    case 14:
        /* REFACTOR(count): two ORs, not one, add a flags reference and
           give flags its saved register. */
        flags |= 1;
        flags |= 8;
        D_800A8B40[player] = 4;
        D_800A8B98[player].unk0 = 0;
        if (pad & 0x50) {
            Snd_PlaySe(4);
            D_800A8B98[player].unk8 = 5;
        }
        break;
    default:
        /* REFACTOR(count): two ORs, not one, add a flags reference and
           give flags its saved register. */
        flags |= 1;
        flags |= 0x10;
        ret = 1;
        D_800A8B40[player] = 2;
        D_800A8B98[player].unk0 = 0;
        break;
    }
    if (D_8005ACA8 != 0) {
        flags = D_800A8B30[player];
    }
    if (flags & 1) {
        func_8001AE4C(1, 0, 0x280, 0, 0, D_800A823C[player * 4], D_800A823C[player * 4 + 1], 0x30, 0x40,
                      D_800A823C[player * 4 + 2], D_800A823C[player * 4 + 3], 0x3B0, 0x1E0);
        if (D_800A8B98[player].unk1C == 2 && D_800A8B98[player].unk8 < 10) {
            t = D_8008A774 + player * 8;
            i = t & 0xF;
            if (t & 8) {
                n = 0xF - i;
            } else {
                n = i;
            }
            D_80092170.unk2A += n;
        }
        func_80035610(D_80092194, &D_8005AC58[D_800972FC], 5);
        if (D_800A8B98[player].unk8 < 10) {
            switch (D_800A8B98[player].unk1C) {
            case 2:
                for (i = 0; i < 2; i++) {
                    for (j = 0; j < 16; j++) {
                        Text_DrawGlyph(D_800A8640[i][j], j * 8 + 0x10 + player * 160, i * 16 + 0xC0, 3);
                    }
                }
                break;
            case 0:
            case 1:
                for (i = 0; i < 2; i++) {
                    for (j = 0; j < 16; j++) {
                        Text_DrawGlyph(D_800A8680[i][j], j * 8 + 0x10 + player * 160, i * 16 + 0xC0, 3);
                    }
                }
                break;
            case 6:
                if (D_800A8B98[player].unk8 >= 5) {
                    for (i = 0; i < 2; i++) {
                        for (j = 0; j < 16; j++) {
                            Text_DrawGlyph(D_800A8680[i][j], j * 8 + 0x10 + player * 160, i * 16 + 0xC0, 3);
                        }
                    }
                } else {
                    for (i = 0; i < 2; i++) {
                        for (j = 0; j < 16; j++) {
                            Text_DrawGlyph(D_800A8740[i][j], j * 8 + 0x10 + player * 160, i * 16 + 0xC0, 3);
                        }
                    }
                }
                break;
            default:
                for (i = 0; i < 2; i++) {
                    for (j = 0; j < 16; j++) {
                        Text_DrawGlyph(D_800A84C0[i][j], j * 8 + 0x10 + player * 160, i * 16 + 0xC0, 3);
                    }
                }
                break;
            }
        }
    }
    if (flags & 4) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < 16; j++) {
                Text_DrawGlyph(D_800A89B4[i][j], j * 8 + 0x10 + player * 160, i * 16 + 0xC0, 3);
            }
        }
    }
    if (flags & 8) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < 16; j++) {
                Text_DrawGlyph(D_800A89F4[i][j], j * 8 + 0x10 + player * 160, i * 16 + 0xC0, 3);
            }
        }
    }
    if (flags & 0x10) {
        for (i = 0; i < 1; i++) {
            for (j = 0; j < 16; j++) {
                Text_DrawGlyph(D_800A8A34[i][j], j * 8 + 0x10 + player * 160, i * 16 + 0xC0, 3);
            }
        }
    }
    if (D_8005ACA8 == 0) {
        D_800A8B30[player] = flags;
    }
    return ret;
}
