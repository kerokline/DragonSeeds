#include "dm.h"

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

s32 StGetNext(void **, S8594Src **);
void ClearImage(Rect *, s32, s32, s32);

/* US 0x800A8594 (JOB/DM.X) */
void *Movie_NextFrame(MovieWork *arg0) {
    void *ret;
    S8594Src *src;
    s32 i;
    s16 v;

    i = 0x800000;
    while (StGetNext(&ret, &src) != 0) {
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
        ClearImage(&rect, 0, 0, 0);
        gMovieWidth = src->unk10;
        gMovieHeight = src->unk12;
    }
    v = gMovieWidth * 3 / 2;
    arg0->unk18[1].w = v;
    arg0->unk18[0].w = v;
    arg0->unk2C.h = arg0->unk18[0].h = arg0->unk18[1].h = gMovieHeight;
    return ret;
}
