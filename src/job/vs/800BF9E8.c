#include "common.h"

/* A PsyQ GsDOBJ2 (libgs.h layout). */
typedef struct {
    u32 attribute;
    void *coord2;
    u32 *tmd;
    u32 id;
} GsDOBJ2;

/* A PsyQ GsCOORDINATE2 (libgs.h layout), 0x50 bytes. */
typedef struct {
    u8 pad[0x50];
} GsCOORDINATE2;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_800EDBB8;

void func_8001B1A4(s32 arg0);
void func_80037280(u32 *arg0);
void func_80038E90(u32 *arg0, GsDOBJ2 *arg1, s32 arg2);
void func_800B9308(s32 arg0, s32 arg1);

extern s32 D_801B0008;

extern u32 *D_800C9100[];
extern u32 *D_800C7970[];
extern u32 *D_800C7980[];
extern GsDOBJ2 D_8008BB58[2][100];
extern GsCOORDINATE2 D_8008D8F8[2][100];
extern s32 D_800EDBF4;
extern s32 D_800EDB20[];
extern s16 D_800EC05E;
extern Struct_800EDBB8 D_800EDBB8[];
extern s32 D_800EDB30;
extern GsDOBJ2 D_800EEE50[2][20];
extern GsCOORDINATE2 D_800EF898[2][20];

/* US 0x800BF9E8 */
void func_800BF9E8(void) {
    s32 i;
    s32 j;
    u32 *tmd;
    GsDOBJ2 *o;

    func_8001B1A4(0x80158DA8);
    func_8001B1A4(0x801660A8);
    func_8001B1A4(0x80166AE8);
    func_8001B1A4(0x80167028);
    for (i = 0; i < 2; i++) {
        tmd = D_800C9100[i];
        tmd++;
        func_80037280(tmd);
        tmd++;
        D_800EDBF4 = *tmd++;
        for (j = 0; j < D_800EDBF4; j++) {
            func_80038E90(tmd, &D_8008BB58[i][j], j);
        }
        for (j = 0, o = D_8008BB58[i]; j <= D_800EDBF4; j++) {
            o->coord2 = &D_8008D8F8[i][j];
            o->attribute = 0x80000000;
            o++;
        }
        D_800EDB20[i] = D_800C9100[i][2];
        for (j = 0; j < D_800EDB20[i]; j++) {
            D_8008BB58[i][j].attribute &= 0x7FFFFFFF;
        }
        if (D_800EC05E == 1 && i == D_800EC05E) {
            D_8008BB58[i][j - 1].attribute = 0x80000000;
        }
        tmd = D_800C7970[i];
        tmd++;
        func_80037280(tmd);
        /* REFACTOR(count): tmd is stepped in its own statement here and in the next two blocks. Each step is one more reference, and tmd then gets s1. */
        tmd += 2;
        func_80038E90(tmd, &D_8008BB58[i][0], 0);
        tmd = D_800C7970[i + 2];
        tmd++;
        func_80037280(tmd);
        tmd += 2;
        func_80038E90(tmd, &D_8008BB58[i][1], 0);
        tmd = D_800C7980[i];
        tmd++;
        func_80037280(tmd);
        tmd += 2;
        func_80038E90(tmd, &D_8008BB58[i][2], 0);
        D_800EDBB8[i].unk0 = 0;
    }
    func_800B9308(0, 0x801A2000);
    func_80037280((u32 *)0x801B0004);
    tmd = (u32 *)0x801B000C;
    D_800EDB30 = D_801B0008;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < D_800EDB30; j++) {
            func_80038E90(tmd, &D_800EEE50[i][j], j);
        }
        for (j = 0, o = D_800EEE50[i]; j <= D_800EDB30; j++) {
            o->coord2 = &D_800EF898[i][j];
            o->attribute = 0x80000000;
            o++;
        }
        for (j = 0; j < D_800EDB30; j++) {
            D_800EEE50[i][j].attribute &= 0x7FFFFFFF;
        }
    }
}
