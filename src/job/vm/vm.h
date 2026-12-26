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
extern DISC_CONST char gSaveFilePrefix[13];
extern DISC_CONST char gBlankSaveTitle[BLANK_TITLE_SIZE];
extern DISC_CONST char gLoadFirstFileFormat[14];
extern DISC_CONST char gLoadFirstNameFormat[14];
extern DISC_CONST char gLoadFirstSumFormat[20];
extern DISC_CONST char gLoadFirstErrorText[9];
extern DISC_CONST char gLoadSecondFileFormat[14];
extern DISC_CONST char gLoadSecondNameFormat[14];
extern DISC_CONST char gLoadSecondSumFormat[13];
extern DISC_CONST char gLoadDragonCountFormat[7];
extern DISC_CONST char gSaveTitleStart[SAVE_TITLE_SIZE];
#ifdef VERSION_JP
extern DISC_CONST char gSaveTitleEnd[19];
#endif
extern DISC_CONST char gSaveSumFormat[11];
extern DISC_CONST char gSaveFileNameFormat[4];
extern DISC_CONST char gSaveSizeFormat[4];

/* ------------------------------------------------------------- .data */

extern GlyphS gTypeNames[4][TYPE_NAME_LEN];
extern GlyphS gWeaponNames[100][GEAR_NAME_LEN];
extern GlyphS gReflectorNames[78][GEAR_NAME_LEN];
extern WeaponStats gWeaponStats[101];
extern ReflectorStats gReflectorStats[79];
extern GlyphS gSpeciesNames[30][SPECIES_NAME_LEN];
extern IconTim gSaveIcons[3];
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
extern s16 gCardWaitPictures[2][4];
extern MenuButton gMenuButtons[10];
extern Rect16 gPictureRects[7];
extern GlyphS gCardLoadHeadText[3][HEAD_LEN];
extern GlyphS gCardKeepHeadText[3][HEAD_LEN];
extern GlyphS gCardSlotLabel[4];
extern GlyphS gCardSaveHeadText[3][HEAD_LEN];
extern GlyphS gCardNoDataText[2][PANEL_LEN];
extern GlyphS gCardNoDragonText[2][PANEL_LEN];
extern GlyphS gCardLoadFailedText[2][PANEL_LEN];
extern GlyphS gCardLoadDoneText[2][PANEL_LEN];
extern GlyphS gCardLoadAskText[4][PANEL_LEN];
extern GlyphS gCardInsertText[2][PANEL_SHORT_LEN];
extern GlyphS gCardCheckText[2][PANEL_SHORT_LEN];
extern GlyphS gCardLoadingText[2][PANEL_SHORT_LEN];
extern GlyphS gCardSelectText[2][PANEL_LEN];
extern GlyphS gCardNoWagerText[CARD_POOR_ROWS][PANEL_LEN];
extern GlyphS gCardWaitText[2][PANEL_SHORT_LEN];
extern GlyphS gCardMissingText[4][PANEL_LEN];
extern GlyphS gCardRemovedText[2][PANEL_LEN];
extern GlyphS gDuelWagerHeadText[2][HEAD_WAGER_LEN];
extern GlyphS gDuelEmptySlotText[WAGER_EMPTY_LEN];
extern GlyphS gDuelNoGearText[WAGER_EMPTY_LEN];
extern GlyphS gDuelCocoonText[WAGER_EMPTY_LEN];
extern GlyphS gDuelLabels[5][WAGER_LABEL_LEN];
extern s16 gDuelLabelX[5];
extern GlyphS gGearGroupGlyphs[3];
extern GlyphS gDuelWaitText[WAGER_END_LEN];
extern GlyphS gDuelNoWeaponText[PANEL_LEN];
extern GlyphS gDuelNoReflectorText[SKILL_NONE_ROWS][PANEL_LEN];
extern GlyphS gDuelNoMoneyText[PANEL_LEN];
extern s32 gWeaponGroupSizes[3];
extern s32 gReflectorGroupSizes[3];
extern s32 gWeaponGroupStarts[3];
extern s32 gReflectorGroupStarts[3];
extern GlyphS gDuelRematchText[3][HEAD_RESULT_LEN];
extern GlyphS gDuelEndText[3][HEAD_RESULT_LEN];
extern GlyphS gCardSavingText[2][PANEL_LEN];
extern GlyphS gCardSaveFailedText[2][PANEL_LEN];
extern GlyphS gCardSaveDoneText[2][PANEL_LEN];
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
extern void (*gDuelStepFunc)(void);
#ifdef VERSION_JP
extern u8 D_800A8AEC_jp[4];
#endif
extern DuelWager gDuelWagers[2];
extern s32 gDuelLoserBroke;
extern u8 D_800AB28C[4];
extern CardPanel gCardPanels[2];
extern s32 gDuelResultVars[10];
extern u8 D_800AB308[0x14];

/* The steps of the mode, in gDuelSteps. */
void Duel_Load(void);
void Card_LoadBoth(void);
void Duel_PlaceWagers(void);
void Duel_Result(void);
void Card_SaveBoth(void);

#endif
