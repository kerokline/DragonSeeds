#include "sm.h"
#include "smooth.h"

typedef struct {
    u8 magic[4];
    char title[0x40];
    u8 pad44[0x1BC];
} SaveHead;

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
    gSaveMessages[2] = a;  \
    gSaveMessages[3] = b;
#define SV_PAD_ANY 0x50
#define SV_SIZE 0x1000
#define SV_TITLE_LEN 0x1B
#define SV_COLS 0x16
#define SV_COL_W 8
#define SV_MSG_COLS 0x18
#endif

s32 Card_Sync(void);
s32 Card_CountBlocks(s32, void *);
void Card_Update(CardRequest arg0);
void Snd_PlaySe(s32);
void Fade_Start(s32, s32, s32, s32);
s32 strncmp(void *, void *, s32);
void strcpy(char *, char *);
void strcat(char *, char *);
void strncat(char *, char *, s32);
void bzero(void *, s32);
void printf(char *, ...);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Box_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Text_SetGlyphStyle(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Menu_MoveListCursor(s32, s32, s32, s32 *, s32 *);
void GsSortSprite(Unk24 *, void *, s32);
void GsSortBoxFill(void *, void *, s32);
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

    SMOOTH_SCENE();
    if (gSmScene.s.unk2 != 0) {
        for (j = 14; j >= 0; j--) {
            D_8010D230[j] = 0;
        }
        Dlg_ResetText();
        Box_Set(0, 0x60000000, -0xA0, 0x14, 0x140, 0x64, 0x96, 0x32, 0);
        Sprite_Set(4, 0, 0x340, 0, 0, 0x24, 0x24, 0x30, 0x10, 0, 0, 0x370, 0xF0);
        Sprite_Set(8, 1, 0x1C0, 0, 0x1000000, 0, 0, 0x100, 0xF0, 0, 0, 0x2C0, 0x1F0);
        Sprite_Set(9, 1, 0x240, 0, 0x1000000, 0x100, 0, 0x40, 0xF0, 0, 0, 0x2C0, 0x1F0);
        gSprites[9].b = 0x40;
        gSprites[9].g = 0x40;
        gSprites[9].r = 0x40;
        gSprites[8].b = 0x40;
        gSprites[8].g = 0x40;
        gSprites[8].r = 0x40;
        gSaveStep = 0;
        gSaveCardDone = 0;
        D_8010D188 = 0;
        gSavePort = 0;
        D_8010D174 = 0;
        gSaveMessages[0] = 0;
        gSaveMessages[1] = 0;
        SV_PANELS(0, 0)
        gSave[0].unkFE7 = gOptions;
        gSave[0].unkFE3 = gSoundOptions;
        gCardPort[0].unk1C = 8;
        gCardPort[1].unk1C = 8;
        gSmScene.s.unk2 = 0;
        gSaveNeedsName = gSession[0].unk40;
    }
    switch (gSaveStep) {
    case 0:
        D_8010D230[1] = 1;
        gSession[0].unk40 = gSaveNeedsName;
        Menu_ResetChoiceBox(0);
        gSaveMessages[0] = 0;
        gSaveMessages[1] = 1;
        SV_PANELS(0, 0)
        gSaveStep++;
    case 1:
        gSaveMessages[0] = 0;
        if (gChoiceBox.unk8 != 0) {
            if (gPadPressed & 0x5000) {
                Snd_PlaySe(0);
                D_8010D230[1]++;
            } else if (gPadPressed & SM_PAD_OK) {
                Snd_PlaySe(1);
                if (D_8010D230[1] == 0) {
                    gSaveStep++;
                } else {
                    gSmScene.w = 0x10002;
                }
            } else if (gPadPressed & SM_PAD_BACK) {
                Snd_PlaySe(4);
                gSmScene.w = 0x10002;
            }
        }
        D_8010D230[1] &= 1;
        Menu_DrawChoiceBox(D_8010D230[1], 0, 2);
        break;
    case 2:
        gSavePort = 0;
        gCardPort[0].unk20[0] = 0;
        gSaveMessages[1] = 0;
        gSaveStep++;
    case 3:
        gSaveMessages[0] = 4;
        if (Card_Sync() == -1) {
            gCardPort[gSavePort].unk20[0] = 0;
            gCardRequest.unk0 = gSavePort;
            gSaveStep++;
        }
        break;
    case 4:
        gSaveMessages[1] = 0;
        gSaveStep++;
    case 5:
        gSaveMessages[0] = 4;
        Card_Update(gCardRequest);
        if (gCardPort[gSavePort].unk20[0] != 0) {
            gSaveStep++;
        }
        break;
    case 6:
        D_8010D230[1] = 1;
        Menu_ResetChoiceBox(0);
        gSaveStep++;
    case 7:
        Card_Update(gCardRequest);
        if (SV_PAUSED) {
            break;
        }
        if (gCardPort[gSavePort].unk0 == 3 || gCardPort[gSavePort].unk20[2] != 0) {
            gSaveMessages[0] = 4;
            gSaveMessages[1] = 0;
            SV_PANELS(0, 0)
            Menu_ResetChoiceBox(0);
            break;
        }
        if (gCardPort[gSavePort].unk0 == 1 && gCardPort[gSavePort].unk18 == 0) {
            gSaveMessages[0] = 3;
            gSaveMessages[1] = 1;
            SV_PANELS(0, 0)
            Menu_ResetChoiceBox(0);
            if (gPadPressed & SV_PAD_ANY) {
                gSaveStep = 0;
            }
            break;
        }
        if (gCardPort[gSavePort].unk0 == 2) {
            gSaveMessages[0] = 6;
            gSaveMessages[1] = 1;
            SV_PANELS(0, 0)
            Menu_ResetChoiceBox(0);
            if (gPadPressed & SV_PAD_ANY) {
                gSaveStep = 0;
            }
            break;
        }
        if (gCardPort[gSavePort].unk4 == 4) {
            gSaveMessages[0] = 7;
            gSaveMessages[1] = 0;
            SV_PANELS(0, 0)
            if (gChoiceBox.unk8 != 0) {
                if (gPadPressed & 0x5000) {
                    Snd_PlaySe(0);
                    D_8010D230[1]++;
                } else if (gPadPressed & SM_PAD_OK) {
                    Snd_PlaySe(1);
                    if (D_8010D230[1] == 0) {
                        gSaveStep = 0x14;
                    } else {
                        gSaveStep = 0;
                    }
                } else if (gPadPressed & SM_PAD_BACK) {
                    Snd_PlaySe(4);
                    gSaveStep = 0;
                }
            }
            D_8010D230[1] &= 1;
            Menu_DrawChoiceBox(D_8010D230[1], 0, 2);
            break;
        }
        if (gSession[0].unk40 == 0) {
            i = 0;
            for (j = 0; j < gCardPort[gSavePort].unk18; j++) {
                if (strncmp(&gCardDir[gSavePort][j], gSession[0].unk4C, 0x11) == 0) {
                    i++;
                }
            }
            if (i == 0) {
            D_8010D230[0] = Card_CountBlocks(gCardPort[gSavePort].unk18, gCardDir[gSavePort]);
            if (D_8010D230[0] >= 0xF) {
                for (j = 0; j < gCardPort[gSavePort].unk18; j++) {
                    if (strncmp(&gCardDir[gSavePort][j], gSaveFilePrefix, 0xC) == 0) {
                        i++;
                    }
                }
                if (i > 0) {
                    gSaveStep = 0x1F;
                    break;
                }
                gSaveMessages[0] = 0xA;
                gSaveMessages[1] = 1;
                if (gPadPressed & SV_PAD_ANY) {
                    Snd_PlaySe(4);
                    gSaveStep = 0;
                }
                break;
            }
            if (gChoiceBox.unk8 != 0) {
                if (gPadPressed & 0x5000) {
                    Snd_PlaySe(0);
                    D_8010D230[1]++;
                } else if (gPadPressed & SM_PAD_OK) {
                    Snd_PlaySe(1);
                    if (D_8010D230[1] == 0) {
                        t = gSession[0].unk40;
                        gSession[0].unk40 = 1;
                        gSaveStep = 8;
                        gSaveNeedsName = t;
                    } else {
                        gSaveStep = 0;
                    }
                } else if (gPadPressed & SM_PAD_BACK) {
                    Snd_PlaySe(4);
                    gSaveStep = 0;
                }
            }
            gSaveMessages[0] = 0x10;
            gSaveMessages[1] = 1;
            D_8010D230[1] &= 1;
            Menu_DrawChoiceBox(D_8010D230[1], 0, 2);
            break;
            } else {
                gSaveMessages[0] = 1;
                gSaveMessages[1] = 0;
            }
        } else {
            D_8010D230[0] = Card_CountBlocks(gCardPort[gSavePort].unk18, gCardDir[gSavePort]);
            if (D_8010D230[0] >= 0xF) {
                i = 0;
                for (j = 0; j < gCardPort[gSavePort].unk18; j++) {
                    if (strncmp(&gCardDir[gSavePort][j], gSaveFilePrefix, 0xC) == 0) {
                        i++;
                    }
                }
                if (i > 0) {
                    gSaveStep = 0x1F;
                    break;
                }
                gSaveMessages[0] = 0xB;
                gSaveMessages[1] = 1;
                Menu_ResetChoiceBox(0);
                if (gPadPressed & SV_PAD_ANY) {
                    Snd_PlaySe(4);
                    gSaveStep = 0;
                }
                break;
            }
            gSaveMessages[0] = 2;
            gSaveMessages[1] = 0;
        }
        if (gCardPort[gSavePort].unk0 == 3) {
            break;
        }
        if (gChoiceBox.unk8 != 0) {
            if (gPadPressed & 0x5000) {
                Snd_PlaySe(0);
                D_8010D230[1]++;
            } else if (gPadPressed & SM_PAD_OK) {
                Snd_PlaySe(1);
                if (D_8010D230[1] == 0) {
                    gSaveStep++;
                } else {
                    gSaveStep = 0;
                }
            } else if (gPadPressed & SM_PAD_BACK) {
                Snd_PlaySe(4);
                gSaveStep = 0;
            }
        }
        D_8010D230[1] &= 1;
        Menu_DrawChoiceBox(D_8010D230[1], 0, 2);
        break;
    case 8:
        gSaveMessages[0] = 0xC;
        gSaveMessages[1] = 0;
        D_8010D230[2] = 0;
        gSaveStep++;
    case 9:
        Card_Update(gCardRequest);
        if (++D_8010D230[2] < 2) {
            break;
        }
        gSaveStep++;
        break;
    case 10:
        gSave[0].magic[0] = 0x53;
        gSave[0].magic[1] = 0x43;
        gSave[0].magic[2] = 0x13;
        gSave[0].magic[3] = 1;
        memcpy(gSave[0].title, gSaveTitleStart, SV_TITLE_LEN);
#ifdef VERSION_JP
        strcat(gSave[0].title, gSaveTitleEnd);
#endif
        strcat(gSave[0].title, gSaveTitleName[0]);
        bzero(gSave[0].unk44, 0x1C);
        memcpy(gSave[0].clut, gSaveIcons[0].clut, sizeof(gSave[0].clut));
        memcpy(gSave[0].icon[0], gSaveIcons[0].image, sizeof(gSave[0].icon[0]));
        memcpy(gSave[0].icon[1], gSaveIcons[1].image, sizeof(gSave[0].icon[1]));
        memcpy(gSave[0].icon[2], gSaveIcons[2].image, sizeof(gSave[0].icon[2]));
        if (gSession[0].unk40 == 0) {
            gCardRequest.unk0 = gSavePort;
            strcpy(gCardRequest.unk4, (char *)gSession[0].unk0 + 0x4C);
            gCardRequest.unk20 = (u8 *)&gSave[0];
            gCardRequest.unk24 = 0;
            gCardRequest.unk28 = SV_SIZE;
            gCardPort[gSavePort].unk1C = 2;
            gCardPort[gSavePort].unk20[1] = 0;
            printf(gSaveContinueDebugText);
        } else {
            gCardRequest.unk0 = gSavePort;
            if (gSaveNeedsName == 0) {
                strcpy(gCardRequest.unk4, (char *)gSession[0].unk0 + 0x4C);
                gCardRequest.unk20 = (u8 *)&gSave[0];
                gCardRequest.unk24 = 0;
                gCardRequest.unk28 = SV_SIZE;
                gCardPort[gSavePort].unk1C = 1;
                gCardPort[gSavePort].unk20[1] = 8;
                printf(gSaveNewContinueDebugText);
            } else {
                memcpy(name, gSaveFilePrefix, 13);
                j = (u8)gSession[0].unk44 >> 4;
                strcat(name, gSaveNameDigits[j]);
                j = gSession[0].unk44;
                j &= 0xF;
                strcat(name, gSaveNameDigits[j]);
                j = (u8)gSession[0].unk48 >> 4;
                strcat(name, gSaveNameDigits[j]);
                j = gSession[0].unk48;
                j &= 0xF;
                strcat(name, gSaveNameDigits[j]);
                /* REFACTOR(count): cpo, the copy cp = cpo and the reassignment
                   cp = gCardPort in the inner loop all hold gCardPort. They give
                   retail's registers (initial test in fp, inner test in s5) and
                   keep the gCardDir base out of the outer preheader. */
                cpo = gCardPort;
                for (i = 0; i < 0xF; i++) {
                    strcpy(name2, name);
                    strncat(name2, gSaveNameDigits[i], 1);
                    printf(gSaveFileNameFormat, name2);
                    n = 0;
                    cp = cpo;
                    for (j = 0; j < cp[gSavePort].unk18; j++) {
                        cp = gCardPort;
                        if (strncmp(&gCardDir[gSavePort][j], name2, 0x11) == 0) {
                            n++;
                        }
                    }
                    printf(gSaveNameCountFormat, n);
                    if (n == 0) {
                        break;
                    }
                }
                printf(gSaveFileNameFormat, name2);
                strcpy(gCardRequest.unk4, name2);
                gCardRequest.unk20 = (u8 *)&gSave[0];
                gCardRequest.unk28 = SV_SIZE;
                gCardRequest.unk24 = 0;
                gCardPort[gSavePort].unk1C = 1;
                gCardPort[gSavePort].unk20[1] = 8;
                strcpy(gSession[0].unk4C, name2);
                printf(gSaveNewNewDebugText);
            }
        }
        p = (u8 *)&gSave[0];
        gSaveSum = 0;
        for (j = 0; j < gCardRequest.unk28 - 1; j++) {
            gSaveSum += *p++;
        }
        *p = gSaveSum;
        printf(gSaveSumFormat, gSaveSum, *p);
        printf(gSaveFileNameFormat, gCardRequest.unk4);
        printf(gSaveNameCountFormat, SV_SIZE);
        gSaveCardDone = 0;
        gCardPort[gSavePort].unkC = 8;
        gSaveStep++;
    case 11:
        Card_Update(gCardRequest);
        switch (gCardPort[gSavePort].unk20[1]) {
        case 0:
            switch (gCardPort[gSavePort].unkC) {
            case 0:
                if (gCardPort[gSavePort].unk20[2] == 0) {
                    gSaveCardDone = 1;
                }
                break;
            case 8:
                gSaveMessages[0] = 0xC;
                gSaveMessages[1] = 0;
                break;
            default:
                gSaveCardDone = 1;
                break;
            }
            break;
        case 8:
            gSession[0].unk40 = 0;
            gSaveNeedsName = 0;
            break;
        default:
            gSaveCardDone = 1;
            break;
        }
        if (gSaveCardDone == 0) {
            break;
        }
        if (gCardPort[gSavePort].unkC != 0) {
            gSaveStep = 0x1E;
            break;
        }
        gSession[0].unk40 = 0;
        gSaveNeedsName = 0;
        gSaveStep++;
        break;
    case 12:
        gCardRequest.unk0 = gSavePort;
        strcpy(gCardRequest.unk4, gSession[0].unk4C);
        gCardRequest.unk20 = (u8 *)&gSave[0];
        gCardRequest.unk24 = 0x1000;
        gCardRequest.unk28 = SV_SIZE;
        gCardPort[gSavePort].unk1C = 2;
        gCardPort[gSavePort].unk20[1] = 0;
        p = (u8 *)&gSave[0];
        gSaveSum = 0;
        for (j = 0; j < gCardRequest.unk28 - 1; j++) {
            gSaveSum += *p++;
        }
        *p = gSaveSum;
        printf(gSaveSumFormat, gSaveSum, *p);
        printf(gSaveFileNameFormat, gCardRequest.unk4);
        printf(gSaveNameCountFormat, SV_SIZE);
        gSaveCardDone = 0;
        gCardPort[gSavePort].unkC = 8;
        gSaveStep++;
    case 13:
        Card_Update(gCardRequest);
        switch (gCardPort[gSavePort].unk20[1]) {
        case 0:
            switch (gCardPort[gSavePort].unkC) {
            case 0:
                if (gCardPort[gSavePort].unk20[2] == 0) {
                    gSaveCardDone = 1;
                }
                break;
            case 8:
                gSaveMessages[0] = 0xC;
                gSaveMessages[1] = 0;
                break;
            default:
                gSaveCardDone = 1;
                break;
            }
            break;
        case 8:
            break;
        default:
            gSaveCardDone = 1;
            break;
        }
        if (gSaveCardDone == 0) {
            break;
        }
        if (gCardPort[gSavePort].unkC != 0) {
            gSaveStep = 0x1E;
            break;
        }
        gSaveStep = 0x64;
        gSession[0].unk40 = 0;
        break;
    case 20:
        gSaveCardDone = 0;
        gCardPort[gSavePort].unk1C = 4;
        gCardPort[gSavePort].unk10 = 8;
        gSaveStep++;
    case 21:
        Card_Update(gCardRequest);
        if (SV_PAUSED) {
            break;
        }
        switch (gCardPort[gSavePort].unk10) {
        case 0:
            if (gCardPort[gSavePort].unk20[2] == 0) {
                gSaveMessages[0] = 8;
                gSaveMessages[1] = 0;
                gSaveCardDone = 1;
            }
            break;
        case 3:
        case 8:
            gSaveMessages[0] = 0xF;
            gSaveMessages[1] = 0;
            break;
        default:
            gSaveMessages[0] = 9;
            gSaveMessages[1] = 1;
            gSaveCardDone = 1;
            break;
        }
        if (gSaveCardDone == 0) {
            break;
        }
        if (gCardPort[gSavePort].unk0 == 1 && gCardPort[gSavePort].unk18 == 0) {
            gSaveStep = 6;
            break;
        }
        if (gPadPressed & SV_PAD_ANY) {
            Snd_PlaySe(1);
            gSaveStep = 2;
        }
        break;
    case 30:
        if (SV_PAUSED) {
            break;
        }
        gSaveMessages[0] = 0xD;
        gSaveMessages[1] = 1;
        SV_PANELS(0, 0)
        if (gPadPressed & SV_PAD_ANY) {
            Snd_PlaySe(4);
            gSaveStep = 2;
        }
        break;
    case 31:
        gSaveMessages[0] = 4;
        gSaveMessages[1] = 0;
        gSaveRetried = 0;
        gSaveStep++;
        break;
    case 32:
        i = 0;
        gCardRequest.unk0 = gSavePort;
        for (j = 0; j < gCardPort[gSavePort].unk18; j++) {
            if (strncmp(&gCardDir[gSavePort][j], gSaveFilePrefix, 0xC) == 0) {
                gCardFileDirIndex[gSavePort][i++] = j;
            }
        }
        gSaveFileCount = i;
        gSaveFileIndex = 0;
        gSaveStep++;
    case 33:
        if (gSaveFileCount == 0) {
            gSaveStep = 6;
            break;
        }
        gSaveStep++;
    case 34:
        gCardRequest.unk0 = gSavePort;
        strcpy(gCardRequest.unk4,
                      (char *)&gCardDir[gSavePort][gCardFileDirIndex[gSavePort][gSaveFileIndex]]);
        gCardRequest.unk24 = 0x200;
        gCardRequest.unk28 = 0x80;
        gCardRequest.unk20 = (u8 *)&gCardFileInfo[gSavePort][gSaveFileIndex];
        gCardPort[gSavePort].unk1C = 3;
        gCardPort[gSavePort].unk8 = 8;
        gSaveStep++;
    case 35:
        Card_Update(gCardRequest);
        switch (gCardPort[gSavePort].unk8) {
        case 0:
            if (++gSaveFileIndex >= gSaveFileCount) {
                gSaveStep++;
            } else {
                gSaveStep = 0x22;
            }
            break;
        case 8:
            break;
        default:
            if (gSaveRetried == 0) {
                gSaveRetried = 1;
                gSaveStep = 0x20;
            } else {
                gSaveStep = 0x2A;
            }
            break;
        }
        if (gCardPort[gSavePort].unk0 == 3 || gCardPort[gSavePort].unk0 == 1) {
            gSaveStep = 6;
        }
        break;
    case 36:
        gSaveMessages[0] = -1;
        gSaveMessages[1] = -1;
        gSaveListCursor[0] = 0;
        gSaveListCursor[1] = 0;
        gSaveStep++;
    case 37:
        Card_Update(gCardRequest);
        if (gCardPort[gSavePort].unk0 == 1 && gCardPort[gSavePort].unk18 == 0) {
            gSaveStep = 6;
        } else if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            gSaveStep++;
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gSaveStep = 0;
        } else {
            Menu_MoveListCursor(6, gPadRepeat, gSaveFileCount, &gSaveListCursor[0], &gSaveListCursor[1]);
        }
#ifdef VERSION_JP
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        Save_DrawFileInfo(gSavePort);
        j = 2;
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x40, 0x40, 0x40);
        SMOOTH_PULSE(11, 0);
        GsSortBoxFill(&gBoxes[j], &gOt0[gActiveBuffer], 4);
        t2 = gSaveFileCount - gSaveListCursor[1];
        rows = 6;
        if (t2 < 7) {
            rows = t2;
        }
        for (i = gSaveListCursor[1]; i < gSaveListCursor[1] + rows; i++) {
            for (j = 0; j < 6; j++) {
                Text_DrawGlyph(gCardFileInfo[gSavePort][i].unk0[j], j * 12 + 0x20,
                               (i - gSaveListCursor[1]) * 16 + 0x70, 3);
            }
        }
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(gSaveSlotLabel[j], j * 8 + 0x30, 0x58, 3);
        }
        Sprite_Set(0, 0, 0x312, 0x100, 0, 0x50, 0x58, 8, 0x10, 0, 0, 0x380, 0x1E4);
        gSprites[0].u = gDigitRects[1][0];
        gSprites[0].v = gDigitRects[1][2];
        GsSortSprite(&gSprites[0], &gOt0[gActiveBuffer], 3);
        if (gSaveListCursor[1] > 0) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x40, 0x68, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 3);
        }
        if (gSaveListCursor[1] + 6 <= gSaveFileCount - 1) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x40, 0xD0, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 3);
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
        gBoxes[j].y = gSaveListCursor[0] * 16 - 8;
        gBoxes[j].r = n;
        gBoxes[j].g = n;
        gBoxes[j].b = n;
        SMOOTH_PULSE(10, gSaveListCursor[0]);
        GsSortBoxFill(&gBoxes[1], &gOt0[gActiveBuffer], 4);
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 0xF; j++) {
                Text_DrawGlyph(gSaveNoSpaceText[i][j], j * 12 + 0x80, i * 16 + 0x20, 0x20001);
            }
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 0xF; j++) {
                Text_DrawGlyph(gSavePickFileText[i][j], j * 12 + 0x80, i * 16 + 0x58, 0x20001);
            }
        }
        Box_Set(3, 0x60000000, -0xA0, -0x78, 0x140, 0x8C, 0x96, 0x32, 0);
        GsSortBoxFill(&gBoxes[3], &gOt3[gActiveBuffer], 0);
        break;
