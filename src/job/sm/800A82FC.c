#include "sm.h"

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
    s32 unk30[6];
} CardPort;

typedef struct {
    s32 unk0;
    char unk4[0x1C];
    u8 *unk20;
    s32 unk24;
    s32 unk28;
} CardReq;

typedef struct {
    u8 unk0[0x28];
} Entry28;

typedef struct {
#ifdef VERSION_JP
    /* The name is shorter on JP, as in Save_DrawFileInfo. */
    s16 name[0xC];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    u8 unk38[0x58];
#else
    s16 name[0x14];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    u8 pad34[0x4C];
#endif
} Entry80;

typedef struct {
    u8 magic[4];
    char title[0x40];
    u8 pad44[0x1BC];
} SaveHead;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[4];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
} Sprite10;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Rgb4;

typedef struct {
    u8 b[8];
} B8;

typedef struct {
    u8 b[4];
} B4;

typedef struct {
    s32 w[8];
} W32;

typedef struct {
    s32 w[32];
} W128;

typedef struct {
    u8 unk0[0x14];
} S20;

/* JP is an older screen. It has no pause test, no switches for the file
 * panels (it draws them in states 37 and 39), and shorter rows of wider text. */
#ifdef VERSION_JP
#define SV_PAUSED 0
#define SV_PANELS(a, b)
#define SV_PAD_ANY 0x60
#define SV_SIZE 0xD80
#define SV_TITLE_LEN 0x13
#define SV_COLS 0xF
#define SV_COL_W 12
#define SV_MSG_COLS 0x11
#else
#define SV_PAUSED (gPadPaused != 0)
#define SV_PANELS(a, b) \
    D_8010D100[2] = a;  \
    D_8010D100[3] = b;
#define SV_PAD_ANY 0x50
#define SV_SIZE 0x1000
#define SV_TITLE_LEN 0x1B
#define SV_COLS 0x16
#define SV_COL_W 8
#define SV_MSG_COLS 0x18
#endif

extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s32 gPadPaused;
extern CardPort gCardPort[];
extern CardReq gCardRequest;
extern Entry28 gCardDir[][15];
extern s32 D_800920A0[][15];
extern Entry80 D_800922F0[][15];
extern s32 D_80086360[];
extern s32 D_800863A0;
extern char D_800863AC[];
#ifdef VERSION_JP
extern B4 gOptions;
#else
extern B8 gOptions;
#endif
extern B4 gSoundOptions;
extern s32 gFrameCount;
extern s32 D_8008A778;
extern s16 D_8008A77A;
extern char D_8008A858[];
typedef struct {
    u8 magic[4];
    char title[0x40];
    u8 pad44[0x1C];
    W32 pal;
    W128 icon0;
#ifdef VERSION_JP
    /* 0xD80 bytes on JP. The options are 4 bytes, at 0xD77. */
    u8 pad100[0xC73];
    B4 unkFE3;
    B4 unkFE7;
    u8 padFEF[5];
#else
    u8 pad100[0xEE3];
    B4 unkFE3;
    B8 unkFE7;
    u8 padFEF[0x11];
#endif
} SaveBlk;
extern SaveBlk gSave;
extern u8 D_80084450[];
extern u8 D_800844D0[];
extern char D_8009D9E8[] __attribute__((aligned(4)));
extern char D_8009D9F8[] __attribute__((aligned(4)));
#ifdef VERSION_JP
/* A JP-only text object (JP address): the second part of the title. */
extern char D_8009C07C_jp[];
#endif
extern char D_8009DA14[];
extern char D_8009DA1C[];
extern char D_8009DA28[];
extern char D_8009DA2C[];
extern char D_8009DA30[];
extern char D_8009DA3C[];
extern char D_8009DA48[];
extern W32 D_800DD97C;
extern W128 D_800DDA68;
extern W128 D_800DDB28;
extern char *D_800E4884[];
extern Rgb4 gDigitRects[];
extern s16 D_800E5964[][SV_COLS];
extern s16 D_800E59E8[][SV_COLS];
extern s16 D_800E5A40[][SV_COLS];
extern s16 D_800E5AC4[][SV_COLS];
extern s16 *D_800E5B1C[];
extern s16 D_800E5B64[][SV_COLS];
extern s16 D_800E5BBC[];
extern u8 D_8010D0F8;
extern s32 D_8010D100[];
extern s32 D_8010D104;
extern s32 D_8010D108;
extern s32 D_8010D10C;
extern s32 D_8010D120;
extern s32 D_8010D170;
extern s32 D_8010D174;
extern s32 D_8010D180;
extern s32 D_8010D184;
extern s32 D_8010D188;
extern s32 D_8010D1F0;
extern s32 D_8010D230[];
extern s32 gSaveListCursor[2];
extern s32 D_8010D280;
extern s32 D_8010D284;
extern s32 D_8008D790;
extern s32 D_80092150;
extern Unk24 gSprites[];
extern Unk24 D_80092290[];
extern Sprite10 gBoxes[];
extern Sprite10 D_80093228;
extern s16 D_800972FC;
extern S20 gOt0[];
extern S20 gOt2[];
extern S20 gOt3[];

