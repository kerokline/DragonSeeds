#ifndef EXE_TYPES_H
#define EXE_TYPES_H
/*
 * The types of the game data of the boot exe. exe.h includes this file and
 * declares the objects. A BSS file (src/main/bss*.c) includes this file first
 * and exe.h last (include/bss.h). Each other file includes only exe.h.
 */

#include "common.h"
#include "disc_types.h"
#include "layout.h"
#include "psyq.h"

/* A mode or a step, and its sub-step. The game sets the two halves with one
   32-bit store in some places, and it reads and writes them alone in others. */
typedef struct {
    s16 unk0;
    s16 unk2;
} StepPair;

typedef union {
    s32 w;
    StepPair s;
} StepWord;
LAYOUT_SIZE(StepWord, 4);

typedef struct {
    s32 a;
    s32 b;
} IntPair;
LAYOUT_SIZE(IntPair, 8);

/* The options. Byte 1 of the sound options is the music volume, byte 2 the
   sound volume and byte 3 the mono switch (docs/save.md). */
typedef struct {
    u8 unk0[4];
} SoundOptions;
LAYOUT_SIZE(SoundOptions, 4);

typedef struct {
    u8 unk0[4];
#ifndef VERSION_JP
    u8 unk4[4];
#endif
} GameOptions;
#ifdef VERSION_JP
LAYOUT_SIZE(GameOptions, 4);
#else
LAYOUT_SIZE(GameOptions, 8);
#endif

/* JP names are shorter: 8 codes, and 16 on US. */
#ifdef VERSION_JP
#define SAVE_NAME_LEN 8
#else
#define SAVE_NAME_LEN 16
#endif

/* One item of gear on a dragon: the item number and values from its row in
   the gear table. */
typedef struct {
    u8 unk0; /* the item number */
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4; /* the level (Gear_Level) */
    u8 unk5;
} GearSlot;
LAYOUT_SIZE(GearSlot, 6);

/* The dragon record. */
typedef struct {
    u8 kind; /* 0: an empty record, 1: a dragon, 2: a wild dragon */
    u8 species;
    u8 type;
    u8 awake; /* 0 while a stage step is pending */
    s16 name[SAVE_NAME_LEN];
    s16 age[2]; /* 0: the days, 1: the steps of 3 hours of this day */
    u8 stage[2]; /* 0: the stage, 1: the path */
    u8 rank[2]; /* 0: the division, 1: the best rank in it */
    s16 unk2C[5];
    s16 unk36;
    s16 unk38;
    s16 unk3A;
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    s16 unk56;
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    u8 greetBits;
    u8 wisdom;
    u8 attacks;
    u8 unk61;
    s16 unk62;
    s16 unk64;
    u8 unk66;
    u8 unk67;
    u8 unk68;
    u8 stageDays[6];
    GearSlot gear[2]; /* 0: the weapon, 1: the reflector */
    u8 unk7B;
    s16 battleSpecies;
    s16 battleForm;
    s16 unk80;
} DragonRec;

/* One champion of the list in the save block. */
typedef struct {
#ifdef VERSION_JP
    s16 unk0[6];
#else
    s16 unk0[16];
#endif
    s16 unk20;
    s16 unk22;
    s32 unk24[4]; /* year, month, day and hour */
    u8 unk34;
    u8 unk35[3];
} ChampRec;

/* The save block, which is also the memory card file (docs/save.md). */
typedef struct {
    u8 magic[4];
    char title[0x40];
    u8 unk44[0x1C];
    u8 clut[0x20];
    u8 icon[3][0x80];
    s16 unk200[SAVE_NAME_LEN];
    u16 unk220;
    s32 unk224;    /* the money */
    s32 unk228[4]; /* year, month, day and hour */
    u8 unk238;
    u8 unk239[100];
    u8 unk29D[78];
    u8 unk2EB[0x35];
    DragonRec unk320[18]; /* 0: current, 1 to 16: Biobank, 17: Nursery */
    u16 unkC44;
    u16 unkC46;
    u16 unkC48;
    u16 unkC4A;
    u16 unkC4C;
    u16 unkC4E;
    u16 unkC50;
    u16 unkC52;
    ChampRec unkC54[16];
    u8 unkFD4[3][5]; /* the trophies */
    SoundOptions unkFE3;
    GameOptions unkFE7;
#ifdef VERSION_JP
    u8 unkFEF[4];
#else
    u8 unkFEF[0x10];
#endif
    u8 unkFFF; /* the checksum */
} SaveData;

