#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20[10];
} Unk48;

typedef struct {
    s32 unk0;
    u8 unk4[0x1C];
    void *unk20;
    s32 unk24;
    s32 unk28;
} Unk8008D800;

void func_80049ED0(void *arg0, s32 arg1);
extern Unk48 gCardPort[2];
extern Unk8008D800 gCardRequest;
extern u8 gSave[];

/* US 0x80018170 */
void func_80018170(void) {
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
    func_80049ED0(gCardRequest.unk4, 0);
    gCardRequest.unk20 = gSave;
    gCardRequest.unk24 = 0;
    gCardRequest.unk28 = 0;
}
