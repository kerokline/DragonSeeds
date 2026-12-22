#include "sm.h"

/* Functions in the US exe that are not named yet. */
void func_80035E30(Unk24 *arg0, void *arg1, s32 arg2);
void func_80035440(void *arg0, void *arg1, s32 arg2);
void func_80049A40(void *arg0);
void func_800499C0(void *arg0, s32 arg1);
void func_800499F0(void *arg0, s32 arg1);

void Shop_DrawFace(Unk24 arg0, Unk24 arg1);

/* A Gouraud-shaded quad primitive (the layout of the PsyQ POLY_G4). */
typedef struct {
    /* 0x00 */ u32 tag;
    /* 0x04 */ u8 r0, g0, b0, code;
    /* 0x08 */ s16 x0, y0;
    /* 0x0C */ u8 r1, g1, b1, pad1;
    /* 0x10 */ s16 x1, y1;
    /* 0x14 */ u8 r2, g2, b2, pad2;
    /* 0x18 */ s16 x2, y2;
    /* 0x1C */ u8 r3, g3, b3, pad3;
    /* 0x20 */ s16 x3, y3;
} UnkPolyG4;

extern Unk24 gSprites[];
extern void *gDlgText;
extern u8 gDlgEmptyLine[];
extern UnkPolyG4 D_8010DAB8;
extern s16 D_800972FC;
extern u8 gOt3[][20];

/* US 0x800C3C00 */
void Shop_DrawHost(void) {
    UnkPolyG4 *p;

    if (gSprites[7].unk4 == 0 && gDlgText != gDlgEmptyLine) {
        Shop_DrawFace(gSprites[8], gSprites[9]);
    }
    if (gSprites[7].unk4 != 0x100) {
        func_80035E30(&gSprites[7], gOt3[D_800972FC], 0);
    }
    if (gSprites[7].unk4 == 0) {
        p = &D_8010DAB8;
        func_80049A40(p);
        func_800499C0(p, 1);
        func_800499F0(p, 1);
        p->x0 = -0xA0;
        p->y0 = 0x34;
        p->x1 = 0xA0;
        p->y1 = 0x34;
        p->x2 = -0xA0;
        p->y2 = 0x78;
        p->x3 = 0xA0;
        p->y3 = 0x78;
        p->r0 = 0;
        p->g0 = 0x32;
        p->b0 = 0x96;
        p->r1 = 0;
        p->g1 = 0x32;
        p->b1 = 0x96;
        p->r2 = 0;
        p->g2 = 0;
        p->b2 = 0;
        p->r3 = 0;
        p->g3 = 0;
        p->b3 = 0;
        func_80035440(p, gOt3[D_800972FC], 0);
    }
}
