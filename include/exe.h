#ifndef EXE_H
#define EXE_H
/*
 * The game data of the boot exe: one declaration for each object. The types
 * are in exe_types.h. All images use it: the exe and the seven overlays. A C
 * file does not declare an object of the exe itself.
 *
 * US is SLUS_007.34 and JP is SLPS_015.14. The comment of each object gives
 * its address on the two discs. `-` tells you that the object is not on that
 * disc, or that no JP code uses it.
 *
 * - A name unkXX is the offset in the type. Where the discs differ, the name
 *   is the US offset.
 * - An array with no length has an end that is not known. No object of the BSS
 *   has this form: the BSS files, src/main/bss*.c, give each one its length.
 * - Functions are not here. Each C file declares the functions that it calls.
 * - Data of the PsyQ library is in psyq.h.
 */

#include "exe_types.h"
#include "ps1_addr.h"

/* ----------------------------------------------------------- .rodata */

extern DISC_CONST u8 D_80010000[10]; /* US 0x80010000, JP 0x80010000 */
#ifdef VERSION_US
extern DISC_CONST u8 D_8001000C[10]; /* US 0x8001000C, JP - */
#endif
extern DISC_CONST u8 D_80010018[17]; /* US 0x80010018, JP 0x8001000C */
extern DISC_CONST u8 D_8001002C[11]; /* US 0x8001002C, JP 0x80010020 */
extern DISC_CONST u8 D_80010038[41]; /* US 0x80010038, JP 0x8001002C */
#ifdef VERSION_US
extern DISC_CONST u8 D_800100A0[13]; /* US 0x800100A0, JP - */
extern DISC_CONST u8 D_800100B0[13]; /* US 0x800100B0, JP - */
#endif
extern DISC_CONST u8 D_800100C0[9]; /* US 0x800100C0, JP 0x80010058 */
extern DISC_CONST u8 D_800100CC[9]; /* US 0x800100CC, JP 0x80010064 */
extern DISC_CONST u8 D_800100D8[9]; /* US 0x800100D8, JP 0x80010070 */
extern DISC_CONST u8 D_800100E4[13]; /* US 0x800100E4, JP 0x8001007C */
extern DISC_CONST u8 D_800100F4[9]; /* US 0x800100F4, JP 0x8001008C */
extern DISC_CONST u8 D_80010100[9]; /* US 0x80010100, JP 0x80010098 */
extern DISC_CONST u8 D_8001010C[9]; /* US 0x8001010C, JP 0x800100A4 */
extern DISC_CONST u8 D_80010118[9]; /* US 0x80010118, JP 0x800100B0 */
extern DISC_CONST u8 D_80010124[2]; /* US 0x80010124, JP 0x800100BC */
extern DISC_CONST u8 D_80010128[2]; /* US 0x80010128, JP 0x800100C0 */
extern DISC_CONST u8 D_8001012C[3]; /* US 0x8001012C, JP 0x800100C4 */
extern DISC_CONST u8 D_80010130[7] __attribute__((aligned(4))); /* US 0x80010130, JP 0x800100C8 */
extern DISC_CONST u8 D_80010138[5] __attribute__((aligned(4))); /* US 0x80010138, JP 0x800100D0 */
/* The load address of the overlays, not the address of an object. */
extern DISC_CONST s32 D_80010140; /* US 0x80010140, JP 0x800100D8 */
extern DISC_CONST u8 D_80010144[6]; /* US 0x80010144, JP 0x800100DC */
extern DISC_CONST u8 D_8001014C[6]; /* US 0x8001014C, JP 0x800100E4 */
extern DISC_CONST u8 D_80010394[1638]; /* US 0x80010394, JP 0x8001032C. The names of D_80051B9C */
extern DISC_CONST u8 D_800109FC[238]; /* US 0x800109FC, JP 0x80010994. The names of D_80051D34 */
extern DISC_CONST char D_80010AEC[62]; /* US 0x80010AEC, JP 0x80010A84. The names of D_80051D64 */
extern DISC_CONST char D_80010B2C[9]; /* US 0x80010B2C, JP 0x80010AC4 */
extern DISC_CONST char D_80010B38[5]; /* US 0x80010B38, JP 0x80010AD0 */
extern DISC_CONST char D_80010B40[13]; /* US 0x80010B40, JP 0x80010AD8 */
extern DISC_CONST char D_80010B50[13]; /* US 0x80010B50, JP 0x80010AE8 */
extern DISC_CONST u8 D_80010B60[11]; /* US 0x80010B60, JP 0x80010AF8 */
extern DISC_CONST u8 D_80010B6C[11]; /* US 0x80010B6C, JP 0x80010B04 */
extern DISC_CONST u8 D_80010B78[24]; /* US 0x80010B78, JP 0x80010B10 */
extern DISC_CONST u8 D_80010B90[17]; /* US 0x80010B90, JP 0x80010B28 */
extern DISC_CONST u8 D_80010BA4[13]; /* US 0x80010BA4, JP 0x80010B3C */
extern DISC_CONST u8 D_80010BB4[13]; /* US 0x80010BB4, JP 0x80010B4C */
extern DISC_CONST u8 D_80010BC4[2797]; /* US 0x80010BC4, JP 0x80010B5C. The names of D_80051F1C */
extern DISC_CONST u8 D_800116B4[10]; /* US 0x800116B4, JP 0x8001164C */
extern DISC_CONST u8 D_800116C0[10]; /* US 0x800116C0, JP 0x80011658 */
extern DISC_CONST SpriteRect D_800116D0[OPT_MENU_SPRITES]; /* US 0x800116D0, JP 0x80011668 */
extern DISC_CONST SpriteRect D_800117C0[OPT_MAIN_ROWS][OPT_MAIN_SPRITES]; /* US 0x800117C0, JP 0x80011728 */
extern DISC_CONST SpriteRect D_80011838[OPT_SURRENDER_SPRITES]; /* US 0x80011838, JP 0x800117B8 */
extern DISC_CONST SpriteRect D_8001188C[OPT_BATTLE_SPRITES]; /* US 0x8001188C, JP 0x800117F4 */
extern DISC_CONST SpriteRect D_8001191C[5][6]; /* US 0x8001191C, JP 0x80011854 */
#ifdef VERSION_US
extern DISC_CONST SpriteRect D_80011A9C[8]; /* US 0x80011A9C, JP - */
extern DISC_CONST SpriteRect D_80011AFC[9]; /* US 0x80011AFC, JP - */
extern DISC_CONST SpriteRect D_80011B68[2]; /* US 0x80011B68, JP - */
extern DISC_CONST SpriteRect D_80011B80[2]; /* US 0x80011B80, JP - */
#endif
extern DISC_CONST SpriteRect D_80011B98[OPT_SOUND_SPRITES]; /* US 0x80011B98, JP 0x800119BC */
extern DISC_CONST SpriteRect D_80011C28[2]; /* US 0x80011C28, JP 0x80011A1C */
extern DISC_CONST SpriteRect D_80011C40[2]; /* US 0x80011C40, JP 0x80011A34 */