s32 Card_Sync(void);
s32 Card_CountBlocks(s32, void *);
void Card_Update(CardReq arg0);
void Snd_PlaySe(s32);
void Fade_Start(s32, s32, s32, s32);
s32 func_80049FE0(void *, void *, s32);
void func_80049ED0(char *, char *);
void func_80049DB0(char *, char *);
void func_80049F60(char *, char *, s32);
void func_80049C60(void *, s32);
void func_8004A140(char *, ...);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Box_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Text_SetGlyphStyle(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Menu_MoveListCursor(s32, s32, s32, s32 *, s32 *);
void func_80035610(Unk24 *, void *, s32);
void func_80035360(void *, void *, s32);
void Menu_DrawChoiceBox(s32, s32, s32);
void Menu_ResetChoiceBox(s32);
void Dlg_ResetText(void);
void Save_DrawFileInfo(s32);
void *memcpy(void *dst, const void *src, u32 n);

/* US 0x800A82FC, JP 0x800A68EC (JOB/SM.X) */
void Save_Run(void) {
    char name[0x20];
    char name2[0x20];
    s32 i;
    s32 j;
    s32 n;
    s32 rows;
    u8 *p;
    CardPort *cp;
    CardPort *cpo;
    s16 *msg;
    s32 t;
    s32 t1;
    s32 t2;
    s32 t3;

    if (D_8008A77A != 0) {
        for (j = 14; j >= 0; j--) {
            D_8010D230[j] = 0;
        }
        Dlg_ResetText();
        Box_Set(0, 0x60000000, -0xA0, 0x14, 0x140, 0x64, 0x96, 0x32, 0);
        Sprite_Set(4, 0, 0x340, 0, 0, 0x24, 0x24, 0x30, 0x10, 0, 0, 0x370, 0xF0);
        Sprite_Set(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Sprite_Set(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        gSprites[9].unk16 = 0x40;
        gSprites[9].unk15 = 0x40;
        gSprites[9].unk14 = 0x40;
        gSprites[8].unk16 = 0x40;
        gSprites[8].unk15 = 0x40;
        gSprites[8].unk14 = 0x40;
        D_8010D180 = 0;
        D_8010D184 = 0;
        D_8010D188 = 0;
        D_8010D170 = 0;
        D_8010D174 = 0;
        D_8010D100[0] = 0;
        D_8010D100[1] = 0;
        SV_PANELS(0, 0)
        gSave.unkFE7 = gOptions;
        gSave.unkFE3 = gSoundOptions;
        gCardPort[0].unk1C = 8;
        gCardPort[1].unk1C = 8;
        D_8008A77A = 0;
        D_8010D1F0 = D_800863A0;
    }
    switch (D_8010D180) {
    case 0:
        D_8010D230[1] = 1;
        D_800863A0 = D_8010D1F0;
        Menu_ResetChoiceBox(0);
        D_8010D100[0] = 0;
        D_8010D100[1] = 1;
        SV_PANELS(0, 0)
        D_8010D180++;
    case 1:
        D_8010D100[0] = 0;
        if (D_80092150 != 0) {
            if (gPadPressed & 0x5000) {
                Snd_PlaySe(0);
                D_8010D230[1]++;
            } else if (gPadPressed & SM_PAD_OK) {
                Snd_PlaySe(1);
                if (D_8010D230[1] == 0) {
                    D_8010D180++;
                } else {
                    D_8008A778 = 0x10002;
                }
            } else if (gPadPressed & SM_PAD_BACK) {
                Snd_PlaySe(4);
                D_8008A778 = 0x10002;
            }
        }
        D_8010D230[1] &= 1;
        Menu_DrawChoiceBox(D_8010D230[1], 0, 2);
        break;
    case 2:
        D_8010D170 = 0;
        D_8008D790 = 0;
        D_8010D104 = 0;
        D_8010D180++;
    case 3:
        D_8010D100[0] = 4;
        if (Card_Sync() == -1) {
            gCardPort[D_8010D170].unk20 = 0;
            gCardRequest.unk0 = D_8010D170;
            D_8010D180++;
        }
        break;
    case 4:
        D_8010D104 = 0;
        D_8010D180++;
    case 5:
        D_8010D100[0] = 4;
        Card_Update(gCardRequest);
        if (gCardPort[D_8010D170].unk20 != 0) {
            D_8010D180++;
        }
        break;
    case 6:
        D_8010D230[1] = 1;
        Menu_ResetChoiceBox(0);
        D_8010D180++;
    case 7:
        Card_Update(gCardRequest);
        if (SV_PAUSED) {
            break;
        }
        if (gCardPort[D_8010D170].unk0 == 3 || gCardPort[D_8010D170].unk28 != 0) {
            D_8010D100[0] = 4;
            D_8010D100[1] = 0;
            SV_PANELS(0, 0)
            Menu_ResetChoiceBox(0);
            break;
        }
        if (gCardPort[D_8010D170].unk0 == 1 && gCardPort[D_8010D170].unk18 == 0) {
            D_8010D100[0] = 3;
            D_8010D100[1] = 1;
            SV_PANELS(0, 0)
            Menu_ResetChoiceBox(0);
            if (gPadPressed & SV_PAD_ANY) {
                D_8010D180 = 0;
            }
            break;
        }
        if (gCardPort[D_8010D170].unk0 == 2) {
            D_8010D100[0] = 6;
            D_8010D100[1] = 1;
            SV_PANELS(0, 0)
            Menu_ResetChoiceBox(0);
            if (gPadPressed & SV_PAD_ANY) {
                D_8010D180 = 0;
            }
            break;
        }
        if (gCardPort[D_8010D170].unk4 == 4) {
            D_8010D100[0] = 7;
            D_8010D100[1] = 0;
            SV_PANELS(0, 0)
            if (D_80092150 != 0) {
                if (gPadPressed & 0x5000) {
                    Snd_PlaySe(0);
                    D_8010D230[1]++;
                } else if (gPadPressed & SM_PAD_OK) {
                    Snd_PlaySe(1);
                    if (D_8010D230[1] == 0) {
                        D_8010D180 = 0x14;
                    } else {
                        D_8010D180 = 0;
                    }
                } else if (gPadPressed & SM_PAD_BACK) {
                    Snd_PlaySe(4);
                    D_8010D180 = 0;
                }
            }
            D_8010D230[1] &= 1;
            Menu_DrawChoiceBox(D_8010D230[1], 0, 2);
            break;
        }
        if (D_800863A0 == 0) {
            i = 0;
            for (j = 0; j < gCardPort[D_8010D170].unk18; j++) {
                if (func_80049FE0(&gCardDir[D_8010D170][j], D_800863AC, 0x11) == 0) {
                    i++;
                }
            }
            if (i == 0) {
            D_8010D230[0] = Card_CountBlocks(gCardPort[D_8010D170].unk18, gCardDir[D_8010D170]);
            if (D_8010D230[0] >= 0xF) {
                for (j = 0; j < gCardPort[D_8010D170].unk18; j++) {
                    if (func_80049FE0(&gCardDir[D_8010D170][j], D_8009D9E8, 0xC) == 0) {
                        i++;
                    }
                }
                if (i > 0) {
                    D_8010D180 = 0x1F;
                    break;
                }
                D_8010D100[0] = 0xA;
                D_8010D100[1] = 1;
                if (gPadPressed & SV_PAD_ANY) {
                    Snd_PlaySe(4);
                    D_8010D180 = 0;
                }
                break;
            }
            if (D_80092150 != 0) {
                if (gPadPressed & 0x5000) {
                    Snd_PlaySe(0);
                    D_8010D230[1]++;
                } else if (gPadPressed & SM_PAD_OK) {
                    Snd_PlaySe(1);
                    if (D_8010D230[1] == 0) {
                        t = D_80086360[0x10];
                        D_80086360[0x10] = 1;
                        D_8010D180 = 8;
                        D_8010D1F0 = t;
                    } else {
                        D_8010D180 = 0;
                    }
                } else if (gPadPressed & SM_PAD_BACK) {
                    Snd_PlaySe(4);
                    D_8010D180 = 0;
                }
            }
            D_8010D100[0] = 0x10;
            D_8010D100[1] = 1;
            D_8010D230[1] &= 1;
            Menu_DrawChoiceBox(D_8010D230[1], 0, 2);
            break;
            } else {
                D_8010D100[0] = 1;
                D_8010D100[1] = 0;
            }
        } else {
            D_8010D230[0] = Card_CountBlocks(gCardPort[D_8010D170].unk18, gCardDir[D_8010D170]);
            if (D_8010D230[0] >= 0xF) {
                i = 0;
                for (j = 0; j < gCardPort[D_8010D170].unk18; j++) {
                    if (func_80049FE0(&gCardDir[D_8010D170][j], D_8009D9E8, 0xC) == 0) {
                        i++;
                    }
                }
                if (i > 0) {
                    D_8010D180 = 0x1F;
                    break;
                }
                D_8010D100[0] = 0xB;
                D_8010D100[1] = 1;
                Menu_ResetChoiceBox(0);
                if (gPadPressed & SV_PAD_ANY) {
                    Snd_PlaySe(4);
                    D_8010D180 = 0;
                }
                break;
            }
            D_8010D100[0] = 2;
            D_8010D100[1] = 0;
        }
        if (gCardPort[D_8010D170].unk0 == 3) {
            break;
        }
        if (D_80092150 != 0) {
            if (gPadPressed & 0x5000) {
                Snd_PlaySe(0);
                D_8010D230[1]++;
            } else if (gPadPressed & SM_PAD_OK) {
                Snd_PlaySe(1);
                if (D_8010D230[1] == 0) {
                    D_8010D180++;
                } else {
                    D_8010D180 = 0;
                }
            } else if (gPadPressed & SM_PAD_BACK) {
                Snd_PlaySe(4);
                D_8010D180 = 0;
            }
        }
        D_8010D230[1] &= 1;
        Menu_DrawChoiceBox(D_8010D230[1], 0, 2);
        break;
    case 8:
        D_8010D100[0] = 0xC;
        D_8010D100[1] = 0;
        D_8010D230[2] = 0;
        D_8010D180++;
    case 9:
        Card_Update(gCardRequest);
        if (++D_8010D230[2] < 2) {
            break;
        }
        D_8010D180++;
        break;
    case 10:
        gSave.magic[0] = 0x53;
        gSave.magic[1] = 0x43;
        gSave.magic[2] = 0x13;
        gSave.magic[3] = 1;
        memcpy(gSave.title, D_8009D9F8, SV_TITLE_LEN);
#ifdef VERSION_JP
        func_80049DB0(gSave.title, D_8009C07C_jp);
#endif
        func_80049DB0(gSave.title, D_8008A858);
        func_80049C60(gSave.pad44, 0x1C);
        gSave.pal = D_800DD97C;
        gSave.icon0 = *(W128 *)((u8 *)&D_800DD97C + 0x2C);
        *(W128 *)D_80084450 = D_800DDA68;
        *(W128 *)D_800844D0 = D_800DDB28;
        if (D_80086360[0x10] == 0) {
            gCardRequest.unk0 = D_8010D170;
            func_80049ED0(gCardRequest.unk4, (char *)D_80086360 + 0x4C);
            gCardRequest.unk20 = (u8 *)&gSave;
            gCardRequest.unk24 = 0;
            gCardRequest.unk28 = SV_SIZE;
            gCardPort[D_8010D170].unk1C = 2;
            gCardPort[D_8010D170].unk24 = 0;
            func_8004A140(D_8009DA14);
        } else {
            gCardRequest.unk0 = D_8010D170;
            if (D_8010D1F0 == 0) {
                func_80049ED0(gCardRequest.unk4, (char *)D_80086360 + 0x4C);
                gCardRequest.unk20 = (u8 *)&gSave;
                gCardRequest.unk24 = 0;
                gCardRequest.unk28 = SV_SIZE;
                gCardPort[D_8010D170].unk1C = 1;
                gCardPort[D_8010D170].unk24 = 8;
                func_8004A140(D_8009DA1C);
            } else {
                memcpy(name, D_8009D9E8, 13);
                j = (u8)D_80086360[0x11] >> 4;
                func_80049DB0(name, D_800E4884[j]);
                j = D_80086360[0x11];
                j &= 0xF;
                func_80049DB0(name, D_800E4884[j]);
                j = (u8)D_80086360[0x12] >> 4;
                func_80049DB0(name, D_800E4884[j]);
                j = D_80086360[0x12];
                j &= 0xF;
                func_80049DB0(name, D_800E4884[j]);
                /* REFACTOR(count): cpo, the copy cp = cpo and the reassignment
                   cp = gCardPort in the inner loop all hold gCardPort. They give
                   retail's registers (initial test in fp, inner test in s5) and
                   keep the gCardDir base out of the outer preheader. */
                cpo = gCardPort;
                for (i = 0; i < 0xF; i++) {
                    func_80049ED0(name2, name);
                    func_80049F60(name2, D_800E4884[i], 1);
                    func_8004A140(D_8009DA28, name2);
                    n = 0;
                    cp = cpo;
                    for (j = 0; j < cp[D_8010D170].unk18; j++) {
                        cp = gCardPort;
                        if (func_80049FE0(&gCardDir[D_8010D170][j], name2, 0x11) == 0) {
                            n++;
                        }
                    }
                    func_8004A140(D_8009DA2C, n);
                    if (n == 0) {
                        break;
                    }
                }
                func_8004A140(D_8009DA28, name2);
                func_80049ED0(gCardRequest.unk4, name2);
                gCardRequest.unk20 = (u8 *)&gSave;
                gCardRequest.unk28 = SV_SIZE;
                gCardRequest.unk24 = 0;
                gCardPort[D_8010D170].unk1C = 1;
                gCardPort[D_8010D170].unk24 = 8;
                func_80049ED0(D_800863AC, name2);
                func_8004A140(D_8009DA30);
            }
        }
        p = (u8 *)&gSave;
        D_8010D0F8 = 0;
        for (j = 0; j < gCardRequest.unk28 - 1; j++) {
            D_8010D0F8 += *p++;
        }
        *p = D_8010D0F8;
        func_8004A140(D_8009DA3C, D_8010D0F8, *p);
        func_8004A140(D_8009DA28, gCardRequest.unk4);
        func_8004A140(D_8009DA2C, SV_SIZE);
        D_8010D184 = 0;
        gCardPort[D_8010D170].unkC = 8;
        D_8010D180++;
    case 11:
        Card_Update(gCardRequest);
        switch (gCardPort[D_8010D170].unk24) {
        case 0:
            switch (gCardPort[D_8010D170].unkC) {
            case 0:
                if (gCardPort[D_8010D170].unk28 == 0) {
                    D_8010D184 = 1;
                }
                break;
            case 8:
                D_8010D100[0] = 0xC;
                D_8010D100[1] = 0;
                break;
            default:
                D_8010D184 = 1;
                break;
            }
            break;
        case 8:
            D_800863A0 = 0;
            D_8010D1F0 = 0;
            break;
        default:
            D_8010D184 = 1;
            break;
        }
        if (D_8010D184 == 0) {
            break;
        }
        if (gCardPort[D_8010D170].unkC != 0) {
            D_8010D180 = 0x1E;
            break;
        }
        D_800863A0 = 0;
        D_8010D1F0 = 0;
        D_8010D180++;
        break;
    case 12:
        gCardRequest.unk0 = D_8010D170;
        func_80049ED0(gCardRequest.unk4, D_800863AC);
        gCardRequest.unk20 = (u8 *)&gSave;
        gCardRequest.unk24 = 0x1000;
        gCardRequest.unk28 = SV_SIZE;
        gCardPort[D_8010D170].unk1C = 2;
        gCardPort[D_8010D170].unk24 = 0;
        p = (u8 *)&gSave;
        D_8010D0F8 = 0;
        for (j = 0; j < gCardRequest.unk28 - 1; j++) {
            D_8010D0F8 += *p++;
        }
        *p = D_8010D0F8;
        func_8004A140(D_8009DA3C, D_8010D0F8, *p);
        func_8004A140(D_8009DA28, gCardRequest.unk4);
        func_8004A140(D_8009DA2C, SV_SIZE);
        D_8010D184 = 0;
        gCardPort[D_8010D170].unkC = 8;
        D_8010D180++;
    case 13:
        Card_Update(gCardRequest);
        switch (gCardPort[D_8010D170].unk24) {
        case 0:
            switch (gCardPort[D_8010D170].unkC) {
            case 0:
                if (gCardPort[D_8010D170].unk28 == 0) {
                    D_8010D184 = 1;
                }
                break;
            case 8:
                D_8010D100[0] = 0xC;
                D_8010D100[1] = 0;
                break;
            default:
                D_8010D184 = 1;
                break;
            }
            break;
        case 8:
            break;
        default:
            D_8010D184 = 1;
            break;
        }
        if (D_8010D184 == 0) {
            break;
        }
        if (gCardPort[D_8010D170].unkC != 0) {
            D_8010D180 = 0x1E;
            break;
        }
        D_8010D180 = 0x64;
        D_800863A0 = 0;
        break;
    case 20:
        D_8010D184 = 0;
        gCardPort[D_8010D170].unk1C = 4;
        gCardPort[D_8010D170].unk10 = 8;
        D_8010D180++;
    case 21:
        Card_Update(gCardRequest);
        if (SV_PAUSED) {
            break;
        }
        switch (gCardPort[D_8010D170].unk10) {
        case 0:
            if (gCardPort[D_8010D170].unk28 == 0) {
                D_8010D100[0] = 8;
                D_8010D100[1] = 0;
                D_8010D184 = 1;
            }
            break;
        case 3:
        case 8:
            D_8010D100[0] = 0xF;
            D_8010D100[1] = 0;
            break;
        default:
            D_8010D100[0] = 9;
            D_8010D100[1] = 1;
            D_8010D184 = 1;
            break;
        }
        if (D_8010D184 == 0) {
            break;
        }
        if (gCardPort[D_8010D170].unk0 == 1 && gCardPort[D_8010D170].unk18 == 0) {
            D_8010D180 = 6;
            break;
        }
        if (gPadPressed & SV_PAD_ANY) {
            Snd_PlaySe(1);
            D_8010D180 = 2;
        }
        break;
    case 30:
        if (SV_PAUSED) {
            break;
        }
        D_8010D100[0] = 0xD;
        D_8010D100[1] = 1;
        SV_PANELS(0, 0)
        if (gPadPressed & SV_PAD_ANY) {
            Snd_PlaySe(4);
            D_8010D180 = 2;
        }
        break;
    case 31:
        D_8010D100[0] = 4;
        D_8010D100[1] = 0;
        D_8010D120 = 0;
        D_8010D180++;
        break;
    case 32:
        i = 0;
        gCardRequest.unk0 = D_8010D170;
        for (j = 0; j < gCardPort[D_8010D170].unk18; j++) {
            if (func_80049FE0(&gCardDir[D_8010D170][j], D_8009D9E8, 0xC) == 0) {
                D_800920A0[D_8010D170][i++] = j;
            }
        }
        D_8010D284 = i;
        D_8010D280 = 0;
        D_8010D180++;
    case 33:
        if (D_8010D284 == 0) {
            D_8010D180 = 6;
            break;
        }
        D_8010D180++;
    case 34:
        gCardRequest.unk0 = D_8010D170;
        func_80049ED0(gCardRequest.unk4,
                      (char *)&gCardDir[D_8010D170][D_800920A0[D_8010D170][D_8010D280]]);
        gCardRequest.unk24 = 0x200;
        gCardRequest.unk28 = 0x80;
        gCardRequest.unk20 = (u8 *)&D_800922F0[D_8010D170][D_8010D280];
        gCardPort[D_8010D170].unk1C = 3;
        gCardPort[D_8010D170].unk8 = 8;
        D_8010D180++;
    case 35:
        Card_Update(gCardRequest);
        switch (gCardPort[D_8010D170].unk8) {
        case 0:
            if (++D_8010D280 >= D_8010D284) {
                D_8010D180++;
            } else {
                D_8010D180 = 0x22;
            }
            break;
        case 8:
            break;
        default:
            if (D_8010D120 == 0) {
                D_8010D120 = 1;
                D_8010D180 = 0x20;
            } else {
                D_8010D180 = 0x2A;
            }
            break;
        }
        if (gCardPort[D_8010D170].unk0 == 3 || gCardPort[D_8010D170].unk0 == 1) {
            D_8010D180 = 6;
        }
        break;
    case 36:
        D_8010D100[0] = -1;
        D_8010D100[1] = -1;
        gSaveListCursor[0] = 0;
        gSaveListCursor[1] = 0;
        D_8010D180++;
    case 37:
        Card_Update(gCardRequest);
        if (gCardPort[D_8010D170].unk0 == 1 && gCardPort[D_8010D170].unk18 == 0) {
            D_8010D180 = 6;
        } else if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            D_8010D180++;
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            D_8010D180 = 0;
        } else {
            Menu_MoveListCursor(6, gPadRepeat, D_8010D284, &gSaveListCursor[0], &gSaveListCursor[1]);
        }
#ifdef VERSION_JP
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        Save_DrawFileInfo(D_8010D170);
        j = 2;
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x40, 0x40, 0x40);
        func_80035360(&gBoxes[j], &gOt0[D_800972FC], 4);
        t2 = D_8010D284 - gSaveListCursor[1];
        rows = 6;
        if (t2 < 7) {
            rows = t2;
        }
        for (i = gSaveListCursor[1]; i < gSaveListCursor[1] + rows; i++) {
            for (j = 0; j < 6; j++) {
                Text_DrawGlyph(D_800922F0[D_8010D170][i].name[j], j * 12 + 0x20,
                               (i - gSaveListCursor[1]) * 16 + 0x70, 3);
            }
        }
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(D_800E5BBC[j], j * 8 + 0x30, 0x58, 3);
        }
        Sprite_Set(0, 0, 0x312, 0x100, 0, 0x50, 0x58, 8, 0x10, 0, 0, 0x380, 0x1E4);
        gSprites[0].unkE = gDigitRects[1].unk0;
        gSprites[0].unkF = gDigitRects[1].unk2;
        func_80035610(&gSprites[0], &gOt0[D_800972FC], 3);
        if (gSaveListCursor[1] > 0) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x40, 0x68, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
            func_80035610(&gSprites[1], &gOt0[D_800972FC], 3);
        }
        if (gSaveListCursor[1] + 6 <= D_8010D284 - 1) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x40, 0xD0, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
            func_80035610(&gSprites[1], &gOt0[D_800972FC], 3);
        }
        Box_Set(1, 0x50000000, -0x80, -0x78, 0x48, 0x10, 0x96, 0x32, 0);
        t3 = gFrameCount * 8;
        i = t3 & 0xFF;
        j = 1;
        if (t3 & 0x80) {
            n = 0x11F - i;
        } else {
            n = i + 0x20;
        }
        gBoxes[j].unk6 = gSaveListCursor[0] * 16 - 8;
        gBoxes[j].unkC = n;
        gBoxes[j].unkD = n;
        gBoxes[j].unkE = n;
        func_80035360(&gBoxes[1], &gOt0[D_800972FC], 4);
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 0xF; j++) {
                Text_DrawGlyph(D_800E5964[i][j], j * 12 + 0x80, i * 16 + 0x20, 0x20001);
            }
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 0xF; j++) {
                Text_DrawGlyph(D_800E59E8[i][j], j * 12 + 0x80, i * 16 + 0x58, 0x20001);
            }
        }
        Box_Set(3, 0x60000000, -0xA0, -0x78, 0x140, 0x8C, 0x96, 0x32, 0);
        func_80035360(&D_80093228, &gOt3[D_800972FC], 0);
        break;
