#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80018BBC(s32 arg0);
void func_800189FC(s32 arg0, s32 arg1);
void func_800187F4(s32 arg0);
void func_8001AF50(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                   s32 arg12);
void func_800168F4(char *name, s32 dst);
void func_8001ACC4(s32 arg0);
void func_8001AD7C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void func_800139F8(void);
void func_8001B06C(s32 arg0, s32 arg1, s32 arg2);
void func_8001B034(void);
void func_8004A140(char *fmt, ...);
void func_800199AC(s32 arg0, s32 arg1, s32 arg2);
void func_80019F28(void);
void func_80019B74(s32 arg0, s32 arg1, s32 arg2);
void func_8001AFEC(s32 arg0, s32 arg1);
void func_8001A7B8(s32 arg0);
void func_8001AA94(void *arg0, s16 x0, s16 y0, s16 x1, s16 y1);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8001A840(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void func_80019E44(s32 arg0, s32 arg1);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void func_8001B324(s32 *arg0, s32 *arg1);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
void func_80035360(void *arg0, void *arg1, s32 arg2);
/* Functions in this overlay. */
void Dragon_ApplyGrowth(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6);
void func_800A1E58(s32 arg0, s32 arg1, s32 arg2);
void func_800A24F4(s32 arg0, s32 arg1, s32 arg2);
void func_800A18AC(s32 arg0, s32 arg1, s32 arg2);
void func_800BF5CC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void TownMap_Enter(s32 place);

/* The save block, with the US offsets (docs/town.md). JP has shorter name
 * fields. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x218];
#else
    /* 0x000 */ u8 unk0[0x228];
#endif
    /* 0x228 */ s32 unk228;
    /* 0x22C */ s32 unk22C;
    /* 0x230 */ s32 unk230;
    /* 0x234 */ s32 unk234;
    /* 0x238 */ u8 unk238[0xE8];
    /* 0x320 */ u8 unk320;
    /* 0x321 */ u8 unk321;
    /* 0x322 */ u8 unk322;
    /* 0x323 */ u8 unk323;
#ifdef VERSION_JP
    /* 0x324 */ u8 unk324[0x14];
#else
    /* 0x324 */ u8 unk324[0x24];
#endif
    /* 0x348 */ u8 unk348;
    /* 0x349 */ u8 unk349;
    /* 0x34A */ u8 unk34A[0x45];
    /* 0x38F */ u8 unk38F;
    /* 0x390 */ u8 unk390[5];
    /* 0x395 */ u8 unk395;
} Unk84350;

typedef struct {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
} Unk91DF8;

/* The tag word of a PsyQ primitive (libgpu.h P_TAG). */
typedef struct {
    u32 addr : 24;
    u32 len : 8;
} PTag;

/* A 12-byte draw primitive. */
typedef struct {
    /* 0x0 */ PTag tag;
    /* 0x4 */ u32 code[2];
} Prim0C;

/* A 20-byte buffer record: word 1 is the ordering table. */
typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ PTag *ot;
    /* 0x08 */ u8 unk8[12];
} Buf14;

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ u8 unk4[8];
    /* 0xC */ u8 unkC;
    /* 0xD */ u8 unkD;
    /* 0xE */ u8 unkE;
    /* 0xF */ u8 unkF;
} Unk10;

/* The button that shows the next panel: US 0x20, JP 0x10. */
#ifdef VERSION_JP
#define TM_PAD_PANEL 0x10
#else
#define TM_PAD_PANEL 0x20
#endif

/* The VRAM y and the texture v of the place markers. */
#ifdef VERSION_JP
#define TM_MARK_Y 0x1A8
#define TM_MARK_V 0xA8
#else
#define TM_MARK_Y 0x170
#define TM_MARK_V 0x70
#endif

#define setaddr(p, _addr) (((PTag *)(p))->addr = (u32)(_addr))
#define getaddr(p) (u32)(((PTag *)(p))->addr)
#define addPrim(ot, p) setaddr(p, getaddr(ot)), setaddr(ot, p)

