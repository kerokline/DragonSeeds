#ifndef SM_H
#define SM_H

/* What JOB/SM.X defines: its types and its data. Each C file declares the
   functions that it calls. The objects of the exe are in exe.h. The end of
   this file has the objects that are not in a data file yet. */

#include "common.h"
#include "disc_types.h"
#include "layout.h"
#include "exe.h"

/* A length that is not the same on the two discs. */
#ifdef VERSION_JP
#define BY_DISC(us, jp) (jp)
#else
#define BY_DISC(us, jp) (us)
#endif

/* An object that starts at a multiple of 4. The compiler aligns an array or a
   structure itself, but not one number of 1 or 2 bytes. */
#define DISC_ALIGNED __attribute__((aligned(4)))

/* The 0x24-byte record of many arrays in the overlay. The game sorts most of
   them as sprites, so it is the sprite type of the library. */
typedef GsSPRITE Unk24;

/* The record at gMiniGame (US). */
typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u32 unk8;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u16 unk12;
    /* 0x14 */ u16 unk14;
    /* 0x16 */ s16 unk16;
    /* 0x18 */ u16 unk18;
    /* 0x1A */ u16 unk1A;
    /* 0x1C */ u32 unk1C;
    /* 0x20 */ u32 unk20;
} UnkAE40;

/* Pad masks that JP tests in place of the US mask (JP round 2, measured
 * against the JP JOB/SM.X). The names are guesses: the US game confirms
 * with cross (0x40) and the JP game with circle (0x20). */
#ifdef VERSION_JP
#define SM_PAD_OK 0x20
#define SM_PAD_BACK 0x40
#define SM_PAD_CLOSE 0x60
#else
#define SM_PAD_OK 0x40
#define SM_PAD_BACK 0x10
#define SM_PAD_CLOSE 0x80
#endif

/* ----------------------------------------------------------- lengths */

/* The number of codes in one row of text. */
#ifdef VERSION_JP
#define DLG_COLS 13       /* the text box */
#define BREED_NAME_LEN 8  /* the lists of the name check */
#define BREED_WORD_1 5    /* the words of a breeding phrase */
#define BREED_WORD_2 5
#define TYPE_NAME_LEN 2
#define GEAR_NAME_LEN 8
#define SPECIES_NAME_LEN 8
#define FOREST_NAME_LEN 6
#define STAGE_NAME_LEN 3
#define STAT_LABEL_LEN 4  /* the status panel */
#define RANK_LABEL_LEN 2
#define RANK_TITLE_LEN 9
#define GEAR_LABEL_LEN 5  /* the gear panel */
#define GEAR_LINE_LEN 34
#define JUNK_NAME_LEN 5
/* The row of each text that the shops write a price into. */
#define SHOP_TOTAL_ROW 2
#define JUNK_TOTAL_ROW 2
#define JUNK_PRICE_ROW 0
/* The cell that Breed_NameDragon writes a letter of the name into. */
#define NAME_LETTER_ROW 0
#define NAME_LETTER_COL 1
#define WAGER_NAME_LEN 6
#define WAGER_LABEL_LEN 4
#define SAVE_MSG_COLS 17  /* the messages of the save screen */
#define SAVE_COLS 15
#else
#define DLG_COLS 19
#define BREED_NAME_LEN 10
#define BREED_WORD_1 12
#define BREED_WORD_2 10
#define TYPE_NAME_LEN 7
#define GEAR_NAME_LEN 12
#define SPECIES_NAME_LEN 12
#define FOREST_NAME_LEN 10
#define STAGE_NAME_LEN 11
#define STAT_LABEL_LEN 7
#define RANK_LABEL_LEN 6
#define RANK_TITLE_LEN 12
#define GEAR_LABEL_LEN 9
#define GEAR_LINE_LEN 35
#define JUNK_NAME_LEN 10
#define SHOP_TOTAL_ROW 7
#define JUNK_TOTAL_ROW 4
#define JUNK_PRICE_ROW 2
#define NAME_LETTER_ROW 1
#define NAME_LETTER_COL 6
#define WAGER_NAME_LEN 8
#define WAGER_LABEL_LEN 7
#define SAVE_MSG_COLS 24
#define SAVE_COLS 22
#endif

/* The strings of the name entry, and the lengths of strings in bytes. */
#ifdef VERSION_JP
#define NAME_GRIDS 3
#define NAME_PAGE_ROWS 5
#define NAME_CHARS_1 200
#define NAME_CHARS_2 55
#define NAME_STRING_SIZE 17
#define SAVE_TITLE_SIZE 19
#else
#define NAME_GRIDS 1
#define NAME_PAGE_ROWS 1
#define NAME_CHARS_1 52
#define NAME_CHARS_2 43
#define NAME_STRING_SIZE 31
#define SAVE_TITLE_SIZE 27
#endif

/* ------------------------------------------------------- types of data */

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

/* A place on the screen. */
typedef struct {
    s16 x;
    s16 y;
} DrawPos;
LAYOUT_SIZE(DrawPos, 4);

/* The two marks of a dialogue text (the last arguments of Dlg_DrawText). */
typedef struct {
    s8 x;
    s8 y;
} DlgMarks;
LAYOUT_SIZE(DlgMarks, 2);

/* A picture of a panel of the tournament. */
typedef struct {
    s16 x;
    s16 y;
    s16 unk4;
    s16 unk6;
} PanelSprite;
LAYOUT_SIZE(PanelSprite, 8);

/* The base values of a tournament opponent. */
typedef struct {
    s16 weight;
    s16 weightFrac;
    s16 hp;
    s16 speed;
    s16 muscle;
    s16 special;
    u8 attacks;
    u8 unused;
    s16 gearTier; /* a row of gWeaponTiers and gReflectorTiers */
} OpponentStats;
LAYOUT_SIZE(OpponentStats, 0x10);

/* The place and the size of a picture in a texture. */
typedef struct {
    u16 x;
    u16 y;
    u16 w;
    u16 h;
} TexRect;
LAYOUT_SIZE(TexRect, 8);

/* The place of one cell of the tile game. */
typedef struct {
    u16 x;
    u16 y;
} CellPos;
LAYOUT_SIZE(CellPos, 4);

/* The state of the dialogue window. It has the place of gDlgWork of
   JOB/DM.X. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 done;    /* not 0 when the text is complete */
    s32 hasMore; /* not 0 while a page waits for a button */
    s32 unk20;
    s32 unk24;
} DlgState;
LAYOUT_SIZE(DlgState, 0x28);

/* The POLY_FT4 of the PsyQ libraries. */
typedef struct {
    /* 0x00 */ u32 tag;
    /* 0x04 */ u8 r0;
    /* 0x05 */ u8 g0;
    /* 0x06 */ u8 b0;
    /* 0x07 */ u8 code;
    /* 0x08 */ s16 x0;
    /* 0x0A */ s16 y0;
    /* 0x0C */ u8 u0;
    /* 0x0D */ u8 v0;
    /* 0x0E */ u16 clut;
    /* 0x10 */ s16 x1;
    /* 0x12 */ s16 y1;
    /* 0x14 */ u8 u1;
    /* 0x15 */ u8 v1;
    /* 0x16 */ u16 tpage;
    /* 0x18 */ s16 x2;
    /* 0x1A */ s16 y2;
    /* 0x1C */ u8 u2;
    /* 0x1D */ u8 v2;
    /* 0x1E */ u16 pad1;
    /* 0x20 */ s16 x3;
    /* 0x22 */ s16 y3;
    /* 0x24 */ u8 u3;
    /* 0x25 */ u8 v3;
    /* 0x26 */ u16 pad2;
} POLY_FT4;
LAYOUT_SIZE(POLY_FT4, 0x28);

/* The tag word of a PsyQ primitive (libgpu.h P_TAG). */
typedef struct {
    u32 addr : 24;
    u32 len : 8;
} PTag;
LAYOUT_SIZE(PTag, 4);

/* A 12-byte draw primitive. */
typedef struct {
    /* 0x0 */ PTag tag;
    /* 0x4 */ u32 code[2];
} Prim0C;
LAYOUT_SIZE(Prim0C, 0xC);

/* The form of one wild dragon. */
typedef struct {
    u8 species;
    u8 type;
    u8 stage;
    u8 path;
    u8 weapon;
    u8 reflector;
} WildForm;
LAYOUT_SIZE(WildForm, 6);

/* The values of one wild dragon. */
typedef struct {
    s16 weight;
    s16 weightFrac;
    s16 hp;
    s16 special;
    s16 attacks;
    s16 muscle;
    s16 speed;
} WildStats;
LAYOUT_SIZE(WildStats, 0xE);

/* The name in the name entry as a Shift-JIS string, with the end byte. */
typedef struct {
    char s[NAME_STRING_SIZE];
} NameString;

/* For each species, the distance from its number to the first form. */
typedef struct {
    u8 v[8];
} SpeciesOffsets;
LAYOUT_SIZE(SpeciesOffsets, 8);

/* The name lists that Breed_NameDragon compares a new name with. */
typedef struct {
    const GlyphS (*v[8])[BREED_NAME_LEN];
} NameLists;
LAYOUT_SIZE_PS1(NameLists, 0x20);

/* The names of the three types, for the Nursery. */
typedef struct {
#ifdef VERSION_JP
    GlyphS v[3];
#else
    GlyphS v[3][4];
#endif
} NurseryTypeNames;

/* The next step of the lab room, for each kind of explanation. */
typedef struct {
    s32 unk0[3];
} LabSteps;
LAYOUT_SIZE(LabSteps, 0xC);

/* -------------------------------- the functions that the tables point to */

