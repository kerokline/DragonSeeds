#include "common.h"
#include "exe.h"

void strcpy(void *arg0, s32 arg1);

/* US 0x80018170 */
void Card_Init(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        gCardPort[i].unk0 = 2;
        gCardPort[i].unk4 = 1;
        gCardPort[i].unk18 = 0;
        gCardPort[i].unk10 = 0;
        for (j = 0; j < 10; j++) {
            gCardPort[i].unk20[j] = 0;
        }
        gCardPort[i].unk1C = 0;
    }
    gCardRequest.unk0 = 0;
    strcpy(gCardRequest.unk4, 0);
    gCardRequest.unk20 = gSave[0].magic;
    gCardRequest.unk24 = 0;
    gCardRequest.unk28 = 0;
}
