#include "vs.h"

void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void GsSortFastSprite(GsSPRITE *arg0, GsOT *arg1, s32 arg2);

/* US 0x800C250C */
void Hud_DrawNumber(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 n;
    s32 t;

    n = 0;
    t = arg1;
    do {
        t /= 10;
        n++;
    } while (t != 0);
    if (n == 0) {
        n = 1;
    }
    switch (arg4) {
    case 0:
        arg2 += (n - 1) * gHudDigitSprites[arg0][0].unk4;
        break;
    case 1:
        arg2 -= gHudDigitSprites[arg0][0].unk4;
        break;
    case 2:
        arg2 += (n - 2) * gHudDigitSprites[arg0][0].unk4 >> 1;
        break;
    }
    while (n > 0) {
        t = arg1 % 10;
        Tex_SetSprite(0, &gSprites[0], 0, 0);
        gSprites[0].x = arg2;
        gSprites[0].y = arg3;
        gSprites[0].w = gHudDigitSprites[arg0][t].unk4;
        gSprites[0].h = gHudDigitSprites[arg0][t].unk6;
        gSprites[0].u = gHudDigitSprites[arg0][t].unk8;
        gSprites[0].v = gHudDigitSprites[arg0][t].unkA;
        gSprites[0].cy += gHudDigitPalettes[arg0];
        GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 3);
        arg1 /= 10;
        n--;
        arg2 -= gHudDigitSprites[arg0][t].unk4;
    }
}
