#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect;

typedef struct {
    s32 unk0;
    s32 unk4;
    u32 unk8;
    s32 unkC;
    u16 unk10;
    u16 unk12;
} S8594Src;

typedef struct {
    u8 pad0[0x1C];
    s16 unk1C;
    s16 unk1E;
    u8 pad20[4];
    s16 unk24;
    s16 unk26;
    u8 pad28[0xA];
    s16 unk32;
} S8594;

s32 func_8002FFA0(s32 *, S8594Src **);
void func_80046DF0(Rect *, s32, s32, s32);
extern u32 gMovieLastFrame;
extern s32 gMovieDone;
extern s32 gMovieWidth;
extern s32 gMovieHeight;

/* US 0x800A8594 (JOB/DM.X) */
s32 Movie_NextFrame(S8594 *arg0) {
    s32 ret;
    S8594Src *src;
    s32 i;
    s16 v;

    i = 0x800000;
    while (func_8002FFA0(&ret, &src) != 0) {
        if (--i == 0) {
            return 0;
        }
    }
    if (src->unk8 >= gMovieLastFrame) {
        gMovieDone = 1;
    }
    if (gMovieWidth != src->unk10 || gMovieHeight != src->unk12) {
        Rect rect;

        rect.x = 0;
        rect.y = 0;
        rect.w = 0x1E0;
        rect.h = 0x1E0;
        func_80046DF0(&rect, 0, 0, 0);
        gMovieWidth = src->unk10;
        gMovieHeight = src->unk12;
    }
    v = gMovieWidth * 3 / 2;
    arg0->unk24 = v;
    arg0->unk1C = v;
    arg0->unk32 = arg0->unk1E = arg0->unk26 = gMovieHeight;
    return ret;
}
