#ifndef VM_H
#define VM_H

/* What JOB/VM.X defines: its types and its data. Each C file declares the
   functions that it calls. The objects of the exe are in exe.h. */

#include "common.h"
#include "disc_types.h"
#include "layout.h"
#include "exe.h"

/* ------------------------------------------------------------- types */

typedef struct {
    s16 x, y, w, h;
} Rect16;
LAYOUT_SIZE(Rect16, 8);

/* One button of a menu: the place, the size and the place in the texture. */
typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    s16 u;
    s16 v;
    s16 tall; /* 1 for a frame that is 0x20 higher (Menu_DrawFrame) */
    s16 unkE;
} MenuButton;
LAYOUT_SIZE(MenuButton, 0x10);

/* The texture place of one digit: unk0 is u and unk2 is v. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} DigitUv;
LAYOUT_SIZE(DigitUv, 4);

#ifndef VERSION_JP
/* How to draw one species name: the x offset and the number of glyphs. */
typedef struct {
    s16 x;
    s16 length;
} NamePlace;
LAYOUT_SIZE(NamePlace, 4);
#endif

/* One weapon. The sale price is a quarter of price. power goes in the damage,
   and luck is the chance of a critical hit in percent (docs/battle.md). The
   weight is weight and weightFrac / 100. type is a row of the type names. */
typedef struct {
    s16 price;
    s16 power;
    s16 luck;
    s16 weight;
    s16 weightFrac;
    s16 type;
} WeaponStats;
LAYOUT_SIZE(WeaponStats, 0xC);

/* One reflector. rate is the reflect percentage, and charges is how many
   times it reflects in one battle. */
typedef struct {
    s16 price;
    s16 rate;
    s16 charges;
    s16 weight;
    s16 weightFrac;
    s16 type;
} ReflectorStats;
LAYOUT_SIZE(ReflectorStats, 0xC);

/* A 4-bit TIM picture of 16 by 16 pixels: one frame of the memory card icon. */
typedef struct {
    u32 id;
    u32 flag;
    u32 clutSize;
    s16 clutX, clutY, clutW, clutH;
    u16 clut[16];
    u32 imageSize;
    s16 imageX, imageY, imageW, imageH;
    u8 image[0x80];
} IconTim;
LAYOUT_SIZE(IconTim, 0xC0);
LAYOUT_OFFSET(IconTim, clut, 0x14);
LAYOUT_OFFSET(IconTim, image, 0x40);

/* The state of one card panel. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8; /* the step */
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} CardPanel;
LAYOUT_SIZE(CardPanel, 0x28);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} ListCursor;
LAYOUT_SIZE(ListCursor, 0x10);

/* The step of the mode is unk4. Duel_Result has a second step, unk8. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} ModeStep;
LAYOUT_SIZE(ModeStep, 0xC);

/* The wager of one player. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8; /* the step */
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18; /* the slot of the dragon */
    s32 unk1C;
    s32 unk20;
    s32 unk24;
} DuelWager;
LAYOUT_SIZE(DuelWager, 0x28);

/* ----------------------------------------------------------- lengths */

/* The number of codes in one row of text. */
#ifdef VERSION_JP
#define TYPE_NAME_LEN 2
#define SPECIES_NAME_LEN 8
#define GEAR_NAME_LEN 8
#define HEAD_LEN 15     /* the box at the top, on the card screens */
#define HEAD_WAGER_LEN 13 /* the same box, on the wager screen */
#define HEAD_RESULT_LEN 13 /* the same box, on the result screen */
#define PANEL_LEN 11    /* a panel of one player */
#define PANEL_SHORT_LEN 8
#define WAGER_EMPTY_LEN 10
#define WAGER_LABEL_LEN 6
#define WAGER_END_LEN 6
#else
#define TYPE_NAME_LEN 7
#define SPECIES_NAME_LEN 12
#define GEAR_NAME_LEN 12
#define HEAD_LEN 24
#define HEAD_WAGER_LEN 16
#define HEAD_RESULT_LEN 24
#define PANEL_LEN 16
#define PANEL_SHORT_LEN 16
#define WAGER_EMPTY_LEN 16
#define WAGER_LABEL_LEN 9
#define WAGER_END_LEN 10
#endif

/* The number of rows where the discs differ. */
#ifdef VERSION_JP
#define CARD_POOR_ROWS 1
#define SKILL_NONE_ROWS 2
#else
#define CARD_POOR_ROWS 2
#define SKILL_NONE_ROWS 1
#endif

/* The lengths of the strings that differ, in bytes, with the end byte. */
#ifdef VERSION_JP
#define BLANK_TITLE_SIZE 17
#define SAVE_TITLE_SIZE 19
#else
#define BLANK_TITLE_SIZE 23
#define SAVE_TITLE_SIZE 27
#endif

/* ----------------------------------------------------------- .rodata */

extern DISC_CONST u8 D_8009D718[10];
extern DISC_CONST char D_8009D754[13];
extern DISC_CONST char D_8009D764[BLANK_TITLE_SIZE];
extern DISC_CONST char D_8009D77C[14];
extern DISC_CONST char D_8009D78C[14];
extern DISC_CONST char D_8009D79C[20];
extern DISC_CONST char D_8009D7B0[9];
extern DISC_CONST char D_8009D7BC[14];
extern DISC_CONST char D_8009D7CC[14];
extern DISC_CONST char D_8009D7DC[13];
extern DISC_CONST char D_8009D7EC[7];
extern DISC_CONST char D_8009D934[SAVE_TITLE_SIZE];
#ifdef VERSION_JP
extern DISC_CONST char D_8009BD60_jp[19];
#endif
extern DISC_CONST char D_8009D950[11];
extern DISC_CONST char D_8009D95C[4];
extern DISC_CONST char D_8009D960[4];

