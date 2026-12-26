#include "vs.h"

void Tex_SetSprite(s32 arg0, GsSPRITE *arg1, s32 arg2, s32 arg3);
void GsSortFastSprite(GsSPRITE *arg0, GsOT *arg1, s32 arg2);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_StopXa(void);

/* US 0x800BFEB8 */
void Battle_UpdateDemo(void) {
    s32 t;

#ifdef VERSION_JP
    Tex_SetSprite(9, &gSprites[0], 0, 0);
#else
    Tex_SetSprite(7, &gSprites[0], 0, 0);
#endif
    gSprites[0].x = -0x8C;
    gSprites[0].y = 0x54;
    gSprites[0].w = 0x70;
    gSprites[0].h = 0x10;
    GsSortFastSprite(&gSprites[0], &gOt0[gActiveBuffer], 1);
#ifdef VERSION_JP
    if (RULE(RULE_SKIP_DEMO, gPadPressed, gPadPressed & 0x08000800)) {
#else
    if (gPadPressed != 0) {
#endif
        gDemoFrame = 0x708;
    }
    if (gDemoFrame == 0x708) {
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gFlashMode = -1;
    }
#ifdef VERSION_JP
    if (gDemoFrame >= 0x713) {
#else
    t = gDemoFrame;
    if (t >= 0x708) {
        gFlashMode = -1;
    }
    if (t >= 0x713) {
#endif
        gBattleSetup.unk4 = -1;
        gNormalSpeed = -1;
        Snd_StopXa();
        gVibration[0].unk0 = -1;
        gVibration[1].unk0 = -1;
    }
    gDemoFrame++;
}
