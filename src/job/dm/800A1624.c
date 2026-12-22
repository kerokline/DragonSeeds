#include "common.h"

/* JP (JP disc): the save is smaller (0xD80 bytes), the text rows have other
   lengths and glyphs 12 pixels wide, the pad masks are other, and there is no
   pause flag. States 10, 12, 14 and 16 draw the panels in the state. On US the
   panels are drawn after the switch, and gLoadGameMessage[2] and D_800C2564 select
   them. */
#ifdef VERSION_JP
#define SAVE_SIZE 0xD80
#define SAVE_TAG 0xD73
#define TEXT_SIZE 0x11
#define TAG_SIZE 4
#define NAME_OFFSET 0x28
#define NAME_SIZE 0x10
#define PAD_OK 0x20
#define PAD_BACK 0x40
#define BLANK_TEXT D_8009DCAC /* JP has one copy of this text, US has two */
#define GLYPH_W 12
#define ROW_X 0x80
#define MSG_LEN 15
#define HELP_LEN 15
#define ASK_LEN 18
#define ASK_X 0x34
#define MSG_KIND gLoadGameMessage[1]
#define DRAW_STATE gDmSteps[0]
#else
#define SAVE_SIZE 0x1000
#define SAVE_TAG 0xFE3
#define TEXT_SIZE 0x17
#define TAG_SIZE 8
#define NAME_OFFSET 0x1E
#define NAME_SIZE 20
#define PAD_OK 0x40
#define PAD_BACK 0x10
#define BLANK_TEXT D_8009D9BC
#define GLYPH_W 8
#define ROW_X 0x78
#define MSG_LEN 24
#define HELP_LEN 24
#define ASK_LEN 26
#define ASK_X 0x38
#define MSG_KIND D_800C255C
#define DRAW_STATE D_800C2568
#endif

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
    s32 unk0;
    char unk4[0x1C];
    void *unk20;
    s32 unk24;
    s32 unk28;
} D_8008D800_t;

typedef struct {
    u8 unk0[0x28];
} Entry28;

typedef struct {
    u8 unk0[0x24];
} Sprite;

typedef struct {
    u8 pad0[0xE];
    u8 unkE;
    u8 unkF;
    u8 pad10[0x24 - 0x10];
} Sprite2;

typedef struct {
    u8 pad0[0x6];
    s16 unk6;
    u8 pad8[0x4];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 padF;
} Poly;

typedef struct {
    s32 unk0[5];
} S20;

typedef struct {
    char s[TEXT_SIZE];
} Str17;

typedef struct {
    char s[TAG_SIZE];
} Str8;

typedef struct {
    char s[4];
} Str4;

typedef struct {
    u8 unk0[SAVE_TAG];
    Str4 unkFE3;
    Str8 unkFE7;
    u8 padFEF[SAVE_SIZE - (SAVE_TAG + 4 + TAG_SIZE)];
} Save;

extern s16 D_8008A952;
extern s32 gDmModeState;
extern s32 gDmSteps[];
extern s32 gTitleGlowFrame;
extern s32 gLoadGameMessage[4];
extern s32 D_800C255C;
extern s32 D_800C2560;
extern s32 D_800C2564;
extern s32 D_800C2568;
extern s32 D_800C256C;
extern s32 D_800C2570;
extern s32 gDmVars[15];
extern D_8008D770_t gCardPort[];
extern D_8008D800_t gCardRequest;
extern Entry28 gCardDir[][15];
extern s32 D_800920A0[][15];
extern s16 D_800922F0[][15][64];
extern Save gSave[];
extern s32 D_800863A0;
extern char D_800863AC[];
extern Str17 D_8008A858;
extern Str8 gOptions;
extern Str4 gSoundOptions;
extern char D_8009D964[];
extern char D_8009D9B0[];
extern Str17 BLANK_TEXT;
extern char D_8009D9D4[];
extern char D_8009D9E4[];
extern char D_8009D9F4[];
extern char D_8009DA04[];
extern char D_8009DA10[];
extern char D_8009DA20[];
extern char D_8009DA30[];
extern char D_8009DA40[];
extern s32 gPadPressed;
extern s32 gPadRepeat;
extern s16 D_8008A756;
extern u8 gNowLoading;
extern s32 gFrameCount;
extern s32 gMode;
extern s32 D_800AFCA4;
extern s32 gPadPaused;
extern u8 gTitleItemRects[];
extern Sprite D_80092248[];
extern Sprite D_800922B4[];
extern Sprite2 gSprites[];
extern Poly gBoxes[];
extern s16 D_800972FC;
extern S20 gOt2[];
extern S20 gOt3[];
extern S20 gOt0[];
extern s16 *D_800B09F4[];
extern s16 D_800B092C[][HELP_LEN];
extern s16 D_800B098C[][ASK_LEN];
extern s16 D_800B0AEC[];
extern u8 D_800B0AF4[];