#else
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        SV_PANELS(1, 1)
        break;
#endif
    case 38:
#ifndef VERSION_JP
        D_8010D10C = 0;
#endif
        D_8010D180++;
    case 39:
        Card_Update(gCardRequest);
        if (gCardPort[D_8010D170].unk0 == 3 || gCardPort[D_8010D170].unk0 == 1) {
            D_8010D180 = 6;
        } else if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            D_8010D180++;
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            D_8010D180 = 0x25;
        }
#ifdef VERSION_JP
        Save_DrawFileInfo(D_8010D170);
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x96, 0x32, 0);
        t1 = gFrameCount * 8;
        i = t1 & 0xFF;
        j = 2;
        if (t1 & 0x80) {
            n = 0x11F - i;
        } else {
            n = i + 0x20;
        }
        gBoxes[j].unkC = n;
        gBoxes[j].unkD = n;
        gBoxes[j].unkE = n;
        func_80035360(&gBoxes[j], &gOt0[D_800972FC], 4);
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 0xF; j++) {
                Text_DrawGlyph(D_800E5A40[i][j], j * 12 + 0x80, i * 16 + 0x20, 0x20001);
            }
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 0xF; j++) {
                Text_DrawGlyph(D_800E5AC4[i][j], j * 12 + 0x80, i * 16 + 0x58, 0x20001);
            }
        }
        Box_Set(3, 0x60000000, -0xA0, -0x78, 0x140, 0x8C, 0x96, 0x32, 0);
        func_80035360(&D_80093228, &gOt3[D_800972FC], 0);
        break;
