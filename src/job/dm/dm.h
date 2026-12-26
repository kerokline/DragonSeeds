#ifndef DM_H
#define DM_H

/* What JOB/DM.X defines: its types and its data. Each C file declares the
   functions that it calls. The objects of the exe are in exe.h. The MDEC
   library (LIBPRESS) is in this image too: its files, the `Mdec_` functions,
   declare the library data themselves, and that data stays asm. */

#include "common.h"
#include "disc_types.h"
#include "layout.h"
#include "exe.h"

/* ------------------------------------------------------------- types */

typedef struct {
    s16 x, y, w, h;
} Rect16;
LAYOUT_SIZE(Rect16, 8);

/* The place of a picture in the video memory: x and y of the pixels, then x
   and y of the CLUT. */
typedef struct {
    s32 x, y;
    s32 w, h;
} Rect32;
LAYOUT_SIZE(Rect32, 0x10);

/* The texture place of one digit: unk0 is u and unk2 is v. */
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} DigitUv;
LAYOUT_SIZE(DigitUv, 4);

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

/* One dragon of the roster: its kind, its form and its gear, as in
   JOB/CM.X. */
typedef struct {
    u8 species;
    u8 type;
    u8 stage;
    u8 path;
    u8 weapon;
    u8 reflector;
} RosterForm;
LAYOUT_SIZE(RosterForm, 6);

/* The battle values of one dragon of the roster, as in JOB/CM.X. */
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

/* One dragon of the demo battle. statRow is the row in gDemoStats. */
typedef struct {
    u8 species;
    u8 form;
    u8 type;
    u8 statRow;
} DemoDragon;
LAYOUT_SIZE(DemoDragon, 4);

/* The base values of a dragon of the demo battle. The gear is a random row of
   gearCount rows from gearFirst. */
typedef struct {
    u8 hp;
    u8 special;
    u8 attacks;
    u8 attackPower;
    u8 evasion;
    u8 gearFirst;
    u8 gearCount;
    u8 unused;
} DemoStats;
LAYOUT_SIZE(DemoStats, 8);

/* The model of one dragon for the model viewer. */
typedef struct {
    s16 unk0;
    s16 unk2;
} ModelPick;
LAYOUT_SIZE(ModelPick, 4);

/* One part of the picture that scrolls in the first scene of a new game. */
typedef struct {
    s32 x;
    s32 y;
    s32 h;
    s32 v;
} SceneBand;
LAYOUT_SIZE(SceneBand, 0x10);

/* The state of the dialogue window, as in JOB/O1.X. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18; /* gDlgCurCode: -1 when the text is done */
    s32 unk1C; /* gDlgPageDone: 1 while a page waits for a button */
    s32 unk20;
} DlgWork;
LAYOUT_SIZE(DlgWork, 0x24);
LAYOUT_OFFSET(DlgWork, unk18, 0x18);
LAYOUT_OFFSET(DlgWork, unk1C, 0x1C);

typedef struct {
    s32 col;
    s32 row;
    s32 len;
    s32 page;
} NameCursor;
LAYOUT_SIZE(NameCursor, 0x10);

/* A sprite of the prologue. */
typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    u8 unkE;
    u8 unkF;
    s16 unk10;
    s16 unk12;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    s32 unk20;
} PrologueSprite;
LAYOUT_SIZE(PrologueSprite, 0x24);

/* The state of the movie player. unk0 and unkC are the buffers. */
typedef struct {
    void *unk0[2];
    s32 unk8;
    void *unkC[2];
    s32 unk14;
    RECT unk18[2];
    s32 unk28;
    RECT unk2C;
    s32 unk34;
} MovieWork;
LAYOUT_SIZE_PS1(MovieWork, 0x38);

/* The display area for PutDispEnv. */
typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
} MovieDispEnv;
LAYOUT_SIZE(MovieDispEnv, 0x14);

