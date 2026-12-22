#include "sm.h"
#include "800D6FCC.h"

/* Functions in the US exe that are not named yet. */
void GsSortFastSprite(Unk24 *arg0, void *arg1, s32 arg2);

extern s16 D_800972FC;
extern u8 gOt3[][20];

/* US 0x800D70C4 */
void Shop_DrawButtonHelp(s16 arg0) {
    Unk24 sp;

    func_800D6FCC(&sp, 0, 0x1C, 0xB8, 0xA0, 0x380, 0x1E4);
    sp.unk8 = 0x38;
    sp.unkA = arg0 * 16;
    sp.unk4 = -0x90;
    sp.unk6 = 2;
    GsSortFastSprite(&sp, gOt3[D_800972FC], 0);
}
