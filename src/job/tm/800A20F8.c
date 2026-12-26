#include "tm.h"

/* JP (JP disc) has shorter names, so the save block and its records are
   smaller, and the fields after the name are 0x10 bytes lower. The text rows
   have 13 glyphs, 12 pixels wide. */
#ifdef VERSION_JP
#define NAME_CUT 0x10
#define SAVE_SIZE 0xD80
#define PAD_OK 0x20
#define ROW_LEN 13
#define ROW_GLYPH_W 12
#else
#define NAME_CUT 0
#define SAVE_SIZE 0x1000
#define PAD_OK 0x40
#define ROW_LEN 24
#define ROW_GLYPH_W 8
#endif
#define REC_SIZE (0x82 - NAME_CUT)
#define REC_OFS (0x320 - NAME_CUT)

void Gfx_InitView(void);
void Model_LoadDragon(s32 arg0, s32 arg1, s32 arg2);
void Model_LoadGearFiles(void);
void Model_UnpackGear(s32, s32, s32);
void Model_InitCoords(void);
void Model_LinkObjects(s32, s32, s32);
void Model_SetAnim(s32 i, s32 j);
void Model_Draw(s32 i, s32 hold);
s32 rsin(s32);
void Mem_Clear(void *, s32);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_FadeBgm(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);
void SsSeqReplay(s16 arg0);
void Menu_DrawFrame(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void Sprite_Set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void GsSortSprite(void *arg0, void *arg1, s32 arg2);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7,
                        s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

/* US 0x800A20F8 (JOB/TM.X) */
void Trade_Exchange(void) {
    DragonRec tmp;
    s32 j;
    s32 k;
    u8 *r;
    u8 *p;
    SVECTOR *q;
    GsCOORDINATE2 *d;
    s32 t;
    s32 i;

    if (gTmStep.s.unk2 != 0) {
        Gfx_InitView();
        for (i = 0; i < 2; i++) {
            p = (u8 *)gSave + (gTradeOffers[i].slot * REC_SIZE + i * SAVE_SIZE);
            Model_LoadDragon(i, p[REC_OFS + 0x1], gModelForms[p[REC_OFS + 0x29 - NAME_CUT]][p[REC_OFS + 0x28 - NAME_CUT]]);
            Model_LoadGearFiles();
            j = p[REC_OFS + 0x6F - NAME_CUT];
            if ((u32)j >= 100) {
                j = 0;
            }
            /* REFACTOR(weight): raises the refs of k so it gets s0. */
            do {
                k = p[REC_OFS + 0x75 - NAME_CUT];
                if ((u32)k >= 0x4E) {
                    k = 0;
                }
            } while (0);
            Model_UnpackGear(i, j, k);
            Model_InitCoords();
            Model_LinkObjects(i, p[REC_OFS + 0x6F - NAME_CUT] >= 100, p[REC_OFS + 0x75 - NAME_CUT] >= 0x4E);
            Model_SetAnim(i, 0);
        }
        gModelRots[0].vx = -0x20;
        gModelRots[0].vy = 0x850;
        gModelRots[0].vz = 0x800;
        gModelCoords[0].coord.t[0] = -0x400;
        gModelCoords[0].coord.t[1] = 0x240;
        gModelCoords[0].coord.t[2] = 0x2800;
        q = &gModelRots[1];
        q->vx = -0x20;
        q->vy = 0x850;
        q->vz = 0x800;
        d = &gModelCoords[1];
        d->coord.t[0] = 0x400;
        d->coord.t[1] = 0x240;
        d->coord.t[2] = 0x2800;
        for (i = 0; i < 2; i++) {
            t = gTradeOffers[i].slot;
            r = (u8 *)gSave + (t * REC_SIZE + i * SAVE_SIZE);
            if (r[REC_OFS + 0x1] == 8 || r[REC_OFS + 0x1] == 0x12) {
                /* REFACTOR(weight): second half of the k weight. */
                do {
                    k = gModelForms[r[REC_OFS + 0x29 - NAME_CUT]][r[REC_OFS + 0x28 - NAME_CUT]];
                    if (k != 0) {
                        if (k < 3) {
                            goto hit;
                        }
                        if (k < 11) {
                            if (k >= 9) {
                            hit:
                                gModelCoords[i].coord.t[1] = 0x340;
                            }
                        }
                    }
                } while (0);
            }
        }
        gTmSubStep.unk4 = 0;
        gTmStep.s.unk2 = 0;
    }
    switch (gTmSubStep.unk4) {
    case 0:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gTmSubStep.unk4++;
    case 1:
        if (gFade.unk6 == 0) {
            gTmSubStep.unk4++;
        }
        Model_Draw(0, 0);
        break;
    case 2:
        gTradeWork[0].unk0 = 0xC00;
        gTradeWork[0].unk4 = 0;
        gTradeWork[0].unk8 = 0;
        gTradeWork[0].unkC = 0;
        gTmSubStep.unk4++;
    case 3:
        if (gTradeWork[0].unk8 < 0x11) {
            gTradeWork[0].unk8++;
        } else if (gTradeWork[0].unk4 < 0x7C1) {
#ifndef VERSION_JP
            if (gPadPaused == 0)
#endif
            {
                gTradeWork[0].unk4 += 0x40;
                gTradeWork[0].unk0 = (gTradeWork[0].unk0 + 0x40) & 0xFFF;
            }
        } else if (gTradeWork[0].unkC < 0x11) {
#ifndef VERSION_JP
            if (gPadPaused == 0)
#endif
            {
                gTradeWork[0].unkC++;
            }
        } else {
            gTmSubStep.unk4++;
        }
        t = (rsin(gTradeWork[0].unk0) << 10) >> 12; gModelCoords[0].coord.t[0] = t;
        Model_Draw(0, 0);
        break;
    case 4:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gTmSubStep.unk4++;
    case 5:
        if (gFade.unk6 == 0) {
            gTmSubStep.unk4++;
        }
        Model_Draw(0, 0);
        break;
    case 6:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
        gTmSubStep.unk4++;
    case 7:
        if (gFade.unk6 == 0) {
            gTmSubStep.unk4++;
        }
        Model_Draw(1, 0);
        break;
    case 8:
        gTradeWork[1].unk0 = 0x400;
        gTradeWork[1].unk4 = 0;
        gTradeWork[1].unk8 = 0;
        gTradeWork[1].unkC = 0;
        gTmSubStep.unk4++;
    case 9:
        if (gTradeWork[1].unk8 < 0x11) {
            gTradeWork[1].unk8++;
        } else if (gTradeWork[1].unk4 < 0x7C1) {
#ifndef VERSION_JP
            if (gPadPaused == 0)
#endif
            {
                gTradeWork[1].unk4 += 0x40;
                gTradeWork[1].unk0 = (gTradeWork[1].unk0 + 0x40) & 0xFFF;
            }
        } else if (gTradeWork[1].unkC < 0x11) {
#ifndef VERSION_JP
            if (gPadPaused == 0)
#endif
            {
                gTradeWork[1].unkC++;
            }
        } else {
            gTmSubStep.unk4++;
        }
        t = (rsin(gTradeWork[1].unk0) << 10) >> 12; gModelCoords[1].coord.t[0] = t;
        Model_Draw(1, 0);
        break;
    case 10:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gTmSubStep.unk4++;
    case 11:
        if (gFade.unk6 == 0) {
            gTmSubStep.unk4++;
        }
        Model_Draw(1, 0);
        break;
    case 12:
        i = gTradeOffers[0].slot;
        j = gTradeOffers[1].slot;
        Mem_Clear(&tmp, REC_SIZE);
        tmp = gSave[0].unk320[i];
        Mem_Clear(&gSave[0].unk320[i], REC_SIZE);
        gSave[0].unk320[i] = gSave[1].unk320[j];
        Mem_Clear(&gSave[1].unk320[j], REC_SIZE);
        gSave[1].unk320[j] = tmp;
        if (gSave[0].unk320[i].rank[0] == 0) {
            gSave[0].unk320[i].rank[0] = 1;
            gSave[0].unk320[i].rank[1] = 0;
            gSave[0].unk320[i].greetBits = 0;
        }
        if (gSave[1].unk320[j].rank[0] == 0) {
            gSave[1].unk320[j].rank[0] = 1;
            gSave[1].unk320[j].rank[1] = 0;
            gSave[1].unk320[j].greetBits = 0;
        }
        gSave[0].unk224 += gTradeOffers[1].money;
        gSave[1].unk224 += gTradeOffers[0].money;
        gSave[0].unk224 -= gTradeOffers[0].money;
        gSave[1].unk224 -= gTradeOffers[1].money;
        if (gSave[0].unk224 > 99999999) {
            gSave[0].unk224 = 99999999;
        }
        if (gSave[1].unk224 > 99999999) {
            gSave[1].unk224 = 99999999;
        }
        gTmSubStep.unk4++;
    case 13:
        Fade_Start(0x10000, 0x20, 0x60000000, 0);
#ifndef VERSION_JP
        /* The return from a pause does not start the music again, because its fade-out cleared bit 1 of
           gSndActive. This starts it, and it does nothing to music that plays. */
        RULE_DO(RULE_TRADE_MUSIC, SsSeqReplay(0););
#endif
        Snd_FadeBgm(0, 0, 0x10E, 0x1E);
        gTmSubStep.unk4++;
    case 14:
        if (gFade.unk6 == 0) {
            gTmSubStep.unk4++;
        }
        break;
    case 15:
        gTradeResultCursor = 0;
        gTmSubStep.unk4++;
    case 16:
        if ((gPadPressed & 0x5000) || (gPad2Pressed & 0x5000)) {
            Snd_PlaySe(0);
            gTradeResultCursor++;
        } else if ((gPadPressed & PAD_OK) || (gPad2Pressed & PAD_OK)) {
            Snd_PlaySe(1);
            gTmSubStep.unk4++;
        }
        gTradeResultCursor &= 1;
        break;
    case 17:
        Fade_Start(0x10001, 0x20, 0x60000000, 0);
        gTmSubStep.unk4++;
    case 18:
        if (gFade.unk6 == 0) {
            gTmSubStep.unk4++;
        }
        break;
    default:
        if (gTradeResultCursor == 0) {
            gTmStep.w = 0x10002;
        } else {
            gTmStep.w = 0x10004;
        }
        break;
    }
    if (gTmSubStep.unk4 >= 12) {
        for (j = 0; j < 2; j++) {
            if (j == gTradeResultCursor) {
                Menu_DrawFrame(1, gMenuButtons[j + 5].x, gMenuButtons[j + 5].y, gMenuButtons[j + 5].tall);
            } else {
                Menu_DrawFrame(0, gMenuButtons[j + 5].x, gMenuButtons[j + 5].y, gMenuButtons[j + 5].tall);
            }
            Sprite_Set(6, 0, 0x280, 0, 0x50000000, gMenuButtons[j + 5].x, gMenuButtons[j + 5].y,
                          gMenuButtons[j + 5].w, gMenuButtons[j + 5].h, gMenuButtons[j + 5].u,
                          gMenuButtons[j + 5].v, 0x3B0, 0x1E0);
            if (j == gTradeResultCursor) {
                gSprites[6].b = 0xA0;
                gSprites[6].g = 0xA0;
                gSprites[6].r = 0xA0;
            } else {
                gSprites[6].b = 0x30;
                gSprites[6].g = 0x30;
                gSprites[6].r = 0x30;
            }
            GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
            Sprite_Set(6, 0, 0x280, 0, 0, gMenuButtons[j + 5].x, gMenuButtons[j + 5].y,
                          gMenuButtons[j + 5].w, gMenuButtons[j + 5].h, gMenuButtons[j + 5].u,
                          gMenuButtons[j + 5].v, 0x3B0, 0x1E0);
            gSprites[6].b = 0x40;
            gSprites[6].g = 0x40;
            gSprites[6].r = 0x40;
            GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
        }
#ifndef VERSION_JP
        if (gPadPaused == 0)
#endif
        {
            gMenuFrameTimer++;
        }
        if (gMenuFrameTimer >= 14) {
            gMenuFrameTimer = 0;
        }
        Menu_DrawFrame(1, 0x20, 0x28, 0);
        Sprite_Set(6, 0, 0x340, 0, 0x50000000, 0x20, 0x28, 0x50, 0x18, 0x50, 0x30, 0x3A0, 0x1E0);
        GsSortSprite(&gSprites[6], &gOt2[gActiveBuffer], 0);
        Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
        for (k = 0; k < 3; k++) {
            for (j = 0; j < ROW_LEN; j++) {
                Text_DrawGlyph(gTradeDoneText[k][j], j * ROW_GLYPH_W + 0x78, k * 16 + 0x18, 3);
            }
        }
        Sprite_Set(9, 1, 0x2C0, 0, 0x1000000, 0x20, 8, 0x100, 0xC0, 0, 0, 0x2C0, 0x1F6);
        GsSortSprite(&gSprites[9], &gOt3[gActiveBuffer], 1);
    }
}