/* ----------------------------------------------------------- lengths */

/* The number of codes in one row of text. */
#ifdef VERSION_JP
#define TYPE_NAME_LEN 2
#define GEAR_NAME_LEN 8
#define ROSTER_NAME_LEN 6
#define CARD_END_LEN 8  /* the last line of the card check */
#define MSG_LEN 15      /* the messages of the load screen */
#define HELP_LEN 15
#define ASK_LEN 18
#else
#define TYPE_NAME_LEN 7
#define GEAR_NAME_LEN 12
#define ROSTER_NAME_LEN 10
#define CARD_END_LEN 10
#define MSG_LEN 24
#define HELP_LEN 24
#define ASK_LEN 26
#endif

/* The number of codes in one text of the dialogue window, with the end
   code. */
#ifdef VERSION_JP
#define NEW_GAME_TOWN_TEXT_LEN 23
#define NEW_GAME_GREETING_TEXT_LEN 152
#define NEW_GAME_AFTER_NAME_TEXT_LEN 127
#define NEW_GAME_DRAGON_TEXT_LEN 38
#define NEW_GAME_QUESTION1_TEXT_LEN 166
#define NEW_GAME_ANSWER_EARLY_TEXT_LEN 25
#define NEW_GAME_ANSWER_LATE_TEXT_LEN 23
#define NEW_GAME_QUESTION2_TEXT_LEN 47
#define NEW_GAME_QUESTION3_TEXT_LEN 53
#define NEW_GAME_QUESTION4_TEXT_LEN 50
#define NEW_GAME_QUESTION5_TEXT_LEN 48
#else
#define NEW_GAME_TOWN_TEXT_LEN 47
#define NEW_GAME_GREETING_TEXT_LEN 173
#define NEW_GAME_AFTER_NAME_TEXT_LEN 164
#define NEW_GAME_DRAGON_TEXT_LEN 64
#define NEW_GAME_QUESTION1_TEXT_LEN 178
#define NEW_GAME_ANSWER_EARLY_TEXT_LEN 52
#define NEW_GAME_ANSWER_LATE_TEXT_LEN 45
#define NEW_GAME_QUESTION2_TEXT_LEN 90
#define NEW_GAME_QUESTION3_TEXT_LEN 92
#define NEW_GAME_QUESTION4_TEXT_LEN 42
#define NEW_GAME_QUESTION5_TEXT_LEN 20
#endif

/* The rows of the prologue text: the picture and the line in it. The last row
   of each table is zero. */
#ifdef VERSION_JP
#define PROLOGUE_ROWS1_LEN 13
#define PROLOGUE_ROWS2_LEN 4
#define PROLOGUE_ROWS3_LEN 9
#define PROLOGUE_ROWS4_LEN 9
#define PROLOGUE_ROWS5_LEN 4
#define PROLOGUE_ROWS6_LEN 5
#define PROLOGUE_ROWS 12
#else
#define PROLOGUE_ROWS1_LEN 17
#define PROLOGUE_ROWS2_LEN 3
#define PROLOGUE_ROWS3_LEN 7
#define PROLOGUE_ROWS4_LEN 8
#define PROLOGUE_ROWS5_LEN 4
#define PROLOGUE_ROWS6_LEN 2
#define PROLOGUE_ROWS 17
#endif

/* The number of dragons in the roster. */
#define ROSTER_LEN 464

/* The name entry: the grids of glyphs, the rows of page names, and the two
   lists of characters. A character is a Shift-JIS string of 3 bytes in 4. */
#ifdef VERSION_JP
#define NAME_GRIDS 3
#define NAME_PAGE_ROWS 5
#define NAME_CHARS_1 200
#define NAME_CHARS_2 39
#define NAME_CODES 8
#define NAME_STRING_SIZE 17
#else
#define NAME_GRIDS 1
#define NAME_PAGE_ROWS 1
#define NAME_CHARS_1 52
#define NAME_CHARS_2 27
#define NAME_CODES 16
#define NAME_STRING_SIZE 31
#endif

