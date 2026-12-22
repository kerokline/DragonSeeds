#include "sm.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);
void GsSortBoxFill(void *arg0, void *arg1, s32 arg2);

void Shop_DrawNumber(s32 arg0, s32 arg1, s32 arg2, u8 arg3);
void func_800D6FCC(Unk24 *arg0, s32 arg1, s16 arg2, u8 arg3, u8 arg4, s16 arg5,
                   s16 arg6);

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

extern s32 D_80084574;
extern Unk24 gSprites[];
extern UnkDAE0 D_8010DAE0;
extern s16 D_800972FC;
extern u8 gOt2[][20];
extern u8 gOt3[][20];

/* US 0x800C4070 */
void Shop_DrawMoney(void) {
    s32 n = D_80084574;

    if (n > 999999) {
        Shop_DrawNumber(999999, 0x11C, 0x18, 0x80);
    } else {
        Shop_DrawNumber(n, 0x11C, 0x18, 0x80);
    }
    func_800D6FCC(&gSprites[6], 0, 0x1C, 0xF8, 0xA0, 0x380, 0x1E4);
    gSprites[6].unk4 = 0x84;
    gSprites[6].unk6 = -0x60;
    gSprites[6].unk8 = 8;
    gSprites[6].unkA = 0x10;
    GsSortFastSprite(&gSprites[6], gOt2[D_800972FC], 1);
    func_800D6FCC(&gSprites[6], 0, 0x1B, 0x40, 0x70, 0x380, 0x1E9);
    gSprites[6].unk8 = 0x40;
    gSprites[6].unkA = 0x10;
    gSprites[6].unk4 = 0x50;
    gSprites[6].unk6 = -0x60;
    GsSortFastSprite(&gSprites[6], gOt3[D_800972FC], 1);
    D_8010DAE0.unkD = 0x32;
    D_8010DAE0.unkC = 0;
    D_8010DAE0.unkE = 0x96;
    D_8010DAE0.unk4 = 0x52;
    D_8010DAE0.unk6 = -0x5E;
    D_8010DAE0.unk8 = 0x3C;
    D_8010DAE0.unkA = 0xC;
    GsSortBoxFill(&D_8010DAE0, gOt3[D_800972FC], 1);
}
