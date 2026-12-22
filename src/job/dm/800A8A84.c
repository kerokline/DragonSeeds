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

extern S2920 gMovieDispEnv;
extern s32 D_800C28A8;
void SetDefDispEnv(S2920 *, s32, s32, s32, s32);
void PutDispEnv(S2920 *);
void SetDispMask(s32);
void DrawSync(s32);

/* US 0x800A8A84 (JOB/DM.X) */
void Movie_ShowFrame(void) {
    s32 t = D_800C28A8 == 0;

    SetDefDispEnv(&gMovieDispEnv, 0, t * 240, 0x1E0, 0xF0);
    gMovieDispEnv.unk4 = (gMovieDispEnv.unk4 * 2) / 3;
    gMovieDispEnv.unk11 = 1;
    PutDispEnv(&gMovieDispEnv);
    SetDispMask(1);
    DrawSync(0);
}