s32 Card_Sync(void);
void Card_Update(D_8008D800_t arg0);
void func_8004A140(char *, ...);
s32 func_80049FE0(void *, char *, s32);
void func_80049ED0(char *, void *);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Mem_Clear(void *, s32);
void Snd_PlaySe(s32);
void Menu_MoveListCursor(s32, s32, s32, s32 *, s32 *);
void Title_DrawItemFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void LoadGame_DrawSaveInfo(s32);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Box_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80035610(void *, S20 *, s32);
void func_80035360(void *, S20 *, s32);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x800A1624 (JOB/DM.X) */
void LoadGame_Run(void) {
    s32 i;
    s32 j;
    s32 port;
    s32 n;
    u8 sum;
    u8 b;
    s32 m;
    s32 x;
    s32 c;
    s16 *tbl;
    u8 *p;

    if (D_8008A952 != 0) {
        for (i = 14; i >= 0; i--) {
            gDmVars[i] = 0;
        }
        gDmSteps[0] = 0;
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        Mem_Clear(&gSave[0], SAVE_SIZE);
        Mem_Clear(&gSave[1], SAVE_SIZE);
        gCardPort[0].unk1C = 8;
        gCardPort[1].unk1C = 8;
        D_800863A0 = 0;
        D_8008A952 = 0;
    }
    port = 0;
    switch (gDmSteps[0]) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gLoadGameMessage[0] = 0;
        gLoadGameMessage[1] = 0;
#ifndef VERSION_JP
        gLoadGameMessage[2] = 0;
        gLoadGameMessage[3] = 0;
#endif
        gDmSteps[0]++;
    case 1:
        if (Card_Sync() == -1) {
            gCardPort[port].unk20 = 0;
            gCardRequest.unk0 = port;
            gDmSteps[0]++;
        }
        gLoadGameMessage[0] = 0;
        gLoadGameMessage[1] = 0;
        break;
    case 2:
        Card_Update(gCardRequest);
        gLoadGameMessage[0] = 0;
        gLoadGameMessage[1] = 0;
        if (gCardPort[port].unk20 != 0) {
            gDmSteps[0]++;
        }
        break;
    case 3:
        D_800C2570 = 0;
        D_800C256C = 0;
        gDmSteps[0]++;
    case 4:
        Card_Update(gCardRequest);
#ifndef VERSION_JP
        if (gPadPaused != 0) {
            break;
        }
#endif
        if (gCardPort[port].unk0 == 3 || gCardPort[port].unk28 != 0) {
            gLoadGameMessage[0] = 0;
            gLoadGameMessage[1] = 0;
#ifndef VERSION_JP
            gLoadGameMessage[2] = 0;
            gLoadGameMessage[3] = 0;
#endif
        } else if (gCardPort[port].unk0 == 1 && gCardPort[port].unk18 == 0) {
            gLoadGameMessage[0] = 1;
            gLoadGameMessage[1] = 1;
#ifndef VERSION_JP
            gLoadGameMessage[2] = 0;
            gLoadGameMessage[3] = 0;
#endif
            if (gPadPressed & (PAD_OK | PAD_BACK)) {
                Snd_PlaySe(4);
                gDmSteps[0] = 0x14;
            }
        } else if (gCardPort[port].unk0 == 2) {
            gLoadGameMessage[0] = 2;
            gLoadGameMessage[1] = 1;
#ifndef VERSION_JP
            gLoadGameMessage[2] = 0;
            gLoadGameMessage[3] = 0;
#endif
            if (gPadPressed & (PAD_OK | PAD_BACK)) {
                Snd_PlaySe(4);
                gDmSteps[0] = 0x14;
            }
        } else if (gCardPort[port].unk4 == 4) {
            gLoadGameMessage[0] = 3;
            gLoadGameMessage[1] = 1;
#ifndef VERSION_JP
            gLoadGameMessage[2] = 0;
            gLoadGameMessage[3] = 0;
#endif
            if (gPadPressed & (PAD_OK | PAD_BACK)) {
                Snd_PlaySe(4);
                gDmSteps[0] = 0x14;
            }
        } else {
            gDmSteps[0]++;
#ifndef VERSION_JP
            gLoadGameMessage[2] = 0;
            gLoadGameMessage[3] = 0;
#endif
        }
        break;
    case 5:
        j = 0;
        gCardRequest.unk0 = port;
        for (i = 0; i < gCardPort[port].unk18; i++) {
            if (func_80049FE0(&gCardDir[port][i], D_8009D964, 12) == 0) {
                D_800920A0[port][j] = i;
                j++;
            }
        }
        gDmVars[3] = j;
        gDmVars[1] = 0;
        gDmVars[2] = 0;
        gDmSteps[0]++;
    case 6:
        if (gDmVars[3] == 0) {
            Card_Update(gCardRequest);
            if (D_800C2570 < 4) {
                func_8004A140(D_8009D9B0, D_800C2570);
                gCardPort[port].unk1C = 5;
                gDmSteps[0] = 4;
                gLoadGameMessage[0] = 0;
                gLoadGameMessage[1] = 0;
                D_800C2570++;
            } else {
                gLoadGameMessage[0] = 3;
                gLoadGameMessage[1] = 1;
            }
            if (gCardPort[port].unk0 == 3 || gCardPort[port].unk0 == 1) {
                gDmSteps[0] = 3;
            }
            if (gPadPressed & (PAD_OK | PAD_BACK)) {
                gDmSteps[0] = 0x14;
            }
            break;
        }
        gDmSteps[0]++;
    case 7:
        gCardRequest.unk0 = port;
        func_80049ED0(gCardRequest.unk4, &gCardDir[port][D_800920A0[port][gDmVars[1]]]);
        gCardRequest.unk24 = 0x200;
        gCardRequest.unk28 = 0x80;
        gCardRequest.unk20 = D_800922F0[port][gDmVars[1]];
        gCardPort[port].unk1C = 3;
        gCardPort[port].unk8[0] = 8;
        gDmSteps[0]++;
    case 8:
        Card_Update(gCardRequest);
        switch (gCardPort[port].unk8[0]) {
        case 0:
            if (++gDmVars[1] >= gDmVars[3]) {
                gDmSteps[0]++;
            } else {
                gDmSteps[0] = 7;
            }
            break;
        case 8:
            break;
        default:
            if (D_800C256C == 0) {
                D_800C256C = 1;
                gDmSteps[0] = 4;
            } else {
                gDmSteps[0] = 0x11;
            }
            break;
        }
        if (gCardPort[port].unk0 == 3 || gCardPort[port].unk0 == 1) {
            gDmSteps[0] = 3;
        }
        break;
    case 9:
        gDmVars[0] = 0;
        gDmVars[1] = 0;
#ifndef VERSION_JP
        if (gPadPaused != 0) {
            break;
        }
#endif
        gDmSteps[0]++;
    case 10:
        Card_Update(gCardRequest);
        Menu_MoveListCursor(6, gPadRepeat, gDmVars[3], &gDmVars[0], &gDmVars[1]);
        gLoadGameMessage[0] = 5;
        gLoadGameMessage[1] = 0;
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
#ifndef VERSION_JP
        gLoadGameMessage[2] = 1;
        gLoadGameMessage[3] = 1;
#else
        LoadGame_DrawSaveInfo(port);
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x40, 0x40, 0x40);
        i = 2;
        func_80035360(&gBoxes[i], &gOt0[D_800972FC], 4);
        m = gDmVars[3] - gDmVars[1];
        n = 6;
        if (m < 7) {
            n = m;
        }
        for (j = gDmVars[1]; j < gDmVars[1] + n; j++) {
            for (i = 0; i < 6; i++) {
                Text_DrawGlyph(D_800922F0[0][port * 15 + j][i], i * 12 + 0x20, (j - gDmVars[1]) * 16 + 0x70, 3);
            }
        }
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(D_800B0AEC[i], i * 8 + 0x30, 0x58, 3);
        }
        Sprite_Set(0, 0, 0x312, 0x100, 0, 0x50, 0x58, 8, 0x10, 0, 0, 0x380, 0x1E4);
        gSprites[0].unkE = D_800B0AF4[4];
        gSprites[0].unkF = D_800B0AF4[6];
        func_80035610(&gSprites[0], &gOt0[D_800972FC], 3);
        if (gDmVars[1] > 0) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x40, 0x68, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
            func_80035610(&gSprites[1], &gOt0[D_800972FC], 3);
        }
        if (gDmVars[1] + 6 <= gDmVars[3] - 1) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x40, 0xD0, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
            func_80035610(&gSprites[1], &gOt0[D_800972FC], 3);
        }
        Box_Set(1, 0x50000000, -0x80, -0x78, 0x48, 0x10, 0x96, 0x32, 0);
        i = 1;
        x = gFrameCount * 8;
        j = x & 0xFF;
        if (x & 0x80) {
            c = 0x11F - j;
        } else {
            c = j + 0x20;
        }
        gBoxes[i].unk6 = gDmVars[0] * 16 - 8;
        gBoxes[i].unkC = c;
        gBoxes[i].unkD = c;
        gBoxes[i].unkE = c;
        func_80035360(&gBoxes[1], &gOt0[D_800972FC], 4);