#ifdef VERSION_JP
LAYOUT_SIZE(DragonRec, 0x72);
LAYOUT_OFFSET(DragonRec, gear, 0x5F);
LAYOUT_SIZE(ChampRec, 0x24);
LAYOUT_OFFSET(SaveData, unk224, 0x214);
LAYOUT_OFFSET(SaveData, unk320, 0x310);
LAYOUT_OFFSET(SaveData, unkC44, 0xB14);
LAYOUT_OFFSET(SaveData, unkFD4, 0xD64);
LAYOUT_SIZE(SaveData, 0xD80);
#else
LAYOUT_SIZE(DragonRec, 0x82);
LAYOUT_OFFSET(DragonRec, gear, 0x6F);
LAYOUT_SIZE(ChampRec, 0x38);
LAYOUT_OFFSET(SaveData, unk224, 0x224);
LAYOUT_OFFSET(SaveData, unk320, 0x320);
LAYOUT_OFFSET(SaveData, unkC44, 0xC44);
LAYOUT_OFFSET(SaveData, unkFD4, 0xFD4);
LAYOUT_SIZE(SaveData, 0x1000);
#endif

/* The name of the player as text, one for each card port. */
#ifdef VERSION_JP
#define PLAYER_NAME_LEN 18
#else
#define PLAYER_NAME_LEN 32
#endif

/* The save file in use, one for each card port. unk40 is 1 while the game
   has no file. unk44 and unk48 are the sums of the name of the player, and
   unk4C is the file name (docs/save.md). */
typedef struct {
    s32 unk0[16];
    s32 unk40;
    s32 unk44;
    s32 unk48;
    char unk4C[0x1C];
} SessionRec;
LAYOUT_SIZE(SessionRec, 0x68);

/* One port of the memory card code. */
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20[10];
} CardPort;
LAYOUT_SIZE(CardPort, 0x48);

/* A request to the card code: port, file name, buffer, file offset, size. */
typedef struct {
    s32 unk0;
    char unk4[0x1C];
    u8 *unk20;
    s32 unk24;
    s32 unk28;
} CardRequest;
LAYOUT_SIZE_PS1(CardRequest, 0x2C);

/* One file in a card directory. */
typedef struct {
    u8 unk0[0x28];
} CardDirEntry;
LAYOUT_SIZE(CardDirEntry, 0x28);

/* The header of one file on a card, 0x80 bytes. */
typedef struct {
#ifdef VERSION_JP
    s16 unk0[12];
#else
    s16 unk0[20];
#endif
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
#ifdef VERSION_JP
    u8 unk38[0x58];
#else
    u8 unk38[0x48];
#endif
} CardFileInfo;
LAYOUT_SIZE(CardFileInfo, 0x80);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 unk7;
    s16 unk8[2];
} BattleSetup;
LAYOUT_SIZE(BattleSetup, 0xC);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} FadeState;
LAYOUT_SIZE(FadeState, 0x14);

/* The two words are together on each disc, and DM and the exe read them as
   one object. */
typedef struct {
    s32 attractSkip;
    s32 returnToTitleMenu;
} AttractExit;
LAYOUT_SIZE(AttractExit, 8);

typedef struct {
    s32 state;
    s32 idx;
    s32 unk8;
} ChoiceBox;
LAYOUT_SIZE(ChoiceBox, 0xC);

/* The option menu. The meaning of a word depends on the page. */
typedef struct {
    s32 unk0;
    s32 flags;
    s32 cursor;
    s32 sel;
    s32 mode;
} OptMenuPage;

typedef union {
    OptMenuPage s;
    s32 v[8];
} OptMenu;
LAYOUT_SIZE(OptMenu, 0x20);

typedef struct {
    s16 x, y;
    u16 w, h;
    u8 u, pad9;
    u8 v, padB;
} SpriteRect;
LAYOUT_SIZE(SpriteRect, 0xC);

