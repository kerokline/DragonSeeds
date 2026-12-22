#include "sm.h"

/* A PsyQ POLY_G4 (libgpu.h layout). */
typedef struct {
    /* 0x00 */ u32 tag;
    /* 0x04 */ u8 r0;
    /* 0x05 */ u8 g0;
    /* 0x06 */ u8 b0;
    /* 0x07 */ u8 code;
    /* 0x08 */ s16 x0;
    /* 0x0A */ s16 y0;
    /* 0x0C */ u8 r1;
    /* 0x0D */ u8 g1;
    /* 0x0E */ u8 b1;
    /* 0x0F */ u8 pad1;
    /* 0x10 */ s16 x1;
    /* 0x12 */ s16 y1;
    /* 0x14 */ u8 r2;
    /* 0x15 */ u8 g2;
    /* 0x16 */ u8 b2;
    /* 0x17 */ u8 pad2;
    /* 0x18 */ s16 x2;
    /* 0x1A */ s16 y2;
    /* 0x1C */ u8 r3;
    /* 0x1D */ u8 g3;
    /* 0x1E */ u8 b3;
    /* 0x1F */ u8 pad3;
    /* 0x20 */ s16 x3;
    /* 0x22 */ s16 y3;
} POLY_G4;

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
void func_80035440(void *arg0, void *arg1, s32 arg2);
void func_80035E30(Unk24 *arg0, void *arg1, s32 arg2);
u16 func_80049940(s32 arg0, s32 arg1);
void func_80049960(s32 arg0, void *arg1, void *arg2);
void func_800499C0(void *arg0, s32 arg1);
void func_800499F0(void *arg0, s32 arg1);
void func_80049A20(void *arg0);
void func_80049A40(void *arg0);
void Shop_DrawFace(Unk24 a, Unk24 b);
void Nursery_TakeDragon(void);
void Dlg_DrawNextIcon(void);
s16 Shop_SlideDistance(s32 arg0, s32 arg1);

typedef struct {
#ifdef VERSION_JP
    /* The field names are the US offsets. JP has shorter name fields. */
    /* 0x000 */ u8 unk0[0x311];
    /* 0x311 */ u8 unk321;
    /* 0x312 */ u8 unk322[0x16];
    /* 0x328 */ u8 unk348;
    /* 0x329 */ u8 unk349;
    /* 0x32A */ u8 unk34A[0x78C];
#else
    /* 0x000 */ u8 unk0[0x321];
    /* 0x321 */ u8 unk321;
    /* 0x322 */ u8 unk322[0x26];
    /* 0x348 */ u8 unk348;
    /* 0x349 */ u8 unk349;
    /* 0x34A */ u8 unk34A[0x89C];
#endif
    /* 0xBE6 */ s16 unkBE6;
    /* 0xBE8 */ u8 unkBE8[0x5C];
    /* 0xC44 */ u16 unkC44;
} Unk84350;

typedef struct {
    /* 0x00 */ u8 unk0[0x18];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
} Unk91DF8;

typedef struct {
    /* 0x0 */ u8 unk0[3];
    /* 0x3 */ u8 unk3;
    /* 0x4 */ s32 unk4;
} Unk92158;

typedef struct {
    /* 0x0 */ u8 unk0[4];
    /* 0x4 */ s32 unk4;
    /* 0x8 */ u8 unk8[0xC];
} Unk5AC58;

extern Unk5AC58 gOt0[];
extern u8 gOt1[][20];
extern Unk84350 gSave;
extern s16 gFade[];
extern s32 gPadPressed;
extern Unk91DF8 gModelCoords;
/* The same address as gModelCoords.unk1C. The game writes it through its own
 * symbol (a lui of its own), so it is declared apart. */