/* gSmSceneFuncs */
void Town_Load(void);
void TownMap_Run(void);
void Home_Run(void);
void WeaponStorage_Run(void);
void ReflectorStorage_Run(void);
void Records_Run(void);
void Rest_Run(void);
void Options_Run(void);
void Save_Run(void);
void WeaponShop_Run(void);
void JunkShop_Run(void);
void Lab_Run(void);
void Wager_Run(void);
void Tournament_Run(void);
void Forest_Run(void);
void Training_Run(void);
void MuscleTraining_Run(void);
void SpecialTraining_Run(void);
void ForestFarewell_Run(void);
void Scene_Unused(void);
/* gWeaponShopSteps */
void WeaponShop_Init(void);
void WeaponShop_Greet(void);
void WeaponShop_Menu(void);
void WeaponShop_Browse(void);
void WeaponShop_Leave(void);
void WeaponShop_Explain(void);
void WeaponShop_Buy(void);
void WeaponShop_AskEquip(void);
void WeaponShop_OldGear(void);
void WeaponShop_SendHome(void);
/* gJunkShopSteps */
void JunkShop_Init(void);
void JunkShop_Greet(void);
void JunkShop_Menu(void);
void JunkShop_BuyItem(void);
void JunkShop_Leave(void);
void JunkShop_Intro(void);
void JunkShop_UseItem(void);
void JunkShop_BuyGear(void);
void JunkShop_AskEquip(void);
void JunkShop_OldGear(void);
void JunkShop_SendHome(void);
void JunkShop_SellTrophy(void);
/* gLabRoomFuncs */
void Lab_Init(void);
void Lab_Reception(void);
void Lab_BreedRoom(void);
void Lab_Biobank(void);
void Lab_Nursery(void);
/* gReceptionSteps */
void Reception_Greet(void);
void Reception_Talk(void);
void Reception_Menu(void);
void Reception_Leave(void);
/* gBreedSteps */
void Breed_Intro(void);
void Breed_Menu(void);
void Breed_PickSpecies(void);
void Breed_PhraseSelect(void);
void Breed_Combine(void);
void Breed_PhraseConfirm(void);
void Breed_NameDragon(void);
void Breed_Explain(void);
/* gBiobankSteps */
void Biobank_Greet(void);
void Biobank_Menu(void);
void Biobank_Cells(void);
void Biobank_Explain(void);
/* gNurserySteps */
void Nursery_Greet(void);
void Nursery_Menu(void);
void Nursery_Explain(void);
void Nursery_ShowDragon(void);
void Nursery_MakeDragon(void);

/* ------------------------------------------------------ data_entry.c */

extern DISC_CONST char D_8009D718[NAME_CHARS_1][4];
extern DISC_CONST char D_8009D7E8[NAME_CHARS_2][4];
extern DISC_CONST char D_8009D894[4];
extern DISC_CONST char D_8009D898[10];
extern DISC_CONST char D_8009D8A4[12];
extern DISC_CONST char D_8009D8B0[12];

/* ------------------------------------------------------ data_scene.c */

extern DISC_CONST char D_8009D8D4[12];
extern DISC_CONST char D_8009D8E0[12];
extern DISC_CONST char D_8009D8EC[12];
extern DISC_CONST char D_8009D8F8[12];

/* ---------------------------------------------------- data_weapons.c */

extern DISC_CONST char D_8009D928[13];

/* ------------------------------------------------- data_reflectors.c */

extern DISC_CONST char D_8009D950[13];

/* ------------------------------------------------------ data_ranks.c */

extern DISC_CONST char D_8009D978[13];

/* ------------------------------------------------------- data_save.c */

extern DISC_CONST char D_8009D9E8[13] DISC_ALIGNED;
extern DISC_CONST char D_8009D9F8[SAVE_TITLE_SIZE] DISC_ALIGNED;
#ifdef VERSION_JP
extern DISC_CONST char D_8009C07C_jp[19];
#endif
extern DISC_CONST char D_8009DA14[6];
extern DISC_CONST char D_8009DA1C[10];
extern DISC_CONST char D_8009DA28[4];
extern DISC_CONST char D_8009DA2C[4];
extern DISC_CONST char D_8009DA30[9];
extern DISC_CONST char D_8009DA3C[11];
extern DISC_CONST char D_8009DA48[10];
extern GlyphS D_800E4F44[3][SAVE_MSG_COLS];
extern GlyphS D_800E4FD4[3][SAVE_MSG_COLS];
extern GlyphS D_800E5064[3][SAVE_MSG_COLS];
extern GlyphS D_800E50F4[3][SAVE_MSG_COLS];
extern GlyphS D_800E5184[3][SAVE_MSG_COLS];
extern GlyphS D_800E5214[3][SAVE_MSG_COLS];
extern GlyphS D_800E52A4[3][SAVE_MSG_COLS];
extern GlyphS D_800E5334[3][SAVE_MSG_COLS];
extern GlyphS D_800E53C4[3][SAVE_MSG_COLS];
extern GlyphS D_800E5454[3][SAVE_MSG_COLS];
extern GlyphS D_800E54E4[3][SAVE_MSG_COLS];
extern GlyphS D_800E5574[3][SAVE_MSG_COLS];
extern GlyphS D_800E5604[3][SAVE_MSG_COLS];
extern GlyphS D_800E5694[3][SAVE_MSG_COLS];
extern GlyphS D_800E5724[3][SAVE_MSG_COLS];
extern GlyphS D_800E57B4[3][SAVE_MSG_COLS];
extern GlyphS D_800E5844[3][SAVE_MSG_COLS];
extern GlyphS D_800E58D4[3][SAVE_MSG_COLS];
extern GlyphS D_800E5964[3][SAVE_COLS];
extern GlyphS D_800E59E8[2][SAVE_COLS];
extern GlyphS D_800E5A40[3][SAVE_COLS];
extern GlyphS D_800E5AC4[2][SAVE_COLS];
extern GlyphS *D_800E5B1C[18];
extern GlyphS D_800E5B64[2][SAVE_COLS];
extern GlyphS D_800E5BBC[8];

/* ------------------------------------------------------ data_wager.c */

