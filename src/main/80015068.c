#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

void func_80026F50(s32 arg0);
void func_80027130(void);
void func_800189FC(s32 arg0, s32 arg1);
void func_80023880(s32 arg0, s32 arg1);
void func_80026EC0(s32 arg0, s32 arg1);
extern SPair D_8008A780;

/* US 0x80015068 */
void func_80015068(void) {
    if (D_8008A780.unk2 != 0) {
        func_80026F50(5);
        func_80027130();
        D_8008A780.unk2 = 0;
    }
    func_800189FC(0, 0);
    func_80023880(0x7F, 0x7F);
    func_80026EC0(0x3C, 0x3C);
    *(s32 *)&D_8008A780 = 0x10002;
}