#endif
        if (gCardPort[port].unk0 == 3 || gCardPort[port].unk0 == 1) {
            gDmSteps[0] = 3;
        }
        if (gPadPressed & PAD_OK) {
            Snd_PlaySe(1);
            gDmSteps[0]++;
        } else if (gPadPressed & PAD_BACK) {
            Snd_PlaySe(4);
            gDmSteps[0] = 0x14;
        }
        break;
    case 11:
#ifndef VERSION_JP
        D_800C2564 = 0;
#endif
        gDmSteps[0]++;
    case 12:
        Card_Update(gCardRequest);
        gLoadGameMessage[0] = 6;
        gLoadGameMessage[1] = 0;
#ifndef VERSION_JP
        gLoadGameMessage[2] = 2;
#else
        LoadGame_DrawSaveInfo(port);
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x96, 0x32, 0);
        i = 2;
        x = gFrameCount * 8;
        j = x & 0xFF;
        if (x & 0x80) {
            c = 0x11F - j;
        } else {
            c = j + 0x20;
        }
        gBoxes[i].unkC = c;
        gBoxes[i].unkD = c;
        gBoxes[i].unkE = c;
        func_80035360(&gBoxes[i], &gOt0[D_800972FC], 4);
#endif
        if (gCardPort[port].unk0 == 3 || gCardPort[port].unk0 == 1) {
            gDmSteps[0] = 3;
        }
        if (gPadPressed & PAD_OK) {
            Snd_PlaySe(1);
            gDmSteps[0]++;
        } else if (gPadPressed & PAD_BACK) {
            Snd_PlaySe(4);
            gDmSteps[0] = 10;
        }
        break;
    case 13:
        gCardRequest.unk0 = port;
        func_80049ED0(gCardRequest.unk4, &gCardDir[port][D_800920A0[port][gDmVars[0] + gDmVars[1]]]);
        gCardRequest.unk20 = gSave;
        gCardRequest.unk24 = 0x1000;
        gCardRequest.unk28 = SAVE_SIZE;
        gCardPort[port].unk1C = 3;
        gCardPort[port].unk8[0] = 8;
        gDmSteps[0]++;
    case 14:
        Card_Update(gCardRequest);
        switch (gCardPort[port].unk8[0]) {
        case 0:
            func_80049ED0(D_800863AC, &gCardDir[port][D_800920A0[port][gDmVars[0] + gDmVars[1]]]);
            D_8008A858 = BLANK_TEXT;
            for (i = 0; i < NAME_SIZE; i++) {
                D_8008A858.s[i] = gSave[0].unk0[i + NAME_OFFSET];
            }
            func_8004A140(D_8009D9D4, D_800863AC);
            func_8004A140(D_8009D9E4, &D_8008A858);
            sum = 0;
            p = gSave[0].unk0;
            for (i = 0; i < gCardRequest.unk28 - 1; i++) {
                sum += *p++;
            }
            b = *p;
            func_8004A140(D_8009D9F4, sum, b);
            if (sum == b) {
                gDmSteps[0] = 0x64;
            } else {
                gDmSteps[0] = 0xF;
            }
            break;
        case 8:
            break;
        default:
            func_8004A140(D_8009DA04);
            gDmSteps[0] = 0xF;
            break;
        }
        gLoadGameMessage[0] = 7;
        gLoadGameMessage[1] = 0;
