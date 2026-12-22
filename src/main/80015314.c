#include "common.h"

s32 File_ReadSync(s32 arg0);
void File_Load(u8 *arg0, s32 arg1);
extern u8 D_80010118[];
extern s32 D_80010140;
extern s32 D_8008A748;

/* US 0x80015314 */
s32 Load_Vs(void) {
    s32 ok = 0;

    if (D_8008A748 != 0) {
        if (File_ReadSync(1) != 0) {
            return ok;
        }
        File_Load(D_80010118, D_80010140);
        D_8008A748 = 0;
    }
    if (File_ReadSync(1) == 0) {
        ok = 1;
    }
    return ok;
}