/* ------------------------------------------------------------- .data */

extern void (*D_8005186C[8])(void); /* US 0x8005186C, JP 0x8004FD88 */
extern u8 gBiobankLastCell; /* US 0x8005188C, JP 0x8004FDA8 */
#ifdef VERSION_US
extern PanelRect D_80051890[4]; /* US 0x80051890, JP - */
extern PanelRect D_800518C0[6]; /* US 0x800518C0, JP - */
#endif
extern u8 D_80051908[6]; /* US 0x80051908, JP 0x8004FDAC */
extern ScreenSize D_80051910[10]; /* US 0x80051910, JP 0x8004FDB4 */
extern u8 *D_80051938; /* US 0x80051938, JP 0x8004FDDC */
extern s32 D_8005193C; /* US 0x8005193C, JP 0x8004FDE0 */
extern s32 D_80051940; /* US 0x80051940, JP 0x8004FDE4 */
extern s32 gCdReadPending; /* US 0x80051944, JP 0x8004FDE8 */
extern u8 D_80051948[4]; /* US 0x80051948, JP 0x8004FDEC */
extern u8 *D_8005194C[2]; /* US 0x8005194C, JP 0x8004FDF0 */
extern IntPair D_80051954[73]; /* US 0x80051954, JP 0x8004FDF8 */
extern u8 *D_80051B9C[51][2]; /* US 0x80051B9C, JP 0x80050040 */
extern u8 *D_80051D34[12]; /* US 0x80051D34, JP 0x800501D8 */
extern char *D_80051D64[4]; /* US 0x80051D64, JP 0x80050208 */
extern s32 D_80051D74[4][16]; /* US 0x80051D74, JP 0x80050218 */
extern u8 *PS1_FIXED D_80051E74[4]; /* US 0x80051E74, JP 0x80050318 */
extern u8 *PS1_FIXED D_80051E84[4]; /* US 0x80051E84, JP 0x80050328 */
extern s32 D_80051E94[16]; /* US 0x80051E94, JP 0x80050338 */
extern TimHeader D_80051ED4; /* US 0x80051ED4, JP 0x80050378 */
extern s32 D_80051EE8; /* US 0x80051EE8, JP 0x8005038C */
extern ModelAnimList *PS1_FIXED D_80051EEC[2]; /* US 0x80051EEC, JP 0x80050390 */
extern u32 *PS1_FIXED D_80051EF4[2]; /* US 0x80051EF4, JP 0x80050398 */
extern u8 *PS1_FIXED D_80051EFC[2]; /* US 0x80051EFC, JP 0x800503A0 */
extern u32 *PS1_FIXED D_80051F04[4]; /* US 0x80051F04, JP 0x800503A8 */
extern u32 *PS1_FIXED D_80051F14[2]; /* US 0x80051F14, JP 0x800503B8 */
extern u8 *D_80051F1C[20][11]; /* US 0x80051F1C, JP 0x800503C0 */
extern s16 D_8005228C[4][4]; /* US 0x8005228C, JP 0x80050730 */
extern BoxFrame D_800522AC[9]; /* US 0x800522AC, JP 0x80050750 */
extern void (*D_800522F4[14])(void); /* US 0x800522F4, JP 0x80050798 */
extern void (*D_8005232C[11])(void); /* US 0x8005232C, JP 0x800507D0 */
extern void (*D_80052358[5])(void); /* US 0x80052358, JP 0x800507FC */
extern void (*D_8005236C[5])(void); /* US 0x8005236C, JP 0x80050810 */
extern void (*D_80052380[2])(void); /* US 0x80052380, JP 0x80050824 */
extern void (*D_80052388[OPT_MENU_PAGES])(void); /* US 0x80052388, JP 0x8005082C */