/* The name of the player as a Shift-JIS string, with the end byte. */
typedef struct {
    char s[NAME_STRING_SIZE];
} NameString;

/* A blank part of a save title, with the end byte. JP uses the blank name. */
#ifdef VERSION_JP
typedef NameString BlankTitle;
#else
typedef struct {
    char s[23];
} BlankTitle;
#endif

#ifdef VERSION_JP
#define LOAD_MESSAGE_LEN 2
#else
#define LOAD_MESSAGE_LEN 4
#endif

/* ----------------------------------------------------------- .rodata */

extern DISC_CONST char gNameChars[NAME_CHARS_1][4];
extern DISC_CONST char gNameCharsBlank[NAME_CHARS_2][4];
extern DISC_CONST char gTitlePicturesFile[10];
extern DISC_CONST char gDebugXaIndexFormat[7];
extern DISC_CONST char gDebugXaStartFormat[6];
extern DISC_CONST char gDebugXaPositionFormat[6];
extern DISC_CONST char gDebugXaEndFormat[6];
extern DISC_CONST char gDebugXaDoneFormat[6];
extern DISC_CONST char gCardBlocksFormat[11];
extern DISC_CONST char gSaveFilePrefix[13];
#ifndef VERSION_JP
extern DISC_CONST char gCardHasSaveDebugText[6];
extern DISC_CONST char gCardFullDebugText[6];
#endif
extern DISC_CONST char gLoadGamePollFormat[10];
#ifndef VERSION_JP
extern DISC_CONST BlankTitle gBlankSaveTitle;
#endif
extern DISC_CONST char gLoadFirstFileFormat[14];
extern DISC_CONST char gLoadFirstNameFormat[14];
extern DISC_CONST char gLoadFirstSumFormat[13];
extern DISC_CONST char gLoadFirstErrorText[9];
extern DISC_CONST char gLoadSecondFileFormat[14];
extern DISC_CONST char gLoadSecondNameFormat[14];
extern DISC_CONST char gLoadSecondSumFormat[13];
extern DISC_CONST char gLoadSecondErrorText[9];
extern DISC_CONST char gNewGameNameFormat[4];
extern DISC_CONST char gNewGameBattleDebugText[4];
extern DISC_CONST char gNewGamePicturesFile[10];
extern DISC_CONST char gNewGameScenesFile[10];
extern DISC_CONST NameString gBlankNameString;
extern DISC_CONST char gLogoMovieFile[16];
extern DISC_CONST char gMovieFile[13];
extern DISC_CONST char gMovieTimeoutText[24];

/* ------------------------------------------------------------- .data */

