#include "common.h"

/* JP (JP disc) draws other text: names of 6 glyphs, 16 pixels wide, and a
   strip 0x80 wide. The pad mask is the one of 8009DF18.c. */
#ifdef VERSION_JP
#define PAD_OK 0x20
#define GLYPH_W 16
#define NAME_LEN 6
#define NAME_X 8
#define BAR_W 0x80
#define BAR_X 0xA0
#define END_LEN 6
#define END_X 0x20
#else
#define PAD_OK 0x40
#define GLYPH_W 8
#define NAME_LEN 10
#define NAME_X 0x18
#define BAR_W 0x60
#define BAR_X 0x90
#define END_LEN 16
#define END_X 0x10
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8[2];
    s32 unk10;
    s32 unk14;
    s32 unk18[2];
} D_800A84A8_t;

typedef struct {
    u32 attribute;
    s16 x;
    s16 y;
    u16 w;
    u16 h;
    u8 r;
    u8 g;
    u8 b;
} Box;

typedef struct {
    s32 unk0;
    s16 x0;
    s16 y0;
    s16 x1;
    s16 y1;
    u8 r;
    u8 g;
    u8 b;
} Line;

typedef struct {
    u8 pad0[4];
    s16 x;
    s16 y;
    u8 pad8[0x14 - 0x8];
    u8 r;
    u8 g;
    u8 b;
    u8 pad17[0x24 - 0x17];
} Sprite;

typedef struct {
    u8 unk0[20];
} Ot;

typedef struct {
    s16 unk0;
    s16 unk2[3];
} TeamSlot;

typedef struct {
    TeamSlot unk0[3];
    u8 unk18;
    u8 unk19;
} Team;

extern D_800A84A8_t D_800A84A8[];
extern s32 gPadPressed;
extern s32 gPad2Pressed;
extern Team gTeam[];
extern Line D_800A8460[];
extern Box D_800931F8[];
extern Sprite D_80092170[];
extern s16 D_800972FC;
extern Ot D_8005AC58[];
extern Ot D_8008A7B0[];
extern s16 D_800A37A8[][NAME_LEN];
extern s16 D_800A815C[][8];
extern s16 D_800A83BC[];

void Snd_PlaySe(s32 arg0);
void func_800351E0(Line *, Ot *, s32);
void func_80035360(Box *, Ot *, s32);
void func_80035610(Sprite *, Ot *, s32);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void func_8001AF50(s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_8001AE4C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 argA, s32 argB, s32 argC);
void func_800A09E0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

/* US 0x800A03D8 (JOB/CM.X) */
s32 func_800A03D8(s32 p, s32 noInput) {
    s32 pad;
    s32 ret;
    s32 flags;
    s32 x;
    s32 y;
    s32 i;
    s32 j;

    if (noInput != 0) {
        pad = 0;
    } else if (p == 0) {
        pad = gPadPressed;
    } else {
        pad = gPad2Pressed;
    }
    ret = 0;
    flags = 0;
    switch (D_800A84A8[p].unk0) {
    case 0:
        D_800A84A8[p].unk10 = 0;
        D_800A84A8[p].unk0++;
    case 1:
        if (pad & 0x5000) {
            Snd_PlaySe(0);
            D_800A84A8[p].unk10 = (D_800A84A8[p].unk10 + 1) & 1;
        } else if (pad & PAD_OK) {
            Snd_PlaySe(1);
            D_800A84A8[p].unk0++;
        }
        flags |= 8;
        break;
    default:
        ret = D_800A84A8[p].unk10 + 1;
        if (D_800A84A8[p].unk10 == 0) {
            flags |= 0x20;
        }
        break;
    }
    x = p * 0xA0 + 0x10;
    y = 0x60;
    for (i = 0; i < 3; i++) {
        if (i < gTeam[p].unk18) {
            D_800A8460[0].unk0 = 0;
            D_800A8460[0].x0 = x - 0xA0;
            D_800A8460[0].y0 = y + (s16)(i * 16 - 0x70);
            D_800A8460[0].x1 = x - 0x20;
            D_800A8460[0].y1 = y + (s16)(i * 16 - 0x60);
            D_800A8460[0].r = 0xF0;
            D_800A8460[0].g = 0x80;
            D_800A8460[0].b = 0x80;
            D_800A8460[1].x0 = x - 0xA0;
            D_800A8460[1].y0 = y + (s16)(i * 16 - 0x60);
            D_800A8460[1].x1 = x - 0x20;
            D_800A8460[1].y1 = y + (s16)(i * 16 - 0x70);
            D_800A8460[1].r = 0xF0;
            D_800A8460[1].g = 0x80;
            D_800A8460[1].b = 0x80;
            func_800351E0(&D_800A8460[0], &D_8005AC58[D_800972FC], 3);
            func_800351E0(&D_800A8460[1], &D_8005AC58[D_800972FC], 3);
        }
        for (j = 0; j < NAME_LEN; j++) {
            Text_DrawGlyph(D_800A37A8[gTeam[p].unk0[i].unk0][j], x + (s16)(j * GLYPH_W + NAME_X), y + (s16)(i * 16 + 8), 3);
        }
    }
    func_8001AF50(1, 0x50000000, -0xA0, -0x78, BAR_W, 0x10, 0x80, 0x80, 0x80);
    D_800931F8[1].x = x - BAR_X;
    D_800931F8[1].y = y + (s16)(D_800A84A8[p].unk14 * 16 - 0x70);
    func_80035360(&D_800931F8[1], &D_8005AC58[D_800972FC], 4);
    if (flags & 8) {
        for (j = 0; j < 2; j++) {
            if (j == D_800A84A8[p].unk10) {
                func_800A09E0(1, D_800A815C[j + 2][0] + p * 0xA0, D_800A815C[j + 2][1],
                              D_800A815C[j + 2][6]);
            } else {
                func_800A09E0(0, D_800A815C[j + 2][0] + p * 0xA0, D_800A815C[j + 2][1],
                              D_800A815C[j + 2][6]);
            }
            func_8001AE4C(6, 0, 0x280, 0, 0x50000000, D_800A815C[j + 2][0] + p * 0xA0, D_800A815C[j + 2][1],
                          D_800A815C[j + 2][2], D_800A815C[j + 2][3], D_800A815C[j + 2][4], D_800A815C[j + 2][5], 0x3B0, 0x1E0);
            if (j == D_800A84A8[p].unk10) {
                D_80092170[6].r = D_80092170[6].g = D_80092170[6].b = 0xA0;
            } else {
                D_80092170[6].r = D_80092170[6].g = D_80092170[6].b = 0x30;
            }
            func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
            func_8001AE4C(6, 0, 0x280, 0, 0, D_800A815C[j + 2][0] + p * 0xA0, D_800A815C[j + 2][1],
                          D_800A815C[j + 2][2], D_800A815C[j + 2][3], D_800A815C[j + 2][4], D_800A815C[j + 2][5], 0x3B0, 0x1E0);
            D_80092170[6].r = D_80092170[6].g = D_80092170[6].b = 0x40;
            func_80035610(&D_80092170[6], &D_8008A7B0[D_800972FC], 0);
        }
    }
    if (flags & 0x20) {
        for (j = 0; j < END_LEN; j++) {
            Text_DrawGlyph(D_800A83BC[j], j * GLYPH_W + END_X + p * 0xA0, 0xC0, 3);
        }
    }
    return ret;
}
