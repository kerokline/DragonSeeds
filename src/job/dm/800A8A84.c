#include "dm.h"

void SetDefDispEnv(MovieDispEnv *, s32, s32, s32, s32);
void PutDispEnv(MovieDispEnv *);
void SetDispMask(s32);
void DrawSync(s32);

/* US 0x800A8A84 (JOB/DM.X) */
void Movie_ShowFrame(void) {
    s32 t = gMovie.unk28 == 0;

    SetDefDispEnv(&gMovieDispEnv, 0, t * 240, 0x1E0, 0xF0);
    gMovieDispEnv.unk4 = (gMovieDispEnv.unk4 * 2) / 3;
    gMovieDispEnv.unk11 = 1;
    PutDispEnv(&gMovieDispEnv);
    SetDispMask(1);
    DrawSync(0);
}
