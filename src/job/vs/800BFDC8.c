#include "common.h"

typedef struct {
    u8 pad0[0x38];
    s32 unk38;
    s32 unk3C;
} Struct_800EE5B8;

void Snd_PlaySe(s32 arg0);

extern s32 gSeRequest[];
extern Struct_800EE5B8 D_800EE5B8[];
extern s16 D_800C9108[];

/* US 0x800BFDC8 */
void Battle_PlaySeRequests(void) {
    s32 i;

    if (gSeRequest[0] != -1 && gSeRequest[1] != -1 &&
        gSeRequest[0] - 0x1C == gSeRequest[1] - 0x30) {
        if (gSeRequest[0] < 0x2D ||
            (D_800EE5B8[0].unk38 == D_800EE5B8[1].unk38 &&
             D_800C9108[D_800EE5B8[0].unk3C] == D_800C9108[D_800EE5B8[1].unk3C])) {
            gSeRequest[1] = -1;
        }
    }
    for (i = 0; i < 2; i++) {
        if (gSeRequest[i] != -1) {
            Snd_PlaySe(gSeRequest[i]);
        }
    }
}