#else
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        SV_PANELS(1, 1)
        break;
#endif
    case 38:
#ifndef VERSION_JP
        gSaveMessages[3] = 0;
#endif
        gSaveStep++;
    case 39:
        Card_Update(gCardRequest);
        if (gCardPort[gSavePort].unk0 == 3 || gCardPort[gSavePort].unk0 == 1) {
            gSaveStep = 6;
        } else if (gPadPressed & SM_PAD_OK) {
            Snd_PlaySe(1);
            gSaveStep++;
        } else if (gPadPressed & SM_PAD_BACK) {
            Snd_PlaySe(4);
            gSaveStep = 0x25;
        }
#ifdef VERSION_JP
        Save_DrawFileInfo(gSavePort);
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x96, 0x32, 0);
        t1 = gFrameCount * 8;
        i = t1 & 0xFF;
        j = 2;
        if (t1 & 0x80) {
            n = 0x11F - i;
        } else {
            n = i + 0x20;
        }
        gBoxes[j].r = n;
        gBoxes[j].g = n;
        gBoxes[j].b = n;
        SMOOTH_PULSE(11, 0);
        GsSortBoxFill(&gBoxes[j], &gOt0[gActiveBuffer], 4);
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 0xF; j++) {
                Text_DrawGlyph(gSaveOverwriteText[i][j], j * 12 + 0x80, i * 16 + 0x20, 0x20001);
            }
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 0xF; j++) {
                Text_DrawGlyph(gSaveOverwriteKeepCardText[i][j], j * 12 + 0x80, i * 16 + 0x58, 0x20001);
            }
        }
        Box_Set(3, 0x60000000, -0xA0, -0x78, 0x140, 0x8C, 0x96, 0x32, 0);
        GsSortBoxFill(&gBoxes[3], &gOt3[gActiveBuffer], 0);
        break;
