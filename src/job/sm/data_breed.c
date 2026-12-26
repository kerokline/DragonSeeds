/* The words, the values and the lines of breeding, JOB/SM.X: .rodata US
   0x8009E134-0x8009FB78, JP 0x8009C7D0-0x8009E978; .data US
   0x80101FD0-0x801067A6, JP 0x800F5544-0x800F7A38. The values come from the
   disc (docs/native-data.md). */
#include "sm.h"

#define DISC_DATA "job/sm/data_breed.h"
#include "disc_data.h"

/* The x place of the mark of each boost. */
DISC_CONST u8 gNurseryBoostMarkX[7] DISC_INIT(gNurseryBoostMarkX, LAYOUT);
DISC_CONST GlyphS gBreedWordsFirst[16][BREED_WORD_1]
    DISC_INIT(gBreedWordsFirst, NAMES);
/* The text between the two words. */
DISC_CONST GlyphS gBreedWordLink[BY_DISC(2, 6)]
    DISC_INIT(gBreedWordLink, TEXT);
DISC_CONST GlyphS gBreedWordsSecond[16][BREED_WORD_2]
    DISC_INIT(gBreedWordsSecond, NAMES);
#ifdef VERSION_JP
/* The phrases that JP refuses. */
DISC_CONST s16 gBreedRefusedPhrases[365] DISC_INIT(gBreedRefusedPhrases, STATS);
#endif
DISC_CONST u8 gBreedPhraseStats[256][9] DISC_INIT(gBreedPhraseStats, STATS);
DISC_CONST s8 gBreedSpeciesStats[8][9] DISC_INIT(gBreedSpeciesStats, STATS);
/* The boosts of each phrase. */
DISC_CONST u8 gBreedPhraseRates[256][5] DISC_INIT(gBreedPhraseRates, STATS);
/* The eight name lists of the name check. gBreedNameLists points to them. */
DISC_CONST GlyphS gBreedNameList1[BY_DISC(11, 42)][BREED_NAME_LEN]
    DISC_INIT(gBreedNameList1, NAMES);
DISC_CONST GlyphS gBreedNameList2[BY_DISC(11, 60)][BREED_NAME_LEN]
    DISC_INIT(gBreedNameList2, NAMES);
DISC_CONST GlyphS gBreedNameList3[BY_DISC(11, 15)][BREED_NAME_LEN]
    DISC_INIT(gBreedNameList3, NAMES);
DISC_CONST GlyphS gBreedNameList4[BY_DISC(21, 23)][BREED_NAME_LEN]
    DISC_INIT(gBreedNameList4, NAMES);
DISC_CONST GlyphS gBreedNameList5[BY_DISC(11, 30)][BREED_NAME_LEN]
    DISC_INIT(gBreedNameList5, NAMES);
DISC_CONST GlyphS gBreedNameList6[BY_DISC(21, 31)][BREED_NAME_LEN]
    DISC_INIT(gBreedNameList6, NAMES);
DISC_CONST GlyphS gBreedNameList7[BY_DISC(11, 16)][BREED_NAME_LEN]
    DISC_INIT(gBreedNameList7, NAMES);
DISC_CONST GlyphS gBreedNameList8[BY_DISC(11, 17)][BREED_NAME_LEN]
    DISC_INIT(gBreedNameList8, NAMES);
/* A text with no glyph. */
DISC_CONST GlyphS gDlgEmptyLine[4][DLG_COLS] DISC_INIT(gDlgEmptyLine, TEXT);
/* The first values of a table of Breed_NameDragon. */
DISC_CONST SpeciesOffsets gBreedSpeciesIdOffsets DISC_INIT(gBreedSpeciesIdOffsets, STATS);
/* The same: the eight name lists. */
DISC_CONST NameLists gBreedNameLists DISC_INIT(gBreedNameLists, NAMES);

