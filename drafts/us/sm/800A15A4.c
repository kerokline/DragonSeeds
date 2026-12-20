// 2 differences, first: case 0 li a0,7 below lui s4 (sched1 order; base needs the weight block for cse, which also pins its place)
/* near miss 800A15A4: 12 differences; first: regalloc (local-alloc v0/v1 swap in case 1 and case 7; lw 8(s2) uses p not base via cse). Needs rodata split [0x1F0, .rodata, 800A15A4]. */
#include "common.h"

typedef struct {
    u32 pmode;
    s16 px, py;
    u16 pw, ph;
    u32 *pixel;
    s16 cx, cy;
    u16 cw, ch;
    u32 *clut;
} GsIMAGE;

typedef struct {
    /* 0x000 */ u8 unk0[0x238];
    /* 0x238 */ u8 unk238;
} Unk84350;

typedef struct {
    s16 x, y, w, h;
} Rect8;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Unk8D830;

void func_80018BBC(s32 mask);
void func_800187F4(s32 arg0);
void func_8001A7B8(s16 arg0);
void func_800168F4(char *name, u8 *dst);
void func_8001ACC4(s32 i);
u8 func_80016AE0(u8 *src, u8 *dst, s32 arg2);
void func_8001AC08(u32 *tim, s32 x, s32 y, s32 cx, s32 cy);
void func_80046C6C(s32 arg0);
void func_80037CF0(u32 *tim, GsIMAGE *image);
void Wager_PickOpponents(void);

extern s32 D_8010D1F8[8];
extern Unk84350 gSave;
extern s32 D_8008A778;
extern char D_8009D8D4[];
extern char D_8009D8E0[];
extern char D_8009D8EC[];
extern char D_8009D8F8[];
extern s32 D_800E48C4;
extern Rect8 D_800E4DB0[];
extern Unk8D830 D_8008D830[];

/* US 0x800A15A4 */
void func_800A15A4(s32 arg0) {
    GsIMAGE image;
    s32 i;
    s32 j;
    s32 next;
    u8 *base;
    s32 *p;
    Rect8 *r;
    Unk8D830 *out;
    Unk84350 *q;

    for (j = 1; j < 8; j++) {
        D_8010D1F8[j] = 0;
    }
    func_80018BBC(4);
    switch (arg0) {
    case 2:
        gSave.unk238 &= ~1;
        Wager_PickOpponents();
        next = 0x1000C;
        break;
    case 5:
        D_8008A778 = 0x1000D;
        gSave.unk238 &= ~1;
        return;
    case 4:
        gSave.unk238 &= ~1;
        func_800187F4(6);
        func_8001A7B8(0);
        next = 0x1000E;
        break;
    case 1:
        gSave.unk238 &= ~1;
        func_800187F4(4);
        func_8001A7B8(0);
        do {
            func_800168F4(D_8009D8D4, (u8 *)0x80160000);
        } while (0);
        next = 0x10009;
        break;
    case 6:
        D_8008A778 = 0x1000F;
        gSave.unk238 &= ~1;
        return;
    case 3:
        func_800187F4(5);
        func_8001A7B8(0);
        func_800168F4(D_8009D8E0, (u8 *)0x80160000);
        next = 0x1000A;
        break;
    case 0:
        do {
            base = (u8 *)0x80160000;
        } while (0);
        gSave.unk238 &= ~1;
        func_800187F4(7);
        i = 0;
        func_8001A7B8(i);
        func_800168F4(D_8009D8EC, base);
        func_8001ACC4(D_800E48C4);
        func_80016AE0((u8 *)(((s32 *)base)[2] + (s32)base), (u8 *)0x80120000, i);
        func_8001AC08((u32 *)0x80120000, 0x280, i, 0x2C0, 0x1F1);
        func_80046C6C(i);
        r = D_800E4DB0;
        p = (s32 *)base;
        out = D_8008D830;
    loop:
        {
            func_80016AE0((u8 *)(p[3] + (s32)base), (u8 *)0x80120000, 0);
            func_8001AC08((u32 *)0x80120000, r->x, r->y, r->w, r->h);
            func_80046C6C(0);
            func_80037CF0((u32 *)0x80120004, &image);
            out->unk0 = image.pmode;
            out->unk2 = r->x;
            out->unk4 = r->y;
            out->unk6 = r->w;
            out->unk8 = r->h;
            p++;
            i++;
            r++;
            out++;
        }
        if (i < 3) goto loop;
        next = 0x10002;
        break;
    case 7:
        gSave.unk238 &= ~1;
        func_800187F4(3);
        func_8001A7B8(0);
        do {
            func_800168F4(D_8009D8F8, (u8 *)0x80160000);
        } while (0);
        next = 0x1000B;
        break;
    default:
        next = 0x10002;
        break;
    }
    D_8008A778 = next;
}
