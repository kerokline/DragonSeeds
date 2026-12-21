#include "sm.h"

void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);
void Text_DrawGlyph(s32 arg0, s16 arg1, s16 arg2, s32 arg3);
void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5,
                        s16 arg6, s16 arg7, s32 arg8);
void func_800C3EE0(s32 arg0, s32 arg1, s32 arg2, u8 arg3);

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

extern s16 D_800972FC;
extern u8 D_8008A7D8[][20];
extern UnkDAE0 D_8010DAE0;
extern Unk24 D_8010D328;
extern u8 D_8010D322;
extern u8 D_800FCEA4;
extern s16 D_800FCEA8[][10];
extern s16 gJunkItemPrices[];
extern s32 gJunkDayItems[];
extern s16 D_8010D380;

/* US 0x800CAC94 */
void JunkShop_DrawItems(void) {
    s16 i = 0;
    s16 dir[2] = {-1, 1};
    s16 j;
    s16 k;
    s32 t;
    s32 v;
    s32 c;

    D_8010DAE0.unk8 = 0x68;
    for (; i < 2; i++) {
        D_8010D328.unk4 = D_8010DAE0.unk4 =
            i * 0x98 + dir[i] * (D_8010D322 - 14) * (D_8010D322 - 14) - 0x80;
        if (D_800FCEA4 - 1 == i || D_800FCEA4 == 3) {
            switch (D_800FCEA4) {
                case 1:
                    t = (2 - i) << 6;
                    D_8010D328.unk14 = D_8010D328.unk15 = D_8010D328.unk16 = t;
                    break;
                case 2:
                    t = (i + 1) << 6;
                    D_8010D328.unk14 = D_8010D328.unk15 = D_8010D328.unk16 = t;
                    break;
                case 3:
                    t = (2 - ((1 - i) * D_8010D380 + i * (1 - D_8010D380))) << 6;
                    D_8010D328.unk14 = D_8010D328.unk15 = D_8010D328.unk16 = t;
                    break;
            }
            D_8010D328.unkF = i * 0x68;
            D_8010D328.unk12 = i + 0x1F9;
            func_80035610(&D_8010D328, D_8008A7D8[D_800972FC], 1);
        }
        switch (D_800FCEA4) {
            case 1:
                c = (2 - i) << 6;
                break;
            case 2:
                c = i * 64 + 0x40;
                break;
            case 3:
                c = ((1 - i) * (2 - D_8010D380) + i * (D_8010D380 + 1)) << 6;
                break;
            default:
                c = 0x40;
                break;
        }
        Text_SetGlyphStyle(0, c, c, c, 0, 0, 0x1000, 0x1000, 0);
        for (j = 0; j < 2; j++) {
            if (j != 0) {
                D_8010DAE0.unk4 -= 8;
                for (k = 0; k < 10; k++) {
                    Text_DrawGlyph(D_800FCEA8[gJunkDayItems[i]][k],
                                   D_8010DAE0.unk4 + (s16)(k * 8 + 0xA0), 0x98, 0x20001);
                }
                switch (D_800FCEA4) {
                    case 1:
                        c = (2 - i) << 6;
                        break;
                    case 2:
                        c = i * 64 + 0x40;
                        break;
                    case 3:
                        c = ((1 - i) * (2 - D_8010D380) + i * (D_8010D380 + 1)) << 6;
                        break;
                }
                func_800C3EE0(gJunkItemPrices[gJunkDayItems[i]],
                              (s16)(D_8010DAE0.unk4 + 0x110), 0x98, c);
                D_8010DAE0.unk8 = 0x78;
            } else {
                D_8010DAE0.unk8 = 0x68;
            }
            D_8010DAE0.unk6 = j * 0x6C - 0x4C;
            D_8010DAE0.unkA = 0x68 - j * 0x58;
            D_8010DAE0.unkC = 0;
            switch (D_800FCEA4) {
                case 1:
                    v = i;
                    v = 1 - v;
                    D_8010DAE0.unkD = v * 0x32;
                    D_8010DAE0.unkE = v * 0x96;
                    break;
                case 2:
                    v = i;
                    D_8010DAE0.unkD = v * 0x32;
                    D_8010DAE0.unkE = v * 0x96;
                    break;
                case 3:
                    v = (1 - i) * (1 - D_8010D380) + i * D_8010D380;
                    D_8010DAE0.unkD = v * 0x32;
                    D_8010DAE0.unkE = v * 0x96;
                    break;
                default:
                    D_8010DAE0.unkE = 0;
                    D_8010DAE0.unkD = 0;
                    break;
            }
            func_80035360(&D_8010DAE0, D_8008A7D8[D_800972FC], 1);
        }
    }
}