extern s16 D_8008A77A;
extern s16 D_8008A756;
extern s32 gTownMapStep;
extern s32 D_8010D228;
extern s32 D_8010D230[];
extern s32 D_8010D1F8[];
extern s32 D_8010D250;
extern s32 D_8010D288[];
extern s32 D_8010D150;
extern s32 D_8010D190[];
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s32 gPadHeld;
extern u8 D_80084670;
extern s32 D_800863A0;
extern s32 D_80084578;
extern s32 D_8008457C;
extern s32 D_80084584;
extern Unk84350 gSave;
extern s16 D_80092028[];
extern Unk91DF8 D_80091DF8;
extern Prim0C D_8010D0C0[];
extern Prim0C D_8010D0E0[];
extern Buf14 D_8005AC80[];
extern Buf14 D_8008A7B0[];
extern char D_8009D8A4[];
extern char D_8009D8B0[];
extern s32 D_800E4C6C[][3];
extern u8 D_800E4694[][6];
extern s32 D_800E4BEC[][2];
extern s32 D_800E4C2C[][2];
extern s16 D_800E4BCC[][2];
extern s16 D_800E4B6C[][6];
extern s32 D_800E4AE4[][4];
extern u8 D_800E4B44[][4];
extern s16 D_800E4CD8[][9];
#ifdef VERSION_JP
/* JP-only: the four glyphs of the date label. */
extern s16 D_800E0318_jp[];
#endif
extern Unk24 D_80092170[];
extern Unk24 D_80092290[];
extern Unk10 D_800931F8[];
extern u8 D_80093208[];
extern s16 D_800972FC;
extern u8 D_8005AC58[][20];
extern u8 D_8008A7D8[][20];

