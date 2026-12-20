#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
} D_800C2658_t;

extern D_800C2658_t D_800C2658;
extern s32 gPadPressed;
extern s32 D_8008A774;
extern s32 D_8005ACA8;

void Text_SetGlyphStyle(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4, s16 arg5, s16 arg6, s16 arg7, s32 arg8);
void Text_DrawGlyph(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
void Snd_PlaySe(s32 arg0);

/* JP scans fewer codes for a page, reads other buttons, and draws wider
   glyphs (JP disc). */
#ifdef VERSION_JP
#define SCAN_MAX 37
#define BUTTONS 0x60
#define GLYPH_W 12
#else
#define SCAN_MAX 0x3A
#define BUTTONS 0x80
#define GLYPH_W 8
#endif

/* US 0x800A574C (JOB/DM.X). The same code as JOB/O1.X 0x8009DF04. */
void func_800A574C(u16 *text, s16 x, s16 y) {
    s32 found;
    s32 n;
    s32 code;
    u16 c;
    s32 dx;
    s32 dy;
    s32 i;

    Text_SetGlyphStyle(0, 0x80, 0x80, 0x80, 0, 0, 0x1000, 0x1000, 0);
    switch (D_800C2658.unk0) {
    case 0:
        found = 0;
        n = 0;
        D_800C2658.unk1C = 0;
        D_800C2658.unk4 = D_800C2658.unkC;
        D_800C2658.unk8 = D_800C2658.unkC;
        do {
            code = text[D_800C2658.unkC] >> 12;
            switch (code) {
            case 1:
            case 4:
            case 6:
            case 7:
                found = 1;
                break;
            default:
                D_800C2658.unkC++;
                break;
            }
            n++;
        } while (found == 0 && n < SCAN_MAX);
        D_800C2658.unk0 = 1;
        break;
    case 1:
        if (gPadPressed & BUTTONS) {
            D_800C2658.unk14 = 0;
            D_800C2658.unk0 = 2;
            D_800C2658.unk8 = D_800C2658.unkC;
        } else if (D_800C2658.unk14 > 0) {
            D_800C2658.unk14--;
        } else if (D_800C2658.unk8 == D_800C2658.unkC) {
            D_800C2658.unk0 = 2;
        } else {
#ifdef VERSION_JP
            if (D_8008A774 & 1) {
#else
            if ((D_8008A774 & 1) && D_8005ACA8 == 0) {
#endif
                D_800C2658.unk8++;
            }
            c = text[D_800C2658.unk8];
            code = c >> 12;
            switch (code) {
            case 5:
            case 6:
                D_800C2658.unk14 = c & 0xFFF;
                break;
            default:
                D_800C2658.unk14 = 0;
                break;
            }
        }
        D_800C2658.unk18 = text[D_800C2658.unk8] & 0xFFF;
        break;
    case 2:
        code = text[D_800C2658.unkC] >> 12;
        if (code != 1 && code != 7) {
            D_800C2658.unk1C = 1;
        }
        if (code == 7) {
            D_800C2658.unk0 = 3;
        } else if (gPadPressed & BUTTONS) {
            if (code == 1) {
                D_800C2658.unk0 = 3;
            } else {
                Snd_PlaySe(3);
                D_800C2658.unk0 = 0;
                D_800C2658.unkC++;
            }
        }
        break;
    case 3:
        D_800C2658.unk18 = -1;
        break;
    }
    dy = dx = 0;
    for (i = D_800C2658.unk4; i < D_800C2658.unk8 + 1; i++) {
        code = text[i] >> 12;
        switch (code) {
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            dx = 0;
            dy += 0x10;
            break;
        default:
        case 0:
#ifdef VERSION_JP
            Text_DrawGlyph(text[i] % 4096, x + dx, y + dy, 3);
#else
            code = text[i] % 4096;
            if (code == 0xFA0) {
                code = 0;
            }
            Text_DrawGlyph(code, x + dx, y + dy, 3);
#endif
            dx += GLYPH_W;
            break;
        }
    }
}
