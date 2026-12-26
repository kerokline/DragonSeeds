#include "sm.h"

/* Functions in the US exe. */
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

void Shop_DrawNumber(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

/* JP draws the rows 8 pixels to the right, uses other sign glyphs and
 * other columns, and draws the name of gShopTypeNames as wide glyphs. */
#ifdef VERSION_JP
#define ROW_X 0x10
#define COLS_1 34
#define SIGN_PLUS 0x5AB
#define SIGN_MINUS 0x5AC
#define DIFF_X0 0x98
#define DIFF_X1 0x90
#define DIFF_X2 0x98
#define INT_X 0x90
#define FRAC_X 0xA0
#define LAST_X 0x110
#else
#define ROW_X 8
#define COLS_1 35
#define SIGN_PLUS 0x4D7
#define SIGN_MINUS 0x4DA
#define DIFF_X0 0xA0
#define DIFF_X1 0x98
#define DIFF_X2 0xA0
#define INT_X 0x98
#define FRAC_X 0xA8
#define LAST_X 0x108
#endif

extern u8 gShopGearKind;

/* US 0x800C490C */
void Shop_DrawGearStats(s32 arg0) {
    s32 id;
    s16 i;
    s16 j;
    float base;
    float cur;

    i = 0;
    /* REFACTOR(count): the copy of arg0 moves its register copy after
     * i = 0, as in retail. */
    id = arg0;
    WIDE_ANCHOR(WIDE_LEFT);
    switch (gShopGearKind & 1) {
    case 0:
        for (; i < 3; i++) {
            for (j = 0; j < 34; j++) {
                Text_DrawGlyph(gShopWeaponLabels[i][j], j * 8 + ROW_X, i * 16 + 0xB0, 0x30000);
            }
        }
        Shop_DrawNumber(gShopWeaponStats[(u8)id].power, 0x60, 0xB0, 0x80);
        if (gSave[0].unk320[0].kind == 0) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xB0, 0x30000);
            Shop_DrawNumber(gShopWeaponStats[(u8)id].power, DIFF_X0, 0xB0, 0x80);
        } else if (gShopWeaponStats[(u8)id].power >= gShopWeaponStats[gSave[0].unk320[0].gear[0].unk0].power) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xB0, 0x30000);
            Shop_DrawNumber(gShopWeaponStats[(u8)id].power - gShopWeaponStats[gSave[0].unk320[0].gear[0].unk0].power,
                          DIFF_X0, 0xB0, 0x80);
        } else {
            Text_DrawGlyph(SIGN_MINUS, 0x80, 0xB0, 0x30000);
            Shop_DrawNumber(gShopWeaponStats[gSave[0].unk320[0].gear[0].unk0].power - gShopWeaponStats[(u8)id].power,
                          DIFF_X0, 0xB0, 0x80);
        }
#ifdef VERSION_JP
        for (i = 0; i < gShopWeaponStats[(u8)id].type / 3 + 1; i++) {
            Text_DrawGlyph(gShopTypeNames[gShopWeaponStats[(u8)id].type][i], i * 16 + 0x100, 0xB0, 0x30000);
        }
#else
        for (i = 0; gShopTypeNames[gShopWeaponStats[(u8)id].type][i] != 0 && i < 7; i++) {
            Text_DrawGlyph(gShopTypeNames[gShopWeaponStats[(u8)id].type][i], i * 8 + 0xF8, 0xB0, 0x30000);
        }