/* ------------------------------------------------------------- .data */

extern GlyphS gTypeNames[4][TYPE_NAME_LEN];
extern GlyphS gWeaponNames[100][GEAR_NAME_LEN];
extern GlyphS gReflectorNames[78][GEAR_NAME_LEN];
extern WeaponStats gWeaponStats[101];
extern ReflectorStats gReflectorStats[79];
extern GlyphS gSpeciesNames[30][SPECIES_NAME_LEN];
extern IconTim D_800AA324[3];
extern DigitUv gDigitUv[10];
#ifdef VERSION_JP
extern GlyphS gMonthNames[4]; /* one glyph for each unit of the date */
#else
extern GlyphS gMonthNames[12][9];
#endif
extern u8 gModelForms[12][6];
#ifndef VERSION_JP
extern NamePlace gSpeciesNamePlaces[30];
#endif
extern void (*gDuelSteps[5])(void);
extern s16 D_800AA738[2][4];
extern MenuButton gMenuButtons[10];
extern Rect16 gPictureRects[7];
extern GlyphS D_800AA820[3][HEAD_LEN];
extern GlyphS D_800AA8B0[3][HEAD_LEN];
extern GlyphS D_800AA940[4];
extern GlyphS D_800AA948[3][HEAD_LEN];
extern GlyphS D_800AA9D8[2][PANEL_LEN];
extern GlyphS D_800AAA18[2][PANEL_LEN];
extern GlyphS D_800AAA58[2][PANEL_LEN];
extern GlyphS D_800AAA98[2][PANEL_LEN];
extern GlyphS D_800AAAD8[4][PANEL_LEN];
extern GlyphS D_800AAB58[2][PANEL_SHORT_LEN];
extern GlyphS D_800AAB98[2][PANEL_SHORT_LEN];
extern GlyphS D_800AABD8[2][PANEL_SHORT_LEN];
extern GlyphS D_800AAC18[2][PANEL_LEN];
extern GlyphS D_800AAC58[CARD_POOR_ROWS][PANEL_LEN];
extern GlyphS D_800AAC98[2][PANEL_SHORT_LEN];
extern GlyphS D_800AACD8[4][PANEL_LEN];
extern GlyphS D_800AAD58[2][PANEL_LEN];
extern GlyphS D_800AAD98[2][HEAD_WAGER_LEN];
extern GlyphS D_800AADD8[WAGER_EMPTY_LEN];
extern GlyphS D_800AADF8[WAGER_EMPTY_LEN];
extern GlyphS D_800AAE18[WAGER_EMPTY_LEN];
extern GlyphS D_800AAE38[5][WAGER_LABEL_LEN];
extern s16 gDuelLabelX[5];
extern GlyphS D_800AAEA0[3];
extern GlyphS D_800AAEA8[WAGER_END_LEN];
extern GlyphS D_800AAEBC[PANEL_LEN];
extern GlyphS D_800AAEDC[SKILL_NONE_ROWS][PANEL_LEN];
extern GlyphS D_800AAEFC[PANEL_LEN];
extern s32 gWeaponGroupSizes[3];
extern s32 gReflectorGroupSizes[3];
extern s32 gWeaponGroupStarts[3];
extern s32 gReflectorGroupStarts[3];
extern GlyphS D_800AAF4C[3][HEAD_RESULT_LEN];
extern GlyphS D_800AAFDC[3][HEAD_RESULT_LEN];
extern GlyphS D_800AB06C[2][PANEL_LEN];
extern GlyphS D_800AB0AC[2][PANEL_LEN];
extern GlyphS D_800AB0EC[2][PANEL_LEN];
extern u8 gMenuFramePalettes[14];
extern u8 D_800AB13C[4];
extern ModeStep gVmSubStep;
extern u8 D_800AB14C[0x14];
#ifndef VERSION_JP
extern s32 gCardPanelFlags[2];
#endif
extern s32 gCardBothReady[1];
#ifdef VERSION_JP
extern u8 D_800AB16C[12];
#else
extern u8 D_800AB16C[4];
#endif
extern ListCursor gCardListCursors[2];
extern s32 D_800AB190[2];
extern s32 gMenuFrameTimer;
extern u8 D_800AB19C[4];
extern s32 gPanelQuitFlags[2];
extern u8 D_800AB1A8[8];
extern s32 gDuelCursors[2][16];
extern s32 gDuelWinner;
#ifdef VERSION_JP
extern u8 D_800A8AE4_jp[4];
#endif
extern void (*D_800AB234)(void);
#ifdef VERSION_JP
extern u8 D_800A8AEC_jp[4];
#endif
extern DuelWager gDuelWagers[2];
extern s32 gDuelLoserBroke;
extern u8 D_800AB28C[4];
extern CardPanel gCardPanels[2];
extern s32 D_800AB2E0[10];
extern u8 D_800AB308[0x14];

/* The steps of the mode, in gDuelSteps. */
void Duel_Load(void);
void Card_LoadBoth(void);
void Duel_PlaceWagers(void);
void Duel_Result(void);
void Card_SaveBoth(void);

#endif