/* --------------------------------------------------------------- BSS */

extern s32 D_8005AC38; /* US 0x8005AC38, JP 0x800600DC */
extern void (*D_8005AC3C)(void); /* US 0x8005AC3C, JP 0x800601B4 */
extern u8 D_8005AC40[4]; /* US 0x8005AC40, JP 0x800601C0 */
#ifdef VERSION_US
extern s32 D_8005AC48; /* US 0x8005AC48, JP - */
#endif
extern s32 D_8005AC50[2]; /* US 0x8005AC50, JP 0x800601E0 */
extern GsOT gOt0[2]; /* US 0x8005AC58, JP 0x80060208 */
extern GsOT gOt1[2]; /* US 0x8005AC80, JP 0x80060230 */
#ifdef VERSION_US
extern s32 gPadPaused; /* US 0x8005ACA8, JP - */
#endif
extern u16 D_8005ACAC; /* US 0x8005ACAC, JP 0x80060450 */
extern u16 D_8005ACAE; /* US 0x8005ACAE, JP 0x800647E8 */
extern s32 gMoviePlaying; /* US 0x8005ACB0, JP 0x80064838 */
extern u8 D_8005B2F8[2][0x14820]; /* US 0x8005B2F8, JP 0x800657A0. One packet area for each frame buffer */
#ifdef VERSION_US
extern s32 D_80084338[2]; /* US 0x80084338, JP - */
#endif
extern BattleSetup gBattleSetup; /* US 0x80084340, JP 0x8008E7F8 */
extern SaveData gSave[2]; /* US 0x80084350, JP 0x8008F600. One block for each card port */
extern u8 D_80086350[3]; /* US 0x80086350, JP 0x800911CC */
extern u8 D_80086358[8]; /* US 0x80086358, JP 0x800919E8 */
extern SessionRec D_80086360[2]; /* US 0x80086360, JP 0x80091FE0 */
#ifdef VERSION_US
extern u32 D_80086430; /* US 0x80086430, JP - */
extern u32 D_80086434; /* US 0x80086434, JP - */
#endif
extern s32 D_80086438; /* US 0x80086438, JP 0x800920B0 */
extern s32 D_8008643C; /* US 0x8008643C, JP 0x800920B4 */
extern s32 D_80086440; /* US 0x80086440, JP 0x800920B8 */
extern GsOT_TAG D_80086448[2][4]; /* US 0x80086448, JP 0x800920F8. The list of gOt0 */
extern GsOT_TAG D_80086468[2][4]; /* US 0x80086468, JP 0x80092118. The list of gOt3 */
extern s32 D_80086488; /* US 0x80086488, JP 0x80093190 */
#ifdef VERSION_US
extern s32 gSoftReset; /* US 0x8008648C, JP - */
#endif
extern GameOptions gOptionSets[2]; /* US 0x80086490, JP 0x80093268 */
extern u8 D_800864A0[0x2004]; /* US 0x800864A0, JP 0x80093278 */
extern s32 D_800884A4; /* US 0x800884A4, JP 0x8009594C */
extern s32 D_800884A8; /* US 0x800884A8, JP 0x80095958 */
extern GsBOXF D_800884B0; /* US 0x800884B0, JP 0x80095960 */
extern u8 gNowLoading; /* US 0x800884C0, JP 0x80095998 */
extern GsFOGPARAM D_800884C8; /* US 0x800884C8, JP 0x800959A0 */
extern s16 D_800884D4; /* US 0x800884D4, JP 0x800959AC */
extern s32 gLogoShown; /* US 0x800884D8, JP 0x800959B0 */
#ifdef VERSION_US
extern s32 gSndActive; /* US 0x800884DC, JP - */
#endif
extern s32 D_800884E0; /* US 0x800884E0, JP 0x800959E4 */
extern s32 D_800884E4; /* US 0x800884E4, JP 0x800959E8 */
extern GsBOXF D_800884F0; /* US 0x800884F0, JP 0x80095B78 */
extern u8 D_80088500[0x190]; /* US 0x80088500, JP 0x80095B98 */
extern GameOptions gOptions; /* US 0x80088690, JP 0x80095D28 */
extern GsOT_TAG D_80088698[2][16]; /* US 0x80088698, JP 0x80095D50 */
extern GsOT_TAG D_80088718[2][1024]; /* US 0x80088718, JP 0x80095DD0 */
extern SoundOptions gSoundOptions; /* US 0x8008A718, JP 0x80097DD0 */
extern u8 D_8008A728[7]; /* US 0x8008A728, JP 0x80097DF0 */
extern u8 D_8008A730[6]; /* US 0x8008A730, JP 0x80097E0C */
#ifdef VERSION_US
extern PadPauseState D_8008A738; /* US 0x8008A738, JP - */
#endif
extern s32 D_8008A748; /* US 0x8008A748, JP 0x80098D68 */
extern u32 gRngSeed; /* US 0x8008A74C, JP 0x80098E30 */
extern FadeState gFade; /* US 0x8008A750, JP 0x80098FC0 */
extern u8 D_8008A766[2]; /* US 0x8008A766, JP 0x80098FD6 */
extern s32 D_8008A768; /* US 0x8008A768, JP 0x80098FE4 */
extern StepWord gCmStep; /* US 0x8008A76C, JP 0x80098FEC */
extern s32 gFrameCount; /* US 0x8008A774, JP 0x80099038 */
extern StepWord D_8008A778; /* US 0x8008A778, JP 0x8009903C */
extern StepWord gTmStep; /* US 0x8008A77C, JP 0x80099040 */
extern StepWord gMode; /* US 0x8008A780, JP 0x80099044 */
extern StepWord gVmStep; /* US 0x8008A784, JP 0x80099048 */
extern s32 D_8008A788; /* US 0x8008A788, JP 0x8009906C */
extern GsRVIEW2 gCamView; /* US 0x8008A790, JP 0x80099070 */
extern GsOT gOt2[2]; /* US 0x8008A7B0, JP 0x80099540 */
extern GsOT gOt3[2]; /* US 0x8008A7D8, JP 0x80099568 */
#ifdef VERSION_US
extern GsSPRITE D_8008A800; /* US 0x8008A800, JP - */
#endif
extern s32 D_8008A828[2]; /* US 0x8008A828, JP 0x80099598 */
extern s32 D_8008A830[2]; /* US 0x8008A830, JP 0x800995A8 */
extern s32 D_8008A838[2]; /* US 0x8008A838, JP 0x800995B0 */
extern s32 D_8008A840[2]; /* US 0x8008A840, JP 0x800995D0 */
extern u16 D_8008A848; /* US 0x8008A848, JP 0x8009ADDC */
extern u16 D_8008A84A; /* US 0x8008A84A, JP 0x8009ADF0 */
#ifdef VERSION_US
extern s32 D_8008A84C; /* US 0x8008A84C, JP - */
#endif
extern s32 D_8008A850; /* US 0x8008A850, JP 0x8009AE00 */
extern char D_8008A858[2][PLAYER_NAME_LEN]; /* US 0x8008A858, JP 0x8009AEC8. The name of the player as text */
extern s32 gPadHeld; /* US 0x8008A89C, JP 0x8009B028 */
extern s32 gPad2Held; /* US 0x8008A8A0, JP 0x8009B02C */
extern s32 gPadPressed; /* US 0x8008A938, JP 0x8009B0C4 */
extern s32 gPad2Pressed; /* US 0x8008A93C, JP 0x8009B8C8 */
extern s32 gPadRepeat; /* US 0x8008A940, JP 0x8009B948 */
extern s32 gPad2Repeat; /* US 0x8008A944, JP 0x8009B950 */
#ifdef VERSION_US
extern s32 gPadCheckMode; /* US 0x8008A948, JP - */
#endif
extern StepWord gCmModeState; /* US 0x8008A94C, JP 0x8009B974 */
extern StepWord gDmModeState; /* US 0x8008A950, JP 0x8009B978 */
#ifdef VERSION_US
extern s32 D_8008A954; /* US 0x8008A954, JP - */
#endif
extern u16 D_8008A95C; /* US 0x8008A95C, JP 0x8009BA20 */
extern StepWord gStoryState; /* US 0x8008A960, JP 0x8009BA34 */
extern s32 D_8008A968[2]; /* US 0x8008A968, JP 0x8009BA38 */
extern StepWord gTmModeState; /* US 0x8008A970, JP 0x8009BA40 */
extern s32 D_8008A978[2]; /* US 0x8008A978, JP 0x8009BA48 */
extern s32 D_8008A980[2]; /* US 0x8008A980, JP 0x8009BA50 */
extern StepWord gVmModeState; /* US 0x8008A988, JP 0x8009BA5C */
extern s32 D_8008A990[2]; /* US 0x8008A990, JP 0x8009BA60 */
extern s32 gBattleCtx[15]; /* US 0x8008A998, JP 0x8009BA70 */
extern GsF_LIGHT D_8008A9D8[3]; /* US 0x8008A9D8, JP 0x8009BB00 */
extern s32 D_8008AA08; /* US 0x8008AA08, JP 0x80060348 */
extern s32 D_8008AA0C; /* US 0x8008AA0C, JP 0x80060370 */
extern u8 D_8008AA10[0x44]; /* US 0x8008AA10, JP 0x80093220 */
extern PadVibrationPort D_8008AA58[2]; /* US 0x8008AA58, JP 0x80095978 */
extern u8 *D_8008AA78; /* US 0x8008AA78, JP 0x8009595C */
extern s32 D_8008AA80; /* US 0x8008AA80, JP 0x80092148 */
extern u32 D_8008AA84; /* US 0x8008AA84, JP 0x8009214C */
extern u8 *D_8008AA88; /* US 0x8008AA88, JP 0x80092150 */
extern u8 *D_8008AA8C; /* US 0x8008AA8C, JP 0x80092154 */
extern u8 *D_8008AA90; /* US 0x8008AA90, JP 0x80092158 */
extern void (*D_8008AA94)(void); /* US 0x8008AA94, JP 0x8009215C */
extern u8 D_8008AA98; /* US 0x8008AA98, JP 0x80092160 */
extern u8 D_8008AA99; /* US 0x8008AA99, JP 0x80092161 */
extern s16 D_8008AA9A; /* US 0x8008AA9A, JP 0x80092162 */
extern u8 D_8008AA9C[0x1011]; /* US 0x8008AA9C, JP 0x80092164 */
extern u8 D_8008BAAD; /* US 0x8008BAAD, JP 0x80093175 */
extern u16 D_8008BAAE; /* US 0x8008BAAE, JP 0x80093176 */
extern u8 *D_8008BAB0; /* US 0x8008BAB0, JP 0x8006017C */
extern s32 D_8008BAB4; /* US 0x8008BAB4, JP 0x80060180 */
extern s32 D_8008BAB8; /* US 0x8008BAB8, JP 0x800601B8 */
extern s16 *D_8008BABC; /* US 0x8008BABC, JP 0x800601C8 */
extern SVECTOR gModelReflectorPos[2]; /* US 0x8008BAC8, JP 0x800601F0 */
extern s16 *D_8008BAD8; /* US 0x8008BAD8, JP 0x80060204 */
extern SVECTOR gModelShotPos[2]; /* US 0x8008BB00, JP 0x80060418 */
extern s32 D_8008BB50; /* US 0x8008BB50, JP 0x80064810 */
extern GsDOBJ2 D_8008BB58[2][100]; /* US 0x8008BB58, JP 0x8008E828 */
extern s32 *D_8008C7D8; /* US 0x8008C7D8, JP 0x8008F4A8 */
extern SVECTOR D_8008C7E0[2][10]; /* US 0x8008C7E0, JP 0x8008F4B0 */
extern VECTOR D_8008C880; /* US 0x8008C880, JP 0x8008F560 */
extern s32 D_8008C898; /* US 0x8008C898, JP 0x8008F588 */
extern s32 D_8008C89C; /* US 0x8008C89C, JP 0x8008F5F4 */
extern SVECTOR gModelHitPos[2]; /* US 0x8008C8A0, JP 0x80091108 */
extern MATRIX D_8008C8B0[60]; /* US 0x8008C8B0, JP 0x800911D0 */
extern s32 D_8008D030[2][60]; /* US 0x8008D030, JP 0x80091A40 */
extern s32 D_8008D210[2][60]; /* US 0x8008D210, JP 0x80091C20 */
extern s32 D_8008D3F0[2][60]; /* US 0x8008D3F0, JP 0x80091E00 */
extern s16 D_8008D5E8[2]; /* US 0x8008D5E8, JP 0x80095948 */
extern u8 *D_8008D608; /* US 0x8008D608, JP 0x80097E54 */
extern s32 D_8008D610[30]; /* US 0x8008D610, JP 0x80098D70. The battle state of the exe and VS */
extern s16 D_8008D688[2]; /* US 0x8008D688, JP 0x80098E2C */
extern s16 D_8008D68C[2]; /* US 0x8008D68C, JP 0x80098FB8 */
extern s32 D_8008D690; /* US 0x8008D690, JP 0x80098FE0 */
extern s32 D_8008D694; /* US 0x8008D694, JP 0x80099068 */
extern s16 *D_8008D698; /* US 0x8008D698, JP 0x80099594 */
extern SVECTOR gModelGroundPos[2]; /* US 0x8008D6A0, JP 0x800995C0 */
extern SVECTOR gModelWeaponPos[2]; /* US 0x8008D6B0, JP 0x8009ADE0 */
extern s32 D_8008D6C0; /* US 0x8008D6C0, JP 0x8009ADF4 */
extern s16 *D_8008D6C4; /* US 0x8008D6C4, JP 0x8009AF70 */
extern s16 *D_8008D6E8; /* US 0x8008D6E8, JP 0x8009B0C0 */
extern s32 *D_8008D710; /* US 0x8008D710, JP 0x8009B8F0 */
extern s16 D_8008D768[2]; /* US 0x8008D768, JP 0x8009BA58 */
extern s32 D_8008D76C; /* US 0x8008D76C, JP 0x8009BA68 */
extern CardPort gCardPort[2]; /* US 0x8008D770, JP 0x800600E8 */
extern CardRequest gCardRequest; /* US 0x8008D800, JP 0x80060188 */
extern TexInfo gTextures[20]; /* US 0x8008D830, JP 0x80060260 */
extern GsCOORDINATE2 D_8008D8F8[2][100]; /* US 0x8008D8F8, JP 0x80060968 */
extern SVECTOR D_80091778[2][100]; /* US 0x80091778, JP 0x80064840 */
extern TeamRec gTeam[2]; /* US 0x80091DB8, JP 0x80064E88 */
extern s32 D_80091DEC; /* US 0x80091DEC, JP 0x80064EBC */
extern s32 D_80091DF0; /* US 0x80091DF0, JP 0x80064ED8 */
extern GsCOORDINATE2 gModelCoords[6]; /* US 0x80091DF8, JP 0x80064EE0 */
extern SVECTOR gModelRots[6]; /* US 0x80092028, JP 0x80065128 */
extern SVECTOR D_80092058; /* US 0x80092058, JP 0x80065798 */
extern s32 D_80092060; /* US 0x80092060, JP 0x8008E808 */
extern s32 D_80092068[4]; /* US 0x80092068, JP 0x8008F550 */
extern POLY_G4 D_80092078; /* US 0x80092078, JP 0x80091158 */
extern s32 D_800920A0[2][15]; /* US 0x800920A0, JP 0x80091950 */
extern IntPair D_80092118[4]; /* US 0x80092118, JP 0x800919C8 */
extern s32 gTitleItem[3]; /* US 0x80092138, JP 0x80092138 */
extern ChoiceBox D_80092148; /* US 0x80092148, JP 0x800931F8 */
extern s32 D_80092154; /* US 0x80092154, JP 0x80095928 */
extern TpagePrim D_80092158[2]; /* US 0x80092158, JP 0x80095938 */
extern u8 D_80092168[4]; /* US 0x80092168, JP 0x800959B8 */
extern u8 D_8009216C[4]; /* US 0x8009216C, JP 0x800959EC */
extern GsSPRITE gSprites[10]; /* US 0x80092170, JP 0x800959F8 */
extern s16 D_800922D8[4]; /* US 0x800922D8, JP 0x80095B68 */
extern s32 D_800922E0; /* US 0x800922E0, JP 0x80097DD8 */
extern s16 D_800922E8[4]; /* US 0x800922E8, JP 0x80097DE0 */
extern CardFileInfo D_800922F0[2][15]; /* US 0x800922F0, JP 0x80097E68 */
extern s32 D_800931F0; /* US 0x800931F0, JP 0x80098FDC */
extern GsBOXF gBoxes[4]; /* US 0x800931F8, JP 0x80098FF8 */
extern ModelAnim gModelAnims[2]; /* US 0x80093238, JP 0x80099050 */
extern CardDirEntry gCardDir[2][15]; /* US 0x80093250, JP 0x80099090 */
extern s32 D_80093700; /* US 0x80093700, JP 0x800995A0 */
extern u8 D_80093708[0xB0]; /* US 0x80093708, JP 0x8009AE08 */
extern s32 D_800937B8; /* US 0x800937B8, JP 0x8009AEC0 */
extern s32 D_800937BC; /* US 0x800937BC, JP 0x8009AFA4 */
extern s32 gXaDone; /* US 0x800937C0, JP 0x8009B968 */
extern CdlATV D_800937C4; /* US 0x800937C4, JP 0x8009B984 */
extern GsSPRITE gTextSpriteOt2; /* US 0x800937C8, JP 0x80058F90 */
extern GsSPRITE gTextSprite; /* US 0x800937F8, JP 0x80058FC0 */
extern VmWager gVmWager[2]; /* US 0x80093820, JP 0x80064818 */
extern void (*D_80093840)(void); /* US 0x80093840, JP 0x8006511C */
extern void (*D_80093844)(void); /* US 0x80093844, JP 0x80065120 */
extern void (*D_80093848)(void); /* US 0x80093848, JP 0x8008E814 */
extern void (*D_8009384C)(void); /* US 0x8009384C, JP 0x8008E818 */
extern void (*D_80093850)(void); /* US 0x80093850, JP 0x8008E81C */
extern u8 gAttractToggle; /* US 0x80093854, JP 0x80093194 */
extern AttractExit gAttractSkip; /* US 0x80093858, JP 0x8009B9D0 */
extern WagerOpponent gWagerOpponents[3]; /* US 0x80093860, JP 0x8009BA28 */
extern u8 D_8009386C; /* US 0x8009386C, JP 0x8009BAB0 */
extern s32 D_80093870; /* US 0x80093870, JP 0x8008E820 */
extern s32 gOptMenuResult; /* US 0x80093874, JP 0x80091180 */
extern s32 gOptMenuKind; /* US 0x80093878, JP 0x800911C8 */
extern OptMenu gOptMenu; /* US 0x80093880, JP 0x80095908 */
extern void (*D_800938A0)(void); /* US 0x800938A0, JP 0x80095B60 */
extern u32 D_800938A4; /* US 0x800938A4, JP 0x80097E08 */
extern u32 D_800938A8; /* US 0x800938A8, JP 0x80097E14 */
extern s32 D_800938AC; /* US 0x800938AC, JP 0x80098E08 */
extern s32 D_800938B0; /* US 0x800938B0, JP 0x80099590 */
#ifdef VERSION_US
extern s32 D_800938B4; /* US 0x800938B4, JP - */
#endif
extern u8 D_8009D650[2]; /* US 0x8009D650, JP 0x800601E8 */
extern GsRVIEW2 D_8009D658; /* US 0x8009D658, JP 0x80060350 */
extern s16 D_8009D678[4]; /* US 0x8009D678, JP 0x80091100 */
extern GsCOORDINATE2 D_8009D680; /* US 0x8009D680, JP 0x800919F0 */
extern SVECTOR D_8009D6D0; /* US 0x8009D6D0, JP 0x80093180 */
extern u16 D_8009D6D8; /* US 0x8009D6D8, JP 0x80093204 */
extern GsDOBJ2 D_8009D6E0[SHOT_OBJS]; /* US 0x8009D6E0, JP 0x80095280 */
#ifdef VERSION_JP
extern u32 D_8009D700; /* US 0x8009D700, JP 0x800958D8. JP has a u32 */
#else
extern u8 D_8009D700; /* US 0x8009D700, JP 0x800958D8. JP has a u32 */
#endif
extern s16 D_8009D708[4]; /* US 0x8009D708, JP 0x80097E00 */
extern s16 D_8009D710[4]; /* US 0x8009D710, JP 0x80097E28 */
#ifdef VERSION_JP
extern u8 D_80060200_jp; /* US -, JP 0x80060200 */
extern s32 D_80097DF8_jp; /* US -, JP 0x80097DF8 */
#endif

