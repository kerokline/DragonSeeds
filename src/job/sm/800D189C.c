#include "sm.h"

/* A PsyQ POLY_FT4 (libgpu.h layout). */
typedef struct {
    /* 0x00 */ u32 tag;
    /* 0x04 */ u8 r0;
    /* 0x05 */ u8 g0;
    /* 0x06 */ u8 b0;
    /* 0x07 */ u8 code;
    /* 0x08 */ s16 x0;
    /* 0x0A */ s16 y0;
    /* 0x0C */ u8 u0;
    /* 0x0D */ u8 v0;
    /* 0x0E */ u16 clut;
    /* 0x10 */ s16 x1;
    /* 0x12 */ s16 y1;
    /* 0x14 */ u8 u1;
    /* 0x15 */ u8 v1;
    /* 0x16 */ u16 tpage;
    /* 0x18 */ s16 x2;
    /* 0x1A */ s16 y2;
    /* 0x1C */ u8 u2;
    /* 0x1D */ u8 v2;
    /* 0x1E */ u16 pad1;
    /* 0x20 */ s16 x3;
    /* 0x22 */ s16 y3;
    /* 0x24 */ u8 u3;
    /* 0x25 */ u8 v3;
    /* 0x26 */ u16 pad2;
} POLY_FT4;

/* Functions in the US exe that are not named yet. */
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
void AddPrim(s32 arg0, void *arg1, void *arg2);
void SetSemiTrans(void *arg0, s32 arg1);
void SetShadeTex(void *arg0, s32 arg1);
void SetPolyFT4(void *arg0);
void SetPolyG4(void *arg0);
void Shop_DrawFace(Unk24 a, Unk24 b);
void Nursery_TakeDragon(void);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

extern u8 D_8009FB9C[];
extern u8 gShopSlideStep;
extern u8 gShopMenuCursor;
extern u8 gDlgLineDone;
extern u8 D_8010877C[];
extern void *D_80109648[];
extern u8 D_80109764[];
extern s32 gDlgTextDone;
extern s32 gDlgTextHasMore;
extern POLY_FT4 D_8010D3E8;
extern u8 D_8010D410;
extern u8 D_8010D411;
extern s32 gLabRoom;
extern s32 gReceptionStep;
extern s32 gNurseryStep;
extern POLY_G4 D_8010DAB8;
extern void *gDlgText;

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
        AddPrim((s32)gOt0[D_800972FC].org + 0x10, &D_80092158[D_800972FC],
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
            File_Load(D_8009FB9C, (void *)0x80160000);
        }
    }
    GsSortFastSprite(&gSprites[7], &gOt0[D_800972FC], 1);
    if (D_8010D411 != 0) {
        SetPolyG4(&D_8010DAB8);
        SetSemiTrans(&D_8010DAB8, 1);
        SetShadeTex(&D_8010DAB8, 1);
        D_8010DAB8.x0 = -0xA0;
        D_8010DAB8.y0 = 0x34;
        D_8010DAB8.x1 = 0xA0;
        D_8010DAB8.y1 = 0x34;
        D_8010DAB8.x2 = -0xA0;
        D_8010DAB8.y2 = 0x78;
        D_8010DAB8.x3 = 0xA0;
        D_8010DAB8.y3 = 0x78;
        D_8010DAB8.r0 = 0;
        D_8010DAB8.g0 = 0x32;
        D_8010DAB8.b0 = 0x96;
        D_8010DAB8.r1 = 0;
        D_8010DAB8.g1 = 0x32;
        D_8010DAB8.b1 = 0x96;
        D_8010DAB8.r2 = 0;
        D_8010DAB8.g2 = 0;
        D_8010DAB8.b2 = 0;
        D_8010DAB8.r3 = 0;
        D_8010DAB8.g3 = 0;
        D_8010DAB8.b3 = 0;
        GsSortPoly(&D_8010DAB8, &gOt1[D_800972FC], 1);
    }
    GsSortPoly(&D_8010D3E8, &gOt1[D_800972FC], 1);
    D_8010D411 = 1;
}
