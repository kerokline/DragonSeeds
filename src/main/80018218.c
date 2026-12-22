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

s32 MemCardSync(s32 mode, s32 *cmd, s32 *result);
void MemCardExist(s32 chan);
s32 MemCardCreateFile(s32 chan, s32 *name, s32 mode);
void MemCardWriteFile(s32 chan, s32 *name, s32 a, s32 b, s32 c);
void MemCardAccept(s32 chan);
void MemCardReadFile(s32 chan, s32 *name, s32 a, s32 b, s32 c);
s32 MemCardFormat(s32 chan);
s32 MemCardDeleteFile(s32 chan, s32 *name);
void MemCardGetDirentry(s32 chan, char *pat, CardDir *dir, s32 *count, s32 start, s32 max);
void printf(char *fmt, ...);
extern s32 D_80093700;
extern s32 D_800937BC;
extern CardSlot gCardPort[];
extern CardDir gCardDir[];

/* US 0x80018218 */
s32 Card_Update(CardName name) {
    s32 slot;
    s32 ret;
    s32 chan;
    s32 r;

    slot = name.slot;
    ret = 0;
    chan = slot << 4;
    switch (MemCardSync(1, &D_80093700, &D_800937BC)) {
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
            MemCardExist(chan);
            gCardPort[slot].state <<= 4;
            break;
        case 0x10:
            r = MemCardCreateFile(chan, &name.w, 1);
            gCardPort[slot].unk24 = r;
            if (r != 0) {
                gCardPort[slot].state = 0;
                break;
            }
            gCardPort[slot].state = 0x20;
        case 0x20:
            MemCardWriteFile(chan, &name.w, name.a, name.b, name.c);
            gCardPort[slot].state = 0x21;
            break;
        case 0x21:
            if (gCardPort[slot].unkC != 0) {
                gCardPort[slot].state = 0;
            } else {
                MemCardAccept(chan);
                gCardPort[slot].state = 0;
            }
            break;
        case 0x30:
            MemCardReadFile(chan, &name.w, name.a, name.b, name.c);
            gCardPort[slot].state = 0x31;
            break;
        case 0x31:
            gCardPort[slot].state = 0;
            break;
        case 0x40:
            if ((gCardPort[slot].unk10 = MemCardFormat(chan)) == 0) {
                gCardPort[slot].unk28 = 1;
                gCardPort[slot].state = 0x41;
            } else {
                gCardPort[slot].state = 0;
            }
            break;
        case 0x41:
            MemCardAccept(chan);
            gCardPort[slot].state = 0;
            break;
        case 0x50:
            MemCardAccept(chan);
            gCardPort[slot].state = 0;
            break;
        case 0x70:
            r = MemCardDeleteFile(chan, &name.w);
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
            MemCardAccept(chan);
            gCardPort[slot].state = 0;
            break;
        case 0x80:
            gCardPort[slot].unk28 = 1;
            gCardPort[slot].state = 0x81;
            break;
        case 0x81:
            MemCardAccept(chan);
            gCardPort[slot].state = 0;
            break;
        case 0:
        default:
            MemCardExist(chan);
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
                MemCardAccept(chan);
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
                MemCardGetDirentry(chan, "*", &gCardDir[slot], &gCardPort[slot].unk18, 0, 15);
                gCardPort[slot].unk28 = 0;
                printf("CARD DATA RESET\n");
            } else {
                printf("OUT\n");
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