/* --------------------------------------------------------- overlaps */

/* Each name below is a second name for a place inside an object above. A few
   files need it, for one of two reasons. In some files, the member access does
   not match. In the others, the symbol map of the overlay has a name for the
   place and no name for the start of the object. New code uses the member.

   On PS1 the linker gives each name its address. On a host each name is a macro
   for the member. gendata.py gets the macros too: a loader table must not have
   a second name as an object. */

#if defined(PSX) && !defined(GENDATA_SCAN)
extern s32 D_80092150; /* US 0x80092150, JP 0x80093200. D_80092148.unk8 */
extern GsSPRITE D_80092248; /* US 0x80092248, JP 0x80095AD0. It is gSprites[6]. */
extern GsSPRITE D_800922B4; /* US 0x800922B4, JP 0x80095B3C. It is gSprites[9]. */
extern u8 D_80084670[]; /* US 0x80084670, JP 0x8008F910. It is gSave[0].unk320. */
extern char D_800863AC[][0x68]; /* US 0x800863AC, JP 0x8009202C. It is D_80086360[].unk4C, with the step of the record. */
#else
#define D_80092150 D_80092148.unk8
#define D_80092248 gSprites[6]
#define D_800922B4 gSprites[9]
#define D_80084670 ((u8 *)gSave[0].unk320)
#define D_800863AC ((char (*)[sizeof(SessionRec)])D_80086360[0].unk4C)
#endif

