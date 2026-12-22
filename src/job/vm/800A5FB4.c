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

/* The JP save block is 0xD80 bytes, the US one 0x1000. */
#ifdef VERSION_JP
#define TM_SAVE_SIZE 0xD80
#else
#define TM_SAVE_SIZE 0x1000
#endif

typedef struct {
    u8 magic[4];
    char title[0x40];
    u8 pad44[0x1C];
    u8 clut[0x20];
    u8 icon[3][0x80];
    u8 rest[TM_SAVE_SIZE - 0x200];
} SaveHeader;

typedef struct {
    u8 unk0[0x14];
} S20;

extern s32 gPadPressed;
extern s32 gPad2Pressed;
extern State gCardPanels[];
extern D_8008D770_t gCardPort[];
extern D_8008D800_t gCardRequest;
extern s32 gPadPaused;
extern s32 gCardPanelFlags[];
extern s32 gPanelQuitFlags[];
extern s32 gCardBothReady[];
extern Entry28 gCardDir[][15];
extern char D_800863AC[][0x68];
extern SaveHeader gSave[];
#ifdef VERSION_JP
extern char D_8008A858[][0x12];
extern char D_8009BD60_jp[];
#else
extern char D_8008A858[][0x20];
#endif
extern u8 D_800AA338[];
extern u8 D_800AA424[];
extern u8 D_800AA4E4[];
/* The save title and the debug formats stay in asm rodata: a C string would
   put them in this object, and the jump table after them needs 4 bytes of
   padding that one object cannot give at this address. */
extern char D_8009D934[];
extern char D_8009D950[];
extern char D_8009D95C[];
extern char D_8009D960[];
#ifdef VERSION_JP
extern s16 D_800AA738[][4];
#else
extern s16 D_800AA738[];
#endif
extern s32 gFrameCount;
extern struct { u8 pad[0x2A]; u16 unk2A; } gSprites;
extern u8 D_80092194[];
extern S20 gOt0[];
extern s16 D_800972FC;
#ifdef VERSION_JP
#define VM_ROWS 1
#define TM_PAD_OK 0x60
#define TM_STEP 12
#define TM_N8 8
#define TM_X8 0x20
#define TM_N11 11
#define TM_X11 0xC
/* REFACTOR(count): a local for the font number in the rows of 8 glyphs. The
   loop pass moves its set out of the row loop. The pass then keeps one add of
   `player * 160` in the row loop, and player gets s4 as in retail. */
#define TM_ROW_FONT s32 font = 3;
#define TM_FONT font
/* JP draws 8 or 11 wide glyphs in a row, 12 pixels apart. */
extern s16 D_800AAB58[][8];
extern s16 D_800AAB98[][8];
extern s16 D_800AA9D8[][11];
extern s16 D_800AAC98[][8];
extern s16 D_800AB06C[][11];
extern s16 D_800AB0AC[][11];
extern s16 D_800AB0EC[][11];
#else
#define VM_ROWS 2
#define TM_PAD_OK 0x50
#define TM_STEP 8
#define TM_N8 16
#define TM_X8 0x10
#define TM_N11 16
#define TM_X11 0x10
#define TM_ROW_FONT
#define TM_FONT 3
extern s16 D_800AAB58[][16];
extern s16 D_800AAB98[][16];
extern s16 D_800AA9D8[][16];
extern s16 D_800AAC98[][16];
extern s16 D_800AB06C[][16];
extern s16 D_800AB0AC[][16];
extern s16 D_800AB0EC[][16];
#endif

