#include "sm.h"

/* Functions in the US exe that are not named yet. */
s32 Rng_Range(s32 arg0);
void Snd_PlayXa(s32 arg0);
void Snd_UpdateXa(void);
void Snd_PlaySe(s32 arg0);
void Snd_StopXa(void);

void Breed_DrawTanks(s32 arg0);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern s32 gBreedStep;
extern u8 gShopSlideStep;
extern u8 D_80100BDA;
extern u8 D_8010D38F;
extern u16 D_8010D390;
extern u16 gBreedPhrase;

/* US steps the counters only when gPadPaused is 0. JP always steps them. */
#ifdef VERSION_JP
#define STEP_ON 1
#else
#define STEP_ON (gPadPaused == 0)
#endif

/* US 0x800CE22C */
void Breed_Combine(void) {
    u32 v;
    s16 t;

    if (gBreedStep < 0 && gFade.unk6 == 0) {
        gBreedStep &= 0x7FFFFFFF;
        gShopSlideStep = 0;
        D_80100BDA = 0;
        Snd_StopXa();
        D_8010D38F = 0;
        D_8010D390 = gBreedPhrase;
        v = (gBreedPhrase >> 4) & 0xF0;
        gBreedPhrase = (gBreedPhrase & 0xF) | v;
        if (Rng_Range(4) > 0) {
            t = (s16)(gBreedPhrase - 2) + Rng_Range(5);
            gBreedPhrase = t;
            if (t < 0) {
                gBreedPhrase = t + 0x100;
            } else if (t >= 0x100) {
                gBreedPhrase = t - 0x100;
            }
        }
    }
    Snd_UpdateXa();
    if (gSprites[6].r == 0x10) {
        if (D_8010D38F <= 60) {
            if (D_8010D38F == 60) {
                Snd_StopXa();
                Snd_PlayXa(((D_8010D390 & 0xF00) << 8) | 2);
            }
            if (STEP_ON) {
                D_8010D38F++;
            }
        } else if (gXaDone == 1) {
            if (D_8010D38F < 90) {
                if (D_8010D38F == 61) {
                    Snd_StopXa();
                    Snd_PlaySe(((u8)D_8010D390 >> 4) + 20);
                }
                if (STEP_ON) {
                    D_8010D38F++;
                }
            } else if (D_8010D38F == 90) {
                Snd_StopXa();
                Snd_PlayXa(((D_8010D390 & 0xF) << 16) | 3);
                if (STEP_ON) {
                    D_8010D38F++;
                }
            } else if (D_8010D38F == 91) {
                Snd_StopXa();
                if (STEP_ON) {
                    D_8010D38F++;
                }
            }
        }
    }
    if (gFade.unk6 == 0 && gFade.unk0 == 0) {
        if (gSprites[6].r == 0x10) {
            Breed_DrawTanks(1);
        }
        if (gShopSlideStep < 16) {
            gShopSlideStep++;
        }
        if (gSprites[7].x < 0x100) {
            gSprites[7].x = gSprites[8].x = gSprites[9].x =
                Shop_SlideDistance(1, gShopSlideStep);
        } else if (gSprites[7].x == 0x100 && gSprites[6].r > 0x10) {
            if (STEP_ON) {
                gSprites[6].r -= 8;
            }
            gSprites[6].g = gSprites[6].b = gSprites[6].r;
            if (gSprites[6].r == 0x10) {
                Snd_PlaySe(5);
                Snd_PlaySe(6);
            }
        }
    }
}
