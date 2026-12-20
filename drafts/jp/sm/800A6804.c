/* JP 0x800A4CF4 (US 0x800A6804, Records_Run): 1 difference (round 8, lane jp). At JP 0x800A54B8 retail adds 0xD64 to the gSave + j * 5 giv before the inner grid loop; ours puts gSave + 0xD64 in the giv start. All other rows match. See drafts/notes/r8-jp.md. */
#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_800168F4(char *name, s32 dst);
void func_80016AE0(s32 src, s32 dst, s32 arg2);
void func_8001AC08(s32, s32, s32, s32, s32);
void func_80046C6C(s32);
void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void Snd_PlaySe(s32 arg0);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_8001B324(s32 *arg0, s32 *arg1);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80019540(s32 arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4);
s32 func_800340D0(s32 arg0);
/* Functions in this overlay. */
void func_800BF5CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* A champion entry (docs/town.md). The field names are the US offsets.
 * JP has a 6-glyph name and no 12-byte block after it. */
typedef struct {
#ifdef VERSION_JP
    /* 0x00 */ s16 unk0[6];
#else
    /* 0x00 */ s16 unk0[10];
    /* 0x14 */ u8 unk14[0xC];
#endif
    /* 0x20 */ s16 unk20;
    /* 0x22 */ s16 unk22;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ u8 unk30[4];
    /* 0x34 */ u8 unk34;
    /* 0x35 */ u8 unk35[3];
} Rec38;

typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0xB24];
#else
    /* 0x000 */ u8 unk0[0xC54];
#endif
    /* 0xC54 */ Rec38 unkC54[16];
    /* 0xFD4 */ u8 unkFD4[15];
} Unk84350;

/* The title rows: glyphs in a row and the step between glyphs. */
#ifdef VERSION_JP
#define RR_TITLE_LEN 9
#define RR_TITLE_W 12
#define RR_PAGE_X 0x3C
#else
#define RR_TITLE_LEN 12
#define RR_TITLE_W 8
#define RR_PAGE_X 0x60
#endif

typedef struct {
    /* 0x00 */ u8 unk0[6];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 unk8[4];
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 unkF;
} Unk10;

extern s16 D_8008A77A;
extern char D_8009D978[];
extern s32 D_8010D230[];
extern s32 D_8010D1F8[];
extern s32 D_8010D1FC;
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s32 D_8008A774;
extern Unk84350 gSave;
extern Unk24 D_80092170[];
extern Unk24 D_80092290[];
extern Unk10 D_800931F8[];
extern s16 D_800E4DC8[][RR_TITLE_LEN];
#ifdef VERSION_JP
extern s16 D_800DFA00[][8];
/* JP-only: the four glyphs of the date label, and one glyph of the level. */
extern s16 D_800E0318_jp[];
extern s16 D_800E4680_jp;
#else
extern s16 D_800DFA00[][12];
extern s16 D_800E4780[][6];
#endif
extern u8 D_800E4B44[][4];
extern s16 D_800E4CD8[][9];
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];
extern u8 D_8008A7D8[][20];
extern s32 D_8008A778;

