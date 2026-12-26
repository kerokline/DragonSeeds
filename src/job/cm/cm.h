#ifndef CM_H
#define CM_H

/* What JOB/CM.X defines: its types and its data. Each C file declares the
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

/* One dragon of the roster: its kind, its form and its gear. */
typedef struct {
    u8 species;
    u8 type;
    u8 stage;
    u8 path;
    u8 weapon;
    u8 reflector;
} RosterForm;
LAYOUT_SIZE(RosterForm, 6);

/* The battle values of one dragon of the roster. */
typedef struct {
    s16 weight;
    s16 weightFrac;
    s16 hp;
    s16 special;
    s16 attacks;
    s16 muscle;
    s16 speed;
} RosterStats;
LAYOUT_SIZE(RosterStats, 0xE);

/* The step of a mode is unk0 or unk4. Each mode uses one of them. */
typedef struct {
    s32 unk0;
    s32 unk4;
} ModeStep;
LAYOUT_SIZE(ModeStep, 8);

/* The HP that the winner of a round keeps: unk0 is 1 if unk4 has a value. */
typedef struct {
    s32 unk0;
    s32 unk4;
} CarryHp;
LAYOUT_SIZE(CarryHp, 8);

/* A line for GsSortLine. */
typedef struct {
    s32 unk0;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u8 r;
    u8 g;
    u8 b;
} Line;
LAYOUT_SIZE(Line, 0x10);

/* The state of one player panel. */
typedef struct {
    s32 unk0; /* the step */
    s32 unk4;
    s32 unk8[2];
    s32 unk10;
    s32 unk14;
    s32 unk18[2];
} TeamPanel;
LAYOUT_SIZE(TeamPanel, 0x20);

/* What Card_PollBoth finds in the two card ports. */
typedef struct {
    s32 unk0;       /* the port to look at */
    s32 unk4[2];    /* 1 if unkC has the result of the port */
    s32 unkC[2][4]; /* the last word is the kind of the result */
} CardPoll;
LAYOUT_SIZE(CardPoll, 0x2C);
LAYOUT_OFFSET(CardPoll, unkC, 0xC);

/* ----------------------------------------------------------- lengths */

/* The number of codes in one row of text. */
#ifdef VERSION_JP
#define TYPE_NAME_LEN 2
#define SPECIES_NAME_LEN 8
#define GEAR_NAME_LEN 8
#define ROSTER_NAME_LEN 6
#define STAT_NAME_LEN 4
#define PANEL_HEAD_LEN 7
#define PANEL_MENU_LEN 8
#define PANEL_END_LEN 6
#define ROUND_TITLE_LEN 7
#define SETUP_LEN 16 /* the C draws 15 of the codes */
#else
#define TYPE_NAME_LEN 7
#define SPECIES_NAME_LEN 12
#define GEAR_NAME_LEN 12
#define ROSTER_NAME_LEN 10
#define STAT_NAME_LEN 8
#define PANEL_HEAD_LEN 15
#define PANEL_MENU_LEN 16
#define PANEL_END_LEN 16
#define ROUND_TITLE_LEN 22
#define SETUP_LEN 24
#endif

/* The number of dragons in the roster. */
#define ROSTER_LEN 464

/* ----------------------------------------------------------- .rodata */

extern DISC_CONST u8 gTeamPicturesFile[10];
#ifdef VERSION_JP
extern DISC_CONST char gTeamSlotFormat[8];
#endif
extern DISC_CONST char gGearWeaponLevelFormat[6];
extern DISC_CONST char gGearReflectorLevelFormat[8]; /* a string of 6 bytes, and 2 more */

/* ------------------------------------------------------------- .data */

extern GlyphS gTypeNames[4][TYPE_NAME_LEN];
extern GlyphS gWeaponNames[100][GEAR_NAME_LEN];
extern GlyphS gReflectorNames[78][GEAR_NAME_LEN];
extern WeaponStats gWeaponStats[101];
extern ReflectorStats gReflectorStats[79];
extern GlyphS gSpeciesNames[30][SPECIES_NAME_LEN];
extern s32 gRosterProductIds[32];
extern GlyphS gRosterNames[ROSTER_LEN][ROSTER_NAME_LEN];
extern RosterForm gRosterForms[ROSTER_LEN];
extern RosterStats gRosterStats[ROSTER_LEN];
extern s16 gTeamWaitPictures[2][4];
extern GlyphS gTeamStatLabels[7][STAT_NAME_LEN];
extern GlyphS gTeamStatUnits[3];
extern GlyphS gTeamHeadText[PANEL_HEAD_LEN];
extern GlyphS gTeamRoundText[ROUND_TITLE_LEN];
extern GlyphS gTeamPickText[3][PANEL_MENU_LEN];
extern MenuButton gMenuButtons[10];
extern u8 gModelForms[12][6];
#ifndef VERSION_JP
extern NamePlace gSpeciesNamePlaces[30];
#endif
extern void (*gTeamSteps[4])(void);
extern Rect16 gPictureRects[7];
extern GlyphS gTeamCardText[3][SETUP_LEN];
extern GlyphS gTeamSlotLabel[4];
extern GlyphS gTeamReadyText[PANEL_END_LEN];
extern GlyphS gTeamRoundWaitText[PANEL_END_LEN];
extern u8 gTeamArenas[3];
extern u8 gMenuFramePalettes[14];
extern DigitUv gDigitUv[10];
extern s32 gWeaponGroupStarts[3];
extern s32 gReflectorGroupStarts[3];
#ifdef VERSION_JP
extern u8 D_800A50BC_jp[4];
#endif
extern s32 gTeamWinner;
extern u8 D_800A8434[4];
extern s32 gPanelQuitFlags[2];
extern s32 gTeamIds[2][3];
extern s32 gMenuFrameTimer;
extern u8 D_800A845C[4];
extern Line gTeamLostLines[2];
extern ModeStep gTeamSubStep;
extern u8 D_800A8488[8];
extern s32 gCardPollStep;
extern u8 D_800A8494[4];
extern CarryHp gTeamCarryHp[2];
extern TeamPanel gTeamPanels[2];
extern CardPoll gCardPoll;
extern u8 D_800A8514[4];
extern s32 gTeamResultCursor[10];
extern void (*gTeamStepFunc)(void);

/* The steps of the mode, in gTeamSteps. */
void Team_Load(void);
void Team_Setup(void);
void Team_Round(void);
void Team_Result(void);

#endif
