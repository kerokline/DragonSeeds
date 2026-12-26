/* File names and small tables of the start of JOB/VS.X:
   US 0x8009D718-0x8009E30C, JP 0x8009BB38-0x8009C730.
   The values come from the disc (docs/native-data.md). */
#include "vs.h"

#define DISC_DATA "job/vs/data_files.h"
#include "disc_data.h"

DISC_CONST Tbl30 gStormArcShapesMedium DISC_INIT(gStormArcShapesMedium, MODEL);
DISC_CONST Tbl30 gStormArcShapesSmall DISC_INIT(gStormArcShapesSmall, MODEL);
DISC_CONST u16 D_8009D778[2][2] DISC_INIT(D_8009D778, MODEL);
/* The names of the model files of all dragons. gBattleDragonFiles and gArenaFiles
   point to them. The exe has the same names in D_80010BC4. */
DISC_CONST u8 D_8009D780[2862] DISC_INIT(D_8009D780, FILES);
DISC_CONST u8 D_8009E2B0[D_8009E2B0_LEN] DISC_INIT(D_8009E2B0, FILES);
DISC_CONST u8 D_8009E2BC[13] DISC_INIT(D_8009E2BC, FILES);
DISC_CONST u8 D_8009E2CC[10] DISC_INIT(D_8009E2CC, FILES);
DISC_CONST u8 D_8009E2D8[10] DISC_INIT(D_8009E2D8, FILES);
DISC_CONST u8 D_8009E2E4[15] DISC_INIT(D_8009E2E4, FILES);
DISC_CONST IntroPanel gIntroPanels[2] DISC_INIT(gIntroPanels, LAYOUT);
