#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Tim_LoadBackground(s32 arg0);
void Portrait_Load(s32 arg0);

extern s32 gLabRoom;
extern u8 gShopMenuFrames;
extern u8 gShopSlideStep;
extern s32 gReceptionStep;
extern s32 gBreedStep;
extern s32 gBiobankStep;
extern s32 gNurseryStep;
extern void (*gReceptionSteps[])(void);

/* US 0x800CBCDC */
void Lab_Reception(void) {
    s32 flag = 0x80000000;

    if ((gLabRoom & flag) && gFade.unk6 == 0) {
        gLabRoom &= ~flag;
        Tim_LoadBackground(0x10);
        Portrait_Load(0);
        gSprites[7].x = 0xC4;
        gSprites[8].x = 0xC4;
#ifdef VERSION_JP
        gSprites[8].y = -0x30;
#else
        gSprites[8].y = -0x28;
#endif
        gSprites[9].x = 0xC4;
        gSprites[9].h = 0x20;
#ifdef VERSION_JP
        gSprites[9].y = -0x10;
#else
        gSprites[9].y = -8;
#endif
        gShopMenuFrames = 0;
        gShopSlideStep = 0;
        gBreedStep = flag;
        gBiobankStep = flag;
        gNurseryStep = flag;
    }
    gReceptionSteps[gReceptionStep]();
}
