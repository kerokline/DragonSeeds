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
    s16 name[0x14];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    u8 pad34[0x4C];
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
extern B8 D_80088690;
extern B4 D_8008A718;
extern s32 D_8008A774;
extern s32 D_8008A778;
extern s16 D_8008A77A;
extern char D_8008A858[];
typedef struct {
    u8 magic[4];
    char title[0x40];
    u8 pad44[0x1C];
    W32 pal;
    W128 icon0;
    u8 pad100[0xEE3];
    B4 unkFE3;
    B8 unkFE7;
    u8 padFEF[0x11];
} SaveBlk;
extern SaveBlk gSave;
extern u8 D_80084450[];
extern u8 D_800844D0[];
extern char D_8009D9E8[] __attribute__((aligned(4)));
extern char D_8009D9F8[] __attribute__((aligned(4)));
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
extern Rgb4 D_800E4B44[];
extern s16 D_800E5964[][0x16];
extern s16 D_800E59E8[][0x16];
extern s16 D_800E5A40[][0x16];
extern s16 D_800E5AC4[][0x16];
extern s16 *D_800E5B1C[];
extern s16 D_800E5B64[][0x16];
extern s16 D_800E5BBC[];
extern u8 D_8010D0F8;
extern s32 D_8010D100[4];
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
extern s32 D_8010D278[2];
extern s32 D_8010D280;
extern s32 D_8010D284;
extern s32 D_8008D790;
extern s32 D_80092150;
extern Unk24 D_80092170[];
extern Unk24 D_80092290[];
extern Sprite10 D_800931F8[];
extern Sprite10 D_80093228;
extern s16 D_800972FC;
extern S20 D_8005AC58[];
extern S20 D_8008A7B0[];
extern S20 D_8008A7D8[];