extern DISC_CONST char D_8009DBEC[12];
extern GlyphS D_800E5BCC[BY_DISC(22, 34)][DLG_COLS];
extern GlyphS D_800E5F10[BY_DISC(14, 7)][DLG_COLS];
extern GlyphS D_800E6124[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS D_800E62A0[BY_DISC(7, 10)][DLG_COLS];
extern GlyphS D_800E63AC[7][DLG_COLS];
extern GlyphS D_800E64B8[4][DLG_COLS];
extern GlyphS D_800E6550[4][DLG_COLS];
extern GlyphS D_800E65E8[4][DLG_COLS];
extern GlyphS D_800E6680[4][DLG_COLS];
extern GlyphS D_800E6718[7][DLG_COLS];
extern GlyphS D_800E6824[BY_DISC(13, 37)][DLG_COLS];
extern GlyphS D_800E6A14[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS *D_800E6B90[15];
extern GlyphS D_800E6BCC[4][DLG_COLS];
extern GlyphS D_800E6C64[4][DLG_COLS];
extern GlyphS D_800E6CFC[4][DLG_COLS];
extern GlyphS D_800E6D94[4][DLG_COLS];
extern GlyphS D_800E6E2C[4][DLG_COLS];
extern GlyphS D_800E6EC4[4][DLG_COLS];
extern GlyphS D_800E6F5C[4][DLG_COLS];
extern GlyphS D_800E6FF4[4][DLG_COLS];
extern GlyphS D_800E708C[4][DLG_COLS];
extern GlyphS D_800E7124[4][DLG_COLS];
extern GlyphS D_800E71BC[4][DLG_COLS];
extern GlyphS D_800E7254[4][DLG_COLS];
extern GlyphS D_800E72EC[4][DLG_COLS];
extern GlyphS D_800E7384[4][DLG_COLS];
extern GlyphS D_800E741C[4][DLG_COLS];
extern GlyphS D_800E74B4[4][DLG_COLS];
extern GlyphS D_800E754C[4][DLG_COLS];
extern GlyphS D_800E75E4[4][DLG_COLS];
extern GlyphS D_800E767C[4][DLG_COLS];
extern GlyphS D_800E7714[4][DLG_COLS];
extern GlyphS D_800E77AC[4][DLG_COLS];
extern GlyphS *D_800E7844[20];
extern GlyphS D_800E7894[4][DLG_COLS];
extern GlyphS D_800E792C[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800E7A38[4][DLG_COLS];
extern GlyphS D_800E7AD0[4][DLG_COLS];
extern GlyphS D_800E7B68[4][DLG_COLS];
extern GlyphS D_800E7C00[4][DLG_COLS];
extern GlyphS D_800E7C98[4][DLG_COLS];
extern GlyphS D_800E7D30[4][DLG_COLS];
extern GlyphS D_800E7DC8[4][DLG_COLS];
extern GlyphS D_800E7E60[4][DLG_COLS];
extern GlyphS D_800E7EF8[4][DLG_COLS];
extern GlyphS D_800E7F90[4][DLG_COLS];
extern GlyphS D_800E8028[4][DLG_COLS];
extern GlyphS D_800E80C0[4][DLG_COLS];
extern GlyphS D_800E8158[4][DLG_COLS];
extern GlyphS D_800E81F0[4][DLG_COLS];
extern GlyphS D_800E8288[4][DLG_COLS];
extern GlyphS D_800E8320[4][DLG_COLS];
extern GlyphS D_800E83B8[4][DLG_COLS];
extern GlyphS D_800E8450[4][DLG_COLS];
extern GlyphS *D_800E84E8[20];
extern GlyphS D_800E8538[4][DLG_COLS];
extern GlyphS D_800E85D0[4][DLG_COLS];
extern GlyphS D_800E8668[4][DLG_COLS];
extern GlyphS D_800E8700[4][DLG_COLS];
extern GlyphS D_800E8798[4][DLG_COLS];
extern GlyphS D_800E8830[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800E893C[4][DLG_COLS];
extern GlyphS D_800E89D4[4][DLG_COLS];
extern GlyphS D_800E8A6C[4][DLG_COLS];
extern GlyphS D_800E8B04[4][DLG_COLS];
extern GlyphS D_800E8B9C[4][DLG_COLS];
extern GlyphS D_800E8C34[4][DLG_COLS];
extern GlyphS D_800E8CCC[4][DLG_COLS];
extern GlyphS D_800E8D64[4][DLG_COLS];
extern GlyphS D_800E8DFC[4][DLG_COLS];
extern GlyphS D_800E8E94[4][DLG_COLS];
extern GlyphS D_800E8F2C[4][DLG_COLS];
extern GlyphS D_800E8FC4[4][DLG_COLS];
extern GlyphS D_800E905C[4][DLG_COLS];
extern GlyphS D_800E90F4[4][DLG_COLS];
extern GlyphS *D_800E918C[20];
extern GlyphS D_800E91DC[4][DLG_COLS];
extern GlyphS D_800E9274[4][DLG_COLS];
extern GlyphS D_800E930C[BY_DISC(5, 4)][DLG_COLS];
extern GlyphS D_800E93CC[4][DLG_COLS];
extern GlyphS D_800E9464[4][DLG_COLS];
extern GlyphS D_800E94FC[4][DLG_COLS];
extern GlyphS D_800E9594[4][DLG_COLS];
extern GlyphS D_800E962C[4][DLG_COLS];
extern GlyphS D_800E96C4[4][DLG_COLS];
extern GlyphS D_800E975C[4][DLG_COLS];
extern GlyphS D_800E97F4[4][DLG_COLS];
extern GlyphS D_800E988C[4][DLG_COLS];
extern GlyphS D_800E9924[4][DLG_COLS];
extern GlyphS D_800E99BC[4][DLG_COLS];
extern GlyphS D_800E9A54[4][DLG_COLS];
extern GlyphS D_800E9AEC[4][DLG_COLS];
extern GlyphS D_800E9B84[4][DLG_COLS];
extern GlyphS D_800E9C1C[4][DLG_COLS];
extern GlyphS D_800E9CB4[4][DLG_COLS];
extern GlyphS D_800E9D4C[4][DLG_COLS];
extern GlyphS *D_800E9DE4[20];
extern GlyphS D_800E9E34[4][DLG_COLS];
extern GlyphS D_800E9ECC[4][DLG_COLS];
extern GlyphS D_800E9F64[4][DLG_COLS];
extern GlyphS D_800E9FFC[4][DLG_COLS];
extern GlyphS D_800EA094[4][DLG_COLS];
extern GlyphS D_800EA12C[4][DLG_COLS];
extern GlyphS D_800EA1C4[7][DLG_COLS];
extern GlyphS *D_800EA2D0[7];
extern GlyphS D_800EA2EC[4][DLG_COLS];
extern GlyphS D_800EA384[BY_DISC(34, 37)][DLG_COLS];
extern u8 D_800EA890[3][4];
extern s32 gWagerStakes[3][2];
extern u8 gWagerSpecies[10];
extern GlyphS D_800EA8C0[3][WAGER_LABEL_LEN];

/* ------------------------------------------------- data_tournament.c */

extern DISC_CONST char D_8009DCB0[8];
extern DISC_CONST char D_8009DCB8[12];
extern DISC_CONST char D_8009DCC4[8];
extern DISC_CONST char D_8009DCCC[10];
extern u8 gWagerStrengths[3][2];
extern GlyphS D_800EA8F4[BY_DISC(13, 16)][DLG_COLS];
extern GlyphS D_800EAAE4[BY_DISC(43, 40)][DLG_COLS];
extern GlyphS D_800EB148[4][DLG_COLS];
extern GlyphS D_800EB1E0[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800EB2EC[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS *D_800EB3F8[3];
extern GlyphS D_800EB404[4][DLG_COLS];
extern GlyphS D_800EB49C[4][DLG_COLS];
extern GlyphS D_800EB534[BY_DISC(47, 46)][DLG_COLS];
extern GlyphS D_800EBC30[4][DLG_COLS];
extern GlyphS D_800EBCC8[4][DLG_COLS];
extern GlyphS D_800EBD60[7][DLG_COLS];
extern GlyphS D_800EBE6C[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800EBF78[7][DLG_COLS];
extern GlyphS *D_800EC084[5];
extern GlyphS D_800EC098[BY_DISC(13, 7)][DLG_COLS];
extern GlyphS D_800EC288[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS *D_800EC404[4];
extern GlyphS D_800EC414[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS D_800EC590[7][DLG_COLS];
extern GlyphS D_800EC69C[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EC734[7][DLG_COLS];
extern GlyphS D_800EC840[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800EC94C[4][DLG_COLS];
extern GlyphS D_800EC9E4[BY_DISC(10, 4)][DLG_COLS];
extern GlyphS *D_800ECB60[7];
extern GlyphS D_800ECB7C[4][DLG_COLS];
extern GlyphS D_800ECC14[4][DLG_COLS];
extern GlyphS D_800ECCAC[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800ECDB8[4][DLG_COLS];
extern GlyphS D_800ECE50[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800ECF5C[4][DLG_COLS];
extern GlyphS D_800ECFF4[4][DLG_COLS];
extern GlyphS D_800ED08C[4][DLG_COLS];
extern GlyphS D_800ED124[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800ED230[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800ED2C8[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS D_800ED444[7][DLG_COLS];
extern GlyphS D_800ED550[7][DLG_COLS];
extern GlyphS D_800ED65C[10][DLG_COLS];
extern GlyphS D_800ED7D8[BY_DISC(7, 10)][DLG_COLS];
extern GlyphS D_800ED8E4[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800ED97C[7][DLG_COLS];
extern GlyphS D_800EDA88[7][DLG_COLS];
extern GlyphS D_800EDB94[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EDC2C[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EDCC4[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EDD5C[7][DLG_COLS];
extern GlyphS D_800EDE68[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EDF00[7][DLG_COLS];
extern GlyphS D_800EE00C[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EE0A4[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EE13C[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EE1D4[4][DLG_COLS];
extern GlyphS D_800EE26C[4][DLG_COLS];
extern GlyphS D_800EE304[4][DLG_COLS];
extern GlyphS D_800EE39C[7][DLG_COLS];
extern GlyphS D_800EE4A8[7][DLG_COLS];
extern GlyphS D_800EE5B4[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EE64C[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EE6E4[BY_DISC(7, 10)][DLG_COLS];
extern GlyphS D_800EE7F0[BY_DISC(7, 10)][DLG_COLS];
extern GlyphS D_800EE8FC[BY_DISC(4, 10)][DLG_COLS];
extern GlyphS D_800EE994[4][DLG_COLS];
extern GlyphS D_800EEA2C[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EEAC4[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EEB5C[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EEBF4[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EEC8C[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EED24[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EEDBC[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EEE54[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EEEEC[BY_DISC(3, 6)][DLG_COLS];
extern GlyphS *D_800EEF60[56];
extern DlgMarks D_800EF040[56];
extern GlyphS D_800EF0B0[8][DLG_COLS];
extern GlyphS D_800EF1E0[BY_DISC(7, 16)][DLG_COLS];
extern GlyphS D_800EF2EC[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800EF3F8[4][DLG_COLS];
extern GlyphS D_800EF490[7][DLG_COLS];
extern GlyphS D_800EF59C[7][DLG_COLS];
extern GlyphS D_800EF6A8[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EF740[7][DLG_COLS];
extern GlyphS D_800EF84C[7][DLG_COLS];
extern GlyphS D_800EF958[4][DLG_COLS];
extern GlyphS D_800EF9F0[4][DLG_COLS];
extern GlyphS D_800EFA88[BY_DISC(13, 34)][DLG_COLS];
extern GlyphS D_800EFC78[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EFD10[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EFDA8[BY_DISC(4, 10)][DLG_COLS];
extern GlyphS D_800EFE40[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EFED8[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800EFF70[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS *D_800F0008[15];
extern GlyphS D_800F0044[BY_DISC(4, 13)][DLG_COLS];
extern GlyphS D_800F00DC[BY_DISC(10, 31)][DLG_COLS];
extern GlyphS D_800F0258[BY_DISC(7, 10)][DLG_COLS];
extern GlyphS D_800F0364[10][DLG_COLS];
extern GlyphS D_800F04E0[BY_DISC(4, 10)][DLG_COLS];
extern GlyphS D_800F0578[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800F0610[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800F071C[BY_DISC(7, 19)][DLG_COLS];
extern GlyphS D_800F0828[7][DLG_COLS];
extern GlyphS D_800F0934[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800F09CC[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800F0A64[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS *D_800F0AFC[15];
#ifdef VERSION_JP
extern DlgMarks D_800E9CD8_jp[4];
extern GlyphS D_800E9CE0_jp[8][DLG_COLS];
#endif
extern u8 D_800F0B38[3][4];
extern PanelSprite D_800F0B44[2];
extern u8 D_800F0B54[BY_DISC(52, 51)][4];
extern s16 gTournamentPrizes[4][5];
extern u8 gOpponentNamePlaces[10][3][2];
extern u8 gTournamentClassPlaces[4][2];
extern u8 gTournamentLossDivisors[4];
extern s16 gTournamentOpponents[45][8];
extern s16 gWdcOpponents[6][8];
extern OpponentStats gTournamentOpponentStats[45];
extern OpponentStats gWdcOpponentStats[6];
extern s16 gTournamentStatSpread[4][8];
extern u8 D_800F1334[44];
/* The WDC bout reads row 5 of a table of 4 rows. The number is in the object after the table,
   which a host can put in another place. */
#ifdef PSX
#define WDC_WEIGHT_SPREAD gTournamentStatSpread[5][1]
#else
#define WDC_WEIGHT_SPREAD ((s16)(D_800F1334[18] | D_800F1334[19] << 8))
#endif
/* Wager_Run writes two colors of gSprites[13] to [15], and the array has 10 entries. On the PS1
   that place is in the list of the card files (US), or in the table of contents of the disc
   (JP). A host writes the same bytes of the same object. */
#ifdef PSX
#define WAGER_LOST_SPRITE(i) gSprites[13 + (i)]
#elif defined(VERSION_JP)
#define WAGER_LOST_SPRITE(i) ((GsSPRITE *)&D_80088500[0x34])[i]
#else
#define WAGER_LOST_SPRITE(i) ((GsSPRITE *)((u8 *)gCardFileInfo + 0x54))[i]
#endif
extern u8 gWeaponTiers[8][4];
extern u8 gReflectorTiers[8][2];

/* ----------------------------------------------------- data_forest.c */

extern DISC_CONST char D_8009DE64[6];
extern DISC_CONST char D_8009DE6C[6];
extern DISC_CONST char D_8009DE74[12];
extern GlyphS D_800F1390[BY_DISC(7, 22)][DLG_COLS];
extern GlyphS D_800F149C[4][DLG_COLS];
extern GlyphS D_800F1534[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS D_800F16B0[7][DLG_COLS];
extern GlyphS D_800F17BC[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS *D_800F1938[5];
extern GlyphS D_800F194C[BY_DISC(16, 10)][DLG_COLS];
extern GlyphS D_800F1BAC[4][DLG_COLS];
extern GlyphS D_800F1C44[4][DLG_COLS];
extern GlyphS D_800F1CDC[4][DLG_COLS];
extern GlyphS D_800F1D74[BY_DISC(3, 4)][DLG_COLS];
/* Dlg_DrawText reads the first glyph of the next page. The US text D_800F1D74 has one page and
   no row after it. The PS1 reads the two bytes between it and the next object, which are 0. A
   host can have other bytes there. */
#if defined(PSX) || defined(VERSION_JP)
#define DLG_NEXT_PAGE(text, at) (text)[at]
#else
#define DLG_NEXT_PAGE(text, at) \
    ((const void *)&(text)[at] == (const void *)(D_800F1D74 + 3) ? 0 : (text)[at])
#endif
extern GlyphS D_800F1DE8[BY_DISC(58, 52)][DLG_COLS];
extern GlyphS D_800F2684[22][DLG_COLS];
extern GlyphS D_800F29C8[BY_DISC(31, 28)][DLG_COLS];
extern GlyphS D_800F2E64[BY_DISC(25, 22)][DLG_COLS];
extern GlyphS *D_800F321C[4];
extern GlyphS D_800F322C[4][DLG_COLS];
extern GlyphS D_800F32C4[4][DLG_COLS];
extern GlyphS D_800F335C[4][DLG_COLS];
extern GlyphS D_800F33F4[BY_DISC(7, 10)][DLG_COLS];
extern u8 D_800F3500[4][4];
extern u8 D_800F3510[3][4];
extern u8 D_800F351C[3][4];
extern u8 D_800F3528[2][4];
extern u8 (*D_800F3530[4])[4];
extern s32 gForestMenuCounts[4];
extern s32 D_800F3550[4][4];
extern u8 D_800F3590[4][4];
extern GlyphS D_800F35A0[BY_DISC(10, 31)][DLG_COLS];
extern GlyphS D_800F371C[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS *D_800F37B4[2];

/* --------------------------------------------------- data_training.c */

extern DISC_CONST char D_8009DF50[12];
extern DISC_CONST char D_8009DF5C[10];
extern DISC_CONST char D_8009DF68[4];
extern DISC_CONST char D_8009DF6C[4];
extern GlyphS D_800F37BC[BY_DISC(13, 10)][DLG_COLS];
extern GlyphS D_800F39AC[4][DLG_COLS];
extern GlyphS D_800F3A44[BY_DISC(19, 13)][DLG_COLS];
extern GlyphS D_800F3D18[10][DLG_COLS];
extern GlyphS D_800F3E94[7][DLG_COLS];
extern GlyphS D_800F3FA0[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800F40AC[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800F41B8[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800F42C4[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS D_800F4440[BY_DISC(7, 10)][DLG_COLS];
extern GlyphS D_800F454C[BY_DISC(4, 10)][DLG_COLS];
extern GlyphS D_800F45E4[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800F467C[7][DLG_COLS];
extern GlyphS D_800F4788[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800F4894[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800F49A0[7][DLG_COLS];
extern GlyphS D_800F4AAC[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS *D_800F4C28[16];
extern DlgMarks D_800F4C68[16];
extern GlyphS D_800F4C88[4][DLG_COLS];
extern GlyphS D_800F4D20[4][DLG_COLS];
extern GlyphS D_800F4DB8[BY_DISC(10, 16)][DLG_COLS];
extern GlyphS D_800F4F34[4][DLG_COLS];
extern GlyphS D_800F4FCC[4][DLG_COLS];
extern GlyphS D_800F5064[4][DLG_COLS];
extern GlyphS D_800F50FC[4][DLG_COLS];
extern GlyphS *D_800F5194[7];
extern GlyphS D_800F51B0[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800F52BC[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800F53C8[BY_DISC(13, 4)][DLG_COLS];
extern GlyphS *D_800F55B8[3];
#ifndef VERSION_JP
extern GlyphS D_800F55C4[4][DLG_COLS];
extern GlyphS D_800F565C[4][DLG_COLS];
extern GlyphS D_800F56F4[37][DLG_COLS];
extern GlyphS D_800F5C74[4][DLG_COLS];
extern GlyphS D_800F5D0C[7][DLG_COLS];
extern GlyphS D_800F5E18[28][DLG_COLS];
extern GlyphS D_800F6240[4][DLG_COLS];
extern GlyphS D_800F62D8[4][DLG_COLS];
extern GlyphS D_800F6370[19][DLG_COLS];
#endif
#ifdef VERSION_JP
extern GlyphS D_800ED2E8_jp[4][DLG_COLS];
extern GlyphS D_800ED350_jp[4][DLG_COLS];
extern GlyphS D_800ED3B8_jp[28][DLG_COLS];
extern GlyphS D_800ED690_jp[4][DLG_COLS];
extern GlyphS D_800ED6F8_jp[4][DLG_COLS];
extern GlyphS D_800ED760_jp[22][DLG_COLS];
extern GlyphS D_800ED99C_jp[4][DLG_COLS];
extern GlyphS D_800EDA04_jp[4][DLG_COLS];
extern GlyphS D_800EDA6C_jp[25][DLG_COLS];
#endif
extern GlyphS *D_800F6644[9];
extern GlyphS D_800F6668[3][DLG_COLS];
extern GlyphS D_800F66DC[4][DLG_COLS];
extern GlyphS D_800F6774[4][DLG_COLS];
extern GlyphS D_800F680C[4][DLG_COLS];
extern GlyphS D_800F68A4[4][DLG_COLS];
extern GlyphS D_800F693C[4][DLG_COLS];
extern GlyphS D_800F69D4[4][DLG_COLS];
extern GlyphS D_800F6A6C[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800F6B78[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800F6C84[BY_DISC(5, 3)][DLG_COLS];
extern GlyphS *D_800F6D44[8];
extern u8 D_800F6D64[3][4];
extern u8 D_800F6D70[3][4];
extern u8 D_800F6D7C[3][4];
extern s32 gTrainingFees[7];
extern RECT D_800F6DA4[10];

/* ----------------------------------------------------- data_growth.c */

extern DISC_CONST NameString D_8009E050;
extern DISC_CONST char D_8009E070[7];
extern DISC_CONST char D_8009E078[8];
extern DISC_CONST char D_8009E080[8];
extern DISC_CONST char D_8009E088[20];
extern DISC_CONST char D_8009E09C[19];
extern DISC_CONST char D_8009E0B0[12];
extern DISC_CONST char D_8009E0BC[9];

/* ------------------------------------------------------- data_shop.c */

extern DISC_CONST u8 gShopWeaponPicBase[4];
extern DISC_CONST u8 gShopReflectorPicBase[4];
extern GlyphS D_800F6DF4[4][TYPE_NAME_LEN];
extern GlyphS gShopWeaponNames[100][GEAR_NAME_LEN];
extern GlyphS gShopReflectorNames[78][GEAR_NAME_LEN];
extern WeaponStats gShopWeaponStats[101];
extern ReflectorStats gShopReflectorStats[79];
extern u8 gWeaponShopSale;
extern u8 gShopGearKind;
extern u8 gShopWeaponStock[3][8];
extern u8 gShopReflectorStock[3][8];
extern GlyphS D_800F8780[3][34];
extern GlyphS D_800F884C[3][GEAR_LINE_LEN];
extern u8 gShopRowStarts[2][3];
extern u8 gEndingStep;
extern s16 D_800F8928[12][2];
extern s16 D_800F8958[13][2];
extern void (*gWeaponShopSteps[10])(void);
extern u8 D_800F89B4[4][4];
extern u8 D_800F89C4[4][4];
extern GlyphS D_800F89D4[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS D_800F8B50[13][DLG_COLS];
extern GlyphS D_800F8D40[7][DLG_COLS];
extern GlyphS D_800F8E4C[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800F8F58[4][DLG_COLS];
extern GlyphS D_800F8FF0[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800F90FC[4][DLG_COLS];
extern GlyphS D_800F9194[4][DLG_COLS];
extern GlyphS D_800F922C[4][DLG_COLS];
extern GlyphS D_800F92C4[BY_DISC(13, 7)][DLG_COLS];
extern GlyphS D_800F94B4[7][DLG_COLS];
extern GlyphS D_800F95C0[BY_DISC(10, 4)][DLG_COLS];
extern GlyphS D_800F973C[4][DLG_COLS];
extern GlyphS *D_800F97D4[10];
extern GlyphS D_800F97FC[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS D_800F9978[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800F9A84[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS D_800F9C00[BY_DISC(16, 7)][DLG_COLS];
extern GlyphS *D_800F9E60[3];
extern GlyphS D_800F9E6C[4][DLG_COLS];
extern GlyphS D_800F9F04[4][DLG_COLS];
extern GlyphS D_800F9F9C[4][DLG_COLS];
extern GlyphS D_800FA034[4][DLG_COLS];
extern GlyphS D_800FA0CC[4][DLG_COLS];
extern GlyphS D_800FA164[BY_DISC(10, 4)][DLG_COLS];
extern GlyphS D_800FA2E0[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800FA3EC[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800FA4F8[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800FA604[4][DLG_COLS];
extern GlyphS D_800FA69C[BY_DISC(28, 31)][DLG_COLS];
extern GlyphS D_800FAAC4[BY_DISC(34, 25)][DLG_COLS];
extern GlyphS *D_800FAFD0[2];
extern GlyphS D_800FAFD8[4][DLG_COLS];
extern GlyphS D_800FB070[4][DLG_COLS];
extern GlyphS D_800FB108[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800FB214[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800FB320[7][DLG_COLS];
extern GlyphS D_800FB42C[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS *D_800FB538[5];
extern GlyphS D_800FB54C[4][TYPE_NAME_LEN];

/* ------------------------------------------------------- data_junk.c */

extern DISC_CONST char D_8009E0E4[11];
extern GlyphS gJunkWeaponNames[100][GEAR_NAME_LEN];
extern GlyphS gJunkReflectorNames[78][GEAR_NAME_LEN];
extern WeaponStats gJunkWeaponStats[101];
extern ReflectorStats gJunkReflectorStats[79];
extern u8 gJunkItemsLeft;
extern GlyphS D_800FCEA8[10][JUNK_NAME_LEN];
extern s16 gJunkItemPrices[10];
extern void (*gJunkShopSteps[12])(void);
extern u8 D_800FCFB4[4][4];
extern GlyphS D_800FCFC4[22][DLG_COLS];
extern GlyphS D_800FD308[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS D_800FD484[7][DLG_COLS];
extern GlyphS D_800FD590[4][DLG_COLS];
extern GlyphS D_800FD628[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800FD734[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800FD840[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS *D_800FD8D8[4];
extern GlyphS D_800FD8E8[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800FD9F4[4][DLG_COLS];
extern GlyphS D_800FDA8C[4][DLG_COLS];
extern GlyphS D_800FDB24[4][DLG_COLS];
extern GlyphS D_800FDBBC[4][DLG_COLS];
extern GlyphS D_800FDC54[4][DLG_COLS];
extern GlyphS D_800FDCEC[4][DLG_COLS];
extern GlyphS *D_800FDD84[7];
extern GlyphS D_800FDDA0[4][DLG_COLS];
extern GlyphS *D_800FDE38[4];
extern GlyphS D_800FDE48[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800FDEE0[4][DLG_COLS];
#ifdef VERSION_JP
extern GlyphS D_800F2D38_jp[4][DLG_COLS];
#endif
extern GlyphS D_800FDF78[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_800FE010[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS *D_800FE18C[3];
extern GlyphS D_800FE198[10][DLG_COLS];
extern GlyphS D_800FE314[4][DLG_COLS];
extern GlyphS D_800FE3AC[4][DLG_COLS];
extern GlyphS D_800FE444[4][DLG_COLS];
extern GlyphS D_800FE4DC[4][DLG_COLS];
extern GlyphS D_800FE574[BY_DISC(13, 10)][DLG_COLS];
extern GlyphS D_800FE764[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS D_800FE8E0[4][DLG_COLS];
extern GlyphS D_800FE978[4][DLG_COLS];
extern GlyphS D_800FEA10[4][DLG_COLS];
extern GlyphS D_800FEAA8[4][DLG_COLS];
extern GlyphS D_800FEB40[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800FEC4C[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800FED58[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800FEE64[4][DLG_COLS];
extern GlyphS D_800FEEFC[4][DLG_COLS];
extern GlyphS D_800FEF94[4][DLG_COLS];
extern GlyphS D_800FF02C[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800FF138[4][DLG_COLS];
extern GlyphS D_800FF1D0[4][DLG_COLS];
extern GlyphS D_800FF268[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS *D_800FF374[10];
extern GlyphS D_800FF39C[4][DLG_COLS];
extern GlyphS D_800FF434[4][DLG_COLS];
extern GlyphS D_800FF4CC[4][DLG_COLS];
extern GlyphS D_800FF564[4][DLG_COLS];
extern GlyphS *D_800FF5FC[4];
extern GlyphS D_800FF60C[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800FF718[4][DLG_COLS];
extern GlyphS D_800FF7B0[4][DLG_COLS];
extern GlyphS D_800FF848[4][DLG_COLS];
extern GlyphS D_800FF8E0[4][DLG_COLS];
extern GlyphS *D_800FF978[4];
extern GlyphS D_800FF988[4][DLG_COLS];
extern GlyphS D_800FFA20[4][DLG_COLS];
extern GlyphS D_800FFAB8[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_800FFBC4[4][DLG_COLS];
extern GlyphS D_800FFC5C[4][DLG_COLS];
extern GlyphS D_800FFCF4[4][DLG_COLS];
extern GlyphS D_800FFD8C[BY_DISC(19, 31)][DLG_COLS];
extern GlyphS D_80100060[4][DLG_COLS];
extern GlyphS D_801000F8[4][DLG_COLS];
extern GlyphS D_80100190[4][DLG_COLS];
extern GlyphS D_80100228[4][DLG_COLS];
extern GlyphS D_801002C0[4][DLG_COLS];
extern GlyphS *D_80100358[5];
extern GlyphS D_8010036C[4][DLG_COLS];
extern GlyphS D_80100404[4][DLG_COLS];
extern GlyphS D_8010049C[4][DLG_COLS];
extern GlyphS D_80100534[4][DLG_COLS];
extern GlyphS D_801005CC[4][DLG_COLS];
extern GlyphS D_80100664[4][DLG_COLS];
extern GlyphS D_801006FC[4][DLG_COLS];
extern GlyphS D_80100794[4][DLG_COLS];
extern GlyphS D_8010082C[4][DLG_COLS];
extern GlyphS D_801008C4[4][DLG_COLS];
extern GlyphS *D_8010095C[10];
extern GlyphS D_80100984[4][DLG_COLS];
extern GlyphS D_80100A1C[4][DLG_COLS];
extern GlyphS D_80100AB4[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS *D_80100BC0[4];

/* ------------------------------------------------------ data_breed.c */

extern DISC_CONST u8 gNurseryBoostMarkX[7];
extern DISC_CONST GlyphS gBreedWordsFirst[16][BREED_WORD_1];
extern DISC_CONST GlyphS gBreedWordLink[BY_DISC(2, 6)];
extern DISC_CONST GlyphS gBreedWordsSecond[16][BREED_WORD_2];
#ifdef VERSION_JP
extern DISC_CONST s16 gBreedRefusedPhrases[365];
#endif
extern DISC_CONST u8 gBreedPhraseStats[256][9];
extern DISC_CONST s8 gBreedSpeciesStats[8][9];
extern DISC_CONST u8 gBreedPhraseRates[256][5];
extern DISC_CONST GlyphS D_8009F248[BY_DISC(11, 42)][BREED_NAME_LEN];
extern DISC_CONST GlyphS D_8009F324[BY_DISC(11, 60)][BREED_NAME_LEN];
extern DISC_CONST GlyphS D_8009F400[BY_DISC(11, 15)][BREED_NAME_LEN];
extern DISC_CONST GlyphS D_8009F4DC[BY_DISC(21, 23)][BREED_NAME_LEN];
extern DISC_CONST GlyphS D_8009F680[BY_DISC(11, 30)][BREED_NAME_LEN];
extern DISC_CONST GlyphS D_8009F75C[BY_DISC(21, 31)][BREED_NAME_LEN];
extern DISC_CONST GlyphS D_8009F900[BY_DISC(11, 16)][BREED_NAME_LEN];
extern DISC_CONST GlyphS D_8009F9DC[BY_DISC(11, 17)][BREED_NAME_LEN];
extern DISC_CONST GlyphS gDlgEmptyLine[4][DLG_COLS];
extern DISC_CONST SpeciesOffsets gBreedSpeciesIdOffsets;
extern DISC_CONST NameLists D_8009FB58;
extern GlyphS D_80101FD0[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_801020DC[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS D_80102258[4][DLG_COLS];
extern GlyphS D_801022F0[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_801023FC[4][DLG_COLS];
extern GlyphS D_80102494[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_801025A0[4][DLG_COLS];
extern GlyphS D_80102638[4][DLG_COLS];
extern GlyphS D_801026D0[31][DLG_COLS];
extern GlyphS D_80102B6C[4][DLG_COLS];
extern GlyphS D_80102C04[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80102D10[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80102E1C[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80102F28[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80103034[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80103140[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_8010324C[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80103358[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS (*gBreedSpeciesTexts[8])[DLG_COLS];
extern GlyphS D_80103484[BY_DISC(10, 4)][DLG_COLS];
extern GlyphS D_80103600[4][DLG_COLS];
#ifdef VERSION_JP
extern GlyphS D_800F6094_jp[4][DLG_COLS];
#endif
extern GlyphS D_80103698[4][DLG_COLS];
extern GlyphS D_80103730[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS D_801038AC[BY_DISC(22, 7)][DLG_COLS];
extern GlyphS D_80103BF0[BY_DISC(16, 7)][DLG_COLS];
extern GlyphS D_80103E50[BY_DISC(13, 7)][DLG_COLS];
extern GlyphS *D_80104040[4];
extern GlyphS D_80104050[4][DLG_COLS];
extern GlyphS D_801040E8[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_801041F4[4][DLG_COLS];
extern GlyphS D_8010428C[4][DLG_COLS];
#ifndef VERSION_JP
extern GlyphS D_80104324[4][DLG_COLS];
extern GlyphS D_801043BC[7][DLG_COLS];
extern GlyphS D_801044C8[7][DLG_COLS];
#endif
#ifdef VERSION_JP
extern GlyphS D_800F65F4_jp[4][DLG_COLS];
extern GlyphS D_800F665C_jp[4][DLG_COLS];
extern GlyphS D_800F66C4_jp[4][DLG_COLS];
#endif
extern GlyphS D_801045D4[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_801046E0[4][DLG_COLS];
extern GlyphS D_80104778[4][DLG_COLS];
extern GlyphS D_80104810[4][DLG_COLS];
extern GlyphS D_801048A8[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_801049B4[4][DLG_COLS];
#ifndef VERSION_JP
extern GlyphS D_80104A4C[7][DLG_COLS];
extern GlyphS D_80104B58[7][DLG_COLS];
extern GlyphS D_80104C64[7][DLG_COLS];
extern GlyphS D_80104D70[7][DLG_COLS];
extern GlyphS D_80104E7C[4][DLG_COLS];
#endif
#ifdef VERSION_JP
extern GlyphS D_800F699C_jp[4][DLG_COLS];
extern GlyphS D_800F6A04_jp[4][DLG_COLS];
extern GlyphS D_800F6A6C_jp[4][DLG_COLS];
extern GlyphS D_800F6AD4_jp[4][DLG_COLS];
extern GlyphS D_800F6B3C_jp[4][DLG_COLS];
#endif
extern GlyphS D_80104F14[4][DLG_COLS];
extern GlyphS D_80104FAC[4][DLG_COLS];
extern GlyphS D_80105044[4][DLG_COLS];
extern GlyphS D_801050DC[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_801051E8[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_801052F4[4][DLG_COLS];
extern GlyphS D_8010538C[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80105498[4][DLG_COLS];
extern GlyphS D_80105530[4][DLG_COLS];
extern GlyphS D_801055C8[4][DLG_COLS];
extern GlyphS D_80105660[4][DLG_COLS];
extern GlyphS D_801056F8[4][DLG_COLS];
extern GlyphS D_80105790[4][DLG_COLS];
extern GlyphS D_80105828[4][DLG_COLS];
extern GlyphS D_801058C0[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_801059CC[4][DLG_COLS];
extern GlyphS D_80105A64[4][DLG_COLS];
extern GlyphS D_80105AFC[4][DLG_COLS];
extern GlyphS D_80105B94[4][DLG_COLS];
extern GlyphS D_80105C2C[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80105D38[4][DLG_COLS];
extern GlyphS D_80105DD0[4][DLG_COLS];
extern GlyphS D_80105E68[4][DLG_COLS];
extern GlyphS D_80105F00[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_8010600C[4][DLG_COLS];
extern GlyphS D_801060A4[4][DLG_COLS];
extern GlyphS D_8010613C[4][DLG_COLS];
extern GlyphS D_801061D4[4][DLG_COLS];
extern GlyphS D_8010626C[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80106378[4][DLG_COLS];
extern GlyphS D_80106410[4][DLG_COLS];
extern GlyphS D_801064A8[4][DLG_COLS];
extern GlyphS *D_80106540[7];
extern GlyphS *D_8010655C[5];
extern GlyphS *D_80106570[5];
extern GlyphS *D_80106584[4];
extern GlyphS *D_80106594[5];
extern GlyphS *D_801065A8[7];
extern GlyphS *D_801065C4[5];
extern GlyphS *D_801065D8[6];
extern GlyphS *D_801065F0[5];
extern GlyphS D_80106604[4][DLG_COLS];
extern GlyphS D_8010669C[BY_DISC(7, 4)][DLG_COLS];

/* ---------------------------------------------------- data_nursery.c */

extern DISC_CONST char D_8009FB9C[12];
extern DISC_CONST NurseryTypeNames D_8009FBA8;
extern DISC_CONST u8 gBreedSpeciesRates[8][5];
extern DISC_CONST s8 gBreedCategoryRates[10][5];
extern GlyphS D_801067A8[BY_DISC(22, 19)][DLG_COLS];
extern GlyphS D_80106AEC[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80106BF8[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80106D04[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80106E10[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80106F1C[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80107028[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS (*gNurseryBoostTexts[7])[DLG_COLS];
extern GlyphS D_80107150[BY_DISC(10, 4)][DLG_COLS];
extern GlyphS D_801072CC[4][DLG_COLS];
extern GlyphS D_80107364[BY_DISC(16, 13)][DLG_COLS];
extern GlyphS D_801075C4[4][DLG_COLS];
extern GlyphS D_8010765C[BY_DISC(49, 31)][DLG_COLS];
extern GlyphS D_80107DA4[7][DLG_COLS];
extern GlyphS D_80107EB0[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80107FBC[4][DLG_COLS];
extern GlyphS D_80108054[BY_DISC(13, 7)][DLG_COLS];
extern GlyphS D_80108244[BY_DISC(13, 7)][DLG_COLS];
extern GlyphS D_80108434[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80108540[4][DLG_COLS];
extern GlyphS D_801085D8[4][DLG_COLS];
extern GlyphS D_80108670[7][DLG_COLS];
extern GlyphS D_8010877C[BY_DISC(22, 16)][DLG_COLS];
extern GlyphS D_80108AC0[4][DLG_COLS];
extern GlyphS D_80108B58[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80108C64[4][DLG_COLS];
extern GlyphS D_80108CFC[7][DLG_COLS];
extern GlyphS *D_80108E08[4];
extern GlyphS D_80108E18[BY_DISC(13, 7)][DLG_COLS];
extern GlyphS D_80109008[BY_DISC(19, 10)][DLG_COLS];
extern GlyphS D_801092DC[BY_DISC(16, 10)][DLG_COLS];
extern GlyphS D_8010953C[BY_DISC(7, 10)][DLG_COLS];
extern GlyphS *D_80109648[4];
extern GlyphS D_80109658[7][DLG_COLS];
extern GlyphS D_80109764[BY_DISC(10, 7)][DLG_COLS];

/* -------------------------------------------------------- data_lab.c */

extern DISC_CONST LabSteps D_8009FC80;
extern u8 gShopSlideStep;
extern u8 gShopMenuOpen;
extern u8 gShopMenuCursor;
extern s32 gChoiceFrames;
extern u8 gChoiceCursor;
extern u8 gBreedPhraseCursor;
extern u8 D_80100BDA;
extern s16 gNameEntryX;
extern u8 D_80100BDE;
extern s32 gBreedSpecies;
extern u8 gBreedNameSum;
extern u8 D_80100BE5;
extern s16 gBreedPhrase;
extern s16 D_80100BE8;
extern u8 D_80100BEC[4][4];
extern u8 D_80100BFC[4][4];
extern u8 D_80100C0C[4][4];
extern u8 D_80100C1C[4][4];
extern u8 gBreedModelForms[12][6];
extern void (*gLabRoomFuncs[5])(void);
extern void (*gReceptionSteps[4])(void);
extern void (*gBreedSteps[8])(void);
extern void (*gBiobankSteps[4])(void);
extern void (*gNurserySteps[5])(void);
extern u8 gBreedNameCategory;
extern u8 gDlgLineDone;
extern GlyphS D_80100CE0[BY_DISC(13, 10)][DLG_COLS];
extern GlyphS D_80100ED0[BY_DISC(37, 22)][DLG_COLS];
extern GlyphS D_80101450[4][DLG_COLS];
extern GlyphS *D_801014E8[2];
extern GlyphS D_801014F0[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_801015FC[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80101708[4][DLG_COLS];
extern GlyphS D_801017A0[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_801018AC[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_801019B8[4][DLG_COLS];
extern GlyphS D_80101A50[4][DLG_COLS];
extern GlyphS D_80101AE8[4][DLG_COLS];
extern GlyphS D_80101B80[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_80101C8C[BY_DISC(22, 25)][DLG_COLS];

/* --------------------------------------------- data_training_games.c */

extern DISC_CONST char D_8009FD74[7];
extern UnkAE40 gMiniGame;
extern s32 gMuscleGameState;
extern GlyphS D_8010AE68[BY_DISC(10, 4)][DLG_COLS];
extern GlyphS D_8010AFE4[4][DLG_COLS];
extern GlyphS D_8010B07C[4][DLG_COLS];
extern GlyphS D_8010B114[7][DLG_COLS];
extern GlyphS D_8010B220[7][DLG_COLS];
extern GlyphS D_8010B32C[7][DLG_COLS];
extern GlyphS D_8010B438[7][DLG_COLS];
extern GlyphS D_8010B544[7][DLG_COLS];
extern GlyphS D_8010B650[7][DLG_COLS];
extern GlyphS D_8010B75C[7][DLG_COLS];
extern GlyphS D_8010B868[7][DLG_COLS];
extern GlyphS D_8010B974[7][DLG_COLS];
extern GlyphS D_8010BA80[7][DLG_COLS];
extern GlyphS D_8010BB8C[7][DLG_COLS];
extern GlyphS D_8010BC98[7][DLG_COLS];
extern GlyphS D_8010BDA4[7][DLG_COLS];
extern GlyphS D_8010BEB0[7][DLG_COLS];
extern GlyphS D_8010BFBC[7][DLG_COLS];
extern GlyphS D_8010C0C8[BY_DISC(7, 5)][DLG_COLS];
extern GlyphS D_8010C1D4[4][DLG_COLS];
extern GlyphS D_8010C26C[4][DLG_COLS];
extern GlyphS D_8010C304[4][DLG_COLS];
extern GlyphS D_8010C39C[4][DLG_COLS];
extern GlyphS D_8010C434[4][DLG_COLS];
extern GlyphS D_8010C4CC[4][DLG_COLS];
extern GlyphS D_8010C564[4][DLG_COLS];
extern GlyphS D_8010C5FC[7][DLG_COLS];
extern GlyphS D_8010C708[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_8010C7A0[BY_DISC(4, 7)][DLG_COLS];
extern GlyphS D_8010C838[BY_DISC(7, 10)][DLG_COLS];
extern GlyphS D_8010C944[4][DLG_COLS];
extern GlyphS D_8010C9DC[4][DLG_COLS];
extern GlyphS D_8010CA74[4][DLG_COLS];
extern GlyphS D_8010CB0C[BY_DISC(7, 4)][DLG_COLS];
extern TexRect gMiniGameRects[47];
extern TexRect gCandleRects[12];
extern u16 gMiniGameScoreDigits[6];
extern u16 gMuscleTargetDigits[10];
extern u16 D_8010CE10[10];
extern u16 D_8010CE24[10];
extern u16 D_8010CE38[24];
extern u16 D_8010CE68[24];
extern u16 D_8010CE98[24];
extern u16 D_8010CEC8[24];
extern u16 D_8010CEF8[24];
extern u16 D_8010CF28[24];
extern u16 D_8010CF58[60];
extern u16 D_8010CFD0[30];
extern TexRect gTileGameRects[10];
extern CellPos gTileCellPos[15];
extern u8 gTrainingClassTable[3][6];
extern u16 D_8010D0AA;
extern s32 gSpecialGameState;
extern u16 gTileCells[8];

/* ------------------------------------------------------------ data.c */

extern IconTim D_800DD968[3];
extern GlyphS gTypeNames[4][TYPE_NAME_LEN];
extern GlyphS gWeaponNames[100][GEAR_NAME_LEN];
extern GlyphS gReflectorNames[78][GEAR_NAME_LEN];
extern WeaponStats gWeaponStats[101];
extern ReflectorStats gReflectorStats[79];
/* The speed of a dragon divided by its weight with its gear. An empty slot with no gear has the
   weight 0. The PS1 then gives -1 for a number that is not negative, and does not stop. A host
   stops the program. */
#ifdef PSX
#define WEIGHT_QUOTIENT(n, weight) ((n) / (weight))
#else
#define WEIGHT_QUOTIENT(n, weight) ((weight) != 0 ? (n) / (weight) : (n) < 0 ? 1 : -1)
#endif
extern GlyphS D_800DF500[NAME_GRIDS][9][10];
extern GlyphS (*gNameGridPages[3])[10];
extern const char *D_800DF5C0[270];
extern GlyphS D_800DF9F8[NAME_PAGE_ROWS][4];
extern GlyphS gSpeciesNames[30][SPECIES_NAME_LEN];
extern s32 gForestProductIds[32];
extern GlyphS D_800DFD50[464][FOREST_NAME_LEN];
extern WildForm gWildDragonForms[464];
extern WildStats gWildDragonStats[464];
extern GlyphS gStageNames[8][STAGE_NAME_LEN];
extern GlyphS gPanelGlyphs[9];
extern u8 gModelForms[12][6];
extern u8 gDragonClassTable[3][6];
extern u8 gStageNameIndex[3][6];
extern s32 D_800E4704[10];
#ifdef VERSION_JP
extern GlyphS D_800E0318_jp[4];
#endif
extern GlyphS D_800E472C[6][STAT_LABEL_LEN];
#ifdef VERSION_JP
extern GlyphS D_800E0350_jp[2];
extern GlyphS D_800E0354_jp[4];
/* Six labels of the status panels. Retail reads them as one table, but they are two objects. A
   host can put the two objects apart. */
#ifdef PSX
#define STATUS_LABEL_JP(i) D_800E0350_jp[i]
#else
#define STATUS_LABEL_JP(i) ((i) < 2 ? D_800E0350_jp[i] : D_800E0354_jp[(i) - 2])
#endif
#endif
extern GlyphS D_800E4780[4][RANK_LABEL_LEN];
extern GlyphS D_800E47B0[4];
extern GlyphS D_800E47B8[8][GEAR_LABEL_LEN];
extern GlyphS D_800E4848[8];
extern DrawPos gStatusNumberPos[5];
extern s16 gMonthDays[12];
extern const char *D_800E4884[16];
extern s32 gTownBackgrounds[8];
extern s32 gTownPortraits[8];
extern s32 D_800E4904[8];
extern s32 D_800E4924[10];
extern GlyphS D_800E494C[10][WAGER_NAME_LEN];
extern u16 gWagerNameOffsets[10][2];
extern void (*gSmSceneFuncs[20])(void);
extern u8 gWagerSpeciesTypes[10][4];
extern RECT D_800E4A8C[11];
extern s32 D_800E4AE4[6][4];
extern u8 gDigitRects[10][4];
extern s16 gTownLabelSprites[8][6];
extern s16 gTownMarkPos[8][2];
extern s32 D_800E4BEC[8][2];
extern s32 D_800E4C2C[8][2];
extern s32 D_800E4C6C[9][3];
#ifndef VERSION_JP
extern GlyphS gMonthNames[12][9];
extern RECT D_800E4DB0[3];
#endif
extern GlyphS D_800E4DC8[6][RANK_TITLE_LEN];
#ifndef VERSION_JP
extern GlyphS D_800E4E58[4][4];
#endif
extern GlyphS D_800E4E78[BY_DISC(8, 4)];
extern u8 D_800E4E88[7][4];
extern Glyph D_800E4EA4[BY_DISC(40, 24)];
extern s32 gWeaponGroupSizes[3];
extern u8 D_800E4F00[3][2];
extern GlyphS D_800E4F08[12];
extern s32 gWeaponGroupStarts[3];
extern s32 gReflectorGroupSizes[3];
extern s32 gReflectorGroupStarts[3];

/* ---------------------------------------------------- data_biobank.c */

extern GlyphS D_801098E0[BY_DISC(16, 19)][DLG_COLS];
extern GlyphS D_80109B40[4][DLG_COLS];
extern GlyphS D_80109BD8[4][DLG_COLS];
extern GlyphS D_80109C70[4][DLG_COLS];
extern GlyphS D_80109D08[4][DLG_COLS];
extern GlyphS D_80109DA0[BY_DISC(10, 7)][DLG_COLS];
extern GlyphS D_80109F1C[7][DLG_COLS];
extern GlyphS D_8010A028[4][DLG_COLS];
extern GlyphS D_8010A0C0[4][DLG_COLS];
extern GlyphS D_8010A158[4][DLG_COLS];
extern GlyphS D_8010A1F0[BY_DISC(28, 25)][DLG_COLS];
extern GlyphS D_8010A618[BY_DISC(10, 4)][DLG_COLS];
extern GlyphS D_8010A794[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_8010A8A0[BY_DISC(7, 4)][DLG_COLS];
extern GlyphS D_8010A9AC[4][DLG_COLS];
extern GlyphS D_8010AA44[BY_DISC(4, 3)][DLG_COLS];
extern GlyphS D_8010AADC[4][DLG_COLS];
extern GlyphS D_8010AB74[4][DLG_COLS];
extern GlyphS D_8010AC0C[7][DLG_COLS];
extern GlyphS *D_8010AD18[2];
extern GlyphS D_8010AD20[4][DLG_COLS];
#ifdef VERSION_JP
extern GlyphS D_800F9EE0_jp[2][DLG_COLS];
#endif
extern GlyphS D_8010ADB8[3][BY_DISC(10, 13)];
#ifdef VERSION_JP
extern u8 D_800F9F62_jp;
#endif
extern u16 D_8010ADF4[3];
extern u16 D_8010ADFC[6];
extern s16 D_8010AE08[3];
extern u16 D_8010AE10[4][4];
extern u8 D_8010AE30;
extern u8 D_8010AE31;
extern s16 D_8010AE32;
extern GlyphS *D_8010AE34[3];

/* ------------------------------------------------------- data_work.c */

extern Prim0C D_8010D0C0[2];
extern u8 D_8010D0D8[8];
extern Prim0C D_8010D0E0[2];
extern u8 D_8010D0F8;
extern s32 D_8010D100[4];
extern s32 gForestWildIds[3];
extern u8 D_8010D292;
extern s32 D_8010D294;
extern s16 D_8010D298;
extern u8 D_8010D29A;
extern s16 D_8010D29C;
extern u8 D_8010D29E;
extern GsBOXF D_8010D2A0;
#ifdef VERSION_JP
extern u8 D_800FB8E4_jp[4];
extern u8 D_800FB904_jp[4];
#endif
#ifndef VERSION_JP
extern u8 D_8010D0FC[4];
extern void (*D_8010D11C)(void);
extern s32 D_8010D120;
extern u8 D_8010D124[4];
extern DlgState gDlgTextState;
extern s32 D_8010D150;
extern u8 D_8010D154[4];
extern s32 gTownMapStep;
extern u8 D_8010D15C[4];
extern s32 gNameEntryState[4];
extern s32 D_8010D170;
extern s32 D_8010D174;
extern u8 D_8010D178[8];
extern s32 D_8010D180;
extern s32 D_8010D184;
extern s32 D_8010D188;
extern u8 D_8010D18C[4];
extern s32 D_8010D190[2];
extern s32 D_8010D198[2];
extern NameString D_8010D1A0;
extern s16 gNameEntryText[BY_DISC(16, 8)];
extern s32 D_8010D1E0[4];
extern s32 D_8010D1F0;
extern u8 D_8010D1F4[4];
extern s32 gSceneState[12];
extern s32 D_8010D228;
extern u8 D_8010D22C[4];
extern s32 D_8010D230[16];
extern s32 D_8010D270;
extern u8 D_8010D274[4];
extern s32 gSaveListCursor[2];
extern s32 D_8010D280;
extern s32 D_8010D284;
extern s32 D_8010D288[2];
extern u8 D_8010D290;
extern u8 D_8010D291;
#endif

extern float D_8010D2B0;
extern u8 D_8010D2B4;
extern float D_8010D2B8;
extern s16 D_8010D2BC;
extern s16 D_8010D2BE;
extern s16 D_8010D2C0;
extern s16 D_8010D2C2;
extern u8 D_8010D2C4;
extern s16 D_8010D2C8[3];
extern s16 D_8010D2D0[3];
extern s16 D_8010D2E0[16];
extern s16 D_8010D300[12];
extern s32 gEndingScroll;
extern s32 gWeaponShopStep;
extern s16 gEndingPosterZoom;
extern u8 gShopSlideFrame;
extern u8 gShopGearIndex;
extern GsSPRITE gShopPictureSprite;
extern u8 gShopStockList;
extern u8 D_8010D352;
extern u8 D_8010D353;
extern u8 D_8010D354;
extern u8 D_8010D355;
extern u8 D_8010D356;
extern s16 D_8010D358;
extern s16 D_8010D35A;
extern u8 D_8010D35C;
extern s16 D_8010D35E;
extern s16 D_8010D360;
extern u8 D_8010D362;
extern u8 D_8010D363;
extern s16 D_8010D364;
extern s16 D_8010D366;
extern s16 D_8010D368;
extern s16 D_8010D36A;
extern s16 D_8010D36C;
extern s16 D_8010D36E;
extern s16 D_8010D370;
extern s16 D_8010D372;
extern u8 D_8010D374;
extern s32 gJunkDayItems[2];
extern s16 gJunkItemCursor;
extern s32 gJunkShopStep;
extern u8 D_8010D38A;
extern u8 D_8010D38B;
extern s16 D_8010D38C;
extern u8 D_8010D38E;
extern u8 D_8010D38F;
extern u16 D_8010D390;
extern s32 D_8010D394;
extern u8 D_8010D398;
extern GsSPRITE D_8010D3A8;
extern s32 D_8010D3CC;
extern u8 D_8010D3D0;
extern s16 D_8010D3D2;
extern u8 gBiobankCursor;
extern u8 gBiobankAction;
extern u8 gRemakePhase;
extern u8 gRemakeFrames;
extern u8 gRemakeResult;
extern u8 D_8010D3D9;
extern s16 D_8010D3DC;
extern s16 D_8010D3DE;
extern POLY_FT4 D_8010D3E8;
extern u8 D_8010D410;
extern u8 D_8010D411;
extern s16 D_8010D412;
extern s16 D_8010D414;
extern u8 D_8010D417;
extern s16 D_8010D418[184];
extern s16 D_8010D588[184];
extern s16 D_8010D6F8[180];
extern s16 D_8010D860[4];
extern s16 D_8010D868[4];
extern s16 D_8010D870[4];
extern GsSPRITE D_8010D878;
extern GsSPRITE D_8010D8A8;
extern GsSPRITE D_8010D8D8[4];
extern GsBOXF D_8010D968;
extern s16 D_8010D978[120];
extern s16 D_8010DA68;
extern s16 D_8010DA78[10];
extern s16 D_8010DA8C;
extern s32 D_8010DA90;
extern s32 D_8010DA94;
extern s32 D_8010DA98;
extern u16 D_8010DA9C;
extern u16 D_8010DA9E;
extern u8 gLabSlideFrame;
extern u8 gNurseryBoost1;
extern u8 gNurseryBoost2;
extern s32 gLabRoom;
extern s32 gReceptionStep;
extern s32 gBreedStep;
extern s32 gBiobankStep;
extern s32 gNurseryStep;
extern POLY_G4 gShopDlgWindow;
extern GsBOXF gPanelBox;
extern void *gDlgText;
extern u8 gShopMenuFrames;
extern GsSPRITE D_8010DAF8;
extern GsSPRITE gDlgNextIconSprite;
extern s32 gShopFrameCount;
extern GsSPRITE D_8010DB48;
extern GsSPRITE gMuscleCoverSprites[2];
extern GsSPRITE D_8010DBC0[4];
extern GsSPRITE D_8010DC50[3];
extern GsSPRITE gMuscleFlameSprites[3];
extern GsSPRITE gMiniGameScoreSprites[3];
extern GsSPRITE D_8010DDA0;
extern GsSPRITE gMiniGameRoundSprite;
extern GsSPRITE D_8010DDF0;
extern GsSPRITE gMiniGameButtonIcons[2];
extern GsSPRITE D_8010DE60[2];
extern GsSPRITE D_8010DEA8[2];
extern POLY_G4 gMiniGameTextBox;
extern GsSPRITE D_8010DF18[2];
extern GsSPRITE gMiniGameBackSprites[2];
extern GsSPRITE gMuscleTargetSprites[2];
#ifdef VERSION_JP
extern u8 D_800FB950_jp[8];
extern u8 D_800FB99C_jp[4];
extern u8 D_800FB9C4_jp[4];
extern u8 D_800FBA20_jp[8];
extern u8 D_800FBEDC_jp[0xC];
extern u8 D_800FBF0C_jp[0xC];
extern u8 D_800FC0AC_jp[0xC];
extern u8 D_800FC0E1_jp;
extern void (*D_8010D11C)(void);
extern s32 D_8010D120;
extern u8 D_800FC14C_jp[4];
extern DlgState gDlgTextState;
extern s32 D_8010D150;
extern u8 D_800FC17C_jp[4];
extern s32 gTownMapStep;
extern u8 D_800FC214_jp[4];
extern s32 gNameEntryState[4];
extern u8 D_800FC22C_jp[4];
extern u8 D_800FC254_jp[4];
extern u8 D_800FC2C4_jp[4];
extern s32 D_8010D170;
extern s32 D_8010D174;
extern u8 D_800FC360_jp[8];
extern s32 D_8010D180;
extern s32 D_8010D184;
extern s32 D_8010D188;
extern s32 D_8010D190[2];
extern u8 D_800FC3EC_jp[4];
extern s32 D_8010D198[2];
extern NameString D_8010D1A0;
extern u8 D_800FC40C_jp[4];
extern s16 gNameEntryText[BY_DISC(16, 8)];
extern u8 D_800FC444_jp[4];
extern s32 D_8010D1E0[4];
extern s32 D_8010D1F0;
extern u8 D_800FC474_jp[4];
extern u8 D_800FC49C_jp[4];
extern u8 D_800FC4C4_jp[4];
extern u8 D_800FC4EC_jp[4];
extern s32 gSceneState[12];
extern u8 D_800FC544_jp[4];
extern s32 D_8010D228;
extern s32 D_8010D230[16];
extern u8 D_800FC68C_jp[4];
extern u8 D_800FC6B4_jp[4];
extern s32 D_8010D270;
extern u8 D_800FC74C_jp[4];
extern s32 gSaveListCursor[2];
extern s32 D_8010D280;
extern s32 D_8010D284;
extern s32 D_8010D288[2];
#endif
#ifndef VERSION_JP
extern u8 D_8010D2C5;
extern u8 D_8010D2D8[8];
extern u8 D_8010D324[4];
extern u8 D_8010D350 DISC_ALIGNED;
extern u8 D_8010D351;
extern u8 D_8010D388;
extern u8 D_8010D389;
extern u8 D_8010D39C[0xC];
extern u8 D_8010D3DA;
extern u8 D_8010D3DB;
extern u8 D_8010D3E0[8];
extern u8 D_8010D416;
extern u8 D_8010D89C[0xC];
extern u8 D_8010D8CC[0xC];
extern u8 D_8010DA6C[0xC];
extern u8 D_8010DAA1;
extern u8 D_8010DADC[4];
extern u8 D_8010DB1C[4];
extern u8 D_8010DB6C[4];
extern u8 D_8010DB70;
extern u8 D_8010DB74[4];
extern u8 D_8010DCBC[4];
extern u8 D_8010DD2C[4];
extern u8 D_8010DD9C[4];
extern u8 D_8010DDC4[4];
extern u8 D_8010DDEC[4];
extern u8 D_8010DE14[4];
extern u8 D_8010DF14[4];
#endif

/* The place of the price in the text of an item of the junk shop. */
#define JUNK_PRICE(item) (D_8010095C[item] + JUNK_PRICE_ROW * DLG_COLS)

/* REFACTOR(view): names for some cells of the work variables above. */
#define gSceneStep gSceneState[1]
#define gDlgTextDone gDlgTextState.done
#define gDlgTextHasMore gDlgTextState.hasMore
/* The two boosts of the Nursery as one array. They are two objects, because
   GCC aligns each array to 4 bytes, and these start at 2. */
typedef struct {
    u8 v[2];
} BoostPair;
LAYOUT_SIZE(BoostPair, 2);
#ifdef PSX
#define gNurseryBoosts (((BoostPair *)&gNurseryBoost1)->v)
#else
/* A host can put the two objects apart, so it has one array (800CB8CC.c). Lab_Init
   clears it. The loops of the Nursery also read the entry 2, before they stop at it. */
extern u8 gNurseryBoostsHost[3];
#define gNurseryBoosts gNurseryBoostsHost
#endif

#endif