#ifndef VERSION_JP
        gLoadGameMessage[2] = 1;
#else
        LoadGame_DrawSaveInfo(port);
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x80, 0x80, 0x80);
        i = 2;
        func_80035360(&gBoxes[i], &gOt0[D_800972FC], 4);
#endif
        break;
    case 15:
        gCardRequest.unk0 = port;
        func_80049ED0(gCardRequest.unk4, &gCardDir[port][D_800920A0[port][gDmVars[0] + gDmVars[1]]]);
        gCardRequest.unk20 = gSave;
        gCardRequest.unk28 = SAVE_SIZE;
        gCardRequest.unk24 = 0;
        gCardPort[port].unk1C = 3;
        gCardPort[port].unk8[0] = 8;
        gDmSteps[0]++;
    case 16:
        Card_Update(gCardRequest);
        switch (gCardPort[port].unk8[0]) {
        case 0:
            func_80049ED0(D_800863AC, &gCardDir[port][D_800920A0[port][gDmVars[0] + gDmVars[1]]]);
            D_8008A858 = BLANK_TEXT;
            for (i = 0; i < NAME_SIZE; i++) {
                D_8008A858.s[i] = gSave[0].unk0[i + NAME_OFFSET];
            }
            func_8004A140(D_8009DA10, D_800863AC);
            func_8004A140(D_8009DA20, &D_8008A858);
            sum = 0;
            p = gSave[0].unk0;
            for (i = 0; i < gCardRequest.unk28 - 1; i++) {
                sum += *p++;
            }
            b = *p;
            func_8004A140(D_8009DA30, sum, b);
            if (sum == b) {
                gDmSteps[0] = 0x64;
            } else {
                gDmSteps[0] = 0x11;
            }
            break;
        case 8:
            gLoadGameMessage[0] = 7;
            gLoadGameMessage[1] = 0;
            break;
        default:
            func_8004A140(D_8009DA40);
            gDmSteps[0] = 0x11;
            break;
        }