#else
        D_8010D108 = 2;
        break;
#endif
    case 40:
        gCardRequest.unk0 = D_8010D170;
        func_80049ED0(gCardRequest.unk4,
                      (char *)&gCardDir[D_8010D170][D_800920A0[D_8010D170][gSaveListCursor[0] + gSaveListCursor[1]]]);
        gCardRequest.unk20 = (u8 *)&gSave;
        gCardRequest.unk24 = 0;
        gCardRequest.unk28 = SV_SIZE;
        gCardPort[D_8010D170].unk1C = 7;
        gCardPort[D_8010D170].unk24 = 8;
#ifdef VERSION_JP
        D_8010D100[0] = 0xC;
        D_8010D100[1] = 0;
#endif
        D_8010D180++;
    case 41:
        Card_Update(gCardRequest);
        if (SV_PAUSED) {
            break;
        }
#ifndef VERSION_JP
        D_8010D100[0] = 0xC;
        D_8010D100[1] = 0;
        SV_PANELS(0, 0)
#endif
        if (gCardPort[D_8010D170].unk24 == 0) {
            if (gCardPort[D_8010D170].unk28 != 0) {
                break;
            }
            t = D_80086360[0x10];
            D_80086360[0x10] = 1;
            D_8010D180 = 8;
            D_8010D1F0 = t;
        } else if (gCardPort[D_8010D170].unk24 != 8) {
            func_8004A140(D_8009DA48);
            D_8010D180 = 0x1E;
        }
        break;
    case 42:
        if (SV_PAUSED) {
            break;
        }
        D_8010D100[0] = 0x21;
        D_8010D100[1] = 1;
        SV_PANELS(0, 0)
        if (gPadPressed & SV_PAD_ANY) {
            Snd_PlaySe(4);
            D_8010D180 = 2;
        }
        break;
    case 100:
        if (SV_PAUSED) {
            break;
        }
        SV_PANELS(0, 0)