extern s32 D_80091E14;
extern s16 gModelRots[3];
extern Unk92158 D_80092158[];
extern Unk24 gSprites[];
extern Unk24 D_8009226C;
extern s16 D_800972FC;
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
     * the call to func_80049960, as in retail. */
    Unk91DF8 *rec;

    if (gNurseryStep < 0 && gFade[3] == 0) {
        gNurseryStep &= 0x7FFFFFFF;
        if (gSave.unkBE6 < 4) {
            switch ((gSave.unkC44 >> 11) & 1) {
            case 0:
                gSave.unkC44 |= 0x800;
                gDlgText = D_8010877C;
                break;
            case 1:
                gDlgText = D_80109648[Rng_Range(4)];
                break;
            }
        } else {
            gDlgText = D_80109764;
            if (!((gSave.unkC44 >> 11) & 1)) {
                gSave.unkC44 |= 0x800;
            }
        }
        gDlgLineDone = 0;
        Nursery_TakeDragon();
        Model_UnpackGear(0, 0, 0);
        Model_InitCoords();
        Model_LinkObjects(0, 1, 1);
        Model_SetAnim(0, 0);
        rec = &gModelCoords;
        gModelRots[0] = -0x20;
        gModelRots[1] = 0x850;
        gModelRots[2] = 0x800;
        rec->unk18 = -0xF0;
        rec->unk1C = 0x1A0;
        rec->unk20 = 0x1500;
        if (gSave.unk348 == 1) {
            if (gSave.unk321 == 8) {
                rec->unk1C = 0x300;
            }
        } else if (gSave.unk348 == 2) {
            if (gSave.unk321 == 3) {
                rec->unk1C = 0x300;
            }
        } else if (gSave.unk348 == 3) {
            if (gSave.unk321 == 3) {
                rec->unk1C = 0x300;
            }
        } else if (gSave.unk348 == 4) {
            if (gSave.unk349 == 0) {
                if (gSave.unk321 == 3) {
                    rec->unk1C = 0x300;
                }
            } else if (gSave.unk349 == 1) {
                if (gSave.unk321 == 1 || gSave.unk321 == 5 ||
                    gSave.unk321 == 8) {
                    D_80091E14 = 0x300;
                }
            } else if (gSave.unk349 == 2) {
                if (gSave.unk321 == 8) {
                    rec->unk1C = 0x300;
                }
            }
        } else if (gSave.unk348 == 5) {
            if (gSave.unk349 < 2) {
                if (gSave.unk321 == 1 || gSave.unk321 == 5 ||
                    gSave.unk321 == 8) {
                    D_80091E14 = 0x300;
                }
            } else if (gSave.unk349 == 2) {
                if (gSave.unk321 == 8) {
                    rec->unk1C = 0x300;
                }
            }
        }
        D_80092158[0].unk3 = 1;
        D_80092158[0].unk4 = 0xE1000000;
        D_80092158[1].unk3 = 1;
        D_80092158[1].unk4 = 0xE1000000;
        func_80049960(gOt0[D_800972FC].unk4 + 0x10, &D_80092158[D_800972FC],
                      rec);
        func_80049A20(&D_8010D3E8);
        func_800499C0(&D_8010D3E8, 0);
        func_800499F0(&D_8010D3E8, 1);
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
        D_8010D3E8.clut = func_80049940(0x380, 0x1E4);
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
    if (gFade[3] == 0) {
        if (gFade[0] == 0) {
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
            gSprites[9].unk4 = v;
            gSprites[8].unk4 = v;
            gSprites[7].unk4 = v;
            gShopMenuCursor = 2;
            gLabRoom = 0x80000001;
            gReceptionStep = 0x80000002;
            File_Load(D_8009FB9C, (void *)0x80160000);
        }
    }
    func_80035E30(&D_8009226C, gOt0[D_800972FC].unk0, 1);
    if (D_8010D411 != 0) {
        func_80049A40(&D_8010DAB8);
        func_800499C0(&D_8010DAB8, 1);
        func_800499F0(&D_8010DAB8, 1);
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
        func_80035440(&D_8010DAB8, gOt1[D_800972FC], 1);
    }
    func_80035440(&D_8010D3E8, gOt1[D_800972FC], 1);
    D_8010D411 = 1;
}