#ifndef VERSION_JP
        D_800C2560 = 1;
#else
        LoadGame_DrawSaveInfo(port);
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x80, 0x80, 0x80);
        i = 2;
        func_80035360(&gBoxes[i], &gOt0[D_800972FC], 4);
#endif
        break;
    case 17:
#ifndef VERSION_JP
        if (gPadPaused != 0) {
            break;
        }
#endif
        gLoadGameMessage[0] = 4;
        gLoadGameMessage[1] = 1;
#ifndef VERSION_JP
        gLoadGameMessage[2] = 0;
        gLoadGameMessage[3] = 0;
#endif
        if (gPadPressed & (PAD_OK | PAD_BACK)) {
            gDmSteps[0] = 0x14;
        }
        break;
    case 20:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gDmSteps[0]++;
    case 21:
#ifndef VERSION_JP
        if (D_8008A756 != 0 || gPadPaused != 0) {
#else
        if (D_8008A756 != 0) {
#endif
            break;
        }
        gDmSteps[0]++;
        break;
    case 22:
        gDmModeState = 0x10007;
        break;
    case 100:
#ifndef VERSION_JP
        if (gPadPaused != 0) {
            break;
        }
        gLoadGameMessage[2] = 0;
        gLoadGameMessage[3] = 0;
#endif
        Fade_Start(0x10001, 0x20, 0x50000000, 0);
        gDmSteps[0]++;
    case 101:
        if (D_8008A756 != 0) {
            break;
        }
        gNowLoading = 1;
        gDmSteps[0]++;
        break;
    default:
        gOptions = gSave[0].unkFE7;
        gSoundOptions = gSave[0].unkFE3;
        gMode = D_800AFCA4;
        break;
    }
    gTitleGlowFrame++;
    if (gTitleGlowFrame >= 14) {
        gTitleGlowFrame = 0;
    }
    Title_DrawItemFrame(1, 0x20, 0x28, gTitleItemRects[6]);
    Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x20, 0x28, gTitleItemRects[2], gTitleItemRects[3], gTitleItemRects[4], gTitleItemRects[5], 0x3A0, 0x1E0);
    func_80035610(D_80092248, &gOt2[D_800972FC], 0);
    tbl = D_800B09F4[gLoadGameMessage[0]];
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    for (j = 0; j < 3; j++) {
        for (i = 0; i < MSG_LEN; i++) {
            Text_DrawGlyph((&tbl[i])[j * MSG_LEN], i * GLYPH_W + ROW_X, j * 16 + 0x20, 0x20001);
        }
    }
    if (MSG_KIND == 0) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < HELP_LEN; i++) {
                Text_DrawGlyph(D_800B092C[j][i], i * GLYPH_W + ROW_X, j * 16 + 0x58, 0x20001);
            }
        }
    }
