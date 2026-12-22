#include "sm.h"

void func_80035610(Unk24 *arg0, void *arg1, s32 arg2);

extern Unk24 gSprites[];
extern s16 D_800972FC;
extern u8 gOt2[][20];

/* US 0x800BCA04 */
void Menu_DrawList(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;
    s32 v;
    s32 last;
    s32 count;

    /* REFACTOR(count): the copies of arg3 and arg1 give them new pseudos, so
     * that global allocation puts them in s4 and s5 ahead of the hoisted
     * table addresses, as in retail. */
    last = arg3;
    count = arg1;

    for (i = 0; i < count; i++) {
        v = 0;
        if (i <= last) {
            v = (last - i) << 9;
            if (v >= 0x1000) {
                v = 0x1000;
            }
        }
        gSprites[3].unk1E = v;
        gSprites[2].unk1E = v;
        gSprites[2].unkE = arg0[0];
        gSprites[2].unkF = arg0[2];
        gSprites[2].unk4 = -0x8C;
        gSprites[2].unk6 = i * 0x18 - 0x54;
        func_80035610(&gSprites[2], gOt2[D_800972FC], 0);
        if (arg2 == i) {
            gSprites[3].unk12 = 0x1E7;
        } else {
            gSprites[3].unk12 = 0x1E6;
        }
        gSprites[3].unk6 = i * 0x18 - 0x54;
        gSprites[3].unk4 = -0x90;
        func_80035610(&gSprites[3], gOt2[D_800972FC], 0);
        arg0 += 4;
    }
}
