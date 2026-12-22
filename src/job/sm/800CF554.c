#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Tim_LoadBackground(s32 arg0);
void Portrait_Load(s32 arg0);

extern s32 gLabRoom;
extern s16 D_8008A756;
extern Unk24 gSprites[];
extern u8 gShopSlideStep;
extern u8 gShopMenuCursor;
extern s32 gBiobankStep;
extern void (*gBiobankSteps[])(void);

/* US 0x800CF554 */
void Lab_Biobank(void) {
    s32 flag = 0x80000000;

    if ((gLabRoom & flag) && D_8008A756 == 0) {
        gLabRoom &= ~flag;
        Tim_LoadBackground(0x12);
        Portrait_Load(8);
        gSprites[7].unk4 = 0xC4;
        gSprites[8].unk4 = 0xC4;
        gSprites[8].unk6 = -0x40;
        gSprites[9].unk4 = 0xC4;
        gSprites[9].unkA = 0x20;
        gSprites[9].unk6 = -0x20;
        gShopSlideStep = 0;
        gShopMenuCursor = 0;
        gBiobankStep = flag;
    }
    gBiobankSteps[gBiobankStep]();
}