#ifndef VERSION_JP
    if (gPadPaused == 0) {
        D_800C2568 = gDmSteps[0];
    }
#endif
    if (DRAW_STATE >= 11 && DRAW_STATE != 0x11 && DRAW_STATE != 0x14 && DRAW_STATE != 0x15 && DRAW_STATE != 0x16) {
        for (j = 0; j < 2; j++) {
            for (i = 0; i < ASK_LEN; i++) {
                Text_DrawGlyph(D_800B098C[j][i], i * GLYPH_W + ASK_X, j * 16 + 0xC0, 0x20001);
            }
        }
    }
#ifndef VERSION_JP
    if (gLoadGameMessage[2] != 0) {
        LoadGame_DrawSaveInfo(port);
        Box_Set(2, 0x50000000, -0x24, 4, 0x98, 0x28, 0x80, 0x80, 0x80);
        i = 2;
        if (gLoadGameMessage[2] == i) {
            x = gFrameCount * 8;
            j = x & 0xFF;
            if (x & 0x80) {
                c = 0x11F - j;
            } else {
                c = j + 0x20;
            }
            gBoxes[i].unkC = c;
            gBoxes[i].unkD = c;
            gBoxes[i].unkE = c;
        }
        func_80035360(&gBoxes[i], &gOt0[D_800972FC], 4);
    }
    if (D_800C2564 != 0) {
        m = gDmVars[3] - gDmVars[1];
        n = 6;
        if (m < 7) {
            n = m;
        }
        for (j = gDmVars[1]; j < gDmVars[1] + n; j++) {
            for (i = 0; i < 10; i++) {
                Text_DrawGlyph(D_800922F0[port][j][i], i * 8 + 0x18, (j - gDmVars[1]) * 16 + 0x70, 3);
            }
        }
        for (i = 0; i < 4; i++) {
            Text_DrawGlyph(D_800B0AEC[i], i * 8 + 0x28, 0x58, 3);
        }
        Sprite_Set(0, 0, 0x312, 0x100, 0, 0x50, 0x58, 8, 0x10, 0, 0, 0x380, 0x1E4);
        gSprites[0].unkE = D_800B0AF4[4];
        gSprites[0].unkF = D_800B0AF4[6];
        func_80035610(&gSprites[0], &gOt0[D_800972FC], 3);
        if (gDmVars[1] > 0) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x3C, 0x68, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
            func_80035610(&gSprites[1], &gOt0[D_800972FC], 3);
        }
        if (gDmVars[1] + 6 <= gDmVars[3] - 1) {
            Sprite_Set(1, 0, 0x300, 0x100, 0, 0x3C, 0xD0, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
            func_80035610(&gSprites[1], &gOt0[D_800972FC], 3);
        }
        Box_Set(1, 0x50000000, -0x8C, -0x78, 0x58, 0x10, 0x96, 0x32, 0);
        i = 1;
        x = gFrameCount * 8;
        j = x & 0xFF;
        if (x & 0x80) {
            c = 0x11F - j;
        } else {
            c = j + 0x20;
        }
        gBoxes[i].unk6 = gDmVars[0] * 16 - 8;
        gBoxes[i].unkC = c;
        gBoxes[i].unkD = c;
        gBoxes[i].unkE = c;
        func_80035360(&gBoxes[1], &gOt0[D_800972FC], 4);
    }
#endif
    func_80035610(D_800922B4, &gOt3[D_800972FC], 1);
}
