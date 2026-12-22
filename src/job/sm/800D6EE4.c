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

/* US 0x800D6EE4 */
void Breed_DrawSpecialCount(s16 arg0, s16 arg1, s16 arg2, s16 arg3, u8 arg4) {
    Unk24 sp;

    Breed_DrawNumber(gBreedPhraseStats[gBreedPhrase].unk6, arg0, arg1, arg4);
    func_800D6FCC(&sp, 0, 0x1C, 0xE0, 0xE0, 0x380, 0x1E4);
    sp.h = sp.w = 0x10;
    sp.x = arg2;
    sp.y = arg3;
    sp.r = sp.g = sp.b = arg4;
    GsSortFastSprite(&sp, &gOt2[D_800972FC], 0);
}
