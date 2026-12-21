#include "sm.h"

/* TownMap_Enter, US JOB/SM.X 0x800A15A4. TownMap_Run (800A0040.c) calls it
 * with the place number. docs/town.md traces the scene. */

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
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x228];
#else
    /* 0x000 */ u8 unk0[0x238];
#endif
    /* 0x238 */ u8 unk238; /* JP 0x228 */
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

/* Functions in the US exe that are not named yet. */
void func_80018BBC(s32 mask);
void func_800187F4(s32 arg0);
void func_8001A7B8(s16 arg0);
void func_800168F4(char *name, u8 *dst);
void func_8001ACC4(s32 i);
u8 func_80016AE0(u8 *src, u8 *dst, s32 arg2);
void func_8001AC08(u32 *tim, s32 x, s32 y, s32 cx, s32 cy);
void func_80046C6C(s32 arg0);
void func_80037CF0(u32 *tim, GsIMAGE *image);
/* Functions in this overlay. */
void Wager_PickOpponents(void);

extern s32 D_8010D1F8[8];
extern Unk84350 gSave;
extern s32 D_8008A778;
/* File names in the rodata block before the jump table. */
extern char D_8009D8D4[];
extern char D_8009D8E0[];
extern char D_8009D8EC[];
extern char D_8009D8F8[];
extern s32 D_800E48C4;
extern Rect8 D_800E4DB0[];
extern Unk8D830 D_8008D830[];

void TownMap_Enter(s32 place) {
    GsIMAGE image;
    s32 i;
    s32 j;
    s32 next;
    u8 *base;
    s32 *p;
    Rect8 *r;
    Unk8D830 *out;

    for (j = 1; j < 8; j++) {
        D_8010D1F8[j] = 0;
    }
    func_80018BBC(4);
    switch (place) {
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
        /* REFACTOR(weight): a loop of one pass. It changes the use counts,
         * so local allocation does not swap v0 and v1 here. */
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
#ifdef VERSION_JP
        /* JP draws one panel with a fixed rectangle and has no loop. */
        gSave.unk238 &= ~1;
        func_800187F4(7);
        func_8001A7B8(0);
        func_800168F4(D_8009D8EC, (u8 *)0x80160000);
        func_8001ACC4(D_800E48C4);
        base = (u8 *)0x80160000;
        func_80016AE0((u8 *)(((s32 *)base)[2] + (s32)base), (u8 *)0x80120000, 0);
        func_8001AC08((u32 *)0x80120000, 0x280, 0, 0x2C0, 0x1F1);
        func_80046C6C(0);
        func_80016AE0((u8 *)(((s32 *)base)[3] + (s32)base), (u8 *)0x80120000, 0);
        func_8001AC08((u32 *)0x80120000, 0x280, 0x100, 0x280, 0x1C0);
        func_80046C6C(0);
        func_80037CF0((u32 *)0x80120004, &image);
        D_8008D830[0].unk0 = image.pmode;
        D_8008D830[0].unk2 = 0x280;
        D_8008D830[0].unk4 = 0x100;
        D_8008D830[0].unk6 = 0x280;
        D_8008D830[0].unk8 = 0x1C0;
        D_8008A778 = 0x10002;
        return;
#else
        gSave.unk238 &= ~1;
        func_800187F4(7);
        base = (u8 *)0x80160000;
        i = 0;
        func_8001A7B8(i);
        func_800168F4(D_8009D8EC, base);
        func_8001ACC4(D_800E48C4);
        func_80016AE0((u8 *)(((s32 *)base)[2] + (s32)base), (u8 *)0x80120000, i);
        p = (s32 *)base;
        /* REFACTOR(weight): a copy back that changes nothing. It gives base
         * a second set, so sched1 does not move the first set down to its
         * use, and the set stays above the gSave code. Post-reload cse
         * deletes the copy. See drafts/notes/r9-townmap.md. */
        base = (u8 *)p;
        func_8001AC08((u32 *)0x80120000, 0x280, i, 0x2C0, 0x1F1);
        func_80046C6C(i);
        r = D_800E4DB0;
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
        /* REFACTOR(weight): a loop of one pass. It raises the use count of
         * i over base, so i gets s3 and base gets s4. */
        do {
            if (i < 3) goto loop;
        } while (0);
        next = 0x10002;
        break;
#endif
    case 7:
        gSave.unk238 &= ~1;
        func_800187F4(3);
        func_8001A7B8(0);
        /* REFACTOR(weight): as in case 1. */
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