#endif
        Text_DrawGlyph(0x2F - (gShopWeaponStats[(u8)id].luck - 1) / 2, 0x68, 0xC0, 0x30000);
        if (gSave[0].unk320[0].kind == 0 || gSave[0].unk320[0].gear[0].unk0 == 100) {
            Text_DrawGlyph(0x5AC, 0x80, 0xC0, 0x30000);
        } else {
            Text_DrawGlyph(0x2F - (gShopWeaponStats[gSave[0].unk320[0].gear[0].unk0].luck - 1) / 2, 0x7C, 0xC0, 0x30000);
        }
        Shop_DrawNumber(gShopWeaponStats[(u8)id].weight, 0x50, 0xD0, 0x80);
        Shop_DrawNumber((s16)(gShopWeaponStats[(u8)id].weightFrac / 10), 0x60, 0xD0, 0x80);
        base = gShopWeaponStats[gSave[0].unk320[0].gear[0].unk0].weight + gShopWeaponStats[gSave[0].unk320[0].gear[0].unk0].weightFrac * 0.01;
        if (gShopWeaponStats[(u8)id].weight >= 0) {
            cur = gShopWeaponStats[(u8)id].weight + gShopWeaponStats[(u8)id].weightFrac * 0.01;
        } else {
            cur = gShopWeaponStats[(u8)id].weight;
        }
        if (gSave[0].unk320[0].kind == 0) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xD0, 0x30000);
            Shop_DrawNumber((s16)cur, INT_X, 0xD0, 0x80);
            i = cur * 10.0f;
            while (i >= 10) {
                i -= 10;
            }
            Shop_DrawNumber(i, FRAC_X, 0xD0, 0x80);
        } else if (cur >= base) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xD0, 0x30000);
            Shop_DrawNumber((s16)(cur - base), INT_X, 0xD0, 0x80);
            i = (s32)(cur * 10.0f) - (s32)(base * 10.0f);
            while (i >= 10) {
                i -= 10;
            }
            Shop_DrawNumber(i, FRAC_X, 0xD0, 0x80);
        } else {
            Text_DrawGlyph(SIGN_MINUS, 0x80, 0xD0, 0x30000);
            Shop_DrawNumber((s16)(base - cur), INT_X, 0xD0, 0x80);
            i = (s32)(base * 10.0f) - (s32)(cur * 10.0f);
            while (i >= 10) {
                i -= 10;
            }
            Shop_DrawNumber(i, FRAC_X, 0xD0, 0x80);
        }
        Shop_DrawNumber(gShopWeaponStats[(u8)id].price / 4, LAST_X, 0xD0, 0x80);
        break;
    case 1:
        for (; i < 3; i++) {
            for (j = 0; j < COLS_1; j++) {
                Text_DrawGlyph(gShopReflectorLabels[i][j], j * 8 + ROW_X, i * 16 + 0xB0, 0x30000);
            }
        }
        Shop_DrawNumber(gShopReflectorStats[(u8)id].charges, 0x60, 0xB0, 0x80);
        if (gSave[0].unk320[0].kind == 0) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xB0, 0x30000);
            Shop_DrawNumber(gShopReflectorStats[(u8)id].charges, DIFF_X1, 0xB0, 0x80);
        } else if (gShopReflectorStats[(u8)id].charges >= gShopReflectorStats[gSave[0].unk320[0].gear[1].unk0].charges) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xB0, 0x30000);
            Shop_DrawNumber(gShopReflectorStats[(u8)id].charges - gShopReflectorStats[gSave[0].unk320[0].gear[1].unk0].charges,
                          DIFF_X1, 0xB0, 0x80);
        } else {
            Text_DrawGlyph(SIGN_MINUS, 0x80, 0xB0, 0x30000);
            Shop_DrawNumber(gShopReflectorStats[gSave[0].unk320[0].gear[1].unk0].charges - gShopReflectorStats[(u8)id].charges,
                          DIFF_X1, 0xB0, 0x80);
        }
        Shop_DrawNumber(gShopReflectorStats[(u8)id].rate, 0x60, 0xC0, 0x80);
        if (gSave[0].unk320[0].kind == 0) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xC0, 0x30000);
            Shop_DrawNumber(gShopReflectorStats[(u8)id].rate, DIFF_X2, 0xC0, 0x80);
        } else if (gShopReflectorStats[(u8)id].rate >= gShopReflectorStats[gSave[0].unk320[0].gear[1].unk0].rate) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xC0, 0x30000);
            Shop_DrawNumber(gShopReflectorStats[(u8)id].rate - gShopReflectorStats[gSave[0].unk320[0].gear[1].unk0].rate,
                          DIFF_X2, 0xC0, 0x80);
        } else {
            Text_DrawGlyph(SIGN_MINUS, 0x80, 0xC0, 0x30000);
            Shop_DrawNumber(gShopReflectorStats[gSave[0].unk320[0].gear[1].unk0].rate - gShopReflectorStats[(u8)id].rate,
                          DIFF_X2, 0xC0, 0x80);
        }
        Shop_DrawNumber(gShopReflectorStats[(u8)id].weight, 0x50, 0xD0, 0x80);
        Shop_DrawNumber((s16)(gShopReflectorStats[(u8)id].weightFrac / 10), 0x60, 0xD0, 0x80);
        base = gShopReflectorStats[gSave[0].unk320[0].gear[1].unk0].weight + gShopReflectorStats[gSave[0].unk320[0].gear[1].unk0].weightFrac * 0.01;
        if (gShopReflectorStats[(u8)id].weight >= 0) {
            cur = gShopReflectorStats[(u8)id].weight + gShopReflectorStats[(u8)id].weightFrac * 0.01;
        } else {
            cur = gShopReflectorStats[(u8)id].weight;
        }
        if (gSave[0].unk320[0].kind == 0) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xD0, 0x30000);
            Shop_DrawNumber((s16)cur, INT_X, 0xD0, 0x80);
            i = cur * 10.0f;
            while (i >= 10) {
                i -= 10;
            }
            Shop_DrawNumber(i, FRAC_X, 0xD0, 0x80);
        } else if (cur >= base) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xD0, 0x30000);
            Shop_DrawNumber((s16)(cur - base), INT_X, 0xD0, 0x80);
            i = (s32)(cur * 10.0f) - (s32)(base * 10.0f);
            while (i >= 10) {
                i -= 10;
            }
            Shop_DrawNumber(i, FRAC_X, 0xD0, 0x80);
        } else {
            Text_DrawGlyph(SIGN_MINUS, 0x80, 0xD0, 0x30000);
            Shop_DrawNumber((s16)(base - cur), INT_X, 0xD0, 0x80);
            i = (s32)(base * 10.0f) - (s32)(cur * 10.0f);
            while (i >= 10) {
                i -= 10;
            }
            Shop_DrawNumber(i, FRAC_X, 0xD0, 0x80);
        }
        Shop_DrawNumber(gShopReflectorStats[(u8)id].price / 4, LAST_X, 0xD0, 0x80);
        break;
    }
    WIDE_ANCHOR(WIDE_CENTER);
}
