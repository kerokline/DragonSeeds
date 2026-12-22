#include "sm.h"

/* JP names have 8 glyphs, 12 pixels apart (US 12, 8 apart), and JP stops at
 * the first zero glyph. */
#ifdef VERSION_JP
#define WS_NAME 8
#define WS_STEP 12
#define WS_STOP(glyph) if ((glyph) == 0) { break; }
#else
#define WS_NAME 12
#define WS_STEP 8
#define WS_STOP(glyph)
#endif

void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);
void Text_DrawGlyph(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5,
                   s32 arg6, s32 arg7, s32 arg8);
void Shop_DrawNumber(s32 arg0, s32 arg1, s32 arg2, u8 arg3);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);
s16 Shop_SlidePos(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
} UnkDAE0;

extern u8 gWeaponShopSale;
extern u8 gShopGearKind;
extern u8 D_8010D322;
extern u8 D_8010D34C;
extern s16 D_800972FC;
extern u8 gOt2[][20];
extern u8 gOt3[][20];
extern UnkDAE0 D_8010DAE0;
extern s16 D_8010DAFC;
extern Unk24 D_8010DAF8;
extern Unk24 D_8010D328;
extern s16 D_8010D2C8[];
extern s16 D_8010D2D0[];
extern u8 D_800F8750[][8];
extern u8 D_800F8768[][8];
extern u8 D_800F8920[];
extern s16 gShopWeaponNames[][WS_NAME];
extern s16 gShopReflectorNames[][WS_NAME];
extern s16 gShopWeaponStats[][6];
extern s16 gShopReflectorStats[][6];

/* US 0x800C4228, JP 0x800C1B20 */
void WeaponShop_DrawStock(s32 arg0) {
    Unk24 p;
    float scale;
    UnkDAE0 *r;
    s16 i;
    s16 j;
    s32 name;
    s32 price;

    scale = 1.0f;
    if (gWeaponShopSale != 0) {
        scale = 0.8f;
    }
    D_8010DAE0.unkD = 0x32;
    D_8010DAE0.unkC = 0;
    D_8010DAE0.unkE = 0x96;
    D_8010DAE0.unk4 = Shop_SlidePos(arg0, 0, D_8010D322, -0x90);
    func_800D6FCC(&p, 0, 0x1C, 0, 0, 0x380, 0x1E4);
    p.unkE = 0x90;
    p.unk8 = 0x48;
    p.unkA = 0x10;
    p.unk6 = -0x60;
    D_8010DAFC = p.unk4 = D_8010DAE0.unk4 + 0x28;
    p.unkF = (gShopGearKind & 1) * 32 + 0x60;
    GsSortFastSprite(&p, gOt2[D_800972FC], 1);
    p.unkE = -0x10 - (D_8010D34C & 1) * 16;
    if (D_8010D34C == 0) {
        p.unkF = 0x40;
    } else {
        p.unkF = 0x50;
    }
    p.unk8 = 0x10;
    p.unkA = 0x10;
    p.unk4 = D_8010DAE0.unk4 + 0x68;
    GsSortFastSprite(&p, gOt2[D_800972FC], 1);
    func_800D6FCC(&D_8010DAF8, 0, 0x1E, 0xB0, 0x38, 0x390, 0x1E5);
    D_8010DAF8.unk8 = 0x50;
    D_8010DAF8.unkA = 0x10;
    D_8010DAF8.unk6 = -0x60;
    GsSortFastSprite(&D_8010DAF8, gOt2[D_800972FC], 1);
    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    switch (gShopGearKind & 1) {
        case 0:
            for (i = 0; i < D_8010D2C8[D_8010D34C] + 2; i++) {
                for (j = 0; j < WS_NAME; j++) {
                    WS_STOP(gShopWeaponNames[(D_800F8750[D_8010D34C][i] + D_800F8920[D_8010D34C]) * 2][j])
                    Text_DrawGlyph(gShopWeaponNames[name = (D_800F8750[D_8010D34C][i] + D_800F8920[D_8010D34C]) * 2][j],
                                  D_8010DAE0.unk4 + (s16)(j * WS_STEP + 0xA4), i * 16 + 0x28, 0x20001);
                }
                Shop_DrawNumber(gShopWeaponStats[price = (D_800F8750[D_8010D34C][i] + D_800F8920[D_8010D34C]) * 2][0] * scale,
                              (s16)(D_8010DAE0.unk4 + 0x134), (s16)(i * 16 + 0x28), 0x80);
            }
            break;
        case 1:
            for (i = 0; i < D_8010D2D0[D_8010D34C] + 1; i++) {
                for (j = 0; j < WS_NAME; j++) {
                    WS_STOP(gShopReflectorNames[(D_800F8768[D_8010D34C][i] + D_800F8920[D_8010D34C + 3]) * 2][j])
                    Text_DrawGlyph(gShopReflectorNames[name = (D_800F8768[D_8010D34C][i] + D_800F8920[D_8010D34C + 3]) * 2][j],
                                  D_8010DAE0.unk4 + (s16)(j * WS_STEP + 0xA4), i * 16 + 0x28, 0x20001);
                }
                Shop_DrawNumber(gShopReflectorStats[price = (D_800F8768[D_8010D34C][i] + D_800F8920[D_8010D34C + 3]) * 2][0] * scale,
                              (s16)(D_8010DAE0.unk4 + 0x134), (s16)(i * 16 + 0x28), 0x80);
            }
            break;
    }
    r = &D_8010DAE0;
    r->unk6 = -0x58;
    r->unk8 = 0xA0;
    r->unkA = 0x88;
    GsSortBoxFill(r, gOt3[D_800972FC], 0);
    D_8010D328.unk4 = r->unk4 = Shop_SlidePos(arg0, 1, D_8010D322, 0x28);
    GsSortFastSprite(&D_8010D328, gOt2[D_800972FC], 1);
    r->unk6 = -0x48;
    r->unkA = 0x68;
    r->unk8 = 0x68;
    GsSortBoxFill(r, gOt3[D_800972FC], 0);
}
