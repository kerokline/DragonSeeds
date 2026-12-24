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
        if (gSave[0].unk320[17].unk24[0] < 4) {
            switch ((gSave[0].unkC44 >> 11) & 1) {
            case 0:
                gSave[0].unkC44 |= 0x800;
                gDlgText = D_8010877C;
                break;
            case 1:
                gDlgText = D_80109648[Rng_Range(4)];
                break;
            }
        } else {
            gDlgText = D_80109764;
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
        if (gSave[0].unk320[0].unk28[0] == 1) {
            if (gSave[0].unk320[0].unk1 == 8) {
                rec->coord.t[1] = 0x300;
            }
        } else if (gSave[0].unk320[0].unk28[0] == 2) {
            if (gSave[0].unk320[0].unk1 == 3) {
                rec->coord.t[1] = 0x300;
            }
        } else if (gSave[0].unk320[0].unk28[0] == 3) {
            if (gSave[0].unk320[0].unk1 == 3) {
                rec->coord.t[1] = 0x300;
            }
        } else if (gSave[0].unk320[0].unk28[0] == 4) {
            if (gSave[0].unk320[0].unk28[1] == 0) {
                if (gSave[0].unk320[0].unk1 == 3) {
                    rec->coord.t[1] = 0x300;
                }
            } else if (gSave[0].unk320[0].unk28[1] == 1) {
                if (gSave[0].unk320[0].unk1 == 1 || gSave[0].unk320[0].unk1 == 5 ||
                    gSave[0].unk320[0].unk1 == 8) {
                    gModelCoords[0].coord.t[1] = 0x300;
                }
            } else if (gSave[0].unk320[0].unk28[1] == 2) {
                if (gSave[0].unk320[0].unk1 == 8) {
                    rec->coord.t[1] = 0x300;
                }
            }
        } else if (gSave[0].unk320[0].unk28[0] == 5) {
            if (gSave[0].unk320[0].unk28[1] < 2) {
                if (gSave[0].unk320[0].unk1 == 1 || gSave[0].unk320[0].unk1 == 5 ||
                    gSave[0].unk320[0].unk1 == 8) {
                    gModelCoords[0].coord.t[1] = 0x300;
                }
            } else if (gSave[0].unk320[0].unk28[1] == 2) {
                if (gSave[0].unk320[0].unk1 == 8) {
                    rec->coord.t[1] = 0x300;
                }
            }
        }
        D_80092158[0].len = 1;
        D_80092158[0].code = 0xE1000000;
        D_80092158[1].len = 1;
        D_80092158[1].code = 0xE1000000;
        AddPrim(gOt0[gActiveBuffer].org + 4, &D_80092158[gActiveBuffer],
                      rec);
        SetPolyFT4(&D_8010D3E8);
        SetSemiTrans(&D_8010D3E8, 0);
        SetShadeTex(&D_8010D3E8, 1);
        D_8010D3E8.r0 = 0x80;
        D_8010D3E8.g0 = 0x80;
        D_8010D3E8.b0 = 0x80;
        D_8010D3E8.u0 = 0;
        D_8010D3E8.v0 = 0;
        D_8010D3E8.u1 = 0;
        D_8010D3E8.v1 = 0;
        D_8010D3E8.u2 = 0;
        D_8010D3E8.v2 = 0;
        D_8010D3E8.u3 = 0;
        D_8010D3E8.v3 = 0;
        D_8010D3E8.tpage = 7;
        D_8010D3E8.clut = GetClut(0x380, 0x1E4);
        D_8010D3E8.x0 = 0xA0;
        D_8010D3E8.y0 = 0x78;
        D_8010D3E8.x1 = 0xA0;
        D_8010D3E8.y1 = 0x78;
        D_8010D3E8.x2 = 0xA0;
        D_8010D3E8.y2 = 0x78;
        D_8010D3E8.x3 = 0xA0;
        D_8010D3E8.y3 = 0x78;
        D_8010D410 = 0;
        D_8010D411 = 0;
    }
    Model_Draw(0, 0);
    if (gFade.unk6 == 0) {
        if (gFade.unk0 == 0) {
            if (D_8010D410 == 0) {
                if (gDlgTextHasMore != 0) {
                    Dlg_DrawNextIcon();
                }
                Shop_DrawFace(gSprites[8], gSprites[9]);
                if ((gPadPressed & SM_PAD_CLOSE) && gDlgTextDone != 0 && D_8010D410 == 0) {
                    Fade_Start(0x10001, 0x30, 0x60000000, 0);
                    D_8010D410 = 1;
                }
            }
        } else if (D_8010D410 != 0) {
            gShopSlideStep = 0;
            v = Shop_SlideDistance(0, 0);
            gSprites[9].x = v;
            gSprites[8].x = v;
            gSprites[7].x = v;
            gShopMenuCursor = 2;
            gLabRoom = 0x80000001;
            gReceptionStep = 0x80000002;
            File_Load(D_8009FB9C, PS1_ADDR(0x80160000));
        }
    }
    GsSortFastSprite(&gSprites[7], &gOt0[gActiveBuffer], 1);
    if (D_8010D411 != 0) {
        SetPolyG4(&gShopDlgWindow);
        SetSemiTrans(&gShopDlgWindow, 1);
        SetShadeTex(&gShopDlgWindow, 1);
        gShopDlgWindow.x0 = -0xA0;
        gShopDlgWindow.y0 = 0x34;
        gShopDlgWindow.x1 = 0xA0;
        gShopDlgWindow.y1 = 0x34;
        gShopDlgWindow.x2 = -0xA0;
        gShopDlgWindow.y2 = 0x78;
        gShopDlgWindow.x3 = 0xA0;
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
    GsSortPoly(&D_8010D3E8, &gOt1[gActiveBuffer], 1);
    D_8010D411 = 1;
}
