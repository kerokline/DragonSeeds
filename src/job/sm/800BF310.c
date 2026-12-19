#include "sm.h"

typedef struct {
    /* 0x00 */ u8 unk0[2];
    /* 0x02 */ u8 unk2;
#ifdef VERSION_JP
    /* 0x03 */ u8 unk3[0x23];
#else
    /* 0x03 */ u8 unk3[0x33];
#endif
    /* 0x36 */ s16 unk36;
    /* 0x38 */ s16 unk38;
    /* 0x3A */ s16 unk3A[2];
    /* 0x3E */ s16 unk3E;
    /* 0x40 */ s16 unk40;
    /* 0x42 */ s16 unk42;
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46[0xE];
    /* 0x62 */ s16 unk62;
    /* 0x64 */ s16 unk64;
    /* 0x66 */ u8 unk66[9];
    /* 0x6F */ u8 unk6F;
    /* 0x70 */ u8 unk70[5];
    /* 0x75 */ u8 unk75;
    /* 0x76 */ u8 unk76[0xC];
} Rec;

/* The records are 0x10 bytes shorter on JP (VERSION_JP fields are at
 * JP offsets: 0x00 to 0x26 shifted, 0x72 bytes each). The count of 23 on
 * JP is a guess; only the size of 0xD80 is measured. */
typedef struct {
#ifdef VERSION_JP
    /* 0x000 */ u8 unk0[0x310];
    /* 0x310 */ Rec unk320[23];
    /* 0xD4E */ u8 unkFD2[0x32];
#else
    /* 0x000 */ u8 unk0[0x320];
    /* 0x320 */ Rec unk320[25];
    /* 0xFD2 */ u8 unkFD2[0x2E];
#endif
} Unk84350;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Tbl;

extern Unk84350 D_80084350[];
extern Tbl D_800DEC90[];
extern Tbl D_800DF14C[];
extern char D_8009E0BC[];
void func_8004A140(char *);

#ifdef VERSION_JP
#define OWNER who
#else
#define OWNER arg0
#endif

/* US 0x800BF310 */
void func_800BF310(s32 arg0, s32 arg1) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
    s32 i;
    s32 v;
    s32 slot;
#ifdef VERSION_JP
    s32 who;
#endif

#ifdef VERSION_JP
    /* REFACTOR(count): the copy of arg0 puts it in s2 ahead of f on JP. */
    who = arg0;
#endif
    /* REFACTOR(count): the copy of arg1 gives it its own pseudo, so that
     * global allocation puts slot in s1 ahead of f, as in retail. */
    slot = arg1;
    a = D_80084350[OWNER].unk320[slot].unk42 * 100 + D_80084350[OWNER].unk320[slot].unk44;
    i = D_80084350[OWNER].unk320[slot].unk6F;
    if (i > 100) {
        i = 100;
    }
    b = D_800DEC90[i].unk2 * 100;
    c = D_80084350[OWNER].unk320[slot].unk3E * 100 + D_80084350[OWNER].unk320[slot].unk40;
    d = D_80084350[OWNER].unk320[slot].unk36 * 100 + D_80084350[OWNER].unk320[slot].unk38;
    i = D_80084350[OWNER].unk320[slot].unk6F;
    if (i > 100) {
        i = 100;
    }
    e = D_800DEC90[i].unk6 * 100 + D_800DEC90[i].unk8;
    i = D_80084350[OWNER].unk320[slot].unk75;
    if (i > 78) {
        i = 78;
    }
    f = D_800DF14C[i].unk6 * 100 + D_800DF14C[i].unk8;
    v = (a + b * 3) / 2000;
    if (v >= 1000) {
        v = 999;
    }
    D_80084350[OWNER].unk320[slot].unk64 = v;
    i = D_80084350[OWNER].unk320[slot].unk6F;
    if (i < 100 && D_80084350[OWNER].unk320[slot].unk2 == D_800DEC90[i].unkA) {
        v = (s16)v;
        v += v / 10;
        if (v >= 1000) {
            v = 999;
        }
        D_80084350[OWNER].unk320[slot].unk64 = v;
        func_8004A140(D_8009E0BC);
    }
    v = c * 25 / ((d + e + f) * 10);
    if (v < 0) {
        v = 0;
    }
    if (v >= 100) {
        v = 99;
    }
    D_80084350[OWNER].unk320[slot].unk62 = v;
}
