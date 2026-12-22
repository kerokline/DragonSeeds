#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

void Breed_DrawNumber(u8 arg0, s16 arg1, s16 arg2, u8 arg3);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

typedef struct {
    u8 unk0[6];
    u8 unk6;
    u8 unk7[2];
} Unk9;

extern s16 gBreedPhrase;
extern Unk9 gBreedPhraseStats[];
extern s16 D_800972FC;
extern u8 gOt2[][20];

/* US 0x800D6EE4 */
void Breed_DrawSpecialCount(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4) {
    Unk24 sp;

    Breed_DrawNumber(gBreedPhraseStats[gBreedPhrase].unk6, arg0, arg1, arg4);
    func_800D6FCC(&sp, 0, 0x1C, 0xE0, 0xE0, 0x380, 0x1E4);
    sp.unkA = sp.unk8 = 0x10;
    sp.unk4 = arg2;
    sp.unk6 = arg3;
    sp.unk14 = sp.unk15 = sp.unk16 = arg4;
    GsSortFastSprite(&sp, gOt2[D_800972FC], 0);
}
