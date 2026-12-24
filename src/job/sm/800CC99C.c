#include "sm.h"
#include "ps1_addr.h"

/* Functions in the US exe. */
void Tim_LoadBackground(s32 arg0);
void Portrait_Load(s32 arg0);

/* US 0x800CC99C */
void Lab_BreedRoom(void) {
    s32 flag = 0x80000000;

    if ((gLabRoom & flag) && gFade.unk6 == 0) {
        gLabRoom &= ~flag;
        Tim_LoadBackground(0x11);
        Portrait_Load(4);
        gSprites[7].x = 0xC4;
        gSprites[8].x = 0xC4;
        gSprites[8].y = -0x40;
        gSprites[9].x = 0xC4;
        gSprites[9].h = 0x20;
        gSprites[9].y = -0x20;
        gShopSlideStep = 0;
        gShopMenuCursor = 0;
        gBreedStep = flag;
    }
    gBreedSteps[PS1_INDEX(gBreedStep)]();
}