/* US 0x800A0040 */
void TownMap_Run(void) {
    s32 buf[8];
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    Unk91DF8 *rec;

    if (D_8008A77A != 0) {
        func_80018BBC(7);
        func_800189FC(1, 2);
        func_800187F4(2);
        for (i = 0; i < 15; i++) {
            D_8010D230[i] = 0;
        }
        D_8010D228 = 0;
        func_8001AF50(0, 0x60000000, -0xA0, 0x44, 0x140, 0x34, 0x96, 0x32, 0);
#ifdef VERSION_JP
        func_8001AF50(1, 0x60000000, -0xC, -0x6C, 0x98, 0x18, 0x96, 0x32, 0);
#else
        func_8001AF50(1, 0x60000000, -0x34, -0x6C, 0xC0, 0x18, 0x96, 0x32, 0);
#endif
        func_8001AF50(2, 0x60000000, -0xA0, -0x78, 0x140, 0xF0, 0x96, 0x32, 0);
        func_8001AF50(3, 0x60000000, -0xC, -0x54, 0x98, 0x98, 0x96, 0x32, 0);
        func_8001AE4C(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
        func_8001AE4C(1, 0, 0x2C0, 0x100, 0, 0x10, 0x30, 0x20, 0x20, 0, 0, 0x2C0, 0x120);
        func_8001AE4C(6, 1, 0x240, 0x100, 0x1000000, 0x90, 0x10, 0x80, 0x20, 0, 0, 0x2C0, 0x1F2);
        func_8001AE4C(7, 1, 0x1C0, 0x100, 0x1000000, 0x90, 0x10, 0xB0, 0xE0, 0, 0, 0x2C0, 0x1F2);
        func_8001AE4C(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        func_8001AE4C(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        D_8010D250 = D_8010D1F8[0];
        func_800168F4(D_8009D8A4, 0x80160000);
        func_8001ACC4(0);
        if (D_80084670 != 0) {
            for (i = 0; i < 9; i++) {
                func_8001AD7C(i + 2, D_800E4C6C[i][0] + D_800E4C6C[i][1],
                              D_800E4C6C[i][2] + 0x100, i * 16 + 0x2C0, 0x1F2);
            }
            if (gSave.unk320 != 0) {
                if (gSave.unk323 != 0) {
                    func_800139F8();
                    i = gSave.unk321;
                    func_8001B06C(0, i, D_800E4694[gSave.unk349][gSave.unk348]);
                    func_8001B034();
                    i = gSave.unk38F;
                    if (gSave.unk38F >= 100) {
                        i = 0;
                    }
                    j = gSave.unk395;
                    if (gSave.unk395 >= 78) {
                        j = 0;
                    }
                    func_8004A140(D_8009D8B0, i, j);
                    func_800199AC(0, i, j);
                    func_80019F28();
                    i = 0;
                    j = 0;
                    if (gSave.unk38F >= 100) {
                        i = 1;
                    }
                    if (gSave.unk395 >= 78) {
                        j = 1;
                    }
                    func_80019B74(0, i, j);
                    func_8001AFEC(0, 0);
                } else {
                    func_8001AD7C(1, 0x240, 0x180, 0x3B0, 0x1EE);
                }
            }
        }
        D_80092028[0] = -0x20;
        D_80092028[1] = 0x850;
        D_80092028[2] = 0x800;
        rec = &D_80091DF8;
        rec->unk18 = -0x4B0;
        rec->unk1C = 0x240;
        rec->unk20 = 0x2800;
        if (gSave.unk321 == 8 || gSave.unk321 == 18) {
            j = D_800E4694[gSave.unk349][gSave.unk348];
            switch (j) {
            case 1:
            case 2:
            case 9:
            case 10:
                rec->unk1C = 0x340;
                break;
            }
        }
        func_8001A7B8(0);
        func_8001AE4C(7, 1, 0x1C0, 0x100, 0x1000000, 0x10, 0x30, 0x50, 0x70, 0, 0, 0x2C0, 0x1F2);
        func_8001AA94(D_8010D0C0, 8, 0x38, 0x60, 0xA8);
        func_8001AA94(D_8010D0E0, 0, 0, 0x140, 0xF0);
        Dragon_ApplyGrowth(0, 0, 0, 0, 0, 0, 0);
        if (gSave.unk234 == 6) {
            if (gSave.unk228 == 201 && gSave.unk22C == 1 && gSave.unk230 == 1 &&
                D_800863A0 != 0) {
                D_8010D1F8[0] = 7;
            } else {
                D_8010D1F8[0] = 0;
            }
        }
        gTownMapStep = 0;
        D_8008A77A = 0;
        D_8010D288[0] = 0;
        D_8010D288[1] = 1;
        D_8010D150 = 0;
    }
    if (gPadHeld & 2) {
        D_80092028[1] += 0x10;
    }
    if (gPadHeld & 1) {
        D_80092028[1] -= 0x10;
    }
    switch (gTownMapStep) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x50000000, 0);
        gTownMapStep++;
    case 1:
        if (D_8008A756 == 0) {
            gTownMapStep++;
        }
        break;
    case 2:
        switch (D_8010D228) {
        case 0:
            if (gPadPressed & SM_PAD_OK) {
                Snd_PlaySe(1);
                gTownMapStep++;
            } else if (gPadPressed & TM_PAD_PANEL) {
                if (D_80084670 != 0) {
                    D_8010D228 = 1;
                }
            } else if ((gPadRepeat & D_800E4BEC[D_8010D1F8[0]][0]) ||
                       (gPadRepeat & D_800E4BEC[D_8010D1F8[0]][1])) {
                Snd_PlaySe(0);
                D_8010D1F8[0]++;
            } else if ((gPadRepeat & D_800E4C2C[D_8010D1F8[0]][0]) ||
                       (gPadRepeat & D_800E4C2C[D_8010D1F8[0]][1])) {
                Snd_PlaySe(0);
                D_8010D1F8[0]--;
            }
            break;
        case 1:
            func_800A1E58(0, 0x90, 0x20);
#ifdef VERSION_JP
            /* JP has one button for the next panel, and no back test. */
            if (gPadPressed & TM_PAD_PANEL) {
                D_8010D228 = 2;
            }
#else
            if (gPadPressed & TM_PAD_PANEL) {
                D_8010D228 = 2;
            } else if (gPadPressed & SM_PAD_BACK) {
                D_8010D228 = 0;
            }
#endif
            break;
        case 2:
            func_800A24F4(0, 0x90, 0x20);
#ifdef VERSION_JP
            if (gPadPressed & TM_PAD_PANEL) {
                D_8010D228 = 0;
            }
#else
            if (gPadPressed & TM_PAD_PANEL) {
                D_8010D228 = 0;
            } else if (gPadPressed & SM_PAD_BACK) {
                D_8010D228 = 0;
            }
#endif
            break;
        default:
            D_8010D228 = 0;
            break;
        }
        D_8010D1F8[0] &= 7;
        break;
    case 3:
        Fade_Start(0x10001, 0x20, 0x50000000, 0);
        func_8001A840(1, 0, 0x10E, 0x1E);
        gTownMapStep++;
    case 4:
        if (D_8008A756 == 0) {
            gTownMapStep++;
        }
        break;
    default:
        TownMap_Enter(D_8010D1F8[0]);
        break;
    }
#ifdef VERSION_JP
    /* JP draws one help panel, and only on the map. */
    if (D_80084670 != 0) {
        if (D_8010D228 == 0) {
            func_8001AE4C(1, 0, 0x2C0, 0x100, 0, 0xC, 0xAC, 0x50, 0x10, 0, 0, 0x380, 0x1E9);
            func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 4);
        }
    }
#else
    if (D_80084670 != 0) {
        switch (D_8010D228) {
        case 0:
            func_8001AE4C(1, 0, 0x2C0, 0x100, 0, 0xC, 0xAC, 0x50, 0x10, 0, 0, 0x380, 0x1E9);
            func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 4);
            func_8001AE4C(1, 0, 0x300, 0x100, 0, 0x5C, 0xAC, 0x38, 0x10, 0xB8, 0xA0, 0x380, 0x1E4);
            func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 4);
            func_8001AE4C(1, 0, 0x300, 0x100, 0, 0x94, 0xAC, 0x38, 0x10, 0xB8, 0xB0, 0x380, 0x1E4);
            func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 4);
            break;
        case 1:
        case 2:
            func_8001AE4C(1, 0, 0x2C0, 0x100, 0, 0xC, 0x9C, 0x50, 0x10, 0, 0, 0x380, 0x1E9);
            func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 4);
            func_8001AE4C(1, 0, 0x300, 0x100, 0, 0xC, 0xAC, 0x38, 0x10, 0xB8, 0xC0, 0x380, 0x1E4);
            func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 4);
            break;
        }
    } else {
        func_8001AE4C(1, 0, 0x300, 0x100, 0, 0x10, 0xC0, 0x38, 0x20, 0xB8, 0xA0, 0x380, 0x1E4);
        func_80035610(&D_80092170[1], D_8005AC58[D_800972FC], 2);
    }