extern GlyphS gTypeNames[4][TYPE_NAME_LEN];
extern GlyphS gWeaponNames[100][GEAR_NAME_LEN];
extern GlyphS gReflectorNames[78][GEAR_NAME_LEN];
extern WeaponStats gWeaponStats[101];
extern ReflectorStats gReflectorStats[79];
extern GlyphS gNameGrids[NAME_GRIDS][9][10];
extern GlyphS (*gNameGridPages[3])[10];
extern const char *gNameCellChars[270];
extern GlyphS gNamePageLabels[NAME_PAGE_ROWS][4];
extern s32 gRosterProductIds[32];
extern GlyphS gRosterNames[ROSTER_LEN][ROSTER_NAME_LEN];
extern RosterForm gRosterForms[ROSTER_LEN];
extern RosterStats gRosterStats[ROSTER_LEN];
extern s32 gModeWordStory;
extern s32 D_800AFCA8;
extern s32 gModeWordVm;
extern s32 gModeWordCm;
extern s32 gModeWordTm;
extern s32 D_800AFCB8[3];
extern s32 gStoryStartWords[2];
extern Rect32 gTitlePicturePlaces[7];
extern RECT gNewGamePicturePlaces[10];
extern u8 gDemoStages[3];
extern DemoDragon gDemoDragons[12];
extern DemoStats gDemoStats[2];
extern u8 gTitleItemRects[56];
extern u8 gTitleItemGrid[7][3];
extern u8 gTitleGlowPalettes[14];
extern s32 gDebugXaTracks[45];
extern Rect16 gOptionsItemUvs[3];
#ifndef VERSION_JP
extern Rect16 gOptionsPicturePlaces[3];
#endif
extern ModelPick gDebugForms[20];
extern s16 gDebugSpecies[8];
extern GlyphS gDebugSpeciesNames[8][5];
extern GlyphS gDebugFormNames[20][5];
extern u8 gModelForms[12][6];
extern GlyphS gDebugBodyLabels[4][2];
extern GlyphS gDebugBodyUnits[4];
extern GlyphS gDebugStatLabels[6][4];
extern GlyphS gDebugStatUnits[6];
#ifdef VERSION_JP
extern GlyphS gNewGameCardText_jp[4][20];
extern GlyphS gNewGameHasSaveText_jp[4][20];
#else
extern GlyphS gNewGameNoCardText[4][36];
extern GlyphS gNewGameCardFullText[4][36];
extern GlyphS gNewGameHasSaveText[4][36];
extern GlyphS *gNewGameCardTexts[4];
#endif
extern GlyphS gNewGameYesNoText[CARD_END_LEN];
extern GlyphS gLoadGameCheckText[3][MSG_LEN];
extern GlyphS gLoadGameNoCardText[3][MSG_LEN];
extern GlyphS gLoadGameReadErrorText[3][MSG_LEN];
extern GlyphS gLoadGameNoSaveText[3][MSG_LEN];
extern GlyphS gLoadGameFailedText[3][MSG_LEN];
extern GlyphS gLoadGameSelectText[3][MSG_LEN];
extern GlyphS gLoadGameConfirmText[3][MSG_LEN];
extern GlyphS gLoadGameLoadingText[3][MSG_LEN];
extern GlyphS gLoadGameKeepCardText[2][HELP_LEN];
extern GlyphS gLoadGameSaveHelpText[2][ASK_LEN];
extern GlyphS *gLoadGameTexts[8];
#ifdef VERSION_JP
extern GlyphS gMonthNames[4]; /* one glyph for each unit of the date */
#else
extern GlyphS gMonthNames[12][9];
#endif
extern GlyphS gCardSlotLabel[4];
extern DigitUv gDigitUv[10];
extern Glyph gNewGameTownText[NEW_GAME_TOWN_TEXT_LEN];
extern Glyph gNewGameGreetingText[NEW_GAME_GREETING_TEXT_LEN];
extern Glyph gNewGameAfterNameText[NEW_GAME_AFTER_NAME_TEXT_LEN];
extern Glyph gNewGameDragonText[NEW_GAME_DRAGON_TEXT_LEN];
extern Glyph gNewGameQuestion1Text[NEW_GAME_QUESTION1_TEXT_LEN];
extern Glyph gNewGameAnswerEarlyText[NEW_GAME_ANSWER_EARLY_TEXT_LEN];
extern Glyph gNewGameAnswerLateText[NEW_GAME_ANSWER_LATE_TEXT_LEN];
extern Glyph gNewGameQuestion2Text[NEW_GAME_QUESTION2_TEXT_LEN];
extern Glyph gNewGameQuestion3Text[NEW_GAME_QUESTION3_TEXT_LEN];
extern Glyph gNewGameQuestion4Text[NEW_GAME_QUESTION4_TEXT_LEN];
extern Glyph gNewGameQuestion5Text[NEW_GAME_QUESTION5_TEXT_LEN];
extern Glyph *gNewGameAnswers[5];
extern Glyph *gNewGameQuestions[5];
extern SceneBand gNewGameBands[3];
extern s16 gDmChoiceLabelRows[5];
extern u16 gPrologueRows1[PROLOGUE_ROWS1_LEN][2];
extern u16 gPrologueRows2[PROLOGUE_ROWS2_LEN][2];
extern u16 gPrologueRows3[PROLOGUE_ROWS3_LEN][2];
extern u16 gPrologueRows4[PROLOGUE_ROWS4_LEN][2];
extern u16 gPrologueRows5[PROLOGUE_ROWS5_LEN][2];
extern u16 gPrologueRows6[PROLOGUE_ROWS6_LEN][2];
extern s32 gMovieWidth;
extern s32 gMovieHeight;
extern void (*gUnused_StubFuncs[2])(void);

