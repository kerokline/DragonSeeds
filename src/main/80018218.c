#include "common.h"

typedef struct {
    s32 slot;
    s32 w[7];
    s32 a;
    s32 b;
    s32 c;
} CardName;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 state;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 pad[6];
} CardSlot;

typedef struct {
    u8 data[600];
} CardDir;

s32 func_8004C9AC(s32 mode, s32 *cmd, s32 *result);
void func_8004B86C(s32 chan);
s32 func_8004CAC8(s32 chan, s32 *name, s32 mode);
void func_8004C518(s32 chan, s32 *name, s32 a, s32 b, s32 c);
void func_8004BAA8(s32 chan);
void func_8004C2F8(s32 chan, s32 *name, s32 a, s32 b, s32 c);
s32 func_8004CE8C(s32 chan);
s32 func_8004CCD0(s32 chan, s32 *name);
void func_8004C738(s32 chan, char *pat, CardDir *dir, s32 *count, s32 start, s32 max);
void func_8004A140(char *fmt, ...);
extern s32 D_80093700;
extern s32 D_800937BC;
extern CardSlot gCardPort[];
extern CardDir gCardDir[];

/* US 0x80018218 */
s32 func_80018218(CardName name) {
    s32 slot;
    s32 ret;
    s32 chan;
    s32 r;

    slot = name.slot;
    ret = 0;
    chan = slot << 4;
    switch (func_8004C9AC(1, &D_80093700, &D_800937BC)) {
    case 0:
        break;
    case -1:
        switch (gCardPort[slot].state) {
        case 1:
        case 2:
        case 4:
        case 5:
        case 8:
            gCardPort[slot].unk28 = 1;
        case 3:
        case 6:
        case 7:
            func_8004B86C(chan);
            gCardPort[slot].state <<= 4;
            break;
        case 0x10:
            r = func_8004CAC8(chan, &name.w, 1);
            gCardPort[slot].unk24 = r;
            if (r != 0) {
                gCardPort[slot].state = 0;
                break;
            }
            gCardPort[slot].state = 0x20;
        case 0x20:
            func_8004C518(chan, &name.w, name.a, name.b, name.c);
            gCardPort[slot].state = 0x21;
            break;
        case 0x21:
            if (gCardPort[slot].unkC != 0) {
                gCardPort[slot].state = 0;
            } else {
                func_8004BAA8(chan);
                gCardPort[slot].state = 0;
            }
            break;
        case 0x30:
            func_8004C2F8(chan, &name.w, name.a, name.b, name.c);
            gCardPort[slot].state = 0x31;
            break;
        case 0x31:
            gCardPort[slot].state = 0;
            break;
        case 0x40:
            if ((gCardPort[slot].unk10 = func_8004CE8C(chan)) == 0) {
                gCardPort[slot].unk28 = 1;
                gCardPort[slot].state = 0x41;
            } else {
                gCardPort[slot].state = 0;
            }
            break;
        case 0x41:
            func_8004BAA8(chan);
            gCardPort[slot].state = 0;
            break;
        case 0x50:
            func_8004BAA8(chan);
            gCardPort[slot].state = 0;
            break;
        case 0x70:
            r = func_8004CCD0(chan, &name.w);
            gCardPort[slot].unk24 = r;
            if (r == 0) {
                gCardPort[slot].unk28 = 1;
                gCardPort[slot].state = 0x71;
            } else {
                /* REFACTOR(weight): a second store of the same value. It keeps
                   this block out of the cross-jump of jump2, and reorg
                   deletes it. The source statement is not known. */
                gCardPort[slot].unk24 = r;
                gCardPort[slot].state = 0;
            }
            break;
        case 0x71:
            func_8004BAA8(chan);
            gCardPort[slot].state = 0;
            break;
        case 0x80:
            gCardPort[slot].unk28 = 1;
            gCardPort[slot].state = 0x81;
            break;
        case 0x81:
            func_8004BAA8(chan);
            gCardPort[slot].state = 0;
            break;
        case 0:
        default:
            func_8004B86C(chan);
            gCardPort[slot].state = 0;
            break;
        }
        break;
    case 1:
        ret = 1;
        switch (D_80093700) {
        case 1:
            gCardPort[slot].unk0 = D_800937BC;
            switch (D_800937BC) {
            case 0:
                gCardPort[slot].unk20 = 1;
                gCardPort[slot].unk28 = 0;
                break;
            case 3:
                gCardPort[slot].unk2C = 1;
                func_8004BAA8(chan);
                return ret;
            default:
                gCardPort[slot].unk18 = 0;
                gCardPort[slot].unk28 = 0;
                gCardPort[slot].unk20 = 1;
                break;
            }
            break;
        case 2:
            gCardPort[slot].unk20 = 1;
            gCardPort[slot].unk4 = D_800937BC;
            if (D_800937BC == 0 || D_800937BC == 3) {
                gCardPort[slot].unk18 = 0;
                func_8004C738(chan, "*", &gCardDir[slot], &gCardPort[slot].unk18, 0, 15);
                gCardPort[slot].unk28 = 0;
                func_8004A140("CARD DATA RESET\n");
            } else {
                func_8004A140("OUT\n");
                gCardPort[slot].unk28 = 0;
            }
            break;
        case 3:
        case 5:
            gCardPort[slot].unk8 = D_800937BC;
            break;
        case 4:
        case 6:
            gCardPort[slot].unkC = D_800937BC;
            break;
        }
        break;
    }
    return ret;
}
