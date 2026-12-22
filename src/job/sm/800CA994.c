#include "sm.h"

/* Functions in the US exe that are not named yet. */
void Text_DrawGlyph(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035610(void *arg0, void *arg1, s32 arg2);

void Shop_DrawNumber(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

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

extern UnkDAE0 D_8010DAE0;
extern UnkDAE0 D_8010D328;
extern u8 D_80084588;
extern u8 D_8010D322;
extern u8 D_8010D323;
extern u8 gShopGearKind;
/* An item name has ITEM_LEN glyphs of ITEM_W pixels. JP stops at the first
 * 0 glyph. */
#ifdef VERSION_JP
#define ITEM_LEN 8
#define ITEM_W 12
#else
#define ITEM_LEN 12
#define ITEM_W 8
#endif
extern s16 gJunkWeaponNames[][ITEM_LEN];
extern s16 gJunkReflectorNames[][ITEM_LEN];
extern s16 gJunkWeaponStats[][6];
extern s16 gJunkReflectorStats[][6];
extern s16 D_800972FC;
extern u8 gOt3[][20];

/* US 0x800CA994 */
void JunkShop_DrawGearOffer(void) {
    s16 i;
    s16 j;
    s32 off;
    s32 t;

    D_8010DAE0.unk0 = 0x40000000;
    D_8010DAE0.unkD = 0x32;
    D_8010DAE0.unkC = 0;
    D_8010DAE0.unkE = 0x96;
    off = ((D_80084588 >> 2) != 0) << 6;
    for (i = 0; i < 2; i++) {
        D_8010DAE0.unk8 = i * 32 + 0x68;
        t = (16 - D_8010D322) * (D_8010D322 - 16);
        D_8010DAE0.unk6 = i * 0x6C - 0x4C;
        D_8010DAE0.unkA = 0x68 - i * 0x58;
        D_8010DAE0.unk4 = t - (s16)(i * 16 - 0x6C) - (s16)(off + 0xA0);
        if (i != 0) {
            switch (gShopGearKind) {
            case 0:
                for (j = 0; j < ITEM_LEN; j++) {
#ifdef VERSION_JP
                    if (gJunkWeaponNames[D_8010D323][j] == 0) {
                        break;
                    }
#endif
                    Text_DrawGlyph(gJunkWeaponNames[D_8010D323][j],
                                  (s16)(D_8010DAE0.unk4 + (s16)(j * ITEM_W + 0xA0)), 0x98,
                                  0x20001);
                }
                Shop_DrawNumber(gJunkWeaponStats[D_8010D323][0],
                              (s16)(D_8010DAE0.unk4 + 0x120), 0x98, 0x80);
                break;
            case 1:
                for (j = 0; j < ITEM_LEN; j++) {
#ifdef VERSION_JP
                    if (gJunkReflectorNames[D_8010D323][j] == 0) {
                        break;
                    }
#endif
                    Text_DrawGlyph(gJunkReflectorNames[D_8010D323][j],
                                  (s16)(D_8010DAE0.unk4 + (s16)(j * ITEM_W + 0xA0)), 0x98,
                                  0x20001);
                }
                Shop_DrawNumber(gJunkReflectorStats[D_8010D323][0],
                              (s16)(D_8010DAE0.unk4 + 0x120), 0x98, 0x80);
                break;
            }
        } else {
            D_8010D328.unk4 = D_8010DAE0.unk4;
            func_80035610(&D_8010D328, gOt3[D_800972FC], 1);
        }
        func_80035360(&D_8010DAE0, gOt3[D_800972FC], 1);
    }
}
