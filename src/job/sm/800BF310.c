#include "sm.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} Tbl;

extern Tbl gWeaponStats[];
extern Tbl gReflectorStats[];
extern char D_8009E0BC[];
void printf(char *);

#ifdef VERSION_JP
#define OWNER who
#else
#define OWNER arg0
#endif

/* US 0x800BF310 */
void Dragon_CalcDamageEvasion(s32 arg0, s32 arg1) {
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
    a = gSave[OWNER].unk320[slot].unk42 * 100 + gSave[OWNER].unk320[slot].unk44;
    i = gSave[OWNER].unk320[slot].unk6F[0].unk0;
    if (i > 100) {
        i = 100;
    }
    b = gWeaponStats[i].unk2 * 100;
    c = gSave[OWNER].unk320[slot].unk3E * 100 + gSave[OWNER].unk320[slot].unk40;
    d = gSave[OWNER].unk320[slot].unk36 * 100 + gSave[OWNER].unk320[slot].unk38;
    i = gSave[OWNER].unk320[slot].unk6F[0].unk0;
    if (i > 100) {
        i = 100;
    }
    e = gWeaponStats[i].unk6 * 100 + gWeaponStats[i].unk8;
    i = gSave[OWNER].unk320[slot].unk6F[1].unk0;
    if (i > 78) {
        i = 78;
    }
    f = gReflectorStats[i].unk6 * 100 + gReflectorStats[i].unk8;
    v = (a + b * 3) / 2000;
    if (v >= 1000) {
        v = 999;
    }
    gSave[OWNER].unk320[slot].unk64 = v;
    i = gSave[OWNER].unk320[slot].unk6F[0].unk0;
    if (i < 100 && gSave[OWNER].unk320[slot].unk2 == gWeaponStats[i].unkA) {
        v = (s16)v;
        v += v / 10;
        if (v >= 1000) {
            v = 999;
        }
        gSave[OWNER].unk320[slot].unk64 = v;
        printf(D_8009E0BC);
    }
    v = c * 25 / ((d + e + f) * 10);
    if (v < 0) {
        v = 0;
    }
    if (v >= 100) {
        v = 99;
    }
    gSave[OWNER].unk320[slot].unk62 = v;
}
