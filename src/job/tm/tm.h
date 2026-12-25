#ifndef TM_H
#define TM_H

/* What JOB/TM.X defines: its types and its data. Each C file declares the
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
} CardPanel;
LAYOUT_SIZE(CardPanel, 0x20);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} ListCursor;
LAYOUT_SIZE(ListCursor, 0x10);

/* Trade_RunOfferPanel and Trade_Exchange use the members for different
   things. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} TradeWork;
LAYOUT_SIZE(TradeWork, 0x10);

/* The step of the mode is unk4. */
typedef struct {
    s32 unk0;
    s32 unk4;
} ModeStep;
LAYOUT_SIZE(ModeStep, 8);

/* The offer of one player. */
typedef struct {
    s32 state;
    s32 unk4;
    s32 cursor[2];
    s32 digit[3];
    s32 slot;
    s32 money;
} TradeOffer;
LAYOUT_SIZE(TradeOffer, 0x24);

/* ----------------------------------------------------------- lengths */

/* The number of codes in one row of text. */
#ifdef VERSION_JP
#define TYPE_NAME_LEN 2
#define SPECIES_NAME_LEN 8
#define GEAR_NAME_LEN 8
#define STAT_NAME_LEN 4
#define HEAD_LEN 15     /* the box at the top, on the card screens */
#define HEAD_OFFER_LEN 13 /* the same box, on the trade screens */
#define PANEL_LEN 11    /* a panel of one player */
#define PANEL_SHORT_LEN 8
#define OFFER_NONE_LEN 10
#define OFFER_LABEL_LEN 6
#define OFFER_END_LEN 7
#else
#define TYPE_NAME_LEN 7
#define SPECIES_NAME_LEN 12
#define GEAR_NAME_LEN 12
#define STAT_NAME_LEN 7
#define HEAD_LEN 24
#define HEAD_OFFER_LEN 24
#define PANEL_LEN 16
#define PANEL_SHORT_LEN 16
#define OFFER_NONE_LEN 16
#define OFFER_LABEL_LEN 16
#define OFFER_END_LEN 16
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
extern DISC_CONST char D_8009D93C[SAVE_TITLE_SIZE];
#ifdef VERSION_JP
extern DISC_CONST char D_8009BD68_jp[19];
#endif
extern DISC_CONST char D_8009D958[11];
extern DISC_CONST char D_8009D964[4];
extern DISC_CONST char D_8009D968[4];

/* ------------------------------------------------------------- .data */

extern GlyphS gTypeNames[4][TYPE_NAME_LEN];
extern GlyphS gWeaponNames[100][GEAR_NAME_LEN];
extern GlyphS gReflectorNames[78][GEAR_NAME_LEN];
extern WeaponStats gWeaponStats[101];
extern ReflectorStats gReflectorStats[79];
extern GlyphS gSpeciesNames[30][SPECIES_NAME_LEN];
extern IconTim D_800A7E3C[3];
#ifdef VERSION_JP
extern GlyphS gMonthNames[4]; /* one glyph for each unit of the date */
#else
extern GlyphS gMonthNames[12][9];
#endif
extern DigitUv gDigitUv[10];
extern u8 gModelForms[12][6];
#ifndef VERSION_JP
extern NamePlace gSpeciesNamePlaces[30];
#endif
extern s16 D_800A823C[2][4];
extern MenuButton gMenuButtons[7];
extern void (*gTradeSteps[5])(void);
extern Rect16 gPictureRects[7];
extern GlyphS D_800A8308[3][HEAD_LEN];
extern GlyphS D_800A8398[3][HEAD_LEN];
extern GlyphS D_800A8428[4];
extern GlyphS D_800A8430[3][HEAD_LEN];
extern GlyphS D_800A84C0[2][PANEL_LEN];
extern GlyphS D_800A8500[2][PANEL_LEN];
extern GlyphS D_800A8540[2][PANEL_LEN];
extern GlyphS D_800A8580[2][PANEL_LEN];
extern GlyphS D_800A85C0[4][PANEL_LEN];
extern GlyphS D_800A8640[2][PANEL_SHORT_LEN];
extern GlyphS D_800A8680[2][PANEL_SHORT_LEN];
extern GlyphS D_800A86C0[2][PANEL_SHORT_LEN];
extern GlyphS D_800A8700[2][PANEL_LEN];
extern GlyphS D_800A8740[2][PANEL_SHORT_LEN];
extern GlyphS D_800A8780[4][PANEL_LEN];
extern GlyphS D_800A8800[2][PANEL_LEN];
extern GlyphS D_800A8840[2][HEAD_OFFER_LEN];
extern GlyphS D_800A88A0[OFFER_NONE_LEN];
extern GlyphS D_800A88C0[2][OFFER_LABEL_LEN];
extern s16 gTradeLabelX[2];
extern GlyphS D_800A8904[OFFER_END_LEN];
extern GlyphS D_800A8924[3][HEAD_OFFER_LEN];
extern GlyphS D_800A89B4[2][PANEL_LEN];
extern GlyphS D_800A89F4[2][PANEL_LEN];
extern GlyphS D_800A8A34[2][PANEL_LEN];
extern u8 gMenuFramePalettes[14];
extern GlyphS D_800A8A84[4][STAT_NAME_LEN];
#ifndef VERSION_JP
extern u8 D_800A8ABC[4];
#endif
extern TradeWork D_800A8AC0[2];
extern s32 gCardBothReady[1];
extern u8 D_800A8AE4[12];
extern ListCursor gCardListCursors[2];
extern ModeStep gTmSubStep;
extern u8 D_800A8B18[0x18];
#ifndef VERSION_JP
extern s32 gCardPanelFlags[2];
#endif
extern s32 gMenuFrameTimer;
extern u8 D_800A8B3C[4];
extern s32 gPanelQuitFlags[2];
extern void (*D_800A8B48)(void);
extern u8 D_800A8B4C[4];
extern TradeOffer gTradeOffers[2];
extern CardPanel gCardPanels[2];
extern s32 D_800A8BD8;
extern u8 D_800A8BDC[12];

/* The steps of the mode, in gTradeSteps. */
void Trade_Load(void);
void Card_LoadBoth(void);
void Trade_Offer(void);
void Trade_Exchange(void);
void Card_SaveBoth(void);

#endif
