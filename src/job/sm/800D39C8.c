#include "sm.h"

/* A PsyQ POLY_FT4 (libgpu.h layout). */
typedef struct {
    /* 0x00 */ u32 tag;
    /* 0x04 */ u8 r0;
    /* 0x05 */ u8 g0;
    /* 0x06 */ u8 b0;
    /* 0x07 */ u8 code;
    /* 0x08 */ s16 x0;
    /* 0x0A */ s16 y0;
    /* 0x0C */ u8 u0;
    /* 0x0D */ u8 v0;
    /* 0x0E */ u16 clut;
    /* 0x10 */ s16 x1;
    /* 0x12 */ s16 y1;
    /* 0x14 */ u8 u1;
    /* 0x15 */ u8 v1;
    /* 0x16 */ u16 tpage;
    /* 0x18 */ s16 x2;
    /* 0x1A */ s16 y2;
    /* 0x1C */ u8 u2;
    /* 0x1D */ u8 v2;
    /* 0x1E */ u16 pad1;
    /* 0x20 */ s16 x3;
    /* 0x22 */ s16 y3;
    /* 0x24 */ u8 u3;
    /* 0x25 */ u8 v3;
    /* 0x26 */ u16 pad2;
} POLY_FT4;


typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
} UnkDAE0;

/* Functions in the US exe that are not named yet. */
void func_80035360(void *arg0, void *arg1, s32 arg2);
void func_80035440(void *arg0, void *arg1, s32 arg2);
u16 func_80049940(s32 arg0, s32 arg1);
void func_800499C0(POLY_FT4 *arg0, s32 arg1);
void func_800499F0(POLY_FT4 *arg0, s32 arg1);
void func_80049A20(POLY_FT4 *arg0);

extern s16 D_800972FC;
extern u8 gOt0[][20];
extern u8 gOt2[][20];
extern u16 D_8010AE10[][4];
extern s32 gChoiceFrames;
extern s32 gPadPaused;
extern UnkDAE0 D_8010DAE0;