GlyphS gBreedIntroDragonReadyText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gBreedIntroDragonReadyText, TEXT);
GlyphS gBreedIntroDragonWaitText[BY_DISC(10, 7)][DLG_COLS] DISC_INIT(gBreedIntroDragonWaitText, TEXT);
GlyphS gBreedIntroDragonText[4][DLG_COLS] DISC_INIT(gBreedIntroDragonText, TEXT);
GlyphS gBreedIntroNoDragonReadyText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gBreedIntroNoDragonReadyText, TEXT);
GlyphS gBreedIntroNoDragonWaitText[4][DLG_COLS] DISC_INIT(gBreedIntroNoDragonWaitText, TEXT);
GlyphS gBreedIntroNoDragonText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gBreedIntroNoDragonText, TEXT);
GlyphS gBreedMenuText[4][DLG_COLS] DISC_INIT(gBreedMenuText, TEXT);
GlyphS gBreedMenuLeaveText[4][DLG_COLS] DISC_INIT(gBreedMenuLeaveText, TEXT);
GlyphS D_801026D0[31][DLG_COLS] DISC_INIT(D_801026D0, TEXT);
GlyphS gBreedPickSpeciesText[4][DLG_COLS] DISC_INIT(gBreedPickSpeciesText, TEXT);
GlyphS D_80102C04[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80102C04, TEXT);
GlyphS D_80102D10[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80102D10, TEXT);
GlyphS D_80102E1C[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80102E1C, TEXT);
GlyphS D_80102F28[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80102F28, TEXT);
GlyphS D_80103034[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80103034, TEXT);
GlyphS D_80103140[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80103140, TEXT);
GlyphS D_8010324C[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_8010324C, TEXT);
GlyphS D_80103358[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80103358, TEXT);
/* The text of each species: rows of glyphs. */
GlyphS (*gBreedSpeciesTexts[8])[DLG_COLS] DISC_INIT(gBreedSpeciesTexts, LAYOUT);
GlyphS gBreedPhraseText[BY_DISC(10, 4)][DLG_COLS] DISC_INIT(gBreedPhraseText, TEXT);
GlyphS D_80103600[4][DLG_COLS] DISC_INIT(D_80103600, TEXT);
#ifdef VERSION_JP
GlyphS gBreedPhraseAcceptText[4][DLG_COLS] DISC_INIT(gBreedPhraseAcceptText, TEXT);
#endif
GlyphS gBreedPhraseCellText[4][DLG_COLS] DISC_INIT(gBreedPhraseCellText, TEXT);
GlyphS D_80103730[BY_DISC(10, 7)][DLG_COLS] DISC_INIT(D_80103730, TEXT);
GlyphS D_801038AC[BY_DISC(22, 7)][DLG_COLS] DISC_INIT(D_801038AC, TEXT);
GlyphS D_80103BF0[BY_DISC(16, 7)][DLG_COLS] DISC_INIT(D_80103BF0, TEXT);
GlyphS D_80103E50[BY_DISC(13, 7)][DLG_COLS] DISC_INIT(D_80103E50, TEXT);
GlyphS *gBreedOpinionTexts[4] DISC_INIT(gBreedOpinionTexts, TEXT);
GlyphS gBreedNameAskText[4][DLG_COLS] DISC_INIT(gBreedNameAskText, TEXT);
GlyphS D_801040E8[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_801040E8, TEXT);
GlyphS D_801041F4[4][DLG_COLS] DISC_INIT(D_801041F4, TEXT);
GlyphS D_8010428C[4][DLG_COLS] DISC_INIT(D_8010428C, TEXT);
#ifndef VERSION_JP
GlyphS D_80104324[4][DLG_COLS] DISC_INIT(D_80104324, TEXT);
GlyphS D_801043BC[7][DLG_COLS] DISC_INIT(D_801043BC, TEXT);
GlyphS D_801044C8[7][DLG_COLS] DISC_INIT(D_801044C8, TEXT);
#endif
#ifdef VERSION_JP
GlyphS D_800F65F4_jp[4][DLG_COLS] DISC_INIT(D_800F65F4_jp, TEXT);
GlyphS D_800F665C_jp[4][DLG_COLS] DISC_INIT(D_800F665C_jp, TEXT);
GlyphS D_800F66C4_jp[4][DLG_COLS] DISC_INIT(D_800F66C4_jp, TEXT);
#endif
GlyphS gBreedNameEvolutionText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gBreedNameEvolutionText, TEXT);
GlyphS D_801046E0[4][DLG_COLS] DISC_INIT(D_801046E0, TEXT);
GlyphS D_80104778[4][DLG_COLS] DISC_INIT(D_80104778, TEXT);
GlyphS D_80104810[4][DLG_COLS] DISC_INIT(D_80104810, TEXT);
GlyphS gBreedNameAbilityText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gBreedNameAbilityText, TEXT);
GlyphS D_801049B4[4][DLG_COLS] DISC_INIT(D_801049B4, TEXT);
#ifndef VERSION_JP
GlyphS D_80104A4C[7][DLG_COLS] DISC_INIT(D_80104A4C, TEXT);
GlyphS D_80104B58[7][DLG_COLS] DISC_INIT(D_80104B58, TEXT);
GlyphS D_80104C64[7][DLG_COLS] DISC_INIT(D_80104C64, TEXT);
GlyphS D_80104D70[7][DLG_COLS] DISC_INIT(D_80104D70, TEXT);
GlyphS D_80104E7C[4][DLG_COLS] DISC_INIT(D_80104E7C, TEXT);
#endif
#ifdef VERSION_JP
GlyphS D_800F699C_jp[4][DLG_COLS] DISC_INIT(D_800F699C_jp, TEXT);
GlyphS D_800F6A04_jp[4][DLG_COLS] DISC_INIT(D_800F6A04_jp, TEXT);
GlyphS D_800F6A6C_jp[4][DLG_COLS] DISC_INIT(D_800F6A6C_jp, TEXT);
GlyphS D_800F6AD4_jp[4][DLG_COLS] DISC_INIT(D_800F6AD4_jp, TEXT);
GlyphS D_800F6B3C_jp[4][DLG_COLS] DISC_INIT(D_800F6B3C_jp, TEXT);
#endif
GlyphS D_80104F14[4][DLG_COLS] DISC_INIT(D_80104F14, TEXT);
GlyphS D_80104FAC[4][DLG_COLS] DISC_INIT(D_80104FAC, TEXT);
GlyphS D_80105044[4][DLG_COLS] DISC_INIT(D_80105044, TEXT);
GlyphS D_801050DC[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_801050DC, TEXT);
GlyphS gBreedNameFortuneText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gBreedNameFortuneText, TEXT);
GlyphS gBreedNameGoodText[4][DLG_COLS] DISC_INIT(gBreedNameGoodText, TEXT);
GlyphS gBreedNameTasteText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gBreedNameTasteText, TEXT);
GlyphS D_80105498[4][DLG_COLS] DISC_INIT(D_80105498, TEXT);
GlyphS D_80105530[4][DLG_COLS] DISC_INIT(D_80105530, TEXT);
GlyphS D_801055C8[4][DLG_COLS] DISC_INIT(D_801055C8, TEXT);
GlyphS D_80105660[4][DLG_COLS] DISC_INIT(D_80105660, TEXT);
GlyphS D_801056F8[4][DLG_COLS] DISC_INIT(D_801056F8, TEXT);
GlyphS D_80105790[4][DLG_COLS] DISC_INIT(D_80105790, TEXT);
GlyphS D_80105828[4][DLG_COLS] DISC_INIT(D_80105828, TEXT);
GlyphS D_801058C0[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_801058C0, TEXT);
GlyphS D_801059CC[4][DLG_COLS] DISC_INIT(D_801059CC, TEXT);
GlyphS D_80105A64[4][DLG_COLS] DISC_INIT(D_80105A64, TEXT);
GlyphS D_80105AFC[4][DLG_COLS] DISC_INIT(D_80105AFC, TEXT);
GlyphS gBreedNameHopeText[4][DLG_COLS] DISC_INIT(gBreedNameHopeText, TEXT);
GlyphS D_80105C2C[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80105C2C, TEXT);
GlyphS D_80105D38[4][DLG_COLS] DISC_INIT(D_80105D38, TEXT);
GlyphS D_80105DD0[4][DLG_COLS] DISC_INIT(D_80105DD0, TEXT);
GlyphS D_80105E68[4][DLG_COLS] DISC_INIT(D_80105E68, TEXT);
GlyphS D_80105F00[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_80105F00, TEXT);
GlyphS D_8010600C[4][DLG_COLS] DISC_INIT(D_8010600C, TEXT);
GlyphS D_801060A4[4][DLG_COLS] DISC_INIT(D_801060A4, TEXT);
GlyphS D_8010613C[4][DLG_COLS] DISC_INIT(D_8010613C, TEXT);
GlyphS gBreedNamePowerfulText[4][DLG_COLS] DISC_INIT(gBreedNamePowerfulText, TEXT);
GlyphS D_8010626C[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(D_8010626C, TEXT);
GlyphS gBreedNameFirstLetterText[4][DLG_COLS] DISC_INIT(gBreedNameFirstLetterText, TEXT);
GlyphS gBreedNameLastLetterText[4][DLG_COLS] DISC_INIT(gBreedNameLastLetterText, TEXT);
GlyphS gBreedNameChampionText[4][DLG_COLS] DISC_INIT(gBreedNameChampionText, TEXT);
/* The lines of the scientist when the player gives a name. */
GlyphS *gBreedNameComments1[7] DISC_INIT(gBreedNameComments1, TEXT);
GlyphS *gBreedNameComments2[5] DISC_INIT(gBreedNameComments2, TEXT);
GlyphS *gBreedNameComments3[5] DISC_INIT(gBreedNameComments3, TEXT);
GlyphS *gBreedNameComments4[4] DISC_INIT(gBreedNameComments4, TEXT);
GlyphS *gBreedNameComments5[5] DISC_INIT(gBreedNameComments5, TEXT);
GlyphS *gBreedNameComments6[7] DISC_INIT(gBreedNameComments6, TEXT);
GlyphS *gBreedNameComments7[5] DISC_INIT(gBreedNameComments7, TEXT);
GlyphS *gBreedNameComments8[6] DISC_INIT(gBreedNameComments8, TEXT);
GlyphS *gBreedNameOtherComments[5] DISC_INIT(gBreedNameOtherComments, TEXT);
GlyphS gBreedNameConfirmText[4][DLG_COLS] DISC_INIT(gBreedNameConfirmText, TEXT);
GlyphS gBreedNameSentText[BY_DISC(7, 4)][DLG_COLS] DISC_INIT(gBreedNameSentText, TEXT);
