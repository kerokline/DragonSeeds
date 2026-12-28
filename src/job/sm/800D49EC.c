#include "sm.h"
#include "smooth.h"

void Sprite_Init(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);
void Snd_StopSe(s32 arg0);
void Tim_LoadEntryAt(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void GsSortSprite(void *arg0, void *arg1, s32 arg2);
s32 Rng_Range(s32 arg0);
void Snd_PlaySe(s32 arg0);

/* JP has no pause test. */
#ifdef VERSION_JP
#define BF_UNPAUSED 1
#else
#define BF_UNPAUSED (gPadPaused == 0)
#endif

#define SPRITE_COLOR(spr, save)                                                \
    for (m = 0; m < 4; m++) {                                                  \
        (spr).x = (save) + m * 0x82;                                        \
        if (gSprites[6].r == 0x10) {                                              \
            if (gTankScrollStep == 0 && m == 1) {                                   \
                (spr).r = (spr).g = (spr).b =                      \
                    gTankCreatureSprites[(gTankPassCount + 1) % 4].r;                    \
            } else if (gTankCreatureSprites[(gTankPassCount + 1) % 4].r <= 0x40 &&       \
                       gTankScrollStep != 0) {                                      \
                (spr).r = (spr).g = (spr).b =                      \
                    gTankCreatureSprites[(gTankPassCount + 1) % 4].r;                    \
            } else {                                                           \
                (spr).r = (spr).g = (spr).b = 0x40;                \
            }                                                                  \
        } else if (gSprites[6].r > 0x40) {                                        \
            (spr).r = (spr).g = (spr).b = gSprites[6].r;              \
        }                                                                      \
        SMOOTH_SPRITE(&(spr), m + gTankPassCount, 0);                        \
        GsSortSprite(&(spr), &gOt3[gActiveBuffer], 1);                      \
    }

/* US 0x800D49EC, JP 0x800D21EC */
void Breed_DrawTanks(u8 mode) {
    s16 i;
    s16 m;
    s16 k;
    s16 sp28;
    s16 sp30;
    s16 sp38;
    s16 sp40;
    s16 sp48;
    s32 r0;
    s32 r1;
    s16 c;

    /* REFACTOR(weight): always 0, because mode is a u8. cse does not know the
       value, so loop 1 reads sp48 from its spill slot; combine makes the 0.
       With a plain `sp48 = 0`, cse makes the loop start a constant. */
    sp48 = (u8)(mode >> 8);
    SMOOTH_SCENE();
    if (gBreedTanksReady == 0) {
        gBreedTanksReady = 1;
        Sprite_Init(&gTankSprite, 0x51000000, 9, 0x40, 0x60, 0x2C0, 0x1F8);
        gTankSprite.w = 0x40;
        gTankSprite.h = 0x90;
        gTankSprite.x = -0x90;
        gTankSprite.y = -0x68;
        gTankSprite.r = gTankSprite.g = gTankSprite.b = 0;
        Sprite_Init(&gTankBaseSprite, 0x1000000, 0xB, 0, 0, 0x2C0, 0x1F9);
        gTankBaseSprite.h = 0x50;
        gTankBaseSprite.x = -0xA0;
        gTankBaseSprite.r = gTankBaseSprite.g = gTankBaseSprite.b = 0;
        gTankBaseSprite.w = 0x60;
        gTankBaseSprite.y = 0x28;
        i = sp48;
        do {
            if (i < 2) {
                Sprite_Init(&gTankCreatureSprites[i], 0x1000000, 0xC, (i & 1) << 6, 0, 0x2C0, 0x1FA + i);
            } else {
                Sprite_Init(&gTankCreatureSprites[i], 0x1000000, 0xC, (i & 1) << 6, 0x70, 0x2C0, 0x1FA + i);
            }
            gTankCreatureSprites[i].w = 0x40;
            gTankCreatureSprites[i].r = gTankCreatureSprites[i].g = gTankCreatureSprites[i].b = 0;
            gTankCreatureSprites[i].x = i * 0x82 - 0x90;
            gTankCreatureSprites[i].h = 0x70;
            gTankCreatureSprites[i].y = -0x58;
        } while (++i < 4);
        gTankBubbleBox.attribute = 0x51000000;
        for (i = 0; i < 0xB4; i++) {
            gTankBubbleX[i] = gTankSprite.x + (s16)(Rng_Range(0x20) + 0x10);
            gTankBubbleY[i] = Rng_Range(0x90) - 0x68;
            gTankBubbleSpeed[i] = Rng_Range(2) + 1;
        }
        for (i = 0; i < 4; i++) {
            gTankBobDir[i] = Rng_Range(2);
            gTankBobOffset[i] = Rng_Range(7) - 3;
        }
        for (i = 0; i < 4; i++) {
            s16 r;

            r = Rng_Range(9);
            gTankPictures[i] = r;
            if (i == 3) {
                Tim_LoadEntryAt((gBreedSpecies & 7) + 0x16, 0x320, 0x70, 0x2C0, 0x1FD);
            } else if (i < 2) {
                Tim_LoadEntryAt(r + 0x16, (i % 2) * 32 + 0x300, 0, 0x2C0, 0x1FA + i);
            } else {
                Tim_LoadEntryAt(r + 0x16, (i % 2) * 32 + 0x300, 0x70, 0x2C0, 0x1FA + i);
            }
        }
        for (i = 0; i < 4; i++) {
            gTankCreatureSprites[i].x = i * 0x82 - 0x90;
            gTankCreatureSprites[i].r = gTankCreatureSprites[i].g = gTankCreatureSprites[i].b = 0;
        }
        gTankPassCount = 0;
        gTankFlashDir = 0;
        gTankFlashCount = 3;
        gTankScrollStep = mode;
    }

    if (gTankCreatureSprites[0].r < 0x40) {
        for (i = 0; i < 4; i++) {
            if (BF_UNPAUSED) {
                gTankCreatureSprites[i].r++;
            }
            gTankCreatureSprites[i].g = gTankCreatureSprites[i].b = gTankCreatureSprites[i].r;
        }
    }
    if (gTankSprite.r < 0x80) {
        if (BF_UNPAUSED) {
            gTankSprite.r++;
        }
        gTankBaseSprite.r = gTankBaseSprite.g = gTankBaseSprite.b = gTankSprite.r;
        gTankSprite.g = gTankSprite.b = gTankSprite.r;
    }

    if (gTankPassCount == 2 && gTankCreatureSprites[3].x == -(u16)gTankSprite.w / 2) {
        if (gTankScrollStep != 0) {
            gTankScrollStep = 0;
            Snd_StopSe(6);
            Snd_PlaySe(7);
        }
        if (gTankFlashDir == 0 && gTankFlashCount != 0) {
            if (BF_UNPAUSED) {
                gTankCreatureSprites[(gTankPassCount + 1) % 4].r -= 0x10;
            }
            if (gTankCreatureSprites[(gTankPassCount + 1) % 4].r == 0) {
                Snd_PlaySe(8);
                gTankFlashDir = 1;
            }
        } else if (gTankFlashDir == 1 && gTankFlashCount != 0) {
            if (BF_UNPAUSED) {
                gTankCreatureSprites[(gTankPassCount + 1) % 4].r += 0x10;
            }
            if (gTankCreatureSprites[(gTankPassCount + 1) % 4].r == 0xF0) {
                Snd_StopSe(8);
                gTankFlashDir = 0;
                gTankFlashCount--;
            }
        } else {
            if (gTankCreatureSprites[(gTankPassCount + 1) % 4].r > 0x40) {
                if (BF_UNPAUSED) {
                    gTankCreatureSprites[(gTankPassCount + 1) % 4].r -= 0x10;
                }
            }
        }
        gTankCreatureSprites[(gTankPassCount + 1) % 4].g =
            gTankCreatureSprites[(gTankPassCount + 1) % 4].b =
                gTankCreatureSprites[(gTankPassCount + 1) % 4].r;
        if (gTankFlashCount == 0 && gTankFlashDir == 0 &&
            gTankCreatureSprites[(gTankPassCount + 1) % 4].r == 0x80) {
            if (mode != 0) {
                gBreedStep = 0x80000005;
            }
        }
    } else {
        gTankScrollStep = 1;
    }

    if (mode != 0) {
        if (BF_UNPAUSED) {
            gTankSprite.x -= gTankScrollStep;
            gTankBaseSprite.x = gTankSprite.x - 0x10;
        }
    }
    if (BF_UNPAUSED) {
        for (i = 0; i < 4; i++) {
            gTankCreatureSprites[i].x -= gTankScrollStep;
        }
    }

    if (gTankBaseSprite.x < -(u16)gTankBaseSprite.w - 0xA0) {
        gTankBaseSprite.x += 0x82;
        gTankPassCount++;
        gTankSprite.x += 0x82;
        for (i = 0; i < 4; i++) {
            if (gTankCreatureSprites[i].x < -(u16)gTankCreatureSprites[i].w - 0xA0) {
                s16 r;

                gTankCreatureSprites[i].x += 0x208;
                r = Rng_Range(9);
                gTankPictures[i] = r;
                Tim_LoadEntryAt(r + 0x16, (i % 2) * 32 + 0x300, (i / 2) * 0x70, 0x2C0,
                              0x1FA + i);
            }
        }
        gTankBubbleBox.x += 0x82;
    }

    /* The game takes a tank away at the left edge of the retail picture. */
    WIDE_DO(Wide_CoverSides(&gOt3[gActiveBuffer], 0););
    sp28 = gTankSprite.x;
    sp30 = gTankBaseSprite.x;
    sp38 = gTankCreatureSprites[0].x;
    sp40 = gTankCreatureSprites[0].y;
    sp48 = gTankBubbleBox.x;

    /* Each tank and its bubbles keep their number when the row goes back by one tank. */
    SMOOTH_PLACE(2020, 0, 0);
    SPRITE_COLOR(gTankSprite, sp28)
    gTankSprite.x = sp28;
    SMOOTH_PLACE(2021, 0, 0);
    SPRITE_COLOR(gTankBaseSprite, sp30)
    gTankBaseSprite.x = sp30;

    SMOOTH_PLACE(2022, 0, 0);
    for (m = 0; m < 4; m++) {
        gTankCreatureSprites[0].x = sp38 + m * 0x82;
        if (BF_UNPAUSED) {
            if (!(gShopFrameCount & 1) && gTankBobDir[m] == 0) {
                gTankBobOffset[m]--;
            }
            if (gShopFrameCount % 5 == 0 && gTankBobDir[m] == 1) {
                gTankBobOffset[m]++;
            }
        }
        gTankCreatureSprites[m].y = sp40;
        gTankCreatureSprites[m].y += gTankBobOffset[m];
        if (gTankBobOffset[m] >= 4) {
            gTankBobDir[m] = 0;
        } else if (gTankBobOffset[m] < -3) {
            gTankBobDir[m] = 1;
        }
        SMOOTH_SPRITE(&gTankCreatureSprites[m], m, -gTankCreatureSprites[m].x);
        GsSortSprite(&gTankCreatureSprites[m], &gOt3[gActiveBuffer], 1);
    }
    gTankCreatureSprites[0].x = sp38;

    SMOOTH_PLACE(2023, 0, 0);
    for (k = 0; k < 0x3C; k++) {
        for (i = 0; i < 3; i++) {
            r0 = Rng_Range(3);
            r1 = Rng_Range(0x20);
            if (BF_UNPAUSED) {
                if (r0 == 0) {
                    gTankBubbleX[i + k * 3]++;
                } else if (r0 == 1) {
                    gTankBubbleX[i + k * 3]--;
                }
                gTankBubbleX[i + k * 3] -= gTankScrollStep;
                if (gTankBubbleX[i + k * 3] <= gTankSprite.x + 10 &&
                    gTankBubbleX[i + k * 3] >= gTankSprite.x - 10) {
                    gTankBubbleX[i + k * 3]++;
                } else {
                    if (gTankBubbleX[i + k * 3] >= gTankSprite.x + 0x36 &&
                        gTankBubbleX[i + k * 3] <= gTankSprite.x + 0x4A) {
                        gTankBubbleX[i + k * 3]--;
                    } else if (gTankBubbleX[i + k * 3] < gTankSprite.x - 10) {
                        gTankBubbleX[i + k * 3] += 0x82;
                    }
                }
                gTankBubbleY[i + k * 3] -= gTankBubbleSpeed[i + k * 3];
            }
            if (gTankBubbleY[i + k * 3] >= gTankSprite.y + 0x80) {
                s32 y;

                y = gTankBubbleY[i + k * 3] - 0x90;
                c = (gTankSprite.y - y) * 4;
            } else if (gTankBubbleY[i + k * 3] < gTankSprite.y + 0x20) {
                c = -((gTankSprite.y - gTankBubbleY[i + k * 3]) * 2);
            } else {
                c = 0x80;
            }
            gTankBubbleBox.attribute = 0x51000000;
            gTankBubbleBox.y = gTankBubbleY[i + k * 3];
            gTankBubbleBox.w = gTankBubbleBox.h = gTankBubbleSpeed[i + k * 3];
            gTankBubbleBox.b = c;
            if (c > 0x40) {
                gTankBubbleBox.r = gTankBubbleBox.g = c - 0x40;
            } else {
                gTankBubbleBox.r = gTankBubbleBox.g = c;
            }
            for (m = 0; m < 4; m++) {
                gTankBubbleBox.x = gTankBubbleX[i + k * 3] + m * 0x82;
                if (gTankBubbleBox.y > gTankSprite.y + 8 &&
                    gTankBubbleBox.y < gTankSprite.y + 0x90) {
                    SMOOTH_POLY((i + k * 3) * 256 + m + gTankPassCount, -gTankBubbleY[i + k * 3]);
                    GsSortBoxFill(&gTankBubbleBox, &gOt3[gActiveBuffer],
                                  (u16)(((i + 1) * (k + 1)) % 2));
                }
            }
            gTankBubbleBox.x = sp48;
            if (gTankBubbleBox.y < gTankSprite.y) {
                gTankBubbleX[i + k * 3] = gTankSprite.x + (s16)(r1 + 0x10);
                gTankBubbleY[i + k * 3] = gTankSprite.y + gTankSprite.h;
            }
        }
    }
    gTankSprite.x = sp28;
    gTankBaseSprite.x = sp30;
    gTankCreatureSprites[0].x = sp38;
    gTankCreatureSprites[0].y = sp40;
    gTankBubbleBox.x = sp48;
}