/* US 0x800D39C8 */
s32 Menu_DrawChoices(s32 sel, s32 row, s32 count) {
    POLY_FT4 p;
    /* Not used. It makes the frame 0x78 bytes, as in the retail code. */
    s32 pad[4];
    s32 i;
    s32 d;
    s16 y;

    for (i = 0; i < count; i++) {
        func_80049A20(&p);
        func_800499C0(&p, 0);
        func_800499F0(&p, 1);
        p.r0 = 0x80;
        p.g0 = 0x80;
        p.b0 = 0x80;
        p.u0 = D_8010AE10[row][i * 2];
        p.v0 = D_8010AE10[row][i * 2 + 1];
        p.u1 = D_8010AE10[row][i * 2] + 0x30;
        p.v1 = D_8010AE10[row][i * 2 + 1];
        p.u2 = D_8010AE10[row][i * 2];
        p.v2 = D_8010AE10[row][i * 2 + 1] + 0x10;
        p.u3 = D_8010AE10[row][i * 2] + 0x30;
        p.v3 = D_8010AE10[row][i * 2 + 1] + 0x10;
        p.tpage = 0x1C;
        p.clut = func_80049940(0x380, 0x1E4);
        if (gChoiceFrames < i + 8) {
            if (i < gChoiceFrames) {
                p.x0 = 0x30;
                y = i * 24 + (s16)(((16 - (gChoiceFrames - i) * 2) >> 1) + 0x3C);
                p.y0 = y;
                p.x1 = 0x60;
                p.y1 = y;
                p.x2 = 0x30;
                p.y2 = y + (gChoiceFrames - i) * 2;
                p.x3 = 0x60;
                p.y3 = y + (gChoiceFrames - i) * 2;
            } else {
                p.x0 = 0x30;
                p.x1 = 0x60;
                p.x2 = 0x30;
                p.y0 = i * 24 + 0x3C;
                p.y1 = i * 24 + 0x3C;
                p.y2 = i * 24 + 0x3C;
                p.x3 = 0x60;
                p.y3 = i * 24 + 0x3C;
            }
        } else {
            p.x0 = 0x30;
            p.x1 = 0x60;
            p.x2 = 0x30;
            p.y0 = i * 24 + 0x3C;
            p.y1 = i * 24 + 0x3C;
            p.y2 = i * 24 + 0x4C;
            p.x3 = 0x60;
            p.y3 = i * 24 + 0x4C;
        }
        func_80035440(&p, gOt0[D_800972FC], 1);
        p.u0 = 0;
        p.v0 = 0x70;
        p.u1 = 0x40;
        p.v1 = 0x70;
        p.u2 = 0;
        p.v2 = 0x88;
        p.u3 = 0x40;
        p.v3 = 0x88;
        p.tpage = 0x1B;
        if (gChoiceFrames < i + 8) {
            if (i < gChoiceFrames) {
                d = (gChoiceFrames - i) * 3;
                y = i * 24 + (s16)((24 - d) / 2 + 0x38);
                p.y0 = y;
                p.y1 = y;
                p.x0 = 0x28;
                p.x1 = 0x68;
                p.x2 = 0x28;
                p.y2 = y + d;
                p.x3 = 0x68;
                p.y3 = y + d;
            } else {
                p.x0 = 0x28;
                p.y0 = i * 24 + 0x38;
                p.x1 = 0x68;
                p.y1 = i * 24 + 0x38;
                p.x2 = 0x28;
                p.y2 = i * 24 + 0x38;
                p.x3 = 0x68;
                p.y3 = i * 24 + 0x38;
            }
        } else {
            p.x0 = 0x28;
            p.y0 = i * 24 + 0x38;
            p.x1 = 0x68;
            p.y1 = i * 24 + 0x38;
            p.x2 = 0x28;
            p.y2 = i * 24 + 0x50;
            p.x3 = 0x68;
            p.y3 = i * 24 + 0x50;
        }
        p.clut = func_80049940(0x380, 0x1E9);
        func_80035440(&p, gOt0[D_800972FC], 0);
    }
    for (i = 0; i < count; i++) {
        D_8010DAE0.unk0 = 0x40000000;
        if (gChoiceFrames < i + 8) {
            if (i < gChoiceFrames) {
                D_8010DAE0.unk4 = 0x2C;
                D_8010DAE0.unk6 = i * 24 + (s16)(((16 - (gChoiceFrames - i) * 2) >> 1) + 0x3C);
                D_8010DAE0.unk8 = 0x38;
                D_8010DAE0.unkA = (gChoiceFrames - i) * 2;
            } else {
                D_8010DAE0.unk4 = 0x2C;
                D_8010DAE0.unk6 = i * 24 + (s16)(((16 - (gChoiceFrames - i) * 2) >> 1) + 0x3C);
                D_8010DAE0.unk8 = 0x38;
                D_8010DAE0.unkA = 0;
            }
        } else {
            D_8010DAE0.unk6 = i * 24 + (s16)(((16 - (gChoiceFrames - i) * 2) >> 1) + 0x3C);
            D_8010DAE0.unk4 = 0x2C;
            D_8010DAE0.unk8 = 0x38;
            D_8010DAE0.unkA = 0x12;
        }
        if (sel == i && p.y0 == p.y3 - 0x18) {
            D_8010DAE0.unkC = 0xFF;
        } else {
            D_8010DAE0.unkC = 0;
        }
        D_8010DAE0.unkD = 0;
        D_8010DAE0.unkE = 0;
        func_80035360(&D_8010DAE0, gOt2[D_800972FC], 1);
    }
#ifdef VERSION_JP
    if (gChoiceFrames < count + 7) {
#else
    if (gChoiceFrames < count + 7 && gPadPaused == 0) {
#endif
        gChoiceFrames++;
    }
    return p.y3 - p.y0 == 0x18;
}