#else
        gSaveMessages[2] = 2;
        break;
#endif
    case 40:
        gCardRequest.unk0 = gSavePort;
        strcpy(gCardRequest.unk4,
                      (char *)&gCardDir[gSavePort][gCardFileDirIndex[gSavePort][gSaveListCursor[0] + gSaveListCursor[1]]]);
        gCardRequest.unk20 = (u8 *)&gSave[0];
        gCardRequest.unk24 = 0;
        gCardRequest.unk28 = SV_SIZE;
        gCardPort[gSavePort].unk1C = 7;
        gCardPort[gSavePort].unk20[1] = 8;
#ifdef VERSION_JP
        gSaveMessages[0] = 0xC;
        gSaveMessages[1] = 0;
#endif
        gSaveStep++;
    case 41:
        Card_Update(gCardRequest);
        if (SV_PAUSED) {
            break;
        }
#ifndef VERSION_JP
        gSaveMessages[0] = 0xC;
        gSaveMessages[1] = 0;
        SV_PANELS(0, 0)
#endif
        if (gCardPort[gSavePort].unk20[1] == 0) {
            if (gCardPort[gSavePort].unk20[2] != 0) {
                break;
            }
            t = gSession[0].unk40;
            gSession[0].unk40 = 1;
            gSaveStep = 8;
            gSaveNeedsName = t;
        } else if (gCardPort[gSavePort].unk20[1] != 8) {
            printf(gSaveDeleteFailedDebugText);
            gSaveStep = 0x1E;
        }
        break;
    case 42:
        if (SV_PAUSED) {
            break;
        }
        gSaveMessages[0] = 0x21;
        gSaveMessages[1] = 1;
        SV_PANELS(0, 0)
        if (gPadPressed & SV_PAD_ANY) {
            Snd_PlaySe(4);
            gSaveStep = 2;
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
        gSaveStep++;
    default:
        gSaveMessages[0] = 0xE;
        gSaveMessages[1] = 1;
#ifndef VERSION_JP
        if (gPadPressed & 0xC0) {
            Snd_PlaySe(1);
            gSmScene.w = 0x10002;
        }
#endif
        break;
    }
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    if (gSaveMessages[0] != -1) {
        msg = gSaveMessageTexts[gSaveMessages[0]];
        for (i = 0; i < 3; i++) {
            for (j = 0; j < SV_MSG_COLS; j++) {
                Text_DrawGlyph(*(s16 *)((u8 *)msg + j * 2 + i * (SV_MSG_COLS * 2)), j * SV_COL_W + 8, i * 16 + 0x90, 3);
            }
        }
    }
    if (gSaveMessages[1] == 0) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < SV_COLS; j++) {
                Text_DrawGlyph(gSaveKeepCardText[i][j], j * SV_COL_W + 8, i * 16 + 0xC0, 3);
            }
        }
    }
