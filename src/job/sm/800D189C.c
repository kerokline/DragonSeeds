#include "sm.h"

/* Functions in the US exe. */
s32 Rng_Range(s32 arg0);
void Fade_Start(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void File_Load(void *arg0, void *arg1);
void Model_UnpackGear(s32 arg0, s32 arg1, s32 arg2);
void Model_LinkObjects(s32 arg0, s32 arg1, s32 arg2);
void Model_Draw(s32 arg0, s32 arg1);
void Model_InitCoords(void);
void Model_SetAnim(s32 arg0, s32 arg1);
void GsSortPoly(void *arg0, void *arg1, s32 arg2);
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);
u16 GetClut(s32 arg0, s32 arg1);
void AddPrim(void *arg0, void *arg1, void *arg2);
void SetSemiTrans(void *arg0, s32 arg1);
void SetShadeTex(void *arg0, s32 arg1);
void SetPolyFT4(void *arg0);
void SetPolyG4(void *arg0);
void Shop_DrawFace(Unk24 a, Unk24 b);
void Nursery_TakeDragon(void);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

/* US 0x800D189C */
void Nursery_ShowDragon(void) {
    s16 v;
    /* A pointer to gModelCoords. It keeps the address in one register up to
     * the call to AddPrim, as in retail. */
    GsCOORDINATE2 *rec;

    if (gNurseryStep < 0 && gFade.unk6 == 0) {
        gNurseryStep &= 0x7FFFFFFF;
        if (gSave[0].unk320[17].age[0] < 4) {
            switch ((gSave[0].unkC44 >> 11) & 1) {
            case 0:
                gSave[0].unkC44 |= 0x800;
                gDlgText = gNurseryShowFirstText;
                break;
            case 1:
                gDlgText = gNurseryShowTexts[Rng_Range(4)];
                break;
            }
        } else {
            gDlgText = gNurseryShowLateText;
            if (!((gSave[0].unkC44 >> 11) & 1)) {
                gSave[0].unkC44 |= 0x800;
            }
        }
        gDlgLineDone = 0;
        Nursery_TakeDragon();
        Model_UnpackGear(0, 0, 0);
        Model_InitCoords();
        Model_LinkObjects(0, 1, 1);
        Model_SetAnim(0, 0);
        rec = &gModelCoords[0];
        gModelRots[0].vx = -0x20;
        gModelRots[0].vy = 0x850;
        gModelRots[0].vz = 0x800;
        rec->coord.t[0] = -0xF0;
        rec->coord.t[1] = 0x1A0;
        rec->coord.t[2] = 0x1500;
        if (gSave[0].unk320[0].stage[0] == 1) {
            if (gSave[0].unk320[0].species == 8) {
                rec->coord.t[1] = 0x300;
            }
        } else if (gSave[0].unk320[0].stage[0] == 2) {
            if (gSave[0].unk320[0].species == 3) {
                rec->coord.t[1] = 0x300;
            }
        } else if (gSave[0].unk320[0].stage[0] == 3) {
            if (gSave[0].unk320[0].species == 3) {
                rec->coord.t[1] = 0x300;
            }
        } else if (gSave[0].unk320[0].stage[0] == 4) {
            if (gSave[0].unk320[0].stage[1] == 0) {
                if (gSave[0].unk320[0].species == 3) {
                    rec->coord.t[1] = 0x300;
                }
            } else if (gSave[0].unk320[0].stage[1] == 1) {
                if (gSave[0].unk320[0].species == 1 || gSave[0].unk320[0].species == 5 ||
                    gSave[0].unk320[0].species == 8) {
                    gModelCoords[0].coord.t[1] = 0x300;
                }
            } else if (gSave[0].unk320[0].stage[1] == 2) {
                if (gSave[0].unk320[0].species == 8) {
                    rec->coord.t[1] = 0x300;
                }
            }
        } else if (gSave[0].unk320[0].stage[0] == 5) {
            if (gSave[0].unk320[0].stage[1] < 2) {
                if (gSave[0].unk320[0].species == 1 || gSave[0].unk320[0].species == 5 ||
                    gSave[0].unk320[0].species == 8) {
                    gModelCoords[0].coord.t[1] = 0x300;
                }
            } else if (gSave[0].unk320[0].stage[1] == 2) {
                if (gSave[0].unk320[0].species == 8) {
                    rec->coord.t[1] = 0x300;
                }
            }
        }
        gTpagePackets[0].len = 1;
        gTpagePackets[0].code = 0xE1000000;
        gTpagePackets[1].len = 1;
        gTpagePackets[1].code = 0xE1000000;
        AddPrim(gOt0[gActiveBuffer].org + 4, &gTpagePackets[gActiveBuffer],
                      rec);
        SetPolyFT4(&gNurseryShowPoly);
        SetSemiTrans(&gNurseryShowPoly, 0);
        SetShadeTex(&gNurseryShowPoly, 1);
        gNurseryShowPoly.r0 = 0x80;
        gNurseryShowPoly.g0 = 0x80;
        gNurseryShowPoly.b0 = 0x80;
        gNurseryShowPoly.u0 = 0;
        gNurseryShowPoly.v0 = 0;
        gNurseryShowPoly.u1 = 0;
        gNurseryShowPoly.v1 = 0;
        gNurseryShowPoly.u2 = 0;
        gNurseryShowPoly.v2 = 0;
        gNurseryShowPoly.u3 = 0;
        gNurseryShowPoly.v3 = 0;
        gNurseryShowPoly.tpage = 7;
        gNurseryShowPoly.clut = GetClut(0x380, 0x1E4);
        gNurseryShowPoly.x0 = 0xA0;
        gNurseryShowPoly.y0 = 0x78;
        gNurseryShowPoly.x1 = 0xA0;
        gNurseryShowPoly.y1 = 0x78;
        gNurseryShowPoly.x2 = 0xA0;
        gNurseryShowPoly.y2 = 0x78;
        gNurseryShowPoly.x3 = 0xA0;
        gNurseryShowPoly.y3 = 0x78;
        gNurseryShowLeaving = 0;
        gNurseryShowDrawn = 0;
    }
    Model_Draw(0, 0);
    if (gFade.unk6 == 0) {
        if (gFade.unk0 == 0) {
            if (gNurseryShowLeaving == 0) {
                if (gDlgTextHasMore != 0) {
                    Dlg_DrawNextIcon();
                }
                WIDE_ANCHOR(WIDE_RIGHT);
                Shop_DrawFace(gSprites[8], gSprites[9]);
                WIDE_ANCHOR(WIDE_CENTER);
                if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0 && gNurseryShowLeaving == 0) {
                    Fade_Start(0x10001, 0x30, 0x60000000, 0);
                    gNurseryShowLeaving = 1;
                }
            }
        } else if (gNurseryShowLeaving != 0) {
            gShopSlideStep = 0;
            v = Shop_SlideDistance(0, 0);
            gSprites[9].x = v;
            gSprites[8].x = v;
            gSprites[7].x = v;
            gShopMenuCursor = 2;
            gLabRoom = 0x80000001;
            gReceptionStep = 0x80000002;
            File_Load(gNurseryLabPicturesFile, PS1_ADDR(0x80160000));
        }
    }
    WIDE_ANCHOR(WIDE_RIGHT);
    GsSortFastSprite(&gSprites[7], &gOt0[gActiveBuffer], 1);
    WIDE_ANCHOR(WIDE_CENTER);
    if (gNurseryShowDrawn != 0) {
        SetPolyG4(&gShopDlgWindow);
        SetSemiTrans(&gShopDlgWindow, 1);
        SetShadeTex(&gShopDlgWindow, 1);
        gShopDlgWindow.x0 = -0xA0 - WIDE_COLUMNS;
        gShopDlgWindow.y0 = 0x34;
        gShopDlgWindow.x1 = 0xA0 + WIDE_COLUMNS;
        gShopDlgWindow.y1 = 0x34;
        gShopDlgWindow.x2 = -0xA0 - WIDE_COLUMNS;
        gShopDlgWindow.y2 = 0x78;
        gShopDlgWindow.x3 = 0xA0 + WIDE_COLUMNS;
        gShopDlgWindow.y3 = 0x78;
        gShopDlgWindow.r0 = 0;
        gShopDlgWindow.g0 = 0x32;
        gShopDlgWindow.b0 = 0x96;
        gShopDlgWindow.r1 = 0;
        gShopDlgWindow.g1 = 0x32;
        gShopDlgWindow.b1 = 0x96;
        gShopDlgWindow.r2 = 0;
        gShopDlgWindow.g2 = 0;
        gShopDlgWindow.b2 = 0;
        gShopDlgWindow.r3 = 0;
        gShopDlgWindow.g3 = 0;
        gShopDlgWindow.b3 = 0;
        GsSortPoly(&gShopDlgWindow, &gOt1[gActiveBuffer], 1);
    }
    GsSortPoly(&gNurseryShowPoly, &gOt1[gActiveBuffer], 1);
    gNurseryShowDrawn = 1;
}