s32 Card_Sync(void);
void Card_Update(D_8008D800_t arg0);
void Snd_PlaySe(s32);
s32 func_80049FE0(void *, void *, s32);
void func_80049DB0(char *, char *);
void func_80049C60(void *, s32);
void func_80049ED0(char *, char *);
void func_8004A140(char *, ...);
void Sprite_Set(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_80035610(void *, S20 *, s32);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void *memcpy(void *dst, const void *src, u32 n);

/* US 0x800A5FB4 (JOB/VM.X) */
s32 Card_RunSavePanel(s32 arg0, s32 arg1) {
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
#ifdef VERSION_JP
    u8 *p;
    State *q;
    s32 o;
#endif

    flags = 0;
    other = (player + 1) & 1;
    ret = 0;
    if (arg0 != 0) {
        pad = 0;
    } else if (player == 0) {
        pad = gPadPressed;
    } else {
        pad = gPad2Pressed;
    }
    switch (gCardPanels[player].unk8) {
#ifdef VERSION_JP
    case 0:
        flags |= 1;
        if (gCardPanels[other].unk0 == 0) {
            gCardPanels[player].unk0 = 1;
            gCardPanels[player].unk8++;
        }
        break;
#else
    case 1:
        flags |= 1;
        if (Card_Sync() == -1) {
            gCardPort[player].unk20 = 0;
            gCardRequest.unk0 = player;
            gCardPanels[player].unk8++;
        }
        break;
#endif
    case 2:
        flags |= 1;
        Card_Update(gCardRequest);
        if (gCardPort[player].unk20 != 0) {
            gCardPanels[player].unk8++;
        }
        break;
    case 3:
        gCardPanels[player].unk8++;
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
            if (gCardPort[player].unk0 != 3 && gCardPort[player].unk28 == 0) {
                gCardPanels[player].unk10 = 1;
                if (gCardBothReady[0] != 0) {
                    gPanelQuitFlags[player] = 0;
                    gCardPanels[player].unk0 = 0;
                    gCardPanels[player].unk8++;
                } else if (gCardPort[player].unk0 == 1 && gCardPort[player].unk18 == 0) {
                    gPanelQuitFlags[player] = 7;
                    gCardPanels[player].unk0 = 0;
                    gCardPanels[player].unk8 = 0;
                    gCardPanels[player].unk18 = 2;
                    gCardPanels[player].unk1C = 2;
                } else if (gCardPort[player].unk0 == 2) {
                    gPanelQuitFlags[player] = 7;
                    gCardPanels[player].unk0 = 0;
                    gCardPanels[player].unk8 = 0;
                    gCardPanels[player].unk18 = 3;
                    gCardPanels[player].unk1C = 3;
                } else if ((v = gCardPort[player].unk4) == 4) {
                    gPanelQuitFlags[player] = 7;
                    gCardPanels[player].unk0 = 0;
                    gCardPanels[player].unk8 = 0;
                    gCardPanels[player].unk18 = v;
                    gCardPanels[player].unk1C = v;
                } else {
                    i = 0;
                    for (j = 0; j < gCardPort[player].unk18; j++) {
                        if (func_80049FE0(&gCardDir[player][j], D_800863AC[player], 0x11) == 0) {
                            i++;
                        }
                    }
                    if (i == 0) {
                        gPanelQuitFlags[player] = 7;
                        gCardPanels[player].unk0 = 0;
                        gCardPanels[player].unk8 = 0;
                        gCardPanels[player].unk18 = 5;
                        gCardPanels[player].unk1C = 5;
                    } else {
                        gPanelQuitFlags[player] = 0;
                        gCardPanels[player].unk18 = 6;
                        gCardPanels[player].unk0 = 0;
                        gCardPanels[player].unk1C = 6;
                        if (gCardPanels[player].unk18 == 6 && gCardPanels[other].unk18 == 6) {
                            gCardBothReady[0] = 1;
                            gCardPanels[player].unk8++;
                        } else {
                            gCardPanels[player].unk8 = 0;
                        }
                    }
                }
            }
        }
        break;
    case 5:
        gCardPanels[player].unk8++;
#ifndef VERSION_JP
    case 0:
#endif
    case 6:
        flags |= 1;
        if (gCardPanels[other].unk0 == 0) {
            gCardPanels[player].unk0 = 1;
            gCardPanels[player].unk8++;
        }
        break;
    /* REFACTOR(count): the same body as case 1. Cross-jumping keeps one
       copy, but the flags references of both copies decide its saved
       register. */
#ifdef VERSION_JP
    case 1:
#endif
    case 7:
        flags |= 1;
        if (Card_Sync() == -1) {
            gCardPort[player].unk20 = 0;
            gCardRequest.unk0 = player;
            gCardPanels[player].unk8++;
        }
        break;
    case 8:
        flags |= 1;
        Card_Update(gCardRequest);
        if (gCardPort[player].unk20 != 0) {
            gCardPanels[player].unk8++;
        }
        break;
    case 9: {
        s32 w;
        flags |= 1;
        Card_Update(gCardRequest);
        if (gCardPort[player].unk0 == 3 || gCardPort[player].unk28 != 0) {
            gPanelQuitFlags[player] = 0;
        } else {
            if (gCardPort[player].unk0 == 1 && gCardPort[player].unk18 == 0) {
                gPanelQuitFlags[player] = 6;
                gCardPanels[player].unk8 = 5;
                gCardPanels[player].unk0 = 0;
                gCardPanels[player].unk18 = 2;
                gCardPanels[player].unk1C = 2;
            } else if (gCardPort[player].unk0 == 2) {
                gPanelQuitFlags[player] = 6;
                gCardPanels[player].unk8 = 5;
                gCardPanels[player].unk0 = 0;
                gCardPanels[player].unk18 = 3;
                gCardPanels[player].unk1C = 3;
            } else if ((w = gCardPort[player].unk4) == 4) {
                gPanelQuitFlags[player] = 6;
                gCardPanels[player].unk0 = 0;
                gCardPanels[player].unk8 = 5;
                gCardPanels[player].unk18 = w;
                gCardPanels[player].unk1C = w;
            } else {
                gPanelQuitFlags[player] = 0;
                gCardPanels[player].unk8++;
            }
        }
        break;
    }
    case 10: {
        u8 sum;
#ifndef VERSION_JP
        u8 *p;
#endif
        gPanelQuitFlags[player] = 0;
        gSave[player].magic[0] = 'S';
        gSave[player].magic[1] = 'C';
        gSave[player].magic[2] = 0x13;
        gSave[player].magic[3] = 1;
#ifdef VERSION_JP
        memcpy(gSave[player].title, D_8009D934, 19);
        func_80049DB0(gSave[player].title, D_8009BD60_jp);
#else
        memcpy(gSave[player].title, D_8009D934, 27);
#endif
        func_80049DB0(gSave[player].title, D_8008A858[player]);
        func_80049C60(gSave[player].pad44, 0x1C);
        memcpy(gSave[player].clut, D_800AA338, 0x20);
        memcpy(gSave[player].icon[0], D_800AA338 + 0x2C, 0x80);
        memcpy(gSave[player].icon[1], D_800AA424, 0x80);
        memcpy(gSave[player].icon[2], D_800AA4E4, 0x80);
        gCardRequest.unk0 = player;
        func_80049ED0(gCardRequest.unk4, D_800863AC[player]);
        sum = 0;
#ifdef VERSION_JP
        gCardRequest.unk28 = TM_SAVE_SIZE;
        gCardRequest.unk20 = (u8 *)&gSave[player];
        p = (u8 *)&gSave[player];
        gCardRequest.unk24 = 0;
        gCardPort[player].unk1C = 2;
        gCardPort[player].unk24 = 0;
#else
        gCardRequest.unk28 = TM_SAVE_SIZE;
        gCardRequest.unk20 = (u8 *)&gSave[player];
        gCardRequest.unk24 = 0;
        gCardPort[player].unk1C = 2;
        gCardPort[player].unk24 = 0;
        p = (u8 *)&gSave[player];
#endif
        for (j = 0; j < gCardRequest.unk28 - 1; j++) {
            sum += *p++;
        }
        *p = sum;
        func_8004A140(D_8009D950, sum, *p);
        func_8004A140(D_8009D95C, gCardRequest.unk4);
        func_8004A140(D_8009D960, TM_SAVE_SIZE);
        gCardPort[player].unkC = 8;
        gCardPanels[player].unk8++;
    }
    case 11:
        /* REFACTOR(count): two ORs, not one, add a flags reference and
           give flags its saved register. */
        flags |= 1;
        flags |= 4;
        Card_Update(gCardRequest);
        if (gCardPort[player].unkC == 0) {
            if (gCardPort[player].unk28 == 0) {
                gCardPanels[player].unk8++;
            }
        } else if (gCardPort[player].unkC != 8) {
            gCardPanels[player].unk8 = 14;
        }
        break;
    case 12: {
        u8 sum;
#ifndef VERSION_JP
        u8 *p;
#endif
        gCardRequest.unk0 = player;
        func_80049ED0(gCardRequest.unk4, D_800863AC[player]);
        sum = 0;
#ifdef VERSION_JP
        gCardRequest.unk24 = 0x1000;
        gCardRequest.unk28 = TM_SAVE_SIZE;
        gCardRequest.unk20 = (u8 *)&gSave[player];
        p = (u8 *)&gSave[player];
        gCardPort[player].unk1C = 2;
        gCardPort[player].unk24 = 0;
#else
        gCardRequest.unk24 = 0x1000;
        gCardRequest.unk28 = TM_SAVE_SIZE;
        gCardRequest.unk20 = (u8 *)&gSave[player];
        gCardPort[player].unk1C = 2;
        gCardPort[player].unk24 = 0;
        p = (u8 *)&gSave[player];
#endif
        for (j = 0; j < gCardRequest.unk28 - 1; j++) {
            sum += *p++;
        }
        *p = sum;
        func_8004A140(D_8009D950, sum, *p);
        func_8004A140(D_8009D95C, gCardRequest.unk4);
        func_8004A140(D_8009D960, TM_SAVE_SIZE);
        gCardPort[player].unkC = 8;
        gCardPanels[player].unk8++;
    }
    case 13:
        /* REFACTOR(count): two ORs, not one, add a flags reference and
           give flags its saved register. */
        flags |= 1;
        flags |= 4;
        Card_Update(gCardRequest);
        if (gCardPort[player].unkC == 0) {
            if (gCardPort[player].unk28 == 0) {
                gCardPanels[player].unk8 = 100;
            }
        } else if (gCardPort[player].unkC != 8) {
            gCardPanels[player].unk8 = 14;
        }
        break;
    case 14:
        /* REFACTOR(count): two ORs, not one, add a flags reference and
           give flags its saved register. */
        flags |= 1;
        flags |= 8;
        gPanelQuitFlags[player] = 4;
        gCardPanels[player].unk0 = 0;
        if (pad & TM_PAD_OK) {
            Snd_PlaySe(4);
            gPanelQuitFlags[player] = 0;
            gCardPanels[player].unk8 = 5;
        }
        break;
    default:
        /* REFACTOR(count): two ORs, not one, add a flags reference and
           give flags its saved register. */
        flags |= 1;
        flags |= 0x10;
        ret = 1;
        gPanelQuitFlags[player] = 2;
        gCardPanels[player].unk0 = 0;
        break;
    }
#ifndef VERSION_JP
    if (gPadPaused != 0) {
        flags = gCardPanelFlags[player];
    }
#endif
    if (flags & 1) {
#ifdef VERSION_JP
        Sprite_Set(1, 0, 0x280, 0, 0, D_800AA738[player][0], D_800AA738[player][1], 0x30, 0x40,
                      D_800AA738[player][2], D_800AA738[player][3], 0x3B0, 0x1E0);
#else
        Sprite_Set(1, 0, 0x280, 0, 0, D_800AA738[player * 4], D_800AA738[player * 4 + 1], 0x30, 0x40,
                      D_800AA738[player * 4 + 2], D_800AA738[player * 4 + 3], 0x3B0, 0x1E0);
#endif
#ifdef VERSION_JP
        /* REFACTOR(count): o and q set the order of expand, as in 8009E290.c.
           o = player * 4 is emitted first, then the base in q. */
        if ((o = player * 4, q = gCardPanels, q[player].unk1C == 2) && gCardPanels[player].unk8 < 10) {
#else
        if (gCardPanels[player].unk1C == 2 && gCardPanels[player].unk8 < 10) {
#endif
            t = gFrameCount + player * 8;
            i = t & 0xF;
            if (t & 8) {
                n = 0xF - i;
            } else {
                n = i;
            }
            gSprites.unk2A += n;
        }
        func_80035610(D_80092194, &gOt0[D_800972FC], 5);
        if (gCardPanels[player].unk8 < 10) {
            switch (gCardPanels[player].unk1C) {
            case 2:
                for (i = 0; i < 2; i++) {
                    TM_ROW_FONT
                    for (j = 0; j < TM_N8; j++) {
                        Text_DrawGlyph(D_800AAB58[i][j], j * TM_STEP + TM_X8 + player * 160, i * 16 + 0xC0, TM_FONT);
                    }
                }
                break;
            case 0:
            case 1:
                for (i = 0; i < 2; i++) {
                    TM_ROW_FONT
                    for (j = 0; j < TM_N8; j++) {
                        Text_DrawGlyph(D_800AAB98[i][j], j * TM_STEP + TM_X8 + player * 160, i * 16 + 0xC0, TM_FONT);
                    }
                }
                break;
            case 6:
                if (gCardPanels[player].unk8 >= 5) {
                    for (i = 0; i < 2; i++) {
                        TM_ROW_FONT
                        for (j = 0; j < TM_N8; j++) {
                            Text_DrawGlyph(D_800AAB98[i][j], j * TM_STEP + TM_X8 + player * 160, i * 16 + 0xC0, TM_FONT);
                        }
                    }
                } else {
                    for (i = 0; i < 2; i++) {
                        TM_ROW_FONT
                        for (j = 0; j < TM_N8; j++) {
                            Text_DrawGlyph(D_800AAC98[i][j], j * TM_STEP + TM_X8 + player * 160, i * 16 + 0xC0, TM_FONT);
                        }
                    }
                }
                break;
            default:
                for (i = 0; i < 2; i++) {
                    for (j = 0; j < TM_N11; j++) {
                        Text_DrawGlyph(D_800AA9D8[i][j], j * TM_STEP + TM_X11 + player * 160, i * 16 + 0xC0, 3);
                    }
                }
                break;
            }
        }
    }
    if (flags & 4) {
        for (i = 0; i < VM_ROWS; i++) {
            for (j = 0; j < TM_N11; j++) {
                Text_DrawGlyph(D_800AB06C[i][j], j * TM_STEP + TM_X11 + player * 160, i * 16 + 0xC0, 3);
            }
        }
    }
    if (flags & 8) {
        for (i = 0; i < VM_ROWS; i++) {
            for (j = 0; j < TM_N11; j++) {
                Text_DrawGlyph(D_800AB0AC[i][j], j * TM_STEP + TM_X11 + player * 160, i * 16 + 0xC0, 3);
            }
        }
    }
    if (flags & 0x10) {
        for (i = 0; i < VM_ROWS; i++) {
            for (j = 0; j < TM_N11; j++) {
                Text_DrawGlyph(D_800AB0EC[i][j], j * TM_STEP + TM_X11 + player * 160, i * 16 + 0xC0, 3);
            }
        }
    }
#ifndef VERSION_JP
    if (gPadPaused == 0) {
        gCardPanelFlags[player] = flags;
    }
#endif
    return ret;
}