typedef struct {
    s16 x, y, w, h, u, v;
} PanelRect;
LAYOUT_SIZE(PanelRect, 0xC);

typedef struct {
    s16 w, h;
} ScreenSize;
LAYOUT_SIZE(ScreenSize, 4);

/* One step of the open and close animation of a box. */
typedef struct {
    s32 scale;
    s32 h;
} BoxFrame;
LAYOUT_SIZE(BoxFrame, 8);

/* One texture: color mode, VRAM position and CLUT position. */
typedef struct {
    u16 mode;
    s16 x, y;
    u16 cx, cy;
} TexInfo;
LAYOUT_SIZE(TexInfo, 0xA);

typedef struct {
    s16 unk0;
    s16 unk2[3];
} TeamSlot;

typedef struct {
    TeamSlot unk0[3];
    u8 unk18;
    u8 unk19;
} TeamRec;
LAYOUT_SIZE(TeamRec, 0x1A);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} VmWager;
LAYOUT_SIZE(VmWager, 0x10);

typedef struct {
    u8 b0, b1, b2, b3;
} WagerOpponent;
LAYOUT_SIZE(WagerOpponent, 4);

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} ModelAnim;
LAYOUT_SIZE(ModelAnim, 0xC);

/* The animation list of a model. The length is not known. */
typedef struct {
    IntPair e[1];
} ModelAnimList;

/* A GPU packet that sets the texture page. */
typedef struct {
    u8 unk0[3];
    u8 len;
    u32 code;
} TpagePrim;
LAYOUT_SIZE(TpagePrim, 8);

/* The vibration state of one pad. b[1] and b[2] are the two motors. */
typedef struct {
    u8 b[4];
} PadVibration;
LAYOUT_SIZE(PadVibration, 4);

typedef struct {
    PadVibration e[4];
} PadVibrationPort;
LAYOUT_SIZE(PadVibrationPort, 0x10);

/* The state of the LZSS decoder, with its ring buffer. The code uses the first
   0x1000 bytes of the ring. The compiler makes the
   place of the ring from the place of the flag, so the two are one object. */
typedef struct {
    u8 chunk;  /* the count of steps between two stop checks */
    u8 active; /* 1 while a decode is not at its end */
    s16 pos;   /* the next place in the ring */
    u8 ring[0x1010];
} LzssWork;
LAYOUT_SIZE(LzssWork, 0x1014);
LAYOUT_OFFSET(LzssWork, active, 1);
LAYOUT_OFFSET(LzssWork, ring, 4);

/* The header of a TIM picture with no CLUT. Debug_SaveScreenshot writes it to a
   file as raw bytes. */
typedef struct {
    u32 id;
    u32 flag;
    u32 size;
    s16 x, y, w, h;
} TimHeader;
LAYOUT_SIZE(TimHeader, 0x14);

/* The lengths of the tables of the option menu: its pages, and the sprites of
   each page. JP has other pages and fewer sprites. */
#ifdef VERSION_JP
#define OPT_MENU_PAGES 4
#define OPT_MENU_SPRITES 16
#define OPT_MAIN_ROWS 2
#define OPT_MAIN_SPRITES 6
#define OPT_SURRENDER_SPRITES 5
#define OPT_BATTLE_SPRITES 8
#define OPT_SOUND_SPRITES 8
#else
#define OPT_MENU_PAGES 6
#define OPT_MENU_SPRITES 18
#define OPT_MAIN_ROWS 1
#define OPT_MAIN_SPRITES 10
#define OPT_SURRENDER_SPRITES 7
#define OPT_BATTLE_SPRITES 12
#define OPT_SOUND_SPRITES 12
#endif

/* The model parts of the flying object of the special training. */
#ifdef VERSION_JP
#define SHOT_OBJS 100
#else
#define SHOT_OBJS 2
#endif

#ifdef VERSION_US
/* The question that the game asks when a pad is missing. */
typedef struct {
    s32 state;
    s32 cursor;
    s32 confirm;
    s32 padIndex;
} PadPauseState;
LAYOUT_SIZE(PadPauseState, 0x10);
#endif

#endif