#ifdef VERSION_JP
        Fade_Start(0x10001, 0x20, 0x60000000, 2);
#endif
        D_8010D180++;
    default:
        D_8010D100[0] = 0xE;
        D_8010D100[1] = 1;
#ifndef VERSION_JP
        if (gPadPressed & 0xC0) {
            Snd_PlaySe(1);
            D_8008A778 = 0x10002;
        }
#endif
        break;
    }
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    if (D_8010D100[0] != -1) {
        msg = D_800E5B1C[D_8010D100[0]];
        for (i = 0; i < 3; i++) {
            for (j = 0; j < SV_MSG_COLS; j++) {
                Text_DrawGlyph(*(s16 *)((u8 *)msg + j * 2 + i * (SV_MSG_COLS * 2)), j * SV_COL_W + 8, i * 16 + 0x90, 3);
            }
        }
    }
    if (D_8010D104 == 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < SV_COLS; j++) {
                Text_DrawGlyph(D_800E5B64[i][j], j * SV_COL_W + 8, i * 16 + 0xC0, 3);
            }
        }
    }
#ifndef VERSION_JP
    if (D_8010D100[2] != 0) {
        Save_DrawFileInfo(D_8010D170);
        j = 2;
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x80, 0x80, 0x80);
        if (D_8010D100[2] == j) {
            t1 = gFrameCount * 8;
            i = t1 & 0xFF;
            if (t1 & 0x80) {
                n = 0x11F - i;
            } else {
                n = i + 0x20;
            }
            gBoxes[j].unkC = n;
            gBoxes[j].unkD = n;
            gBoxes[j].unkE = n;
        }
        func_80035360(&gBoxes[j], &gOt0[D_800972FC], 4);
    }
    if (D_8010D108 == 2) {
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 0x16; j++) {
                Text_DrawGlyph(D_800E5A40[i][j], j * 8 + 0x78, i * 16 + 0x20, 0x20001);
            }
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 0x16; j++) {
                Text_DrawGlyph(D_800E5AC4[i][j], j * 8 + 0x78, i * 16 + 0x58, 0x20001);
            }
        }
    }
    if (D_8010D10C != 0) {
        t2 = D_8010D284 - gSaveListCursor[1];
        rows = 6;
        if (t2 < 7) {
            rows = t2;
        }
        for (i = gSaveListCursor[1]; i < gSaveListCursor[1] + rows; i++) {
            for (j = 0; j < 10; j++) {
                Text_DrawGlyph(D_800922F0[D_8010D170][i].name[j], j * 8 + 0x18,
                               (i - gSaveListCursor[1]) * 16 + 0x70, 3);
            }
        }
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(D_800E5BBC[j], j * 8 + 0x28, 0x58, 3);
        }
        Sprite_Set(0, 0, 0x312, 0x100, 0, 0x50, 0x58, 8, 0x10, 0, 0, 0x380, 0x1E4);
        gSprites[0].unkE = gDigitRects[1].unk0;
        gSprites[0].unkF = gDigitRects[1].unk2;
        func_80035610(&gSprites[0], &gOt0[D_800972FC], 3);
        if (gSaveListCursor[1] > 0) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x3C, 0x68, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
            func_80035610(&gSprites[1], &gOt0[D_800972FC], 3);
        }
        if (gSaveListCursor[1] + 6 <= D_8010D284 - 1) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x3C, 0xD0, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
            func_80035610(&gSprites[1], &gOt0[D_800972FC], 3);
        }
        Box_Set(1, 0x50000000, -0x8C, -0x78, 0x58, 0x10, 0x96, 0x32, 0);
        t3 = gFrameCount * 8;
        i = t3 & 0xFF;
        j = 1;
        if (t3 & 0x80) {
            n = 0x11F - i;
        } else {
            n = i + 0x20;
        }
        gBoxes[j].unk6 = gSaveListCursor[0] * 16 - 8;
        gBoxes[j].unkC = n;
        gBoxes[j].unkD = n;
        gBoxes[j].unkE = n;
        func_80035360(&gBoxes[1], &gOt0[D_800972FC], 4);
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 0x16; j++) {
                Text_DrawGlyph(D_800E5964[i][j], j * 8 + 0x78, i * 16 + 0x20, 0x20001);
            }
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 0x16; j++) {
                Text_DrawGlyph(D_800E59E8[i][j], j * 8 + 0x78, i * 16 + 0x58, 0x20001);
            }
        }
    }
    if (D_8010D100[2] != 0 || D_8010D100[3] != 0) {
        Box_Set(3, 0x60000000, -0xA0, -0x78, 0x140, 0x8C, 0x96, 0x32, 0);
        func_80035360(&D_80093228, &gOt3[D_800972FC], 0);
    }
#endif
    func_80035360(gBoxes, &gOt2[D_800972FC], 0);
    for (j = 0; j < 2; j++) {
        func_80035610(&D_80092290[j], &gOt3[D_800972FC], 0);
    }
}
