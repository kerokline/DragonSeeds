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

s32 func_8001A624(void);
void func_80018218(Unk8008D800 arg0);
extern Unk48 D_8008D770[2];
extern Unk8008D800 D_8008D800;
extern s32 D_800937B8;

/* US 0x80017F34: a step of a three-state sequence for one port. The early
 * exits are breaks, so they return ret through the shared return. */
s32 func_80017F34(s32 port) {
    s32 ret = 0;

    switch (D_800937B8) {
    case 0:
        if (func_8001A624() != -1) {
            break;
        }
        D_8008D770[port].unk20[0] = 0;
        D_8008D800.unk0 = port;
        D_800937B8++;
        break;
    case 1:
        func_80018218(D_8008D800);
        if (D_8008D770[port].unk20[0] == 0) {
            break;
        }
        D_800937B8++;
        break;
    case 2:
        func_80018218(D_8008D800);
        if (D_8008D770[port].unk0 == 3) {
            break;
        }
        if (D_8008D770[port].unk20[2] != 0) {
            break;
        }
        if (D_8008D770[port].unk0 == 1 && D_8008D770[port].unk18 == 0) {
            ret = 4;
            break;
        }
        if (D_8008D770[port].unk0 == 2) {
            ret = 2;
        } else if (D_8008D770[port].unk4 == 4) {
            ret = 3;
        } else {
            ret = 1;
        }
        break;
    }
    return ret;
}
