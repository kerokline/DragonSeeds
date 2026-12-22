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
    s32 unk20;
    s32 unk24;
} State;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Cursor;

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

#ifdef VERSION_JP
typedef struct {
    s16 name[0xC];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 pad24[0x5C];
} Entry80;
#else
typedef struct {
    s16 name[0x14];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    u8 pad34[0x4C];
} Entry80;
#endif

#ifdef VERSION_JP
/* On JP a slot is 0x72 bytes, and unk6F and unk75 are at 0x5F and 0x65. */
typedef struct {
    u8 unk0;
    u8 pad1[2];
    u8 unk3;
    u8 pad4[0x5B];
    u8 unk6F;
    u8 pad60[5];
    u8 unk75;
    u8 pad66[0xC];
} Slot82;
#else
typedef struct {
    u8 unk0;
    u8 pad1[2];
    u8 unk3;
    u8 pad4[0x6B];
    u8 unk6F;
    u8 pad70[5];
    u8 unk75;
    u8 pad76[0xC];
} Slot82;
#endif

/* The JP save block is 0xD80 bytes, the US one 0x1000. */
#ifdef VERSION_JP
#define TM_SAVE_SIZE 0xD80
typedef struct {
    u8 magic[4];
    char title[0x40];
    u8 pad44[0x1D0];
    s32 unk224;
    u8 pad228[0x11];
    u8 flagsA[100];
    u8 flagsB[78];
    u8 pad2EB[0x35];
    Slot82 slot[17];
    u8 rest[0x2DE];
} SaveHeader;
#else
#define TM_SAVE_SIZE 0x1000
typedef struct {
    u8 magic[4];
    char title[0x40];
    u8 pad44[0x1E0];
    s32 unk224;
    u8 pad228[0x11];
    u8 flagsA[100];
    u8 flagsB[78];
    u8 pad2EB[0x35];
    Slot82 slot[17];
    u8 rest[0x43E];
} SaveHeader;
#endif

typedef struct {
    u8 unk0[0x14];
} S20;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Rgb4;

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

extern s32 gPadPressed;
extern s32 gPad2Pressed;
extern s32 gPadRepeat;
extern s32 gPad2Repeat;
extern State gCardPanels[];
extern D_8008D770_t gCardPort[];
extern D_8008D800_t gCardRequest;
extern s32 gPadPaused;
extern s32 gCardPanelFlags[];
extern s32 gPanelQuitFlags[];
extern s32 gCardBothReady[];
extern s32 D_800AB190[];
extern Cursor gCardListCursors[];
extern s32 D_800920A0[][15];
extern Entry28 gCardDir[][15];
extern Entry80 D_800922F0[][15];
extern char D_800863AC[][0x68];
extern SaveHeader gSave[];
#ifdef VERSION_JP
extern char D_8008A858[][0x12];
#define TM_TITLE_LEN 17
#define TM_TITLE_OFF 0x24
#define TM_TITLE_N 16
#else
extern char D_8008A858[][0x20];
#define TM_TITLE_LEN 23
#define TM_TITLE_OFF 0x1A
#define TM_TITLE_N 20
#endif
/* The strings stay in asm rodata, as in TM func_8009E1E8. C rodata holds
   only the jump table. */
extern char D_8009D754[];
extern char D_8009D764[];
extern char D_8009D77C[];
extern char D_8009D78C[];
extern char D_8009D79C[];
extern char D_8009D7B0[];
extern char D_8009D7BC[];
extern char D_8009D7CC[];
extern char D_8009D7DC[];
extern char D_8009D7EC[];
#ifdef VERSION_JP
extern s16 D_800AA738[][4];
#else
extern s16 D_800AA738[];
#endif
extern s32 gFrameCount;
extern struct {
    u8 pad0[4];
    s16 unk4;
    s16 unk6;
    u8 pad8[6];
    u8 unkE;
    u8 unkF;
    u8 pad10[0x1A];
    u16 unk2A;
} gSprites;
extern u8 D_80092194[];
extern S20 gOt0[];
extern s16 D_800972FC;
#ifdef VERSION_JP
extern s16 gMonthNames[];
#else
extern s16 gMonthNames[][9];
#endif
extern Rgb4 gDigitUv[];
extern Sprite10 gBoxes[];
#ifdef VERSION_JP
/* JP draws 8 or 11 wide glyphs in a row, 12 pixels apart. */
#define TM_PAD_A 0x20
#define TM_PAD_B 0x40
#define TM_PAD_OK 0x60
#define TM_STEP 12
#define TM_N8 8
#define TM_X8 0x20
#define TM_N11 11
#define TM_X11 0xC
extern s16 D_800AA9D8[][11];
extern s16 D_800AAC58[][11];
extern s16 D_800AAC18[][11];
extern s16 D_800AAAD8[][11];
extern s16 D_800AAA98[][11];
extern s16 D_800AAA18[][11];
extern s16 D_800AABD8[][8];
extern s16 D_800AAA58[][11];
extern s16 D_800AACD8[][11];
extern s16 D_800AAD58[][11];
extern s16 D_800AAB58[][8];
extern s16 D_800AAB98[][8];
extern s16 D_800AAC98[][8];
#else
#define TM_PAD_A 0x40
#define TM_PAD_B 0x10
#define TM_PAD_OK 0x50
#define TM_STEP 8
#define TM_N8 16
#define TM_X8 0x10
#define TM_N11 16
#define TM_X11 0x10
extern s16 D_800AA9D8[][16];
extern s16 D_800AAC58[][16];
extern s16 D_800AAC18[][16];
extern s16 D_800AAAD8[][16];
extern s16 D_800AAA98[][16];
extern s16 D_800AAA18[][16];
extern s16 D_800AABD8[][16];
extern s16 D_800AAA58[][16];
extern s16 D_800AACD8[][16];
extern s16 D_800AAD58[][16];
extern s16 D_800AAB58[][16];
extern s16 D_800AAB98[][16];
extern s16 D_800AAC98[][16];
#endif