#endif
    if (gTownMapStep < 5) {
        if (gSave.unk320 != 0 && (gSave.unk323 == 0 || D_8010D228 == 0)) {
            func_8001AE4C(7, 0, D_800E4C6C[8][0], 0x100, 0, 8, 0x38, 0x58, 0x70,
                          D_800E4C6C[8][1] * 4, D_800E4C6C[8][2], 0x340, 0x1F2);
            func_80035610(&D_80092170[7], D_8005AC58[D_800972FC], 4);
            func_8001AE4C(7, 0, D_800E4C6C[D_8010D1F8[0]][0], 0x100, 0, 8, 0x38, 0x58, 0x70,
                          D_800E4C6C[D_8010D1F8[0]][1] * 4, D_800E4C6C[D_8010D1F8[0]][2],
                          D_8010D1F8[0] * 16 + 0x2C0, 0x1F2);
            func_80035610(&D_80092170[7], &D_8008A7B0[D_800972FC], 0);
        }
        if (gSave.unk320 != 0) {
            if (gSave.unk323 != 0) {
                if (D_8010D228 == 0) {
                    addPrim(D_8005AC80[D_800972FC].ot + 1, &D_8010D0E0[D_800972FC]);
                    addPrim(D_8008A7B0[D_800972FC].ot, &D_8010D0C0[D_800972FC]);
                }
                func_80019E44(0, 0);
            } else {
                func_8001AE4C(7, 0, 0x240, 0x180, 0, 8, 0x38, 0x58, 0x70, 0, 0x80, 0x3B0, 0x1EE);
                func_80035610(&D_80092170[7], D_8005AC58[D_800972FC], 5);
            }
        }
    }
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifdef VERSION_JP
    for (i = 0; i < 4; i++) {
        Text_DrawGlyph(D_800E0318_jp[i], i * 32 + 0xB8, 0x10, 3);
    }
    i = D_80084578;
    func_8001B324(&i, buf);
    for (i = 0; i < 4; i++) {
        D_80092170[0].unk6 = -0x68;
        D_80092170[0].unk4 = i * 8 - 8;
        D_80092170[0].unkE = D_800E4B44[buf[i + 4]][0];
        D_80092170[0].unkF = D_800E4B44[buf[i + 4]][2];
        func_80035610(&D_80092170[0], D_8005AC58[D_800972FC], 3);
    }
    i = gSave.unk22C;
    func_800BF5CC(i, 0xC8, 0x10, 2);
    i = gSave.unk230;
    func_800BF5CC(i, 0xE8, 0x10, 2);
    i = gSave.unk234;
    func_800BF5CC(i, 0x108, 0x10, 2);
