#include "common.h"

/* JP (JP disc) draws rows of 13 glyphs 12 pixels wide. */
#ifdef VERSION_JP
#define ROW_LEN 13
#define ROW_GLYPH_W 12
#else
#define ROW_LEN 16
#define ROW_GLYPH_W 8
#endif

#ifdef VERSION_JP
/* JP (JP disc) has another layout of D_80084350 (as in JOB/TM.X JP
   0x800A3B4C): 0xD80 bytes for each element, 0x72 for each entry, and the
   fields after the name 0x10 bytes lower. The fields keep their US names.
   The entry count is a guess. */
typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2[0x16];
    /* 0x18 */ u8 unk28;
    /* 0x19 */ u8 unk29;
    /* 0x1A */ u8 unk2A[0x45];
    /* 0x5F */ u8 unk6F;
    /* 0x60 */ u8 unk70;
    /* 0x61 */ u8 unk71;
    /* 0x62 */ u8 unk72;
    /* 0x63 */ u8 unk73;
    /* 0x64 */ u8 unk74;
    /* 0x65 */ u8 unk75;
    /* 0x66 */ u8 unk76;
    /* 0x67 */ u8 unk77;
    /* 0x68 */ u8 unk78;
    /* 0x69 */ u8 unk79;
    /* 0x6A */ u8 unk7A;
    /* 0x6B */ u8 unk7B;
    /* 0x6C */ s16 unk7C;
    /* 0x6E */ s16 unk7E;
    /* 0x70 */ u8 unk80[2];
} Entry;

typedef struct {
    u8 unk0[0x310];
    Entry unk320[23];
    u8 unkD4E[0x32];
} D_80084350_t;
#else
typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2[0x26];
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 unk2A[0x45];
    /* 0x6F */ u8 unk6F;
    /* 0x70 */ u8 unk70;
    /* 0x71 */ u8 unk71;
    /* 0x72 */ u8 unk72;
    /* 0x73 */ u8 unk73;
    /* 0x74 */ u8 unk74;
    /* 0x75 */ u8 unk75;
    /* 0x76 */ u8 unk76;
    /* 0x77 */ u8 unk77;
    /* 0x78 */ u8 unk78;
    /* 0x79 */ u8 unk79;
    /* 0x7A */ u8 unk7A;
    /* 0x7B */ u8 unk7B;
    /* 0x7C */ s16 unk7C;
    /* 0x7E */ s16 unk7E;
    /* 0x80 */ u8 unk80[2];
} Entry;

typedef struct {
    u8 unk0[0x320];
    Entry unk320[25];
    u8 unkFD2[0x2E];
} D_80084350_t;
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Tbl;

typedef struct {
    s16 unk0;
    s16 unk2;
} D_8008A784_t;

typedef struct {
    s32 unk0;
    s32 unk4;
} Pair;

typedef struct {
    s32 unk0[6];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} D_800AB238_t;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 unk7;
    s16 unk8;
    s16 unkA;
} D_80084340_t;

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
    s32 unk2C;
    s32 unk30;
} D_8008A998_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} D_80093820_t;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Rect6;

typedef struct {
    u8 unk0[20];
} D_8008A7B0_t;

extern D_8008A784_t D_8008A784;
extern Pair D_800AB140;
extern s16 D_8008A756;
extern s8 D_800884C0;
extern D_80084350_t D_80084350[];
extern Tbl D_800A97E4[];
extern Tbl D_800A9CA0[];
extern u8 D_800AA664[][6];
extern D_800AB238_t D_800AB238[];
extern D_80084340_t D_80084340;
extern D_8008A998_t D_8008A998;
extern s32 D_8008A988;
extern D_80093820_t D_80093820[];
extern s32 D_8005ACA8;
extern s32 D_800AB198;
extern u8 D_80092248[];
extern s16 D_800972FC;
extern D_8008A7B0_t D_8008A7B0[];
extern D_8008A7B0_t D_8008A7D8[];
extern s16 D_800AAD98[][ROW_LEN];
extern Rect6 D_800AA748[];

