#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

typedef struct {
    s16 unk0;
    s16 unk2;
} S8A950;

typedef struct {
    u8 data[0x14];
} S5AC58;

extern S8A950 D_8008A950;
extern u8 D_8008AA10[];
extern u32 gPadPressed;
extern s32 D_800C28B8;
extern s32 D_8005ACB0;
extern S5AC58 D_8005AC58[];
extern u16 D_8008A95C;
extern s32 D_8008A780;
extern u8 D_800884C0;
extern char D_8009DCCC[];
s32 func_800A8330(char *, s32);
void func_8002BD50(s32);
void func_80015758(s32, u8 *);
void func_80015388(u8 *, u8 *);
void func_80046C6C(s32);
void func_800A8744(void);
void func_800A86B8(void);
void func_800A8A84(void);
void func_800379E0(S5AC58 *);
void func_80023880(s32, s32);
void func_80024EE0(s32, s32, s32);
void func_80046DF0(Rect *, s32, s32, s32);

/* US 0x800A6DF0 (JOB/DM.X) */
void func_800A6DF0(void) {
#ifndef VERSION_JP
    Rect rect;
#endif

    if (D_8008A950.unk2 != 0) {
        func_800A8330(D_8009DCCC, 0x3C);
        func_8002BD50(1);
        D_8008A950.unk2 = 0;
    }
    while (1) {
#ifdef VERSION_JP
        /* JP shows no text here and does not read the buttons. */
        if (D_800C28B8 == 1) {
#else
        func_80015758(0, D_8008AA10);
        func_80015758(0x10, D_8008AA10 + 0x22);
        func_80015388(D_8008AA10, D_8008AA10 + 0x22);
        if ((gPadPressed & 0x840) || D_800C28B8 == 1) {
#endif
            func_80046C6C(0);
            func_800A8744();
            break;
        }
        if (D_8005ACB0 != 0) {
            func_800A86B8();
        }
        func_8002BD50(1);
        func_80046C6C(0);
        if (D_8005ACB0 != 0) {
            func_800A8A84();
        }
        func_80046C6C(0);
        func_800379E0(&D_8005AC58[D_8008A95C]);
    }
    func_80023880(0x7F, 0x7F);
    func_80024EE0(0, 0x7F, 0x7F);
#ifndef VERSION_JP
    /* JP does not clear the screen here. */
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x140;
    rect.h = 0x1E0;
    func_80046DF0(&rect, 0, 0, 0);
#endif
    D_8008A780 = 0x10002;
    D_800884C0 = 1;
    *(s32 *)&D_8008A950 = 0;
}
