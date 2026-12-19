#include "common.h"

typedef struct {
    u32 p : 24;
    u8 num : 8;
} GsOT_TAG;

typedef struct {
    u32 length;
    GsOT_TAG *org;
    u32 offset;
    u32 point;
    GsOT_TAG *tag;
} GsOT;

typedef struct {
    s32 tag;
    s16 x;
    s16 y;
    s16 w;
    s16 h;
    u8 r;
    u8 g;
    u8 b;
} Box;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
} S8A750;

typedef void (*Func)(void);

void func_8002BC78(void);
void func_8004B590(void);
void func_8002BF60(void);
void func_8001872C(void);
void func_800504E0(u8 *a, u8 *b);
void func_8004B790(s32 a);
void func_8004B7DC(void);
void func_80049AC0(void);
void func_8004E400(void);
void func_8001365C(void);
void func_80013844(void);
void func_800139F8(void);
void func_80014BAC(void);
void func_800170BC(void);
void func_8004B5A0(void);
void func_80046BD4(s32 a);
u16 func_80036500(void);
void func_800363C8(u8 r, u8 g, u8 b, GsOT *ot);
void func_80046C6C(s32 a);
void func_800379E0(GsOT *ot);
void func_80018170(void);
void func_800168F4(void *name, void *dst);
void func_80016AE0(u8 *src, u8 *dst, s32 a);
void func_8001AC08(u8 *src, s32 x, s32 y, s32 cx, s32 cy);
void func_80037F40(void *a);
void func_80037A10(s32 offset, u16 point, GsOT *ot);
void func_80037A70(GsOT *a, GsOT *b);
void func_80015758(s32 a, u8 *b);
void func_80015388(u8 *pad0, u8 *pad1);
void func_80014B58(void);
s32 func_80013B54(void);
void func_80014A8C(void);
void func_80014790(void);
void func_80014D7C(void);
void func_80015810(s32 a, s32 b, s32 c);
void func_8001A7F0(s32 a);
void func_8001A798(s32 a);
void func_80018BBC(s32 a);
void func_8001A938(void);
void func_80046208(s32 a);
void func_8002BD50(s32 a);
void func_800366C0(void);
void func_80035360(Box *box, GsOT *ot, s32 pri);
void func_80015520(s32 a);

extern u8 D_80010000[];
extern Func D_8005186C[];
extern u8 D_8005188C;
extern Func D_8005AC3C;
extern s32 D_8005AC50[2];
extern GsOT D_8005AC58[2];
extern GsOT D_8005AC80[2];
extern s32 D_8005ACA8;
extern u16 D_8005ACAC;
extern u16 D_8005ACAE;
extern s32 D_8005ACB0;
extern u8 D_8005B2F8[];
extern s32 D_80084350[0x800];
extern u8 D_80086350[3];
extern s32 D_80086440;
extern s32 D_8008648C;
extern u8 D_80086490[16];
extern s32 D_800884A4;
extern Box D_800884B0;
extern u8 D_800884C0;
extern s32 D_800884D8;
extern s32 D_800884E4;
extern Box D_800884F0;
extern u8 D_8008A718[4];
extern s32 D_8008A738;
extern S8A750 D_8008A750;
extern u8 D_8008A766[2];
extern s32 D_8008A774;
extern s16 D_8008A780[2];
extern u8 D_8008A790[];
extern GsOT D_8008A7B0[2];
extern GsOT D_8008A7D8[2];
extern u16 D_8008A848;
extern u16 D_8008A84A;
extern s32 D_8008A948;
extern s32 D_8008A950;
extern u16 D_8008A95C;
extern u8 D_8008AA10[];
extern s16 D_800972FC;
extern u8 *D_80097480;

/* JP 0x80012CCC loads one image, not two, and has a shorter clear loop and
 * a shorter D_80086490. It has no reset check in the main loop. */
#ifdef VERSION_JP
#define MAIN_LOGO_Y 0x188
#else
#define MAIN_LOGO_Y 0x120
#endif