#else
    i = D_80084578;
    func_8001B324(&i, buf);
    for (i = 0; i < 4; i++) {
        D_80092170[0].unk6 = -0x68;
        D_80092170[0].unk4 = i * 8 + 0x38;
        D_80092170[0].unkE = D_800E4B44[buf[i + 4]][0];
        D_80092170[0].unkF = D_800E4B44[buf[i + 4]][2];
        func_80035610(&D_80092170[0], D_8005AC58[D_800972FC], 3);
    }
    i = D_8008457C - 1;
    for (j = 0; j < 9; j++) {
        Text_DrawGlyph(D_800E4CD8[i][j], 0x70 + j * 8, 0x11, 3);
    }
    i = gSave.unk230;
    func_800BF5CC(i, 0xB8, 0x10, 2);
    i = gSave.unk234;
    func_800BF5CC(i, 0x100, 0x10, 2);
    for (i = 0; i < 2; i++) {
        D_80092170[0].unk6 = -0x68;
        D_80092170[0].unk4 = i * 8 + 0x78;
        D_80092170[0].unkE = D_800E4B44[0][0];
        D_80092170[0].unkF = D_800E4B44[0][2];
        func_80035610(&D_80092170[0], D_8005AC58[D_800972FC], 3);
    }
    Text_DrawGlyph(0x5AF, 0xC8, 0xF, 3);
    Text_DrawGlyph(0x5AD, 0x110, 0xF, 3);
#endif
    func_80035360(D_80093208, D_8005AC58[D_800972FC], 4);
    func_800A18AC(0, 0, 0xB8);
    D_8010D190[1] = 0;
    D_8010D190[0] = 0;
    func_8001AE4C(1, 0, 0x2C0, 0x100, 0,
                  D_800E4B6C[D_8010D1F8[0]][0] + D_8010D190[0],
                  D_800E4B6C[D_8010D1F8[0]][1] + D_8010D190[1],
                  D_800E4B6C[D_8010D1F8[0]][2], D_800E4B6C[D_8010D1F8[0]][3],
                  D_800E4B6C[D_8010D1F8[0]][4], D_800E4B6C[D_8010D1F8[0]][5],
                  0x380, 0x1E8);
    func_80035610(&D_80092170[1], D_8008A7D8[D_800972FC], 0);
    for (i = 0; i < 8; i++) {
        x = D_800E4BCC[i][0];
        y = D_800E4BCC[i][1];
        if (i == D_8010D1F8[0]) {
            func_8001AE4C(2, 0, 0x380, TM_MARK_Y, 0, x, y, 8, 8, 0, TM_MARK_V, 0x380, 0x1EE);
        } else {
            func_8001AE4C(2, 0, 0x380, TM_MARK_Y, 0, x, y, 8, 8, 0, TM_MARK_V, 0x380, 0x1EF);
        }
        func_80035610(&D_80092170[2], D_8008A7D8[D_800972FC], 0);
    }
    j = D_80084584 / 3 - 2;
    if (j != 2 && j != 3) {
        i = 2;
        D_800931F8[i].unk0 = D_800E4AE4[j][0];
        D_800931F8[i].unkC = D_800E4AE4[j][1];
        D_800931F8[i].unkD = D_800E4AE4[j][2];
        D_800931F8[i].unkE = D_800E4AE4[j][3];
        func_80035360(&D_800931F8[i], D_8008A7D8[D_800972FC], 1);
    }
    for (i = 0; i < 2; i++) {
        func_80035610(&D_80092290[i], D_8008A7D8[D_800972FC], 1);
    }
}