s32 Card_Sync(void);
void Card_Update(D_8008D800_t arg0);
void Snd_PlaySe(s32);
s32 func_80049FE0(void *, void *, s32);
void func_80049ED0(char *, char *);
void func_8004A140(char *, ...);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Box_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Text_SetGlyphStyle(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void Menu_MoveListCursor(s32, s32, s32, s32 *, s32 *);
void Num_SplitDigits(s32 *, s32 *);
void func_80035610(void *, S20 *, s32);
void func_80035360(void *, S20 *, s32);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_DrawNumber(s32, s32, s32, s32);
void Card_DrawSaveInfo(s32);
void *memcpy(void *dst, const void *src, u32 n);

/* US 0x8009E290 (JOB/VM.X) */
s32 Card_RunLoadPanel(s32 arg0, s32 arg1) {
    s32 buf[8];
    s32 flags;
    s32 other;
    s32 ret;
    s32 pad;
    s32 pad2;
    s32 i;
    s32 j;
    s32 n;
    s32 rows;
    /* REFACTOR(count): one sum, byte and pointer for both checksum
       blocks. With a copy in each block, the pointer of the second block
       gets a1, not a2. */
    u8 sum;
    u8 c;
    u8 *p;
    s32 t;

    flags = 0;
    other = (arg1 + 1) & 1;
    ret = 0;
    if (arg0 != 0) {
        pad = 0;
        pad2 = 0;
    } else if (arg1 == 0) {
        pad = gPadPressed;
        pad2 = gPadRepeat;
    } else {
        pad = gPad2Pressed;
        pad2 = gPad2Repeat;
    }
    switch (gCardPanels[arg1].unk8) {
    case 0:
        flags |= 1;
        if (gCardPanels[other].unk0 == 0) {
            gCardPanels[arg1].unk0 = 1;
            gCardPanels[arg1].unk8++;
        }
        break;
    case 1:
        flags |= 1;
        if (Card_Sync() == -1) {
            gCardPort[arg1].unk20 = 0;
            gCardRequest.unk0 = arg1;
            gCardPanels[arg1].unk8++;
        }
        break;
    case 2:
        flags |= 1;
        Card_Update(gCardRequest);
        if (gCardPort[arg1].unk20 != 0) {
            gCardPanels[arg1].unk8++;
        }
        break;
    case 3:
        gCardPanels[arg1].unk8++;
    case 4:
#ifdef VERSION_JP
        flags |= 1;
        Card_Update(gCardRequest);
        {
#else
        Card_Update(gCardRequest);
        if (gPadPaused == 0) {
            flags |= 1;
#endif
            if (gCardPort[arg1].unk0 != 3 && gCardPort[arg1].unk28 == 0) {
                gCardPanels[arg1].unk10 = 1;
                if (gCardBothReady[0] != 0) {
                    gCardPanels[arg1].unk0 = 0;
                    gCardPanels[arg1].unk8++;
                } else if (gCardPort[arg1].unk0 == 1 && gCardPort[arg1].unk18 == 0) {
                    gPanelQuitFlags[arg1] = 6;
                    gCardPanels[arg1].unk0 = 0;
                    gCardPanels[arg1].unk8 = 0;
                    gCardPanels[arg1].unk18 = 2;
                    gCardPanels[arg1].unk1C = 2;
                } else {
                    gPanelQuitFlags[arg1] = 6;
                    gCardPanels[arg1].unk18 = 6;
                    gCardPanels[arg1].unk0 = 0;
                    gCardPanels[arg1].unk1C = 6;
                    if (gCardPanels[arg1].unk18 == 6 && gCardPanels[other].unk18 == 6) {
                        gCardBothReady[0] = 1;
                        gCardPanels[arg1].unk8++;
                    } else {
                        gCardPanels[arg1].unk8 = 0;
                    }
                }
            }
        }
        break;
    case 5:
        gCardPanels[arg1].unk20 = 0;
        D_800AB190[arg1] = 0;
        gCardPanels[arg1].unk8++;
    case 6:
        flags |= 1;
        if (gCardPanels[other].unk0 == 0) {
            gCardPanels[arg1].unk0 = 1;
            gCardPanels[arg1].unk8++;
        }
        break;
    case 7:
        flags |= 1;
        if (Card_Sync() == -1) {
            gCardPort[arg1].unk20 = 0;
            gCardRequest.unk0 = arg1;
            gCardPanels[arg1].unk8++;
        }
        break;
    case 8:
        flags |= 1;
        Card_Update(gCardRequest);
        if (gCardPort[arg1].unk20 != 0) {
            gCardPanels[arg1].unk8++;
        }
        break;
    case 9: {
        s32 w;
        flags |= 1;
        Card_Update(gCardRequest);
        if (gCardPort[arg1].unk0 != 3 && gCardPort[arg1].unk28 == 0) {
            if (gCardPort[arg1].unk0 == 1 && gCardPort[arg1].unk18 == 0) {
                gPanelQuitFlags[arg1] = 6;
                gCardPanels[arg1].unk8 = 5;
                gCardPanels[arg1].unk0 = 0;
                gCardPanels[arg1].unk18 = 2;
                gCardPanels[arg1].unk1C = 2;
            } else if (gCardPort[arg1].unk0 == 2) {
                gPanelQuitFlags[arg1] = 6;
                gCardPanels[arg1].unk8 = 5;
                gCardPanels[arg1].unk0 = 0;
                gCardPanels[arg1].unk18 = 3;
                gCardPanels[arg1].unk1C = 3;
            } else if ((w = gCardPort[arg1].unk4) == 4) {
                gPanelQuitFlags[arg1] = 6;
                gCardPanels[arg1].unk0 = 0;
                gCardPanels[arg1].unk8 = 5;
                gCardPanels[arg1].unk18 = w;
                gCardPanels[arg1].unk1C = w;
            } else {
                gPanelQuitFlags[arg1] = 0;
                gCardPanels[arg1].unk8++;
            }
        }
        break;
    }
    case 10:
        gPanelQuitFlags[arg1] = 0;
        gCardRequest.unk0 = arg1;
#ifdef VERSION_JP
        i = 0;
        for (j = 0; j < gCardPort[arg1].unk18; j++) {
            if (func_80049FE0(&gCardDir[arg1][j], D_8009D754, 0xC) == 0) {
                D_800920A0[arg1][i++] = j;
            }
        }
        gCardListCursors[arg1].unkC = i;
#else
        n = 0;
        for (j = 0; j < gCardPort[arg1].unk18; j++) {
            if (func_80049FE0(&gCardDir[arg1][j], D_8009D754, 0xC) == 0) {
                D_800920A0[arg1][n++] = j;
            }
        }
        gCardListCursors[arg1].unkC = n;
#endif
        gCardListCursors[arg1].unk4 = 0;
        gCardListCursors[arg1].unk8 = 0;
        gCardPanels[arg1].unk8++;
    case 11:
        flags |= 1;
        if (gCardListCursors[arg1].unkC == 0) {
            gCardPanels[arg1].unk0 = 0;
            gPanelQuitFlags[arg1] = 6;
            gCardPanels[arg1].unk1C = 5;
            gCardPanels[arg1].unk8 = 6;
            break;
        }
        gPanelQuitFlags[arg1] = 0;
        gCardPanels[arg1].unk1C = 6;
        gCardListCursors[arg1].unk4 = 0;
        gCardPanels[arg1].unk8++;
    case 12:
        gCardRequest.unk0 = arg1;
        func_80049ED0(gCardRequest.unk4,
                      (char *)&gCardDir[arg1][D_800920A0[arg1][gCardListCursors[arg1].unk4]]);
        gCardRequest.unk20 = (u8 *)&D_800922F0[arg1][gCardListCursors[arg1].unk4];
        gCardRequest.unk24 = 0x200;
        gCardRequest.unk28 = 0x80;
        gCardPort[arg1].unk1C = 3;
        gCardPort[arg1].unk8 = 8;
        gCardPanels[arg1].unk8++;
    case 13:
        flags |= 1;
        Card_Update(gCardRequest);
        switch (gCardPort[arg1].unk8) {
        case 0:
            if (++gCardListCursors[arg1].unk4 >= gCardListCursors[arg1].unkC) {
                gCardPanels[arg1].unk8++;
            } else {
                gCardPanels[arg1].unk8 = 12;
            }
            break;
        case 8:
            break;
        default:
            if (gCardPanels[arg1].unk20 == 0) {
                gCardPanels[arg1].unk20 = 1;
                gCardPanels[arg1].unk0 = 0;
                gCardPanels[arg1].unk8 = 6;
            } else {
                gCardPanels[arg1].unk0 = 0;
                gCardPanels[arg1].unk8 = 0x1B;
            }
            break;
        }
        if (gCardPort[arg1].unk0 == 3 || gCardPort[arg1].unk0 == 1) {
            gCardPanels[arg1].unk0 = 0;
            gCardPanels[arg1].unk8 = 5;
        }
        break;
    case 14:
#ifndef VERSION_JP
        if (gPadPaused != 0) {
            break;
        }
#endif
        gCardPort[arg1].unk2C = 0;
        gCardListCursors[arg1].unk0 = 0;
        gCardListCursors[arg1].unk4 = 0;
        gCardListCursors[arg1].unk8 = gCardListCursors[arg1].unkC;
        gCardPanels[arg1].unk8++;
    case 15:
        gPanelQuitFlags[arg1] = 6;
        gCardPanels[arg1].unk0 = 0;
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        Menu_MoveListCursor(4, pad2, gCardListCursors[arg1].unkC, &gCardListCursors[arg1].unk0, &gCardListCursors[arg1].unk4);
        if (pad & TM_PAD_A) {
            Snd_PlaySe(1);
            gCardPanels[arg1].unk8++;
        }
        t = gCardListCursors[arg1].unkC - gCardListCursors[arg1].unk4;
        rows = 4;
        if (t < 5) {
            rows = t;
        }
        for (i = gCardListCursors[arg1].unk4; i < gCardListCursors[arg1].unk4 + rows; i++) {
#ifdef VERSION_JP
            for (j = 0; j < 6; j++) {
                Text_DrawGlyph(D_800922F0[arg1][i].name[j], j * 16 + 0x20 + arg1 * 160,
                              (i - gCardListCursors[arg1].unk4) * 16 + 0x68, 3);
            }
#else
            for (j = 0; j < 10; j++) {
                Text_DrawGlyph(D_800922F0[arg1][i].name[j], j * 8 + 0x28 + arg1 * 160,
                              (i - gCardListCursors[arg1].unk4) * 16 + 0x68, 3);
            }
#endif
        }
        if ((j = gFrameCount & 8) == 0) {
            if (gCardListCursors[arg1].unk4 > 0) {
                Sprite_Set(1, 0, 0x300, 0x100, 0, arg1 * 160 + 0x48, 0x60, 8, 8, 0xD8, 0x90, 0x380, 0x1E4);
                func_80035610(D_80092194, &gOt0[D_800972FC], 3);
            }
            if (gCardListCursors[arg1].unk4 + 4 <= gCardListCursors[arg1].unkC - 1) {
                Sprite_Set(1, 0, 0x300, 0x100, 0, arg1 * 160 + 0x48, 0xA8, 8, 8, 0xD8, 0x98, 0x380, 0x1E4);
                func_80035610(D_80092194, &gOt0[D_800972FC], 3);
            }
        }
#ifdef VERSION_JP
        for (j = 0; j < 3; j++) {
            Text_DrawGlyph(gMonthNames[j], j * 32 + 0x38 + arg1 * 160, 0xB0, 3);
        }
        Sprite_Set(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
        j = D_800922F0[arg1][gCardListCursors[arg1].unk0 + gCardListCursors[arg1].unk4].unk18;
        Num_SplitDigits(&j, buf);
        for (j = 0; j < 4; j++) {
            gSprites.unk6 = 0x38;
            gSprites.unk4 = j * 8 - 0x88 + arg1 * 160;
            gSprites.unkE = gDigitUv[buf[j + 4]].unk0;
            gSprites.unkF = gDigitUv[buf[j + 4]].unk2;
            func_80035610(&gSprites, &gOt0[D_800972FC], 3);
        }
        j = D_800922F0[arg1][gCardListCursors[arg1].unk0 + gCardListCursors[arg1].unk4].unk1C;
        Text_DrawNumber(j, arg1 * 160 + 0x48, 0xB0, 2);
        flags |= 0x80;
        j = D_800922F0[arg1][gCardListCursors[arg1].unk0 + gCardListCursors[arg1].unk4].unk20;
        Text_DrawNumber(j, arg1 * 160 + 0x68, 0xB0, 2);
#else
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        j = D_800922F0[arg1][gCardListCursors[arg1].unk0 + gCardListCursors[arg1].unk4].unk2C - 1;
        for (i = 0; i < 9; i++) {
            Text_DrawGlyph(gMonthNames[j][i], i * 8 + 0x10 + arg1 * 160, 0xB1, 3);
        }
        j = D_800922F0[arg1][gCardListCursors[arg1].unk0 + gCardListCursors[arg1].unk4].unk30;
        Text_DrawNumber(j, arg1 * 160 + 0x58, 0xB0, 2);
        Text_DrawGlyph(0x5AF, arg1 * 160 + 0x68, 0xAF, 3);
        Sprite_Set(0, 0, 0x312, 0x100, 0, 0, 0, 8, 0x10, 0, 0, 0x380, 0x1E4);
        j = D_800922F0[arg1][gCardListCursors[arg1].unk0 + gCardListCursors[arg1].unk4].unk28;
        Num_SplitDigits(&j, buf);
        for (j = 0; j < 4; j++) {
            gSprites.unk6 = 0x38;
            gSprites.unk4 = j * 8 - 0x30 + arg1 * 160;
            gSprites.unkE = gDigitUv[buf[j + 4]].unk0;
            gSprites.unkF = gDigitUv[buf[j + 4]].unk2;
            func_80035610(&gSprites, &gOt0[D_800972FC], 3);
        }
        flags |= 0x80;
#endif
        Box_Set(1, 0x50000000, arg1 * 160 - 0x80, -0x78, 0x60, 0x10, 0x96, 0x32, 0);
        {
            s32 c;
            s32 t;

            t = gFrameCount * 8;
            i = t & 0xFF;
            j = 1;
            if (t & 0x80) {
                c = 0x11F - i;
            } else {
                c = i + 0x20;
            }
            gBoxes[j].unk6 = gCardListCursors[arg1].unk0 * 16 - 0x10;
            gBoxes[j].unkC = c;
            gBoxes[j].unkD = c;
            gBoxes[j].unkE = c;
        }
        func_80035360(&gBoxes[1], &gOt0[D_800972FC], 4);
        break;
    case 16:
        gPanelQuitFlags[arg1] = 0;
        gCardPanels[arg1].unk8++;
    case 17:
        gCardPanels[arg1].unk0 = 0;
        Card_DrawSaveInfo(arg1);
        flags |= 0x10;
        if (pad & TM_PAD_A) {
            Snd_PlaySe(1);
            gCardPanels[arg1].unk8++;
        } else if (pad & TM_PAD_B) {
            Snd_PlaySe(4);
            gCardPanels[arg1].unk8 = 15;
        }
        break;
    case 18:
        Card_DrawSaveInfo(arg1);
        flags |= 0x20;
        if (gCardPanels[other].unk0 == 0) {
            gCardPanels[arg1].unk0 = 1;
            gCardPanels[arg1].unk8++;
        }
        break;
    case 19:
        flags |= 0x20;
        Card_DrawSaveInfo(arg1);
        if (Card_Sync() == -1) {
            gCardPort[arg1].unk20 = 0;
            gCardRequest.unk0 = arg1;
            gCardPanels[arg1].unk8++;
        }
        break;
    case 20:
        Card_DrawSaveInfo(arg1);
        flags |= 0x20;
        Card_Update(gCardRequest);
        if (gCardPort[arg1].unk20 != 0) {
            gCardPanels[arg1].unk8++;
        }
        break;
    case 21:
        gCardPanels[arg1].unk8++;
    case 22: {
        s32 w;
#ifdef VERSION_JP
        flags |= 0x20;
        Card_DrawSaveInfo(arg1);
#else
        Card_DrawSaveInfo(arg1);
        flags |= 0x20;
#endif
        Card_Update(gCardRequest);
        if (gCardPort[arg1].unk0 != 3 && gCardPort[arg1].unk28 == 0) {
            if (gCardPort[arg1].unk0 == 1 && gCardPort[arg1].unk18 == 0) {
                gCardPanels[arg1].unk8 = 0x1C;
                gCardPanels[arg1].unk0 = 0;
                gCardPanels[arg1].unk18 = 2;
                gCardPanels[arg1].unk1C = 2;
            } else if (gCardPort[arg1].unk0 == 2) {
                gCardPanels[arg1].unk8 = 0x1B;
                gCardPanels[arg1].unk0 = 0;
                gCardPanels[arg1].unk18 = 3;
                gCardPanels[arg1].unk1C = 3;
            } else if ((w = gCardPort[arg1].unk4) == 4) {
                gCardPanels[arg1].unk0 = 0;
                gCardPanels[arg1].unk8 = 0x1B;
                gCardPanels[arg1].unk18 = w;
                gCardPanels[arg1].unk1C = w;
            } else if (gCardPort[arg1].unk2C != 0) {
                gCardPanels[arg1].unk0 = 0;
                gCardPanels[arg1].unk8 = 0x20;
            } else {
                gCardPanels[arg1].unk18 = 6;
                gCardPanels[arg1].unk1C = 6;
                gCardPanels[arg1].unk8++;
            }
        }
        break;
    }
    case 23:
        gCardRequest.unk0 = arg1;
        func_80049ED0(gCardRequest.unk4,
                      (char *)&gCardDir[arg1][D_800920A0[arg1][gCardListCursors[arg1].unk0 + gCardListCursors[arg1].unk4]]);
        gCardRequest.unk20 = (u8 *)&gSave[arg1];
        gCardRequest.unk24 = 0x1000;
        gCardRequest.unk28 = TM_SAVE_SIZE;
        gCardPort[arg1].unk1C = 3;
        gCardPort[arg1].unk8 = 8;
        gCardPanels[arg1].unk8++;
    case 24:
        Card_DrawSaveInfo(arg1);
        flags |= 0x20;
        Card_Update(gCardRequest);
        switch (gCardPort[arg1].unk8) {
        case 0:
            func_80049ED0(D_800863AC[arg1],
                          (char *)&gCardDir[arg1][D_800920A0[arg1][gCardListCursors[arg1].unk0 + gCardListCursors[arg1].unk4]]);
            memcpy(D_8008A858[arg1], D_8009D764, TM_TITLE_LEN);
            for (j = 0; j < TM_TITLE_N; j++) {
                D_8008A858[arg1][j] = gSave[arg1].title[TM_TITLE_OFF + j];
            }
            func_8004A140(D_8009D77C, D_800863AC[arg1]);
            func_8004A140(D_8009D78C, D_8008A858[arg1]);
            sum = 0;
            p = (u8 *)&gSave[arg1];
            for (j = 0; j < gCardRequest.unk28 - 1; j++) {
                sum += *p++;
            }
            c = *p;
            func_8004A140(D_8009D79C, arg1, sum, c);
            if (sum == c) {
                gCardPanels[arg1].unk8 = 0x1D;
            } else {
                gCardPanels[arg1].unk8 = 0x19;
            }
            break;
        case 8:
            break;
        default:
            func_8004A140(D_8009D7B0);
            gCardPanels[arg1].unk8 = 0x19;
            break;
        }
        break;
    case 25:
        gCardRequest.unk0 = arg1;
        func_80049ED0(gCardRequest.unk4,
                      (char *)&gCardDir[arg1][D_800920A0[arg1][gCardListCursors[arg1].unk0 + gCardListCursors[arg1].unk4]]);
        gCardRequest.unk20 = (u8 *)&gSave[arg1];
        gCardRequest.unk28 = TM_SAVE_SIZE;
        gCardRequest.unk24 = 0;
        gCardPort[arg1].unk1C = 3;
        gCardPort[arg1].unk8 = 8;
        gCardPanels[arg1].unk8++;
    case 26:
        Card_DrawSaveInfo(arg1);
        flags |= 0x20;
        Card_Update(gCardRequest);
        switch (gCardPort[arg1].unk8) {
        case 0:
            func_80049ED0(D_800863AC[arg1],
                          (char *)&gCardDir[arg1][D_800920A0[arg1][gCardListCursors[arg1].unk0 + gCardListCursors[arg1].unk4]]);
            memcpy(D_8008A858[arg1], D_8009D764, TM_TITLE_LEN);
            for (j = 0; j < TM_TITLE_N; j++) {
                D_8008A858[arg1][j] = gSave[arg1].title[TM_TITLE_OFF + j];
            }
            func_8004A140(D_8009D7BC, D_800863AC[arg1]);
            func_8004A140(D_8009D7CC, D_8008A858[arg1]);
            sum = 0;
            p = (u8 *)&gSave[arg1];
            for (j = 0; j < gCardRequest.unk28 - 1; j++) {
                sum += *p++;
            }
            c = *p;
            func_8004A140(D_8009D7DC, sum, c);
            if (sum != c) {
                gCardPanels[arg1].unk8 = 0x1B;
            } else {
                gCardPanels[arg1].unk8 = 0x1D;
            }
            break;
        case 8:
            break;
        default:
            gCardPanels[arg1].unk8 = 0x1B;
            break;
        }
        break;
    case 27:
        flags |= 4;
        gPanelQuitFlags[arg1] = 4;
        gCardPanels[arg1].unk0 = 0;
        if (pad & TM_PAD_OK) {
            Snd_PlaySe(4);
            gCardPanels[arg1].unk8 = 5;
        }
        break;
    case 28:
        flags |= 0x200;
        gPanelQuitFlags[arg1] = 4;
        gCardPanels[arg1].unk0 = 0;
        if (pad & TM_PAD_OK) {
            Snd_PlaySe(4);
            gCardPanels[arg1].unk8 = 5;
        }
        break;
    case 29:
        Card_DrawSaveInfo(arg1);
        n = 0;
        gCardPanels[arg1].unk0 = 0;
        for (j = 0; j < 17; j++) {
            if (gSave[arg1].slot[j].unk0 != 0 && gSave[arg1].slot[j].unk3 != 0 &&
                gSave[arg1].slot[j].unk6F < 100 && gSave[arg1].slot[j].unk75 < 78) {
                n++;
            }
        }
        func_8004A140(D_8009D7EC, n);
        if (n == 0) {
            gCardPanels[arg1].unk8 = 0x1F;
#ifdef VERSION_JP
        } else {
            i = 0;
            if (gSave[arg1].unk224 >= 100) {
                gCardPanels[arg1].unk8 = 100;
            } else {
                for (j = 0; j < 78; j++) {
                    if (gSave[arg1].flagsB[j] != 0) {
                        i = 1;
                        break;
                    }
                }
                if (i != 0) {
                    gCardPanels[arg1].unk8 = 100;
                } else {
                    for (j = 0; j < 100; j++) {
                        if (gSave[arg1].flagsA[j] != 0) {
                            i = 1;
                            break;
                        }
                    }
                    if (i != 0) {
#else
        } else {
            n = 0;
            if (gSave[arg1].unk224 >= 100) {
                gCardPanels[arg1].unk8 = 100;
            } else {
                for (j = 0; j < 78; j++) {
                    if (gSave[arg1].flagsB[j] != 0) {
                        n = 1;
                        break;
                    }
                }
                if (n != 0) {
                    gCardPanels[arg1].unk8 = 100;
                } else {
                    for (j = 0; j < 100; j++) {
                        if (gSave[arg1].flagsA[j] != 0) {
                            n = 1;
                            break;
                        }
                    }
                    if (n != 0) {
#endif
                        gCardPanels[arg1].unk8 = 100;
                    } else {
                        gCardPanels[arg1].unk8 = 0x1E;
                    }
                }
            }
        }
        break;
    case 30:
        gPanelQuitFlags[arg1] = 4;
        Card_DrawSaveInfo(arg1);
        flags |= 0x100;
        gCardPanels[arg1].unk0 = 0;
        if (pad & TM_PAD_OK) {
            Snd_PlaySe(4);
            gCardPanels[arg1].unk8 = 5;
        }
        break;
    case 31:
        gPanelQuitFlags[arg1] = 4;
        Card_DrawSaveInfo(arg1);
        flags |= 0x40;
        gCardPanels[arg1].unk0 = 0;
        if (pad & TM_PAD_OK) {
            Snd_PlaySe(4);
            gCardPanels[arg1].unk8 = 5;
        }
        break;
    case 32:
        flags |= 0x400;
        gPanelQuitFlags[arg1] = 4;
        gCardPanels[arg1].unk0 = 0;
        if (pad & TM_PAD_OK) {
            Snd_PlaySe(4);
            gCardPanels[arg1].unk8 = 5;
        }
        break;
    default:
        gPanelQuitFlags[arg1] = 2;
        Card_DrawSaveInfo(arg1);
        flags |= 8;
        ret = 1;
        gCardPanels[arg1].unk0 = 0;
        break;
    }
#ifndef VERSION_JP
    if (gPadPaused != 0) {
        flags = gCardPanelFlags[arg1];
    }
#endif
    if (flags & 1) {
#ifdef VERSION_JP
        s32 o;
        State *p;

        Sprite_Set(1, 0, 0x280, 0, 0, D_800AA738[arg1][0], D_800AA738[arg1][1], 0x30, 0x40,
                      D_800AA738[arg1][2], D_800AA738[arg1][3], 0x3B0, 0x1E0);
#else
        Sprite_Set(1, 0, 0x280, 0, 0, D_800AA738[arg1 * 4], D_800AA738[arg1 * 4 + 1], 0x30, 0x40,
                      D_800AA738[arg1 * 4 + 2], D_800AA738[arg1 * 4 + 3], 0x3B0, 0x1E0);
#endif
#ifdef VERSION_JP
        /* REFACTOR(count): o and p set the order of expand. o = arg1 * 4 is
           emitted first, then the base in p, and cse joins the arg1 * 4 of
           the index with o. Retail has this order. */
        if ((o = arg1 * 4, p = gCardPanels, p[arg1].unk1C == 2) || gCardPanels[arg1].unk1C == 0) {
#else
        if (gCardPanels[arg1].unk1C == 2 || gCardPanels[arg1].unk1C == 0) {
#endif
            s32 c;
            s32 t;

            t = gFrameCount + arg1 * 8;
            i = t & 0xF;
            if (t & 8) {
                c = 0xF - i;
            } else {
                c = i;
            }
            gSprites.unk2A += c;
        }
        func_80035610(D_80092194, &gOt0[D_800972FC], 5);
        switch (gCardPanels[arg1].unk1C) {
        case 2:
            for (i = 0; i < 2; i++) {
                for (j = 0; j < TM_N8; j++) {
                    Text_DrawGlyph(D_800AAB58[i][j], j * TM_STEP + TM_X8 + arg1 * 160, i * 16 + 0xC0, 3);
                }
            }
            break;
        case 1:
            for (i = 0; i < 2; i++) {
                for (j = 0; j < TM_N8; j++) {
                    Text_DrawGlyph(D_800AAB98[i][j], j * TM_STEP + TM_X8 + arg1 * 160, i * 16 + 0xC0, 3);
                }
            }
            break;
        case 6:
            if (gCardPanels[arg1].unk8 >= 5) {
                for (i = 0; i < 2; i++) {
                    for (j = 0; j < TM_N8; j++) {
                        Text_DrawGlyph(D_800AAB98[i][j], j * TM_STEP + TM_X8 + arg1 * 160, i * 16 + 0xC0, 3);
                    }
                }
            } else {
                for (i = 0; i < 2; i++) {
                    for (j = 0; j < TM_N8; j++) {
                        Text_DrawGlyph(D_800AAC98[i][j], j * TM_STEP + TM_X8 + arg1 * 160, i * 16 + 0xC0, 3);
                    }
                }
            }
            break;
        default:
            for (i = 0; i < 2; i++) {
                for (j = 0; j < TM_N11; j++) {
                    Text_DrawGlyph(D_800AA9D8[i][j], j * TM_STEP + TM_X11 + arg1 * 160, i * 16 + 0xC0, 3);
                }
            }
            break;
        }
    }
    if (flags & 0x100) {
#ifdef VERSION_JP
        for (i = 0; i < 1; i++) {
            for (j = 0; j < TM_N11; j++) {
                Text_DrawGlyph(D_800AAC58[i][j], j * TM_STEP + 0x10 + arg1 * 160, i * 16 + 0xD0, 3);
            }
        }
#else
        for (i = 0; i < 2; i++) {
            for (j = 0; j < TM_N11; j++) {
                Text_DrawGlyph(D_800AAC58[i][j], j * TM_STEP + TM_X11 + arg1 * 160, i * 16 + 0xC0, 3);
            }
        }
#endif
    }
    if (flags & 0x80) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < TM_N11; j++) {
                Text_DrawGlyph(D_800AAC18[i][j], j * TM_STEP + TM_X11 + arg1 * 160, i * 16 + 0xC0, 3);
            }
        }
    }
    if (flags & 0x10) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < TM_N11; j++) {
                Text_DrawGlyph(D_800AAAD8[i][j], j * TM_STEP + TM_X11 + arg1 * 160, i * 16 + 0xA0, 3);
            }
        }
    }
    if (flags & 8) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < TM_N11; j++) {
                Text_DrawGlyph(D_800AAA98[i][j], j * TM_STEP + TM_X11 + arg1 * 160, i * 16 + 0xC0, 3);
            }
        }
    }
    if (flags & 0x40) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < TM_N11; j++) {
                Text_DrawGlyph(D_800AAA18[i][j], j * TM_STEP + TM_X11 + arg1 * 160, i * 16 + 0xC0, 3);
            }
        }
    }
    if (flags & 0x20) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < TM_N8; j++) {
                Text_DrawGlyph(D_800AABD8[i][j], j * TM_STEP + TM_X8 + arg1 * 160, i * 16 + 0xC0, 3);
            }
        }
    }
    if (flags & 4) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < TM_N11; j++) {
                Text_DrawGlyph(D_800AAA58[i][j], j * TM_STEP + TM_X11 + arg1 * 160, i * 16 + 0xC0, 3);
            }
        }
    }
    if (flags & 0x200) {
        for (i = 0; i < 4; i++) {
            for (j = 0; j < TM_N11; j++) {
                Text_DrawGlyph(D_800AACD8[i][j], j * TM_STEP + TM_X11 + arg1 * 160, i * 16 + 0xA0, 3);
            }
        }
    }
    if (flags & 0x400) {
        for (i = 0; i < 2; i++) {
            for (j = 0; j < TM_N11; j++) {
                Text_DrawGlyph(D_800AAD58[i][j], j * TM_STEP + TM_X11 + arg1 * 160, i * 16 + 0xC0, 3);
            }
        }
    }
#ifndef VERSION_JP
    if (gPadPaused == 0) {
        gCardPanelFlags[arg1] = flags;
    }
#endif
    return ret;
}
