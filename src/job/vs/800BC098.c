#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x24];
    s32 unk2C;
    s32 unk30;
    u8 pad34[0xC];
} Struct_800EE5B8;

s32 func_80049D70(void);

extern s32 D_800EDB78;
extern s32 D_800EF888;
extern s32 D_800EE5B0;
extern s32 D_800EDB68[][2];
extern Struct_800EE5B8 D_800EE5B8[];
extern s32 D_800EDB38[];

/* US 0x800BC098 */
void func_800BC098(void) {
    s32 t;

    if (D_800EDB68[D_800EF888][D_800EDB78] == 4 && D_800EE5B8[D_800EF888].unk4 > 0) {
        t = D_800EDB38[D_800EE5B0];
        D_800EDB38[D_800EE5B0] = -1;
        if (D_800EE5B8[D_800EE5B0].unk2C > 0) {
            t = t * ((((func_80049D70() & 0xFF) * 11) >> 8) - D_800EE5B8[D_800EE5B0].unk30 + 0x5F) / 100;
            D_800EDB38[D_800EF888] = t;
        }
    }
}