void func_800A8634(s32 arg0);
s32 func_800A195C(s32 arg0, s32 arg1);
void func_80014A68(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_800A16EC(s32 arg0, s32 arg1);
void func_800A82BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_80035610(void *arg0, void *arg1, s32 arg2);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                   s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

#define E(p) D_80084350[p].unk320[D_800AB238[p].unk18]

/* US 0x800A0D88 (JOB/VM.X) */
void func_800A0D88(void) {
    s32 res[2];
    s32 i;
    s32 j;

    if (D_8008A784.unk2 != 0) {
        func_800A8634(0);
        func_800A8634(1);
        D_800AB140.unk4 = 0;
        D_8008A784.unk2 = 0;
    }
    switch (D_800AB140.unk4) {
    case 0:
        func_80014A68(0x10000, 0x20, 0x60000000, 0);
        D_800AB140.unk4++;
    case 1:
        if (D_8008A756 == 0) {
            D_800AB140.unk4++;
        }
        func_800A195C(1, 0);
        func_800A195C(1, 1);
        break;
    case 2:
        D_800AB140.unk4++;
    case 3:
        res[0] = func_800A195C(0, 0);
        res[1] = func_800A195C(0, 1);
        if (res[0] != 0 && res[1] != 0) {
            D_800AB140.unk4++;
        }
        break;
    case 4:
        func_80014A68(0x10001, 0x20, 0x60000000, 0);
        func_8001A840(1, 0, 0x10E, 0x1E);
        D_800AB140.unk4++;
    case 5:
        if (D_8008A756 == 0) {
            D_800884C0 = 1;
            D_800AB140.unk4++;
        }
        func_800A195C(1, 0);
        func_800A195C(1, 1);
        break;
    default:
        E(0).unk7C = E(0).unk1;
        E(0).unk7E = D_800AA664[E(0).unk29][E(0).unk28];
        E(0).unk70 = D_800A97E4[E(0).unk6F].unk2;
        E(0).unk72 = D_800A97E4[E(0).unk6F].unk4;
        E(0).unk74 = D_800A97E4[E(0).unk6F].unkA;
        E(0).unk76 = D_800A9CA0[E(0).unk75].unk2;
        E(0).unk78 = D_800A9CA0[E(0).unk75].unk4;
        E(0).unk7A = D_800A9CA0[E(0).unk75].unkA;
        E(1).unk7C = E(1).unk1;
        E(1).unk7E = D_800AA664[E(1).unk29][E(1).unk28];
        E(1).unk70 = D_800A97E4[E(1).unk6F].unk2;
        E(1).unk72 = D_800A97E4[E(1).unk6F].unk4;
        E(1).unk74 = D_800A97E4[E(1).unk6F].unkA;
        E(1).unk76 = D_800A9CA0[E(1).unk75].unk2;
        E(1).unk78 = D_800A9CA0[E(1).unk75].unk4;
        E(1).unk7A = D_800A9CA0[E(1).unk75].unkA;
        func_800A16EC(0, D_800AB238[0].unk18);
        func_800A16EC(1, D_800AB238[1].unk18);
        D_80084340.unk0 = 1;
        D_80084340.unk2 = 2;
        D_80084340.unk6 = 2;
        D_80084340.unk4 = 0;
        D_8008A998.unk0 = 0x10003;
        D_8008A998.unk4 = 0;
        D_8008A998.unk14 = 0;
        D_8008A998.unk8 = 4;
        D_8008A998.unkC = 4;
        D_8008A998.unk18 = 0;
        D_8008A998.unk20 = 0;
        D_8008A998.unk1C = 0;
        D_8008A998.unk24 = 0;
        D_8008A998.unk28 = 0;
        D_8008A998.unk2C = 0;
        D_8008A998.unk30 = 0;
        D_8008A988 = 0x10003;
        D_80084340.unk8 = D_800AB238[0].unk18;
        D_80084340.unkA = D_800AB238[1].unk18;
        D_80093820[0].unk0 = D_800AB238[0].unk20;
        D_80093820[0].unk4 = D_800AB238[0].unk24;
        D_80093820[0].unk8 = D_800AB238[0].unk18;
        D_80093820[1].unk0 = D_800AB238[1].unk20;
        D_80093820[1].unk4 = D_800AB238[1].unk24;
        D_80093820[1].unk8 = D_800AB238[1].unk18;
        *(s32 *)&D_8008A784 = 0x10003;
        break;
    }
#ifdef VERSION_JP
    D_800AB198++;
#else
    if (D_8005ACA8 == 0) {
        D_800AB198++;
    }
#endif
    if (D_800AB198 >= 14) {
        D_800AB198 = 0;
    }
    func_800A82BC(1, 0x20, 0x10, 1);
    func_8001AE4C(6, 0, 0x340, 0, 0x50000000, 0x20, 0x10, 0x50, 0x38, 0, 0x38, 0x3A0, 0x1E0);
    func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (i = 0; i < 2; i++) {
        for (j = 0; j < ROW_LEN; j++) {
            Text_DrawGlyph(D_800AAD98[i][j], j * ROW_GLYPH_W + 0x78, i * 16 + 0x28, 3);
        }
    }
    for (i = 0; i < 2; i++) {
        Text_DrawGlyph(i + 0x22, i * 0xA0 + 0x40, 0x50, 3);
        Text_DrawGlyph(0x3A, i * 0xA0 + 0x50, 0x50, 3);
    }
    i = 6;
    func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800AA748[i].unk0, D_800AA748[i].unk2, D_800AA748[i].unk4,
                  D_800AA748[i].unk6, D_800AA748[i].unk8, D_800AA748[i].unkA, 0x3B0, 0x1E4);
    func_80035610(D_80092248, &D_8008A7B0[D_800972FC], 0);
    func_8001AE4C(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
    func_80035610(D_80092248 + 0x6C, &D_8008A7D8[D_800972FC], 1);
}