/* US 0x800A6804 */
void Records_Run(void) {
    s32 buf[8];
    s32 n;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 m;
    s32 idx;
    s32 k;
    s32 l;
    s32 t;
    s32 u;
    s32 v;
    s32 w;
    u8 *base;

    if (D_8008A77A != 0) {
        func_800168F4(D_8009D978, 0x80160000);
        /* REFACTOR(count): 0xF0 in a local. fold() cannot then join it with
           the loop index, and loop.c reduces i * 5 + 0xF0 as one giv. */
        k = 0xF0;
        i = 0;
        base = (u8 *)0x80160000;
        for (; i < 3; i++) {
            for (l = 0; l < 5; l++) {
                n = ((s32 *)(base + 4) + l)[i * 5];
                func_80016AE0(n + (s32)base, 0x80120000, 0);
                func_8001AC08(0x80120000, i * 32 + 0x1C0, l * 0x30 + 0x100, 0x1C0, l + (i * 5 + k));
                func_80046C6C(0);
            }
        }
        base = (u8 *)0x80160000;
        n = ((s32 *)(base + 4))[15];
        func_80016AE0(n + (s32)base, 0x80120000, 0);
        func_8001AC08(0x80120000, 0x240, 0x100, 0x1C0, 0xFF);
        func_80046C6C(0);
        func_8001AE4C(8, 1, 0x280, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F1);
        func_8001AE4C(9, 1, 0x300, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F1);
        D_8010D230[8] = 0;
        for (n = 0; n < 16; n++) {
            if (gSave.unkC54[n].unk34 != 0) {
                D_8010D230[8]++;
            }
        }
        D_8010D230[0] = 0;
        D_8010D230[1] = 0;
        D_8010D1FC = 0;
        D_8008A77A = 0;
    }
    switch ((u32)D_8010D1F8[1]) {
    case 0:
        D_8010D230[2] = 0x18;
        D_8010D230[3] = 0x18;
        D_8010D1F8[1]++;
    case 1:
        if (gPadRepeat & 0x2000) {
            Snd_PlaySe(0);
            if (D_8010D230[6] == 4 && D_8010D230[8] > 0) {
                D_8010D1F8[1]++;
            } else if (++D_8010D230[6] >= 5) {
                D_8010D230[6] = 0;
            }
        } else if (gPadRepeat & 0x8000) {
            Snd_PlaySe(0);
            if (--D_8010D230[6] < 0) {
                D_8010D230[6] = 4;
            }
        }
        if (gPadRepeat & 0x4000) {
            Snd_PlaySe(0);
            if (++D_8010D230[7] >= 3) {
                D_8010D230[7] = 0;
            }
        } else if (gPadRepeat & 0x1000) {
            Snd_PlaySe(0);
            if (--D_8010D230[7] < 0) {
                D_8010D230[7] = 2;
            }
        }
        break;
    case 2:
        D_8010D230[4] = 0x400;
        D_8010D230[5] = 0;
        D_8010D1F8[1]++;
    case 3:
        D_8010D230[4] = (D_8010D230[4] - 0x80) & 0xFFF;
        D_8010D230[5] += 0x80;
        D_8010D230[2] = ((func_800340D0(D_8010D230[4]) * 0xA0) >> 12) - 0x88;
        if (D_8010D230[5] >= 0x800) {
            D_8010D1F8[1]++;
        }
        break;
    case 4:
        D_8010D230[2] = -0x128;
        D_8010D230[3] = 0x18;
        D_8010D1F8[1]++;
    case 5:
        func_80019540(8, gPadRepeat, D_8010D230[8], &D_8010D230[0], &D_8010D230[1]);
        if (gPadPressed & 0x8000) {
            D_8010D1F8[1]++;
        }
        break;
    case 6:
        D_8010D230[4] = 0xC00;
        D_8010D230[5] = 0;
        D_8010D1F8[1]++;
    case 7:
        D_8010D230[4] = (D_8010D230[4] - 0x80) & 0xFFF;
        D_8010D230[5] += 0x80;
        D_8010D230[2] = ((func_800340D0(D_8010D230[4]) * 0xA0) >> 12) - 0x88;
        if (D_8010D230[5] >= 0x800) {
            D_8010D1F8[1]++;
        }
        break;
    default:
        D_8010D1F8[1] = 0;
        break;
    }
    x = D_8010D230[2];
    y = D_8010D230[3];
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    n = D_8008A774 & 8;
    if (D_8010D230[8] > 0 && n == 0) {
        func_8001AE4C(3, 0, 0x300, 0x100, 0, x + 0x138, 0x74, 8, 8, 0xD8, 0x80, 0x380, 0x1E4);
        func_80035610(&D_80092170[3], D_8005AC58[D_800972FC], 4);
        func_8001AE4C(3, 0, 0x300, 0x100, 0, x + 0x118, 0x74, 8, 8, 0xD8, 0x88, 0x380, 0x1E4);
        func_80035610(&D_80092170[3], D_8005AC58[D_800972FC], 4);
    }
    if (x >= -0x127) {
        for (n = 0; n < RR_TITLE_LEN; n++) {
            Text_DrawGlyph(D_800E4DC8[D_8010D230[7] + 1][n], x + n * RR_TITLE_W, y + 0xB0, 3);
        }
        Text_DrawGlyph(D_8010D230[6] + 0x2B, x + RR_PAGE_X, y + 0xB0, 3);
        /* REFACTOR(count): the assignments to t stop fold() from adding the
           constant to y and x first. */
        j = y + (t = D_8010D230[7] * 0x38 + 8);
        n = x + (t = D_8010D230[6] * 0x38 + 0x20);
#ifdef VERSION_JP
        func_8001AE4C(1, 0, 0x380, 0x188, 0, n, j, 0x20, 0x20, 0, 0x88, 0x380, 0x1EC);
#else
        func_8001AE4C(1, 0, 0x3B0, 0x188, 0, n, j, 0x20, 0x20, 0xC0, 0, 0x380, 0x1EC);
#endif
        func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 4);
        /* REFACTOR(count): as in the setup loop. */
        k = 0xF0;
        for (j = 0; j < 3; j++) {
            for (n = 0; n < 5; n++) {
#ifdef VERSION_JP
                /* REFACTOR(count): the cast and the integer sum in t keep
                   &gSave + j * 5 as one giv, and the 0xD64 out of the load. */
                if (*(u8 *)(t = (s32)((Unk84350 *)((u8 *)&gSave + j * 5))->unkFD4 + n) != 0) {
#else
                if (gSave.unkFD4[n + j * 5] != 0) {
#endif
                    i = j & 1;
                    func_8001AE4C(3, 1, j * 32 + 0x1C0, 0x100, 0x1000000, x + n * 0x38, y + j * 0x38, 0x30, 0x30,
                                  i << 6, n * 0x30, 0x1C0, n + (j * 5 + k));
                    func_80035610(&D_80092170[3], D_8008A7D8[D_800972FC], 1);
                }
            }
        }
    }
    if (x < 0x19) {
        func_8001AE4C(3, 1, 0x240, 0x100, 0x1000000, x + 0x140, y + 0x20, 0x70, 0x70, 0, 0, 0x1C0, 0xFF);
        func_80035610(&D_80092170[3], D_8008A7D8[D_800972FC], 1);
        for (n = 0; n < RR_TITLE_LEN; n++) {
            Text_DrawGlyph(D_800E4DC8[4][n], x + n * RR_TITLE_W + 0x140, y + 0x18, 3);
        }
#ifdef VERSION_JP
        m = 8;
        if (D_8010D230[8] - D_8010D230[1] < 9) {
            m = D_8010D230[8] - D_8010D230[1];
        }
        for (j = D_8010D230[1]; j < D_8010D230[1] + m; j++) {
            for (n = 0; n < 6; n++) {
                Text_DrawGlyph(gSave.unkC54[j].unk0[n], n * 16 + x + 0x1D0, y + 8 + j * 16 - D_8010D230[1] * 16, 3);
            }
        }
        func_8001AF50(1, 0x50000000, x + 0x130, y - 0x78, 0x60, 0x10, 0x96, 0x32, 0);
        j = D_8008A774 * 8 & 0xFF;
        n = 1;
        if (j & 0x80) {
            i = 0x11F - j;
        } else {
            i = j + 0x20;
        }
        D_800931F8[n].unk6 = y + (u = D_8010D230[0] * 16 - 0x70);
        D_800931F8[n].unkC = i;
        D_800931F8[n].unkD = i;
        D_800931F8[n].unkE = i;
        func_80035360(&D_800931F8[1], D_8005AC58[D_800972FC], 4);
        idx = D_8010D230[0] + D_8010D230[1];
        for (n = 0; n < 3; n++) {
            Text_DrawGlyph(D_800E0318_jp[n], n * 32 + x + 0x1A8, y + 0x98, 3);
        }
        func_8001AE4C(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
        n = gSave.unkC54[idx].unk24;
        func_8001B324(&n, buf);
        for (n = 0; n < 4; n++) {
            D_80092170[0].unk6 = y + 0x20;
            D_80092170[0].unk4 = n * 8 + x + 0xE8;
            D_80092170[0].unkE = D_800E4B44[buf[n + 4]][0];
            D_80092170[0].unkF = D_800E4B44[buf[n + 4]][2];
            func_80035610(&D_80092170[0], D_8005AC58[D_800972FC], 3);
        }
        n = gSave.unkC54[idx].unk28;
        func_800BF5CC(n, x + 0x1B8, y + 0x98, 2);
        n = gSave.unkC54[idx].unk2C;
        func_800BF5CC(n, x + 0x1D8, y + 0x98, 2);
        j = gSave.unkC54[idx].unk22;
        if (j >= 10) {
            j -= 10;
        }
        j *= 3;
        for (n = 0; n < 8; n++) {
            Text_DrawGlyph(D_800DFA00[j][n], n * 16 + x + 0x188, y + 0xA8, 3);
        }
        for (n = 0; n < 6; n++) {
            Text_DrawGlyph(gSave.unkC54[idx].unk0[n], n * 16 + x + 0x188, y + 0xB8, 3);
        }
        n = gSave.unkC54[idx].unk20;
        func_800BF5CC(n, x + 0x1F8, y + 0xB8, 2);
        Text_DrawGlyph(D_800E4680_jp, x + 0x208, y + 0xB8, 3);
#else
        m = 8;
        if (D_8010D230[8] - D_8010D230[1] < 9) {
            m = D_8010D230[8] - D_8010D230[1];
        }
        for (j = D_8010D230[1]; j < D_8010D230[1] + m; j++) {
            for (n = 0; n < 10; n++) {
                Text_DrawGlyph(gSave.unkC54[j].unk0[n], n * 8 + x + 0x1D0, y + 8 + j * 16 - D_8010D230[1] * 16, 3);
            }
        }
        func_8001AF50(1, 0x50000000, x + 0x12C, y - 0x78, 0x58, 0x10, 0x96, 0x32, 0);
        j = D_8008A774 * 8 & 0xFF;
        n = 1;
        if (j & 0x80) {
            i = 0x11F - j;
        } else {
            i = j + 0x20;
        }
        /* REFACTOR(count): the assignment to u stops fold() from making y - 0x70. */
        D_800931F8[n].unk6 = y + (u = D_8010D230[0] * 16 - 0x70);
        D_800931F8[n].unkC = i;
        D_800931F8[n].unkD = i;
        D_800931F8[n].unkE = i;
        func_80035360(&D_800931F8[1], D_8005AC58[D_800972FC], 4);
        idx = D_8010D230[0] + D_8010D230[1];
        n = gSave.unkC54[idx].unk24;
        func_8001B324(&n, buf);
        for (n = 0; n < 4; n++) {
            D_80092170[0].unk6 = y + 0x20;
            D_80092170[0].unk4 = n * 8 + x + 0x158;
            D_80092170[0].unkE = D_800E4B44[buf[n + 4]][0];
            D_80092170[0].unkF = D_800E4B44[buf[n + 4]][2];
            func_80035610(&D_80092170[0], D_8005AC58[D_800972FC], 3);
        }
        n = gSave.unkC54[idx].unk28 - 1;
        /* REFACTOR(count): the assignment to v keeps 0x48 in the giv and 0x140
           outside it. */
        for (j = 0; j < 9; j++) {
            Text_DrawGlyph(D_800E4CD8[n][j], x + (v = j * 8 + 0x48) + 0x140, y + 0x99, 3);
        }
        n = gSave.unkC54[idx].unk2C;
        func_800BF5CC(n, x + 0x1D8, y + 0x98, 2);
        Text_DrawGlyph(0x5AF, x + 0x1E8, y + 0x97, 3);
        j = gSave.unkC54[idx].unk22;
        if (j >= 10) {
            j -= 10;
        }
        j *= 3;
        for (n = 0; n < 12; n++) {
            Text_DrawGlyph(D_800DFA00[j][n], n * 8 + x + 0x188, y + 0xA8, 3);
        }
        for (n = 0; n < 10; n++) {
            Text_DrawGlyph(gSave.unkC54[idx].unk0[n], n * 8 + x + 0x188, y + 0xB8, 3);
        }
        n = gSave.unkC54[idx].unk20;
        if (n < 100) {
            func_800BF5CC(n, x + 0x210, y + 0xB8, 3);
        } else {
            Text_DrawGlyph(0x470, x + 0x218, y + 0xB8, 3);
        }
        /* REFACTOR(count): the assignment to w stops loop.c from moving x + 0x1F8. */
        for (n = 0; n < 6; n++) {
            Text_DrawGlyph(D_800E4780[1][n], x + (w = n * 8 + 0x1F8), y + 0xB8, 3);
        }
#endif
    }
    for (n = 0; n < 2; n++) {
        func_80035610(&D_80092290[n], D_8008A7D8[D_800972FC], 1);
    }
    if (gPadPressed & SM_PAD_BACK) {
        Snd_PlaySe(4);
        D_8008A778 = 0x10002;
    }
}