#ifndef VERSION_JP
    if (gSaveMessages[2] != 0) {
        Save_DrawFileInfo(gSavePort);
        j = 2;
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x80, 0x80, 0x80);
        if (gSaveMessages[2] == j) {
            t1 = gFrameCount * 8;
            i = t1 & 0xFF;
            if (t1 & 0x80) {
                n = 0x11F - i;
            } else {
                n = i + 0x20;
            }
            gBoxes[j].r = n;
            gBoxes[j].g = n;
            gBoxes[j].b = n;
        }
        SMOOTH_PULSE(11, 0);
        GsSortBoxFill(&gBoxes[j], &gOt0[gActiveBuffer], 4);
    }
    if (gSaveMessages[2] == 2) {
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 0x16; j++) {
                Text_DrawGlyph(gSaveOverwriteText[i][j], j * 8 + 0x78, i * 16 + 0x20, 0x20001);
            }
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 0x16; j++) {
                Text_DrawGlyph(gSaveOverwriteKeepCardText[i][j], j * 8 + 0x78, i * 16 + 0x58, 0x20001);
            }
        }
    }
    if (gSaveMessages[3] != 0) {
        t2 = gSaveFileCount - gSaveListCursor[1];
        rows = 6;
        if (t2 < 7) {
            rows = t2;
        }
        for (i = gSaveListCursor[1]; i < gSaveListCursor[1] + rows; i++) {
            for (j = 0; j < 10; j++) {
                Text_DrawGlyph(gCardFileInfo[gSavePort][i].unk0[j], j * 8 + 0x18,
                               (i - gSaveListCursor[1]) * 16 + 0x70, 3);
            }
        }
        for (j = 0; j < 4; j++) {
            Text_DrawGlyph(gSaveSlotLabel[j], j * 8 + 0x28, 0x58, 3);
        }
        Sprite_Set(0, 0, 0x312, 0x100, 0, 0x50, 0x58, 8, 0x10, 0, 0, 0x380, 0x1E4);
        gSprites[0].u = gDigitRects[1][0];
        gSprites[0].v = gDigitRects[1][2];
        GsSortSprite(&gSprites[0], &gOt0[gActiveBuffer], 3);
        if (gSaveListCursor[1] > 0) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x3C, 0x68, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 3);
        }
        if (gSaveListCursor[1] + 6 <= gSaveFileCount - 1) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x3C, 0xD0, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
            GsSortSprite(&gSprites[1], &gOt0[gActiveBuffer], 3);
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
        gBoxes[j].y = gSaveListCursor[0] * 16 - 8;
        gBoxes[j].r = n;
        gBoxes[j].g = n;
        gBoxes[j].b = n;
        SMOOTH_PULSE(10, gSaveListCursor[0]);
        GsSortBoxFill(&gBoxes[1], &gOt0[gActiveBuffer], 4);
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (i = 0; i < 3; i++) {
            for (j = 0; j < 0x16; j++) {
                Text_DrawGlyph(gSaveNoSpaceText[i][j], j * 8 + 0x78, i * 16 + 0x20, 0x20001);
            }
        }
        for (i = 0; i < 2; i++) {
            for (j = 0; j < 0x16; j++) {
                Text_DrawGlyph(gSavePickFileText[i][j], j * 8 + 0x78, i * 16 + 0x58, 0x20001);
            }
        }
    }
    if (gSaveMessages[2] != 0 || gSaveMessages[3] != 0) {
        Box_Set(3, 0x60000000, -0xA0, -0x78, 0x140, 0x8C, 0x96, 0x32, 0);
        GsSortBoxFill(&gBoxes[3], &gOt3[gActiveBuffer], 0);
    }
#endif
    GsSortBoxFill(gBoxes, &gOt2[gActiveBuffer], 0);
    for (j = 0; j < 2; j++) {
        GsSortSprite(&gSprites[j + 8], &gOt3[gActiveBuffer], 0);
    }
}
