#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);

void Shop_DrawNumber(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

/* JP draws the rows 8 pixels to the right, uses other sign glyphs and
 * other columns, and draws the name of D_800F6DF4 as wide glyphs. */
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

typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x310];
#else
    /* 0x000 */ u8 unk0[0x320];
#endif
    /* 0x320 */ u8 unk320;
#ifdef VERSION_JP
    /* 0x321 */ u8 unk321[0x5E];
#else
    /* 0x321 */ u8 unk321[0x6E];
#endif
    /* 0x38F */ u8 unk38F;
    /* 0x390 */ u8 unk390[5];
    /* 0x395 */ u8 unk395;
} Unk84350;

extern u8 gShopGearKind;
extern Unk84350 gSave;
extern s16 gShopWeaponStats[][6];
extern s16 gShopReflectorStats[][6];
#ifdef VERSION_JP
extern s16 D_800F6DF4[][2];
#else
extern s16 D_800F6DF4[][7];
#endif
extern s16 D_800F8780[][34];
extern s16 D_800F884C[][COLS_1];
extern u8 D_800846DF;
extern u8 D_800846E5;
extern u8 D_80084670;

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
    switch (gShopGearKind & 1) {
    case 0:
        for (; i < 3; i++) {
            for (j = 0; j < 34; j++) {
                Text_DrawGlyph(D_800F8780[i][j], j * 8 + ROW_X, i * 16 + 0xB0, 0x30000);
            }
        }
        Shop_DrawNumber(gShopWeaponStats[(u8)id][1], 0x60, 0xB0, 0x80);
        if (gSave.unk320 == 0) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xB0, 0x30000);
            Shop_DrawNumber(gShopWeaponStats[(u8)id][1], DIFF_X0, 0xB0, 0x80);
        } else if (gShopWeaponStats[(u8)id][1] >= gShopWeaponStats[gSave.unk38F][1]) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xB0, 0x30000);
            Shop_DrawNumber(gShopWeaponStats[(u8)id][1] - gShopWeaponStats[gSave.unk38F][1],
                          DIFF_X0, 0xB0, 0x80);
        } else {
            Text_DrawGlyph(SIGN_MINUS, 0x80, 0xB0, 0x30000);
            Shop_DrawNumber(gShopWeaponStats[gSave.unk38F][1] - gShopWeaponStats[(u8)id][1],
                          DIFF_X0, 0xB0, 0x80);
        }
#ifdef VERSION_JP
        for (i = 0; i < gShopWeaponStats[(u8)id][5] / 3 + 1; i++) {
            Text_DrawGlyph(D_800F6DF4[gShopWeaponStats[(u8)id][5]][i], i * 16 + 0x100, 0xB0, 0x30000);
        }
#else
        for (i = 0; D_800F6DF4[gShopWeaponStats[(u8)id][5]][i] != 0 && i < 7; i++) {
            Text_DrawGlyph(D_800F6DF4[gShopWeaponStats[(u8)id][5]][i], i * 8 + 0xF8, 0xB0, 0x30000);
        }
#endif
        Text_DrawGlyph(0x2F - (gShopWeaponStats[(u8)id][2] - 1) / 2, 0x68, 0xC0, 0x30000);
        if (gSave.unk320 == 0 || gSave.unk38F == 100) {
            Text_DrawGlyph(0x5AC, 0x80, 0xC0, 0x30000);
        } else {
            Text_DrawGlyph(0x2F - (gShopWeaponStats[gSave.unk38F][2] - 1) / 2, 0x7C, 0xC0, 0x30000);
        }
        Shop_DrawNumber(gShopWeaponStats[(u8)id][3], 0x50, 0xD0, 0x80);
        Shop_DrawNumber((s16)(gShopWeaponStats[(u8)id][4] / 10), 0x60, 0xD0, 0x80);
        base = gShopWeaponStats[D_800846DF][3] + gShopWeaponStats[D_800846DF][4] * 0.01;
        if (gShopWeaponStats[(u8)id][3] >= 0) {
            cur = gShopWeaponStats[(u8)id][3] + gShopWeaponStats[(u8)id][4] * 0.01;
        } else {
            cur = gShopWeaponStats[(u8)id][3];
        }
        if (D_80084670 == 0) {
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
        Shop_DrawNumber(gShopWeaponStats[(u8)id][0] / 4, LAST_X, 0xD0, 0x80);
        break;
    case 1:
        for (; i < 3; i++) {
            for (j = 0; j < COLS_1; j++) {
                Text_DrawGlyph(D_800F884C[i][j], j * 8 + ROW_X, i * 16 + 0xB0, 0x30000);
            }
        }
        Shop_DrawNumber(gShopReflectorStats[(u8)id][2], 0x60, 0xB0, 0x80);
        if (gSave.unk320 == 0) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xB0, 0x30000);
            Shop_DrawNumber(gShopReflectorStats[(u8)id][2], DIFF_X1, 0xB0, 0x80);
        } else if (gShopReflectorStats[(u8)id][2] >= gShopReflectorStats[gSave.unk395][2]) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xB0, 0x30000);
            Shop_DrawNumber(gShopReflectorStats[(u8)id][2] - gShopReflectorStats[gSave.unk395][2],
                          DIFF_X1, 0xB0, 0x80);
        } else {
            Text_DrawGlyph(SIGN_MINUS, 0x80, 0xB0, 0x30000);
            Shop_DrawNumber(gShopReflectorStats[gSave.unk395][2] - gShopReflectorStats[(u8)id][2],
                          DIFF_X1, 0xB0, 0x80);
        }
        Shop_DrawNumber(gShopReflectorStats[(u8)id][1], 0x60, 0xC0, 0x80);
        if (gSave.unk320 == 0) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xC0, 0x30000);
            Shop_DrawNumber(gShopReflectorStats[(u8)id][1], DIFF_X2, 0xC0, 0x80);
        } else if (gShopReflectorStats[(u8)id][1] >= gShopReflectorStats[gSave.unk395][1]) {
            Text_DrawGlyph(SIGN_PLUS, 0x80, 0xC0, 0x30000);
            Shop_DrawNumber(gShopReflectorStats[(u8)id][1] - gShopReflectorStats[gSave.unk395][1],
                          DIFF_X2, 0xC0, 0x80);
        } else {
            Text_DrawGlyph(SIGN_MINUS, 0x80, 0xC0, 0x30000);
            Shop_DrawNumber(gShopReflectorStats[gSave.unk395][1] - gShopReflectorStats[(u8)id][1],
                          DIFF_X2, 0xC0, 0x80);
        }
        Shop_DrawNumber(gShopReflectorStats[(u8)id][3], 0x50, 0xD0, 0x80);
        Shop_DrawNumber((s16)(gShopReflectorStats[(u8)id][4] / 10), 0x60, 0xD0, 0x80);
        base = gShopReflectorStats[D_800846E5][3] + gShopReflectorStats[D_800846E5][4] * 0.01;
        if (gShopReflectorStats[(u8)id][3] >= 0) {
            cur = gShopReflectorStats[(u8)id][3] + gShopReflectorStats[(u8)id][4] * 0.01;
        } else {
            cur = gShopReflectorStats[(u8)id][3];
        }
        if (D_80084670 == 0) {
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
        Shop_DrawNumber(gShopReflectorStats[(u8)id][0] / 4, LAST_X, 0xD0, 0x80);
        break;
    }
}
