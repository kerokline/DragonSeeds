#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Tim_LoadBackground(s32 arg0);
void Portrait_Load(s32 arg0);

extern s32 gLabRoom;
extern s16 D_8008A756;
extern Unk24 gSprites[];
extern u8 gShopSlideStep;
extern u8 gShopMenuCursor;
extern s32 gNurseryStep;
extern void (*gNurserySteps[])(void);

/* US 0x800D116C */
void Lab_Nursery(void) {
    if (gLabRoom < 0 && D_8008A756 == 0) {
        gLabRoom &= 0x7FFFFFFF;
        Tim_LoadBackground(0x13);
        Portrait_Load(0xC);
        gSprites[7].unk4 = 0xC4;
        gSprites[8].unk4 = 0xC4;
        gSprites[8].unk6 = -0x2C;
        gSprites[9].unk4 = 0xC4;
        gSprites[9].unkA = 0x28;
        gSprites[9].unk6 = -0xC;
        gShopSlideStep = 0;
        gShopMenuCursor = 0;
    }
    gNurserySteps[gNurseryStep]();
}