s32 func_8001A624(void);
s32 func_8001A654(s32, void *);
void func_80018218(CardReq arg0);
void Snd_PlaySe(s32);
s32 func_80049FE0(void *, void *, s32);
void func_80049ED0(char *, char *);
void func_80049DB0(char *, char *);
void func_80049F60(char *, char *, s32);
void func_80049C60(void *, s32);
void func_8004A140(char *, ...);
void func_8001AE4C(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8001AF50(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Text_SetGlyphStyle(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_80019540(s32, s32, s32, s32 *, s32 *);
void func_80035610(Unk24 *, void *, s32);
void func_80035360(void *, void *, s32);
void Menu_DrawChoiceBox(s32, s32, s32);
void Menu_ResetChoiceBox(s32);
void func_800BF980(void);
void func_800AACB0(s32);
void *memcpy(void *dst, const void *src, u32 n);

/* US 0x800A82FC (JOB/SM.X) */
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
        func_800BF980();
        func_8001AF50(0, 0x60000000, -0xA0, 0x14, 0x140, 0x64, 0x96, 0x32, 0);
        func_8001AE4C(4, 0, 0x340, 0, 0, 0x24, 0x24, 0x30, 0x10, 0, 0, 0x370, 0xF0);
        func_8001AE4C(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        func_8001AE4C(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        D_80092170[9].unk16 = 0x40;
        D_80092170[9].unk15 = 0x40;
        D_80092170[9].unk14 = 0x40;
        D_80092170[8].unk16 = 0x40;
        D_80092170[8].unk15 = 0x40;
        D_80092170[8].unk14 = 0x40;
        D_8010D180 = 0;
        D_8010D184 = 0;
        D_8010D188 = 0;
        D_8010D170 = 0;
        D_8010D174 = 0;
        D_8010D100[0] = 0;
        D_8010D100[1] = 0;
        D_8010D100[2] = 0;
        D_8010D100[3] = 0;
        gSave.unkFE7 = D_80088690;
        gSave.unkFE3 = D_8008A718;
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
        D_8010D100[2] = 0;
        D_8010D100[3] = 0;
        D_8010D180++;
    case 1:
        D_8010D100[0] = 0;
        if (D_80092150 != 0) {
            if (gPadPressed & 0x5000) {
                Snd_PlaySe(0);
                D_8010D230[1]++;
            } else if (gPadPressed & 0x40) {
                Snd_PlaySe(1);
                if (D_8010D230[1] == 0) {
                    D_8010D180++;
                } else {
                    D_8008A778 = 0x10002;
                }
            } else if (gPadPressed & 0x10) {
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
        if (func_8001A624() == -1) {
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
        func_80018218(gCardRequest);
        if (gCardPort[D_8010D170].unk20 != 0) {
            D_8010D180++;
        }
        break;
    case 6:
        D_8010D230[1] = 1;
        Menu_ResetChoiceBox(0);
        D_8010D180++;
    case 7:
        func_80018218(gCardRequest);
        if (gPadPaused != 0) {
            break;
        }
        if (gCardPort[D_8010D170].unk0 == 3 || gCardPort[D_8010D170].unk28 != 0) {
            D_8010D100[0] = 4;
            D_8010D100[1] = 0;
            D_8010D100[2] = 0;
            D_8010D100[3] = 0;
            Menu_ResetChoiceBox(0);
            break;
        }
        if (gCardPort[D_8010D170].unk0 == 1 && gCardPort[D_8010D170].unk18 == 0) {
            D_8010D100[0] = 3;
            D_8010D100[1] = 1;
            D_8010D100[2] = 0;
            D_8010D100[3] = 0;
            Menu_ResetChoiceBox(0);
            if (gPadPressed & 0x50) {
                D_8010D180 = 0;
            }
            break;
        }
        if (gCardPort[D_8010D170].unk0 == 2) {
            D_8010D100[0] = 6;
            D_8010D100[1] = 1;
            D_8010D100[2] = 0;
            D_8010D100[3] = 0;
            Menu_ResetChoiceBox(0);
            if (gPadPressed & 0x50) {
                D_8010D180 = 0;
            }
            break;
        }
        if (gCardPort[D_8010D170].unk4 == 4) {
            D_8010D100[0] = 7;
            D_8010D100[1] = 0;
            D_8010D100[2] = 0;
            D_8010D100[3] = 0;
            if (D_80092150 != 0) {
                if (gPadPressed & 0x5000) {
                    Snd_PlaySe(0);
                    D_8010D230[1]++;
                } else if (gPadPressed & 0x40) {
                    Snd_PlaySe(1);
                    if (D_8010D230[1] == 0) {
                        D_8010D180 = 0x14;
                    } else {
                        D_8010D180 = 0;
                    }
                } else if (gPadPressed & 0x10) {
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
            D_8010D230[0] = func_8001A654(gCardPort[D_8010D170].unk18, gCardDir[D_8010D170]);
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
                if (gPadPressed & 0x50) {
                    Snd_PlaySe(4);
                    D_8010D180 = 0;
                }
                break;
            }
            if (D_80092150 != 0) {
                if (gPadPressed & 0x5000) {
                    Snd_PlaySe(0);
                    D_8010D230[1]++;
                } else if (gPadPressed & 0x40) {
                    Snd_PlaySe(1);
                    if (D_8010D230[1] == 0) {
                        t = D_80086360[0x10];
                        D_80086360[0x10] = 1;
                        D_8010D180 = 8;
                        D_8010D1F0 = t;
                    } else {
                        D_8010D180 = 0;
                    }
                } else if (gPadPressed & 0x10) {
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
            D_8010D230[0] = func_8001A654(gCardPort[D_8010D170].unk18, gCardDir[D_8010D170]);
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
                if (gPadPressed & 0x50) {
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
            } else if (gPadPressed & 0x40) {
                Snd_PlaySe(1);
                if (D_8010D230[1] == 0) {
                    D_8010D180++;
                } else {
                    D_8010D180 = 0;
                }
            } else if (gPadPressed & 0x10) {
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
        func_80018218(gCardRequest);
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
        memcpy(gSave.title, D_8009D9F8, 0x1B);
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
            gCardRequest.unk28 = 0x1000;
            gCardPort[D_8010D170].unk1C = 2;
            gCardPort[D_8010D170].unk24 = 0;
            func_8004A140(D_8009DA14);
        } else {
            gCardRequest.unk0 = D_8010D170;
            if (D_8010D1F0 == 0) {
                func_80049ED0(gCardRequest.unk4, (char *)D_80086360 + 0x4C);
                gCardRequest.unk20 = (u8 *)&gSave;
                gCardRequest.unk24 = 0;
                gCardRequest.unk28 = 0x1000;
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
                /* REFACTOR(weight): cpo, the copy cp = cpo and the reassignment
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
                gCardRequest.unk28 = 0x1000;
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
        func_8004A140(D_8009DA2C, 0x1000);
        D_8010D184 = 0;
        gCardPort[D_8010D170].unkC = 8;
        D_8010D180++;
    case 11:
        func_80018218(gCardRequest);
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
        gCardRequest.unk28 = 0x1000;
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
        func_8004A140(D_8009DA2C, 0x1000);
        D_8010D184 = 0;
        gCardPort[D_8010D170].unkC = 8;
        D_8010D180++;
    case 13:
        func_80018218(gCardRequest);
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
        func_80018218(gCardRequest);
        if (gPadPaused != 0) {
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
        if (gPadPressed & 0x50) {
            Snd_PlaySe(1);
            D_8010D180 = 2;
        }
        break;
    case 30:
        if (gPadPaused != 0) {
            break;
        }
        D_8010D100[0] = 0xD;
        D_8010D100[1] = 1;
        D_8010D100[2] = 0;
        D_8010D100[3] = 0;
        if (gPadPressed & 0x50) {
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
        func_80018218(gCardRequest);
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
        D_8010D278[0] = 0;
        D_8010D278[1] = 0;
        D_8010D180++;
    case 37:
        func_80018218(gCardRequest);
        if (gCardPort[D_8010D170].unk0 == 1 && gCardPort[D_8010D170].unk18 == 0) {
            D_8010D180 = 6;
        } else if (gPadPressed & 0x40) {
            Snd_PlaySe(1);
            D_8010D180++;
        } else if (gPadPressed & 0x10) {
            Snd_PlaySe(4);
            D_8010D180 = 0;
        } else {
            func_80019540(6, gPadRepeat, D_8010D284, &D_8010D278[0], &D_8010D278[1]);
        }
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        D_8010D100[2] = 1;
        D_8010D100[3] = 1;
        break;
    case 38:
        D_8010D10C = 0;
        D_8010D180++;
    case 39:
        func_80018218(gCardRequest);
        if (gCardPort[D_8010D170].unk0 == 3 || gCardPort[D_8010D170].unk0 == 1) {
            D_8010D180 = 6;
        } else if (gPadPressed & 0x40) {
            Snd_PlaySe(1);
            D_8010D180++;
        } else if (gPadPressed & 0x10) {
            Snd_PlaySe(4);
            D_8010D180 = 0x25;
        }
        D_8010D108 = 2;
        break;
    case 40:
        gCardRequest.unk0 = D_8010D170;
        func_80049ED0(gCardRequest.unk4,
                      (char *)&gCardDir[D_8010D170][D_800920A0[D_8010D170][D_8010D278[0] + D_8010D278[1]]]);
        gCardRequest.unk20 = (u8 *)&gSave;
        gCardRequest.unk24 = 0;
        gCardRequest.unk28 = 0x1000;
        gCardPort[D_8010D170].unk1C = 7;
        gCardPort[D_8010D170].unk24 = 8;
        D_8010D180++;
    case 41:
        func_80018218(gCardRequest);
        if (gPadPaused != 0) {
            break;
        }
        D_8010D100[0] = 0xC;
        D_8010D100[1] = 0;
        D_8010D100[2] = 0;
        D_8010D100[3] = 0;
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
        if (gPadPaused != 0) {
            break;
        }
        D_8010D100[0] = 0x21;
        D_8010D100[1] = 1;
        D_8010D100[2] = 0;
        D_8010D100[3] = 0;
        if (gPadPressed & 0x50) {
            Snd_PlaySe(4);
            D_8010D180 = 2;
        }
        break;
    case 100:
        if (gPadPaused != 0) {
            break;
        }
        D_8010D100[2] = 0;
        D_8010D100[3] = 0;
        D_8010D180++;
    default:
        D_8010D100[0] = 0xE;
        D_8010D100[1] = 1;
        if (gPadPressed & 0xC0) {
            Snd_PlaySe(1);
            D_8008A778 = 0x10002;
        }
        break;
    }
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    if (D_8010D100[0] != -1) {
        msg = D_800E5B1C[D_8010D100[0]];
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 0x18; j++) {
                Text_DrawGlyph(*(s16 *)((u8 *)msg + j * 2 + i * 0x30), j * 8 + 8, i * 16 + 0x90, 3);
            }
        }
    }
    if (D_8010D104 == 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 0x16; j++) {
                Text_DrawGlyph(D_800E5B64[i][j], j * 8 + 8, i * 16 + 0xC0, 3);
            }
        }
    }
    if (D_8010D100[2] != 0) {
        func_800AACB0(D_8010D170);
        j = 2;
        func_8001AF50(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x80, 0x80, 0x80);
        if (D_8010D100[2] == j) {
            t1 = D_8008A774 * 8;
            i = t1 & 0xFF;
            if (t1 & 0x80) {
                n = 0x11F - i;
            } else {
                n = i + 0x20;
            }
            D_800931F8[j].unkC = n;
            D_800931F8[j].unkD = n;
            D_800931F8[j].unkE = n;
        }
        func_80035360(&D_800931F8[j], &D_8005AC58[D_800972FC], 4);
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
        t2 = D_8010D284 - D_8010D278[1];
        rows = 6;
        if (t2 < 7) {
            rows = t2;
        }
        for (i = D_8010D278[1]; i < D_8010D278[1] + rows; i++) {
            for (j = 0; j < 10; j++) {
                Text_DrawGlyph(D_800922F0[D_8010D170][i].name[j], j * 8 + 0x18,
                               (i - D_8010D278[1]) * 16 + 0x70, 3);
            }
        }
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(D_800E5BBC[j], j * 8 + 0x28, 0x58, 3);
        }
        func_8001AE4C(0, 0, 0x312, 0x100, 0, 0x50, 0x58, 8, 0x10, 0, 0, 0x380, 0x1E4);
        D_80092170[0].unkE = D_800E4B44[1].unk0;
        D_80092170[0].unkF = D_800E4B44[1].unk2;
        func_80035610(&D_80092170[0], &D_8005AC58[D_800972FC], 3);
        if (D_8010D278[1] > 0) {
            func_8001AE4C(1, 0, 0x300, 0x100, 0, 0x3C, 0x68, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
            func_80035610(&D_80092170[1], &D_8005AC58[D_800972FC], 3);
        }
        if (D_8010D278[1] + 6 <= D_8010D284 - 1) {
            func_8001AE4C(1, 0, 0x300, 0x100, 0, 0x3C, 0xD0, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
            func_80035610(&D_80092170[1], &D_8005AC58[D_800972FC], 3);
        }
        func_8001AF50(1, 0x50000000, -0x8C, -0x78, 0x58, 0x10, 0x96, 0x32, 0);
        t3 = D_8008A774 * 8;
        i = t3 & 0xFF;
        j = 1;
        if (t3 & 0x80) {
            n = 0x11F - i;
        } else {
            n = i + 0x20;
        }
        D_800931F8[j].unk6 = D_8010D278[0] * 16 - 8;
        D_800931F8[j].unkC = n;
        D_800931F8[j].unkD = n;
        D_800931F8[j].unkE = n;
        func_80035360(&D_800931F8[1], &D_8005AC58[D_800972FC], 4);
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
        func_8001AF50(3, 0x60000000, -0xA0, -0x78, 0x140, 0x8C, 0x96, 0x32, 0);
        func_80035360(&D_80093228, &D_8008A7D8[D_800972FC], 0);
    }
    func_80035360(D_800931F8, &D_8008A7B0[D_800972FC], 0);
    for (j = 0; j < 2; j++) {
        func_80035610(&D_80092290[j], &D_8008A7D8[D_800972FC], 0);
    }
}
