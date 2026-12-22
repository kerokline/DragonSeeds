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

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} S2880;

/* The 0x18-byte file record that Cd_FindFile fills. */
typedef struct {
    u8 data[0x18];
} FileRec;

extern S2920 gMovieDispEnv;
extern S2880 gMovie;
extern u32 gMovieLastFrame;
extern s32 gMovieDone;
extern s32 gMoviePlaying;
extern char D_8009DD0C[];
void func_80049C60(s32, s32);
void func_80024EE0(s32, s32, s32);
s32 Cd_FindFile(FileRec *, char *);
void Movie_InitBuffers(S2880 *, s16, s16, s16, s16);
void Movie_InitStream(FileRec *, void (*)(void));
void Movie_UnpackFrame(S2880 *);
void Movie_OnSliceDone(void);
void func_80045E34(S2920 *, s32, s32, s32, s32);
void func_8004749C(S2920 *);
void func_80046BD4(s32);
s32 func_80046C6C(s32);

/* The body of US 0x800A8A84 (JOB/DM.X). The original inlines it here. */
static inline s32 func_800A8A84_inline(void) {
    s32 t = gMovie.unk28 == 0;

    func_80045E34(&gMovieDispEnv, 0, t * 240, 0x1E0, 0xF0);
    gMovieDispEnv.unk4 = (gMovieDispEnv.unk4 * 2) / 3;
    gMovieDispEnv.unk11 = 1;
    func_8004749C(&gMovieDispEnv);
    func_80046BD4(1);
    return func_80046C6C(0);
}

/* US 0x800A8330 (JOB/DM.X) */
s32 Movie_Start(s32 arg0, u32 arg1) {
    FileRec file;

    func_80049C60(0x8012F800, 0x65A00);
    func_80024EE0(0, 0x40, 0x40);
    if (Cd_FindFile(&file, D_8009DD0C) != 0) {
        gMovieLastFrame = arg1;
        Movie_InitBuffers(&gMovie, 0, 0, 0, 0xF0);
        Movie_InitStream(&file, Movie_OnSliceDone);
        Movie_UnpackFrame(&gMovie);
        gMovieDone = 0;
        gMoviePlaying = 1;
        return func_800A8A84_inline();
    }
    return 0;
}
