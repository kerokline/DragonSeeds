#include "common.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    u8 unk10;
    u8 unk11;
} S2920;

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} S2880;

/* The 0x18-byte file record that func_80015A44 fills. */
typedef struct {
    u8 data[0x18];
} FileRec;

extern S2920 D_800C2920;
extern S2880 D_800C2880;
extern u32 D_800C2878;
extern s32 D_800C28B8;
extern s32 D_8005ACB0;
extern char D_8009DD0C[];
void func_80049C60(s32, s32);
void func_80024EE0(s32, s32, s32);
s32 func_80015A44(FileRec *, char *);
void func_800A87AC(S2880 *, s16, s16, s16, s16);
void func_800A8814(FileRec *, void (*)(void));
void func_800A8880(S2880 *);
void func_800A8468(void);
void func_80045E34(S2920 *, s32, s32, s32, s32);
void func_8004749C(S2920 *);
void func_80046BD4(s32);
s32 func_80046C6C(s32);

/* The body of US 0x800A8A84 (JOB/DM.X). The original inlines it here. */
static inline s32 func_800A8A84_inline(void) {
    s32 t = D_800C2880.unk28 == 0;

    func_80045E34(&D_800C2920, 0, t * 240, 0x1E0, 0xF0);
    D_800C2920.unk4 = (D_800C2920.unk4 * 2) / 3;
    D_800C2920.unk11 = 1;
    func_8004749C(&D_800C2920);
    func_80046BD4(1);
    return func_80046C6C(0);
}

/* US 0x800A8330 (JOB/DM.X) */
s32 func_800A8330(s32 arg0, u32 arg1) {
    FileRec file;

    func_80049C60(0x8012F800, 0x65A00);
    func_80024EE0(0, 0x40, 0x40);
    if (func_80015A44(&file, D_8009DD0C) != 0) {
        D_800C2878 = arg1;
        func_800A87AC(&D_800C2880, 0, 0, 0, 0xF0);
        func_800A8814(&file, func_800A8468);
        func_800A8880(&D_800C2880);
        D_800C28B8 = 0;
        D_8005ACB0 = 1;
        return func_800A8A84_inline();
    }
    return 0;
}
