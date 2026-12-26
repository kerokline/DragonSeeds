/* The training games, JOB/SM.X: .rodata US 0x8009FD74-0x8009FD7B, JP
   0x8009EB60-0x8009EB67; .data US 0x8010AE40-0x8010D0C0, JP
   0x800F9FB0-0x800FB8A8. The values come from the disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_training_games.h"
#include "disc_data.h"

DISC_CONST char gSpecialTrainingEffectsFile[7] DISC_INIT(gSpecialTrainingEffectsFile, FILES);

UnkAE40 gMiniGame DISC_INIT(gMiniGame, STATE);
s32 gMuscleGameState DISC_INIT(gMuscleGameState, STATE);
GlyphS gMuscleIntroText[BY_DISC(10, 4)][DLG_COLS] DISC_INIT(gMuscleIntroText, TEXT);
GlyphS gMuscleReadyText[4][DLG_COLS] DISC_INIT(gMuscleReadyText, TEXT);
GlyphS gMuscleGain0Text[4][DLG_COLS] DISC_INIT(gMuscleGain0Text, TEXT);
GlyphS gMuscleGain3Text[7][DLG_COLS] DISC_INIT(gMuscleGain3Text, TEXT);
GlyphS gMuscleGain5Text[7][DLG_COLS] DISC_INIT(gMuscleGain5Text, TEXT);
GlyphS gMuscleGain6Text[7][DLG_COLS] DISC_INIT(gMuscleGain6Text, TEXT);
GlyphS gMuscleGain8Text[7][DLG_COLS] DISC_INIT(gMuscleGain8Text, TEXT);
GlyphS gMuscleGain9Text[7][DLG_COLS] DISC_INIT(gMuscleGain9Text, TEXT);
GlyphS gMuscleGain10Text[7][DLG_COLS] DISC_INIT(gMuscleGain10Text, TEXT);
GlyphS gMuscleGain11Text[7][DLG_COLS] DISC_INIT(gMuscleGain11Text, TEXT);
GlyphS gMuscleGain13Text[7][DLG_COLS] DISC_INIT(gMuscleGain13Text, TEXT);
GlyphS gMuscleGain15Text[7][DLG_COLS] DISC_INIT(gMuscleGain15Text, TEXT);
GlyphS gMuscleGain16Text[7][DLG_COLS] DISC_INIT(gMuscleGain16Text, TEXT);
GlyphS gMuscleGain18Text[7][DLG_COLS] DISC_INIT(gMuscleGain18Text, TEXT);
GlyphS gMuscleGain20Text[7][DLG_COLS] DISC_INIT(gMuscleGain20Text, TEXT);
GlyphS gMuscleGain23Text[7][DLG_COLS] DISC_INIT(gMuscleGain23Text, TEXT);
GlyphS gMuscleGain25Text[7][DLG_COLS] DISC_INIT(gMuscleGain25Text, TEXT);
GlyphS gMuscleGain30Text[7][DLG_COLS] DISC_INIT(gMuscleGain30Text, TEXT);
GlyphS gMuscleStartText[BY_DISC(7, 5)][DLG_COLS] DISC_INIT(gMuscleStartText, TEXT);
GlyphS gSpecialStartText[4][DLG_COLS] DISC_INIT(gSpecialStartText, TEXT);
GlyphS gSpecialRight0Text[4][DLG_COLS] DISC_INIT(gSpecialRight0Text, TEXT);
GlyphS gSpecialRight1Text[4][DLG_COLS] DISC_INIT(gSpecialRight1Text, TEXT);
GlyphS gSpecialRight2Text[4][DLG_COLS] DISC_INIT(gSpecialRight2Text, TEXT);
GlyphS gSpecialWrong0Text[4][DLG_COLS] DISC_INIT(gSpecialWrong0Text, TEXT);
GlyphS gSpecialWrong1Text[4][DLG_COLS] DISC_INIT(gSpecialWrong1Text, TEXT);
GlyphS gSpecialWrong2Text[4][DLG_COLS] DISC_INIT(gSpecialWrong2Text, TEXT);
GlyphS gSpecialGain0Text[7][DLG_COLS] DISC_INIT(gSpecialGain0Text, TEXT);
GlyphS gSpecialGain5Text[BY_DISC(4, 7)][DLG_COLS] DISC_INIT(gSpecialGain5Text, TEXT);
GlyphS gSpecialGain10Text[BY_DISC(4, 7)][DLG_COLS] DISC_INIT(gSpecialGain10Text, TEXT);
GlyphS gSpecialGain20Text[BY_DISC(7, 10)][DLG_COLS] DISC_INIT(gSpecialGain20Text, TEXT);
GlyphS gSpecialPickRedText[4][DLG_COLS] DISC_INIT(gSpecialPickRedText, TEXT);
GlyphS gSpecialPickBlueText[4][DLG_COLS] DISC_INIT(gSpecialPickBlueText, TEXT);
GlyphS gSpecialPickYellowText[4][DLG_COLS] DISC_INIT(gSpecialPickYellowText, TEXT);
GlyphS gMiniGameMaxedText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gMiniGameMaxedText, TEXT);
/* The place and the size of each picture of the training games. */
TexRect gMiniGameRects[47] DISC_INIT(gMiniGameRects, SPRITE);
TexRect gCandleRects[12] DISC_INIT(gCandleRects, SPRITE);
/* The number of the picture of each frame. */
u16 gMiniGameScoreDigits[6] DISC_INIT(gMiniGameScoreDigits, ANIMATION);
u16 gMuscleTargetDigits[10] DISC_INIT(gMuscleTargetDigits, ANIMATION);
u16 gMuscleTimeTenthDigits[10] DISC_INIT(gMuscleTimeTenthDigits, ANIMATION);
u16 gMuscleTimeSecondDigits[10] DISC_INIT(gMuscleTimeSecondDigits, ANIMATION);
u16 gMuscleFlameFrames0[24] DISC_INIT(gMuscleFlameFrames0, ANIMATION);
u16 gMuscleFlameFrames1[24] DISC_INIT(gMuscleFlameFrames1, ANIMATION);
u16 gMuscleFlameFrames2[24] DISC_INIT(gMuscleFlameFrames2, ANIMATION);
u16 gCandleFlameFrames2[24] DISC_INIT(gCandleFlameFrames2, ANIMATION);
u16 gCandleFlameFrames1[24] DISC_INIT(gCandleFlameFrames1, ANIMATION);
u16 gCandleFlameFrames0[24] DISC_INIT(gCandleFlameFrames0, ANIMATION);
u16 gMiniGameTalkFaces[60] DISC_INIT(gMiniGameTalkFaces, ANIMATION);
u16 gMiniGameQuietFaces[30] DISC_INIT(gMiniGameQuietFaces, ANIMATION);
TexRect gTileGameRects[10] DISC_INIT(gTileGameRects, SPRITE);
CellPos gTileCellPos[15] DISC_INIT(gTileCellPos, LAYOUT);
u8 gTrainingClassTable[3][6] DISC_INIT(gTrainingClassTable, STATS);
/* Two bytes that are not zero. No C reads them. */
u16 D_8010D0AA DISC_INIT(D_8010D0AA, UNKNOWN);
s32 gSpecialGameState DISC_INIT(gSpecialGameState, STATE);
u16 gTileCells[8] DISC_INIT(gTileCells, STATE);