/* The exe itself uses the next three, and its C defines gFade. So the name in
   the assembly is a place in gFade, and no symbol map needs these names.
   gendata.py does not read __asm__. */
#if defined(PSX) && !defined(GENDATA_SCAN)
extern s16 D_8008A756 __asm__("gFade+6"); /* US 0x8008A756, JP 0x80098FC6 */
extern s32 D_8008A75C __asm__("gFade+12"); /* US 0x8008A75C, JP 0x80098FCC */
extern s32 D_8008A760 __asm__("gFade+16"); /* US 0x8008A760, JP 0x80098FD0 */
#else
#define D_8008A756 gFade.unk6
#define D_8008A75C gFade.unkC
#define D_8008A760 gFade.unk10
#endif

/* ------------------------------------------------- fixed addresses */

/* Words of the files that the game loads at a fixed address. They are not
   objects of the exe. Each word is the offset of a part of the file, or a
   count. */
#if defined(PSX) && !defined(GENDATA_SCAN)
extern s32 D_80160004;
extern s32 D_80160008;
extern s32 D_8016000C;
extern s32 D_801B0008;
#else
#define D_80160004 (*(s32 *)PS1_ADDR(0x80160004))
#define D_80160008 (*(s32 *)PS1_ADDR(0x80160008))
#define D_8016000C (*(s32 *)PS1_ADDR(0x8016000C))
#define D_801B0008 (*(s32 *)PS1_ADDR(0x801B0008))
#endif

#endif
