/* File names and small tables of the start of JOB/VS.X:
   US 0x8009D718-0x8009E30C, JP 0x8009BB38-0x8009C730.
   The values come from the disc (docs/native-data.md). */
#include "vs.h"

#define DISC_DATA "job/vs/data_files.h"
#include "disc_data.h"

/* In the PS1 build, 8009FCE0.c has these values as the initializers of two local tables. */
#if !defined(PSX) || defined(GENDATA_SCAN)
DISC_CONST Tbl30 gStormArcShapesMedium DISC_INIT(gStormArcShapesMedium, MODEL);
DISC_CONST Tbl30 gStormArcShapesSmall DISC_INIT(gStormArcShapesSmall, MODEL);
#endif
DISC_RODATA u16 gScreenBufferTops[2][2] DISC_INIT(gScreenBufferTops, MODEL);
/* The names of the model files of all dragons. gBattleDragonFiles and gArenaFiles
   point to them. The exe has the same names in gDragonFileNames. */
DISC_CONST u8 gModelFileNames[2862] DISC_INIT(gModelFileNames, FILES);
DISC_CONST u8 gBattleTexFile[BATTLE_TEX_FILE_LEN] DISC_INIT(gBattleTexFile, FILES);
DISC_CONST u8 gEffectTexFile[13] DISC_INIT(gEffectTexFile, FILES);
DISC_CONST u8 gWeaponFile[10] DISC_INIT(gWeaponFile, FILES);
DISC_CONST u8 gReflectorFile[10] DISC_INIT(gReflectorFile, FILES);
DISC_CONST u8 gEffectModelFile[15] DISC_INIT(gEffectModelFile, FILES);
DISC_CONST IntroPanel gIntroPanels[2] DISC_INIT(gIntroPanels, LAYOUT);
