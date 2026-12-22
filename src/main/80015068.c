#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} SPair;

void func_80026F50(s32 arg0);
void func_80027130(void);
void Snd_LoadSeBank(s32 arg0, s32 arg1);
void func_80023880(s32 arg0, s32 arg1);
void func_80026EC0(s32 arg0, s32 arg1);
extern SPair gMode;

/* US 0x80015068 */
void Mode_InitSound(void) {
    if (gMode.unk2 != 0) {
        func_80026F50(5);
        func_80027130();
        gMode.unk2 = 0;
    }
    Snd_LoadSeBank(0, 0);
    func_80023880(0x7F, 0x7F);
    func_80026EC0(0x3C, 0x3C);
    *(s32 *)&gMode = 0x10002;
}