/* ------------------------------------- .data, the work variables (the order
   in the image is not the same on the two discs) */

extern s32 gTitleGlowFrame;
extern s32 gNewGameChoice;
extern s32 gLoadGameMessage[LOAD_MESSAGE_LEN];
extern s32 gLoadGameReadRetried;
extern s32 gLoadGamePollCount;
extern s32 gDebugXaIndex;
extern s32 gDmSteps[4]; /* 1: the step of the mode, 2: its second step */
extern DlgWork gDlgWork;
extern NameCursor gNameEntryCursor;
extern s32 gPlayerNameSums[2];
extern NameString gPlayerNameString;
extern s16 gPlayerNameCodes[NAME_CODES];
extern s32 gNewGameQuestionState[2];
extern s32 gNewGameCardResult;
extern s32 gDmVars[15];
extern s16 gPrologueStep;
extern s32 gPrologueHoldFrames;
extern PrologueSprite gPrologueSprites[5];
extern s16 gPrologueFrontY;
extern s16 gPrologueZoom;
extern s16 gPrologueRowY[PROLOGUE_ROWS];
extern s16 gPrologueRowLight[PROLOGUE_ROWS];
extern s32 gPrologueTimer;
extern s32 gPrologueFrontScroll;
extern s32 gPrologueScroll;
extern u32 gMovieLastFrame;
extern u8 gUnused_StubIndex;
extern MovieWork gMovie;
extern s32 gMovieDone;
extern MovieDispEnv gMovieDispEnv;
#ifdef VERSION_JP
extern u8 D_800BED5C_jp[4];
extern u8 D_800BED80_jp[8];
extern u8 D_800BEE40_jp[8];
extern u8 D_800BEE60_jp[8];
extern u8 D_800BEE8C_jp[4];
extern u8 D_800BEE94_jp[0x14];
extern u8 D_800BEEAC_jp[0x14];
extern u8 D_800BEED0_jp[0x28];
extern u8 D_800BEF1C_jp[4];
extern u8 D_800BEF34_jp[4];
extern u8 D_800BEF74_jp[4];
extern u8 D_800BEF94_jp[4];
extern u8 D_800BEFB0_jp[0x68];
extern u8 D_800BF02C_jp[0xC];
extern u8 D_800BF03C_jp[0x14];
#else
extern u8 D_800C2550[8];
extern s32 gLoadGameDrawStep;
extern u8 D_800C2574[0x14];
extern u8 D_800C258C[0x14];
extern u8 D_800C25B0[0xA0];
extern s32 gTitleCancelled;
extern u8 D_800C2654[4];
extern u8 D_800C267C[4];
extern u8 D_800C26E0[0x10];
extern u8 D_800C26F4[0x14];
extern u8 D_800C2744[4];
extern u8 D_800C2750[8];
extern u8 D_800C2810[8];
extern u8 D_800C283C[0xC];
extern u8 D_800C287C[2];
extern u8 D_800C28BC[0x64];
#endif

/* The functions in gUnused_StubFuncs. */
void Unused_800A717C(void);
void Unused_800A7184(void);
void Unused_800A8A74(void);
void Unused_800A8A7C(void);

#endif