/* US 0x80012F08: the game's main function.
 * The clear loop walks a pointer, and i also holds the offsets read from the
 * archive header: with these uses, global allocation gives the pointer v1 and
 * the counter a0, as in retail. n holds 0x800 and later 1 (s1 in retail). */
void func_80012F08(void) {
    s32 i;
    s32 n;
    s32 *p;

    func_8002BC78();
    func_8004B590();
    func_8002BF60();
    func_8001872C();
    func_800504E0(D_8008AA10, D_8008AA10 + 0x22);
    func_8004B790(0);
    func_8004B7DC();
    func_80049AC0();
    func_8004E400();
    func_8001365C();
    func_80013844();
    func_800139F8();
    func_80014BAC();
    func_800170BC();
    *(s32 *)D_8008A780 = 0x10000;
    D_8008A950 = 0;
    D_8008A774 = 0;
    D_800884C0 = 0;
    D_8008A750.unk0 = 0;
    D_8008A750.unk4 = 0x10;
    D_800884E4 = 0;
    D_8008A750.unk6 = 0;
    D_8008A750.unk8 = 0x60000000;
    D_8008A750.unkC = 0;
    D_8008A750.unk10 = 0;
    func_8004B5A0();
    func_80046BD4(0);
    D_8008A95C = func_80036500();
    func_800363C8(D_80086350[0], D_80086350[1], D_80086350[2], &D_8005AC58[D_8008A95C]);
    func_80046C6C(0);
#ifndef VERSION_JP
    n = 0x800;
#endif
    func_800379E0(&D_8005AC58[D_8008A95C]);
    D_800884F0.tag = 0x50000000;
    D_800884F0.x = -0xA0;
    D_800884F0.y = -0x78;
    D_800884F0.w = 0x140;
    D_800884F0.h = 0xF0;
    D_800884F0.r = 0;
    D_800884F0.g = 0;
    D_800884F0.b = 0;
    func_80018170();
#ifdef VERSION_JP
    n = 0x6C0;
#endif
    p = D_80084350;
    for (i = 0; i < n; i++) {
        *p++ = 0;
    }
    D_800884A4 = -1;
    func_800168F4(D_80010000, (void *)0x80160000);
    /* REFACTOR(count): reuses i to lengthen its life, so global allocation
     * ranks the clear-loop pointer above i (pointer v1, i a0) */
    i = *(s32 *)0x80160004;
    func_80016AE0(i + (u8 *)0x80160000, (u8 *)0x80120000, 0);
    func_8001AC08((u8 *)0x80120000, 0x3A0, MAIN_LOGO_Y, 0x380, 0x1ED);
    func_80046C6C(0);
#ifndef VERSION_JP
    /* REFACTOR(count): reuses i to lengthen its life, so global allocation
     * ranks the clear-loop pointer above i (pointer v1, i a0) */
    i = *(s32 *)0x80160008;
    func_80016AE0(i + (u8 *)0x80160000, (u8 *)0x80120000, 0);
    func_8001AC08((u8 *)0x80120000, 0x380, 0x1A0, 0x390, 0x1EA);
    func_80046C6C(0);
    n = 1;
#endif
    D_8005ACB0 = 0;
    D_800884D8 = 0;
    D_8008A766[0] = 3;
    D_8008A766[1] = 3;
    D_8005188C = 0;
#ifdef VERSION_JP
    D_80086490[0] = 1;
    D_80086490[1] = 2;
    D_80086490[2] = 1;
    D_80086490[3] = 1;
    D_80086490[4] = 0x11;
    D_80086490[5] = 2;
    D_80086490[6] = 3;
    D_80086490[7] = 1;
#else
    D_80086490[0] = n;
    D_80086490[1] = 2;
    D_80086490[2] = n;
    D_80086490[3] = n;
    D_80086490[4] = 0;
    D_80086490[5] = 0;
    D_80086490[6] = 0;
    D_80086490[7] = 0;
    D_80086490[8] = 0x11;
    D_80086490[9] = 2;
    D_80086490[10] = 3;
    D_80086490[11] = n;
    D_80086490[12] = 0;
    D_80086490[13] = 0;
    D_80086490[14] = 0;
    D_80086490[15] = 0;
    D_8008A738 = 0;
    D_8008648C = 0;
    D_8008A948 = 0;
#endif
    while (1) {
        func_80037F40(D_8008A790);
        D_8008A95C = D_800972FC;
        func_80037A10(0, D_8008A84A, &D_8008A7D8[D_800972FC]);
        func_80037A10(0, D_8008A848, &D_8008A7B0[D_800972FC]);
        func_80037A10(0, D_8005ACAE, &D_8005AC80[D_800972FC]);
        func_80037A10(0, D_8005ACAC, &D_8005AC58[D_800972FC]);
        func_80037A70(&D_8005AC80[D_800972FC], &D_8005AC58[D_800972FC]);
        func_80037A70(&D_8008A7B0[D_800972FC], &D_8005AC58[D_800972FC]);
        func_80037A70(&D_8008A7D8[D_800972FC], &D_8005AC58[D_800972FC]);
        D_80097480 = D_8005B2F8 + D_800972FC * 0x14820;
        func_80015758(0, D_8008AA10);
        func_80015758(0x10, D_8008AA10 + 0x22);
        func_80015388(D_8008AA10, D_8008AA10 + 0x22);
        D_8005AC50[0] = D_8008AA10[1] >> 4;
        D_8005AC50[1] = D_8008AA10[0x23] >> 4;
        func_80014B58();
#ifndef VERSION_JP
        D_8005ACA8 = func_80013B54();
#endif
        D_8005AC3C = D_8005186C[D_8008A780[0]];
        D_8005AC3C();
        func_80014A8C();
        func_80014790();
#ifndef VERSION_JP
        func_80014D7C();
        if (D_8008648C != 0) {
            func_80015810(0, 0, 0);
            func_80015810(0, 1, 0);
            func_80015810(1, 0, 0);
            func_80015810(1, 1, 0);
            *(s32 *)D_8008A780 = 0x10000;
            D_8008A950 = 0;
            D_8008A774 = 0;
            D_800884C0 = 1;
            func_8001A7F0(0);
            func_8001A798(0);
            func_80018BBC(7);
            func_8001A938();
            D_8008A766[0] = 3;
            D_8008A766[1] = 3;
            D_8005188C = 0;
            D_80086490[0] = 1;
            D_80086490[1] = 2;
            D_80086490[2] = 1;
            D_80086490[3] = 1;
            D_80086490[4] = 0;
            D_80086490[5] = 0;
            D_80086490[6] = 0;
            D_80086490[7] = 0;
            D_80086490[8] = 0x11;
            D_80086490[9] = 2;
            D_80086490[10] = 3;
            D_80086490[11] = 1;
            D_80086490[12] = 0;
            D_80086490[13] = 0;
            D_80086490[14] = 0;
            D_80086490[15] = 0;
            D_8008A718[0] = 0;
            D_8008A718[1] = 0x7F;
            D_8008A718[2] = 0x7F;
            D_8008A718[3] = 0;
            D_8008A948 = 0;
            D_8008A738 = 0;
            D_8008648C = 0;
        }
#endif
        func_80046208(-1);
        func_8002BD50(1);
        func_80046C6C(0);
#ifdef VERSION_JP
        D_8008A774++;
#else
        if (D_8005ACA8 == 0) {
            D_8008A774++;
        }
#endif
        if (D_800884A4 != 0) {
            func_8002BD50(2);
        } else {
            func_8002BD50(3);
        }
        func_800366C0();
        if (D_800884A4 != 0) {
            func_800363C8(D_80086350[0], D_80086350[1], D_80086350[2], &D_8005AC58[D_8008A95C]);
        } else {
            D_800884B0.tag = 0x60000000;
            D_800884B0.x = -0xA0;
            D_800884B0.y = -0x78;
            D_800884B0.w = 0x140;
            D_800884B0.h = 0xF0;
            D_800884B0.r = 0x40;
            D_800884B0.g = 0x40;
            D_800884B0.b = 0x40;
            func_80035360(&D_800884B0, &D_8005AC80[D_8008A95C], 0x3FF);
        }
        func_800379E0(&D_8005AC58[D_8008A95C]);
        func_80015520(D_80086440);
    }
}
